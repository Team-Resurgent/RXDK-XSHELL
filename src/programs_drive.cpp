// "Programs Drive" in the system settings. Only the hard disk's data partitions
// are offered: E:, and F: and G: where a disk has them. Never C:, D:, the cache
// partitions or a memory unit.
#include <string.h>
#include <wchar.h>
#include <wctype.h>

#include <xtl.h>

#include "choice_popup.h"
#include "launch.h"
#include "menu.h"
#include "programs_drive.h"
#include "saved_settings.h"
#include "settings.h"
#include "storage.h"
#include "theme_colours.h"
#include "vtables.h"

extern "C" const char ProgramsValue_tableDataType[];

namespace {

const DWORD kProgramsId = 0xf5;  // no setting of the console's has it

// F: and G: share the letters the FTP server maps them to (ftp_drives.cpp): the
// letters left over are few, and V: and W: are XShell's own.
struct Drive {
    char name;           // what the console calls it
    char letter;         // what XShell reaches it through
    const char* device;  // null for one already mapped
    const char* programs;
    const char* tools;
    const wchar_t* shown;
};

const Drive kDrives[] = {
    {'E', 'c', nullptr, "c:\\devkit\\*", "c:\\devkit\\tools\\*", L"E:\\devkit"},
    {'F', 'p', "\\Device\\Harddisk0\\Partition6", "p:\\devkit\\*", "p:\\devkit\\tools\\*",
     L"F:\\devkit"},
    {'G', 'q', "\\Device\\Harddisk0\\Partition7", "q:\\devkit\\*", "q:\\devkit\\tools\\*",
     L"G:\\devkit"},
};
const DWORD kDriveCount = sizeof(kDrives) / sizeof(kDrives[0]);

wchar_t s_saved[2] = L"E";
const Drive* s_drive = &kDrives[0];

// The drives this console has.
const Drive* s_there[kDriveCount];
const wchar_t* s_names[kDriveCount];
DWORD s_count;

CChoicePopup s_popup;

class CProgramsValue : public CValueItem {
public:
    const wchar_t* TitleText() { return L"Programs Folder:"; }  // in the list
    const wchar_t* CaptionText() { return L"Programs Folder"; }
    void Help()
    {
        g_menuSystem->SetHelpText(L"Choose the drive programs are listed from", 0,
                                  colour::kText);
    }
    bool FormatBody(wchar_t* text, DWORD* count)
    {
        const DWORD size = *count;
        wcsncpy(text, s_drive->shown, size - 1);
        text[size - 1] = 0;
        *count = static_cast<DWORD>(wcslen(text));
        return true;
    }
    bool SetTextBody(const wchar_t*) { return false; }
    DWORD StateBody() { return 0; }
    bool ResetBody() { return Choose(&kDrives[0]); }
    CPopupHandler* HandlerBody()
    {
        CEnumEditControl* control = s_popup.Make(L"Programs Folder", s_names, s_count, 300);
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
        return Choose(s_there[id - 1]);
    }
    DWORD GetBody()
    {
        for (DWORD i = 0; i < s_count; ++i) {
            if (s_there[i] == s_drive)
                return i + 1;
        }
        return 1;
    }

private:
    // The list is read once, so a change starts XShell again.
    bool Choose(const Drive* drive)
    {
        if (drive != s_drive) {
            s_drive = drive;
            s_saved[0] = drive->name;
            AsSavedSettings(g_settings)->Save();
            NotifyChanged();
            if (SavedBlock()->restartOnLanguage)
                RestartConsole();
        }
        return true;
    }
};

static_assert(sizeof(CProgramsValue) == 0x24);

}  // namespace

void ProgramsDriveStart()
{
    s_count = 0;
    s_drive = &kDrives[0];
    for (const Drive& drive : kDrives) {
        if (drive.device) {
            HardDisk()->Map(static_cast<char>(drive.letter - 'a' + 'A'), drive.device);
            const char root[] = {drive.letter, ':', '\\', 0};
            ULARGE_INTEGER available, total;
            if (!GetDiskFreeSpaceExA(root, &available, &total, nullptr))
                continue;
        }
        if (s_saved[0] == drive.name)
            s_drive = &drive;
        s_there[s_count] = &drive;
        s_names[s_count] = drive.shown;
        ++s_count;
    }
}

const char* ProgramsPattern() { return s_drive->programs; }
const char* ToolsPattern() { return s_drive->tools; }

char ProgramsDriveName(char letter)
{
    for (const Drive& drive : kDrives) {
        if (drive.letter == letter)
            return drive.name;
    }
    return 0;
}

const char* ProgramsDevice(char letter)
{
    for (const Drive& drive : kDrives) {
        if (drive.letter == letter)
            return drive.device;
    }
    return nullptr;
}

bool ProgramsDriveRead(const wchar_t* name, const wchar_t* value)
{
    if (_wcsicmp(name, L"ProgramsDrive"))
        return false;
    if (value && *value)
        s_saved[0] = static_cast<wchar_t>(towupper(*value));
    return true;
}

const wchar_t* ProgramsDriveSaved() { return s_saved; }

void ProgramsDriveReset() { s_saved[0] = L'E'; }

// The compiler needs these pointed at before SLOT, being only declared here.
SEEN(&CValueItem::CheckTextBody);

extern "C" void RegisterProgramsSetting();
extern "C" void RegisterProgramsSetting()
{
    void* memory = xs_new(sizeof(CProgramsValue));
    if (!memory)
        return;
    extern const VTable<12> ProgramsValue_tableData;
    CProgramsValue* setting = static_cast<CProgramsValue*>(memory);
    setting->CValueItem::Construct();
    *reinterpret_cast<void* const**>(setting) = ProgramsValue_tableData.slot;
    setting->Register(kProgramsId, 0, 0, 0);
}

extern const VTable<12> ProgramsValue_tableData = {
    ProgramsValue_tableDataType,
    {
        SLOT(CProgramsValue::TitleText),    // 00
        SLOT(CProgramsValue::Help),         // 01
        SLOT(CProgramsValue::CaptionText),  // 02
        SLOT(CProgramsValue::FormatBody),   // 03
        SLOT(CProgramsValue::SetTextBody),  // 04
        SLOT(CProgramsValue::StateBody),    // 05
        SLOT(CValueItem::CheckTextBody),    // 06
        SLOT(CProgramsValue::ResetBody),    // 07
        SLOT(CProgramsValue::HandlerBody),  // 08
        SLOT(CProgramsValue::Destroy),      // 09
        SLOT(CProgramsValue::SetBody),      // 10
        SLOT(CProgramsValue::GetBody),      // 11
    },
};
