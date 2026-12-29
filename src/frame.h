// The frame control. Written from the console's binary.
#pragma once

#include "controls.h"
#include "dialogs.h"

struct IDirect3DVertexBuffer8;

enum FrameFlags : DWORD {
    kFrameFill = 1,     // a filled rectangle
    kFrameOutline = 2,  // a line round it
    // Which corners of the fill take the first colour; the others take the
    // second.
    kFrameTopLeft = 4,
    kFrameBottomLeft = 8,
    kFrameTopRight = 0x10,
    kFrameBottomRight = 0x20,
};

// A rectangle, shaded between two colours, outlined, or both.
class CFrameControl : public CCommonControl {
public:
    CFrameControl* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    HRESULT CreateChildrenBody(void* context, void* data, void* size);
    void DrawBody(void* context);
    void SetOriginBody(LONG x, LONG y);
    void UpdateScreenRectBody();
    void Layout();
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CFrameControl** created);

    DWORD m_screenWidth;   // 48
    DWORD m_screenHeight;  // 4c
    DWORD m_unused50[2];   // 50
    DWORD m_colour;        // 58  also the outline's
    DWORD m_otherColour;   // 5c
    DWORD m_style;         // 60  FrameFlags
    // Added to the control's place on screen.
    LONG m_addLeft;        // 64
    LONG m_addRight;       // 68
    LONG m_addTop;         // 6c
    LONG m_addBottom;      // 70
    IDirect3DVertexBuffer8* m_vertices;  // 74  the fill's corners, then the outline's
};

static_assert(sizeof(CFrameControl) == 0x78);
