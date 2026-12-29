// The frame control. Written from the console's binary.
#include <string.h>

#include <xtl.h>

#include "frame.h"
#include "vtables.h"
#include "theme_colours.h"

namespace {

// What a frame is made from.
struct FrameData {
    DWORD colour;
    DWORD otherColour;
    DWORD style;
    LONG addLeft, addRight, addTop, addBottom;
};

struct Vertex {
    float x, y, z;
    DWORD colour;
};

const DWORD kVertexFormat = D3DFVF_XYZ | D3DFVF_DIFFUSE;

}  // namespace

CFrameControl* CFrameControl::Construct()
{
    CCommonControl::Construct();
    *reinterpret_cast<void* const**>(this) = CFrameControl_vtable;
    m_colour = 0;
    m_otherColour = 0;
    m_style = 0;
    m_addLeft = 0;
    m_addRight = 0;
    m_addTop = 0;
    m_addBottom = 0;
    m_vertices = nullptr;
    return this;
}

void CFrameControl::Destruct()
{
    *reinterpret_cast<void* const**>(this) = CFrameControl_vtable;
    if (m_vertices) {
        m_vertices->Release();
        m_vertices = nullptr;
    }
    CCommonControl::Destruct();
}

void* CFrameControl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT CFrameControl::CreateChildrenBody(void*, void* data, void* size)
{
    if (reinterpret_cast<size_t>(size) != sizeof(FrameData) || !data)
        return E_INVALIDARG;
    const FrameData* frame = static_cast<const FrameData*>(data);
    m_colour = ThemeFrameColour(frame->colour);
    m_otherColour = ThemeFrameColour(frame->otherColour);
    m_style = frame->style;
    m_addLeft = frame->addLeft;
    m_addRight = frame->addRight;
    m_addTop = frame->addTop;
    m_addBottom = frame->addBottom;
    return S_OK;
}

void CFrameControl::SetOriginBody(LONG x, LONG y)
{
    CCommonControl::SetOriginBody(x, y);
    Layout();
}

void CFrameControl::UpdateScreenRectBody()
{
    CCommonControl::UpdateScreenRectBody();
    Layout();
}

void CFrameControl::Layout()
{
    if (!m_vertices)
        return;
    BYTE* locked = nullptr;
    m_vertices->Lock(0, 0, &locked, 0);
    Vertex* corners = reinterpret_cast<Vertex*>(locked);

    // Screen pixels to clip space, moved by half a pixel.
    const float screenWidth = static_cast<float>(m_screenWidth);
    const float screenHeight = static_cast<float>(m_screenHeight);
    const float left =
        (static_cast<float>(m_screen.left + m_addLeft) + 0.5f) * 2.0f / screenWidth - 1.0f;
    const float right =
        (static_cast<float>(m_screen.right + m_addRight) + 0.5f) * 2.0f / screenWidth - 1.0f;
    const float top =
        1.0f - (static_cast<float>(m_screen.top + m_addTop) + 0.5f) * 2.0f / screenHeight;
    const float bottom =
        1.0f - (static_cast<float>(m_screen.bottom + m_addBottom) + 0.5f) * 2.0f / screenHeight;

    auto shade = [this](DWORD corner) { return m_style & corner ? m_colour : m_otherColour; };
    const Vertex quads[8] = {
        { left, bottom, 0.0f, shade(kFrameBottomLeft) },
        { left, top, 0.0f, shade(kFrameTopLeft) },
        { right, top, 0.0f, shade(kFrameTopRight) },
        { right, bottom, 0.0f, shade(kFrameBottomRight) },
        { left, bottom, 0.0f, m_colour },
        { left, top, 0.0f, m_colour },
        { right, top, 0.0f, m_colour },
        { right, bottom, 0.0f, m_colour },
    };
    memcpy(corners, quads, sizeof(quads));
    m_vertices->Unlock();
}

void CFrameControl::DrawBody(void*)
{
    if (!IsVisible())
        return;
    if (!m_vertices) {
        if (FAILED(D3DDevice::CreateVertexBuffer(8 * sizeof(Vertex), 0, 0,
                                                 static_cast<D3DPOOL>(0), &m_vertices)))
            return;
        Layout();
    }

    DWORD lighting = 0;
    DWORD shader = 0;
    D3DDevice::GetRenderState(D3DRS_LIGHTING, &lighting);
    D3DDevice::GetVertexShader(&shader);
    D3DDevice::SetRenderState(D3DRS_LIGHTING, FALSE);
    D3DDevice::SetVertexShader(kVertexFormat);
    D3DDevice::SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    D3DDevice::SetStreamSource(0, m_vertices, sizeof(Vertex));
    if (m_style & kFrameFill)
        D3DDevice::DrawVertices(D3DPT_QUADLIST, 0, 4);
    if (m_style & kFrameOutline)
        D3DDevice::DrawVertices(D3DPT_LINELOOP, 4, 4);
    D3DDevice::SetVertexShader(shader);
    D3DDevice::SetRenderState(D3DRS_LIGHTING, lighting);
}

HRESULT __stdcall CFrameControl::Create(void* context, const ControlDescription* description,
                                         CFrameControl** created)
{
    return CreateOfClass(context, description, created);
}

// The program list's scroll bar is a frame: its insets, then the corners again.
extern "C" void __thiscall SetScrollPosition(void* bar, int left, int top, int right,
                                             int bottom);
extern "C" void __thiscall SetScrollPosition(void* bar, int left, int top, int right,
                                             int bottom)
{
    CFrameControl* frame = static_cast<CFrameControl*>(bar);
    frame->m_addLeft = left;
    frame->m_addTop = top;
    frame->m_addRight = right;
    frame->m_addBottom = bottom;
    frame->Layout();
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CFrameControl_tableType[];

SEEN(&CCommonControl::HandleInputBody);
SEEN(&CCommonControl::InitBody);
SEEN(&CCommonControl::MoveBody);
SEEN(&CCommonControl::SetBoundsBody);
SEEN(&CCommonControl::SetFlag2Body);
SEEN(&CCommonControl::SetFlag4Body);
SEEN(&CCommonControl::SetHeightBody);
SEEN(&CCommonControl::SetVisibleBody);
SEEN(&CCommonControl::SetWidthBody);

// 0007f5ec
const VTable<14> CFrameControl_table = {
    CFrameControl_tableType,
    {
        SLOT(CFrameControl::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CFrameControl::CreateChildrenBody),  // 02
        SLOT(CFrameControl::DrawBody),  // 03
        SLOT(CCommonControl::HandleInputBody),  // 04
        SLOT(CCommonControl::MoveBody),  // 05
        SLOT(CCommonControl::SetWidthBody),  // 06
        SLOT(CCommonControl::SetHeightBody),  // 07
        SLOT(CCommonControl::SetBoundsBody),  // 08
        SLOT(CFrameControl::SetOriginBody),  // 09
        SLOT(CCommonControl::SetFlag2Body),  // 10
        SLOT(CCommonControl::SetVisibleBody),  // 11
        SLOT(CCommonControl::SetFlag4Body),  // 12
        SLOT(CFrameControl::UpdateScreenRectBody),  // 13
    },
};
