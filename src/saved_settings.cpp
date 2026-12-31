// Reading and writing y:\xlaunch.ini, and telling the network settings' menu
// entries when the network has changed. Written from the console's binary.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include <xtl.h>
#include <xonline.h>

#include "config.h"
#include "ftp_account.h"
#include "launch.h"
#include "menu.h"
#include "saved_settings.h"
#include "screensaver.h"
#include "settings.h"
#include "theme.h"
#include "music.h"
#include "programs_drive.h"
#include "variables.h"
#include <xsystem.h>

namespace {

const char kFile[] = "y:\\xlaunch.ini";
const DWORD kLargestFile = 0x4000;
const size_t kLineSize = 0x400;

// Yes, True, On, or a number that is not zero.
bool IsTrue(const wchar_t* text)
{
    return !_wcsicmp(text, L"Yes") || !_wcsicmp(text, L"True") || !_wcsicmp(text, L"On") ||
           _wtol(text) != 0 || wcstod(text, nullptr) != 0.0;
}

void Copy(wchar_t* to, const wchar_t* from, DWORD size)
{
    if (!from) {
        to[0] = 0;
        return;
    }
    wcsncpy(to, from, size);
    to[size - 1] = 0;
}

void WriteLine(HANDLE file, wchar_t* line)
{
    DWORD written;
    line[kLineSize - 1] = 0;
    WriteFile(file, line, wcslen(line) * sizeof(wchar_t), &written, nullptr);
}

void WriteNumber(HANDLE file, const wchar_t* name, DWORD value)
{
    wchar_t line[kLineSize];
    _snwprintf(line, kLineSize, L"%s=0x%0.8x\r\n", name, value);
    WriteLine(file, line);
}

void WriteText(HANDLE file, const wchar_t* name, const wchar_t* value)
{
    wchar_t line[kLineSize];
    _snwprintf(line, kLineSize, L"%s=\"%s\"\r\n", name, value);
    WriteLine(file, line);
}

void WriteSwitch(HANDLE file, const wchar_t* name, bool on)
{
    WriteText(file, name, on ? L"true" : L"false");
}

}  // namespace

void CSavedSettings::Clear()
{
    language[0] = 0;
    selectedProgram[0] = 0;
    lastGamertag[0] = 0;
    safeArea = false;
    hdtvSafeArea = false;
    memoryUnit = 0;
    memoryUnitAction = 0;
    accountOption = 0;
    restartOnLanguage = false;
    expandedView = false;
    noIconView = false;
    FtpAccountReset();
    ThemeReset();
    MusicReset();
    ScreensaverReset();
    ProgramsDriveReset();
}

// One "name=value" line; ';' starts a comment and the value may be quoted.
void CSavedSettings::Read(wchar_t* line)
{
    if (wchar_t* comment = wcschr(line, L';'))
        *comment = 0;
    const wchar_t* value = L"";
    if (wchar_t* equals = wcschr(line, L'=')) {
        *equals = 0;
        wchar_t* text = equals + 1;
        text += wcsspn(text, L" \t");
        if (*text == L'"') {
            ++text;
            if (wchar_t* quote = wcschr(text, L'"'))
                *quote = 0;
        } else {
            wchar_t* rest;
            text = wcstok(text, L" \t\r\n", &rest);
        }
        value = text;
    }
    wchar_t* rest;
    const wchar_t* name = wcstok(line, L" \t\r\n", &rest);
    if (!name)
        return;

    if (!_wcsicmp(name, L"Language"))
        Copy(language, value, 0x18);
    else if (!_wcsicmp(name, L"SelectedProg"))
        Copy(selectedProgram, value, 0x104);
    else if (!_wcsicmp(name, L"LastGamertagCreated"))
        Copy(lastGamertag, value, 0x10);
    else if (FtpAccountRead(name, value) || ThemeRead(name, value) ||
             MusicRead(name, value) || ProgramsDriveRead(name, value) ||
             ScreensaverRead(name, value))
        return;
    else if (!value)
        return;  // the console's version reads through the null pointer
    else if (!_wcsicmp(name, L"SelectedMemoryUnitId"))
        memoryUnit = wcstoul(value, nullptr, 0);
    else if (!_wcsicmp(name, L"LastMemoryUnitActionId"))
        memoryUnitAction = wcstoul(value, nullptr, 0);
    else if (!_wcsicmp(name, L"LastAccountStatusId"))
        accountOption = wcstoul(value, nullptr, 0);
    else if (!_wcsicmp(name, L"SafeArea"))
        safeArea = IsTrue(value);
    else if (!_wcsicmp(name, L"HDTVSafeArea"))
        hdtvSafeArea = IsTrue(value);
    else if (!_wcsicmp(name, L"ExpandedView"))
        expandedView = IsTrue(value);
    else if (!_wcsicmp(name, L"NoIconView"))
        noIconView = IsTrue(value);
}

void CSavedSettings::Load()
{
    Clear();
    const HANDLE file = CreateFileA(kFile, GENERIC_READ, FILE_SHARE_READ, nullptr,
                                    OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return;
    DWORD size = GetFileSize(file, nullptr);
    if (size > kLargestFile)
        size = kLargestFile;
    size &= ~1u;

    // Only a file that starts with the Unicode mark is read.
    wchar_t* text = static_cast<wchar_t*>(xs_new_array(size + sizeof(wchar_t)));
    bool unicode = false;
    DWORD read;
    if (text && ReadFile(file, text, size, &read, nullptr)) {
        text[read / sizeof(wchar_t)] = 0;
        if (text[0] == 0xFEFF)
            unicode = true;
        else
            xs_delete_array(text);
    }
    CloseHandle(file);
    if (!unicode)
        return;

    wchar_t* line = text + 1;
    wchar_t* end;
    do {
        end = wcschr(line, L'\r');
        if (!end)
            end = wcschr(line, L'\n');
        if (end)
            *end = 0;
        Read(line);
        if (end)
            line = end + 1;
    } while (end);
    xs_delete_array(text);
}

void CSavedSettings::Save()
{
    const HANDLE file = CreateFileA(kFile, GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                                    CREATE_ALWAYS, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return;
    const DWORD mark = 0xFEFF;
    DWORD written;
    // As the console has it: gives up only if the write failed having written it all.
    if (WriteFile(file, &mark, sizeof(wchar_t), &written, nullptr) || written != sizeof(wchar_t)) {
        WriteText(file, L"Language", language);
        WriteText(file, L"SelectedProg", selectedProgram);
        WriteText(file, L"LastGamertagCreated", lastGamertag);
        WriteNumber(file, L"SelectedMemoryUnitId", memoryUnit);
        WriteNumber(file, L"LastMemoryUnitActionId", memoryUnitAction);
        WriteNumber(file, L"LastAccountStatusId", accountOption);
        WriteSwitch(file, L"SafeArea", safeArea);
        WriteSwitch(file, L"HDTVSafeArea", hdtvSafeArea);
        WriteSwitch(file, L"ExpandedView", expandedView);
        WriteSwitch(file, L"NoIconView", noIconView);
        WriteText(file, L"FtpUser", FtpAccount(kFtpUser));
        WriteText(file, L"FtpPassword", FtpAccount(kFtpPassword));
        WriteText(file, L"Theme", ThemeSaved());
        WriteNumber(file, L"ThemeMusic", MusicLevel());
        WriteNumber(file, L"Screensaver", ScreensaverMinutes());
        WriteText(file, L"ProgramsDrive", ProgramsDriveSaved());
    }
    CloseHandle(file);
}

void CSavedSettings::Reset()
{
    Clear();
    Save();
}

void CSavedSettings::SetLanguage(const wchar_t* name)
{
    if (!name || !wcscmp(language, name))
        return;
    Copy(language, name, 0x18);
    Save();
    if (restartOnLanguage)
        RestartConsole();
}

void CSavedSettings::SetLastGamertag(const wchar_t* name)
{
    Copy(lastGamertag, name, 0x10);
    Save();
}

#define SAVED_SETTER(function, type, field)  \
    void CSavedSettings::function(type value) \
    {                                         \
        if (field != value) {                 \
            field = value;                    \
            Save();                           \
        }                                     \
    }

SAVED_SETTER(SetMemoryUnit, DWORD, memoryUnit)
SAVED_SETTER(SetMemoryUnitAction, DWORD, memoryUnitAction)
SAVED_SETTER(SetAccountOption, DWORD, accountOption)
SAVED_SETTER(SetSafeArea, BYTE, safeArea)
SAVED_SETTER(SetHdtvSafeArea, BYTE, hdtvSafeArea)
SAVED_SETTER(SetExpandedView, BYTE, expandedView)
SAVED_SETTER(SetNoIconView, BYTE, noIconView)

// The network.


extern "C" void NetworkChanged();
extern "C" void NetworkChanged()
{
    for (int i = 0; i <= 13; ++i) {
        if (i != 4)
            g_networkSettings[6 + i]->NotifyChanged();
    }
}

extern "C" void DebugNetworkChanged();
extern "C" void DebugNetworkChanged()
{
    static const int order[] = {1, 0, 2, 3, 4};
    for (int i : order)
        g_networkSettings[i]->NotifyChanged();
}

extern "C" void ReloadNetwork();
extern "C" void ReloadNetwork()
{
    memset(&g_configStatus, 0, sizeof(g_configStatus));
    NetworkParams params;
    memset(&params, 0, sizeof(params));
    XNetLoadConfigParams(reinterpret_cast<XNetConfigParams*>(&params));
    XNetConfig(reinterpret_cast<const XNetConfigParams*>(&params), 0);
    g_haveConfigStatus = false;
    NetworkChanged();
}

extern "C" void ReloadDebugNetwork();
extern "C" void ReloadDebugNetwork()
{
    NotifyDebugMonitor(0xd);
    g_haveDebugAddress = false;
    DebugNetworkChanged();
}

extern "C" bool LinkStatusChanged();
extern "C" bool LinkStatusChanged()
{
    static bool s_first = true;
    bool changed = false;
    const DWORD link = XNetGetEthernetLinkStatus();
    if (link != g_lastLinkStatus) {
        changed = true;
        g_lastLinkStatus = link;
        if (!s_first) {
            ReloadNetwork();
            ReloadDebugNetwork();
        }
    }
    s_first = false;
    XNADDR address;
    if (!g_haveConfigStatus && XNetGetTitleXnAddr(&address)) {
        XNetGetConfigStatus(reinterpret_cast<XNetConfigStatus*>(&g_configStatus));
        g_haveConfigStatus = true;
        NetworkChanged();
        changed = true;
    }
    if (!g_haveDebugAddress && XNetGetDebugXnAddr(&address)) {
        g_haveDebugAddress = true;
        DebugNetworkChanged();
        changed = true;
    }
    return changed;
}
