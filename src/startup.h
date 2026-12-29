// Starting the launcher, its main loop and what it draws over every screen.
#pragma once

#include <xtl.h>

#include "menu.h"

// Makes a new device for the given mode, releasing the old one.
extern "C" HRESULT __stdcall ResetDisplay(int width, int height,
                                           int widescreen);
