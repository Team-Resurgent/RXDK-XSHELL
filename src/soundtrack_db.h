// The console's soundtrack database, T:\MUSIC\ST.DB, as far as XShell writes
// it. Written from the console's binary. One database can be open at a time.
#pragma once

#include <xtl.h>
#include <stddef.h>


int OpenSoundtrackDatabase();  // makes one if there is none
void CloseSoundtrackDatabase();
DWORD SoundtrackCount();
// Adds an empty soundtrack and gives its number.
BOOL __stdcall AddSoundtrack(const wchar_t* name, int* id);
// Deletes a soundtrack and its songs' files.
BOOL __stdcall DeleteSoundtrack(UINT id);
