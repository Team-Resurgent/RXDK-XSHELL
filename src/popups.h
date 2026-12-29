// The message box that pop-ups are built on, and the progress bar. Written from
// the console's binary.
#pragma once

#include "dialogs.h"
#include "grid.h"

// A box with a heading and either a list or a grid of entries to choose from.
// As a pop-up it is seen through the handler 64 bytes into it.
class CModalMessageControl : public CCompositeControl {
public:
    // Told when the current entry changes; only the classes built on this one
    // that care have it.
    virtual void SelectionChanged();  // 22

    CModalMessageControl* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CModalMessageControl** created);
    // Finds the list or grid and the heading among the children just made.
    HRESULT Finish(void* context);
    bool SetHeading(const wchar_t* text);
    void SelectEntry(DWORD id);
    CCommonControl* Current();
    DWORD CurrentEntry();
    bool Move(int button);
    void SelectionChangedBody();

    CPopupHandler* Handler()
    {
        return reinterpret_cast<CPopupHandler*>(reinterpret_cast<BYTE*>(this) + 0x64);
    }
    void SetTables(void* const* control, void* const* handler)
    {
        *reinterpret_cast<void* const**>(this) = control;
        m_handlerTable = handler;
    }

    void* const* m_handlerTable;  // 64
    CCompositeControl* m_grid;    // 68
    CCompositeControl* m_list;    // 6c
    CTextControl* m_heading;      // 70
};

static_assert(sizeof(CModalMessageControl) == 0x74);

// The message box seen as a pop-up: `this` is 64 bytes into it.
class CModalMessageHandler {
public:
    bool HandleButtonBody(int button, int* result);
    int GetButtonHintBody(int kind);
    bool Slot3Body();
    bool Slot4Body();

    CModalMessageControl* Dialog()
    {
        return reinterpret_cast<CModalMessageControl*>(reinterpret_cast<BYTE*>(this) - 0x64);
    }
};

// A progress bar with three lines of text, and the thread that does the work.
class CProgressControl : public CCompositeControl {
public:
    typedef int(__stdcall* Work)(void* progress, void* context);

    CProgressControl* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CProgressControl** created);
    void Finish();
    bool Start(Work work, void* context, bool cancellable);
    void HandleInputBody(void* a, void* b);

    // The thread calls these; the text is put on screen at the next frame.
    void SetTitle(const wchar_t* text);
    void SetText(const wchar_t* text);
    void SetStatus(const wchar_t* text);

    bool Cancelled() const { return m_cancelled != 0; }
    CPopupHandler* Handler()
    {
        return reinterpret_cast<CPopupHandler*>(reinterpret_cast<BYTE*>(this) + 0x64);
    }

    void* const* m_handlerTable;    // 64
    int m_result;                   // 68  what the work returned
    int m_done;                     // 6c
    int m_cancellable;              // 70
    int m_cancelled;                // 74
    int m_titleStale;               // 78
    int m_textStale;                // 7c
    int m_statusStale;              // 80
    XsString m_title;               // 84
    XsString m_text;                // a0
    XsString m_status;              // bc
    CTextControl* m_titleControl;   // d8
    CTextControl* m_textControl;    // dc
    CTextControl* m_statusControl;  // e0
    HANDLE m_thread;                // e4
    void* m_context;                // e8
    Work m_work;                    // ec
    CRITICAL_SECTION m_lock;        // f0
};

static_assert(sizeof(CProgressControl) == 0x10C);

// The progress bar seen as a pop-up.
class CProgressHandler {
public:
    bool HandleButtonBody(int button, int* result);
    int GetButtonHintBody(int kind);
    void InputBody(void* a, void* b);

    CProgressControl* Progress()
    {
        return reinterpret_cast<CProgressControl*>(reinterpret_cast<BYTE*>(this) - 0x64);
    }
};

// What a pop-up does when its class says nothing else.
class CDefaultPopupHandler {
public:
    void* DeletingDestructor(unsigned flags);
    bool Slot3Body();
    bool Slot4Body();
    int Slot5Body();
    void RefreshBody();
    void Slot7Body(void* a, void* b);
    void Slot8Body(void* a, void* b);

    void* const* m_table;
};

extern "C" bool __stdcall RegisterControlType(const void* type);

// Tells the menu system how to make a kind of control named in a description.
template <class Create> HRESULT RegisterControl(DWORD id, Create create)
{
    struct {
        DWORD unknown;
        DWORD type;
        Create create;
    } const type = {0, id, create};
    return RegisterControlType(&type) ? S_OK : E_FAIL;
}
