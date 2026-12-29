// The image controls. Written from the console's binary.
#include <string.h>
#include <wchar.h>

#include <xtl.h>
#include <d3dx8.h>

#include "images.h"
#include "program_list.h"
#include "xbe_file.h"
#include "vtables.h"
#include "theme.h"

// Reads a named section of an executable into memory from new[].

namespace {

// What each kind of image is made from.
struct FileImageData {
    DWORD pathId;  // a string; a title image may have none
    DWORD fit;
};

struct TextureImageData {
    DWORD fit;
};

// Position, the first texture's coordinates and the second's.
struct Vertex {
    float x, y, z;
    float u, v;
    float u2, v2;
};

const DWORD kVertexFormat = D3DFVF_XYZ | D3DFVF_TEX2;

// The header of the XPR file holding a title's picture.
struct XprHeader {
    DWORD magic;
    DWORD totalSize;
    DWORD headerSize;
};

const DWORD kXprMagic = 0x30525058;  // "XPR0"
const LONG kTitleImageSize = 0x80;

// The smallest power of two that holds `size`.
int __stdcall TextureSize(int size);

int __stdcall TextureSize(int size)
{
    if (size < 0 || size > 0x4000000)
        return 0;
    int power = 1;
    while (power < size)
        power <<= 1;
    return power;
}

template <class T>
void SetTableOf(T* object, void* const* table)
{
    *reinterpret_cast<void* const**>(object) = table;
}

// Copies the named string as a narrow one. The caller's `path` is from new[].
HRESULT CopyPath(void* context, DWORD stringId, char** path)
{
    const wchar_t* name = LookupString(context, stringId);
    if (!name)
        return E_INVALIDARG;
    size_t length = wcslen(name);
    *path = static_cast<char*>(xs_new_array(length + 1));
    if (!*path)
        return E_OUTOFMEMORY;
    (*path)[length] = 0;
    while (length--)
        (*path)[length] = static_cast<char>(name[length]);
    return S_OK;
}

}  // namespace

CImageControl* CImageControl::Construct()
{
    CCommonControl::Construct();
    SetTableOf(this, CImageControl_vtable);
    m_texture = nullptr;
    m_second = nullptr;
    m_vertices = nullptr;
    m_load = false;
    return this;
}

void CImageControl::Destruct()
{
    SetTableOf(this, CImageControl_vtable);
    if (m_texture)
        m_texture->Release();
    CCommonControl::Destruct();
}

void* CImageControl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

void CImageControl::UpdateScreenRectBody()
{
    CCommonControl::UpdateScreenRectBody();
    Layout();
}

void CImageControl::SetOriginBody(LONG x, LONG y)
{
    CCommonControl::SetOriginBody(x, y);
    Layout();
}

// Places the picture within the control, clips it to the parent's rectangle
// and writes the four corners.
void CImageControl::LayoutBody()
{
    if (!m_texture || !m_vertices)
        return;

    float x = static_cast<float>(m_x + m_bounds.left);
    float y = static_cast<float>(m_y + m_bounds.top);
    float scaleX = static_cast<float>(m_width) / m_imageWidth;
    float scaleY = static_cast<float>(m_height) / m_imageHeight;

    float left = m_x > 0 ? x : static_cast<float>(m_bounds.left);
    float right = m_x + m_bounds.left + m_width <= m_bounds.right
                      ? static_cast<float>(m_x + m_bounds.left + m_width)
                      : static_cast<float>(m_bounds.right);
    float top = m_y > 0 ? y : static_cast<float>(m_bounds.top);
    float bottom = m_y + m_bounds.top + m_height <= m_bounds.bottom
                       ? static_cast<float>(m_y + m_bounds.top + m_height)
                       : static_cast<float>(m_bounds.bottom);

    switch (m_fit & kImageFit) {
    case kFitNone:
        scaleX = scaleY = 1.0f;
        break;
    case kFitHeight:
        scaleX = scaleY;
        break;
    case kFitWidth:
        scaleY = scaleX;
        break;
    case kFitCover:
        if (scaleY > scaleX)
            scaleX = scaleY;
        if (scaleY < scaleX)
            scaleY = scaleX;
        break;
    case kFitInside:
        if (scaleY < scaleX)
            scaleX = scaleY;
        if (scaleY > scaleX)
            scaleY = scaleX;
        break;
    }
    if (m_fit & kImageNoEnlarge) {
        if (scaleY > 1.0f)
            scaleY = 1.0f;
        if (scaleX > 1.0f)
            scaleX = 1.0f;
    }
    if (m_fit & kImageNoShrink) {
        if (scaleY < 1.0f)
            scaleY = 1.0f;
        if (scaleX < 1.0f)
            scaleX = 1.0f;
    }
    if (m_fit & kImageCentre) {
        x += (m_width - m_imageWidth * scaleX) / 2.0f;
        y += (m_height - m_imageHeight * scaleY) / 2.0f;
    }

    // What of the image shows, in its own pixels.
    float u0 = (left - x) / scaleX;
    float v0 = (top - y) / scaleY;
    float u1 = (right - x) / scaleX;
    float v1 = (bottom - y) / scaleY;
    if (u0 < 0.0f) {
        left -= u0 * scaleX;
        u0 = 0.0f;
    }
    if (v0 < 0.0f) {
        top -= v0 * scaleY;
        v0 = 0.0f;
    }
    const float imageWidth = static_cast<float>(m_imageWidth);
    const float imageHeight = static_cast<float>(m_imageHeight);
    if (u1 >= imageWidth) {
        right -= (u1 - imageWidth) * scaleX;
        u1 = imageWidth;
    }
    if (v1 >= imageHeight) {
        bottom -= (v1 - imageHeight) * scaleY;
        v1 = imageHeight;
    }

    // The second texture covers the same part of the control.
    float su0 = u0, su1 = u1, sv0 = v0, sv1 = v1;

    const float textureWidth = static_cast<float>(TextureSize(m_imageWidth));
    const float textureHeight = static_cast<float>(TextureSize(m_imageHeight));
    u0 /= textureWidth;
    u1 /= textureWidth;
    v0 /= textureHeight;
    v1 /= textureHeight;

    if (m_second) {
        const float across = m_secondWidth /
            (static_cast<float>(TextureSize(m_secondWidth)) * m_imageWidth);
        const float down = m_secondHeight /
            (static_cast<float>(TextureSize(m_secondHeight)) * m_imageHeight);
        su0 *= across;
        su1 *= across;
        sv0 *= down;
        sv1 *= down;
    }

    // Screen pixels to clip space, moved by half a pixel.
    const float screenWidth = static_cast<float>(m_screenWidth);
    const float screenHeight = static_cast<float>(m_screenHeight);
    left = (left + 0.5f) * 2.0f / screenWidth - 1.0f;
    right = (right + 0.5f) * 2.0f / screenWidth - 1.0f;
    top = 1.0f - (top + 0.5f) * 2.0f / screenHeight;
    bottom = 1.0f - (bottom + 0.5f) * 2.0f / screenHeight;

    BYTE* locked = nullptr;
    m_vertices->Lock(0, 0, &locked, 0);
    if (!locked)
        return;
    Vertex* corners = reinterpret_cast<Vertex*>(locked);
    const Vertex quad[4] = {
        { left, bottom, 0.0f, u0, v1, su0, sv1 },
        { left, top, 0.0f, u0, v0, su0, sv0 },
        { right, top, 0.0f, u1, v0, su1, sv0 },
        { right, bottom, 0.0f, u1, v1, su1, sv1 },
    };
    memcpy(corners, quad, sizeof(quad));
    m_vertices->Unlock();
}

void CImageControl::DrawBody(void* context)
{
    if (!IsVisible())
        return;
    if (!m_vertices) {
        if (FAILED(D3DDevice::CreateVertexBuffer(4 * sizeof(Vertex), 0, 0,
                                                 static_cast<D3DPOOL>(0), &m_vertices)))
            return;
        Layout();
    }
    if (m_load)
        LoadTexture(context);
    if (!m_texture)
        return;

    DWORD lighting = 0;
    DWORD shader = 0;
    D3DBaseTexture* previous = nullptr;
    D3DDevice::GetRenderState(D3DRS_LIGHTING, &lighting);
    D3DDevice::GetVertexShader(&shader);
    D3DDevice::GetTexture(0, &previous);
    D3DDevice::SetRenderState(D3DRS_LIGHTING, 0);
    D3DDevice::SetVertexShader(kVertexFormat);
    D3DDevice::SetTexture(0, m_texture);

    if (m_second) {
        D3DDevice::SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
        D3DDevice::SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        D3DDevice::SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
        D3DDevice::SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
        D3DDevice::SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        D3DDevice::SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        D3DDevice::SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 1);
        D3DDevice::SetTexture(1, m_second);
    }

    D3DDevice::SetStreamSource(0, m_vertices, sizeof(Vertex));
    D3DDevice::DrawVertices(D3DPT_QUADLIST, 0, 4);

    if (m_second) {
        D3DDevice::SetTexture(1, nullptr);
        D3DDevice::SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
        D3DDevice::SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
        D3DDevice::SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    }
    // The reference GetTexture added is not given back, as in the original.
    D3DDevice::SetTexture(0, previous);
    D3DDevice::SetVertexShader(shader);
    D3DDevice::SetRenderState(D3DRS_LIGHTING, lighting);
}

CBitmapControl* CBitmapControl::Construct()
{
    CImageControl::Construct();
    SetTableOf(this, CBitmapControl_vtable);
    m_path = nullptr;
    return this;
}

void CBitmapControl::Destruct()
{
    SetTableOf(this, CBitmapControl_vtable);
    if (m_path)
        xs_delete_array(m_path);
    CImageControl::Destruct();
}

void* CBitmapControl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT CBitmapControl::CreateChildrenBody(void* context, void* data, void* size)
{
    if (reinterpret_cast<size_t>(size) != sizeof(FileImageData) || !data)
        return E_INVALIDARG;
    const FileImageData* image = static_cast<const FileImageData*>(data);
    const HRESULT hr = CopyPath(context, image->pathId, &m_path);
    if (FAILED(hr))
        return hr;
    m_load = true;
    m_fit = image->fit;
    return S_OK;
}

void CBitmapControl::LoadTextureBody(void* context)
{
    m_load = false;
    if (!m_path)
        return;
    char path[MAX_PATH];
    AssetPath(m_path, path);
    D3DXIMAGE_INFO info;
    IDirect3DDevice8* device = *static_cast<IDirect3DDevice8**>(context);
    if (FAILED(D3DXCreateTextureFromFileExA(
            device, path, D3DX_DEFAULT, D3DX_DEFAULT, 1, 0, D3DFMT_A8R8G8B8,
            static_cast<D3DPOOL>(0), D3DX_FILTER_NONE, D3DX_FILTER_NONE, 0, &info, nullptr,
            reinterpret_cast<IDirect3DTexture8**>(&m_texture))))
        return;
    m_imageWidth = info.Width;
    m_imageHeight = info.Height;
    Layout();
}

HRESULT __stdcall CBitmapControl::Create(void* context, const ControlDescription* description,
                                          CBitmapControl** created)
{
    return CreateOfClass(context, description, created);
}

CTitleImageControl* CTitleImageControl::Construct()
{
    CImageControl::Construct();
    SetTableOf(this, CTitleImageControl_vtable);
    m_path = nullptr;
    return this;
}

void CTitleImageControl::Destruct()
{
    SetTableOf(this, CTitleImageControl_vtable);
    if (m_path)
        xs_delete_array(m_path);
    CImageControl::Destruct();
}

void* CTitleImageControl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT CTitleImageControl::CreateChildrenBody(void* context, void* data, void* size)
{
    if (reinterpret_cast<size_t>(size) != sizeof(FileImageData) || !data)
        return E_INVALIDARG;
    const FileImageData* image = static_cast<const FileImageData*>(data);
    if (!image->pathId)
        return S_OK;
    const HRESULT hr = CopyPath(context, image->pathId, &m_path);
    if (FAILED(hr))
        return hr;
    m_load = true;
    m_fit = image->fit;
    return S_OK;
}

void CTitleImageControl::SetPath(const char* path)
{
    m_load = true;
    if (m_texture) {
        m_texture->Release();
        m_texture = nullptr;
    }
    if (m_path)
        xs_delete_array(m_path);
    const size_t size = strlen(path) + 1;
    m_path = static_cast<char*>(xs_new_array(size));
    memcpy(m_path, path, size);
}

void CTitleImageControl::LoadTextureBody(void*)
{
    BYTE* file = nullptr;
    DWORD size = 0;
    m_load = false;
    if (FAILED(LoadImageSection(m_path, "$$XTIMAGE", &file, &size)))
        return;

    // The texture's header goes in ordinary memory and its pixels in
    // contiguous memory. The file's own buffer is not freed once both are
    // made, as in the original.
    const XprHeader* xpr = reinterpret_cast<const XprHeader*>(file);
    if (xpr->magic != kXprMagic || xpr->totalSize <= xpr->headerSize) {
        xs_delete_array(file);
        return;
    }
    const DWORD headerSize = xpr->headerSize - sizeof(XprHeader);
    const DWORD pixelSize = xpr->totalSize - xpr->headerSize;
    BYTE* header = static_cast<BYTE*>(xs_new_array(headerSize));
    if (!header) {
        xs_delete_array(file);
        return;
    }
    void* pixels = D3D_AllocContiguousMemory(pixelSize, D3DTEXTURE_ALIGNMENT);
    if (!pixels) {
        xs_delete_array(header);
        xs_delete_array(file);
        return;
    }
    memcpy(header, file + sizeof(XprHeader), headerSize);
    memcpy(pixels, file + xpr->headerSize, pixelSize);
    D3DTexture* texture = reinterpret_cast<D3DTexture*>(header);
    m_texture = texture;
    texture->Register(pixels);
    m_imageHeight = kTitleImageSize;
    m_imageWidth = kTitleImageSize;
    Layout();
}

HRESULT __stdcall CTitleImageControl::Create(void* context,
                                              const ControlDescription* description,
                                              CTitleImageControl** created)
{
    return CreateOfClass(context, description, created);
}

CTextureImageControl* CTextureImageControl::Construct()
{
    CImageControl::Construct();
    SetTableOf(this, CTextureImageControl_vtable);
    m_nextTexture = nullptr;
    m_nextSecond = nullptr;
    return this;
}

void CTextureImageControl::Destruct()
{
    SetTableOf(this, CTextureImageControl_vtable);
    if (m_nextTexture) {
        m_nextTexture->Release();
        m_nextTexture = nullptr;
    }
    CImageControl::Destruct();
}

void* CTextureImageControl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT CTextureImageControl::CreateChildrenBody(void*, void* data, void* size)
{
    if (reinterpret_cast<size_t>(size) != sizeof(TextureImageData) || !data)
        return E_INVALIDARG;
    m_fit = static_cast<const TextureImageData*>(data)->fit;
    return S_OK;
}

static IDirect3DBaseTexture8* Exchange(IDirect3DBaseTexture8* volatile* slot,
                                       IDirect3DBaseTexture8* texture)
{
    return reinterpret_cast<IDirect3DBaseTexture8*>(InterlockedExchange(
        reinterpret_cast<LONG*>(const_cast<IDirect3DBaseTexture8**>(slot)),
        reinterpret_cast<LONG>(texture)));
}

void CTextureImageControl::SetTextures(IDirect3DBaseTexture8* texture, DWORD width, DWORD height,
                                       IDirect3DBaseTexture8* second, DWORD secondWidth,
                                       DWORD secondHeight)
{
    if (texture)
        texture->AddRef();
    if (second)
        second->AddRef();
    // Any handed over before and never drawn are dropped.
    IDirect3DBaseTexture8* oldTexture = Exchange(&m_nextTexture, texture);
    IDirect3DBaseTexture8* oldSecond = Exchange(&m_nextSecond, second);
    if (oldTexture)
        oldTexture->Release();
    if (oldSecond)
        oldSecond->Release();
    m_imageWidth = width;
    m_imageHeight = height;
    m_secondWidth = secondWidth;
    m_secondHeight = secondHeight;
    m_load = true;
}

void CTextureImageControl::LoadTextureBody(void*)
{
    m_load = false;
    if (m_texture)
        m_texture->Release();
    if (m_second)
        m_second->Release();
    m_texture = Exchange(&m_nextTexture, nullptr);
    m_second = Exchange(&m_nextSecond, nullptr);
    Layout();
}

HRESULT __stdcall CTextureImageControl::Create(void* context,
                                                const ControlDescription* description,
                                                CTextureImageControl** created)
{
    return CreateOfClass(context, description, created);
}

void SetImage(void* image, void* texture, DWORD width, DWORD height, DWORD second,
              DWORD secondWidth, DWORD secondHeight)
{
    static_cast<CTextureImageControl*>(image)->SetTextures(
        static_cast<IDirect3DBaseTexture8*>(texture), width, height,
        reinterpret_cast<IDirect3DBaseTexture8*>(second), secondWidth, secondHeight);
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CBitmapControl_tableType[];
extern "C" const char CImageControl_tableType[];
extern "C" const char CTextureImageControl_tableType[];
extern "C" const char CTitleImageControl_tableType[];

SEEN(&CCommonControl::HandleInputBody);
SEEN(&CCommonControl::InitBody);
SEEN(&CCommonControl::MoveBody);
SEEN(&CCommonControl::SetBoundsBody);
SEEN(&CCommonControl::SetFlag2Body);
SEEN(&CCommonControl::SetFlag4Body);
SEEN(&CCommonControl::SetHeightBody);
SEEN(&CCommonControl::SetVisibleBody);
SEEN(&CCommonControl::SetWidthBody);

// 0007f4cc
const VTable<16> CImageControl_table = {
    CImageControl_tableType,
    {
        SLOT(CImageControl::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        PLAIN_SLOT(PureCall),  // 02
        SLOT(CImageControl::DrawBody),  // 03
        SLOT(CCommonControl::HandleInputBody),  // 04
        SLOT(CCommonControl::MoveBody),  // 05
        SLOT(CCommonControl::SetWidthBody),  // 06
        SLOT(CCommonControl::SetHeightBody),  // 07
        SLOT(CCommonControl::SetBoundsBody),  // 08
        SLOT(CImageControl::SetOriginBody),  // 09
        SLOT(CCommonControl::SetFlag2Body),  // 10
        SLOT(CCommonControl::SetVisibleBody),  // 11
        SLOT(CCommonControl::SetFlag4Body),  // 12
        SLOT(CImageControl::UpdateScreenRectBody),  // 13
        PLAIN_SLOT(PureCall),  // 14
        SLOT(CImageControl::LayoutBody),  // 15
    },
};

// 0007f514
const VTable<16> CBitmapControl_table = {
    CBitmapControl_tableType,
    {
        SLOT(CBitmapControl::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CBitmapControl::CreateChildrenBody),  // 02
        SLOT(CImageControl::DrawBody),  // 03
        SLOT(CCommonControl::HandleInputBody),  // 04
        SLOT(CCommonControl::MoveBody),  // 05
        SLOT(CCommonControl::SetWidthBody),  // 06
        SLOT(CCommonControl::SetHeightBody),  // 07
        SLOT(CCommonControl::SetBoundsBody),  // 08
        SLOT(CImageControl::SetOriginBody),  // 09
        SLOT(CCommonControl::SetFlag2Body),  // 10
        SLOT(CCommonControl::SetVisibleBody),  // 11
        SLOT(CCommonControl::SetFlag4Body),  // 12
        SLOT(CImageControl::UpdateScreenRectBody),  // 13
        SLOT(CBitmapControl::LoadTextureBody),  // 14
        SLOT(CImageControl::LayoutBody),  // 15
    },
};

// 0007f55c
const VTable<16> CTitleImageControl_table = {
    CTitleImageControl_tableType,
    {
        SLOT(CTitleImageControl::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CTitleImageControl::CreateChildrenBody),  // 02
        SLOT(CImageControl::DrawBody),  // 03
        SLOT(CCommonControl::HandleInputBody),  // 04
        SLOT(CCommonControl::MoveBody),  // 05
        SLOT(CCommonControl::SetWidthBody),  // 06
        SLOT(CCommonControl::SetHeightBody),  // 07
        SLOT(CCommonControl::SetBoundsBody),  // 08
        SLOT(CImageControl::SetOriginBody),  // 09
        SLOT(CCommonControl::SetFlag2Body),  // 10
        SLOT(CCommonControl::SetVisibleBody),  // 11
        SLOT(CCommonControl::SetFlag4Body),  // 12
        SLOT(CImageControl::UpdateScreenRectBody),  // 13
        SLOT(CTitleImageControl::LoadTextureBody),  // 14
        SLOT(CImageControl::LayoutBody),  // 15
    },
};

// 0007f5a4
const VTable<16> CTextureImageControl_table = {
    CTextureImageControl_tableType,
    {
        SLOT(CTextureImageControl::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CTextureImageControl::CreateChildrenBody),  // 02
        SLOT(CImageControl::DrawBody),  // 03
        SLOT(CCommonControl::HandleInputBody),  // 04
        SLOT(CCommonControl::MoveBody),  // 05
        SLOT(CCommonControl::SetWidthBody),  // 06
        SLOT(CCommonControl::SetHeightBody),  // 07
        SLOT(CCommonControl::SetBoundsBody),  // 08
        SLOT(CImageControl::SetOriginBody),  // 09
        SLOT(CCommonControl::SetFlag2Body),  // 10
        SLOT(CCommonControl::SetVisibleBody),  // 11
        SLOT(CCommonControl::SetFlag4Body),  // 12
        SLOT(CImageControl::UpdateScreenRectBody),  // 13
        SLOT(CTextureImageControl::LoadTextureBody),  // 14
        SLOT(CImageControl::LayoutBody),  // 15
    },
};
