// "FTP User" and "FTP Password" in the network settings, typed on the on-screen
// keyboard. The console's XShell has no such entries.
#include <wchar.h>

#include <xtl.h>

#include "ftp_account.h"
#include "keyboard.h"
#include "network.h"
#include "saved_settings.h"
#include "settings.h"
#include "variables.h"
#include "vtables.h"
#include "theme_colours.h"

extern "C" const char FtpAccountValue_tableDataType[];

namespace {

const DWORD kIds[] = {0xf1, 0xf2};  // no setting of the console's has them
const wchar_t* const kNames[] = {L"FTP User:", L"FTP Password:"};  // in the list
const wchar_t* const kCaptions[] = {L"FTP User", L"FTP Password"};
const wchar_t* const kHelp[] = {L"The user name FTP programs sign in with",
                                L"The password FTP programs sign in with"};
const wchar_t* const kKeys[] = {L"FtpUser", L"FtpPassword"};
const size_t kSize = 32;  // with the end

wchar_t s_account[2][kSize] = {L"xbox", L"xbox"};

// Plain characters, and none that the ini file would take for something else.
bool Allowed(const wchar_t* text)
{
    size_t length = 0;
    for (; text[length]; ++length) {
        const wchar_t c = text[length];
        if (c < 0x20 || c > 0x7e || c == L';' || c == L'"')
            return false;
    }
    return length < kSize;
}

// Something that can be signed in with: not empty, no spaces at either end.
bool Usable(const wchar_t* text)
{
    return Allowed(text) && text[0] && text[0] != L' ' && text[wcslen(text) - 1] != L' ';
}

class CFtpAccountValue : public CValueItem {
public:
    const wchar_t* TitleText() { return kNames[m_which]; }
    const wchar_t* CaptionText() { return kCaptions[m_which]; }
    void Help() { g_menuSystem->SetHelpText(kHelp[m_which], 0, colour::kText); }
    bool FormatBody(wchar_t* text, DWORD* count)
    {
        const DWORD size = *count;
        wcsncpy(text, s_account[m_which], size - 1);
        text[size - 1] = 0;
        *count = static_cast<DWORD>(wcslen(text));
        return true;
    }
    bool SetTextBody(const wchar_t* text)
    {
        if (!Usable(text))
            return false;
        if (wcscmp(s_account[m_which], text)) {
            wcscpy(s_account[m_which], text);
            AsSavedSettings(g_settings)->Save();
            NetworkAccountChanged();
            NotifyChanged();
        }
        return true;
    }
    DWORD StateBody() { return 0; }
    bool CheckTextBody(const wchar_t* text, int) { return Allowed(text); }
    bool ResetBody() { return SetTextBody(L"xbox"); }
    CPopupHandler* HandlerBody()
    {
        CVirtualKeyboard* keyboard = g_keyboard;
        if (!keyboard)
            return nullptr;
        keyboard->SetKeys(0xbf);
        keyboard->SetSetting(this);
        keyboard->m_fresh = true;
        return keyboard->Handler();
    }

    int m_which;  // 24
};

static_assert(sizeof(CFtpAccountValue) == 0x28);

}  // namespace

const wchar_t* FtpAccount(int which) { return s_account[which]; }

void FtpAccountReset()
{
    for (auto& text : s_account)
        wcscpy(text, L"xbox");
    NetworkAccountChanged();
}

bool FtpAccountRead(const wchar_t* name, const wchar_t* value)
{
    for (int i = 0; i < 2; ++i) {
        if (!_wcsicmp(name, kKeys[i])) {
            if (value && Usable(value))
                wcscpy(s_account[i], value);
            return true;
        }
    }
    return false;
}

extern "C" void RegisterFtpSettings();
extern "C" void RegisterFtpSettings()
{
    extern const VTable<9> FtpAccountValue_tableData;
    for (int i = 0; i < 2; ++i) {
        void* memory = xs_new(sizeof(CFtpAccountValue));
        if (!memory)
            return;
        CFtpAccountValue* setting = static_cast<CFtpAccountValue*>(memory);
        setting->CValueItem::Construct();
        *reinterpret_cast<void* const**>(setting) = FtpAccountValue_tableData.slot;
        setting->m_which = i;
        setting->Register(kIds[i], 0, 0, 0);
    }
}

extern const VTable<9> FtpAccountValue_tableData = {
    FtpAccountValue_tableDataType,
    {
        SLOT(CFtpAccountValue::TitleText),      // 00
        SLOT(CFtpAccountValue::Help),           // 01
        SLOT(CFtpAccountValue::CaptionText),    // 02
        SLOT(CFtpAccountValue::FormatBody),     // 03
        SLOT(CFtpAccountValue::SetTextBody),    // 04
        SLOT(CFtpAccountValue::StateBody),      // 05
        SLOT(CFtpAccountValue::CheckTextBody),  // 06
        SLOT(CFtpAccountValue::ResetBody),      // 07
        SLOT(CFtpAccountValue::HandlerBody),    // 08
    },
};
