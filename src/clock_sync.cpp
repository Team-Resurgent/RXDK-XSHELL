// Sets the console's clock from an internet time server (SNTP), a step at each pass
// of the main loop so that the menus carry on.
#include <string.h>

#include <xtl.h>
#include <winsockx.h>
#include <xboxkrnl/xboxkrnl.h>

#include "network.h"
#include "settings.h"

namespace {

// Tried in turn.
const char* const kServers[] = {"pool.ntp.org", "time.google.com", "time.windows.com"};
const DWORD kServerCount = sizeof(kServers) / sizeof(kServers[0]);
const DWORD kTimeout = 4000;
const DWORD kClockSettingId = 0x86;

ClockSyncState s_state = kClockNotSynced;
DWORD s_server;
DWORD s_since;
XNDNS* s_lookup;
SOCKET s_socket = INVALID_SOCKET;
BYTE s_sent[8];  // what the reply must quote

void Release()
{
    if (s_lookup)
        XNetDnsRelease(s_lookup);
    s_lookup = nullptr;
    if (s_socket != INVALID_SOCKET)
        closesocket(s_socket);
    s_socket = INVALID_SOCKET;
}

void Set(ClockSyncState state)
{
    s_state = state;
    ClockSettingChanged();
}

// Starts looking up the current server.
void Lookup()
{
    Release();
    s_since = GetTickCount();
    if (s_server >= kServerCount)
        Set(kClockFailed);
    else if (XNetDnsLookup(kServers[s_server], nullptr, &s_lookup) != 0)
        s_lookup = nullptr;  // the timeout moves on
}

void Next()
{
    ++s_server;
    Lookup();
}

bool Ask(const IN_ADDR& server)
{
    s_socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    u_long on = 1;
    if (s_socket == INVALID_SOCKET || ioctlsocket(s_socket, FIONBIO, &on) != 0)
        return false;
    sockaddr_in to = {};
    to.sin_family = AF_INET;
    to.sin_addr = server;
    to.sin_port = htons(123);
    BYTE packet[48] = {0x23};  // version 4, a client
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    memcpy(s_sent, &counter, sizeof(s_sent));
    memcpy(packet + 40, s_sent, sizeof(s_sent));
    if (connect(s_socket, reinterpret_cast<sockaddr*>(&to), sizeof(to)) != 0)
        return false;
    return send(s_socket, reinterpret_cast<const char*>(packet), sizeof(packet), 0) ==
           sizeof(packet);
}

DWORD BigEndian(const BYTE* at)
{
    return static_cast<DWORD>(at[0]) << 24 | at[1] << 16 | at[2] << 8 | at[3];
}

// True if the reply was good and the clock is set.
bool Take(const BYTE* packet, int size)
{
    if (size < 48 || (packet[0] & 7) != 4 || !packet[1] || packet[1] > 15 ||
        memcmp(packet + 24, s_sent, sizeof(s_sent)) != 0)
        return false;
    ULONGLONG seconds = BigEndian(packet + 40);
    if (!seconds)
        return false;
    if (seconds < 0x80000000u)  // past 2036, the count has gone round
        seconds += 0x100000000ull;
    const ULONGLONG fraction = BigEndian(packet + 44);
    LARGE_INTEGER time;
    // From 1900 to 1601, where the console's time starts.
    time.QuadPart = (seconds + 9435484800ull) * 10000000ull + (fraction * 10000000ull >> 32);
    return NtSetSystemTime(&time, nullptr) >= 0;
}

}  // namespace

ClockSyncState ClockSyncStatus() { return s_state; }

void ClockSyncStart()
{
    if (s_state == kClockSyncing)
        return;
    if (!(XNetGetEthernetLinkStatus() & XNET_ETHERNET_LINK_ACTIVE)) {
        Set(kClockNoCable);
        return;
    }
    if (!NetworkReady()) {
        Set(kClockNoNetwork);
        return;
    }
    s_server = 0;
    Set(kClockSyncing);
    Lookup();
}

void ClockSyncCancel()
{
    Release();
    if (s_state == kClockSyncing)
        Set(kClockNotSynced);
}

void ClockSyncUpdate(DWORD now)
{
    if (s_state != kClockSyncing)
        return;
    if (s_socket == INVALID_SOCKET) {
        if (s_lookup && s_lookup->iStatus == 0 && s_lookup->cina) {
            const IN_ADDR server = s_lookup->aina[0];
            Release();
            s_since = now;
            if (!Ask(server))
                Next();
            return;
        }
        if ((s_lookup && s_lookup->iStatus != WSAEINPROGRESS) || now - s_since > kTimeout)
            Next();
        return;
    }
    BYTE packet[64];
    const int got = recv(s_socket, reinterpret_cast<char*>(packet), sizeof(packet), 0);
    if (got > 0 && Take(packet, got)) {
        Release();
        Set(kClockSynced);
        if (CValueItem* clock = FindSetting(reinterpret_cast<void*>(kClockSettingId)))
            clock->NotifyChanged();
        return;
    }
    if (now - s_since > kTimeout)
        Next();
}
