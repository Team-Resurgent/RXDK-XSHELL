// Starting another program. Written from the console's binary.
#pragma once

#include <xtl.h>


// Tells a debug monitor, if there is one, that something changed.
void NotifyDebugMonitor(DWORD what);
// Stops the program list's thread and reboots into the launcher.
void RestartConsole();

extern "C" void __stdcall ReloadForLanguage(DWORD flags);
