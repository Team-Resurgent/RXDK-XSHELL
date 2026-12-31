// CMenuScreen's shared methods, and CStdMenuScreen: a screen showing one list.
#include "menu.h"
#include "vtables.h"
#include "typeinfo.h"
#include "theme_colours.h"

HRESULT CMenuScreen::SetTitleBody(const wchar_t* title)
{
    if (m_title) {
        free(m_title);
        m_title = nullptr;
    }
    if (title) {
        const size_t bytes = (wcslen(title) + 1) * sizeof(wchar_t);
        m_title = static_cast<wchar_t*>(malloc(bytes));
        if (!m_title)
            return E_OUTOFMEMORY;
        memcpy(m_title, title, bytes);
    }
    g_menuSystem->m_titleStale = true;
    return S_OK;
}

const wchar_t* CMenuScreen::TitleBody() { return m_title; }
CMenuScreen* CMenuScreen::ParentBody() { return m_parent; }
void CMenuScreen::SetParentBody(CMenuScreen* parent) { m_parent = parent; }
void CMenuScreen::OnEnterBody() {}
void CMenuScreen::OnLeaveBody() {}
void CMenuScreen::Slot11Body(void*) {}
void CMenuScreen::OnPopupResultBody(int, void*) {}
int CMenuScreen::Slot15Body() { return 2; }

HRESULT __stdcall CStdMenuScreen::Create(void* context, const ControlDescription* description,
                                          CStdMenuScreen** created)
{
    *created = nullptr;
    CStdMenuScreen* screen = static_cast<CStdMenuScreen*>(xs_new(sizeof(CStdMenuScreen)));
    if (!screen)
        return E_OUTOFMEMORY;
    *reinterpret_cast<void* const**>(screen) = CStdMenuScreen_vtable;
    screen->m_title = nullptr;
    screen->m_menu = nullptr;
    screen->m_root = nullptr;

    const HRESULT hr = screen->Init(context, description);
    if (FAILED(hr))
        screen->Destroy(1);
    else
        *created = screen;
    return hr;
}

void CStdMenuScreen::Destruct()
{
    *reinterpret_cast<void* const**>(this) = CStdMenuScreen_vtable;
    if (m_root)
        m_root->Destroy(1);
}

void* CStdMenuScreen::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

static CCompositeControl* AsList(void* control)
{
    return static_cast<CCompositeControl*>(
        DynamicCast(control, 0, CCommonControl_type, CListControl_type, FALSE));
}

static CMenuItem* AsItem(void* control)
{
    return static_cast<CMenuItem*>(
        DynamicCast(control, 0, CCommonControl_type, CMenuItem_type, FALSE));
}

// The described control is the list itself, or a frame holding it as child
// 0x44F.
HRESULT CStdMenuScreen::InitBody(void* context, const ControlDescription* description)
{
    CCommonControl* control;
    if (CreateControl(context, description, &control) < 0)
        return E_FAIL;

    m_menu = AsList(control);
    if (m_menu) {
        m_root = m_menu;
    } else {
        m_root = static_cast<CCompositeControl*>(
            DynamicCast(control, 0, CCommonControl_type, CCompositeControl_type, FALSE));
        if (!m_root) {
            if (control)
                control->Destroy(1);
            return E_INVALIDARG;
        }
        m_menu = AsList(m_root->FindChild(0x44F, 2));
        if (!m_menu) {
            if (m_root)
                m_root->Destroy(1);
            m_root = nullptr;
            return E_INVALIDARG;
        }
    }

    m_menu->SetOrigin(g_menuSystem->m_width, g_menuSystem->m_height);
    for (CCommonControl* child = m_menu->FirstChild(); child; child = m_menu->NextChild(child)) {
        if (CMenuItem* item = AsItem(child))
            item->SetScreen(this);
    }
    return S_OK;
}

bool CStdMenuScreen::HandleButtonBody(int button)
{
    bool moved;
    switch (button) {
    case 0:    // A
    case 3:    // Y, which only the DXT Plugins rows take
    case 10: { // Start
        void* current = ListCurrent(m_menu);
        if (!current)
            return false;
        CMenuItem* item = AsItem(current);
        return item ? item->HandleButton(button) : false;
    }
    case 1:    // B
    case 11:   // Back
        g_menuSystem->Back();
        PlayBackSound(g_sounds);
        return true;
    case 12:   // up, and up-left, up-right
    case 16:
    case 17:
        moved = ListMoveUp(m_menu);
        break;
    case 13:   // down, and down-left, down-right
    case 18:
    case 19:
        if (!m_menu)
            return true;
        moved = ListMoveDown(m_menu);
        break;
    default:
        return false;
    }
    if (moved)
        UpdateHighlight();
    return true;
}

// Kind 1 is the Back hint, shown as 0x3C when there is somewhere to go back to.
int CStdMenuScreen::GetButtonHintBody(int kind)
{
    if (kind == 1 && Parent())
        return 0x3C;
    if (m_menu) {
        if (void* current = ListCurrent(m_menu)) {
            if (CMenuItem* item = AsItem(current))
                return item->GetButtonHint(kind);
        }
    }
    return 0;
}

void CStdMenuScreen::DrawBody(void* context) { m_root->Draw(context); }

void CStdMenuScreen::HandleInputBody(void* a, DWORD b)
{
    m_root->HandleInput(a, reinterpret_cast<void*>(b));
}

void CStdMenuScreen::RefreshBody()
{
    if (CMenuItem* item = AsItem(ListCurrent(m_menu)))
        item->Highlighted();
}

bool CStdMenuScreen::Slot13Body() { return m_menu ? ListQuery(m_menu) : false; }

// +0x70 is a member of the list's own class, not yet written.
bool CStdMenuScreen::Slot14Body()
{
    return m_menu && reinterpret_cast<const DWORD*>(m_menu)[0x70 / 4] != 0;
}

void CStdMenuScreen::UpdateHighlightBody()
{
    RefreshBody();
    PlayMoveSound(g_sounds);
}

// Slots the console's screens share: no help line, and two that answer no.
extern "C" void __thiscall ScreenClearHelp(void*);
extern "C" void __thiscall ScreenClearHelp(void*)
{
    g_menuSystem->SetHelpText(nullptr, 0, colour::kText);
}

extern "C" bool __thiscall ScreenNo13(void*);
extern "C" bool __thiscall ScreenNo13(void*) { return false; }

extern "C" bool __thiscall ScreenNo14(void*);
extern "C" bool __thiscall ScreenNo14(void*) { return false; }

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CStdMenuScreen_tableType[];

// 0007b504
const VTable<19> CStdMenuScreen_table = {
    CStdMenuScreen_tableType,
    {
        SLOT(CStdMenuScreen::HandleButtonBody),  // 00
        SLOT(CStdMenuScreen::GetButtonHintBody),  // 01
        SLOT(CStdMenuScreen::DrawBody),  // 02
        SLOT(CStdMenuScreen::HandleInputBody),  // 03
        SLOT(CMenuScreen::SetTitleBody),  // 04
        SLOT(CMenuScreen::TitleBody),  // 05
        SLOT(CMenuScreen::ParentBody),  // 06
        SLOT(CMenuScreen::SetParentBody),  // 07
        SLOT(CMenuScreen::OnEnterBody),  // 08
        SLOT(CMenuScreen::OnLeaveBody),  // 09
        SLOT(CStdMenuScreen::RefreshBody),  // 10
        SLOT(CMenuScreen::Slot11Body),  // 11
        SLOT(CMenuScreen::OnPopupResultBody),  // 12
        SLOT(CStdMenuScreen::Slot13Body),  // 13
        SLOT(CStdMenuScreen::Slot14Body),  // 14
        SLOT(CMenuScreen::Slot15Body),  // 15
        SLOT(CStdMenuScreen::UpdateHighlightBody),  // 16
        SLOT(CStdMenuScreen::DeletingDestructor),  // 17
        SLOT(CStdMenuScreen::InitBody),  // 18
    },
};
