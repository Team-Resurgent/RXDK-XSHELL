// CCompositeControl: a control with a linked list of child controls.
#include "dialogs.h"
#include "menu.h"
#include "vtables.h"

// The list of controls to make, if `size` says it is one.
extern "C" const ControlList* __stdcall FindControlList(void* a, void* b);
extern "C" const ControlList* __stdcall FindControlList(void* a, void* b)
{
    return reinterpret_cast<DWORD_PTR>(b) == 8 ? static_cast<const ControlList*>(a) : nullptr;
}

// The sibling links are members of the child, read as CCompositeControl's.
static inline CCompositeControl* Node(CCommonControl* control)
{
    return static_cast<CCompositeControl*>(control);
}

CCompositeControl* CCompositeControl::Construct()
{
    CCommonControl::Construct();
    m_firstChild = nullptr;
    m_lastChild = nullptr;
    m_childCount = 0;
    *reinterpret_cast<void* const**>(this) = CCompositeControl_vtable;
    return this;
}

void CCompositeControl::Destruct()
{
    *reinterpret_cast<void* const**>(this) = CCompositeControl_vtable;
    for (CCompositeControl* child = m_firstChild; child;) {
        CCompositeControl* next = child->m_next;
        child->Destroy(1);
        child = next;
    }
    CCommonControl::Destruct();
}

void* CCompositeControl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

// Creates each described child and appends it. Stops at the first failure.
HRESULT CCompositeControl::CreateChildrenBody(void* context, void* a, void* b)
{
    const ControlList* list = FindControlList(a, b);
    if (!list)
        return E_INVALIDARG;

    HRESULT hr = S_OK;
    for (DWORD i = 0; i < list->count; i++) {
        CCommonControl* child;
        hr = CreateControl(context, list->items[i], &child);
        if (FAILED(hr))
            break;
        child->SetParent(this);
        child->SetBounds(&m_screen);
        m_childCount++;
        CCompositeControl* node = Node(child);
        if (!m_firstChild) {
            m_lastChild = node;
            m_firstChild = node;
        } else {
            m_lastChild->m_next = node;
            node->m_previous = m_lastChild;
            m_lastChild = node;
        }
    }
    return hr;
}

void CCompositeControl::DrawBody(void* context)
{
    if (!IsVisible())
        return;
    for (CCompositeControl* child = m_firstChild; child; child = child->m_next)
        child->Draw(context);
}

void CCompositeControl::HandleInputBody(void* a, void* b)
{
    for (CCompositeControl* child = m_firstChild; child; child = child->m_next)
        child->HandleInput(a, b);
}

void CCompositeControl::MoveBody(LONG x, LONG y, bool absolute)
{
    CCommonControl::MoveBody(x, y, absolute);
    LayoutChildren();
}

void CCompositeControl::SetWidthBody(LONG width)
{
    CCommonControl::SetWidthBody(width);
    LayoutChildren();
}

void CCompositeControl::SetHeightBody(LONG height)
{
    CCommonControl::SetHeightBody(height);
    LayoutChildren();
}

void CCompositeControl::SetBoundsBody(const RECT* bounds)
{
    CCommonControl::SetBoundsBody(bounds);
    LayoutChildren();
}

void CCompositeControl::SetOriginBody(LONG x, LONG y)
{
    CCommonControl::SetOriginBody(x, y);
    for (CCompositeControl* child = m_firstChild; child; child = child->m_next)
        child->SetOrigin(x, y);
}

void CCompositeControl::SetFlag2Body(bool on)
{
    CCommonControl::SetFlag2Body(on);
    for (CCompositeControl* child = m_firstChild; child; child = child->m_next)
        child->SetFlag2(on);
}

void CCompositeControl::SetVisibleBody(bool visible)
{
    CCommonControl::SetVisibleBody(visible);
    for (CCompositeControl* child = m_firstChild; child; child = child->m_next)
        child->SetVisible(visible);
}

void CCompositeControl::SetFlag4Body(bool on)
{
    CCommonControl::SetFlag4Body(on);
    for (CCompositeControl* child = m_firstChild; child; child = child->m_next)
        child->SetFlag4(on);
}

CCommonControl* CCompositeControl::FirstChildBody()
{
    return m_firstChild;
}

CCommonControl* CCompositeControl::LastChildBody()
{
    return m_lastChild;
}

// The sibling after `child`, or null if it is not a child of this control.
CCommonControl* CCompositeControl::NextChildBody(CCommonControl* child)
{
    for (CCompositeControl* node = m_firstChild; node; node = node->m_next) {
        if (node == child)
            return node->m_next;
    }
    return nullptr;
}

// A subId of -1 matches any.
CCommonControl* CCompositeControl::FindChildBody(DWORD id, DWORD subId)
{
    for (CCompositeControl* node = m_firstChild; node; node = node->m_next) {
        if (node->m_id == id && (node->m_subId == subId || subId == 0xFFFFFFFF))
            return node;
    }
    return nullptr;
}

// Inserts `child` after `after`, or at the front when `after` is null.
void CCompositeControl::InsertChildBody(CCommonControl* child, CCommonControl* after)
{
    CCompositeControl* node = Node(child);
    node->SetParent(this);
    node->SetBounds(&m_screen);
    node->SetOrigin(m_originX, m_originY);
    m_childCount++;

    node->m_previous = Node(after);
    if (after) {
        node->m_next = Node(after)->m_next;
        Node(after)->m_next = node;
    } else {
        node->m_next = m_firstChild;
        m_firstChild = node;
    }
    if (node->m_next)
        node->m_next->m_previous = node;
    else
        m_lastChild = node;
}

// Unlinks `child`; does not destroy it.
void CCompositeControl::RemoveChildBody(CCommonControl* child)
{
    if (!child || child->m_parent != this)
        return;
    CCompositeControl* node = Node(child);
    m_childCount--;
    if (node->m_previous)
        node->m_previous->m_next = node->m_next;
    else
        m_firstChild = node->m_next;
    if (node->m_next)
        node->m_next->m_previous = node->m_previous;
    else
        m_lastChild = node->m_previous;
}

void CCompositeControl::OnChildVisibilityBody(CCommonControl*, bool)
{
}

void CCompositeControl::LayoutChildrenBody()
{
    for (CCompositeControl* child = m_firstChild; child; child = child->m_next)
        child->SetBounds(&m_screen);
}

// How a description with no kind of its own, but children, is made.
extern "C" HRESULT __stdcall CreateComposite(void* context, const ControlDescription* description,
                                              CCompositeControl** created);
extern "C" HRESULT __stdcall CreateComposite(void* context, const ControlDescription* description,
                                              CCompositeControl** created)
{
    return CreateOfClass(context, description, created);
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CCompositeControl_tableType[];

SEEN(&CCommonControl::InitBody);
SEEN(&CCommonControl::UpdateScreenRectBody);

// 0007b43c
const VTable<22> CCompositeControl_table = {
    CCompositeControl_tableType,
    {
        SLOT(CCompositeControl::DeletingDestructor),  // 00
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
