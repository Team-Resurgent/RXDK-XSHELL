// Deleting folders, and the two screens that do it to the development areas:
// wipe, and restore to factory state. Written from the console's binary.
#pragma once

#include <xtl.h>

#include "popups.h"

// Whether a file or folder is to be left alone.
typedef bool(__stdcall* KeepFile)(const char* path);

// Deletes a folder and what is in it: 0 done, 1 something would not go, 2
// cancelled from the progress box. `progress` and `keep` may be null.
extern "C" int __stdcall RemoveDirectoryTree(CProgressControl* progress, const char* path,
                                              KeepFile keep);
