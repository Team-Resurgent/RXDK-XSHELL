// Reading what a program's file says about itself. Written from the console's
// binary.
#pragma once

#include <xtl.h>


extern "C" HRESULT __stdcall LoadImageSection(const char* path, const char* name, BYTE** data,
                                               DWORD* size);
extern "C" HRESULT __stdcall ReadXbeInfo(const char* path, DWORD* titleId, wchar_t* name,
                                          DWORD count, void** icon);
