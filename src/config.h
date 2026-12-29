// The console's configuration: the EEPROM (video, audio, language, region and
// clock settings) and the network settings, both the game's and the debug
// kernel's. There is one, built by the original's start-up code.
#pragma once

#include <xtl.h>


// One time zone in the original's table.
struct TimeZoneEntry {
    DWORD id;
    WORD unknown4;
    SHORT bias;
    SHORT standardBias;
    SHORT daylightBias;
    const wchar_t* standardName;
    BYTE standardDate[4];  // month, day, day of week, hour
    const wchar_t* daylightName;
    BYTE daylightDate[4];
};
static_assert(sizeof(TimeZoneEntry) == 0x1c, "time zone entry");

// XNetConfigParams, as far as this uses it.
struct NetworkParams {
    BYTE unknown00[0x40];
    WORD flags;      // 40: 1 MAC set, 2 PPPoE, 4 static IP, 8 static DNS, 10 host name
    BYTE mac[6];     // 42
    DWORD ip;        // 48
    DWORD subnet;    // 4c
    DWORD gateway;   // 50
    DWORD dns1;      // 54
    DWORD dns2;      // 58
    char hostName[0x28];      // 5c
    char pppoeUser[0x40];     // 84
    char pppoePassword[0x40]; // c4
    BYTE unknown104[0x28];
    char pppoeService[0x28];  // 12c
    BYTE unknown154[0x98];
};
static_assert(sizeof(NetworkParams) == 0x1ec, "network parameters");

class CXboxConfig {
public:
    CXboxConfig* Construct();
    void Destroy();
    // Writes a default key if the kernel has none, then reads everything.
    HRESULT CheckKeyAndReload();

    DWORD EepromSum();
    DWORD FactorySum();
    DWORD UserSum();
    DWORD EncryptedSum();

    DWORD GameRegion();
    HRESULT SetGameRegion(DWORD region);
    DWORD AvRegion();
    HRESULT SetAvRegion(DWORD region);
    DWORD Language();
    HRESULT SetLanguage(DWORD language);
    DWORD MiscFlags();
    HRESULT SetMiscFlags(DWORD flags);

    DWORD VideoFlags();
    bool Has1080i();
    bool Has720p();
    bool Has480p();
    bool HasPal60();
    bool IsLetterbox();
    HRESULT Set1080i(int on);
    HRESULT Set720p(int on);
    HRESULT Set480p(int on);
    HRESULT SetPal60(int on);
    HRESULT SetLetterbox(int on);
    HRESULT SetWidescreen(int on);

    DWORD AudioFlags();
    bool HasDts();
    bool HasDolby();
    HRESULT SetDts(int on);
    HRESULT SetDolby(int on);
    HRESULT SetAudioFlags(DWORD flags);

    const TimeZoneEntry* TimeZone();
    HRESULT SetTimeZone(DWORD id);

    HRESULT FactoryReset();

    // The debug kernel's name and addresses.
    bool IsDebugIpAutomatic();
    HRESULT SetDebugIpAutomatic(int on);
    bool GetDebugName(wchar_t* text, DWORD* count);
    bool GetDebugIp(wchar_t* text, DWORD* count);
    bool GetDebugSubnet(wchar_t* text, DWORD* count);
    bool GetDebugGateway(wchar_t* text, DWORD* count);
    bool GetDebugMac(wchar_t* text, DWORD* count);
    HRESULT SetDebugName(const wchar_t* text);
    // Fails if another console on the network already answers to the name.
    HRESULT SetDebugNameNarrow(const char* name);
    HRESULT SetDebugIp(const wchar_t* text);
    HRESULT SetDebugSubnet(const wchar_t* text);
    HRESULT SetDebugGateway(const wchar_t* text);

    // The game network settings.
    bool IsIpAutomatic();
    bool IsDnsAutomatic();
    bool IsPppoeEnabled();
    bool HasPppoePassword();
    HRESULT SetIpAutomatic(int on);
    HRESULT SetDnsAutomatic(int on);
    HRESULT SetPppoeEnabled(int on);

    bool FormatAddress(DWORD address, wchar_t* text, DWORD* count);
    bool GetIp(wchar_t* text, DWORD* count);
    bool GetSubnet(wchar_t* text, DWORD* count);
    bool GetGateway(wchar_t* text, DWORD* count);
    bool GetDns1(wchar_t* text, DWORD* count);
    bool GetDns2(wchar_t* text, DWORD* count);
    bool GetPppoeUser(wchar_t* text, DWORD* count);
    bool GetPppoeService(wchar_t* text, DWORD* count);
    bool GetHostName(wchar_t* text, DWORD* count);
    bool GetMac(wchar_t* text, DWORD* count);
    bool GetFactoryMac(wchar_t* text, DWORD* count);

    HRESULT SetIp(const wchar_t* text);
    HRESULT SetSubnet(const wchar_t* text);
    HRESULT SetGateway(const wchar_t* text);
    HRESULT SetDns1(const wchar_t* text);
    HRESULT SetDns2(const wchar_t* text);
    HRESULT SetPppoeUser(const wchar_t* text);
    HRESULT SetPppoePassword(const wchar_t* text);
    HRESULT SetPppoeService(const wchar_t* text);
    HRESULT SetHostName(const wchar_t* text);
    HRESULT SetMac(const wchar_t* text);

private:
    HRESULT Reload();
    DWORD Flags(const BYTE* section, DWORD offset) const
    {
        return *reinterpret_cast<const DWORD*>(section + offset);
    }
    HRESULT SetVideoFlag(DWORD flag, int on);
    HRESULT SetAudioFlag(DWORD flag, int on);
    HRESULT SetAddress(const char* text, DWORD* field, DWORD index);
    HRESULT SetDns2Narrow(const char* text);
    HRESULT SetMacNarrow(char* text);
    HRESULT SetNetworkString(char* field, size_t size, const char* text);

    // The whole EEPROM, its security section decrypted, and the copy from
    // before the last reload.
    BYTE m_eeprom[0x100];
    BYTE m_previous[0x100];
    NetworkParams m_network;  // 200
    BYTE* m_user;             // 3ec: m_eeprom + 60
    BYTE* m_factory;          // 3f0: m_eeprom + 30
    BYTE* m_encrypted;        // 3f4: m_eeprom
    void* m_allocations[7];   // 3f8
    DWORD m_unused;           // 414
};
static_assert(sizeof(CXboxConfig) == 0x418, "configuration");

extern "C" CXboxConfig g_config;

// Value types for ConfigSaveValue.
const DWORD kValueBinary = 3;
const DWORD kValueDword = 4;

// A Win32 error, as the HRESULT the setters return.
static inline HRESULT ConfigResult(DWORD error)
{
    if (static_cast<int>(error) > 0)
        return static_cast<HRESULT>((error & 0xffff) | 0x80070000);
    return static_cast<HRESULT>(error);
}

extern "C" DWORD __stdcall ConfigSaveValue(DWORD index, DWORD type, const void* value,
                                            DWORD size);
