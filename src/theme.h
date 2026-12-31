// Themes: folders beside XShell\Default that replace some or all of its files.
// The console's XShell has none. See "Themes" in README.md.
#pragma once
#include <xtl.h>

// Where to open an asset. A path on B:, "b:\images\logo.png", is that file in
// the chosen theme's folder if it has it, else in Default. Any other path is
// left as it is.
void AssetPath(const char* path, char (&found)[MAX_PATH]);
void AssetPath(const wchar_t* path, wchar_t (&found)[MAX_PATH]);

// The chosen theme's folder name; empty for Default.
const wchar_t* ThemeName();
// The same as xlaunch.ini keeps it, which names Default too.
const wchar_t* ThemeSaved();
// The theme under the cursor in the theme list, and where that pop-up is; null
// when the list is not up.
const wchar_t* ThemeHighlighted(LONG& x, LONG& y);
void ThemeReset();
// A "name=value" line of xlaunch.ini; false if it isn't this one.
bool ThemeRead(const wchar_t* name, const wchar_t* value);
