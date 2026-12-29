// The constant tables and strings XShell reads, taken from the console's binary.
#pragma once

#include <xtl.h>

#include "config.h"

struct LanguageName {
    DWORD language;
    DWORD stringId;
};

struct Cluster {
    DWORD m_key;
    DWORD m_string;
};

struct Country {
    DWORD m_id;
    DWORD m_code;
};

struct LiveError {
    HRESULT m_code;
    const wchar_t* m_name;  // after "XONLINE_E_"
};

extern "C" {
extern const wchar_t g_noMeridiem[];
extern const wchar_t g_dateFormat[];
extern const wchar_t g_longDateFormat[];
extern const wchar_t g_longYearFirstFormat[];
extern const wchar_t g_passLeftTrigger[];
extern const wchar_t g_passRightTrigger[];
extern const wchar_t g_passY[];
extern const wchar_t g_passX[];
extern const wchar_t g_passRight[];
extern const wchar_t g_passLeft[];
extern const wchar_t g_passDown[];
extern const wchar_t g_passUp[];
extern const wchar_t g_emptyTitle[];
extern const wchar_t g_narrowFormat[];

extern const BYTE g_defaultEepromKey[16];
extern const DWORD g_crcTable[256];
extern const DWORD g_unitBits[8];  // one per memory unit slot
extern const LanguageName g_languages[9];
extern const Cluster g_clusters[5];
extern const Country g_countries[24];
extern const LiveError g_liveErrors[0x152];
extern const TimeZoneEntry g_timeZones[75];
}
