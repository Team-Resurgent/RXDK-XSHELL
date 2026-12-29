// The network half of the configuration.
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <xtl.h>
#include <winsockx.h>

#include "config.h"
#include <xbdm.h>
#include <xsystem.h>



// The debug monitor's settings call, found through the processor block. Zero
// without a debug kernel.
typedef DWORD(__stdcall* MonitorValue)(DWORD index, DWORD value);

static MonitorValue Monitor()
{
    BYTE* processor;
    __asm__("movl %%fs:0x20, %0" : "=r"(processor));
    BYTE* table = *reinterpret_cast<BYTE**>(processor + 0x250);
    return table ? *reinterpret_cast<MonitorValue*>(table + 0x14) : 0;
}

static DWORD MonitorCall(DWORD index, DWORD value)
{
    const MonitorValue call = Monitor();
    return call ? call(index, value) : 0;
}

// Dotted decimal to an address in network order; nothing typed is zero.
static bool ParseAddress(const char* text, DWORD* address)
{
    if (!*text) {
        *address = 0;
        return true;
    }
    unsigned a, b, c, d;
    if (sscanf(text, "%d.%d.%d.%d", &a, &b, &c, &d) != 4 || a > 0xff || b > 0xff || c > 0xff ||
        d > 0xff)
        return false;
    *address = (((d << 8 | c) << 8) | b) << 8 | a;
    return true;
}

// Widens a stored string; *count comes in as the buffer's size.
static bool Widen(const char* from, DWORD limit, wchar_t* text, DWORD* count)
{
    DWORD length = 0;
    while (length < limit && length + 1 < *count && from[length]) {
        text[length] = from[length];
        ++length;
    }
    if (length < *count)
        text[length] = 0;
    *count = length;
    return true;
}

static void FormatMac(const BYTE* mac, BYTE low, wchar_t* text)
{
    _swprintf(text, L"%0.2x-%0.2x-%0.2x-%0.2x-%0.2x-%0.2x", mac[0], mac[1], mac[2],
                        mac[3], mac[4], mac[5] | low);
}

// Whether a console on the network answers to the name (UDP port 731).
static bool NameIsTaken(const char* name)
{
    const SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s == INVALID_SOCKET)
        return false;
    int broadcast = 1;
    if (setsockopt(s, SOL_SOCKET, SO_BROADCAST, reinterpret_cast<char*>(&broadcast), 4)) {
        closesocket(s);
        return false;
    }

    sockaddr_in to;
    memset(&to, 0, sizeof(to));
    to.sin_family = AF_INET;
    to.sin_port = 0xdb02;  // 731
    to.sin_addr.s_addr = 0xffffffff;

    struct {
        BYTE kind;
        BYTE length;
        char name[0x102];
    } request, reply;
    request.kind = 1;
    request.length = static_cast<BYTE>(strlen(name));
    strncpy(request.name, name, 0x100);
    const int size = request.length + 2;

    bool taken = false;
    for (int tries = 3; tries && !taken; --tries) {
        const DWORD until = GetTickCount() + 750;
        if (sendto(s, reinterpret_cast<char*>(&request), size, 0,
                     reinterpret_cast<sockaddr*>(&to), sizeof(to)) != size) {
            Sleep(750);
            continue;
        }
        for (;;) {
            const int left = static_cast<int>(until - GetTickCount());
            if (left <= 0)
                break;
            fd_set read;
            read.fd_count = 1;
            read.fd_array[0] = s;
            timeval wait;
            wait.tv_sec = left / 1000;
            wait.tv_usec = left % 1000 * 1000;
            const int ready = select(0, &read, 0, 0, &wait);
            if (ready == 0)
                break;
            int fromSize = sizeof(to);
            if (ready < 0 ||
                recvfrom(s, reinterpret_cast<char*>(&reply), 0x102, 0,
                              reinterpret_cast<sockaddr*>(&to), &fromSize) <= 0) {
                Sleep(left);
                break;
            }
            if (reply.kind == 2 && reply.length == request.length &&
                !_strnicmp(request.name, reply.name, request.length)) {
                taken = true;
                break;
            }
        }
    }
    closesocket(s);
    return taken;
}

bool CXboxConfig::IsDebugIpAutomatic() { return MonitorCall(0xf, 0) == 0; }

HRESULT CXboxConfig::SetDebugIpAutomatic(int on)
{
    MonitorCall(0xe, static_cast<char>(on) == 0);
    MonitorCall(0xd, 0);
    return S_OK;
}

bool CXboxConfig::GetDebugName(wchar_t* text, DWORD* count)
{
    char name[0x100];
    DWORD length = *count;
    DmGetXboxName(name, &length);
    _snwprintf(text, *count, L"%.*hs", static_cast<int>(*count) - 1, name);
    text[*count - 1] = 0;
    *count = length;
    return true;
}

bool CXboxConfig::FormatAddress(DWORD address, wchar_t* text, DWORD* count)
{
    const DWORD size = *count;
    const DWORD written =
        _snwprintf(text, size, L"%d.%d.%d.%d", address & 0xff, address >> 8 & 0xff,
                   address >> 16 & 0xff, address >> 24);
    *count = written;
    return written != size;
}

// The address in use when automatic, else the one that was set.
bool CXboxConfig::GetDebugIp(wchar_t* text, DWORD* count)
{
    return FormatAddress(MonitorCall(IsDebugIpAutomatic() ? 0x16 : 0x11, 0), text, count);
}

bool CXboxConfig::GetDebugSubnet(wchar_t* text, DWORD* count)
{
    return FormatAddress(MonitorCall(IsDebugIpAutomatic() ? 0x17 : 0x13, 0), text, count);
}

bool CXboxConfig::GetDebugGateway(wchar_t* text, DWORD* count)
{
    return FormatAddress(MonitorCall(IsDebugIpAutomatic() ? 0x18 : 0x15, 0), text, count);
}

// The debug kernel's MAC is the console's with the low bit set.
bool CXboxConfig::GetDebugMac(wchar_t* text, DWORD* count)
{
    if (*count <= 0x11)
        return false;
    FormatMac(m_factory + 0x10, 1, text);
    *count = 0x12;
    return true;
}

bool CXboxConfig::GetFactoryMac(wchar_t* text, DWORD* count)
{
    if (*count <= 0x11)
        return false;
    FormatMac(m_factory + 0x10, 0, text);
    *count = 0x12;
    return true;
}

HRESULT CXboxConfig::SetDebugNameNarrow(const char* name)
{
    if (!name)
        return E_INVALIDARG;
    return NameIsTaken(name) ? E_FAIL : DmSetXboxName(name);
}

HRESULT CXboxConfig::SetDebugName(const wchar_t* text)
{
    if (!text)
        return E_INVALIDARG;
    char name[0x15] = {};
    _snprintf(name, 0x14, "%S", text);
    return SetDebugNameNarrow(name);
}

static HRESULT SetMonitorAddress(const wchar_t* text, DWORD index)
{
    if (!text)
        return E_INVALIDARG;
    char narrow[0x10] = {};
    _snprintf(narrow, 0xf, "%S", text);
    DWORD address = 0;
    if (!ParseAddress(narrow, &address))
        return E_INVALIDARG;
    MonitorCall(index, address);
    MonitorCall(0xd, 0);
    return S_OK;
}

HRESULT CXboxConfig::SetDebugIp(const wchar_t* text) { return SetMonitorAddress(text, 0x10); }
HRESULT CXboxConfig::SetDebugSubnet(const wchar_t* text) { return SetMonitorAddress(text, 0x12); }
HRESULT CXboxConfig::SetDebugGateway(const wchar_t* text) { return SetMonitorAddress(text, 0x14); }

bool CXboxConfig::IsIpAutomatic() { return !(m_network.flags & 4); }
bool CXboxConfig::IsDnsAutomatic() { return !(m_network.flags & 8); }
bool CXboxConfig::IsPppoeEnabled() { return (m_network.flags & 2) != 0; }
bool CXboxConfig::HasPppoePassword() { return m_network.pppoePassword[0] != 0; }

HRESULT CXboxConfig::SetIpAutomatic(int on)
{
    m_network.flags &= ~4;
    if (!static_cast<char>(on))
        m_network.flags |= 4;
    XNetSaveConfigParams(reinterpret_cast<const XNetConfigParams*>(&m_network));
    const DWORD address = static_cast<char>(on) ? 0 : m_network.ip;
    const HRESULT result = ConfigResult(ConfigSaveValue(0xd, kValueDword, &address, 4));
    Reload();
    return result;
}

HRESULT CXboxConfig::SetDnsAutomatic(int on)
{
    m_network.flags &= ~8;
    if (!static_cast<char>(on))
        m_network.flags |= 8;
    XNetSaveConfigParams(reinterpret_cast<const XNetConfigParams*>(&m_network));
    const DWORD address = static_cast<char>(on) ? 0 : m_network.dns1;
    const HRESULT result = ConfigResult(ConfigSaveValue(0xe, kValueDword, &address, 4));
    Reload();
    return result;
}

HRESULT CXboxConfig::SetPppoeEnabled(int on)
{
    m_network.flags &= ~2;
    if (static_cast<char>(on))
        m_network.flags |= 2;
    XNetSaveConfigParams(reinterpret_cast<const XNetConfigParams*>(&m_network));
    return S_OK;
}

bool CXboxConfig::GetIp(wchar_t* text, DWORD* count)
{
    return FormatAddress(m_network.ip, text, count);
}

bool CXboxConfig::GetSubnet(wchar_t* text, DWORD* count)
{
    return FormatAddress(m_network.subnet, text, count);
}

bool CXboxConfig::GetGateway(wchar_t* text, DWORD* count)
{
    return FormatAddress(m_network.gateway, text, count);
}

bool CXboxConfig::GetDns1(wchar_t* text, DWORD* count)
{
    return FormatAddress(m_network.dns1, text, count);
}

bool CXboxConfig::GetDns2(wchar_t* text, DWORD* count)
{
    return FormatAddress(m_network.dns2, text, count);
}

bool CXboxConfig::GetPppoeUser(wchar_t* text, DWORD* count)
{
    return Widen(m_network.pppoeUser, 0x40, text, count);
}

bool CXboxConfig::GetPppoeService(wchar_t* text, DWORD* count)
{
    return Widen(m_network.pppoeService, 0x28, text, count);
}

bool CXboxConfig::GetHostName(wchar_t* text, DWORD* count)
{
    if (!(m_network.flags & 0x10)) {
        if (!*count)
            return true;
        *text = 0;
        *count = 0;
    }
    return Widen(m_network.hostName, 0x28, text, count);
}

bool CXboxConfig::GetMac(wchar_t* text, DWORD* count)
{
    if (!(m_network.flags & 1)) {
        if (!*count)
            return true;
        *text = 0;
        *count = 0;
    }
    if (*count < 0x12)
        return false;
    for (int i = 0; i < 6; ++i) {
        const BYTE byte = m_network.mac[i];
        const int digits[2] = {byte >> 4, byte & 0xf};
        for (int j = 0; j < 2; ++j)
            text[i * 3 + j] = static_cast<wchar_t>(digits[j] < 10 ? '0' + digits[j]
                                                                  : 'a' - 10 + digits[j]);
        text[i * 3 + 2] = '-';
    }
    text[0x11] = 0;
    *count = 0x12;
    return true;
}

// Stores one static address in the network parameters and the EEPROM.
HRESULT CXboxConfig::SetAddress(const char* text, DWORD* field, DWORD index)
{
    DWORD address = 0;
    if (!ParseAddress(text, &address))
        return E_INVALIDARG;
    *field = address;
    XNetSaveConfigParams(reinterpret_cast<const XNetConfigParams*>(&m_network));
    const HRESULT result = ConfigResult(ConfigSaveValue(index, kValueDword, &address, 4));
    Reload();
    return result;
}

// The second DNS server has no EEPROM value.
HRESULT CXboxConfig::SetDns2Narrow(const char* text)
{
    DWORD address = 0;
    if (!ParseAddress(text, &address))
        return E_INVALIDARG;
    m_network.dns2 = address;
    XNetSaveConfigParams(reinterpret_cast<const XNetConfigParams*>(&m_network));
    Reload();
    return S_OK;
}

HRESULT CXboxConfig::SetIp(const wchar_t* text)
{
    if (!text)
        return E_INVALIDARG;
    char narrow[0x10] = {};
    _snprintf(narrow, 0xf, "%S", text);
    return SetAddress(narrow, &m_network.ip, 0xd);
}

HRESULT CXboxConfig::SetSubnet(const wchar_t* text)
{
    if (!text)
        return E_INVALIDARG;
    char narrow[0x10] = {};
    _snprintf(narrow, 0xf, "%S", text);
    return SetAddress(narrow, &m_network.subnet, 0x10);
}

HRESULT CXboxConfig::SetGateway(const wchar_t* text)
{
    if (!text)
        return E_INVALIDARG;
    char narrow[0x10] = {};
    _snprintf(narrow, 0xf, "%S", text);
    return SetAddress(narrow, &m_network.gateway, 0xf);
}

HRESULT CXboxConfig::SetDns1(const wchar_t* text)
{
    if (!text)
        return E_INVALIDARG;
    char narrow[0x10] = {};
    _snprintf(narrow, 0xf, "%S", text);
    return SetAddress(narrow, &m_network.dns1, 0xe);
}

HRESULT CXboxConfig::SetDns2(const wchar_t* text)
{
    if (!text)
        return E_INVALIDARG;
    char narrow[0x10] = {};
    _snprintf(narrow, 0xf, "%S", text);
    return SetDns2Narrow(narrow);
}

HRESULT CXboxConfig::SetNetworkString(char* field, size_t size, const char* text)
{
    strncpy(field, text, size);
    XNetSaveConfigParams(reinterpret_cast<const XNetConfigParams*>(&m_network));
    return S_OK;
}

HRESULT CXboxConfig::SetPppoeUser(const wchar_t* text)
{
    if (!text)
        return E_INVALIDARG;
    char narrow[0x41] = {};
    _snprintf(narrow, 0x40, "%S", text);
    return SetNetworkString(m_network.pppoeUser, 0x40, narrow);
}

HRESULT CXboxConfig::SetPppoePassword(const wchar_t* text)
{
    if (!text)
        return E_INVALIDARG;
    char narrow[0x41] = {};
    _snprintf(narrow, 0x40, "%S", text);
    return SetNetworkString(m_network.pppoePassword, 0x40, narrow);
}

HRESULT CXboxConfig::SetPppoeService(const wchar_t* text)
{
    if (!text)
        return E_INVALIDARG;
    char narrow[0x29] = {};
    _snprintf(narrow, 0x28, "%S", text);
    return SetNetworkString(m_network.pppoeService, 0x28, narrow);
}

HRESULT CXboxConfig::SetHostName(const wchar_t* text)
{
    if (!text)
        return E_INVALIDARG;
    char narrow[0x29] = {};
    _snprintf(narrow, 0x28, "%S", text);
    m_network.flags &= ~0x10;
    if (narrow[0])
        m_network.flags |= 0x10;
    return SetNetworkString(m_network.hostName, 0x28, narrow);
}

// Twelve hex digits, dashes ignored, short ones padded with leading zeros.
HRESULT CXboxConfig::SetMacNarrow(char* text)
{
    int length = 0;
    for (const char* from = text; *from; ++from) {
        if (*from != '-')
            text[length++] = *from;
    }
    text[length] = 0;

    int digits = 0;
    while (digits < 12 && text[digits])
        ++digits;
    char padded[12];
    memset(padded, '0', sizeof(padded));
    memcpy(padded + 12 - digits, text, digits);

    for (int i = 0; i < 6; ++i) {
        BYTE value = 0;
        for (int j = 0; j < 2; ++j) {
            const char c = padded[i * 2 + j];
            const int digit = c >= '0' && c <= '9'   ? c - '0'
                              : c >= 'A' && c <= 'F' ? c - 'A' + 10
                              : c >= 'a' && c <= 'f' ? c - 'a' + 10
                                                     : 0;
            value = static_cast<BYTE>(value * 16 + digit);
        }
        m_network.mac[i] = value;
    }
    m_network.flags &= ~1;
    if (digits > 0)
        m_network.flags |= 1;
    XNetSaveConfigParams(reinterpret_cast<const XNetConfigParams*>(&m_network));
    return S_OK;
}

HRESULT CXboxConfig::SetMac(const wchar_t* text)
{
    if (!text)
        return E_INVALIDARG;
    char narrow[0x12] = {};
    _snprintf(narrow, 0x11, "%S", text);
    return SetMacNarrow(narrow);
}
