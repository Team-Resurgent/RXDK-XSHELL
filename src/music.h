// A theme's background music, sounds\music.ogg, looped, and the "Theme Music"
// setting. The console's XShell has neither.
#pragma once

#include <xtl.h>
#include <dsound.h>

// Plays the theme's track, if it has one.
void MusicStart(IDirectSound* device);

// For xlaunch.ini.
bool MusicRead(const wchar_t* name, const wchar_t* value);
DWORD MusicLevel();
void MusicReset();
