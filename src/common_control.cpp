// CCommonControl: position, size, clipping and flags of anything on screen.
#include "menu.h"
#include "vtables.h"
#include "theme_colours.h"

CCommonControl* CCommonControl::Construct()
{
    m_subId = 0xFFFFFFFF;
    *reinterpret_cast<void* const**>(this) = CCommonControl_vtable;
    m_parent = nullptr;
    m_id = 0;
    m_unknown10 = 0;
    m_width = 0;
    m_height = 0;
    m_flags = 0;
    // The original also writes past its own members, into what are
    // CCompositeControl's origin and sibling links.
    LONG* past = reinterpret_cast<LONG*>(this + 1);
    past[0] = 640;
    past[1] = 480;
    past[2] = 0;
    past[3] = 0;
    return this;
}

void CCommonControl::Destruct()
{
    *reinterpret_cast<void* const**>(this) = CCommonControl_vtable;
}

void* CCommonControl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT CCommonControl::InitBody(const ControlParams* params)
{
    m_subId = params->subId;
    m_id = params->id;
    m_unknown10 = params->unknown08;
    m_width = params->width;
    m_height = params->height;
    m_x = params->x;
    m_y = params->y;
    ThemePlace(m_x, m_y);
    m_bounds.left = 0;
    m_bounds.right = 0;
    m_bounds.top = 0;
    m_bounds.bottom = 0;
    UpdateScreenRect();
    m_flags = params->flags;
    return S_OK;
}

void CCommonControl::HandleInputBody(void*, void*)
{
}

void CCommonControl::MoveBody(LONG x, LONG y, bool absolute)
{
    if (absolute) {
        m_x = x;
        m_y = y;
    } else {
        m_x += x;
        m_y += y;
    }
    UpdateScreenRect();
}

void CCommonControl::SetWidthBody(LONG width)
{
    m_width = width;
    UpdateScreenRect();
}

void CCommonControl::SetHeightBody(LONG height)
{
    m_height = height;
    UpdateScreenRect();
}

void CCommonControl::SetBoundsBody(const RECT* bounds)
{
    m_bounds = *bounds;
    UpdateScreenRect();
}

void CCommonControl::SetOriginBody(LONG x, LONG y)
{
    // Stored where CCompositeControl keeps its origin.
    LONG* past = reinterpret_cast<LONG*>(this + 1);
    past[0] = x;
    past[1] = y;
}

void CCommonControl::CopyGeometry(const CCommonControl* source)
{
    m_x = source->m_x;
    m_y = source->m_y;
    m_width = source->m_width;
    m_height = source->m_height;
    UpdateScreenRect();
}

void CCommonControl::SetFlag2Body(bool on)
{
    if (on)
        m_flags &= ~kFlag2;
    else
        m_flags |= kFlag2;
}

void CCommonControl::SetFlag4Body(bool on)
{
    if (on)
        m_flags &= ~kFlag4;
    else
        m_flags |= kFlag4;
}

void CCommonControl::SetVisibleBody(bool visible)
{
    if (visible)
        m_flags &= ~kHidden;
    else
        m_flags |= kHidden;
    if (m_parent)
        m_parent->OnChildVisibility(this, visible);
}

void CCommonControl::UpdateScreenRectBody()
{
    m_screen.left = m_bounds.left + m_x;
    m_screen.top = m_bounds.top + m_y;
    m_screen.right = m_screen.left + m_width;
    m_screen.bottom = m_screen.top + m_height;
    if (!m_parent)
        return;
    if (m_screen.left < m_bounds.left)
        m_screen.left = m_bounds.left;
    if (m_screen.top < m_bounds.top)
        m_screen.top = m_bounds.top;
    if (m_screen.right > m_bounds.right)
        m_screen.right = m_bounds.right;
    if (m_screen.bottom > m_bounds.bottom)
        m_screen.bottom = m_bounds.bottom;
}

void CCommonControl::SetParent(CCompositeControl* parent)
{
    m_parent = parent;
}

bool CCommonControl::IsVisible() const
{
    return (m_flags & kHidden) == 0;
}

DWORD CCommonControl::Id() const
{
    return m_id;
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CCommonControl_tableType[];

// 0007b3f0
const VTable<14> CCommonControl_table = {
    CCommonControl_tableType,
    {
        SLOT(CCommonControl::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        PLAIN_SLOT(PureCall),  // 02
        PLAIN_SLOT(PureCall),  // 03
        SLOT(CCommonControl::HandleInputBody),  // 04
        SLOT(CCommonControl::MoveBody),  // 05
        SLOT(CCommonControl::SetWidthBody),  // 06
        SLOT(CCommonControl::SetHeightBody),  // 07
        SLOT(CCommonControl::SetBoundsBody),  // 08
        SLOT(CCommonControl::SetOriginBody),  // 09
        SLOT(CCommonControl::SetFlag2Body),  // 10
        SLOT(CCommonControl::SetVisibleBody),  // 11
        SLOT(CCommonControl::SetFlag4Body),  // 12
        SLOT(CCommonControl::UpdateScreenRectBody),  // 13
    },
};
