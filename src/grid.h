// The grid of keys, list entries and boxes that several pop-ups are made of.
// Written from the console's binary.
#pragma once

#include "menu.h"

// Which cells of the grid one child covers.
struct GridCell {
    LONG column, row;
};

struct GridChildCells {
    DWORD count;
    const GridCell* cells;
};

// What a grid is made from.
struct GridData {
    ControlList children;                       // 00  as for any composite
    LONG columns, rows;                         // 08
    const GridChildCells* const* childCells;    // 10  in the children's order
    const void* highlight;                      // 14  drawn over the current cell
    DWORD style;                                // 18
};

static_assert(sizeof(GridData) == 0x1C);

class CGridControl : public CCompositeControl {
public:
    CGridControl* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CGridControl** created);

    HRESULT CreateChildrenBody(void* context, void* data, void* size);
    void DrawBody(void* context);
    void HandleInputBody(void* a, void* b);
    void SetOriginBody(LONG x, LONG y);
    void LayoutChildrenBody();

    // The current cell; -1, -1 for none. False if it cannot be that one.
    bool SetCurrent(LONG column, LONG row);
    bool Select(DWORD id);
    // Moves on until a different child is reached; false if it could not.
    bool Step(LONG columns, LONG rows);
    CCommonControl* Current(LONG* column, LONG* row);
    LONG Index(LONG column, LONG row);

    LONG m_column, m_row;           // 64
    LONG m_columns, m_rows;         // 6c
    CCommonControl** m_cells;       // 74  one column after another
    CCommonControl* m_highlight;    // 78
    DWORD m_style;                  // 7c
};

static_assert(sizeof(CGridControl) == 0x80);

// The same calls for code that holds the grid as a composite control.
inline bool GridSelect(CCompositeControl* grid, DWORD id)
{
    return static_cast<CGridControl*>(grid)->Select(id);
}

inline bool GridStep(CCompositeControl* grid, int columns, int rows)
{
    return static_cast<CGridControl*>(grid)->Step(columns, rows);
}

inline CCommonControl* GridCurrent(CCompositeControl* grid, int* column, int* row)
{
    LONG atColumn, atRow;
    CCommonControl* current = static_cast<CGridControl*>(grid)->Current(&atColumn, &atRow);
    *column = atColumn;
    *row = atRow;
    return current;
}
