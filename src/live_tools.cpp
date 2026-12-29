// The Xbox Live tools: clearing the console's Live configuration, making a test
// account, deleting every account, and managing the accounts on the hard disk
// and memory units. Written from the console's binary.
//
// Passing a null handler or a failed call back to the menu system behaves as the
// console does: the screen goes back.
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <wctype.h>

#include <xtl.h>
#include <xonline.h>

#include "letters.h"
#include "accounts.h"
#include "dialogs.h"
#include "storage.h"
#include "wipe.h"
#include "value_popups.h"
#include "saved_settings.h"
#include "variables.h"
#include "tables.h"
#include "vtables.h"
#include "descriptions.h"
#include "typeinfo.h"
#include "live_account.h"
#include "creators.h"
#include "network.h"
#include <xsystem.h>
#include "theme_colours.h"

// -- still original ----------------------------------------------------------

extern "C" DWORD g_accountsStale;

extern "C" void __thiscall DestructStringValue(void* value);
extern "C" int ShutDown();
extern "C" HRESULT __stdcall RegisterScreenType(const void* type);


namespace {

const int kChosenNothing = 0xBBA;
const int kUnitGone = 0xBC2;
const HRESULT kCancelled = static_cast<HRESULT>(0x800704C7);
const DWORD kDiskEntry = 0x1265;       // the hard disk in the unit chooser
const DWORD kFirstUnitEntry = 0x125D;
const DWORD kMaxAccounts = 8;

// The XONLINE_USER fields the headers name differently.
const wchar_t* const kNoText = L"";
BYTE* AccountBytes(XONLINE_USER* user) { return reinterpret_cast<BYTE*>(user); }
DWORD& AccountWord(XONLINE_USER* user, int offset)
{
    return *reinterpret_cast<DWORD*>(reinterpret_cast<BYTE*>(user) + offset);
}
const char* Gamertag(const XONLINE_USER* user)
{
    return reinterpret_cast<const char*>(user) + 0x0C;
}
// Where an account is, when its options say it is on a memory unit.
int UnitPort(DWORD options) { return static_cast<int>((options >> 29) & 3) + 1; }
wchar_t UnitSlot(DWORD options) { return (options & 0x10000000) ? L'B' : L'A'; }

HRESULT LastError()
{
    const DWORD error = GetLastError();
    return static_cast<long>(error) > 0 ? static_cast<HRESULT>((error & 0xFFFF) | 0x80070000)
                                        : static_cast<HRESULT>(error);
}

void AppendText(wchar_t* text, size_t size, const wchar_t* more)
{
    const size_t length = wcslen(text);
    if (length + 1 < size) {
        wcsncpy(text + length, more, size - length - 1);
        text[size - 1] = 0;
    }
}

}  // namespace

// What the service says about an account.
#pragma pack(push, 2)
struct AccountStatus {
    DWORD m_first;           // 00  the two flags that can be turned on and off
    DWORD m_second;          // 04
    FILETIME m_billingDate;  // 08
    WORD m_billing;          // 10  days; 0 for none
    FILETIME m_otherDate;    // 12
    WORD m_other;            // 1a
    HRESULT m_status;        // 1c
};
#pragma pack(pop)
static_assert(sizeof(AccountStatus) == 0x20);

// -- the screens with nothing to show ----------------------------------------

// Clears everything the console knows about Xbox Live, after asking.
class CLiveToolsClearConfig : public CMenuScreen {
public:
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CLiveToolsClearConfig** created);
    bool HandleButtonBody(int button);
    int GetButtonHintBody(int kind);
    void DrawBody(void* context);
    void HandleInputBody(void* a, DWORD b);
    void OnEnterBody();
    void OnPopupResultBody(int result, void* context);

    void Start();
    static int __stdcall Clear(void* progress, void* screen);
    void ShowResult(DWORD failed);
};

bool CLiveToolsClearConfig::HandleButtonBody(int) { return true; }
int CLiveToolsClearConfig::GetButtonHintBody(int) { return 0; }
void CLiveToolsClearConfig::DrawBody(void*) {}
void CLiveToolsClearConfig::HandleInputBody(void*, DWORD) {}

HRESULT __stdcall CLiveToolsClearConfig::Create(void*, const ControlDescription*,
                                                 CLiveToolsClearConfig** created)
{
    *created = nullptr;
    CLiveToolsClearConfig* screen =
        static_cast<CLiveToolsClearConfig*>(xs_new(sizeof(CLiveToolsClearConfig)));
    if (!screen)
        return E_OUTOFMEMORY;
    screen->m_title = nullptr;
    *reinterpret_cast<void* const**>(screen) = CLiveToolsClearConfig_vtable;
    *created = screen;
    return S_OK;
}

void CLiveToolsClearConfig::OnEnterBody()
{
    if (!ShowMessage(g_menuSystem, g_confirmDescription, 0x1194, 0, kChosenNothing, 0))
        g_menuSystem->Back();
}

void CLiveToolsClearConfig::OnPopupResultBody(int result, void* context)
{
    switch (reinterpret_cast<DWORD>(context)) {
    case 0:
        if (result == kChosenNothing)
            g_menuSystem->Back();
        else
            Start();
        break;
    case 1:
        ShowResult(result);
        break;
    case 2:
        g_menuSystem->Back();
        break;
    }
}

void CLiveToolsClearConfig::Start()
{
    ShowProgress(g_menuSystem, g_progressDescription, LocalisedString(0x1197), nullptr,
                 LocalisedString(0x1198), 0, reinterpret_cast<void*>(Clear), this,
                 reinterpret_cast<void*>(1), nullptr);
}

// The result has a bit for each part that failed.
int __stdcall CLiveToolsClearConfig::Clear(void*, void*)
{
    int failed = 0;
    if (!ClearSubscriptions())
        failed = 4;
    if (!DeleteLiveCacheAccounts())
        failed |= 1;
    if (!DeleteLiveCacheOther())
        failed |= 2;
    if (!WriteDefaultNetworkConfig())
        failed |= 8;
    NetworkStop();
    const HRESULT cleanup = XOnlineCleanup();
    RemoveDirectoryTree(nullptr, "c:\\cache", nullptr);
    if (FAILED(cleanup)) {
        failed |= 0x10;
    } else {
        XONLINE_STARTUP_PARAMS startup = {};
        NetworkStart();
        if (FAILED(XOnlineStartup(&startup)))
            failed |= 0x20;
    }
    AsSavedSettings(g_settings)->SetLastGamertag(kNoText);
    return failed;
}

void CLiveToolsClearConfig::ShowResult(DWORD failed)
{
    wchar_t text[0x800] = {};
    AppendText(text, 0x800, LocalisedString(failed ? 0x1196 : 0x1195));
    for (DWORD bit = 0; bit < 6; ++bit) {
        if (failed & (1u << bit))
            AppendText(text, 0x800, LocalisedString(0x1199 + bit));
    }
    if (!AskConfirm(g_menuSystem, g_messageDescription, text, reinterpret_cast<void*>(2), 0,
                    nullptr))
        g_menuSystem->Back();
}

// Removes every account from the hard disk and the memory units, after asking.
class CLiveToolsDeleteAllAccounts : public CMenuScreen {
public:
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CLiveToolsDeleteAllAccounts** created);
    bool HandleButtonBody(int button);
    int GetButtonHintBody(int kind);
    void DrawBody(void* context);
    void HandleInputBody(void* a, DWORD b);
    void OnEnterBody();
    void OnPopupResultBody(int result, void* context);

    void Start();
    static int __stdcall Delete(void* progress, void* screen);
    void ShowResult(DWORD counts);

    DWORD m_unused;  // 0c
};

static_assert(sizeof(CLiveToolsDeleteAllAccounts) == 0x10);

bool CLiveToolsDeleteAllAccounts::HandleButtonBody(int) { return true; }
int CLiveToolsDeleteAllAccounts::GetButtonHintBody(int) { return 0; }
void CLiveToolsDeleteAllAccounts::DrawBody(void*) {}
void CLiveToolsDeleteAllAccounts::HandleInputBody(void*, DWORD) {}

HRESULT __stdcall CLiveToolsDeleteAllAccounts::Create(void*, const ControlDescription*,
                                                       CLiveToolsDeleteAllAccounts** created)
{
    *created = nullptr;
    CLiveToolsDeleteAllAccounts* screen = static_cast<CLiveToolsDeleteAllAccounts*>(
        xs_new(sizeof(CLiveToolsDeleteAllAccounts)));
    if (!screen)
        return E_OUTOFMEMORY;
    screen->m_title = nullptr;
    *reinterpret_cast<void* const**>(screen) = CLiveToolsDeleteAllAccounts_vtable;
    *created = screen;
    return S_OK;
}

void CLiveToolsDeleteAllAccounts::OnEnterBody()
{
    if (!ShowMessage(g_menuSystem, g_confirmDescription, 0x11EE, 0, kChosenNothing, 0))
        g_menuSystem->Back();
}

void CLiveToolsDeleteAllAccounts::OnPopupResultBody(int result, void* context)
{
    switch (reinterpret_cast<DWORD>(context)) {
    case 0:
        if (result == kChosenNothing)
            g_menuSystem->Back();
        else
            Start();
        break;
    case 1:
        ShowResult(result);
        break;
    case 2:
        g_menuSystem->Back();
        break;
    }
}

void CLiveToolsDeleteAllAccounts::Start()
{
    ShowProgress(g_menuSystem, g_progressDescription, LocalisedString(0x11EF), nullptr,
                 LocalisedString(0x11F0), 0, reinterpret_cast<void*>(Delete), this,
                 reinterpret_cast<void*>(1), nullptr);
}

// The result packs what was found and removed:
//   bit 0       the hard disk could not be read
//   bits 1-4    accounts on the hard disk      bits 5-8    of those, removed
//   bits 9-12   accounts on memory units       bits 13-16  of those, removed
int __stdcall CLiveToolsDeleteAllAccounts::Delete(void*, void*)
{
    XONLINE_USER users[kMaxAccounts];
    DWORD count = 0;
    DWORD result = 1;
    if (SUCCEEDED(ReadUsersOnDisk(users, &count))) {
        result = (count & 0xF) << 1;
        for (DWORD i = 0; i < count; ++i) {
            if (SUCCEEDED(RemoveUserFromDisk(&users[i])))
                result ^= (((result & ~0x1Fu) + 0x20) ^ result) & 0x1E0;
        }
    }
    for (int i = 0; i < kMemoryUnits; ++i) {
        CMemoryUnit& unit = MemoryUnits()[i];
        if (!(g_insertedUnits & g_unitBits[i]) || !unit.m_formatted || !unit.m_mounted)
            continue;
        XONLINE_USER user;
        BOOL found = FALSE;
        if (FAILED(ReadUserOnUnit(unit.m_port, unit.m_slot, &user, &found)) || !found)
            continue;
        result ^= (((result & ~0x1FFu) + 0x200) ^ result) & 0x1E00;
        if (SUCCEEDED(ClearUnitUser(static_cast<BYTE>(unit.m_letter))))
            result ^= (((result & ~0x1FFFu) + 0x2000) ^ result) & 0x1E000;
    }
    return result;
}

void CLiveToolsDeleteAllAccounts::ShowResult(DWORD counts)
{
    wchar_t text[0x800] = {};
    const DWORD onDisk = (counts >> 1) & 0xF;
    if (counts & 1) {
        wcsncpy(text, LocalisedString(0x11F1), 0x800);
    } else if (!onDisk) {
        wcsncpy(text, LocalisedString(0x11F2), 0x800);
    } else {
        const DWORD removed = (counts >> 5) & 0xF;
        if (onDisk == removed)
            _snwprintf(text, 0x800, LocalisedString(0x11F3), onDisk);
        else
            _snwprintf(text, 0x800, LocalisedString(0x11F4), onDisk - removed, onDisk);
    }
    text[0x7FF] = 0;

    const size_t length = wcslen(text);
    wchar_t* end = text + length;
    const size_t left = 0x800 - length;
    const DWORD onUnits = (counts >> 9) & 0xF;
    if (!onUnits) {
        wcsncpy(end, LocalisedString(0x11F5), left);
    } else {
        const DWORD removed = (counts >> 13) & 0xF;
        if (onUnits == removed)
            _snwprintf(end, left, LocalisedString(0x11F6), onUnits);
        else
            _snwprintf(end, left, LocalisedString(0x11F7), onUnits - removed, onUnits);
    }
    text[0x7FF] = 0;
    if (!AskConfirm(g_menuSystem, g_messageDescription, text, reinterpret_cast<void*>(2), 0,
                    nullptr))
        g_menuSystem->Back();
}

// -- making a test account ----------------------------------------------------

// Whether a gamertag can be used; `final` is false while it is being typed.
bool __stdcall CheckGamertag(const wchar_t* text, int final);

bool __stdcall CheckGamertag(const wchar_t* text, int final)
{
    DWORD refusal = 0;
    if (!IsLetter(text[0]))  // a letter first
        refusal = 0x11AD;
    if (wcslen(text) >= 16)
        refusal = 0x11AE;
    if (final && text[0] && text[wcslen(text) - 1] == L' ')
        refusal = 0x11AF;
    if (!refusal)
        return true;
    g_menuSystem->SetHelpText(LocalisedString(refusal), 0, colour::kErrorText);
    return false;
}

// Asks for a name, a passcode and a country, one after another.
class CLiveToolsCreateAccount : public CMenuScreen {
public:
    CLiveToolsCreateAccount* Construct();
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CLiveToolsCreateAccount** created);
    bool HandleButtonBody(int button);
    int GetButtonHintBody(int kind);
    void DrawBody(void* context);
    void HandleInputBody(void* a, DWORD b);
    void OnEnterBody();
    void OnPopupResultBody(int result, void* context);

    void Leave();
    void AskPasscode();
    void AskShutDown();
    void Start();
    static int __stdcall Make(void* progress, void* screen);
    void ShowResult(HRESULT result);

    wchar_t m_name[16];     // 0c  as it was last saved
    CStringValue* m_text;   // 2c  the keyboard
    CValueItem* m_passcode; // 30
    DWORD m_country;        // 34
};

static_assert(sizeof(CLiveToolsCreateAccount) == 0x38);

bool CLiveToolsCreateAccount::HandleButtonBody(int) { return true; }
int CLiveToolsCreateAccount::GetButtonHintBody(int) { return 0; }
void CLiveToolsCreateAccount::DrawBody(void*) {}
void CLiveToolsCreateAccount::HandleInputBody(void*, DWORD) {}

CLiveToolsCreateAccount* CLiveToolsCreateAccount::Construct()
{
    m_title = nullptr;
    *reinterpret_cast<void* const**>(this) = CLiveToolsCreateAccount_vtable;
    m_text = nullptr;
    m_passcode = nullptr;
    m_country = 0;
    return this;
}

HRESULT __stdcall CLiveToolsCreateAccount::Create(void*, const ControlDescription*,
                                                   CLiveToolsCreateAccount** created)
{
    *created = nullptr;
    void* memory = xs_new(sizeof(CLiveToolsCreateAccount));
    if (!memory)
        return E_OUTOFMEMORY;
    *created = static_cast<CLiveToolsCreateAccount*>(memory)->Construct();
    return S_OK;
}

void CLiveToolsCreateAccount::OnEnterBody()
{
    XONLINE_USER users[kMaxAccounts];
    DWORD count = kMaxAccounts;
    ReadUsersOnDisk(users, &count);
    if (count == kMaxAccounts) {  // there is no room for another
        ShowMessage(g_menuSystem, g_messageDescription, 0x11A9, 4, 0, 0);
        return;
    }

    m_name[0] = 0;
    const wchar_t* text = m_name;
    if (SavedBlock()->lastGamertag[0])
        text = SavedBlock()->lastGamertag;
    else if (FAILED(MakeWideAccountName(m_name)))
        m_name[0] = 0;

    void* memory = xs_new(sizeof(CStringValue));
    m_text = memory ? static_cast<CStringValue*>(memory)->Construct(text, 0x119F, 0x11A0,
                                                                    CheckGamertag, 1)
                    : nullptr;
    memory = xs_new(0x2C);
    m_passcode = memory ? ConstructPasscode(memory, 0x11A1, 0x11A2) : nullptr;
    if (!m_text || !m_passcode)
        Leave();
    if (m_text) {
        CPopupHandler* keyboard = m_text->Handler();
        if (keyboard && g_menuSystem->ShowPopup(keyboard, nullptr, nullptr, false))
            return;
    }
    Leave();
}

void CLiveToolsCreateAccount::Leave()
{
    g_menuSystem->Back();
    if (m_text) {
        DestructStringValue(m_text);
        xs_delete(m_text);
    }
    m_text = nullptr;
    if (m_passcode)
        reinterpret_cast<CChoiceValue*>(m_passcode)->Destroy(1);
    m_passcode = nullptr;
}

void CLiveToolsCreateAccount::AskPasscode()
{
    CPopupHandler* pad = m_passcode->Handler();
    if (!pad || !g_menuSystem->ShowPopup(pad, reinterpret_cast<void*>(1), nullptr, false))
        Leave();
}

// `context` counts the steps: name, passcode, country, the attempt.
void CLiveToolsCreateAccount::OnPopupResultBody(int result, void* context)
{
    switch (reinterpret_cast<DWORD>(context)) {
    case 0: {
        if (result == kChosenNothing) {
            Leave();
            break;
        }
        wchar_t name[0x11];
        DWORD count = 0x11;
        m_text->Format(name, &count);
        if (wcscmp(name, m_name))
            AsSavedSettings(g_settings)->SetLastGamertag(name);
        AskPasscode();
        break;
    }
    case 1:
        if (result == kChosenNothing)
            Leave();
        else
            AskShutDown();
        break;
    case 2:
        if (result == kChosenNothing) {
            Leave();
        } else {
            m_country = result;
            Start();
        }
        break;
    case 3:
        ShowResult(result);
        break;
    case 4:
        Leave();
        break;
    }
}

// The list of countries; without it there is nothing to do but shut down.
void CLiveToolsCreateAccount::AskShutDown()
{
    if (!ShowMessage(g_menuSystem, g_shutdownMessage, 0x11A3, 2, 0x285A, 0))
        ShutDown();
}

void CLiveToolsCreateAccount::Start()
{
    ShowProgress(g_menuSystem, g_progressDescription, LocalisedString(0x11A5), nullptr,
                 LocalisedString(0x11A6), 1, reinterpret_cast<void*>(Make), this,
                 reinterpret_cast<void*>(3), nullptr);
}

int __stdcall CLiveToolsCreateAccount::Make(void* progress, void* context)
{
    CLiveToolsCreateAccount* screen = static_cast<CLiveToolsCreateAccount*>(context);
    XONLINE_USER user;
    memset(&user, 0, sizeof(user));
    wchar_t name[0x11];
    DWORD count = 0x11;
    screen->m_text->Format(name, &count);
    sprintf(reinterpret_cast<char*>(&user) + 0x0C, "%ls", name);
    // The passcode, and the option that says there is one.
    AccountWord(&user, 0x20) = 
        *reinterpret_cast<DWORD*>(reinterpret_cast<BYTE*>(screen->m_passcode) + 0x28);
    if (AccountBytes(&user)[0x20])
        AccountBytes(&user)[0x1C] |= 1;
    return CreateTestAccount(static_cast<CProgressControl*>(progress), &user,
                             screen->m_country);
}

void CLiveToolsCreateAccount::ShowResult(HRESULT result)
{
    wchar_t name[0x11];
    DWORD count = 0x11;
    m_text->Format(name, &count);
    const wchar_t* error = LiveErrorName(result);
    bool shown;
    if (SUCCEEDED(result)) {
        shown = ShowMessage(g_menuSystem, g_messageDescription, 0x11A7, 4, 0, 0, name);
    } else {
        if (!error)
            error = LocalisedString(0x118A);
        shown = ShowMessage(g_menuSystem, g_messageDescription, 0x11A8, 4, 0, 0, name, error,
                            result);
    }
    if (!shown)
        Leave();
}

// -- managing accounts --------------------------------------------------------

// The list of what can be done to an account.
class CSetUserAccountCtrl : public CModalMessageControl {
public:
    void* DeletingDestructor(unsigned flags);
    CSetUserAccountCtrl* Construct();
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CSetUserAccountCtrl** created);
    void SelectionChangedBody();
    // The value shown beside one entry.
    void SetEntryValue(DWORD id, const wchar_t* text);
    void Show(XONLINE_USER* user, const AccountStatus* status);
};

class CSetUserAccountHandler {
public:
    void RefreshBody();
    CSetUserAccountCtrl* Dialog()
    {
        return reinterpret_cast<CSetUserAccountCtrl*>(reinterpret_cast<BYTE*>(this) - 0x64);
    }
};

// The first list shown for an account.
class CChooseAccountOptionCtrl : public CModalMessageControl {
public:
    void* DeletingDestructor(unsigned flags);
    CChooseAccountOptionCtrl* Construct();
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CChooseAccountOptionCtrl** created);
};

class CChooseAccountOptionHandler {
public:
    void RefreshBody();
    CChooseAccountOptionCtrl* Dialog()
    {
        return reinterpret_cast<CChooseAccountOptionCtrl*>(reinterpret_cast<BYTE*>(this) - 0x64);
    }
};

static_assert(sizeof(CSetUserAccountCtrl) == 0x74);
static_assert(sizeof(CChooseAccountOptionCtrl) == 0x74);

CSetUserAccountCtrl* CSetUserAccountCtrl::Construct()
{
    CModalMessageControl::Construct();
    SetTables(CSetUserAccountCtrl_vtable, CSetUserAccountHandler_vtable);
    return this;
}

void* CSetUserAccountCtrl::DeletingDestructor(unsigned flags)
{
    CModalMessageControl::Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

CChooseAccountOptionCtrl* CChooseAccountOptionCtrl::Construct()
{
    CModalMessageControl::Construct();
    SetTables(CChooseManageAccountCtrl_vtable, CChooseManageAccountHandler_vtable);
    return this;
}

void* CChooseAccountOptionCtrl::DeletingDestructor(unsigned flags)
{
    CModalMessageControl::Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

namespace {

template <class T>
HRESULT CreateDialogControl(void* context, const ControlDescription* description, T** created)
{
    *created = nullptr;
    if (description->dataSize)
        return E_INVALIDARG;
    void* memory = xs_new(sizeof(T));
    T* control = memory ? static_cast<T*>(memory)->Construct() : nullptr;
    if (!control)
        return E_OUTOFMEMORY;
    HRESULT hr = control->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = control->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr))
        hr = control->Finish(context);
    if (SUCCEEDED(hr))
        *created = control;
    else
        control->Destroy(1);
    return hr;
}

}  // namespace

void __stdcall FormatFileTime(wchar_t* out, DWORD count, const FILETIME* when);

void __stdcall FormatFileTime(wchar_t* out, DWORD count, const FILETIME* when)
{
    SYSTEMTIME time;
    FileTimeToSystemTime(when, &time);
    const bool hour24 = LocalisedString(0xC80)[0] == L'Y';
    const bool dayFirst = LocalisedString(0xC81)[0] == L'Y';
    const wchar_t* separator = LocalisedString(0xC82);
    const bool yearFirst = LocalisedString(0xC83)[0] == L'Y';
    const wchar_t* suffix = kNoText;
    unsigned hour = time.wHour;
    if (!hour24) {
        if (hour >= 12) {
            suffix = LocalisedString(0xC26);
            hour -= 12;
        } else {
            suffix = LocalisedString(0xC27);
        }
        if (!hour)
            hour = 12;
    }
    const unsigned year = time.wYear, month = time.wMonth, day = time.wDay;
    const unsigned first = yearFirst ? year : dayFirst ? day : month;
    const unsigned second = yearFirst ? month : dayFirst ? month : day;
    const unsigned third = yearFirst ? day : year;
    _snwprintf(out, count, g_dateFormat, first, separator, second, separator, third, hour,
              static_cast<unsigned>(time.wMinute), suffix);
    out[count - 1] = 0;
}

HRESULT __stdcall CSetUserAccountCtrl::Create(void* context,
                                               const ControlDescription* description,
                                               CSetUserAccountCtrl** created)
{
    return CreateDialogControl(context, description, created);
}

void CSetUserAccountCtrl::SelectionChangedBody()
{
    AsSavedSettings(g_settings)->SetAccountOption(CurrentEntry());
    Handler()->Refresh();
}

void CSetUserAccountCtrl::SetEntryValue(DWORD id, const wchar_t* text)
{
    CCompositeControl* entry =
        ControlAs<CCompositeControl>(m_grid->FindChild(id, 0), CCompositeControl_type);
    if (!entry)
        return;
    if (CTextControl* value = ControlAs<CTextControl>(entry->FindChild(2, 1), CTextControl_type))
        value->SetText(text, 0);
}

void CSetUserAccountCtrl::Show(XONLINE_USER* user, const AccountStatus* status)
{
    SetEntryValue(0x11C7, LocalisedString(status->m_first ? 0x11DA : 0x11DB));
    SetEntryValue(0x11C8, LocalisedString(status->m_second ? 0x11DA : 0x11DB));
    SetEntryValue(0x11C9, LocalisedString(AccountBytes(user)[0x0A] & 4 ? 0x11DC : 0x11DD));

    wchar_t date[0x32];
    wchar_t text[0x400];
    FILETIME stored, local;
    if (status->m_billing) {
        stored = status->m_billingDate;
        FileTimeToLocalFileTime(&stored, &local);
        FormatFileTime(date, 0x32, &local);
        _swprintf(text, LocalisedString(0x11DF), date);
        SetEntryValue(0x11CA, text);
    } else {
        SetEntryValue(0x11CA, LocalisedString(0x11DE));
    }
    if (status->m_other) {
        stored = status->m_otherDate;
        FileTimeToLocalFileTime(&stored, &local);
        FormatFileTime(date, 0x32, &local);
        _swprintf(text, LocalisedString(0x11DF), date);
        SetEntryValue(0x11CB, text);
    } else {
        SetEntryValue(0x11CB, LocalisedString(0x11DD));
    }
    const wchar_t* name = LiveErrorName(status->m_status);
    SetEntryValue(0x11CC, name ? name : LocalisedString(0x118A));

    const DWORD options = AccountWord(user, 0x1C);
    if (static_cast<long>(options) < 0)
        _swprintf(text, LocalisedString(0x1200), Gamertag(user), UnitPort(options),
                            UnitSlot(options));
    else
        _swprintf(text, LocalisedString(0x1201), Gamertag(user));
    m_heading->SetText(text, 0);
    SelectEntry(SavedBlock()->accountOption);
}

void CSetUserAccountHandler::RefreshBody()
{
    const DWORD entry = Dialog()->CurrentEntry();
    const wchar_t* help = entry >= 0x11C6 && entry <= 0x11CB
                              ? LocalisedString(0x1202 + (entry - 0x11C6))
                              : nullptr;
    g_menuSystem->SetHelpText(help, 0, colour::kText);
}

HRESULT __stdcall CChooseAccountOptionCtrl::Create(void* context,
                                                    const ControlDescription* description,
                                                    CChooseAccountOptionCtrl** created)
{
    return CreateDialogControl(context, description, created);
}

void CChooseAccountOptionHandler::RefreshBody()
{
    const DWORD entry = Dialog()->CurrentEntry();
    const wchar_t* help =
        entry >= 1 && entry <= 3 ? LocalisedString(0x15E3 - entry) : nullptr;
    g_menuSystem->SetHelpText(help, 0, colour::kText);
}

// The accounts on the hard disk and then on each memory unit, and what can be
// done to the one highlighted.
class CLiveToolsManageAccounts : public CStdMenuScreen {
public:
    CLiveToolsManageAccounts* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CLiveToolsManageAccounts** created);
    HRESULT InitBody(void* context, const ControlDescription* description);
    bool HandleButtonBody(int button);
    int GetButtonHintBody(int kind);
    void HandleInputBody(void* a, DWORD b);
    void OnEnterBody();
    void OnLeaveBody();
    void RefreshBody();
    void UpdateHighlightBody();
    void OnPopupResultBody(int result, void* context);

    // The list.
    void Clear();
    void SelectCurrent();
    CTextControl* MakeEntry(DWORD id);
    void SetEntry(CTextControl* entry, const XONLINE_USER* user);
    void Populate();

    // What can be done.
    void ShowActions();
    void ConfirmRemove();
    void ChooseUnit();
    void Remove();
    void Copy(int overwrite);

    // Talking to the service.
    void StartTroubleshoot();
    void StartSetStatus(DWORD message);
    void StartSetSettings(DWORD message);
    void ShowStatusPanel();
    void ShowChoices(int entry);
    void ShowError(HRESULT result, DWORD message);
    void ChooseFirst();
    void ChooseSecond(int choice);
    void ChooseThird(int choice);
    void ChooseHold(int choice);
    void ChooseBilling(int choice);
    void ChooseOther(int choice);
    void ChooseResult(int choice);

    // These run on a progress box's thread.
    HRESULT EndTask();
    HRESULT LogonSelected(CProgressControl* progress);
    HRESULT Troubleshoot(CProgressControl* progress);
    HRESULT SetStatus(CProgressControl* progress);
    HRESULT SetSettings(CProgressControl* progress);
    static int __stdcall TroubleshootCallback(void* progress, void* screen);
    static int __stdcall SetStatusCallback(void* progress, void* screen);
    static int __stdcall SetSettingsCallback(void* progress, void* screen);

    CTextControl* m_heading;                   // 014
    XONLINE_USER m_unitUsers[kMemoryUnits];    // 018
    DWORD m_diskCount;                         // 398
    XONLINE_USER m_diskUsers[kMaxAccounts];    // 39c
    DWORD m_diskBase;                          // 71c  the first entry's id
    DWORD m_unitBase;                          // 720
    XONLINE_USER* m_selected;                  // 724
    int m_selectedOnDisk;                      // 728
    DWORD m_selectedIndex;                     // 72c
    int m_target;                              // 730  the unit chooser's answer
    DWORD m_unused734;                         // 734
    XONLINETASK_HANDLE m_task;                 // 738  signed on
    AccountStatus m_status;                    // 73c
    HANDLE m_event;                            // 75c
    DWORD m_started;                           // 760
    int m_dirty;                               // 764  the status is to be applied
};

static_assert(offsetof(CLiveToolsManageAccounts, m_diskUsers) == 0x39C);
static_assert(offsetof(CLiveToolsManageAccounts, m_status) == 0x73C);
static_assert(sizeof(CLiveToolsManageAccounts) == 0x768);

CLiveToolsManageAccounts* CLiveToolsManageAccounts::Construct()
{
    m_title = nullptr;
    m_parent = nullptr;
    m_menu = nullptr;
    m_root = nullptr;
    m_heading = nullptr;
    *reinterpret_cast<void* const**>(this) = CLiveToolsManageAccounts_vtable;
    m_diskCount = 0;
    m_selected = nullptr;
    m_selectedOnDisk = 0;
    m_selectedIndex = 0;
    m_target = 0;
    m_task = nullptr;
    m_event = nullptr;
    m_started = 0;
    m_dirty = 0;
    memset(&m_status, 0, sizeof(m_status));
    m_diskBase = 0x64;
    m_unitBase = 0xC8;
    memset(m_unitUsers, 0, sizeof(m_unitUsers));
    memset(m_diskUsers, 0, sizeof(m_diskUsers));
    return this;
}

void CLiveToolsManageAccounts::Destruct()
{
    *reinterpret_cast<void* const**>(this) = CLiveToolsManageAccounts_vtable;
    Clear();
    CStdMenuScreen::Destruct();
}

void* CLiveToolsManageAccounts::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT __stdcall CLiveToolsManageAccounts::Create(void* context,
                                                    const ControlDescription* description,
                                                    CLiveToolsManageAccounts** created)
{
    *created = nullptr;
    void* memory = xs_new(sizeof(CLiveToolsManageAccounts));
    if (!memory)
        return E_OUTOFMEMORY;
    CLiveToolsManageAccounts* screen =
        static_cast<CLiveToolsManageAccounts*>(memory)->Construct();
    const HRESULT hr = screen->Init(context, description);
    if (FAILED(hr))
        screen->Destroy(1);
    else
        *created = screen;
    return hr;
}

HRESULT CLiveToolsManageAccounts::InitBody(void* context, const ControlDescription* description)
{
    const HRESULT hr = CStdMenuScreen::InitBody(context, description);
    if (FAILED(hr))
        return hr;
    m_heading = ControlAs<CTextControl>(m_root->FindChild(0x451, 1), CTextControl_type);
    return S_OK;
}

bool CLiveToolsManageAccounts::HandleButtonBody(int button)
{
    if (button != 0 && button != 10)
        return CStdMenuScreen::HandleButtonBody(button);
    if (m_selected) {
        PlaySelectSound(g_sounds);
        ShowActions();
    }
    return true;
}

int CLiveToolsManageAccounts::GetButtonHintBody(int kind)
{
    if (kind == 0)
        return m_selected ? 0x44 : 0;
    return kind == 1 ? 0x3C : 0;
}

// A unit put in or taken out is noticed here. A box about the highlighted
// unit's account is dismissed if that unit goes.
void CLiveToolsManageAccounts::HandleInputBody(void*, DWORD b)
{
    if (g_unitsChanged)
        g_accountsStale = 1;
    if (!g_accountsStale)
        return;
    if (b & 0x80000000) {
        if (!m_selectedOnDisk && !(g_unitBits[m_selectedIndex] & g_insertedUnits))
            g_menuSystem->DismissPopup(kUnitGone);
    } else {
        Populate();
        g_accountsStale = 0;
        Refresh();
    }
}

void CLiveToolsManageAccounts::OnEnterBody()
{
    Populate();
    SelectCurrent();
    Refresh();
}

void CLiveToolsManageAccounts::OnLeaveBody() { Clear(); }

void CLiveToolsManageAccounts::RefreshBody()
{
    if (!m_selected) {
        g_menuSystem->SetHelpText(LocalisedString(0x11BC), 0, colour::kErrorText);
        return;
    }
    wchar_t text[0x100];
    if (m_selectedOnDisk)
        _snwprintf(text, 0x100, LocalisedString(0x11BD), m_selectedIndex + 1, m_diskCount);
    else
        _snwprintf(text, 0x100, LocalisedString(0x11BE),
                  MemoryUnits()[m_selectedIndex].m_name);
    text[0xFF] = 0;
    g_menuSystem->SetHelpText(text, 0, colour::kText);
}

void CLiveToolsManageAccounts::UpdateHighlightBody()
{
    PlayMoveSound(g_sounds);
    SelectCurrent();
    Refresh();
}

void CLiveToolsManageAccounts::Clear()
{
    while (CCommonControl* entry = m_menu->FirstChild())
        m_menu->RemoveChild(entry);
    m_diskCount = 0;
    memset(m_unitUsers, 0, sizeof(m_unitUsers));
    memset(m_diskUsers, 0, sizeof(m_diskUsers));
}

void CLiveToolsManageAccounts::SelectCurrent()
{
    CCommonControl* entry = static_cast<CCommonControl*>(ListCurrent(m_menu));
    if (!entry) {
        m_selected = nullptr;
        return;
    }
    const DWORD id = entry->m_id;
    if (id >= m_unitBase) {
        m_selectedOnDisk = 0;
        m_selectedIndex = id - m_unitBase;
        m_selected = &m_unitUsers[m_selectedIndex];
    } else {
        m_selectedIndex = id - m_diskBase;
        m_selectedOnDisk = 1;
        m_selected = &m_diskUsers[m_selectedIndex];
    }
}

// A new entry, put where its id keeps the list in order.
CTextControl* CLiveToolsManageAccounts::MakeEntry(DWORD id)
{
    CCommonControl* control = nullptr;
    if (FAILED(CreateControl(g_controlContext, g_entryDescription, &control)))
        return nullptr;
    CTextControl* entry = ControlAs<CTextControl>(control, CTextControl_type);
    control->m_id = id;
    CCommonControl* previous = nullptr;
    for (CCommonControl* child = m_menu->FirstChild(); child; child = m_menu->NextChild(child)) {
        if (child->m_id > id)
            break;
        previous = child;
    }
    m_menu->InsertChild(control, previous);
    return entry;
}

void CLiveToolsManageAccounts::SetEntry(CTextControl* entry, const XONLINE_USER* user)
{
    wchar_t text[0x100];
    const DWORD options = AccountWord(const_cast<XONLINE_USER*>(user), 0x1C);
    if (static_cast<long>(options) < 0)
        _swprintf(text, LocalisedString(0x11B2), Gamertag(user), UnitPort(options),
                            UnitSlot(options));
    else
        _swprintf(text, LocalisedString(0x11B3), Gamertag(user));
    entry->SetText(text, 0);
}

void CLiveToolsManageAccounts::Populate()
{
    DWORD count = 0;
    if (SUCCEEDED(ReadUsersOnDisk(m_diskUsers, &count))) {
        for (DWORD i = 0; i < count; ++i) {
            CTextControl* entry = ControlAs<CTextControl>(
                m_menu->FindChild(m_diskBase + i, 1), CTextControl_type);
            if (!entry)
                entry = MakeEntry(m_diskBase + i);
            if (entry)
                SetEntry(entry, &m_diskUsers[i]);
        }
        for (DWORD i = count; i < m_diskCount; ++i) {
            if (CCommonControl* entry = m_menu->FindChild(m_diskBase + i, 1))
                m_menu->RemoveChild(entry);
        }
        m_diskCount = count;
    }

    DWORD total = m_diskCount;
    for (int i = 0; i < kMemoryUnits; ++i) {
        CMemoryUnit& unit = MemoryUnits()[i];
        BOOL found = FALSE;
        CTextControl* entry = ControlAs<CTextControl>(m_menu->FindChild(m_unitBase + i, 1),
                                                      CTextControl_type);
        if ((g_unitBits[i] & g_insertedUnits) && unit.m_formatted) {
            if (FAILED(ReadUserOnUnit(unit.m_port, unit.m_slot, &m_unitUsers[i], &found)))
                found = FALSE;
        }
        if (found) {
            ++total;
            if (!entry)
                entry = MakeEntry(m_unitBase + i);
            if (entry)
                SetEntry(entry, &m_unitUsers[i]);
        } else {
            if (!m_selectedOnDisk && m_selectedIndex == static_cast<DWORD>(i))
                m_selected = nullptr;
            if (entry)
                m_menu->RemoveChild(entry);
        }
    }
    if (m_heading)
        m_heading->SetText(LocalisedString(total ? 0x11B9 : 0x11BA), 0);
    SelectCurrent();
}

void CLiveToolsManageAccounts::ShowActions()
{
    if (!m_selected)
        return;
    wchar_t text[0x100];
    _swprintf(text, LocalisedString(0x11BB), Gamertag(m_selected));
    AskConfirm(g_menuSystem, g_accountActions, text, reinterpret_cast<void*>(1), 0, nullptr);
}

void CLiveToolsManageAccounts::ConfirmRemove()
{
    if (!m_selected)
        return;
    wchar_t text[0x100];
    _swprintf(text, LocalisedString(0x11B4), Gamertag(m_selected));
    AskConfirm(g_menuSystem, g_confirmDescription, text, reinterpret_cast<void*>(2),
               kChosenNothing, nullptr);
}

void CLiveToolsManageAccounts::ChooseUnit()
{
    if (!m_selected)
        return;
    CCommonControl* control = nullptr;
    if (SUCCEEDED(CreateControl(g_controlContext, g_emptyDescription, &control))) {
        if (CModalMessageControl* chooser =
                ControlAs<CModalMessageControl>(control, CMemoryAreaChooser_type)) {
            // It cannot be copied to where it already is.
            SetupUnitChooser(chooser, 2,
                             m_selectedOnDisk ? kDiskEntry : m_selectedIndex + kFirstUnitEntry);
            if (g_menuSystem->ShowPopup(chooser->Handler(), reinterpret_cast<void*>(4), nullptr,
                                        true))
                return;
            chooser->Destroy(1);
        }
    }
    g_menuSystem->Back();
}

void CLiveToolsManageAccounts::Remove()
{
    if (!m_selected)
        return;
    if (m_selectedOnDisk)
        RemoveUserFromDisk(&m_diskUsers[m_selectedIndex]);
    else
        ClearUnitUser(static_cast<BYTE>(MemoryUnits()[m_selectedIndex].m_letter));
    Populate();
}

// Copies the selected account to the place chosen, asking first before it
// takes another account's place.
void CLiveToolsManageAccounts::Copy(int overwrite)
{
    if (!m_selected)
        return;
    if (m_target == static_cast<int>(kDiskEntry)) {
        AddUserToDisk(m_selected);
        Populate();
        return;
    }
    CMemoryUnit& unit = MemoryUnits()[m_target - kFirstUnitEntry];
    HRESULT hr = S_OK;
    if (!unit.m_formatted) {
        hr = unit.Format(0);
        if (SUCCEEDED(hr))
            hr = unit.Mount(0);
    }
    const char letter = static_cast<char>(tolower(static_cast<signed char>(unit.m_letter)));
    if (SUCCEEDED(hr) && (letter < 'f' || letter > 'm'))
        hr = E_FAIL;
    if (FAILED(hr)) {
        ShowError(hr, 0x11D8);
        return;
    }
    if (!overwrite) {
        XONLINE_USER there;
        BOOL found = FALSE;
        if (FAILED(ReadUserOnUnit(unit.m_port, unit.m_slot, &there, &found)))
            found = FALSE;
        if (found) {
            ShowMessage(g_menuSystem, g_confirmDescription, 0x11D9, 5, kChosenNothing, 0,
                        Gamertag(&there), Gamertag(m_selected));
            return;
        }
    }
    WriteUserToUnit(static_cast<BYTE>(unit.m_letter), m_selected);
    Populate();
}

void CLiveToolsManageAccounts::StartTroubleshoot()
{
    if (!ShowProgress(g_menuSystem, g_progressDescription, LocalisedString(0x11D0),
                      LocalisedString(0x11D2), LocalisedString(0x11D1), 1,
                      reinterpret_cast<void*>(TroubleshootCallback), this,
                      reinterpret_cast<void*>(7), nullptr))
        g_menuSystem->Back();
}

void CLiveToolsManageAccounts::StartSetStatus(DWORD message)
{
    ShowProgress(g_menuSystem, g_progressDescription, LocalisedString(message),
                 LocalisedString(0x15B6), LocalisedString(0x15B5), 1,
                 reinterpret_cast<void*>(SetStatusCallback), this,
                 reinterpret_cast<void*>(0x10), nullptr);
}

void CLiveToolsManageAccounts::StartSetSettings(DWORD message)
{
    ShowProgress(g_menuSystem, g_progressDescription, LocalisedString(message),
                 LocalisedString(0x15B8), LocalisedString(0x15B7), 1,
                 reinterpret_cast<void*>(SetSettingsCallback), this,
                 reinterpret_cast<void*>(0x11), nullptr);
}

int __stdcall CLiveToolsManageAccounts::TroubleshootCallback(void* progress, void* screen)
{
    return static_cast<CLiveToolsManageAccounts*>(screen)->Troubleshoot(
        static_cast<CProgressControl*>(progress));
}

int __stdcall CLiveToolsManageAccounts::SetStatusCallback(void* progress, void* screen)
{
    return static_cast<CLiveToolsManageAccounts*>(screen)->SetStatus(
        static_cast<CProgressControl*>(progress));
}

int __stdcall CLiveToolsManageAccounts::SetSettingsCallback(void* progress, void* screen)
{
    return static_cast<CLiveToolsManageAccounts*>(screen)->SetSettings(
        static_cast<CProgressControl*>(progress));
}

void CLiveToolsManageAccounts::ShowStatusPanel()
{
    CCommonControl* control = nullptr;
    if (FAILED(CreateControl(g_controlContext, g_statusDescription, &control))) {
        g_menuSystem->Back();
        return;
    }
    CSetUserAccountCtrl* panel =
        ControlAs<CSetUserAccountCtrl>(control, CSetUserAccountCtrl_type);
    panel->Show(m_selected, &m_status);
    g_menuSystem->ShowPopup(panel ? panel->Handler() : nullptr, reinterpret_cast<void*>(6),
                            nullptr, true);
}

// The choices for the status panel's entry `entry`, the present one marked.
void CLiveToolsManageAccounts::ShowChoices(int entry)
{
    switch (entry - 0x11C6) {
    case 0:
        ShowMessage(g_menuSystem, g_confirmDescription, 0x11E4, 9, kChosenNothing, 0);
        break;
    case 1:
        ShowMessage(g_menuSystem, g_statusChoices, 0x11E5, 10,
                    m_status.m_first ? 0x32C8 : 0x32C9, 0);
        break;
    case 2:
        ShowMessage(g_menuSystem, g_statusChoices, 0x11E6, 11,
                    m_status.m_second ? 0x32C8 : 0x32C9, 0);
        break;
    case 3:
        ShowMessage(g_menuSystem, g_holdChoices, 0x11E7, 12,
                    m_selected && (AccountBytes(m_selected)[0x0A] & 4) ? 0x32CA : 0x32CB, 0);
        break;
    case 4:
        ShowMessage(g_menuSystem, g_billingChoices, 0x11E8, 13, 0x32CC, 0);
        break;
    case 5:
        ShowMessage(g_menuSystem, g_billingChoices, 0x11E9, 14, 0x32CC, 0);
        break;
    }
}

void CLiveToolsManageAccounts::ShowError(HRESULT result, DWORD message)
{
    const wchar_t* name = LiveErrorName(result);
    if (!name)
        name = LocalisedString(0x118A);
    ShowMessage(g_menuSystem, g_messageDescription, message, 8, 0, 0, name, result);
}

void CLiveToolsManageAccounts::ChooseFirst()
{
    m_dirty = 1;
    StartSetStatus(0x15AE);
}

void CLiveToolsManageAccounts::ChooseSecond(int choice)
{
    m_dirty = 0;
    m_status.m_first = choice == 0x32C8;
    StartSetStatus(0x15AF);
}

void CLiveToolsManageAccounts::ChooseThird(int choice)
{
    m_dirty = 0;
    m_status.m_second = choice == 0x32C8;
    StartSetStatus(0x15B0);
}

void CLiveToolsManageAccounts::ChooseHold(int choice)
{
    if (choice == 0x32CA)
        AccountBytes(m_selected)[0x0A] |= 4;
    else
        AccountBytes(m_selected)[0x0A] &= ~4;
    StartSetSettings(0x15B1);
}

namespace {

// The number of days each of the five billing choices stands for, and the date
// that many days from now.
void ChooseDays(int choice, WORD* days, FILETIME* date)
{
    static const WORD kDays[] = {0, 1, 7, 14, 36500};
    if (choice >= 0x32CC && choice <= 0x32D0)
        *days = kDays[choice - 0x32CC];
    LARGE_INTEGER now;
    KeQuerySystemTime(&now);
    now.QuadPart += static_cast<LONGLONG>(*days) * 864000000000LL;
    date->dwLowDateTime = now.LowPart;
    date->dwHighDateTime = now.HighPart;
}

}  // namespace

void CLiveToolsManageAccounts::ChooseBilling(int choice)
{
    m_dirty = 0;
    WORD days = m_status.m_billing;
    FILETIME date;
    ChooseDays(choice, &days, &date);
    m_status.m_billing = days;
    m_status.m_billingDate = date;
    StartSetStatus(0x15B2);
}

void CLiveToolsManageAccounts::ChooseOther(int choice)
{
    m_dirty = 0;
    WORD days = m_status.m_other;
    FILETIME date;
    ChooseDays(choice, &days, &date);
    m_status.m_other = days;
    m_status.m_otherDate = date;
    StartSetStatus(0x15B3);
}

void CLiveToolsManageAccounts::ChooseResult(int choice)
{
    m_dirty = 0;
    m_status.m_status = choice;
    StartSetStatus(0x15B4);
}

// `context` names the box or the work that finished.
void CLiveToolsManageAccounts::OnPopupResultBody(int result, void* context)
{
    const bool back = result == kChosenNothing || result == kUnitGone;
    switch (reinterpret_cast<DWORD>(context)) {
    case 1:  // what to do with the account
        if (result == 1)
            ConfirmRemove();
        else if (result == 2)
            ChooseUnit();
        else if (result == 3)
            StartTroubleshoot();
        break;
    case 2:
        if (!back)
            Remove();
        break;
    case 4:  // where to copy it
        if (!back) {
            m_target = result;
            Copy(0);
        }
        break;
    case 5:  // over another account
        if (result != kChosenNothing)
            Copy(1);
        break;
    case 6:  // the status panel
        if (!back)
            ShowChoices(result);
        break;
    case 7:  // signed on and asked the service
        if (result >= 0)
            ShowStatusPanel();
        else
            ShowError(result, 0x11D5);
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        if (result == kChosenNothing) {
            ShowStatusPanel();
            break;
        }
        if (result == kUnitGone)
            break;
        switch (reinterpret_cast<DWORD>(context)) {
        case 9: ChooseFirst(); break;
        case 10: ChooseSecond(result); break;
        case 11: ChooseThird(result); break;
        case 12: ChooseHold(result); break;
        case 13: ChooseBilling(result); break;
        case 14: ChooseOther(result); break;
        case 15: ChooseResult(result); break;
        }
        break;
    case 16:  // the status was sent
        if (result < 0)
            ShowError(result, 0x11D6);
        else if (!m_dirty)
            ShowStatusPanel();
        break;
    case 17:  // the settings were sent
        if (result >= 0)
            ShowStatusPanel();
        else
            ShowError(result, 0x11D7);
        break;
    }
}

HRESULT CLiveToolsManageAccounts::EndTask()
{
    if (m_task)
        XOnlineTaskClose(m_task);
    m_task = nullptr;
    if (m_event)
        CloseHandle(m_event);
    m_event = nullptr;
    return DeleteLiveCacheAccounts();
}

HRESULT CLiveToolsManageAccounts::LogonSelected(CProgressControl* progress)
{
    if (!m_selected)
        return kCancelled;
    m_started = GetTickCount();
    if (!m_event) {
        m_event = CreateEventA(nullptr, FALSE, FALSE, nullptr);
        if (!m_event)
            return E_OUTOFMEMORY;
    }
    memset(g_logonUsers, 0, 4 * sizeof(XONLINE_USER));
    g_logonUsers[0] = *m_selected;
    XONLINETASK_HANDLE task = nullptr;
    const DWORD service = 5;
    HRESULT hr = XOnlineLogon(g_logonUsers, &service, 1, m_event, &task);
    if (FAILED(hr))
        return hr;
    hr = PumpLiveTask(progress, task, nullptr, 0x11D3, m_event);
    if (SUCCEEDED(hr))
        hr = XOnlineLogonTaskGetResults(task);
    if (SUCCEEDED(hr)) {
        m_task = task;
        *m_selected = XOnlineGetLogonUsers()[0];
    } else {
        if (task)
            XOnlineTaskClose(task);
        if (m_event) {
            CloseHandle(m_event);
            m_event = nullptr;
        }
    }
    return hr;
}

HRESULT CLiveToolsManageAccounts::Troubleshoot(CProgressControl* progress)
{
    HRESULT hr = LogonSelected(progress);
    if (FAILED(hr))
        return hr;
    const HANDLE event = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    if (event) {
        XONLINETASK_HANDLE task = nullptr;
        hr = TroubleshootAccount(0, event, &task);
        if (SUCCEEDED(hr)) {
            hr = PumpLiveTask(progress, m_task, task, 0x11D4, event);
            if (SUCCEEDED(hr))
                hr = TroubleshootAccountResults(task, &m_status);
            XOnlineTaskClose(task);
        }
        CloseHandle(event);
    } else {
        hr = LastError();
    }
    EndTask();
    return hr;
}

// The result is the signing on's: what the service says of the change is not
// looked at.
HRESULT CLiveToolsManageAccounts::SetStatus(CProgressControl* progress)
{
    HRESULT hr = LogonSelected(progress);
    if (FAILED(hr))
        return hr;
    const HANDLE event = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    if (event) {
        XONLINETASK_HANDLE task = nullptr;
        if (SUCCEEDED(SetUserAccountStatus(0, &m_status, m_dirty, event, &task))) {
            PumpLiveTask(progress, m_task, task, 0x15B9, event);
            XOnlineTaskClose(task);
        }
        CloseHandle(event);
    } else {
        hr = LastError();
    }
    EndTask();
    return hr;
}

HRESULT CLiveToolsManageAccounts::SetSettings(CProgressControl* progress)
{
    // Taken before signing on replaces the account with what the service says.
    const DWORD flags = m_selected ? AccountWord(m_selected, 8) : 0;
    HRESULT hr = LogonSelected(progress);
    if (FAILED(hr))
        return hr;
    const HANDLE event = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    if (event) {
        XONLINETASK_HANDLE task = nullptr;
        hr = SetUserSettings(0, flags, event, &task);
        if (SUCCEEDED(hr)) {
            hr = PumpLiveTask(progress, m_task, task, 0x15BA, event);
            XOnlineTaskClose(task);
        }
        CloseHandle(event);
    } else {
        hr = LastError();
    }
    EndTask();
    return hr;
}

// -- what start-up registers --------------------------------------------------

namespace {

HRESULT RegisterScreen(DWORD type, void* create)
{
    const struct {
        DWORD type;
        void* create;
    } entry = {type, create};
    return RegisterScreenType(&entry);
}

}  // namespace

extern "C" HRESULT RegisterClearConfigScreen();
extern "C" HRESULT RegisterCreateAccountScreen();
extern "C" HRESULT RegisterManageAccountsScreen();
extern "C" HRESULT RegisterDeleteAccountsScreen();
extern "C" HRESULT RegisterSetUserAccountControl();
extern "C" HRESULT RegisterAccountOptionControl();

extern "C" HRESULT RegisterClearConfigScreen()
{
    return RegisterScreen(2, reinterpret_cast<void*>(CLiveToolsClearConfig::Create));
}
extern "C" HRESULT RegisterCreateAccountScreen()
{
    return RegisterScreen(3, reinterpret_cast<void*>(CLiveToolsCreateAccount::Create));
}
extern "C" HRESULT RegisterManageAccountsScreen()
{
    return RegisterScreen(4, reinterpret_cast<void*>(CLiveToolsManageAccounts::Create));
}
extern "C" HRESULT RegisterDeleteAccountsScreen()
{
    return RegisterScreen(5, reinterpret_cast<void*>(CLiveToolsDeleteAllAccounts::Create));
}
extern "C" HRESULT RegisterSetUserAccountControl()
{
    return RegisterControl(0x71, CSetUserAccountCtrl::Create);
}
extern "C" HRESULT RegisterAccountOptionControl()
{
    return RegisterControl(0x75, CChooseAccountOptionCtrl::Create);
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CChooseManageAccountCtrl_tableType[];
extern "C" const char CChooseManageAccountHandler_tableType[];
extern "C" const char CLiveToolsClearConfig_tableType[];
extern "C" const char CLiveToolsCreateAccount_tableType[];
extern "C" const char CLiveToolsDeleteAllAccounts_tableType[];
extern "C" const char CLiveToolsManageAccounts_tableType[];
extern "C" const char CSetUserAccountCtrl_tableType[];
extern "C" const char CSetUserAccountHandler_tableType[];

SEEN(&CCommonControl::InitBody);
SEEN(&CCommonControl::UpdateScreenRectBody);
SEEN(&CCompositeControl::CreateChildrenBody);
SEEN(&CCompositeControl::DrawBody);
SEEN(&CCompositeControl::FindChildBody);
SEEN(&CCompositeControl::FirstChildBody);
SEEN(&CCompositeControl::HandleInputBody);
SEEN(&CCompositeControl::InsertChildBody);
SEEN(&CCompositeControl::LastChildBody);
SEEN(&CCompositeControl::LayoutChildrenBody);
SEEN(&CCompositeControl::MoveBody);
SEEN(&CCompositeControl::NextChildBody);
SEEN(&CCompositeControl::OnChildVisibilityBody);
SEEN(&CCompositeControl::RemoveChildBody);
SEEN(&CCompositeControl::SetBoundsBody);
SEEN(&CCompositeControl::SetFlag2Body);
SEEN(&CCompositeControl::SetFlag4Body);
SEEN(&CCompositeControl::SetHeightBody);
SEEN(&CCompositeControl::SetOriginBody);
SEEN(&CCompositeControl::SetVisibleBody);
SEEN(&CCompositeControl::SetWidthBody);
SEEN(&CDefaultPopupHandler::Slot5Body);
SEEN(&CDefaultPopupHandler::Slot7Body);
SEEN(&CDefaultPopupHandler::Slot8Body);
SEEN(&CMenuScreen::OnLeaveBody);
SEEN(&CMenuScreen::ParentBody);
SEEN(&CMenuScreen::SetParentBody);
SEEN(&CMenuScreen::SetTitleBody);
SEEN(&CMenuScreen::Slot11Body);
SEEN(&CMenuScreen::Slot15Body);
SEEN(&CMenuScreen::TitleBody);
SEEN(&CModalMessageControl::SelectionChangedBody);
SEEN(&CModalMessageHandler::GetButtonHintBody);
SEEN(&CModalMessageHandler::HandleButtonBody);
SEEN(&CModalMessageHandler::Slot3Body);
SEEN(&CModalMessageHandler::Slot4Body);
SEEN(&CStdMenuScreen::DrawBody);
SEEN(&CStdMenuScreen::Slot13Body);
SEEN(&CStdMenuScreen::Slot14Body);
SEEN(&ScreenClearHelp);
SEEN(&ScreenNo13);
SEEN(&ScreenNo14);

ADJUSTOR(Adjust_8624c, 100, &CSetUserAccountCtrl::DeletingDestructor)

ADJUSTOR(Adjust_86256, 100, &CChooseAccountOptionCtrl::DeletingDestructor)

// 0007bb84
const VTable<16> CLiveToolsClearConfig_table = {
    CLiveToolsClearConfig_tableType,
    {
        SLOT(CLiveToolsClearConfig::HandleButtonBody),  // 00
        SLOT(CLiveToolsClearConfig::GetButtonHintBody),  // 01
        SLOT(CLiveToolsClearConfig::DrawBody),  // 02
        SLOT(CLiveToolsClearConfig::HandleInputBody),  // 03
        SLOT(CMenuScreen::SetTitleBody),  // 04
        SLOT(CMenuScreen::TitleBody),  // 05
        SLOT(CMenuScreen::ParentBody),  // 06
        SLOT(CMenuScreen::SetParentBody),  // 07
        SLOT(CLiveToolsClearConfig::OnEnterBody),  // 08
        SLOT(CMenuScreen::OnLeaveBody),  // 09
        SLOT(ScreenClearHelp),  // 10
        SLOT(CMenuScreen::Slot11Body),  // 11
        SLOT(CLiveToolsClearConfig::OnPopupResultBody),  // 12
        SLOT(ScreenNo13),  // 13
        SLOT(ScreenNo14),  // 14
        SLOT(CMenuScreen::Slot15Body),  // 15
    },
};

// 0007bbdc
const VTable<16> CLiveToolsCreateAccount_table = {
    CLiveToolsCreateAccount_tableType,
    {
        SLOT(CLiveToolsCreateAccount::HandleButtonBody),  // 00
        SLOT(CLiveToolsCreateAccount::GetButtonHintBody),  // 01
        SLOT(CLiveToolsCreateAccount::DrawBody),  // 02
        SLOT(CLiveToolsCreateAccount::HandleInputBody),  // 03
        SLOT(CMenuScreen::SetTitleBody),  // 04
        SLOT(CMenuScreen::TitleBody),  // 05
        SLOT(CMenuScreen::ParentBody),  // 06
        SLOT(CMenuScreen::SetParentBody),  // 07
        SLOT(CLiveToolsCreateAccount::OnEnterBody),  // 08
        SLOT(CMenuScreen::OnLeaveBody),  // 09
        SLOT(ScreenClearHelp),  // 10
        SLOT(CMenuScreen::Slot11Body),  // 11
        SLOT(CLiveToolsCreateAccount::OnPopupResultBody),  // 12
        SLOT(ScreenNo13),  // 13
        SLOT(ScreenNo14),  // 14
        SLOT(CMenuScreen::Slot15Body),  // 15
    },
};

// 0007bc34
const VTable<19> CLiveToolsManageAccounts_table = {
    CLiveToolsManageAccounts_tableType,
    {
        SLOT(CLiveToolsManageAccounts::HandleButtonBody),  // 00
        SLOT(CLiveToolsManageAccounts::GetButtonHintBody),  // 01
        SLOT(CStdMenuScreen::DrawBody),  // 02
        SLOT(CLiveToolsManageAccounts::HandleInputBody),  // 03
        SLOT(CMenuScreen::SetTitleBody),  // 04
        SLOT(CMenuScreen::TitleBody),  // 05
        SLOT(CMenuScreen::ParentBody),  // 06
        SLOT(CMenuScreen::SetParentBody),  // 07
        SLOT(CLiveToolsManageAccounts::OnEnterBody),  // 08
        SLOT(CLiveToolsManageAccounts::OnLeaveBody),  // 09
        SLOT(CLiveToolsManageAccounts::RefreshBody),  // 10
        SLOT(CMenuScreen::Slot11Body),  // 11
        SLOT(CLiveToolsManageAccounts::OnPopupResultBody),  // 12
        SLOT(CStdMenuScreen::Slot13Body),  // 13
        SLOT(CStdMenuScreen::Slot14Body),  // 14
        SLOT(CMenuScreen::Slot15Body),  // 15
        SLOT(CLiveToolsManageAccounts::UpdateHighlightBody),  // 16
        SLOT(CLiveToolsManageAccounts::DeletingDestructor),  // 17
        SLOT(CLiveToolsManageAccounts::InitBody),  // 18
    },
};

// 0007bc94
const VTable<16> CLiveToolsDeleteAllAccounts_table = {
    CLiveToolsDeleteAllAccounts_tableType,
    {
        SLOT(CLiveToolsDeleteAllAccounts::HandleButtonBody),  // 00
        SLOT(CLiveToolsDeleteAllAccounts::GetButtonHintBody),  // 01
        SLOT(CLiveToolsDeleteAllAccounts::DrawBody),  // 02
        SLOT(CLiveToolsDeleteAllAccounts::HandleInputBody),  // 03
        SLOT(CMenuScreen::SetTitleBody),  // 04
        SLOT(CMenuScreen::TitleBody),  // 05
        SLOT(CMenuScreen::ParentBody),  // 06
        SLOT(CMenuScreen::SetParentBody),  // 07
        SLOT(CLiveToolsDeleteAllAccounts::OnEnterBody),  // 08
        SLOT(CMenuScreen::OnLeaveBody),  // 09
        SLOT(ScreenClearHelp),  // 10
        SLOT(CMenuScreen::Slot11Body),  // 11
        SLOT(CLiveToolsDeleteAllAccounts::OnPopupResultBody),  // 12
        SLOT(ScreenNo13),  // 13
        SLOT(ScreenNo14),  // 14
        SLOT(CMenuScreen::Slot15Body),  // 15
    },
};

// 0007bce8
const VTable<9> CSetUserAccountHandler_table = {
    CSetUserAccountHandler_tableType,
    {
        PLAIN_SLOT(Adjust_8624c),  // 00
        SLOT(CModalMessageHandler::HandleButtonBody),  // 01
        SLOT(CModalMessageHandler::GetButtonHintBody),  // 02
        SLOT(CModalMessageHandler::Slot3Body),  // 03
        SLOT(CModalMessageHandler::Slot4Body),  // 04
        SLOT(CDefaultPopupHandler::Slot5Body),  // 05
        SLOT(CSetUserAccountHandler::RefreshBody),  // 06
        SLOT(CDefaultPopupHandler::Slot7Body),  // 07
        SLOT(CDefaultPopupHandler::Slot8Body),  // 08
    },
};

// 0007bd1c
const VTable<23> CSetUserAccountCtrl_table = {
    CSetUserAccountCtrl_tableType,
    {
        SLOT(CSetUserAccountCtrl::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CCompositeControl::CreateChildrenBody),  // 02
        SLOT(CCompositeControl::DrawBody),  // 03
        SLOT(CCompositeControl::HandleInputBody),  // 04
        SLOT(CCompositeControl::MoveBody),  // 05
        SLOT(CCompositeControl::SetWidthBody),  // 06
        SLOT(CCompositeControl::SetHeightBody),  // 07
        SLOT(CCompositeControl::SetBoundsBody),  // 08
        SLOT(CCompositeControl::SetOriginBody),  // 09
        SLOT(CCompositeControl::SetFlag2Body),  // 10
        SLOT(CCompositeControl::SetVisibleBody),  // 11
        SLOT(CCompositeControl::SetFlag4Body),  // 12
        SLOT(CCommonControl::UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl::FirstChildBody),  // 14
        SLOT(CCompositeControl::LastChildBody),  // 15
        SLOT(CCompositeControl::NextChildBody),  // 16
        SLOT(CCompositeControl::FindChildBody),  // 17
        SLOT(CCompositeControl::InsertChildBody),  // 18
        SLOT(CCompositeControl::RemoveChildBody),  // 19
        SLOT(CCompositeControl::OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl::LayoutChildrenBody),  // 21
        SLOT(CSetUserAccountCtrl::SelectionChangedBody),  // 22
    },
};

// 0007bd90
const VTable<9> CChooseManageAccountHandler_table = {
    CChooseManageAccountHandler_tableType,
    {
        PLAIN_SLOT(Adjust_86256),  // 00
        SLOT(CModalMessageHandler::HandleButtonBody),  // 01
        SLOT(CModalMessageHandler::GetButtonHintBody),  // 02
        SLOT(CModalMessageHandler::Slot3Body),  // 03
        SLOT(CModalMessageHandler::Slot4Body),  // 04
        SLOT(CDefaultPopupHandler::Slot5Body),  // 05
        SLOT(CChooseAccountOptionHandler::RefreshBody),  // 06
        SLOT(CDefaultPopupHandler::Slot7Body),  // 07
        SLOT(CDefaultPopupHandler::Slot8Body),  // 08
    },
};

// 0007bdc4
const VTable<23> CChooseManageAccountCtrl_table = {
    CChooseManageAccountCtrl_tableType,
    {
        SLOT(CChooseAccountOptionCtrl::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CCompositeControl::CreateChildrenBody),  // 02
        SLOT(CCompositeControl::DrawBody),  // 03
        SLOT(CCompositeControl::HandleInputBody),  // 04
        SLOT(CCompositeControl::MoveBody),  // 05
        SLOT(CCompositeControl::SetWidthBody),  // 06
        SLOT(CCompositeControl::SetHeightBody),  // 07
        SLOT(CCompositeControl::SetBoundsBody),  // 08
        SLOT(CCompositeControl::SetOriginBody),  // 09
        SLOT(CCompositeControl::SetFlag2Body),  // 10
        SLOT(CCompositeControl::SetVisibleBody),  // 11
        SLOT(CCompositeControl::SetFlag4Body),  // 12
        SLOT(CCommonControl::UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl::FirstChildBody),  // 14
        SLOT(CCompositeControl::LastChildBody),  // 15
        SLOT(CCompositeControl::NextChildBody),  // 16
        SLOT(CCompositeControl::FindChildBody),  // 17
        SLOT(CCompositeControl::InsertChildBody),  // 18
        SLOT(CCompositeControl::RemoveChildBody),  // 19
        SLOT(CCompositeControl::OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl::LayoutChildrenBody),  // 21
        SLOT(CModalMessageControl::SelectionChangedBody),  // 22
    },
};
