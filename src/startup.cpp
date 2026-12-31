// Starting the launcher, its main loop and what it draws over every screen. Written from
// the console's binary; names are descriptions.
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <xtl.h>
#include <xonline.h>

#include "screensaver.h"
#include "system_info.h"
#include "strings.h"
#include "config.h"
#include "dialogs.h"
#include "keyboard.h"
#include "launch.h"
#include "network.h"
#include "program_list.h"
#include "render_frame.h"
#include "settings.h"
#include "startup.h"
#include "storage.h"
#include "value_popups.h"
#include "saved_settings.h"
#include "sounds.h"
#include "variables.h"
#include "tables.h"
#include "descriptions.h"
#include "typeinfo.h"
#include "theme.h"
#include "music.h"
#include "programs_drive.h"
#include "animation.h"
#include "pictures.h"
#include "images.h"
#include "theme_colours.h"
#include <xboxkrnl/xboxkrnl.h>
#include <xsystem.h>


extern "C" char g_programList[];
extern "C" DWORD g_buttonHints[];  // button_hints.cpp


extern "C" void* __stdcall LoadStrings(const void* language);
extern "C" bool __thiscall InputHeld(CMenuSystem* menu, int input);
extern "C" bool __thiscall InputHeld(CMenuSystem* menu, int input)
{
    return menu->m_held[input];
}
extern "C" bool LinkStatusChanged();
// The console only notes the time of the first call here, and nothing reads it.
extern "C" void PollTitleScanner();
extern "C" void PollTitleScanner() {}

extern "C" HRESULT __stdcall CreateFrame(void* context, int width,
                                          int height);
extern "C" HRESULT __thiscall CreateTasks(void* hints, void* context);
extern "C" void __thiscall RunTasks(void* hints, CMenuSystem* menu);
extern "C" void __thiscall DrawTasks(void* hints, void* surface);
extern "C" HRESULT __stdcall RegisterMessageControl();
extern "C" HRESULT __stdcall RegisterProgressControl();

// What start-up registers, in the order it does.
extern "C" HRESULT __stdcall RegisterPasscodeControl();
extern "C" HRESULT __stdcall RegisterDateTimeControl();
extern "C" HRESULT __stdcall RegisterEnumEditControl();
extern "C" void RegisterStrings();
extern "C" void RegisterSettings();
extern "C" void RegisterSyncClockSetting();
extern "C" void RegisterPowerSettings();
extern "C" void RegisterSystemInfo();
extern "C" void RegisterPluginSettings();
extern "C" void RegisterScreensaverSetting();
extern "C" void RegisterFtpSettings();
extern "C" void RegisterThemeSetting();
extern "C" void RegisterMusicSetting();
extern "C" void RegisterProgramsSetting();
extern "C" HRESULT RegisterTextures();
extern "C" HRESULT RegisterSubMenuEntry();
extern "C" HRESULT RegisterQosTestControl();
extern "C" HRESULT RegisterValueEntry();
extern "C" HRESULT RegisterToggleEntry();
extern "C" HRESULT RegisterValueScreen();
extern "C" HRESULT RegisterClearConfigScreen();
extern "C" HRESULT RegisterCreateAccountScreen();
extern "C" HRESULT RegisterManageAccountsScreen();
extern "C" HRESULT RegisterDeleteAccountsScreen();
extern "C" HRESULT RegisterUnitChooser();
extern "C" HRESULT RegisterUnitActions();
extern "C" HRESULT RegisterSetUserAccountControl();
extern "C" HRESULT RegisterAccountOptionControl();
extern "C" HRESULT RegisterMemoryUnitScreen();
extern "C" HRESULT RegisterWipeConfirmation();
extern "C" HRESULT RegisterCertToolsScreen();
extern "C" HRESULT RegisterUtilityPartitionChooser();
extern "C" HRESULT RegisterSavedGameTitleChooser();
extern "C" HRESULT RegisterRestoreConfirmation();

extern "C" void __stdcall RebootToDashboard(void* data);
extern "C" DWORD __stdcall ReadLaunchData(DWORD* type, void* data,
                                           DWORD* titleId);
extern "C" void UpdateMemoryUnits();
extern "C" BOOL LaunchedFromDisc();
extern "C" void UpdateFreeSpace();
extern "C" void CreateSoundDevice();
extern "C" DWORD StartupFlags();
extern "C" bool __stdcall ShowStartupSetting(DWORD id, DWORD remaining);
extern "C" void __stdcall StartupStep(int result, void* flags);
extern "C" int ShutDown();
extern "C" int PollPads();
extern "C" HRESULT CreateMainControls();
extern "C" void RegisterAll();
extern "C" void UpdateAddressText();
extern "C" void CheckButtonCombinations();
extern "C" DWORD DisplayWidth();
extern "C" DWORD DisplayHeight();
extern "C" void __stdcall SetBrightness(float scale);
extern "C" void __stdcall DrawSafeArea(IDirect3DDevice8* device, float percent,
                                        DWORD colour);
extern "C" HRESULT Initialise();
extern "C" void DimWhenIdle();
extern "C" void FormatString(XsString* to, DWORD id, ...);

namespace {

const char kPartition1[] = "\\Device\\Harddisk0\\Partition1";
const char kPartition2[] = "\\Device\\Harddisk0\\Partition2";
const char kDisc[] = "\\Device\\CdRom0";
const char kDiskThemes[] = "\\Device\\Harddisk0\\Partition2\\XShell";
const char kDiscThemes[] = "\\Device\\CdRom0\\XShell";

const DWORD kLaunchDataSize = 0xC00;
const DWORD kDimAfter = 300000;  // five minutes
const DWORD kFreeSpaceEvery = 5000;

// StartupFlags: what is still to be asked or done before the list is used.
enum : DWORD {
    kChooseLanguage = 1,
    kSetClock = 2,
    kSetTimeZone = 4,
    kSetDaylight = 8,
    kSetName = 0x10,
    kSayFirstRun = 0x20,
};

bool g_timing;

// An animated background's frames after its first: images\background1_2.png and on
// beside background1.png, and the same for background2.
const int kMostFrames = 4;
CCommonControl* g_frames[2][kMostFrames];
int g_frameCount[2] = {1, 1};

// How long a mistake in theme.json is shown for.
const DWORD kProblemShown = 15000;
DWORD g_usedAt;

wchar_t* Terminated(wchar_t* text, size_t count)
{
    text[count - 1] = 0;
    return text;
}

// A rectangle's outline as a line strip.
void DrawOutline(float left, float top, float right, float bottom, DWORD colour)
{
    struct Vertex {
        float x, y, z, rhw;
        DWORD colour;
    };
    const float z = 0.000001f, rhw = 1000000.0f;
    const Vertex corners[5] = {
        { left, bottom, z, rhw, colour }, { left, top, z, rhw, colour },
        { right, top, z, rhw, colour },   { right, bottom, z, rhw, colour },
        { left, bottom, z, rhw, colour },
    };
    D3DDevice_SetVertexShader(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
    D3DDevice_SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    D3DDevice_SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    D3DDevice_SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    D3DDevice_DrawVerticesUP(D3DPT_LINESTRIP, 5, corners, sizeof(Vertex));
    D3DDevice_SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    D3DDevice_SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
}

void SetRamp(float scale, D3DGAMMARAMP* ramp)
{
    for (int i = 0; i < 0x100; ++i) {
        const BYTE level = static_cast<BYTE>(static_cast<int>(i * scale));
        ramp->red[i] = ramp->green[i] = ramp->blue[i] = level;
    }
}

bool Failed(HRESULT hr) { return hr < 0; }

void LoadFrames(int which, const ControlDescription* description, CCommonControl* first)
{
    g_frames[which][0] = first;
    char name[MAX_PATH], still[MAX_PATH], frame[MAX_PATH];
    _snprintf(name, sizeof(name) - 1, "b:\\images\\background%d.png", which + 1);
    name[sizeof(name) - 1] = 0;
    AssetPath(name, still);
    const size_t folder = strlen(still) - strlen(name + 3);
    for (int n = 1; n < kMostFrames; ++n) {
        _snprintf(name, sizeof(name) - 1, "b:\\images\\background%d_%d.png", which + 1, n + 1);
        AssetPath(name, frame);
        // Only frames from the same theme as the first.
        if (GetFileAttributesA(frame) == 0xFFFFFFFF || _strnicmp(frame, still, folder))
            return;
        CCommonControl* control;
        if (CreateControl(g_controlContext, description, &control) < 0)
            return;
        CBitmapControl* picture = static_cast<CBitmapControl*>(control);
        const size_t size = strlen(name) + 1;
        char* path = static_cast<char*>(xs_new_array(size));
        if (!path)
            return;
        memcpy(path, name, size);
        if (picture->m_path)
            xs_delete_array(picture->m_path);
        picture->m_path = path;
        const RECT screen = { 0, 0, 640, 480 };
        control->SetBounds(&screen);
        control->SetOrigin(640, 480);
        g_frames[which][n] = control;
        g_frameCount[which] = n + 1;
    }
}

void SetAddressing(DWORD mode)
{
    D3DDevice_SetTextureStageState(0, D3DTSS_ADDRESSU, mode);
    D3DDevice_SetTextureStageState(0, D3DTSS_ADDRESSV, mode);
}

HRESULT MakeText(const ControlDescription* description, CTextControl** text)
{
    CCommonControl* control;
    const HRESULT hr = CreateControl(g_controlContext, description, &control);
    if (hr >= 0)
        *text = ControlAs<CTextControl>(control, CTextControl_type);
    return hr;
}

template <class T> T* SettingAs(DWORD id, char* type)
{
    return static_cast<T*>(DynamicCast(FindSetting(reinterpret_cast<void*>(id)), 0,
                                       CValueItem_type, type, FALSE));
}

}  // namespace

extern "C" const wchar_t* __stdcall LocalisedString(DWORD id)
{
    const wchar_t* text = nullptr;
    if (g_controlContext)
        text = LookupString(g_controlContext, id);
    return text ? text : L"";
}

extern "C" void __stdcall FormatSize(DWORD low, DWORD high, wchar_t* out, DWORD count)
{
    double size = static_cast<double>((static_cast<ULONGLONG>(high) << 32) | low);
    DWORD unit = 0x5B;  // the formats for bytes, KB, MB and GB
    while (!(size < 1024.0) && unit != 0x5E) {
        size *= 1.0 / 1024;
        ++unit;
    }
    _snwprintf(out, count, LocalisedString(unit), size);
    out[count - 1] = 0;
}

extern "C" void __stdcall RebootToDashboard(void* data)
{
    if (!HardDisk()->Exists("y:\\XBOXDASH.XBE"))
        return;
    char drive[0x105];
    _snprintf(drive, 0x104, "%s", kPartition2);
    drive[0x104] = 0;
    XWriteTitleInfoAndRebootA("XBOXDASH.XBE", drive, 1, 0, reinterpret_cast<PLAUNCH_DATA>(data));
}

// Takes what the last program left for this one, and frees it.
extern "C" DWORD __stdcall ReadLaunchData(DWORD* type, void* data, DWORD* titleId)
{
    if (!type || !data || !titleId)
        return ERROR_INVALID_PARAMETER;
    if (!LaunchDataPage)
        return ERROR_NOT_FOUND;
    const BYTE* page = reinterpret_cast<const BYTE*>(LaunchDataPage);
    const DWORD* header = reinterpret_cast<const DWORD*>(page);
    *type = header[0];
    *titleId = header[1];
    if (header[0] == 1 || header[0] == 2)
        memcpy(data, page + 0x400, kLaunchDataSize);
    void* old = LaunchDataPage;
    LaunchDataPage = nullptr;
    MmFreeContiguousMemory(old);
    return ERROR_SUCCESS;
}

extern "C" void UpdateMemoryUnits()
{
    DWORD inserted, removed;
    g_unitsChanged = XGetDeviceChanges(XDEVICE_TYPE_MEMORY_UNIT, &inserted, &removed);
    if (!g_unitsChanged)
        return;
    for (int i = 0; i < kMemoryUnits; ++i) {
        if (removed & g_unitBits[i]) {
            g_insertedUnits &= ~g_unitBits[i];
            MemoryUnits()[i].Unmount();
        }
        if (inserted & g_unitBits[i]) {
            g_insertedUnits |= g_unitBits[i];
            MemoryUnits()[i].Mount(0);
        }
    }
}

extern "C" BOOL LaunchedFromDisc()
{
    return _strnicmp(XeImageFileName->Buffer, "\\Device\\Cdrom", 0xC) == 0;
}

extern "C" void UpdateFreeSpace()
{
    ULARGE_INTEGER available, total, free_;
    if (!GetDiskFreeSpaceExA("c:\\", &available, &total, &free_))
        return;
    wchar_t size[20];
    FormatSize(free_.LowPart, free_.HighPart, size, 20);
    wchar_t text[100];
    _snwprintf(text, 100, LocalisedString(0x18), size);
    g_freeSpaceText->SetText(Terminated(text, 100), FALSE);
}

extern "C" void CreateSoundDevice()
{
    if (g_directSound) {
        g_directSound->Release();
        g_directSound = nullptr;
    }
    DirectSoundCreate(nullptr, &g_directSound, nullptr);
}

extern "C" HRESULT __stdcall ResetDisplay(int width, int height, int widescreen)
{
    // The console asks for 640 by 480 whatever it is given.
    (void)width;
    (void)height;
    if (g_device) {
        g_frame.Detach();
        D3DDevice_Release();
        g_device = nullptr;
    }
    IDirect3D8* direct3d = Direct3DCreate8(0);
    if (!direct3d)
        return E_FAIL;

    D3DPRESENT_PARAMETERS present = {};
    present.BackBufferWidth = 640;
    present.BackBufferHeight = 480;
    present.BackBufferFormat = D3DFMT_X8R8G8B8;
    present.BackBufferCount = 1;
    present.SwapEffect = D3DSWAPEFFECT_DISCARD;
    present.EnableAutoDepthStencil = FALSE;
    present.AutoDepthStencilFormat = D3DFMT_D24S8;
    if (XGetAVPack() == 1)
        present.Flags |= D3DPRESENTFLAG_INTERLACED;
    if (widescreen)
        present.Flags |= D3DPRESENTFLAG_WIDESCREEN;
    present.FullScreen_PresentationInterval = 0x80000001;
    present.FullScreen_RefreshRateInHz =
        g_config.AvRegion() == 0x800300 && !g_config.HasPal60() ? 50 : 60;

    const HRESULT hr = direct3d->CreateDevice(0, D3DDEVTYPE_HAL, nullptr,
                                              D3DCREATE_HARDWARE_VERTEXPROCESSING, &present,
                                              &g_device);
    if (g_device) {
        g_frame.Attach(g_device, 0, 0);
        D3DDevice_SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        D3DDevice_SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        D3DDevice_SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        D3DDevice_SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    }
    return hr;
}

extern "C" DWORD StartupFlags()
{
    DWORD data[kLaunchDataSize / 4] = {};
    DWORD type = 0;
    DWORD titleId = 0;
    DWORD flags = 0;
    if (!ReadLaunchData(&type, data, &titleId) && type == 1) {
        const DWORD reason = data[2];
        if (data[0] == 1) {
            if (reason == 1)
                flags = kSayFirstRun;
            else
                RebootToDashboard(data);
        } else if (data[0] == 3) {
            if ((reason & ~7u) || titleId)
                RebootToDashboard(data);
            if (reason & 1)
                flags = kSetDaylight;
            if (reason & 2)
                flags |= kSetTimeZone;
            if (reason & 4)
                flags |= kSetClock;
        }
    }
    wchar_t name[0x3C];
    DWORD size = 0x3C;
    g_config.GetDebugName(name, &size);
    if (!name[0])
        flags |= kSetName;
    return flags;
}

// Puts up the pop-up that changes a setting; `remaining` is done when it closes.
extern "C" bool __stdcall ShowStartupSetting(DWORD id, DWORD remaining)
{
    CValueItem* setting = FindSetting(reinterpret_cast<void*>(id));
    if (!setting)
        return false;
    setting->Reset();
    CPopupHandler* popup = setting->Handler();
    if (!popup)
        return false;
    return g_menuSystem->ShowPopup(popup, reinterpret_cast<void*>(remaining), StartupStep,
                                   false);
}

// One pop-up at a time, until nothing in `flags` is left.
extern "C" void __stdcall StartupStep(int, void* context)
{
    const DWORD flags = reinterpret_cast<DWORD>(context);
    if (flags & kChooseLanguage) {
        g_languageTried = true;
        if (ShowStartupSetting(0x87, flags & ~kChooseLanguage))
            return;
    }
    if (g_languageTried) {
        if (wcscmp(reinterpret_cast<const wchar_t*>(g_settings), L"English"))
            ReloadForLanguage(flags);
        g_languageTried = false;
    }
    if ((flags & kSetClock) && ShowStartupSetting(0x86, flags & ~kSetClock))
        return;
    if ((flags & kSetTimeZone) && ShowStartupSetting(0x83, flags & ~kSetTimeZone))
        return;
    if (flags & kSetDaylight) {
        FindSetting(reinterpret_cast<void*>(0x84))->Reset();
        if (ShowStartupSetting(0x82, flags & ~kSetDaylight))
            return;
    }
    if ((flags & kSetName) && ShowStartupSetting(0x65, flags & ~kSetName))
        return;
    if ((flags & kSayFirstRun) &&
        ShowMessage(g_menuSystem, g_messageDescription, 0x2EE0,
                    static_cast<int>(flags & ~kSayFirstRun), 0,
                    reinterpret_cast<int>(&StartupStep)))
        return;
    SavedBlock()->restartOnLanguage = true;
}

extern "C" int ShutDown()
{
    if (g_device) {
        D3DDevice_Release();
        g_device = nullptr;
    }
    if (g_directSound) {
        g_directSound->Release();
        g_directSound = nullptr;
    }
    NetworkStop();
    if (g_onlineStarted)
        XOnlineCleanup();
    HardDisk()->Unmap('C');
    HardDisk()->Unmap('Y');
    HardDisk()->Unmap('B');
    return 0;
}

extern "C" int PollPads()
{
    DWORD inserted, removed;
    if (XGetDeviceChanges(XDEVICE_TYPE_GAMEPAD, &inserted, &removed)) {
        for (DWORD i = 0; i < 4; ++i) {
            if ((removed & (1u << i)) && g_pads[i]) {
                XInputClose(g_pads[i]);
                g_pads[i] = nullptr;
                g_padPointers[i] = nullptr;
            }
            if (inserted & (1u << i)) {
                g_pads[i] = XInputOpen(XDEVICE_TYPE_GAMEPAD, i, 0, nullptr);
                if (g_pads[i])
                    g_padPointers[i] = reinterpret_cast<const PadState*>(&g_padStates[i]);
            }
        }
    }
    for (int i = 0; i < 4; ++i) {
        if (g_pads[i])
            XInputGetState(g_pads[i], &g_padStates[i]);
    }
    g_menuSystem->HandlePads(g_padPointers);
    return 0;
}

extern "C" HRESULT CreateMainControls()
{
    CCommonControl** full[] = { &g_background, &g_otherBackground, &g_overlay,
                                &g_otherOverlay };
    const ControlDescription* descriptions[] = { g_backgroundDescription, g_otherBackgroundDescription,
                                   g_overlayDescription, g_otherOverlayDescription };
    HRESULT hr;
    for (int i = 0; i < 4; ++i) {
        if (Failed(hr = CreateControl(g_controlContext, descriptions[i], full[i])))
            return hr;
    }
    if (Failed(hr = MakeText(g_headingDescription, &g_headingText)) ||
        Failed(hr = MakeText(g_titleDescription, &g_titleText)) ||
        Failed(hr = MakeText(g_freeSpaceDescription, &g_freeSpaceText)) ||
        Failed(hr = MakeText(g_helpDescription, &g_helpText)) ||
        Failed(hr = MakeText(g_addressDescription, &g_addressText)) ||
        Failed(hr = MakeText(g_versionDescription, &g_versionText)))
        return hr;

    const RECT screen = { 0, 0, 640, 480 };
    CCommonControl* all[] = { g_background,    g_otherBackground, g_overlay,
                              g_otherOverlay,  g_headingText,     g_titleText,
                              g_freeSpaceText, g_helpText,        g_addressText,
                              g_versionText };
    for (CCommonControl* control : all) {
        control->SetBounds(&screen);
        control->SetOrigin(640, 480);
    }
    LoadFrames(0, g_backgroundDescription, g_background);
    LoadFrames(1, g_otherBackgroundDescription, g_otherBackground);

    hr = CreateTasks(&g_buttonHints, g_controlContext);
    if (hr >= 0) {
        wchar_t version[0x80];
        _snwprintf(version, 0x80, L"%hs", "1.00.6800.0");
        g_versionText->SetText(Terminated(version, 0x80), FALSE);
        UpdateFreeSpace();
    }
    return hr;
}

// The menu system, and the two controls its message boxes are made from.
extern "C" HRESULT __stdcall CreateFrame(void*, int width, int height)
{
    if (g_menuSystem)
        return E_FAIL;
    CMenuSystem* menu = static_cast<CMenuSystem*>(xs_new(0x258));
    g_menuSystem = menu ? menu->Construct(width, height) : nullptr;
    if (!g_menuSystem)
        return E_OUTOFMEMORY;
    RegisterMessageControl();
    RegisterProgressControl();
    return S_OK;
}

// Stops at the first that fails.
extern "C" void RegisterAll()
{
    if (CreateFrame(g_controlContext, 640, 480) < 0)
        return;
    RegisterStrings();
    RegisterSettings();
    RegisterSyncClockSetting();
    RegisterFtpSettings();
    RegisterThemeSetting();
    RegisterMusicSetting();
    RegisterProgramsSetting();
    RegisterPowerSettings();
    RegisterSystemInfo();
    RegisterPluginSettings();
    RegisterScreensaverSetting();
    HRESULT(*const first[])() = { RegisterTextures, RegisterSubMenuEntry, RegisterQosTestControl,
                                  RegisterValueEntry, RegisterToggleEntry };
    for (auto step : first) {
        if (step() < 0)
            return;
    }
    if (RegisterPasscodeControl() < 0 || RegisterDateTimeControl() < 0 ||
        RegisterEnumEditControl() < 0)
        return;
    HRESULT(*const rest[])() = { RegisterValueScreen, RegisterClearConfigScreen, RegisterCreateAccountScreen, RegisterManageAccountsScreen,
                                 RegisterDeleteAccountsScreen, RegisterUnitChooser, RegisterUnitActions, RegisterSetUserAccountControl,
                                 RegisterAccountOptionControl, RegisterMemoryUnitScreen, RegisterWipeConfirmation, RegisterCertToolsScreen,
                                 RegisterUtilityPartitionChooser, RegisterSavedGameTitleChooser, RegisterRestoreConfirmation };
    for (auto step : rest) {
        if (step() < 0)
            return;
    }
    ThemeColoursForKeyboard(true);
    const HRESULT keyboard = CVirtualKeyboard::Create(g_controlContext, g_keyboardDescription);
    ThemeColoursForKeyboard(false);
    if (keyboard < 0)
        return;
    reinterpret_cast<CLaunchMenu*>(g_programList)
        ->InitBody(g_controlContext,
                   reinterpret_cast<const ControlDescription*>(g_programListDescription));
    g_menuSystem->m_unknown04 = reinterpret_cast<DWORD>(g_programList);
}

extern "C" void UpdateAddressText()
{
    bool title = false;
    bool changed = false;
    if (g_menuSystem) {
        // Holding input 4 where it has no use shows the title address.
        if (InputHeld(g_menuSystem, 4) && !g_menuSystem->GetButtonHint(4))
            title = true;
        changed = g_debugAddress != title;
    }
    const bool linkChanged = LinkStatusChanged();
    if (!(linkChanged || changed) || !g_addressText)
        return;
    XNADDR address;
    const DWORD found = title ? XNetGetTitleXnAddr(&address) : XNetGetDebugXnAddr(&address);
    if (!found)
        return;
    g_debugAddress = title;
    wchar_t name[0x3C];
    DWORD size = 0x3C;
    g_config.GetDebugName(name, &size);
    const BYTE* ip = reinterpret_cast<const BYTE*>(&address.ina);
    wchar_t text[0x200];
    _snwprintf(text, 0x200, title ? L"%s (%d.%d.%d.%d T)" : L"%s (%d.%d.%d.%d)", name, ip[0],
              ip[1], ip[2], ip[3]);
    g_addressText->SetText(Terminated(text, 0x200), FALSE);
}

// Held button combinations that change the video mode.
extern "C" void CheckButtonCombinations()
{
    CMenuSystem* menu = g_menuSystem;
    // Both triggers and Back start XShell again, to see a changed theme. Only
    // once they have been let go, or it would go round and round.
    static bool s_let;
    const bool reload = InputHeld(menu, 6) && InputHeld(menu, 7) && InputHeld(menu, 11);
    if (!reload)
        s_let = true;
    else if (s_let)
        RestartConsole();
    if (!InputHeld(menu, 6) || !InputHeld(menu, 7))
        return;
    DWORD region;
    if (InputHeld(menu, 0xC) || InputHeld(menu, 0xD)) {
        CIntegerValue* value = SettingAs<CIntegerValue>(0x9A, CEnablePAL60Value_type);
        if (value)
            value->Set(InputHeld(menu, 0xC) ? 0x1117 : 0x1116);
        region = 0x1102;
    } else if (InputHeld(menu, 0xE)) {
        region = 0x1100;
    } else if (InputHeld(menu, 0xF)) {
        region = 0x1101;
    } else {
        return;
    }
    CIntegerValue* value = SettingAs<CIntegerValue>(0x8A, CAvRegionValue_type);
    if (value)
        value->Set(region);
}

extern "C" DWORD DisplayWidth()
{
    D3DDISPLAYMODE mode = {};
    D3DDevice_GetDisplayMode(&mode);
    return mode.Width;
}

extern "C" DWORD DisplayHeight()
{
    D3DDISPLAYMODE mode = {};
    D3DDevice_GetDisplayMode(&mode);
    return mode.Height;
}

extern "C" void __stdcall SetBrightness(float scale)
{
    D3DGAMMARAMP ramp;
    SetRamp(scale, &ramp);
    D3DDevice_SetGammaRamp(0, &ramp);
}

// The outline of the middle `percent` of the screen.
extern "C" void __stdcall DrawSafeArea(IDirect3DDevice8*, float percent, DWORD colour)
{
    const float width = static_cast<float>(DisplayWidth());
    const float height = static_cast<float>(DisplayHeight());
    const float left = (width - width * percent * 0.01f) * 0.5f;
    const float top = (height - height * percent * 0.01f) * 0.5f;
    DrawOutline(left, top, width - left, height - top, colour);
}

extern "C" HRESULT Initialise()
{
    XInitDevices(0, nullptr);
    XSetFileCacheSize(0x200000);
    HardDisk()->Map('C', kPartition1);
    HardDisk()->Map('Y', kPartition2);
    HardDisk()->Map('A', kDisc);
    DWORD flags = StartupFlags();

    // B: is the folder of themes, where every asset is: on the disc when started
    // from one, else on the console's C:. AssetPath picks the theme's file or
    // Default's. See "Themes" in README.md.
    HardDisk()->Map('B', LaunchedFromDisc() ? kDiscThemes : kDiskThemes);

    AsSavedSettings(g_settings)->Load();
    ProgramsDriveStart();
    ThemeColoursLoad();
    g_controlContext = LoadStrings(g_settings);
    if (g_controlContext == INVALID_HANDLE_VALUE) {
        flags |= kChooseLanguage;
        g_controlContext = LoadStrings(L"English");
        if (g_controlContext == INVALID_HANDLE_VALUE)
            return E_FAIL;
    }

    ResetDisplay(640, 480, 0);
    CreateSoundDevice();
    reinterpret_cast<CSoundBank*>(g_sounds)->Load(g_directSound);
    MusicStart(g_directSound);
    const wchar_t* unitName = LocalisedString(0x125C);
    for (int i = 0; i < kMemoryUnits; ++i)
        MemoryUnits()[i].SetPosition(unitName, i / 2, i % 2);
    g_insertedUnits = XGetDevices(XDEVICE_TYPE_MEMORY_UNIT);
    for (int i = 0; i < kMemoryUnits; ++i) {
        if (g_insertedUnits & g_unitBits[i])
            MemoryUnits()[i].Mount(0);
    }
    g_config.CheckKeyAndReload();
    NetworkStart();
    XONLINE_STARTUP_PARAMS online = {};
    if (XOnlineStartup(&online) >= 0)
        g_onlineStarted = TRUE;
    g_linkStatus = XNetGetEthernetLinkStatus();
    memset(g_startupBytes, 0, sizeof(g_startupBytes));

    RegisterAll();
    const HRESULT hr = CreateMainControls();
    if (hr < 0)
        return hr;
    g_menuSystem->m_unknown04 = reinterpret_cast<DWORD>(g_programList);
    g_menuSystem->SetScreen(reinterpret_cast<CMenuScreen*>(g_programList));
    StartupStep(0, reinterpret_cast<void*>(flags));
    return S_OK;
}

extern "C" void DimWhenIdle()
{
    if (!g_timing) {
        g_timing = true;
        g_usedAt = GetTickCount();
    }
    if (!g_menuSystem->m_idle) {
        g_usedAt = GetTickCount();
        if (g_dimmed) {
            g_dimmed = FALSE;
            SetBrightness(0.9f);
        }
    }
    // With the screensaver on there is nothing to dim for.
    if (!ScreensaverEnabled() && GetTickCount() - g_usedAt > kDimAfter && !g_dimmed) {
        g_dimmed = TRUE;
        SetBrightness(0.15f);
    }
}

// Returns only if the launcher could not start.
int main()
{
    DWORD measured = 0;
    if (Initialise() < 0)
        return 0;
    SetAddressing(D3DTADDRESS_CLAMP);
    const DWORD started = GetTickCount();
    bool wasProblem = false;
    for (;;) {
        PollPads();
        NetworkUpdate();
        void* surface = g_frame.Begin();
        if (surface) {
            const DWORD now = GetTickCount();
            const int which = g_menuSystem->Query5() == 1 ? 0 : 1;
            g_frames[which][now / ThemeFrameTime() % g_frameCount[which]]->Draw(surface);
            DrawAnimation(surface);
            if (static_cast<int>(now - measured) > static_cast<int>(kFreeSpaceEvery)) {
                measured = now;
                UpdateFreeSpace();
            }
            UpdateMemoryUnits();
            CheckButtonCombinations();
            DimWhenIdle();
            ScreensaverUpdate(now, g_menuSystem->m_popup != nullptr);
            SystemInfoUpdate(now);
            PollTitleScanner();
            UpdateAddressText();
            g_menuSystem->HandleInput(reinterpret_cast<void*>(GetTickCount()), 0);
            RunTasks(&g_buttonHints, g_menuSystem);
            g_menuSystem->Draw(surface);
            if (g_menuSystem->Query3())
                g_otherOverlay->Draw(surface);
            if (g_menuSystem->Query4())
                g_overlay->Draw(surface);
            DrawThemePreview(surface);
            DrawTasks(&g_buttonHints, surface);
            g_headingText->Draw(surface);
            if (g_menuSystem->m_titleStale)
                g_titleText->SetText(g_menuSystem->Title(), FALSE);
            g_titleText->Draw(surface);
            g_addressText->Draw(surface);
            g_versionText->Draw(surface);
            g_freeSpaceText->Draw(surface);
            const bool problem = ThemeProblem() && now - started < kProblemShown;
            if (problem) {
                g_helpText->SetColour(ThemeHelpColour(colour::kErrorText));
                g_helpText->SetText(ThemeProblem(), FALSE);
                wasProblem = true;
            } else if (wasProblem) {
                wasProblem = false;
                g_menuSystem->m_helpStale = true;
            }
            if (!problem && g_menuSystem->m_helpStale) {
                g_helpText->SetColour(ThemeHelpColour(g_menuSystem->m_helpColour));
                g_menuSystem->m_helpStale = false;
                g_helpText->SetText(g_menuSystem->m_help, g_menuSystem->m_helpFlag);
            }
            g_helpText->Draw(surface);
            if (ScreensaverShowing())
                ScreensaverDraw();
        }
        g_frame.End();
        SetAddressing(D3DTADDRESS_WRAP);
        if (SavedBlock()->hdtvSafeArea && !ScreensaverShowing())
            DrawSafeArea(g_device, 90.0f, ThemeSafeAreaColour(colour::kSafeAreaHdtv));
        if (SavedBlock()->safeArea && !ScreensaverShowing())
            DrawSafeArea(g_device, 85.0f, ThemeSafeAreaColour(colour::kSafeArea));
        D3DDevice_Swap(0);
    }
}

// Formats a string from the table into `to`.
extern "C" void FormatString(XsString* to, DWORD id, ...)
{
    wchar_t text[0x1000];
    va_list arguments;
    va_start(arguments, id);
    _vsnwprintf(text, 0x1000, LocalisedString(id), arguments);
    va_end(arguments);
    StringAssign(to, Terminated(text, 0x1000));
}
