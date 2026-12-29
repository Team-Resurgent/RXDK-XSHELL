// What one file needs of a class that is local to another: the functions that make
// each kind of control and screen a description can name, which registry.cpp makes
// known, and two calls live_tools.cpp makes.
#pragma once
#include <xtl.h>

class CValueItem;

// Constructs a passcode setting in `memory`, which holds 0x2C bytes.
CValueItem* ConstructPasscode(void* memory, DWORD title, DWORD caption);
void SetupUnitChooser(void* chooser, int kind, DWORD excluded);

extern "C" const void* const kCertToolsScreen;
extern "C" const void* const kMemoryUnitScreen;
extern "C" const void* const kUnitChooser;
extern "C" const void* const kUnitActions;
extern "C" const void* const kValueScreen;
extern "C" const void* const kValueEntry;
extern "C" const void* const kToggleEntry;
extern "C" const void* const kUtilityPartitionChooser;
extern "C" const void* const kSavedGameTitleChooser;
extern "C" const void* const kQosTest;
extern "C" const void* const kWipeConfirmation;
extern "C" const void* const kRestoreConfirmation;
