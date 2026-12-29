// XShell's plain variables. The console's binary kept them among its data; they are defined
// here now (variables.cpp). All but g_unitsChanged start as zero.
#pragma once

#include <xtl.h>

#include <d3dx8.h>
#include <xonline.h>

class CCertTools;
class CCommonControl;
class CTextControl;
class CValueItem;
struct PadState;

// What XNetGetConfigStatus fills in. Not in the public headers.
#pragma pack(push, 2)
struct NetConfigStatus {
    DWORD flags;
    DWORD ip;
    DWORD subnetMask;
    DWORD gateway;
    BYTE unknown10[0xC];
    DWORD dns1;
    DWORD dns2;
    BYTE unknown24[0x16];
};
#pragma pack(pop)

extern "C" {
extern void* g_encryptedSumSetting;
extern void* g_userSumSetting;
extern void* g_factorySumSetting;
extern void* g_eepromSumSetting;
extern CCertTools* g_certTools;
extern XONLINE_USER g_logonUsers[XONLINE_MAX_LOGON_USERS];
extern CValueItem* g_networkSettings[20];  // The debug network's six, then the game network's.
// What the console got from its automatic configuration.
extern NetConfigStatus g_configStatus;
extern bool g_haveConfigStatus;
extern bool g_haveDebugAddress;
extern DWORD g_lastLinkStatus;
// What D3DX said about each of the program list's icons.
extern D3DXIMAGE_INFO g_titleIconFrameInfo;
extern D3DXIMAGE_INFO g_saveIconSelectedInfo;
extern D3DXIMAGE_INFO g_saveIconInfo;
// Device textures made at start-up: the save icon, plain and highlighted, and the
// frame round a title's.
extern IDirect3DTexture8* g_saveIcon;
extern IDirect3DTexture8* g_saveIconSelected;
extern IDirect3DTexture8* g_titleIconFrame;
extern bool g_randomSeeded;
extern XONLINETASK_HANDLE g_logonTask;
extern HANDLE g_logonEvent;
extern wchar_t g_clusterName[324];
extern CTextControl* g_versionText;
extern CTextControl* g_addressText;
extern CTextControl* g_helpText;
extern CTextControl* g_freeSpaceText;
extern CTextControl* g_titleText;
extern CTextControl* g_headingText;
extern CCommonControl* g_otherOverlay;
extern CCommonControl* g_overlay;
extern CCommonControl* g_otherBackground;
extern CCommonControl* g_background;
extern BYTE g_startupBytes[5];
extern DWORD g_insertedUnits;
extern IDirect3DDevice8* g_device;
extern IDirectSound* g_directSound;
extern BOOL g_onlineStarted;
extern BOOL g_dimmed;
extern DWORD g_linkStatus;
extern HANDLE g_pads[4];
extern XINPUT_STATE g_padStates[4];
extern const PadState* g_padPointers[4];
extern DWORD g_unitsChanged;
extern bool g_languageTried;
extern bool g_debugAddress;
extern DWORD g_fragmentNumber;
}
