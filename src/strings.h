// The strings and pointer lists XShell's objects hold, laid out as Microsoft's
// wstring and vector are, with our own code behind them. Their storage comes
// from xs_new, as the console's did.
#pragma once

#include "menu.h"

// A list of pointers: a vector<T*>.
struct XsPointers {
    DWORD allocator;
    void** first;
    void** last;
    void** end;
};

extern "C" XsString* __thiscall StringConstruct(XsString* string);
extern "C" XsString* __thiscall StringConstructFrom(XsString* string, const wchar_t* text);
extern "C" void __thiscall StringAssign(XsString* string, const wchar_t* text);
// Frees the storage, keeping the first `keep` characters. `built` is 0 for a
// string that has none yet.
extern "C" void __thiscall StringTidy(XsString* string, int built, int keep);

extern "C" void __thiscall DestroyListeners(void* list);
extern "C" void __thiscall AppendListener(void* list, void** listener);
extern "C" void __thiscall AppendSetting(void* list, void** item);
// A text setting's string and listeners.
extern "C" void __thiscall DestructStringValue(void* value);
// Takes `position` out, and puts in `result` where the entry after it now is.
extern "C" void __thiscall EraseListener(void* list, void*** result, void** position);
