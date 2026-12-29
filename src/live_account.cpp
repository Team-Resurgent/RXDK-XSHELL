// The account requests, written from the console's binary. The request and
// response layouts are the console's, byte for byte.
#include "live_account.h"

#include <string.h>
#include <xsystem.h>


namespace {

const DWORD kAccountService = 5;
const DWORD kTimeout = 180000;

// An XONLINE_USER, by the offsets these requests read and write.
const DWORD kUserSize = 0x70;
const DWORD kUserId = 0x00, kUserFlags = 0x08, kUserName = 0x0c, kUserOptions = 0x1c,
            kUserPasscode = 0x20;

// One request's buffers, which have to last as long as its task.
template <int Request, int Response>
struct Upload {
    BYTE request[Request];
    BYTE response[Response];
    DWORD received;

    HRESULT Send(const char* page, DWORD size, HANDLE event, XONLINETASK_HANDLE* task)
    {
        memset(response, 0, sizeof(response));
        received = sizeof(response);
        return XOnlineUploadFromMemory(kAccountService, page, response, &received, nullptr, 0,
                                       request, size, kTimeout, event, task);
    }
};

Upload<0x1232, 0x244> s_create;
Upload<0x8, 0x200> s_drop;
Upload<0x10, 0x220> s_troubleshoot;
Upload<0x2c, 0x200> s_status;
Upload<0x0a, 0x200> s_settings;
BYTE s_newUser[kUserSize];

// What a finished task came to; XONLINETASK_S_RUNNING if it has not.
HRESULT Outcome(XONLINETASK_HANDLE task) { return XOnlineTaskContinue(task); }

// The signed-on user a request is about, with its id put at the start of the
// request. A request needs that user's saved key.
HRESULT PutUser(DWORD index, BYTE* request, BYTE** user, bool mustExist = true)
{
    BYTE* users = reinterpret_cast<BYTE*>(XOnlineGetLogonUsers());
    if (!users)
        return 0x80150002;  // no one is signed on
    *user = users + index * kUserSize;
    memcpy(request, *user + kUserId, 8);
    ULONGLONG id;
    memcpy(&id, request, 8);
    if (!id && mustExist)
        return 0x80150003;  // no such user
    if (!_XOnlineIsUserCredentialPresent(reinterpret_cast<PXONLINE_USER>(*user)))
        return 0x8015000d;  // the user's key is not saved
    return S_OK;
}

// A string as its length in bytes and then its UTF-8, with no terminator. The
// length goes in `length` if given; returns the byte after the string.
BYTE* PutText(WORD* length, BYTE* to, const BYTE* text)
{
    const wchar_t* wide = reinterpret_cast<const wchar_t*>(text);
    const int count = lstrlenW(wide);
    int bytes = 0;
    if (*wide) {
        const int room = count * 3 > 0xffff ? count * 3 : 0xffff;
        bytes = WideCharToMultiByte(CP_UTF8, 0, wide, count, reinterpret_cast<char*>(to), room,
                                    nullptr, nullptr);
        if (bytes < 0 || bytes > 0xffff)
            bytes = 0;
    }
    if (length)
        memcpy(length, &bytes, sizeof(WORD));
    return to + static_cast<WORD>(bytes);
}

BYTE* AddText(BYTE* to, const BYTE* text)
{
    return PutText(reinterpret_cast<WORD*>(to), to + sizeof(WORD), text);
}

// Where each text of the payment form starts, in the order they are sent.
const WORD kPaymentTexts[] = {0x000, 0x080, 0x100, 0x200, 0x300, 0x400, 0x480, 0x502, 0x522,
                              0x53a, 0x552, 0x56a, 0x5ec, 0x624, 0x726, 0x7a6, 0x826, 0x8a6};

}  // namespace

extern "C" HRESULT __stdcall CreateOwnerAccount(const void* owner, const void* form, HANDLE event,
                                                XONLINETASK_HANDLE* task)
{
    const BYTE* account = static_cast<const BYTE*>(owner);
    const BYTE* payment = static_cast<const BYTE*>(form);
    BYTE* request = s_create.request;
    *task = nullptr;
    memset(request, 0, sizeof(s_create.request));

    ULONGLONG machine;
    const HRESULT hr = _XOnlineGetMachineID(&machine);
    if (FAILED(hr))
        return hr;
    memcpy(request + 0x00, &machine, 8);
    memcpy(request + 0x0c, account + 0x24, 8);
    request[0x14] = payment[0x8da];
    request[0x15] = payment[0x8db];
    request[0x16] = payment[0x500];
    const WORD language = static_cast<WORD>(XGetLanguage());
    memcpy(request + 0x17, &language, 2);
    request[0x19] = payment[0x5ea];
    memcpy(request + 0x1a, payment + 0x61c, 8);

    BYTE* at = AddText(request + 0x22, account);  // the gamertag
    for (WORD offset : kPaymentTexts)
        at = AddText(at, payment + offset);

    // The user the reply will complete: its name and, if it has one, passcode.
    memset(s_newUser, 0, sizeof(s_newUser));
    PutText(nullptr, s_newUser + kUserName, account);
    if (account[0x20]) {
        s_newUser[kUserOptions] |= 1;
        memcpy(s_newUser + kUserPasscode, account + 0x20, 4);
    }
    return s_create.Send("/xuacs/createowneracct.ashx", static_cast<DWORD>(at - request), event,
                         task);
}

extern "C" HRESULT __stdcall CreateOwnerAccountResults(XONLINETASK_HANDLE task, void* user)
{
    HRESULT hr = Outcome(task);
    if (hr == XONLINETASK_S_RUNNING)
        return 0x80150009;  // still running
    if (FAILED(hr))
        return hr;

    // The reply: the user's id, domain, realm and key, then when it was made.
    const BYTE* reply = s_create.response;
    memcpy(s_newUser + kUserId, reply + 0x00, 8);
    memcpy(s_newUser + 0x50, reply + 0x08, 0x10);
    memcpy(s_newUser + 0x24, reply + 0x18, 0x14);
    memcpy(s_newUser + 0x38, reply + 0x2c, 0x18);
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    ULONGLONG time = (static_cast<ULONGLONG>(now.dwHighDateTime) << 32) | now.dwLowDateTime;
    // In two-second units from the start of 2002, as saved users are stamped.
    const DWORD stamp =
        static_cast<DWORD>((time + 0xfe40a38d010495a0ULL) / 20000000);
    memcpy(s_newUser + 0x60, &stamp, 4);

    hr = _XOnlineAddUserToHD(reinterpret_cast<PXONLINE_USER>(s_newUser));
    if (FAILED(hr))
        return hr;
    if (user)
        memcpy(user, s_newUser, kUserSize);
    return XONLINETASK_S_SUCCESS;
}

extern "C" HRESULT __stdcall DropSubscriptions(HANDLE event, XONLINETASK_HANDLE* task)
{
    *task = nullptr;
    ULONGLONG machine = 0;
    _XOnlineGetMachineID(&machine);
    memcpy(s_drop.request, &machine, 8);
    return s_drop.Send("/xuacs/clearsubscriptions.ashx", sizeof(s_drop.request), event, task);
}

extern "C" HRESULT __stdcall TroubleshootAccount(DWORD index, HANDLE event,
                                                 XONLINETASK_HANDLE* task)
{
    *task = nullptr;
    BYTE* user;
    HRESULT hr = PutUser(index, s_troubleshoot.request, &user);
    if (hr != S_OK)
        return hr;
    ULONGLONG machine;
    hr = _XOnlineGetMachineID(&machine);
    if (FAILED(hr))
        return hr;
    memcpy(s_troubleshoot.request + 8, &machine, 8);
    return s_troubleshoot.Send("/xuacs/troubleshootaccount.ashx", sizeof(s_troubleshoot.request),
                               event, task);
}

extern "C" HRESULT __stdcall TroubleshootAccountResults(XONLINETASK_HANDLE task, void* status)
{
    const HRESULT hr = Outcome(task);
    if (SUCCEEDED(hr) && status)
        memcpy(status, s_troubleshoot.response, 0x20);
    return hr;
}

extern "C" HRESULT __stdcall SetUserAccountStatus(DWORD index, const void* status, int apply,
                                                  HANDLE event, XONLINETASK_HANDLE* task)
{
    *task = nullptr;
    BYTE* user;
    const HRESULT hr = PutUser(index, s_status.request, &user, false);  // as the console
    if (hr != S_OK)
        return hr;
    memcpy(s_status.request + 0x08, status, 0x20);
    memcpy(s_status.request + 0x28, &apply, 4);
    return s_status.Send("/xuacs/setuseraccountstatus.ashx", sizeof(s_status.request), event, task);
}

extern "C" HRESULT __stdcall SetUserSettings(DWORD index, DWORD value, HANDLE event,
                                             XONLINETASK_HANDLE* task)
{
    *task = nullptr;
    BYTE* user;
    const HRESULT hr = PutUser(index, s_settings.request, &user);
    if (hr != S_OK)
        return hr;
    const WORD settings = static_cast<WORD>(value >> 16);
    memcpy(s_settings.request + 8, &settings, 2);
    // The signed-on user takes the new settings at once; its other flags stay.
    DWORD flags;
    memcpy(&flags, user + kUserFlags, 4);
    flags = ((flags ^ value) & 0xffff) ^ value;
    memcpy(user + kUserFlags, &flags, 4);
    // Cached service tickets hold the old settings.
    _XOnlineDeleteCacheFile(XONLINE_CACHE_SERVICE_TICKETS);
    return s_settings.Send("/xuacs/setusersettings.ashx", sizeof(s_settings.request), event, task);
}
