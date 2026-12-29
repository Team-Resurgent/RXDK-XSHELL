// The list, date and time, and passcode pop-ups. Written from the console's
// binary.
#include "value_popups.h"
#include "list.h"
#include "tables.h"
#include "vtables.h"
#include "typeinfo.h"
#include <xsystem.h>
#include "theme_colours.h"

// The symbols the passcode pad shows, one for each button.

extern "C" void __thiscall PlaySortSound(void* sounds);

namespace {

const int kAccepted = 0xBB9;
const int kCancelled = 0xBBA;

// What all three Creates do before their own Finish.
template <class Control>
HRESULT Make(void* context, const ControlDescription* description, Control*& control)
{
    if (description->dataSize)
        return E_INVALIDARG;
    void* memory = xs_new(sizeof(Control));
    control = memory ? static_cast<Control*>(memory)->Construct() : nullptr;
    if (!control)
        return E_OUTOFMEMORY;
    HRESULT hr = control->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = control->CreateChildren(context, description->childrenA, description->childrenB);
    return hr;
}

template <class Control>
HRESULT Finished(HRESULT hr, Control* control, Control** created)
{
    if (SUCCEEDED(hr))
        *created = control;
    else if (control)
        control->Destroy(1);
    return hr;
}

void ShowSettingHelp(CValueItem* setting)
{
    g_menuSystem->SetHelpText(setting ? setting->Caption() : nullptr, 0, colour::kText);
}

bool IsLeapYear(WORD year)
{
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

}  // namespace

// -- the list of choices

CEnumEditControl* CEnumEditControl::Construct()
{
    CCompositeControl::Construct();
    m_changed = 0;
    m_setting = nullptr;
    m_list = nullptr;
    m_heading = nullptr;
    *reinterpret_cast<void* const**>(this) = CEnumEditControl_vtable;
    m_handlerTable = CEnumEditHandler_vtable;
    m_listenerTable = CEnumListener_vtable;
    return this;
}

void CEnumEditControl::Destruct()
{
    m_handlerTable = CPopupHandler_vtable;
    CCompositeControl::Destruct();
}

void* CEnumEditControl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT __stdcall CEnumEditControl::Create(void* context, const ControlDescription* description,
                                            CEnumEditControl** created)
{
    *created = nullptr;
    CEnumEditControl* control = nullptr;
    HRESULT hr = Make(context, description, control);
    if (SUCCEEDED(hr))
        hr = control->Finish(context);
    return Finished(hr, control, created);
}

HRESULT CEnumEditControl::Finish(void*)
{
    m_list = ControlAs<CCompositeControl>(FindChild(1, 0xFFFFFFFF), CListControl_type);
    m_heading = ControlAs<CTextControl>(FindChild(2, 0xFFFFFFFF), CTextControl_type);
    return m_list && m_heading ? S_OK : E_FAIL;
}

bool CEnumEditControl::Attach(CChoiceValue* setting)
{
    if (!m_list)
        return false;
    if (m_setting && m_setting != setting) {
        m_setting->RemoveListener(&m_listenerTable);
        m_setting = nullptr;
    }
    m_setting = setting;
    if (setting) {
        wchar_t text[0x400];
        DWORD count = 0x400;
        if (!setting->Format(text, &count)) {
            m_setting = nullptr;
            return false;
        }
        ListSelect(m_list, setting->Get());
        if (m_heading)
            m_heading->SetText(text, 0);
        m_setting->AddListener(&m_listenerTable);
    }
    return true;
}

void CEnumEditControl::HandleInputBody(void*, void*)
{
    if (InterlockedExchange(&m_changed, 0) && m_setting && m_list) {
        wchar_t text[0x400];
        DWORD count = 0x400;
        if (m_setting->Format(text, &count)) {
            ListSelect(m_list, m_setting->Get());
            if (m_heading)
                m_heading->SetText(text, 0);
        }
    }
}

void CEnumListener::ChangedBody(void*) { m_changed = 1; }
void CEnumListener::OtherChangedBody(void*) { m_changed = 1; }
void CEnumListener::IgnoredBody(void*) {}

bool CEnumEditHandler::HandleButtonBody(int button, int* result)
{
    *result = 0;
    CEnumEditControl* control = Control();
    switch (button) {
    case 0:
    case 10: {
        CCommonControl* item = static_cast<CCommonControl*>(ListCurrent(control->m_list));
        if (item && control->m_setting && control->m_setting->Set(item->m_id)) {
            control->Attach(nullptr);
            PlaySelectSound(g_sounds);
            *result = kAccepted;
        } else {
            PlayErrorSound(g_sounds);
        }
        return true;
    }
    case 1:
    case 11:
        control->Attach(nullptr);
        *result = kCancelled;
        PlayBackSound(g_sounds);
        return true;
    case 12:
    case 16:
    case 17:
        if (control->m_list && ListMoveUp(control->m_list))
            PlayMoveSound(g_sounds);
        return true;
    case 13:
    case 18:
    case 19:
        if (control->m_list && ListMoveDown(control->m_list))
            PlayMoveSound(g_sounds);
        return true;
    default:
        return false;
    }
}

int CEnumEditHandler::GetButtonHintBody(int kind)
{
    return kind == 0 ? 0x44 : kind == 1 ? 0x42 : 0;
}

bool CEnumEditHandler::Slot3Body()
{
    CCompositeControl* list = Control()->m_list;
    return list && ListQuery(list);
}

bool CEnumEditHandler::Slot4Body()
{
    CCompositeControl* list = Control()->m_list;
    return list && static_cast<CListControl*>(list)->HasMoreBelow();
}

void CEnumEditHandler::RefreshBody() { ShowSettingHelp(Control()->m_setting); }

// -- the date and time

CDateTimeControl* CDateTimeControl::Construct()
{
    CCompositeControl::Construct();
    m_handlerTable = CPopupHandler_vtable;
    m_setting = nullptr;
    m_hour = nullptr;
    m_minute = nullptr;
    m_meridiem = nullptr;
    m_first = nullptr;
    m_second = nullptr;
    m_year = nullptr;
    m_preview = nullptr;
    m_grid = nullptr;
    m_swapped = false;
    m_dayFirst = false;
    *reinterpret_cast<void* const**>(this) = CDateTimeControl_vtable;
    m_handlerTable = CDateTimeHandler_vtable;
    m_known = true;
    return this;
}

void CDateTimeControl::Destruct()
{
    m_handlerTable = CPopupHandler_vtable;
    CCompositeControl::Destruct();
}

void* CDateTimeControl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT __stdcall CDateTimeControl::Create(void* context, const ControlDescription* description,
                                            CDateTimeControl** created)
{
    *created = nullptr;
    CDateTimeControl* control = nullptr;
    HRESULT hr = Make(context, description, control);
    if (SUCCEEDED(hr))
        hr = control->Finish(context);
    return Finished(hr, control, created);
}

HRESULT CDateTimeControl::Finish(void*)
{
    m_grid = ControlAs<CCompositeControl>(FindChild(0x64, 0xFFFFFFFF), CGridControl_type);
    if (!m_grid)
        return E_INVALIDARG;
    m_hour = Box(0xC6C);
    m_minute = Box(0xC6D);
    m_meridiem = Box(0xC6E);
    m_first = Box(0xC70);
    m_second = Box(0xC6F);
    m_year = Box(0xC71);
    m_preview = ControlAs<CTextControl>(FindChild(0x65, 0xFFFFFFFF), CTextControl_type);
    m_dayFirst = *LocalisedString(0xC81) == L'Y';
    if (!m_hour || !m_minute || !m_meridiem || !m_first || !m_second || !m_year || !m_preview)
        return E_INVALIDARG;
    GridSelect(m_grid, 0xBB9);
    return S_OK;
}

CTextControl* CDateTimeControl::Box(DWORD id)
{
    CCompositeControl* box =
        ControlAs<CCompositeControl>(m_grid->FindChild(id, 0xFFFFFFFF), CCompositeControl_type);
    return box ? ControlAs<CTextControl>(box->FindChild(1, 0xFFFFFFFF), CTextControl_type)
               : nullptr;
}

bool CDateTimeControl::Attach(CDateTimeValue* setting)
{
    m_setting = setting;
    if (!setting)
        return false;
    if (setting->GetTime(&m_time)) {
        m_known = true;
    } else {
        memset(&m_time, 0, sizeof(m_time));
        m_time.wDay = 15;
        m_time.wMonth = 11;
        m_time.wYear = 2001;
        m_known = false;
    }
    return Update();
}

bool CDateTimeControl::Update()
{
    // Through a FILETIME and back, to get the day of the week.
    FILETIME file;
    SystemTimeToFileTime(&m_time, &file);
    FileTimeToSystemTime(&file, &m_time);

    wchar_t text[0x104];
    DWORD count = 0x104;
    if (m_setting->FormatTime(&m_time, text, &count, true))
        m_preview->SetText(text, 0);

    _swprintf(text, L"%d", m_time.wDay);
    (m_swapped ? m_first : m_second)->SetText(text, 0);
    _swprintf(text, L"%d", m_time.wMonth);
    (m_swapped ? m_second : m_first)->SetText(text, 0);
    _swprintf(text, L"%d", m_time.wYear);
    m_year->SetText(text, 0);

    int hour = m_time.wHour;
    const wchar_t* meridiem;
    if (hour >= 12) {
        meridiem = LocalisedString(0xC26);
        hour -= 12;
    } else {
        meridiem = LocalisedString(0xC27);
    }
    if (hour == 0)
        hour = 12;
    _swprintf(text, L"%d", hour);
    m_hour->SetText(text, 0);
    m_meridiem->SetText(meridiem, 0);
    _swprintf(text, L"%0.2d", m_time.wMinute);
    m_minute->SetText(text, 0);
    return true;
}

WORD __thiscall CDateTimeControl::DaysInMonth(void*, const SYSTEMTIME* time)
{
    switch (time->wMonth) {
    case 2:
        return IsLeapYear(time->wYear) ? 29 : 28;
    case 4:
    case 6:
    case 9:
    case 11:
        return 30;
    default:
        return 31;
    }
}

bool CDateTimeControl::Change(int delta)
{
    int column, row;
    const DWORD box = GridCurrent(m_grid, &column, &row)->m_id;
    int hour = m_time.wHour;
    bool afternoon = false;
    if (hour >= 12) {
        afternoon = true;
        hour -= 12;
    }

    // 0xC6F and 0xC70 are the month and the day, in either order.
    const bool isDay = box == (m_swapped ? 0xC70u : 0xC6Fu);
    switch (box) {
    case 0xC6C:
        hour += delta;
        if (hour == -1)
            hour = 11;
        else if (hour == 12)
            hour = 0;
        break;
    case 0xC6D: {
        int minute = m_time.wMinute + delta;
        if (minute == -1)
            minute = 59;
        else if (minute == 60)
            minute = 0;
        m_time.wMinute = static_cast<WORD>(minute);
        break;
    }
    case 0xC6E:
        afternoon = !afternoon;
        break;
    case 0xC6F:
    case 0xC70: {
        if (isDay) {
            const int days = DaysInMonth(this, &m_time);
            int day = m_time.wDay + delta;
            if (day == 0)
                day = days;
            else if (day > days)
                day = 1;
            m_time.wDay = static_cast<WORD>(day);
        } else {
            int month = m_time.wMonth + delta;
            if (month == 0)
                month = 12;
            else if (month == 13)
                month = 1;
            m_time.wMonth = static_cast<WORD>(month);
            const WORD days = DaysInMonth(this, &m_time);
            if (days < m_time.wDay)
                m_time.wDay = days;
        }
        break;
    }
    case 0xC71:
        m_time.wYear = static_cast<WORD>(m_time.wYear + delta);
        if (m_time.wYear < 2001) {
            m_time.wYear = 2001;
            return false;
        }
        if (m_time.wYear > 2099) {
            m_time.wYear = 2099;
            return false;
        }
        break;
    default:
        return false;
    }
    m_time.wHour = static_cast<WORD>(afternoon ? hour + 12 : hour);
    Update();
    return true;
}

bool CDateTimeHandler::HandleButtonBody(int button, int* result)
{
    *result = 0;
    CDateTimeControl* control = Control();
    switch (button) {
    case 0:
    case 10:
        *result = kAccepted;
        control->m_setting->SetTime(&control->m_time);
        control->m_setting = nullptr;
        PlaySelectSound(g_sounds);
        return true;
    case 1:
    case 11:
        if (control->m_known) {
            *result = kCancelled;
            control->m_setting = nullptr;
            PlayBackSound(g_sounds);
        } else {
            PlayErrorSound(g_sounds);
        }
        return true;
    case 12:
    case 13:
        if (control->Change(button == 12 ? 1 : -1))
            PlaySortSound(g_sounds);
        return true;
    case 14:
    case 15:
        GridStep(control->m_grid, button == 14 ? 1 : -1, 0);
        PlayMoveSound(g_sounds);
        return true;
    default:
        return false;
    }
}

int CDateTimeHandler::GetButtonHintBody(int kind)
{
    if (kind == 0)
        return 0x44;
    return Control()->m_known && kind == 1 ? 0x42 : 0;
}

void CDateTimeHandler::RefreshBody() { ShowSettingHelp(Control()->m_setting); }

// -- the passcode pad

CPasscodeCtrl* CPasscodeCtrl::Construct()
{
    CCompositeControl::Construct();
    m_count = 0;
    m_prompt = nullptr;
    m_grid = nullptr;
    m_setting = nullptr;
    memset(m_entered, 0, sizeof(m_entered));
    *reinterpret_cast<void* const**>(this) = CPasscodeCtrl_vtable;
    m_handlerTable = CPasscodeHandler_vtable;
    return this;
}

void CPasscodeCtrl::Destruct()
{
    m_handlerTable = CPopupHandler_vtable;
    CCompositeControl::Destruct();
}

void* CPasscodeCtrl::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT __stdcall CPasscodeCtrl::Create(void* context, const ControlDescription* description,
                                         CPasscodeCtrl** created)
{
    *created = nullptr;
    CPasscodeCtrl* control = nullptr;
    HRESULT hr = Make(context, description, control);
    if (SUCCEEDED(hr))
        hr = control->Finish();
    return Finished(hr, control, created);
}

HRESULT CPasscodeCtrl::Finish()
{
    m_prompt = ControlAs<CTextControl>(FindChild(0x66, 1), CTextControl_type);
    m_grid = ControlAs<CCompositeControl>(FindChild(0x64, 7), CGridControl_type);
    return m_prompt && m_grid ? S_OK : E_INVALIDARG;
}

CTextControl* CPasscodeCtrl::Digit(DWORD index)
{
    CCompositeControl* box =
        ControlAs<CCompositeControl>(m_grid->FindChild(0x68 + index, 0), CCompositeControl_type);
    return box ? ControlAs<CTextControl>(box->FindChild(0x6C, 1), CTextControl_type) : nullptr;
}

bool CPasscodeCtrl::Reset()
{
    m_count = 0;
    for (DWORD i = 0; i < 4; ++i)
        Digit(i)->SetText(g_noMeridiem, 0);  // the empty string
    memset(m_entered, 0, sizeof(m_entered));
    GridSelect(m_grid, 0x68);
    PlaySortSound(g_sounds);
    return true;
}

bool CPasscodeCtrl::Press(BYTE value, const wchar_t* text, DWORD colour)
{
    if (m_count == 4)
        return false;
    CTextControl* digit = Digit(m_count);
    if (!digit)
        return false;
    digit->SetColour(ThemePasscodeColour(colour));
    digit->SetText(text, 0);
    m_entered[m_count] = value;
    if (++m_count != 4)
        GridStep(m_grid, 1, 0);
    PlaySortSound(g_sounds);
    return true;
}

bool CPasscodeHandler::HandleButtonBody(int button, int* result)
{
    *result = 0;
    CPasscodeCtrl* control = Control();
    switch (button) {
    case 0:
    case 10:
        if (control->m_count != 0 && control->m_count != 4) {
            PlayErrorSound(g_sounds);
            return false;
        }
        memcpy(reinterpret_cast<BYTE*>(control->m_setting) + 0x28, control->m_entered, 4);
        *result = kAccepted;
        return true;
    case 1:
    case 11:
        *result = kCancelled;
        return true;
    case 2:
        return control->Press(5, g_passX, colour::kPasscodeX);
    case 3:
        return control->Press(6, g_passY, colour::kPasscodeY);
    case 6:
        return control->Press(9, g_passRightTrigger, colour::kPasscodeButton);
    case 7:
        return control->Press(10, g_passLeftTrigger, colour::kPasscodeButton);
    case 9:
        control->Reset();
        return true;
    case 12:
        return control->Press(1, g_passUp, colour::kPasscodeButton);
    case 13:
        return control->Press(2, g_passDown, colour::kPasscodeButton);
    case 14:
        return control->Press(4, g_passRight, colour::kPasscodeButton);
    case 15:
        return control->Press(3, g_passLeft, colour::kPasscodeButton);
    default:
        return true;
    }
}

int CPasscodeHandler::GetButtonHintBody(int kind)
{
    if (kind == 0 || kind == 10)
        return 0x7FA;
    return kind == 1 || kind == 11 ? 0x7FB : 0;
}

void CPasscodeHandler::RefreshBody() { ShowSettingHelp(Control()->m_setting); }

// -- the control types

extern "C" HRESULT __stdcall RegisterDateTimeControl();
extern "C" HRESULT __stdcall RegisterEnumEditControl();
extern "C" HRESULT __stdcall RegisterPasscodeControl();

extern "C" HRESULT __stdcall RegisterDateTimeControl()
{
    return RegisterControl(0x6A, &CDateTimeControl::Create);
}

extern "C" HRESULT __stdcall RegisterEnumEditControl()
{
    return RegisterControl(0x6B, &CEnumEditControl::Create);
}

extern "C" HRESULT __stdcall RegisterPasscodeControl()
{
    return RegisterControl(0x6E, &CPasscodeCtrl::Create);
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CDateTimeControl_tableType[];
extern "C" const char CDateTimeHandler_tableType[];
extern "C" const char CEnumEditControl_tableType[];
extern "C" const char CEnumEditHandler_tableType[];
extern "C" const char CEnumListener_tableType[];
extern "C" const char CPasscodeCtrl_tableType[];
extern "C" const char CPasscodeHandler_tableType[];

SEEN(&CCommonControl::InitBody);
SEEN(&CCommonControl::UpdateScreenRectBody);
SEEN(&CCompositeControl::CreateChildrenBody);
SEEN(&CCompositeControl::DrawBody);
SEEN(&CCompositeControl::FindChildBody);
SEEN(&CCompositeControl::FirstChildBody);
SEEN(&CCompositeControl::HandleInputBody);
SEEN(&CCompositeControl::InsertChildBody);
SEEN(&CCompositeControl::LastChildBody);
SEEN(&CCompositeControl::LayoutChildrenBody);
SEEN(&CCompositeControl::MoveBody);
SEEN(&CCompositeControl::NextChildBody);
SEEN(&CCompositeControl::OnChildVisibilityBody);
SEEN(&CCompositeControl::RemoveChildBody);
SEEN(&CCompositeControl::SetBoundsBody);
SEEN(&CCompositeControl::SetFlag2Body);
SEEN(&CCompositeControl::SetFlag4Body);
SEEN(&CCompositeControl::SetHeightBody);
SEEN(&CCompositeControl::SetOriginBody);
SEEN(&CCompositeControl::SetVisibleBody);
SEEN(&CCompositeControl::SetWidthBody);
SEEN(&CDefaultPopupHandler::Slot3Body);
SEEN(&CDefaultPopupHandler::Slot4Body);
SEEN(&CDefaultPopupHandler::Slot5Body);
SEEN(&CDefaultPopupHandler::Slot7Body);
SEEN(&CDefaultPopupHandler::Slot8Body);

ADJUSTOR(Adjust_8622e, 100, &CDateTimeControl::DeletingDestructor)

ADJUSTOR(Adjust_86238, 100, &CEnumEditControl::DeletingDestructor)

ADJUSTOR(Adjust_86242, 100, &CEnumEditControl::HandleInputBody)

ADJUSTOR(Adjust_86288, 100, &CPasscodeCtrl::DeletingDestructor)

// 0007b978
const VTable<9> CDateTimeHandler_table = {
    CDateTimeHandler_tableType,
    {
        PLAIN_SLOT(Adjust_8622e),  // 00
        SLOT(CDateTimeHandler::HandleButtonBody),  // 01
        SLOT(CDateTimeHandler::GetButtonHintBody),  // 02
        SLOT(CDefaultPopupHandler::Slot3Body),  // 03
        SLOT(CDefaultPopupHandler::Slot4Body),  // 04
        SLOT(CDefaultPopupHandler::Slot5Body),  // 05
        SLOT(CDateTimeHandler::RefreshBody),  // 06
        SLOT(CDefaultPopupHandler::Slot7Body),  // 07
        SLOT(CDefaultPopupHandler::Slot8Body),  // 08
    },
};

// 0007b9ac
const VTable<22> CDateTimeControl_table = {
    CDateTimeControl_tableType,
    {
        SLOT(CDateTimeControl::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CCompositeControl::CreateChildrenBody),  // 02
        SLOT(CCompositeControl::DrawBody),  // 03
        SLOT(CCompositeControl::HandleInputBody),  // 04
        SLOT(CCompositeControl::MoveBody),  // 05
        SLOT(CCompositeControl::SetWidthBody),  // 06
        SLOT(CCompositeControl::SetHeightBody),  // 07
        SLOT(CCompositeControl::SetBoundsBody),  // 08
        SLOT(CCompositeControl::SetOriginBody),  // 09
        SLOT(CCompositeControl::SetFlag2Body),  // 10
        SLOT(CCompositeControl::SetVisibleBody),  // 11
        SLOT(CCompositeControl::SetFlag4Body),  // 12
        SLOT(CCommonControl::UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl::FirstChildBody),  // 14
        SLOT(CCompositeControl::LastChildBody),  // 15
        SLOT(CCompositeControl::NextChildBody),  // 16
        SLOT(CCompositeControl::FindChildBody),  // 17
        SLOT(CCompositeControl::InsertChildBody),  // 18
        SLOT(CCompositeControl::RemoveChildBody),  // 19
        SLOT(CCompositeControl::OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl::LayoutChildrenBody),  // 21
    },
};

// 0007ba30
const VTable<3> CEnumListener_table = {
    CEnumListener_tableType,
    {
        SLOT(CEnumListener::ChangedBody),  // 00
        SLOT(CEnumListener::OtherChangedBody),  // 01
        SLOT(CEnumListener::IgnoredBody),  // 02
    },
};

// 0007ba44
const VTable<9> CEnumEditHandler_table = {
    CEnumEditHandler_tableType,
    {
        PLAIN_SLOT(Adjust_86238),  // 00
        SLOT(CEnumEditHandler::HandleButtonBody),  // 01
        SLOT(CEnumEditHandler::GetButtonHintBody),  // 02
        SLOT(CEnumEditHandler::Slot3Body),  // 03
        SLOT(CEnumEditHandler::Slot4Body),  // 04
        SLOT(CDefaultPopupHandler::Slot5Body),  // 05
        SLOT(CEnumEditHandler::RefreshBody),  // 06
        PLAIN_SLOT(Adjust_86242),  // 07
        SLOT(CDefaultPopupHandler::Slot8Body),  // 08
    },
};

// 0007ba74
const VTable<22> CEnumEditControl_table = {
    CEnumEditControl_tableType,
    {
        SLOT(CEnumEditControl::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CCompositeControl::CreateChildrenBody),  // 02
        SLOT(CCompositeControl::DrawBody),  // 03
        SLOT(CEnumEditControl::HandleInputBody),  // 04
        SLOT(CCompositeControl::MoveBody),  // 05
        SLOT(CCompositeControl::SetWidthBody),  // 06
        SLOT(CCompositeControl::SetHeightBody),  // 07
        SLOT(CCompositeControl::SetBoundsBody),  // 08
        SLOT(CCompositeControl::SetOriginBody),  // 09
        SLOT(CCompositeControl::SetFlag2Body),  // 10
        SLOT(CCompositeControl::SetVisibleBody),  // 11
        SLOT(CCompositeControl::SetFlag4Body),  // 12
        SLOT(CCommonControl::UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl::FirstChildBody),  // 14
        SLOT(CCompositeControl::LastChildBody),  // 15
        SLOT(CCompositeControl::NextChildBody),  // 16
        SLOT(CCompositeControl::FindChildBody),  // 17
        SLOT(CCompositeControl::InsertChildBody),  // 18
        SLOT(CCompositeControl::RemoveChildBody),  // 19
        SLOT(CCompositeControl::OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl::LayoutChildrenBody),  // 21
    },
};

// 0007c514
const VTable<9> CPasscodeHandler_table = {
    CPasscodeHandler_tableType,
    {
        PLAIN_SLOT(Adjust_86288),  // 00
        SLOT(CPasscodeHandler::HandleButtonBody),  // 01
        SLOT(CPasscodeHandler::GetButtonHintBody),  // 02
        SLOT(CDefaultPopupHandler::Slot3Body),  // 03
        SLOT(CDefaultPopupHandler::Slot4Body),  // 04
        SLOT(CDefaultPopupHandler::Slot5Body),  // 05
        SLOT(CPasscodeHandler::RefreshBody),  // 06
        SLOT(CDefaultPopupHandler::Slot7Body),  // 07
        SLOT(CDefaultPopupHandler::Slot8Body),  // 08
    },
};

// 0007c544
const VTable<22> CPasscodeCtrl_table = {
    CPasscodeCtrl_tableType,
    {
        SLOT(CPasscodeCtrl::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CCompositeControl::CreateChildrenBody),  // 02
        SLOT(CCompositeControl::DrawBody),  // 03
        SLOT(CCompositeControl::HandleInputBody),  // 04
        SLOT(CCompositeControl::MoveBody),  // 05
        SLOT(CCompositeControl::SetWidthBody),  // 06
        SLOT(CCompositeControl::SetHeightBody),  // 07
        SLOT(CCompositeControl::SetBoundsBody),  // 08
        SLOT(CCompositeControl::SetOriginBody),  // 09
        SLOT(CCompositeControl::SetFlag2Body),  // 10
        SLOT(CCompositeControl::SetVisibleBody),  // 11
        SLOT(CCompositeControl::SetFlag4Body),  // 12
        SLOT(CCommonControl::UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl::FirstChildBody),  // 14
        SLOT(CCompositeControl::LastChildBody),  // 15
        SLOT(CCompositeControl::NextChildBody),  // 16
        SLOT(CCompositeControl::FindChildBody),  // 17
        SLOT(CCompositeControl::InsertChildBody),  // 18
        SLOT(CCompositeControl::RemoveChildBody),  // 19
        SLOT(CCompositeControl::OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl::LayoutChildrenBody),  // 21
    },
};
