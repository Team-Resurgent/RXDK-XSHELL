// The settings shown in the menus. Each is named by a number, shows its value
// as text and makes the pop-up that changes it. Written from the console's
// binary; method names are descriptions.
//
// As in menu.h, virtual methods are declared only to make calls through the
// original tables; their bodies are the non-virtual ...Body methods.
#pragma once

#include "menu.h"
#include "typeinfo.h"

class CValueItem {
public:
    virtual const wchar_t* Title();                         // 0
    virtual void ShowHelp();                                // 1
    virtual const wchar_t* Caption();                       // 2
    virtual bool Format(wchar_t* text, DWORD* count);       // 3
    virtual bool SetText(const wchar_t* text);              // 4
    virtual DWORD State();                                  // 5  bit 0: locked
    virtual bool CheckText(const wchar_t* text, int flag);  // 6
    virtual bool Reset();                                   // 7  to the factory value
    virtual CPopupHandler* Handler();                       // 8

    CValueItem* Construct();
    void Register(DWORD id, DWORD title, DWORD caption, DWORD help);
    const wchar_t* TitleBody();
    void ShowHelpBody();
    const wchar_t* CaptionBody();
    bool CheckTextBody(const wchar_t* text, int flag);
    bool ResetBody();

    // Listeners are told when the value changes.
    bool AddListener(void* listener);
    bool RemoveListener(void* listener);
    void SetTitle(DWORD title);
    void NotifyChanged();
    void NotifyState();

    DWORD m_allocator;  // 04  the listeners are a std::vector
    void** m_begin;     // 08
    void** m_end;       // 0c
    void** m_capacity;  // 10
    DWORD m_id;         // 14
    DWORD m_titleId;    // 18
    DWORD m_captionId;  // 1c
    DWORD m_helpId;     // 20
};

static_assert(sizeof(CValueItem) == 0x24);

// A setting that A changes in place instead of through a pop-up.
class CToggleableValue {
public:
    virtual void Toggle(int button);  // 0
};

extern "C" CValueItem* __stdcall FindSetting(void* id);

// Asked before a value is taken. `final` is false while it is being typed.
typedef bool(__stdcall* NumberCheck)(DWORD value, int final);

// A number typed on the keyboard.
class CIntegerValue : public CValueItem {
public:
    virtual DWORD Value();           // 9
    virtual bool Set(DWORD value);   // 10

    CIntegerValue* Construct(DWORD value, int isSigned, int isHex, DWORD title, DWORD caption);
    void Destruct();

    const wchar_t* CaptionBody();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    bool CheckTextBody(const wchar_t* text, int flag);
    bool ResetBody();
    CPopupHandler* HandlerBody();
    DWORD ValueBody();
    bool SetBody(DWORD value);

    bool Parse(const wchar_t* text, DWORD* value, bool final);
    // Why a number was refused, in the help line.
    void SayTooLarge();
    void SayTooSmall();

    bool m_ownCaption;      // 24
    XsString m_caption;     // 28
    NumberCheck m_check;    // 44
    DWORD m_value;          // 48
    bool m_signed;          // 4c
    bool m_hex;             // 4d
    DWORD m_minimum;        // 50
    DWORD m_maximum;        // 54
};

static_assert(sizeof(CIntegerValue) == 0x58);

// Asked before a line of text is taken. `final` is false while it is being typed.
typedef bool(__stdcall* TextCheck)(const wchar_t* text, int final);

// A line of text typed on the keyboard.
class CStringValue : public CValueItem {
public:
    CStringValue* Construct(const wchar_t* text, DWORD title, DWORD caption, TextCheck check,
                            int shortKeys);

    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    bool CheckTextBody(const wchar_t* text, int flag);
    bool ResetBody();
    CPopupHandler* HandlerBody();

    TextCheck m_check;  // 24
    XsString m_text;    // 28
    bool m_shortKeys;   // 44
};

static_assert(sizeof(CStringValue) == 0x48);

// The date and time. How they are written comes from the string table.
class CDateTimeValue : public CValueItem {
public:
    CDateTimeValue* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);

    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t* text);
    DWORD StateBody();
    bool ResetBody();
    CPopupHandler* HandlerBody();

    bool GetTime(SYSTEMTIME* time);
    bool SetTime(const SYSTEMTIME* time);
    bool FormatTime(const SYSTEMTIME* time, wchar_t* text, DWORD* count, bool longForm);

    bool m_hour24;                  // 24
    bool m_dayFirst;                // 25
    const wchar_t* m_dateSeparator; // 28
    bool m_yearFirst;               // 2c
    const wchar_t* m_yearMark;      // 30
    const wchar_t* m_dayMark;       // 34
    bool m_known;                   // 38  cleared by resetting to the factory state
    void* m_control;                // 3c
};

static_assert(sizeof(CDateTimeValue) == 0x40);
