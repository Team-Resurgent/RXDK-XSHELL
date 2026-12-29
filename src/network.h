// What the launcher does on the local network beyond the console's: plain sockets,
// the FTP server and setting the clock from the internet.
#pragma once
#include <xtl.h>

class FtpFiles;

// Before XOnlineStartup, and again after anything that stopped the network.
void NetworkStart();
// Before XOnlineCleanup.
void NetworkStop();
// Once a pass of the main loop.
void NetworkUpdate();
// The FTP user or password changed: everyone signs in again.
void NetworkAccountChanged();

FtpFiles* ConsoleDrives();  // ftp_drives.cpp

enum ClockSyncState {
    kClockNotSynced,
    kClockNoCable,
    kClockNoNetwork,
    kClockSyncing,
    kClockSynced,
    kClockFailed,
};

// clock_sync.cpp: asks an internet time server, without waiting.
void ClockSyncStart();
void ClockSyncCancel();
void ClockSyncUpdate(DWORD now);
ClockSyncState ClockSyncStatus();
// The network is up with an address.
bool NetworkReady();
// clock_setting.cpp: the menu entry shows the status again.
void ClockSettingChanged();
