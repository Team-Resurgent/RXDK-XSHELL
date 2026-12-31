// CMenuSystem: turns gamepad state into button presses with auto-repeat, and
// keeps the current screen and the stack of pop-ups over it.
#include "menu.h"
#include "tables.h"
#include "vtables.h"
#include "typeinfo.h"
#include "theme_colours.h"
#include "screensaver.h"


CMenuSystem* CMenuSystem::Construct(LONG width, LONG height)
{
    m_width = width;
    m_height = height;
    *reinterpret_cast<void* const**>(this) = CMenuSystem_vtable;
    m_unknown04 = 0;
    m_screen = nullptr;
    m_popup = nullptr;
    m_repeatInput = kNoInput;
    m_repeatCount = 0;
    m_nextRepeat = 0;
    m_analogThreshold = 30;
    m_stickThreshold = 20000;
    m_idle = true;
    m_titleStale = true;
    m_helpFlag = 0;
    m_helpStale = true;
    m_helpColour = colour::kText;
    for (int i = 0; i < kInputs; i++)
        m_held[i] = false;
    SetHelpText(nullptr, 0, colour::kText);
    return this;
}

// The first repeat comes after 300 ms, then they speed up.
int __stdcall CMenuSystem::NextRepeat(int now, unsigned count)
{
    if (count == 0)
        return now + 300;
    if (count < 10)
        return now + 100;
    if (count < 30)
        return now + 35;
    return now + 15;
}

// Sets the four directions of a stick, starting at `first`: up, down, right,
// left, up-left, up-right, down-left, down-right.
static void StickDirection(bool* held, int first, int x, int y, int threshold)
{
    enum { kUp, kDown, kRight, kLeft, kUpLeft, kUpRight, kDownLeft, kDownRight };
    const bool right = x > threshold;
    const bool up = y > threshold;
    const bool down = y < -threshold;
    int direction;
    if (x < -threshold)
        direction = up ? kUpLeft : down ? kDownLeft : kLeft;
    else if (right)
        direction = up ? kUpRight : down ? kDownRight : kRight;
    else if (up)
        direction = kUp;
    else if (down)
        direction = kDown;
    else
        return;
    held[first + direction] = true;
}

bool CMenuSystem::HandlePadsBody(const PadState* const* pads)
{
    bool held[kInputs] = {};
    for (int port = 0; port < 4; port++) {
        const PadState* pad = pads[port];
        if (!pad)
            continue;
        for (int i = 0; i < 8; i++) {
            if (pad->analog[i] > m_analogThreshold)
                held[i] = true;
        }
        switch (pad->buttons & 0xF) {  // D-pad bits: 1 up, 2 down, 4 left, 8 right
        case 1: held[12] = true; break;
        case 2: held[13] = true; break;
        case 8: held[14] = true; break;
        case 4: held[15] = true; break;
        case 5: held[16] = true; break;
        case 9: held[17] = true; break;
        case 6: held[18] = true; break;
        case 10: held[19] = true; break;
        }
        if (pad->buttons & 0x80)
            held[8] = true;
        if (pad->buttons & 0x40)
            held[9] = true;
        if (pad->buttons & 0x10)
            held[10] = true;
        if (pad->buttons & 0x20)
            held[11] = true;
        StickDirection(held, 12, pad->leftX, pad->leftY, m_stickThreshold);
        StickDirection(held, 20, pad->rightX, pad->rightY, m_stickThreshold);
    }

    bool any = false;
    for (int i = 0; i < kInputs; i++)
        any = any || held[i];
    // The press that wakes the screen does nothing else.
    if (ScreensaverInput(any)) {
        for (int i = 0; i < kInputs; i++)
            m_held[i] = held[i];
        m_repeatInput = kNoInput;
        m_idle = false;
        return false;
    }

    const int now = static_cast<int>(GetTickCount());
    int pressed = kNoInput;
    bool idle = true;
    for (int i = 0; i < kInputs; i++) {
        if (held[i])
            idle = false;
        if (m_held[i]) {
            if (!held[i] && i == m_repeatInput)
                m_repeatInput = kNoInput;
        } else if (held[i]) {
            pressed = i;
        }
        m_held[i] = held[i];
    }
    m_idle = idle;

    if (pressed != kNoInput) {
        m_repeatCount = 0;
        m_repeatInput = pressed;
        m_nextRepeat = NextRepeat(now, 0);
        return HandleButton(pressed);
    }
    if (m_repeatInput != kNoInput && now > m_nextRepeat) {
        m_nextRepeat = NextRepeat(now, ++m_repeatCount);
        return HandleButton(m_repeatInput);
    }
    return false;
}

int CMenuSystem::GetButtonHintBody(int kind)
{
    if (m_popup)
        return m_popup->handler->GetButtonHint(kind);
    return m_screen ? m_screen->GetButtonHint(kind) : 0;
}

bool CMenuSystem::HandleButtonBody(int button)
{
    if (m_popup) {
        int result = button;
        const bool handled = m_popup->handler->HandleButton(button, &result);
        if (result)
            DismissPopup(result);
        return handled;
    }
    return m_screen ? m_screen->HandleButton(button) : false;
}

// Only the pop-up at the bottom of the stack is drawn.
void CMenuSystem::DrawBody(void* context)
{
    if (Popup* popup = m_popup) {
        while (popup->next)
            popup = popup->next;
        popup->control->Draw(context);
    } else if (m_screen) {
        m_screen->Draw(context);
    }
}

// Pop-ups see input from the bottom of the stack up.
static void PopupInput(Popup* popup, void* a, DWORD b)
{
    if (popup->next)
        PopupInput(popup->next, a, b);
    popup->control->HandleInput(a, reinterpret_cast<void*>(b));
}

void CMenuSystem::HandleInputBody(void* a, DWORD b)
{
    if (m_popup) {
        b |= 0x80000000;  // tells the screen underneath it is covered
        PopupInput(m_popup, a, b);
    }
    if (m_screen)
        m_screen->HandleInput(a, b);
}

bool CMenuSystem::BackBody()
{
    DismissAllPopups();
    CMenuScreen* parent = m_screen->Parent();
    return parent ? SetScreen(parent) : false;
}

bool CMenuSystem::SetScreenBody(CMenuScreen* screen)
{
    DismissAllPopups();
    if (m_screen)
        m_screen->OnLeave();
    m_screen = screen;
    m_screen->OnEnter();
    m_screen->Refresh();
    m_repeatInput = kNoInput;
    m_titleStale = true;
    return true;
}

bool CMenuSystem::ShowPopup(CPopupHandler* handler, void* context, PopupCallback callback, bool owns)
{
    m_repeatInput = kNoInput;
    Popup* popup = static_cast<Popup*>(xs_new(sizeof(Popup)));
    if (popup) {
        popup->control = static_cast<CCommonControl*>(
            DynamicCast(handler, 0, CInteractiveControl_type, CCommonControl_type, FALSE));
        if (popup->control) {
            popup->control->SetOrigin(m_width, m_height);
            popup->context = context;
            popup->callback = callback;
            popup->handler = handler;
            popup->ownsHandler = owns;
            popup->next = m_popup;
            m_popup = popup;
            popup->handler->Refresh();
            return true;
        }
        xs_delete(popup);
    }
    if (owns && handler)
        handler->Destroy(1);
    return false;
}

void CMenuSystem::DismissPopup(int result)
{
    m_repeatInput = kNoInput;
    Popup* popup = m_popup;
    PopupCallback callback = popup->callback;
    if (!callback && popup->next)
        callback = popup->next->callback;
    void* context = popup->context;
    Popup* next = popup->next;
    if (popup->ownsHandler && popup->handler)
        popup->handler->Destroy(1);
    xs_delete(m_popup);
    m_popup = next;

    if (callback)
        callback(result, context);
    else if (m_screen)
        m_screen->OnPopupResult(result, context);

    if (m_popup)
        m_popup->handler->Refresh();
    else
        m_screen->Refresh();
}

void CMenuSystem::DismissAllPopups()
{
    while (m_popup)
        DismissPopup(0);
}

bool CMenuSystem::Query3()
{
    if (m_popup)
        return m_popup->handler->Slot3();
    return m_screen ? m_screen->Slot13() : false;
}

bool CMenuSystem::Query4()
{
    if (m_popup)
        return m_popup->handler->Slot4();
    return m_screen ? m_screen->Slot14() : false;
}

int CMenuSystem::Query5()
{
    if (m_popup)
        return m_popup->handler->Slot5();
    return m_screen ? m_screen->Slot15() : 0;
}

const wchar_t* CMenuSystem::Title()
{
    m_titleStale = false;
    return m_screen ? m_screen->Title() : g_emptyTitle;
}

void CMenuSystem::SetHelpText(const wchar_t* text, BYTE flag, DWORD colour)
{
    m_helpColour = colour;
    if (!text) {
        m_help[0] = 0;
    } else {
        wcsncpy(m_help, text, 0x105);
        m_help[0x104] = 0;
    }
    m_helpStale = true;
    m_helpFlag = flag;
}

void CMenuSystem::SetHelpTextNarrow(const char* text, BYTE flag, DWORD colour)
{
    m_helpColour = colour;
    if (!text) {
        m_help[0] = 0;
    } else {
        _snwprintf(m_help, 0x105, g_narrowFormat, text);
        m_help[0x104] = 0;
    }
    m_helpFlag = flag;
    m_helpStale = true;
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CMenuSystem_tableType[];

// 0007be9c
const VTable<7> CMenuSystem_table = {
    CMenuSystem_tableType,
    {
        SLOT(CMenuSystem::HandlePadsBody),  // 00
        SLOT(CMenuSystem::GetButtonHintBody),  // 01
        SLOT(CMenuSystem::HandleButtonBody),  // 02
        SLOT(CMenuSystem::DrawBody),  // 03
        SLOT(CMenuSystem::HandleInputBody),  // 04
        SLOT(CMenuSystem::BackBody),  // 05
        SLOT(CMenuSystem::SetScreenBody),  // 06
    },
};
