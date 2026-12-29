// Plain sockets alongside Xbox Live, the FTP server, and the first clock sync.
// The console's XShell has none of this.
#include <xtl.h>
#include <winsockx.h>
#include <xonline.h>

#include "ftp_account.h"
#include "ftp_server.h"
#include "network.h"
#include "variables.h"

namespace {

const WORD kFtpPort = 21;

bool s_started;
// The stack only asks for an address if the cable is in when it starts.
bool s_startedUnplugged;
bool s_clockDone;
FtpServer s_ftp;

bool LinkUp() { return (XNetGetEthernetLinkStatus() & XNET_ETHERNET_LINK_ACTIVE) != 0; }

// This console's address, the highest byte first, or 0 while it has none.
DWORD Address()
{
    XNADDR address = {};
    const DWORD state = XNetGetTitleXnAddr(&address);
    if (state == XNET_GET_XNADDR_PENDING || (state & XNET_GET_XNADDR_NONE))
        return 0;
    return ntohl(address.ina.s_addr);
}

// The account is typed on the console and only takes plain characters.
std::string Narrow(const wchar_t* text)
{
    std::string out;
    while (*text)
        out += static_cast<char>(*text++);
    return out;
}

}  // namespace

void NetworkAccountChanged() { s_ftp.Stop(); }  // the next pass starts it again

void NetworkStart()
{
    if (s_started)
        return;
    XNetStartupParams params = {};
    params.cfgSizeOfStruct = sizeof(params);
    // Lets a PC on the network, which has no keys of ours, connect.
    params.cfgFlags = XNET_STARTUP_BYPASS_SECURITY;
    s_startedUnplugged = !LinkUp();
    if (XNetStartup(&params) != 0)
        return;
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) {
        XNetCleanup();
        return;
    }
    s_started = true;
}

void NetworkStop()
{
    s_ftp.Stop();
    ClockSyncCancel();
    if (!s_started)
        return;
    s_started = false;
    WSACleanup();
    XNetCleanup();
}

bool NetworkReady() { return s_started && LinkUp() && Address() != 0; }

void NetworkUpdate()
{
    if (!s_started || !LinkUp())
        return;
    if (s_startedUnplugged) {
        // The cable has just gone in: start the whole network again.
        if (g_onlineStarted)
            XOnlineCleanup();
        NetworkStop();
        NetworkStart();
        if (g_onlineStarted) {
            XONLINE_STARTUP_PARAMS online = {};
            g_onlineStarted = SUCCEEDED(XOnlineStartup(&online));
        }
        return;
    }
    const DWORD address = Address();
    if (!address)
        return;
    const DWORD now = GetTickCount();
    if (!s_ftp.Running())
        s_ftp.Start(ConsoleDrives(), Narrow(FtpAccount(kFtpUser)).c_str(),
                    Narrow(FtpAccount(kFtpPassword)).c_str(), kFtpPort);
    if (!s_clockDone) {
        s_clockDone = true;
        ClockSyncStart();
    }
    ClockSyncUpdate(now);
    // While a file is moving, spend most of a frame on it.
    do {
        s_ftp.Update(address, GetTickCount());
    } while (s_ftp.Busy() && GetTickCount() - now < 12);
}
