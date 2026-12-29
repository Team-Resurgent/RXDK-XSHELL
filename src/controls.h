// XShell's two control base classes, written from the console's binary.
//
// Layout, virtual table order and behaviour are what the binary does. Member
// and method names are descriptions, not Microsoft's.
//
// Virtual methods are declared here only to make calls through the original
// virtual tables. Each body is a separate non-virtual method tagged with the
// address it replaces. Destroy is never defined, so no new table is emitted.
#pragma once
#include <stddef.h>
#include <xtl.h>


struct ControlParams {
    DWORD subId;
    DWORD id;
    DWORD unknown08;
    LONG x, y;
    LONG width, height;
    DWORD flags;
};

enum ControlFlags : DWORD {
    kHidden = 1,  // set by SetVisible(false)
    kFlag2 = 2,   // set by SetFlag2(false); meaning not known
    kFlag4 = 4,   // set by SetFlag4(false); meaning not known
};

const DWORD kDrawnUnder = 0x100;  // a highlight drawn under what it marks

// The list of child descriptions a screen is built from.
struct ControlList {
    DWORD count;
    const void* const* items;
};

class CCompositeControl;

class CCommonControl {
public:
    virtual void* Destroy(unsigned flags);                                 // 0
    virtual HRESULT Init(const ControlParams* params);                     // 1
    virtual HRESULT CreateChildren(void* context, void* a, void* b);       // 2
    virtual void Draw(void* context);                                      // 3
    virtual void HandleInput(void* a, void* b);                            // 4
    virtual void Move(LONG x, LONG y, bool absolute);                      // 5
    virtual void SetWidth(LONG width);                                     // 6
    virtual void SetHeight(LONG height);                                   // 7
    virtual void SetBounds(const RECT* bounds);                            // 8
    virtual void SetOrigin(LONG x, LONG y);                                // 9
    virtual void SetFlag2(bool on);                                        // 10
    virtual void SetVisible(bool visible);                                 // 11
    virtual void SetFlag4(bool on);                                        // 12
    virtual void UpdateScreenRect();                                       // 13

    // Bodies, named ...Body where the slot is virtual.
    CCommonControl* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    HRESULT InitBody(const ControlParams* params);
    void HandleInputBody(void* a, void* b);
    void MoveBody(LONG x, LONG y, bool absolute);
    void SetWidthBody(LONG width);
    void SetHeightBody(LONG height);
    void SetBoundsBody(const RECT* bounds);
    void SetOriginBody(LONG x, LONG y);
    void SetFlag2Body(bool on);
    void SetVisibleBody(bool visible);
    void SetFlag4Body(bool on);
    void UpdateScreenRectBody();

    void CopyGeometry(const CCommonControl* source);
    void SetParent(CCompositeControl* parent);
    bool IsVisible() const;
    DWORD Id() const;

    CCompositeControl* m_parent;  // 04
    DWORD m_subId;                // 08
    DWORD m_id;                   // 0c
    DWORD m_unknown10;            // 10
    RECT m_bounds;                // 14  the parent's rectangle, used to clip
    LONG m_x, m_y;                // 24
    LONG m_width, m_height;       // 2c
    RECT m_screen;                // 34  position after offset and clipping
    DWORD m_flags;                // 44
};

class CCompositeControl : public CCommonControl {
public:
    void* Destroy(unsigned flags) override;                                // 0
    virtual CCommonControl* FirstChild();                                  // 14
    virtual CCommonControl* LastChild();                                   // 15
    virtual CCommonControl* NextChild(CCommonControl* child);              // 16
    virtual CCommonControl* FindChild(DWORD id, DWORD subId);              // 17
    virtual void InsertChild(CCommonControl* child, CCommonControl* after);  // 18
    virtual void RemoveChild(CCommonControl* child);                       // 19
    virtual void OnChildVisibility(CCommonControl* child, bool visible);   // 20
    virtual void LayoutChildren();                                         // 21

    CCompositeControl* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    HRESULT CreateChildrenBody(void* context, void* a, void* b);
    void DrawBody(void* context);
    void HandleInputBody(void* a, void* b);
    void MoveBody(LONG x, LONG y, bool absolute);
    void SetWidthBody(LONG width);
    void SetHeightBody(LONG height);
    void SetBoundsBody(const RECT* bounds);
    void SetOriginBody(LONG x, LONG y);
    void SetFlag2Body(bool on);
    void SetVisibleBody(bool visible);
    void SetFlag4Body(bool on);
    CCommonControl* FirstChildBody();
    CCommonControl* LastChildBody();
    CCommonControl* NextChildBody(CCommonControl* child);
    CCommonControl* FindChildBody(DWORD id, DWORD subId);
    void InsertChildBody(CCommonControl* child, CCommonControl* after);
    void RemoveChildBody(CCommonControl* child);
    void OnChildVisibilityBody(CCommonControl* child, bool visible);
    void LayoutChildrenBody();

    LONG m_originX, m_originY;       // 48
    CCompositeControl* m_previous;   // 50  sibling links, used by the parent
    CCompositeControl* m_next;       // 54
    CCompositeControl* m_firstChild; // 58
    CCompositeControl* m_lastChild;  // 5c
    LONG m_childCount;               // 60
};

inline bool CanSelect(const CCommonControl* control)
{
    return !(control->m_flags & (kHidden | kFlag4));
}

#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(sizeof(ControlParams) == 0x20);
static_assert(offsetof(CCommonControl, m_bounds) == 0x14);
static_assert(offsetof(CCommonControl, m_screen) == 0x34);
static_assert(offsetof(CCommonControl, m_flags) == 0x44);
static_assert(sizeof(CCommonControl) == 0x48);
static_assert(offsetof(CCompositeControl, m_previous) == 0x50);
static_assert(offsetof(CCompositeControl, m_firstChild) == 0x58);
static_assert(sizeof(CCompositeControl) == 0x64);
