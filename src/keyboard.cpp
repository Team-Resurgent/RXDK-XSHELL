// The on-screen keyboard: a grid of keys, the line being typed and a caption,
// shown as a pop-up that edits one setting. Written from the console's binary.
#include <stdlib.h>
#include <string.h>
#include <wctype.h>

#include "keyboard.h"
#include "vtables.h"
#include "typeinfo.h"
#include "popups.h"
#include "theme_colours.h"

// Adds a control type to those a screen description may name.
extern "C" bool __stdcall RegisterControlType(const void* type);
extern "C" void __thiscall PlaySortSound(void* sounds);

namespace {


const DWORD kControlType = 0x69;

// The keys that do not type themselves, and what the pop-up returns.
const DWORD kBackspaceKey = 0xBB8;
const DWORD kAcceptKey = 0xBB9;
const DWORD kCancelKey = 0xBBA;
const DWORD kShiftKey = 0xBBB;
const DWORD kClearKey = 0xBBC;
const DWORD kHexKey = 0xBBD;
const int kAccepted = 0xBB9;
const int kCancelled = 0xBBA;

// Which keys a setting allows. Three whole values also change how typing works.
enum Keys : DWORD {
    kHexLetters = 0x01,
    kDigits = 0x02,
    kDot = 0x04,
    kDash = 0x08,
    kLetters = 0x10,  // the other letters, and space
    kUnderscore = 0x20,
    kHexToggle = 0x40,
    kClear = 0x80,

    kAddress = 6,               // four numbers with dots
    kHexNumber = 0x83,          // "0x" and hex digits
    kProductKey = 0x80000083,   // pairs of digits with dashes
};

const int kAddressParts = 3;  // dots in an address
const int kProductKeyLength = 17;
const DWORD kProductKeyWrong = 0x17C;

void Refuse() { PlayErrorSound(g_sounds); }

void SayProductKeyWrong()
{
    g_menuSystem->SetHelpText(LocalisedString(kProductKeyWrong), 0, colour::kErrorText);
}

}  // namespace

// The keyboard seen as a pop-up: `this` is 64 bytes into it.
class CKeyboardHandler {
public:
    void* DeletingDestructor(unsigned flags);
    bool HandleButtonBody(int button, int* result);
    int GetButtonHintBody(int kind);
    void RefreshBody();

    CVirtualKeyboard* Keyboard()
    {
        return reinterpret_cast<CVirtualKeyboard*>(reinterpret_cast<BYTE*>(this) - 0x64);
    }
};

// -- making and unmaking it

CVirtualKeyboard* CVirtualKeyboard::Construct()
{
    CCompositeControl::Construct();
    m_grid = nullptr;
    m_textControl = nullptr;
    m_caption = nullptr;
    m_setting = nullptr;
    m_hex = false;
    m_capitals = false;
    m_hexOnly = false;
    m_unknown80 = 0;
    *reinterpret_cast<void* const**>(this) = CVirtualKeyboard_vtable;
    m_handlerTable = CKeyboardHandler_vtable;
    m_keys = kHexLetters | kDigits | kDot | kDash | kLetters | kUnderscore | kClear;
    m_fresh = true;
    return this;
}

void CVirtualKeyboard::Destruct()
{
    m_handlerTable = CPopupHandler_vtable;
    CCompositeControl::Destruct();
}

void* CVirtualKeyboard::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

void* CKeyboardHandler::DeletingDestructor(unsigned flags)
{
    return Keyboard()->DeletingDestructor(flags);
}

HRESULT __stdcall CVirtualKeyboard::New(void* context, const ControlDescription* description,
                                         CVirtualKeyboard** created)
{
    *created = nullptr;
    if (description->dataSize)
        return E_INVALIDARG;
    void* memory = xs_new(sizeof(CVirtualKeyboard));
    if (!memory)
        return E_OUTOFMEMORY;
    CVirtualKeyboard* keyboard = static_cast<CVirtualKeyboard*>(memory)->Construct();

    HRESULT hr = keyboard->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = keyboard->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr))
        hr = keyboard->FindParts(context);
    if (SUCCEEDED(hr))
        *created = keyboard;
    else
        keyboard->Destroy(1);
    return hr;
}

HRESULT CVirtualKeyboard::FindParts(void*)
{
    m_grid = ControlAs<CCompositeControl>(FindChild(0x64, 7), CGridControl_type);
    if (!m_grid)
        return E_INVALIDARG;
    m_textControl = ControlAs<CTextControl>(FindChild(0x65, 1), CTextControl_type);
    if (!m_textControl)
        return E_INVALIDARG;
    m_caption = ControlAs<CTextControl>(FindChild(0x66, 1), CTextControl_type);
    return S_OK;
}

HRESULT CVirtualKeyboard::Register()
{
    struct {
        DWORD unknown;
        DWORD type;
        HRESULT(__stdcall* create)(void*, const ControlDescription*);
    } const type = {0, kControlType, &CVirtualKeyboard::Create};
    return RegisterControlType(&type) ? S_OK : E_FAIL;
}

// The one keyboard, made with the screens.
HRESULT __stdcall CVirtualKeyboard::Create(void* context, const ControlDescription* description)
{
    HRESULT hr = Register();
    if (FAILED(hr))
        return hr;
    CVirtualKeyboard* created = nullptr;
    hr = New(context, description, &created);
    if (FAILED(hr))
        return hr;
    g_keyboard = ControlAs<CVirtualKeyboard>(created, CVirtualKeyboard_type);
    if (!g_keyboard) {
        hr = E_INVALIDARG;
        if (created)
            created->Destroy(1);
    }
    return hr;
}

// -- what it edits

bool CVirtualKeyboard::SetSetting(CValueItem* setting)
{
    DWORD state = 0;
    DWORD count = kTextSize;
    m_setting = setting;
    if (setting) {
        setting->Format(m_text, &count);
        state = m_setting->State();
    } else {
        m_text[0] = 0;
    }
    m_length = wcslen(m_text);
    if (m_textControl) {
        m_textControl->SetText(m_text, 0);
        m_textControl->SetColour((state & 2) ? ThemeInputFullColour() : ThemeInputColour());
    }
    if (m_caption && m_setting) {
        const wchar_t* title = m_setting->Title();
        if (title)
            m_caption->SetText(title, 0);
    }
    return true;
}

void CVirtualKeyboard::SetKeys(DWORD keys)
{
    m_keys = keys;
    m_unknown80 = 0;
    m_hex = m_hexOnly = m_capitals = keys == kHexNumber;
    UpdateKeys();
    GridSelect(m_grid, kCancelKey);
}

// -- editing

bool CVirtualKeyboard::Activate(int* result)
{
    int column, row;
    const DWORD key = GridCurrent(m_grid, &column, &row)->m_id;
    switch (key) {
    case kBackspaceKey:
        return Backspace(result);
    case kAcceptKey:
        return Accept(result);
    case kCancelKey:
        return Cancel(result);
    case kShiftKey:
        return Shift(result);
    case kClearKey:
        return Clear(result);
    case kHexKey:
        return ToggleHex(result);
    }
    return Type(key, result);
}

bool CVirtualKeyboard::Type(DWORD key, int* result)
{
    *result = 0;
    bool dotAfter = false;

    if (m_fresh) {
        // The first character typed replaces what was there, if it will do.
        wchar_t first[2] = {Cased(static_cast<wint_t>(key)), 0};
        int final = 2;
        if ((m_keys == kAddress && key == L'.') || !m_setting->CheckText(first, final)) {
            Refuse();
            return false;
        }
        int ignored;
        Clear(&ignored);
        m_fresh = false;
    }

    if (m_keys == kAddress) {
        int dots = 0, digits = 0, value = 0;
        for (int i = 0; i < m_length; ++i) {
            if (m_text[i] == L'.') {
                ++dots;
                digits = value = 0;
            } else {
                ++digits;
                value = value * 10 + m_text[i] - L'0';
            }
        }
        int typed = key;
        if (key == L'.') {
            if (!digits || dots == kAddressParts) {
                Refuse();
                return false;
            }
        } else {
            typed = value * 10 + key - L'0';
            if (digits == 3 || typed > 255) {
                Refuse();
                return false;
            }
            // No further digit could follow: move on.
            if (typed > 25) {
                if (dots == kAddressParts)
                    GridSelect(m_grid, kAcceptKey);
                else
                    dotAfter = true;
            }
        }
        if (!typed) {
            if (digits) {
                Refuse();
                return false;
            }
            if (dots == kAddressParts)
                GridSelect(m_grid, kAcceptKey);
            else
                dotAfter = true;
        }
    }

    if (m_keys == kProductKey) {
        if (m_length == kProductKeyLength) {
            SayProductKeyWrong();
            Refuse();
            return false;
        }
        const int place = m_length % 3;
        if (place == 2)
            m_text[m_length++] = L'-';
        m_text[m_length++] = towlower(static_cast<wint_t>(key));
        if (place == 1 && m_length != kProductKeyLength)
            m_text[m_length++] = L'-';
        m_text[m_length] = 0;
    } else {
        if (m_length == kTextSize - 1) {
            Refuse();
            return false;
        }
        m_text[m_length++] = Cased(static_cast<wint_t>(key));
        m_text[m_length] = 0;
        if (dotAfter && m_length != kTextSize - 1) {
            m_text[m_length++] = L'.';
            m_text[m_length] = 0;
        }
        if (!m_setting->CheckText(m_text, 0x200)) {
            m_text[--m_length] = 0;
            Refuse();
            return false;
        }
    }
    m_textControl->SetText(m_text, 0);
    PlaySortSound(g_sounds);
    return true;
}

bool CVirtualKeyboard::Backspace(int* result)
{
    *result = 0;
    m_fresh = false;
    // The "0x" of a number that must be hex stays.
    if (m_length && !(m_hex && m_hexOnly && m_length == 2)) {
        m_text[--m_length] = 0;
        m_textControl->SetText(m_text, 0);
        PlaySortSound(g_sounds);
    } else {
        Refuse();
    }
    return true;
}

bool CVirtualKeyboard::Clear(int* result)
{
    if (m_hex && m_hexOnly) {
        wcscpy(m_text, L"0x");
        m_length = 2;
    } else {
        m_text[0] = 0;
        m_length = 0;
    }
    ShowText();
    *result = 0;
    PlaySelectSound(g_sounds);
    return true;
}

bool CVirtualKeyboard::Accept(int* result)
{
    if (m_keys == kProductKey && m_length && m_length != kProductKeyLength) {
        Refuse();
        SayProductKeyWrong();
        return false;
    }
    if (!m_setting->SetText(m_text)) {
        Refuse();
        return false;
    }
    SetSetting(nullptr);
    *result = kAccepted;
    PlaySelectSound(g_sounds);
    return true;
}

bool CVirtualKeyboard::Cancel(int* result)
{
    SetSetting(nullptr);
    *result = kCancelled;
    PlayBackSound(g_sounds);
    return true;
}

bool CVirtualKeyboard::Shift(int* result)
{
    if (m_hexOnly)
        return false;
    m_capitals = !m_capitals;
    UpdateKeys();
    PlaySortSound(g_sounds);
    *result = 0;
    return true;
}

bool CVirtualKeyboard::ToggleHex(int* result)
{
    wchar_t* end = nullptr;
    if (m_hex) {
        if (!m_text[2])
            m_text[0] = 0;
        else
            _snwprintf(m_text, kTextSize, L"%d", wcstoul(m_text, &end, 16));
        m_hex = false;
    } else {
        if (!m_text[0])
            wcscpy(m_text, L"0x");
        else
            _snwprintf(m_text, kTextSize, L"0x%x", wcstoul(m_text, &end, 10));
        m_hex = true;
    }
    m_textControl->SetText(m_text, 0);
    m_length = wcslen(m_text);
    UpdateKeys();
    PlaySortSound(g_sounds);
    *result = 0;
    return true;
}

// -- the keys themselves

void CVirtualKeyboard::Relabel(DWORD key, CCommonControl* button)
{
    wchar_t label[2] = {Cased(static_cast<wint_t>(key)), 0};
    CCompositeControl* composite = ControlAs<CCompositeControl>(button, CCompositeControl_type);
    if (!composite)
        return;
    if (CTextControl* text = ControlAs<CTextControl>(composite->FindChild(1, 1), CTextControl_type))
        text->SetText(label, 0);
}

void CVirtualKeyboard::UpdateKeys()
{
    for (CCommonControl* button = m_grid->FirstChild(); button;
         button = m_grid->NextChild(button)) {
        const DWORD key = button->m_id;
        bool allowed;
        if (key >= L'A' && key <= L'Z') {
            if (key <= L'F')
                // Where hex can be turned off, A to F are off with it.
                allowed = (m_keys & kHexLetters) && !((m_keys & kHexToggle) && !m_hex);
            else
                allowed = m_keys & kLetters;
            Relabel(key, button);
        } else if (key >= L'0' && key <= L'9') {
            allowed = m_keys & kDigits;
            Relabel(key, button);
        } else if (key == L' ' || key == kShiftKey) {
            allowed = m_keys & kLetters;
        } else if (key == L'_') {
            allowed = m_keys & kUnderscore;
        } else if (key == L'.') {
            allowed = m_keys & kDot;
        } else if (key == L'-') {
            allowed = m_keys & kDash;
        } else if (key == kClearKey) {
            button->SetVisible(m_keys & kClear);
            continue;
        } else if (key == kHexKey) {
            button->SetVisible(m_keys & kHexToggle);
            continue;
        } else {
            continue;
        }
        button->SetFlag2(allowed);
        button->SetFlag4(allowed);
    }
}

// -- as a pop-up

bool CKeyboardHandler::HandleButtonBody(int button, int* result)
{
    CVirtualKeyboard* keyboard = Keyboard();
    *result = 0;
    if (!keyboard->m_grid || !keyboard->m_textControl)
        return false;
    reinterpret_cast<CPopupHandler*>(this)->Refresh();

    int columns = 0, rows = 0;
    switch (button) {
    case 0:
    case 10:
        return keyboard->Activate(result);
    case 1:
    case 11:
        *result = kCancelled;
        keyboard->SetSetting(nullptr);
        PlayBackSound(g_sounds);
        return true;
    case 4:
        if (keyboard->m_keys == kAddress)
            return keyboard->Type(L'.', result);
        if (keyboard->m_keys & kLetters)
            return keyboard->Type(L' ', result);
        return false;
    case 5:
        return keyboard->Backspace(result);
    case 9:
        return keyboard->Shift(result);
    case 12: rows = -1; break;
    case 13: rows = 1; break;
    case 14: columns = 1; break;
    case 15: columns = -1; break;
    case 16: columns = -1; rows = -1; break;
    case 17: columns = 1; rows = -1; break;
    case 18: columns = -1; rows = 1; break;
    case 19: columns = 1; rows = 1; break;
    default:
        return false;
    }
    GridStep(keyboard->m_grid, columns, rows);
    PlayMoveSound(g_sounds);
    return true;
}

int CKeyboardHandler::GetButtonHintBody(int kind)
{
    CVirtualKeyboard* keyboard = Keyboard();
    switch (kind) {
    case 0: {
        int column, row;
        const DWORD key = GridCurrent(keyboard->m_grid, &column, &row)->m_id;
        return key == kAcceptKey ? 0x43 : key == kCancelKey ? 0x42 : 0x44;
    }
    case 1:
        return 0x42;
    case 4:
        if (keyboard->m_keys == kAddress)
            return 0x47;
        return (keyboard->m_keys & kLetters) ? 0x7F9 : 0;
    case 5:
        return 0x7F8;
    }
    return 0;
}

void CKeyboardHandler::RefreshBody()
{
    CValueItem* setting = Keyboard()->m_setting;
    g_menuSystem->SetHelpText(setting ? setting->Caption() : nullptr, 0, colour::kText);
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CKeyboardHandler_tableType[];
extern "C" const char CVirtualKeyboard_tableType[];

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
SEEN(&CDefaultPopupHandler::Slot3Body);
SEEN(&CDefaultPopupHandler::Slot4Body);
SEEN(&CDefaultPopupHandler::Slot5Body);
SEEN(&CDefaultPopupHandler::Slot7Body);
SEEN(&CDefaultPopupHandler::Slot8Body);

// 0007cd54
const VTable<9> CKeyboardHandler_table = {
    CKeyboardHandler_tableType,
    {
        SLOT(CKeyboardHandler::DeletingDestructor),  // 00
        SLOT(CKeyboardHandler::HandleButtonBody),  // 01
        SLOT(CKeyboardHandler::GetButtonHintBody),  // 02
        SLOT(CDefaultPopupHandler::Slot3Body),  // 03
        SLOT(CDefaultPopupHandler::Slot4Body),  // 04
        SLOT(CDefaultPopupHandler::Slot5Body),  // 05
        SLOT(CKeyboardHandler::RefreshBody),  // 06
        SLOT(CDefaultPopupHandler::Slot7Body),  // 07
        SLOT(CDefaultPopupHandler::Slot8Body),  // 08
    },
};

// 0007cd84
const VTable<22> CVirtualKeyboard_table = {
    CVirtualKeyboard_tableType,
    {
        SLOT(CVirtualKeyboard::DeletingDestructor),  // 00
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
    },
};
