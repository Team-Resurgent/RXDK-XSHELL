// animation.json is {"layers": [{...}, ...]}, drawn in that order. A layer is
//   "image"    a picture in images\, its sides powers of two
//   "count"    how many copies of it, 1 to 64
//   "move"     [across, down], in pixels a second
//   "area"     [x, y, width, height] they stay in; the screen if not given
//   "sway"     pixels each swings from side to side
//   "twinkle"  seconds for each to dim and brighten
//   "fade"     true to fade out on the way across the area
//   "scale"    [smallest, largest]: copies differ in size
//   "tile"     true to repeat the picture edge to edge across the area, moving
//              by the first of "move"
// A copy that leaves the area comes back on the other side. A layer may instead
// be horizontal lines down its area:
//   "lines"      how many, 1 to 64
//   "speed"      how many places each moves down in a second
//   "grow"       each gap over the one above; more than 1 looks like a floor
//   "thickness"  in pixels
//   "colors"     ["#RRGGBB", "#RRGGBB"]: at the top of the area and the bottom
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <xtl.h>
#include <d3dx8.h>

#include "animation.h"
#include "theme.h"
#include "theme_colours.h"
#include "variables.h"

extern "C" DWORD DisplayWidth();
extern "C" DWORD DisplayHeight();

namespace {

const int kMostLayers = 8;
const int kMostCopies = 64;
const DWORD kLargestFile = 0x4000;

struct Picture {
    IDirect3DTexture8* texture;
    float width, height;  // of the picture
    float right, bottom;  // how much of the texture it fills
};

struct Layer {
    Picture picture;
    int count;
    float move[2];
    float area[4];
    float scale[2];
    float sway, twinkle;
    bool fade, tile;
    int lines;
    float speed, grow, thickness;
    DWORD colours[2];  // at the top and the bottom, without alpha
};

// The layers of one file.
struct Scene {
    Layer layers[kMostLayers];
    int count;
    DWORD started;
};

Scene s_menu, s_saver;
Picture s_panels;
bool s_read;

bool LoadPicture(const char* name, Picture& picture)
{
    char path[MAX_PATH], found[MAX_PATH];
    _snprintf(path, MAX_PATH - 1, "b:\\images\\%s", name);
    path[MAX_PATH - 1] = 0;
    AssetPath(path, found);
    D3DXIMAGE_INFO info;
    if (FAILED(D3DXCreateTextureFromFileExA(
            g_device, found, D3DX_DEFAULT, D3DX_DEFAULT, 1, 0, D3DFMT_A8R8G8B8,
            static_cast<D3DPOOL>(0), D3DX_FILTER_NONE, D3DX_FILTER_NONE, 0, &info, nullptr,
            &picture.texture)))
        return false;
    D3DSURFACE_DESC size;
    picture.texture->GetLevelDesc(0, &size);
    picture.width = static_cast<float>(info.Width);
    picture.height = static_cast<float>(info.Height);
    picture.right = picture.width / size.Width;
    picture.bottom = picture.height / size.Height;
    return true;
}

// Just enough JSON. The first thing wrong stops the reading.
struct Reader {
    const char* at;
    bool bad;

    bool Take(char wanted)
    {
        while (*at == ' ' || *at == '\t' || *at == '\r' || *at == '\n')
            ++at;
        if (*at != wanted)
            return false;
        ++at;
        return true;
    }

    void Expect(char wanted)
    {
        if (!Take(wanted))
            bad = true;
    }

    void Text(char* into, size_t size)
    {
        into[0] = 0;
        Expect('"');
        size_t length = 0;
        while (!bad && *at != '"') {
            if (!*at || *at == '\\' || length + 1 >= size)
                bad = true;
            else
                into[length++] = *at++;
        }
        into[length] = 0;
        Expect('"');
    }

    float Number()
    {
        while (*at == ' ' || *at == '\t' || *at == '\r' || *at == '\n')
            ++at;
        if (*at != '-' && (*at < '0' || *at > '9')) {
            bad = true;
            return 0;
        }
        const float value = static_cast<float>(atof(at));
        while (*at == '-' || *at == '.' || (*at >= '0' && *at <= '9'))
            ++at;
        return value;
    }

    void Numbers(float* into, int count)
    {
        Expect('[');
        for (int i = 0; i < count && !bad; ++i) {
            if (i)
                Expect(',');
            into[i] = Number();
        }
        Expect(']');
    }

    DWORD Colour()
    {
        char text[10];
        Text(text, sizeof(text));
        char* end = text;
        const DWORD value = text[0] == '#' ? strtoul(text + 1, &end, 16) : 0;
        if (end != text + 7 || *end)
            bad = true;
        return value;
    }

    bool Flag()
    {
        const bool yes = Take('t');
        const char* rest = yes ? "rue" : "alse";
        if (!yes)
            Expect('f');
        if (!bad && !strncmp(at, rest, strlen(rest)))
            at += strlen(rest);
        else
            bad = true;
        return yes;
    }
};

bool ReadLayer(Reader& read, Layer& layer)
{
    char image[64] = "";
    layer.count = 1;
    layer.area[2] = 640;
    layer.area[3] = 480;
    layer.scale[0] = layer.scale[1] = 1;
    layer.grow = 1;
    layer.thickness = 1;
    layer.colours[0] = layer.colours[1] = 0xffffff;
    read.Expect('{');
    do {
        char key[16];
        read.Text(key, sizeof(key));
        read.Expect(':');
        if (read.bad)
            return false;
        if (!strcmp(key, "image"))
            read.Text(image, sizeof(image));
        else if (!strcmp(key, "count"))
            layer.count = static_cast<int>(read.Number());
        else if (!strcmp(key, "move"))
            read.Numbers(layer.move, 2);
        else if (!strcmp(key, "area"))
            read.Numbers(layer.area, 4);
        else if (!strcmp(key, "scale"))
            read.Numbers(layer.scale, 2);
        else if (!strcmp(key, "sway"))
            layer.sway = read.Number();
        else if (!strcmp(key, "twinkle"))
            layer.twinkle = read.Number();
        else if (!strcmp(key, "fade"))
            layer.fade = read.Flag();
        else if (!strcmp(key, "tile"))
            layer.tile = read.Flag();
        else if (!strcmp(key, "lines"))
            layer.lines = static_cast<int>(read.Number());
        else if (!strcmp(key, "speed"))
            layer.speed = read.Number();
        else if (!strcmp(key, "grow"))
            layer.grow = read.Number();
        else if (!strcmp(key, "thickness"))
            layer.thickness = read.Number();
        else if (!strcmp(key, "colors")) {
            read.Expect('[');
            layer.colours[0] = read.Colour();
            read.Expect(',');
            layer.colours[1] = read.Colour();
            read.Expect(']');
        }
        else
            read.bad = true;
    } while (!read.bad && read.Take(','));
    read.Expect('}');
    if (layer.count < 1 || layer.count > kMostCopies || layer.area[2] <= 0 || layer.area[3] <= 0)
        read.bad = true;
    if (layer.lines)
        return !read.bad && layer.lines > 0 && layer.lines <= kMostCopies && layer.grow > 0;
    return !read.bad && image[0] && LoadPicture(image, layer.picture);
}

bool ReadScene(Reader& read, Scene& scene)
{
    char key[16];
    read.Expect('{');
    read.Text(key, sizeof(key));
    read.Expect(':');
    read.Expect('[');
    if (read.bad || strcmp(key, "layers"))
        return false;
    if (!read.Take(']')) {
        do {
            if (scene.count == kMostLayers || !ReadLayer(read, scene.layers[scene.count]))
                return false;
            ++scene.count;
        } while (read.Take(','));
        read.Expect(']');
    }
    read.Expect('}');
    return !read.bad;
}

// Reads the theme's file of that name, or Default's.
void LoadScene(Scene& scene, const char* name, const wchar_t* wrong)
{
    scene.started = GetTickCount();
    char path[MAX_PATH], wanted[MAX_PATH];
    _snprintf(wanted, MAX_PATH - 1, "b:\\%s", name);
    wanted[MAX_PATH - 1] = 0;
    AssetPath(wanted, path);
    const HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                    0, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return;  // nothing moves
    static char text[kLargestFile + 1];
    DWORD length = 0;
    const BOOL read = ::ReadFile(file, text, kLargestFile, &length, nullptr);
    CloseHandle(file);
    text[read ? length : 0] = 0;
    Reader reader = { text, false };
    if (!strncmp(reader.at, "\xef\xbb\xbf", 3))
        reader.at += 3;
    if (!ReadScene(reader, scene))
        ThemeReport(wrong);
}

void Load()
{
    s_read = true;
    LoadPicture("panels.png", s_panels);  // a theme need not have one
    LoadScene(s_menu, "animation.json", L"Theme's animation.json: a layer is wrong");
}

// The same scatter every run: 0 up to 1, for this layer, copy and purpose.
float Chance(int layer, int copy, int what)
{
    DWORD value = (layer * 1009 + copy * 97 + what * 7 + 1) * 2654435761u;
    value ^= value >> 15;
    value *= 2246822519u;
    value ^= value >> 13;
    return (value & 0xffff) / 65536.0f;
}

struct Vertex {
    float x, y, z, rhw;
    DWORD colour;
    float u, v;
};

void Quad(const Picture& picture, float x, float y, float width, float height, float alpha,
          float across, float down)
{
    const DWORD colour = (static_cast<DWORD>(alpha * 255) << 24) | 0xffffff;
    const float left = x * across - 0.5f, top = y * down - 0.5f;
    const float right = left + width * across, bottom = top + height * down;
    const float z = 0.5f, rhw = 1.0f;
    const Vertex corners[4] = {
        { left, top, z, rhw, colour, 0, 0 },
        { right, top, z, rhw, colour, picture.right, 0 },
        { right, bottom, z, rhw, colour, picture.right, picture.bottom },
        { left, bottom, z, rhw, colour, 0, picture.bottom },
    };
    D3DDevice::SetTexture(0, picture.texture);
    D3DDevice::DrawVerticesUP(D3DPT_QUADLIST, 4, corners, sizeof(Vertex));
}

// Where `from` + `moved` comes to when what leaves one side returns on the other.
float Round(float from, double moved, float span)
{
    double at = fmod(from + moved, static_cast<double>(span));
    return static_cast<float>(at < 0 ? at + span : at);
}

void DrawLayer(int index, const Layer& layer, double seconds, float across, float down)
{
    const float left = layer.area[0], top = layer.area[1];
    const float wide = layer.area[2], high = layer.area[3];
    if (layer.tile) {
        const float width = layer.picture.width * layer.scale[0];
        const float height = layer.picture.height * layer.scale[0];
        for (float x = left + Round(0, layer.move[0] * seconds, width) - width; x < left + wide;
             x += width)
            Quad(layer.picture, x, top, width, height, 1, across, down);
        return;
    }
    for (int i = 0; i < layer.count; ++i) {
        const float size = layer.scale[0] +
                           (layer.scale[1] - layer.scale[0]) * Chance(index, i, 0);
        const float width = layer.picture.width * size;
        const float height = layer.picture.height * size;
        // A moving copy crosses the whole area, on and off; a still one stays in it.
        const float spanX = layer.move[0] ? wide + width : wide - width;
        const float spanY = layer.move[1] ? high + height : high - height;
        float x = left, y = top;
        // Copies start spread out along the way they move, so as not to bunch.
        const float spread = (i + 0.6f * Chance(index, i, 4)) / layer.count;
        if (spanX > 0)
            x += Round((layer.move[0] ? spread : Chance(index, i, 1)) * spanX,
                       layer.move[0] * seconds, spanX);
        if (spanY > 0)
            y += Round((layer.move[1] ? spread : Chance(index, i, 2)) * spanY,
                       layer.move[1] * seconds, spanY);
        if (layer.move[0])
            x -= width;
        if (layer.move[1])
            y -= height;

        float alpha = 1;
        if (layer.fade) {
            // By how far it has yet to go, the faster way.
            const bool sideways = fabsf(layer.move[0]) > fabsf(layer.move[1]);
            const float travelled = sideways ? (x - left) / wide : (y - top) / high;
            const float forwards = (sideways ? layer.move[0] : layer.move[1]) > 0
                                       ? 1 - travelled : travelled;
            alpha = forwards < 0 ? 0 : forwards > 1 ? 1 : forwards;
        }
        const float turn = static_cast<float>(6.283185 * Chance(index, i, 3));
        if (layer.twinkle > 0) {
            const float at = static_cast<float>(fmod(seconds / layer.twinkle, 1.0));
            alpha *= 0.55f + 0.45f * sinf(6.283185f * at + turn);
        }
        if (layer.sway) {
            const float at = static_cast<float>(fmod(seconds / 3.0, 1.0));
            x += layer.sway * sinf(6.283185f * at + turn);
        }
        Quad(layer.picture, x, y, width, height, alpha, across, down);
    }
}

// One colour turning to the other, `t` of the way.
DWORD Between(DWORD from, DWORD to, float t)
{
    DWORD colour = 0;
    for (int shift = 0; shift < 24; shift += 8) {
        const float a = static_cast<float>((from >> shift) & 0xff);
        const float b = static_cast<float>((to >> shift) & 0xff);
        colour |= static_cast<DWORD>(a + (b - a) * t) << shift;
    }
    return colour;
}

void Bar(float left, float top, float right, float bottom, DWORD colour)
{
    const float z = 0.5f, rhw = 1.0f;
    const Vertex corners[4] = {
        { left, top, z, rhw, colour, 0, 0 },
        { right, top, z, rhw, colour, 0, 0 },
        { right, bottom, z, rhw, colour, 0, 0 },
        { left, bottom, z, rhw, colour, 0, 0 },
    };
    D3DDevice::DrawVerticesUP(D3DPT_QUADLIST, 4, corners, sizeof(Vertex));
}

// Lines with a soft edge, coming down the area.
void DrawLines(const Layer& layer, double seconds, float across, float down)
{
    D3DDevice::SetTexture(0, nullptr);
    D3DDevice::SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    D3DDevice::SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
    const float phase = Round(0, layer.speed * seconds, 1);
    const bool even = fabsf(layer.grow - 1) < 0.001f;
    const float whole = even ? static_cast<float>(layer.lines)
                             : powf(layer.grow, static_cast<float>(layer.lines)) - 1;
    const float left = layer.area[0] * across;
    const float right = (layer.area[0] + layer.area[2]) * across;
    for (int n = 0; n < layer.lines; ++n) {
        const float place = n + phase;
        const float part = (even ? place : powf(layer.grow, place) - 1) / whole;
        const float y = (layer.area[1] + part * layer.area[3]) * down;
        const float half = layer.thickness * down / 2;
        const DWORD colour = Between(layer.colours[0], layer.colours[1], part > 1 ? 1 : part);
        Bar(left, y - half * 4, right, y + half * 4, colour | 0x28000000);
        Bar(left, y - half * 2, right, y + half * 2, colour | 0x48000000);
        Bar(left, y - half, right, y + half, colour | 0xe0000000);
    }
    D3DDevice::SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    D3DDevice::SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
}

void Render(const Scene& scene, const Picture* panels)
{
    const D3DTEXTURESTAGESTATETYPE kStates[] = {
        D3DTSS_COLOROP, D3DTSS_COLORARG1, D3DTSS_COLORARG2,
        D3DTSS_ALPHAOP, D3DTSS_ALPHAARG1, D3DTSS_ALPHAARG2,
        // Without smoothing, something slow moves in jumps of a whole pixel.
        D3DTSS_MAGFILTER, D3DTSS_MINFILTER, D3DTSS_ADDRESSU, D3DTSS_ADDRESSV,
    };
    const DWORD kWanted[] = {
        D3DTOP_MODULATE, D3DTA_TEXTURE, D3DTA_DIFFUSE,
        D3DTOP_MODULATE, D3DTA_TEXTURE, D3DTA_DIFFUSE,
        D3DTEXF_LINEAR, D3DTEXF_LINEAR, D3DTADDRESS_CLAMP, D3DTADDRESS_CLAMP,
    };
    const int kStateCount = sizeof(kStates) / sizeof(kStates[0]);
    DWORD states[kStateCount];
    DWORD lighting = 0, shader = 0, blend = 0;
    D3DBaseTexture* previous = nullptr;
    D3DDevice::GetRenderState(D3DRS_LIGHTING, &lighting);
    D3DDevice::GetRenderState(D3DRS_ALPHABLENDENABLE, &blend);
    D3DDevice::GetVertexShader(&shader);
    D3DDevice::GetTexture(0, &previous);
    for (int i = 0; i < kStateCount; ++i) {
        D3DDevice::GetTextureStageState(0, kStates[i], &states[i]);
        D3DDevice::SetTextureStageState(0, kStates[i], kWanted[i]);
    }
    D3DDevice::SetRenderState(D3DRS_LIGHTING, 0);
    D3DDevice::SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    D3DDevice::SetVertexShader(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);

    // Positions are on a 640 by 480 screen.
    const float across = DisplayWidth() / 640.0f, down = DisplayHeight() / 480.0f;
    const double seconds = (GetTickCount() - scene.started) / 1000.0;
    for (int i = 0; i < scene.count; ++i) {
        if (scene.layers[i].lines)
            DrawLines(scene.layers[i], seconds, across, down);
        else
            DrawLayer(i, scene.layers[i], seconds, across, down);
    }
    if (panels && panels->texture)
        Quad(*panels, 0, 0, panels->width, panels->height, 1, across, down);

    for (int i = 0; i < kStateCount; ++i)
        D3DDevice::SetTextureStageState(0, kStates[i], states[i]);
    D3DDevice::SetTexture(0, previous);
    if (previous)
        previous->Release();
    D3DDevice::SetVertexShader(shader);
    D3DDevice::SetRenderState(D3DRS_ALPHABLENDENABLE, blend);
    D3DDevice::SetRenderState(D3DRS_LIGHTING, lighting);
}

}  // namespace

// tools/test_screens.py clears the first to have another theme's read.
extern "C" bool g_screensaverRead;
extern "C" int g_screensaverLayers;
bool g_screensaverRead;
int g_screensaverLayers;

void DrawAnimation(void*)
{
    if (!s_read)
        Load();
    if (s_menu.count || s_panels.texture)
        Render(s_menu, &s_panels);
}

void DrawScreensaverAnimation()
{
    if (!g_screensaverRead) {
        g_screensaverRead = true;
        s_saver.count = 0;
        for (Layer& layer : s_saver.layers) {
            if (layer.picture.texture)
                layer.picture.texture->Release();
        }
        memset(s_saver.layers, 0, sizeof(s_saver.layers));
        LoadScene(s_saver, "screensaver.json", L"Theme's screensaver.json: a layer is wrong");
        g_screensaverLayers = s_saver.count;
    }
    D3DDevice_Clear(0, nullptr, D3DCLEAR_TARGET, 0, 1.0f, 0);
    Render(s_saver, nullptr);
}
