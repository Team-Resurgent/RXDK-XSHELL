// The Xbox Live account requests the launcher makes that RXDK's XOnline does
// not offer. Each starts an upload to the account service and returns its task,
// which XOnlineTaskContinue and XOnlineTaskClose drive like any other. Only one
// of each may be running: its buffers are its own.
#pragma once
#include <xtl.h>
#include <xonline.h>

extern "C" HRESULT __stdcall CreateOwnerAccount(const void* owner, const void* form, HANDLE event,
                                                XONLINETASK_HANDLE* task);
// Once the task has succeeded: saves the new user on the hard disk and copies it.
extern "C" HRESULT __stdcall CreateOwnerAccountResults(XONLINETASK_HANDLE task, void* user);
extern "C" HRESULT __stdcall DropSubscriptions(HANDLE event, XONLINETASK_HANDLE* task);
extern "C" HRESULT __stdcall TroubleshootAccount(DWORD user, HANDLE event,
                                                 XONLINETASK_HANDLE* task);
extern "C" HRESULT __stdcall TroubleshootAccountResults(XONLINETASK_HANDLE task, void* status);
extern "C" HRESULT __stdcall SetUserAccountStatus(DWORD user, const void* status, int apply,
                                                  HANDLE event, XONLINETASK_HANDLE* task);
extern "C" HRESULT __stdcall SetUserSettings(DWORD user, DWORD value, HANDLE event,
                                             XONLINETASK_HANDLE* task);
