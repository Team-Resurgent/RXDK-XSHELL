// Xbox Live accounts, written from the console's binary. Two calls are still the
// console's own, the ones that make an account and drop subscriptions: RXDK's
// library does not have them.
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "accounts.h"
#include "menu.h"
#include "variables.h"
#include "tables.h"
#include "live_account.h"
#include <xboxkrnl/xboxkrnl.h>
#include <xsystem.h>


// The library's object, and its call to drop a cached file.

extern "C" int __stdcall ReadXonlineSetting(const char* key, char* value,
                                             int size);


namespace {

const DWORD kLiveService = 5;
const DWORD kWaitLimit = 30000;
const HRESULT kTaskRunning = 0x001510F0;
const HRESULT kNoUser = static_cast<HRESULT>(0x80150006);
const HRESULT kCancelled = static_cast<HRESULT>(0x800704C7);
const HRESULT kTimedOut = static_cast<HRESULT>(0x80070102);
const HRESULT kNotContacted = static_cast<HRESULT>(0x80170001);
const HRESULT kNotFound = static_cast<HRESULT>(0x80070002);
const DWORD kErrorCount = 0x152;
const DWORD kMaxAccounts = 8;

// What an account is made for.
struct AccountOwner {
    wchar_t m_name[16];
    DWORD m_options;
    FILETIME m_birthday;
};
static_assert(sizeof(AccountOwner) == 0x2C);

const size_t kFormSize = 0x8DC;

HRESULT LastError()
{
    const DWORD error = GetLastError();
    return static_cast<long>(error) > 0 ? static_cast<HRESULT>((error & 0xFFFF) | 0x80070000)
                                        : static_cast<HRESULT>(error);
}

void CopyWide(BYTE* to, const wchar_t* from)
{
    wcscpy(reinterpret_cast<wchar_t*>(to), from);
}

void MakeAccountOwner(const XONLINE_USER* user, AccountOwner* owner)
{
    memset(owner, 0, sizeof(*owner));
    _snwprintf(owner->m_name, 16, L"%hs", user->szGamertag);
    owner->m_options = user->dwUserOptions;
    SYSTEMTIME born = {};
    born.wYear = 1970;
    born.wMonth = 1;
    born.wDay = 1;
    SystemTimeToFileTime(&born, &owner->m_birthday);
}

// The made-up details a test account is registered with. The offsets are the
// library's form, which RXDK's headers do not describe.
HRESULT FillAccountForm(const XONLINE_USER* user, BYTE* form, DWORD country)
{
    memset(form, 0, kFormSize);
    MakeWideAccountName(reinterpret_cast<wchar_t*>(form));
    MakeWideAccountName(reinterpret_cast<wchar_t*>(form + 0x80));
    form[0x500] = 0;
    for (DWORD i = 0; i < 0x18; ++i) {
        if (g_countries[i].m_id == country) {
            form[0x500] = static_cast<BYTE>(g_countries[i].m_code);
            break;
        }
    }
    // The strings after the country's name are its sample address.
    CopyWide(form + 0x100, LocalisedString(country + 1));
    CopyWide(form + 0x200, L"");
    CopyWide(form + 0x400, LocalisedString(country + 2));
    CopyWide(form + 0x480, LocalisedString(country + 3));
    CopyWide(form + 0x300, L"");
    CopyWide(form + 0x502, LocalisedString(country + 4));
    CopyWide(form + 0x522, LocalisedString(country + 5));
    CopyWide(form + 0x53A, LocalisedString(country + 6));
    wchar_t* mail = reinterpret_cast<wchar_t*>(form + 0x624);
    _snwprintf(mail, 0x81, L"%hs@xboxtest.com", user->szGamertag);
    for (; *mail; ++mail) {
        if (*mail == L' ')
            *mail = L'_';
    }
    const HRESULT hr = MakeWideAccountName(reinterpret_cast<wchar_t*>(form + 0x56A));
    form[0x5EA] = 0;
    CopyWide(form + 0x5EC, L"4111111111111111");  // the standard test card number
    SYSTEMTIME expires = {};
    GetSystemTime(&expires);
    expires.wYear = 2010;
    expires.wMonth = 2;
    expires.wDay = 15;
    SystemTimeToFileTime(&expires, reinterpret_cast<FILETIME*>(form + 0x61C));
    return hr;
}

}  // namespace

extern "C" HRESULT __stdcall ReadUsersOnDisk(void* users, DWORD* count)
{
    if (!users || !count)
        return E_INVALIDARG;
    *count = 0;
    memset(users, 0, kMaxAccounts * sizeof(XONLINE_USER));
    return _XOnlineGetUsersFromHD(static_cast<PXONLINE_USER>(users), count);
}

extern "C" HRESULT __stdcall RemoveUserFromDisk(void* user)
{
    return user ? _XOnlineRemoveUserFromHD(static_cast<PXONLINE_USER>(user)) : E_INVALIDARG;
}

extern "C" HRESULT __stdcall ReadUserOnUnit(DWORD port, DWORD slot, void* user, BOOL* found)
{
    if (!user)
        return E_INVALIDARG;
    memset(user, 0, sizeof(XONLINE_USER));
    HRESULT hr = _XOnlineGetUserFromMU(port, slot, static_cast<PXONLINE_USER>(user));
    if (hr >= 0 || hr == kNoUser) {
        if (hr == kNoUser) {
            hr = S_OK;
            if (found)
                *found = FALSE;
        } else if (found) {
            *found = TRUE;
        }
    }
    return hr;
}

extern "C" HRESULT __stdcall WriteUserToUnit(DWORD unit, void* user)
{
    return user ? _XOnlineSetUserInMU(static_cast<CHAR>(unit), static_cast<PXONLINE_USER>(user))
                : E_INVALIDARG;
}

extern "C" HRESULT __stdcall AddUserToDisk(void* user)
{
    return user ? _XOnlineAddUserToHD(static_cast<PXONLINE_USER>(user)) : E_INVALIDARG;
}

extern "C" HRESULT __stdcall ClearUnitUser(DWORD unit)
{
    XONLINE_USER nobody = {};
    return WriteUserToUnit(unit, &nobody);
}

extern "C" HRESULT __stdcall EndLogon()
{
    HRESULT hr = S_OK;
    if (g_logonTask) {
        hr = XOnlineTaskClose(g_logonTask);
        g_logonTask = nullptr;
    }
    if (g_logonEvent) {
        CloseHandle(g_logonEvent);
        g_logonEvent = nullptr;
    }
    return hr;
}

extern "C" HRESULT __stdcall MakeAccountName(char* name)
{
    if (!name)
        return E_INVALIDARG;
    BYTE address[6] = {};
    ULONG type = 0;
    ULONG size = 0;
    memset(name, 0, 16);
    if (ExQueryNonVolatileSetting(0x101, &type, address, sizeof(address), &size) < 0)
        return E_FAIL;
    for (int i = 0; i < 4; ++i)
        sprintf(name + i * 2, "%02x", address[2 + i]);
    srand(time(nullptr));
    char letters[7];
    for (int i = 6; i >= 0; --i)  // the console fills them from the last
        letters[i] = static_cast<char>('A' + (rand() & 0xFF) % 26);  // the console: 25, never Z
    memcpy(name + 8, letters, sizeof(letters));
    name[15] = '\0';
    return S_OK;
}

extern "C" HRESULT __stdcall MakeWideAccountName(wchar_t* name)
{
    if (!name)
        return E_INVALIDARG;
    char narrow[16];
    narrow[15] = 0;
    const HRESULT hr = MakeAccountName(narrow);
    if (hr >= 0)
        _swprintf(name, L"%hs", narrow);
    return hr;
}

extern "C" const wchar_t* __stdcall LiveErrorName(HRESULT hr)
{
    if (hr == kCancelled)
        return LocalisedString(0x2EE1);
    for (DWORD i = 0; i < kErrorCount; ++i) {
        if (g_liveErrors[i].m_code == hr)
            return g_liveErrors[i].m_name + 10;
    }
    return nullptr;
}

extern "C" const wchar_t* __stdcall ClusterName()
{
    char setting[0x108];
    if (ReadXonlineSetting("CLUSTER", setting, 0x104)) {
        setting[0x104] = 0;
        _swprintf(g_clusterName, L"%hs", setting);
        return g_clusterName;
    }
    // A code in the running executable's certificate.
    const BYTE* certificate = *reinterpret_cast<const BYTE* const*>(0x10118);
    const DWORD key = *reinterpret_cast<const DWORD*>(certificate + 0x1D4);
    for (int i = 0; i < 5; ++i) {
        if (g_clusters[i].m_key == key) {
            const wchar_t* name = LocalisedString(g_clusters[i].m_string);
            if (name)
                return name;
        }
    }
    return LocalisedString(0x83);
}

extern "C" BOOL __stdcall ClearSubscriptions()
{
    XONLINETASK_HANDLE logon = nullptr;
    XONLINETASK_HANDLE drop = nullptr;
    const DWORD service = kLiveService;
    const HANDLE event = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    if (!event)
        return FALSE;
    XONLINE_USER users[4] = {};
    BOOL done = FALSE;
    const auto wait = [&] {
        const DWORD result = WaitForSingleObject(event, kWaitLimit);
        return result != WAIT_FAILED && result != WAIT_TIMEOUT;
    };
    if (XOnlineLogon(users, &service, 1, event, &logon) >= 0) {
        bool signedOn = false;
        while (wait()) {
            if (XOnlineTaskContinue(logon)) {
                signedOn = XOnlineLogonTaskGetResults(logon) == kTaskRunning;
                break;
            }
        }
        if (signedOn && DropSubscriptions(event, &drop) >= 0) {
            while (wait()) {
                const HRESULT connection = XOnlineTaskContinue(logon);
                const HRESULT dropped = XOnlineTaskContinue(drop);
                if (dropped == 0 && connection == kTaskRunning)
                    continue;
                if (dropped >= 0)
                    done = connection >= 0;
                break;
            }
        }
    }
    if (drop)
        XOnlineTaskClose(drop);
    if (logon)
        XOnlineTaskClose(logon);
    CloseHandle(event);
    return done;
}

extern "C" BOOL __stdcall WriteDefaultNetworkConfig()
{
    BOOL done = TRUE;
    const HANDLE volume = XNetOpenConfigVolume();
    const bool open = volume != INVALID_HANDLE_VALUE && volume != nullptr;
    if (!open) {
        done = FALSE;
    } else {
        BYTE blank[0x1EC] = {};
        // Some machine accounts are kept twelve sectors further on.
        ULONGLONG machine = 0;
        _XOnlineGetMachineID(&machine);
        const DWORD sector = (machine >> 32) == 0x56525347 ? 12 : 0;
        if (!XNetSaveConfigSector(volume, sector + 1, blank, sizeof(blank)))
            done = FALSE;
        XNetCloseConfigVolume(volume);
    }
    return done;
}

namespace {

BOOL DeleteCacheFiles(DWORD first, DWORD second)
{
    BOOL done = TRUE;
    HRESULT hr = _XOnlineDeleteCacheFile(first);
    if (hr < 0 && hr != kNotFound)
        done = FALSE;
    hr = _XOnlineDeleteCacheFile(second);
    if (hr < 0 && hr != kNotFound)
        done = FALSE;
    return done;
}

}  // namespace

extern "C" BOOL __stdcall DeleteLiveCacheAccounts()
{
    return DeleteCacheFiles(XONLINE_CACHE_USER_TICKETS, XONLINE_CACHE_SERVICE_TICKETS);
}

extern "C" BOOL __stdcall DeleteLiveCacheOther()
{
    return DeleteCacheFiles(XONLINE_CACHE_LICENSING, XONLINE_CACHE_BILLING);
}

// Waits on the task for as long as the event keeps being signalled and, when
// there is a second task, until that one finishes.
extern "C" HRESULT __stdcall PumpLiveTask(CProgressControl* progress, XONLINETASK_HANDLE task,
                                           XONLINETASK_HANDLE other, DWORD message,
                                           HANDLE event)
{
    const wchar_t* format = LocalisedString(message);
    const DWORD start = GetTickCount();
    DWORD signalled = start;
    HRESULT hr = S_OK;
    HRESULT connection = S_OK;
    do {
        const DWORD waited = WaitForSingleObject(event, 200);
        const DWORD now = GetTickCount();
        if (waited == WAIT_OBJECT_0) {
            signalled = now;
            hr = XOnlineTaskContinue(task);
            connection = hr;
            if (other)
                hr = XOnlineTaskContinue(other);
            else
                connection = kTaskRunning;
        }
        // Backwards, as the console has it: this limit never runs out.
        if (static_cast<int>(signalled - now) > static_cast<int>(kWaitLimit))
            return kTimedOut;
        if (progress->Cancelled())
            return kCancelled;
        wchar_t text[0x400];
        _swprintf(text, format, (now - start) / 1000);
        progress->SetText(text);
        // The console also stops here if the first wait was not signalled.
    } while (!hr && connection == kTaskRunning);
    return hr;
}

extern "C" HRESULT __stdcall StartLogon(CProgressControl* progress)
{
    g_logonEvent = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    if (!g_logonEvent)
        return LastError();
    XONLINE_USER users[4] = {};
    const DWORD service = kLiveService;
    HRESULT hr = XOnlineLogon(users, &service, 1, g_logonEvent, &g_logonTask);
    if (hr >= 0) {
        hr = PumpLiveTask(progress, g_logonTask, nullptr, 0x118B, g_logonEvent);
        if (hr >= 0)
            hr = XOnlineLogonTaskGetResults(g_logonTask);
        if (hr < 0) {
            XOnlineTaskClose(g_logonTask);
            g_logonTask = nullptr;
        }
    }
    if (hr < 0) {
        CloseHandle(g_logonEvent);
        g_logonEvent = nullptr;
    }
    return hr;
}

// Signs on, then probes the service until it answers.
extern "C" HRESULT __stdcall TestLiveConnection(CProgressControl* progress, XNQOSINFO* result)
{
    XNQOS* qos = nullptr;
    HRESULT hr = StartLogon(progress);
    if (hr < 0)
        return hr;
    XONLINE_SERVICE_INFO service = {};
    hr = XOnlineGetServiceInfo(kLiveService, &service);
    if (hr >= 0) {
        const int error = XNetQosLookup(0, nullptr, nullptr, nullptr, 1, &service.serviceIP,
                                        &service.dwServiceID, 20, 0, 0, nullptr, &qos);
        if (error) {
            hr = error > 0 ? static_cast<HRESULT>((error & 0xFFFF) | 0x80070000) : error;
        } else {
            const DWORD start = GetTickCount();
            const wchar_t* format = LocalisedString(0x93);
            while (qos->cxnqosPending) {
                const DWORD elapsed = (GetTickCount() - start) / 1000;
                if (format) {
                    wchar_t text[0x400];
                    _swprintf(text, format, elapsed);
                    progress->SetText(text);
                }
                const DWORD waited = WaitForSingleObject(g_logonEvent, 100);
                GetTickCount();
                if (waited == WAIT_OBJECT_0) {
                    hr = XOnlineTaskContinue(g_logonTask);
                    if (hr != kTaskRunning)
                        break;
                    hr = S_OK;
                }
                if (progress->Cancelled()) {
                    hr = kCancelled;
                    break;
                }
            }
        }
        if (hr >= 0) {
            if (!(qos->axnqosinfo[0].bFlags & XNET_XNQOSINFO_TARGET_CONTACTED))
                hr = kNotContacted;
            if (hr >= 0)
                memcpy(result, &qos->axnqosinfo[0], sizeof(XNQOSINFO));
        }
    }
    if (qos) {
        XNetQosRelease(qos);
        qos = nullptr;
    }
    EndLogon();
    return hr;
}

// Registers `user` as a new account, then signs on once with it.
extern "C" HRESULT __stdcall CreateTestAccount(CProgressControl* progress, XONLINE_USER* user,
                                                DWORD country)
{
    XONLINE_USER existing[kMaxAccounts];
    DWORD count;
    HRESULT hr = ReadUsersOnDisk(existing, &count);
    if (hr < 0)
        return hr;
    if (count == kMaxAccounts)
        return E_FAIL;
    hr = StartLogon(progress);
    if (hr < 0) {
        EndLogon();
        return hr;
    }
    AccountOwner owner;
    BYTE form[kFormSize];
    MakeAccountOwner(user, &owner);
    hr = FillAccountForm(user, form, country);
    if (hr >= 0) {
        const HANDLE event = CreateEventA(nullptr, FALSE, FALSE, nullptr);
        if (event) {
            XONLINETASK_HANDLE task = nullptr;
            hr = CreateOwnerAccount(&owner, form, event, &task);
            if (hr >= 0) {
                hr = PumpLiveTask(progress, g_logonTask, task, 0x11AA, event);
                if (hr >= 0)
                    hr = CreateOwnerAccountResults(task, user);
                XOnlineTaskClose(task);
            }
            CloseHandle(event);
        } else {
            hr = LastError();
        }
    }
    EndLogon();
    if (hr < 0)
        return hr;

    const HANDLE event = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    if (event) {
        XONLINETASK_HANDLE task = nullptr;
        XONLINE_USER users[4] = {};
        const DWORD service = kLiveService;
        memcpy(&users[0], user, sizeof(XONLINE_USER));
        if (XOnlineLogon(users, &service, 1, event, &task) >= 0) {
            PumpLiveTask(progress, task, nullptr, 0x11D3, event);
            XOnlineTaskClose(task);
        }
        CloseHandle(event);
    }
    DeleteLiveCacheAccounts();
    return hr;
}
