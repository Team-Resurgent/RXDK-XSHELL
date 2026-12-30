// The settings that are picked from a list, and the date and time.
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "strings.h"
#include "startup.h"
#include "config.h"
#include "value_popups.h"
#include "dialogs.h"
#include "program_list.h"
#include "saved_settings.h"
#include "variables.h"
#include "tables.h"
#include "vtables.h"
#include "descriptions.h"
#include "typeinfo.h"

static const wchar_t* SavedLanguage() { return reinterpret_cast<const wchar_t*>(g_settings); }

// Restarting the console: the program list stops looking for titles first.
extern "C" char g_programList[];

extern "C" void PrepareToLeave();
extern "C" void PrepareToLeave()
{
    reinterpret_cast<CLaunchMenu*>(g_programList)->StopScanning();
    // What the original does here through the processor block: tell whatever
    // has hooked shutting down.
    char* block;
    __asm__("movl %%fs:0x20, %0" : "=r"(block));
    void** hook = *reinterpret_cast<void***>(block + 0x250);
    if (hook)
        reinterpret_cast<void(__stdcall*)(int, int)>(hook[5])(2, 0);
}

[[noreturn]] static void Restart(int routine)
{
    PrepareToLeave();
    HalReturnToFirmware(static_cast<FIRMWARE_REENTRY>(routine));
}

// A control made from a description, cast to what the setting drives. Its
// pop-up handler is at 0x64.
static void MakeControl(const void* description, char* type, void*& control)
{
    CCommonControl* made;
    if (CreateControl(g_controlContext, description, &made) >= 0)
        control = DynamicCast(made, 0, CCommonControl_type, type, FALSE);
}

static CPopupHandler* HandlerOf(void* control)
{
    return control ? reinterpret_cast<CPopupHandler*>(static_cast<char*>(control) + 0x64)
                   : nullptr;
}

// A setting picked from a list of string identifiers.
class CEnumValueItem : public CValueItem {
public:
    virtual void* Destroy(unsigned flags);  // 9
    virtual bool Set(DWORD id);             // 10
    virtual DWORD Get();                    // 11

    CEnumValueItem* Construct(const void* description);
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    CPopupHandler* HandlerBody();

    const void* m_description;  // 24
    void* m_control;            // 28
};

static_assert(sizeof(CEnumValueItem) == 0x2c);

CEnumValueItem* CEnumValueItem::Construct(const void* description)
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = EnumValue_table;
    m_description = description;
    m_control = nullptr;
    return this;
}

void CEnumValueItem::Destruct()
{
    *reinterpret_cast<void* const**>(this) = EnumValue_table;
    if (m_control)
        static_cast<CCommonControl*>(m_control)->Destroy(1);
    DestroyListeners(&m_allocator);
}

void* CEnumValueItem::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

bool CEnumValueItem::FormatBody(wchar_t* text, DWORD* count)
{
    const DWORD size = *count;
    wcsncpy(text, LocalisedString(Get()), size);
    text[size - 1] = 0;
    *count = wcslen(text);
    return true;
}

bool CEnumValueItem::SetTextBody(const wchar_t*) { return false; }

CPopupHandler* CEnumValueItem::HandlerBody()
{
    if (!m_control)
        MakeControl(m_description, CEnumEditControl_type, m_control);
    if (m_control)
        static_cast<CEnumEditControl*>(m_control)->Attach(
            reinterpret_cast<CChoiceValue*>(this));
    return HandlerOf(m_control);
}

// -- CTimeZoneValue

class CTimeZoneValue : public CEnumValueItem {
public:
    CTimeZoneValue* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool ResetBody();
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CTimeZoneValue* CTimeZoneValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = TimeZoneValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = TimeZoneValue_table;
    Register(0x83, 0xbf, 0x3c8d, 0x36ca);
    return this;
}

void* CTimeZoneValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CTimeZoneValue::StateBody() { return 0; }

// Back to the usual zone for the game region.
bool CTimeZoneValue::ResetBody()
{
    const DWORD region = g_config.GameRegion();
    return Set(region == 2 ? 0x274c : region == 4 ? 0x2729 : 0x271b);
}

bool CTimeZoneValue::SetBody(DWORD id)
{
    if (g_config.SetTimeZone(id) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CTimeZoneValue::GetBody() { return g_config.TimeZone()->id; }

// -- CUseDaylightSavings

class CUseDaylightSavings : public CEnumValueItem {
public:
    CUseDaylightSavings* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool ResetBody();
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CUseDaylightSavings* CUseDaylightSavings::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = UseDaylightSavings_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = UseDaylightSavings_table;
    Register(0x84, 0x1004, 0x3c8e, 0x36cb);
    return this;
}

void* CUseDaylightSavings::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CUseDaylightSavings::StateBody() { return 0; }

bool CUseDaylightSavings::ResetBody() { return Set(0x1005); }

bool CUseDaylightSavings::SetBody(DWORD id)
{
    DWORD flags = g_config.MiscFlags();
    if (id == 0x1005)
        flags &= ~2u;
    else if (id == 0x1006)
        flags |= 2;
    else
        return false;
    if (g_config.SetMiscFlags(flags) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CUseDaylightSavings::GetBody() { return (g_config.MiscFlags() & 2) ? 0x1006 : 0x1005; }

// -- CAutoLogonValue

class CAutoLogonValue : public CEnumValueItem {
public:
    CAutoLogonValue* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CAutoLogonValue* CAutoLogonValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = AutoLogonValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = AutoLogonValue_table;
    Register(0x85, 0x1036, 0x3c8f, 0x36cc);
    return this;
}

void* CAutoLogonValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CAutoLogonValue::StateBody() { return 0; }

bool CAutoLogonValue::SetBody(DWORD id)
{
    DWORD flags = g_config.MiscFlags();
    if (id == 0x1037)
        flags &= ~4u;
    else if (id == 0x1038)
        flags |= 4;
    else
        return false;
    if (g_config.SetMiscFlags(flags) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CAutoLogonValue::GetBody() { return (g_config.MiscFlags() & 4) ? 0x1038 : 0x1037; }

// -- CLanguageValue

class CLanguageValue : public CEnumValueItem {
public:
    CLanguageValue* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool ResetBody();
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CLanguageValue* CLanguageValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = LanguageValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = LanguageValue_table;
    Register(0x86, 0xc0, 0x3c90, 0x36ce);
    return this;
}

void* CLanguageValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CLanguageValue::StateBody() { return 0; }

bool CLanguageValue::FormatBody(wchar_t* text, DWORD* count)
{
    const DWORD language = g_config.Language();
    DWORD name = 0x1077;
    for (int i = 0; i < 9; i++) {
        if (g_languages[i].language == language) {
            name = g_languages[i].stringId;
            break;
        }
    }
    const DWORD size = *count;
    _snwprintf(text, size - 1, LocalisedString(name), language);
    text[size - 1] = 0;
    *count = wcslen(text);
    return true;
}

bool CLanguageValue::ResetBody() { return Set(1); }

// 10 picks a language code that no title has a translation for.
bool CLanguageValue::SetBody(DWORD id)
{
    if (id == 10) {
        if (!g_randomSeeded) {
            g_randomSeeded = true;
            srand(time(nullptr));
        }
        id = rand() % 0x7ff6 + 10;
    }
    if (g_config.SetLanguage(id) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CLanguageValue::GetBody() { return g_config.Language(); }

// -- CLauncherLanguageValue

class CLauncherLanguageValue : public CEnumValueItem {
public:
    CLauncherLanguageValue* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool ResetBody();
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CLauncherLanguageValue* CLauncherLanguageValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = LauncherLanguageValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = LauncherLanguageValue_table;
    Register(0x87, 0xc1, 0x3c91, 0x36cf);
    return this;
}

void* CLauncherLanguageValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CLauncherLanguageValue::StateBody() { return 0; }

bool CLauncherLanguageValue::FormatBody(wchar_t* text, DWORD* count)
{
    const DWORD size = *count;
    wcsncpy(text, SavedLanguage(), size);
    text[size - 1] = 0;
    *count = wcslen(text);
    return true;
}

bool CLauncherLanguageValue::ResetBody()
{
    AsSavedSettings(g_settings)->SetLanguage(L"English");
    NotifyChanged();
    return true;
}

bool CLauncherLanguageValue::SetBody(DWORD id)
{
    AsSavedSettings(g_settings)->SetLanguage(LocalisedString(id));
    NotifyChanged();
    return true;
}

// The languages are saved by name.
DWORD CLauncherLanguageValue::GetBody()
{
    for (DWORD id = 0x1086; id <= 0x1087; id++) {
        if (!wcscmp(SavedLanguage(), LocalisedString(id)))
            return id;
    }
    return 0;
}

// -- CLauncherViewValue

class CLauncherViewValue : public CEnumValueItem {
public:
    CLauncherViewValue* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CLauncherViewValue* CLauncherViewValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = LauncherViewValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = LauncherViewValue_table;
    Register(0x88, 0x1091, 0x1094, 0x1095);
    return this;
}

void* CLauncherViewValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CLauncherViewValue::StateBody() { return 0; }

bool CLauncherViewValue::FormatBody(wchar_t* text, DWORD* count)
{
    const wchar_t* name = LocalisedString(Get());
    const DWORD size = *count;
    _snwprintf(text, size, name);
    text[size - 1] = 0;
    *count = wcslen(text);
    return true;
}

bool CLauncherViewValue::SetBody(DWORD id)
{
    AsSavedSettings(g_settings)->SetNoIconView(id == 0x1093);
    NotifyChanged();
    return true;
}

DWORD CLauncherViewValue::GetBody() { return SavedBlock()->noIconView ? 0x1093 : 0x1092; }

// -- CGameRegionValue

class CGameRegionValue : public CEnumValueItem {
public:
    CGameRegionValue* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CGameRegionValue* CGameRegionValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = GameRegionValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = GameRegionValue_table;
    Register(0x89, 0xc2, 0x3c92, 0x36d0);
    return this;
}

void* CGameRegionValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CGameRegionValue::StateBody() { return 0; }

bool CGameRegionValue::FormatBody(wchar_t* text, DWORD* count)
{
    const DWORD region = g_config.GameRegion();
    const DWORD name = region == 1   ? 0x10ce
                       : region == 2 ? 0x10d0
                       : region == 4 ? 0x10d1
                                     : 0x10cd;
    const DWORD size = *count;
    _snwprintf(text, size, LocalisedString(name), region);
    text[size - 1] = 0;
    *count = wcslen(text);
    return true;
}

// A new region takes effect by restarting the console.
bool CGameRegionValue::SetBody(DWORD id)
{
    if (id == g_config.GameRegion())
        return true;
    if (g_config.SetGameRegion(id) < 0)
        return false;
    Restart(1);
}

DWORD CGameRegionValue::GetBody() { return g_config.GameRegion(); }

// -- CAvRegionValue

class CAvRegionValue : public CEnumValueItem {
public:
    CAvRegionValue* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CAvRegionValue* CAvRegionValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = AvRegionValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = AvRegionValue_table;
    Register(0x8a, 0xc3, 0x3c93, 0x36d1);
    return this;
}

void* CAvRegionValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CAvRegionValue::StateBody() { return 0; }

bool CAvRegionValue::SetBody(DWORD id)
{
    const DWORD region = id == 0x1100 ? 0x400100 : id == 0x1101 ? 0x400200
                         : id == 0x1102 ? 0x800300 : 0;
    if (g_config.SetAvRegion(region) < 0)
        return false;
    if (ResetDisplay(640, 480, 0) < 0)
        Restart(2);
    NotifyChanged();
    return true;
}

DWORD CAvRegionValue::GetBody()
{
    switch (g_config.AvRegion()) {
    case 0x400100:
        return 0x1100;
    case 0x400200:
        return 0x1101;
    case 0x800300:
        return 0x1102;
    }
    return 0x10ff;
}

// -- CScreenFormatValue

class CScreenFormatValue : public CEnumValueItem {
public:
    CScreenFormatValue* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CScreenFormatValue* CScreenFormatValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = ScreenFormatValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = ScreenFormatValue_table;
    Register(0x96, 0x110b, 0x3c96, 0x3ca0);
    return this;
}

void* CScreenFormatValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CScreenFormatValue::StateBody() { return 0; }

bool CScreenFormatValue::SetBody(DWORD id)
{
    const HRESULT hr = id == 0x1111   ? g_config.SetWidescreen(1)
                       : id == 0x1112 ? g_config.SetLetterbox(1)
                                      : g_config.SetLetterbox(0);
    if (hr < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CScreenFormatValue::GetBody()
{
    const DWORD flags = g_config.VideoFlags() & 0x110000;
    return flags == 0x10000 ? 0x1112 : flags == 0x100000 ? 0x1111 : 0x1110;
}

// -- CEnable480PValue

class CEnable480PValue : public CEnumValueItem {
public:
    CEnable480PValue* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CEnable480PValue* CEnable480PValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = Enable480PValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = Enable480PValue_table;
    Register(0x97, 0x110c, 0x3c97, 0x3ca1);
    return this;
}

void* CEnable480PValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CEnable480PValue::StateBody() { return 0; }

bool CEnable480PValue::SetBody(DWORD id)
{
    if (g_config.Set480p(id == 0x1114) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CEnable480PValue::GetBody() { return g_config.Has480p() ? 0x1114 : 0x1115; }

// -- CEnable720PValue

class CEnable720PValue : public CEnumValueItem {
public:
    CEnable720PValue* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CEnable720PValue* CEnable720PValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = Enable720PValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = Enable720PValue_table;
    Register(0x98, 0x110d, 0x3c98, 0x3ca2);
    return this;
}

void* CEnable720PValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CEnable720PValue::StateBody() { return 0; }

bool CEnable720PValue::SetBody(DWORD id)
{
    if (g_config.Set720p(id == 0x1114) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CEnable720PValue::GetBody() { return g_config.Has720p() ? 0x1114 : 0x1115; }

// -- CEnable1080IValue

class CEnable1080IValue : public CEnumValueItem {
public:
    CEnable1080IValue* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CEnable1080IValue* CEnable1080IValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = Enable1080IValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = Enable1080IValue_table;
    Register(0x99, 0x110e, 0x3c99, 0x3ca3);
    return this;
}

void* CEnable1080IValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CEnable1080IValue::StateBody() { return 0; }

bool CEnable1080IValue::SetBody(DWORD id)
{
    if (g_config.Set1080i(id == 0x1114) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CEnable1080IValue::GetBody() { return g_config.Has1080i() ? 0x1114 : 0x1115; }

// -- CEnablePAL60Value

class CEnablePAL60Value : public CEnumValueItem {
public:
    CEnablePAL60Value* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CEnablePAL60Value* CEnablePAL60Value::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = EnablePAL60Value_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = EnablePAL60Value_table;
    Register(0x9a, 0x110f, 0x3c9a, 0x3ca4);
    return this;
}

void* CEnablePAL60Value::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CEnablePAL60Value::StateBody() { return 0; }

bool CEnablePAL60Value::SetBody(DWORD id)
{
    if (g_config.SetPal60(id == 0x1116) < 0)
        return false;
    if (g_config.AvRegion() == 0x800300 && ResetDisplay(640, 480, 0) < 0)
        Restart(2);
    NotifyChanged();
    return true;
}

DWORD CEnablePAL60Value::GetBody() { return g_config.HasPal60() ? 0x1116 : 0x1117; }

// -- CSpeakersValue

class CSpeakersValue : public CEnumValueItem {
public:
    CSpeakersValue* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CSpeakersValue* CSpeakersValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = SpeakersValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = SpeakersValue_table;
    Register(0x8c, 0x111c, 0x3caa, 0x3cb4);
    return this;
}

void* CSpeakersValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CSpeakersValue::StateBody() { return 0; }

bool CSpeakersValue::SetBody(DWORD id)
{
    DWORD flags = g_config.AudioFlags() & ~3u;
    if (id == 0x111e)
        flags |= 1;
    else if (id == 0x1120)
        flags |= 2;
    if (g_config.SetAudioFlags(flags) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CSpeakersValue::GetBody()
{
    const DWORD mode = g_config.AudioFlags() & 3;
    return mode == 1 ? 0x111e : mode == 2 ? 0x1120 : 0x111f;
}

// -- CEnableDolbyDigitalValue

class CEnableDolbyDigitalValue : public CEnumValueItem {
public:
    CEnableDolbyDigitalValue* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CEnableDolbyDigitalValue* CEnableDolbyDigitalValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = EnableDolbyDigitalValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = EnableDolbyDigitalValue_table;
    Register(0x8d, 0x1121, 0x3cb5, 0x3cb5);
    return this;
}

void* CEnableDolbyDigitalValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CEnableDolbyDigitalValue::StateBody() { return 0; }

bool CEnableDolbyDigitalValue::SetBody(DWORD id)
{
    if (g_config.SetDolby(id == 0x1114) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CEnableDolbyDigitalValue::GetBody() { return g_config.HasDolby() ? 0x1114 : 0x1115; }

// -- CEnableDTSValue

class CEnableDTSValue : public CEnumValueItem {
public:
    CEnableDTSValue* Construct();
    void* DeletingDestructor(unsigned flags);
    DWORD StateBody();
    bool SetBody(DWORD id);
    DWORD GetBody();
};

CEnableDTSValue* CEnableDTSValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_description = EnableDTSValue_description;
    m_control = nullptr;
    *reinterpret_cast<void* const**>(this) = EnableDTSValue_table;
    Register(0x8e, 0x1122, 0x3cb6, 0x3cb6);
    return this;
}

void* CEnableDTSValue::DeletingDestructor(unsigned flags) { return CEnumValueItem::DeletingDestructor(flags); }
DWORD CEnableDTSValue::StateBody() { return 0; }

bool CEnableDTSValue::SetBody(DWORD id)
{
    if (g_config.SetDts(id == 0x1114) < 0)
        return false;
    NotifyChanged();
    return true;
}

DWORD CEnableDTSValue::GetBody() { return g_config.HasDts() ? 0x1114 : 0x1115; }

extern "C" void __stdcall SetSystemClock(const SYSTEMTIME* time);

CDateTimeValue* CDateTimeValue::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = DateTimeValue_table;
    m_hour24 = false;
    m_dayFirst = false;
    m_dateSeparator = nullptr;
    m_yearFirst = false;
    m_known = true;
    m_control = nullptr;
    Register(0x82, 0xbe, 0x3c8c, 0x36c9);
    m_hour24 = *LocalisedString(0xc80) == L'Y';
    m_dayFirst = *LocalisedString(0xc81) == L'Y';
    m_dateSeparator = LocalisedString(0xc82);
    m_yearFirst = *LocalisedString(0xc83) == L'Y';
    m_yearMark = LocalisedString(0xc84);
    m_dayMark = LocalisedString(0xc85);
    return this;
}

void CDateTimeValue::Destruct()
{
    *reinterpret_cast<void* const**>(this) = DateTimeValue_table;
    if (m_control)
        static_cast<CCommonControl*>(m_control)->Destroy(1);
    DestroyListeners(&m_allocator);
}

void* CDateTimeValue::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

bool CDateTimeValue::GetTime(SYSTEMTIME* time)
{
    GetLocalTime(time);
    return m_known;
}

bool CDateTimeValue::SetTime(const SYSTEMTIME* time)
{
    SetSystemClock(time);
    m_known = true;
    NotifyChanged();
    return true;
}

bool CDateTimeValue::FormatTime(const SYSTEMTIME* time, wchar_t* text, DWORD* count,
                                bool longForm)
{
    const DWORD size = *count - 1;
    text[size] = 0;
    int hour = time->wHour;
    const wchar_t* meridiem = g_noMeridiem;
    if (!m_hour24) {
        if (hour >= 12) {
            meridiem = LocalisedString(0xc26);
            hour -= 12;
        } else {
            meridiem = LocalisedString(0xc27);
        }
        if (hour == 0)
            hour = 12;
    }
    int written;
    if (longForm) {
        const wchar_t* month = LocalisedString(0xc4d + time->wMonth);
        const wchar_t* weekday = LocalisedString(0xc3a + time->wDayOfWeek);
        if (m_yearFirst)
            written = _snwprintf(text, size, g_longYearFirstFormat, time->wYear, m_yearMark, month,
                      time->wDay, m_dayMark, weekday, hour, time->wMinute, meridiem);
        else
            written = _snwprintf(text, size, g_longDateFormat, weekday, month, time->wDay, time->wYear,
                      hour, time->wMinute, meridiem);
    } else if (m_yearFirst) {
        written = _snwprintf(text, size, g_dateFormat, time->wYear, m_dateSeparator, time->wMonth,
                  m_dateSeparator, time->wDay, hour, time->wMinute, meridiem);
    } else {
        const int first = m_dayFirst ? time->wDay : time->wMonth;
        const int second = m_dayFirst ? time->wMonth : time->wDay;
        written = _snwprintf(text, size, g_dateFormat, first, m_dateSeparator, second, m_dateSeparator,
                  time->wYear, hour, time->wMinute, meridiem);
    }
    *count = written;
    return true;
}

bool CDateTimeValue::FormatBody(wchar_t* text, DWORD* count)
{
    SYSTEMTIME now;
    if (!GetTime(&now)) {
        *text = 0;
        return false;
    }
    return FormatTime(&now, text, count, false);
}

bool CDateTimeValue::SetTextBody(const wchar_t*) { return false; }
DWORD CDateTimeValue::StateBody() { return 0; }

bool CDateTimeValue::ResetBody()
{
    m_known = false;
    return true;
}

CPopupHandler* CDateTimeValue::HandlerBody()
{
    if (!m_control)
        MakeControl(m_yearFirst ? g_yearFirstControlDescription : g_dateControlDescription,
                    CDateTimeControl_type, m_control);
    if (m_control)
        static_cast<CDateTimeControl*>(m_control)->Attach(this);
    return HandlerOf(m_control);
}

// Makes the system, video and audio settings.
static CValueItem* g_systemSettings[17];

static_assert(sizeof(CDateTimeValue) == 0x40);
static_assert(sizeof(CTimeZoneValue) == 0x2C);
static_assert(sizeof(CUseDaylightSavings) == 0x2C);
static_assert(sizeof(CAutoLogonValue) == 0x2C);
static_assert(sizeof(CLanguageValue) == 0x2C);
static_assert(sizeof(CLauncherLanguageValue) == 0x2C);
static_assert(sizeof(CLauncherViewValue) == 0x2C);
static_assert(sizeof(CGameRegionValue) == 0x2C);
static_assert(sizeof(CAvRegionValue) == 0x2C);
static_assert(sizeof(CScreenFormatValue) == 0x2C);
static_assert(sizeof(CEnable480PValue) == 0x2C);
static_assert(sizeof(CEnable720PValue) == 0x2C);
static_assert(sizeof(CEnable1080IValue) == 0x2C);
static_assert(sizeof(CEnablePAL60Value) == 0x2C);
static_assert(sizeof(CSpeakersValue) == 0x2C);
static_assert(sizeof(CEnableDolbyDigitalValue) == 0x2C);
static_assert(sizeof(CEnableDTSValue) == 0x2C);

namespace {

template <class Setting> Setting* MakeSetting()
{
    void* memory = xs_new(sizeof(Setting));
    return memory ? static_cast<Setting*>(memory)->Construct() : nullptr;
}

}  // namespace

extern "C" void RegisterSettings();
extern "C" void RegisterSettings()
{
    g_systemSettings[0] = MakeSetting<CDateTimeValue>();
    g_systemSettings[1] = MakeSetting<CTimeZoneValue>();
    g_systemSettings[2] = MakeSetting<CUseDaylightSavings>();
    g_systemSettings[3] = MakeSetting<CAutoLogonValue>();
    g_systemSettings[4] = MakeSetting<CLanguageValue>();
    g_systemSettings[5] = MakeSetting<CLauncherLanguageValue>();
    g_systemSettings[6] = MakeSetting<CLauncherViewValue>();
    g_systemSettings[7] = MakeSetting<CGameRegionValue>();
    g_systemSettings[8] = MakeSetting<CAvRegionValue>();
    g_systemSettings[9] = MakeSetting<CScreenFormatValue>();
    g_systemSettings[10] = MakeSetting<CEnable480PValue>();
    g_systemSettings[11] = MakeSetting<CEnable720PValue>();
    g_systemSettings[12] = MakeSetting<CEnable1080IValue>();
    g_systemSettings[13] = MakeSetting<CEnablePAL60Value>();
    g_systemSettings[14] = MakeSetting<CSpeakersValue>();
    g_systemSettings[15] = MakeSetting<CEnableDolbyDigitalValue>();
    g_systemSettings[16] = MakeSetting<CEnableDTSValue>();
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char AutoLogonValue_tableDataType[];
extern "C" const char AvRegionValue_tableDataType[];
extern "C" const char DateTimeValue_tableDataType[];
extern "C" const char Enable1080IValue_tableDataType[];
extern "C" const char Enable480PValue_tableDataType[];
extern "C" const char Enable720PValue_tableDataType[];
extern "C" const char EnableDTSValue_tableDataType[];
extern "C" const char EnableDolbyDigitalValue_tableDataType[];
extern "C" const char EnablePAL60Value_tableDataType[];
extern "C" const char EnumValue_tableDataType[];
extern "C" const char GameRegionValue_tableDataType[];
extern "C" const char LanguageValue_tableDataType[];
extern "C" const char LauncherLanguageValue_tableDataType[];
extern "C" const char LauncherViewValue_tableDataType[];
extern "C" const char ScreenFormatValue_tableDataType[];
extern "C" const char SpeakersValue_tableDataType[];
extern "C" const char TimeZoneValue_tableDataType[];
extern "C" const char UseDaylightSavings_tableDataType[];

SEEN(&CValueItem::CaptionBody);
SEEN(&CValueItem::CheckTextBody);
SEEN(&CValueItem::ResetBody);
SEEN(&CValueItem::ShowHelpBody);
SEEN(&CValueItem::TitleBody);

// 0007bae4
const VTable<12> EnumValue_tableData = {
    EnumValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CEnumValueItem::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        PLAIN_SLOT(PureCall),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CEnumValueItem::DeletingDestructor),  // 09
        PLAIN_SLOT(PureCall),  // 10
        PLAIN_SLOT(PureCall),  // 11
    },
};

// 0007c6dc
const VTable<10> DateTimeValue_tableData = {
    DateTimeValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CDateTimeValue::FormatBody),  // 03
        SLOT(CDateTimeValue::SetTextBody),  // 04
        SLOT(CDateTimeValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CDateTimeValue::ResetBody),  // 07
        SLOT(CDateTimeValue::HandlerBody),  // 08
        SLOT(CDateTimeValue::DeletingDestructor),  // 09
    },
};

// 0007c710
const VTable<12> TimeZoneValue_tableData = {
    TimeZoneValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CEnumValueItem::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CTimeZoneValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CTimeZoneValue::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CTimeZoneValue::DeletingDestructor),  // 09
        SLOT(CTimeZoneValue::SetBody),  // 10
        SLOT(CTimeZoneValue::GetBody),  // 11
    },
};

// 0007c750
const VTable<12> UseDaylightSavings_tableData = {
    UseDaylightSavings_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CEnumValueItem::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CUseDaylightSavings::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CUseDaylightSavings::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CUseDaylightSavings::DeletingDestructor),  // 09
        SLOT(CUseDaylightSavings::SetBody),  // 10
        SLOT(CUseDaylightSavings::GetBody),  // 11
    },
};

// 0007c790
const VTable<12> AutoLogonValue_tableData = {
    AutoLogonValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CEnumValueItem::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CAutoLogonValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CAutoLogonValue::DeletingDestructor),  // 09
        SLOT(CAutoLogonValue::SetBody),  // 10
        SLOT(CAutoLogonValue::GetBody),  // 11
    },
};

// 0007c7d0
const VTable<12> LanguageValue_tableData = {
    LanguageValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CLanguageValue::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CLanguageValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CLanguageValue::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CLanguageValue::DeletingDestructor),  // 09
        SLOT(CLanguageValue::SetBody),  // 10
        SLOT(CLanguageValue::GetBody),  // 11
    },
};

// 0007c810
const VTable<12> LauncherLanguageValue_tableData = {
    LauncherLanguageValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CLauncherLanguageValue::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CLauncherLanguageValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CLauncherLanguageValue::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CLauncherLanguageValue::DeletingDestructor),  // 09
        SLOT(CLauncherLanguageValue::SetBody),  // 10
        SLOT(CLauncherLanguageValue::GetBody),  // 11
    },
};

// 0007c850
const VTable<12> LauncherViewValue_tableData = {
    LauncherViewValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CLauncherViewValue::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CLauncherViewValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CLauncherViewValue::DeletingDestructor),  // 09
        SLOT(CLauncherViewValue::SetBody),  // 10
        SLOT(CLauncherViewValue::GetBody),  // 11
    },
};

// 0007c890
const VTable<12> GameRegionValue_tableData = {
    GameRegionValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CGameRegionValue::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CGameRegionValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CGameRegionValue::DeletingDestructor),  // 09
        SLOT(CGameRegionValue::SetBody),  // 10
        SLOT(CGameRegionValue::GetBody),  // 11
    },
};

// 0007c8d0
const VTable<12> AvRegionValue_tableData = {
    AvRegionValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CEnumValueItem::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CAvRegionValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CAvRegionValue::DeletingDestructor),  // 09
        SLOT(CAvRegionValue::SetBody),  // 10
        SLOT(CAvRegionValue::GetBody),  // 11
    },
};

// 0007c910
const VTable<12> ScreenFormatValue_tableData = {
    ScreenFormatValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CEnumValueItem::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CScreenFormatValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CScreenFormatValue::DeletingDestructor),  // 09
        SLOT(CScreenFormatValue::SetBody),  // 10
        SLOT(CScreenFormatValue::GetBody),  // 11
    },
};

// 0007c950
const VTable<12> Enable480PValue_tableData = {
    Enable480PValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CEnumValueItem::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CEnable480PValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CEnable480PValue::DeletingDestructor),  // 09
        SLOT(CEnable480PValue::SetBody),  // 10
        SLOT(CEnable480PValue::GetBody),  // 11
    },
};

// 0007c990
const VTable<12> Enable720PValue_tableData = {
    Enable720PValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CEnumValueItem::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CEnable720PValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CEnable720PValue::DeletingDestructor),  // 09
        SLOT(CEnable720PValue::SetBody),  // 10
        SLOT(CEnable720PValue::GetBody),  // 11
    },
};

// 0007c9d0
const VTable<12> Enable1080IValue_tableData = {
    Enable1080IValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CEnumValueItem::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CEnable1080IValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CEnable1080IValue::DeletingDestructor),  // 09
        SLOT(CEnable1080IValue::SetBody),  // 10
        SLOT(CEnable1080IValue::GetBody),  // 11
    },
};

// 0007ca10
const VTable<12> EnablePAL60Value_tableData = {
    EnablePAL60Value_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CEnumValueItem::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CEnablePAL60Value::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CEnablePAL60Value::DeletingDestructor),  // 09
        SLOT(CEnablePAL60Value::SetBody),  // 10
        SLOT(CEnablePAL60Value::GetBody),  // 11
    },
};

// 0007ca50
const VTable<12> SpeakersValue_tableData = {
    SpeakersValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CEnumValueItem::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CSpeakersValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CSpeakersValue::DeletingDestructor),  // 09
        SLOT(CSpeakersValue::SetBody),  // 10
        SLOT(CSpeakersValue::GetBody),  // 11
    },
};

// 0007ca90
const VTable<12> EnableDolbyDigitalValue_tableData = {
    EnableDolbyDigitalValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CEnumValueItem::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CEnableDolbyDigitalValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CEnableDolbyDigitalValue::DeletingDestructor),  // 09
        SLOT(CEnableDolbyDigitalValue::SetBody),  // 10
        SLOT(CEnableDolbyDigitalValue::GetBody),  // 11
    },
};

// 0007cad0
const VTable<12> EnableDTSValue_tableData = {
    EnableDTSValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CEnumValueItem::FormatBody),  // 03
        SLOT(CEnumValueItem::SetTextBody),  // 04
        SLOT(CEnableDTSValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CEnumValueItem::HandlerBody),  // 08
        SLOT(CEnableDTSValue::DeletingDestructor),  // 09
        SLOT(CEnableDTSValue::SetBody),  // 10
        SLOT(CEnableDTSValue::GetBody),  // 11
    },
};
