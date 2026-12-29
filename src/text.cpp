// The text control. Written from the console's binary.
#include <string.h>
#include <wchar.h>

#include <xtl.h>
#include <xfont.h>

#include "strings.h"
#include "dialogs.h"
#include "font_cache.h"
#include "vtables.h"
#include "theme_colours.h"

namespace {

// What a text control is made from.
struct TextData {
    DWORD textId;
    const FontDescription* font;
};

const DWORD kRight = 2;
const DWORD kCentre = 6;
const DWORD kBottom = 8;
const DWORD kBaseline = 0x18;

const wchar_t kEllipsis[] = L"\x2026";

const size_t kNotFound = static_cast<size_t>(-1);

size_t FindSeparator(const wchar_t* text, size_t from)
{
    const wchar_t* found = wcschr(text + from, L'\\');
    return found ? static_cast<size_t>(found - text) : kNotFound;
}

// Puts `with` in place of the `count` characters at `start`. There is room.
void Replace(wchar_t* text, size_t start, size_t count, const wchar_t* with)
{
    const size_t added = wcslen(with);
    memmove(text + start + added, text + start + count,
            (wcslen(text + start + count) + 1) * sizeof(wchar_t));
    memcpy(text + start, with, added * sizeof(wchar_t));
}

// Shortens a path wider than `width` by leaving folders out of its middle.
void Shorten(XFONT* font, wchar_t* text, unsigned width)
{
    unsigned measured;
    XFONT_GetTextExtent(font, text, wcslen(text), &measured);
    if (measured <= width)
        return;

    DWORD separators = 0;
    for (size_t at = FindSeparator(text, 0); at != kNotFound; at = FindSeparator(text, at + 1))
        ++separators;
    if (separators <= 1)
        return;

    // First the folder after the middle separator becomes an ellipsis.
    DWORD half = separators / 2;
    size_t start = 0;
    for (DWORD i = 0; i < half; ++i)
        start = FindSeparator(text, start) + 1;
    size_t end = FindSeparator(text, start);
    Replace(text, start, end - start, kEllipsis);

    // Then more are cut, from each side of it in turn, until it fits.
    for (;;) {
        XFONT_GetTextExtent(font, text, wcslen(text), &measured);
        if (measured <= width || separators <= 2)
            return;
        const bool odd = separators % 2 != 0;
        --separators;
        const DWORD which = odd ? half + 1 : --half;
        start = 0;
        end = 0;
        for (DWORD i = 0; i < which; ++i) {
            start = FindSeparator(text, end);
            end = start + 1;
        }
        end = FindSeparator(text, end);
        Replace(text, start, end - start, L"");
    }
}

}  // namespace

CTextControl* CTextControl::Construct()
{
    CCommonControl::Construct();
    *reinterpret_cast<void* const**>(this) = CTextControl_vtable;
    m_fit = false;
    StringConstruct(&m_string);
    m_fontHandle = nullptr;
    return this;
}

void CTextControl::Destruct()
{
    *reinterpret_cast<void* const**>(this) = CTextControl_vtable;
    if (m_fontHandle)
        ReleaseCachedFont(g_fontCache, static_cast<XFONT*>(m_fontHandle));
    m_fontHandle = nullptr;
    StringTidy(&m_string, 1, 0);
    CCommonControl::Destruct();
}

void* CTextControl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT __stdcall CTextControl::Create(void* context, const ControlDescription* description,
                                        CTextControl** created)
{
    return CreateOfClass(context, description, created);
}

// Text has no children; the two arguments are its data and the data's size.
HRESULT CTextControl::CreateChildrenBody(void* context, void* data, void* size)
{
    if (reinterpret_cast<size_t>(size) != sizeof(TextData) || !data)
        return E_INVALIDARG;
    const TextData* text = static_cast<const TextData*>(data);
    m_font = *text->font;
    m_font.colour = ThemeTextColour(m_font.sizeId, m_font.colour);
    Align();
    XFONT* font = nullptr;
    const HRESULT hr = OpenCachedFont(g_fontCache, context, &m_font, &font);
    m_fontHandle = font;
    if (SUCCEEDED(hr))
        SetText(LookupString(context, text->textId), 0);
    return hr;
}

void CTextControl::UpdateScreenRectBody()
{
    CCommonControl::UpdateScreenRectBody();
    Align();
}

// Where the text is drawn from, for the way it is aligned.
void CTextControl::Align()
{
    const DWORD across = m_font.alignment & kCentre;
    const DWORD down = m_font.alignment & kBaseline;
    if (down == 0) {
        m_textY = m_screen.top;
    } else if (down == kBottom || down == kBaseline) {
        if (down == kBottom)
            m_font.alignment = (m_font.alignment & ~kBottom) | kBaseline;
        m_textY = m_screen.bottom;
    }
    if (across == 0)
        m_textX = m_screen.left;
    else if (across == kRight)
        m_textX = m_screen.right;
    else if (across == kCentre)
        m_textX = (m_screen.left + m_screen.right) / 2;
}

void CTextControl::DrawBody(void*)
{
    if (!IsVisible())
        return;
    XFONT* font = static_cast<XFONT*>(m_fontHandle);

    DWORD colour = m_font.colour;
    if (m_flags & (kHidden | kFlag2)) {
        // A quarter as bright.
        colour = (colour & 0xFF000000) | ((colour >> 2) & 0x003F3F3F);
    }
    XFONT_SetTextColor(font, colour);
    XFONT_SetBkColor(font, m_font.background);
    XFONT_SetBkMode(font, m_font.backgroundMode);
    XFONT_SetTextAlignment(font, m_font.alignment);
    m_screen.top -= 1;
    XFONT_SetClippingRectangle(font, reinterpret_cast<D3DRECT*>(&m_screen));
    m_screen.top += 1;

    IDirect3DSurface8* target;
    D3DDevice::GetRenderTarget(&target);
    if (!target)
        return;

    const wchar_t* text = m_string.Text();
    const size_t length = m_string.length;
    if (m_fit) {
        // One line, shortened on a copy if need be.
        wchar_t* copy = static_cast<wchar_t*>(xs_new((length + 2) * sizeof(wchar_t)));
        if (copy) {
            memcpy(copy, text, (length + 1) * sizeof(wchar_t));
            Shorten(font, copy, m_screen.right - m_screen.left);
            XFONT_TextOut(font, target, copy, wcslen(copy), m_textX, m_textY);
            xs_delete(copy);
        }
    } else {
        LONG y = m_textY;
        size_t at = 0;
        while (at < length) {
            const size_t end = at + wcscspn(text + at, L"\r\n");
            XFONT_TextOut(font, target, text + at, end - at, m_textX, y);
            at = end + 1;
            if (at < length && text[end] == L'\r' && text[at] == L'\n')
                ++at;
            y += XFONT_GetTextHeight(font);
        }
    }
    target->Release();
}

void CTextControl::SetTextBody(const wchar_t* text, DWORD flags)
{
    m_fit = static_cast<BYTE>(flags) != 0;
    if (text)
        StringAssign(&m_string, text);
}

HRESULT CTextControl::CopyTextBody(wchar_t* text, DWORD count)
{
    wcsncpy(text, m_string.Text(), count);
    if (m_string.length < count)
        return S_OK;
    text[count - 1] = 0;
    return HRESULT_FROM_WIN32(ERROR_INSUFFICIENT_BUFFER);
}

void CTextControl::SetColourBody(DWORD colour) { m_font.colour = colour; }

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CTextControl_tableType[];

SEEN(&CCommonControl::HandleInputBody);
SEEN(&CCommonControl::InitBody);
SEEN(&CCommonControl::MoveBody);
SEEN(&CCommonControl::SetBoundsBody);
SEEN(&CCommonControl::SetFlag2Body);
SEEN(&CCommonControl::SetFlag4Body);
SEEN(&CCommonControl::SetHeightBody);
SEEN(&CCommonControl::SetOriginBody);
SEEN(&CCommonControl::SetVisibleBody);
SEEN(&CCommonControl::SetWidthBody);

// 0007f3b4
const VTable<17> CTextControl_table = {
    CTextControl_tableType,
    {
        SLOT(CTextControl::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CTextControl::CreateChildrenBody),  // 02
        SLOT(CTextControl::DrawBody),  // 03
        SLOT(CCommonControl::HandleInputBody),  // 04
        SLOT(CCommonControl::MoveBody),  // 05
        SLOT(CCommonControl::SetWidthBody),  // 06
        SLOT(CCommonControl::SetHeightBody),  // 07
        SLOT(CCommonControl::SetBoundsBody),  // 08
        SLOT(CCommonControl::SetOriginBody),  // 09
        SLOT(CCommonControl::SetFlag2Body),  // 10
        SLOT(CCommonControl::SetVisibleBody),  // 11
        SLOT(CCommonControl::SetFlag4Body),  // 12
        SLOT(CTextControl::UpdateScreenRectBody),  // 13
        SLOT(CTextControl::SetTextBody),  // 14
        SLOT(CTextControl::CopyTextBody),  // 15
        SLOT(CTextControl::SetColourBody),  // 16
    },
};
