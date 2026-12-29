// The frame everything is drawn in. Written from the console's binary.
#pragma once

#include <xtl.h>

#include "menu.h"

class CRenderFrame {
public:
    HRESULT Attach(IDirect3DDevice8* device, int width, int height);
    void Detach();
    IDirect3DDevice8* Begin();
    void End();

    struct DeviceHolder {
        IDirect3DDevice8* m_device;
    };

    DeviceHolder* m_device;          // 00
    IDirect3DTexture8* m_texture;    // 04  drawn into, if a size was given
    IDirect3DSurface8* m_surface;    // 08
    bool m_active;                   // 0c
    IDirect3DSurface8* m_previous;   // 10  the render target to go back to
    D3DMATRIX m_world;               // 14
    D3DMATRIX m_projection;          // 54
    D3DMATRIX m_view;                // 94
};

static_assert(sizeof(CRenderFrame) == 0xD4);

extern "C" CRenderFrame g_frame;
