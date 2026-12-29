// XShell's plain variables. The address after each is where the console's binary kept it.
#include "variables.h"


extern "C" {
void* g_encryptedSumSetting;
void* g_userSumSetting;
void* g_factorySumSetting;
void* g_eepromSumSetting;
CCertTools* g_certTools;
XONLINE_USER g_logonUsers[XONLINE_MAX_LOGON_USERS];
CValueItem* g_networkSettings[20];
NetConfigStatus g_configStatus;
bool g_haveConfigStatus;
bool g_haveDebugAddress;
DWORD g_lastLinkStatus;
D3DXIMAGE_INFO g_titleIconFrameInfo;
D3DXIMAGE_INFO g_saveIconSelectedInfo;
D3DXIMAGE_INFO g_saveIconInfo;
IDirect3DTexture8* g_saveIcon;
IDirect3DTexture8* g_saveIconSelected;
IDirect3DTexture8* g_titleIconFrame;
bool g_randomSeeded;
XONLINETASK_HANDLE g_logonTask;
HANDLE g_logonEvent;
wchar_t g_clusterName[324];
CTextControl* g_versionText;
CTextControl* g_addressText;
CTextControl* g_helpText;
CTextControl* g_freeSpaceText;
CTextControl* g_titleText;
CTextControl* g_headingText;
CCommonControl* g_otherOverlay;
CCommonControl* g_overlay;
CCommonControl* g_otherBackground;
CCommonControl* g_background;
BYTE g_startupBytes[5];
DWORD g_insertedUnits;
IDirect3DDevice8* g_device;
IDirectSound* g_directSound;
BOOL g_onlineStarted;
BOOL g_dimmed;
DWORD g_linkStatus;
HANDLE g_pads[4];
XINPUT_STATE g_padStates[4];
const PadState* g_padPointers[4];
DWORD g_unitsChanged = 1;
bool g_languageTried;
bool g_debugAddress;
DWORD g_fragmentNumber;
}
