// The screensaver and "Screensaver" in the system settings, which sets how long
// it waits. The console's XShell only dims the picture.
#include <new>
#include <stdio.h>
#include <wchar.h>

#include <xtl.h>

#include "menu.h"
#include "animation.h"
#include "saved_settings.h"
#include "screensaver.h"
#include "settings.h"
#include "theme_colours.h"
#include "vtables.h"

extern "C" const char ScreensaverValue_tableDataType[];
extern "C" const char ScreensaverValue_toggleTableDataType[];

// tools/test_screensaver.py winds the first of these back rather than wait.
extern "C" DWORD g_screensaverSince;
extern "C" bool g_screensaverShowing;
DWORD g_screensaverSince;
bool g_screensaverShowing;

namespace {

const DWORD kScreensaverId = 0xf9;  // no setting of the console's has it

const DWORD kLevels = 4;
const DWORD kMinutes[kLevels] = {0, 2, 5, 10};
const wchar_t* const kNames[kLevels] = {L"Off", L"2 minutes", L"5 minutes", L"10 minutes"};
const DWORD kStockLevel = 2;

DWORD s_level = kStockLevel;
bool s_started;

class CScreensaverValue : public CValueItem {
public:
    const wchar_t* TitleText() { return L"Screensaver"; }
    void Help()
    {
        g_menuSystem->SetHelpText(L"Press A to change how long before the screensaver", 0,
                                  colour::kText);
    }
    bool FormatBody(wchar_t* text, DWORD* count)
    {
        const DWORD size = *count;
        wcsncpy(text, kNames[s_level], size - 1);
        text[size - 1] = 0;
        *count = static_cast<DWORD>(wcslen(text));
        return true;
    }
    bool SetTextBody(const wchar_t*) { return false; }
    DWORD StateBody() { return 0; }
    CPopupHandler* HandlerBody() { return nullptr; }

    void* const* m_toggle;  // the CToggleableValue base
};

static_assert(sizeof(CScreensaverValue) == 0x28);

CScreensaverValue* s_setting;

// Entered with the address of the base inside the setting.
struct CScreensaverToggle {
    void ToggleBody(int)
    {
        s_level = (s_level + 1) % kLevels;
        AsSavedSettings(g_settings)->Save();
        if (s_setting)
            s_setting->NotifyChanged();
    }
};

}  // namespace

bool ScreensaverEnabled() { return kMinutes[s_level] != 0; }

bool ScreensaverShowing() { return g_screensaverShowing; }

void ScreensaverUpdate(DWORD now, bool busy)
{
    // A pop-up may be reporting on work under way, so it is left in view.
    if (!s_started || busy) {
        s_started = true;
        g_screensaverSince = now;
        g_screensaverShowing = false;
        return;
    }
    if (ScreensaverEnabled() && now - g_screensaverSince >= kMinutes[s_level] * 60000)
        g_screensaverShowing = true;
}

bool ScreensaverInput(bool held)
{
    static bool s_waking;
    if (held) {
        g_screensaverSince = GetTickCount();
        if (g_screensaverShowing) {
            g_screensaverShowing = false;
            s_waking = true;
        }
    } else {
        s_waking = false;
    }
    return s_waking;
}

void ScreensaverDraw() { DrawScreensaverAnimation(); }

DWORD ScreensaverMinutes() { return kMinutes[s_level]; }

void ScreensaverReset() { s_level = kStockLevel; }

bool ScreensaverRead(const wchar_t* name, const wchar_t* value)
{
    if (_wcsicmp(name, L"Screensaver"))
        return false;
    if (value && *value) {
        const DWORD minutes = wcstoul(value, nullptr, 0);
        for (DWORD i = 0; i < kLevels; i++) {
            if (kMinutes[i] == minutes)
                s_level = i;
        }
    }
    return true;
}

// The compiler needs these pointed at before SLOT, being only declared here.
SEEN(&CValueItem::CheckTextBody);
SEEN(&CValueItem::ResetBody);

extern "C" void RegisterScreensaverSetting();
extern "C" void RegisterScreensaverSetting()
{
    void* memory = xs_new(sizeof(CScreensaverValue));
    if (!memory)
        return;
    CScreensaverValue* setting = static_cast<CScreensaverValue*>(memory);
    setting->CValueItem::Construct();
    extern const VTable<9> ScreensaverValue_tableData;
    extern const VTable<1> ScreensaverValue_toggleTableData;
    *reinterpret_cast<void* const**>(setting) = ScreensaverValue_tableData.slot;
    setting->m_toggle = ScreensaverValue_toggleTableData.slot;
    setting->Register(kScreensaverId, 0, 0, 0);
    s_setting = setting;
}

extern const VTable<9> ScreensaverValue_tableData = {
    ScreensaverValue_tableDataType,
    {
        SLOT(CScreensaverValue::TitleText),    // 00
        SLOT(CScreensaverValue::Help),         // 01
        SLOT(CScreensaverValue::TitleText),    // 02  the caption
        SLOT(CScreensaverValue::FormatBody),   // 03
        SLOT(CScreensaverValue::SetTextBody),  // 04
        SLOT(CScreensaverValue::StateBody),    // 05
        SLOT(CValueItem::CheckTextBody),       // 06
        SLOT(CValueItem::ResetBody),           // 07
        SLOT(CScreensaverValue::HandlerBody),  // 08
    },
};

extern const VTable<1> ScreensaverValue_toggleTableData = {
    ScreensaverValue_toggleTableDataType,
    {
        SLOT(CScreensaverToggle::ToggleBody),  // 00
    },
};
