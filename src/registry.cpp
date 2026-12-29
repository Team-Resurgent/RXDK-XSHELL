// The kinds of control and screen a description can name, and what start-up
// registers for them. Written from the console's binary.
#include <xtl.h>

#include "controls.h"
#include "creators.h"
#include "dialogs.h"
#include "frame.h"
#include "grid.h"
#include "images.h"
#include "list.h"
#include "menu.h"
#include "variables.h"
#include "vtables.h"

namespace {

typedef HRESULT(__stdcall* ControlCreate)(void* context, const void* description,
                                           CCommonControl** created);
typedef HRESULT(__stdcall* ScreenCreate)(void* context, void* description,
                                          CMenuScreen** created);

struct ControlKind {
    DWORD group;  // matches the description's first word
    DWORD type;   // and its third
    ControlCreate create;
};

struct ScreenKind {
    DWORD type;
    ScreenCreate create;
};

struct BuiltInKind {
    DWORD group;
    ControlCreate create;
};

// The console keeps these in C++ library containers. It registers 7 control and
// 11 screen kinds.
const int kMost = 32;
ControlKind s_controls[kMost];
ScreenKind s_screens[kMost];
int s_controlCount;
int s_screenCount;

}  // namespace

// How each kind the description's first word can name is made.
extern "C" HRESULT __stdcall CreateComposite(void* context, const ControlDescription* description,
                                              CCompositeControl** created);
SEEN(CreateComposite);
SEEN(CTextControl::Create);
SEEN(CListControl::Create);
SEEN(CBitmapControl::Create);
SEEN(CTitleImageControl::Create);
SEEN(CTextureImageControl::Create);
SEEN(CFrameControl::Create);
SEEN(CGridControl::Create);
#define BUILT_IN(group, function) {group, reinterpret_cast<ControlCreate>(SLOT(function))}
static const BuiltInKind g_builtInControls[8] = {
    BUILT_IN(0, CreateComposite),  // composite
    BUILT_IN(1, CTextControl::Create),  // text
    BUILT_IN(2, CListControl::Create),  // list
    BUILT_IN(3, CBitmapControl::Create),  // picture from a file
    BUILT_IN(4, CTitleImageControl::Create),  // a title's picture
    BUILT_IN(5, CTextureImageControl::Create),  // picture from a texture
    BUILT_IN(6, CFrameControl::Create),  // frame
    BUILT_IN(7, CGridControl::Create),  // grid
};

// Registering a kind again replaces how it is made.
extern "C" bool __stdcall RegisterControlType(const void* type);
extern "C" bool __stdcall RegisterControlType(const void* type)
{
    const ControlKind& kind = *static_cast<const ControlKind*>(type);
    for (int i = 0; i < s_controlCount; ++i) {
        if (s_controls[i].group == kind.group && s_controls[i].type == kind.type) {
            s_controls[i].create = kind.create;
            return true;
        }
    }
    if (s_controlCount == kMost)
        return false;
    s_controls[s_controlCount++] = kind;
    return true;
}

extern "C" HRESULT __stdcall CreateControl(void* context, const void* description,
                                            CCommonControl** created);
extern "C" HRESULT __stdcall CreateControl(void* context, const void* description,
                                            CCommonControl** created)
{
    *created = nullptr;
    const DWORD* words = static_cast<const DWORD*>(description);
    if (words[2]) {
        for (int i = 0; i < s_controlCount; ++i) {
            if (s_controls[i].group == words[0] && s_controls[i].type == words[2])
                return s_controls[i].create(context, description, created);
        }
    }
    for (const BuiltInKind& kind : g_builtInControls) {
        if (kind.group == words[0])
            return kind.create(context, description, created);
    }
    return E_INVALIDARG;
}

extern "C" HRESULT __stdcall RegisterScreenType(const void* type);
extern "C" HRESULT __stdcall RegisterScreenType(const void* type)
{
    const ScreenKind& kind = *static_cast<const ScreenKind*>(type);
    if (!kind.type || s_screenCount == kMost)
        return E_INVALIDARG;
    for (int i = 0; i < s_screenCount; ++i) {
        if (s_screens[i].type == kind.type)
            return E_INVALIDARG;
    }
    s_screens[s_screenCount++] = kind;
    return S_OK;
}

// Type 0 is the ordinary menu screen.
extern "C" HRESULT __stdcall CreateScreen(void* context, void* type, void* description,
                                           CMenuScreen** created);
extern "C" HRESULT __stdcall CreateScreen(void* context, void* type, void* description,
                                           CMenuScreen** created)
{
    *created = nullptr;
    if (!type) {
        return CStdMenuScreen::Create(context,
                                      static_cast<const ControlDescription*>(description),
                                      reinterpret_cast<CStdMenuScreen**>(created));
    }
    for (int i = 0; i < s_screenCount; ++i) {
        if (s_screens[i].type == reinterpret_cast<DWORD>(type))
            return s_screens[i].create(context, description, created);
    }
    return E_INVALIDARG;
}

// -- what start-up registers --------------------------------------------------

typedef const void* Creator;

static HRESULT Control(DWORD type, Creator create)
{
    const ControlKind kind = {0, type, reinterpret_cast<ControlCreate>(const_cast<void*>(create))};
    return RegisterControlType(&kind) ? S_OK : E_FAIL;
}

static HRESULT Screen(DWORD type, Creator create)
{
    const ScreenKind kind = {type, reinterpret_cast<ScreenCreate>(const_cast<void*>(create))};
    return RegisterScreenType(&kind);
}

#define REGISTER(name, call) \
    extern "C" HRESULT name() { return call; }

REGISTER(RegisterSubMenuEntry, Control(0x66, SLOT(CSubMenuItem::Create)))
REGISTER(RegisterQosTestControl, Control(0x73, kQosTest))
REGISTER(RegisterValueEntry, Control(0x67, kValueEntry))
REGISTER(RegisterToggleEntry, Control(0x68, kToggleEntry))
REGISTER(RegisterUnitChooser, Control(0x6f, kUnitChooser))
REGISTER(RegisterUnitActions, Control(0x70, kUnitActions))
REGISTER(RegisterUtilityPartitionChooser, Control(0x74, kUtilityPartitionChooser))
REGISTER(RegisterSavedGameTitleChooser, Control(0x76, kSavedGameTitleChooser))
REGISTER(RegisterValueScreen, Screen(1, kValueScreen))
REGISTER(RegisterMemoryUnitScreen, Screen(6, kMemoryUnitScreen))
REGISTER(RegisterWipeConfirmation, Screen(0xb, kWipeConfirmation))
REGISTER(RegisterRestoreConfirmation, Screen(0xa, kRestoreConfirmation))

// The certification screen's settings are made with it.
extern "C" void CreateChecksumSettings();

extern "C" HRESULT RegisterCertToolsScreen()
{
    CreateChecksumSettings();
    return Screen(0xc, kCertToolsScreen);
}
