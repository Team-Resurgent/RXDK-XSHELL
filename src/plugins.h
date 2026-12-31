// The "DXT Plugins" screen in Settings and Tools, which the console's XShell
// does not have: each of the debug monitor's plug-ins, on or off.
#pragma once

// Rows the screen can hold; descriptions.cpp makes one entry for each.
const int kMaxPlugins = 16;
const unsigned long kFirstPluginId = 0x110;  // no setting of the console's has these

// Sets how many of those entries the screen lists.
void SetPluginRows(unsigned long count);

// For value_menu_item.cpp: while anything on the screen has changed, its rows
// offer a reboot on Y.
extern "C" bool IsPluginSetting(const void* setting);
bool PluginsChanged();
