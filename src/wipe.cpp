// Wiping the hard disk's development areas, and restoring the console to its
// factory state. Written from the console's binary.
#include <stdio.h>
#include <string.h>

#include <xtl.h>
#include <xonline.h>

#include "config.h"
#include "dialogs.h"
#include "launch.h"
#include "network.h"
#include "menu.h"
#include "popups.h"
#include "program_list.h"
#include "saved_settings.h"
#include "wipe.h"
#include "vtables.h"
#include "creators.h"

extern "C" char g_programList[];

namespace {

const size_t kPathSize = 0x400;
const int kYes = 0xBBA;  // what the question boxes answer for "yes"

// What the progress box's result and the question boxes are about.
enum Step { Asked, Finished, Leave, Restart };

}  // namespace

// A debug kit's own files stay.
extern "C" bool __stdcall KeepDevFile(const char* path);
extern "C" bool __stdcall KeepDevFile(const char* path)
{
    static const char* const kept[] = {
        "c:\\devkit\\Cert",   "c:\\devkit\\dxt",      "c:\\devkit\\Tools",
        "c:\\devkit\\VTune",  "c:\\devkit\\xbdm.ini", "c:\\TDATA\\FFFE0000",
        "c:\\UDATA\\FFFE0000"};
    for (const char* name : kept) {
        if (!_stricmp(path, name))
            return true;
    }
    return false;
}

namespace {

void ClearReadOnly(const char* path, DWORD attributes)
{
    if (attributes & FILE_ATTRIBUTE_READONLY)
        SetFileAttributesA(path, attributes & ~FILE_ATTRIBUTE_READONLY);
}

}  // namespace

// Not inlined, so that tools/test_restore.py can see the restore reach it.
extern "C" __attribute__((noinline)) int __stdcall
RemoveDevFolders(CProgressControl* progress);
extern "C" int __stdcall RemoveDevFolders(CProgressControl* progress)
{
    static const char* const folders[] = {"c:\\devkit", "c:\\TDATA", "c:\\UDATA", "x:\\"};
    int result = 0;
    for (const char* folder : folders) {
        result = RemoveDirectoryTree(progress, folder, KeepDevFile);
        if (result)
            break;
    }
    return result;
}

// Blanks the settings sectors at the start of the disk, but for the fourth.
// 0 done, 1 the disk would not open.
extern "C" int ClearConfigSectors();
extern "C" int ClearConfigSectors()
{
    static const char path[] = "\\Device\\Harddisk0\\partition0";
    ANSI_STRING name = {sizeof(path) - 1, sizeof(path), const_cast<char*>(path)};
    OBJECT_ATTRIBUTES attributes = {nullptr, &name, 0x40};
    IO_STATUS_BLOCK status;
    HANDLE disk;
    if (NtOpenFile(&disk, 0xC0100000, &attributes, &status,
                   FILE_SHARE_READ | FILE_SHARE_WRITE, 0x10) < 0)
        return 1;
    BYTE blank[0x200] = {};
    for (DWORD offset = 0; offset < 0x4000; offset += sizeof(blank)) {
        if (offset == 0x600)
            continue;
        LARGE_INTEGER at;
        at.QuadPart = offset;
        NtWriteFile(disk, nullptr, nullptr, nullptr, &status, blank, sizeof(blank), &at);
    }
    NtClose(disk);
    return 0;
}

extern "C" int __stdcall WipeWork(void* progress, void*);
extern "C" int __stdcall WipeWork(void* progress, void*)
{
    return RemoveDevFolders(static_cast<CProgressControl*>(progress));
}

extern "C" int __stdcall RestoreWork(void* context, void*);
extern "C" int __stdcall RestoreWork(void* context, void*)
{
    CProgressControl* progress = static_cast<CProgressControl*>(context);
    RemoveDevFolders(progress);
    progress->SetText(LocalisedString(0x165));
    int result = ClearConfigSectors();
    NetworkStop();
    if (SUCCEEDED(XOnlineCleanup()))
        result = RemoveDirectoryTree(progress, "c:\\CACHE", KeepDevFile);
    progress->SetText(LocalisedString(0x164));
    g_config.FactoryReset();
    g_config.SetDebugNameNarrow("");
    AsSavedSettings(g_settings)->Reset();
    progress->SetText(LocalisedString(0x166));
    NotifyDebugMonitor(0x19);
    return result;
}

namespace {

void ShowWork(void* screen, DWORD title, CProgressControl::Work work)
{
    ShowProgress(g_menuSystem, g_progressDescription, LocalisedString(title), nullptr, nullptr, 1,
                 reinterpret_cast<void*>(work), screen, reinterpret_cast<void*>(Finished), nullptr);
}

}  // namespace

extern "C" void StartWipe(void* screen);
extern "C" void StartWipe(void* screen) { ShowWork(screen, 0x169, WipeWork); }

extern "C" void StartRestore(void* screen);
extern "C" void StartRestore(void* screen)
{
    reinterpret_cast<CLaunchMenu*>(g_programList)->StopScanning();
    ShowWork(screen, 0x15F, RestoreWork);
}

namespace {

// Says how the work went, then does what `next` says. Leaves the screen if the
// box cannot be shown.
void Report(DWORD message, Step next)
{
    if (!AskConfirm(g_menuSystem, g_messageDescription, LocalisedString(message),
                    reinterpret_cast<void*>(next), 0, nullptr))
        g_menuSystem->Back();
}

}  // namespace

// 0 done, 2 cancelled, otherwise something was left.
extern "C" void __stdcall RestoreDone(int result);
extern "C" void __stdcall RestoreDone(int result)
{
    if (result == 0)
        Report(0x161, Restart);
    else
        Report(result == 2 ? 0x163 : 0x162, Leave);
}

extern "C" void __stdcall WipeDone(int result);
extern "C" void __stdcall WipeDone(int result)
{
    // The program list has to look again.
    if (CTitleScanner* scanner = reinterpret_cast<CLaunchMenu*>(g_programList)->m_scanner)
        scanner->m_accessCount = 0xFFFFFFFF;
    Report(result == 0 ? 0x16B : result == 2 ? 0x16D : 0x16C, Leave);
}

namespace {

void Ask(DWORD question)
{
    if (!ShowMessage(g_menuSystem, g_confirmDescription, question, Asked, kYes, 0))
        g_menuSystem->Back();
}

}  // namespace

// The two screens share everything but their question and what they do. Their
// objects are the ordinary screen's three words.

bool __thiscall ConfirmScreenButton(void*, int);
bool __thiscall ConfirmScreenButton(void*, int) { return true; }
int __thiscall ConfirmScreenHint(void*, int);
int __thiscall ConfirmScreenHint(void*, int) { return 0; }
void __thiscall ConfirmScreenDraw(void*, void*);
void __thiscall ConfirmScreenDraw(void*, void*) {}
void __thiscall ConfirmScreenInput(void*, void*, DWORD);
void __thiscall ConfirmScreenInput(void*, void*, DWORD) {}

// The wipe screen's vtable has its own copies of those four.
bool __thiscall WipeScreenButton(void*, int);
bool __thiscall WipeScreenButton(void*, int) { return true; }
int __thiscall WipeScreenHint(void*, int);
int __thiscall WipeScreenHint(void*, int) { return 0; }
void __thiscall WipeScreenDraw(void*, void*);
void __thiscall WipeScreenDraw(void*, void*) {}
void __thiscall WipeScreenInput(void*, void*, DWORD);
void __thiscall WipeScreenInput(void*, void*, DWORD) {}

void __thiscall RestoreScreenEnter(void*);
void __thiscall RestoreScreenEnter(void*) { Ask(0x15E); }
void __thiscall WipeScreenEnter(void*);
void __thiscall WipeScreenEnter(void*) { Ask(0x168); }

void __thiscall RestoreScreenResult(void* screen, int result, int step);
void __thiscall RestoreScreenResult(void* screen, int result, int step)
{
    switch (step) {
    case Asked:
        if (result == kYes)
            g_menuSystem->Back();
        else
            StartRestore(screen);
        break;
    case Finished:
        RestoreDone(result);
        break;
    case Leave:
        g_menuSystem->Back();
        break;
    case Restart:
        NotifyDebugMonitor(2);
        HalReturnToFirmware(HalRebootRoutine);
        break;
    }
}

void __thiscall WipeScreenResult(void* screen, int result, int step);
void __thiscall WipeScreenResult(void* screen, int result, int step)
{
    switch (step) {
    case Asked:
        if (result == kYes)
            g_menuSystem->Back();
        else
            StartWipe(screen);
        break;
    case Finished:
        WipeDone(result);
        break;
    case Leave:
        g_menuSystem->Back();
        break;
    }
}

static HRESULT MakeScreen(void* const* vtable, void** created)
{
    *created = nullptr;
    void** screen = static_cast<void**>(xs_new(3 * sizeof(void*)));
    if (!screen)
        return E_OUTOFMEMORY;
    screen[0] = const_cast<void**>(vtable);
    screen[1] = nullptr;  // no title yet; the parent is set by the caller
    *created = screen;
    return S_OK;
}

extern "C" HRESULT __stdcall CreateWipeConfirmation(void*, void*, void* created)
{
    return MakeScreen(CRestoreScreen_vtable, static_cast<void**>(created));
}

extern "C" HRESULT __stdcall CreateRestoreConfirmation(void*, void*, void* created)
{
    return MakeScreen(CWipeScreen_vtable, static_cast<void**>(created));
}

// -- deleting a folder --------------------------------------------------------

// Goes down into the first folder found, empties it, removes it and starts its
// parent again. As on the console, a file that will not be deleted leaves its
// folder to be gone into over and over.
extern "C" int __stdcall RemoveDirectoryTree(CProgressControl* progress, const char* path,
                                              KeepFile keep)
{
    const wchar_t* title = LocalisedString(0x16A);
    char folder[kPathSize];
    strncpy(folder, path, sizeof(folder) - 1);
    folder[sizeof(folder) - 1] = 0;
    const DWORD own = GetFileAttributesA(folder);
    if (own != 0xFFFFFFFF)
        ClearReadOnly(folder, own);

    bool failed = false;
    int depth = 0;
    for (;;) {
        char name[kPathSize];
        _snprintf(name, sizeof(name), "%s\\*", folder);
        name[sizeof(name) - 1] = 0;
        WIN32_FIND_DATAA found;
        const HANDLE find = FindFirstFileA(name, &found);
        bool descended = false;
        if (find != INVALID_HANDLE_VALUE) {
            do {
                if (progress && progress->Cancelled()) {
                    FindClose(find);
                    return 2;
                }
                _snprintf(name, sizeof(name), "%s\\%s", folder, found.cFileName);
                name[sizeof(name) - 1] = 0;
                if (keep && keep(name))
                    continue;
                if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                    strcpy(folder, name);
                    ++depth;
                    descended = true;
                    break;
                }
                wchar_t text[0x400];
                _snwprintf(text, 0x400, title, name);
                text[0x3FF] = 0;
                if (progress)
                    progress->SetText(text);
                const DWORD attributes = GetFileAttributesA(name);
                if (attributes != 0xFFFFFFFF) {
                    ClearReadOnly(name, attributes);
                    if (DeleteFileA(name))
                        continue;
                }
                failed = true;
            } while (FindNextFileA(find, &found));
        }
        if (find != INVALID_HANDLE_VALUE)
            FindClose(find);
        if (descended)
            continue;

        if (depth <= 0)
            break;
        if (!RemoveDirectoryA(folder))
            failed = true;
        char* slash = strrchr(folder, '\\');
        if (!slash || slash - folder <= 3)
            break;
        *slash = 0;
        --depth;
    }
    return failed;
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CRestoreScreen_tableType[];
extern "C" const char CWipeScreen_tableType[];

SEEN(&CMenuScreen::OnLeaveBody);
SEEN(&CMenuScreen::ParentBody);
SEEN(&CMenuScreen::SetParentBody);
SEEN(&CMenuScreen::SetTitleBody);
SEEN(&CMenuScreen::Slot11Body);
SEEN(&CMenuScreen::Slot15Body);
SEEN(&CMenuScreen::TitleBody);
SEEN(&ScreenClearHelp);
SEEN(&ScreenNo13);
SEEN(&ScreenNo14);

// 0007cdf4
const VTable<16> CWipeScreen_table = {
    CWipeScreen_tableType,
    {
        SLOT(WipeScreenButton),  // 00
        SLOT(WipeScreenHint),  // 01
        SLOT(WipeScreenDraw),  // 02
        SLOT(WipeScreenInput),  // 03
        SLOT(CMenuScreen::SetTitleBody),  // 04
        SLOT(CMenuScreen::TitleBody),  // 05
        SLOT(CMenuScreen::ParentBody),  // 06
        SLOT(CMenuScreen::SetParentBody),  // 07
        SLOT(WipeScreenEnter),  // 08
        SLOT(CMenuScreen::OnLeaveBody),  // 09
        SLOT(ScreenClearHelp),  // 10
        SLOT(CMenuScreen::Slot11Body),  // 11
        SLOT(WipeScreenResult),  // 12
        SLOT(ScreenNo13),  // 13
        SLOT(ScreenNo14),  // 14
        SLOT(CMenuScreen::Slot15Body),  // 15
    },
};

// 0007ce4c
const VTable<16> CRestoreScreen_table = {
    CRestoreScreen_tableType,
    {
        SLOT(ConfirmScreenButton),  // 00
        SLOT(ConfirmScreenHint),  // 01
        SLOT(ConfirmScreenDraw),  // 02
        SLOT(ConfirmScreenInput),  // 03
        SLOT(CMenuScreen::SetTitleBody),  // 04
        SLOT(CMenuScreen::TitleBody),  // 05
        SLOT(CMenuScreen::ParentBody),  // 06
        SLOT(CMenuScreen::SetParentBody),  // 07
        SLOT(RestoreScreenEnter),  // 08
        SLOT(CMenuScreen::OnLeaveBody),  // 09
        SLOT(ScreenClearHelp),  // 10
        SLOT(CMenuScreen::Slot11Body),  // 11
        SLOT(RestoreScreenResult),  // 12
        SLOT(ScreenNo13),  // 13
        SLOT(ScreenNo14),  // 14
        SLOT(CMenuScreen::Slot15Body),  // 15
    },
};

extern "C" const void* const kWipeConfirmation = SLOT(CreateWipeConfirmation);

extern "C" const void* const kRestoreConfirmation = SLOT(CreateRestoreConfirmation);
