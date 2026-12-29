// The EEPROM half of the configuration.
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "config.h"
#include "tables.h"
#include <xboxkrnl/xboxkrnl.h>
#include <xsystem.h>

extern "C" void __stdcall SetSystemClock(const SYSTEMTIME* time);

// The kernel's own, and XAPI's time zone.

extern "C" DWORD __stdcall ConfigSaveValue(DWORD index, DWORD type, const void* value,
                                            DWORD size)
{
    return RtlNtStatusToDosError(
        ExSaveNonVolatileSetting(index, type, const_cast<void*>(value), size));
}

// Sets the clock to a local time.
extern "C" void __stdcall SetSystemClock(const SYSTEMTIME* time)
{
    LARGE_INTEGER bias;
    XapipGetTimeZoneBias(&bias);
    TIME_FIELDS fields = {
        static_cast<SHORT>(time->wYear),   static_cast<SHORT>(time->wMonth),
        static_cast<SHORT>(time->wDay),    static_cast<SHORT>(time->wHour),
        static_cast<SHORT>(time->wMinute), static_cast<SHORT>(time->wSecond),
        static_cast<SHORT>(time->wMilliseconds), 0};
    LARGE_INTEGER local;
    if (!RtlTimeFieldsToTime(&fields, &local)) {
        SetLastError(ERROR_INVALID_PARAMETER);
        return;
    }
    local.QuadPart += bias.QuadPart;
    NtSetSystemTime(&local, nullptr);
}
// The kernel keeps a time zone's name as four narrow characters.
static void TimeZoneNameToWide(const BYTE* name, wchar_t* wide)
{
    for (int i = 0; i < 4; ++i)
        wide[i] = name[i];
    wide[4] = 0;
}

const int kTimeZones = 75;


// The EEPROM's security section: a digest, then an encrypted confounder and the
// hard disk key with the game region. Decrypted, the first two are zero.
static bool IsDecrypted(const BYTE* eeprom)
{
    for (int i = 0; i < 8; ++i) {
        if (eeprom[0x14 + i])
            return false;
    }
    return true;
}

static DWORD Decrypt(BYTE* eeprom)
{
    if (IsDecrypted(eeprom))
        return 0;

    BYTE copy[0x30];
    memcpy(copy, eeprom, sizeof(copy));
    BYTE confounder[8];
    BYTE secret[0x14];
    memcpy(confounder, copy + 0x14, sizeof(confounder));
    memcpy(secret, copy + 0x1c, sizeof(secret));

    BYTE key[0x14];
    BYTE state[0x104];
    XcHMAC(XboxEEPROMKey, 0x10, const_cast<BYTE*>(copy), 0x14, 0, 0, key);
    XcRC4Key(state, sizeof(key), key);
    XcRC4Crypt(state, sizeof(confounder), confounder);
    XcRC4Crypt(state, sizeof(secret), secret);

    BYTE digest[0x14];
    XcHMAC(XboxEEPROMKey, 0x10, const_cast<BYTE*>(confounder), sizeof(confounder),
           const_cast<BYTE*>(secret), sizeof(secret), digest);
    if (memcmp(copy, digest, sizeof(digest)))
        return ERROR_BAD_NET_RESP;  // 56

    memset(eeprom, 0, sizeof(copy));
    memcpy(eeprom + 0x1c, secret, sizeof(secret));
    return 0;
}

static DWORD Encrypt(BYTE* eeprom)
{
    if (!IsDecrypted(eeprom))
        return 0;

    static const BYTE confounder[8] = {0x4c, 0x70, 0x33, 0xcb, 0x5b, 0xb5, 0x97, 0xd2};
    memset(eeprom, 0, 0x14);
    memcpy(eeprom + 0x14, confounder, sizeof(confounder));
    XcHMAC(XboxEEPROMKey, 0x10, const_cast<BYTE*>(eeprom + 0x14), 8,
           const_cast<BYTE*>(eeprom + 0x1c), 0x14, eeprom);

    BYTE key[0x14];
    BYTE state[0x104];
    XcHMAC(XboxEEPROMKey, 0x10, const_cast<BYTE*>(eeprom), 0x14, 0, 0, key);
    XcRC4Key(state, sizeof(key), key);
    XcRC4Crypt(state, 8, eeprom + 0x14);
    XcRC4Crypt(state, 0x14, eeprom + 0x1c);
    return 0;
}

static DWORD Crc(const BYTE* data, DWORD size)
{
    DWORD crc = 0xffffffff;
    for (; size; --size, ++data)
        crc = (crc >> 8) ^ g_crcTable[(*data ^ crc) & 0xff];
    return ~crc;
}

CXboxConfig* CXboxConfig::Construct()
{
    m_user = m_factory = m_encrypted = 0;
    memset(m_allocations, 0, sizeof(m_allocations));
    m_unused = 0;
    m_allocations[6] = malloc(0x15);
    if (m_allocations[6])
        memset(m_allocations[6], 0, 0x15);
    memset(m_eeprom, 0, sizeof(m_eeprom));
    memset(m_previous, 0, sizeof(m_previous));
    m_user = m_eeprom + 0x60;
    m_factory = m_eeprom + 0x30;
    m_encrypted = m_eeprom;
    CheckKeyAndReload();
    return this;
}

void CXboxConfig::Destroy()
{
    for (int i = 0; i < 7; ++i) {
        if (m_allocations[i]) {
            free(m_allocations[i]);
            m_allocations[i] = 0;
        }
    }
}

HRESULT CXboxConfig::CheckKeyAndReload()
{
    static const BYTE none[16] = {};
    BYTE* key = XboxEEPROMKey;
    if (!memcmp(key, none, sizeof(none)))
        memcpy(key, g_defaultEepromKey, sizeof(none));
    return Reload();
}

HRESULT CXboxConfig::Reload()
{
    memcpy(m_previous, m_eeprom, sizeof(m_eeprom));
    DWORD type;
    HRESULT result = ConfigResult(XQueryValue(0xffff, &type, m_eeprom, sizeof(m_eeprom), 0));
    if (Decrypt(m_encrypted))
        result = E_FAIL;
    XNetLoadConfigParams(reinterpret_cast<XNetConfigParams*>(&m_network));
    return result;
}

DWORD CXboxConfig::EepromSum() { return Crc(m_eeprom, sizeof(m_eeprom)); }
DWORD CXboxConfig::FactorySum() { return Crc(m_factory, 0x30); }
DWORD CXboxConfig::UserSum() { return Crc(m_user, 0x60); }
DWORD CXboxConfig::EncryptedSum() { return Crc(m_encrypted, 0x30); }

DWORD CXboxConfig::GameRegion() { return Flags(m_encrypted, 0x2c); }

// The game region is in the security section, so the whole EEPROM is rewritten.
HRESULT CXboxConfig::SetGameRegion(DWORD region)
{
    BYTE eeprom[0x100];
    DWORD type;
    DWORD used;
    DWORD error = XQueryValue(0xffff, &type, eeprom, sizeof(eeprom), &used);
    if (!error) {
        if (IsDecrypted(eeprom))
            return E_FAIL;
        error = Decrypt(eeprom);
        if (!error) {
            *reinterpret_cast<DWORD*>(eeprom + 0x2c) = region;
            error = Encrypt(eeprom);
            if (!error) {
                error = ConfigSaveValue(0xffff, kValueBinary, eeprom, sizeof(eeprom));
                if (!error) {
                    Reload();
                    return S_OK;
                }
            }
        }
    }
    return ConfigResult(error);
}

DWORD CXboxConfig::AvRegion() { return Flags(m_factory, 0x28); }

HRESULT CXboxConfig::SetAvRegion(DWORD region)
{
    const HRESULT result = ConfigResult(ConfigSaveValue(0x103, kValueDword, &region, 4));
    Reload();
    return result;
}

DWORD CXboxConfig::Language() { return Flags(m_user, 0x30); }

HRESULT CXboxConfig::SetLanguage(DWORD language)
{
    const HRESULT result = ConfigResult(ConfigSaveValue(7, kValueDword, &language, 4));
    Reload();
    return result;
}

DWORD CXboxConfig::MiscFlags() { return Flags(m_user, 0x58); }

HRESULT CXboxConfig::SetMiscFlags(DWORD flags)
{
    const HRESULT result = ConfigResult(ConfigSaveValue(0x11, kValueDword, &flags, 4));
    Reload();
    return result;
}

DWORD CXboxConfig::VideoFlags() { return Flags(m_user, 0x34); }
bool CXboxConfig::Has1080i() { return (VideoFlags() & 0x40000) != 0; }
bool CXboxConfig::Has720p() { return (VideoFlags() & 0x20000) != 0; }
bool CXboxConfig::Has480p() { return (VideoFlags() & 0x80000) != 0; }
bool CXboxConfig::HasPal60() { return (VideoFlags() & 0x400000) != 0; }
bool CXboxConfig::IsLetterbox() { return (VideoFlags() & 0x10000) != 0; }

HRESULT CXboxConfig::SetVideoFlag(DWORD flag, int on)
{
    const DWORD flags = on ? VideoFlags() | flag : VideoFlags() & ~flag;
    const HRESULT result = ConfigResult(ConfigSaveValue(8, kValueDword, &flags, 4));
    Reload();
    return result;
}

HRESULT CXboxConfig::Set1080i(int on) { return SetVideoFlag(0x40000, on); }
HRESULT CXboxConfig::Set720p(int on) { return SetVideoFlag(0x20000, on); }
HRESULT CXboxConfig::Set480p(int on) { return SetVideoFlag(0x80000, on); }
HRESULT CXboxConfig::SetPal60(int on) { return SetVideoFlag(0x400000, on); }

// Letterbox and widescreen exclude each other.
HRESULT CXboxConfig::SetLetterbox(int on)
{
    const DWORD flags = (VideoFlags() & ~0x110000u) | (on ? 0x10000 : 0);
    const HRESULT result = ConfigResult(ConfigSaveValue(8, kValueDword, &flags, 4));
    Reload();
    return result;
}

HRESULT CXboxConfig::SetWidescreen(int on)
{
    const DWORD flags = (VideoFlags() & ~0x110000u) | (on ? 0x100000 : 0);
    const HRESULT result = ConfigResult(ConfigSaveValue(8, kValueDword, &flags, 4));
    Reload();
    return result;
}

DWORD CXboxConfig::AudioFlags() { return Flags(m_user, 0x38); }
bool CXboxConfig::HasDts() { return (AudioFlags() & 0x20000) != 0; }
bool CXboxConfig::HasDolby() { return (AudioFlags() & 0x10000) != 0; }

HRESULT CXboxConfig::SetAudioFlags(DWORD flags)
{
    const HRESULT result = ConfigResult(ConfigSaveValue(9, kValueDword, &flags, 4));
    Reload();
    return result;
}

HRESULT CXboxConfig::SetAudioFlag(DWORD flag, int on)
{
    return SetAudioFlags(on ? AudioFlags() | flag : AudioFlags() & ~flag);
}

HRESULT CXboxConfig::SetDts(int on) { return SetAudioFlag(0x20000, on); }
HRESULT CXboxConfig::SetDolby(int on) { return SetAudioFlag(0x10000, on); }

// The EEPROM does not store which zone was picked: it is the one with the same
// bias, preferably with the same daylight rules and name.
const TimeZoneEntry* CXboxConfig::TimeZone()
{
    const LONG* user = reinterpret_cast<const LONG*>(m_user);
    int best = -1;
    int bestScore = -1;
    wchar_t name[40] = {};
    for (int i = 0; i < kTimeZones; ++i) {
        const TimeZoneEntry& zone = g_timeZones[i];
        if (zone.bias != user[0x04 / 4])
            continue;
        int score = 1;
        if (zone.standardBias == user[0x28 / 4] && zone.daylightBias == user[0x2c / 4]) {
            score = 2;
            TimeZoneNameToWide(m_user + 8, name);
            if (!wcsncmp(zone.standardName, name, 4))
                return &zone;
        }
        if (bestScore < score) {
            best = i;
            bestScore = score;
        }
    }
    return g_timeZones + best;
}

static void StoreZoneName(BYTE* to, const wchar_t* name)
{
    for (int i = 0; i < 4; ++i)
        to[i] = static_cast<BYTE>(name[i]);
}

static void StoreZoneDate(BYTE* to, const SYSTEMTIME& date)
{
    to[0] = static_cast<BYTE>(date.wMonth);
    to[1] = static_cast<BYTE>(date.wDay);
    to[2] = static_cast<BYTE>(date.wDayOfWeek);
    to[3] = static_cast<BYTE>(date.wHour);
}

static void SaveTimeZone(const TIME_ZONE_INFORMATION& zone)
{
    BYTE user[0x100];
    DWORD type;
    DWORD used;
    if (XQueryValue(0xff, &type, user, sizeof(user), &used))
        return;
    *reinterpret_cast<LONG*>(user + 0x04) = zone.Bias;
    StoreZoneName(user + 0x08, zone.StandardName);
    StoreZoneName(user + 0x0c, zone.DaylightName);
    StoreZoneDate(user + 0x18, zone.StandardDate);
    StoreZoneDate(user + 0x1c, zone.DaylightDate);
    *reinterpret_cast<LONG*>(user + 0x28) = zone.StandardBias;
    *reinterpret_cast<LONG*>(user + 0x2c) = zone.DaylightBias;
    ConfigSaveValue(0xff, kValueBinary, user, used);
}

static void LoadZoneDate(SYSTEMTIME& date, const BYTE* from)
{
    date.wMonth = from[0];
    date.wDay = from[1];
    date.wDayOfWeek = from[2];
    date.wHour = from[3];
}

HRESULT CXboxConfig::SetTimeZone(DWORD id)
{
    const DWORD index = id - 10000;
    if (index >= kTimeZones)
        return E_INVALIDARG;

    const TimeZoneEntry& entry = g_timeZones[index];
    TIME_ZONE_INFORMATION zone;
    memset(&zone, 0, sizeof(zone));
    zone.Bias = entry.bias;
    zone.StandardBias = entry.standardBias;
    zone.DaylightBias = entry.daylightBias;
    wcsncpy(zone.StandardName, entry.standardName, 32);
    wcsncpy(zone.DaylightName, entry.daylightName ? entry.daylightName : entry.standardName, 32);
    LoadZoneDate(zone.StandardDate, entry.standardDate);
    LoadZoneDate(zone.DaylightDate, entry.daylightDate);
    SaveTimeZone(zone);
    Reload();
    return S_OK;
}

// Clears the user settings and the refurbishment record, and puts the clock back.
HRESULT CXboxConfig::FactoryReset()
{
    BYTE user[0x60] = {};
    const HRESULT result = ConfigResult(ConfigSaveValue(0xff, 0, user, sizeof(user)));

    BYTE refurb[0x10] = {};
    ExReadWriteRefurbInfo(reinterpret_cast<XBOX_REFURB_INFO*>(refurb), sizeof(refurb), TRUE);

    SYSTEMTIME time;
    memset(&time, 0, sizeof(time));
    time.wYear = 1980;
    time.wMonth = 1;
    time.wDay = 1;
    SetSystemClock(&time);
    return result;
}
