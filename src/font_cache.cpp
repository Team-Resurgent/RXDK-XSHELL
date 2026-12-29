// The fonts opened so far, shared between the controls that use them. Written from the
// console's binary; names are descriptions.
#include <stdlib.h>
#include <string.h>

#include "font_cache.h"
#include "menu.h"
#include "theme.h"
#include "theme_colours.h"

namespace {

// What two controls must share to share a font. A bitmap font has one size and look,
// so only its name counts.
struct FontKey {
    DWORD nameId;
    DWORD sizeId;
    DWORD trueType;  // a byte
    DWORD size;
    DWORD style;
    DWORD antialias;
};

struct FontCache {
    XFONT** fonts;
    FontKey* keys;
    DWORD count;
    DWORD capacity;
};

static_assert(sizeof(FontKey) == 0x18);

const DWORD kGlyphCache = 0x19000;
const DWORD kDefaultHeight = 0x12;

bool SameFont(const FontKey& a, const FontKey& b)
{
    const bool trueType = static_cast<BYTE>(a.trueType) != 0;
    if (a.nameId != b.nameId || trueType != (static_cast<BYTE>(b.trueType) != 0))
        return false;
    return !trueType || (a.antialias == b.antialias && a.size == b.size && a.style == b.style);
}

bool Grow(FontCache* cache)
{
    DWORD capacity = cache->capacity * 2;
    if (!capacity)
        capacity = 10;
    FontKey* keys = static_cast<FontKey*>(xs_new_array(capacity * sizeof(FontKey)));
    if (!keys)
        return false;
    XFONT** fonts = static_cast<XFONT**>(xs_new_array(capacity * sizeof(XFONT*)));
    if (!fonts) {
        xs_delete_array(keys);
        return false;
    }
    if (cache->count) {
        memcpy(keys, cache->keys, cache->count * sizeof(FontKey));
        xs_delete_array(cache->keys);
        memcpy(fonts, cache->fonts, cache->count * sizeof(XFONT*));
        xs_delete_array(cache->fonts);
    }
    cache->keys = keys;
    cache->fonts = fonts;
    cache->capacity = capacity;
    return true;
}

}  // namespace

extern "C" HRESULT __thiscall OpenCachedFont(void* at, void* context,
                                              const FontDescription* description,
                                              XFONT** font)
{
    FontCache* cache = static_cast<FontCache*>(at);
    *font = nullptr;

    FontKey key;
    key.nameId = description->nameId;
    key.sizeId = description->sizeId;
    key.trueType = static_cast<BYTE>(description->trueType);
    key.style = description->style;
    key.antialias = description->antialias;
    // The height is in the string table, so that it can differ between languages.
    const wchar_t* height = LookupString(context, key.sizeId);
    wchar_t* end;
    key.size = height ? wcstoul(height, &end, 0) : kDefaultHeight;
    key.size = ThemeTextSize(key.sizeId, key.size);

    for (DWORD i = 0; i < cache->count; ++i) {
        if (SameFont(cache->keys[i], key)) {
            XFONT_AddRef(cache->fonts[i]);
            *font = cache->fonts[i];
            return S_OK;
        }
    }
    if (cache->count >= cache->capacity && !Grow(cache))
        return E_OUTOFMEMORY;

    const wchar_t* name = LookupString(context, key.nameId);
    if (!name)
        return E_INVALIDARG;
    wchar_t path[MAX_PATH];
    AssetPath(name, path);
    HRESULT hr = key.trueType ? XFONT_OpenTrueTypeFont(path, kGlyphCache, font)
                              : XFONT_OpenBitmapFont(path, kGlyphCache, font);
    if (hr >= 0 && key.trueType) {
        hr = XFONT_SetTextStyle(*font, key.style);
        if (hr >= 0)
            hr = XFONT_SetTextAntialiasLevel(*font, key.antialias);
        if (hr >= 0)
            XFONT_SetTextHeight(*font, key.size);
        if (hr < 0) {
            XFONT_Release(*font);
            *font = nullptr;
        }
    }
    if (hr >= 0) {
        cache->keys[cache->count] = key;
        cache->fonts[cache->count] = *font;
        ++cache->count;
    }
    return hr;
}

extern "C" void __thiscall ReleaseCachedFont(void*, XFONT* font)
{
    XFONT_Release(font);
}
