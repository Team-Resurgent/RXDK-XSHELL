// A screensaver, which the console's XShell does not have: after a while with no
// controller touched, the theme's screensaver.json takes over the screen.
#pragma once
#include <xtl.h>

// Once a pass of the main loop, with whether a pop-up is up.
void ScreensaverUpdate(DWORD now, bool busy);
// The controllers have been read. True if this press only woke the screen, and
// is not to be acted on.
bool ScreensaverInput(bool held);
bool ScreensaverShowing();
// Over everything, when it is showing.
void ScreensaverDraw();
// Off in the settings: the console's own dimming is what is left.
bool ScreensaverEnabled();

DWORD ScreensaverMinutes();
void ScreensaverReset();
// A "name=value" line of xlaunch.ini; false if it isn't this one.
bool ScreensaverRead(const wchar_t* name, const wchar_t* value);
