#pragma once
// clang-format off

/// @file CfgMgr32Exports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for cfgmgr32.dll.
/// @note PnP Configuration Manager device-tree API.
///       Total exports: 283 | Typed wrappers: 283/283 (100.0%: 283 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 282 | Data: 0 | Untyped: 0 | Forwarded: 0 | Undocumented: 278 | Added in 26340: 0.

#include "LayerCommon.h"

#include <cfgmgr32.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace CbNt::Layers::CfgMgr32
{
inline constexpr const wchar_t* ModuleName = L"cfgmgr32.dll";
inline constexpr std::string_view ModuleId = "cfgmgr32";
inline constexpr std::size_t kExportCount = 283U;
inline constexpr std::size_t kTypedWrapperCount = 283U;
inline constexpr std::size_t kSemanticTypedCount = 283U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 282U;
inline constexpr std::size_t kDataExportCount = 0U;
inline constexpr std::size_t kRetiredForwarderCount = 0U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 0U;
inline constexpr std::size_t kUndocumentedCount = 278U;
inline constexpr std::size_t kAddedIn26340Count = 0U;

inline constexpr std::array<ExportDescriptor, 283U> kExports{{
    ExportDescriptor{ "CMP_GetBlockedDriverInfo", 1U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "CMP_GetServerSideDeviceInstallFlags", 2U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CMP_Get_Device_ID_List", 3U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CMP_Get_Device_ID_List_Size", 4U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "CMP_Init_Detection", 5U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "CMP_RegisterServiceNotification", 6U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::DecompOracleVerified, 16, false },
    ExportDescriptor{ "CMP_Register_Notification", 7U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CMP_Report_LogOn", 8U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "CMP_WaitNoPendingInstallEvents", 9U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CMP_WaitServicesAvailable", 10U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "CM_Add_Driver_PackageW", 11U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::ManualOracleVerified, 40, false },
    ExportDescriptor{ "CM_Add_Driver_Package_ExW", 12U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::ManualOracleVerified, 44, false },
    ExportDescriptor{ "CM_Add_Empty_Log_Conf", 13U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Add_Empty_Log_Conf_Ex", 14U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Add_IDA", 15U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Add_IDW", 16U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Add_ID_ExA", 17U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Add_ID_ExW", 18U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Add_Range", 19U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Add_Res_Des", 20U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Add_Res_Des_Ex", 21U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Apply_PowerScheme", 22U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "CM_Connect_MachineA", 23U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Connect_MachineW", 24U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Create_DevNodeA", 25U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Create_DevNodeW", 26U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Create_DevNode_ExA", 27U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Create_DevNode_ExW", 28U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Create_Range_List", 29U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Delete_Class_Key", 30U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Delete_Class_Key_Ex", 31U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Delete_DevNode_Key", 32U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Delete_DevNode_Key_Ex", 33U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Delete_Device_Interface_KeyA", 34U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Delete_Device_Interface_KeyW", 35U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Delete_Device_Interface_Key_ExA", 36U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Delete_Device_Interface_Key_ExW", 37U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Delete_Driver_PackageW", 38U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "CM_Delete_Driver_Package_ExW", 39U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "CM_Delete_PowerScheme", 40U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "CM_Delete_Range", 41U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Detect_Resource_Conflict", 42U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Detect_Resource_Conflict_Ex", 43U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Disable_DevNode", 44U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Disable_DevNode_Ex", 45U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Disconnect_Machine", 46U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CM_Dup_Range_List", 47U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Duplicate_PowerScheme", 48U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "CM_Enable_DevNode", 49U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Enable_DevNode_Ex", 50U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Enumerate_Classes", 51U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Enumerate_Classes_Ex", 52U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Enumerate_EnumeratorsA", 53U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CM_Enumerate_EnumeratorsW", 54U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Enumerate_Enumerators_ExA", 55U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CM_Enumerate_Enumerators_ExW", 56U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Export_Pnp_StateW", 57U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "CM_Find_Range", 58U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "CM_First_Range", 59U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Free_Log_Conf", 60U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Free_Log_Conf_Ex", 61U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Free_Log_Conf_Handle", 62U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CM_Free_Range_List", 63U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Free_Res_Des", 64U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Free_Res_Des_Ex", 65U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Free_Res_Des_Handle", 66U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CM_Free_Resource_Conflict_Handle", 67U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CM_Get_Child", 68U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_Child_Ex", 69U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Class_Key_NameA", 70U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Class_Key_NameW", 71U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Class_Key_Name_ExA", 72U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Class_Key_Name_ExW", 73U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Class_NameA", 74U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Class_NameW", 75U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Class_Name_ExA", 76U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Class_Name_ExW", 77U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Class_PropertyW", 78U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CM_Get_Class_Property_ExW", 79U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Get_Class_Property_Keys", 80U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Class_Property_Keys_Ex", 81U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Class_Registry_PropertyA", 82U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CM_Get_Class_Registry_PropertyW", 83U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Get_Depth", 84U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_Depth_Ex", 85U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_DevNode_Custom_PropertyA", 86U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Get_DevNode_Custom_PropertyW", 87U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CM_Get_DevNode_Custom_Property_ExA", 88U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Get_DevNode_Custom_Property_ExW", 89U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CM_Get_DevNode_PropertyW", 90U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Get_DevNode_Property_ExW", 91U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CM_Get_DevNode_Property_Keys", 92U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_DevNode_Property_Keys_Ex", 93U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_DevNode_Registry_PropertyA", 94U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Get_DevNode_Registry_PropertyW", 95U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CM_Get_DevNode_Registry_Property_ExA", 96U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Get_DevNode_Registry_Property_ExW", 97U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CM_Get_DevNode_Status", 98U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_DevNode_Status_Ex", 99U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Device_IDA", 100U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Device_IDW", 101U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Device_ID_ExA", 102U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Device_ID_ExW", 103U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Device_ID_ListA", 104U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Device_ID_ListW", 105U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Device_ID_List_ExA", 106U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Device_ID_List_ExW", 107U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Device_ID_List_SizeA", 108U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_Device_ID_List_SizeW", 109U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_Device_ID_List_Size_ExA", 110U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Device_ID_List_Size_ExW", 111U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Device_ID_Size", 112U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_Device_ID_Size_Ex", 113U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Device_Interface_AliasA", 114U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Device_Interface_AliasW", 115U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Device_Interface_Alias_ExA", 116U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Get_Device_Interface_Alias_ExW", 117U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CM_Get_Device_Interface_ListA", 118U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Device_Interface_ListW", 119U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Device_Interface_List_ExA", 120U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Get_Device_Interface_List_ExW", 121U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Get_Device_Interface_List_SizeA", 122U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Device_Interface_List_SizeW", 123U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Device_Interface_List_Size_ExA", 124U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Device_Interface_List_Size_ExW", 125U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Device_Interface_PropertyW", 126U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Get_Device_Interface_Property_ExW", 127U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CM_Get_Device_Interface_Property_KeysW", 128U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Device_Interface_Property_Keys_ExW", 129U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_First_Log_Conf", 130U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_First_Log_Conf_Ex", 131U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Global_State", 132U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Get_Global_State_Ex", 133U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_HW_Prof_FlagsA", 134U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_HW_Prof_FlagsW", 135U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_HW_Prof_Flags_ExA", 136U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_HW_Prof_Flags_ExW", 137U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Hardware_Profile_InfoA", 138U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_Hardware_Profile_InfoW", 139U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_Hardware_Profile_Info_ExA", 140U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Hardware_Profile_Info_ExW", 141U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Log_Conf_Priority", 142U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_Log_Conf_Priority_Ex", 143U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Next_Log_Conf", 144U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_Next_Log_Conf_Ex", 145U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Next_Res_Des", 146U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Next_Res_Des_Ex", 147U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Get_Parent", 148U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_Parent_Ex", 149U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Res_Des_Data", 150U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Res_Des_Data_Ex", 151U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Get_Res_Des_Data_Size", 152U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_Res_Des_Data_Size_Ex", 153U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Resource_Conflict_Count", 154U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Get_Resource_Conflict_DetailsA", 155U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_Resource_Conflict_DetailsW", 156U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_Sibling", 157U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Get_Sibling_Ex", 158U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Get_Version", 159U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CM_Get_Version_Ex", 160U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CM_Import_PowerScheme", 161U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "CM_Install_DevNodeW", 162U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::ManualOracleVerified, 32, false },
    ExportDescriptor{ "CM_Install_DevNode_ExW", 163U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::ManualOracleVerified, 36, false },
    ExportDescriptor{ "CM_Install_DriverW", 164U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "CM_Intersect_Range_List", 165U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Invert_Range_List", 166U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Is_Dock_Station_Present", 167U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CM_Is_Dock_Station_Present_Ex", 168U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Is_Version_Available", 169U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CM_Is_Version_Available_Ex", 170U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Locate_DevNodeA", 171U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Locate_DevNodeW", 172U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Locate_DevNode_ExA", 173U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Locate_DevNode_ExW", 174U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_MapCrToSpErr", 175U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "CM_MapCrToWin32Err", 176U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Merge_Range_List", 177U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Modify_Res_Des", 178U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Modify_Res_Des_Ex", 179U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Move_DevNode", 180U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Move_DevNode_Ex", 181U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Next_Range", 182U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Open_Class_KeyA", 183U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Open_Class_KeyW", 184U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Open_Class_Key_ExA", 185U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Open_Class_Key_ExW", 186U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Open_DevNode_Key", 187U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Open_DevNode_Key_Ex", 188U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Open_Device_Interface_KeyA", 189U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Open_Device_Interface_KeyW", 190U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Open_Device_Interface_Key_ExA", 191U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Open_Device_Interface_Key_ExW", 192U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Query_And_Remove_SubTreeA", 193U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Query_And_Remove_SubTreeW", 194U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Query_And_Remove_SubTree_ExA", 195U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Query_And_Remove_SubTree_ExW", 196U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Query_Arbitrator_Free_Data", 197U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Query_Arbitrator_Free_Data_Ex", 198U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Query_Arbitrator_Free_Size", 199U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Query_Arbitrator_Free_Size_Ex", 200U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Query_Remove_SubTree", 201U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Query_Remove_SubTree_Ex", 202U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Query_Resource_Conflict_List", 203U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Reenumerate_DevNode", 204U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Reenumerate_DevNode_Ex", 205U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Register_Device_Driver", 206U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Register_Device_Driver_Ex", 207U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Register_Device_InterfaceA", 208U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Register_Device_InterfaceW", 209U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "CM_Register_Device_Interface_ExA", 210U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Register_Device_Interface_ExW", 211U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "CM_Register_Notification", 212U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Remove_SubTree", 213U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Remove_SubTree_Ex", 214U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Request_Device_EjectA", 215U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Request_Device_EjectW", 216U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Request_Device_Eject_ExA", 217U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Request_Device_Eject_ExW", 218U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Request_Eject_PC", 219U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "CM_Request_Eject_PC_Ex", 220U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CM_RestoreAll_DefaultPowerSchemes", 221U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "CM_Restore_DefaultPowerScheme", 222U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "CM_Run_Detection", 223U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "CM_Run_Detection_Ex", 224U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Set_ActiveScheme", 225U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "CM_Set_Class_PropertyW", 226U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Set_Class_Property_ExW", 227U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Set_Class_Registry_PropertyA", 228U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Set_Class_Registry_PropertyW", 229U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Set_DevNode_Problem", 230U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Set_DevNode_Problem_Ex", 231U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Set_DevNode_PropertyW", 232U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Set_DevNode_Property_ExW", 233U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Set_DevNode_Registry_PropertyA", 234U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Set_DevNode_Registry_PropertyW", 235U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Set_DevNode_Registry_Property_ExA", 236U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Set_DevNode_Registry_Property_ExW", 237U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Set_Device_Interface_PropertyW", 238U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Set_Device_Interface_Property_ExW", 239U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "CM_Set_HW_Prof", 240U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Set_HW_Prof_Ex", 241U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Set_HW_Prof_FlagsA", 242U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Set_HW_Prof_FlagsW", 243U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "CM_Set_HW_Prof_Flags_ExA", 244U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Set_HW_Prof_Flags_ExW", 245U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "CM_Setup_DevNode", 246U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Setup_DevNode_Ex", 247U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Test_Range_Available", 248U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "CM_Uninstall_DevNode", 249U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Uninstall_DevNode_Ex", 250U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Uninstall_DriverW", 251U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "CM_Unregister_Device_InterfaceA", 252U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Unregister_Device_InterfaceW", 253U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "CM_Unregister_Device_Interface_ExA", 254U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Unregister_Device_Interface_ExW", 255U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "CM_Unregister_Notification", 256U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkHeaderNoWow, -1, false },
    ExportDescriptor{ "CM_Write_UserPowerKey", 257U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::DecompOracleVerified, 32, false },
    ExportDescriptor{ "DevCloseObjectQuery", 258U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DevCreateObjectQuery", 259U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::SdkOracleVerified, 36, false },
    ExportDescriptor{ "DevCreateObjectQueryEx", 260U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "General", AbiSource::SdkOracleVerified, 44, false },
    ExportDescriptor{ "DevCreateObjectQueryFromId", 261U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "DevCreateObjectQueryFromIdEx", 262U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "General", AbiSource::SdkOracleVerified, 48, false },
    ExportDescriptor{ "DevCreateObjectQueryFromIds", 263U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "DevCreateObjectQueryFromIdsEx", 264U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "General", AbiSource::SdkOracleVerified, 48, false },
    ExportDescriptor{ "DevFindProperty", 265U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "DevFreeObjectProperties", 266U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DevFreeObjects", 267U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DevGetObjectProperties", 268U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "DevGetObjectPropertiesEx", 269U, ExportKind::Function, DocStatus::Undocumented, 26100U, 9, true, "", "General", AbiSource::CrossDllOracleVerified, 36, false },
    ExportDescriptor{ "DevGetObjects", 270U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "DevGetObjectsEx", 271U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::CrossDllOracleVerified, 40, false },
    ExportDescriptor{ "DevSetObjectProperties", 272U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "SwDeviceClose", 273U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "SwDeviceCreate", 274U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::SdkOracleVerified, 32, false },
    ExportDescriptor{ "SwDeviceGetAttributes", 275U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SwDeviceGetLifetime", 276U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SwDeviceInterfacePropertySet", 277U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "SwDeviceInterfaceRegister", 278U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::SdkOracleVerified, 28, false },
    ExportDescriptor{ "SwDeviceInterfaceSetState", 279U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SwDevicePropertySet", 280U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "SwDeviceSetAttributes", 281U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "SwDeviceSetLifetime", 282U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "SwMemFree", 283U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
}};

/// @brief Verified via SysWOW64 `_CMP_GetBlockedDriverInfo@16` (4x4B = 16B). (ord=1 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnCMP_GetBlockedDriverInfo = std::uint32_t(CBNT_WINAPI*)(std::uint8_t* buffer, std::uint32_t* length, std::uint32_t flags, void* machine);
[[nodiscard]] inline std::expected<TFnCMP_GetBlockedDriverInfo, LoadError> ResolveCMP_GetBlockedDriverInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCMP_GetBlockedDriverInfo>(s_cache, ModuleName, "CMP_GetBlockedDriverInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCMP_GetBlockedDriverInfo(std::uint8_t* buffer, std::uint32_t* length, std::uint32_t flags, void* machine) noexcept
{
    const auto fn = ResolveCMP_GetBlockedDriverInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, length, flags, machine);
}
/// @brief Dynamic wrapper for `CMP_GetServerSideDeviceInstallFlags` (ord=2 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnCMP_GetServerSideDeviceInstallFlags = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::int32_t value, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnCMP_GetServerSideDeviceInstallFlags, LoadError> ResolveCMP_GetServerSideDeviceInstallFlags() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCMP_GetServerSideDeviceInstallFlags>(s_cache, ModuleName, "CMP_GetServerSideDeviceInstallFlags");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCMP_GetServerSideDeviceInstallFlags(std::uint32_t* outValue, std::int32_t value, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveCMP_GetServerSideDeviceInstallFlags();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, value, contextValue);
}
/// @brief Dynamic wrapper for `CMP_Get_Device_ID_List` (ord=3 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCMP_Get_Device_ID_List = std::uint32_t(CBNT_WINAPI*)(wchar_t* sourceString, wchar_t* buffer, std::uint32_t bufferLen, std::int32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCMP_Get_Device_ID_List, LoadError> ResolveCMP_Get_Device_ID_List() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCMP_Get_Device_ID_List>(s_cache, ModuleName, "CMP_Get_Device_ID_List");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCMP_Get_Device_ID_List(wchar_t* sourceString, wchar_t* buffer, std::uint32_t bufferLen, std::int32_t ulFlags) noexcept
{
    const auto fn = ResolveCMP_Get_Device_ID_List();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceString, buffer, bufferLen, ulFlags);
}
/// @brief Dynamic wrapper for `CMP_Get_Device_ID_List_Size` (ord=4 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnCMP_Get_Device_ID_List_Size = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulLen, wchar_t* sourceString, std::int32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCMP_Get_Device_ID_List_Size, LoadError> ResolveCMP_Get_Device_ID_List_Size() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCMP_Get_Device_ID_List_Size>(s_cache, ModuleName, "CMP_Get_Device_ID_List_Size");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCMP_Get_Device_ID_List_Size(std::uint32_t* pulLen, wchar_t* sourceString, std::int32_t ulFlags) noexcept
{
    const auto fn = ResolveCMP_Get_Device_ID_List_Size();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulLen, sourceString, ulFlags);
}
/// @brief Dynamic wrapper for `CMP_Init_Detection` (ord=5 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnCMP_Init_Detection = std::uintptr_t(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnCMP_Init_Detection, LoadError> ResolveCMP_Init_Detection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCMP_Init_Detection>(s_cache, ModuleName, "CMP_Init_Detection");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeCMP_Init_Detection(std::int32_t value) noexcept
{
    const auto fn = ResolveCMP_Init_Detection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief ICF-folded constant-return/no-op stub verified by SysWOW64 ret 16 & Build 26340 body. (ord=6 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=16B)
using TFnCMP_RegisterServiceNotification = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnCMP_RegisterServiceNotification, LoadError> ResolveCMP_RegisterServiceNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCMP_RegisterServiceNotification>(s_cache, ModuleName, "CMP_RegisterServiceNotification");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCMP_RegisterServiceNotification(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveCMP_RegisterServiceNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Dynamic wrapper for `CMP_Register_Notification` (ord=7 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCMP_Register_Notification = std::uint32_t(CBNT_WINAPI*)(void* pFilter, std::uintptr_t pContext, void* pCallback, const wchar_t* pszSrc, void** pNotifyContext);
[[nodiscard]] inline std::expected<TFnCMP_Register_Notification, LoadError> ResolveCMP_Register_Notification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCMP_Register_Notification>(s_cache, ModuleName, "CMP_Register_Notification");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCMP_Register_Notification(void* pFilter, std::uintptr_t pContext, void* pCallback, const wchar_t* pszSrc, void** pNotifyContext) noexcept
{
    const auto fn = ResolveCMP_Register_Notification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pFilter, pContext, pCallback, pszSrc, pNotifyContext);
}
/// @brief Internal PnP logon notification + SysWOW64 ret 8 (8B stdcall). (ord=8 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnCMP_Report_LogOn = std::uint32_t(CBNT_WINAPI*)(std::uint32_t magic, std::uint32_t processId);
[[nodiscard]] inline std::expected<TFnCMP_Report_LogOn, LoadError> ResolveCMP_Report_LogOn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCMP_Report_LogOn>(s_cache, ModuleName, "CMP_Report_LogOn");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCMP_Report_LogOn(std::uint32_t magic, std::uint32_t processId) noexcept
{
    const auto fn = ResolveCMP_Report_LogOn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(magic, processId);
}
/// @brief Dynamic wrapper for `CMP_WaitNoPendingInstallEvents` (ord=9 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCMP_WaitNoPendingInstallEvents = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dwTimeout);
[[nodiscard]] inline std::expected<TFnCMP_WaitNoPendingInstallEvents, LoadError> ResolveCMP_WaitNoPendingInstallEvents() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCMP_WaitNoPendingInstallEvents>(s_cache, ModuleName, "CMP_WaitNoPendingInstallEvents");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCMP_WaitNoPendingInstallEvents(std::uint32_t dwTimeout) noexcept
{
    const auto fn = ResolveCMP_WaitNoPendingInstallEvents();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwTimeout);
}
/// @brief Dynamic wrapper for `CMP_WaitServicesAvailable` (ord=10 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnCMP_WaitServicesAvailable = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnCMP_WaitServicesAvailable, LoadError> ResolveCMP_WaitServicesAvailable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCMP_WaitServicesAvailable>(s_cache, ModuleName, "CMP_WaitServicesAvailable");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCMP_WaitServicesAvailable(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveCMP_WaitServicesAvailable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Verified via SysWOW64 `ret 40` + `Local_CM_Add_Driver_Package` (9 args incl. 8B callbackContext = 40B). (ord=11 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=40B)
using TFnCM_Add_Driver_PackageW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* driverPackageInfPath, const wchar_t* destinationInfPath, std::uint16_t processorArchitecture, void* callback, std::uint64_t callbackContext, wchar_t* targetDriverInfPath, std::uint32_t* targetDriverInfPathLength, std::uint32_t* needReboot, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCM_Add_Driver_PackageW, LoadError> ResolveCM_Add_Driver_PackageW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Add_Driver_PackageW>(s_cache, ModuleName, "CM_Add_Driver_PackageW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Add_Driver_PackageW(const wchar_t* driverPackageInfPath, const wchar_t* destinationInfPath, std::uint16_t processorArchitecture, void* callback, std::uint64_t callbackContext, wchar_t* targetDriverInfPath, std::uint32_t* targetDriverInfPathLength, std::uint32_t* needReboot, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCM_Add_Driver_PackageW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(driverPackageInfPath, destinationInfPath, processorArchitecture, callback, callbackContext, targetDriverInfPath, targetDriverInfPathLength, needReboot, flags);
}
/// @brief Verified via SysWOW64 `_CM_Add_Driver_Package_ExW@44` (forwards 40B to CM_Add_Driver_PackageW + HMACHINE). (ord=12 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=44B)
using TFnCM_Add_Driver_Package_ExW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* driverPackageInfPath, const wchar_t* destinationInfPath, std::uint16_t processorArchitecture, void* callback, std::uint64_t callbackContext, wchar_t* targetDriverInfPath, std::uint32_t* targetDriverInfPathLength, std::uint32_t* needReboot, std::uint32_t flags, void* machine);
[[nodiscard]] inline std::expected<TFnCM_Add_Driver_Package_ExW, LoadError> ResolveCM_Add_Driver_Package_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Add_Driver_Package_ExW>(s_cache, ModuleName, "CM_Add_Driver_Package_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Add_Driver_Package_ExW(const wchar_t* driverPackageInfPath, const wchar_t* destinationInfPath, std::uint16_t processorArchitecture, void* callback, std::uint64_t callbackContext, wchar_t* targetDriverInfPath, std::uint32_t* targetDriverInfPathLength, std::uint32_t* needReboot, std::uint32_t flags, void* machine) noexcept
{
    const auto fn = ResolveCM_Add_Driver_Package_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(driverPackageInfPath, destinationInfPath, processorArchitecture, callback, callbackContext, targetDriverInfPath, targetDriverInfPathLength, needReboot, flags, machine);
}
/// @brief Dynamic wrapper for `CM_Add_Empty_Log_Conf` (ord=13 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Add_Empty_Log_Conf = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t* plcLogConf, std::uint32_t dnDevInst, std::uint32_t priority, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Add_Empty_Log_Conf, LoadError> ResolveCM_Add_Empty_Log_Conf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Add_Empty_Log_Conf>(s_cache, ModuleName, "CM_Add_Empty_Log_Conf");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Add_Empty_Log_Conf(std::uintptr_t* plcLogConf, std::uint32_t dnDevInst, std::uint32_t priority, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Add_Empty_Log_Conf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(plcLogConf, dnDevInst, priority, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Add_Empty_Log_Conf_Ex` (ord=14 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Add_Empty_Log_Conf_Ex = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t* plcLogConf, std::uint32_t dnDevInst, std::uint32_t priority, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Add_Empty_Log_Conf_Ex, LoadError> ResolveCM_Add_Empty_Log_Conf_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Add_Empty_Log_Conf_Ex>(s_cache, ModuleName, "CM_Add_Empty_Log_Conf_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Add_Empty_Log_Conf_Ex(std::uintptr_t* plcLogConf, std::uint32_t dnDevInst, std::uint32_t priority, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Add_Empty_Log_Conf_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(plcLogConf, dnDevInst, priority, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Add_IDA` (ord=15 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Add_IDA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, char* pszID, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Add_IDA, LoadError> ResolveCM_Add_IDA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Add_IDA>(s_cache, ModuleName, "CM_Add_IDA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Add_IDA(std::uint32_t dnDevInst, char* pszID, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Add_IDA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, pszID, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Add_IDW` (ord=16 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Add_IDW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, wchar_t* pszID, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Add_IDW, LoadError> ResolveCM_Add_IDW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Add_IDW>(s_cache, ModuleName, "CM_Add_IDW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Add_IDW(std::uint32_t dnDevInst, wchar_t* pszID, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Add_IDW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, pszID, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Add_ID_ExA` (ord=17 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Add_ID_ExA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, char* pszID, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Add_ID_ExA, LoadError> ResolveCM_Add_ID_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Add_ID_ExA>(s_cache, ModuleName, "CM_Add_ID_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Add_ID_ExA(std::uint32_t dnDevInst, char* pszID, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Add_ID_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, pszID, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Add_ID_ExW` (ord=18 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Add_ID_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, wchar_t* pszID, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Add_ID_ExW, LoadError> ResolveCM_Add_ID_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Add_ID_ExW>(s_cache, ModuleName, "CM_Add_ID_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Add_ID_ExW(std::uint32_t dnDevInst, wchar_t* pszID, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Add_ID_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, pszID, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Add_Range` (ord=19 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Add_Range = std::uint32_t(CBNT_WINAPI*)(std::uint64_t ullStartValue, std::uint64_t ullEndValue, std::uintptr_t rlh, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Add_Range, LoadError> ResolveCM_Add_Range() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Add_Range>(s_cache, ModuleName, "CM_Add_Range");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Add_Range(std::uint64_t ullStartValue, std::uint64_t ullEndValue, std::uintptr_t rlh, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Add_Range();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ullStartValue, ullEndValue, rlh, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Add_Res_Des` (ord=20 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Add_Res_Des = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t* prdResDes, std::uintptr_t lcLogConf, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Add_Res_Des, LoadError> ResolveCM_Add_Res_Des() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Add_Res_Des>(s_cache, ModuleName, "CM_Add_Res_Des");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Add_Res_Des(std::uintptr_t* prdResDes, std::uintptr_t lcLogConf, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Add_Res_Des();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(prdResDes, lcLogConf, resourceID, resourceData, resourceLen, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Add_Res_Des_Ex` (ord=21 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Add_Res_Des_Ex = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t* prdResDes, std::uintptr_t lcLogConf, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Add_Res_Des_Ex, LoadError> ResolveCM_Add_Res_Des_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Add_Res_Des_Ex>(s_cache, ModuleName, "CM_Add_Res_Des_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Add_Res_Des_Ex(std::uintptr_t* prdResDes, std::uintptr_t lcLogConf, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Add_Res_Des_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(prdResDes, lcLogConf, resourceID, resourceData, resourceLen, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Apply_PowerScheme` (ord=22 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnCM_Apply_PowerScheme = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCM_Apply_PowerScheme, LoadError> ResolveCM_Apply_PowerScheme() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Apply_PowerScheme>(s_cache, ModuleName, "CM_Apply_PowerScheme");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Apply_PowerScheme() noexcept
{
    const auto fn = ResolveCM_Apply_PowerScheme();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `CM_Connect_MachineA` (ord=23 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Connect_MachineA = std::uint32_t(CBNT_WINAPI*)(const char* UNCServerName, void** phMachine);
[[nodiscard]] inline std::expected<TFnCM_Connect_MachineA, LoadError> ResolveCM_Connect_MachineA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Connect_MachineA>(s_cache, ModuleName, "CM_Connect_MachineA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Connect_MachineA(const char* UNCServerName, void** phMachine) noexcept
{
    const auto fn = ResolveCM_Connect_MachineA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(UNCServerName, phMachine);
}
/// @brief Dynamic wrapper for `CM_Connect_MachineW` (ord=24 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Connect_MachineW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* UNCServerName, void** phMachine);
[[nodiscard]] inline std::expected<TFnCM_Connect_MachineW, LoadError> ResolveCM_Connect_MachineW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Connect_MachineW>(s_cache, ModuleName, "CM_Connect_MachineW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Connect_MachineW(const wchar_t* UNCServerName, void** phMachine) noexcept
{
    const auto fn = ResolveCM_Connect_MachineW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(UNCServerName, phMachine);
}
/// @brief Dynamic wrapper for `CM_Create_DevNodeA` (ord=25 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Create_DevNodeA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pdnDevInst, char* pDeviceID, std::uint32_t dnParent, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Create_DevNodeA, LoadError> ResolveCM_Create_DevNodeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Create_DevNodeA>(s_cache, ModuleName, "CM_Create_DevNodeA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Create_DevNodeA(std::uint32_t* pdnDevInst, char* pDeviceID, std::uint32_t dnParent, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Create_DevNodeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdnDevInst, pDeviceID, dnParent, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Create_DevNodeW` (ord=26 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Create_DevNodeW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pdnDevInst, wchar_t* pDeviceID, std::uint32_t dnParent, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Create_DevNodeW, LoadError> ResolveCM_Create_DevNodeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Create_DevNodeW>(s_cache, ModuleName, "CM_Create_DevNodeW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Create_DevNodeW(std::uint32_t* pdnDevInst, wchar_t* pDeviceID, std::uint32_t dnParent, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Create_DevNodeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdnDevInst, pDeviceID, dnParent, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Create_DevNode_ExA` (ord=27 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Create_DevNode_ExA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pdnDevInst, char* pDeviceID, std::uint32_t dnParent, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Create_DevNode_ExA, LoadError> ResolveCM_Create_DevNode_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Create_DevNode_ExA>(s_cache, ModuleName, "CM_Create_DevNode_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Create_DevNode_ExA(std::uint32_t* pdnDevInst, char* pDeviceID, std::uint32_t dnParent, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Create_DevNode_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdnDevInst, pDeviceID, dnParent, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Create_DevNode_ExW` (ord=28 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Create_DevNode_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pdnDevInst, wchar_t* pDeviceID, std::uint32_t dnParent, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Create_DevNode_ExW, LoadError> ResolveCM_Create_DevNode_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Create_DevNode_ExW>(s_cache, ModuleName, "CM_Create_DevNode_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Create_DevNode_ExW(std::uint32_t* pdnDevInst, wchar_t* pDeviceID, std::uint32_t dnParent, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Create_DevNode_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdnDevInst, pDeviceID, dnParent, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Create_Range_List` (ord=29 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Create_Range_List = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t* prlh, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Create_Range_List, LoadError> ResolveCM_Create_Range_List() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Create_Range_List>(s_cache, ModuleName, "CM_Create_Range_List");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Create_Range_List(std::uintptr_t* prlh, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Create_Range_List();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(prlh, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Delete_Class_Key` (ord=30 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Delete_Class_Key = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Delete_Class_Key, LoadError> ResolveCM_Delete_Class_Key() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Delete_Class_Key>(s_cache, ModuleName, "CM_Delete_Class_Key");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Delete_Class_Key(GUID* classGuid, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Delete_Class_Key();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Delete_Class_Key_Ex` (ord=31 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Delete_Class_Key_Ex = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Delete_Class_Key_Ex, LoadError> ResolveCM_Delete_Class_Key_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Delete_Class_Key_Ex>(s_cache, ModuleName, "CM_Delete_Class_Key_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Delete_Class_Key_Ex(GUID* classGuid, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Delete_Class_Key_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Delete_DevNode_Key` (ord=32 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Delete_DevNode_Key = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevNode, std::uint32_t ulHardwareProfile, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Delete_DevNode_Key, LoadError> ResolveCM_Delete_DevNode_Key() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Delete_DevNode_Key>(s_cache, ModuleName, "CM_Delete_DevNode_Key");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Delete_DevNode_Key(std::uint32_t dnDevNode, std::uint32_t ulHardwareProfile, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Delete_DevNode_Key();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevNode, ulHardwareProfile, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Delete_DevNode_Key_Ex` (ord=33 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Delete_DevNode_Key_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevNode, std::uint32_t ulHardwareProfile, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Delete_DevNode_Key_Ex, LoadError> ResolveCM_Delete_DevNode_Key_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Delete_DevNode_Key_Ex>(s_cache, ModuleName, "CM_Delete_DevNode_Key_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Delete_DevNode_Key_Ex(std::uint32_t dnDevNode, std::uint32_t ulHardwareProfile, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Delete_DevNode_Key_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevNode, ulHardwareProfile, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Delete_Device_Interface_KeyA` (ord=34 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Delete_Device_Interface_KeyA = std::uint32_t(CBNT_WINAPI*)(const char* pszDeviceInterface, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Delete_Device_Interface_KeyA, LoadError> ResolveCM_Delete_Device_Interface_KeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Delete_Device_Interface_KeyA>(s_cache, ModuleName, "CM_Delete_Device_Interface_KeyA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Delete_Device_Interface_KeyA(const char* pszDeviceInterface, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Delete_Device_Interface_KeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Delete_Device_Interface_KeyW` (ord=35 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Delete_Device_Interface_KeyW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszDeviceInterface, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Delete_Device_Interface_KeyW, LoadError> ResolveCM_Delete_Device_Interface_KeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Delete_Device_Interface_KeyW>(s_cache, ModuleName, "CM_Delete_Device_Interface_KeyW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Delete_Device_Interface_KeyW(const wchar_t* pszDeviceInterface, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Delete_Device_Interface_KeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Delete_Device_Interface_Key_ExA` (ord=36 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Delete_Device_Interface_Key_ExA = std::uint32_t(CBNT_WINAPI*)(const char* pszDeviceInterface, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Delete_Device_Interface_Key_ExA, LoadError> ResolveCM_Delete_Device_Interface_Key_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Delete_Device_Interface_Key_ExA>(s_cache, ModuleName, "CM_Delete_Device_Interface_Key_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Delete_Device_Interface_Key_ExA(const char* pszDeviceInterface, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Delete_Device_Interface_Key_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Delete_Device_Interface_Key_ExW` (ord=37 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Delete_Device_Interface_Key_ExW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszDeviceInterface, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Delete_Device_Interface_Key_ExW, LoadError> ResolveCM_Delete_Device_Interface_Key_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Delete_Device_Interface_Key_ExW>(s_cache, ModuleName, "CM_Delete_Device_Interface_Key_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Delete_Device_Interface_Key_ExW(const wchar_t* pszDeviceInterface, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Delete_Device_Interface_Key_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, ulFlags, hMachine);
}
/// @brief Verified via SysWOW64 `_CM_Delete_Driver_PackageW@24` + `Local_CM_Delete_Driver_Package` (4+4+8+4+4 = 24B). (ord=38 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnCM_Delete_Driver_PackageW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* driverPackageInfPath, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCM_Delete_Driver_PackageW, LoadError> ResolveCM_Delete_Driver_PackageW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Delete_Driver_PackageW>(s_cache, ModuleName, "CM_Delete_Driver_PackageW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Delete_Driver_PackageW(const wchar_t* driverPackageInfPath, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCM_Delete_Driver_PackageW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(driverPackageInfPath, callback, callbackContext, needReboot, flags);
}
/// @brief Verified via SysWOW64 `_CM_Delete_Driver_Package_ExW@28` (forwards 24B to CM_Delete_Driver_PackageW + HMACHINE). (ord=39 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnCM_Delete_Driver_Package_ExW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* driverPackageInfPath, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags, void* machine);
[[nodiscard]] inline std::expected<TFnCM_Delete_Driver_Package_ExW, LoadError> ResolveCM_Delete_Driver_Package_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Delete_Driver_Package_ExW>(s_cache, ModuleName, "CM_Delete_Driver_Package_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Delete_Driver_Package_ExW(const wchar_t* driverPackageInfPath, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags, void* machine) noexcept
{
    const auto fn = ResolveCM_Delete_Driver_Package_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(driverPackageInfPath, callback, callbackContext, needReboot, flags, machine);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=40 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnCM_Delete_PowerScheme = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnCM_Delete_PowerScheme, LoadError> ResolveCM_Delete_PowerScheme() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Delete_PowerScheme>(s_cache, ModuleName, "CM_Delete_PowerScheme");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Delete_PowerScheme(std::uint32_t flags, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveCM_Delete_PowerScheme();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, flags2);
}
/// @brief Dynamic wrapper for `CM_Delete_Range` (ord=41 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Delete_Range = std::uint32_t(CBNT_WINAPI*)(std::uint64_t ullStartValue, std::uint64_t ullEndValue, std::uintptr_t rlh, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Delete_Range, LoadError> ResolveCM_Delete_Range() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Delete_Range>(s_cache, ModuleName, "CM_Delete_Range");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Delete_Range(std::uint64_t ullStartValue, std::uint64_t ullEndValue, std::uintptr_t rlh, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Delete_Range();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ullStartValue, ullEndValue, rlh, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Detect_Resource_Conflict` (ord=42 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Detect_Resource_Conflict = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::int32_t* pbConflictDetected, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Detect_Resource_Conflict, LoadError> ResolveCM_Detect_Resource_Conflict() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Detect_Resource_Conflict>(s_cache, ModuleName, "CM_Detect_Resource_Conflict");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Detect_Resource_Conflict(std::uint32_t dnDevInst, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::int32_t* pbConflictDetected, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Detect_Resource_Conflict();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, resourceID, resourceData, resourceLen, pbConflictDetected, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Detect_Resource_Conflict_Ex` (ord=43 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Detect_Resource_Conflict_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::int32_t* pbConflictDetected, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Detect_Resource_Conflict_Ex, LoadError> ResolveCM_Detect_Resource_Conflict_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Detect_Resource_Conflict_Ex>(s_cache, ModuleName, "CM_Detect_Resource_Conflict_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Detect_Resource_Conflict_Ex(std::uint32_t dnDevInst, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::int32_t* pbConflictDetected, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Detect_Resource_Conflict_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, resourceID, resourceData, resourceLen, pbConflictDetected, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Disable_DevNode` (ord=44 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Disable_DevNode = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Disable_DevNode, LoadError> ResolveCM_Disable_DevNode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Disable_DevNode>(s_cache, ModuleName, "CM_Disable_DevNode");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Disable_DevNode(std::uint32_t dnDevInst, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Disable_DevNode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Disable_DevNode_Ex` (ord=45 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Disable_DevNode_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Disable_DevNode_Ex, LoadError> ResolveCM_Disable_DevNode_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Disable_DevNode_Ex>(s_cache, ModuleName, "CM_Disable_DevNode_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Disable_DevNode_Ex(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Disable_DevNode_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Disconnect_Machine` (ord=46 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCM_Disconnect_Machine = std::uint32_t(CBNT_WINAPI*)(void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Disconnect_Machine, LoadError> ResolveCM_Disconnect_Machine() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Disconnect_Machine>(s_cache, ModuleName, "CM_Disconnect_Machine");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Disconnect_Machine(void* hMachine) noexcept
{
    const auto fn = ResolveCM_Disconnect_Machine();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMachine);
}
/// @brief Dynamic wrapper for `CM_Dup_Range_List` (ord=47 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Dup_Range_List = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t rlhOld, std::uintptr_t rlhNew, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Dup_Range_List, LoadError> ResolveCM_Dup_Range_List() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Dup_Range_List>(s_cache, ModuleName, "CM_Dup_Range_List");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Dup_Range_List(std::uintptr_t rlhOld, std::uintptr_t rlhNew, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Dup_Range_List();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rlhOld, rlhNew, ulFlags);
}
/// @brief ICF-folded constant-return/no-op stub verified by SysWOW64 ret 12 & Build 26340 body. (ord=48 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnCM_Duplicate_PowerScheme = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnCM_Duplicate_PowerScheme, LoadError> ResolveCM_Duplicate_PowerScheme() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Duplicate_PowerScheme>(s_cache, ModuleName, "CM_Duplicate_PowerScheme");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Duplicate_PowerScheme(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveCM_Duplicate_PowerScheme();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Dynamic wrapper for `CM_Enable_DevNode` (ord=49 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Enable_DevNode = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Enable_DevNode, LoadError> ResolveCM_Enable_DevNode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Enable_DevNode>(s_cache, ModuleName, "CM_Enable_DevNode");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Enable_DevNode(std::uint32_t dnDevInst, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Enable_DevNode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Enable_DevNode_Ex` (ord=50 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Enable_DevNode_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Enable_DevNode_Ex, LoadError> ResolveCM_Enable_DevNode_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Enable_DevNode_Ex>(s_cache, ModuleName, "CM_Enable_DevNode_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Enable_DevNode_Ex(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Enable_DevNode_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Enumerate_Classes` (ord=51 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Enumerate_Classes = std::uint32_t(CBNT_WINAPI*)(std::uint32_t ulClassIndex, GUID* classGuid, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Enumerate_Classes, LoadError> ResolveCM_Enumerate_Classes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Enumerate_Classes>(s_cache, ModuleName, "CM_Enumerate_Classes");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Enumerate_Classes(std::uint32_t ulClassIndex, GUID* classGuid, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Enumerate_Classes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulClassIndex, classGuid, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Enumerate_Classes_Ex` (ord=52 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Enumerate_Classes_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t ulClassIndex, GUID* classGuid, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Enumerate_Classes_Ex, LoadError> ResolveCM_Enumerate_Classes_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Enumerate_Classes_Ex>(s_cache, ModuleName, "CM_Enumerate_Classes_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Enumerate_Classes_Ex(std::uint32_t ulClassIndex, GUID* classGuid, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Enumerate_Classes_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulClassIndex, classGuid, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Enumerate_EnumeratorsA` (ord=53 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCM_Enumerate_EnumeratorsA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t ulEnumIndex, char* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Enumerate_EnumeratorsA, LoadError> ResolveCM_Enumerate_EnumeratorsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Enumerate_EnumeratorsA>(s_cache, ModuleName, "CM_Enumerate_EnumeratorsA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Enumerate_EnumeratorsA(std::uint32_t ulEnumIndex, char* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Enumerate_EnumeratorsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulEnumIndex, buffer, pulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Enumerate_EnumeratorsW` (ord=54 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Enumerate_EnumeratorsW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t ulEnumIndex, wchar_t* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Enumerate_EnumeratorsW, LoadError> ResolveCM_Enumerate_EnumeratorsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Enumerate_EnumeratorsW>(s_cache, ModuleName, "CM_Enumerate_EnumeratorsW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Enumerate_EnumeratorsW(std::uint32_t ulEnumIndex, wchar_t* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Enumerate_EnumeratorsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulEnumIndex, buffer, pulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Enumerate_Enumerators_ExA` (ord=55 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCM_Enumerate_Enumerators_ExA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t ulEnumIndex, char* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Enumerate_Enumerators_ExA, LoadError> ResolveCM_Enumerate_Enumerators_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Enumerate_Enumerators_ExA>(s_cache, ModuleName, "CM_Enumerate_Enumerators_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Enumerate_Enumerators_ExA(std::uint32_t ulEnumIndex, char* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Enumerate_Enumerators_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulEnumIndex, buffer, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Enumerate_Enumerators_ExW` (ord=56 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Enumerate_Enumerators_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t ulEnumIndex, wchar_t* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Enumerate_Enumerators_ExW, LoadError> ResolveCM_Enumerate_Enumerators_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Enumerate_Enumerators_ExW>(s_cache, ModuleName, "CM_Enumerate_Enumerators_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Enumerate_Enumerators_ExW(std::uint32_t ulEnumIndex, wchar_t* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Enumerate_Enumerators_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulEnumIndex, buffer, pulLength, ulFlags, hMachine);
}
/// @brief Verified via SysWOW64 `_CM_Export_Pnp_StateW@28` + `Local_CM_Export_Pnp_State` (4+4+4+8+4+4 = 28B). (ord=57 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnCM_Export_Pnp_StateW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* outputFile, void* callback, std::uint32_t filterFlags, std::uint64_t callbackContext, void* reserved, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCM_Export_Pnp_StateW, LoadError> ResolveCM_Export_Pnp_StateW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Export_Pnp_StateW>(s_cache, ModuleName, "CM_Export_Pnp_StateW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Export_Pnp_StateW(const wchar_t* outputFile, void* callback, std::uint32_t filterFlags, std::uint64_t callbackContext, void* reserved, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCM_Export_Pnp_StateW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputFile, callback, filterFlags, callbackContext, reserved, flags);
}
/// @brief Dynamic wrapper for `CM_Find_Range` (ord=58 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnCM_Find_Range = std::uint32_t(CBNT_WINAPI*)(std::uint64_t* pullStart, std::uint64_t ullStart, std::uint32_t ulLength, std::uint64_t ullAlignment, std::uint64_t ullEnd, std::uintptr_t rlh, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Find_Range, LoadError> ResolveCM_Find_Range() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Find_Range>(s_cache, ModuleName, "CM_Find_Range");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Find_Range(std::uint64_t* pullStart, std::uint64_t ullStart, std::uint32_t ulLength, std::uint64_t ullAlignment, std::uint64_t ullEnd, std::uintptr_t rlh, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Find_Range();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pullStart, ullStart, ulLength, ullAlignment, ullEnd, rlh, ulFlags);
}
/// @brief Dynamic wrapper for `CM_First_Range` (ord=59 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_First_Range = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t rlh, std::uint64_t* pullStart, std::uint64_t* pullEnd, std::uintptr_t* preElement, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_First_Range, LoadError> ResolveCM_First_Range() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_First_Range>(s_cache, ModuleName, "CM_First_Range");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_First_Range(std::uintptr_t rlh, std::uint64_t* pullStart, std::uint64_t* pullEnd, std::uintptr_t* preElement, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_First_Range();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rlh, pullStart, pullEnd, preElement, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Free_Log_Conf` (ord=60 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Free_Log_Conf = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t lcLogConfToBeFreed, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Free_Log_Conf, LoadError> ResolveCM_Free_Log_Conf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Free_Log_Conf>(s_cache, ModuleName, "CM_Free_Log_Conf");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Free_Log_Conf(std::uintptr_t lcLogConfToBeFreed, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Free_Log_Conf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lcLogConfToBeFreed, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Free_Log_Conf_Ex` (ord=61 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Free_Log_Conf_Ex = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t lcLogConfToBeFreed, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Free_Log_Conf_Ex, LoadError> ResolveCM_Free_Log_Conf_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Free_Log_Conf_Ex>(s_cache, ModuleName, "CM_Free_Log_Conf_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Free_Log_Conf_Ex(std::uintptr_t lcLogConfToBeFreed, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Free_Log_Conf_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lcLogConfToBeFreed, ulFlags, hMachine);
}
/// @brief Frees the process allocation that represents a logical configuration handle. This operation leaves the device's resource assignments in place. (ord=62 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B)
using TFnCM_Free_Log_Conf_Handle = CONFIGRET(CBNT_WINAPI*)(LOG_CONF lcLogConf);
[[nodiscard]] inline std::expected<TFnCM_Free_Log_Conf_Handle, LoadError> ResolveCM_Free_Log_Conf_Handle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Free_Log_Conf_Handle>(s_cache, ModuleName, "CM_Free_Log_Conf_Handle");
}
[[nodiscard]] inline std::expected<CONFIGRET, LoadError> InvokeCM_Free_Log_Conf_Handle(LOG_CONF lcLogConf) noexcept
{
    const auto fn = ResolveCM_Free_Log_Conf_Handle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lcLogConf);
}
/// @brief Dynamic wrapper for `CM_Free_Range_List` (ord=63 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Free_Range_List = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t rlh, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Free_Range_List, LoadError> ResolveCM_Free_Range_List() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Free_Range_List>(s_cache, ModuleName, "CM_Free_Range_List");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Free_Range_List(std::uintptr_t rlh, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Free_Range_List();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rlh, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Free_Res_Des` (ord=64 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Free_Res_Des = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Free_Res_Des, LoadError> ResolveCM_Free_Res_Des() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Free_Res_Des>(s_cache, ModuleName, "CM_Free_Res_Des");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Free_Res_Des(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Free_Res_Des();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(prdResDes, rdResDes, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Free_Res_Des_Ex` (ord=65 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Free_Res_Des_Ex = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Free_Res_Des_Ex, LoadError> ResolveCM_Free_Res_Des_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Free_Res_Des_Ex>(s_cache, ModuleName, "CM_Free_Res_Des_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Free_Res_Des_Ex(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Free_Res_Des_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(prdResDes, rdResDes, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Free_Res_Des_Handle` (ord=66 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCM_Free_Res_Des_Handle = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t rdResDes);
[[nodiscard]] inline std::expected<TFnCM_Free_Res_Des_Handle, LoadError> ResolveCM_Free_Res_Des_Handle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Free_Res_Des_Handle>(s_cache, ModuleName, "CM_Free_Res_Des_Handle");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Free_Res_Des_Handle(std::uintptr_t rdResDes) noexcept
{
    const auto fn = ResolveCM_Free_Res_Des_Handle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rdResDes);
}
/// @brief Dynamic wrapper for `CM_Free_Resource_Conflict_Handle` (ord=67 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCM_Free_Resource_Conflict_Handle = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t clConflictList);
[[nodiscard]] inline std::expected<TFnCM_Free_Resource_Conflict_Handle, LoadError> ResolveCM_Free_Resource_Conflict_Handle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Free_Resource_Conflict_Handle>(s_cache, ModuleName, "CM_Free_Resource_Conflict_Handle");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Free_Resource_Conflict_Handle(std::uintptr_t clConflictList) noexcept
{
    const auto fn = ResolveCM_Free_Resource_Conflict_Handle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clConflictList);
}
/// @brief Dynamic wrapper for `CM_Get_Child` (ord=68 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Get_Child = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Child, LoadError> ResolveCM_Get_Child() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Child>(s_cache, ModuleName, "CM_Get_Child");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Child(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Child();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdnDevInst, dnDevInst, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Child_Ex` (ord=69 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Child_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Child_Ex, LoadError> ResolveCM_Get_Child_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Child_Ex>(s_cache, ModuleName, "CM_Get_Child_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Child_Ex(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Child_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdnDevInst, dnDevInst, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Class_Key_NameA` (ord=70 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Class_Key_NameA = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, char* pszKeyName, std::uint32_t* pulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Class_Key_NameA, LoadError> ResolveCM_Get_Class_Key_NameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Class_Key_NameA>(s_cache, ModuleName, "CM_Get_Class_Key_NameA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Class_Key_NameA(GUID* classGuid, char* pszKeyName, std::uint32_t* pulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Class_Key_NameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, pszKeyName, pulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Class_Key_NameW` (ord=71 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Class_Key_NameW = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, wchar_t* pszKeyName, std::uint32_t* pulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Class_Key_NameW, LoadError> ResolveCM_Get_Class_Key_NameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Class_Key_NameW>(s_cache, ModuleName, "CM_Get_Class_Key_NameW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Class_Key_NameW(GUID* classGuid, wchar_t* pszKeyName, std::uint32_t* pulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Class_Key_NameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, pszKeyName, pulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Class_Key_Name_ExA` (ord=72 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Class_Key_Name_ExA = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, char* pszKeyName, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Class_Key_Name_ExA, LoadError> ResolveCM_Get_Class_Key_Name_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Class_Key_Name_ExA>(s_cache, ModuleName, "CM_Get_Class_Key_Name_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Class_Key_Name_ExA(GUID* classGuid, char* pszKeyName, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Class_Key_Name_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, pszKeyName, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Class_Key_Name_ExW` (ord=73 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Class_Key_Name_ExW = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, wchar_t* pszKeyName, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Class_Key_Name_ExW, LoadError> ResolveCM_Get_Class_Key_Name_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Class_Key_Name_ExW>(s_cache, ModuleName, "CM_Get_Class_Key_Name_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Class_Key_Name_ExW(GUID* classGuid, wchar_t* pszKeyName, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Class_Key_Name_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, pszKeyName, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Class_NameA` (ord=74 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Class_NameA = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, char* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Class_NameA, LoadError> ResolveCM_Get_Class_NameA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Class_NameA>(s_cache, ModuleName, "CM_Get_Class_NameA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Class_NameA(GUID* classGuid, char* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Class_NameA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, buffer, pulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Class_NameW` (ord=75 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Class_NameW = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, wchar_t* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Class_NameW, LoadError> ResolveCM_Get_Class_NameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Class_NameW>(s_cache, ModuleName, "CM_Get_Class_NameW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Class_NameW(GUID* classGuid, wchar_t* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Class_NameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, buffer, pulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Class_Name_ExA` (ord=76 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Class_Name_ExA = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, char* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Class_Name_ExA, LoadError> ResolveCM_Get_Class_Name_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Class_Name_ExA>(s_cache, ModuleName, "CM_Get_Class_Name_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Class_Name_ExA(GUID* classGuid, char* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Class_Name_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, buffer, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Class_Name_ExW` (ord=77 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Class_Name_ExW = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, wchar_t* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Class_Name_ExW, LoadError> ResolveCM_Get_Class_Name_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Class_Name_ExW>(s_cache, ModuleName, "CM_Get_Class_Name_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Class_Name_ExW(GUID* classGuid, wchar_t* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Class_Name_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, buffer, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Class_PropertyW` (ord=78 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCM_Get_Class_PropertyW = std::uint32_t(CBNT_WINAPI*)(const void* classGUID, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Class_PropertyW, LoadError> ResolveCM_Get_Class_PropertyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Class_PropertyW>(s_cache, ModuleName, "CM_Get_Class_PropertyW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Class_PropertyW(const void* classGUID, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Class_PropertyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGUID, propertyKey, propertyType, propertyBuffer, propertyBufferSize, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Class_Property_ExW` (ord=79 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Get_Class_Property_ExW = std::uint32_t(CBNT_WINAPI*)(const void* classGUID, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Class_Property_ExW, LoadError> ResolveCM_Get_Class_Property_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Class_Property_ExW>(s_cache, ModuleName, "CM_Get_Class_Property_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Class_Property_ExW(const void* classGUID, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Class_Property_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGUID, propertyKey, propertyType, propertyBuffer, propertyBufferSize, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Class_Property_Keys` (ord=80 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Class_Property_Keys = std::uint32_t(CBNT_WINAPI*)(const void* classGUID, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Class_Property_Keys, LoadError> ResolveCM_Get_Class_Property_Keys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Class_Property_Keys>(s_cache, ModuleName, "CM_Get_Class_Property_Keys");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Class_Property_Keys(const void* classGUID, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Class_Property_Keys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGUID, propertyKeyArray, propertyKeyCount, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Class_Property_Keys_Ex` (ord=81 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Class_Property_Keys_Ex = std::uint32_t(CBNT_WINAPI*)(const void* classGUID, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Class_Property_Keys_Ex, LoadError> ResolveCM_Get_Class_Property_Keys_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Class_Property_Keys_Ex>(s_cache, ModuleName, "CM_Get_Class_Property_Keys_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Class_Property_Keys_Ex(const void* classGUID, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Class_Property_Keys_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGUID, propertyKeyArray, propertyKeyCount, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Class_Registry_PropertyA` (ord=82 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCM_Get_Class_Registry_PropertyA = std::uint32_t(CBNT_WINAPI*)(void* classGuid, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Class_Registry_PropertyA, LoadError> ResolveCM_Get_Class_Registry_PropertyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Class_Registry_PropertyA>(s_cache, ModuleName, "CM_Get_Class_Registry_PropertyA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Class_Registry_PropertyA(void* classGuid, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Class_Registry_PropertyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, ulProperty, pulRegDataType, buffer, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Class_Registry_PropertyW` (ord=83 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Get_Class_Registry_PropertyW = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Class_Registry_PropertyW, LoadError> ResolveCM_Get_Class_Registry_PropertyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Class_Registry_PropertyW>(s_cache, ModuleName, "CM_Get_Class_Registry_PropertyW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Class_Registry_PropertyW(GUID* classGuid, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Class_Registry_PropertyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, ulProperty, pulRegDataType, buffer, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Depth` (ord=84 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Get_Depth = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulDepth, std::uint32_t dnDevInst, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Depth, LoadError> ResolveCM_Get_Depth() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Depth>(s_cache, ModuleName, "CM_Get_Depth");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Depth(std::uint32_t* pulDepth, std::uint32_t dnDevInst, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Depth();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulDepth, dnDevInst, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Depth_Ex` (ord=85 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Depth_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulDepth, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Depth_Ex, LoadError> ResolveCM_Get_Depth_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Depth_Ex>(s_cache, ModuleName, "CM_Get_Depth_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Depth_Ex(std::uint32_t* pulDepth, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Depth_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulDepth, dnDevInst, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_DevNode_Custom_PropertyA` (ord=86 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Get_DevNode_Custom_PropertyA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, const char* pszCustomPropertyName, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_DevNode_Custom_PropertyA, LoadError> ResolveCM_Get_DevNode_Custom_PropertyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_DevNode_Custom_PropertyA>(s_cache, ModuleName, "CM_Get_DevNode_Custom_PropertyA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_DevNode_Custom_PropertyA(std::uint32_t dnDevInst, const char* pszCustomPropertyName, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_DevNode_Custom_PropertyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, pszCustomPropertyName, pulRegDataType, buffer, pulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_DevNode_Custom_PropertyW` (ord=87 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCM_Get_DevNode_Custom_PropertyW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, const wchar_t* pszCustomPropertyName, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_DevNode_Custom_PropertyW, LoadError> ResolveCM_Get_DevNode_Custom_PropertyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_DevNode_Custom_PropertyW>(s_cache, ModuleName, "CM_Get_DevNode_Custom_PropertyW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_DevNode_Custom_PropertyW(std::uint32_t dnDevInst, const wchar_t* pszCustomPropertyName, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_DevNode_Custom_PropertyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, pszCustomPropertyName, pulRegDataType, buffer, pulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_DevNode_Custom_Property_ExA` (ord=88 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Get_DevNode_Custom_Property_ExA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, const char* pszCustomPropertyName, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_DevNode_Custom_Property_ExA, LoadError> ResolveCM_Get_DevNode_Custom_Property_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_DevNode_Custom_Property_ExA>(s_cache, ModuleName, "CM_Get_DevNode_Custom_Property_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_DevNode_Custom_Property_ExA(std::uint32_t dnDevInst, const char* pszCustomPropertyName, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_DevNode_Custom_Property_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, pszCustomPropertyName, pulRegDataType, buffer, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_DevNode_Custom_Property_ExW` (ord=89 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCM_Get_DevNode_Custom_Property_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, const wchar_t* pszCustomPropertyName, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_DevNode_Custom_Property_ExW, LoadError> ResolveCM_Get_DevNode_Custom_Property_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_DevNode_Custom_Property_ExW>(s_cache, ModuleName, "CM_Get_DevNode_Custom_Property_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_DevNode_Custom_Property_ExW(std::uint32_t dnDevInst, const wchar_t* pszCustomPropertyName, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_DevNode_Custom_Property_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, pszCustomPropertyName, pulRegDataType, buffer, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_DevNode_PropertyW` (ord=90 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Get_DevNode_PropertyW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_DevNode_PropertyW, LoadError> ResolveCM_Get_DevNode_PropertyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_DevNode_PropertyW>(s_cache, ModuleName, "CM_Get_DevNode_PropertyW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_DevNode_PropertyW(std::uint32_t dnDevInst, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_DevNode_PropertyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, propertyKey, propertyType, propertyBuffer, propertyBufferSize, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_DevNode_Property_ExW` (ord=91 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCM_Get_DevNode_Property_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_DevNode_Property_ExW, LoadError> ResolveCM_Get_DevNode_Property_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_DevNode_Property_ExW>(s_cache, ModuleName, "CM_Get_DevNode_Property_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_DevNode_Property_ExW(std::uint32_t dnDevInst, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_DevNode_Property_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, propertyKey, propertyType, propertyBuffer, propertyBufferSize, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_DevNode_Property_Keys` (ord=92 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_DevNode_Property_Keys = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_DevNode_Property_Keys, LoadError> ResolveCM_Get_DevNode_Property_Keys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_DevNode_Property_Keys>(s_cache, ModuleName, "CM_Get_DevNode_Property_Keys");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_DevNode_Property_Keys(std::uint32_t dnDevInst, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_DevNode_Property_Keys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, propertyKeyArray, propertyKeyCount, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_DevNode_Property_Keys_Ex` (ord=93 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_DevNode_Property_Keys_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_DevNode_Property_Keys_Ex, LoadError> ResolveCM_Get_DevNode_Property_Keys_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_DevNode_Property_Keys_Ex>(s_cache, ModuleName, "CM_Get_DevNode_Property_Keys_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_DevNode_Property_Keys_Ex(std::uint32_t dnDevInst, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_DevNode_Property_Keys_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, propertyKeyArray, propertyKeyCount, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_DevNode_Registry_PropertyA` (ord=94 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Get_DevNode_Registry_PropertyA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_DevNode_Registry_PropertyA, LoadError> ResolveCM_Get_DevNode_Registry_PropertyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_DevNode_Registry_PropertyA>(s_cache, ModuleName, "CM_Get_DevNode_Registry_PropertyA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_DevNode_Registry_PropertyA(std::uint32_t dnDevInst, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_DevNode_Registry_PropertyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulProperty, pulRegDataType, buffer, pulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_DevNode_Registry_PropertyW` (ord=95 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCM_Get_DevNode_Registry_PropertyW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_DevNode_Registry_PropertyW, LoadError> ResolveCM_Get_DevNode_Registry_PropertyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_DevNode_Registry_PropertyW>(s_cache, ModuleName, "CM_Get_DevNode_Registry_PropertyW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_DevNode_Registry_PropertyW(std::uint32_t dnDevInst, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_DevNode_Registry_PropertyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulProperty, pulRegDataType, buffer, pulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_DevNode_Registry_Property_ExA` (ord=96 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Get_DevNode_Registry_Property_ExA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_DevNode_Registry_Property_ExA, LoadError> ResolveCM_Get_DevNode_Registry_Property_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_DevNode_Registry_Property_ExA>(s_cache, ModuleName, "CM_Get_DevNode_Registry_Property_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_DevNode_Registry_Property_ExA(std::uint32_t dnDevInst, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_DevNode_Registry_Property_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulProperty, pulRegDataType, buffer, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_DevNode_Registry_Property_ExW` (ord=97 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCM_Get_DevNode_Registry_Property_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_DevNode_Registry_Property_ExW, LoadError> ResolveCM_Get_DevNode_Registry_Property_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_DevNode_Registry_Property_ExW>(s_cache, ModuleName, "CM_Get_DevNode_Registry_Property_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_DevNode_Registry_Property_ExW(std::uint32_t dnDevInst, std::uint32_t ulProperty, std::uint32_t* pulRegDataType, void* buffer, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_DevNode_Registry_Property_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulProperty, pulRegDataType, buffer, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_DevNode_Status` (ord=98 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_DevNode_Status = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulStatus, std::uint32_t* pulProblemNumber, std::uint32_t dnDevInst, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_DevNode_Status, LoadError> ResolveCM_Get_DevNode_Status() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_DevNode_Status>(s_cache, ModuleName, "CM_Get_DevNode_Status");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_DevNode_Status(std::uint32_t* pulStatus, std::uint32_t* pulProblemNumber, std::uint32_t dnDevInst, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_DevNode_Status();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulStatus, pulProblemNumber, dnDevInst, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_DevNode_Status_Ex` (ord=99 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_DevNode_Status_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulStatus, std::uint32_t* pulProblemNumber, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_DevNode_Status_Ex, LoadError> ResolveCM_Get_DevNode_Status_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_DevNode_Status_Ex>(s_cache, ModuleName, "CM_Get_DevNode_Status_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_DevNode_Status_Ex(std::uint32_t* pulStatus, std::uint32_t* pulProblemNumber, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_DevNode_Status_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulStatus, pulProblemNumber, dnDevInst, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_IDA` (ord=100 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Device_IDA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_IDA, LoadError> ResolveCM_Get_Device_IDA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_IDA>(s_cache, ModuleName, "CM_Get_Device_IDA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_IDA(std::uint32_t dnDevInst, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_IDA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, buffer, bufferLen, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_IDW` (ord=101 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Device_IDW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_IDW, LoadError> ResolveCM_Get_Device_IDW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_IDW>(s_cache, ModuleName, "CM_Get_Device_IDW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_IDW(std::uint32_t dnDevInst, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_IDW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, buffer, bufferLen, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_ID_ExA` (ord=102 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Device_ID_ExA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_ID_ExA, LoadError> ResolveCM_Get_Device_ID_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_ID_ExA>(s_cache, ModuleName, "CM_Get_Device_ID_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_ID_ExA(std::uint32_t dnDevInst, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_ID_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, buffer, bufferLen, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_ID_ExW` (ord=103 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Device_ID_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_ID_ExW, LoadError> ResolveCM_Get_Device_ID_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_ID_ExW>(s_cache, ModuleName, "CM_Get_Device_ID_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_ID_ExW(std::uint32_t dnDevInst, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_ID_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, buffer, bufferLen, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_ID_ListA` (ord=104 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Device_ID_ListA = std::uint32_t(CBNT_WINAPI*)(const char* pszFilter, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_ID_ListA, LoadError> ResolveCM_Get_Device_ID_ListA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_ID_ListA>(s_cache, ModuleName, "CM_Get_Device_ID_ListA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_ID_ListA(const char* pszFilter, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_ID_ListA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFilter, buffer, bufferLen, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_ID_ListW` (ord=105 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Device_ID_ListW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszFilter, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_ID_ListW, LoadError> ResolveCM_Get_Device_ID_ListW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_ID_ListW>(s_cache, ModuleName, "CM_Get_Device_ID_ListW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_ID_ListW(const wchar_t* pszFilter, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_ID_ListW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFilter, buffer, bufferLen, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_ID_List_ExA` (ord=106 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Device_ID_List_ExA = std::uint32_t(CBNT_WINAPI*)(const char* pszFilter, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_ID_List_ExA, LoadError> ResolveCM_Get_Device_ID_List_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_ID_List_ExA>(s_cache, ModuleName, "CM_Get_Device_ID_List_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_ID_List_ExA(const char* pszFilter, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_ID_List_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFilter, buffer, bufferLen, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_ID_List_ExW` (ord=107 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Device_ID_List_ExW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszFilter, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_ID_List_ExW, LoadError> ResolveCM_Get_Device_ID_List_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_ID_List_ExW>(s_cache, ModuleName, "CM_Get_Device_ID_List_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_ID_List_ExW(const wchar_t* pszFilter, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_ID_List_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszFilter, buffer, bufferLen, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_ID_List_SizeA` (ord=108 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Get_Device_ID_List_SizeA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulLen, const char* pszFilter, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_ID_List_SizeA, LoadError> ResolveCM_Get_Device_ID_List_SizeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_ID_List_SizeA>(s_cache, ModuleName, "CM_Get_Device_ID_List_SizeA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_ID_List_SizeA(std::uint32_t* pulLen, const char* pszFilter, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_ID_List_SizeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulLen, pszFilter, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_ID_List_SizeW` (ord=109 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Get_Device_ID_List_SizeW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulLen, const wchar_t* pszFilter, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_ID_List_SizeW, LoadError> ResolveCM_Get_Device_ID_List_SizeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_ID_List_SizeW>(s_cache, ModuleName, "CM_Get_Device_ID_List_SizeW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_ID_List_SizeW(std::uint32_t* pulLen, const wchar_t* pszFilter, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_ID_List_SizeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulLen, pszFilter, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_ID_List_Size_ExA` (ord=110 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Device_ID_List_Size_ExA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulLen, const char* pszFilter, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_ID_List_Size_ExA, LoadError> ResolveCM_Get_Device_ID_List_Size_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_ID_List_Size_ExA>(s_cache, ModuleName, "CM_Get_Device_ID_List_Size_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_ID_List_Size_ExA(std::uint32_t* pulLen, const char* pszFilter, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_ID_List_Size_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulLen, pszFilter, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_ID_List_Size_ExW` (ord=111 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Device_ID_List_Size_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulLen, const wchar_t* pszFilter, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_ID_List_Size_ExW, LoadError> ResolveCM_Get_Device_ID_List_Size_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_ID_List_Size_ExW>(s_cache, ModuleName, "CM_Get_Device_ID_List_Size_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_ID_List_Size_ExW(std::uint32_t* pulLen, const wchar_t* pszFilter, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_ID_List_Size_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulLen, pszFilter, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_ID_Size` (ord=112 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Get_Device_ID_Size = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulLen, std::uint32_t dnDevInst, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_ID_Size, LoadError> ResolveCM_Get_Device_ID_Size() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_ID_Size>(s_cache, ModuleName, "CM_Get_Device_ID_Size");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_ID_Size(std::uint32_t* pulLen, std::uint32_t dnDevInst, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_ID_Size();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulLen, dnDevInst, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_ID_Size_Ex` (ord=113 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Device_ID_Size_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulLen, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_ID_Size_Ex, LoadError> ResolveCM_Get_Device_ID_Size_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_ID_Size_Ex>(s_cache, ModuleName, "CM_Get_Device_ID_Size_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_ID_Size_Ex(std::uint32_t* pulLen, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_ID_Size_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulLen, dnDevInst, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_AliasA` (ord=114 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Device_Interface_AliasA = std::uint32_t(CBNT_WINAPI*)(const char* pszDeviceInterface, GUID* aliasInterfaceGuid, char* pszAliasDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_AliasA, LoadError> ResolveCM_Get_Device_Interface_AliasA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_AliasA>(s_cache, ModuleName, "CM_Get_Device_Interface_AliasA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_AliasA(const char* pszDeviceInterface, GUID* aliasInterfaceGuid, char* pszAliasDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_AliasA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, aliasInterfaceGuid, pszAliasDeviceInterface, pulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_AliasW` (ord=115 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Device_Interface_AliasW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszDeviceInterface, GUID* aliasInterfaceGuid, wchar_t* pszAliasDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_AliasW, LoadError> ResolveCM_Get_Device_Interface_AliasW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_AliasW>(s_cache, ModuleName, "CM_Get_Device_Interface_AliasW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_AliasW(const wchar_t* pszDeviceInterface, GUID* aliasInterfaceGuid, wchar_t* pszAliasDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_AliasW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, aliasInterfaceGuid, pszAliasDeviceInterface, pulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_Alias_ExA` (ord=116 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Get_Device_Interface_Alias_ExA = std::uint32_t(CBNT_WINAPI*)(const char* pszDeviceInterface, GUID* aliasInterfaceGuid, char* pszAliasDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_Alias_ExA, LoadError> ResolveCM_Get_Device_Interface_Alias_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_Alias_ExA>(s_cache, ModuleName, "CM_Get_Device_Interface_Alias_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_Alias_ExA(const char* pszDeviceInterface, GUID* aliasInterfaceGuid, char* pszAliasDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_Alias_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, aliasInterfaceGuid, pszAliasDeviceInterface, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_Alias_ExW` (ord=117 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCM_Get_Device_Interface_Alias_ExW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszDeviceInterface, GUID* aliasInterfaceGuid, wchar_t* pszAliasDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_Alias_ExW, LoadError> ResolveCM_Get_Device_Interface_Alias_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_Alias_ExW>(s_cache, ModuleName, "CM_Get_Device_Interface_Alias_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_Alias_ExW(const wchar_t* pszDeviceInterface, GUID* aliasInterfaceGuid, wchar_t* pszAliasDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_Alias_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, aliasInterfaceGuid, pszAliasDeviceInterface, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_ListA` (ord=118 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Device_Interface_ListA = std::uint32_t(CBNT_WINAPI*)(GUID* interfaceClassGuid, char* pDeviceID, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_ListA, LoadError> ResolveCM_Get_Device_Interface_ListA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_ListA>(s_cache, ModuleName, "CM_Get_Device_Interface_ListA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_ListA(GUID* interfaceClassGuid, char* pDeviceID, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_ListA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(interfaceClassGuid, pDeviceID, buffer, bufferLen, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_ListW` (ord=119 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Device_Interface_ListW = std::uint32_t(CBNT_WINAPI*)(GUID* interfaceClassGuid, wchar_t* pDeviceID, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_ListW, LoadError> ResolveCM_Get_Device_Interface_ListW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_ListW>(s_cache, ModuleName, "CM_Get_Device_Interface_ListW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_ListW(GUID* interfaceClassGuid, wchar_t* pDeviceID, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_ListW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(interfaceClassGuid, pDeviceID, buffer, bufferLen, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_List_ExA` (ord=120 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Get_Device_Interface_List_ExA = std::uint32_t(CBNT_WINAPI*)(GUID* interfaceClassGuid, char* pDeviceID, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_List_ExA, LoadError> ResolveCM_Get_Device_Interface_List_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_List_ExA>(s_cache, ModuleName, "CM_Get_Device_Interface_List_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_List_ExA(GUID* interfaceClassGuid, char* pDeviceID, char* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_List_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(interfaceClassGuid, pDeviceID, buffer, bufferLen, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_List_ExW` (ord=121 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Get_Device_Interface_List_ExW = std::uint32_t(CBNT_WINAPI*)(GUID* interfaceClassGuid, wchar_t* pDeviceID, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_List_ExW, LoadError> ResolveCM_Get_Device_Interface_List_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_List_ExW>(s_cache, ModuleName, "CM_Get_Device_Interface_List_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_List_ExW(GUID* interfaceClassGuid, wchar_t* pDeviceID, wchar_t* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_List_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(interfaceClassGuid, pDeviceID, buffer, bufferLen, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_List_SizeA` (ord=122 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Device_Interface_List_SizeA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulLen, GUID* interfaceClassGuid, char* pDeviceID, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_List_SizeA, LoadError> ResolveCM_Get_Device_Interface_List_SizeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_List_SizeA>(s_cache, ModuleName, "CM_Get_Device_Interface_List_SizeA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_List_SizeA(std::uint32_t* pulLen, GUID* interfaceClassGuid, char* pDeviceID, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_List_SizeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulLen, interfaceClassGuid, pDeviceID, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_List_SizeW` (ord=123 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Device_Interface_List_SizeW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulLen, GUID* interfaceClassGuid, wchar_t* pDeviceID, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_List_SizeW, LoadError> ResolveCM_Get_Device_Interface_List_SizeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_List_SizeW>(s_cache, ModuleName, "CM_Get_Device_Interface_List_SizeW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_List_SizeW(std::uint32_t* pulLen, GUID* interfaceClassGuid, wchar_t* pDeviceID, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_List_SizeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulLen, interfaceClassGuid, pDeviceID, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_List_Size_ExA` (ord=124 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Device_Interface_List_Size_ExA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulLen, GUID* interfaceClassGuid, char* pDeviceID, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_List_Size_ExA, LoadError> ResolveCM_Get_Device_Interface_List_Size_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_List_Size_ExA>(s_cache, ModuleName, "CM_Get_Device_Interface_List_Size_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_List_Size_ExA(std::uint32_t* pulLen, GUID* interfaceClassGuid, char* pDeviceID, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_List_Size_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulLen, interfaceClassGuid, pDeviceID, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_List_Size_ExW` (ord=125 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Device_Interface_List_Size_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulLen, GUID* interfaceClassGuid, wchar_t* pDeviceID, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_List_Size_ExW, LoadError> ResolveCM_Get_Device_Interface_List_Size_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_List_Size_ExW>(s_cache, ModuleName, "CM_Get_Device_Interface_List_Size_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_List_Size_ExW(std::uint32_t* pulLen, GUID* interfaceClassGuid, wchar_t* pDeviceID, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_List_Size_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulLen, interfaceClassGuid, pDeviceID, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_PropertyW` (ord=126 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Get_Device_Interface_PropertyW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszDeviceInterface, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_PropertyW, LoadError> ResolveCM_Get_Device_Interface_PropertyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_PropertyW>(s_cache, ModuleName, "CM_Get_Device_Interface_PropertyW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_PropertyW(const wchar_t* pszDeviceInterface, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_PropertyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, propertyKey, propertyType, propertyBuffer, propertyBufferSize, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_Property_ExW` (ord=127 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCM_Get_Device_Interface_Property_ExW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszDeviceInterface, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_Property_ExW, LoadError> ResolveCM_Get_Device_Interface_Property_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_Property_ExW>(s_cache, ModuleName, "CM_Get_Device_Interface_Property_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_Property_ExW(const wchar_t* pszDeviceInterface, const void* propertyKey, std::uint32_t* propertyType, std::uint8_t* propertyBuffer, std::uint32_t* propertyBufferSize, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_Property_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, propertyKey, propertyType, propertyBuffer, propertyBufferSize, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_Property_KeysW` (ord=128 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Device_Interface_Property_KeysW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszDeviceInterface, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_Property_KeysW, LoadError> ResolveCM_Get_Device_Interface_Property_KeysW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_Property_KeysW>(s_cache, ModuleName, "CM_Get_Device_Interface_Property_KeysW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_Property_KeysW(const wchar_t* pszDeviceInterface, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_Property_KeysW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, propertyKeyArray, propertyKeyCount, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Device_Interface_Property_Keys_ExW` (ord=129 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Device_Interface_Property_Keys_ExW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszDeviceInterface, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Device_Interface_Property_Keys_ExW, LoadError> ResolveCM_Get_Device_Interface_Property_Keys_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Device_Interface_Property_Keys_ExW>(s_cache, ModuleName, "CM_Get_Device_Interface_Property_Keys_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Device_Interface_Property_Keys_ExW(const wchar_t* pszDeviceInterface, void* propertyKeyArray, std::uint32_t* propertyKeyCount, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Device_Interface_Property_Keys_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, propertyKeyArray, propertyKeyCount, ulFlags, hMachine);
}
/// @brief Finds the first resource configuration of the selected type on a device. Release any returned handle with CM_Free_Log_Conf_Handle. (ord=130 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B)
using TFnCM_Get_First_Log_Conf = CONFIGRET(CBNT_WINAPI*)(PLOG_CONF plcLogConf, DEVINST dnDevInst, ULONG ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_First_Log_Conf, LoadError> ResolveCM_Get_First_Log_Conf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_First_Log_Conf>(s_cache, ModuleName, "CM_Get_First_Log_Conf");
}
[[nodiscard]] inline std::expected<CONFIGRET, LoadError> InvokeCM_Get_First_Log_Conf(PLOG_CONF plcLogConf, DEVINST dnDevInst, ULONG ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_First_Log_Conf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(plcLogConf, dnDevInst, ulFlags);
}
/// @brief Finds the first resource configuration of the selected type on a device. Release any returned handle with CM_Free_Log_Conf_Handle. (ord=131 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B)
using TFnCM_Get_First_Log_Conf_Ex = CONFIGRET(CBNT_WINAPI*)(PLOG_CONF plcLogConf, DEVINST dnDevInst, ULONG ulFlags, HMACHINE hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_First_Log_Conf_Ex, LoadError> ResolveCM_Get_First_Log_Conf_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_First_Log_Conf_Ex>(s_cache, ModuleName, "CM_Get_First_Log_Conf_Ex");
}
[[nodiscard]] inline std::expected<CONFIGRET, LoadError> InvokeCM_Get_First_Log_Conf_Ex(PLOG_CONF plcLogConf, DEVINST dnDevInst, ULONG ulFlags, HMACHINE hMachine) noexcept
{
    const auto fn = ResolveCM_Get_First_Log_Conf_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(plcLogConf, dnDevInst, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Global_State` (ord=132 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Get_Global_State = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulState, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Global_State, LoadError> ResolveCM_Get_Global_State() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Global_State>(s_cache, ModuleName, "CM_Get_Global_State");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Global_State(std::uint32_t* pulState, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Global_State();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulState, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Global_State_Ex` (ord=133 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Get_Global_State_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulState, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Global_State_Ex, LoadError> ResolveCM_Get_Global_State_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Global_State_Ex>(s_cache, ModuleName, "CM_Get_Global_State_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Global_State_Ex(std::uint32_t* pulState, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Global_State_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulState, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_HW_Prof_FlagsA` (ord=134 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_HW_Prof_FlagsA = std::uint32_t(CBNT_WINAPI*)(char* pDeviceID, std::uint32_t ulHardwareProfile, std::uint32_t* pulValue, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_HW_Prof_FlagsA, LoadError> ResolveCM_Get_HW_Prof_FlagsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_HW_Prof_FlagsA>(s_cache, ModuleName, "CM_Get_HW_Prof_FlagsA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_HW_Prof_FlagsA(char* pDeviceID, std::uint32_t ulHardwareProfile, std::uint32_t* pulValue, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_HW_Prof_FlagsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDeviceID, ulHardwareProfile, pulValue, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_HW_Prof_FlagsW` (ord=135 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_HW_Prof_FlagsW = std::uint32_t(CBNT_WINAPI*)(wchar_t* pDeviceID, std::uint32_t ulHardwareProfile, std::uint32_t* pulValue, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_HW_Prof_FlagsW, LoadError> ResolveCM_Get_HW_Prof_FlagsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_HW_Prof_FlagsW>(s_cache, ModuleName, "CM_Get_HW_Prof_FlagsW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_HW_Prof_FlagsW(wchar_t* pDeviceID, std::uint32_t ulHardwareProfile, std::uint32_t* pulValue, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_HW_Prof_FlagsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDeviceID, ulHardwareProfile, pulValue, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_HW_Prof_Flags_ExA` (ord=136 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_HW_Prof_Flags_ExA = std::uint32_t(CBNT_WINAPI*)(char* pDeviceID, std::uint32_t ulHardwareProfile, std::uint32_t* pulValue, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_HW_Prof_Flags_ExA, LoadError> ResolveCM_Get_HW_Prof_Flags_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_HW_Prof_Flags_ExA>(s_cache, ModuleName, "CM_Get_HW_Prof_Flags_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_HW_Prof_Flags_ExA(char* pDeviceID, std::uint32_t ulHardwareProfile, std::uint32_t* pulValue, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_HW_Prof_Flags_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDeviceID, ulHardwareProfile, pulValue, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_HW_Prof_Flags_ExW` (ord=137 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_HW_Prof_Flags_ExW = std::uint32_t(CBNT_WINAPI*)(wchar_t* pDeviceID, std::uint32_t ulHardwareProfile, std::uint32_t* pulValue, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_HW_Prof_Flags_ExW, LoadError> ResolveCM_Get_HW_Prof_Flags_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_HW_Prof_Flags_ExW>(s_cache, ModuleName, "CM_Get_HW_Prof_Flags_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_HW_Prof_Flags_ExW(wchar_t* pDeviceID, std::uint32_t ulHardwareProfile, std::uint32_t* pulValue, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_HW_Prof_Flags_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDeviceID, ulHardwareProfile, pulValue, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Hardware_Profile_InfoA` (ord=138 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Get_Hardware_Profile_InfoA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t ulIndex, void* pHWProfileInfo, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Hardware_Profile_InfoA, LoadError> ResolveCM_Get_Hardware_Profile_InfoA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Hardware_Profile_InfoA>(s_cache, ModuleName, "CM_Get_Hardware_Profile_InfoA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Hardware_Profile_InfoA(std::uint32_t ulIndex, void* pHWProfileInfo, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Hardware_Profile_InfoA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulIndex, pHWProfileInfo, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Hardware_Profile_InfoW` (ord=139 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Get_Hardware_Profile_InfoW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t ulIndex, void* pHWProfileInfo, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Hardware_Profile_InfoW, LoadError> ResolveCM_Get_Hardware_Profile_InfoW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Hardware_Profile_InfoW>(s_cache, ModuleName, "CM_Get_Hardware_Profile_InfoW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Hardware_Profile_InfoW(std::uint32_t ulIndex, void* pHWProfileInfo, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Hardware_Profile_InfoW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulIndex, pHWProfileInfo, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Hardware_Profile_Info_ExA` (ord=140 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Hardware_Profile_Info_ExA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t ulIndex, void* pHWProfileInfo, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Hardware_Profile_Info_ExA, LoadError> ResolveCM_Get_Hardware_Profile_Info_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Hardware_Profile_Info_ExA>(s_cache, ModuleName, "CM_Get_Hardware_Profile_Info_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Hardware_Profile_Info_ExA(std::uint32_t ulIndex, void* pHWProfileInfo, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Hardware_Profile_Info_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulIndex, pHWProfileInfo, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Hardware_Profile_Info_ExW` (ord=141 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Hardware_Profile_Info_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t ulIndex, void* pHWProfileInfo, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Hardware_Profile_Info_ExW, LoadError> ResolveCM_Get_Hardware_Profile_Info_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Hardware_Profile_Info_ExW>(s_cache, ModuleName, "CM_Get_Hardware_Profile_Info_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Hardware_Profile_Info_ExW(std::uint32_t ulIndex, void* pHWProfileInfo, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Hardware_Profile_Info_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulIndex, pHWProfileInfo, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Log_Conf_Priority` (ord=142 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Get_Log_Conf_Priority = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t lcLogConf, std::uint32_t* pPriority, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Log_Conf_Priority, LoadError> ResolveCM_Get_Log_Conf_Priority() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Log_Conf_Priority>(s_cache, ModuleName, "CM_Get_Log_Conf_Priority");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Log_Conf_Priority(std::uintptr_t lcLogConf, std::uint32_t* pPriority, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Log_Conf_Priority();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lcLogConf, pPriority, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Log_Conf_Priority_Ex` (ord=143 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Log_Conf_Priority_Ex = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t lcLogConf, std::uint32_t* pPriority, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Log_Conf_Priority_Ex, LoadError> ResolveCM_Get_Log_Conf_Priority_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Log_Conf_Priority_Ex>(s_cache, ModuleName, "CM_Get_Log_Conf_Priority_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Log_Conf_Priority_Ex(std::uintptr_t lcLogConf, std::uint32_t* pPriority, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Log_Conf_Priority_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lcLogConf, pPriority, ulFlags, hMachine);
}
/// @brief Advances from a logical configuration to the next configuration for the same device. Each returned handle must be released individually. (ord=144 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B)
using TFnCM_Get_Next_Log_Conf = CONFIGRET(CBNT_WINAPI*)(PLOG_CONF plcLogConf, LOG_CONF lcLogConf, ULONG ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Next_Log_Conf, LoadError> ResolveCM_Get_Next_Log_Conf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Next_Log_Conf>(s_cache, ModuleName, "CM_Get_Next_Log_Conf");
}
[[nodiscard]] inline std::expected<CONFIGRET, LoadError> InvokeCM_Get_Next_Log_Conf(PLOG_CONF plcLogConf, LOG_CONF lcLogConf, ULONG ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Next_Log_Conf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(plcLogConf, lcLogConf, ulFlags);
}
/// @brief Advances from a logical configuration to the next configuration for the same device. Each returned handle must be released individually. (ord=145 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B)
using TFnCM_Get_Next_Log_Conf_Ex = CONFIGRET(CBNT_WINAPI*)(PLOG_CONF plcLogConf, LOG_CONF lcLogConf, ULONG ulFlags, HMACHINE hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Next_Log_Conf_Ex, LoadError> ResolveCM_Get_Next_Log_Conf_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Next_Log_Conf_Ex>(s_cache, ModuleName, "CM_Get_Next_Log_Conf_Ex");
}
[[nodiscard]] inline std::expected<CONFIGRET, LoadError> InvokeCM_Get_Next_Log_Conf_Ex(PLOG_CONF plcLogConf, LOG_CONF lcLogConf, ULONG ulFlags, HMACHINE hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Next_Log_Conf_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(plcLogConf, lcLogConf, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Next_Res_Des` (ord=146 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Next_Res_Des = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t forResource, std::uint32_t* pResourceID, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Next_Res_Des, LoadError> ResolveCM_Get_Next_Res_Des() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Next_Res_Des>(s_cache, ModuleName, "CM_Get_Next_Res_Des");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Next_Res_Des(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t forResource, std::uint32_t* pResourceID, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Next_Res_Des();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(prdResDes, rdResDes, forResource, pResourceID, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Next_Res_Des_Ex` (ord=147 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Get_Next_Res_Des_Ex = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t forResource, std::uint32_t* pResourceID, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Next_Res_Des_Ex, LoadError> ResolveCM_Get_Next_Res_Des_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Next_Res_Des_Ex>(s_cache, ModuleName, "CM_Get_Next_Res_Des_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Next_Res_Des_Ex(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t forResource, std::uint32_t* pResourceID, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Next_Res_Des_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(prdResDes, rdResDes, forResource, pResourceID, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Parent` (ord=148 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Get_Parent = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Parent, LoadError> ResolveCM_Get_Parent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Parent>(s_cache, ModuleName, "CM_Get_Parent");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Parent(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Parent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdnDevInst, dnDevInst, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Parent_Ex` (ord=149 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Parent_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Parent_Ex, LoadError> ResolveCM_Get_Parent_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Parent_Ex>(s_cache, ModuleName, "CM_Get_Parent_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Parent_Ex(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Parent_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdnDevInst, dnDevInst, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Res_Des_Data` (ord=150 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Res_Des_Data = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t rdResDes, void* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Res_Des_Data, LoadError> ResolveCM_Get_Res_Des_Data() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Res_Des_Data>(s_cache, ModuleName, "CM_Get_Res_Des_Data");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Res_Des_Data(std::uintptr_t rdResDes, void* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Res_Des_Data();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rdResDes, buffer, bufferLen, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Res_Des_Data_Ex` (ord=151 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Get_Res_Des_Data_Ex = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t rdResDes, void* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Res_Des_Data_Ex, LoadError> ResolveCM_Get_Res_Des_Data_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Res_Des_Data_Ex>(s_cache, ModuleName, "CM_Get_Res_Des_Data_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Res_Des_Data_Ex(std::uintptr_t rdResDes, void* buffer, std::uint32_t bufferLen, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Res_Des_Data_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rdResDes, buffer, bufferLen, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Res_Des_Data_Size` (ord=152 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Get_Res_Des_Data_Size = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulSize, std::uintptr_t rdResDes, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Res_Des_Data_Size, LoadError> ResolveCM_Get_Res_Des_Data_Size() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Res_Des_Data_Size>(s_cache, ModuleName, "CM_Get_Res_Des_Data_Size");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Res_Des_Data_Size(std::uint32_t* pulSize, std::uintptr_t rdResDes, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Res_Des_Data_Size();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulSize, rdResDes, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Res_Des_Data_Size_Ex` (ord=153 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Res_Des_Data_Size_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulSize, std::uintptr_t rdResDes, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Res_Des_Data_Size_Ex, LoadError> ResolveCM_Get_Res_Des_Data_Size_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Res_Des_Data_Size_Ex>(s_cache, ModuleName, "CM_Get_Res_Des_Data_Size_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Res_Des_Data_Size_Ex(std::uint32_t* pulSize, std::uintptr_t rdResDes, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Res_Des_Data_Size_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulSize, rdResDes, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Resource_Conflict_Count` (ord=154 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Get_Resource_Conflict_Count = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t clConflictList, std::uint32_t* pulCount);
[[nodiscard]] inline std::expected<TFnCM_Get_Resource_Conflict_Count, LoadError> ResolveCM_Get_Resource_Conflict_Count() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Resource_Conflict_Count>(s_cache, ModuleName, "CM_Get_Resource_Conflict_Count");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Resource_Conflict_Count(std::uintptr_t clConflictList, std::uint32_t* pulCount) noexcept
{
    const auto fn = ResolveCM_Get_Resource_Conflict_Count();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clConflictList, pulCount);
}
/// @brief Dynamic wrapper for `CM_Get_Resource_Conflict_DetailsA` (ord=155 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Get_Resource_Conflict_DetailsA = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t clConflictList, std::uint32_t ulIndex, const void* pConflictDetails);
[[nodiscard]] inline std::expected<TFnCM_Get_Resource_Conflict_DetailsA, LoadError> ResolveCM_Get_Resource_Conflict_DetailsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Resource_Conflict_DetailsA>(s_cache, ModuleName, "CM_Get_Resource_Conflict_DetailsA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Resource_Conflict_DetailsA(std::uintptr_t clConflictList, std::uint32_t ulIndex, const void* pConflictDetails) noexcept
{
    const auto fn = ResolveCM_Get_Resource_Conflict_DetailsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clConflictList, ulIndex, pConflictDetails);
}
/// @brief Dynamic wrapper for `CM_Get_Resource_Conflict_DetailsW` (ord=156 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Get_Resource_Conflict_DetailsW = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t clConflictList, std::uint32_t ulIndex, const void* pConflictDetails);
[[nodiscard]] inline std::expected<TFnCM_Get_Resource_Conflict_DetailsW, LoadError> ResolveCM_Get_Resource_Conflict_DetailsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Resource_Conflict_DetailsW>(s_cache, ModuleName, "CM_Get_Resource_Conflict_DetailsW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Resource_Conflict_DetailsW(std::uintptr_t clConflictList, std::uint32_t ulIndex, const void* pConflictDetails) noexcept
{
    const auto fn = ResolveCM_Get_Resource_Conflict_DetailsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clConflictList, ulIndex, pConflictDetails);
}
/// @brief Dynamic wrapper for `CM_Get_Sibling` (ord=157 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Get_Sibling = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Get_Sibling, LoadError> ResolveCM_Get_Sibling() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Sibling>(s_cache, ModuleName, "CM_Get_Sibling");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Sibling(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Get_Sibling();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdnDevInst, dnDevInst, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Get_Sibling_Ex` (ord=158 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Get_Sibling_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Sibling_Ex, LoadError> ResolveCM_Get_Sibling_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Sibling_Ex>(s_cache, ModuleName, "CM_Get_Sibling_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Get_Sibling_Ex(std::uint32_t* pdnDevInst, std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Sibling_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdnDevInst, dnDevInst, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Get_Version` (ord=159 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCM_Get_Version = std::uint16_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCM_Get_Version, LoadError> ResolveCM_Get_Version() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Version>(s_cache, ModuleName, "CM_Get_Version");
}
[[nodiscard]] inline std::expected<std::uint16_t, LoadError> InvokeCM_Get_Version() noexcept
{
    const auto fn = ResolveCM_Get_Version();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `CM_Get_Version_Ex` (ord=160 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCM_Get_Version_Ex = std::uint16_t(CBNT_WINAPI*)(void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Get_Version_Ex, LoadError> ResolveCM_Get_Version_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Get_Version_Ex>(s_cache, ModuleName, "CM_Get_Version_Ex");
}
[[nodiscard]] inline std::expected<std::uint16_t, LoadError> InvokeCM_Get_Version_Ex(void* hMachine) noexcept
{
    const auto fn = ResolveCM_Get_Version_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMachine);
}
/// @brief ICF-folded constant-return/no-op stub verified by SysWOW64 ret 12 & Build 26340 body. (ord=161 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B)
using TFnCM_Import_PowerScheme = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnCM_Import_PowerScheme, LoadError> ResolveCM_Import_PowerScheme() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Import_PowerScheme>(s_cache, ModuleName, "CM_Import_PowerScheme");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Import_PowerScheme(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveCM_Import_PowerScheme();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Verified via SysWOW64 `_CM_Install_DevNodeW@32` + `Local_CM_Install_DevNode` (4+4+4+4+8+4+4 = 32B). (ord=162 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=32B)
using TFnCM_Install_DevNodeW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t devInst, const wchar_t* infPath, const wchar_t* hardwareId, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCM_Install_DevNodeW, LoadError> ResolveCM_Install_DevNodeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Install_DevNodeW>(s_cache, ModuleName, "CM_Install_DevNodeW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Install_DevNodeW(std::uint32_t devInst, const wchar_t* infPath, const wchar_t* hardwareId, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCM_Install_DevNodeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(devInst, infPath, hardwareId, callback, callbackContext, needReboot, flags);
}
/// @brief Verified via SysWOW64 `_CM_Install_DevNode_ExW@36` (forwards 32B to CM_Install_DevNodeW + HMACHINE). (ord=163 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=36B)
using TFnCM_Install_DevNode_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t devInst, const wchar_t* infPath, const wchar_t* hardwareId, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags, void* machine);
[[nodiscard]] inline std::expected<TFnCM_Install_DevNode_ExW, LoadError> ResolveCM_Install_DevNode_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Install_DevNode_ExW>(s_cache, ModuleName, "CM_Install_DevNode_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Install_DevNode_ExW(std::uint32_t devInst, const wchar_t* infPath, const wchar_t* hardwareId, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags, void* machine) noexcept
{
    const auto fn = ResolveCM_Install_DevNode_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(devInst, infPath, hardwareId, callback, callbackContext, needReboot, flags, machine);
}
/// @brief Verified via SysWOW64 `_CM_Install_DriverW@28` + `Local_CM_Install_Driver` (4+4+4+8+4+4 = 28B). (ord=164 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnCM_Install_DriverW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* infPath, const wchar_t* hardwareId, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCM_Install_DriverW, LoadError> ResolveCM_Install_DriverW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Install_DriverW>(s_cache, ModuleName, "CM_Install_DriverW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Install_DriverW(const wchar_t* infPath, const wchar_t* hardwareId, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCM_Install_DriverW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(infPath, hardwareId, callback, callbackContext, needReboot, flags);
}
/// @brief Dynamic wrapper for `CM_Intersect_Range_List` (ord=165 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Intersect_Range_List = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t rlhOld1, std::uintptr_t rlhOld2, std::uintptr_t rlhNew, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Intersect_Range_List, LoadError> ResolveCM_Intersect_Range_List() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Intersect_Range_List>(s_cache, ModuleName, "CM_Intersect_Range_List");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Intersect_Range_List(std::uintptr_t rlhOld1, std::uintptr_t rlhOld2, std::uintptr_t rlhNew, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Intersect_Range_List();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rlhOld1, rlhOld2, rlhNew, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Invert_Range_List` (ord=166 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Invert_Range_List = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t rlhOld, std::uintptr_t rlhNew, std::uint64_t ullMaxValue, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Invert_Range_List, LoadError> ResolveCM_Invert_Range_List() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Invert_Range_List>(s_cache, ModuleName, "CM_Invert_Range_List");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Invert_Range_List(std::uintptr_t rlhOld, std::uintptr_t rlhNew, std::uint64_t ullMaxValue, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Invert_Range_List();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rlhOld, rlhNew, ullMaxValue, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Is_Dock_Station_Present` (ord=167 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCM_Is_Dock_Station_Present = std::uint32_t(CBNT_WINAPI*)(std::int32_t* pbPresent);
[[nodiscard]] inline std::expected<TFnCM_Is_Dock_Station_Present, LoadError> ResolveCM_Is_Dock_Station_Present() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Is_Dock_Station_Present>(s_cache, ModuleName, "CM_Is_Dock_Station_Present");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Is_Dock_Station_Present(std::int32_t* pbPresent) noexcept
{
    const auto fn = ResolveCM_Is_Dock_Station_Present();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbPresent);
}
/// @brief Dynamic wrapper for `CM_Is_Dock_Station_Present_Ex` (ord=168 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Is_Dock_Station_Present_Ex = std::uint32_t(CBNT_WINAPI*)(std::int32_t* pbPresent, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Is_Dock_Station_Present_Ex, LoadError> ResolveCM_Is_Dock_Station_Present_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Is_Dock_Station_Present_Ex>(s_cache, ModuleName, "CM_Is_Dock_Station_Present_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Is_Dock_Station_Present_Ex(std::int32_t* pbPresent, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Is_Dock_Station_Present_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbPresent, hMachine);
}
/// @brief Dynamic wrapper for `CM_Is_Version_Available` (ord=169 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCM_Is_Version_Available = std::int32_t(CBNT_WINAPI*)(std::uint16_t wVersion);
[[nodiscard]] inline std::expected<TFnCM_Is_Version_Available, LoadError> ResolveCM_Is_Version_Available() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Is_Version_Available>(s_cache, ModuleName, "CM_Is_Version_Available");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCM_Is_Version_Available(std::uint16_t wVersion) noexcept
{
    const auto fn = ResolveCM_Is_Version_Available();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wVersion);
}
/// @brief Dynamic wrapper for `CM_Is_Version_Available_Ex` (ord=170 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Is_Version_Available_Ex = std::int32_t(CBNT_WINAPI*)(std::uint16_t wVersion, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Is_Version_Available_Ex, LoadError> ResolveCM_Is_Version_Available_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Is_Version_Available_Ex>(s_cache, ModuleName, "CM_Is_Version_Available_Ex");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCM_Is_Version_Available_Ex(std::uint16_t wVersion, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Is_Version_Available_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wVersion, hMachine);
}
/// @brief Dynamic wrapper for `CM_Locate_DevNodeA` (ord=171 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Locate_DevNodeA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pdnDevInst, char* pDeviceID, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Locate_DevNodeA, LoadError> ResolveCM_Locate_DevNodeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Locate_DevNodeA>(s_cache, ModuleName, "CM_Locate_DevNodeA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Locate_DevNodeA(std::uint32_t* pdnDevInst, char* pDeviceID, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Locate_DevNodeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdnDevInst, pDeviceID, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Locate_DevNodeW` (ord=172 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Locate_DevNodeW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pdnDevInst, wchar_t* pDeviceID, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Locate_DevNodeW, LoadError> ResolveCM_Locate_DevNodeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Locate_DevNodeW>(s_cache, ModuleName, "CM_Locate_DevNodeW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Locate_DevNodeW(std::uint32_t* pdnDevInst, wchar_t* pDeviceID, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Locate_DevNodeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdnDevInst, pDeviceID, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Locate_DevNode_ExA` (ord=173 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Locate_DevNode_ExA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pdnDevInst, char* pDeviceID, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Locate_DevNode_ExA, LoadError> ResolveCM_Locate_DevNode_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Locate_DevNode_ExA>(s_cache, ModuleName, "CM_Locate_DevNode_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Locate_DevNode_ExA(std::uint32_t* pdnDevInst, char* pDeviceID, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Locate_DevNode_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdnDevInst, pDeviceID, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Locate_DevNode_ExW` (ord=174 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Locate_DevNode_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pdnDevInst, wchar_t* pDeviceID, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Locate_DevNode_ExW, LoadError> ResolveCM_Locate_DevNode_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Locate_DevNode_ExW>(s_cache, ModuleName, "CM_Locate_DevNode_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Locate_DevNode_ExW(std::uint32_t* pdnDevInst, wchar_t* pDeviceID, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Locate_DevNode_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pdnDevInst, pDeviceID, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_MapCrToSpErr` (ord=175 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnCM_MapCrToSpErr = std::uint32_t(CBNT_WINAPI*)(std::uint32_t cmReturnCode, std::uint32_t defaultErr);
[[nodiscard]] inline std::expected<TFnCM_MapCrToSpErr, LoadError> ResolveCM_MapCrToSpErr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_MapCrToSpErr>(s_cache, ModuleName, "CM_MapCrToSpErr");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_MapCrToSpErr(std::uint32_t cmReturnCode, std::uint32_t defaultErr) noexcept
{
    const auto fn = ResolveCM_MapCrToSpErr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cmReturnCode, defaultErr);
}
/// @brief Dynamic wrapper for `CM_MapCrToWin32Err` (ord=176 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_MapCrToWin32Err = std::uint32_t(CBNT_WINAPI*)(std::uint32_t cmReturnCode, std::uint32_t defaultErr);
[[nodiscard]] inline std::expected<TFnCM_MapCrToWin32Err, LoadError> ResolveCM_MapCrToWin32Err() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_MapCrToWin32Err>(s_cache, ModuleName, "CM_MapCrToWin32Err");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_MapCrToWin32Err(std::uint32_t cmReturnCode, std::uint32_t defaultErr) noexcept
{
    const auto fn = ResolveCM_MapCrToWin32Err();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cmReturnCode, defaultErr);
}
/// @brief Dynamic wrapper for `CM_Merge_Range_List` (ord=177 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Merge_Range_List = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t rlhOld1, std::uintptr_t rlhOld2, std::uintptr_t rlhNew, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Merge_Range_List, LoadError> ResolveCM_Merge_Range_List() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Merge_Range_List>(s_cache, ModuleName, "CM_Merge_Range_List");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Merge_Range_List(std::uintptr_t rlhOld1, std::uintptr_t rlhOld2, std::uintptr_t rlhNew, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Merge_Range_List();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rlhOld1, rlhOld2, rlhNew, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Modify_Res_Des` (ord=178 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Modify_Res_Des = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Modify_Res_Des, LoadError> ResolveCM_Modify_Res_Des() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Modify_Res_Des>(s_cache, ModuleName, "CM_Modify_Res_Des");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Modify_Res_Des(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Modify_Res_Des();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(prdResDes, rdResDes, resourceID, resourceData, resourceLen, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Modify_Res_Des_Ex` (ord=179 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Modify_Res_Des_Ex = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Modify_Res_Des_Ex, LoadError> ResolveCM_Modify_Res_Des_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Modify_Res_Des_Ex>(s_cache, ModuleName, "CM_Modify_Res_Des_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Modify_Res_Des_Ex(std::uintptr_t* prdResDes, std::uintptr_t rdResDes, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Modify_Res_Des_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(prdResDes, rdResDes, resourceID, resourceData, resourceLen, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Move_DevNode` (ord=180 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Move_DevNode = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnFromDevInst, std::uint32_t dnToDevInst, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Move_DevNode, LoadError> ResolveCM_Move_DevNode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Move_DevNode>(s_cache, ModuleName, "CM_Move_DevNode");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Move_DevNode(std::uint32_t dnFromDevInst, std::uint32_t dnToDevInst, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Move_DevNode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnFromDevInst, dnToDevInst, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Move_DevNode_Ex` (ord=181 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Move_DevNode_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnFromDevInst, std::uint32_t dnToDevInst, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Move_DevNode_Ex, LoadError> ResolveCM_Move_DevNode_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Move_DevNode_Ex>(s_cache, ModuleName, "CM_Move_DevNode_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Move_DevNode_Ex(std::uint32_t dnFromDevInst, std::uint32_t dnToDevInst, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Move_DevNode_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnFromDevInst, dnToDevInst, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Next_Range` (ord=182 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Next_Range = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t* preElement, std::uint64_t* pullStart, std::uint64_t* pullEnd, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Next_Range, LoadError> ResolveCM_Next_Range() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Next_Range>(s_cache, ModuleName, "CM_Next_Range");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Next_Range(std::uintptr_t* preElement, std::uint64_t* pullStart, std::uint64_t* pullEnd, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Next_Range();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(preElement, pullStart, pullEnd, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Open_Class_KeyA` (ord=183 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Open_Class_KeyA = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, const char* pszClassName, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkClass, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Open_Class_KeyA, LoadError> ResolveCM_Open_Class_KeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Open_Class_KeyA>(s_cache, ModuleName, "CM_Open_Class_KeyA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Open_Class_KeyA(GUID* classGuid, const char* pszClassName, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkClass, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Open_Class_KeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, pszClassName, samDesired, disposition, phkClass, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Open_Class_KeyW` (ord=184 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Open_Class_KeyW = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, const wchar_t* pszClassName, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkClass, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Open_Class_KeyW, LoadError> ResolveCM_Open_Class_KeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Open_Class_KeyW>(s_cache, ModuleName, "CM_Open_Class_KeyW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Open_Class_KeyW(GUID* classGuid, const wchar_t* pszClassName, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkClass, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Open_Class_KeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, pszClassName, samDesired, disposition, phkClass, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Open_Class_Key_ExA` (ord=185 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Open_Class_Key_ExA = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, const char* pszClassName, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkClass, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Open_Class_Key_ExA, LoadError> ResolveCM_Open_Class_Key_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Open_Class_Key_ExA>(s_cache, ModuleName, "CM_Open_Class_Key_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Open_Class_Key_ExA(GUID* classGuid, const char* pszClassName, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkClass, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Open_Class_Key_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, pszClassName, samDesired, disposition, phkClass, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Open_Class_Key_ExW` (ord=186 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Open_Class_Key_ExW = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, const wchar_t* pszClassName, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkClass, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Open_Class_Key_ExW, LoadError> ResolveCM_Open_Class_Key_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Open_Class_Key_ExW>(s_cache, ModuleName, "CM_Open_Class_Key_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Open_Class_Key_ExW(GUID* classGuid, const wchar_t* pszClassName, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkClass, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Open_Class_Key_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, pszClassName, samDesired, disposition, phkClass, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Open_DevNode_Key` (ord=187 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Open_DevNode_Key = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevNode, std::uint32_t samDesired, std::uint32_t ulHardwareProfile, std::uint32_t disposition, HKEY* phkDevice, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Open_DevNode_Key, LoadError> ResolveCM_Open_DevNode_Key() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Open_DevNode_Key>(s_cache, ModuleName, "CM_Open_DevNode_Key");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Open_DevNode_Key(std::uint32_t dnDevNode, std::uint32_t samDesired, std::uint32_t ulHardwareProfile, std::uint32_t disposition, HKEY* phkDevice, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Open_DevNode_Key();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevNode, samDesired, ulHardwareProfile, disposition, phkDevice, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Open_DevNode_Key_Ex` (ord=188 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Open_DevNode_Key_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevNode, std::uint32_t samDesired, std::uint32_t ulHardwareProfile, std::uint32_t disposition, HKEY* phkDevice, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Open_DevNode_Key_Ex, LoadError> ResolveCM_Open_DevNode_Key_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Open_DevNode_Key_Ex>(s_cache, ModuleName, "CM_Open_DevNode_Key_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Open_DevNode_Key_Ex(std::uint32_t dnDevNode, std::uint32_t samDesired, std::uint32_t ulHardwareProfile, std::uint32_t disposition, HKEY* phkDevice, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Open_DevNode_Key_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevNode, samDesired, ulHardwareProfile, disposition, phkDevice, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Open_Device_Interface_KeyA` (ord=189 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Open_Device_Interface_KeyA = std::uint32_t(CBNT_WINAPI*)(const char* pszDeviceInterface, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkDeviceInterface, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Open_Device_Interface_KeyA, LoadError> ResolveCM_Open_Device_Interface_KeyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Open_Device_Interface_KeyA>(s_cache, ModuleName, "CM_Open_Device_Interface_KeyA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Open_Device_Interface_KeyA(const char* pszDeviceInterface, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkDeviceInterface, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Open_Device_Interface_KeyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, samDesired, disposition, phkDeviceInterface, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Open_Device_Interface_KeyW` (ord=190 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Open_Device_Interface_KeyW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszDeviceInterface, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkDeviceInterface, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Open_Device_Interface_KeyW, LoadError> ResolveCM_Open_Device_Interface_KeyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Open_Device_Interface_KeyW>(s_cache, ModuleName, "CM_Open_Device_Interface_KeyW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Open_Device_Interface_KeyW(const wchar_t* pszDeviceInterface, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkDeviceInterface, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Open_Device_Interface_KeyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, samDesired, disposition, phkDeviceInterface, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Open_Device_Interface_Key_ExA` (ord=191 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Open_Device_Interface_Key_ExA = std::uint32_t(CBNT_WINAPI*)(const char* pszDeviceInterface, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkDeviceInterface, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Open_Device_Interface_Key_ExA, LoadError> ResolveCM_Open_Device_Interface_Key_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Open_Device_Interface_Key_ExA>(s_cache, ModuleName, "CM_Open_Device_Interface_Key_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Open_Device_Interface_Key_ExA(const char* pszDeviceInterface, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkDeviceInterface, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Open_Device_Interface_Key_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, samDesired, disposition, phkDeviceInterface, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Open_Device_Interface_Key_ExW` (ord=192 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Open_Device_Interface_Key_ExW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszDeviceInterface, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkDeviceInterface, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Open_Device_Interface_Key_ExW, LoadError> ResolveCM_Open_Device_Interface_Key_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Open_Device_Interface_Key_ExW>(s_cache, ModuleName, "CM_Open_Device_Interface_Key_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Open_Device_Interface_Key_ExW(const wchar_t* pszDeviceInterface, std::uint32_t samDesired, std::uint32_t disposition, HKEY* phkDeviceInterface, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Open_Device_Interface_Key_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, samDesired, disposition, phkDeviceInterface, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Query_And_Remove_SubTreeA` (ord=193 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Query_And_Remove_SubTreeA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnAncestor, void* pVetoType, char* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Query_And_Remove_SubTreeA, LoadError> ResolveCM_Query_And_Remove_SubTreeA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Query_And_Remove_SubTreeA>(s_cache, ModuleName, "CM_Query_And_Remove_SubTreeA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Query_And_Remove_SubTreeA(std::uint32_t dnAncestor, void* pVetoType, char* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Query_And_Remove_SubTreeA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnAncestor, pVetoType, pszVetoName, ulNameLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Query_And_Remove_SubTreeW` (ord=194 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Query_And_Remove_SubTreeW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnAncestor, void* pVetoType, wchar_t* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Query_And_Remove_SubTreeW, LoadError> ResolveCM_Query_And_Remove_SubTreeW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Query_And_Remove_SubTreeW>(s_cache, ModuleName, "CM_Query_And_Remove_SubTreeW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Query_And_Remove_SubTreeW(std::uint32_t dnAncestor, void* pVetoType, wchar_t* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Query_And_Remove_SubTreeW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnAncestor, pVetoType, pszVetoName, ulNameLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Query_And_Remove_SubTree_ExA` (ord=195 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Query_And_Remove_SubTree_ExA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnAncestor, void* pVetoType, char* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Query_And_Remove_SubTree_ExA, LoadError> ResolveCM_Query_And_Remove_SubTree_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Query_And_Remove_SubTree_ExA>(s_cache, ModuleName, "CM_Query_And_Remove_SubTree_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Query_And_Remove_SubTree_ExA(std::uint32_t dnAncestor, void* pVetoType, char* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Query_And_Remove_SubTree_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnAncestor, pVetoType, pszVetoName, ulNameLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Query_And_Remove_SubTree_ExW` (ord=196 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Query_And_Remove_SubTree_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnAncestor, void* pVetoType, wchar_t* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Query_And_Remove_SubTree_ExW, LoadError> ResolveCM_Query_And_Remove_SubTree_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Query_And_Remove_SubTree_ExW>(s_cache, ModuleName, "CM_Query_And_Remove_SubTree_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Query_And_Remove_SubTree_ExW(std::uint32_t dnAncestor, void* pVetoType, wchar_t* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Query_And_Remove_SubTree_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnAncestor, pVetoType, pszVetoName, ulNameLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Query_Arbitrator_Free_Data` (ord=197 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Query_Arbitrator_Free_Data = std::uint32_t(CBNT_WINAPI*)(void* pData, std::uint32_t dataLen, std::uint32_t dnDevInst, std::uint32_t resourceID, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Query_Arbitrator_Free_Data, LoadError> ResolveCM_Query_Arbitrator_Free_Data() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Query_Arbitrator_Free_Data>(s_cache, ModuleName, "CM_Query_Arbitrator_Free_Data");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Query_Arbitrator_Free_Data(void* pData, std::uint32_t dataLen, std::uint32_t dnDevInst, std::uint32_t resourceID, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Query_Arbitrator_Free_Data();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pData, dataLen, dnDevInst, resourceID, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Query_Arbitrator_Free_Data_Ex` (ord=198 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Query_Arbitrator_Free_Data_Ex = std::uint32_t(CBNT_WINAPI*)(void* pData, std::uint32_t dataLen, std::uint32_t dnDevInst, std::uint32_t resourceID, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Query_Arbitrator_Free_Data_Ex, LoadError> ResolveCM_Query_Arbitrator_Free_Data_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Query_Arbitrator_Free_Data_Ex>(s_cache, ModuleName, "CM_Query_Arbitrator_Free_Data_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Query_Arbitrator_Free_Data_Ex(void* pData, std::uint32_t dataLen, std::uint32_t dnDevInst, std::uint32_t resourceID, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Query_Arbitrator_Free_Data_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pData, dataLen, dnDevInst, resourceID, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Query_Arbitrator_Free_Size` (ord=199 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Query_Arbitrator_Free_Size = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulSize, std::uint32_t dnDevInst, std::uint32_t resourceID, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Query_Arbitrator_Free_Size, LoadError> ResolveCM_Query_Arbitrator_Free_Size() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Query_Arbitrator_Free_Size>(s_cache, ModuleName, "CM_Query_Arbitrator_Free_Size");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Query_Arbitrator_Free_Size(std::uint32_t* pulSize, std::uint32_t dnDevInst, std::uint32_t resourceID, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Query_Arbitrator_Free_Size();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulSize, dnDevInst, resourceID, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Query_Arbitrator_Free_Size_Ex` (ord=200 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Query_Arbitrator_Free_Size_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* pulSize, std::uint32_t dnDevInst, std::uint32_t resourceID, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Query_Arbitrator_Free_Size_Ex, LoadError> ResolveCM_Query_Arbitrator_Free_Size_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Query_Arbitrator_Free_Size_Ex>(s_cache, ModuleName, "CM_Query_Arbitrator_Free_Size_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Query_Arbitrator_Free_Size_Ex(std::uint32_t* pulSize, std::uint32_t dnDevInst, std::uint32_t resourceID, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Query_Arbitrator_Free_Size_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pulSize, dnDevInst, resourceID, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Query_Remove_SubTree` (ord=201 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Query_Remove_SubTree = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnAncestor, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Query_Remove_SubTree, LoadError> ResolveCM_Query_Remove_SubTree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Query_Remove_SubTree>(s_cache, ModuleName, "CM_Query_Remove_SubTree");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Query_Remove_SubTree(std::uint32_t dnAncestor, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Query_Remove_SubTree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnAncestor, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Query_Remove_SubTree_Ex` (ord=202 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Query_Remove_SubTree_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnAncestor, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Query_Remove_SubTree_Ex, LoadError> ResolveCM_Query_Remove_SubTree_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Query_Remove_SubTree_Ex>(s_cache, ModuleName, "CM_Query_Remove_SubTree_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Query_Remove_SubTree_Ex(std::uint32_t dnAncestor, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Query_Remove_SubTree_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnAncestor, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Query_Resource_Conflict_List` (ord=203 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Query_Resource_Conflict_List = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t* pclConflictList, std::uint32_t dnDevInst, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Query_Resource_Conflict_List, LoadError> ResolveCM_Query_Resource_Conflict_List() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Query_Resource_Conflict_List>(s_cache, ModuleName, "CM_Query_Resource_Conflict_List");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Query_Resource_Conflict_List(std::uintptr_t* pclConflictList, std::uint32_t dnDevInst, std::uint32_t resourceID, const void* resourceData, std::uint32_t resourceLen, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Query_Resource_Conflict_List();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pclConflictList, dnDevInst, resourceID, resourceData, resourceLen, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Reenumerate_DevNode` (ord=204 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Reenumerate_DevNode = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Reenumerate_DevNode, LoadError> ResolveCM_Reenumerate_DevNode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Reenumerate_DevNode>(s_cache, ModuleName, "CM_Reenumerate_DevNode");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Reenumerate_DevNode(std::uint32_t dnDevInst, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Reenumerate_DevNode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Reenumerate_DevNode_Ex` (ord=205 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Reenumerate_DevNode_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Reenumerate_DevNode_Ex, LoadError> ResolveCM_Reenumerate_DevNode_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Reenumerate_DevNode_Ex>(s_cache, ModuleName, "CM_Reenumerate_DevNode_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Reenumerate_DevNode_Ex(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Reenumerate_DevNode_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Register_Device_Driver` (ord=206 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Register_Device_Driver = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Register_Device_Driver, LoadError> ResolveCM_Register_Device_Driver() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Register_Device_Driver>(s_cache, ModuleName, "CM_Register_Device_Driver");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Register_Device_Driver(std::uint32_t dnDevInst, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Register_Device_Driver();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Register_Device_Driver_Ex` (ord=207 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Register_Device_Driver_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Register_Device_Driver_Ex, LoadError> ResolveCM_Register_Device_Driver_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Register_Device_Driver_Ex>(s_cache, ModuleName, "CM_Register_Device_Driver_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Register_Device_Driver_Ex(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Register_Device_Driver_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Register_Device_InterfaceA` (ord=208 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Register_Device_InterfaceA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, GUID* interfaceClassGuid, const char* pszReference, char* pszDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Register_Device_InterfaceA, LoadError> ResolveCM_Register_Device_InterfaceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Register_Device_InterfaceA>(s_cache, ModuleName, "CM_Register_Device_InterfaceA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Register_Device_InterfaceA(std::uint32_t dnDevInst, GUID* interfaceClassGuid, const char* pszReference, char* pszDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Register_Device_InterfaceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, interfaceClassGuid, pszReference, pszDeviceInterface, pulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Register_Device_InterfaceW` (ord=209 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnCM_Register_Device_InterfaceW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, GUID* interfaceClassGuid, const wchar_t* pszReference, wchar_t* pszDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Register_Device_InterfaceW, LoadError> ResolveCM_Register_Device_InterfaceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Register_Device_InterfaceW>(s_cache, ModuleName, "CM_Register_Device_InterfaceW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Register_Device_InterfaceW(std::uint32_t dnDevInst, GUID* interfaceClassGuid, const wchar_t* pszReference, wchar_t* pszDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Register_Device_InterfaceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, interfaceClassGuid, pszReference, pszDeviceInterface, pulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Register_Device_Interface_ExA` (ord=210 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Register_Device_Interface_ExA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, GUID* interfaceClassGuid, const char* pszReference, char* pszDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Register_Device_Interface_ExA, LoadError> ResolveCM_Register_Device_Interface_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Register_Device_Interface_ExA>(s_cache, ModuleName, "CM_Register_Device_Interface_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Register_Device_Interface_ExA(std::uint32_t dnDevInst, GUID* interfaceClassGuid, const char* pszReference, char* pszDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Register_Device_Interface_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, interfaceClassGuid, pszReference, pszDeviceInterface, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Register_Device_Interface_ExW` (ord=211 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnCM_Register_Device_Interface_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, GUID* interfaceClassGuid, const wchar_t* pszReference, wchar_t* pszDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Register_Device_Interface_ExW, LoadError> ResolveCM_Register_Device_Interface_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Register_Device_Interface_ExW>(s_cache, ModuleName, "CM_Register_Device_Interface_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Register_Device_Interface_ExW(std::uint32_t dnDevInst, GUID* interfaceClassGuid, const wchar_t* pszReference, wchar_t* pszDeviceInterface, std::uint32_t* pulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Register_Device_Interface_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, interfaceClassGuid, pszReference, pszDeviceInterface, pulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Register_Notification` (ord=212 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Register_Notification = std::uint32_t(CBNT_WINAPI*)(void* pFilter, void* pContext, void* pCallback, void** pNotifyContext);
[[nodiscard]] inline std::expected<TFnCM_Register_Notification, LoadError> ResolveCM_Register_Notification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Register_Notification>(s_cache, ModuleName, "CM_Register_Notification");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Register_Notification(void* pFilter, void* pContext, void* pCallback, void** pNotifyContext) noexcept
{
    const auto fn = ResolveCM_Register_Notification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pFilter, pContext, pCallback, pNotifyContext);
}
/// @brief Dynamic wrapper for `CM_Remove_SubTree` (ord=213 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Remove_SubTree = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnAncestor, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Remove_SubTree, LoadError> ResolveCM_Remove_SubTree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Remove_SubTree>(s_cache, ModuleName, "CM_Remove_SubTree");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Remove_SubTree(std::uint32_t dnAncestor, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Remove_SubTree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnAncestor, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Remove_SubTree_Ex` (ord=214 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Remove_SubTree_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnAncestor, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Remove_SubTree_Ex, LoadError> ResolveCM_Remove_SubTree_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Remove_SubTree_Ex>(s_cache, ModuleName, "CM_Remove_SubTree_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Remove_SubTree_Ex(std::uint32_t dnAncestor, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Remove_SubTree_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnAncestor, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Request_Device_EjectA` (ord=215 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Request_Device_EjectA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, void* pVetoType, char* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Request_Device_EjectA, LoadError> ResolveCM_Request_Device_EjectA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Request_Device_EjectA>(s_cache, ModuleName, "CM_Request_Device_EjectA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Request_Device_EjectA(std::uint32_t dnDevInst, void* pVetoType, char* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Request_Device_EjectA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, pVetoType, pszVetoName, ulNameLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Request_Device_EjectW` (ord=216 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Request_Device_EjectW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, void* pVetoType, wchar_t* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Request_Device_EjectW, LoadError> ResolveCM_Request_Device_EjectW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Request_Device_EjectW>(s_cache, ModuleName, "CM_Request_Device_EjectW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Request_Device_EjectW(std::uint32_t dnDevInst, void* pVetoType, wchar_t* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Request_Device_EjectW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, pVetoType, pszVetoName, ulNameLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Request_Device_Eject_ExA` (ord=217 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Request_Device_Eject_ExA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, void* pVetoType, char* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Request_Device_Eject_ExA, LoadError> ResolveCM_Request_Device_Eject_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Request_Device_Eject_ExA>(s_cache, ModuleName, "CM_Request_Device_Eject_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Request_Device_Eject_ExA(std::uint32_t dnDevInst, void* pVetoType, char* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Request_Device_Eject_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, pVetoType, pszVetoName, ulNameLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Request_Device_Eject_ExW` (ord=218 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Request_Device_Eject_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, void* pVetoType, wchar_t* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Request_Device_Eject_ExW, LoadError> ResolveCM_Request_Device_Eject_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Request_Device_Eject_ExW>(s_cache, ModuleName, "CM_Request_Device_Eject_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Request_Device_Eject_ExW(std::uint32_t dnDevInst, void* pVetoType, wchar_t* pszVetoName, std::uint32_t ulNameLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Request_Device_Eject_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, pVetoType, pszVetoName, ulNameLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Request_Eject_PC` (ord=219 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnCM_Request_Eject_PC = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCM_Request_Eject_PC, LoadError> ResolveCM_Request_Eject_PC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Request_Eject_PC>(s_cache, ModuleName, "CM_Request_Eject_PC");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Request_Eject_PC() noexcept
{
    const auto fn = ResolveCM_Request_Eject_PC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `CM_Request_Eject_PC_Ex` (ord=220 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCM_Request_Eject_PC_Ex = std::uint32_t(CBNT_WINAPI*)(void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Request_Eject_PC_Ex, LoadError> ResolveCM_Request_Eject_PC_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Request_Eject_PC_Ex>(s_cache, ModuleName, "CM_Request_Eject_PC_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Request_Eject_PC_Ex(void* hMachine) noexcept
{
    const auto fn = ResolveCM_Request_Eject_PC_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hMachine);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=221 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnCM_RestoreAll_DefaultPowerSchemes = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCM_RestoreAll_DefaultPowerSchemes, LoadError> ResolveCM_RestoreAll_DefaultPowerSchemes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_RestoreAll_DefaultPowerSchemes>(s_cache, ModuleName, "CM_RestoreAll_DefaultPowerSchemes");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_RestoreAll_DefaultPowerSchemes(std::uint32_t flags) noexcept
{
    const auto fn = ResolveCM_RestoreAll_DefaultPowerSchemes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=222 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnCM_Restore_DefaultPowerScheme = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnCM_Restore_DefaultPowerScheme, LoadError> ResolveCM_Restore_DefaultPowerScheme() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Restore_DefaultPowerScheme>(s_cache, ModuleName, "CM_Restore_DefaultPowerScheme");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Restore_DefaultPowerScheme(std::uint32_t flags, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveCM_Restore_DefaultPowerScheme();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, flags2);
}
/// @brief Dynamic wrapper for `CM_Run_Detection` (ord=223 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnCM_Run_Detection = std::uint32_t(CBNT_WINAPI*)(std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Run_Detection, LoadError> ResolveCM_Run_Detection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Run_Detection>(s_cache, ModuleName, "CM_Run_Detection");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Run_Detection(std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Run_Detection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulFlags);
}
/// @brief Dynamic wrapper for `CM_Run_Detection_Ex` (ord=224 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Run_Detection_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Run_Detection_Ex, LoadError> ResolveCM_Run_Detection_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Run_Detection_Ex>(s_cache, ModuleName, "CM_Run_Detection_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Run_Detection_Ex(std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Run_Detection_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulFlags, hMachine);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=225 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnCM_Set_ActiveScheme = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnCM_Set_ActiveScheme, LoadError> ResolveCM_Set_ActiveScheme() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_ActiveScheme>(s_cache, ModuleName, "CM_Set_ActiveScheme");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_ActiveScheme(std::uint32_t flags, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveCM_Set_ActiveScheme();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, flags2);
}
/// @brief Dynamic wrapper for `CM_Set_Class_PropertyW` (ord=226 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Set_Class_PropertyW = std::uint32_t(CBNT_WINAPI*)(const GUID* classGUID, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Set_Class_PropertyW, LoadError> ResolveCM_Set_Class_PropertyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_Class_PropertyW>(s_cache, ModuleName, "CM_Set_Class_PropertyW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_Class_PropertyW(const GUID* classGUID, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Set_Class_PropertyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGUID, propertyKey, propertyType, propertyBuffer, propertyBufferSize, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Set_Class_Property_ExW` (ord=227 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Set_Class_Property_ExW = std::uint32_t(CBNT_WINAPI*)(const GUID* classGUID, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Set_Class_Property_ExW, LoadError> ResolveCM_Set_Class_Property_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_Class_Property_ExW>(s_cache, ModuleName, "CM_Set_Class_Property_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_Class_Property_ExW(const GUID* classGUID, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Set_Class_Property_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGUID, propertyKey, propertyType, propertyBuffer, propertyBufferSize, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Set_Class_Registry_PropertyA` (ord=228 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Set_Class_Registry_PropertyA = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Set_Class_Registry_PropertyA, LoadError> ResolveCM_Set_Class_Registry_PropertyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_Class_Registry_PropertyA>(s_cache, ModuleName, "CM_Set_Class_Registry_PropertyA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_Class_Registry_PropertyA(GUID* classGuid, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Set_Class_Registry_PropertyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, ulProperty, buffer, ulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Set_Class_Registry_PropertyW` (ord=229 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Set_Class_Registry_PropertyW = std::uint32_t(CBNT_WINAPI*)(GUID* classGuid, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Set_Class_Registry_PropertyW, LoadError> ResolveCM_Set_Class_Registry_PropertyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_Class_Registry_PropertyW>(s_cache, ModuleName, "CM_Set_Class_Registry_PropertyW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_Class_Registry_PropertyW(GUID* classGuid, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Set_Class_Registry_PropertyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classGuid, ulProperty, buffer, ulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Set_DevNode_Problem` (ord=230 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Set_DevNode_Problem = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulProblem, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Set_DevNode_Problem, LoadError> ResolveCM_Set_DevNode_Problem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_DevNode_Problem>(s_cache, ModuleName, "CM_Set_DevNode_Problem");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_DevNode_Problem(std::uint32_t dnDevInst, std::uint32_t ulProblem, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Set_DevNode_Problem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulProblem, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Set_DevNode_Problem_Ex` (ord=231 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Set_DevNode_Problem_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulProblem, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Set_DevNode_Problem_Ex, LoadError> ResolveCM_Set_DevNode_Problem_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_DevNode_Problem_Ex>(s_cache, ModuleName, "CM_Set_DevNode_Problem_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_DevNode_Problem_Ex(std::uint32_t dnDevInst, std::uint32_t ulProblem, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Set_DevNode_Problem_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulProblem, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Set_DevNode_PropertyW` (ord=232 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Set_DevNode_PropertyW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Set_DevNode_PropertyW, LoadError> ResolveCM_Set_DevNode_PropertyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_DevNode_PropertyW>(s_cache, ModuleName, "CM_Set_DevNode_PropertyW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_DevNode_PropertyW(std::uint32_t dnDevInst, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Set_DevNode_PropertyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, propertyKey, propertyType, propertyBuffer, propertyBufferSize, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Set_DevNode_Property_ExW` (ord=233 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Set_DevNode_Property_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Set_DevNode_Property_ExW, LoadError> ResolveCM_Set_DevNode_Property_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_DevNode_Property_ExW>(s_cache, ModuleName, "CM_Set_DevNode_Property_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_DevNode_Property_ExW(std::uint32_t dnDevInst, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Set_DevNode_Property_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, propertyKey, propertyType, propertyBuffer, propertyBufferSize, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Set_DevNode_Registry_PropertyA` (ord=234 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Set_DevNode_Registry_PropertyA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Set_DevNode_Registry_PropertyA, LoadError> ResolveCM_Set_DevNode_Registry_PropertyA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_DevNode_Registry_PropertyA>(s_cache, ModuleName, "CM_Set_DevNode_Registry_PropertyA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_DevNode_Registry_PropertyA(std::uint32_t dnDevInst, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Set_DevNode_Registry_PropertyA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulProperty, buffer, ulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Set_DevNode_Registry_PropertyW` (ord=235 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Set_DevNode_Registry_PropertyW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Set_DevNode_Registry_PropertyW, LoadError> ResolveCM_Set_DevNode_Registry_PropertyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_DevNode_Registry_PropertyW>(s_cache, ModuleName, "CM_Set_DevNode_Registry_PropertyW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_DevNode_Registry_PropertyW(std::uint32_t dnDevInst, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Set_DevNode_Registry_PropertyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulProperty, buffer, ulLength, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Set_DevNode_Registry_Property_ExA` (ord=236 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Set_DevNode_Registry_Property_ExA = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Set_DevNode_Registry_Property_ExA, LoadError> ResolveCM_Set_DevNode_Registry_Property_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_DevNode_Registry_Property_ExA>(s_cache, ModuleName, "CM_Set_DevNode_Registry_Property_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_DevNode_Registry_Property_ExA(std::uint32_t dnDevInst, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Set_DevNode_Registry_Property_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulProperty, buffer, ulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Set_DevNode_Registry_Property_ExW` (ord=237 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Set_DevNode_Registry_Property_ExW = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Set_DevNode_Registry_Property_ExW, LoadError> ResolveCM_Set_DevNode_Registry_Property_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_DevNode_Registry_Property_ExW>(s_cache, ModuleName, "CM_Set_DevNode_Registry_Property_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_DevNode_Registry_Property_ExW(std::uint32_t dnDevInst, std::uint32_t ulProperty, const void* buffer, std::uint32_t ulLength, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Set_DevNode_Registry_Property_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulProperty, buffer, ulLength, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Set_Device_Interface_PropertyW` (ord=238 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Set_Device_Interface_PropertyW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszDeviceInterface, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Set_Device_Interface_PropertyW, LoadError> ResolveCM_Set_Device_Interface_PropertyW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_Device_Interface_PropertyW>(s_cache, ModuleName, "CM_Set_Device_Interface_PropertyW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_Device_Interface_PropertyW(const wchar_t* pszDeviceInterface, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Set_Device_Interface_PropertyW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, propertyKey, propertyType, propertyBuffer, propertyBufferSize, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Set_Device_Interface_Property_ExW` (ord=239 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnCM_Set_Device_Interface_Property_ExW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszDeviceInterface, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Set_Device_Interface_Property_ExW, LoadError> ResolveCM_Set_Device_Interface_Property_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_Device_Interface_Property_ExW>(s_cache, ModuleName, "CM_Set_Device_Interface_Property_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_Device_Interface_Property_ExW(const wchar_t* pszDeviceInterface, const void* propertyKey, std::uint32_t propertyType, std::uint8_t* propertyBuffer, std::uint32_t propertyBufferSize, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Set_Device_Interface_Property_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, propertyKey, propertyType, propertyBuffer, propertyBufferSize, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Set_HW_Prof` (ord=240 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Set_HW_Prof = std::uint32_t(CBNT_WINAPI*)(std::uint32_t ulHardwareProfile, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Set_HW_Prof, LoadError> ResolveCM_Set_HW_Prof() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_HW_Prof>(s_cache, ModuleName, "CM_Set_HW_Prof");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_HW_Prof(std::uint32_t ulHardwareProfile, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Set_HW_Prof();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulHardwareProfile, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Set_HW_Prof_Ex` (ord=241 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Set_HW_Prof_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t ulHardwareProfile, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Set_HW_Prof_Ex, LoadError> ResolveCM_Set_HW_Prof_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_HW_Prof_Ex>(s_cache, ModuleName, "CM_Set_HW_Prof_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_HW_Prof_Ex(std::uint32_t ulHardwareProfile, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Set_HW_Prof_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ulHardwareProfile, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Set_HW_Prof_FlagsA` (ord=242 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Set_HW_Prof_FlagsA = std::uint32_t(CBNT_WINAPI*)(char* pDeviceID, std::uint32_t ulConfig, std::uint32_t ulValue, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Set_HW_Prof_FlagsA, LoadError> ResolveCM_Set_HW_Prof_FlagsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_HW_Prof_FlagsA>(s_cache, ModuleName, "CM_Set_HW_Prof_FlagsA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_HW_Prof_FlagsA(char* pDeviceID, std::uint32_t ulConfig, std::uint32_t ulValue, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Set_HW_Prof_FlagsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDeviceID, ulConfig, ulValue, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Set_HW_Prof_FlagsW` (ord=243 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnCM_Set_HW_Prof_FlagsW = std::uint32_t(CBNT_WINAPI*)(wchar_t* pDeviceID, std::uint32_t ulConfig, std::uint32_t ulValue, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Set_HW_Prof_FlagsW, LoadError> ResolveCM_Set_HW_Prof_FlagsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_HW_Prof_FlagsW>(s_cache, ModuleName, "CM_Set_HW_Prof_FlagsW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_HW_Prof_FlagsW(wchar_t* pDeviceID, std::uint32_t ulConfig, std::uint32_t ulValue, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Set_HW_Prof_FlagsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDeviceID, ulConfig, ulValue, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Set_HW_Prof_Flags_ExA` (ord=244 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Set_HW_Prof_Flags_ExA = std::uint32_t(CBNT_WINAPI*)(char* pDeviceID, std::uint32_t ulConfig, std::uint32_t ulValue, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Set_HW_Prof_Flags_ExA, LoadError> ResolveCM_Set_HW_Prof_Flags_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_HW_Prof_Flags_ExA>(s_cache, ModuleName, "CM_Set_HW_Prof_Flags_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_HW_Prof_Flags_ExA(char* pDeviceID, std::uint32_t ulConfig, std::uint32_t ulValue, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Set_HW_Prof_Flags_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDeviceID, ulConfig, ulValue, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Set_HW_Prof_Flags_ExW` (ord=245 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnCM_Set_HW_Prof_Flags_ExW = std::uint32_t(CBNT_WINAPI*)(wchar_t* pDeviceID, std::uint32_t ulConfig, std::uint32_t ulValue, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Set_HW_Prof_Flags_ExW, LoadError> ResolveCM_Set_HW_Prof_Flags_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Set_HW_Prof_Flags_ExW>(s_cache, ModuleName, "CM_Set_HW_Prof_Flags_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Set_HW_Prof_Flags_ExW(wchar_t* pDeviceID, std::uint32_t ulConfig, std::uint32_t ulValue, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Set_HW_Prof_Flags_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDeviceID, ulConfig, ulValue, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Setup_DevNode` (ord=246 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Setup_DevNode = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Setup_DevNode, LoadError> ResolveCM_Setup_DevNode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Setup_DevNode>(s_cache, ModuleName, "CM_Setup_DevNode");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Setup_DevNode(std::uint32_t dnDevInst, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Setup_DevNode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Setup_DevNode_Ex` (ord=247 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Setup_DevNode_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Setup_DevNode_Ex, LoadError> ResolveCM_Setup_DevNode_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Setup_DevNode_Ex>(s_cache, ModuleName, "CM_Setup_DevNode_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Setup_DevNode_Ex(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Setup_DevNode_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Test_Range_Available` (ord=248 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnCM_Test_Range_Available = std::uint32_t(CBNT_WINAPI*)(std::uint64_t ullStartValue, std::uint64_t ullEndValue, std::uintptr_t rlh, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Test_Range_Available, LoadError> ResolveCM_Test_Range_Available() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Test_Range_Available>(s_cache, ModuleName, "CM_Test_Range_Available");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Test_Range_Available(std::uint64_t ullStartValue, std::uint64_t ullEndValue, std::uintptr_t rlh, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Test_Range_Available();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ullStartValue, ullEndValue, rlh, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Uninstall_DevNode` (ord=249 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Uninstall_DevNode = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Uninstall_DevNode, LoadError> ResolveCM_Uninstall_DevNode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Uninstall_DevNode>(s_cache, ModuleName, "CM_Uninstall_DevNode");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Uninstall_DevNode(std::uint32_t dnDevInst, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Uninstall_DevNode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Uninstall_DevNode_Ex` (ord=250 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Uninstall_DevNode_Ex = std::uint32_t(CBNT_WINAPI*)(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Uninstall_DevNode_Ex, LoadError> ResolveCM_Uninstall_DevNode_Ex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Uninstall_DevNode_Ex>(s_cache, ModuleName, "CM_Uninstall_DevNode_Ex");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Uninstall_DevNode_Ex(std::uint32_t dnDevInst, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Uninstall_DevNode_Ex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dnDevInst, ulFlags, hMachine);
}
/// @brief Verified via SysWOW64 `_CM_Uninstall_DriverW@28` + `Local_CM_Uninstall_Driver` (4+4+4+8+4+4 = 28B). (ord=251 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnCM_Uninstall_DriverW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* infPath, const wchar_t* hardwareId, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnCM_Uninstall_DriverW, LoadError> ResolveCM_Uninstall_DriverW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Uninstall_DriverW>(s_cache, ModuleName, "CM_Uninstall_DriverW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Uninstall_DriverW(const wchar_t* infPath, const wchar_t* hardwareId, void* callback, std::uint64_t callbackContext, std::uint32_t* needReboot, std::uint32_t flags) noexcept
{
    const auto fn = ResolveCM_Uninstall_DriverW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(infPath, hardwareId, callback, callbackContext, needReboot, flags);
}
/// @brief Dynamic wrapper for `CM_Unregister_Device_InterfaceA` (ord=252 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Unregister_Device_InterfaceA = std::uint32_t(CBNT_WINAPI*)(const char* pszDeviceInterface, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Unregister_Device_InterfaceA, LoadError> ResolveCM_Unregister_Device_InterfaceA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Unregister_Device_InterfaceA>(s_cache, ModuleName, "CM_Unregister_Device_InterfaceA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Unregister_Device_InterfaceA(const char* pszDeviceInterface, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Unregister_Device_InterfaceA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Unregister_Device_InterfaceW` (ord=253 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnCM_Unregister_Device_InterfaceW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszDeviceInterface, std::uint32_t ulFlags);
[[nodiscard]] inline std::expected<TFnCM_Unregister_Device_InterfaceW, LoadError> ResolveCM_Unregister_Device_InterfaceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Unregister_Device_InterfaceW>(s_cache, ModuleName, "CM_Unregister_Device_InterfaceW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Unregister_Device_InterfaceW(const wchar_t* pszDeviceInterface, std::uint32_t ulFlags) noexcept
{
    const auto fn = ResolveCM_Unregister_Device_InterfaceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, ulFlags);
}
/// @brief Dynamic wrapper for `CM_Unregister_Device_Interface_ExA` (ord=254 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Unregister_Device_Interface_ExA = std::uint32_t(CBNT_WINAPI*)(const char* pszDeviceInterface, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Unregister_Device_Interface_ExA, LoadError> ResolveCM_Unregister_Device_Interface_ExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Unregister_Device_Interface_ExA>(s_cache, ModuleName, "CM_Unregister_Device_Interface_ExA");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Unregister_Device_Interface_ExA(const char* pszDeviceInterface, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Unregister_Device_Interface_ExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Unregister_Device_Interface_ExW` (ord=255 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnCM_Unregister_Device_Interface_ExW = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pszDeviceInterface, std::uint32_t ulFlags, void* hMachine);
[[nodiscard]] inline std::expected<TFnCM_Unregister_Device_Interface_ExW, LoadError> ResolveCM_Unregister_Device_Interface_ExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Unregister_Device_Interface_ExW>(s_cache, ModuleName, "CM_Unregister_Device_Interface_ExW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Unregister_Device_Interface_ExW(const wchar_t* pszDeviceInterface, std::uint32_t ulFlags, void* hMachine) noexcept
{
    const auto fn = ResolveCM_Unregister_Device_Interface_ExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDeviceInterface, ulFlags, hMachine);
}
/// @brief Dynamic wrapper for `CM_Unregister_Notification` (ord=256 | minBuild=26100 | abi=sdk_header_no_wow).
using TFnCM_Unregister_Notification = std::uint32_t(CBNT_WINAPI*)(void* notifyContext);
[[nodiscard]] inline std::expected<TFnCM_Unregister_Notification, LoadError> ResolveCM_Unregister_Notification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Unregister_Notification>(s_cache, ModuleName, "CM_Unregister_Notification");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Unregister_Notification(void* notifyContext) noexcept
{
    const auto fn = ResolveCM_Unregister_Notification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(notifyContext);
}
/// @brief ICF-folded constant-return/no-op stub verified by SysWOW64 ret 32 & Build 26340 body. (ord=257 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=32B)
using TFnCM_Write_UserPowerKey = std::uint32_t(CBNT_WINAPI*)(const GUID* unused1, const GUID* unused2, const GUID* unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8);
[[nodiscard]] inline std::expected<TFnCM_Write_UserPowerKey, LoadError> ResolveCM_Write_UserPowerKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCM_Write_UserPowerKey>(s_cache, ModuleName, "CM_Write_UserPowerKey");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeCM_Write_UserPowerKey(const GUID* unused1, const GUID* unused2, const GUID* unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8) noexcept
{
    const auto fn = ResolveCM_Write_UserPowerKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5, unused6, unused7, unused8);
}
/// @brief Dynamic wrapper for `DevCloseObjectQuery` (ord=258 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDevCloseObjectQuery = void(CBNT_WINAPI*)(void* hDevQuery);
[[nodiscard]] inline std::expected<TFnDevCloseObjectQuery, LoadError> ResolveDevCloseObjectQuery() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevCloseObjectQuery>(s_cache, ModuleName, "DevCloseObjectQuery");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDevCloseObjectQuery(void* hDevQuery) noexcept
{
    const auto fn = ResolveDevCloseObjectQuery();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hDevQuery);
    return {};
}
/// @brief Dynamic wrapper for `DevCreateObjectQuery` (ord=259 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=36B).
using TFnDevCreateObjectQuery = std::int32_t(CBNT_WINAPI*)(std::uint32_t objectType, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, void* pCallback, void* pContext, void* phDevQuery);
[[nodiscard]] inline std::expected<TFnDevCreateObjectQuery, LoadError> ResolveDevCreateObjectQuery() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevCreateObjectQuery>(s_cache, ModuleName, "DevCreateObjectQuery");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDevCreateObjectQuery(std::uint32_t objectType, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, void* pCallback, void* pContext, void* phDevQuery) noexcept
{
    const auto fn = ResolveDevCreateObjectQuery();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectType, queryFlags, cRequestedProperties, pRequestedProperties, cFilterExpressionCount, pFilter, pCallback, pContext, phDevQuery);
}
/// @brief Dynamic wrapper for `DevCreateObjectQueryEx` (ord=260 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=44B).
using TFnDevCreateObjectQueryEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t objectType, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, void* pCallback, void* pContext, void* phDevQuery);
[[nodiscard]] inline std::expected<TFnDevCreateObjectQueryEx, LoadError> ResolveDevCreateObjectQueryEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevCreateObjectQueryEx>(s_cache, ModuleName, "DevCreateObjectQueryEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDevCreateObjectQueryEx(std::uint32_t objectType, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, void* pCallback, void* pContext, void* phDevQuery) noexcept
{
    const auto fn = ResolveDevCreateObjectQueryEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectType, queryFlags, cRequestedProperties, pRequestedProperties, cFilterExpressionCount, pFilter, cExtendedParameterCount, pExtendedParameters, pCallback, pContext, phDevQuery);
}
/// @brief Dynamic wrapper for `DevCreateObjectQueryFromId` (ord=261 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnDevCreateObjectQueryFromId = std::int32_t(CBNT_WINAPI*)(std::uint32_t objectType, const wchar_t* pszObjectId, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, void* pCallback, void* pContext, void* phDevQuery);
[[nodiscard]] inline std::expected<TFnDevCreateObjectQueryFromId, LoadError> ResolveDevCreateObjectQueryFromId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevCreateObjectQueryFromId>(s_cache, ModuleName, "DevCreateObjectQueryFromId");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDevCreateObjectQueryFromId(std::uint32_t objectType, const wchar_t* pszObjectId, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, void* pCallback, void* pContext, void* phDevQuery) noexcept
{
    const auto fn = ResolveDevCreateObjectQueryFromId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectType, pszObjectId, queryFlags, cRequestedProperties, pRequestedProperties, cFilterExpressionCount, pFilter, pCallback, pContext, phDevQuery);
}
/// @brief Dynamic wrapper for `DevCreateObjectQueryFromIdEx` (ord=262 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=48B).
using TFnDevCreateObjectQueryFromIdEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t objectType, const wchar_t* pszObjectId, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, void* pCallback, void* pContext, void* phDevQuery);
[[nodiscard]] inline std::expected<TFnDevCreateObjectQueryFromIdEx, LoadError> ResolveDevCreateObjectQueryFromIdEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevCreateObjectQueryFromIdEx>(s_cache, ModuleName, "DevCreateObjectQueryFromIdEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDevCreateObjectQueryFromIdEx(std::uint32_t objectType, const wchar_t* pszObjectId, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, void* pCallback, void* pContext, void* phDevQuery) noexcept
{
    const auto fn = ResolveDevCreateObjectQueryFromIdEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectType, pszObjectId, queryFlags, cRequestedProperties, pRequestedProperties, cFilterExpressionCount, pFilter, cExtendedParameterCount, pExtendedParameters, pCallback, pContext, phDevQuery);
}
/// @brief Dynamic wrapper for `DevCreateObjectQueryFromIds` (ord=263 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnDevCreateObjectQueryFromIds = std::int32_t(CBNT_WINAPI*)(std::uint32_t objectType, const wchar_t* pszzObjectIds, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, void* pCallback, void* pContext, void* phDevQuery);
[[nodiscard]] inline std::expected<TFnDevCreateObjectQueryFromIds, LoadError> ResolveDevCreateObjectQueryFromIds() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevCreateObjectQueryFromIds>(s_cache, ModuleName, "DevCreateObjectQueryFromIds");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDevCreateObjectQueryFromIds(std::uint32_t objectType, const wchar_t* pszzObjectIds, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, void* pCallback, void* pContext, void* phDevQuery) noexcept
{
    const auto fn = ResolveDevCreateObjectQueryFromIds();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectType, pszzObjectIds, queryFlags, cRequestedProperties, pRequestedProperties, cFilterExpressionCount, pFilter, pCallback, pContext, phDevQuery);
}
/// @brief Dynamic wrapper for `DevCreateObjectQueryFromIdsEx` (ord=264 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=48B).
using TFnDevCreateObjectQueryFromIdsEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t objectType, const wchar_t* pszzObjectIds, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, void* pCallback, void* pContext, void* phDevQuery);
[[nodiscard]] inline std::expected<TFnDevCreateObjectQueryFromIdsEx, LoadError> ResolveDevCreateObjectQueryFromIdsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevCreateObjectQueryFromIdsEx>(s_cache, ModuleName, "DevCreateObjectQueryFromIdsEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDevCreateObjectQueryFromIdsEx(std::uint32_t objectType, const wchar_t* pszzObjectIds, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, void* pCallback, void* pContext, void* phDevQuery) noexcept
{
    const auto fn = ResolveDevCreateObjectQueryFromIdsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectType, pszzObjectIds, queryFlags, cRequestedProperties, pRequestedProperties, cFilterExpressionCount, pFilter, cExtendedParameterCount, pExtendedParameters, pCallback, pContext, phDevQuery);
}
/// @brief Dynamic wrapper for `DevFindProperty` (ord=265 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnDevFindProperty = const void*(CBNT_WINAPI*)(const void* pKey, std::uint32_t store, const wchar_t* pszLocaleName, std::uint32_t cProperties, const void* pProperties);
[[nodiscard]] inline std::expected<TFnDevFindProperty, LoadError> ResolveDevFindProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevFindProperty>(s_cache, ModuleName, "DevFindProperty");
}
[[nodiscard]] inline std::expected<const void*, LoadError> InvokeDevFindProperty(const void* pKey, std::uint32_t store, const wchar_t* pszLocaleName, std::uint32_t cProperties, const void* pProperties) noexcept
{
    const auto fn = ResolveDevFindProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pKey, store, pszLocaleName, cProperties, pProperties);
}
/// @brief Dynamic wrapper for `DevFreeObjectProperties` (ord=266 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDevFreeObjectProperties = void(CBNT_WINAPI*)(std::uint32_t cPropertyCount, const void* pProperties);
[[nodiscard]] inline std::expected<TFnDevFreeObjectProperties, LoadError> ResolveDevFreeObjectProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevFreeObjectProperties>(s_cache, ModuleName, "DevFreeObjectProperties");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDevFreeObjectProperties(std::uint32_t cPropertyCount, const void* pProperties) noexcept
{
    const auto fn = ResolveDevFreeObjectProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(cPropertyCount, pProperties);
    return {};
}
/// @brief Dynamic wrapper for `DevFreeObjects` (ord=267 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDevFreeObjects = void(CBNT_WINAPI*)(std::uint32_t cObjectCount, const void* pObjects);
[[nodiscard]] inline std::expected<TFnDevFreeObjects, LoadError> ResolveDevFreeObjects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevFreeObjects>(s_cache, ModuleName, "DevFreeObjects");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDevFreeObjects(std::uint32_t cObjectCount, const void* pObjects) noexcept
{
    const auto fn = ResolveDevFreeObjects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(cObjectCount, pObjects);
    return {};
}
/// @brief Dynamic wrapper for `DevGetObjectProperties` (ord=268 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnDevGetObjectProperties = std::int32_t(CBNT_WINAPI*)(std::uint32_t objectType, const wchar_t* pszObjectId, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t* pcPropertyCount, void** ppProperties);
[[nodiscard]] inline std::expected<TFnDevGetObjectProperties, LoadError> ResolveDevGetObjectProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevGetObjectProperties>(s_cache, ModuleName, "DevGetObjectProperties");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDevGetObjectProperties(std::uint32_t objectType, const wchar_t* pszObjectId, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t* pcPropertyCount, void** ppProperties) noexcept
{
    const auto fn = ResolveDevGetObjectProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectType, pszObjectId, queryFlags, cRequestedProperties, pRequestedProperties, pcPropertyCount, ppProperties);
}
/// @brief Dynamic wrapper for `DevGetObjectPropertiesEx` (ord=269 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=36B).
using TFnDevGetObjectPropertiesEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t objectType, const wchar_t* pszObjectId, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, std::uint32_t* pcPropertyCount, void** ppProperties);
[[nodiscard]] inline std::expected<TFnDevGetObjectPropertiesEx, LoadError> ResolveDevGetObjectPropertiesEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevGetObjectPropertiesEx>(s_cache, ModuleName, "DevGetObjectPropertiesEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDevGetObjectPropertiesEx(std::uint32_t objectType, const wchar_t* pszObjectId, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, std::uint32_t* pcPropertyCount, void** ppProperties) noexcept
{
    const auto fn = ResolveDevGetObjectPropertiesEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectType, pszObjectId, queryFlags, cRequestedProperties, pRequestedProperties, cExtendedParameterCount, pExtendedParameters, pcPropertyCount, ppProperties);
}
/// @brief Dynamic wrapper for `DevGetObjects` (ord=270 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnDevGetObjects = std::int32_t(CBNT_WINAPI*)(std::uint32_t objectType, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t* pcObjectCount, void** ppObjects);
[[nodiscard]] inline std::expected<TFnDevGetObjects, LoadError> ResolveDevGetObjects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevGetObjects>(s_cache, ModuleName, "DevGetObjects");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDevGetObjects(std::uint32_t objectType, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t* pcObjectCount, void** ppObjects) noexcept
{
    const auto fn = ResolveDevGetObjects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectType, queryFlags, cRequestedProperties, pRequestedProperties, cFilterExpressionCount, pFilter, pcObjectCount, ppObjects);
}
/// @brief Dynamic wrapper for `DevGetObjectsEx` (ord=271 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=40B).
using TFnDevGetObjectsEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t objectType, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, std::uint32_t* pcObjectCount, void** ppObjects);
[[nodiscard]] inline std::expected<TFnDevGetObjectsEx, LoadError> ResolveDevGetObjectsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevGetObjectsEx>(s_cache, ModuleName, "DevGetObjectsEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDevGetObjectsEx(std::uint32_t objectType, std::uint32_t queryFlags, std::uint32_t cRequestedProperties, const void* pRequestedProperties, std::uint32_t cFilterExpressionCount, const void* pFilter, std::uint32_t cExtendedParameterCount, const void* pExtendedParameters, std::uint32_t* pcObjectCount, void** ppObjects) noexcept
{
    const auto fn = ResolveDevGetObjectsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectType, queryFlags, cRequestedProperties, pRequestedProperties, cFilterExpressionCount, pFilter, cExtendedParameterCount, pExtendedParameters, pcObjectCount, ppObjects);
}
/// @brief DevQuery property setter + SysWOW64 ret 0x10 (16B stdcall). (ord=272 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnDevSetObjectProperties = std::int32_t(CBNT_WINAPI*)(std::uint32_t objectType, const wchar_t* objectId, std::uint32_t propertyCount, const void* properties);
[[nodiscard]] inline std::expected<TFnDevSetObjectProperties, LoadError> ResolveDevSetObjectProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDevSetObjectProperties>(s_cache, ModuleName, "DevSetObjectProperties");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDevSetObjectProperties(std::uint32_t objectType, const wchar_t* objectId, std::uint32_t propertyCount, const void* properties) noexcept
{
    const auto fn = ResolveDevSetObjectProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectType, objectId, propertyCount, properties);
}
/// @brief Dynamic wrapper for `SwDeviceClose` (ord=273 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSwDeviceClose = void(CBNT_WINAPI*)(void* hSwDevice);
[[nodiscard]] inline std::expected<TFnSwDeviceClose, LoadError> ResolveSwDeviceClose() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSwDeviceClose>(s_cache, ModuleName, "SwDeviceClose");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSwDeviceClose(void* hSwDevice) noexcept
{
    const auto fn = ResolveSwDeviceClose();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hSwDevice);
    return {};
}
/// @brief Dynamic wrapper for `SwDeviceCreate` (ord=274 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=32B).
using TFnSwDeviceCreate = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszEnumeratorName, const wchar_t* pszParentDeviceInstance, const void* pCreateInfo, std::uint32_t cPropertyCount, const void* pProperties, void* pCallback, void* pContext, void* phSwDevice);
[[nodiscard]] inline std::expected<TFnSwDeviceCreate, LoadError> ResolveSwDeviceCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSwDeviceCreate>(s_cache, ModuleName, "SwDeviceCreate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSwDeviceCreate(const wchar_t* pszEnumeratorName, const wchar_t* pszParentDeviceInstance, const void* pCreateInfo, std::uint32_t cPropertyCount, const void* pProperties, void* pCallback, void* pContext, void* phSwDevice) noexcept
{
    const auto fn = ResolveSwDeviceCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszEnumeratorName, pszParentDeviceInstance, pCreateInfo, cPropertyCount, pProperties, pCallback, pContext, phSwDevice);
}
/// @brief Dynamic wrapper for `SwDeviceGetAttributes` (ord=275 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSwDeviceGetAttributes = std::int32_t(CBNT_WINAPI*)(void** outPointer, void* context);
[[nodiscard]] inline std::expected<TFnSwDeviceGetAttributes, LoadError> ResolveSwDeviceGetAttributes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSwDeviceGetAttributes>(s_cache, ModuleName, "SwDeviceGetAttributes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSwDeviceGetAttributes(void** outPointer, void* context) noexcept
{
    const auto fn = ResolveSwDeviceGetAttributes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer, context);
}
/// @brief Dynamic wrapper for `SwDeviceGetLifetime` (ord=276 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSwDeviceGetLifetime = std::int32_t(CBNT_WINAPI*)(void* hSwDevice, void* pLifetime);
[[nodiscard]] inline std::expected<TFnSwDeviceGetLifetime, LoadError> ResolveSwDeviceGetLifetime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSwDeviceGetLifetime>(s_cache, ModuleName, "SwDeviceGetLifetime");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSwDeviceGetLifetime(void* hSwDevice, void* pLifetime) noexcept
{
    const auto fn = ResolveSwDeviceGetLifetime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSwDevice, pLifetime);
}
/// @brief Dynamic wrapper for `SwDeviceInterfacePropertySet` (ord=277 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnSwDeviceInterfacePropertySet = std::int32_t(CBNT_WINAPI*)(void* hSwDevice, const wchar_t* pszDeviceInterfaceId, std::uint32_t cPropertyCount, const void* pProperties);
[[nodiscard]] inline std::expected<TFnSwDeviceInterfacePropertySet, LoadError> ResolveSwDeviceInterfacePropertySet() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSwDeviceInterfacePropertySet>(s_cache, ModuleName, "SwDeviceInterfacePropertySet");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSwDeviceInterfacePropertySet(void* hSwDevice, const wchar_t* pszDeviceInterfaceId, std::uint32_t cPropertyCount, const void* pProperties) noexcept
{
    const auto fn = ResolveSwDeviceInterfacePropertySet();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSwDevice, pszDeviceInterfaceId, cPropertyCount, pProperties);
}
/// @brief Dynamic wrapper for `SwDeviceInterfaceRegister` (ord=278 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=28B).
using TFnSwDeviceInterfaceRegister = std::int32_t(CBNT_WINAPI*)(void* hSwDevice, const GUID* pInterfaceClassGuid, const wchar_t* pszReferenceString, std::uint32_t cPropertyCount, const void* pProperties, std::int32_t fEnabled, wchar_t** ppszDeviceInterfaceId);
[[nodiscard]] inline std::expected<TFnSwDeviceInterfaceRegister, LoadError> ResolveSwDeviceInterfaceRegister() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSwDeviceInterfaceRegister>(s_cache, ModuleName, "SwDeviceInterfaceRegister");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSwDeviceInterfaceRegister(void* hSwDevice, const GUID* pInterfaceClassGuid, const wchar_t* pszReferenceString, std::uint32_t cPropertyCount, const void* pProperties, std::int32_t fEnabled, wchar_t** ppszDeviceInterfaceId) noexcept
{
    const auto fn = ResolveSwDeviceInterfaceRegister();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSwDevice, pInterfaceClassGuid, pszReferenceString, cPropertyCount, pProperties, fEnabled, ppszDeviceInterfaceId);
}
/// @brief Dynamic wrapper for `SwDeviceInterfaceSetState` (ord=279 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSwDeviceInterfaceSetState = std::int32_t(CBNT_WINAPI*)(void* hSwDevice, const wchar_t* pszDeviceInterfaceId, std::int32_t fEnabled);
[[nodiscard]] inline std::expected<TFnSwDeviceInterfaceSetState, LoadError> ResolveSwDeviceInterfaceSetState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSwDeviceInterfaceSetState>(s_cache, ModuleName, "SwDeviceInterfaceSetState");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSwDeviceInterfaceSetState(void* hSwDevice, const wchar_t* pszDeviceInterfaceId, std::int32_t fEnabled) noexcept
{
    const auto fn = ResolveSwDeviceInterfaceSetState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSwDevice, pszDeviceInterfaceId, fEnabled);
}
/// @brief Dynamic wrapper for `SwDevicePropertySet` (ord=280 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnSwDevicePropertySet = std::int32_t(CBNT_WINAPI*)(void* hSwDevice, std::uint32_t cPropertyCount, const void* pProperties);
[[nodiscard]] inline std::expected<TFnSwDevicePropertySet, LoadError> ResolveSwDevicePropertySet() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSwDevicePropertySet>(s_cache, ModuleName, "SwDevicePropertySet");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSwDevicePropertySet(void* hSwDevice, std::uint32_t cPropertyCount, const void* pProperties) noexcept
{
    const auto fn = ResolveSwDevicePropertySet();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSwDevice, cPropertyCount, pProperties);
}
/// @brief Dynamic wrapper for `SwDeviceSetAttributes` (ord=281 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnSwDeviceSetAttributes = std::int32_t(CBNT_WINAPI*)(void** outPointer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSwDeviceSetAttributes, LoadError> ResolveSwDeviceSetAttributes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSwDeviceSetAttributes>(s_cache, ModuleName, "SwDeviceSetAttributes");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSwDeviceSetAttributes(void** outPointer, std::int32_t value) noexcept
{
    const auto fn = ResolveSwDeviceSetAttributes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer, value);
}
/// @brief Dynamic wrapper for `SwDeviceSetLifetime` (ord=282 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnSwDeviceSetLifetime = std::int32_t(CBNT_WINAPI*)(void* hSwDevice, std::uint32_t lifetime);
[[nodiscard]] inline std::expected<TFnSwDeviceSetLifetime, LoadError> ResolveSwDeviceSetLifetime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSwDeviceSetLifetime>(s_cache, ModuleName, "SwDeviceSetLifetime");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSwDeviceSetLifetime(void* hSwDevice, std::uint32_t lifetime) noexcept
{
    const auto fn = ResolveSwDeviceSetLifetime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSwDevice, lifetime);
}
/// @brief Dynamic wrapper for `SwMemFree` (ord=283 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnSwMemFree = void(CBNT_WINAPI*)(void* pMem);
[[nodiscard]] inline std::expected<TFnSwMemFree, LoadError> ResolveSwMemFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSwMemFree>(s_cache, ModuleName, "SwMemFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSwMemFree(void* pMem) noexcept
{
    const auto fn = ResolveSwMemFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pMem);
    return {};
}
} // namespace CbNt::Layers::CfgMgr32
// clang-format on
