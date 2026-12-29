// Calls shared by the screens that put up pop-ups and start programs.
#pragma once

#include "menu.h"
#include "settings.h"
#include "descriptions.h"
#include "typeinfo.h"

// The saved settings.
extern "C" char g_settings[];

// What CreateControl needs to build a control after start-up.
extern "C" void* g_controlContext;

extern "C" void __stdcall LaunchTitle(const char* directory, const char* file,
                                       int flag);

// False if the box could not be made or the work could not be started.
extern "C" bool __thiscall ShowProgress(CMenuSystem* system, const void* description,
                                        const wchar_t* title, const wchar_t* a, const wchar_t* b,
                                        int flag, void* work, void* workContext,
                                        void* doneContext,
                                        PopupCallback done);
extern "C" bool __thiscall AskConfirm(CMenuSystem* system, const void* description,
                                      const wchar_t* text, void* context, int okResult,
                                      PopupCallback callback);
// The string is formatted with whatever follows. False if nothing was shown.
extern "C" bool ShowMessage(CMenuSystem* system, const void* description, DWORD stringId,
                            int context, int okResult, int callback,
                            ...);

// How a piece of text is written. Part of its control's description.
struct FontDescription {
    DWORD nameId;          // 00  the font file, in the string table
    DWORD trueType;        // 04  a byte
    DWORD sizeId;          // 08
    DWORD colour;          // 0c
    DWORD background;      // 10
    DWORD backgroundMode;  // 14
    DWORD style;           // 18
    DWORD alignment;       // 1c  as XFONT_SetTextAlignment takes
    DWORD antialias;       // 20
};

static_assert(sizeof(FontDescription) == 0x24);

class CTextControl : public CCommonControl {
public:
    // With `fit`, one line, shortened if it is a path too wide for the control.
    virtual void SetText(const wchar_t* text, DWORD fit);        // 14
    virtual HRESULT CopyText(wchar_t* text, DWORD count);        // 15
    virtual void SetColour(DWORD colour);                        // 16

    CTextControl* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CTextControl** created);
    HRESULT CreateChildrenBody(void* context, void* data, void* size);
    void UpdateScreenRectBody();
    void DrawBody(void* context);
    void SetTextBody(const wchar_t* text, DWORD fit);
    HRESULT CopyTextBody(wchar_t* text, DWORD count);
    void SetColourBody(DWORD colour);
    void Align();

    BYTE m_unused[0x10];     // 48  never touched
    bool m_fit;              // 58
    XsString m_string;       // 5c
    void* m_fontHandle;      // 78  an XFONT, shared through the font cache
    FontDescription m_font;  // 7c
    LONG m_textX, m_textY;   // a0
};

static_assert(sizeof(CTextControl) == 0xA8);

template <class T> inline T* ControlAs(void* control, char* type)
{
    return static_cast<T*>(DynamicCast(control, 0, CCommonControl_type, type, FALSE));
}

// Makes a control of class T from its description, as the control type table
// does. Not an overload of CreateControl, which makes whatever kind the
// description names: a typed description would pick this one instead.
template <class T>
HRESULT CreateOfClass(void* context, const ControlDescription* description, T** created)
{
    *created = nullptr;
    void* memory = xs_new(sizeof(T));
    T* control = memory ? static_cast<T*>(memory)->Construct() : nullptr;
    if (!control)
        return E_OUTOFMEMORY;
    HRESULT hr = control->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = control->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr))
        *created = control;
    else
        control->Destroy(1);
    return hr;
}
