// The on-screen keyboard. It edits one setting at a time.
#pragma once
#include <wctype.h>

#include "dialogs.h"
#include "grid.h"

const int kTextSize = 256;

class CVirtualKeyboard : public CCompositeControl {
public:
    CVirtualKeyboard* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    static HRESULT __stdcall New(void* context, const ControlDescription* description,
                                  CVirtualKeyboard** created);
    static HRESULT __stdcall Create(void* context,
                                     const ControlDescription* description);
    static HRESULT Register();

    HRESULT FindParts(void* context);

    CPopupHandler* Handler() { return reinterpret_cast<CPopupHandler*>(&m_handlerTable); }

    // Editing. Each answers a key; `result` closes the pop-up when not 0.
    bool Activate(int* result);
    bool Type(DWORD key, int* result);
    bool Backspace(int* result);
    bool Clear(int* result);
    bool Accept(int* result);
    bool Cancel(int* result);
    bool Shift(int* result);
    bool ToggleHex(int* result);

    bool SetSetting(CValueItem* setting);
    void SetKeys(DWORD keys);
    void Relabel(DWORD key, CCommonControl* button);
    void UpdateKeys();

    wchar_t Cased(wint_t key) { return m_capitals ? towupper(key) : towlower(key); }
    void ShowText()
    {
        if (m_textControl)
            m_textControl->SetText(m_text, 0);
    }

    void* const* m_handlerTable;    // 064
    CCompositeControl* m_grid;      // 068
    CTextControl* m_textControl;    // 06c
    CTextControl* m_caption;        // 070
    CValueItem* m_setting;          // 074
    DWORD m_keys;                   // 078
    bool m_hex;                     // 07c
    bool m_capitals;                // 07d
    bool m_hexOnly;                 // 07e
    WORD m_unknown80;               // 080
    BYTE m_unused82[0x1E];          // 082
    wchar_t m_text[kTextSize];      // 0a0
    int m_length;                   // 2a0
    bool m_fresh;                   // 2a4  the next character replaces the text
};

#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(offsetof(CVirtualKeyboard, m_grid) == 0x68);
static_assert(offsetof(CVirtualKeyboard, m_setting) == 0x74);
static_assert(offsetof(CVirtualKeyboard, m_text) == 0xA0);
static_assert(offsetof(CVirtualKeyboard, m_length) == 0x2A0);
static_assert(sizeof(CVirtualKeyboard) == 0x2A8);

// The one keyboard, once the screens have made it.
extern "C" CVirtualKeyboard* g_keyboard;
