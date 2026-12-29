// Xbox Live accounts: reading and writing them on the hard disk and memory units,
// signing on, testing the connection and making a test account.
#pragma once

#include <xtl.h>
#include <xonline.h>

#include "popups.h"

// An account as the hard disk and memory units hold it (XONLINE_USER, 0x70 bytes).
extern "C" HRESULT __stdcall ReadUsersOnDisk(void* users, DWORD* count);
extern "C" HRESULT __stdcall RemoveUserFromDisk(void* user);
// Succeeds with `found` clear for a unit with no account.
extern "C" HRESULT __stdcall ReadUserOnUnit(DWORD port, DWORD slot, void* user,
                                             BOOL* found);
extern "C" HRESULT __stdcall WriteUserToUnit(DWORD unit, void* user);
extern "C" HRESULT __stdcall AddUserToDisk(void* user);
extern "C" HRESULT __stdcall ClearUnitUser(DWORD unit);

// Closes the signing-on task and its event.
extern "C" HRESULT __stdcall EndLogon();
// Fills 8 hex digits of the console's network address and 7 random letters.
extern "C" HRESULT __stdcall MakeAccountName(char* name);
extern "C" HRESULT __stdcall MakeWideAccountName(wchar_t* name);
// An error's name, or null for one not listed.
extern "C" const wchar_t* __stdcall LiveErrorName(HRESULT hr);
// The name of the back end the console talks to.
extern "C" const wchar_t* __stdcall ClusterName();

// Signs on with no accounts and drops their subscriptions.
extern "C" BOOL __stdcall ClearSubscriptions();
extern "C" BOOL __stdcall WriteDefaultNetworkConfig();
extern "C" BOOL __stdcall DeleteLiveCacheAccounts();
extern "C" BOOL __stdcall DeleteLiveCacheOther();

// The next three show their progress in `progress` and stop if it is cancelled.
extern "C" HRESULT __stdcall PumpLiveTask(CProgressControl* progress, XONLINETASK_HANDLE task,
                                           XONLINETASK_HANDLE other, DWORD message,
                                           HANDLE event);
extern "C" HRESULT __stdcall StartLogon(CProgressControl* progress);
extern "C" HRESULT __stdcall TestLiveConnection(CProgressControl* progress,
                                                 XNQOSINFO* result);
extern "C" HRESULT __stdcall CreateTestAccount(CProgressControl* progress, XONLINE_USER* user,
                                                DWORD country);
