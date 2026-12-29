// The frame everything is drawn in: the back buffer, or a texture when one was
// asked for. Flat transforms are set for the length of the frame and the
// previous ones put back after it. Written from the console's binary.
#include <string.h>

#include <xtl.h>

#include "render_frame.h"

static_assert(D3DTS_VIEW == 0 && D3DTS_PROJECTION == 1 && D3DTS_WORLD == 6);
static_assert(D3DFMT_LIN_X8R8G8B8 == 0x1E);

namespace {

void SetTransforms(IDirect3DDevice8* device, const D3DMATRIX* world,
                   const D3DMATRIX* projection, const D3DMATRIX* view)
{
    device->SetTransform(D3DTS_WORLD, world);
    device->SetTransform(D3DTS_PROJECTION, projection);
    device->SetTransform(D3DTS_VIEW, view);
}

}  // namespace

// S_FALSE's value, 1, when a device is already held. A width and height of
// nought draw straight to the back buffer.
HRESULT CRenderFrame::Attach(IDirect3DDevice8* device, int width, int height)
{
    if (m_device)
        return S_FALSE;
    DeviceHolder* holder = static_cast<DeviceHolder*>(xs_new(sizeof(DeviceHolder)));
    if (holder) {
        holder->m_device = device;
        device->AddRef();
    }
    m_device = holder;
    if (!m_device)
        return E_OUTOFMEMORY;

    HRESULT hr = S_OK;
    if (width && height) {
        hr = device->CreateTexture(width, height, 1, 0, D3DFMT_LIN_X8R8G8B8, 0, &m_texture);
        if (SUCCEEDED(hr))
            hr = m_texture->GetSurfaceLevel(0, &m_surface);
    }
    return hr;
}

void CRenderFrame::Detach()
{
    if (m_texture) {
        m_texture->Release();
        m_texture = nullptr;
    }
    if (m_surface) {
        m_surface->Release();
        m_surface = nullptr;
    }
    End();
    if (m_device) {
        if (m_device->m_device)
            m_device->m_device->Release();
        xs_delete(m_device);
        m_device = nullptr;
    }
}

// The device to draw with, or null if there is none or a frame is under way.
IDirect3DDevice8* CRenderFrame::Begin()
{
    if (!m_device || m_active)
        return nullptr;
    IDirect3DDevice8* device = m_device->m_device;
    device->GetTransform(D3DTS_WORLD, &m_world);
    device->GetTransform(D3DTS_PROJECTION, &m_projection);
    device->GetTransform(D3DTS_VIEW, &m_view);

    if (m_surface) {
        m_previous = D3DDevice_GetRenderTarget2();
        device->SetRenderTarget(m_surface, nullptr);
    }
    D3DMATRIX identity;
    memset(&identity, 0, sizeof(identity));
    identity._11 = identity._22 = identity._33 = identity._44 = 1.0f;
    SetTransforms(device, &identity, &identity, &identity);
    m_active = true;
    return device;
}

void CRenderFrame::End()
{
    if (!m_device || !m_active)
        return;
    IDirect3DDevice8* device = m_device->m_device;
    if (m_surface)
        device->SetRenderTarget(m_previous, nullptr);
    SetTransforms(device, &m_world, &m_projection, &m_view);
    if (m_previous) {
        m_previous->Release();
        m_previous = nullptr;
    }
    m_active = false;
}
