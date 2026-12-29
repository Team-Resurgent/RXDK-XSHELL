// The list control. Written from the console's binary.
#include "list.h"
#include "vtables.h"

namespace {

// A list's children are all composite controls, which hold the sibling links.
CCommonControl* Next(CCommonControl* child)
{
    return static_cast<CCompositeControl*>(child)->m_next;
}

CCommonControl* Previous(CCommonControl* child)
{
    return static_cast<CCompositeControl*>(child)->m_previous;
}

CListControl* List(CCompositeControl* list) { return static_cast<CListControl*>(list); }

}  // namespace

// The calls the rest of XShell makes on a list held as a composite control.
void* ListCurrent(CCompositeControl* list) { return List(list)->Current(); }
bool ListMoveUp(CCompositeControl* list) { return List(list)->MoveUp(); }
bool ListMoveDown(CCompositeControl* list) { return List(list)->MoveDown(); }
bool ListQuery(CCompositeControl* list) { return List(list)->HasMoreAbove(); }
bool ListSelect(CCompositeControl* list, DWORD id) { return List(list)->Select(id); }
void ListRefresh(CCompositeControl* list) { List(list)->Refresh(); }

CListControl* CListControl::Construct()
{
    CCompositeControl::Construct();
    *reinterpret_cast<void* const**>(this) = CListControl_vtable;
    m_highlight = nullptr;
    m_top = nullptr;
    m_current = nullptr;
    m_end = nullptr;
    return this;
}

void CListControl::Destruct()
{
    *reinterpret_cast<void* const**>(this) = CListControl_vtable;
    if (m_highlight)
        m_highlight->Destroy(1);
    CCompositeControl::Destruct();
}

void* CListControl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT __stdcall CListControl::Create(void* context, const ControlDescription* description,
                                        CListControl** created)
{
    *created = nullptr;
    void* memory = xs_new(sizeof(CListControl));
    CListControl* list = memory ? static_cast<CListControl*>(memory)->Construct() : nullptr;
    if (!list)
        return E_OUTOFMEMORY;
    HRESULT hr = list->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = list->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr))
        *created = list;
    else
        list->Destroy(1);
    return hr;
}

// The two arguments of a description are the data and its size.
HRESULT CListControl::CreateChildrenBody(void* context, void* data, void* size)
{
    if (reinterpret_cast<size_t>(size) != sizeof(ListData) || !data)
        return E_INVALIDARG;

    // The composite takes the list at the start: its address and size.
    HRESULT hr = CCompositeControl::CreateChildrenBody(
        context, data, reinterpret_cast<void*>(sizeof(ControlList)));
    if (SUCCEEDED(hr))
        hr = CreateControl(context, static_cast<const ListData*>(data)->highlight, &m_highlight);
    if (SUCCEEDED(hr)) {
        m_highlight->SetParent(this);
        m_highlight->SetBounds(&m_screen);
        if (m_firstChild && m_firstChild->IsVisible()) {
            m_top = m_firstChild;
            Arrange();
            if (CanSelect(m_firstChild))
                SetCurrent(m_firstChild);
        }
    }
    return hr;
}

void CListControl::DrawBody(void* context)
{
    if (!IsVisible())
        return;
    if (m_highlight->m_flags & kDrawnUnder)
        m_highlight->Draw(context);
    for (CCommonControl* child = m_top; child && child != m_end; child = Next(child))
        child->Draw(context);
    if (!(m_highlight->m_flags & kDrawnUnder))
        m_highlight->Draw(context);
}

void CListControl::HandleInputBody(void* a, void* b)
{
    CCompositeControl::HandleInputBody(a, b);
    m_highlight->HandleInput(a, b);
}

void CListControl::SetOriginBody(LONG x, LONG y)
{
    CCompositeControl::SetOriginBody(x, y);
    m_highlight->SetOrigin(x, y);
}

void CListControl::LayoutChildrenBody()
{
    CCompositeControl::LayoutChildrenBody();
    m_highlight->SetBounds(&m_screen);
}

void CListControl::UpdateScreenRectBody()
{
    CCommonControl::UpdateScreenRectBody();
    Arrange();
    if (m_current) {
        while (!IsShown(m_current) && ScrollDown())
            Arrange();
    }
}

bool CListControl::Arrange()
{
    if (!m_top)
        return false;
    if (!m_top->IsVisible()) {
        // The one before, or failing that the first, and on to a visible one.
        m_top = PreviousVisible(m_top, false);
        if (!m_top)
            m_top = FirstChild();
        if (!m_top)
            return false;
        m_top = NextVisible(m_top, false);
        if (!m_top)
            return false;
    }

    const LONG space = m_screen.bottom + 1 - m_screen.top;
    LONG used = 0;
    CCommonControl* child = m_top;
    do {
        const LONG offset = used;
        used += child->m_height;
        if (used >= space)
            break;
        child->Move(0, offset, true);
        child = NextVisible(child, false);
    } while (child);
    m_end = child;
    return true;
}

void CListControl::Refresh()
{
    if (Arrange())
        Show(m_current);
}

bool CListControl::IsShown(CCommonControl* child)
{
    for (CCommonControl* shown = m_top; shown && shown != m_end; shown = Next(shown)) {
        if (child == shown)
            return true;
    }
    return false;
}

CCommonControl* CListControl::NextVisible(CCommonControl* child, bool selectable)
{
    do {
        child = Next(child);
    } while (child && (!child->IsVisible() || (selectable && !CanSelect(child))));
    return child;
}

CCommonControl* CListControl::PreviousVisible(CCommonControl* child, bool selectable)
{
    do {
        child = Previous(child);
    } while (child && (!child->IsVisible() || (selectable && !CanSelect(child))));
    return child;
}

void CListControl::InsertChildBody(CCommonControl* child, CCommonControl* after)
{
    CCompositeControl::InsertChildBody(child, after);
    if (!m_top && child->IsVisible())
        m_top = child;
    Arrange();
    if (!m_current) {
        if (!child->IsVisible() || !CanSelect(child))
            return;
        m_current = child;
    }
    if (m_current) {
        while (!IsShown(m_current)) {
            if (ScrollDown())
                continue;
            while (!IsShown(m_current)) {
                if (!ScrollUp())
                    return;
            }
            break;
        }
        SetCurrent(m_current);
    }
    FillUp();
}

void CListControl::RemoveChildBody(CCommonControl* child)
{
    CCommonControl* top = m_top;
    CCommonControl* current = m_current;
    if (m_current == child) {
        current = NextVisible(child, true);
        if (!current)
            current = PreviousVisible(child, true);
    }
    if (m_top == child) {
        top = NextVisible(child, false);
        if (!top)
            top = PreviousVisible(child, false);
    }
    CCompositeControl::RemoveChildBody(child);
    m_top = top;
    Arrange();
    FillUp();
    SetCurrent(current);
}

void CListControl::OnChildVisibilityBody(CCommonControl* child, bool visible)
{
    CCommonControl* top = m_top;
    CCommonControl* current = m_current;
    if (!IsShown(child)) {
        Arrange();
        return;
    }
    if (!visible) {
        if (child == m_top) {
            top = PreviousVisible(child, false);
            if (!top)
                top = NextVisible(child, false);
        }
        if (child == m_current) {
            current = PreviousVisible(child, true);
            if (!current)
                current = NextVisible(child, true);
        }
    }
    // Scroll until what is to be current is in view.
    do {
        m_top = top;
        Arrange();
        if (IsShown(current))
            break;
        top = NextVisible(top, false);
    } while (top);
    SetCurrent(current);
}

bool CListControl::ScrollUp()
{
    if (!m_top)
        return false;
    CCommonControl* previous = PreviousVisible(m_top, false);
    if (!previous)
        return false;
    m_top = previous;
    Arrange();
    return true;
}

bool CListControl::ScrollDown()
{
    if (!m_top)
        return false;
    CCommonControl* next = NextVisible(m_top, false);
    if (!next || !m_end)
        return false;
    m_top = next;
    Arrange();
    return true;
}

bool CListControl::SetCurrent(CCommonControl* child)
{
    if (!child) {
        m_highlight->SetVisible(false);
        m_current = child;
        return false;
    }
    if (!IsShown(child))
        return false;
    m_highlight->SetVisible(true);
    m_current = child;
    m_highlight->CopyGeometry(child);
    return true;
}

bool CListControl::Show(CCommonControl* child)
{
    if (!child || !CanSelect(child))
        return false;
    if (m_top && !IsShown(child)) {
        CCommonControl* above = m_top;
        while (above && above != child)
            above = Previous(above);
        if (above) {
            m_top = above;
            Arrange();
        } else {
            while (!IsShown(child)) {
                if (!ScrollDown())
                    return false;
            }
        }
    }
    return SetCurrent(child);
}

bool CListControl::Select(DWORD id) { return Show(FindChild(id, 0xFFFFFFFF)); }

bool CListControl::MoveUp()
{
    if (!m_current)
        return false;
    CCommonControl* previous = PreviousVisible(m_current, true);
    if (!previous)
        return false;
    while (!SetCurrent(previous)) {
        if (!ScrollUp())
            return false;
    }
    return true;
}

bool CListControl::MoveDown()
{
    if (!m_current)
        return false;
    CCommonControl* next = NextVisible(m_current, true);
    if (!next)
        return false;
    while (!SetCurrent(next)) {
        if (!ScrollDown())
            return false;
    }
    return true;
}

CCommonControl* CListControl::Current() { return m_current; }

bool CListControl::HasMoreAbove() { return m_top && PreviousVisible(m_top, false); }

bool CListControl::HasMoreBelow() { return m_end != nullptr; }

void CListControl::FillUp()
{
    // Only at the bottom of the list, with something above.
    if (HasMoreBelow() || !HasMoreAbove())
        return;
    const LONG space = m_screen.bottom + 1 - m_screen.top;
    LONG used = 0;
    CCommonControl* child = m_top;
    do {
        used += child->m_height;
        child = NextVisible(child, false);
    } while (child);
    LONG room = space - used;
    if (room <= 0)
        return;

    CCommonControl* top = nullptr;
    for (child = PreviousVisible(m_top, false); child;
         child = PreviousVisible(child, false)) {
        const LONG height = child->m_height;
        if (height > room)
            break;
        top = child;
        room -= height;
    }
    if (top) {
        m_top = top;
        Arrange();
    }
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CListControl_tableType[];

SEEN(&CCommonControl::InitBody);
SEEN(&CCompositeControl::FindChildBody);
SEEN(&CCompositeControl::FirstChildBody);
SEEN(&CCompositeControl::LastChildBody);
SEEN(&CCompositeControl::MoveBody);
SEEN(&CCompositeControl::NextChildBody);
SEEN(&CCompositeControl::SetBoundsBody);
SEEN(&CCompositeControl::SetFlag2Body);
SEEN(&CCompositeControl::SetFlag4Body);
SEEN(&CCompositeControl::SetHeightBody);
SEEN(&CCompositeControl::SetVisibleBody);
SEEN(&CCompositeControl::SetWidthBody);

// 0007f40c
const VTable<22> CListControl_table = {
    CListControl_tableType,
    {
        SLOT(CListControl::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CListControl::CreateChildrenBody),  // 02
        SLOT(CListControl::DrawBody),  // 03
        SLOT(CListControl::HandleInputBody),  // 04
        SLOT(CCompositeControl::MoveBody),  // 05
        SLOT(CCompositeControl::SetWidthBody),  // 06
        SLOT(CCompositeControl::SetHeightBody),  // 07
        SLOT(CCompositeControl::SetBoundsBody),  // 08
        SLOT(CListControl::SetOriginBody),  // 09
        SLOT(CCompositeControl::SetFlag2Body),  // 10
        SLOT(CCompositeControl::SetVisibleBody),  // 11
        SLOT(CCompositeControl::SetFlag4Body),  // 12
        SLOT(CListControl::UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl::FirstChildBody),  // 14
        SLOT(CCompositeControl::LastChildBody),  // 15
        SLOT(CCompositeControl::NextChildBody),  // 16
        SLOT(CCompositeControl::FindChildBody),  // 17
        SLOT(CListControl::InsertChildBody),  // 18
        SLOT(CListControl::RemoveChildBody),  // 19
        SLOT(CListControl::OnChildVisibilityBody),  // 20
        SLOT(CListControl::LayoutChildrenBody),  // 21
    },
};
