// CSubMenuItem, the menu entry that opens another screen, and the default
// behaviour every menu item inherits.
#include "menu.h"
#include "vtables.h"
#include "theme_colours.h"

void CMenuItem::HighlightedBody()
{
    g_menuSystem->SetHelpText(nullptr, 0, colour::kText);
}

CSubMenuItem* CSubMenuItem::Construct()
{
    CCompositeControl::Construct();
    m_item.m_target = nullptr;
    *reinterpret_cast<void* const**>(this) = CSubMenuItem_vtable;
    *reinterpret_cast<void* const**>(&m_item) = CSubMenuItem_item_vtable;
    return this;
}

void CSubMenuItem::Destruct()
{
    CCompositeControl::Destruct();
}

void* CSubMenuItem::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

// What a sub-menu description carries in its data.
struct SubMenuData {
    void* screenA;
    void* screenB;
    DWORD titleId;
    DWORD helpId;
};

HRESULT __stdcall CSubMenuItem::Create(void* context, const ControlDescription* description,
                                        CSubMenuItem** created)
{
    *created = nullptr;
    if (description->dataSize != sizeof(SubMenuData))
        return E_INVALIDARG;
    const SubMenuData* data = static_cast<const SubMenuData*>(description->data);

    CSubMenuItem* item = static_cast<CSubMenuItem*>(xs_new(sizeof(CSubMenuItem)));
    if (!item)
        return E_OUTOFMEMORY;
    item->Construct();

    HRESULT hr = item->Init(&description->params);
    if (FAILED(hr))
        return hr;
    hr = item->CreateChildren(context, description->childrenA, description->childrenB);
    if (FAILED(hr))
        return hr;

    // A screen that cannot be created leaves an entry that only beeps.
    if (SUCCEEDED(CreateScreen(context, data->screenA, data->screenB, &item->m_item.m_target)))
        item->m_item.m_target->SetTitle(LookupString(context, data->titleId));
    item->m_item.m_helpId = data->helpId;
    *created = item;
    return hr;
}

void CSubMenuItemEntry::SetScreenBody(CMenuScreen* screen)
{
    if (m_target)
        m_target->SetParent(screen);
}

bool CSubMenuItemEntry::HandleButtonBody(int button)
{
    if (button == 0 || button == 10) {  // A or Start
        if (m_target) {
            PlaySelectSound(g_sounds);
            g_menuSystem->SetScreen(m_target);
        } else {
            PlayErrorSound(g_sounds);
        }
    }
    return false;
}

int CSubMenuItemEntry::GetButtonHintBody(int kind)
{
    return kind == 0 ? 0x44 : 0;
}

void CSubMenuItemEntry::HighlightedBody()
{
    if (m_helpId)
        g_menuSystem->SetHelpText(LocalisedString(m_helpId), 0, colour::kText);
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CSubMenuItem_item_tableType[];
extern "C" const char CSubMenuItem_tableType[];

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

// 0007c654
const VTable<4> CSubMenuItem_item_table = {
    CSubMenuItem_item_tableType,
    {
        SLOT(CSubMenuItemEntry::SetScreenBody),  // 00
        SLOT(CSubMenuItemEntry::HandleButtonBody),  // 01
        SLOT(CSubMenuItemEntry::GetButtonHintBody),  // 02
        SLOT(CSubMenuItemEntry::HighlightedBody),  // 03
    },
};

// 0007c66c
const VTable<22> CSubMenuItem_table = {
    CSubMenuItem_tableType,
    {
        SLOT(CSubMenuItem::DeletingDestructor),  // 00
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
