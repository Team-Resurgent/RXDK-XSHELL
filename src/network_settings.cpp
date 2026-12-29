// The network settings: the game configuration (the console's own) and the
// debug one. Each is a mode that A flips, or a value typed on the keyboard.
#include <string.h>
#include <wchar.h>

#include "config.h"
#include "keyboard.h"
#include "settings.h"
#include "variables.h"
#include "vtables.h"

// Start the network again with what has been saved.
extern "C" void ReloadNetwork();
extern "C" void ReloadDebugNetwork();

static CPopupHandler* Keyboard(CValueItem* setting, DWORD keys)
{
    CVirtualKeyboard* keyboard = g_keyboard;
    if (!keyboard)
        return nullptr;
    keyboard->SetKeys(keys);
    keyboard->SetSetting(setting);
    keyboard->m_fresh = true;
    return keyboard->Handler();
}

static bool Copy(const wchar_t* from, wchar_t* text, DWORD* count)
{
    wcsncpy(text, from, *count);
    *count = wcslen(from);
    return true;
}

static bool Empty(wchar_t* text, DWORD* count)
{
    *text = 0;
    *count = 0;
    return true;
}

// -- CDebugMachineName

class CDebugMachineName : public CValueItem {
public:
    CDebugMachineName* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
    bool ResetBody();
};

CDebugMachineName* CDebugMachineName::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = DebugMachineName_table;
    Register(0x65, 0xfa1, 0x3e81, 0x3a98);
    return this;
}

bool CDebugMachineName::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetDebugName(text, count);
}

bool CDebugMachineName::SetTextBody(const wchar_t* text)
{
    if (g_config.SetDebugName(text) < 0)
        return false;
    ReloadDebugNetwork();
    return true;
}

DWORD CDebugMachineName::StateBody() { return 0; }
CPopupHandler* CDebugMachineName::HandlerBody() { return Keyboard(this, 0xbf); }
bool CDebugMachineName::ResetBody() { return SetText(L""); }

// -- CDebugIpConfig

class CDebugIpConfig : public CValueItem {
public:
    CDebugIpConfig* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();

    void* const* m_toggle;  // 24  its CToggleableValue base
};

// The toggle's slot, entered with the address of that base.
struct DebugIpConfigToggle {
    bool ToggleBody(int button);
};

CDebugIpConfig* CDebugIpConfig::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_toggle = DebugIpConfig_toggleTable;
    *reinterpret_cast<void* const**>(this) = DebugIpConfig_table;
    Register(0x66, 0xfa2, 0x0, 0x3a99);
    return this;
}

bool CDebugIpConfig::FormatBody(wchar_t* text, DWORD* count)
{
    return Copy(LocalisedString(g_config.IsDebugIpAutomatic() ? 0xfda : 0xfdb), text, count);
}

bool CDebugIpConfig::SetTextBody(const wchar_t*) { return false; }
DWORD CDebugIpConfig::StateBody() { return 0; }
CPopupHandler* CDebugIpConfig::HandlerBody() { return nullptr; }

bool DebugIpConfigToggle::ToggleBody(int button)
{
    if (button != 0 && button != 10)
        return false;
    g_config.SetDebugIpAutomatic(!g_config.IsDebugIpAutomatic());
    ReloadDebugNetwork();
    return true;
}

// -- CDebugIpAddress

class CDebugIpAddress : public CValueItem {
public:
    CDebugIpAddress* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CDebugIpAddress* CDebugIpAddress::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = DebugIpAddress_table;
    Register(0x67, 0xfa3, 0x3e82, 0x3a9a);
    return this;
}

bool CDebugIpAddress::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetDebugIp(text, count);
}

bool CDebugIpAddress::SetTextBody(const wchar_t* text)
{
    if (g_config.SetDebugIp(text) < 0)
        return false;
    ReloadDebugNetwork();
    return true;
}

DWORD CDebugIpAddress::StateBody() { return g_config.IsDebugIpAutomatic(); }
CPopupHandler* CDebugIpAddress::HandlerBody() { return Keyboard(this, 6); }

// -- CDebugSubnetMask

class CDebugSubnetMask : public CValueItem {
public:
    CDebugSubnetMask* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CDebugSubnetMask* CDebugSubnetMask::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = DebugSubnetMask_table;
    Register(0x68, 0xfa4, 0x3e83, 0x3a9b);
    return this;
}

bool CDebugSubnetMask::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetDebugSubnet(text, count);
}

bool CDebugSubnetMask::SetTextBody(const wchar_t* text)
{
    if (g_config.SetDebugSubnet(text) < 0)
        return false;
    ReloadDebugNetwork();
    return true;
}

DWORD CDebugSubnetMask::StateBody() { return g_config.IsDebugIpAutomatic(); }
CPopupHandler* CDebugSubnetMask::HandlerBody() { return Keyboard(this, 6); }

// -- CDebugGateway

class CDebugGateway : public CValueItem {
public:
    CDebugGateway* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CDebugGateway* CDebugGateway::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = DebugGateway_table;
    Register(0x69, 0xfa5, 0x3e84, 0x3a9c);
    return this;
}

bool CDebugGateway::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetDebugGateway(text, count);
}

bool CDebugGateway::SetTextBody(const wchar_t* text)
{
    if (g_config.SetDebugGateway(text) < 0)
        return false;
    ReloadDebugNetwork();
    return true;
}

DWORD CDebugGateway::StateBody() { return g_config.IsDebugIpAutomatic(); }
CPopupHandler* CDebugGateway::HandlerBody() { return Keyboard(this, 6); }

// -- CDebugFactoryEA

class CDebugFactoryEA : public CValueItem {
public:
    CDebugFactoryEA* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CDebugFactoryEA* CDebugFactoryEA::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = DebugFactoryEA_table;
    Register(0x6a, 0xfa6, 0x0, 0x3a9d);
    return this;
}

bool CDebugFactoryEA::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetDebugMac(text, count);
}

bool CDebugFactoryEA::SetTextBody(const wchar_t*)
{
    return false;
}

DWORD CDebugFactoryEA::StateBody() { return 1; }
CPopupHandler* CDebugFactoryEA::HandlerBody() { return nullptr; }

// -- CTitleIpConfig

class CTitleIpConfig : public CValueItem {
public:
    CTitleIpConfig* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();

    void* const* m_toggle;  // 24  its CToggleableValue base
};

// The toggle's slot, entered with the address of that base.
struct TitleIpConfigToggle {
    bool ToggleBody(int button);
};

CTitleIpConfig* CTitleIpConfig::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_toggle = TitleIpConfig_toggleTable;
    *reinterpret_cast<void* const**>(this) = TitleIpConfig_table;
    Register(0x6c, 0xfd2, 0x0, 0x3aa2);
    return this;
}

bool CTitleIpConfig::FormatBody(wchar_t* text, DWORD* count)
{
    return Copy(LocalisedString(g_config.IsIpAutomatic() ? 0xfda : 0xfdb), text, count);
}

bool CTitleIpConfig::SetTextBody(const wchar_t*) { return false; }
DWORD CTitleIpConfig::StateBody() { return 0; }
CPopupHandler* CTitleIpConfig::HandlerBody() { return nullptr; }

bool TitleIpConfigToggle::ToggleBody(int button)
{
    if (button != 0 && button != 10)
        return false;
    g_config.SetIpAutomatic(!g_config.IsIpAutomatic());
    ReloadNetwork();
    return true;
}

// -- CTitleIpAddress

class CTitleIpAddress : public CValueItem {
public:
    CTitleIpAddress* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CTitleIpAddress* CTitleIpAddress::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitleIpAddress_table;
    Register(0x6d, 0xfd3, 0x3e85, 0x3aa3);
    return this;
}

bool CTitleIpAddress::FormatBody(wchar_t* text, DWORD* count)
{
    if (g_config.IsIpAutomatic()) {
        g_config.FormatAddress(g_configStatus.ip, text, count);
        return true;
    }
    return g_config.GetIp(text, count);
}

bool CTitleIpAddress::SetTextBody(const wchar_t* text)
{
    if (g_config.SetIp(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitleIpAddress::StateBody() { return g_config.IsIpAutomatic(); }
CPopupHandler* CTitleIpAddress::HandlerBody() { return Keyboard(this, 6); }

// -- CTitleSubnetMask

class CTitleSubnetMask : public CValueItem {
public:
    CTitleSubnetMask* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CTitleSubnetMask* CTitleSubnetMask::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitleSubnetMask_table;
    Register(0x6e, 0xfd4, 0x3e86, 0x3aa4);
    return this;
}

bool CTitleSubnetMask::FormatBody(wchar_t* text, DWORD* count)
{
    if (g_config.IsIpAutomatic()) {
        g_config.FormatAddress(g_configStatus.subnetMask, text, count);
        return true;
    }
    return g_config.GetSubnet(text, count);
}

bool CTitleSubnetMask::SetTextBody(const wchar_t* text)
{
    if (g_config.SetSubnet(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitleSubnetMask::StateBody() { return g_config.IsIpAutomatic(); }
CPopupHandler* CTitleSubnetMask::HandlerBody() { return Keyboard(this, 6); }

// -- CTitleGateway

class CTitleGateway : public CValueItem {
public:
    CTitleGateway* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CTitleGateway* CTitleGateway::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitleGateway_table;
    Register(0x6f, 0xfd5, 0x3e87, 0x3aa5);
    return this;
}

bool CTitleGateway::FormatBody(wchar_t* text, DWORD* count)
{
    if (g_config.IsIpAutomatic()) {
        g_config.FormatAddress(g_configStatus.gateway, text, count);
        return true;
    }
    return g_config.GetGateway(text, count);
}

bool CTitleGateway::SetTextBody(const wchar_t* text)
{
    if (g_config.SetGateway(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitleGateway::StateBody() { return g_config.IsIpAutomatic(); }
CPopupHandler* CTitleGateway::HandlerBody() { return Keyboard(this, 6); }

// -- CTitleDNSConfig

class CTitleDNSConfig : public CValueItem {
public:
    CTitleDNSConfig* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();

    void* const* m_toggle;  // 24  its CToggleableValue base
};

// The toggle's slot, entered with the address of that base.
struct TitleDNSConfigToggle {
    bool ToggleBody(int button);
};

CTitleDNSConfig* CTitleDNSConfig::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_toggle = TitleDNSConfig_toggleTable;
    *reinterpret_cast<void* const**>(this) = TitleDNSConfig_table;
    Register(0x70, 0xfdc, 0x0, 0x3aac);
    return this;
}

bool CTitleDNSConfig::FormatBody(wchar_t* text, DWORD* count)
{
    return Copy(LocalisedString(g_config.IsDnsAutomatic() ? 0xfda : 0xfdb), text, count);
}

bool CTitleDNSConfig::SetTextBody(const wchar_t*) { return false; }
DWORD CTitleDNSConfig::StateBody() { return 0; }
CPopupHandler* CTitleDNSConfig::HandlerBody() { return nullptr; }

bool TitleDNSConfigToggle::ToggleBody(int button)
{
    if (button != 0 && button != 10)
        return false;
    g_config.SetDnsAutomatic(!g_config.IsDnsAutomatic());
    ReloadNetwork();
    return true;
}

// -- CTitlePrimaryDNS

class CTitlePrimaryDNS : public CValueItem {
public:
    CTitlePrimaryDNS* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CTitlePrimaryDNS* CTitlePrimaryDNS::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitlePrimaryDNS_table;
    Register(0x71, 0xfdd, 0x3e88, 0x3aad);
    return this;
}

bool CTitlePrimaryDNS::FormatBody(wchar_t* text, DWORD* count)
{
    if (g_config.IsDnsAutomatic()) {
        g_config.FormatAddress(g_configStatus.dns1, text, count);
        return true;
    }
    return g_config.GetDns1(text, count);
}

bool CTitlePrimaryDNS::SetTextBody(const wchar_t* text)
{
    if (g_config.SetDns1(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitlePrimaryDNS::StateBody() { return g_config.IsDnsAutomatic(); }
CPopupHandler* CTitlePrimaryDNS::HandlerBody() { return Keyboard(this, 6); }

// -- CTitleSecondaryDNS

class CTitleSecondaryDNS : public CValueItem {
public:
    CTitleSecondaryDNS* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CTitleSecondaryDNS* CTitleSecondaryDNS::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitleSecondaryDNS_table;
    Register(0x72, 0xfde, 0x3e89, 0x3aae);
    return this;
}

bool CTitleSecondaryDNS::FormatBody(wchar_t* text, DWORD* count)
{
    if (g_config.IsDnsAutomatic()) {
        g_config.FormatAddress(g_configStatus.dns2, text, count);
        return true;
    }
    return g_config.GetDns2(text, count);
}

bool CTitleSecondaryDNS::SetTextBody(const wchar_t* text)
{
    if (g_config.SetDns2(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitleSecondaryDNS::StateBody() { return g_config.IsDnsAutomatic(); }
CPopupHandler* CTitleSecondaryDNS::HandlerBody() { return Keyboard(this, 6); }

// -- CTitlePPPOEConfig

class CTitlePPPOEConfig : public CValueItem {
public:
    CTitlePPPOEConfig* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();

    void* const* m_toggle;  // 24  its CToggleableValue base
};

// The toggle's slot, entered with the address of that base.
struct TitlePPPOEConfigToggle {
    bool ToggleBody(int button);
};

CTitlePPPOEConfig* CTitlePPPOEConfig::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    m_toggle = TitlePPPOEConfig_toggleTable;
    *reinterpret_cast<void* const**>(this) = TitlePPPOEConfig_table;
    Register(0x73, 0xfe6, 0x0, 0x3ab6);
    return this;
}

bool CTitlePPPOEConfig::FormatBody(wchar_t* text, DWORD* count)
{
    return Copy(LocalisedString(g_config.IsPppoeEnabled() ? 0xfee : 0xfef), text, count);
}

bool CTitlePPPOEConfig::SetTextBody(const wchar_t*) { return true; }
DWORD CTitlePPPOEConfig::StateBody() { return 0; }
CPopupHandler* CTitlePPPOEConfig::HandlerBody() { return nullptr; }

bool TitlePPPOEConfigToggle::ToggleBody(int button)
{
    if (button != 0 && button != 10)
        return false;
    g_config.SetPppoeEnabled(!g_config.IsPppoeEnabled());
    ReloadNetwork();
    return true;
}

// -- CTitlePPPOEUserName

class CTitlePPPOEUserName : public CValueItem {
public:
    CTitlePPPOEUserName* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CTitlePPPOEUserName* CTitlePPPOEUserName::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitlePPPOEUserName_table;
    Register(0x74, 0xfe7, 0x3e8a, 0x3ab7);
    return this;
}

bool CTitlePPPOEUserName::FormatBody(wchar_t* text, DWORD* count)
{
    if (!g_config.IsPppoeEnabled())
        return Empty(text, count);
    return g_config.GetPppoeUser(text, count);
}

bool CTitlePPPOEUserName::SetTextBody(const wchar_t* text)
{
    if (g_config.SetPppoeUser(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitlePPPOEUserName::StateBody() { return !g_config.IsPppoeEnabled(); }
CPopupHandler* CTitlePPPOEUserName::HandlerBody() { return Keyboard(this, 0xbf); }

// -- CTitlePPPOEPassword

class CTitlePPPOEPassword : public CValueItem {
public:
    CTitlePPPOEPassword* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CTitlePPPOEPassword* CTitlePPPOEPassword::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitlePPPOEPassword_table;
    Register(0x75, 0xfe8, 0x3e8b, 0x3ab8);
    return this;
}

bool CTitlePPPOEPassword::FormatBody(wchar_t* text, DWORD* count)
{
    if (!g_config.IsPppoeEnabled() || !g_config.HasPppoePassword())
        return Empty(text, count);
    // A stand-in, so that the password itself is never shown.
    const wchar_t* hidden = LocalisedString(0x4f);
    wcscpy(text, hidden);
    *count = wcslen(hidden);
    return true;
}

bool CTitlePPPOEPassword::SetTextBody(const wchar_t* text)
{
    if (g_config.SetPppoePassword(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitlePPPOEPassword::StateBody() { return !g_config.IsPppoeEnabled(); }
CPopupHandler* CTitlePPPOEPassword::HandlerBody() { return Keyboard(this, 0xbf); }

// -- CTitlePPPOEServiceName

class CTitlePPPOEServiceName : public CValueItem {
public:
    CTitlePPPOEServiceName* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CTitlePPPOEServiceName* CTitlePPPOEServiceName::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitlePPPOEServiceName_table;
    Register(0x76, 0xfe9, 0x3e8c, 0x3ab9);
    return this;
}

bool CTitlePPPOEServiceName::FormatBody(wchar_t* text, DWORD* count)
{
    if (!g_config.IsPppoeEnabled())
        return Empty(text, count);
    return g_config.GetPppoeService(text, count);
}

bool CTitlePPPOEServiceName::SetTextBody(const wchar_t* text)
{
    if (g_config.SetPppoeService(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitlePPPOEServiceName::StateBody() { return !g_config.IsPppoeEnabled(); }
CPopupHandler* CTitlePPPOEServiceName::HandlerBody() { return Keyboard(this, 0xbf); }

// -- CTitleHostName

class CTitleHostName : public CValueItem {
public:
    CTitleHostName* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CTitleHostName* CTitleHostName::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitleHostName_table;
    Register(0x77, 0xff0, 0x3e8d, 0x3ac0);
    return this;
}

bool CTitleHostName::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetHostName(text, count);
}

bool CTitleHostName::SetTextBody(const wchar_t* text)
{
    if (g_config.SetHostName(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitleHostName::StateBody() { return 0; }
CPopupHandler* CTitleHostName::HandlerBody() { return Keyboard(this, 0xbf); }

// -- CTitleMACAddress

class CTitleMACAddress : public CValueItem {
public:
    CTitleMACAddress* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CTitleMACAddress* CTitleMACAddress::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitleMACAddress_table;
    Register(0x78, 0xff1, 0x3e8e, 0x3ac1);
    return this;
}

bool CTitleMACAddress::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetMac(text, count);
}

bool CTitleMACAddress::SetTextBody(const wchar_t* text)
{
    if (g_config.SetMac(text) < 0)
        return false;
    ReloadNetwork();
    return true;
}

DWORD CTitleMACAddress::StateBody() { return 0; }
CPopupHandler* CTitleMACAddress::HandlerBody() { return Keyboard(this, 0x80000083); }

// -- CTitleFactoryEA

class CTitleFactoryEA : public CValueItem {
public:
    CTitleFactoryEA* Construct();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    CPopupHandler* HandlerBody();
};

CTitleFactoryEA* CTitleFactoryEA::Construct()
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = TitleFactoryEA_table;
    Register(0x79, 0xfd6, 0x0, 0x3aa6);
    return this;
}

bool CTitleFactoryEA::FormatBody(wchar_t* text, DWORD* count)
{
    return g_config.GetFactoryMac(text, count);
}

bool CTitleFactoryEA::SetTextBody(const wchar_t*)
{
    return false;
}

DWORD CTitleFactoryEA::StateBody() { return 1; }
CPopupHandler* CTitleFactoryEA::HandlerBody() { return nullptr; }

// Makes the debug and game network settings, in the order of their places.
static_assert(sizeof(CDebugMachineName) == 0x24);
static_assert(sizeof(CDebugIpConfig) == 0x28);
static_assert(sizeof(CDebugIpAddress) == 0x24);
static_assert(sizeof(CDebugSubnetMask) == 0x24);
static_assert(sizeof(CDebugGateway) == 0x24);
static_assert(sizeof(CDebugFactoryEA) == 0x24);
static_assert(sizeof(CTitleIpConfig) == 0x28);
static_assert(sizeof(CTitleIpAddress) == 0x24);
static_assert(sizeof(CTitleSubnetMask) == 0x24);
static_assert(sizeof(CTitleGateway) == 0x24);
static_assert(sizeof(CTitleFactoryEA) == 0x24);
static_assert(sizeof(CTitleDNSConfig) == 0x28);
static_assert(sizeof(CTitlePrimaryDNS) == 0x24);
static_assert(sizeof(CTitleSecondaryDNS) == 0x24);
static_assert(sizeof(CTitlePPPOEConfig) == 0x28);
static_assert(sizeof(CTitlePPPOEUserName) == 0x24);
static_assert(sizeof(CTitlePPPOEPassword) == 0x24);
static_assert(sizeof(CTitlePPPOEServiceName) == 0x24);
static_assert(sizeof(CTitleHostName) == 0x24);
static_assert(sizeof(CTitleMACAddress) == 0x24);

namespace {

template <class Setting> Setting* MakeSetting()
{
    void* memory = xs_new(sizeof(Setting));
    return memory ? static_cast<Setting*>(memory)->Construct() : nullptr;
}

}  // namespace

extern "C" void RegisterStrings();
extern "C" void RegisterStrings()
{
    g_networkSettings[0] = MakeSetting<CDebugMachineName>();
    g_networkSettings[1] = MakeSetting<CDebugIpConfig>();
    g_networkSettings[2] = MakeSetting<CDebugIpAddress>();
    g_networkSettings[3] = MakeSetting<CDebugSubnetMask>();
    g_networkSettings[4] = MakeSetting<CDebugGateway>();
    g_networkSettings[5] = MakeSetting<CDebugFactoryEA>();
    g_networkSettings[6] = MakeSetting<CTitleIpConfig>();
    g_networkSettings[7] = MakeSetting<CTitleIpAddress>();
    g_networkSettings[8] = MakeSetting<CTitleSubnetMask>();
    g_networkSettings[9] = MakeSetting<CTitleGateway>();
    g_networkSettings[10] = MakeSetting<CTitleFactoryEA>();
    g_networkSettings[11] = MakeSetting<CTitleDNSConfig>();
    g_networkSettings[12] = MakeSetting<CTitlePrimaryDNS>();
    g_networkSettings[13] = MakeSetting<CTitleSecondaryDNS>();
    g_networkSettings[14] = MakeSetting<CTitlePPPOEConfig>();
    g_networkSettings[15] = MakeSetting<CTitlePPPOEUserName>();
    g_networkSettings[16] = MakeSetting<CTitlePPPOEPassword>();
    g_networkSettings[17] = MakeSetting<CTitlePPPOEServiceName>();
    g_networkSettings[18] = MakeSetting<CTitleHostName>();
    g_networkSettings[19] = MakeSetting<CTitleMACAddress>();
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char DebugFactoryEA_tableDataType[];
extern "C" const char DebugGateway_tableDataType[];
extern "C" const char DebugIpAddress_tableDataType[];
extern "C" const char DebugIpConfig_tableDataType[];
extern "C" const char DebugIpConfig_toggleTableDataType[];
extern "C" const char DebugMachineName_tableDataType[];
extern "C" const char DebugSubnetMask_tableDataType[];
extern "C" const char TitleDNSConfig_tableDataType[];
extern "C" const char TitleDNSConfig_toggleTableDataType[];
extern "C" const char TitleFactoryEA_tableDataType[];
extern "C" const char TitleGateway_tableDataType[];
extern "C" const char TitleHostName_tableDataType[];
extern "C" const char TitleIpAddress_tableDataType[];
extern "C" const char TitleIpConfig_tableDataType[];
extern "C" const char TitleIpConfig_toggleTableDataType[];
extern "C" const char TitleMACAddress_tableDataType[];
extern "C" const char TitlePPPOEConfig_tableDataType[];
extern "C" const char TitlePPPOEConfig_toggleTableDataType[];
extern "C" const char TitlePPPOEPassword_tableDataType[];
extern "C" const char TitlePPPOEServiceName_tableDataType[];
extern "C" const char TitlePPPOEUserName_tableDataType[];
extern "C" const char TitlePrimaryDNS_tableDataType[];
extern "C" const char TitleSecondaryDNS_tableDataType[];
extern "C" const char TitleSubnetMask_tableDataType[];

SEEN(&CValueItem::CaptionBody);
SEEN(&CValueItem::CheckTextBody);
SEEN(&CValueItem::ResetBody);
SEEN(&CValueItem::ShowHelpBody);
SEEN(&CValueItem::TitleBody);

// 0007c124
const VTable<9> DebugMachineName_tableData = {
    DebugMachineName_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CDebugMachineName::FormatBody),  // 03
        SLOT(CDebugMachineName::SetTextBody),  // 04
        SLOT(CDebugMachineName::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CDebugMachineName::ResetBody),  // 07
        SLOT(CDebugMachineName::HandlerBody),  // 08
    },
};

// 0007c154
const VTable<1> DebugIpConfig_toggleTableData = {
    DebugIpConfig_toggleTableDataType,
    {
        SLOT(DebugIpConfigToggle::ToggleBody),  // 00
    },
};

// 0007c160
const VTable<9> DebugIpConfig_tableData = {
    DebugIpConfig_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CDebugIpConfig::FormatBody),  // 03
        SLOT(CDebugIpConfig::SetTextBody),  // 04
        SLOT(CDebugIpConfig::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CDebugIpConfig::HandlerBody),  // 08
    },
};

// 0007c190
const VTable<9> DebugIpAddress_tableData = {
    DebugIpAddress_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CDebugIpAddress::FormatBody),  // 03
        SLOT(CDebugIpAddress::SetTextBody),  // 04
        SLOT(CDebugIpAddress::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CDebugIpAddress::HandlerBody),  // 08
    },
};

// 0007c1c0
const VTable<9> DebugSubnetMask_tableData = {
    DebugSubnetMask_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CDebugSubnetMask::FormatBody),  // 03
        SLOT(CDebugSubnetMask::SetTextBody),  // 04
        SLOT(CDebugSubnetMask::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CDebugSubnetMask::HandlerBody),  // 08
    },
};

// 0007c1f0
const VTable<9> DebugGateway_tableData = {
    DebugGateway_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CDebugGateway::FormatBody),  // 03
        SLOT(CDebugGateway::SetTextBody),  // 04
        SLOT(CDebugGateway::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CDebugGateway::HandlerBody),  // 08
    },
};

// 0007c220
const VTable<9> DebugFactoryEA_tableData = {
    DebugFactoryEA_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CDebugFactoryEA::FormatBody),  // 03
        SLOT(CDebugFactoryEA::SetTextBody),  // 04
        SLOT(CDebugFactoryEA::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CDebugFactoryEA::HandlerBody),  // 08
    },
};

// 0007c250
const VTable<1> TitleIpConfig_toggleTableData = {
    TitleIpConfig_toggleTableDataType,
    {
        SLOT(TitleIpConfigToggle::ToggleBody),  // 00
    },
};

// 0007c25c
const VTable<9> TitleIpConfig_tableData = {
    TitleIpConfig_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CTitleIpConfig::FormatBody),  // 03
        SLOT(CTitleIpConfig::SetTextBody),  // 04
        SLOT(CTitleIpConfig::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CTitleIpConfig::HandlerBody),  // 08
    },
};

// 0007c28c
const VTable<9> TitleIpAddress_tableData = {
    TitleIpAddress_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CTitleIpAddress::FormatBody),  // 03
        SLOT(CTitleIpAddress::SetTextBody),  // 04
        SLOT(CTitleIpAddress::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CTitleIpAddress::HandlerBody),  // 08
    },
};

// 0007c2bc
const VTable<9> TitleSubnetMask_tableData = {
    TitleSubnetMask_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CTitleSubnetMask::FormatBody),  // 03
        SLOT(CTitleSubnetMask::SetTextBody),  // 04
        SLOT(CTitleSubnetMask::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CTitleSubnetMask::HandlerBody),  // 08
    },
};

// 0007c2ec
const VTable<9> TitleGateway_tableData = {
    TitleGateway_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CTitleGateway::FormatBody),  // 03
        SLOT(CTitleGateway::SetTextBody),  // 04
        SLOT(CTitleGateway::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CTitleGateway::HandlerBody),  // 08
    },
};

// 0007c31c
const VTable<1> TitleDNSConfig_toggleTableData = {
    TitleDNSConfig_toggleTableDataType,
    {
        SLOT(TitleDNSConfigToggle::ToggleBody),  // 00
    },
};

// 0007c328
const VTable<9> TitleDNSConfig_tableData = {
    TitleDNSConfig_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CTitleDNSConfig::FormatBody),  // 03
        SLOT(CTitleDNSConfig::SetTextBody),  // 04
        SLOT(CTitleDNSConfig::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CTitleDNSConfig::HandlerBody),  // 08
    },
};

// 0007c358
const VTable<9> TitlePrimaryDNS_tableData = {
    TitlePrimaryDNS_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CTitlePrimaryDNS::FormatBody),  // 03
        SLOT(CTitlePrimaryDNS::SetTextBody),  // 04
        SLOT(CTitlePrimaryDNS::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CTitlePrimaryDNS::HandlerBody),  // 08
    },
};

// 0007c388
const VTable<9> TitleSecondaryDNS_tableData = {
    TitleSecondaryDNS_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CTitleSecondaryDNS::FormatBody),  // 03
        SLOT(CTitleSecondaryDNS::SetTextBody),  // 04
        SLOT(CTitleSecondaryDNS::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CTitleSecondaryDNS::HandlerBody),  // 08
    },
};

// 0007c3b8
const VTable<1> TitlePPPOEConfig_toggleTableData = {
    TitlePPPOEConfig_toggleTableDataType,
    {
        SLOT(TitlePPPOEConfigToggle::ToggleBody),  // 00
    },
};

// 0007c3c4
const VTable<9> TitlePPPOEConfig_tableData = {
    TitlePPPOEConfig_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CTitlePPPOEConfig::FormatBody),  // 03
        SLOT(CTitlePPPOEConfig::SetTextBody),  // 04
        SLOT(CTitlePPPOEConfig::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CTitlePPPOEConfig::HandlerBody),  // 08
    },
};

// 0007c3f4
const VTable<9> TitlePPPOEUserName_tableData = {
    TitlePPPOEUserName_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CTitlePPPOEUserName::FormatBody),  // 03
        SLOT(CTitlePPPOEUserName::SetTextBody),  // 04
        SLOT(CTitlePPPOEUserName::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CTitlePPPOEUserName::HandlerBody),  // 08
    },
};

// 0007c424
const VTable<9> TitlePPPOEPassword_tableData = {
    TitlePPPOEPassword_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CTitlePPPOEPassword::FormatBody),  // 03
        SLOT(CTitlePPPOEPassword::SetTextBody),  // 04
        SLOT(CTitlePPPOEPassword::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CTitlePPPOEPassword::HandlerBody),  // 08
    },
};

// 0007c454
const VTable<9> TitlePPPOEServiceName_tableData = {
    TitlePPPOEServiceName_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CTitlePPPOEServiceName::FormatBody),  // 03
        SLOT(CTitlePPPOEServiceName::SetTextBody),  // 04
        SLOT(CTitlePPPOEServiceName::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CTitlePPPOEServiceName::HandlerBody),  // 08
    },
};

// 0007c484
const VTable<9> TitleHostName_tableData = {
    TitleHostName_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CTitleHostName::FormatBody),  // 03
        SLOT(CTitleHostName::SetTextBody),  // 04
        SLOT(CTitleHostName::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CTitleHostName::HandlerBody),  // 08
    },
};

// 0007c4b4
const VTable<9> TitleMACAddress_tableData = {
    TitleMACAddress_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CTitleMACAddress::FormatBody),  // 03
        SLOT(CTitleMACAddress::SetTextBody),  // 04
        SLOT(CTitleMACAddress::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CTitleMACAddress::HandlerBody),  // 08
    },
};

// 0007c4e4
const VTable<9> TitleFactoryEA_tableData = {
    TitleFactoryEA_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CTitleFactoryEA::FormatBody),  // 03
        SLOT(CTitleFactoryEA::SetTextBody),  // 04
        SLOT(CTitleFactoryEA::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CValueItem::ResetBody),  // 07
        SLOT(CTitleFactoryEA::HandlerBody),  // 08
    },
};
