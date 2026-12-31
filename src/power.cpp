// The "Power" screen in Settings and Tools: restart the console, restart it
// quickly (the kernel and dashboard only, without the boot animation or a
// hardware reset), or turn it off. The console's XShell has no such screen.
#include <new>
#include <wchar.h>

#include <xtl.h>

#include "settings.h"
#include "vtables.h"
#include "theme_colours.h"

extern "C" const char PowerValue_tableDataType[];
extern "C" const char PowerValue_toggleTableDataType[];

// enum_settings.cpp: what has to stop before the console goes away.
extern "C" void PrepareToLeave();

namespace {

enum Action { kReboot, kQuickReboot, kShutDown, kActions };

const DWORD kFirstPowerId = 0xf6;  // no setting of the console's has these

const wchar_t* const kNames[kActions] = {L"Reboot", L"Quick Reboot", L"Shut Down"};
const wchar_t* const kHelp[kActions] = {
    L"Restart the console", L"Restart without the boot animation", L"Turn the console off"};

// Not inlined, so that tools/test_power.py can find it.
__attribute__((noinline)) void Perform(int action)
{
    PrepareToLeave();
    if (action == kShutDown) {
        HalInitiateShutdown();
        Sleep(INFINITE);  // the power goes from under us
    }
    HalReturnToFirmware(action == kQuickReboot ? HalQuickRebootRoutine : HalRebootRoutine);
}

class CPowerValue : public CValueItem {
public:
    const wchar_t* TitleText() { return kNames[m_action]; }
    void Help() { g_menuSystem->SetHelpText(kHelp[m_action], 0, colour::kText); }
    bool FormatBody(wchar_t* text, DWORD* count)
    {
        if (*count)
            text[0] = 0;  // an action has no value to show
        *count = 0;
        return true;
    }
    bool SetTextBody(const wchar_t*) { return false; }
    DWORD StateBody() { return 0; }
    CPopupHandler* HandlerBody() { return nullptr; }

    void* const* m_toggle;  // the CToggleableValue base
    int m_action;
};

// Entered with the address of the base inside the setting; the action follows it.
struct CPowerToggle {
    void ToggleBody(int)
    {
        Perform(*reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 4));
    }
};

}  // namespace

// For the DXT Plugins screen (value_menu_item.cpp).
extern "C" void RebootNow() { Perform(kReboot); }

// value_menu_item.cpp: A on one of these acts, so its hint is "Select".
extern "C" bool IsPowerSetting(const void* setting);
extern "C" bool IsPowerSetting(const void* setting)
{
    extern const VTable<9> PowerValue_tableData;
    return *static_cast<void* const* const*>(setting) == PowerValue_tableData.slot;
}

// The compiler needs these pointed at before SLOT, being only declared here.
SEEN(&CValueItem::CheckTextBody);
SEEN(&CValueItem::ResetBody);

extern "C" void RegisterPowerSettings();
extern "C" void RegisterPowerSettings()
{
    extern const VTable<9> PowerValue_tableData;
    extern const VTable<1> PowerValue_toggleTableData;
    for (int action = 0; action < kActions; action++) {
        void* memory = xs_new(sizeof(CPowerValue));
        if (!memory)
            return;
        CPowerValue* setting = static_cast<CPowerValue*>(memory);
        setting->CValueItem::Construct();
        *reinterpret_cast<void* const**>(setting) = PowerValue_tableData.slot;
        setting->m_toggle = PowerValue_toggleTableData.slot;
        setting->m_action = action;
        setting->Register(kFirstPowerId + action, 0, 0, 0);
    }
}

extern const VTable<9> PowerValue_tableData = {
    PowerValue_tableDataType,
    {
        SLOT(CPowerValue::TitleText),    // 00
        SLOT(CPowerValue::Help),         // 01
        SLOT(CPowerValue::TitleText),    // 02  the caption
        SLOT(CPowerValue::FormatBody),   // 03
        SLOT(CPowerValue::SetTextBody),  // 04
        SLOT(CPowerValue::StateBody),    // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),      // 07
        SLOT(CPowerValue::HandlerBody),  // 08
    },
};

extern const VTable<1> PowerValue_toggleTableData = {
    PowerValue_toggleTableDataType,
    {
        SLOT(CPowerToggle::ToggleBody),  // 00
    },
};
