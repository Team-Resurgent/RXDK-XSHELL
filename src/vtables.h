// XShell's virtual tables. Each is defined with its class, slot for slot as the
// console's binary has it, and NAME_vtable is what an object points at. Objects
// have their table stored by hand, so the order of the slots is what calls rely on.
#pragma once

// DynamicCast reads the word before a table to learn the object's type. It
// points at run-time type information, or is null for a class without any.
// A slot holding a member function, or a plain one.
#define SLOT(method) __builtin_function_start(&method)
#define PLAIN_SLOT(function) reinterpret_cast<void*>(&function)
// The compiler crashes on the first for a member function it has only seen
// declared, unless the file has formed a pointer to it first: this does.
#define SEEN_AS(method, line) __attribute__((used)) static const auto seen##line = method
#define SEEN_LINE(method, line) SEEN_AS(method, line)
#define SEEN(method) SEEN_LINE(method, __COUNTER__)
// A secondary table's entry moves `this` back to the start of the object.
#define ADJUSTOR(name, bytes, method)                                  \
    extern "C" __declspec(naked) void name()                           \
    {                                                                  \
        __asm__("subl $" #bytes ", %%ecx\n\tjmp %P0"                    \
                :: "i"(__builtin_function_start(method)));             \
    }

// Stands where a class has no method of its own; calling it is a bug.
extern "C" void PureCall();

template <int N>
struct VTable {
    const void* typeInfo;
    void* slot[N];
};

extern "C" const VTable<14> CCommonControl_table;
inline constexpr void* const* CCommonControl_vtable = CCommonControl_table.slot;
extern "C" const VTable<22> CCompositeControl_table;
inline constexpr void* const* CCompositeControl_vtable = CCompositeControl_table.slot;
extern "C" const VTable<19> CStdMenuScreen_table;
inline constexpr void* const* CStdMenuScreen_vtable = CStdMenuScreen_table.slot;
extern "C" const VTable<9> CPopupHandler_table;
inline constexpr void* const* CPopupHandler_vtable = CPopupHandler_table.slot;
extern "C" const VTable<19> CCertToolsMenuScreen_table;
inline constexpr void* const* CCertToolsMenuScreen_vtable = CCertToolsMenuScreen_table.slot;
extern "C" const VTable<9> CModalMessageHandler_table;
inline constexpr void* const* CModalMessageHandler_vtable = CModalMessageHandler_table.slot;
extern "C" const VTable<23> CModalMessageControl_table;
inline constexpr void* const* CModalMessageControl_vtable = CModalMessageControl_table.slot;
extern "C" const VTable<9> CChooseUtilityPartitionHandler_table;
inline constexpr void* const* CChooseUtilityPartitionHandler_vtable = CChooseUtilityPartitionHandler_table.slot;
extern "C" const VTable<23> CChooseUtilityPartition_table;
inline constexpr void* const* CChooseUtilityPartition_vtable = CChooseUtilityPartition_table.slot;
extern "C" const VTable<9> CChooseSavedGameTitleDirHandler_table;
inline constexpr void* const* CChooseSavedGameTitleDirHandler_vtable = CChooseSavedGameTitleDirHandler_table.slot;
extern "C" const VTable<23> CChooseSavedGameTitleDir_table;
inline constexpr void* const* CChooseSavedGameTitleDir_vtable = CChooseSavedGameTitleDir_table.slot;
extern "C" const VTable<9> ValueItem_baseTableData;
inline constexpr void* const* ValueItem_baseTable = ValueItem_baseTableData.slot;
extern "C" const VTable<11> IntegerValue_tableData;
inline constexpr void* const* IntegerValue_table = IntegerValue_tableData.slot;
extern "C" const VTable<10> ChecksumValue_tableData;
inline constexpr void* const* ChecksumValue_table = ChecksumValue_tableData.slot;
extern "C" const VTable<10> EepromChecksum_tableData;
inline constexpr void* const* EepromChecksum_table = EepromChecksum_tableData.slot;
extern "C" const VTable<10> FactoryChecksum_tableData;
inline constexpr void* const* FactoryChecksum_table = FactoryChecksum_tableData.slot;
extern "C" const VTable<10> UserChecksum_tableData;
inline constexpr void* const* UserChecksum_table = UserChecksum_tableData.slot;
extern "C" const VTable<10> EncryptedChecksum_tableData;
inline constexpr void* const* EncryptedChecksum_table = EncryptedChecksum_tableData.slot;
extern "C" const VTable<9> CDateTimeHandler_table;
inline constexpr void* const* CDateTimeHandler_vtable = CDateTimeHandler_table.slot;
extern "C" const VTable<22> CDateTimeControl_table;
inline constexpr void* const* CDateTimeControl_vtable = CDateTimeControl_table.slot;
extern "C" const VTable<3> CEnumListener_table;
inline constexpr void* const* CEnumListener_vtable = CEnumListener_table.slot;
extern "C" const VTable<9> CEnumEditHandler_table;
inline constexpr void* const* CEnumEditHandler_vtable = CEnumEditHandler_table.slot;
extern "C" const VTable<22> CEnumEditControl_table;
inline constexpr void* const* CEnumEditControl_vtable = CEnumEditControl_table.slot;
extern "C" const VTable<12> EnumValue_tableData;
inline constexpr void* const* EnumValue_table = EnumValue_tableData.slot;
extern "C" const VTable<19> CLaunchMenu_table;
inline constexpr void* const* CLaunchMenu_vtable = CLaunchMenu_table.slot;
extern "C" const VTable<16> CLiveToolsClearConfig_table;
inline constexpr void* const* CLiveToolsClearConfig_vtable = CLiveToolsClearConfig_table.slot;
extern "C" const VTable<16> CLiveToolsCreateAccount_table;
inline constexpr void* const* CLiveToolsCreateAccount_vtable = CLiveToolsCreateAccount_table.slot;
extern "C" const VTable<19> CLiveToolsManageAccounts_table;
inline constexpr void* const* CLiveToolsManageAccounts_vtable = CLiveToolsManageAccounts_table.slot;
extern "C" const VTable<16> CLiveToolsDeleteAllAccounts_table;
inline constexpr void* const* CLiveToolsDeleteAllAccounts_vtable = CLiveToolsDeleteAllAccounts_table.slot;
extern "C" const VTable<9> CSetUserAccountHandler_table;
inline constexpr void* const* CSetUserAccountHandler_vtable = CSetUserAccountHandler_table.slot;
extern "C" const VTable<23> CSetUserAccountCtrl_table;
inline constexpr void* const* CSetUserAccountCtrl_vtable = CSetUserAccountCtrl_table.slot;
extern "C" const VTable<9> CChooseManageAccountHandler_table;
inline constexpr void* const* CChooseManageAccountHandler_vtable = CChooseManageAccountHandler_table.slot;
extern "C" const VTable<23> CChooseManageAccountCtrl_table;
inline constexpr void* const* CChooseManageAccountCtrl_vtable = CChooseManageAccountCtrl_table.slot;
extern "C" const VTable<10> PasscodeValue_tableData;
inline constexpr void* const* PasscodeValue_table = PasscodeValue_tableData.slot;
extern "C" const VTable<9> StringValue_tableData;
inline constexpr void* const* StringValue_table = StringValue_tableData.slot;
extern "C" const VTable<7> CMenuSystem_table;
inline constexpr void* const* CMenuSystem_vtable = CMenuSystem_table.slot;
extern "C" const VTable<9> CProgressHandler_table;
inline constexpr void* const* CProgressHandler_vtable = CProgressHandler_table.slot;
extern "C" const VTable<22> CProgressControl_table;
inline constexpr void* const* CProgressControl_vtable = CProgressControl_table.slot;
extern "C" const VTable<16> CMemoryUnitScreen_table;
inline constexpr void* const* CMemoryUnitScreen_vtable = CMemoryUnitScreen_table.slot;
extern "C" const VTable<9> CUnitChooserHandler_table;
inline constexpr void* const* CUnitChooserHandler_vtable = CUnitChooserHandler_table.slot;
extern "C" const VTable<23> CUnitChooser_table;
inline constexpr void* const* CUnitChooser_vtable = CUnitChooser_table.slot;
extern "C" const VTable<9> CUnitActionsHandler_table;
inline constexpr void* const* CUnitActionsHandler_vtable = CUnitActionsHandler_table.slot;
extern "C" const VTable<23> CUnitActions_table;
inline constexpr void* const* CUnitActions_vtable = CUnitActions_table.slot;
extern "C" const VTable<9> DebugMachineName_tableData;
inline constexpr void* const* DebugMachineName_table = DebugMachineName_tableData.slot;
extern "C" const VTable<1> DebugIpConfig_toggleTableData;
inline constexpr void* const* DebugIpConfig_toggleTable = DebugIpConfig_toggleTableData.slot;
extern "C" const VTable<9> DebugIpConfig_tableData;
inline constexpr void* const* DebugIpConfig_table = DebugIpConfig_tableData.slot;
extern "C" const VTable<9> DebugIpAddress_tableData;
inline constexpr void* const* DebugIpAddress_table = DebugIpAddress_tableData.slot;
extern "C" const VTable<9> DebugSubnetMask_tableData;
inline constexpr void* const* DebugSubnetMask_table = DebugSubnetMask_tableData.slot;
extern "C" const VTable<9> DebugGateway_tableData;
inline constexpr void* const* DebugGateway_table = DebugGateway_tableData.slot;
extern "C" const VTable<9> DebugFactoryEA_tableData;
inline constexpr void* const* DebugFactoryEA_table = DebugFactoryEA_tableData.slot;
extern "C" const VTable<1> TitleIpConfig_toggleTableData;
inline constexpr void* const* TitleIpConfig_toggleTable = TitleIpConfig_toggleTableData.slot;
extern "C" const VTable<9> TitleIpConfig_tableData;
inline constexpr void* const* TitleIpConfig_table = TitleIpConfig_tableData.slot;
extern "C" const VTable<9> TitleIpAddress_tableData;
inline constexpr void* const* TitleIpAddress_table = TitleIpAddress_tableData.slot;
extern "C" const VTable<9> TitleSubnetMask_tableData;
inline constexpr void* const* TitleSubnetMask_table = TitleSubnetMask_tableData.slot;
extern "C" const VTable<9> TitleGateway_tableData;
inline constexpr void* const* TitleGateway_table = TitleGateway_tableData.slot;
extern "C" const VTable<1> TitleDNSConfig_toggleTableData;
inline constexpr void* const* TitleDNSConfig_toggleTable = TitleDNSConfig_toggleTableData.slot;
extern "C" const VTable<9> TitleDNSConfig_tableData;
inline constexpr void* const* TitleDNSConfig_table = TitleDNSConfig_tableData.slot;
extern "C" const VTable<9> TitlePrimaryDNS_tableData;
inline constexpr void* const* TitlePrimaryDNS_table = TitlePrimaryDNS_tableData.slot;
extern "C" const VTable<9> TitleSecondaryDNS_tableData;
inline constexpr void* const* TitleSecondaryDNS_table = TitleSecondaryDNS_tableData.slot;
extern "C" const VTable<1> TitlePPPOEConfig_toggleTableData;
inline constexpr void* const* TitlePPPOEConfig_toggleTable = TitlePPPOEConfig_toggleTableData.slot;
extern "C" const VTable<9> TitlePPPOEConfig_tableData;
inline constexpr void* const* TitlePPPOEConfig_table = TitlePPPOEConfig_tableData.slot;
extern "C" const VTable<9> TitlePPPOEUserName_tableData;
inline constexpr void* const* TitlePPPOEUserName_table = TitlePPPOEUserName_tableData.slot;
extern "C" const VTable<9> TitlePPPOEPassword_tableData;
inline constexpr void* const* TitlePPPOEPassword_table = TitlePPPOEPassword_tableData.slot;
extern "C" const VTable<9> TitlePPPOEServiceName_tableData;
inline constexpr void* const* TitlePPPOEServiceName_table = TitlePPPOEServiceName_tableData.slot;
extern "C" const VTable<9> TitleHostName_tableData;
inline constexpr void* const* TitleHostName_table = TitleHostName_tableData.slot;
extern "C" const VTable<9> TitleMACAddress_tableData;
inline constexpr void* const* TitleMACAddress_table = TitleMACAddress_tableData.slot;
extern "C" const VTable<9> TitleFactoryEA_tableData;
inline constexpr void* const* TitleFactoryEA_table = TitleFactoryEA_tableData.slot;
extern "C" const VTable<9> CPasscodeHandler_table;
inline constexpr void* const* CPasscodeHandler_vtable = CPasscodeHandler_table.slot;
extern "C" const VTable<22> CPasscodeCtrl_table;
inline constexpr void* const* CPasscodeCtrl_vtable = CPasscodeCtrl_table.slot;
extern "C" const VTable<4> CProgramItemEntry_table;
inline constexpr void* const* CProgramItemEntry_vtable = CProgramItemEntry_table.slot;
extern "C" const VTable<22> CProgramItem_table;
inline constexpr void* const* CProgramItem_vtable = CProgramItem_table.slot;
extern "C" const VTable<4> CSubMenuItem_item_table;
inline constexpr void* const* CSubMenuItem_item_vtable = CSubMenuItem_item_table.slot;
extern "C" const VTable<22> CSubMenuItem_table;
inline constexpr void* const* CSubMenuItem_vtable = CSubMenuItem_table.slot;
extern "C" const VTable<10> DateTimeValue_tableData;
inline constexpr void* const* DateTimeValue_table = DateTimeValue_tableData.slot;
extern "C" const VTable<12> TimeZoneValue_tableData;
inline constexpr void* const* TimeZoneValue_table = TimeZoneValue_tableData.slot;
extern "C" const VTable<12> UseDaylightSavings_tableData;
inline constexpr void* const* UseDaylightSavings_table = UseDaylightSavings_tableData.slot;
extern "C" const VTable<12> AutoLogonValue_tableData;
inline constexpr void* const* AutoLogonValue_table = AutoLogonValue_tableData.slot;
extern "C" const VTable<12> LanguageValue_tableData;
inline constexpr void* const* LanguageValue_table = LanguageValue_tableData.slot;
extern "C" const VTable<12> LauncherLanguageValue_tableData;
inline constexpr void* const* LauncherLanguageValue_table = LauncherLanguageValue_tableData.slot;
extern "C" const VTable<12> LauncherViewValue_tableData;
inline constexpr void* const* LauncherViewValue_table = LauncherViewValue_tableData.slot;
extern "C" const VTable<12> GameRegionValue_tableData;
inline constexpr void* const* GameRegionValue_table = GameRegionValue_tableData.slot;
extern "C" const VTable<12> AvRegionValue_tableData;
inline constexpr void* const* AvRegionValue_table = AvRegionValue_tableData.slot;
extern "C" const VTable<12> ScreenFormatValue_tableData;
inline constexpr void* const* ScreenFormatValue_table = ScreenFormatValue_tableData.slot;
extern "C" const VTable<12> Enable480PValue_tableData;
inline constexpr void* const* Enable480PValue_table = Enable480PValue_tableData.slot;
extern "C" const VTable<12> Enable720PValue_tableData;
inline constexpr void* const* Enable720PValue_table = Enable720PValue_tableData.slot;
extern "C" const VTable<12> Enable1080IValue_tableData;
inline constexpr void* const* Enable1080IValue_table = Enable1080IValue_tableData.slot;
extern "C" const VTable<12> EnablePAL60Value_tableData;
inline constexpr void* const* EnablePAL60Value_table = EnablePAL60Value_tableData.slot;
extern "C" const VTable<12> SpeakersValue_tableData;
inline constexpr void* const* SpeakersValue_table = SpeakersValue_tableData.slot;
extern "C" const VTable<12> EnableDolbyDigitalValue_tableData;
inline constexpr void* const* EnableDolbyDigitalValue_table = EnableDolbyDigitalValue_tableData.slot;
extern "C" const VTable<12> EnableDTSValue_tableData;
inline constexpr void* const* EnableDTSValue_table = EnableDTSValue_tableData.slot;
extern "C" const VTable<4> CQosTest_table;
inline constexpr void* const* CQosTest_vtable = CQosTest_table.slot;
extern "C" const VTable<22> CQosTestControl_table;
inline constexpr void* const* CQosTestControl_vtable = CQosTestControl_table.slot;
extern "C" const VTable<17> CValueMenuScreen_table;
inline constexpr void* const* CValueMenuScreen_vtable = CValueMenuScreen_table.slot;
extern "C" const VTable<3> ToggleItem_listenerTableData;
inline constexpr void* const* ToggleItem_listenerTable = ToggleItem_listenerTableData.slot;
extern "C" const VTable<4> ToggleItem_entryTableData;
inline constexpr void* const* ToggleItem_entryTable = ToggleItem_entryTableData.slot;
extern "C" const VTable<22> ToggleItem_controlTableData;
inline constexpr void* const* ToggleItem_controlTable = ToggleItem_controlTableData.slot;
extern "C" const VTable<3> ValueItem_listenerTableData;
inline constexpr void* const* ValueItem_listenerTable = ValueItem_listenerTableData.slot;
extern "C" const VTable<4> ValueItem_entryTableData;
inline constexpr void* const* ValueItem_entryTable = ValueItem_entryTableData.slot;
extern "C" const VTable<22> ValueItem_controlTableData;
inline constexpr void* const* ValueItem_controlTable = ValueItem_controlTableData.slot;
extern "C" const VTable<9> CKeyboardHandler_table;
inline constexpr void* const* CKeyboardHandler_vtable = CKeyboardHandler_table.slot;
extern "C" const VTable<22> CVirtualKeyboard_table;
inline constexpr void* const* CVirtualKeyboard_vtable = CVirtualKeyboard_table.slot;
extern "C" const VTable<16> CWipeScreen_table;
inline constexpr void* const* CWipeScreen_vtable = CWipeScreen_table.slot;
extern "C" const VTable<16> CRestoreScreen_table;
inline constexpr void* const* CRestoreScreen_vtable = CRestoreScreen_table.slot;
extern "C" const VTable<35> CHardDisk_table;
inline constexpr void* const* CHardDisk_vtable = CHardDisk_table.slot;
extern "C" const VTable<35> CStorage_table;
inline constexpr void* const* CStorage_vtable = CStorage_table.slot;
extern "C" const VTable<35> CMemoryUnit_table;
inline constexpr void* const* CMemoryUnit_vtable = CMemoryUnit_table.slot;
extern "C" const VTable<17> CTextControl_table;
inline constexpr void* const* CTextControl_vtable = CTextControl_table.slot;
extern "C" const VTable<22> CListControl_table;
inline constexpr void* const* CListControl_vtable = CListControl_table.slot;
extern "C" const VTable<22> CGridControl_table;
inline constexpr void* const* CGridControl_vtable = CGridControl_table.slot;
extern "C" const VTable<16> CImageControl_table;
inline constexpr void* const* CImageControl_vtable = CImageControl_table.slot;
extern "C" const VTable<16> CBitmapControl_table;
inline constexpr void* const* CBitmapControl_vtable = CBitmapControl_table.slot;
extern "C" const VTable<16> CTitleImageControl_table;
inline constexpr void* const* CTitleImageControl_vtable = CTitleImageControl_table.slot;
extern "C" const VTable<16> CTextureImageControl_table;
inline constexpr void* const* CTextureImageControl_vtable = CTextureImageControl_table.slot;
extern "C" const VTable<14> CFrameControl_table;
inline constexpr void* const* CFrameControl_vtable = CFrameControl_table.slot;
