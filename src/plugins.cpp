// The "DXT Plugins" screen in Settings and Tools. The debug monitor loads every
// *.dxt in xE:\dxt as it starts, so a plug-in is switched off by renaming it to
// .dxt.off. xE: is the devkit folder of the Programs Folder's drive.
#include <new>
#include <string.h>
#include <wchar.h>

#include <xtl.h>
#include <xbdm.h>

#include "plugins.h"
#include "programs_drive.h"
#include "settings.h"
#include "sounds.h"
#include "theme_colours.h"
#include "vtables.h"

extern "C" const char PluginValue_tableDataType[];
extern "C" const char PluginValue_toggleTableDataType[];

namespace {

const size_t kNameSize = 43;  // FATX names are 42 characters at most
const char kOff[] = ".off";

struct Plugin {
    char file[kNameSize];  // without .off
    bool on;
    bool wasOn;  // as XShell found it
    bool loaded;  // by the monitor, which lists it with its modules
};

Plugin s_plugins[kMaxPlugins];
int s_count;
char s_folder[32];

bool EndsWith(const char* name, size_t length, const char* end)
{
    const size_t size = strlen(end);
    return length > size && !_stricmp(name + length - size, end);
}

// Notes which plug-ins the monitor has among its modules. One renamed to
// .dxt.off since the console started is still there.
void FindLoaded()
{
    PDM_WALK_MODULES walk = nullptr;
    DMN_MODLOAD module;
    while (DmWalkLoadedModules(&walk, &module) == XBDM_NOERR) {
        for (int i = 0; i < s_count; ++i) {
            if (!_stricmp(module.Name, s_plugins[i].file))
                s_plugins[i].loaded = true;
        }
    }
    if (walk)
        DmCloseLoadedModules(walk);
}

// The plug-ins in the folder, by name.
void Scan()
{
    // "c:\devkit\*" less its star.
    const char* pattern = ProgramsPattern();
    _snprintf(s_folder, sizeof(s_folder) - 1, "%.*sdxt\\",
              static_cast<int>(strlen(pattern) - 1), pattern);
    char all[40] = {};
    _snprintf(all, sizeof(all) - 1, "%s*", s_folder);

    s_count = 0;
    WIN32_FIND_DATAA found;
    const HANDLE find = FindFirstFileA(all, &found);
    if (find == INVALID_HANDLE_VALUE)
        return;
    do {
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            continue;
        size_t length = strlen(found.cFileName);
        if (length >= kNameSize)
            continue;
        const bool off = EndsWith(found.cFileName, length, ".dxt.off");
        if (off)
            length -= strlen(kOff);
        else if (!EndsWith(found.cFileName, length, ".dxt"))
            continue;

        Plugin plugin = {};
        memcpy(plugin.file, found.cFileName, length);
        plugin.on = plugin.wasOn = !off;
        int at = s_count;
        while (at > 0 && _stricmp(plugin.file, s_plugins[at - 1].file) < 0) {
            s_plugins[at] = s_plugins[at - 1];
            --at;
        }
        s_plugins[at] = plugin;
        ++s_count;
    } while (s_count < kMaxPlugins && FindNextFileA(find, &found));
    FindClose(find);
}

bool Rename(const Plugin& plugin)
{
    char with[64] = {}, without[64] = {};
    _snprintf(without, sizeof(without) - 1, "%s%s", s_folder, plugin.file);
    _snprintf(with, sizeof(with) - 1, "%s%s", without, kOff);
    return plugin.on ? MoveFileA(without, with) != 0 : MoveFileA(with, without) != 0;
}

class CPluginValue : public CValueItem {
public:
    const wchar_t* TitleText() { return m_name; }
    void Help()
    {
        g_menuSystem->SetHelpText(s_count ? L"Takes effect at the next reboot"
                                          : L"Put .dxt files in the devkit\\dxt folder",
                                  0, colour::kText);
    }
    bool FormatBody(wchar_t* text, DWORD* count)
    {
        const DWORD size = *count;
        if (!size)
            return true;
        const wchar_t* value = L"";
        if (m_row < s_count) {
            const Plugin& plugin = s_plugins[m_row];
            if (plugin.on && plugin.wasOn)
                value = plugin.loaded ? L"On, loaded" : L"On, not loaded";
            else if (plugin.on)
                value = L"On after reboot";
            else if (plugin.wasOn)
                value = L"Off after reboot";
            else
                value = plugin.loaded ? L"Off, still loaded" : L"Off";
        }
        wcsncpy(text, value, size - 1);
        text[size - 1] = 0;
        *count = static_cast<DWORD>(wcslen(text));
        return true;
    }
    bool SetTextBody(const wchar_t*) { return false; }
    DWORD StateBody() { return s_count ? 0 : 1; }  // locked when there are none
    CPopupHandler* HandlerBody() { return nullptr; }

    void* const* m_toggle;  // the CToggleableValue base
    int m_row;
    wchar_t m_name[kNameSize];
};

// A on a row, entered with the address of the toggle base.
struct CPluginToggle {
    void ToggleBody(int)
    {
        CPluginValue* row = reinterpret_cast<CPluginValue*>(reinterpret_cast<char*>(this) -
                                                            sizeof(CValueItem));
        if (row->m_row >= s_count)
            return;
        Plugin& plugin = s_plugins[row->m_row];
        if (Rename(plugin)) {
            plugin.on = !plugin.on;
            row->NotifyChanged();
        } else {
            PlayErrorSound(g_sounds);
            g_menuSystem->SetHelpText(L"Could not rename the file (is its name too long?)", 0,
                                      colour::kWarningText);
        }
    }
};

}  // namespace

bool PluginsChanged()
{
    for (int i = 0; i < s_count; ++i) {
        if (s_plugins[i].on != s_plugins[i].wasOn)
            return true;
    }
    return false;
}

extern "C" bool IsPluginSetting(const void* setting)
{
    extern const VTable<9> PluginValue_tableData;
    return *static_cast<void* const* const*>(setting) == PluginValue_tableData.slot;
}

// The compiler needs these pointed at before SLOT, being only declared here.
SEEN(&CValueItem::CheckTextBody);
SEEN(&CValueItem::ResetBody);

extern "C" void RegisterPluginSettings();
extern "C" void RegisterPluginSettings()
{
    extern const VTable<9> PluginValue_tableData;
    extern const VTable<1> PluginValue_toggleTableData;
    Scan();
    FindLoaded();
    const int rows = s_count ? s_count : 1;
    for (int row = 0; row < rows; row++) {
        void* memory = xs_new(sizeof(CPluginValue));
        if (!memory)
            return;
        CPluginValue* setting = static_cast<CPluginValue*>(memory);
        setting->CValueItem::Construct();
        *reinterpret_cast<void* const**>(setting) = PluginValue_tableData.slot;
        setting->m_toggle = PluginValue_toggleTableData.slot;
        setting->m_row = row;
        if (s_count) {
            MultiByteToWideChar(CP_ACP, 0, s_plugins[row].file, -1, setting->m_name, kNameSize);
            setting->m_name[kNameSize - 1] = 0;
        } else {
            wcscpy(setting->m_name, L"No plug-ins found");
        }
        setting->Register(kFirstPluginId + row, 0, 0, 0);
    }
    SetPluginRows(rows);
}

extern const VTable<9> PluginValue_tableData = {
    PluginValue_tableDataType,
    {
        SLOT(CPluginValue::TitleText),   // 00
        SLOT(CPluginValue::Help),        // 01
        SLOT(CPluginValue::TitleText),   // 02  the caption
        SLOT(CPluginValue::FormatBody),  // 03
        SLOT(CPluginValue::SetTextBody), // 04
        SLOT(CPluginValue::StateBody),   // 05
        SLOT(CValueItem::CheckTextBody), // 06
        SLOT(CValueItem::ResetBody),     // 07
        SLOT(CPluginValue::HandlerBody), // 08
    },
};

extern const VTable<1> PluginValue_toggleTableData = {
    PluginValue_toggleTableDataType,
    {
        SLOT(CPluginToggle::ToggleBody),  // 00
    },
};
