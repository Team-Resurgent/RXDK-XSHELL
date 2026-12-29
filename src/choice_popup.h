// A pop-up list of names for XShell's own settings, made from the launcher
// language's.
#pragma once

#include <xtl.h>

#include "list.h"
#include "value_popups.h"

const DWORD kMostChoices = 32;

struct CChoicePopup {
    ControlDescription popup, title, list, row, rowText, rowFrame;
    ControlDescription items[kMostChoices];
    const void* popupParts[3];
    const void* rowParts[2];
    const void* rows[kMostChoices];
    ControlList popupList, rowList;
    ListData listData;
    CEnumEditControl* control;

    // Makes the control the first time it is asked for. A row's number is one
    // more than its name's place in `names`, and it is `rowWidth` wide.
    CEnumEditControl* Make(const wchar_t* heading, const wchar_t* const* names, DWORD count,
                           LONG rowWidth);
};
