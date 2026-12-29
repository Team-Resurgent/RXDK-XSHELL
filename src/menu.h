// XShell's menu system, its standard menu screen and sub-menu entries, written
// from the console's binary. Names are descriptions, not Microsoft's.
//
// Virtual methods are declared only to make calls through the original tables;
// their bodies are the non-virtual methods tagged with addresses.
#pragma once
#include <new>
#include <stdlib.h>
#include <wchar.h>

#include "controls.h"
#include "typeinfo.h"

class CMenuScreen;

// The list that describes one control to CreateControl.
struct ControlDescription {
    ControlParams params;
    void* childrenA;   // 20  passed to CreateChildren
    void* childrenB;   // 24
    void* data;        // 28  depends on the kind of control
    DWORD dataSize;    // 2c
};

// What a pop-up put on top of a screen answers to. Its class is not yet known.
class CPopupHandler {
public:
    virtual void* Destroy(unsigned flags);                 // 0
    virtual bool HandleButton(int button, int* result);    // 1
    virtual int GetButtonHint(int kind);                   // 2
    virtual bool Slot3();
    virtual bool Slot4();
    virtual int Slot5();
    virtual void Refresh();                                // 6
};

typedef void(__stdcall* PopupCallback)(int result, void* context);

struct Popup {
    PopupCallback callback;
    void* context;
    CPopupHandler* handler;
    CCommonControl* control;  // the handler again, as the control it draws
    Popup* next;              // the pop-up underneath
    bool ownsHandler;
};

struct PadState {
    DWORD unknown00;
    WORD buttons;
    BYTE analog[8];
    SHORT leftX, leftY, rightX, rightY;
};

// Held state of 28 inputs: 0-7 analog buttons, 8-11 digital, 12-19 left stick
// or D-pad directions, 20-27 right stick directions.
enum { kInputs = 28, kNoInput = 28 };

// The standard library's wstring, handled by the original code.
struct XsString {
    DWORD allocator;
    union {
        wchar_t buffer[8];
        wchar_t* pointer;
    };
    DWORD length;
    DWORD capacity;

    const wchar_t* Text() const { return capacity >= 8 ? pointer : buffer; }
};

class CMenuSystem {
public:
    virtual bool HandlePads(const PadState* const* pads);   // 0
    virtual int GetButtonHint(int kind);                    // 1
    virtual bool HandleButton(int button);                  // 2
    virtual void Draw(void* context);                       // 3
    virtual void HandleInput(void* a, DWORD b);             // 4
    virtual bool Back();                                    // 5
    virtual bool SetScreen(CMenuScreen* screen);            // 6

    CMenuSystem* Construct(LONG width, LONG height);
    bool HandlePadsBody(const PadState* const* pads);
    int GetButtonHintBody(int kind);
    bool HandleButtonBody(int button);
    void DrawBody(void* context);
    void HandleInputBody(void* a, DWORD b);
    bool BackBody();
    bool SetScreenBody(CMenuScreen* screen);

    bool ShowPopup(CPopupHandler* handler, void* context, PopupCallback callback,
                   bool owns);
    void DismissPopup(int result);
    void DismissAllPopups();
    bool Query3();
    bool Query4();
    int Query5();
    const wchar_t* Title();
    void SetHelpText(const wchar_t* text, BYTE flag, DWORD colour);
    void SetHelpTextNarrow(const char* text, BYTE flag, DWORD colour);
    static int __stdcall NextRepeat(int now, unsigned count);

    DWORD m_unknown04;        // 004
    CMenuScreen* m_screen;    // 008
    LONG m_width, m_height;   // 00c
    Popup* m_popup;           // 014  the top one
    bool m_held[kInputs];     // 018
    int m_repeatInput;        // 034
    unsigned m_repeatCount;   // 038
    int m_nextRepeat;         // 03c  tick count
    BYTE m_analogThreshold;   // 040
    WORD m_stickThreshold;    // 042
    bool m_idle;              // 044  nothing held
    bool m_titleStale;        // 045
    wchar_t m_help[0x105];    // 046
    BYTE m_helpFlag;          // 250
    bool m_helpStale;         // 251
    DWORD m_helpColour;       // 254
};

// An entry in a menu; a second base of the control that shows it.
class CMenuItem {
public:
    virtual void SetScreen(CMenuScreen* screen);   // 0
    virtual bool HandleButton(int button);         // 1
    virtual int GetButtonHint(int kind);           // 2
    virtual void Highlighted();                    // 3
    void HighlightedBody();
};

class CMenuScreen {
public:
    virtual bool HandleButton(int button);                              // 0
    virtual int GetButtonHint(int kind);                                // 1
    virtual void Draw(void* context);                                   // 2
    virtual void HandleInput(void* a, DWORD b);                         // 3
    virtual HRESULT SetTitle(const wchar_t* title);                     // 4
    virtual const wchar_t* Title();                                     // 5
    virtual CMenuScreen* Parent();                                      // 6
    virtual void SetParent(CMenuScreen* parent);                        // 7
    virtual void OnEnter();                                             // 8
    virtual void OnLeave();                                             // 9
    virtual void Refresh();                                             // 10
    virtual void Slot11(void* a);                                       // 11
    virtual void OnPopupResult(int result, void* context);              // 12
    virtual bool Slot13();                                              // 13
    virtual bool Slot14();                                              // 14
    virtual int Slot15();                                               // 15

    // Shared by the screen classes.
    HRESULT SetTitleBody(const wchar_t* title);
    const wchar_t* TitleBody();
    CMenuScreen* ParentBody();
    void SetParentBody(CMenuScreen* parent);
    void OnEnterBody();
    void OnLeaveBody();
    void Slot11Body(void* a);
    void OnPopupResultBody(int result, void* context);
    int Slot15Body();

    wchar_t* m_title;       // 04
    CMenuScreen* m_parent;  // 08
};

// A screen whose content is one list of menu items.
class CStdMenuScreen : public CMenuScreen {
public:
    virtual void UpdateHighlight();                                     // 16
    virtual void* Destroy(unsigned flags);                              // 17
    virtual HRESULT Init(void* context, const ControlDescription* d);   // 18

    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CStdMenuScreen** created);
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    HRESULT InitBody(void* context, const ControlDescription* description);
    bool HandleButtonBody(int button);
    int GetButtonHintBody(int kind);
    void DrawBody(void* context);
    void HandleInputBody(void* a, DWORD b);
    void RefreshBody();
    bool Slot13Body();
    bool Slot14Body();
    void UpdateHighlightBody();

    CCompositeControl* m_menu;  // 0c  the list
    CCompositeControl* m_root;  // 10  what is drawn; may be the list itself
};

// An entry that opens another screen.
class CSubMenuItemEntry : public CMenuItem {
public:
    void SetScreenBody(CMenuScreen* screen);
    bool HandleButtonBody(int button);
    int GetButtonHintBody(int kind);
    void HighlightedBody();

    CMenuScreen* m_target;
    DWORD m_helpId;
};

class CSubMenuItem : public CCompositeControl {
public:
    CSubMenuItem* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CSubMenuItem** created);

    CSubMenuItemEntry m_item;  // 64
};

static_assert(sizeof(ControlDescription) == 0x30);
static_assert(sizeof(Popup) == 0x18);
static_assert(offsetof(CMenuSystem, m_held) == 0x18);
static_assert(offsetof(CMenuSystem, m_help) == 0x46);
static_assert(offsetof(CMenuSystem, m_helpColour) == 0x254);
static_assert(sizeof(CStdMenuScreen) == 0x14);
static_assert(sizeof(CSubMenuItem) == 0x70);

// Still original code and data.
extern "C" CMenuSystem* g_menuSystem;
extern "C" char g_sounds[];

extern "C" void __thiscall PlaySelectSound(void* sounds);
extern "C" void __thiscall PlayBackSound(void* sounds);
extern "C" void __thiscall PlayMoveSound(void* sounds);
extern "C" void __thiscall PlayErrorSound(void* sounds);

// In list.cpp.
void* ListCurrent(CCompositeControl* list);
bool ListMoveUp(CCompositeControl* list);
bool ListMoveDown(CCompositeControl* list);
bool ListQuery(CCompositeControl* list);
bool ListSelect(CCompositeControl* list, DWORD id);

extern "C" HRESULT __stdcall CreateControl(void* context, const void* description,
                                            CCommonControl** created);
extern "C" HRESULT __stdcall CreateScreen(void* context, void* a, void* b,
                                           CMenuScreen** created);
extern "C" const wchar_t* __stdcall LookupString(void* table, DWORD id);
extern "C" const wchar_t* __stdcall LocalisedString(DWORD id);

// The original casts with Microsoft's run-time type information.
extern "C" void* DynamicCast(void* object, LONG offset, void* from, void* to,
                             BOOL reference);

// XShell allocates raw storage and constructs into it, and checks for null, so
// these are the forms of new that return it rather than throw.
inline void* xs_new(size_t size) { return ::operator new(size, std::nothrow); }
inline void xs_delete(void* memory) { ::operator delete(memory); }
inline void* xs_new_array(size_t size) { return ::operator new[](size, std::nothrow); }
inline void xs_delete_array(void* memory) { ::operator delete[](memory); }

// What a screen's table holds where its class has nothing of its own to do.
extern "C" void __thiscall ScreenClearHelp(void*);
extern "C" bool __thiscall ScreenNo13(void*);
extern "C" bool __thiscall ScreenNo14(void*);
