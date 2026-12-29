// The scrolling list that menus and several pop-ups are made of. Written from
// the console's binary.
#pragma once

#include "menu.h"

// What a list is made from.
struct ListData {
    ControlList children;   // 00  as for any composite
    const void* highlight;  // 08  drawn over the current child
};

static_assert(sizeof(ListData) == 0x0C);

// The children stacked from the top, as many as fit, with one of them current.
class CListControl : public CCompositeControl {
public:
    CListControl* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CListControl** created);

    HRESULT CreateChildrenBody(void* context, void* data, void* size);
    void DrawBody(void* context);
    void HandleInputBody(void* a, void* b);
    void SetOriginBody(LONG x, LONG y);
    void UpdateScreenRectBody();
    void InsertChildBody(CCommonControl* child, CCommonControl* after);
    void RemoveChildBody(CCommonControl* child);
    void OnChildVisibilityBody(CCommonControl* child, bool visible);
    void LayoutChildrenBody();

    // Positions the children from the top one down.
    bool Arrange();
    // Arrange, then bring the current child back into view.
    void Refresh();
    // Scrolls back up if there is room below the last child.
    void FillUp();

    bool IsShown(CCommonControl* child);
    // The visible sibling after or before, optionally one that can be current.
    CCommonControl* NextVisible(CCommonControl* child, bool selectable);
    CCommonControl* PreviousVisible(CCommonControl* child, bool selectable);

    bool ScrollUp();
    bool ScrollDown();
    // Makes a child that is in view current; null for none.
    bool SetCurrent(CCommonControl* child);
    // Scrolls as far as needed, then makes the child current.
    bool Show(CCommonControl* child);
    bool Select(DWORD id);
    bool MoveUp();
    bool MoveDown();
    CCommonControl* Current();

    // For the arrows that say there is more.
    bool HasMoreAbove();
    bool HasMoreBelow();

    CCommonControl* m_highlight;  // 64
    CCommonControl* m_top;        // 68  the first child in view
    CCommonControl* m_current;    // 6c
    CCommonControl* m_end;        // 70  the first that does not fit, or null
};

static_assert(sizeof(CListControl) == 0x74);
