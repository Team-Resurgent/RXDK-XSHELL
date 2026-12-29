// The memory unit tools: the screen, the pop-up that chooses a unit and the one
// that chooses what to do with it. Written from the console's binary.
#include <stdio.h>
#include <string.h>

#include "popups.h"
#include "storage.h"
#include "accounts.h"
#include "saved_settings.h"
#include "variables.h"
#include "tables.h"
#include "vtables.h"
#include "descriptions.h"
#include "typeinfo.h"
#include "creators.h"
#include "strings.h"
#include "theme_colours.h"


namespace {


// Entry ids. The hard disk's entry, which these tools hide, follows the units'.
const DWORD kFirstUnitEntry = 0x125D;
const DWORD kDiskEntry = 0x1265;
const DWORD kFormat = 0x1270;
const DWORD kUnformat = 0x1271;
const DWORD kName = 0x1272;
const DWORD kCreateFile = 0x1273;

const int kCancelled = 0xBBA;
const int kUnitGone = 0xBC2;

// What a pop-up of this screen is, as told to OnPopupResult.
enum Step {
    kChoosingUnit = 1,
    kChoosingAction,
    kConfirmingFormat,
    kFormatting,
    kConfirmingUnformat,
    kUnformatting,
    kTypingName,
    kTypingSize,
};

bool UnitInserted(DWORD index) { return (g_insertedUnits & g_unitBits[index]) != 0; }

bool __stdcall CheckUnitName(const wchar_t* text, int final)
{
    if (wcslen(text) < 0x20)
        return true;
    g_menuSystem->SetHelpText(LocalisedString(0x1278), 0, colour::kErrorText);
    return false;
}

void EnableEntry(CCompositeControl* list, DWORD id, bool enabled)
{
    if (CCompositeControl* entry =
            ControlAs<CCompositeControl>(list->FindChild(id, 0), CCompositeControl_type))
        entry->SetFlag2(enabled);
}

}  // namespace

// Chooses a memory unit.
class CUnitChooser : public CModalMessageControl {
public:
    CUnitChooser* Construct();
    void* DeletingDestructor(unsigned flags);
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CUnitChooser** created);
    void HandleInputBody(void* a, void* b);
    void SelectionChangedBody();

    void EnableUnit(DWORD index, bool enabled);
    void Setup(int kind, DWORD excluded);
    void Refresh();

    BYTE m_users[0x380];  // 074  the Xbox Live accounts on the hard disk
    DWORD m_userCount;    // 3f4
    int m_kind;           // 3f8  0 to look only, 1 to choose a unit, 2 to copy to one
    DWORD m_excluded;     // 3fc  the entry that cannot be copied to
};

static_assert(offsetof(CUnitChooser, m_users) == 0x74);
static_assert(offsetof(CUnitChooser, m_userCount) == 0x3F4);
static_assert(sizeof(CUnitChooser) == 0x400);

// The chooser seen as a pop-up: `this` is 64 bytes into it.
class CUnitChooserHandler {
public:
    bool HandleButtonBody(int button, int* result);
    int GetButtonHintBody(int kind);
    void RefreshBody();

    CUnitChooser* Dialog()
    {
        return reinterpret_cast<CUnitChooser*>(reinterpret_cast<BYTE*>(this) - 0x64);
    }
    // Whether the current entry cannot take a copy, and why.
    DWORD Refusal()
    {
        const DWORD current = Dialog()->CurrentEntry();
        if (current == Dialog()->m_excluded)
            return 0x126E;
        if (current == kDiskEntry && Dialog()->m_userCount == 8)
            return 0x126F;
        return 0;
    }
};

// Chooses what to do with a unit.
class CUnitActions : public CModalMessageControl {
public:
    CUnitActions* Construct();
    void* DeletingDestructor(unsigned flags);
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CUnitActions** created);
    void SelectionChangedBody();

    void Setup(DWORD unit);

    DWORD m_unit;  // 74
};

static_assert(sizeof(CUnitActions) == 0x78);

class CUnitActionsHandler {
public:
    void RefreshBody();
};

class CMemoryUnitScreen : public CMenuScreen {
public:
    CMemoryUnitScreen* Construct();
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CMemoryUnitScreen** created);
    bool HandleButtonBody(int button);
    int GetButtonHintBody(int kind);
    void DrawBody(void* context);
    void HandleInputBody(void* a, DWORD b);
    void OnEnterBody();
    void OnPopupResultBody(int result, void* context);

    void ShowActions();
    void OnAction(int action);
    void ConfirmFormat();
    void ConfirmUnformat();
    void ApplyName();
    void CreateFile();

    void DeleteName();

    DWORD m_command;              // 0c
    DWORD m_unit;                 // 10  0xffffffff while none is chosen
    CStringValue* m_nameValue;    // 14
    DWORD m_unused18;             // 18
    CIntegerValue* m_sizeValue;   // 1c
};

static_assert(sizeof(CMemoryUnitScreen) == 0x20);

// -- the unit chooser

CUnitChooser* CUnitChooser::Construct()
{
    CModalMessageControl::Construct();
    m_userCount = 0;
    m_kind = 0;
    m_excluded = 0;
    SetTables(CUnitChooser_vtable, CUnitChooserHandler_vtable);
    return this;
}

void* CUnitChooser::DeletingDestructor(unsigned flags)
{
    CModalMessageControl::Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT __stdcall CUnitChooser::Create(void* context, const ControlDescription* description,
                                        CUnitChooser** created)
{
    *created = nullptr;
    if (description->dataSize)
        return E_INVALIDARG;
    void* memory = xs_new(sizeof(CUnitChooser));
    if (!memory)
        return E_OUTOFMEMORY;
    CUnitChooser* chooser = static_cast<CUnitChooser*>(memory)->Construct();

    HRESULT hr = chooser->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = chooser->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr))
        hr = chooser->Finish(context);
    if (SUCCEEDED(hr)) {
        chooser->Refresh();
        *created = chooser;
    } else {
        chooser->Destroy(1);
    }
    return hr;
}

void CUnitChooser::HandleInputBody(void* a, void* b)
{
    if (g_unitsChanged)
        Refresh();
}

void CUnitChooser::SelectionChangedBody()
{
    AsSavedSettings(g_settings)->SetMemoryUnit(CurrentEntry());
    Handler()->Refresh();
}

void CUnitChooser::EnableUnit(DWORD index, bool enabled)
{
    if (m_grid)
        EnableEntry(m_grid, kFirstUnitEntry + index, enabled);
}

void CUnitChooser::Setup(int kind, DWORD excluded)
{
    m_kind = kind;
    m_excluded = excluded;

    DWORD heading = 0x129A;
    if (kind == 1) {
        heading = 0x1298;
        if (m_grid) {
            if (CCommonControl* disk = m_grid->FindChild(kDiskEntry, 0xFFFFFFFF)) {
                disk->SetFlag2(false);
                disk->SetVisible(false);
            }
        }
    } else if (kind == 2) {
        heading = 0x1299;
    } else if (kind != 0) {
        m_kind = 0;
    }

    if (CTextControl* text = ControlAs<CTextControl>(FindChild(0x3E8, 1), CTextControl_type))
        text->SetText(LocalisedString(heading), 0);
    Handler()->Refresh();
}

void CUnitChooser::Refresh()
{
    for (DWORD i = 0; i < kMemoryUnits; ++i)
        EnableUnit(i, UnitInserted(i));
    Handler()->Refresh();
}

bool CUnitChooserHandler::HandleButtonBody(int button, int* result)
{
    if (button == 0) {
        const int kind = Dialog()->m_kind;
        if (kind == 0) {
            PlayErrorSound(g_sounds);
            *result = 0;
            return false;
        }
        if (kind == 2) {
            if (const DWORD reason = Refusal()) {
                PlayErrorSound(g_sounds);
                g_menuSystem->SetHelpText(LocalisedString(reason), 0, colour::kErrorText);
                *result = 0;
                return false;
            }
        }
    }
    return reinterpret_cast<CModalMessageHandler*>(this)->HandleButtonBody(button, result);
}

int CUnitChooserHandler::GetButtonHintBody(int kind)
{
    if (kind == 0) {
        if (Dialog()->m_kind == 0)
            return 0;
        if (Dialog()->m_kind == 2 && Refusal())
            return 0;
    }
    return reinterpret_cast<CModalMessageHandler*>(this)->GetButtonHintBody(kind);
}

// The help line says what is on the current entry.
void CUnitChooserHandler::RefreshBody()
{
    CUnitChooser* dialog = Dialog();
    const DWORD current = dialog->CurrentEntry();
    wchar_t text[0x200];
    text[0] = 0;

    if (current == kDiskEntry) {
        const DWORD blocks = HardDisk()->FreeBlocks();
        ReadUsersOnDisk(dialog->m_users, &dialog->m_userCount);
        if (dialog->m_userCount == 0)
            _snwprintf(text, 0x200, LocalisedString(0x1266), blocks);
        else if (dialog->m_userCount == 1)
            _snwprintf(text, 0x200, LocalisedString(0x126C), blocks,
                      reinterpret_cast<const wchar_t*>(dialog->m_users + 0xC));
        else
            _snwprintf(text, 0x200, LocalisedString(0x1267), blocks, dialog->m_userCount);
    } else if (current >= kFirstUnitEntry && current < kFirstUnitEntry + kMemoryUnits) {
        const DWORD index = current - kFirstUnitEntry;
        CMemoryUnit& unit = MemoryUnits()[index];
        if (!UnitInserted(index)) {
            wcsncpy(text, LocalisedString(0x126D), 0x200);
        } else if (!unit.m_formatted) {
            wcsncpy(text, LocalisedString(dialog->m_kind == 2 ? 0x1269 : 0x1268), 0x200);
        } else {
            const DWORD blocks = unit.FreeBlocksIfMounted();
            BOOL found = FALSE;
            BYTE user[0x70];
            if (FAILED(ReadUserOnUnit(unit.m_port, unit.m_slot, user, &found)))
                found = FALSE;
            if (found) {
                _snwprintf(text, 0x200, LocalisedString(0x126C), blocks,
                          reinterpret_cast<const wchar_t*>(user + 0xC));
            } else {
                unit.ReadName();
                if (unit.m_volumeName && unit.m_volumeName[0])
                    _snwprintf(text, 0x200, LocalisedString(0x126B), blocks, unit.m_volumeName);
                else
                    _snwprintf(text, 0x200, LocalisedString(0x126A), blocks);
            }
        }
    }
    text[0x1FF] = 0;
    g_menuSystem->SetHelpText(text, 0, colour::kText);
}

// -- what to do with a unit

CUnitActions* CUnitActions::Construct()
{
    CModalMessageControl::Construct();
    m_unit = 0;
    SetTables(CUnitActions_vtable, CUnitActionsHandler_vtable);
    return this;
}

void* CUnitActions::DeletingDestructor(unsigned flags)
{
    CModalMessageControl::Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

HRESULT __stdcall CUnitActions::Create(void* context, const ControlDescription* description,
                                        CUnitActions** created)
{
    *created = nullptr;
    if (description->dataSize)
        return E_INVALIDARG;
    void* memory = xs_new(sizeof(CUnitActions));
    if (!memory)
        return E_OUTOFMEMORY;
    CUnitActions* actions = static_cast<CUnitActions*>(memory)->Construct();

    HRESULT hr = actions->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = actions->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr))
        hr = actions->Finish(context);
    if (SUCCEEDED(hr))
        *created = actions;
    else
        actions->Destroy(1);
    return hr;
}

void CUnitActions::SelectionChangedBody()
{
    AsSavedSettings(g_settings)->SetMemoryUnitAction(CurrentEntry());
    Handler()->Refresh();
}

// An unformatted unit can only be formatted.
void CUnitActions::Setup(DWORD unit)
{
    m_unit = unit;
    if (!m_grid)
        return;

    CMemoryUnit& chosen = MemoryUnits()[unit];
    DWORD selected = SavedBlock()->memoryUnitAction;
    if (!chosen.m_formatted) {
        selected = kFormat;
        for (DWORD id = kUnformat; id <= kCreateFile; ++id) {
            if (CCompositeControl* entry = ControlAs<CCompositeControl>(m_grid->FindChild(id, 0),
                                                                        CCompositeControl_type))
                entry->SetVisible(false);
        }
    }
    GridSelect(m_grid, selected);

    const wchar_t* name = L"";
    if (chosen.HasName()) {
        chosen.ReadName();
        name = chosen.m_volumeName;
    }
    wchar_t heading[0x400];
    _snwprintf(heading, 0x400, LocalisedString(0x1284), chosen.m_name, name);
    heading[0x3FF] = 0;
    m_heading->SetText(heading, 0);
}

void CUnitActionsHandler::RefreshBody()
{
    const DWORD current =
        reinterpret_cast<CModalMessageHandler*>(this)->Dialog()->CurrentEntry();
    const wchar_t* text = L"";
    if (current == kFormat)
        text = LocalisedString(0x1285);
    else if (current == kUnformat)
        text = LocalisedString(0x1286);
    else if (current == kName)
        text = LocalisedString(0x1288);
    else if (current == kCreateFile)
        text = LocalisedString(0x1287);
    g_menuSystem->SetHelpText(text, 0, colour::kText);
}

// -- the screen

CMemoryUnitScreen* CMemoryUnitScreen::Construct()
{
    m_unit = 0xFFFFFFFF;
    m_title = nullptr;
    *reinterpret_cast<void* const**>(this) = CMemoryUnitScreen_vtable;
    m_command = 0;
    m_nameValue = nullptr;
    m_unused18 = 0;
    m_sizeValue = nullptr;
    return this;
}

HRESULT __stdcall CMemoryUnitScreen::Create(void* context, const ControlDescription* description,
                                             CMemoryUnitScreen** created)
{
    *created = nullptr;
    void* memory = xs_new(sizeof(CMemoryUnitScreen));
    if (!memory)
        return E_OUTOFMEMORY;
    *created = static_cast<CMemoryUnitScreen*>(memory)->Construct();
    return S_OK;
}

bool CMemoryUnitScreen::HandleButtonBody(int button) { return true; }
int CMemoryUnitScreen::GetButtonHintBody(int kind) { return 0; }
void CMemoryUnitScreen::DrawBody(void* context) {}

// Closes whatever is open if the chosen unit is taken out.
void CMemoryUnitScreen::HandleInputBody(void* a, DWORD b)
{
    if (m_unit != 0xFFFFFFFF && g_unitsChanged && !UnitInserted(m_unit))
        g_menuSystem->DismissPopup(kUnitGone);
}

void CMemoryUnitScreen::OnEnterBody()
{
    CCommonControl* control = nullptr;
    if (CreateControl(g_controlContext, g_emptyDescription, &control) >= 0) {
        if (CUnitChooser* chooser = ControlAs<CUnitChooser>(control, CMemoryAreaChooser_type)) {
            chooser->Setup(1, 0);
            chooser->SelectEntry(SavedBlock()->memoryUnit);
            m_unit = 0xFFFFFFFF;
            if (g_menuSystem->ShowPopup(chooser->Handler(),
                                        reinterpret_cast<void*>(kChoosingUnit), nullptr, true))
                return;
            chooser->Destroy(1);
        }
    }
    g_menuSystem->Back();
}

void CMemoryUnitScreen::ShowActions()
{
    CCommonControl* control = nullptr;
    if (CreateControl(g_controlContext, g_actionsDescription, &control) < 0)
        g_menuSystem->Back();
    if (CUnitActions* actions = ControlAs<CUnitActions>(control, CMemoryUnitActions_type)) {
        actions->Setup(m_unit);
        if (g_menuSystem->ShowPopup(actions->Handler(), reinterpret_cast<void*>(kChoosingAction),
                                    nullptr, true))
            return;
    }
    g_menuSystem->Back();
}

// Formatting runs on the progress pop-up's thread.
extern "C" int __stdcall FormatUnitWork(void* progress, void* context);
extern "C" int __stdcall FormatUnitWork(void* progress, void* context)
{
    return MemoryUnits()[reinterpret_cast<DWORD>(context)].Format(1);
}

extern "C" int __stdcall EraseUnitWork(void* progress, void* context);
extern "C" int __stdcall EraseUnitWork(void* progress, void* context)
{
    return MemoryUnits()[reinterpret_cast<DWORD>(context)].Erase();
}

void CMemoryUnitScreen::ConfirmFormat()
{
    ShowProgress(g_menuSystem, g_progressDescription, LocalisedString(0x127C), nullptr,
                 LocalisedString(0x127D), 0, reinterpret_cast<void*>(FormatUnitWork),
                 reinterpret_cast<void*>(m_unit), reinterpret_cast<void*>(kFormatting), nullptr);
}

void CMemoryUnitScreen::ConfirmUnformat()
{
    ShowProgress(g_menuSystem, g_progressDescription, LocalisedString(0x127F), nullptr,
                 LocalisedString(0x1280), 0, reinterpret_cast<void*>(EraseUnitWork),
                 reinterpret_cast<void*>(m_unit), reinterpret_cast<void*>(kUnformatting), nullptr);
}

// The entry chosen among the unit's actions.
void CMemoryUnitScreen::OnAction(int action)
{
    CMemoryUnit& unit = MemoryUnits()[m_unit];
    const wchar_t* name = unit.m_volumeName;
    if (!name || !*name)
        name = unit.m_name;

    switch (action) {
    case kFormat:
        if (!ShowMessage(g_menuSystem, g_confirmDescription, 0x127B, kConfirmingFormat,
                         kCancelled, 0, name))
            OnEnter();
        return;
    case kUnformat:
        if (!ShowMessage(g_menuSystem, g_confirmDescription, 0x127E, kConfirmingUnformat,
                         kCancelled, 0, name))
            OnEnter();
        return;
    case kName: {
        void* memory = xs_new(sizeof(CStringValue));
        m_nameValue = memory ? static_cast<CStringValue*>(memory)->Construct(
                                   name, 0x1274, 0x1275, CheckUnitName, 0)
                             : nullptr;
        if (!m_nameValue)
            break;
        CPopupHandler* keyboard = m_nameValue->Handler();
        if (!keyboard)
            ShowActions();
        if (g_menuSystem->ShowPopup(keyboard, reinterpret_cast<void*>(kTypingName), nullptr,
                                    false))
            return;
        break;
    }
    case kCreateFile: {
        void* memory = xs_new(sizeof(CIntegerValue));
        m_sizeValue = memory ? static_cast<CIntegerValue*>(memory)->Construct(
                                   unit.FreeBlocksIfMounted(), 0, 0, 0x1276, 0x1277)
                             : nullptr;
        if (!m_sizeValue)
            break;
        m_sizeValue->m_minimum = 0;
        m_sizeValue->m_maximum = unit.FreeBlocksIfMounted();
        CPopupHandler* keyboard = m_sizeValue->Handler();
        if (!keyboard)
            ShowActions();
        if (g_menuSystem->ShowPopup(keyboard, reinterpret_cast<void*>(kTypingSize), nullptr,
                                    false))
            return;
        break;
    }
    default:
        return;
    }
    ShowActions();
}

void CMemoryUnitScreen::ApplyName()
{
    if (!m_nameValue)
        return;
    wchar_t name[0x21];
    DWORD count = 0x21;
    m_nameValue->Format(name, &count);
    MemoryUnits()[m_unit].SetName(name);
}

// Fills a folder at the root of the unit with a file of the size typed.
void CMemoryUnitScreen::CreateFile()
{
    if (m_sizeValue) {
        const DWORD blocks = m_sizeValue->Value();
        char root[4];
        sprintf(root, "%c:\\", MemoryUnits()[m_unit].m_letter);
        MemoryUnits()[m_unit].FillBody(root, blocks);
    }
    ShowActions();
}

void CMemoryUnitScreen::DeleteName()
{
    if (m_nameValue) {
        DestructStringValue(m_nameValue);
        xs_delete(m_nameValue);
        m_nameValue = nullptr;
    }
}

// `result` is the entry chosen, or why the pop-up closed. `context` says which
// pop-up it was.
void CMemoryUnitScreen::OnPopupResultBody(int result, void* context)
{
    switch (reinterpret_cast<DWORD>(context)) {
    case kChoosingUnit:
        if (result == kCancelled) {
            g_menuSystem->Back();
            return;
        }
        m_command = result;
        m_unit = result - kFirstUnitEntry;
        ShowActions();
        return;
    case kChoosingAction:
        if (result == kUnitGone || result == kCancelled)
            OnEnter();
        else
            OnAction(result);
        return;
    case kConfirmingFormat:
    case kConfirmingUnformat:
        if (result == kCancelled)
            ShowActions();
        else if (result == kUnitGone)
            OnEnter();
        else if (reinterpret_cast<DWORD>(context) == kConfirmingFormat)
            ConfirmFormat();
        else
            ConfirmUnformat();
        return;
    case kFormatting:
    case kUnformatting:
        ShowActions();
        return;
    case kTypingName:
        if (result == kUnitGone) {
            DeleteName();
            OnEnter();
            return;
        }
        if (result != kCancelled)
            ApplyName();
        DeleteName();
        ShowActions();
        return;
    case kTypingSize:
        if (result == kCancelled)
            ShowActions();
        else if (result == kUnitGone)
            OnEnter();
        else
            CreateFile();
        // The console frees the name here, not the size.
        DeleteName();
        return;
    case 9:
    case 10:
        if (result == kUnitGone)
            OnEnter();
        else
            ShowActions();
        return;
    }
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CMemoryUnitScreen_tableType[];
extern "C" const char CUnitActionsHandler_tableType[];
extern "C" const char CUnitActions_tableType[];
extern "C" const char CUnitChooserHandler_tableType[];
extern "C" const char CUnitChooser_tableType[];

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
SEEN(&CDefaultPopupHandler::Slot5Body);
SEEN(&CDefaultPopupHandler::Slot7Body);
SEEN(&CDefaultPopupHandler::Slot8Body);
SEEN(&CMenuScreen::OnLeaveBody);
SEEN(&CMenuScreen::ParentBody);
SEEN(&CMenuScreen::SetParentBody);
SEEN(&CMenuScreen::SetTitleBody);
SEEN(&CMenuScreen::Slot11Body);
SEEN(&CMenuScreen::Slot15Body);
SEEN(&CMenuScreen::TitleBody);
SEEN(&CModalMessageHandler::GetButtonHintBody);
SEEN(&CModalMessageHandler::HandleButtonBody);
SEEN(&CModalMessageHandler::Slot3Body);
SEEN(&CModalMessageHandler::Slot4Body);
SEEN(&ScreenClearHelp);
SEEN(&ScreenNo13);
SEEN(&ScreenNo14);

ADJUSTOR(Adjust_8626a, 100, &CUnitChooser::DeletingDestructor)

ADJUSTOR(Adjust_8627e, 100, &CUnitChooser::HandleInputBody)

ADJUSTOR(Adjust_86274, 100, &CUnitActions::DeletingDestructor)

// 0007bf64
const VTable<16> CMemoryUnitScreen_table = {
    CMemoryUnitScreen_tableType,
    {
        SLOT(CMemoryUnitScreen::HandleButtonBody),  // 00
        SLOT(CMemoryUnitScreen::GetButtonHintBody),  // 01
        SLOT(CMemoryUnitScreen::DrawBody),  // 02
        SLOT(CMemoryUnitScreen::HandleInputBody),  // 03
        SLOT(CMenuScreen::SetTitleBody),  // 04
        SLOT(CMenuScreen::TitleBody),  // 05
        SLOT(CMenuScreen::ParentBody),  // 06
        SLOT(CMenuScreen::SetParentBody),  // 07
        SLOT(CMemoryUnitScreen::OnEnterBody),  // 08
        SLOT(CMenuScreen::OnLeaveBody),  // 09
        SLOT(ScreenClearHelp),  // 10
        SLOT(CMenuScreen::Slot11Body),  // 11
        SLOT(CMemoryUnitScreen::OnPopupResultBody),  // 12
        SLOT(ScreenNo13),  // 13
        SLOT(ScreenNo14),  // 14
        SLOT(CMenuScreen::Slot15Body),  // 15
    },
};

// 0007bfb8
const VTable<9> CUnitChooserHandler_table = {
    CUnitChooserHandler_tableType,
    {
        PLAIN_SLOT(Adjust_8626a),  // 00
        SLOT(CUnitChooserHandler::HandleButtonBody),  // 01
        SLOT(CUnitChooserHandler::GetButtonHintBody),  // 02
        SLOT(CModalMessageHandler::Slot3Body),  // 03
        SLOT(CModalMessageHandler::Slot4Body),  // 04
        SLOT(CDefaultPopupHandler::Slot5Body),  // 05
        SLOT(CUnitChooserHandler::RefreshBody),  // 06
        PLAIN_SLOT(Adjust_8627e),  // 07
        SLOT(CDefaultPopupHandler::Slot8Body),  // 08
    },
};

// 0007bfec
const VTable<23> CUnitChooser_table = {
    CUnitChooser_tableType,
    {
        SLOT(CUnitChooser::DeletingDestructor),  // 00
        SLOT(CCommonControl::InitBody),  // 01
        SLOT(CCompositeControl::CreateChildrenBody),  // 02
        SLOT(CCompositeControl::DrawBody),  // 03
        SLOT(CUnitChooser::HandleInputBody),  // 04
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
        SLOT(CUnitChooser::SelectionChangedBody),  // 22
    },
};

// 0007c060
const VTable<9> CUnitActionsHandler_table = {
    CUnitActionsHandler_tableType,
    {
        PLAIN_SLOT(Adjust_86274),  // 00
        SLOT(CModalMessageHandler::HandleButtonBody),  // 01
        SLOT(CModalMessageHandler::GetButtonHintBody),  // 02
        SLOT(CModalMessageHandler::Slot3Body),  // 03
        SLOT(CModalMessageHandler::Slot4Body),  // 04
        SLOT(CDefaultPopupHandler::Slot5Body),  // 05
        SLOT(CUnitActionsHandler::RefreshBody),  // 06
        SLOT(CDefaultPopupHandler::Slot7Body),  // 07
        SLOT(CDefaultPopupHandler::Slot8Body),  // 08
    },
};

// 0007c094
const VTable<23> CUnitActions_table = {
    CUnitActions_tableType,
    {
        SLOT(CUnitActions::DeletingDestructor),  // 00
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
        SLOT(CUnitActions::SelectionChangedBody),  // 22
    },
};

extern "C" const void* const kMemoryUnitScreen = SLOT(CMemoryUnitScreen::Create);

extern "C" const void* const kUnitChooser = SLOT(CUnitChooser::Create);

extern "C" const void* const kUnitActions = SLOT(CUnitActions::Create);

void SetupUnitChooser(void* chooser, int kind, DWORD excluded)
{
    static_cast<CUnitChooser*>(chooser)->Setup(kind, excluded);
}
