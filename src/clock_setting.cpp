// "Synchronise Clock" in the system settings: shows how the last sync went and A
// tries again. The console's XShell has no such entry.
#include <new>
#include <wchar.h>

#include <xtl.h>

#include "network.h"
#include "settings.h"
#include "vtables.h"
#include "theme_colours.h"

extern "C" const char SyncClockValue_tableDataType[];
extern "C" const char SyncClockValue_toggleTableDataType[];

namespace {

const DWORD kSyncClockId = 0xf0;  // no setting of the console's has it

class CSyncClockValue : public CValueItem {
public:
    const wchar_t* TitleText() { return L"Synchronise Clock"; }
    void Help();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t*) { return false; }
    DWORD StateBody() { return 0; }
    CPopupHandler* HandlerBody() { return nullptr; }

    void* const* m_toggle;  // the CToggleableValue base
};

static_assert(sizeof(CSyncClockValue) == 0x28);

// Entered with the address of the base inside the setting.
struct CSyncClockToggle {
    void ToggleBody(int) { ClockSyncStart(); }
};

void CSyncClockValue::Help()
{
    g_menuSystem->SetHelpText(L"Set the clock from an internet time server", 0, colour::kText);
}

bool CSyncClockValue::FormatBody(wchar_t* text, DWORD* count)
{
    static const wchar_t* const kStatus[] = {L"Press A",      L"No network cable",
                                             L"No network",   L"Synchronising...",
                                             L"Synchronised", L"Failed"};
    const DWORD size = *count;
    wcsncpy(text, kStatus[ClockSyncStatus()], size - 1);
    text[size - 1] = 0;
    *count = static_cast<DWORD>(wcslen(text));
    return true;
}

CSyncClockValue* s_setting;

}  // namespace

// The compiler needs these pointed at before SLOT, being only declared here.
SEEN(&CValueItem::CheckTextBody);
SEEN(&CValueItem::ResetBody);

extern "C" void RegisterSyncClockSetting();
extern "C" void RegisterSyncClockSetting()
{
    void* memory = xs_new(sizeof(CSyncClockValue));
    if (!memory)
        return;
    CSyncClockValue* setting = static_cast<CSyncClockValue*>(memory);
    setting->CValueItem::Construct();
    extern const VTable<9> SyncClockValue_tableData;
    extern const VTable<1> SyncClockValue_toggleTableData;
    *reinterpret_cast<void* const**>(setting) = SyncClockValue_tableData.slot;
    setting->m_toggle = SyncClockValue_toggleTableData.slot;
    setting->Register(kSyncClockId, 0, 0, 0);
    s_setting = setting;
}

void ClockSettingChanged()
{
    if (s_setting)
        s_setting->NotifyChanged();
}

extern const VTable<9> SyncClockValue_tableData = {
    SyncClockValue_tableDataType,
    {
        SLOT(CSyncClockValue::TitleText),      // 00
        SLOT(CSyncClockValue::Help),           // 01
        SLOT(CSyncClockValue::TitleText),      // 02  the caption
        SLOT(CSyncClockValue::FormatBody),     // 03
        SLOT(CSyncClockValue::SetTextBody),    // 04
        SLOT(CSyncClockValue::StateBody),      // 05
        SLOT(CValueItem::CheckTextBody),       // 06
        SLOT(CValueItem::ResetBody),           // 07
        SLOT(CSyncClockValue::HandlerBody),    // 08
    },
};

extern const VTable<1> SyncClockValue_toggleTableData = {
    SyncClockValue_toggleTableDataType,
    {
        SLOT(CSyncClockToggle::ToggleBody),  // 00
    },
};
