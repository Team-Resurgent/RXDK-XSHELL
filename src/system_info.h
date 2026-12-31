// The "System Info" screen in Settings and Tools, which the console's XShell
// does not have.
#pragma once
#include <xtl.h>

// Once a pass of the main loop: the screen's readings are taken again each second.
void SystemInfoUpdate(DWORD now);
