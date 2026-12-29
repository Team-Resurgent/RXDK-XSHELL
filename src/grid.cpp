// The grid control. Written from the console's binary.
#include <string.h>

#include "grid.h"
#include "vtables.h"

namespace {

const DWORD kWraps = 1;  // in the grid's style

}  // namespace

CGridControl* CGridControl::Construct()
{
    CCompositeControl::Construct();
    *reinterpret_cast<void* const**>(this) = CGridControl_vtable;
    m_column = -1;
    m_row = -1;
    m_columns = 0;
    m_rows = 0;
    m_cells = nullptr;
    m_highlight = nullptr;
    return this;
}

void CGridControl::Destruct()
{
    *reinterpret_cast<void* const**>(this) = CGridControl_vtable;
    if (m_highlight)
        m_highlight->Destroy(1);
    xs_delete_array(m_cells);
    CCompositeControl::Destruct();
}

void* CGridControl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT __stdcall CGridControl::Create(void* context, const ControlDescription* description,
                                        CGridControl** created)
{
    *created = nullptr;
    void* memory = xs_new(sizeof(CGridControl));
    CGridControl* grid = memory ? static_cast<CGridControl*>(memory)->Construct() : nullptr;
    if (!grid)
        return E_OUTOFMEMORY;
    HRESULT hr = grid->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = grid->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr))
        *created = grid;
    else
        grid->Destroy(1);
    return hr;
}

// The two arguments of a description are the data and its size.
HRESULT CGridControl::CreateChildrenBody(void* context, void* data, void* size)
{
    if (reinterpret_cast<size_t>(size) != sizeof(GridData) || !data)
        return E_INVALIDARG;
    const GridData* grid = static_cast<const GridData*>(data);

    // The composite takes the list at the start: its address and size.
    HRESULT hr = CCompositeControl::CreateChildrenBody(
        context, data, reinterpret_cast<void*>(sizeof(ControlList)));
    if (SUCCEEDED(hr)) {
        m_columns = grid->columns;
        m_rows = grid->rows;
        const LONG count = m_columns * m_rows;
        m_cells = static_cast<CCommonControl**>(xs_new_array(count * sizeof(*m_cells)));
        if (m_cells) {
            memset(m_cells, 0, count * sizeof(*m_cells));
            DWORD index = 0;
            for (CCommonControl* child = FirstChild(); child; child = NextChild(child), ++index) {
                const GridChildCells* covers = grid->childCells[index];
                for (DWORD i = 0; i < covers->count; ++i)
                    m_cells[Index(covers->cells[i].column, covers->cells[i].row)] = child;
            }
        } else {
            hr = E_OUTOFMEMORY;
        }
    }
    if (SUCCEEDED(hr))
        hr = CreateControl(context, grid->highlight, &m_highlight);
    if (SUCCEEDED(hr)) {
        m_highlight->SetParent(this);
        m_highlight->SetBounds(&m_screen);
        SetCurrent(0, 0);
        m_style = grid->style;
    }
    return hr;
}

void CGridControl::DrawBody(void* context)
{
    if (!IsVisible())
        return;
    if (m_highlight->m_flags & kDrawnUnder)
        m_highlight->Draw(context);
    CCompositeControl::DrawBody(context);
    if (!(m_highlight->m_flags & kDrawnUnder))
        m_highlight->Draw(context);
}

void CGridControl::HandleInputBody(void* a, void* b)
{
    CCompositeControl::HandleInputBody(a, b);
    m_highlight->HandleInput(a, b);
}

void CGridControl::SetOriginBody(LONG x, LONG y)
{
    CCompositeControl::SetOriginBody(x, y);
    m_highlight->SetOrigin(x, y);
}

void CGridControl::LayoutChildrenBody()
{
    CCompositeControl::LayoutChildrenBody();
    m_highlight->SetBounds(&m_screen);
}

LONG CGridControl::Index(LONG column, LONG row) { return column * m_rows + row; }

bool CGridControl::SetCurrent(LONG column, LONG row)
{
    if (column == -1 || row == -1) {
        m_column = -1;
        m_row = -1;
        return true;
    }
    if (column < 0 || column >= m_columns || row < 0 || row >= m_rows)
        return false;
    CCommonControl* cell = m_cells[Index(column, row)];
    if (!cell || !CanSelect(cell))
        return false;
    m_column = column;
    m_row = row;
    m_highlight->CopyGeometry(cell);
    return true;
}

bool CGridControl::Select(DWORD id)
{
    const LONG count = m_columns * m_rows;
    for (LONG i = 0; i < count; ++i) {
        CCommonControl* cell = m_cells[i];
        if (!cell || cell->Id() != id)
            continue;
        if (!CanSelect(cell))
            return false;
        m_column = i / m_rows;
        m_row = i - m_column * m_rows;
        m_highlight->CopyGeometry(cell);
        return true;
    }
    return false;
}

bool CGridControl::Step(LONG columns, LONG rows)
{
    if (m_column == -1 || m_row == -1)
        return false;
    const LONG start = Index(m_column, m_row);
    LONG column = m_column;
    LONG row = m_row;
    bool wrapped = false;
    for (;;) {
        column += columns;
        row += rows;
        bool over = false;
        if (column < 0) {
            column = m_columns - 1;
            over = true;
        }
        if (column >= m_columns) {
            column = 0;
            over = true;
        }
        if (row < 0) {
            row = m_rows - 1;
            over = true;
        }
        if (row >= m_rows) {
            row = 0;
            over = true;
        }
        if (over) {
            // Going round a second time means there is nowhere else to go.
            if (!(m_style & kWraps) || wrapped)
                return false;
            wrapped = true;
        }
        CCommonControl* cell = m_cells[Index(column, row)];
        if (cell == m_cells[start] || !cell || !CanSelect(cell))
            continue;
        m_column = column;
        m_row = row;
        m_highlight->CopyGeometry(cell);
        return true;
    }
}

CCommonControl* CGridControl::Current(LONG* column, LONG* row)
{
    *column = m_column;
    *row = m_row;
    if (m_column == -1 || m_row == -1)
        return nullptr;
    return m_cells[Index(m_column, m_row)];
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CGridControl_tableType[];

SEEN(&CCommonControl::InitBody);
SEEN(&CCommonControl::UpdateScreenRectBody);
SEEN(&CCompositeControl::FindChildBody);
SEEN(&CCompositeControl::FirstChildBody);
SEEN(&CCompositeControl::InsertChildBody);
SEEN(&CCompositeControl::LastChildBody);
SEEN(&CCompositeControl::MoveBody);
SEEN(&CCompositeControl::NextChildBody);
SEEN(&CCompositeControl::OnChildVisibilityBody);
SEEN(&CCompositeControl::RemoveChildBody);
SEEN(&CCompositeControl::SetBoundsBody);
SEEN(&CCompositeControl::SetFlag2Body);
SEEN(&CCompositeControl::SetFlag4Body);
SEEN(&CCompositeControl::SetHeightBody);
SEEN(&CCompositeControl::SetVisibleBody);
SEEN(&CCompositeControl::SetWidthBody);

// 0007f46c
const VTable<22> CGridControl_table = {
    CGridControl_tableType,
    {
        SLOT(CGridControl::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CGridControl::CreateChildrenBody),  // 02
        SLOT(CGridControl::DrawBody),  // 03
        SLOT(CGridControl::HandleInputBody),  // 04
        SLOT(CCompositeControl::MoveBody),  // 05
        SLOT(CCompositeControl::SetWidthBody),  // 06
        SLOT(CCompositeControl::SetHeightBody),  // 07
        SLOT(CCompositeControl::SetBoundsBody),  // 08
        SLOT(CGridControl::SetOriginBody),  // 09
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
        SLOT(CGridControl::LayoutChildrenBody),  // 21
    },
};
