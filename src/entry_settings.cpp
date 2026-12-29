// The settings behind pop-ups: a number or a line of text to type, a passcode,
// and the EEPROM checksums.
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <wchar.h>

#include "strings.h"
#include "config.h"
#include "value_popups.h"
#include "dialogs.h"
#include "keyboard.h"
#include "vtables.h"
#include "descriptions.h"
#include "typeinfo.h"
#include "variables.h"
#include "theme_colours.h"

static CPopupHandler* HandlerAt64(void* object)
{
    return object ? reinterpret_cast<CPopupHandler*>(static_cast<char*>(object) + 0x64)
                  : nullptr;
}

// -- a number

CIntegerValue* CIntegerValue::Construct(DWORD value, int isSigned, int isHex, DWORD title,
                                        DWORD caption)
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = IntegerValue_table;
    m_ownCaption = false;
    StringConstruct(&m_caption);
    m_value = value;
    m_hex = static_cast<bool>(isHex);
    m_signed = static_cast<bool>(isSigned);
    m_check = nullptr;
    m_minimum = m_signed ? 0x80000000u : 0;
    m_maximum = m_signed ? 0x7fffffffu : 0xffffffffu;
    SetTitle(title);
    m_captionId = caption;
    return this;
}

void CIntegerValue::Destruct()
{
    StringTidy(&m_caption, 1, 0);
    DestroyListeners(&m_allocator);
}

const wchar_t* CIntegerValue::CaptionBody()
{
    return m_ownCaption ? m_caption.Text() : LocalisedString(m_captionId);
}

bool CIntegerValue::FormatBody(wchar_t* text, DWORD* count)
{
    const DWORD size = *count;
    const wchar_t* format = m_hex ? L"%0.8X" : m_signed ? L"%d" : L"%u";
    const int written = _snwprintf(text, size, format, m_value);
    *count = written;
    text[size - 1] = 0;
    return static_cast<DWORD>(written) != size;
}

bool CIntegerValue::SetTextBody(const wchar_t* text)
{
    DWORD value;
    if (!Parse(text, &value, true))
        return false;
    m_value = value;
    return true;
}

DWORD CIntegerValue::StateBody() { return 0; }

bool CIntegerValue::CheckTextBody(const wchar_t* text, int)
{
    DWORD value;
    return Parse(text, &value, false);
}

bool CIntegerValue::ResetBody() { return true; }

CPopupHandler* CIntegerValue::HandlerBody()
{
    const DWORD keys = m_hex ? 0x83 : m_signed ? 0xcb : 0xc3;
    CVirtualKeyboard* keyboard = g_keyboard;
    if (!keyboard)
        return nullptr;
    keyboard->SetSetting(this);
    keyboard->SetKeys(keys);
    keyboard->m_fresh = true;
    return keyboard->Handler();
}

DWORD CIntegerValue::ValueBody() { return m_value; }

bool CIntegerValue::SetBody(DWORD value)
{
    if (m_check && !m_check(value, 1))
        return false;
    m_value = value;
    return true;
}

bool CIntegerValue::Parse(const wchar_t* text, DWORD* value, bool final)
{
    wchar_t* end;
    if (m_hex) {
        const size_t length = wcslen(text);
        if (length <= 8 && (!final || length == 8)) {
            *value = wcstoul(text, &end, 16);
            return true;
        }
        CMenuSystem* system = g_menuSystem;
        system->SetHelpText(LocalisedString(0x176), 0, colour::kErrorText);
        PlayErrorSound(g_sounds);
        return false;
    }

    // A minus sign on its own is a number still being typed.
    if (m_signed && text[0] == L'-' && !text[1])
        return true;
    errno = 0;
    *value = m_signed ? static_cast<DWORD>(wcstol(text, &end, 10))
                      : wcstoul(text, &end, 10);
    if ((*value == 0xffffffffu || *value == 0x7fffffffu || *value == 0x80000000u) &&
        errno == ERANGE) {
        if (*value == 0x80000000u)
            SayTooSmall();
        else
            SayTooLarge();
        return false;
    }

    if (m_check)
        return m_check(*value, final);
    if (m_signed) {
        const int number = static_cast<int>(*value);
        if (number < static_cast<int>(m_minimum)) {
            SayTooSmall();
            return false;
        }
        if (number > static_cast<int>(m_maximum)) {
            SayTooLarge();
            return false;
        }
    } else if (*value < m_minimum || *value > m_maximum) {
        SayTooLarge();
        return false;
    }
    return true;
}

static void SayRange(CIntegerValue* setting, DWORD message, DWORD limit)
{
    wchar_t text[0x200];
    _snwprintf(text, 0x200, LocalisedString(message), setting->Title(), limit);
    text[0x1ff] = 0;
    g_menuSystem->SetHelpText(text, 0, colour::kErrorText);
}

void CIntegerValue::SayTooLarge() { SayRange(this, m_signed ? 0x173 : 0x175, m_maximum); }
void CIntegerValue::SayTooSmall() { SayRange(this, m_signed ? 0x172 : 0x174, m_minimum); }

// -- a line of text

CStringValue* CStringValue::Construct(const wchar_t* text, DWORD title, DWORD caption,
                                      TextCheck check, int shortKeys)
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = StringValue_table;
    m_check = check;
    StringConstructFrom(&m_text, text);
    m_shortKeys = static_cast<bool>(shortKeys);
    SetTitle(title);
    m_captionId = caption;
    return this;
}

bool CStringValue::FormatBody(wchar_t* text, DWORD* count)
{
    const DWORD size = *count;
    wcsncpy(text, m_text.Text(), size);
    text[size - 1] = 0;
    *count = m_text.length;
    return true;
}

bool CStringValue::SetTextBody(const wchar_t* text)
{
    if (m_check && !m_check(text, 1))
        return false;
    StringAssign(&m_text, text);
    return true;
}

DWORD CStringValue::StateBody() { return 0; }

bool CStringValue::CheckTextBody(const wchar_t* text, int)
{
    return m_check ? m_check(text, 0) : true;
}

bool CStringValue::ResetBody() { return true; }

CPopupHandler* CStringValue::HandlerBody()
{
    CVirtualKeyboard* keyboard = g_keyboard;
    if (!keyboard)
        return nullptr;
    keyboard->SetKeys(m_shortKeys ? 0x93 : 0xbf);
    keyboard->SetSetting(this);
    keyboard->m_fresh = true;
    // With something already typed, start on Ok.
    if (m_text.length)
        GridSelect(keyboard->m_grid, 0xbb9);
    return keyboard->Handler();
}

// -- a passcode

class CPasscodeValue : public CValueItem {
public:
    CPasscodeValue* Construct(DWORD title, DWORD caption);
    void Destruct();
    void* DeletingDestructor(unsigned flags);

    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    bool ResetBody();
    CPopupHandler* HandlerBody();

    void* m_control;  // 24
    DWORD m_data;     // 28  handed to the control
};

CPasscodeValue* CPasscodeValue::Construct(DWORD title, DWORD caption)
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = PasscodeValue_table;
    m_control = nullptr;
    SetTitle(title);
    m_captionId = caption;
    return this;
}

void CPasscodeValue::Destruct()
{
    *reinterpret_cast<void* const**>(this) = PasscodeValue_table;
    DestroyListeners(&m_allocator);
}

void* CPasscodeValue::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

bool CPasscodeValue::FormatBody(wchar_t*, DWORD*) { return false; }
bool CPasscodeValue::SetTextBody(const wchar_t*) { return false; }
DWORD CPasscodeValue::StateBody() { return 0; }
bool CPasscodeValue::ResetBody() { return true; }

CPopupHandler* CPasscodeValue::HandlerBody()
{
    if (!m_control) {
        CCommonControl* made;
        if (CreateControl(g_controlContext, g_passcodeControlDescription, &made) >= 0)
            m_control = DynamicCast(made, 0, CCommonControl_type, CPasscodeCtrl_type, FALSE);
    }
    CPasscodeCtrl* control = static_cast<CPasscodeCtrl*>(m_control);
    if (control) {
        control->m_setting = this;
        memcpy(control->m_entered, &m_data, sizeof(control->m_entered));
    }
    control->Reset();
    return HandlerAt64(m_control);
}

// -- the EEPROM checksums

class CChecksumValue : public CValueItem {
public:
    virtual DWORD Sum();  // 9

    CChecksumValue* Construct(DWORD id, DWORD title, DWORD help);

    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    bool ResetBody();
    CPopupHandler* HandlerBody();
};

CChecksumValue* CChecksumValue::Construct(DWORD id, DWORD title, DWORD help)
{
    m_begin = nullptr;
    m_end = nullptr;
    m_capacity = nullptr;
    *reinterpret_cast<void* const**>(this) = ChecksumValue_table;
    Register(id, title, 0, help);
    return this;
}

bool CChecksumValue::FormatBody(wchar_t* text, DWORD* count)
{
    const DWORD sum = Sum();
    const int written = _snwprintf(text, *count, L"0x%08X", sum);
    if (written < 0)
        return false;
    *count = written;
    return true;
}

bool CChecksumValue::SetTextBody(const wchar_t*) { return false; }
DWORD CChecksumValue::StateBody() { return 1; }
bool CChecksumValue::ResetBody() { return true; }
CPopupHandler* CChecksumValue::HandlerBody() { return nullptr; }

class CEEPROMChecksum : public CChecksumValue {
public:
    CEEPROMChecksum* Construct();
    DWORD SumBody();
};

class CFactoryChecksum : public CChecksumValue {
public:
    CFactoryChecksum* Construct();
    DWORD SumBody();
};

class CUserChecksum : public CChecksumValue {
public:
    CUserChecksum* Construct();
    DWORD SumBody();
};

class CEncryptedChecksum : public CChecksumValue {
public:
    CEncryptedChecksum* Construct();
    DWORD SumBody();
};

CEEPROMChecksum* CEEPROMChecksum::Construct()
{
    CChecksumValue::Construct(0xa0, 0x1777, 0x1778);
    *reinterpret_cast<void* const**>(this) = EepromChecksum_table;
    return this;
}

CFactoryChecksum* CFactoryChecksum::Construct()
{
    CChecksumValue::Construct(0xa1, 0x1779, 0x177a);
    *reinterpret_cast<void* const**>(this) = FactoryChecksum_table;
    return this;
}

CUserChecksum* CUserChecksum::Construct()
{
    CChecksumValue::Construct(0xa2, 0x177b, 0x177c);
    *reinterpret_cast<void* const**>(this) = UserChecksum_table;
    return this;
}

CEncryptedChecksum* CEncryptedChecksum::Construct()
{
    CChecksumValue::Construct(0xa3, 0x177d, 0x177e);
    *reinterpret_cast<void* const**>(this) = EncryptedChecksum_table;
    return this;
}

DWORD CEEPROMChecksum::SumBody() { return g_config.EepromSum(); }
DWORD CFactoryChecksum::SumBody() { return g_config.FactorySum(); }
DWORD CUserChecksum::SumBody() { return g_config.UserSum(); }
DWORD CEncryptedChecksum::SumBody() { return g_config.EncryptedSum(); }

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char ChecksumValue_tableDataType[];
extern "C" const char EepromChecksum_tableDataType[];
extern "C" const char EncryptedChecksum_tableDataType[];
extern "C" const char FactoryChecksum_tableDataType[];
extern "C" const char IntegerValue_tableDataType[];
extern "C" const char PasscodeValue_tableDataType[];
extern "C" const char StringValue_tableDataType[];
extern "C" const char UserChecksum_tableDataType[];

SEEN(&CValueItem::CaptionBody);
SEEN(&CValueItem::CheckTextBody);
SEEN(&CValueItem::ShowHelpBody);
SEEN(&CValueItem::TitleBody);

// 0007b838
const VTable<11> IntegerValue_tableData = {
    IntegerValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CIntegerValue::CaptionBody),  // 02
        SLOT(CIntegerValue::FormatBody),  // 03
        SLOT(CIntegerValue::SetTextBody),  // 04
        SLOT(CIntegerValue::StateBody),  // 05
        SLOT(CIntegerValue::CheckTextBody),  // 06
        SLOT(CIntegerValue::ResetBody),  // 07
        SLOT(CIntegerValue::HandlerBody),  // 08
        SLOT(CIntegerValue::ValueBody),  // 09
        SLOT(CIntegerValue::SetBody),  // 10
    },
};

// 0007b874
const VTable<10> ChecksumValue_tableData = {
    ChecksumValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CChecksumValue::FormatBody),  // 03
        SLOT(CChecksumValue::SetTextBody),  // 04
        SLOT(CChecksumValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CChecksumValue::ResetBody),  // 07
        SLOT(CChecksumValue::HandlerBody),  // 08
        PLAIN_SLOT(PureCall),  // 09
    },
};

// 0007b8a8
const VTable<10> EepromChecksum_tableData = {
    EepromChecksum_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CChecksumValue::FormatBody),  // 03
        SLOT(CChecksumValue::SetTextBody),  // 04
        SLOT(CChecksumValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CChecksumValue::ResetBody),  // 07
        SLOT(CChecksumValue::HandlerBody),  // 08
        SLOT(CEEPROMChecksum::SumBody),  // 09
    },
};

// 0007b8dc
const VTable<10> FactoryChecksum_tableData = {
    FactoryChecksum_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CChecksumValue::FormatBody),  // 03
        SLOT(CChecksumValue::SetTextBody),  // 04
        SLOT(CChecksumValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CChecksumValue::ResetBody),  // 07
        SLOT(CChecksumValue::HandlerBody),  // 08
        SLOT(CFactoryChecksum::SumBody),  // 09
    },
};

// 0007b910
const VTable<10> UserChecksum_tableData = {
    UserChecksum_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CChecksumValue::FormatBody),  // 03
        SLOT(CChecksumValue::SetTextBody),  // 04
        SLOT(CChecksumValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CChecksumValue::ResetBody),  // 07
        SLOT(CChecksumValue::HandlerBody),  // 08
        SLOT(CUserChecksum::SumBody),  // 09
    },
};

// 0007b944
const VTable<10> EncryptedChecksum_tableData = {
    EncryptedChecksum_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CChecksumValue::FormatBody),  // 03
        SLOT(CChecksumValue::SetTextBody),  // 04
        SLOT(CChecksumValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CChecksumValue::ResetBody),  // 07
        SLOT(CChecksumValue::HandlerBody),  // 08
        SLOT(CEncryptedChecksum::SumBody),  // 09
    },
};

// 0007be38
const VTable<10> PasscodeValue_tableData = {
    PasscodeValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CPasscodeValue::FormatBody),  // 03
        SLOT(CPasscodeValue::SetTextBody),  // 04
        SLOT(CPasscodeValue::StateBody),  // 05
        SLOT(CValueItem::CheckTextBody),  // 06
        SLOT(CPasscodeValue::ResetBody),  // 07
        SLOT(CPasscodeValue::HandlerBody),  // 08
        SLOT(CPasscodeValue::DeletingDestructor),  // 09
    },
};

// 0007be6c
const VTable<9> StringValue_tableData = {
    StringValue_tableDataType,
    {
        SLOT(CValueItem::TitleBody),  // 00
        SLOT(CValueItem::ShowHelpBody),  // 01
        SLOT(CValueItem::CaptionBody),  // 02
        SLOT(CStringValue::FormatBody),  // 03
        SLOT(CStringValue::SetTextBody),  // 04
        SLOT(CStringValue::StateBody),  // 05
        SLOT(CStringValue::CheckTextBody),  // 06
        SLOT(CStringValue::ResetBody),  // 07
        SLOT(CStringValue::HandlerBody),  // 08
    },
};

namespace {

template <class T>
void* MakeSum()
{
    void* memory = xs_new(0x24);
    return memory ? static_cast<T*>(memory)->Construct() : nullptr;
}

}  // namespace

// The four checksums the certification screen shows.
extern "C" void CreateChecksumSettings()
{
    if (g_eepromSumSetting)
        return;
    g_eepromSumSetting = MakeSum<CEEPROMChecksum>();
    g_factorySumSetting = MakeSum<CFactoryChecksum>();
    g_userSumSetting = MakeSum<CUserChecksum>();
    g_encryptedSumSetting = MakeSum<CEncryptedChecksum>();
}

CValueItem* ConstructPasscode(void* memory, DWORD title, DWORD caption)
{
    return static_cast<CPasscodeValue*>(memory)->Construct(title, caption);
}
