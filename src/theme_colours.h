// What a theme's theme.json sets: the colours of what XShell draws itself, where
// its main parts go and how big its text is. The console's XShell has these
// built in. See "Themes" in README.md.
#pragma once
#include <xtl.h>

// The console's colours, which XShell shows where no theme.json says otherwise.
// Every colour it draws with is named here and nowhere else, so that one a theme
// cannot set stands out: tools/test_assets.py looks for any written elsewhere.
namespace colour {
constexpr DWORD kHeading = 0xffffffcc;  // the title at the top
constexpr DWORD kSubtitle = 0xff909070;  // the line under it
constexpr DWORD kFreeSpace = 0xff333333;  // the free space
constexpr DWORD kStatus = 0xffffffcc;  // the address and version
constexpr DWORD kButtonHint = 0xffa5a5a5;  // what each button does
constexpr DWORD kText = 0xffccccb0;  // menus, lists, pop-ups and keys
constexpr DWORD kErrorText = 0xff902020;  // help that refuses something
constexpr DWORD kWarningText = 0xffff8080;  // a setting's value that wants attention
constexpr DWORD kLockedText = 0xff008000;  // a setting's value that cannot be changed
constexpr DWORD kInputText = 0xffc0c0c0;  // what is typed
constexpr DWORD kInputFullText = 0xffff2020;  // what is typed, when no more fits
constexpr DWORD kOutline = 0xff006000;  // the lines round rows and keys
constexpr DWORD kHighlightStart = 0xff10a010;  // the highlight, at one side
constexpr DWORD kHighlightEnd = 0x10002000;  // and at the other
constexpr DWORD kPasscodeButton = 0xff808080;  // a passcode digit
constexpr DWORD kPasscodeX = 0xff20209f;  // the passcode digit for X
constexpr DWORD kPasscodeY = 0xfff0f02f;  // the passcode digit for Y
constexpr DWORD kSafeAreaHdtv = 0xffffff00;  // the HDTV safe area guide
constexpr DWORD kSafeArea = 0xffffffff;  // the safe area guide
}  // namespace colour

// Reads Default's theme.json, then the chosen theme's over it.
void ThemeColoursLoad();
// What was wrong with a theme.json, to show the user; null if nothing was.
const wchar_t* ThemeProblem();
// Has ThemeProblem say this, unless something was wrong before it.
void ThemeReport(const wchar_t* problem);
// Between these, the on-screen keyboard is being made: it has its own colours.
void ThemeColoursForKeyboard(bool on);

// Each takes what the console's XShell uses and gives what the theme has there.
DWORD ThemeTextColour(DWORD sizeId, DWORD stock);  // text, by the string naming its size
DWORD ThemeFrameColour(DWORD stock);               // outlines and the highlight
DWORD ThemeValueColour(DWORD stock);               // a setting's value in a menu
DWORD ThemeHelpColour(DWORD stock);                // the line of help
DWORD ThemePasscodeColour(DWORD stock);            // a digit of a passcode
DWORD ThemeSafeAreaColour(DWORD stock);            // the safe area guides

// A control made for this place on the screen goes where the theme puts it.
void ThemePlace(LONG& x, LONG& y);
// Added to where a button's picture goes.
void ThemeButtonsOffset(LONG& x, LONG& y);
// The text's height; `stock` is the language's.
DWORD ThemeTextSize(DWORD sizeId, DWORD stock);
// How long each frame of an animated background shows, in milliseconds.
DWORD ThemeFrameTime();

// What is typed on the keyboard, and when no more will fit.
DWORD ThemeInputColour();
DWORD ThemeInputFullColour();
