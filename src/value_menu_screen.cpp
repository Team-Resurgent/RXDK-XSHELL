// CValueMenuScreen: a screen that shows the pop-up for changing one setting,
// in place of a list. It has no destructor.
#include "dialogs.h"
#include "vtables.h"
#include "typeinfo.h"
#include "creators.h"

class CValueItemPopup : public CPopupHandler {
public:
    virtual void HandleInput(void* a, DWORD b);  // 7
};

class CValueMenuScreen : public CMenuScreen {
public:
    CValueMenuScreen* Construct();
    static HRESULT __stdcall Create(void* context, void* id,
                                     CValueMenuScreen** created);
    HRESULT InitBody(void* context, void* id);  // slot 16
    bool HandleButtonBody(int button);
    int GetButtonHintBody(int kind);
    void DrawBody(void* context);
    void HandleInputBody(void* a, DWORD b);
    void OnEnterBody();
    void OnLeaveBody();
    void RefreshBody();
    bool Slot13Body();
    bool Slot14Body();

    void* m_id;              // 0c
    CValueItem* m_setting;     // 10
    CCommonControl* m_view;  // 14  the pop-up, as something to draw
    CValueItemPopup* m_popup;  // 18
};

static_assert(sizeof(CValueMenuScreen) == 0x1c);

CValueMenuScreen* CValueMenuScreen::Construct()
{
    m_title = nullptr;
    m_parent = nullptr;
    *reinterpret_cast<void* const**>(this) = CValueMenuScreen_vtable;
    m_id = nullptr;
    m_setting = nullptr;
    m_view = nullptr;
    m_popup = nullptr;
    return this;
}

HRESULT __stdcall CValueMenuScreen::Create(void* context, void* id, CValueMenuScreen** created)
{
    *created = nullptr;
    void* memory = xs_new(sizeof(CValueMenuScreen));
    if (!memory)
        return E_OUTOFMEMORY;
    CValueMenuScreen* screen = static_cast<CValueMenuScreen*>(memory)->Construct();

    const HRESULT hr = screen->InitBody(context, id);
    if (FAILED(hr))
        xs_delete(screen);
    else
        *created = screen;
    return hr;
}

HRESULT CValueMenuScreen::InitBody(void*, void* id)
{
    m_id = id;
    m_setting = FindSetting(id);
    if (!m_setting)
        return E_INVALIDARG;
    SetTitle(m_setting->Title());
    return S_OK;
}

bool CValueMenuScreen::HandleButtonBody(int button)
{
    if (!m_popup)
        return false;
    int result = 0;
    const bool handled = m_popup->HandleButton(button, &result);
    if (result)
        g_menuSystem->Back();
    return handled;
}

int CValueMenuScreen::GetButtonHintBody(int kind)
{
    return m_popup ? m_popup->GetButtonHint(kind) : 0;
}

void CValueMenuScreen::DrawBody(void* context)
{
    if (m_view)
        m_view->Draw(context);
}

void CValueMenuScreen::HandleInputBody(void* a, DWORD b)
{
    if (m_popup)
        m_popup->HandleInput(a, b);
}

void CValueMenuScreen::OnEnterBody()
{
    m_popup = static_cast<CValueItemPopup*>(m_setting->Handler());
    m_view = static_cast<CCommonControl*>(
        DynamicCast(m_popup, 0, CInteractiveControl_type, CCommonControl_type, FALSE));
    if (m_view)
        m_view->SetOrigin(g_menuSystem->m_width, g_menuSystem->m_height);
}

void CValueMenuScreen::OnLeaveBody()
{
    m_popup = nullptr;
    m_view = nullptr;
}

void CValueMenuScreen::RefreshBody()
{
    if (m_popup)
        m_popup->Refresh();
}

bool CValueMenuScreen::Slot13Body() { return m_popup ? m_popup->Slot3() : false; }

bool CValueMenuScreen::Slot14Body() { return m_popup ? m_popup->Slot4() : false; }

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CValueMenuScreen_tableType[];

SEEN(&CMenuScreen::OnPopupResultBody);
SEEN(&CMenuScreen::ParentBody);
SEEN(&CMenuScreen::SetParentBody);
SEEN(&CMenuScreen::SetTitleBody);
SEEN(&CMenuScreen::Slot11Body);
SEEN(&CMenuScreen::Slot15Body);
SEEN(&CMenuScreen::TitleBody);

// 0007cbbc
const VTable<17> CValueMenuScreen_table = {
    CValueMenuScreen_tableType,
    {
        SLOT(CValueMenuScreen::HandleButtonBody),  // 00
        SLOT(CValueMenuScreen::GetButtonHintBody),  // 01
        SLOT(CValueMenuScreen::DrawBody),  // 02
        SLOT(CValueMenuScreen::HandleInputBody),  // 03
        SLOT(CMenuScreen::SetTitleBody),  // 04
        SLOT(CMenuScreen::TitleBody),  // 05
        SLOT(CMenuScreen::ParentBody),  // 06
        SLOT(CMenuScreen::SetParentBody),  // 07
        SLOT(CValueMenuScreen::OnEnterBody),  // 08
        SLOT(CValueMenuScreen::OnLeaveBody),  // 09
        SLOT(CValueMenuScreen::RefreshBody),  // 10
        SLOT(CMenuScreen::Slot11Body),  // 11
        SLOT(CMenuScreen::OnPopupResultBody),  // 12
        SLOT(CValueMenuScreen::Slot13Body),  // 13
        SLOT(CValueMenuScreen::Slot14Body),  // 14
        SLOT(CMenuScreen::Slot15Body),  // 15
        SLOT(CValueMenuScreen::InitBody),  // 16
    },
};

const CCommonControl* ValueScreenView(const CMenuScreen* screen)
{
    if (!screen || *reinterpret_cast<const void* const*>(screen) != CValueMenuScreen_table.slot)
        return nullptr;
    return static_cast<const CValueMenuScreen*>(screen)->m_view;
}

extern "C" const void* const kValueScreen = SLOT(CValueMenuScreen::Create);
