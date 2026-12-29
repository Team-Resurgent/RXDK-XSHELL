// The theme preview, which is not in the console's XShell.
#include <stdio.h>
#include <wchar.h>

#include <xtl.h>
#include <d3dx8.h>

#include "controls.h"
#include "images.h"
#include "menu.h"
#include "pictures.h"
#include "program_list.h"
#include "theme.h"
#include "theme_colours.h"
#include "variables.h"

namespace {

// An image control shown in the middle of its rectangle, keeping its shape.
struct Picture {
    CCommonControl* control;
    void* shown;  // the texture it was last handed

    void Draw(void* surface, LONG x, LONG y, LONG width, LONG height, void* texture,
              DWORD textureWidth, DWORD textureHeight)
    {
        if (!control) {
            static const DWORD fit = kFitInside | kImageCentre;
            const ControlDescription description = {{5, 0, 0, x, y, width, height, 0},
                const_cast<DWORD*>(&fit), reinterpret_cast<void*>(sizeof(fit)), nullptr, 0};
            if (CreateControl(g_controlContext, &description, &control) < 0) {
                control = nullptr;
                return;
            }
            const RECT screen = {0, 0, 640, 480};
            control->SetBounds(&screen);
            control->SetOrigin(640, 480);
        }
        if (texture != shown) {
            shown = texture;
            SetImage(control, texture, textureWidth, textureHeight, 0, 0, 0);
        }
        control->Draw(surface);
    }
};

// Where the preview goes in the theme list's pop-up, and its size.
const LONG kPreviewX = 260, kPreviewY = 55, kPreviewWidth = 156, kPreviewHeight = 117;

}  // namespace

void DrawThemePreview(void* surface)
{
    static Picture picture;
    static wchar_t s_name[43];
    static IDirect3DTexture8* s_texture;
    static D3DXIMAGE_INFO s_info;
    LONG x, y;
    const wchar_t* name = ThemeHighlighted(x, y);
    if (!name)
        return;
    if (wcscmp(s_name, name)) {
        wcsncpy(s_name, name, 42);
        char path[MAX_PATH];
        _snprintf(path, MAX_PATH - 1, "b:\\%ls\\preview.png", name);
        path[MAX_PATH - 1] = 0;
        IDirect3DTexture8* previous = s_texture;
        // A theme with no preview shows nothing.
        if (FAILED(D3DXCreateTextureFromFileExA(
                g_device, path, D3DX_DEFAULT, D3DX_DEFAULT, 1, 0, D3DFMT_A8R8G8B8,
                static_cast<D3DPOOL>(0), D3DX_FILTER_NONE, D3DX_FILTER_NONE, 0, &s_info,
                nullptr, &s_texture)))
            s_texture = nullptr;
        picture.shown = previous;  // so that the new one, or none, is handed over
        if (previous)
            previous->Release();
    }
    picture.Draw(surface, x + kPreviewX, y + kPreviewY, kPreviewWidth, kPreviewHeight,
                 s_texture, s_info.Width, s_info.Height);
}
