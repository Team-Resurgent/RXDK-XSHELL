// What the launcher remembers from one run to the next, kept as text in
// y:\xlaunch.ini. Written from the console's binary.
#pragma once

#include <xtl.h>


// The block at g_settings.
struct CSavedSettings {
    wchar_t language[0x18];        // 000
    wchar_t selectedProgram[0x104];  // 030
    wchar_t lastGamertag[0x10];    // 238
    bool safeArea;                 // 258
    bool hdtvSafeArea;             // 259
    DWORD memoryUnit;              // 25c
    DWORD memoryUnitAction;        // 260
    DWORD accountOption;           // 264
    bool restartOnLanguage;        // 268
    bool expandedView;             // 269
    bool noIconView;               // 26a

    void Clear();
    void Load();
    void Save();
    void Reset();  // to nothing remembered

    // Each of these saves only when something changed.
    void SetLanguage(const wchar_t* name);
    void SetLastGamertag(const wchar_t* name);
    void SetMemoryUnit(DWORD id);
    void SetMemoryUnitAction(DWORD id);
    void SetAccountOption(DWORD option);
    void SetSafeArea(BYTE on);
    void SetHdtvSafeArea(BYTE on);
    void SetExpandedView(BYTE on);
    void SetNoIconView(BYTE on);

private:
    void Read(wchar_t* line);
};

inline CSavedSettings* AsSavedSettings(void* settings)
{
    return static_cast<CSavedSettings*>(settings);
}

extern "C" char g_settings[];
inline CSavedSettings* SavedBlock() { return AsSavedSettings(g_settings); }

static_assert(offsetof(CSavedSettings, selectedProgram) == 0x30);
static_assert(offsetof(CSavedSettings, safeArea) == 0x258);
static_assert(offsetof(CSavedSettings, memoryUnit) == 0x25c);
static_assert(offsetof(CSavedSettings, noIconView) == 0x26a);
