// The type information DynamicCast reads, as Microsoft's compiler lays it out:
// each virtual table is preceded by a pointer to a Locator, which names the
// object's class and its bases. The values are the console's. A type's name is
// null where the console pointed at its own type_info table, which only typeid
// reads.
#include <xtl.h>

template <int N>
struct TypeDescriptor {
    void* vftable;
    void* spare;
    char name[N];
};

struct BaseClass {
    const void* type;
    DWORD contained;          // how many of the following bases are inside it
    LONG member, table, slot; // where it is in the object
    DWORD attributes;
};

struct Hierarchy {
    DWORD signature, attributes, count;
    const BaseClass* const* bases;
};

struct Locator {
    DWORD signature, offset, constructorOffset;
    const void* type;
    const Hierarchy* hierarchy;
};

extern "C" TypeDescriptor<21> CCommonControl_type = {nullptr, nullptr, ".?AVCCommonControl@@"};  // 001a7580

extern "C" TypeDescriptor<24> CCompositeControl_type = {nullptr, nullptr, ".?AVCCompositeControl@@"};  // 001a75a4

extern "C" TypeDescriptor<26> CInteractiveControl_type = {nullptr, nullptr, ".?AVCInteractiveControl@@"};  // 001a7610

extern "C" TypeDescriptor<30> CChooseUtilityPartition_type = {nullptr, nullptr, ".?AVCChooseUtilityPartition@@"};  // 001a7664

extern "C" TypeDescriptor<31> CChooseSavedGameTitleDir_type = {nullptr, nullptr, ".?AVCChooseSavedGameTitleDir@@"};  // 001a7694

extern "C" TypeDescriptor<16> CMenuItem_type = {nullptr, nullptr, ".?AVCMenuItem@@"};  // 001a76c4

extern "C" TypeDescriptor<19> CTextControl_type = {nullptr, nullptr, ".?AVCTextControl@@"};  // 001a76e0

extern "C" TypeDescriptor<27> CModalMessageControl_type = {nullptr, nullptr, ".?AVCModalMessageControl@@"};  // 001a7700

extern "C" TypeDescriptor<17> CValueItem_type = {nullptr, nullptr, ".?AVCValueItem@@"};  // 001a7794

extern "C" TypeDescriptor<23> CDateTimeControl_type = {nullptr, nullptr, ".?AVCDateTimeControl@@"};  // 001bc414

extern "C" TypeDescriptor<19> CGridControl_type = {nullptr, nullptr, ".?AVCGridControl@@"};  // 001bc43c

extern "C" TypeDescriptor<19> CListControl_type = {nullptr, nullptr, ".?AVCListControl@@"};  // 001bc45c

extern "C" TypeDescriptor<23> CEnumEditControl_type = {nullptr, nullptr, ".?AVCEnumEditControl@@"};  // 001bc4a0

extern "C" TypeDescriptor<19> CProgramItem_type = {nullptr, nullptr, ".?AVCProgramItem@@"};  // 001bc4ec

extern "C" TypeDescriptor<20> CFrameControl_type = {nullptr, nullptr, ".?AVCFrameControl@@"};  // 001bc52c

extern "C" TypeDescriptor<25> CMemoryAreaChooser_type = {nullptr, nullptr, ".?AVCMemoryAreaChooser@@"};  // 001bc63c

extern "C" TypeDescriptor<26> CSetUserAccountCtrl_type = {nullptr, nullptr, ".?AVCSetUserAccountCtrl@@"};  // 001bc664

extern "C" TypeDescriptor<23> CProgressControl_type = {nullptr, nullptr, ".?AVCProgressControl@@"};  // 001bc728

extern "C" TypeDescriptor<25> CMemoryUnitActions_type = {nullptr, nullptr, ".?AVCMemoryUnitActions@@"};  // 001bc7a0

extern "C" TypeDescriptor<23> CToggleableValue_type = {nullptr, nullptr, ".?AVCToggleableValue@@"};  // 001bc7dc

extern "C" TypeDescriptor<20> CPasscodeCtrl_type = {nullptr, nullptr, ".?AVCPasscodeCtrl@@"};  // 001bcb00

extern "C" TypeDescriptor<27> CTextureImageControl_type = {nullptr, nullptr, ".?AVCTextureImageControl@@"};  // 001bcb24

extern "C" TypeDescriptor<21> CBitmapControl_type = {nullptr, nullptr, ".?AVCBitmapControl@@"};  // 001bcb50

extern "C" TypeDescriptor<21> CAvRegionValue_type = {nullptr, nullptr, ".?AVCAvRegionValue@@"};  // 001bcd24

extern "C" TypeDescriptor<24> CEnablePAL60Value_type = {nullptr, nullptr, ".?AVCEnablePAL60Value@@"};  // 001bcde8

extern "C" TypeDescriptor<23> CVirtualKeyboard_type = {nullptr, nullptr, ".?AVCVirtualKeyboard@@"};  // 001bcf2c

namespace {

const BaseClass base082d08 = {&CCommonControl_type, 0, 0, -1, 0, 0};

const BaseClass* const bases082d24[] = {&base082d08};

const Hierarchy hierarchy082d2c = {0, 0, 1, bases082d24};

}  // namespace

extern "C" const Locator CCommonControl_tableType = {0, 0, 0, &CCommonControl_type, &hierarchy082d2c};  // 00082d40

namespace {

const BaseClass base082d58 = {&CCompositeControl_type, 1, 0, -1, 0, 0};

const BaseClass* const bases082d74[] = {&base082d58, &base082d08};

const Hierarchy hierarchy082d80 = {0, 0, 2, bases082d74};

}  // namespace

extern "C" const Locator CCompositeControl_tableType = {0, 0, 0, &CCompositeControl_type, &hierarchy082d80};  // 00082d94

extern "C" TypeDescriptor<21> CStdMenuScreen_type = {nullptr, nullptr, ".?AVCStdMenuScreen@@"};  // 001a75ec

namespace {

const BaseClass base082dfc = {&CStdMenuScreen_type, 1, 0, -1, 0, 0};

}  // namespace

extern "C" TypeDescriptor<18> CMenuScreen_type = {nullptr, nullptr, ".?AVCMenuScreen@@"};  // 001a75cc

namespace {

const BaseClass base082dac = {&CMenuScreen_type, 0, 0, -1, 0, 0};

const BaseClass* const bases082e18[] = {&base082dfc, &base082dac};

const Hierarchy hierarchy082e24 = {0, 0, 2, bases082e18};

}  // namespace

extern "C" const Locator CStdMenuScreen_tableType = {0, 0, 0, &CStdMenuScreen_type, &hierarchy082e24};  // 00082e38

namespace {

const BaseClass base082e50 = {&CInteractiveControl_type, 0, 0, -1, 0, 0};

const BaseClass* const bases082e6c[] = {&base082e50};

const Hierarchy hierarchy082e74 = {0, 0, 1, bases082e6c};

}  // namespace

extern "C" const Locator CPopupHandler_tableType = {0, 0, 0, &CInteractiveControl_type, &hierarchy082e74};  // 00082e88

extern "C" TypeDescriptor<27> CCertToolsMenuScreen_type = {nullptr, nullptr, ".?AVCCertToolsMenuScreen@@"};  // 001a7638

namespace {

const BaseClass base082ea0 = {&CCertToolsMenuScreen_type, 2, 0, -1, 0, 0};

const BaseClass* const bases082ebc[] = {&base082ea0, &base082dfc, &base082dac};

const Hierarchy hierarchy082ecc = {0, 0, 3, bases082ebc};

}  // namespace

extern "C" const Locator CCertToolsMenuScreen_tableType = {0, 0, 0, &CCertToolsMenuScreen_type, &hierarchy082ecc};  // 00082ee0

namespace {

const BaseClass base082f2c = {&CModalMessageControl_type, 3, 0, -1, 0, 0};

const BaseClass base082f10 = {&CInteractiveControl_type, 0, 100, -1, 0, 0};

const BaseClass* const bases082f48[] = {&base082f2c, &base082d58, &base082d08, &base082f10};

const Hierarchy hierarchy082f5c = {0, 1, 4, bases082f48};

}  // namespace

extern "C" const Locator CModalMessageHandler_tableType = {0, 100, 0, &CModalMessageControl_type, &hierarchy082f5c};  // 00082ef8

extern "C" const Locator CModalMessageControl_tableType = {0, 0, 0, &CModalMessageControl_type, &hierarchy082f5c};  // 00082f70

namespace {

const BaseClass base082fa0 = {&CChooseUtilityPartition_type, 4, 0, -1, 0, 0};

const BaseClass* const bases082fbc[] = {&base082fa0, &base082f2c, &base082d58, &base082d08, &base082f10};

const Hierarchy hierarchy082fd8 = {0, 1, 5, bases082fbc};

}  // namespace

extern "C" const Locator CChooseUtilityPartitionHandler_tableType = {0, 100, 0, &CChooseUtilityPartition_type, &hierarchy082fd8};  // 00082f88

extern "C" const Locator CChooseUtilityPartition_tableType = {0, 0, 0, &CChooseUtilityPartition_type, &hierarchy082fd8};  // 00082fec

namespace {

const BaseClass base08301c = {&CChooseSavedGameTitleDir_type, 4, 0, -1, 0, 0};

const BaseClass* const bases083038[] = {&base08301c, &base082f2c, &base082d58, &base082d08, &base082f10};

const Hierarchy hierarchy083054 = {0, 1, 5, bases083038};

}  // namespace

extern "C" const Locator CChooseSavedGameTitleDirHandler_tableType = {0, 100, 0, &CChooseSavedGameTitleDir_type, &hierarchy083054};  // 00083004

extern "C" const Locator CChooseSavedGameTitleDir_tableType = {0, 0, 0, &CChooseSavedGameTitleDir_type, &hierarchy083054};  // 00083068

namespace {

const BaseClass base083148 = {&CValueItem_type, 0, 0, -1, 0, 0};

const BaseClass* const bases083164[] = {&base083148};

const Hierarchy hierarchy08316c = {0, 0, 1, bases083164};

}  // namespace

extern "C" const Locator ValueItem_baseTableDataType = {0, 0, 0, &CValueItem_type, &hierarchy08316c};  // 00083180

extern "C" TypeDescriptor<20> CIntegerValue_type = {nullptr, nullptr, ".?AVCIntegerValue@@"};  // 001a77b4

namespace {

const BaseClass base083198 = {&CIntegerValue_type, 1, 0, -1, 0, 0};

const BaseClass* const bases0831b4[] = {&base083198, &base083148};

const Hierarchy hierarchy0831c0 = {0, 0, 2, bases0831b4};

}  // namespace

extern "C" const Locator IntegerValue_tableDataType = {0, 0, 0, &CIntegerValue_type, &hierarchy0831c0};  // 000831d4

extern "C" TypeDescriptor<21> CChecksumValue_type = {nullptr, nullptr, ".?AVCChecksumValue@@"};  // 001a77d8

namespace {

const BaseClass base0831ec = {&CChecksumValue_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083208[] = {&base0831ec, &base083148};

const Hierarchy hierarchy083214 = {0, 0, 2, bases083208};

}  // namespace

extern "C" const Locator ChecksumValue_tableDataType = {0, 0, 0, &CChecksumValue_type, &hierarchy083214};  // 00083228

extern "C" TypeDescriptor<22> CEEPROMChecksum_type = {nullptr, nullptr, ".?AVCEEPROMChecksum@@"};  // 001a77fc

namespace {

const BaseClass base083240 = {&CEEPROMChecksum_type, 2, 0, -1, 0, 0};

const BaseClass* const bases08325c[] = {&base083240, &base0831ec, &base083148};

const Hierarchy hierarchy08326c = {0, 0, 3, bases08325c};

}  // namespace

extern "C" const Locator EepromChecksum_tableDataType = {0, 0, 0, &CEEPROMChecksum_type, &hierarchy08326c};  // 00083280

extern "C" TypeDescriptor<23> CFactoryChecksum_type = {nullptr, nullptr, ".?AVCFactoryChecksum@@"};  // 001a7820

namespace {

const BaseClass base083298 = {&CFactoryChecksum_type, 2, 0, -1, 0, 0};

const BaseClass* const bases0832b4[] = {&base083298, &base0831ec, &base083148};

const Hierarchy hierarchy0832c4 = {0, 0, 3, bases0832b4};

}  // namespace

extern "C" const Locator FactoryChecksum_tableDataType = {0, 0, 0, &CFactoryChecksum_type, &hierarchy0832c4};  // 000832d8

extern "C" TypeDescriptor<20> CUserChecksum_type = {nullptr, nullptr, ".?AVCUserChecksum@@"};  // 001a7848

namespace {

const BaseClass base0832f0 = {&CUserChecksum_type, 2, 0, -1, 0, 0};

const BaseClass* const bases08330c[] = {&base0832f0, &base0831ec, &base083148};

const Hierarchy hierarchy08331c = {0, 0, 3, bases08330c};

}  // namespace

extern "C" const Locator UserChecksum_tableDataType = {0, 0, 0, &CUserChecksum_type, &hierarchy08331c};  // 00083330

extern "C" TypeDescriptor<25> CEncryptedChecksum_type = {nullptr, nullptr, ".?AVCEncryptedChecksum@@"};  // 001a786c

namespace {

const BaseClass base083348 = {&CEncryptedChecksum_type, 2, 0, -1, 0, 0};

const BaseClass* const bases083364[] = {&base083348, &base0831ec, &base083148};

const Hierarchy hierarchy083374 = {0, 0, 3, bases083364};

}  // namespace

extern "C" const Locator EncryptedChecksum_tableDataType = {0, 0, 0, &CEncryptedChecksum_type, &hierarchy083374};  // 00083388

namespace {

const BaseClass base0833b8 = {&CDateTimeControl_type, 3, 0, -1, 0, 0};

const BaseClass* const bases0833d4[] = {&base0833b8, &base082d58, &base082d08, &base082f10};

const Hierarchy hierarchy0833e8 = {0, 1, 4, bases0833d4};

}  // namespace

extern "C" const Locator CDateTimeHandler_tableType = {0, 100, 0, &CDateTimeControl_type, &hierarchy0833e8};  // 000833a0

extern "C" const Locator CDateTimeControl_tableType = {0, 0, 0, &CDateTimeControl_type, &hierarchy0833e8};  // 000833fc

namespace {

const BaseClass base0834b0 = {&CEnumEditControl_type, 4, 0, -1, 0, 0};

}  // namespace

extern "C" TypeDescriptor<21> CValueListener_type = {nullptr, nullptr, ".?AVCValueListener@@"};  // 001bc47c

namespace {

const BaseClass base083494 = {&CValueListener_type, 0, 104, -1, 0, 0};

const BaseClass* const bases0834cc[] = {&base0834b0, &base082d58, &base082d08, &base082f10, &base083494};

const Hierarchy hierarchy0834e8 = {0, 1, 5, bases0834cc};

}  // namespace

extern "C" const Locator CEnumListener_tableType = {0, 104, 0, &CEnumEditControl_type, &hierarchy0834e8};  // 00083464

extern "C" const Locator CEnumEditHandler_tableType = {0, 100, 0, &CEnumEditControl_type, &hierarchy0834e8};  // 0008347c

extern "C" const Locator CEnumEditControl_tableType = {0, 0, 0, &CEnumEditControl_type, &hierarchy0834e8};  // 000834fc

extern "C" TypeDescriptor<21> CEnumValueItem_type = {nullptr, nullptr, ".?AVCEnumValueItem@@"};  // 001bc4c8

namespace {

const BaseClass base083514 = {&CEnumValueItem_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083530[] = {&base083514, &base083148};

const Hierarchy hierarchy08353c = {0, 0, 2, bases083530};

}  // namespace

extern "C" const Locator EnumValue_tableDataType = {0, 0, 0, &CEnumValueItem_type, &hierarchy08353c};  // 00083550

extern "C" TypeDescriptor<18> CLaunchMenu_type = {nullptr, nullptr, ".?AVCLaunchMenu@@"};  // 001bc50c

namespace {

const BaseClass base083568 = {&CLaunchMenu_type, 2, 0, -1, 0, 0};

const BaseClass* const bases083584[] = {&base083568, &base082dfc, &base082dac};

const Hierarchy hierarchy083594 = {0, 0, 3, bases083584};

}  // namespace

extern "C" const Locator CLaunchMenu_tableType = {0, 0, 0, &CLaunchMenu_type, &hierarchy083594};  // 000835a8

extern "C" TypeDescriptor<28> CLiveToolsClearConfig_type = {nullptr, nullptr, ".?AVCLiveToolsClearConfig@@"};  // 001bc57c

namespace {

const BaseClass base0835c0 = {&CLiveToolsClearConfig_type, 1, 0, -1, 0, 0};

const BaseClass* const bases0835dc[] = {&base0835c0, &base082dac};

const Hierarchy hierarchy0835e8 = {0, 0, 2, bases0835dc};

}  // namespace

extern "C" const Locator CLiveToolsClearConfig_tableType = {0, 0, 0, &CLiveToolsClearConfig_type, &hierarchy0835e8};  // 000835fc

extern "C" TypeDescriptor<30> CLiveToolsCreateAccount_type = {nullptr, nullptr, ".?AVCLiveToolsCreateAccount@@"};  // 001bc5a8

namespace {

const BaseClass base083614 = {&CLiveToolsCreateAccount_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083630[] = {&base083614, &base082dac};

const Hierarchy hierarchy08363c = {0, 0, 2, bases083630};

}  // namespace

extern "C" const Locator CLiveToolsCreateAccount_tableType = {0, 0, 0, &CLiveToolsCreateAccount_type, &hierarchy08363c};  // 00083650

extern "C" TypeDescriptor<31> CLiveToolsManageAccounts_type = {nullptr, nullptr, ".?AVCLiveToolsManageAccounts@@"};  // 001bc5d8

namespace {

const BaseClass base083668 = {&CLiveToolsManageAccounts_type, 2, 0, -1, 0, 0};

const BaseClass* const bases083684[] = {&base083668, &base082dfc, &base082dac};

const Hierarchy hierarchy083694 = {0, 0, 3, bases083684};

}  // namespace

extern "C" const Locator CLiveToolsManageAccounts_tableType = {0, 0, 0, &CLiveToolsManageAccounts_type, &hierarchy083694};  // 000836a8

extern "C" TypeDescriptor<34> CLiveToolsDeleteAllAccounts_type = {nullptr, nullptr, ".?AVCLiveToolsDeleteAllAccounts@@"};  // 001bc608

namespace {

const BaseClass base0836c0 = {&CLiveToolsDeleteAllAccounts_type, 1, 0, -1, 0, 0};

const BaseClass* const bases0836dc[] = {&base0836c0, &base082dac};

const Hierarchy hierarchy0836e8 = {0, 0, 2, bases0836dc};

}  // namespace

extern "C" const Locator CLiveToolsDeleteAllAccounts_tableType = {0, 0, 0, &CLiveToolsDeleteAllAccounts_type, &hierarchy0836e8};  // 000836fc

namespace {

const BaseClass base08372c = {&CSetUserAccountCtrl_type, 4, 0, -1, 0, 0};

const BaseClass* const bases083748[] = {&base08372c, &base082f2c, &base082d58, &base082d08, &base082f10};

const Hierarchy hierarchy083764 = {0, 1, 5, bases083748};

}  // namespace

extern "C" const Locator CSetUserAccountHandler_tableType = {0, 100, 0, &CSetUserAccountCtrl_type, &hierarchy083764};  // 00083714

extern "C" const Locator CSetUserAccountCtrl_tableType = {0, 0, 0, &CSetUserAccountCtrl_type, &hierarchy083764};  // 00083778

extern "C" TypeDescriptor<37> CChooseManageAccountOptionCtrl_type = {nullptr, nullptr, ".?AVCChooseManageAccountOptionCtrl@@"};  // 001bc68c

namespace {

const BaseClass base0837a8 = {&CChooseManageAccountOptionCtrl_type, 4, 0, -1, 0, 0};

const BaseClass* const bases0837c4[] = {&base0837a8, &base082f2c, &base082d58, &base082d08, &base082f10};

const Hierarchy hierarchy0837e0 = {0, 1, 5, bases0837c4};

}  // namespace

extern "C" const Locator CChooseManageAccountHandler_tableType = {0, 100, 0, &CChooseManageAccountOptionCtrl_type, &hierarchy0837e0};  // 00083790

extern "C" const Locator CChooseManageAccountCtrl_tableType = {0, 0, 0, &CChooseManageAccountOptionCtrl_type, &hierarchy0837e0};  // 000837f4

extern "C" TypeDescriptor<21> CPasscodeValue_type = {nullptr, nullptr, ".?AVCPasscodeValue@@"};  // 001bc6c4

namespace {

const BaseClass base08380c = {&CPasscodeValue_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083828[] = {&base08380c, &base083148};

const Hierarchy hierarchy083834 = {0, 0, 2, bases083828};

}  // namespace

extern "C" const Locator PasscodeValue_tableDataType = {0, 0, 0, &CPasscodeValue_type, &hierarchy083834};  // 00083848

extern "C" TypeDescriptor<19> CStringValue_type = {nullptr, nullptr, ".?AVCStringValue@@"};  // 001bc6e8

namespace {

const BaseClass base083860 = {&CStringValue_type, 1, 0, -1, 0, 0};

const BaseClass* const bases08387c[] = {&base083860, &base083148};

const Hierarchy hierarchy083888 = {0, 0, 2, bases08387c};

}  // namespace

extern "C" const Locator StringValue_tableDataType = {0, 0, 0, &CStringValue_type, &hierarchy083888};  // 0008389c

extern "C" TypeDescriptor<18> CMenuSystem_type = {nullptr, nullptr, ".?AVCMenuSystem@@"};  // 001bc708

namespace {

const BaseClass base0838b4 = {&CMenuSystem_type, 0, 0, -1, 0, 0};

const BaseClass* const bases0838d0[] = {&base0838b4};

const Hierarchy hierarchy0838d8 = {0, 0, 1, bases0838d0};

}  // namespace

extern "C" const Locator CMenuSystem_tableType = {0, 0, 0, &CMenuSystem_type, &hierarchy0838d8};  // 000838ec

namespace {

const BaseClass base08391c = {&CProgressControl_type, 3, 0, -1, 0, 0};

const BaseClass* const bases083938[] = {&base08391c, &base082d58, &base082d08, &base082f10};

const Hierarchy hierarchy08394c = {0, 1, 4, bases083938};

}  // namespace

extern "C" const Locator CProgressHandler_tableType = {0, 100, 0, &CProgressControl_type, &hierarchy08394c};  // 00083904

extern "C" const Locator CProgressControl_tableType = {0, 0, 0, &CProgressControl_type, &hierarchy08394c};  // 00083960

extern "C" TypeDescriptor<24> CMemoryUnitScreen_type = {nullptr, nullptr, ".?AVCMemoryUnitScreen@@"};  // 001bc778

namespace {

const BaseClass base083978 = {&CMemoryUnitScreen_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083994[] = {&base083978, &base082dac};

const Hierarchy hierarchy0839a0 = {0, 0, 2, bases083994};

}  // namespace

extern "C" const Locator CMemoryUnitScreen_tableType = {0, 0, 0, &CMemoryUnitScreen_type, &hierarchy0839a0};  // 000839b4

namespace {

const BaseClass base0839e4 = {&CMemoryAreaChooser_type, 4, 0, -1, 0, 0};

const BaseClass* const bases083a00[] = {&base0839e4, &base082f2c, &base082d58, &base082d08, &base082f10};

const Hierarchy hierarchy083a1c = {0, 1, 5, bases083a00};

}  // namespace

extern "C" const Locator CUnitChooserHandler_tableType = {0, 100, 0, &CMemoryAreaChooser_type, &hierarchy083a1c};  // 000839cc

extern "C" const Locator CUnitChooser_tableType = {0, 0, 0, &CMemoryAreaChooser_type, &hierarchy083a1c};  // 00083a30

namespace {

const BaseClass base083a60 = {&CMemoryUnitActions_type, 4, 0, -1, 0, 0};

const BaseClass* const bases083a7c[] = {&base083a60, &base082f2c, &base082d58, &base082d08, &base082f10};

const Hierarchy hierarchy083a98 = {0, 1, 5, bases083a7c};

}  // namespace

extern "C" const Locator CUnitActionsHandler_tableType = {0, 100, 0, &CMemoryUnitActions_type, &hierarchy083a98};  // 00083a48

extern "C" const Locator CUnitActions_tableType = {0, 0, 0, &CMemoryUnitActions_type, &hierarchy083a98};  // 00083aac

extern "C" TypeDescriptor<24> CDebugMachineName_type = {nullptr, nullptr, ".?AVCDebugMachineName@@"};  // 001bc804

namespace {

const BaseClass base083b14 = {&CDebugMachineName_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083b30[] = {&base083b14, &base083148};

const Hierarchy hierarchy083b3c = {0, 0, 2, bases083b30};

}  // namespace

extern "C" const Locator DebugMachineName_tableDataType = {0, 0, 0, &CDebugMachineName_type, &hierarchy083b3c};  // 00083b50

extern "C" TypeDescriptor<21> CDebugIpConfig_type = {nullptr, nullptr, ".?AVCDebugIpConfig@@"};  // 001bc82c

namespace {

const BaseClass base083b9c = {&CDebugIpConfig_type, 2, 0, -1, 0, 0};

const BaseClass base083b80 = {&CToggleableValue_type, 0, 36, -1, 0, 0};

const BaseClass* const bases083bb8[] = {&base083b9c, &base083148, &base083b80};

const Hierarchy hierarchy083bc8 = {0, 1, 3, bases083bb8};

}  // namespace

extern "C" const Locator DebugIpConfig_toggleTableDataType = {0, 36, 0, &CDebugIpConfig_type, &hierarchy083bc8};  // 00083b68

extern "C" const Locator DebugIpConfig_tableDataType = {0, 0, 0, &CDebugIpConfig_type, &hierarchy083bc8};  // 00083bdc

extern "C" TypeDescriptor<22> CDebugIpAddress_type = {nullptr, nullptr, ".?AVCDebugIpAddress@@"};  // 001bc850

namespace {

const BaseClass base083bf4 = {&CDebugIpAddress_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083c10[] = {&base083bf4, &base083148};

const Hierarchy hierarchy083c1c = {0, 0, 2, bases083c10};

}  // namespace

extern "C" const Locator DebugIpAddress_tableDataType = {0, 0, 0, &CDebugIpAddress_type, &hierarchy083c1c};  // 00083c30

extern "C" TypeDescriptor<23> CDebugSubnetMask_type = {nullptr, nullptr, ".?AVCDebugSubnetMask@@"};  // 001bc874

namespace {

const BaseClass base083c48 = {&CDebugSubnetMask_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083c64[] = {&base083c48, &base083148};

const Hierarchy hierarchy083c70 = {0, 0, 2, bases083c64};

}  // namespace

extern "C" const Locator DebugSubnetMask_tableDataType = {0, 0, 0, &CDebugSubnetMask_type, &hierarchy083c70};  // 00083c84

extern "C" TypeDescriptor<20> CDebugGateway_type = {nullptr, nullptr, ".?AVCDebugGateway@@"};  // 001bc89c

namespace {

const BaseClass base083c9c = {&CDebugGateway_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083cb8[] = {&base083c9c, &base083148};

const Hierarchy hierarchy083cc4 = {0, 0, 2, bases083cb8};

}  // namespace

extern "C" const Locator DebugGateway_tableDataType = {0, 0, 0, &CDebugGateway_type, &hierarchy083cc4};  // 00083cd8

extern "C" TypeDescriptor<22> CDebugFactoryEA_type = {nullptr, nullptr, ".?AVCDebugFactoryEA@@"};  // 001bc8c0

namespace {

const BaseClass base083cf0 = {&CDebugFactoryEA_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083d0c[] = {&base083cf0, &base083148};

const Hierarchy hierarchy083d18 = {0, 0, 2, bases083d0c};

}  // namespace

extern "C" const Locator DebugFactoryEA_tableDataType = {0, 0, 0, &CDebugFactoryEA_type, &hierarchy083d18};  // 00083d2c

extern "C" TypeDescriptor<21> CTitleIpConfig_type = {nullptr, nullptr, ".?AVCTitleIpConfig@@"};  // 001bc8e4

namespace {

const BaseClass base083d5c = {&CTitleIpConfig_type, 2, 0, -1, 0, 0};

const BaseClass* const bases083d78[] = {&base083d5c, &base083148, &base083b80};

const Hierarchy hierarchy083d88 = {0, 1, 3, bases083d78};

}  // namespace

extern "C" const Locator TitleIpConfig_toggleTableDataType = {0, 36, 0, &CTitleIpConfig_type, &hierarchy083d88};  // 00083d44

extern "C" const Locator TitleIpConfig_tableDataType = {0, 0, 0, &CTitleIpConfig_type, &hierarchy083d88};  // 00083d9c

extern "C" TypeDescriptor<22> CTitleIpAddress_type = {nullptr, nullptr, ".?AVCTitleIpAddress@@"};  // 001bc908

namespace {

const BaseClass base083db4 = {&CTitleIpAddress_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083dd0[] = {&base083db4, &base083148};

const Hierarchy hierarchy083ddc = {0, 0, 2, bases083dd0};

}  // namespace

extern "C" const Locator TitleIpAddress_tableDataType = {0, 0, 0, &CTitleIpAddress_type, &hierarchy083ddc};  // 00083df0

extern "C" TypeDescriptor<23> CTitleSubnetMask_type = {nullptr, nullptr, ".?AVCTitleSubnetMask@@"};  // 001bc92c

namespace {

const BaseClass base083e08 = {&CTitleSubnetMask_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083e24[] = {&base083e08, &base083148};

const Hierarchy hierarchy083e30 = {0, 0, 2, bases083e24};

}  // namespace

extern "C" const Locator TitleSubnetMask_tableDataType = {0, 0, 0, &CTitleSubnetMask_type, &hierarchy083e30};  // 00083e44

extern "C" TypeDescriptor<20> CTitleGateway_type = {nullptr, nullptr, ".?AVCTitleGateway@@"};  // 001bc954

namespace {

const BaseClass base083e5c = {&CTitleGateway_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083e78[] = {&base083e5c, &base083148};

const Hierarchy hierarchy083e84 = {0, 0, 2, bases083e78};

}  // namespace

extern "C" const Locator TitleGateway_tableDataType = {0, 0, 0, &CTitleGateway_type, &hierarchy083e84};  // 00083e98

extern "C" TypeDescriptor<22> CTitleDNSConfig_type = {nullptr, nullptr, ".?AVCTitleDNSConfig@@"};  // 001bc978

namespace {

const BaseClass base083ec8 = {&CTitleDNSConfig_type, 2, 0, -1, 0, 0};

const BaseClass* const bases083ee4[] = {&base083ec8, &base083148, &base083b80};

const Hierarchy hierarchy083ef4 = {0, 1, 3, bases083ee4};

}  // namespace

extern "C" const Locator TitleDNSConfig_toggleTableDataType = {0, 36, 0, &CTitleDNSConfig_type, &hierarchy083ef4};  // 00083eb0

extern "C" const Locator TitleDNSConfig_tableDataType = {0, 0, 0, &CTitleDNSConfig_type, &hierarchy083ef4};  // 00083f08

extern "C" TypeDescriptor<23> CTitlePrimaryDNS_type = {nullptr, nullptr, ".?AVCTitlePrimaryDNS@@"};  // 001bc99c

namespace {

const BaseClass base083f20 = {&CTitlePrimaryDNS_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083f3c[] = {&base083f20, &base083148};

const Hierarchy hierarchy083f48 = {0, 0, 2, bases083f3c};

}  // namespace

extern "C" const Locator TitlePrimaryDNS_tableDataType = {0, 0, 0, &CTitlePrimaryDNS_type, &hierarchy083f48};  // 00083f5c

extern "C" TypeDescriptor<25> CTitleSecondaryDNS_type = {nullptr, nullptr, ".?AVCTitleSecondaryDNS@@"};  // 001bc9c4

namespace {

const BaseClass base083f74 = {&CTitleSecondaryDNS_type, 1, 0, -1, 0, 0};

const BaseClass* const bases083f90[] = {&base083f74, &base083148};

const Hierarchy hierarchy083f9c = {0, 0, 2, bases083f90};

}  // namespace

extern "C" const Locator TitleSecondaryDNS_tableDataType = {0, 0, 0, &CTitleSecondaryDNS_type, &hierarchy083f9c};  // 00083fb0

extern "C" TypeDescriptor<24> CTitlePPPOEConfig_type = {nullptr, nullptr, ".?AVCTitlePPPOEConfig@@"};  // 001bc9ec

namespace {

const BaseClass base083fe0 = {&CTitlePPPOEConfig_type, 2, 0, -1, 0, 0};

const BaseClass* const bases083ffc[] = {&base083fe0, &base083148, &base083b80};

const Hierarchy hierarchy08400c = {0, 1, 3, bases083ffc};

}  // namespace

extern "C" const Locator TitlePPPOEConfig_toggleTableDataType = {0, 36, 0, &CTitlePPPOEConfig_type, &hierarchy08400c};  // 00083fc8

extern "C" const Locator TitlePPPOEConfig_tableDataType = {0, 0, 0, &CTitlePPPOEConfig_type, &hierarchy08400c};  // 00084020

extern "C" TypeDescriptor<26> CTitlePPPOEUserName_type = {nullptr, nullptr, ".?AVCTitlePPPOEUserName@@"};  // 001bca14

namespace {

const BaseClass base084038 = {&CTitlePPPOEUserName_type, 1, 0, -1, 0, 0};

const BaseClass* const bases084054[] = {&base084038, &base083148};

const Hierarchy hierarchy084060 = {0, 0, 2, bases084054};

}  // namespace

extern "C" const Locator TitlePPPOEUserName_tableDataType = {0, 0, 0, &CTitlePPPOEUserName_type, &hierarchy084060};  // 00084074

extern "C" TypeDescriptor<26> CTitlePPPOEPassword_type = {nullptr, nullptr, ".?AVCTitlePPPOEPassword@@"};  // 001bca3c

namespace {

const BaseClass base08408c = {&CTitlePPPOEPassword_type, 1, 0, -1, 0, 0};

const BaseClass* const bases0840a8[] = {&base08408c, &base083148};

const Hierarchy hierarchy0840b4 = {0, 0, 2, bases0840a8};

}  // namespace

extern "C" const Locator TitlePPPOEPassword_tableDataType = {0, 0, 0, &CTitlePPPOEPassword_type, &hierarchy0840b4};  // 000840c8

extern "C" TypeDescriptor<29> CTitlePPPOEServiceName_type = {nullptr, nullptr, ".?AVCTitlePPPOEServiceName@@"};  // 001bca64

namespace {

const BaseClass base0840e0 = {&CTitlePPPOEServiceName_type, 1, 0, -1, 0, 0};

const BaseClass* const bases0840fc[] = {&base0840e0, &base083148};

const Hierarchy hierarchy084108 = {0, 0, 2, bases0840fc};

}  // namespace

extern "C" const Locator TitlePPPOEServiceName_tableDataType = {0, 0, 0, &CTitlePPPOEServiceName_type, &hierarchy084108};  // 0008411c

extern "C" TypeDescriptor<21> CTitleHostName_type = {nullptr, nullptr, ".?AVCTitleHostName@@"};  // 001bca90

namespace {

const BaseClass base084134 = {&CTitleHostName_type, 1, 0, -1, 0, 0};

const BaseClass* const bases084150[] = {&base084134, &base083148};

const Hierarchy hierarchy08415c = {0, 0, 2, bases084150};

}  // namespace

extern "C" const Locator TitleHostName_tableDataType = {0, 0, 0, &CTitleHostName_type, &hierarchy08415c};  // 00084170

extern "C" TypeDescriptor<23> CTitleMACAddress_type = {nullptr, nullptr, ".?AVCTitleMACAddress@@"};  // 001bcab4

namespace {

const BaseClass base084188 = {&CTitleMACAddress_type, 1, 0, -1, 0, 0};

const BaseClass* const bases0841a4[] = {&base084188, &base083148};

const Hierarchy hierarchy0841b0 = {0, 0, 2, bases0841a4};

}  // namespace

extern "C" const Locator TitleMACAddress_tableDataType = {0, 0, 0, &CTitleMACAddress_type, &hierarchy0841b0};  // 000841c4

extern "C" TypeDescriptor<22> CTitleFactoryEA_type = {nullptr, nullptr, ".?AVCTitleFactoryEA@@"};  // 001bcadc

namespace {

const BaseClass base0841dc = {&CTitleFactoryEA_type, 1, 0, -1, 0, 0};

const BaseClass* const bases0841f8[] = {&base0841dc, &base083148};

const Hierarchy hierarchy084204 = {0, 0, 2, bases0841f8};

}  // namespace

extern "C" const Locator TitleFactoryEA_tableDataType = {0, 0, 0, &CTitleFactoryEA_type, &hierarchy084204};  // 00084218

namespace {

const BaseClass base084248 = {&CPasscodeCtrl_type, 3, 0, -1, 0, 0};

const BaseClass* const bases084264[] = {&base084248, &base082d58, &base082d08, &base082f10};

const Hierarchy hierarchy084278 = {0, 1, 4, bases084264};

}  // namespace

extern "C" const Locator CPasscodeHandler_tableType = {0, 100, 0, &CPasscodeCtrl_type, &hierarchy084278};  // 00084230

extern "C" const Locator CPasscodeCtrl_tableType = {0, 0, 0, &CPasscodeCtrl_type, &hierarchy084278};  // 0008428c

namespace {

const BaseClass base084328 = {&CProgramItem_type, 3, 0, -1, 0, 0};

const BaseClass base08430c = {&CMenuItem_type, 0, 100, -1, 0, 0};

const BaseClass* const bases084344[] = {&base084328, &base082d58, &base082d08, &base08430c};

const Hierarchy hierarchy084358 = {0, 1, 4, bases084344};

}  // namespace

extern "C" const Locator CProgramItemEntry_tableType = {0, 100, 0, &CProgramItem_type, &hierarchy084358};  // 000842f4

extern "C" const Locator CProgramItem_tableType = {0, 0, 0, &CProgramItem_type, &hierarchy084358};  // 0008436c

extern "C" TypeDescriptor<19> CSubMenuItem_type = {nullptr, nullptr, ".?AVCSubMenuItem@@"};  // 001bcb74

namespace {

const BaseClass base08439c = {&CSubMenuItem_type, 3, 0, -1, 0, 0};

const BaseClass* const bases0843b8[] = {&base08439c, &base082d58, &base082d08, &base08430c};

const Hierarchy hierarchy0843cc = {0, 1, 4, bases0843b8};

}  // namespace

extern "C" const Locator CSubMenuItem_item_tableType = {0, 100, 0, &CSubMenuItem_type, &hierarchy0843cc};  // 00084384

extern "C" const Locator CSubMenuItem_tableType = {0, 0, 0, &CSubMenuItem_type, &hierarchy0843cc};  // 000843e0

extern "C" TypeDescriptor<21> CDateTimeValue_type = {nullptr, nullptr, ".?AVCDateTimeValue@@"};  // 001bcbf0

namespace {

const BaseClass base0843f8 = {&CDateTimeValue_type, 1, 0, -1, 0, 0};

const BaseClass* const bases084414[] = {&base0843f8, &base083148};

const Hierarchy hierarchy084420 = {0, 0, 2, bases084414};

}  // namespace

extern "C" const Locator DateTimeValue_tableDataType = {0, 0, 0, &CDateTimeValue_type, &hierarchy084420};  // 00084434

extern "C" TypeDescriptor<21> CTimeZoneValue_type = {nullptr, nullptr, ".?AVCTimeZoneValue@@"};  // 001bcc14

namespace {

const BaseClass base08444c = {&CTimeZoneValue_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084468[] = {&base08444c, &base083514, &base083148};

const Hierarchy hierarchy084478 = {0, 0, 3, bases084468};

}  // namespace

extern "C" const Locator TimeZoneValue_tableDataType = {0, 0, 0, &CTimeZoneValue_type, &hierarchy084478};  // 0008448c

extern "C" TypeDescriptor<26> CUseDaylightSavings_type = {nullptr, nullptr, ".?AVCUseDaylightSavings@@"};  // 001bcc38

namespace {

const BaseClass base0844a4 = {&CUseDaylightSavings_type, 2, 0, -1, 0, 0};

const BaseClass* const bases0844c0[] = {&base0844a4, &base083514, &base083148};

const Hierarchy hierarchy0844d0 = {0, 0, 3, bases0844c0};

}  // namespace

extern "C" const Locator UseDaylightSavings_tableDataType = {0, 0, 0, &CUseDaylightSavings_type, &hierarchy0844d0};  // 000844e4

extern "C" TypeDescriptor<22> CAutoLogonValue_type = {nullptr, nullptr, ".?AVCAutoLogonValue@@"};  // 001bcc60

namespace {

const BaseClass base0844fc = {&CAutoLogonValue_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084518[] = {&base0844fc, &base083514, &base083148};

const Hierarchy hierarchy084528 = {0, 0, 3, bases084518};

}  // namespace

extern "C" const Locator AutoLogonValue_tableDataType = {0, 0, 0, &CAutoLogonValue_type, &hierarchy084528};  // 0008453c

extern "C" TypeDescriptor<21> CLanguageValue_type = {nullptr, nullptr, ".?AVCLanguageValue@@"};  // 001bcc84

namespace {

const BaseClass base084554 = {&CLanguageValue_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084570[] = {&base084554, &base083514, &base083148};

const Hierarchy hierarchy084580 = {0, 0, 3, bases084570};

}  // namespace

extern "C" const Locator LanguageValue_tableDataType = {0, 0, 0, &CLanguageValue_type, &hierarchy084580};  // 00084594

extern "C" TypeDescriptor<29> CLauncherLanguageValue_type = {nullptr, nullptr, ".?AVCLauncherLanguageValue@@"};  // 001bcca8

namespace {

const BaseClass base0845ac = {&CLauncherLanguageValue_type, 2, 0, -1, 0, 0};

const BaseClass* const bases0845c8[] = {&base0845ac, &base083514, &base083148};

const Hierarchy hierarchy0845d8 = {0, 0, 3, bases0845c8};

}  // namespace

extern "C" const Locator LauncherLanguageValue_tableDataType = {0, 0, 0, &CLauncherLanguageValue_type, &hierarchy0845d8};  // 000845ec

extern "C" TypeDescriptor<25> CLauncherViewValue_type = {nullptr, nullptr, ".?AVCLauncherViewValue@@"};  // 001bccd4

namespace {

const BaseClass base084604 = {&CLauncherViewValue_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084620[] = {&base084604, &base083514, &base083148};

const Hierarchy hierarchy084630 = {0, 0, 3, bases084620};

}  // namespace

extern "C" const Locator LauncherViewValue_tableDataType = {0, 0, 0, &CLauncherViewValue_type, &hierarchy084630};  // 00084644

extern "C" TypeDescriptor<23> CGameRegionValue_type = {nullptr, nullptr, ".?AVCGameRegionValue@@"};  // 001bccfc

namespace {

const BaseClass base08465c = {&CGameRegionValue_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084678[] = {&base08465c, &base083514, &base083148};

const Hierarchy hierarchy084688 = {0, 0, 3, bases084678};

}  // namespace

extern "C" const Locator GameRegionValue_tableDataType = {0, 0, 0, &CGameRegionValue_type, &hierarchy084688};  // 0008469c

namespace {

const BaseClass base0846b4 = {&CAvRegionValue_type, 2, 0, -1, 0, 0};

const BaseClass* const bases0846d0[] = {&base0846b4, &base083514, &base083148};

const Hierarchy hierarchy0846e0 = {0, 0, 3, bases0846d0};

}  // namespace

extern "C" const Locator AvRegionValue_tableDataType = {0, 0, 0, &CAvRegionValue_type, &hierarchy0846e0};  // 000846f4

extern "C" TypeDescriptor<25> CScreenFormatValue_type = {nullptr, nullptr, ".?AVCScreenFormatValue@@"};  // 001bcd48

namespace {

const BaseClass base08470c = {&CScreenFormatValue_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084728[] = {&base08470c, &base083514, &base083148};

const Hierarchy hierarchy084738 = {0, 0, 3, bases084728};

}  // namespace

extern "C" const Locator ScreenFormatValue_tableDataType = {0, 0, 0, &CScreenFormatValue_type, &hierarchy084738};  // 0008474c

extern "C" TypeDescriptor<23> CEnable480PValue_type = {nullptr, nullptr, ".?AVCEnable480PValue@@"};  // 001bcd70

namespace {

const BaseClass base084764 = {&CEnable480PValue_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084780[] = {&base084764, &base083514, &base083148};

const Hierarchy hierarchy084790 = {0, 0, 3, bases084780};

}  // namespace

extern "C" const Locator Enable480PValue_tableDataType = {0, 0, 0, &CEnable480PValue_type, &hierarchy084790};  // 000847a4

extern "C" TypeDescriptor<23> CEnable720PValue_type = {nullptr, nullptr, ".?AVCEnable720PValue@@"};  // 001bcd98

namespace {

const BaseClass base0847bc = {&CEnable720PValue_type, 2, 0, -1, 0, 0};

const BaseClass* const bases0847d8[] = {&base0847bc, &base083514, &base083148};

const Hierarchy hierarchy0847e8 = {0, 0, 3, bases0847d8};

}  // namespace

extern "C" const Locator Enable720PValue_tableDataType = {0, 0, 0, &CEnable720PValue_type, &hierarchy0847e8};  // 000847fc

extern "C" TypeDescriptor<24> CEnable1080IValue_type = {nullptr, nullptr, ".?AVCEnable1080IValue@@"};  // 001bcdc0

namespace {

const BaseClass base084814 = {&CEnable1080IValue_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084830[] = {&base084814, &base083514, &base083148};

const Hierarchy hierarchy084840 = {0, 0, 3, bases084830};

}  // namespace

extern "C" const Locator Enable1080IValue_tableDataType = {0, 0, 0, &CEnable1080IValue_type, &hierarchy084840};  // 00084854

namespace {

const BaseClass base08486c = {&CEnablePAL60Value_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084888[] = {&base08486c, &base083514, &base083148};

const Hierarchy hierarchy084898 = {0, 0, 3, bases084888};

}  // namespace

extern "C" const Locator EnablePAL60Value_tableDataType = {0, 0, 0, &CEnablePAL60Value_type, &hierarchy084898};  // 000848ac

extern "C" TypeDescriptor<21> CSpeakersValue_type = {nullptr, nullptr, ".?AVCSpeakersValue@@"};  // 001bce10

namespace {

const BaseClass base0848c4 = {&CSpeakersValue_type, 2, 0, -1, 0, 0};

const BaseClass* const bases0848e0[] = {&base0848c4, &base083514, &base083148};

const Hierarchy hierarchy0848f0 = {0, 0, 3, bases0848e0};

}  // namespace

extern "C" const Locator SpeakersValue_tableDataType = {0, 0, 0, &CSpeakersValue_type, &hierarchy0848f0};  // 00084904

extern "C" TypeDescriptor<31> CEnableDolbyDigitalValue_type = {nullptr, nullptr, ".?AVCEnableDolbyDigitalValue@@"};  // 001bce34

namespace {

const BaseClass base08491c = {&CEnableDolbyDigitalValue_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084938[] = {&base08491c, &base083514, &base083148};

const Hierarchy hierarchy084948 = {0, 0, 3, bases084938};

}  // namespace

extern "C" const Locator EnableDolbyDigitalValue_tableDataType = {0, 0, 0, &CEnableDolbyDigitalValue_type, &hierarchy084948};  // 0008495c

extern "C" TypeDescriptor<22> CEnableDTSValue_type = {nullptr, nullptr, ".?AVCEnableDTSValue@@"};  // 001bce64

namespace {

const BaseClass base084974 = {&CEnableDTSValue_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084990[] = {&base084974, &base083514, &base083148};

const Hierarchy hierarchy0849a0 = {0, 0, 3, bases084990};

}  // namespace

extern "C" const Locator EnableDTSValue_tableDataType = {0, 0, 0, &CEnableDTSValue_type, &hierarchy0849a0};  // 000849b4

extern "C" TypeDescriptor<27> CTestNetworkMenuItem_type = {nullptr, nullptr, ".?AVCTestNetworkMenuItem@@"};  // 001bce88

namespace {

const BaseClass base084a1c = {&CTestNetworkMenuItem_type, 3, 0, -1, 0, 0};

const BaseClass base0842a4 = {&CMenuItem_type, 0, 0, -1, 0, 0};

const BaseClass base084a00 = {&CCompositeControl_type, 1, 4, -1, 0, 0};

const BaseClass base0849e4 = {&CCommonControl_type, 0, 4, -1, 0, 0};

const BaseClass* const bases084a38[] = {&base084a1c, &base0842a4, &base084a00, &base0849e4};

const Hierarchy hierarchy084a4c = {0, 1, 4, bases084a38};

}  // namespace

extern "C" const Locator CQosTest_tableType = {0, 0, 0, &CTestNetworkMenuItem_type, &hierarchy084a4c};  // 000849cc

extern "C" const Locator CQosTestControl_tableType = {0, 4, 0, &CTestNetworkMenuItem_type, &hierarchy084a4c};  // 00084a60

extern "C" TypeDescriptor<23> CValueMenuScreen_type = {nullptr, nullptr, ".?AVCValueMenuScreen@@"};  // 001bceb4

namespace {

const BaseClass base084a78 = {&CValueMenuScreen_type, 1, 0, -1, 0, 0};

const BaseClass* const bases084a94[] = {&base084a78, &base082dac};

const Hierarchy hierarchy084aa0 = {0, 0, 2, bases084a94};

}  // namespace

extern "C" const Locator CValueMenuScreen_tableType = {0, 0, 0, &CValueMenuScreen_type, &hierarchy084aa0};  // 00084ab4

extern "C" TypeDescriptor<27> CToggleValueMenuItem_type = {nullptr, nullptr, ".?AVCToggleValueMenuItem@@"};  // 001bcedc

namespace {

const BaseClass base084afc = {&CToggleValueMenuItem_type, 4, 0, -1, 0, 0};

const BaseClass* const bases084b18[] = {&base084afc, &base0842a4, &base084a00, &base0849e4, &base083494};

const Hierarchy hierarchy084b34 = {0, 1, 5, bases084b18};

}  // namespace

extern "C" const Locator ToggleItem_listenerTableDataType = {0, 104, 0, &CToggleValueMenuItem_type, &hierarchy084b34};  // 00084acc

extern "C" const Locator ToggleItem_entryTableDataType = {0, 0, 0, &CToggleValueMenuItem_type, &hierarchy084b34};  // 00084ae4

extern "C" const Locator ToggleItem_controlTableDataType = {0, 4, 0, &CToggleValueMenuItem_type, &hierarchy084b34};  // 00084b48

extern "C" TypeDescriptor<21> CValueMenuItem_type = {nullptr, nullptr, ".?AVCValueMenuItem@@"};  // 001bcf08

namespace {

const BaseClass base084b90 = {&CValueMenuItem_type, 4, 0, -1, 0, 0};

const BaseClass* const bases084bac[] = {&base084b90, &base0842a4, &base084a00, &base0849e4, &base083494};

const Hierarchy hierarchy084bc8 = {0, 1, 5, bases084bac};

}  // namespace

extern "C" const Locator ValueItem_listenerTableDataType = {0, 104, 0, &CValueMenuItem_type, &hierarchy084bc8};  // 00084b60

extern "C" const Locator ValueItem_entryTableDataType = {0, 0, 0, &CValueMenuItem_type, &hierarchy084bc8};  // 00084b78

extern "C" const Locator ValueItem_controlTableDataType = {0, 4, 0, &CValueMenuItem_type, &hierarchy084bc8};  // 00084bdc

namespace {

const BaseClass base084c0c = {&CVirtualKeyboard_type, 3, 0, -1, 0, 0};

const BaseClass* const bases084c28[] = {&base084c0c, &base082d58, &base082d08, &base082f10};

const Hierarchy hierarchy084c3c = {0, 1, 4, bases084c28};

}  // namespace

extern "C" const Locator CKeyboardHandler_tableType = {0, 100, 0, &CVirtualKeyboard_type, &hierarchy084c3c};  // 00084bf4

extern "C" const Locator CVirtualKeyboard_tableType = {0, 0, 0, &CVirtualKeyboard_type, &hierarchy084c3c};  // 00084c50

extern "C" TypeDescriptor<26> CWipeHardDiskScreen_type = {nullptr, nullptr, ".?AVCWipeHardDiskScreen@@"};  // 001bcf54

namespace {

const BaseClass base084c68 = {&CWipeHardDiskScreen_type, 1, 0, -1, 0, 0};

const BaseClass* const bases084c84[] = {&base084c68, &base082dac};

const Hierarchy hierarchy084c90 = {0, 0, 2, bases084c84};

}  // namespace

extern "C" const Locator CWipeScreen_tableType = {0, 0, 0, &CWipeHardDiskScreen_type, &hierarchy084c90};  // 00084ca4

extern "C" TypeDescriptor<36> CRestoreFactoryDefaultsScreen_type = {nullptr, nullptr, ".?AVCRestoreFactoryDefaultsScreen@@"};  // 001bcf7c

namespace {

const BaseClass base084cbc = {&CRestoreFactoryDefaultsScreen_type, 1, 0, -1, 0, 0};

const BaseClass* const bases084cd8[] = {&base084cbc, &base082dac};

const Hierarchy hierarchy084ce4 = {0, 0, 2, bases084cd8};

}  // namespace

extern "C" const Locator CRestoreScreen_tableType = {0, 0, 0, &CRestoreFactoryDefaultsScreen_type, &hierarchy084ce4};  // 00084cf8

namespace {

const BaseClass base084d10 = {&CTextControl_type, 1, 0, -1, 0, 0};

const BaseClass* const bases084d28[] = {&base084d10, &base082d08};

const Hierarchy hierarchy084d34 = {0, 0, 2, bases084d28};

}  // namespace

extern "C" const Locator CTextControl_tableType = {0, 0, 0, &CTextControl_type, &hierarchy084d34};  // 00084d44

namespace {

const BaseClass base084d58 = {&CListControl_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084d70[] = {&base084d58, &base082d58, &base082d08};

const Hierarchy hierarchy084d80 = {0, 0, 3, bases084d70};

}  // namespace

extern "C" const Locator CListControl_tableType = {0, 0, 0, &CListControl_type, &hierarchy084d80};  // 00084d90

namespace {

const BaseClass base084da4 = {&CGridControl_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084dbc[] = {&base084da4, &base082d58, &base082d08};

const Hierarchy hierarchy084dcc = {0, 0, 3, bases084dbc};

}  // namespace

extern "C" const Locator CGridControl_tableType = {0, 0, 0, &CGridControl_type, &hierarchy084dcc};  // 00084ddc

extern "C" TypeDescriptor<20> CImageControl_type = {nullptr, nullptr, ".?AVCImageControl@@"};  // 001c2648

namespace {

const BaseClass base084df0 = {&CImageControl_type, 1, 0, -1, 0, 0};

const BaseClass* const bases084e08[] = {&base084df0, &base082d08};

const Hierarchy hierarchy084e14 = {0, 0, 2, bases084e08};

}  // namespace

extern "C" const Locator CImageControl_tableType = {0, 0, 0, &CImageControl_type, &hierarchy084e14};  // 00084e24

namespace {

const BaseClass base084e38 = {&CBitmapControl_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084e50[] = {&base084e38, &base084df0, &base082d08};

const Hierarchy hierarchy084e60 = {0, 0, 3, bases084e50};

}  // namespace

extern "C" const Locator CBitmapControl_tableType = {0, 0, 0, &CBitmapControl_type, &hierarchy084e60};  // 00084e70

extern "C" TypeDescriptor<25> CTitleImageControl_type = {nullptr, nullptr, ".?AVCTitleImageControl@@"};  // 001c2664

namespace {

const BaseClass base084e84 = {&CTitleImageControl_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084e9c[] = {&base084e84, &base084df0, &base082d08};

const Hierarchy hierarchy084eac = {0, 0, 3, bases084e9c};

}  // namespace

extern "C" const Locator CTitleImageControl_tableType = {0, 0, 0, &CTitleImageControl_type, &hierarchy084eac};  // 00084ebc

namespace {

const BaseClass base084ed0 = {&CTextureImageControl_type, 2, 0, -1, 0, 0};

const BaseClass* const bases084ee8[] = {&base084ed0, &base084df0, &base082d08};

const Hierarchy hierarchy084ef8 = {0, 0, 3, bases084ee8};

}  // namespace

extern "C" const Locator CTextureImageControl_tableType = {0, 0, 0, &CTextureImageControl_type, &hierarchy084ef8};  // 00084f08

namespace {

const BaseClass base084f1c = {&CFrameControl_type, 1, 0, -1, 0, 0};

const BaseClass* const bases084f34[] = {&base084f1c, &base082d08};

const Hierarchy hierarchy084f40 = {0, 0, 2, bases084f34};

}  // namespace

extern "C" const Locator CFrameControl_tableType = {0, 0, 0, &CFrameControl_type, &hierarchy084f40};  // 00084f50

// The object's class as `target`, or null if it is not one. XShell's classes
// have no virtual bases, so a base is always a fixed way into its object.
extern "C" void* DynamicCast(void* object, long, void*, void* target, BOOL)
{
    if (!object)
        return nullptr;
    const Locator* locator = (*static_cast<const Locator* const* const*>(object))[-1];
    char* complete = static_cast<char*>(object) - locator->offset;
    const Hierarchy* hierarchy = locator->hierarchy;
    for (DWORD i = 0; i < hierarchy->count; ++i) {
        if (hierarchy->bases[i]->type == target)
            return complete + hierarchy->bases[i]->member;
    }
    return nullptr;
}

// Not the console's: the "Synchronise Clock" setting (clock_setting.cpp).
extern "C" TypeDescriptor<22> CSyncClockValue_type = {nullptr, nullptr, ".?AVCSyncClockValue@@"};

namespace {

const BaseClass baseSyncClock = {&CSyncClockValue_type, 2, 0, -1, 0, 0};

const BaseClass* const basesSyncClock[] = {&baseSyncClock, &base083148, &base083b80};

const Hierarchy hierarchySyncClock = {0, 1, 3, basesSyncClock};

}  // namespace

extern "C" const Locator SyncClockValue_toggleTableDataType = {0, 36, 0, &CSyncClockValue_type, &hierarchySyncClock};

extern "C" const Locator SyncClockValue_tableDataType = {0, 0, 0, &CSyncClockValue_type, &hierarchySyncClock};

// Not the console's: the Power entries (power.cpp).
extern "C" TypeDescriptor<18> CPowerValue_type = {nullptr, nullptr, ".?AVCPowerValue@@"};

namespace {

const BaseClass basePower = {&CPowerValue_type, 2, 0, -1, 0, 0};

const BaseClass* const basesPower[] = {&basePower, &base083148, &base083b80};

const Hierarchy hierarchyPower = {0, 1, 3, basesPower};

}  // namespace

extern "C" const Locator PowerValue_toggleTableDataType = {0, 36, 0, &CPowerValue_type, &hierarchyPower};

extern "C" const Locator PowerValue_tableDataType = {0, 0, 0, &CPowerValue_type, &hierarchyPower};

// Not the console's: the FTP user and password (ftp_account.cpp).
extern "C" TypeDescriptor<23> CFtpAccountValue_type = {nullptr, nullptr, ".?AVCFtpAccountValue@@"};

namespace {

const BaseClass baseFtpAccount = {&CFtpAccountValue_type, 1, 0, -1, 0, 0};

const BaseClass* const basesFtpAccount[] = {&baseFtpAccount, &base083148};

const Hierarchy hierarchyFtpAccount = {0, 0, 2, basesFtpAccount};

}  // namespace

extern "C" const Locator FtpAccountValue_tableDataType = {0, 0, 0, &CFtpAccountValue_type, &hierarchyFtpAccount};

// Not the console's: the theme setting (theme.cpp).
extern "C" TypeDescriptor<18> CThemeValue_type = {nullptr, nullptr, ".?AVCThemeValue@@"};

namespace {

const BaseClass baseTheme = {&CThemeValue_type, 1, 0, -1, 0, 0};

const BaseClass* const basesTheme[] = {&baseTheme, &base083148};

const Hierarchy hierarchyTheme = {0, 0, 2, basesTheme};

}  // namespace

extern "C" const Locator ThemeValue_tableDataType = {0, 0, 0, &CThemeValue_type, &hierarchyTheme};

// Not the console's: the "Theme Music" setting (music.cpp).
extern "C" TypeDescriptor<18> CMusicValue_type = {nullptr, nullptr, ".?AVCMusicValue@@"};

namespace {

const BaseClass baseMusic = {&CMusicValue_type, 2, 0, -1, 0, 0};

const BaseClass* const basesMusic[] = {&baseMusic, &base083148, &base083b80};

const Hierarchy hierarchyMusic = {0, 1, 3, basesMusic};

}  // namespace

extern "C" const Locator MusicValue_toggleTableDataType = {0, 36, 0, &CMusicValue_type, &hierarchyMusic};

extern "C" const Locator MusicValue_tableDataType = {0, 0, 0, &CMusicValue_type, &hierarchyMusic};

// Not the console's: the System Info rows (system_info.cpp).
extern "C" TypeDescriptor<17> CInfoValue_type = {nullptr, nullptr, ".?AVCInfoValue@@"};

namespace {

const BaseClass baseInfo = {&CInfoValue_type, 2, 0, -1, 0, 0};

const BaseClass* const basesInfo[] = {&baseInfo, &base083148, &base083b80};

const Hierarchy hierarchyInfo = {0, 1, 3, basesInfo};

}  // namespace

extern "C" const Locator InfoValue_toggleTableDataType = {0, 36, 0, &CInfoValue_type, &hierarchyInfo};

extern "C" const Locator InfoValue_tableDataType = {0, 0, 0, &CInfoValue_type, &hierarchyInfo};

// Not the console's: the DXT Plugins rows (plugins.cpp).
extern "C" TypeDescriptor<19> CPluginValue_type = {nullptr, nullptr, ".?AVCPluginValue@@"};

namespace {

const BaseClass basePlugin = {&CPluginValue_type, 2, 0, -1, 0, 0};

const BaseClass* const basesPlugin[] = {&basePlugin, &base083148, &base083b80};

const Hierarchy hierarchyPlugin = {0, 1, 3, basesPlugin};

}  // namespace

extern "C" const Locator PluginValue_toggleTableDataType = {0, 36, 0, &CPluginValue_type, &hierarchyPlugin};

extern "C" const Locator PluginValue_tableDataType = {0, 0, 0, &CPluginValue_type, &hierarchyPlugin};

// Not the console's: the "Screensaver" setting (screensaver.cpp).
extern "C" TypeDescriptor<24> CScreensaverValue_type = {nullptr, nullptr, ".?AVCScreensaverValue@@"};

namespace {

const BaseClass baseScreensaver = {&CScreensaverValue_type, 2, 0, -1, 0, 0};

const BaseClass* const basesScreensaver[] = {&baseScreensaver, &base083148, &base083b80};

const Hierarchy hierarchyScreensaver = {0, 1, 3, basesScreensaver};

}  // namespace

extern "C" const Locator ScreensaverValue_toggleTableDataType = {0, 36, 0, &CScreensaverValue_type, &hierarchyScreensaver};

extern "C" const Locator ScreensaverValue_tableDataType = {0, 0, 0, &CScreensaverValue_type, &hierarchyScreensaver};

// Not the console's: the "Programs Folder" setting (programs_drive.cpp).
extern "C" TypeDescriptor<21> CProgramsValue_type = {nullptr, nullptr, ".?AVCProgramsValue@@"};

namespace {

const BaseClass basePrograms = {&CProgramsValue_type, 1, 0, -1, 0, 0};

const BaseClass* const basesPrograms[] = {&basePrograms, &base083148};

const Hierarchy hierarchyPrograms = {0, 0, 2, basesPrograms};

}  // namespace

extern "C" const Locator ProgramsValue_tableDataType = {0, 0, 0, &CProgramsValue_type, &hierarchyPrograms};
