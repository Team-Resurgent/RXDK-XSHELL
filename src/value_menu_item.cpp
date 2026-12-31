// CValueMenuItem and CToggleValueMenuItem: menu entries that show a setting's
// value. The first opens a screen to change it, the second changes it in place.
// Child control 0x64 is the name and 0x65 the value.
#include <string.h>

#include "dialogs.h"
#include "vtables.h"
#include "typeinfo.h"
#include "creators.h"
#include "theme_colours.h"
#include "plugins.h"

// The description's data for either entry.
struct ValueItemData {
    DWORD helpId;       // 00
    DWORD titleId;      // 04  title of the screen that changes the value
    DWORD colour[4];    // 08  in the order 0, 2, 1, 3 of the setting's state
    void* screenA;      // 18  what CreateScreen is given
    void* screenB;      // 1c
};

// The setting has these bits in its state.
enum { kSettingLocked = 1, kSettingColour = 3 };

// The base that a setting calls when it changes.
struct CValueItemListener {
    void* const* vtable;
};
struct CToggleItemListener {
    void* const* vtable;
};

static CTextControl* ChildText(CCompositeControl& control, DWORD id)
{
    return static_cast<CTextControl*>(
        DynamicCast(control.FindChild(id, 1), 0, CCommonControl_type, CTextControl_type, FALSE));
}

// Reads the setting again and shows it. `state` picks one of the four colours.
static void ShowValue(CValueItem* setting, wchar_t* text, DWORD& state, CTextControl* shown,
                      const DWORD* colour)
{
    DWORD count = 0x104;
    setting->Format(text, &count);
    state = setting->State();
    if (!shown)
        return;
    shown->SetText(text, 0);
    static const BYTE order[4] = {0, 2, 1, 3};
    shown->SetColour(colour[order[state & kSettingColour]]);
}

// system_info.cpp: a line that only shows a reading.
extern "C" bool IsInfoSetting(const void* setting);
extern "C" void RebootNow();  // power.cpp

class CValueMenuItem : public CMenuItem {
public:
    CValueMenuItem* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CCompositeControl** created);
    HRESULT Load(void* context, const ValueItemData* data);

    void SetScreenBody(CMenuScreen* screen);
    bool HandleButtonBody(int button);
    int GetButtonHintBody(int kind);
    void HighlightedBody();

    CCompositeControl m_control;    // 004
    CValueItemListener m_listener;  // 068
    wchar_t m_text[0x104];          // 06c
    DWORD m_state;                  // 274
    DWORD m_helpId;                 // 278
    DWORD m_titleId;                // 27c
    CTextControl* m_name;           // 280
    CTextControl* m_value;          // 284
    CMenuScreen* m_screen;          // 288
    CValueItem* m_setting;            // 28c
    bool m_changed;                 // 290
    DWORD m_colour[4];              // 294
};

class CToggleValueMenuItem : public CMenuItem {
public:
    CToggleValueMenuItem* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CCompositeControl** created);
    HRESULT Load(void* context, const ValueItemData* data);

    void SetScreenBody(CMenuScreen* screen);
    bool HandleButtonBody(int button);
    int GetButtonHintBody(int kind);
    void HighlightedBody();

    CCompositeControl m_control;     // 004
    CToggleItemListener m_listener;  // 068
    wchar_t m_text[0x104];           // 06c
    DWORD m_state;                   // 274
    DWORD m_helpId;                  // 278
    CTextControl* m_name;            // 27c
    CTextControl* m_value;           // 280
    CValueItem* m_setting;             // 284
    bool m_changed;                  // 288
    DWORD m_colour[4];               // 28c
};

#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(sizeof(ValueItemData) == 0x20);
static_assert(offsetof(CValueMenuItem, m_listener) == 0x68);
static_assert(offsetof(CValueMenuItem, m_colour) == 0x294);
static_assert(sizeof(CValueMenuItem) == 0x2a4);
static_assert(offsetof(CToggleValueMenuItem, m_colour) == 0x28c);
static_assert(sizeof(CToggleValueMenuItem) == 0x29c);

// The controls' Draw, entered with the address of the control inside the entry.
class CValueMenuItemControl : public CCompositeControl {
public:
    void DrawValueBody(void* context);
    void DrawToggleBody(void* context);
};

// The listeners' slots, entered with the address of the base inside the entry.
struct CValueItemChanges : CValueItemListener {
    void Slot0Body(void* setting);
    void Slot1Body(void* setting);
    void Slot2Body(void* setting);
};
struct CToggleItemChanges : CToggleItemListener {
    void Slot0Body(void* setting);
    void Slot1Body(void* setting);
    void Slot2Body(void* setting);
};

template <class T> static T* EntryOf(void* member, size_t offset)
{
    return reinterpret_cast<T*>(static_cast<char*>(member) - offset);
}

void CValueMenuItemControl::DrawValueBody(void* context)
{
    CValueMenuItem* item = EntryOf<CValueMenuItem>(this, offsetof(CValueMenuItem, m_control));
    if (item->m_changed) {
        item->m_changed = false;
        ShowValue(item->m_setting, item->m_text, item->m_state, item->m_value, item->m_colour);
    }
    CCompositeControl::DrawBody(context);
}

void CValueMenuItemControl::DrawToggleBody(void* context)
{
    CToggleValueMenuItem* item =
        EntryOf<CToggleValueMenuItem>(this, offsetof(CToggleValueMenuItem, m_control));
    if (item->m_changed) {
        item->m_changed = false;
        ShowValue(item->m_setting, item->m_text, item->m_state, item->m_value, item->m_colour);
    }
    CCompositeControl::DrawBody(context);
}

void CValueItemChanges::Slot0Body(void*) {}
void CValueItemChanges::Slot1Body(void*)
{
    EntryOf<CValueMenuItem>(this, offsetof(CValueMenuItem, m_listener))->m_changed = true;
}
void CValueItemChanges::Slot2Body(void* setting) { Slot1Body(setting); }

void CToggleItemChanges::Slot0Body(void*) {}
void CToggleItemChanges::Slot1Body(void*)
{
    EntryOf<CToggleValueMenuItem>(this, offsetof(CToggleValueMenuItem, m_listener))->m_changed =
        true;
}
void CToggleItemChanges::Slot2Body(void* setting) { Slot1Body(setting); }

CValueMenuItem* CValueMenuItem::Construct()
{
    m_control.Construct();
    *reinterpret_cast<void* const**>(this) = ValueItem_entryTable;
    *reinterpret_cast<void* const**>(&m_control) = ValueItem_controlTable;
    m_listener.vtable = ValueItem_listenerTable;
    m_helpId = 0;
    m_titleId = 0;
    m_name = nullptr;
    m_value = nullptr;
    m_screen = nullptr;
    m_changed = false;
    return this;
}

void CValueMenuItem::Destruct() { m_control.Destruct(); }

void* CValueMenuItem::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT __stdcall CValueMenuItem::Create(void* context, const ControlDescription* description,
                                          CCompositeControl** created)
{
    *created = nullptr;
    if (description->dataSize != sizeof(ValueItemData))
        return E_INVALIDARG;
    const ValueItemData* data = static_cast<const ValueItemData*>(description->data);
    void* memory = xs_new(sizeof(CValueMenuItem));
    if (!memory)
        return E_OUTOFMEMORY;
    CValueMenuItem* item = static_cast<CValueMenuItem*>(memory)->Construct();
    CCompositeControl* control = &item->m_control;

    HRESULT hr = control->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = control->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr))
        hr = item->Load(context, data);
    if (FAILED(hr))
        control->Destroy(1);
    else
        *created = control;
    return hr;
}

HRESULT CValueMenuItem::Load(void* context, const ValueItemData* data)
{
    m_helpId = data->helpId;
    for (int i = 0; i < 4; ++i)
        m_colour[i] = ThemeValueColour(data->colour[i]);
    m_setting = FindSetting(reinterpret_cast<void*>(m_helpId));
    if (!m_setting)
        return E_INVALIDARG;
    if (CreateScreen(context, data->screenA, data->screenB, &m_screen) >= 0) {
        if (const wchar_t* title = LookupString(context, data->titleId))
            m_screen->SetTitle(title);
        m_titleId = data->titleId;
        m_name = ChildText(m_control, 0x64);
        m_value = ChildText(m_control, 0x65);
        if (m_name)
            m_name->SetText(m_setting->Title(), 0);
        m_changed = true;
        m_setting->AddListener(&m_listener);
    }
    return S_OK;
}

void CValueMenuItem::SetScreenBody(CMenuScreen* screen) { m_screen->SetParent(screen); }

bool CValueMenuItem::HandleButtonBody(int button)
{
    if (button != 0 && button != 10)
        return false;
    if (m_state & kSettingLocked) {
        PlayErrorSound(g_sounds);
    } else {
        PlaySelectSound(g_sounds);
        g_menuSystem->SetScreen(m_screen);
    }
    return true;
}

int CValueMenuItem::GetButtonHintBody(int kind)
{
    return (kind == 0 || kind == 10) && !(m_state & kSettingLocked) ? 0x46 : 0;
}

void CValueMenuItem::HighlightedBody() { m_setting->ShowHelp(); }

CToggleValueMenuItem* CToggleValueMenuItem::Construct()
{
    m_control.Construct();
    *reinterpret_cast<void* const**>(this) = ToggleItem_entryTable;
    *reinterpret_cast<void* const**>(&m_control) = ToggleItem_controlTable;
    m_listener.vtable = ToggleItem_listenerTable;
    m_helpId = 0;
    m_name = nullptr;
    m_value = nullptr;
    m_changed = false;
    return this;
}

void CToggleValueMenuItem::Destruct() { m_control.Destruct(); }

void* CToggleValueMenuItem::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT __stdcall CToggleValueMenuItem::Create(void* context,
                                                const ControlDescription* description,
                                                CCompositeControl** created)
{
    *created = nullptr;
    if (description->dataSize != sizeof(ValueItemData))
        return E_INVALIDARG;
    const ValueItemData* data = static_cast<const ValueItemData*>(description->data);
    void* memory = xs_new(sizeof(CToggleValueMenuItem));
    if (!memory)
        return E_OUTOFMEMORY;
    CToggleValueMenuItem* item = static_cast<CToggleValueMenuItem*>(memory)->Construct();
    CCompositeControl* control = &item->m_control;

    HRESULT hr = control->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = control->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr))
        hr = item->Load(context, data);
    if (FAILED(hr))
        control->Destroy(1);
    else
        *created = control;
    return hr;
}

HRESULT CToggleValueMenuItem::Load(void*, const ValueItemData* data)
{
    m_helpId = data->helpId;
    for (int i = 0; i < 4; ++i)
        m_colour[i] = ThemeValueColour(data->colour[i]);
    m_setting = FindSetting(reinterpret_cast<void*>(m_helpId));
    if (!m_setting)
        return E_INVALIDARG;
    m_name = ChildText(m_control, 0x64);
    m_value = ChildText(m_control, 0x65);
    if (m_name)
        m_name->SetText(m_setting->Title(), 0);
    m_changed = true;
    m_setting->AddListener(&m_listener);
    return S_OK;
}

void CToggleValueMenuItem::SetScreenBody(CMenuScreen*) {}

bool CToggleValueMenuItem::HandleButtonBody(int button)
{
    if (button == 3 && IsPluginSetting(m_setting) && PluginsChanged()) {  // Y
        PlaySelectSound(g_sounds);
        RebootNow();
        return true;
    }
    if ((button != 0 && button != 10) || IsInfoSetting(m_setting))
        return false;
    if (m_state & kSettingLocked) {
        PlayErrorSound(g_sounds);
    } else {
        PlaySelectSound(g_sounds);
        CToggleableValue* value = static_cast<CToggleableValue*>(
            DynamicCast(m_setting, 0, CValueItem_type, CToggleableValue_type, FALSE));
        if (value) {
            value->Toggle(button);
            m_changed = true;
        }
    }
    return true;
}

extern "C" bool IsPowerSetting(const void* setting);

int CToggleValueMenuItem::GetButtonHintBody(int kind)
{
    if (kind == 3 && IsPluginSetting(m_setting) && PluginsChanged())
        return 0x7A;  // "Reboot"
    if ((kind != 0 && kind != 10) || (m_state & kSettingLocked) || IsInfoSetting(m_setting))
        return 0;
    return IsPowerSetting(m_setting) ? 0x44 : 0x45;  // "Select", else "Toggle"
}

void CToggleValueMenuItem::HighlightedBody() { m_setting->ShowHelp(); }

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char ToggleItem_controlTableDataType[];
extern "C" const char ToggleItem_entryTableDataType[];
extern "C" const char ToggleItem_listenerTableDataType[];
extern "C" const char ValueItem_controlTableDataType[];
extern "C" const char ValueItem_entryTableDataType[];
extern "C" const char ValueItem_listenerTableDataType[];

SEEN(&CCommonControl::InitBody);
SEEN(&CCommonControl::UpdateScreenRectBody);
SEEN(&CCompositeControl::CreateChildrenBody);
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

ADJUSTOR(Adjust_8629c, 4, &CToggleValueMenuItem::DeletingDestructor)

ADJUSTOR(Adjust_862a6, 4, &CValueMenuItem::DeletingDestructor)

// 0007cc14
const VTable<3> ToggleItem_listenerTableData = {
    ToggleItem_listenerTableDataType,
    {
        SLOT(CToggleItemChanges::Slot0Body),  // 00
        SLOT(CToggleItemChanges::Slot1Body),  // 01
        SLOT(CToggleItemChanges::Slot2Body),  // 02
    },
};

// 0007cc28
const VTable<4> ToggleItem_entryTableData = {
    ToggleItem_entryTableDataType,
    {
        SLOT(CToggleValueMenuItem::SetScreenBody),  // 00
        SLOT(CToggleValueMenuItem::HandleButtonBody),  // 01
        SLOT(CToggleValueMenuItem::GetButtonHintBody),  // 02
        SLOT(CToggleValueMenuItem::HighlightedBody),  // 03
    },
};

// 0007cc44
const VTable<22> ToggleItem_controlTableData = {
    ToggleItem_controlTableDataType,
    {
        PLAIN_SLOT(Adjust_8629c),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CCompositeControl::CreateChildrenBody),  // 02
        SLOT(CValueMenuItemControl::DrawToggleBody),  // 03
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

// 0007ccb4
const VTable<3> ValueItem_listenerTableData = {
    ValueItem_listenerTableDataType,
    {
        SLOT(CValueItemChanges::Slot0Body),  // 00
        SLOT(CValueItemChanges::Slot1Body),  // 01
        SLOT(CValueItemChanges::Slot2Body),  // 02
    },
};

// 0007ccc8
const VTable<4> ValueItem_entryTableData = {
    ValueItem_entryTableDataType,
    {
        SLOT(CValueMenuItem::SetScreenBody),  // 00
        SLOT(CValueMenuItem::HandleButtonBody),  // 01
        SLOT(CValueMenuItem::GetButtonHintBody),  // 02
        SLOT(CValueMenuItem::HighlightedBody),  // 03
    },
};

// 0007cce4
const VTable<22> ValueItem_controlTableData = {
    ValueItem_controlTableDataType,
    {
        PLAIN_SLOT(Adjust_862a6),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CCompositeControl::CreateChildrenBody),  // 02
        SLOT(CValueMenuItemControl::DrawValueBody),  // 03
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

extern "C" const void* const kValueEntry = SLOT(CValueMenuItem::Create);

extern "C" const void* const kToggleEntry = SLOT(CToggleValueMenuItem::Create);
