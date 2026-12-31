// Where assets are opened from, and "Theme" in the system settings, picked from
// a list of the folders in XShell. The console's XShell has no themes.
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include <xtl.h>

#include "choice_popup.h"
#include "controls.h"
#include "dialogs.h"
#include "launch.h"
#include "list.h"
#include "saved_settings.h"
#include "settings.h"
#include "theme.h"
#include "vtables.h"
#include "theme_colours.h"

extern "C" const char ThemeValue_tableDataType[];
// What a setting's screen is showing, or null for any other (value_menu_screen.cpp).
const CCommonControl* ValueScreenView(const CMenuScreen* screen);

namespace {

const DWORD kThemeId = 0xf3;  // no setting of the console's has it
const size_t kNameSize = 43;  // the longest name FATX has, with the end
const DWORD kMostThemes = kMostChoices;
const wchar_t kDefault[] = L"Default";

// Used until another is chosen.
const wchar_t kStock[] = L"Team Resurgent";

wchar_t s_theme[kNameSize] = L"Team Resurgent";  // empty for Default

// The folders in XShell, Default first. A theme's number in the list is one
// more than its place here.
wchar_t s_names[kMostThemes][kNameSize];
const wchar_t* s_listed[kMostThemes];
DWORD s_count;

void FindThemes()
{
    wcscpy(s_names[0], kDefault);
    s_count = 1;
    WIN32_FIND_DATAA found;
    const HANDLE search = FindFirstFileA("b:\\*", &found);
    if (search == INVALID_HANDLE_VALUE)
        return;
    do {
        if (!(found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ||
            !_stricmp(found.cFileName, "Default"))
            continue;
        _snwprintf(s_names[s_count], kNameSize - 1, L"%S", found.cFileName);
        s_names[s_count][kNameSize - 1] = 0;
        ++s_count;
    } while (s_count < kMostThemes && FindNextFileA(search, &found));
    FindClose(search);
}

CChoicePopup s_popup;

// The rows are narrower than the language's, to leave room for the preview.
const LONG kRowWidth = 240;

class CThemeValue : public CValueItem {
public:
    const wchar_t* TitleText() { return L"Theme:"; }  // in the list
    const wchar_t* CaptionText() { return L"Theme"; }
    void Help()
    {
        g_menuSystem->SetHelpText(L"Choose how XShell looks and sounds", 0, colour::kText);
    }
    bool FormatBody(wchar_t* text, DWORD* count)
    {
        const DWORD size = *count;
        wcsncpy(text, s_theme[0] ? s_theme : kDefault, size - 1);
        text[size - 1] = 0;
        *count = static_cast<DWORD>(wcslen(text));
        return true;
    }
    bool SetTextBody(const wchar_t*) { return false; }
    DWORD StateBody() { return 0; }
    bool ResetBody() { return Choose(kStock); }
    CPopupHandler* HandlerBody()
    {
        if (!s_popup.control) {
            FindThemes();
            for (DWORD i = 0; i < s_count; ++i)
                s_listed[i] = s_names[i];
        }
        CEnumEditControl* control = s_popup.Make(L"Theme", s_listed, s_count, kRowWidth);
        if (!control)
            return nullptr;
        control->Attach(reinterpret_cast<CChoiceValue*>(this));
        return reinterpret_cast<CPopupHandler*>(reinterpret_cast<BYTE*>(control) + 0x64);
    }
    void* Destroy(unsigned) { return this; }
    bool SetBody(DWORD id)
    {
        if (!id || id > s_count)
            return false;
        return Choose(id == 1 ? L"" : s_names[id - 1]);
    }
    DWORD GetBody()
    {
        for (DWORD i = 1; i < s_count; ++i) {
            if (!_wcsicmp(s_theme, s_names[i]))
                return i + 1;
        }
        return 1;
    }

private:
    // As with the language, a new theme is loaded by starting again.
    bool Choose(const wchar_t* name)
    {
        if (wcscmp(s_theme, name)) {
            wcsncpy(s_theme, name, kNameSize - 1);
            AsSavedSettings(g_settings)->Save();
            NotifyChanged();
            if (SavedBlock()->restartOnLanguage)
                RestartConsole();
        }
        return true;
    }
};

static_assert(sizeof(CThemeValue) == 0x24);

}  // namespace

void AssetPath(const char* path, char (&found)[MAX_PATH])
{
    if (_strnicmp(path, "b:\\", 3)) {
        _snprintf(found, MAX_PATH - 1, "%s", path);
        found[MAX_PATH - 1] = 0;
        return;
    }
    if (s_theme[0]) {
        _snprintf(found, MAX_PATH - 1, "b:\\%ls\\%s", s_theme, path + 3);
        found[MAX_PATH - 1] = 0;
        if (GetFileAttributesA(found) != 0xFFFFFFFF)
            return;
    }
    _snprintf(found, MAX_PATH - 1, "b:\\Default\\%s", path + 3);
    found[MAX_PATH - 1] = 0;
}

void AssetPath(const wchar_t* path, wchar_t (&found)[MAX_PATH])
{
    char narrow[MAX_PATH], resolved[MAX_PATH];
    _snprintf(narrow, MAX_PATH - 1, "%ls", path);
    narrow[MAX_PATH - 1] = 0;
    AssetPath(narrow, resolved);
    _snwprintf(found, MAX_PATH - 1, L"%S", resolved);
    found[MAX_PATH - 1] = 0;
}

const wchar_t* ThemeName() { return s_theme; }

const wchar_t* ThemeSaved() { return s_theme[0] ? s_theme : kDefault; }

const wchar_t* ThemeHighlighted(LONG& x, LONG& y)
{
    // A setting's list is a screen of its own.
    CEnumEditControl* control = s_popup.control;
    if (!control || g_menuSystem->m_popup || ValueScreenView(g_menuSystem->m_screen) != control)
        return nullptr;
    const CCommonControl* row = static_cast<CCommonControl*>(ListCurrent(control->m_list));
    if (!row || !row->m_id || row->m_id > s_count)
        return nullptr;
    x = control->m_x;
    y = control->m_y;
    return s_names[row->m_id - 1];
}

void ThemeReset() { wcscpy(s_theme, kStock); }

bool ThemeRead(const wchar_t* name, const wchar_t* value)
{
    if (_wcsicmp(name, L"Theme"))
        return false;
    // An empty name is a file from before there was a stock theme.
    if (value && *value) {
        wcsncpy(s_theme, value, kNameSize - 1);
        s_theme[kNameSize - 1] = 0;
        if (!_wcsicmp(s_theme, kDefault))
            s_theme[0] = 0;
    }
    return true;
}

// The compiler needs these pointed at before SLOT, being only declared here.
SEEN(&CValueItem::CheckTextBody);

extern "C" void RegisterThemeSetting();
extern "C" void RegisterThemeSetting()
{
    void* memory = xs_new(sizeof(CThemeValue));
    if (!memory)
        return;
    extern const VTable<12> ThemeValue_tableData;
    CThemeValue* setting = static_cast<CThemeValue*>(memory);
    setting->CValueItem::Construct();
    *reinterpret_cast<void* const**>(setting) = ThemeValue_tableData.slot;
    setting->Register(kThemeId, 0, 0, 0);
}

extern const VTable<12> ThemeValue_tableData = {
    ThemeValue_tableDataType,
    {
        SLOT(CThemeValue::TitleText),     // 00
        SLOT(CThemeValue::Help),          // 01
        SLOT(CThemeValue::CaptionText),   // 02
        SLOT(CThemeValue::FormatBody),    // 03
        SLOT(CThemeValue::SetTextBody),   // 04
        SLOT(CThemeValue::StateBody),     // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CThemeValue::ResetBody),     // 07
        SLOT(CThemeValue::HandlerBody),   // 08
        SLOT(CThemeValue::Destroy),       // 09
        SLOT(CThemeValue::SetBody),       // 10
        SLOT(CThemeValue::GetBody),       // 11
    },
};
