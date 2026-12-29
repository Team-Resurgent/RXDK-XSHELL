// The launcher language's pop-up with other names in its rows.
#include <xtl.h>

#include "choice_popup.h"
#include "controls.h"
#include "descriptions.h"
#include "list.h"
#include "vtables.h"

namespace {

void SetRowText(CCompositeControl* at, DWORD id, const wchar_t* text)
{
    CCommonControl* child = at->FindChild(id, 0xFFFFFFFF);
    if (CTextControl* control = ControlAs<CTextControl>(child, CTextControl_type))
        control->SetText(text, FALSE);
}

}  // namespace

CEnumEditControl* CChoicePopup::Make(const wchar_t* heading, const wchar_t* const* names,
                                     DWORD count, LONG rowWidth)
{
    if (control)
        return control;
    popup = LauncherLanguageValue_description[0];
    const ControlList* parts = static_cast<const ControlList*>(popup.childrenA);
    // Its title, the current choice and the list.
    title = *static_cast<const ControlDescription*>(parts->items[0]);
    list = *static_cast<const ControlDescription*>(parts->items[2]);
    const ListData* languages = static_cast<const ListData*>(list.childrenA);

    // A row is some text in a frame; both take the row's width.
    row = *static_cast<const ControlDescription*>(languages->children.items[0]);
    const ControlList* inRow = static_cast<const ControlList*>(row.childrenA);
    rowText = *static_cast<const ControlDescription*>(inRow->items[0]);
    rowFrame = *static_cast<const ControlDescription*>(inRow->items[1]);
    row.params.width = rowWidth;
    rowFrame.params.width = rowWidth;
    rowText.params.width = rowWidth - rowText.params.x;
    rowParts[0] = &rowText;
    rowParts[1] = &rowFrame;
    rowList = {2, rowParts};
    row.childrenA = &rowList;

    for (DWORD i = 0; i < count; ++i) {
        items[i] = row;
        items[i].params.id = i + 1;
        rows[i] = &items[i];
    }
    listData = {{count, rows}, languages->highlight};
    list.childrenA = &listData;
    popupParts[0] = &title;
    popupParts[1] = parts->items[1];
    popupParts[2] = &list;
    popupList = {3, popupParts};
    popup.childrenA = &popupList;

    CCommonControl* made;
    if (CreateControl(g_controlContext, &popup, &made) < 0)
        return nullptr;
    control = static_cast<CEnumEditControl*>(
        DynamicCast(made, 0, CCommonControl_type, CEnumEditControl_type, FALSE));
    if (!control)
        return nullptr;
    // The copied descriptions say "Language" and name languages; say ours.
    SetRowText(control, title.params.id, heading);
    for (DWORD i = 0; i < count; ++i) {
        CCommonControl* shown = control->m_list->FindChild(i + 1, 0xFFFFFFFF);
        CCompositeControl* text = static_cast<CCompositeControl*>(
            DynamicCast(shown, 0, CCommonControl_type, CCompositeControl_type, FALSE));
        if (text)
            SetRowText(text, 1, names[i]);
    }
    return control;
}
