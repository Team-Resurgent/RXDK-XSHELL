// The "System Info" screen in Settings and Tools: temperatures, fan, console and
// kernel versions, memory, disk space and addresses. The console's XShell has no
// such screen.
#include <new>
#include <stdio.h>
#include <wchar.h>

#include <xtl.h>
#include <winsockx.h>
#include <xboxkrnl/xboxkrnl.h>

#include "settings.h"
#include "system_info.h"
#include "vtables.h"
#include "theme_colours.h"

// The debug kernel's, which the headers leave out.
extern "C" __declspec(dllimport) ULONG __stdcall MmDbgQueryAvailablePages(void);

extern "C" const char InfoValue_tableDataType[];
extern "C" const char InfoValue_toggleTableDataType[];

namespace {

enum Row {
    kTemperature,
    kFan,
    kRevision,
    kKernel,
    kMemory,
    kDebugMemory,
    kHardDisk,
    kGameAddress,
    kDebugAddress,
    kRows
};

const DWORD kFirstInfoId = 0x100;  // no setting of the console's has these
const size_t kTextSize = 48;

const wchar_t* const kNames[kRows] = {L"Temperature", L"Fan",       L"Console",
                                      L"Kernel",      L"Memory",    L"Debug Memory",
                                      L"Hard Disk",
                                      L"Game IP",     L"Debug IP"};

// The system management controller, on the SMBus, and its registers.
const UCHAR kSmc = 0x20;
const UCHAR kSmcVersion = 0x01, kSmcCpu = 0x09, kSmcBoard = 0x0A, kSmcFan = 0x10;

bool ReadSmc(UCHAR command, ULONG& value)
{
    value = 0;
    return HalReadSMBusValue(kSmc, command, FALSE, &value) >= 0;
}

// The SMC's three letter version tells the consoles apart. It hands out one
// letter a read, from wherever it was last told to start.
void Revision(wchar_t* text)
{
    static char s_version[4];
    if (!s_version[0]) {
        HalWriteSMBusValue(kSmc, kSmcVersion, FALSE, 0);
        for (int i = 0; i < 3; i++) {
            ULONG letter;
            s_version[i] = ReadSmc(kSmcVersion, letter) ? static_cast<char>(letter) : '?';
        }
    }
    static const struct {
        char version[4];
        const wchar_t* name;
    } kKnown[] = {{"P01", L"1.0"},        {"P05", L"1.1"},       {"P11", L"1.2 - 1.4"},
                  {"P2L", L"1.6"},        {"D01", L"Devkit"},    {"D02", L"Devkit"},
                  {"D05", L"Devkit"},     {"B11", L"Debug kit"}};
    const wchar_t* name = L"Unknown";
    for (const auto& known : kKnown) {
        if (!memcmp(known.version, s_version, 3))
            name = known.name;
    }
    _snwprintf(text, kTextSize - 1, L"%s (SMC %S)", name, s_version);
}

// Bytes as gigabytes to one place, without floating point in the format.
void Gigabytes(ULONGLONG bytes, unsigned& whole, unsigned& tenth)
{
    const ULONGLONG tenths = bytes * 10 >> 30;
    whole = static_cast<unsigned>(tenths / 10);
    tenth = static_cast<unsigned>(tenths % 10);
}

void Address(wchar_t* text, const XNADDR& address, DWORD state)
{
    if (state == XNET_GET_XNADDR_PENDING || (state & XNET_GET_XNADDR_NONE) ||
        !address.ina.s_addr) {
        wcsncpy(text, L"None", kTextSize - 1);
        return;
    }
    const BYTE* ip = reinterpret_cast<const BYTE*>(&address.ina);
    _snwprintf(text, kTextSize - 1, L"%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
}

}  // namespace

// What each row last read; tools/test_system_info.py looks here.
extern "C" wchar_t g_systemInfo[kRows][kTextSize];
wchar_t g_systemInfo[kRows][kTextSize];

namespace {

void Read(int row)
{
    wchar_t* text = g_systemInfo[row];
    wcsncpy(text, L"Unknown", kTextSize - 1);
    switch (row) {
    case kTemperature: {
        ULONG cpu, board;
        if (ReadSmc(kSmcCpu, cpu) && ReadSmc(kSmcBoard, board))
            _snwprintf(text, kTextSize - 1, L"CPU %lu C, board %lu C", cpu, board);
        break;
    }
    case kFan: {
        ULONG speed;  // in fiftieths
        if (ReadSmc(kSmcFan, speed))
            _snwprintf(text, kTextSize - 1, L"%lu%%", speed * 2);
        break;
    }
    case kRevision:
        Revision(text);
        break;
    case kKernel:
        _snwprintf(text, kTextSize - 1, L"%u.%u.%u.%u", XboxKrnlVersion.Major,
                   XboxKrnlVersion.Minor, XboxKrnlVersion.Build, XboxKrnlVersion.Qfe);
        break;
    case kMemory: {
        MEMORYSTATUS memory = {};
        memory.dwLength = sizeof(memory);
        GlobalMemoryStatus(&memory);
        _snwprintf(text, kTextSize - 1, L"%lu MB",
                   static_cast<DWORD>((memory.dwTotalPhys + 0xFFFFF) >> 20));
        break;
    }
    case kDebugMemory: {
        // Free memory the monitor and its plug-ins allocate from.
        const ULONGLONG tenths = static_cast<ULONGLONG>(MmDbgQueryAvailablePages()) * 40 >> 10;
        _snwprintf(text, kTextSize - 1, L"%u.%u MB free", static_cast<unsigned>(tenths / 10),
                   static_cast<unsigned>(tenths % 10));
        break;
    }
    case kHardDisk: {
        // C: here is the console's E:.
        ULARGE_INTEGER available, total, free;
        if (GetDiskFreeSpaceExA("C:\\", &available, &total, &free)) {
            unsigned a, b, c, d;
            Gigabytes(free.QuadPart, a, b);
            Gigabytes(total.QuadPart, c, d);
            _snwprintf(text, kTextSize - 1, L"%u.%u of %u.%u GB free", a, b, c, d);
        }
        break;
    }
    case kGameAddress: {
        XNADDR address = {};
        const DWORD state = XNetGetTitleXnAddr(&address);
        Address(text, address, state);
        break;
    }
    case kDebugAddress: {
        XNADDR address = {};
        const DWORD state = XNetGetDebugXnAddr(&address);
        Address(text, address, state);
        break;
    }
    }
}

class CInfoValue : public CValueItem {
public:
    const wchar_t* TitleText() { return kNames[m_row]; }
    void Help() { g_menuSystem->SetHelpText(L"About this console", 0, colour::kText); }
    bool FormatBody(wchar_t* text, DWORD* count)
    {
        const DWORD size = *count;
        if (!size)
            return true;
        Read(m_row);
        wcsncpy(text, g_systemInfo[m_row], size - 1);
        text[size - 1] = 0;
        *count = static_cast<DWORD>(wcslen(text));
        return true;
    }
    bool SetTextBody(const wchar_t*) { return false; }
    DWORD StateBody() { return 0; }
    CPopupHandler* HandlerBody() { return nullptr; }

    void* const* m_toggle;  // the CToggleableValue base
    int m_row;
};

// There is nothing to change: A does nothing (value_menu_item.cpp).
struct CInfoToggle {
    void ToggleBody(int) {}
};

CInfoValue* s_rows[kRows];

}  // namespace

extern "C" bool IsInfoSetting(const void* setting);
extern "C" bool IsInfoSetting(const void* setting)
{
    extern const VTable<9> InfoValue_tableData;
    return *static_cast<void* const* const*>(setting) == InfoValue_tableData.slot;
}

void SystemInfoUpdate(DWORD now)
{
    static DWORD s_read;
    if (now - s_read < 1000)
        return;
    s_read = now;
    // Only a row that is drawn reads its value again.
    for (CInfoValue* row : s_rows) {
        if (row)
            row->NotifyChanged();
    }
}

// The compiler needs these pointed at before SLOT, being only declared here.
SEEN(&CValueItem::CheckTextBody);
SEEN(&CValueItem::ResetBody);

extern "C" void RegisterSystemInfo();
extern "C" void RegisterSystemInfo()
{
    extern const VTable<9> InfoValue_tableData;
    extern const VTable<1> InfoValue_toggleTableData;
    for (int row = 0; row < kRows; row++) {
        void* memory = xs_new(sizeof(CInfoValue));
        if (!memory)
            return;
        CInfoValue* setting = static_cast<CInfoValue*>(memory);
        setting->CValueItem::Construct();
        *reinterpret_cast<void* const**>(setting) = InfoValue_tableData.slot;
        setting->m_toggle = InfoValue_toggleTableData.slot;
        setting->m_row = row;
        setting->Register(kFirstInfoId + row, 0, 0, 0);
        s_rows[row] = setting;
    }
}

extern const VTable<9> InfoValue_tableData = {
    InfoValue_tableDataType,
    {
        SLOT(CInfoValue::TitleText),     // 00
        SLOT(CInfoValue::Help),          // 01
        SLOT(CInfoValue::TitleText),     // 02  the caption
        SLOT(CInfoValue::FormatBody),    // 03
        SLOT(CInfoValue::SetTextBody),   // 04
        SLOT(CInfoValue::StateBody),     // 05
        SLOT(CValueItem::CheckTextBody), // 06
        SLOT(CValueItem::ResetBody),     // 07
        SLOT(CInfoValue::HandlerBody),   // 08
    },
};

extern const VTable<1> InfoValue_toggleTableData = {
    InfoValue_toggleTableDataType,
    {
        SLOT(CInfoToggle::ToggleBody),  // 00
    },
};
