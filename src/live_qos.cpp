// The Xbox Live network quality test: a control that names the back end, runs
// the test behind a progress bar and shows what it measured. Written from the
// console's binary.
#include "accounts.h"
#include "dialogs.h"
#include "popups.h"
#include "vtables.h"
#include "typeinfo.h"
#include "creators.h"
#include "theme_colours.h"

// The control is 4 bytes into the object; the object itself answers to the
// menu system for it.
class CQosTest {
public:
    CQosTest* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    void Finish(void* context);
    void UnusedBody(int value);
    bool HandleButtonBody(int button);
    int GetButtonHintBody(int kind);
    void RefreshBody();
    void ShowResult(HRESULT result);
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CCompositeControl** created);

    CCompositeControl* Control()
    {
        return reinterpret_cast<CCompositeControl*>(m_control);
    }

    void* const* m_table;                      // 00
    BYTE m_control[sizeof(CCompositeControl)];  // 04
    CTextControl* m_text;                      // 68
    BYTE m_unknown6c;                          // 6c
    DWORD m_unknown70;                         // 70
    XNQOSINFO m_measured;                      // 74
};

static_assert(sizeof(CQosTest) == 0x8C);

extern "C" int __stdcall QosWork(void* progress, void* context);
extern "C" int __stdcall QosWork(void* progress, void* context)
{
    return TestLiveConnection(static_cast<CProgressControl*>(progress),
                              &static_cast<CQosTest*>(context)->m_measured);
}

extern "C" void __stdcall QosDone(int result, void* context);
extern "C" void __stdcall QosDone(int result, void* context)
{
    static_cast<CQosTest*>(context)->ShowResult(result);
}

extern "C" void __stdcall QosDismissed(int result, void* context);
extern "C" void __stdcall QosDismissed(int, void*) {}

CQosTest* CQosTest::Construct()
{
    Control()->Construct();
    *reinterpret_cast<void* const**>(m_control) = CQosTestControl_vtable;
    m_text = nullptr;
    m_unknown6c = 0;
    m_unknown70 = 0;
    m_table = CQosTest_vtable;
    return this;
}

void CQosTest::Destruct()
{
    Control()->CCompositeControl::Destruct();
}

void* CQosTest::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

void CQosTest::Finish(void* context)
{
    m_text = ControlAs<CTextControl>(Control()->FindChild(0x3E8, 1), CTextControl_type);
    if (!m_text)
        return;
    wchar_t text[0x100];
    _snwprintf(text, 0x100, LookupString(context, 0x90), ClusterName());
    text[0xFF] = 0;
    m_text->SetText(text, 0);
}

void CQosTest::UnusedBody(int) {}

bool CQosTest::HandleButtonBody(int button)
{
    if (button != 0 && button != 10)
        return false;
    ShowProgress(g_menuSystem, g_progressDescription, LocalisedString(0x91), nullptr,
                 LocalisedString(0x92), 1, reinterpret_cast<void*>(QosWork), this, this, QosDone);
    return true;
}

int CQosTest::GetButtonHintBody(int kind) { return kind == 0 ? 0x44 : 0; }

void CQosTest::RefreshBody()
{
    g_menuSystem->SetHelpText(LocalisedString(0x36C1), 0, colour::kText);
}

void CQosTest::ShowResult(HRESULT result)
{
    const wchar_t* cluster = ClusterName();
    const int dismissed = reinterpret_cast<int>(QosDismissed);
    if (result < 0) {
        ShowMessage(g_menuSystem, g_messageDescription, 0x94, 0, 0, dismissed, cluster,
                    LiveErrorName(result), result);
        return;
    }
    ShowMessage(g_menuSystem, g_messageDescription, 0x95, 0, 0, dismissed, cluster,
                m_measured.cProbesXmit, m_measured.cProbesRecv, m_measured.wRttMinInMsecs,
                m_measured.wRttMedInMsecs, m_measured.dwDnBitsPerSec * 0.001,
                m_measured.dwUpBitsPerSec * 0.001);
}

HRESULT __stdcall CQosTest::Create(void* context, const ControlDescription* description,
                                    CCompositeControl** created)
{
    *created = nullptr;
    void* memory = xs_new(sizeof(CQosTest));
    CQosTest* test = memory ? static_cast<CQosTest*>(memory)->Construct() : nullptr;
    if (!test)
        return E_OUTOFMEMORY;

    CCompositeControl* control = test->Control();
    HRESULT hr = control->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = control->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr)) {
        test->Finish(context);
        *created = control;
    } else {
        control->Destroy(1);
    }
    return hr;
}

// -- virtual tables, slot for slot as the console's ------------------------------

extern "C" const char CQosTestControl_tableType[];
extern "C" const char CQosTest_tableType[];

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

ADJUSTOR(Adjust_86292, 4, &CQosTest::DeletingDestructor)

// 0007cb10
const VTable<4> CQosTest_table = {
    CQosTest_tableType,
    {
        SLOT(CQosTest::UnusedBody),  // 00
        SLOT(CQosTest::HandleButtonBody),  // 01
        SLOT(CQosTest::GetButtonHintBody),  // 02
        SLOT(CQosTest::RefreshBody),  // 03
    },
};

// 0007cb2c
const VTable<22> CQosTestControl_table = {
    CQosTestControl_tableType,
    {
        PLAIN_SLOT(Adjust_86292),  // 00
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

extern "C" const void* const kQosTest = SLOT(CQosTest::Create);
