// The fonts opened so far, shared between the controls that use them. Written from the
// console's binary; names are descriptions.
#pragma once

#include <xtl.h>
#define XFONT_TRUETYPE
#include <xfont.h>

#include "dialogs.h"

extern "C" char g_fontCache[];

extern "C" HRESULT __thiscall OpenCachedFont(void* cache, void* context,
                                              const FontDescription* description,
                                              XFONT** font);
extern "C" void __thiscall ReleaseCachedFont(void* cache, XFONT* font);
