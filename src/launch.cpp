// Starting another program: filling the launch data page and rebooting into
// it. Written from the console's binary.
#include <stdio.h>
#include <string.h>

#include <xtl.h>

#include "config.h"
#include "dialogs.h"
#include "launch.h"
#include "program_list.h"
#include "startup.h"
#include "render_frame.h"
#include "sounds.h"
#include "descriptions.h"
#include "programs_drive.h"

extern "C" char g_programList[];
// The picture left on screen while the program loads, plain and letterboxed.

void NotifyDebugMonitor(DWORD what);
void RestartConsole();

namespace {

const DWORD kNoLaunchType = 0xFFFFFFFF;  // no data is passed on
const DWORD kFromDashboard = 1;
const DWORD kPageSize = 0x1000;
const DWORD kDataSize = 0xC00;
const size_t kPathSize = 0x208;

// A debug monitor, when there is one, is told before the reboot.
struct DebugMonitor {
    void* unused[5];
    void(__stdcall* Notify)(DWORD what, DWORD value);  // 14
};

DebugMonitor* CurrentDebugMonitor()
{
    BYTE* processor;
    __asm__("movl %%fs:0x20, %0" : "=r"(processor));
    return *reinterpret_cast<DebugMonitor**>(processor + 0x250);
}

// The console's XLaunchNewImage. Comes back only if there is no memory.
HRESULT StartImage(DWORD type, const char* file, const char* directory, DWORD titleId,
                   const void* data)
{
    if (!LaunchDataPage)
        LaunchDataPage = static_cast<PLAUNCH_DATA_PAGE>(
            MmAllocateContiguousMemory(kPageSize));
    if (!LaunchDataPage)
        return static_cast<HRESULT>(0xC0000017);  // STATUS_NO_MEMORY
    MmPersistContiguousMemory(LaunchDataPage, kPageSize, TRUE);

    if (!directory)
        directory = "\\Device\\Cdrom0";
    BYTE* page = reinterpret_cast<BYTE*>(LaunchDataPage);
    memset(page, 0, kPageSize);
    reinterpret_cast<DWORD*>(page)[0] = type;
    reinterpret_cast<DWORD*>(page)[1] = titleId;
    if (type != kNoLaunchType)
        memcpy(page + 0x400, data, kDataSize);

    // "directory;file". The data partition itself is given its last backslash.
    if (file) {
        char* path = reinterpret_cast<char*>(page + 8);
        int length;
        if (!lstrcmpiA(directory, "\\Device\\Harddisk0\\Partition2")) {
            lstrcpynA(path, "\\Device\\Harddisk0\\Partition2\\", 0x207);
            length = strlen(path);
        } else {
            lstrcpynA(path, directory, 0x207);
            length = strlen(path);
            path[length++] = ';';
        }
        lstrcpynA(path + length, file, kPathSize - length);
    }

    RestartConsole();
    return S_OK;
}

}  // namespace

void NotifyDebugMonitor(DWORD what)
{
    if (DebugMonitor* monitor = CurrentDebugMonitor())
        monitor->Notify(what, 0);
}

void RestartConsole()
{
    reinterpret_cast<CLaunchMenu*>(g_programList)->StopScanning();
    NotifyDebugMonitor(2);
    HalReturnToFirmware(HalQuickRebootRoutine);  // a full one loses the launch data
}

// Starts the launcher again in the newly chosen language, telling it what of
// the first-run questions is still to be asked.
extern "C" void __stdcall ReloadForLanguage(DWORD flags)
{
    DWORD data[kDataSize / sizeof(DWORD)] = {};
    if (flags & 0x20) {
        data[0] = 1;
        data[2] = 1;
    } else {
        data[0] = 3;
        if (flags & 2)
            data[2] |= 4;
        if (flags & 8)
            data[2] |= 1;
        if (flags & 4)
            data[2] |= 2;
    }
    StartImage(kFromDashboard, nullptr, nullptr, 0, data);
}

// `directory` begins "a:" for the disc or "c:" for the system partition. With
// `showPicture`, a full screen is left up while the program loads.
extern "C" void __stdcall LaunchTitle(const char* directory, const char* file, int showPicture)
{
    reinterpret_cast<CLaunchMenu*>(g_programList)->StopScanning();
    for (DWORD waited = 0; reinterpret_cast<CSoundBank*>(g_sounds)->Playing(CSoundBank::Select) && waited < 5000; waited += 10)
        Sleep(10);

    char path[kPathSize];
    const char* prefix = nullptr;
    if (directory[0] == 'a')
        prefix = "\\Device\\CdRom0";
    else if (directory[0] == 'c')
        prefix = "\\Device\\Harddisk0\\Partition1";
    else
        prefix = ProgramsDevice(directory[0]);
    if (prefix)
        _snprintf(path, kPathSize - 1, "%s%s", prefix, directory[1] ? directory + 2 : "");
    else
        _snprintf(path, kPathSize - 1, "%s", directory);
    path[kPathSize - 1] = 0;

    if (static_cast<BYTE>(showPicture)) {
        const void* description = g_launchDescription;
        if (g_config.IsLetterbox()) {
            ResetDisplay(640, 480, 1);
            description = g_launchLetterboxDescription;
        }
        CCommonControl* picture = nullptr;
        if (CreateControl(g_controlContext, description, &picture) >= 0) {
            const RECT whole = {0, 0, 640, 480};
            picture->SetBounds(&whole);
            picture->SetOrigin(640, 480);
            if (void* surface = g_frame.Begin()) {
                picture->Draw(surface);
                g_frame.End();
            }
            D3DDevice_Swap(0);
            D3DDevice_PersistDisplay();
        }
    }
    StartImage(kNoLaunchType, file, path, 0, nullptr);
}
