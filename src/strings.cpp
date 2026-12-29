// Strings and pointer lists. What they do is as the console's standard library
// did it; the code is not a copy of it.
#include "strings.h"

#include <string.h>

namespace {

const DWORD kShort = 8;  // characters held inside the string, with the end

void Append(void* list, void* value)
{
    XsPointers* l = static_cast<XsPointers*>(list);
    if (l->last == l->end) {
        const size_t count = l->first ? l->last - l->first : 0;
        const size_t room = count ? count + count / 2 + 1 : 1;
        void** grown = static_cast<void**>(xs_new(room * sizeof(void*)));
        if (!grown)
            return;
        if (count)
            memcpy(grown, l->first, count * sizeof(void*));
        xs_delete(l->first);
        l->first = grown;
        l->last = grown + count;
        l->end = grown + room;
    }
    *l->last++ = value;
}

}  // namespace

extern "C" XsString* __thiscall StringConstruct(XsString* string)
{
    string->capacity = kShort - 1;
    string->length = 0;
    string->buffer[0] = 0;
    return string;
}

extern "C" void __thiscall StringAssign(XsString* string, const wchar_t* text)
{
    const size_t length = wcslen(text);
    wchar_t* held = string->capacity >= kShort ? string->pointer : string->buffer;
    if (length <= string->capacity) {
        // The text may be part of the string itself.
        memmove(held, text, length * sizeof(wchar_t));
        held[length] = 0;
    } else {
        const size_t room = length | 15;
        wchar_t* grown = static_cast<wchar_t*>(xs_new((room + 1) * sizeof(wchar_t)));
        if (!grown)
            return;
        memcpy(grown, text, (length + 1) * sizeof(wchar_t));
        if (string->capacity >= kShort)
            xs_delete(string->pointer);
        string->pointer = grown;
        string->capacity = room;
    }
    string->length = length;
}

extern "C" XsString* __thiscall StringConstructFrom(XsString* string, const wchar_t* text)
{
    StringConstruct(string);
    StringAssign(string, text);
    return string;
}

extern "C" void __thiscall StringTidy(XsString* string, int built, int keep)
{
    if (built && string->capacity >= kShort) {
        wchar_t* held = string->pointer;
        if (keep > 0)
            memcpy(string->buffer, held, keep * sizeof(wchar_t));
        xs_delete(held);
    }
    string->capacity = kShort - 1;
    string->length = keep;
    string->buffer[keep] = 0;
}

extern "C" void __thiscall DestroyListeners(void* list)
{
    XsPointers* l = static_cast<XsPointers*>(list);
    xs_delete(l->first);
    l->first = l->last = l->end = nullptr;
}

extern "C" void __thiscall AppendListener(void* list, void** listener)
{
    Append(list, *listener);
}

extern "C" void __thiscall AppendSetting(void* list, void** item) { Append(list, *item); }

extern "C" void __thiscall EraseListener(void* list, void*** result, void** position)
{
    XsPointers* l = static_cast<XsPointers*>(list);
    memmove(position, position + 1, (l->last - (position + 1)) * sizeof(void*));
    --l->last;
    *result = position;
}

extern "C" void __thiscall DestructStringValue(void* value)
{
    BYTE* object = static_cast<BYTE*>(value);
    StringTidy(reinterpret_cast<XsString*>(object + 0x28), 1, 0);
    DestroyListeners(object + 4);
}
