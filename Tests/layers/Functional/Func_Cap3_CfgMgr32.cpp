/// @file Func_Cap3_CfgMgr32.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `cfgmgr32.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/CfgMgr32Exports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::CfgMgr32;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_CfgMgr32, Group_01)
{
    RaiiBank bank;
    // cfgmgr32!CMP_GetBlockedDriverInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_GetBlockedDriverInfo(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CMP_GetBlockedDriverInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_GetBlockedDriverInfo(bank.Scratch<std::uint8_t*>(0U), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x34ULL, false, 0x0U, "CMP_GetBlockedDriverInfo[calib_typed_alpha_cap256]");
    // cfgmgr32!CMP_GetServerSideDeviceInstallFlags
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_GetServerSideDeviceInstallFlags(bank.Scratch<std::uint32_t*>(0U), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x3ULL, false, 0x0U, "CMP_GetServerSideDeviceInstallFlags[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_GetServerSideDeviceInstallFlags(bank.Scratch<std::uint32_t*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "CMP_GetServerSideDeviceInstallFlags[invalid_handle_scratch]");
    // cfgmgr32!CMP_Get_Device_ID_List
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_Get_Device_ID_List(FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x3ULL, false, 0x0U, "CMP_Get_Device_ID_List[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_Get_Device_ID_List(bank.Scratch<wchar_t*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x1AULL, false, 0x0U, "CMP_Get_Device_ID_List[calib_typed_alpha_cap256]");
    // cfgmgr32!CMP_Get_Device_ID_List_Size
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_Get_Device_ID_List_Size(FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x3ULL, false, 0x0U, "CMP_Get_Device_ID_List_Size[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_Get_Device_ID_List_Size(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "CMP_Get_Device_ID_List_Size[calib_typed_alpha_cap256]");
    // cfgmgr32!CMP_Init_Detection
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_Init_Detection(FromBits<std::int32_t>(static_cast<std::uint64_t>('7'))), 0x1FULL, false, 0x0U, "CMP_Init_Detection[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_Init_Detection(FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x1FULL, false, 0x0U, "CMP_Init_Detection[calib_scalar_ch_a]");
    // cfgmgr32!CMP_RegisterServiceNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_RegisterServiceNotification(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "CMP_RegisterServiceNotification[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_RegisterServiceNotification(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "CMP_RegisterServiceNotification[alt_flags_invalid]");
    // cfgmgr32!CMP_Register_Notification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_Register_Notification(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void**>(0ULL)), 0x13ULL, false, 0x0U, "CMP_Register_Notification[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_Register_Notification(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(2U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void**>(4U)), 0x1FULL, false, 0x0U, "CMP_Register_Notification[invalid_handle_scratch]");
    // cfgmgr32!CMP_WaitNoPendingInstallEvents
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_WaitNoPendingInstallEvents(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CMP_WaitNoPendingInstallEvents[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_WaitNoPendingInstallEvents(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "CMP_WaitNoPendingInstallEvents[null_ptr_flag1]");
    // cfgmgr32!CMP_WaitServicesAvailable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_WaitServicesAvailable(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7'))), 0x3ULL, false, 0x0U, "CMP_WaitServicesAvailable[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCMP_WaitServicesAvailable(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A'))), 0x3ULL, false, 0x0U, "CMP_WaitServicesAvailable[calib_scalar_ch_a]");
    // cfgmgr32!CM_Add_Driver_PackageW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_Driver_PackageW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint16_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Add_Driver_PackageW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_Driver_PackageW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint16_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint64_t>(0ULL), bank.Scratch<wchar_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<std::uint32_t*>(7U), FromBits<std::uint32_t>(0ULL)), 0x1AULL, false, 0x0U, "CM_Add_Driver_PackageW[invalid_handle_scratch]");
    // cfgmgr32!CM_Add_Driver_Package_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_Driver_Package_ExW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint16_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Add_Driver_Package_ExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_Driver_Package_ExW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint16_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint64_t>(0ULL), bank.Scratch<wchar_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<std::uint32_t*>(7U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(9U)), 0x3ULL, false, 0x0U, "CM_Add_Driver_Package_ExW[invalid_handle_scratch]");
    // cfgmgr32!CM_Add_Empty_Log_Conf
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_Empty_Log_Conf(bank.Scratch<std::uintptr_t*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Add_Empty_Log_Conf[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_Empty_Log_Conf(bank.SizedStruct<std::uintptr_t*>(0U, 32U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Add_Empty_Log_Conf[calib_typed_sized32]");
    // cfgmgr32!CM_Add_Empty_Log_Conf_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_Empty_Log_Conf_Ex(bank.Scratch<std::uintptr_t*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Add_Empty_Log_Conf_Ex[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_Empty_Log_Conf_Ex(bank.SizedStruct<std::uintptr_t*>(0U, 32U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(4U, 32U)), 0x3ULL, false, 0x0U, "CM_Add_Empty_Log_Conf_Ex[calib_typed_sized32]");
    // cfgmgr32!CM_Add_IDA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_IDA(InvalidHandle<std::uint32_t>(), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Add_IDA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_IDA(InvalidHandle<std::uint32_t>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Add_IDA[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Add_IDW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_IDW(InvalidHandle<std::uint32_t>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Add_IDW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_IDW(InvalidHandle<std::uint32_t>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Add_IDW[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Add_ID_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_ID_ExA(InvalidHandle<std::uint32_t>(), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Add_ID_ExA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_ID_ExA(InvalidHandle<std::uint32_t>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Add_ID_ExA[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Add_ID_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_ID_ExW(InvalidHandle<std::uint32_t>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Add_ID_ExW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_ID_ExW(InvalidHandle<std::uint32_t>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Add_ID_ExW[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Add_Res_Des
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_Res_Des(bank.Scratch<std::uintptr_t*>(0U), FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x7ULL, false, 0x0U, "CM_Add_Res_Des[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_Res_Des(bank.Scratch<std::uintptr_t*>(0U), FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0x7ULL, false, 0x0U, "CM_Add_Res_Des[calib_typed_scratch]");
    // cfgmgr32!CM_Add_Res_Des_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_Res_Des_Ex(bank.Scratch<std::uintptr_t*>(0U), FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Add_Res_Des_Ex[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Add_Res_Des_Ex(bank.Scratch<std::uintptr_t*>(0U), FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Add_Res_Des_Ex[calib_typed_scratch]");
    // cfgmgr32!CM_Connect_MachineA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Connect_MachineA(FromBits<const char*>(0ULL), FromBits<void**>(0ULL)), 0x3ULL, false, 0x0U, "CM_Connect_MachineA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Connect_MachineA(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<void**>(1U)), 0x34ULL, false, 0xCBU, "CM_Connect_MachineA[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Connect_MachineW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Connect_MachineW(FromPtr<const wchar_t*>(kSampleWide), FromBits<void**>(0ULL)), 0x3ULL, false, 0x0U, "CM_Connect_MachineW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Connect_MachineW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void**>(1U)), 0x0ULL, false, 0x0U, "CM_Connect_MachineW[invalid_handle_scratch]");
    // cfgmgr32!CM_Create_DevNodeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Create_DevNodeA(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x1EULL, false, 0x0U, "CM_Create_DevNodeA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Create_DevNodeA(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Create_DevNodeA[invalid_handle_scratch]");
    // cfgmgr32!CM_Create_DevNodeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Create_DevNodeW(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x1EULL, false, 0x0U, "CM_Create_DevNodeW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Create_DevNodeW(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Create_DevNodeW[invalid_handle_scratch]");
    // cfgmgr32!CM_Create_DevNode_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Create_DevNode_ExA(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Create_DevNode_ExA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Create_DevNode_ExA(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Create_DevNode_ExA[invalid_handle_scratch]");
    // cfgmgr32!CM_Create_DevNode_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Create_DevNode_ExW(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Create_DevNode_ExW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Create_DevNode_ExW(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Create_DevNode_ExW[invalid_handle_scratch]");
}

TEST(Func_Cap3_CfgMgr32, Group_02)
{
    RaiiBank bank;
    // cfgmgr32!CM_Delete_Class_Key
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Class_Key(FromBits<GUID*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Class_Key[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Class_Key(FromBits<GUID*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Class_Key[null_ptr_flag1]");
    // cfgmgr32!CM_Delete_Class_Key_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Class_Key_Ex(FromBits<GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Class_Key_Ex[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Class_Key_Ex(FromBits<GUID*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Class_Key_Ex[null_ptr_flag1]");
    // cfgmgr32!CM_Delete_DevNode_Key
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_DevNode_Key(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Delete_DevNode_Key[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_DevNode_Key(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x5ULL, false, 0x0U, "CM_Delete_DevNode_Key[null_ptr_flag1]");
    // cfgmgr32!CM_Delete_DevNode_Key_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_DevNode_Key_Ex(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Delete_DevNode_Key_Ex[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_DevNode_Key_Ex(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Delete_DevNode_Key_Ex[null_ptr_flag1]");
    // cfgmgr32!CM_Delete_Device_Interface_KeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Device_Interface_KeyA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Device_Interface_KeyA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Device_Interface_KeyA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Device_Interface_KeyA[null_ptr_flag1]");
    // cfgmgr32!CM_Delete_Device_Interface_KeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Device_Interface_KeyW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Device_Interface_KeyW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Device_Interface_KeyW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Device_Interface_KeyW[null_ptr_flag1]");
    // cfgmgr32!CM_Delete_Device_Interface_Key_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Device_Interface_Key_ExA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Device_Interface_Key_ExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Device_Interface_Key_ExA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Device_Interface_Key_ExA[null_ptr_flag1]");
    // cfgmgr32!CM_Delete_Device_Interface_Key_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Device_Interface_Key_ExW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Device_Interface_Key_ExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Device_Interface_Key_ExW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Device_Interface_Key_ExW[null_ptr_flag1]");
    // cfgmgr32!CM_Delete_Driver_PackageW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Driver_PackageW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Driver_PackageW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Driver_PackageW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Driver_PackageW[null_ptr_flag1]");
    // cfgmgr32!CM_Delete_Driver_Package_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Driver_Package_ExW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Driver_Package_ExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Driver_Package_ExW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Delete_Driver_Package_ExW[null_ptr_flag1]");
    // cfgmgr32!CM_Delete_PowerScheme
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_PowerScheme(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(1ULL)), 0x34ULL, false, 0x0U, "CM_Delete_PowerScheme[calib_scalar_ch_a]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_PowerScheme(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x34ULL, false, 0x0U, "CM_Delete_PowerScheme[calib_typed_scratch]");
    // cfgmgr32!CM_Delete_Range
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Range(FromBits<std::uint64_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint64_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x11ULL, false, 0x0U, "CM_Delete_Range[calib_scalar_ch_a]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Delete_Range(FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(kScratchBytes), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x11ULL, false, 0x0U, "CM_Delete_Range[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Detect_Resource_Conflict
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Detect_Resource_Conflict(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(4U), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Detect_Resource_Conflict[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Detect_Resource_Conflict(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Detect_Resource_Conflict[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Detect_Resource_Conflict_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Detect_Resource_Conflict_Ex(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Detect_Resource_Conflict_Ex[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Detect_Resource_Conflict_Ex(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Detect_Resource_Conflict_Ex[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Disable_DevNode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Disable_DevNode(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(1ULL)), 0x5ULL, false, 0x0U, "CM_Disable_DevNode[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Disable_DevNode(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x4ULL, false, 0x0U, "CM_Disable_DevNode[alt_flags_invalid]");
    // cfgmgr32!CM_Disable_DevNode_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Disable_DevNode_Ex(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0x3ULL, false, 0x0U, "CM_Disable_DevNode_Ex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Disable_DevNode_Ex(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x3ULL, false, 0x0U, "CM_Disable_DevNode_Ex[invalid_handle_scratch]");
    // cfgmgr32!CM_Dup_Range_List
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Dup_Range_List(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x11ULL, false, 0x0U, "CM_Dup_Range_List[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Dup_Range_List(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x11ULL, false, 0x0U, "CM_Dup_Range_List[calib_null_zero]");
    // cfgmgr32!CM_Duplicate_PowerScheme
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Duplicate_PowerScheme(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x34ULL, false, 0x0U, "CM_Duplicate_PowerScheme[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Duplicate_PowerScheme(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x34ULL, false, 0x0U, "CM_Duplicate_PowerScheme[calib_null_zero]");
    // cfgmgr32!CM_Enable_DevNode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enable_DevNode(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x4ULL, false, 0x0U, "CM_Enable_DevNode[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enable_DevNode(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x4ULL, false, 0x0U, "CM_Enable_DevNode[alt_flags_invalid]");
    // cfgmgr32!CM_Enable_DevNode_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enable_DevNode_Ex(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0x3ULL, false, 0x0U, "CM_Enable_DevNode_Ex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enable_DevNode_Ex(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x3ULL, false, 0x0U, "CM_Enable_DevNode_Ex[invalid_handle_scratch]");
    // cfgmgr32!CM_Enumerate_Classes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enumerate_Classes(FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t>(0ULL)), 0x13ULL, false, 0x0U, "CM_Enumerate_Classes[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enumerate_Classes(FromBits<std::uint32_t>(0ULL), FromBits<GUID*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Enumerate_Classes[null_zero]");
    // cfgmgr32!CM_Enumerate_Classes_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enumerate_Classes_Ex(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Enumerate_Classes_Ex[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enumerate_Classes_Ex(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U)), 0x3ULL, false, 0x0U, "CM_Enumerate_Classes_Ex[calib_typed_sized32]");
    // cfgmgr32!CM_Enumerate_EnumeratorsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enumerate_EnumeratorsA(FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Enumerate_EnumeratorsA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enumerate_EnumeratorsA(FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x25ULL, false, 0x0U, "CM_Enumerate_EnumeratorsA[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Enumerate_EnumeratorsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enumerate_EnumeratorsW(FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Enumerate_EnumeratorsW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enumerate_EnumeratorsW(FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x25ULL, false, 0x0U, "CM_Enumerate_EnumeratorsW[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Enumerate_Enumerators_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enumerate_Enumerators_ExA(FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Enumerate_Enumerators_ExA[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enumerate_Enumerators_ExA(FromBits<std::uint32_t>(16ULL), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Enumerate_Enumerators_ExA[calib_typed_scratch]");
}

TEST(Func_Cap3_CfgMgr32, Group_03)
{
    RaiiBank bank;
    // cfgmgr32!CM_Enumerate_Enumerators_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enumerate_Enumerators_ExW(FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Enumerate_Enumerators_ExW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Enumerate_Enumerators_ExW(FromBits<std::uint32_t>(16ULL), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Enumerate_Enumerators_ExW[calib_typed_scratch]");
    // cfgmgr32!CM_Export_Pnp_StateW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Export_Pnp_StateW(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x13ULL, false, 0x0U, "CM_Export_Pnp_StateW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Export_Pnp_StateW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x13ULL, false, 0x0U, "CM_Export_Pnp_StateW[invalid_handle_scratch]");
    // cfgmgr32!CM_Find_Range
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Find_Range(FromBits<std::uint64_t*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x11ULL, false, 0x0U, "CM_Find_Range[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Find_Range(bank.Scratch<std::uint64_t*>(0U), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(kScratchBytes), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x11ULL, false, 0x0U, "CM_Find_Range[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_First_Range
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_First_Range(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint64_t*>(1U), bank.Scratch<std::uint64_t*>(2U), bank.Scratch<std::uintptr_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x11ULL, false, 0x0U, "CM_First_Range[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_First_Range(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x11ULL, false, 0x0U, "CM_First_Range[calib_null_zero]");
    // cfgmgr32!CM_Free_Log_Conf
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Free_Log_Conf(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x7ULL, false, 0x0U, "CM_Free_Log_Conf[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Free_Log_Conf(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x7ULL, false, 0x0U, "CM_Free_Log_Conf[calib_scalar_one]");
    // cfgmgr32!CM_Free_Log_Conf_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Free_Log_Conf_Ex(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x7ULL, false, 0x0U, "CM_Free_Log_Conf_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Free_Log_Conf_Ex(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x7ULL, false, 0x0U, "CM_Free_Log_Conf_Ex[null_ptr_flag1]");
    // cfgmgr32!CM_Free_Res_Des
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Free_Res_Des(FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "CM_Free_Res_Des[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Free_Res_Des(FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x6ULL, false, 0x0U, "CM_Free_Res_Des[null_ptr_flag1]");
    // cfgmgr32!CM_Free_Res_Des_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Free_Res_Des_Ex(FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x6ULL, false, 0x0U, "CM_Free_Res_Des_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Free_Res_Des_Ex(FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x6ULL, false, 0x0U, "CM_Free_Res_Des_Ex[null_ptr_flag1]");
    // cfgmgr32!CM_Free_Res_Des_Handle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Free_Res_Des_Handle(FromBits<std::uintptr_t>(0ULL)), 0x6ULL, false, 0x0U, "CM_Free_Res_Des_Handle[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Free_Res_Des_Handle(FromBits<std::uintptr_t>(1ULL)), 0x6ULL, false, 0x0U, "CM_Free_Res_Des_Handle[calib_scalar_one]");
    // cfgmgr32!CM_Free_Resource_Conflict_Handle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Free_Resource_Conflict_Handle(FromBits<std::uintptr_t>(0ULL)), 0x39ULL, false, 0x0U, "CM_Free_Resource_Conflict_Handle[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Free_Resource_Conflict_Handle(FromBits<std::uintptr_t>(1ULL)), 0x13ULL, false, 0x0U, "CM_Free_Resource_Conflict_Handle[calib_scalar_one]");
    // cfgmgr32!CM_Get_Child
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Child(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x4ULL, false, 0x0U, "CM_Get_Child[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Child(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_Child[calib_null_zero]");
    // cfgmgr32!CM_Get_Child_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Child_Ex(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Get_Child_Ex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Child_Ex(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_Child_Ex[calib_null_zero]");
    // cfgmgr32!CM_Get_Class_Key_NameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Key_NameA(FromBits<GUID*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Class_Key_NameA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Key_NameA(InvalidGuidPtr<GUID*>(), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CM_Get_Class_Key_NameA[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Class_Key_NameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Key_NameW(FromBits<GUID*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Class_Key_NameW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Key_NameW(InvalidGuidPtr<GUID*>(), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CM_Get_Class_Key_NameW[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Class_Key_Name_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Key_Name_ExA(FromBits<GUID*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Class_Key_Name_ExA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Key_Name_ExA(InvalidGuidPtr<GUID*>(), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "CM_Get_Class_Key_Name_ExA[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Class_Key_Name_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Key_Name_ExW(FromBits<GUID*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Class_Key_Name_ExW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Key_Name_ExW(InvalidGuidPtr<GUID*>(), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "CM_Get_Class_Key_Name_ExW[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Class_NameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_NameA(FromBits<GUID*>(0ULL), FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Class_NameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_NameA(bank.Scratch<GUID*>(0U), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x2EULL, false, 0x0U, "CM_Get_Class_NameA[invalid_handle_scratch]");
    // cfgmgr32!CM_Get_Class_NameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_NameW(FromBits<GUID*>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Class_NameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_NameW(bank.Scratch<GUID*>(0U), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x2EULL, false, 0x0U, "CM_Get_Class_NameW[invalid_handle_scratch]");
    // cfgmgr32!CM_Get_Class_Name_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Name_ExA(FromBits<GUID*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Class_Name_ExA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Name_ExA(InvalidGuidPtr<GUID*>(), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Get_Class_Name_ExA[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Class_Name_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Name_ExW(FromBits<GUID*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Class_Name_ExW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Name_ExW(InvalidGuidPtr<GUID*>(), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Get_Class_Name_ExW[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Class_PropertyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_PropertyW(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Class_PropertyW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_PropertyW(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint8_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x2EULL, false, 0x0U, "CM_Get_Class_PropertyW[invalid_handle_scratch]");
    // cfgmgr32!CM_Get_Class_Property_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Property_ExW(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Class_Property_ExW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Property_ExW(InvalidGuidPtr<const void*>(), bank.Scratch<const void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint8_t*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Get_Class_Property_ExW[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Class_Property_Keys
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Property_Keys(FromBits<const void*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Class_Property_Keys[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Property_Keys(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x2EULL, false, 0x0U, "CM_Get_Class_Property_Keys[invalid_handle_scratch]");
    // cfgmgr32!CM_Get_Class_Registry_PropertyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Registry_PropertyA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Class_Registry_PropertyA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Registry_PropertyA(InvalidGuidPtr<void*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x35ULL, false, 0x0U, "CM_Get_Class_Registry_PropertyA[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Class_Registry_PropertyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Registry_PropertyW(FromBits<GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Class_Registry_PropertyW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Class_Registry_PropertyW(InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Get_Class_Registry_PropertyW[calib_scratch_cap_256]");
}

TEST(Func_Cap3_CfgMgr32, Group_04)
{
    RaiiBank bank;
    // cfgmgr32!CM_Get_Depth_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Depth_Ex(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Get_Depth_Ex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Depth_Ex(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_Depth_Ex[calib_null_zero]");
    // cfgmgr32!CM_Get_DevNode_Custom_PropertyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Custom_PropertyA(InvalidHandle<std::uint32_t>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_DevNode_Custom_PropertyA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Custom_PropertyA(InvalidHandle<std::uint32_t>(), FromBits<const char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_DevNode_Custom_PropertyA[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Get_DevNode_Custom_PropertyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Custom_PropertyW(InvalidHandle<std::uint32_t>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_DevNode_Custom_PropertyW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Custom_PropertyW(InvalidHandle<std::uint32_t>(), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_DevNode_Custom_PropertyW[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Get_DevNode_Custom_Property_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Custom_Property_ExA(InvalidHandle<std::uint32_t>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Get_DevNode_Custom_Property_ExA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Custom_Property_ExA(InvalidHandle<std::uint32_t>(), FromBits<const char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_DevNode_Custom_Property_ExA[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Get_DevNode_Custom_Property_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Custom_Property_ExW(InvalidHandle<std::uint32_t>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Get_DevNode_Custom_Property_ExW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Custom_Property_ExW(InvalidHandle<std::uint32_t>(), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_DevNode_Custom_Property_ExW[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Get_DevNode_Property_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Property_ExW(InvalidHandle<std::uint32_t>(), bank.Scratch<const void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint8_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Get_DevNode_Property_ExW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Property_ExW(InvalidHandle<std::uint32_t>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_DevNode_Property_ExW[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Get_DevNode_Registry_PropertyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Registry_PropertyA(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x35ULL, false, 0x0U, "CM_Get_DevNode_Registry_PropertyA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Registry_PropertyA(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_DevNode_Registry_PropertyA[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Get_DevNode_Registry_PropertyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Registry_PropertyW(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x35ULL, false, 0x0U, "CM_Get_DevNode_Registry_PropertyW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Registry_PropertyW(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_DevNode_Registry_PropertyW[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Get_DevNode_Registry_Property_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Registry_Property_ExA(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x35ULL, false, 0x0U, "CM_Get_DevNode_Registry_Property_ExA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Registry_Property_ExA(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_DevNode_Registry_Property_ExA[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Get_DevNode_Registry_Property_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Registry_Property_ExW(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Get_DevNode_Registry_Property_ExW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Registry_Property_ExW(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_DevNode_Registry_Property_ExW[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Get_DevNode_Status
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Status(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_DevNode_Status[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Status(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_DevNode_Status[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_DevNode_Status_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Status_Ex(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_DevNode_Status_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_DevNode_Status_Ex(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Get_DevNode_Status_Ex[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_Device_IDA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_IDA(InvalidHandle<std::uint32_t>(), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_IDA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_IDA(InvalidHandle<std::uint32_t>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_IDA[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Get_Device_ID_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_ExA(InvalidHandle<std::uint32_t>(), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_ExA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_ExA(InvalidHandle<std::uint32_t>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_ExA[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Get_Device_ID_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_ExW(InvalidHandle<std::uint32_t>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_ExW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_ExW(InvalidHandle<std::uint32_t>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_ExW[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Get_Device_ID_ListA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_ListA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_ListA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_ListA(FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_ListA[calib_null_zero]");
    // cfgmgr32!CM_Get_Device_ID_List_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_List_ExA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_List_ExA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_List_ExA(FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_List_ExA[calib_null_zero]");
    // cfgmgr32!CM_Get_Device_ID_List_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_List_ExW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_List_ExW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_List_ExW(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_List_ExW[calib_null_zero]");
    // cfgmgr32!CM_Get_Device_ID_List_SizeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_List_SizeA(bank.OutLen<std::uint32_t*>(0U, 0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CM_Get_Device_ID_List_SizeA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_List_SizeA(FromBits<std::uint32_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_List_SizeA[calib_null_zero]");
    // cfgmgr32!CM_Get_Device_ID_List_Size_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_List_Size_ExA(bank.OutLen<std::uint32_t*>(0U, 0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_List_Size_ExA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_List_Size_ExA(FromBits<std::uint32_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_List_Size_ExA[calib_null_zero]");
    // cfgmgr32!CM_Get_Device_ID_List_Size_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_List_Size_ExW(bank.OutLen<std::uint32_t*>(0U, 0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_List_Size_ExW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_List_Size_ExW(FromBits<std::uint32_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_List_Size_ExW[calib_null_zero]");
    // cfgmgr32!CM_Get_Device_ID_Size
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_Size(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_Device_ID_Size[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_Size(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_Device_ID_Size[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Device_ID_Size_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_Size_Ex(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_Device_ID_Size_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_ID_Size_Ex(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Get_Device_ID_Size_Ex[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Device_Interface_AliasA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_AliasA(FromPtr<const char*>(kEmptyAnsi), InvalidGuidPtr<GUID*>(), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x1FULL, false, 0x0U, "CM_Get_Device_Interface_AliasA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_AliasA(FromBits<const char*>(0ULL), FromBits<GUID*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_AliasA[calib_null_zero]");
    // cfgmgr32!CM_Get_Device_Interface_AliasW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_AliasW(FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<GUID*>(), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x1FULL, false, 0x0U, "CM_Get_Device_Interface_AliasW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_AliasW(FromBits<const wchar_t*>(0ULL), FromBits<GUID*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_AliasW[calib_null_zero]");
}

TEST(Func_Cap3_CfgMgr32, Group_05)
{
    RaiiBank bank;
    // cfgmgr32!CM_Get_Device_Interface_Alias_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_Alias_ExA(FromPtr<const char*>(kEmptyAnsi), InvalidGuidPtr<GUID*>(), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_Alias_ExA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_Alias_ExA(FromBits<const char*>(0ULL), FromBits<GUID*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_Alias_ExA[calib_null_zero]");
    // cfgmgr32!CM_Get_Device_Interface_Alias_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_Alias_ExW(FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<GUID*>(), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_Alias_ExW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_Alias_ExW(FromBits<const wchar_t*>(0ULL), FromBits<GUID*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_Alias_ExW[calib_null_zero]");
    // cfgmgr32!CM_Get_Device_Interface_ListA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_ListA(FromBits<GUID*>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_ListA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_ListA(InvalidGuidPtr<GUID*>(), bank.Scratch<char*>(1U), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CM_Get_Device_Interface_ListA[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Device_Interface_ListW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_ListW(FromBits<GUID*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_ListW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_ListW(InvalidGuidPtr<GUID*>(), bank.Scratch<wchar_t*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CM_Get_Device_Interface_ListW[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Device_Interface_List_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_List_ExA(FromBits<GUID*>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_List_ExA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_List_ExA(InvalidGuidPtr<GUID*>(), bank.Scratch<char*>(1U), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_List_ExA[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Device_Interface_List_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_List_ExW(FromBits<GUID*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_List_ExW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_List_ExW(InvalidGuidPtr<GUID*>(), bank.Scratch<wchar_t*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_List_ExW[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Device_Interface_List_SizeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_List_SizeA(FromBits<std::uint32_t*>(0ULL), FromBits<GUID*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_List_SizeA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_List_SizeA(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), InvalidGuidPtr<GUID*>(), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CM_Get_Device_Interface_List_SizeA[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Device_Interface_List_SizeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_List_SizeW(FromBits<std::uint32_t*>(0ULL), FromBits<GUID*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_List_SizeW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_List_SizeW(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), InvalidGuidPtr<GUID*>(), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CM_Get_Device_Interface_List_SizeW[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Device_Interface_List_Size_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_List_Size_ExA(FromBits<std::uint32_t*>(0ULL), FromBits<GUID*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_List_Size_ExA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_List_Size_ExA(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), InvalidGuidPtr<GUID*>(), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_List_Size_ExA[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Device_Interface_List_Size_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_List_Size_ExW(FromBits<std::uint32_t*>(0ULL), FromBits<GUID*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_List_Size_ExW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_List_Size_ExW(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), InvalidGuidPtr<GUID*>(), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_List_Size_ExW[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Device_Interface_PropertyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_PropertyW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint8_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x37ULL, false, 0x0U, "CM_Get_Device_Interface_PropertyW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_PropertyW(FromBits<const wchar_t*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_PropertyW[calib_null_zero]");
    // cfgmgr32!CM_Get_Device_Interface_Property_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_Property_ExW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint8_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_Property_ExW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_Property_ExW(FromBits<const wchar_t*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_Property_ExW[calib_null_zero]");
    // cfgmgr32!CM_Get_Device_Interface_Property_Keys_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_Property_Keys_ExW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_Property_Keys_ExW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Device_Interface_Property_Keys_ExW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Device_Interface_Property_Keys_ExW[calib_null_zero]");
    // cfgmgr32!CM_Get_First_Log_Conf_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_First_Log_Conf_Ex(bank.Scratch<PLOG_CONF>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<HMACHINE>(3U)), 0x3ULL, false, 0x0U, "CM_Get_First_Log_Conf_Ex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_First_Log_Conf_Ex(FromBits<PLOG_CONF>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HMACHINE>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_First_Log_Conf_Ex[calib_null_zero]");
    // cfgmgr32!CM_Get_Global_State
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Global_State(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Global_State[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Global_State(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CM_Get_Global_State[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_Global_State_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Global_State_Ex(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Global_State_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Global_State_Ex(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x3ULL, false, 0x0U, "CM_Get_Global_State_Ex[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_HW_Prof_FlagsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_HW_Prof_FlagsA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(2U), FromBits<std::uint32_t>(1ULL)), 0x4ULL, false, 0x0U, "CM_Get_HW_Prof_FlagsA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_HW_Prof_FlagsA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_HW_Prof_FlagsA[calib_null_zero]");
    // cfgmgr32!CM_Get_HW_Prof_FlagsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_HW_Prof_FlagsW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(2U), FromBits<std::uint32_t>(1ULL)), 0x4ULL, false, 0x0U, "CM_Get_HW_Prof_FlagsW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_HW_Prof_FlagsW(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_HW_Prof_FlagsW[calib_null_zero]");
    // cfgmgr32!CM_Get_HW_Prof_Flags_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_HW_Prof_Flags_ExA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(2U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Get_HW_Prof_Flags_ExA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_HW_Prof_Flags_ExA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_HW_Prof_Flags_ExA[calib_null_zero]");
    // cfgmgr32!CM_Get_HW_Prof_Flags_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_HW_Prof_Flags_ExW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(2U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Get_HW_Prof_Flags_ExW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_HW_Prof_Flags_ExW(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_HW_Prof_Flags_ExW[calib_null_zero]");
    // cfgmgr32!CM_Get_Hardware_Profile_InfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Hardware_Profile_InfoA(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Hardware_Profile_InfoA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Hardware_Profile_InfoA(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CM_Get_Hardware_Profile_InfoA[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_Hardware_Profile_InfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Hardware_Profile_InfoW(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Hardware_Profile_InfoW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Hardware_Profile_InfoW(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CM_Get_Hardware_Profile_InfoW[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_Hardware_Profile_Info_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Hardware_Profile_Info_ExA(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Hardware_Profile_Info_ExA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Hardware_Profile_Info_ExA(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Get_Hardware_Profile_Info_ExA[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_Hardware_Profile_Info_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Hardware_Profile_Info_ExW(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Hardware_Profile_Info_ExW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Hardware_Profile_Info_ExW(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Get_Hardware_Profile_Info_ExW[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_Log_Conf_Priority
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Log_Conf_Priority(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Log_Conf_Priority[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Log_Conf_Priority(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x7ULL, false, 0x0U, "CM_Get_Log_Conf_Priority[calib_scratch_zero_len]");
}

TEST(Func_Cap3_CfgMgr32, Group_06)
{
    RaiiBank bank;
    // cfgmgr32!CM_Get_Log_Conf_Priority_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Log_Conf_Priority_Ex(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Log_Conf_Priority_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Log_Conf_Priority_Ex(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Get_Log_Conf_Priority_Ex[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_Next_Log_Conf
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Next_Log_Conf(FromBits<PLOG_CONF>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x7ULL, false, 0x0U, "CM_Get_Next_Log_Conf[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Next_Log_Conf(bank.Scratch<PLOG_CONF>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x7ULL, false, 0x0U, "CM_Get_Next_Log_Conf[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_Next_Log_Conf_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Next_Log_Conf_Ex(FromBits<PLOG_CONF>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HMACHINE>(0ULL)), 0x7ULL, false, 0x0U, "CM_Get_Next_Log_Conf_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Next_Log_Conf_Ex(bank.Scratch<PLOG_CONF>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HMACHINE>(3U)), 0x3ULL, false, 0x0U, "CM_Get_Next_Log_Conf_Ex[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_Next_Res_Des
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Next_Res_Des(FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Next_Res_Des[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Next_Res_Des(bank.Scratch<std::uintptr_t*>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "CM_Get_Next_Res_Des[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_Next_Res_Des_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Next_Res_Des_Ex(FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Next_Res_Des_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Next_Res_Des_Ex(bank.Scratch<std::uintptr_t*>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Get_Next_Res_Des_Ex[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_Parent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Parent(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x4ULL, false, 0x0U, "CM_Get_Parent[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Parent(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_Parent[calib_null_zero]");
    // cfgmgr32!CM_Get_Parent_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Parent_Ex(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Get_Parent_Ex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Parent_Ex(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_Parent_Ex[calib_null_zero]");
    // cfgmgr32!CM_Get_Res_Des_Data
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Res_Des_Data(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "CM_Get_Res_Des_Data[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Res_Des_Data(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "CM_Get_Res_Des_Data[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Res_Des_Data_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Res_Des_Data_Ex(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x6ULL, false, 0x0U, "CM_Get_Res_Des_Data_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Res_Des_Data_Ex(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Get_Res_Des_Data_Ex[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Res_Des_Data_Size
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Res_Des_Data_Size(FromBits<std::uint32_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "CM_Get_Res_Des_Data_Size[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Res_Des_Data_Size(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "CM_Get_Res_Des_Data_Size[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Res_Des_Data_Size_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Res_Des_Data_Size_Ex(FromBits<std::uint32_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x6ULL, false, 0x0U, "CM_Get_Res_Des_Data_Size_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Res_Des_Data_Size_Ex(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Get_Res_Des_Data_Size_Ex[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Resource_Conflict_Count
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Resource_Conflict_Count(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x39ULL, false, 0x0U, "CM_Get_Resource_Conflict_Count[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Resource_Conflict_Count(FromBits<std::uintptr_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, kScratchBytes)), 0x39ULL, false, 0x0U, "CM_Get_Resource_Conflict_Count[calib_scratch_cap_256]");
    // cfgmgr32!CM_Get_Resource_Conflict_DetailsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Resource_Conflict_DetailsA(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Get_Resource_Conflict_DetailsA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Resource_Conflict_DetailsA(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U)), 0x3BULL, false, 0x0U, "CM_Get_Resource_Conflict_DetailsA[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_Resource_Conflict_DetailsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Resource_Conflict_DetailsW(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x39ULL, false, 0x0U, "CM_Get_Resource_Conflict_DetailsW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Resource_Conflict_DetailsW(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U)), 0x39ULL, false, 0x0U, "CM_Get_Resource_Conflict_DetailsW[calib_scratch_zero_len]");
    // cfgmgr32!CM_Get_Sibling
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Sibling(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x4ULL, false, 0x0U, "CM_Get_Sibling[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Sibling(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_Sibling[calib_null_zero]");
    // cfgmgr32!CM_Get_Sibling_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Sibling_Ex(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Get_Sibling_Ex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Sibling_Ex(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Get_Sibling_Ex[calib_null_zero]");
    // cfgmgr32!CM_Get_Version_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Version_Ex(FromBits<void*>(1ULL)), 0x0ULL, false, 0x0U, "CM_Get_Version_Ex[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Get_Version_Ex(FromBits<void*>(0ULL)), 0x400ULL, false, 0x0U, "CM_Get_Version_Ex[calib_null_zero]");
    // cfgmgr32!CM_Import_PowerScheme
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Import_PowerScheme(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x34ULL, false, 0x0U, "CM_Import_PowerScheme[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Import_PowerScheme(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x34ULL, false, 0x0U, "CM_Import_PowerScheme[calib_null_zero]");
    // cfgmgr32!CM_Install_DriverW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Install_DriverW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Install_DriverW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Install_DriverW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x3ULL, false, 0x0U, "CM_Install_DriverW[null_ptr_flag1]");
    // cfgmgr32!CM_Intersect_Range_List
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Intersect_Range_List(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x11ULL, false, 0x0U, "CM_Intersect_Range_List[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Intersect_Range_List(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x11ULL, false, 0x0U, "CM_Intersect_Range_List[calib_null_zero]");
    // cfgmgr32!CM_Invert_Range_List
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Invert_Range_List(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x11ULL, false, 0x0U, "CM_Invert_Range_List[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Invert_Range_List(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x11ULL, false, 0x0U, "CM_Invert_Range_List[calib_scalar_one]");
    // cfgmgr32!CM_Is_Dock_Station_Present
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Is_Dock_Station_Present(FromBits<std::int32_t*>(1ULL)), 0x13ULL, false, 0x0U, "CM_Is_Dock_Station_Present[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Is_Dock_Station_Present(FromBits<std::int32_t*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Is_Dock_Station_Present[calib_null_zero]");
    // cfgmgr32!CM_Is_Dock_Station_Present_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Is_Dock_Station_Present_Ex(FromBits<std::int32_t*>(0ULL), bank.Scratch<void*>(1U)), 0x3ULL, false, 0x0U, "CM_Is_Dock_Station_Present_Ex[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Is_Dock_Station_Present_Ex(FromBits<std::int32_t*>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Is_Dock_Station_Present_Ex[calib_null_zero]");
    // cfgmgr32!CM_Is_Version_Available
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Is_Version_Available(FromBits<std::uint16_t>(0ULL)), 0x1ULL, false, 0x0U, "CM_Is_Version_Available[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Is_Version_Available(FromBits<std::uint16_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "CM_Is_Version_Available[calib_scalar_neg42]");
    // cfgmgr32!CM_Is_Version_Available_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Is_Version_Available_Ex(FromBits<std::uint16_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "CM_Is_Version_Available_Ex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Is_Version_Available_Ex(FromBits<std::uint16_t>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "CM_Is_Version_Available_Ex[calib_null_zero]");
}

TEST(Func_Cap3_CfgMgr32, Group_07)
{
    RaiiBank bank;
    // cfgmgr32!CM_Locate_DevNodeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Locate_DevNodeA(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "CM_Locate_DevNodeA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Locate_DevNodeA(FromBits<std::uint32_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Locate_DevNodeA[calib_null_zero]");
    // cfgmgr32!CM_Locate_DevNode_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Locate_DevNode_ExA(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Locate_DevNode_ExA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Locate_DevNode_ExA(FromBits<std::uint32_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Locate_DevNode_ExA[calib_null_zero]");
    // cfgmgr32!CM_Locate_DevNode_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Locate_DevNode_ExW(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Locate_DevNode_ExW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Locate_DevNode_ExW(FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Locate_DevNode_ExW[calib_null_zero]");
    // cfgmgr32!CM_MapCrToSpErr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_MapCrToSpErr(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CM_MapCrToSpErr[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_MapCrToSpErr(FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CM_MapCrToSpErr[calib_scalar_neg42]");
    // cfgmgr32!CM_MapCrToWin32Err
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_MapCrToWin32Err(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CM_MapCrToWin32Err[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_MapCrToWin32Err(FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CM_MapCrToWin32Err[calib_scalar_neg42]");
    // cfgmgr32!CM_Merge_Range_List
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Merge_Range_List(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x11ULL, false, 0x0U, "CM_Merge_Range_List[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Merge_Range_List(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x11ULL, false, 0x0U, "CM_Merge_Range_List[calib_null_zero]");
    // cfgmgr32!CM_Modify_Res_Des
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Modify_Res_Des(FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "CM_Modify_Res_Des[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Modify_Res_Des(bank.Scratch<std::uintptr_t*>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "CM_Modify_Res_Des[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Modify_Res_Des_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Modify_Res_Des_Ex(FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x6ULL, false, 0x0U, "CM_Modify_Res_Des_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Modify_Res_Des_Ex(bank.Scratch<std::uintptr_t*>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Modify_Res_Des_Ex[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Move_DevNode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Move_DevNode(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x34ULL, false, 0x0U, "CM_Move_DevNode[calib_invalid_handle_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Move_DevNode(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x34ULL, false, 0x0U, "CM_Move_DevNode[calib_scalar_ch_a]");
    // cfgmgr32!CM_Move_DevNode_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Move_DevNode_Ex(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x34ULL, false, 0x0U, "CM_Move_DevNode_Ex[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Move_DevNode_Ex(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x34ULL, false, 0x0U, "CM_Move_DevNode_Ex[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Next_Range
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Next_Range(FromBits<std::uintptr_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x13ULL, false, 0x0U, "CM_Next_Range[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Next_Range(bank.Scratch<std::uintptr_t*>(0U), bank.Scratch<std::uint64_t*>(1U), bank.OutLen<std::uint64_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x13ULL, false, 0x0U, "CM_Next_Range[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Open_Class_KeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Class_KeyA(FromBits<GUID*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Open_Class_KeyA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Class_KeyA(InvalidGuidPtr<GUID*>(), FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(4U), FromBits<std::uint32_t>(0ULL)), 0x33ULL, false, 0x0U, "CM_Open_Class_KeyA[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Open_Class_KeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Class_KeyW(FromBits<GUID*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Open_Class_KeyW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Class_KeyW(InvalidGuidPtr<GUID*>(), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(4U), FromBits<std::uint32_t>(0ULL)), 0x33ULL, false, 0x0U, "CM_Open_Class_KeyW[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Open_Class_Key_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Class_Key_ExA(FromBits<GUID*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Open_Class_Key_ExA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Class_Key_ExA(InvalidGuidPtr<GUID*>(), FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Open_Class_Key_ExA[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Open_Class_Key_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Class_Key_ExW(FromBits<GUID*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Open_Class_Key_ExW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Class_Key_ExW(InvalidGuidPtr<GUID*>(), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Open_Class_Key_ExW[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Open_DevNode_Key
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_DevNode_Key(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Open_DevNode_Key[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_DevNode_Key(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(4U), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Open_DevNode_Key[calib_scratch_zero_len]");
    // cfgmgr32!CM_Open_DevNode_Key_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_DevNode_Key_Ex(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<HKEY*>(4U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Open_DevNode_Key_Ex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_DevNode_Key_Ex(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Open_DevNode_Key_Ex[calib_null_zero]");
    // cfgmgr32!CM_Open_Device_Interface_KeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Device_Interface_KeyA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Open_Device_Interface_KeyA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Device_Interface_KeyA(FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(3U), FromBits<std::uint32_t>(0ULL)), 0x1FULL, false, 0x0U, "CM_Open_Device_Interface_KeyA[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Open_Device_Interface_KeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Device_Interface_KeyW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Open_Device_Interface_KeyW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Device_Interface_KeyW(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(3U), FromBits<std::uint32_t>(0ULL)), 0x1FULL, false, 0x0U, "CM_Open_Device_Interface_KeyW[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Open_Device_Interface_Key_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Device_Interface_Key_ExA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Open_Device_Interface_Key_ExA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Device_Interface_Key_ExA(FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Open_Device_Interface_Key_ExA[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Open_Device_Interface_Key_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Device_Interface_Key_ExW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Open_Device_Interface_Key_ExW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Open_Device_Interface_Key_ExW(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Open_Device_Interface_Key_ExW[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Query_And_Remove_SubTreeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_And_Remove_SubTreeA(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Query_And_Remove_SubTreeA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_And_Remove_SubTreeA(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Query_And_Remove_SubTreeA[calib_scratch_zero_len]");
    // cfgmgr32!CM_Query_And_Remove_SubTreeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_And_Remove_SubTreeW(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Query_And_Remove_SubTreeW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_And_Remove_SubTreeW(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Query_And_Remove_SubTreeW[calib_scratch_zero_len]");
    // cfgmgr32!CM_Query_And_Remove_SubTree_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_And_Remove_SubTree_ExA(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Query_And_Remove_SubTree_ExA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_And_Remove_SubTree_ExA(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Query_And_Remove_SubTree_ExA[calib_scratch_zero_len]");
    // cfgmgr32!CM_Query_And_Remove_SubTree_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_And_Remove_SubTree_ExW(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Query_And_Remove_SubTree_ExW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_And_Remove_SubTree_ExW(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Query_And_Remove_SubTree_ExW[calib_scratch_zero_len]");
}

TEST(Func_Cap3_CfgMgr32, Group_08)
{
    RaiiBank bank;
    // cfgmgr32!CM_Query_Arbitrator_Free_Data
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_Arbitrator_Free_Data(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Query_Arbitrator_Free_Data[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_Arbitrator_Free_Data(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x3ULL, false, 0x0U, "CM_Query_Arbitrator_Free_Data[null_ptr_flag1]");
    // cfgmgr32!CM_Query_Arbitrator_Free_Data_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_Arbitrator_Free_Data_Ex(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Query_Arbitrator_Free_Data_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_Arbitrator_Free_Data_Ex(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Query_Arbitrator_Free_Data_Ex[null_ptr_flag1]");
    // cfgmgr32!CM_Query_Arbitrator_Free_Size
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_Arbitrator_Free_Size(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Query_Arbitrator_Free_Size[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_Arbitrator_Free_Size(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x3ULL, false, 0x0U, "CM_Query_Arbitrator_Free_Size[null_ptr_flag1]");
    // cfgmgr32!CM_Query_Arbitrator_Free_Size_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_Arbitrator_Free_Size_Ex(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Query_Arbitrator_Free_Size_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_Arbitrator_Free_Size_Ex(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Query_Arbitrator_Free_Size_Ex[null_ptr_flag1]");
    // cfgmgr32!CM_Query_Remove_SubTree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_Remove_SubTree(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x34ULL, false, 0x0U, "CM_Query_Remove_SubTree[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_Remove_SubTree(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x34ULL, false, 0x0U, "CM_Query_Remove_SubTree[calib_scalar_one]");
    // cfgmgr32!CM_Query_Remove_SubTree_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_Remove_SubTree_Ex(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x34ULL, false, 0x0U, "CM_Query_Remove_SubTree_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_Remove_SubTree_Ex(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x34ULL, false, 0x0U, "CM_Query_Remove_SubTree_Ex[calib_scratch_zero_len]");
    // cfgmgr32!CM_Query_Resource_Conflict_List
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_Resource_Conflict_List(FromBits<std::uintptr_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Query_Resource_Conflict_List[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Query_Resource_Conflict_List(bank.Scratch<std::uintptr_t*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x5ULL, false, 0x0U, "CM_Query_Resource_Conflict_List[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Reenumerate_DevNode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Reenumerate_DevNode(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Reenumerate_DevNode[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Reenumerate_DevNode(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(1ULL)), 0x5ULL, false, 0x0U, "CM_Reenumerate_DevNode[null_ptr_flag1]");
    // cfgmgr32!CM_Reenumerate_DevNode_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Reenumerate_DevNode_Ex(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Reenumerate_DevNode_Ex[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Reenumerate_DevNode_Ex(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Reenumerate_DevNode_Ex[null_ptr_flag1]");
    // cfgmgr32!CM_Register_Device_Driver
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Register_Device_Driver(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Register_Device_Driver[calib_invalid_handle_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Register_Device_Driver(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(1ULL)), 0x5ULL, false, 0x0U, "CM_Register_Device_Driver[calib_scalar_ch_a]");
    // cfgmgr32!CM_Register_Device_Driver_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Register_Device_Driver_Ex(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x3ULL, false, 0x0U, "CM_Register_Device_Driver_Ex[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Register_Device_Driver_Ex(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Register_Device_Driver_Ex[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Register_Device_InterfaceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Register_Device_InterfaceA(InvalidHandle<std::uint32_t>(), InvalidGuidPtr<GUID*>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Register_Device_InterfaceA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Register_Device_InterfaceA(InvalidHandle<std::uint32_t>(), FromBits<GUID*>(0ULL), FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Register_Device_InterfaceA[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Register_Device_InterfaceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Register_Device_InterfaceW(InvalidHandle<std::uint32_t>(), InvalidGuidPtr<GUID*>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Register_Device_InterfaceW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Register_Device_InterfaceW(InvalidHandle<std::uint32_t>(), FromBits<GUID*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Register_Device_InterfaceW[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Register_Device_Interface_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Register_Device_Interface_ExA(InvalidHandle<std::uint32_t>(), InvalidGuidPtr<GUID*>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Register_Device_Interface_ExA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Register_Device_Interface_ExA(InvalidHandle<std::uint32_t>(), FromBits<GUID*>(0ULL), FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Register_Device_Interface_ExA[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Register_Device_Interface_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Register_Device_Interface_ExW(InvalidHandle<std::uint32_t>(), InvalidGuidPtr<GUID*>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Register_Device_Interface_ExW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Register_Device_Interface_ExW(InvalidHandle<std::uint32_t>(), FromBits<GUID*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x3ULL, false, 0x0U, "CM_Register_Device_Interface_ExW[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Register_Notification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Register_Notification(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<void**>(0ULL)), 0x13ULL, false, 0x0U, "CM_Register_Notification[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Register_Notification(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U)), 0x1FULL, false, 0x0U, "CM_Register_Notification[invalid_handle_scratch]");
    // cfgmgr32!CM_Remove_SubTree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Remove_SubTree(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x34ULL, false, 0x0U, "CM_Remove_SubTree[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Remove_SubTree(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x34ULL, false, 0x0U, "CM_Remove_SubTree[calib_scalar_one]");
    // cfgmgr32!CM_Remove_SubTree_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Remove_SubTree_Ex(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x34ULL, false, 0x0U, "CM_Remove_SubTree_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Remove_SubTree_Ex(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x34ULL, false, 0x0U, "CM_Remove_SubTree_Ex[calib_scratch_zero_len]");
    // cfgmgr32!CM_Request_Device_EjectA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Request_Device_EjectA(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Request_Device_EjectA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Request_Device_EjectA(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Request_Device_EjectA[invalid_handle_scratch]");
    // cfgmgr32!CM_Request_Device_EjectW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Request_Device_EjectW(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Request_Device_EjectW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Request_Device_EjectW(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Request_Device_EjectW[invalid_handle_scratch]");
    // cfgmgr32!CM_Request_Device_Eject_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Request_Device_Eject_ExA(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Request_Device_Eject_ExA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Request_Device_Eject_ExA(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Request_Device_Eject_ExA[invalid_handle_scratch]");
    // cfgmgr32!CM_Request_Device_Eject_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Request_Device_Eject_ExW(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Request_Device_Eject_ExW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Request_Device_Eject_ExW(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Request_Device_Eject_ExW[invalid_handle_scratch]");
    // cfgmgr32!CM_Request_Eject_PC_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Request_Eject_PC_Ex(FromBits<void*>(0ULL)), 0xDULL, false, 0x0U, "CM_Request_Eject_PC_Ex[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Request_Eject_PC_Ex(bank.Scratch<void*>(0U)), 0x3ULL, false, 0x0U, "CM_Request_Eject_PC_Ex[calib_typed_scratch]");
    // cfgmgr32!CM_RestoreAll_DefaultPowerSchemes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_RestoreAll_DefaultPowerSchemes(FromBits<std::uint32_t>(1ULL)), 0x34ULL, false, 0x0U, "CM_RestoreAll_DefaultPowerSchemes[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_RestoreAll_DefaultPowerSchemes(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x34ULL, false, 0x0U, "CM_RestoreAll_DefaultPowerSchemes[alt_flags_invalid]");
    // cfgmgr32!CM_Restore_DefaultPowerScheme
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Restore_DefaultPowerScheme(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x34ULL, false, 0x0U, "CM_Restore_DefaultPowerScheme[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Restore_DefaultPowerScheme(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x34ULL, false, 0x0U, "CM_Restore_DefaultPowerScheme[alt_flags_invalid]");
}

TEST(Func_Cap3_CfgMgr32, Group_09)
{
    RaiiBank bank;
    // cfgmgr32!CM_Run_Detection
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Run_Detection(FromBits<std::uint32_t>(1ULL)), 0x34ULL, false, 0x0U, "CM_Run_Detection[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Run_Detection(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x4ULL, false, 0x0U, "CM_Run_Detection[alt_flags_invalid]");
    // cfgmgr32!CM_Run_Detection_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Run_Detection_Ex(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x3ULL, false, 0x0U, "CM_Run_Detection_Ex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Run_Detection_Ex(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x3ULL, false, 0x0U, "CM_Run_Detection_Ex[invalid_handle_scratch]");
    // cfgmgr32!CM_Set_ActiveScheme
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_ActiveScheme(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7')), FromBits<std::uint32_t>(2ULL)), 0x34ULL, false, 0x0U, "CM_Set_ActiveScheme[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_ActiveScheme(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(1ULL)), 0x34ULL, false, 0x0U, "CM_Set_ActiveScheme[calib_scalar_ch_a]");
    // cfgmgr32!CM_Set_Class_PropertyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_Class_PropertyW(InvalidGuidPtr<const GUID*>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x13ULL, false, 0x0U, "CM_Set_Class_PropertyW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_Class_PropertyW(InvalidGuidPtr<const GUID*>(), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x25ULL, false, 0x0U, "CM_Set_Class_PropertyW[invalid_handle_scratch]");
    // cfgmgr32!CM_Set_Class_Property_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_Class_Property_ExW(InvalidGuidPtr<const GUID*>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x13ULL, false, 0x0U, "CM_Set_Class_Property_ExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_Class_Property_ExW(InvalidGuidPtr<const GUID*>(), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Set_Class_Property_ExW[invalid_handle_scratch]");
    // cfgmgr32!CM_Set_Class_Registry_PropertyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_Class_Registry_PropertyA(InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x35ULL, false, 0x0U, "CM_Set_Class_Registry_PropertyA[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_Class_Registry_PropertyA(InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x35ULL, false, 0x0U, "CM_Set_Class_Registry_PropertyA[calib_typed_scratch]");
    // cfgmgr32!CM_Set_Class_Registry_PropertyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_Class_Registry_PropertyW(InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Set_Class_Registry_PropertyW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_Class_Registry_PropertyW(InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Set_Class_Registry_PropertyW[calib_typed_scratch]");
    // cfgmgr32!CM_Set_DevNode_Problem
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_Problem(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Set_DevNode_Problem[calib_invalid_handle_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_Problem(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x5ULL, false, 0x0U, "CM_Set_DevNode_Problem[calib_scalar_ch_a]");
    // cfgmgr32!CM_Set_DevNode_Problem_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_Problem_Ex(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x3ULL, false, 0x0U, "CM_Set_DevNode_Problem_Ex[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_Problem_Ex(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Set_DevNode_Problem_Ex[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Set_DevNode_PropertyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_PropertyW(InvalidHandle<std::uint32_t>(), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Set_DevNode_PropertyW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_PropertyW(InvalidHandle<std::uint32_t>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x13ULL, false, 0x0U, "CM_Set_DevNode_PropertyW[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Set_DevNode_Property_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_Property_ExW(InvalidHandle<std::uint32_t>(), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Set_DevNode_Property_ExW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_Property_ExW(InvalidHandle<std::uint32_t>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x13ULL, false, 0x0U, "CM_Set_DevNode_Property_ExW[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Set_DevNode_Registry_PropertyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_Registry_PropertyA(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x35ULL, false, 0x0U, "CM_Set_DevNode_Registry_PropertyA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_Registry_PropertyA(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x35ULL, false, 0x0U, "CM_Set_DevNode_Registry_PropertyA[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Set_DevNode_Registry_PropertyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_Registry_PropertyW(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x35ULL, false, 0x0U, "CM_Set_DevNode_Registry_PropertyW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_Registry_PropertyW(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x35ULL, false, 0x0U, "CM_Set_DevNode_Registry_PropertyW[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Set_DevNode_Registry_Property_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_Registry_Property_ExA(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x35ULL, false, 0x0U, "CM_Set_DevNode_Registry_Property_ExA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_Registry_Property_ExA(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x35ULL, false, 0x0U, "CM_Set_DevNode_Registry_Property_ExA[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Set_DevNode_Registry_Property_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_Registry_Property_ExW(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x3ULL, false, 0x0U, "CM_Set_DevNode_Registry_Property_ExW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_DevNode_Registry_Property_ExW(InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x35ULL, false, 0x0U, "CM_Set_DevNode_Registry_Property_ExW[calib_invalid_handle_zero]");
    // cfgmgr32!CM_Set_Device_Interface_PropertyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_Device_Interface_PropertyW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x1FULL, false, 0x0U, "CM_Set_Device_Interface_PropertyW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_Device_Interface_PropertyW(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0x1FULL, false, 0x0U, "CM_Set_Device_Interface_PropertyW[calib_typed_scratch]");
    // cfgmgr32!CM_Set_Device_Interface_Property_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_Device_Interface_Property_ExW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Set_Device_Interface_Property_ExW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_Device_Interface_Property_ExW(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), 0x3ULL, false, 0x0U, "CM_Set_Device_Interface_Property_ExW[calib_typed_scratch]");
    // cfgmgr32!CM_Set_HW_Prof
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_HW_Prof(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x4ULL, false, 0x0U, "CM_Set_HW_Prof[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_HW_Prof(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x4ULL, false, 0x0U, "CM_Set_HW_Prof[alt_flags_invalid]");
    // cfgmgr32!CM_Set_HW_Prof_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_HW_Prof_Ex(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x3ULL, false, 0x0U, "CM_Set_HW_Prof_Ex[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_HW_Prof_Ex(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), 0x3ULL, false, 0x0U, "CM_Set_HW_Prof_Ex[calib_typed_sized32]");
    // cfgmgr32!CM_Set_HW_Prof_FlagsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_HW_Prof_FlagsA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1EULL, false, 0x0U, "CM_Set_HW_Prof_FlagsA[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_HW_Prof_FlagsA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Set_HW_Prof_FlagsA[null_zero]");
    // cfgmgr32!CM_Set_HW_Prof_FlagsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_HW_Prof_FlagsW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1EULL, false, 0x0U, "CM_Set_HW_Prof_FlagsW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_HW_Prof_FlagsW(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Set_HW_Prof_FlagsW[null_zero]");
    // cfgmgr32!CM_Set_HW_Prof_Flags_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_HW_Prof_Flags_ExA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Set_HW_Prof_Flags_ExA[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_HW_Prof_Flags_ExA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(4U, 32U)), 0x3ULL, false, 0x0U, "CM_Set_HW_Prof_Flags_ExA[calib_typed_sized32]");
    // cfgmgr32!CM_Set_HW_Prof_Flags_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_HW_Prof_Flags_ExW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x3ULL, false, 0x0U, "CM_Set_HW_Prof_Flags_ExW[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Set_HW_Prof_Flags_ExW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(4U, 32U)), 0x3ULL, false, 0x0U, "CM_Set_HW_Prof_Flags_ExW[calib_typed_sized32]");
    // cfgmgr32!CM_Setup_DevNode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Setup_DevNode(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Setup_DevNode[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Setup_DevNode(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(1ULL)), 0x5ULL, false, 0x0U, "CM_Setup_DevNode[null_ptr_flag1]");
    // cfgmgr32!CM_Setup_DevNode_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Setup_DevNode_Ex(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Setup_DevNode_Ex[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Setup_DevNode_Ex(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Setup_DevNode_Ex[null_ptr_flag1]");
}

TEST(Func_Cap3_CfgMgr32, Group_10)
{
    RaiiBank bank;
    // cfgmgr32!CM_Uninstall_DevNode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Uninstall_DevNode(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x5ULL, false, 0x0U, "CM_Uninstall_DevNode[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Uninstall_DevNode(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x4ULL, false, 0x0U, "CM_Uninstall_DevNode[null_ptr_flag1]");
    // cfgmgr32!CM_Uninstall_DevNode_Ex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Uninstall_DevNode_Ex(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x5ULL, false, 0x0U, "CM_Uninstall_DevNode_Ex[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Uninstall_DevNode_Ex(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x4ULL, false, 0x0U, "CM_Uninstall_DevNode_Ex[null_ptr_flag1]");
    // cfgmgr32!CM_Uninstall_DriverW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Uninstall_DriverW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Uninstall_DriverW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Uninstall_DriverW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x3ULL, false, 0x0U, "CM_Uninstall_DriverW[null_ptr_flag1]");
    // cfgmgr32!CM_Unregister_Device_InterfaceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Unregister_Device_InterfaceA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Unregister_Device_InterfaceA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Unregister_Device_InterfaceA(FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL)), 0x37ULL, false, 0x0U, "CM_Unregister_Device_InterfaceA[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Unregister_Device_InterfaceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Unregister_Device_InterfaceW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3ULL, false, 0x0U, "CM_Unregister_Device_InterfaceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Unregister_Device_InterfaceW(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL)), 0x37ULL, false, 0x0U, "CM_Unregister_Device_InterfaceW[calib_typed_alpha_cap256]");
    // cfgmgr32!CM_Unregister_Device_Interface_ExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Unregister_Device_Interface_ExA(FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x3ULL, false, 0x0U, "CM_Unregister_Device_Interface_ExA[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Unregister_Device_Interface_ExA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x3ULL, false, 0x0U, "CM_Unregister_Device_Interface_ExA[calib_typed_scratch]");
    // cfgmgr32!CM_Unregister_Device_Interface_ExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Unregister_Device_Interface_ExW(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x3ULL, false, 0x0U, "CM_Unregister_Device_Interface_ExW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Unregister_Device_Interface_ExW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x3ULL, false, 0x0U, "CM_Unregister_Device_Interface_ExW[calib_typed_scratch]");
    // cfgmgr32!CM_Unregister_Notification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Unregister_Notification(bank.Scratch<void*>(0U)), 0x1FULL, false, 0x0U, "CM_Unregister_Notification[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Unregister_Notification(bank.SizedStruct<void*>(0U, 32U)), 0x1FULL, false, 0x0U, "CM_Unregister_Notification[calib_typed_sized32]");
    // cfgmgr32!CM_Write_UserPowerKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Write_UserPowerKey(FromBits<const GUID*>(0xFFFFFFFFFFFFFFFFULL), FromBits<const GUID*>(0xFFFFFFFFFFFFFFFFULL), FromBits<const GUID*>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x34ULL, false, 0x0U, "CM_Write_UserPowerKey[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCM_Write_UserPowerKey(FromBits<const GUID*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x34ULL, false, 0x0U, "CM_Write_UserPowerKey[calib_null_zero]");
    // cfgmgr32!DevCreateObjectQueryEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevCreateObjectQueryEx(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<const void*>(5U, 256U), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<const void*>(7U, 256U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U), bank.Scratch<void*>(10U)), 0x8007007EULL, false, 0x7EU, "DevCreateObjectQueryEx[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevCreateObjectQueryEx(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U), bank.Scratch<void*>(10U)), 0x8007007EULL, false, 0x7EU, "DevCreateObjectQueryEx[invalid_handle_scratch]");
    // cfgmgr32!DevCreateObjectQueryFromId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevCreateObjectQueryFromId(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "DevCreateObjectQueryFromId[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevCreateObjectQueryFromId(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U)), 0x8007007EULL, false, 0x7EU, "DevCreateObjectQueryFromId[invalid_handle_scratch]");
    // cfgmgr32!DevCreateObjectQueryFromIdEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevCreateObjectQueryFromIdEx(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "DevCreateObjectQueryFromIdEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevCreateObjectQueryFromIdEx(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(6U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(8U), bank.Scratch<void*>(9U), bank.Scratch<void*>(10U), bank.Scratch<void*>(11U)), 0x8007007EULL, false, 0x7EU, "DevCreateObjectQueryFromIdEx[invalid_handle_scratch]");
    // cfgmgr32!DevCreateObjectQueryFromIds
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevCreateObjectQueryFromIds(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "DevCreateObjectQueryFromIds[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevCreateObjectQueryFromIds(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U)), 0x8007007EULL, false, 0x7EU, "DevCreateObjectQueryFromIds[invalid_handle_scratch]");
    // cfgmgr32!DevCreateObjectQueryFromIdsEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevCreateObjectQueryFromIdsEx(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "DevCreateObjectQueryFromIdsEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevCreateObjectQueryFromIdsEx(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(6U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(8U), bank.Scratch<void*>(9U), bank.Scratch<void*>(10U), bank.Scratch<void*>(11U)), 0x8007007EULL, false, 0x7EU, "DevCreateObjectQueryFromIdsEx[invalid_handle_scratch]");
    // cfgmgr32!DevFindProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevFindProperty(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(4U, 256U)), 0x0ULL, false, 0x0U, "DevFindProperty[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevFindProperty(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(1ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(4U)), 0x0ULL, false, 0x0U, "DevFindProperty[alt_flags_1]");
    // cfgmgr32!DevGetObjectProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevGetObjectProperties(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<void**>(0ULL)), 0x80070002ULL, false, 0x0U, "DevGetObjectProperties[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevGetObjectProperties(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.Scratch<void**>(6U)), 0x80070002ULL, false, 0x0U, "DevGetObjectProperties[invalid_handle_scratch]");
    // cfgmgr32!DevGetObjectPropertiesEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevGetObjectPropertiesEx(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL), FromBits<void**>(0ULL)), 0x80070002ULL, false, 0x0U, "DevGetObjectPropertiesEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevGetObjectPropertiesEx(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(6U), bank.OutLen<std::uint32_t*>(7U, 0ULL), bank.Scratch<void**>(8U)), 0x80070002ULL, false, 0x0U, "DevGetObjectPropertiesEx[invalid_handle_scratch]");
    // cfgmgr32!DevGetObjects
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevGetObjects(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<const void*>(5U, 256U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes), bank.Scratch<void**>(7U)), 0x0ULL, false, 0x0U, "DevGetObjects[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevGetObjects(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<void**>(7U)), 0x80070057ULL, false, 0x0U, "DevGetObjects[alt_flags_1]");
    // cfgmgr32!DevGetObjectsEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevGetObjectsEx(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<const void*>(5U, 256U), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<const void*>(7U, 256U), bank.OutLen<std::uint32_t*>(8U, kScratchBytes), bank.Scratch<void**>(9U)), 0x0ULL, false, 0x0U, "DevGetObjectsEx[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevGetObjectsEx(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(7U), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.Scratch<void**>(9U)), 0x80070057ULL, false, 0x0U, "DevGetObjectsEx[alt_flags_1]");
    // cfgmgr32!DevSetObjectProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevSetObjectProperties(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x80070002ULL, false, 0x0U, "DevSetObjectProperties[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDevSetObjectProperties(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(3U)), 0x80070002ULL, false, 0x0U, "DevSetObjectProperties[invalid_handle_scratch]");
    // cfgmgr32!SwDeviceCreate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDeviceCreate(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.SizedStruct<const void*>(2U, 256U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(4U, 256U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U)), 0x80070057ULL, false, 0x0U, "SwDeviceCreate[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDeviceCreate(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U)), 0x80070057ULL, false, 0x0U, "SwDeviceCreate[alt_flags_1]");
    // cfgmgr32!SwDeviceGetAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDeviceGetAttributes(bank.Scratch<void**>(0U), bank.Scratch<void*>(1U)), 0x80070006ULL, false, 0x6U, "SwDeviceGetAttributes[invalid_handle_scratch]");
    // cfgmgr32!SwDeviceGetLifetime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDeviceGetLifetime(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x80070006ULL, false, 0x6U, "SwDeviceGetLifetime[invalid_handle_scratch]");
    // cfgmgr32!SwDeviceInterfacePropertySet
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDeviceInterfacePropertySet(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U)), 0x80070006ULL, false, 0x6U, "SwDeviceInterfacePropertySet[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDeviceInterfacePropertySet(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(3U)), 0x80070006ULL, false, 0x6U, "SwDeviceInterfacePropertySet[alt_flags_1]");
    // cfgmgr32!SwDeviceInterfaceRegister
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDeviceInterfaceRegister(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(4U, 256U), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t**>(6U)), 0x80070006ULL, false, 0x6U, "SwDeviceInterfaceRegister[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDeviceInterfaceRegister(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(4U), FromBits<std::int32_t>(1ULL), bank.Scratch<wchar_t**>(6U)), 0x80070006ULL, false, 0x6U, "SwDeviceInterfaceRegister[alt_flags_1]");
}

TEST(Func_Cap3_CfgMgr32, Group_11)
{
    RaiiBank bank;
    // cfgmgr32!SwDeviceInterfaceSetState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDeviceInterfaceSetState(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(0ULL)), 0x80070006ULL, false, 0x6U, "SwDeviceInterfaceSetState[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDeviceInterfaceSetState(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(1ULL)), 0x80070006ULL, false, 0x6U, "SwDeviceInterfaceSetState[alt_flags_1]");
    // cfgmgr32!SwDevicePropertySet
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDevicePropertySet(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U)), 0x80070006ULL, false, 0x6U, "SwDevicePropertySet[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDevicePropertySet(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(2U)), 0x80070006ULL, false, 0x6U, "SwDevicePropertySet[alt_flags_1]");
    // cfgmgr32!SwDeviceSetAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDeviceSetAttributes(bank.Scratch<void**>(0U), FromBits<std::int32_t>(1ULL)), 0x80070006ULL, false, 0x6U, "SwDeviceSetAttributes[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDeviceSetAttributes(bank.Scratch<void**>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x80070006ULL, false, 0x6U, "SwDeviceSetAttributes[alt_flags_invalid]");
    // cfgmgr32!SwDeviceSetLifetime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDeviceSetLifetime(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL)), 0x80070006ULL, false, 0x6U, "SwDeviceSetLifetime[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwDeviceSetLifetime(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x80070006ULL, false, 0x6U, "SwDeviceSetLifetime[alt_flags_invalid]");
    // cfgmgr32!SwMemFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwMemFree(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "SwMemFree[null_zero]");
}
