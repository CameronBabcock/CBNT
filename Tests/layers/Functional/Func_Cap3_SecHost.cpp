/// @file Func_Cap3_SecHost.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `sechost.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/SecHostExports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::SecHost;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_SecHost, Group_01)
{
    RaiiBank bank;
    // sechost!Ordinal_1000
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1000(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6ULL, false, 0x0U, "Ordinal_1000[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1000(FromBits<std::uint64_t>(static_cast<std::uint64_t>('A')), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), bank.OutLen<std::uint32_t*>(2U, kScratchBytes)), 0x6ULL, false, 0x0U, "Ordinal_1000[calib_typed_alpha_cap256]");
    // sechost!Ordinal_1001
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1001(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "Ordinal_1001[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1001(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint32_t*>(2U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_1001[calib_typed_sized32]");
    // sechost!Ordinal_1002
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1002(bank.Scratch<void*>(0U), bank.SizedStruct<std::uint8_t*>(1U, 256U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x57ULL, false, 0x0U, "Ordinal_1002[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1002(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<std::uint8_t*>(1U, 32U), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U), bank.SizedStruct<void*>(4U, 32U)), 0x57ULL, false, 0x0U, "Ordinal_1002[calib_typed_sized32]");
    // sechost!AuditComputeEffectivePolicyBySid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditComputeEffectivePolicyBySid(FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "AuditComputeEffectivePolicyBySid[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditComputeEffectivePolicyBySid(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x57U, "AuditComputeEffectivePolicyBySid[calib_typed_alpha_cap256]");
    // sechost!AuditEnumerateCategories
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditEnumerateCategories(bank.Scratch<GUID**>(0U), bank.OutLen<std::uint32_t*>(1U, kScratchBytes)), 0x1ULL, false, 0x0U, "AuditEnumerateCategories[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditEnumerateCategories(bank.Scratch<GUID**>(0U), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x1ULL, false, 0x0U, "AuditEnumerateCategories[calib_typed_scratch]");
    // sechost!AuditEnumeratePerUserPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditEnumeratePerUserPolicy(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "AuditEnumeratePerUserPolicy[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditEnumeratePerUserPolicy(FromBits<void*>(0ULL)), 0x0ULL, false, 0x6F4U, "AuditEnumeratePerUserPolicy[null_zero]");
    // sechost!AuditEnumerateSubCategories
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditEnumerateSubCategories(InvalidGuidPtr<const GUID*>(), FromBits<std::uint8_t>(static_cast<std::uint64_t>('A')), bank.Scratch<GUID**>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x1ULL, false, 0x0U, "AuditEnumerateSubCategories[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditEnumerateSubCategories(InvalidGuidPtr<const GUID*>(), FromBits<std::uint8_t>(static_cast<std::uint64_t>('A')), bank.Scratch<GUID**>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x1ULL, false, 0x0U, "AuditEnumerateSubCategories[calib_typed_scratch]");
    // sechost!AuditLookupCategoryNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditLookupCategoryNameW(InvalidGuidPtr<const GUID*>(), bank.Scratch<wchar_t**>(1U)), 0x0ULL, false, 0x57U, "AuditLookupCategoryNameW[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditLookupCategoryNameW(InvalidGuidPtr<const GUID*>(), bank.SizedStruct<wchar_t**>(1U, 32U)), 0x0ULL, false, 0x57U, "AuditLookupCategoryNameW[calib_typed_sized32]");
    // sechost!AuditLookupSubCategoryNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditLookupSubCategoryNameW(FromBits<const GUID*>(0ULL), FromBits<wchar_t**>(0ULL)), 0x0ULL, false, 0x6F4U, "AuditLookupSubCategoryNameW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditLookupSubCategoryNameW(InvalidGuidPtr<const GUID*>(), bank.Scratch<wchar_t**>(1U)), 0x0ULL, false, 0x57U, "AuditLookupSubCategoryNameW[calib_typed_scratch]");
    // sechost!AuditQueryGlobalSaclW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQueryGlobalSaclW(FromBits<const wchar_t*>(0ULL), FromBits<ACL**>(0ULL)), 0x0ULL, false, 0x57U, "AuditQueryGlobalSaclW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQueryGlobalSaclW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<ACL**>(1U)), 0x0ULL, false, 0x2U, "AuditQueryGlobalSaclW[calib_typed_alpha_cap256]");
    // sechost!AuditQueryPerUserPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQueryPerUserPolicy(FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "AuditQueryPerUserPolicy[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQueryPerUserPolicy(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x539U, "AuditQueryPerUserPolicy[calib_typed_alpha_cap256]");
    // sechost!AuditQuerySecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQuerySecurity(FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(1U)), 0x0ULL, false, 0x57U, "AuditQuerySecurity[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQuerySecurity(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void**>(1U, 256U)), 0x0ULL, false, 0x57U, "AuditQuerySecurity[calib_typed_scratch]");
    // sechost!AuditQuerySystemPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQuerySystemPolicy(FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "AuditQuerySystemPolicy[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQuerySystemPolicy(InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x57U, "AuditQuerySystemPolicy[calib_typed_alpha_cap256]");
    // sechost!AuditSetPerUserPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditSetPerUserPolicy(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x539U, "AuditSetPerUserPolicy[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditSetPerUserPolicy(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x539U, "AuditSetPerUserPolicy[invalid_handle_scratch]");
    // sechost!AuditSetSecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditSetSecurity(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "AuditSetSecurity[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditSetSecurity(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "AuditSetSecurity[alt_flags_invalid]");
    // sechost!AuditSetSystemPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditSetSystemPolicy(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "AuditSetSystemPolicy[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditSetSystemPolicy(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "AuditSetSystemPolicy[invalid_handle_scratch]");
    // sechost!BuildSecurityDescriptorForSharingAccess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildSecurityDescriptorForSharingAccess(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x57U, "BuildSecurityDescriptorForSharingAccess[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildSecurityDescriptorForSharingAccess(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x57U, "BuildSecurityDescriptorForSharingAccess[calib_invalid_handle_scratch]");
    // sechost!BuildSecurityDescriptorForSharingAccessEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildSecurityDescriptorForSharingAccessEx(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x57U, "BuildSecurityDescriptorForSharingAccessEx[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildSecurityDescriptorForSharingAccessEx(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x57U, "BuildSecurityDescriptorForSharingAccessEx[calib_invalid_handle_scratch]");
    // sechost!CapabilityCheck
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCapabilityCheck(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), bank.Scratch<std::uint8_t*>(2U)), 0xC0000008ULL, false, 0x0U, "CapabilityCheck[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCapabilityCheck(FromBits<HANDLE>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "CapabilityCheck[null_zero]");
    // sechost!CapabilityCheckForSingleSessionSku
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCapabilityCheckForSingleSessionSku(FromBits<HANDLE>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "CapabilityCheckForSingleSessionSku[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCapabilityCheckForSingleSessionSku(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), bank.Scratch<std::uint8_t*>(2U)), 0x0ULL, false, 0x0U, "CapabilityCheckForSingleSessionSku[calib_invalid_handle_scratch]");
    // sechost!ChangeServiceConfig2A
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfig2A(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "ChangeServiceConfig2A[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfig2A(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "ChangeServiceConfig2A[invalid_handle_scratch]");
    // sechost!ChangeServiceConfig2W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfig2W(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "ChangeServiceConfig2W[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfig2W(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "ChangeServiceConfig2W[invalid_handle_scratch]");
    // sechost!ChangeServiceConfigA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfigA(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x57U, "ChangeServiceConfigA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfigA(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint32_t*>(6U), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x57U, "ChangeServiceConfigA[invalid_handle_scratch]");
    // sechost!ChangeServiceConfigW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfigW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x57U, "ChangeServiceConfigW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfigW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(6U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x57U, "ChangeServiceConfigW[invalid_handle_scratch]");
    // sechost!CloseTrace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseTrace(FromBits<std::uint64_t>(0ULL)), 0x6ULL, false, 0x0U, "CloseTrace[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseTrace(FromBits<std::uint64_t>(1ULL)), 0x6ULL, false, 0x0U, "CloseTrace[null_ptr_flag1]");
}

TEST(Func_Cap3_SecHost, Group_02)
{
    RaiiBank bank;
    // sechost!ControlService
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlService(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<SERVICE_STATUS*>(0ULL)), 0x0ULL, false, 0x6U, "ControlService[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlService(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<SERVICE_STATUS*>(2U)), 0x0ULL, false, 0x6U, "ControlService[invalid_handle_scratch]");
    // sechost!ControlServiceExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlServiceExA(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x7CU, "ControlServiceExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlServiceExA(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x7CU, "ControlServiceExA[invalid_handle_scratch]");
    // sechost!ControlServiceExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlServiceExW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x7CU, "ControlServiceExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlServiceExW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x7CU, "ControlServiceExW[invalid_handle_scratch]");
    // sechost!ControlTraceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlTraceA(FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x57U, "ControlTraceA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlTraceA(FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x18ULL, false, 0x18U, "ControlTraceA[invalid_handle_scratch]");
    // sechost!ControlTraceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlTraceW(FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x57U, "ControlTraceW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlTraceW(FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x18ULL, false, 0x18U, "ControlTraceW[invalid_handle_scratch]");
    // sechost!ConvertSecurityDescriptorToStringSecurityDescriptorW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSecurityDescriptorToStringSecurityDescriptorW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "ConvertSecurityDescriptorToStringSecurityDescriptorW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSecurityDescriptorToStringSecurityDescriptorW(bank.SizedStruct<void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(3U, 256U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x0ULL, false, 0x519U, "ConvertSecurityDescriptorToStringSecurityDescriptorW[calib_typed_alpha_cap256]");
    // sechost!ConvertSidToStringSidW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSidToStringSidW(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "ConvertSidToStringSidW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSidToStringSidW(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x539U, "ConvertSidToStringSidW[calib_typed_scratch]");
    // sechost!ConvertStringSDToSDDomainA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertStringSDToSDDomainA(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "ConvertStringSDToSDDomainA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertStringSDToSDDomainA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromPtr<const char*>(kAlphaAnsi), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(4U, 256U), bank.OutLen<std::uint32_t*>(5U, kScratchBytes)), 0x0ULL, false, 0x57U, "ConvertStringSDToSDDomainA[calib_typed_alpha_cap256]");
    // sechost!ConvertStringSDToSDDomainW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertStringSDToSDDomainW(bank.Scratch<void*>(0U), FromBits<void*>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x0ULL, false, 0x57U, "ConvertStringSDToSDDomainW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertStringSDToSDDomainW(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "ConvertStringSDToSDDomainW[calib_null_zero]");
    // sechost!ConvertStringSecurityDescriptorToSecurityDescriptorW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertStringSecurityDescriptorToSecurityDescriptorW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "ConvertStringSecurityDescriptorToSecurityDescriptorW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertStringSecurityDescriptorToSecurityDescriptorW(FromPtr<const wchar_t*>(kUrlWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void**>(2U, 256U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x519U, "ConvertStringSecurityDescriptorToSecurityDescriptorW[calib_typed_alpha_cap256]");
    // sechost!CreateIsolatedProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateIsolatedProcess(bank.SizedStruct<const std::uint16_t*>(0U, 256U), bank.SizedStruct<const std::uint16_t*>(1U, 256U), bank.SizedStruct<const std::uint16_t*>(2U, 256U), bank.Scratch<wchar_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0xD0070002U, "CreateIsolatedProcess[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateIsolatedProcess(bank.Scratch<const std::uint16_t*>(0U), bank.Scratch<const std::uint16_t*>(1U), bank.Scratch<const std::uint16_t*>(2U), bank.Scratch<wchar_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0xD000000DU, "CreateIsolatedProcess[invalid_handle_scratch]");
    // sechost!CreateIsolationContainer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateIsolationContainer(bank.SizedStruct<const std::uint16_t*>(0U, 256U), bank.SizedStruct<const std::uint16_t*>(1U, 256U), bank.SizedStruct<const std::uint16_t*>(2U, 256U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0xD0070002U, "CreateIsolationContainer[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateIsolationContainer(bank.Scratch<const std::uint16_t*>(0U), bank.Scratch<const std::uint16_t*>(1U), bank.Scratch<const std::uint16_t*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0xD000000DU, "CreateIsolationContainer[invalid_handle_scratch]");
    // sechost!CreateServiceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateServiceA(InvalidHandle<SC_HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x57U, "CreateServiceA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateServiceA(InvalidHandle<SC_HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint32_t*>(9U), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x57U, "CreateServiceA[invalid_handle_scratch]");
    // sechost!CreateServiceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateServiceEx(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6BDU, "CreateServiceEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateServiceEx(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(9U), bank.Scratch<wchar_t*>(10U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateServiceEx[invalid_handle_scratch]");
    // sechost!CreateServiceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateServiceW(InvalidHandle<SC_HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x57U, "CreateServiceW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateServiceW(InvalidHandle<SC_HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(9U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x57U, "CreateServiceW[invalid_handle_scratch]");
    // sechost!CredBackupCredentials
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredBackupCredentials(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kSampleAnsi), InvalidHandle<HLOCAL>(), FromBits<std::size_t>(0ULL), FromBits<char>(0ULL)), 0x0ULL, false, 0x5U, "CredBackupCredentials[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredBackupCredentials(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), InvalidHandle<HLOCAL>(), FromBits<std::size_t>(0ULL), FromBits<char>(0ULL)), 0x0ULL, false, 0x5U, "CredBackupCredentials[invalid_handle_scratch]");
    // sechost!CredDeleteA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredDeleteA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CredDeleteA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredDeleteA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "CredDeleteA[null_ptr_flag1]");
    // sechost!CredDeleteW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredDeleteW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CredDeleteW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredDeleteW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "CredDeleteW[null_ptr_flag1]");
    // sechost!CredEnumerateA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredEnumerateA(FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<void**>(3U)), 0x0ULL, false, 0x520U, "CredEnumerateA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredEnumerateA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(1ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void**>(3U)), 0x0ULL, false, 0x520U, "CredEnumerateA[alt_flags_1]");
    // sechost!CredEnumerateW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredEnumerateW(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<void**>(3U)), 0x0ULL, false, 0x520U, "CredEnumerateW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredEnumerateW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void**>(3U)), 0x0ULL, false, 0x520U, "CredEnumerateW[alt_flags_1]");
    // sechost!CredFindBestCredentialA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredFindBestCredentialA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x520U, "CredFindBestCredentialA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredFindBestCredentialA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x520U, "CredFindBestCredentialA[invalid_handle_scratch]");
    // sechost!CredFindBestCredentialW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredFindBestCredentialW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x520U, "CredFindBestCredentialW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredFindBestCredentialW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x520U, "CredFindBestCredentialW[invalid_handle_scratch]");
    // sechost!CredGetTargetInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredGetTargetInfoA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x520U, "CredGetTargetInfoA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredGetTargetInfoA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x520U, "CredGetTargetInfoA[invalid_handle_scratch]");
    // sechost!CredGetTargetInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredGetTargetInfoW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x520U, "CredGetTargetInfoW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredGetTargetInfoW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x520U, "CredGetTargetInfoW[invalid_handle_scratch]");
    // sechost!CredMarshalCredentialA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredMarshalCredentialA(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<void*>(1U), bank.Scratch<char**>(2U)), 0x0ULL, false, 0x57U, "CredMarshalCredentialA[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredMarshalCredentialA(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<char**>(2U, 32U)), 0x0ULL, false, 0x57U, "CredMarshalCredentialA[calib_typed_sized32]");
}

TEST(Func_Cap3_SecHost, Group_03)
{
    RaiiBank bank;
    // sechost!CredMarshalCredentialW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredMarshalCredentialW(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<void*>(1U), bank.Scratch<wchar_t**>(2U)), 0x0ULL, false, 0x57U, "CredMarshalCredentialW[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredMarshalCredentialW(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<wchar_t**>(2U, 32U)), 0x0ULL, false, 0x57U, "CredMarshalCredentialW[calib_typed_sized32]");
    // sechost!CredParseUserNameWithType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredParseUserNameWithType(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0xC0000062ULL, false, 0x0U, "CredParseUserNameWithType[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredParseUserNameWithType(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::int32_t*>(3U)), 0x0ULL, false, 0x57U, "CredParseUserNameWithType[calib_typed_alpha_cap256]");
    // sechost!CredProfileLoadedEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredProfileLoadedEx(FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "CredProfileLoadedEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredProfileLoadedEx(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "CredProfileLoadedEx[alt_flags_invalid]");
    // sechost!CredProtectA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredProtectA(FromBits<std::int32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "CredProtectA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredProtectA(FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U)), 0x1ULL, false, 0x0U, "CredProtectA[invalid_handle_scratch]");
    // sechost!CredProtectEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredProtectEx(FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "CredProtectEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredProtectEx(FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U)), 0x1ULL, false, 0x0U, "CredProtectEx[invalid_handle_scratch]");
    // sechost!CredReadA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x520U, "CredReadA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x520U, "CredReadA[invalid_handle_scratch]");
    // sechost!CredReadByTokenHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadByTokenHandle(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kAlphaAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x5U, "CredReadByTokenHandle[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadByTokenHandle(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x5U, "CredReadByTokenHandle[calib_typed_scratch]");
    // sechost!CredReadDomainCredentialsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadDomainCredentialsA(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<void**>(3U)), 0x0ULL, false, 0x57U, "CredReadDomainCredentialsA[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadDomainCredentialsA(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void**>(3U)), 0x0ULL, false, 0x57U, "CredReadDomainCredentialsA[calib_typed_scratch]");
    // sechost!CredReadDomainCredentialsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadDomainCredentialsW(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<void**>(3U)), 0x0ULL, false, 0x57U, "CredReadDomainCredentialsW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadDomainCredentialsW(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void**>(3U)), 0x0ULL, false, 0x57U, "CredReadDomainCredentialsW[calib_typed_scratch]");
    // sechost!CredReadW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x520U, "CredReadW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x520U, "CredReadW[invalid_handle_scratch]");
    // sechost!CredRestoreCredentials
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredRestoreCredentials(FromPtr<const char*>(kSampleAnsi), InvalidHandle<HLOCAL>(), FromBits<std::size_t>(0ULL), FromBits<char>(0ULL)), 0x0ULL, false, 0x520U, "CredRestoreCredentials[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredRestoreCredentials(FromPtr<const char*>(kEmptyAnsi), InvalidHandle<HLOCAL>(), FromBits<std::size_t>(0ULL), FromBits<char>(0ULL)), 0x0ULL, false, 0x520U, "CredRestoreCredentials[invalid_handle_scratch]");
    // sechost!CredUnmarshalCredentialA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredUnmarshalCredentialA(FromBits<const char*>(0ULL), FromBits<const void*>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x57U, "CredUnmarshalCredentialA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredUnmarshalCredentialA(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x0ULL, false, 0x57U, "CredUnmarshalCredentialA[calib_typed_alpha_cap256]");
    // sechost!CredUnmarshalCredentialW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredUnmarshalCredentialW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x0ULL, false, 0x57U, "CredUnmarshalCredentialW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredUnmarshalCredentialW(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x0ULL, false, 0x57U, "CredUnmarshalCredentialW[calib_typed_scratch]");
    // sechost!CredUnprotectA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredUnprotectA(FromBits<std::int32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x57U, "CredUnprotectA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredUnprotectA(FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x1ULL, false, 0x57U, "CredUnprotectA[invalid_handle_scratch]");
    // sechost!CredUnprotectEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredUnprotectEx(FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x57U, "CredUnprotectEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredUnprotectEx(FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x1ULL, false, 0x57U, "CredUnprotectEx[invalid_handle_scratch]");
    // sechost!CredWriteA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteA(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x520U, "CredWriteA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteA(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x520U, "CredWriteA[invalid_handle_scratch]");
    // sechost!CredWriteDomainCredentialsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteDomainCredentialsA(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CredWriteDomainCredentialsA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteDomainCredentialsA(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x520U, "CredWriteDomainCredentialsA[invalid_handle_scratch]");
    // sechost!CredWriteDomainCredentialsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteDomainCredentialsW(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CredWriteDomainCredentialsW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteDomainCredentialsW(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x520U, "CredWriteDomainCredentialsW[invalid_handle_scratch]");
    // sechost!CredWriteW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteW(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x520U, "CredWriteW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteW(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x520U, "CredWriteW[invalid_handle_scratch]");
    // sechost!CredpConvertCredential
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredpConvertCredential(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "CredpConvertCredential[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredpConvertCredential(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "CredpConvertCredential[invalid_handle_scratch]");
    // sechost!CredpConvertOneCredentialSize
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCredpConvertOneCredentialSize(FromBits<std::int32_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U)), { 0x58ULL, 0x38ULL }, "CredpConvertOneCredentialSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCredpConvertOneCredentialSize(FromBits<std::int32_t>(1ULL), bank.Scratch<const void*>(1U)), { 0x58ULL, 0x38ULL }, "CredpConvertOneCredentialSize[alt_flags_1]");
    // sechost!CredpConvertTargetInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredpConvertTargetInfo(FromBits<std::int32_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x0U, "CredpConvertTargetInfo[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredpConvertTargetInfo(FromBits<std::int32_t>(1ULL), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x0U, "CredpConvertTargetInfo[alt_flags_1]");
    // sechost!CredpEncodeSecret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredpEncodeSecret(FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::size_t>(kScratchBytes), bank.Scratch<void*>(3U), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x0U, "CredpEncodeSecret[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredpEncodeSecret(FromBits<std::int32_t>(1ULL), bank.Scratch<void*>(1U), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x0U, "CredpEncodeSecret[alt_flags_1]");
    // sechost!DecodeAttributeName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDecodeAttributeName(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DecodeAttributeName[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDecodeAttributeName(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "DecodeAttributeName[calib_typed_scratch]");
    // sechost!DeleteIsolationContainer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteIsolationContainer(FromBits<const std::uint16_t*>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<const std::uint16_t*>(0ULL)), 0x0ULL, false, 0xD000000DU, "DeleteIsolationContainer[null_zero]");
}

TEST(Func_Cap3_SecHost, Group_04)
{
    RaiiBank bank;
    // sechost!DeleteService
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteService(FromBits<SC_HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "DeleteService[null_zero]");
    // sechost!EnableTraceEx2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableTraceEx2(FromBits<std::uint64_t>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL), InvalidHandle<std::uint64_t>(), InvalidHandle<std::uint64_t>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "EnableTraceEx2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableTraceEx2(FromBits<std::uint64_t>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL), InvalidHandle<std::uint64_t>(), InvalidHandle<std::uint64_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U)), 0x57ULL, false, 0x0U, "EnableTraceEx2[invalid_handle_scratch]");
    // sechost!EncodeAttributeName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEncodeAttributeName(FromBits<std::uint16_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "EncodeAttributeName[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEncodeAttributeName(bank.Scratch<std::uint16_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "EncodeAttributeName[calib_typed_scratch]");
    // sechost!EnumDependentServicesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDependentServicesW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<ENUM_SERVICE_STATUSW*>(2U, 64U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), bank.OutLen<std::uint32_t*>(5U, kScratchBytes)), 0x0ULL, false, 0x6U, "EnumDependentServicesW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDependentServicesW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<ENUM_SERVICE_STATUSW*>(2U, 32U), FromBits<std::uint32_t>(16ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x0ULL, false, 0x6U, "EnumDependentServicesW[calib_inv_h_sized32]");
    // sechost!EnumerateIdentityProviders
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateIdentityProviders(bank.Scratch<std::uint64_t*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "EnumerateIdentityProviders[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateIdentityProviders(bank.Scratch<std::uint64_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "EnumerateIdentityProviders[invalid_handle_scratch]");
    // sechost!EventAccessControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventAccessControl(InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL)), 0x57ULL, false, 0x57U, "EventAccessControl[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventAccessControl(InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL)), 0x539ULL, false, 0x539U, "EventAccessControl[invalid_handle_scratch]");
    // sechost!EventAccessQuery
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventAccessQuery(FromBits<GUID*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x57ULL, false, 0x57U, "EventAccessQuery[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventAccessQuery(bank.Scratch<GUID*>(0U), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0xEAULL, false, 0xEAU, "EventAccessQuery[invalid_handle_scratch]");
    // sechost!EventAccessRemove
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventAccessRemove(FromBits<GUID*>(0ULL)), 0x57ULL, false, 0x57U, "EventAccessRemove[calib_null_zero]");
    // sechost!GetDefaultIdentityProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDefaultIdentityProvider(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "GetDefaultIdentityProvider[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDefaultIdentityProvider(bank.SizedStruct<void*>(0U, 32U)), 0x0ULL, false, 0x0U, "GetDefaultIdentityProvider[calib_typed_sized32]");
    // sechost!GetDigitFromChar
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDigitFromChar(FromBits<std::uint16_t>(1ULL), bank.Scratch<std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "GetDigitFromChar[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDigitFromChar(FromBits<std::uint16_t>(0ULL), bank.Scratch<std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "GetDigitFromChar[calib_NullOrEmpty]");
    // sechost!GetEmbeddedContainerIsolationPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEmbeddedContainerIsolationPolicy(bank.Scratch<void*>(0U), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "GetEmbeddedContainerIsolationPolicy[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEmbeddedContainerIsolationPolicy(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "GetEmbeddedContainerIsolationPolicy[calib_null_zero]");
    // sechost!GetEmbeddedImageMitigationPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEmbeddedImageMitigationPolicy(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::int32_t*>(3U, 0ULL)), 0xC000000DULL, false, 0x0U, "GetEmbeddedImageMitigationPolicy[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEmbeddedImageMitigationPolicy(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "GetEmbeddedImageMitigationPolicy[calib_null_zero]");
    // sechost!GetIdentityProviderInfoByGUID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIdentityProviderInfoByGUID(FromBits<std::uint64_t*>(0ULL), FromBits<HLOCAL>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetIdentityProviderInfoByGUID[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIdentityProviderInfoByGUID(bank.Scratch<std::uint64_t*>(0U), FromBits<HLOCAL>(0ULL), bank.Scratch<std::uint32_t*>(2U)), 0x491ULL, false, 0x0U, "GetIdentityProviderInfoByGUID[calib_scratch_cap_256]");
    // sechost!GetIdentityProviderInfoByName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIdentityProviderInfoByName(bank.Scratch<wchar_t*>(0U), FromBits<HLOCAL>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x491ULL, false, 0x0U, "GetIdentityProviderInfoByName[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIdentityProviderInfoByName(FromBits<wchar_t*>(0ULL), FromBits<HLOCAL>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetIdentityProviderInfoByName[calib_null_zero]");
    // sechost!GetOperandValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOperandValue(bank.Scratch<wchar_t*>(0U), FromBits<char>(1ULL), FromBits<char>(1ULL), bank.Scratch<void*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), InvalidHandle<HLOCAL>(), FromBits<char>(1ULL)), 0x538ULL, false, 0x0U, "GetOperandValue[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOperandValue(bank.Scratch<wchar_t*>(0U), FromBits<char>(0ULL), FromBits<char>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), FromBits<HLOCAL>(0ULL), FromBits<char>(0ULL)), 0x538ULL, false, 0x0U, "GetOperandValue[calib_scratch_cap_256]");
    // sechost!GetOperatorCodeAtIndex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOperatorCodeAtIndex(FromBits<std::int32_t>(0ULL)), 0x87ULL, false, 0x0U, "GetOperatorCodeAtIndex[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetOperatorCodeAtIndex(FromBits<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), { 0xCCULL, 0x19ULL }, "GetOperatorCodeAtIndex[calib_scalar_neg42]");
    // sechost!GetOperatorIndexByToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOperatorIndexByToken(FromBits<char>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "GetOperatorIndexByToken[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOperatorIndexByToken(FromBits<char>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0xFFFFFFFFULL, false, 0x0U, "GetOperatorIndexByToken[calib_scalar_neg42]");
    // sechost!GetOperatorUnaryAtIndex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOperatorUnaryAtIndex(FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "GetOperatorUnaryAtIndex[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetOperatorUnaryAtIndex(FromBits<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), { 0xCCULL, 0x1AULL }, "GetOperatorUnaryAtIndex[calib_scalar_neg42]");
    // sechost!GetPrintableOperandValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPrintableOperandValue(FromBits<std::uint8_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<HLOCAL>(0ULL), FromBits<char>(0ULL)), 0x57ULL, false, 0x0U, "GetPrintableOperandValue[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPrintableOperandValue(bank.Scratch<std::uint8_t*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<std::int32_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<HLOCAL>(0ULL), FromBits<char>(0ULL)), 0x57ULL, false, 0x0U, "GetPrintableOperandValue[calib_scratch_cap_256]");
    // sechost!GetServiceDirectory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetServiceDirectory(InvalidHandle<SERVICE_STATUS_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x6ULL, false, 0x0U, "GetServiceDirectory[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetServiceDirectory(FromBits<SERVICE_STATUS_HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetServiceDirectory[calib_null_zero]");
    // sechost!GetServiceDisplayNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetServiceDisplayNameW(InvalidHandle<SC_HANDLE>(), FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "GetServiceDisplayNameW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetServiceDisplayNameW(InvalidHandle<SC_HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetServiceDisplayNameW[calib_inv_h_scratch]");
    // sechost!GetServiceProcessToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetServiceProcessToken(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "GetServiceProcessToken[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetServiceProcessToken(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "GetServiceProcessToken[calib_scalar_neg42]");
    // sechost!GetServiceRegistryStateKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetServiceRegistryStateKey(InvalidHandle<SERVICE_STATUS_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(3U)), 0x6ULL, false, 0x0U, "GetServiceRegistryStateKey[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetServiceRegistryStateKey(FromBits<SERVICE_STATUS_HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL)), 0x57ULL, false, 0x0U, "GetServiceRegistryStateKey[calib_null_zero]");
    // sechost!GetSharedServiceDirectory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSharedServiceDirectory(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x6ULL, false, 0x0U, "GetSharedServiceDirectory[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSharedServiceDirectory(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetSharedServiceDirectory[calib_invalid_handle_zero]");
    // sechost!GetSharedServiceRegistryStateKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSharedServiceRegistryStateKey(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(3U)), 0x6ULL, false, 0x0U, "GetSharedServiceRegistryStateKey[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSharedServiceRegistryStateKey(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL)), 0x57ULL, false, 0x0U, "GetSharedServiceRegistryStateKey[calib_invalid_handle_zero]");
}

TEST(Func_Cap3_SecHost, Group_05)
{
    RaiiBank bank;
    // sechost!I_QueryTagInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_QueryTagInformation(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x57ULL, false, 0x0U, "I_QueryTagInformation[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_QueryTagInformation(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "I_QueryTagInformation[null_zero]");
    // sechost!I_ScBroadcastServiceControlMessage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScBroadcastServiceControlMessage(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x6C6ULL, false, 0x0U, "I_ScBroadcastServiceControlMessage[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScBroadcastServiceControlMessage(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "I_ScBroadcastServiceControlMessage[null_zero]");
    // sechost!I_ScIsSecurityProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScIsSecurityProcess(), 0x0ULL, false, 0x0U, "I_ScIsSecurityProcess[zero_arg_idempotent]");
    // sechost!I_ScPnPGetServiceName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScPnPGetServiceName(bank.Scratch<char*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(1ULL)), 0x43BULL, false, 0x0U, "I_ScPnPGetServiceName[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScPnPGetServiceName(bank.Scratch<char*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x43BULL, false, 0x0U, "I_ScPnPGetServiceName[invalid_handle_scratch]");
    // sechost!I_ScQueryServiceConfig
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScQueryServiceConfig(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 256U)), 0x6ULL, false, 0x0U, "I_ScQueryServiceConfig[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScQueryServiceConfig(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x6ULL, false, 0x0U, "I_ScQueryServiceConfig[calib_invalid_handle_scratch]");
    // sechost!I_ScRegisterDeviceNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScRegisterDeviceNotification(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x6U, "I_ScRegisterDeviceNotification[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScRegisterDeviceNotification(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x3ECU, "I_ScRegisterDeviceNotification[invalid_handle_scratch]");
    // sechost!I_ScRegisterPreshutdownRestart
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScRegisterPreshutdownRestart(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1E7ULL, false, 0x0U, "I_ScRegisterPreshutdownRestart[null_zero]");
    // sechost!I_ScReparseServiceDatabase
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScReparseServiceDatabase(FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x0U, "I_ScReparseServiceDatabase[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScReparseServiceDatabase(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x57ULL, false, 0x0U, "I_ScReparseServiceDatabase[alt_flags_invalid]");
    // sechost!I_ScRpcBindA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScRpcBindA(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "I_ScRpcBindA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScRpcBindA(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "I_ScRpcBindA[alt_flags_invalid]");
    // sechost!I_ScSendPnPMessage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScSendPnPMessage(FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "I_ScSendPnPMessage[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScSendPnPMessage(FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<std::uint32_t*>(5U)), 0x57ULL, false, 0x0U, "I_ScSendPnPMessage[invalid_handle_scratch]");
    // sechost!I_ScSendTSMessage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScSendTSMessage(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x6C6ULL, false, 0x0U, "I_ScSendTSMessage[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScSendTSMessage(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "I_ScSendTSMessage[null_zero]");
    // sechost!I_ScSetServiceBitsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScSetServiceBitsA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), bank.Scratch<char*>(4U)), 0x0ULL, false, 0x32U, "I_ScSetServiceBitsA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScSetServiceBitsA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(4U)), 0x0ULL, false, 0x32U, "I_ScSetServiceBitsA[invalid_handle_scratch]");
    // sechost!I_ScSetServiceBitsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScSetServiceBitsW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint16_t*>(4U)), 0x0ULL, false, 0x6U, "I_ScSetServiceBitsW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScSetServiceBitsW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(4U)), 0x0ULL, false, 0x6U, "I_ScSetServiceBitsW[invalid_handle_scratch]");
    // sechost!I_ScUnregisterDeviceNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScUnregisterDeviceNotification(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "I_ScUnregisterDeviceNotification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScUnregisterDeviceNotification(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x6U, "I_ScUnregisterDeviceNotification[null_ptr_invalid_flag]");
    // sechost!I_ScValidatePnPService
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScValidatePnPService(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint64_t*>(3U)), 0x6BDULL, false, 0x0U, "I_ScValidatePnPService[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScValidatePnPService(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint64_t*>(3U)), 0x1E7ULL, false, 0x0U, "I_ScValidatePnPService[invalid_handle_scratch]");
    // sechost!IsArrayType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsArrayType(FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x0U, "IsArrayType[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsArrayType(FromBits<std::uint8_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "IsArrayType[calib_scalar_neg42]");
    // sechost!IsValueSizeFixed
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValueSizeFixed(FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x0U, "IsValueSizeFixed[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValueSizeFixed(FromBits<std::uint8_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "IsValueSizeFixed[calib_scalar_neg42]");
    // sechost!LocalGetConditionForString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalGetConditionForString(FromBits<wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void**>(0ULL), bank.OutLen<std::size_t*>(3U, 0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), InvalidHandle<HLOCAL>(), FromBits<char>(0ULL), FromBits<char>(0ULL)), 0x57ULL, false, 0x0U, "LocalGetConditionForString[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalGetConditionForString(bank.Scratch<wchar_t*>(0U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void**>(2U), bank.OutLen<std::size_t*>(3U, 0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), InvalidHandle<HLOCAL>(), FromBits<char>(0ULL), FromBits<char>(0ULL)), 0x57ULL, false, 0x0U, "LocalGetConditionForString[invalid_handle_scratch]");
    // sechost!LocalGetReferencedTokenTypesForCondition
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalGetReferencedTokenTypesForCondition(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(2U)), 0x325ULL, false, 0x0U, "LocalGetReferencedTokenTypesForCondition[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalGetReferencedTokenTypesForCondition(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U)), 0x57ULL, false, 0x0U, "LocalGetReferencedTokenTypesForCondition[invalid_handle_scratch]");
    // sechost!LocalGetSidForString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalGetSidForString(FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t**>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<char>(0ULL)), 0x57ULL, false, 0x0U, "LocalGetSidForString[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalGetSidForString(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), bank.Scratch<wchar_t**>(2U), bank.Scratch<std::uint8_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<char>(0ULL)), 0x534ULL, false, 0x0U, "LocalGetSidForString[invalid_handle_scratch]");
    // sechost!LocalGetStringForCondition
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalGetStringForCondition(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), InvalidHandle<HLOCAL>(), FromBits<char>(0ULL)), 0x57ULL, false, 0x0U, "LocalGetStringForCondition[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalGetStringForCondition(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), InvalidHandle<HLOCAL>(), FromBits<char>(0ULL)), 0x57ULL, false, 0x0U, "LocalGetStringForCondition[invalid_handle_scratch]");
    // sechost!LocalGetStringForRelativeAttribute
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalGetStringForRelativeAttribute(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), InvalidHandle<HLOCAL>(), FromBits<char>(0ULL), bank.OutLen<std::size_t*>(6U, 0ULL)), 0x57ULL, false, 0x0U, "LocalGetStringForRelativeAttribute[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalGetStringForRelativeAttribute(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), InvalidHandle<HLOCAL>(), FromBits<char>(0ULL), bank.OutLen<std::size_t*>(6U, 0ULL)), 0x57ULL, false, 0x0U, "LocalGetStringForRelativeAttribute[invalid_handle_scratch]");
    // sechost!LocalRpcBindingCreateWithSecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalRpcBindingCreateWithSecurity(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "LocalRpcBindingCreateWithSecurity[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalRpcBindingCreateWithSecurity(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(4U)), 0x80070490ULL, false, 0x0U, "LocalRpcBindingCreateWithSecurity[invalid_handle_scratch]");
    // sechost!LocalRpcBindingSetAuthInfoEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalRpcBindingSetAuthInfoEx(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "LocalRpcBindingSetAuthInfoEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalRpcBindingSetAuthInfoEx(InvalidHandle<void*>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x80070490ULL, false, 0x0U, "LocalRpcBindingSetAuthInfoEx[calib_invalid_handle_scratch]");
    // sechost!LookupAccountNameLocalA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountNameLocalA(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x534U, "LookupAccountNameLocalA[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountNameLocalA(FromPtr<const char*>(kSampleAnsi), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x534U, "LookupAccountNameLocalA[calib_typed_scratch]");
}

TEST(Func_Cap3_SecHost, Group_06)
{
    RaiiBank bank;
    // sechost!LookupAccountNameLocalW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountNameLocalW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x534U, "LookupAccountNameLocalW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountNameLocalW(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x534U, "LookupAccountNameLocalW[calib_typed_scratch]");
    // sechost!LookupAccountSidLocalA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountSidLocalA(bank.Scratch<void*>(0U), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x57U, "LookupAccountSidLocalA[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountSidLocalA(bank.Scratch<void*>(0U), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x57U, "LookupAccountSidLocalA[calib_typed_scratch]");
    // sechost!LookupAccountSidLocalW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountSidLocalW(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x57U, "LookupAccountSidLocalW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountSidLocalW(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x57U, "LookupAccountSidLocalW[calib_typed_scratch]");
    // sechost!LsaAddAccountRights
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaAddAccountRights(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0xC0030004ULL, false, 0x0U, "LsaAddAccountRights[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaAddAccountRights(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0xC0030004ULL, false, 0x0U, "LsaAddAccountRights[invalid_handle_scratch]");
    // sechost!LsaClose
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaClose(FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaClose[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaClose(InvalidHandle<void*>()), 0xC0000008ULL, false, 0x0U, "LsaClose[calib_invalid_handle_zero]");
    // sechost!LsaCreateSecret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaCreateSecret(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaCreateSecret[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaCreateSecret(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaCreateSecret[alt_flags_invalid]");
    // sechost!LsaDelete
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaDelete(FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaDelete[null_zero]");
    // sechost!LsaEnumerateAccountRights
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumerateAccountRights(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0xC0000008ULL, false, 0x0U, "LsaEnumerateAccountRights[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumerateAccountRights(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0xC0030004ULL, false, 0x0U, "LsaEnumerateAccountRights[invalid_handle_scratch]");
    // sechost!LsaEnumerateAccountsWithUserRight
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumerateAccountsWithUserRight(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0xC0000008ULL, false, 0x0U, "LsaEnumerateAccountsWithUserRight[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumerateAccountsWithUserRight(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0xC0030004ULL, false, 0x0U, "LsaEnumerateAccountsWithUserRight[invalid_handle_scratch]");
    // sechost!LsaICLookupNames
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaICLookupNames(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::int32_t>(0ULL), FromBits<char>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(9U)), 0xC0030004ULL, false, 0x0U, "LsaICLookupNames[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaICLookupNames(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::int32_t>(1ULL), FromBits<char>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(9U)), 0xC0030004ULL, false, 0x0U, "LsaICLookupNames[alt_flags_1]");
    // sechost!LsaICLookupNamesWithCreds
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaICLookupNamesWithCreds(FromBits<const wchar_t*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaICLookupNamesWithCreds[calib_null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeLsaICLookupNamesWithCreds(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(4U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::uint64_t*>(8U, 32U), bank.SizedStruct<std::uint64_t*>(9U, 32U), FromBits<std::int32_t>(0ULL), bank.SizedStruct<std::uint32_t*>(11U, 32U)), { 0xC0020017ULL, 0xC0030009ULL }, "LsaICLookupNamesWithCreds[calib_typed_sized32]");
    // sechost!LsaICLookupSids
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaICLookupSids(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaICLookupSids[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaICLookupSids(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint32_t*>(8U)), 0xC000000DULL, false, 0x0U, "LsaICLookupSids[calib_invalid_handle_scratch]");
    // sechost!LsaICLookupSidsWithCreds
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaICLookupSidsWithCreds(FromBits<const wchar_t*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaICLookupSidsWithCreds[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaICLookupSidsWithCreds(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(11U)), 0xC000000DULL, false, 0x0U, "LsaICLookupSidsWithCreds[calib_typed_alpha_cap256]");
    // sechost!LsaLookupFreeMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupFreeMemory(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "LsaLookupFreeMemory[calib_null_zero]");
    // sechost!LsaLookupGetDomainInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupGetDomainInfo(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void**>(0ULL)), 0xC0030004ULL, false, 0x0U, "LsaLookupGetDomainInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupGetDomainInfo(InvalidHandle<void*>(), FromBits<std::int32_t>(0ULL), bank.Scratch<void**>(2U)), 0xC0030005ULL, false, 0x0U, "LsaLookupGetDomainInfo[calib_invalid_handle_scratch]");
    // sechost!LsaLookupManageSidNameMapping
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupManageSidNameMapping(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(2U)), 0xC0020022ULL, false, 0x0U, "LsaLookupManageSidNameMapping[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupManageSidNameMapping(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(2U)), 0xC0030009ULL, false, 0x0U, "LsaLookupManageSidNameMapping[invalid_handle_scratch]");
    // sechost!LsaLookupNames2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupNames2(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0xC0030004ULL, false, 0x0U, "LsaLookupNames2[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupNames2(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaLookupNames2[null_zero]");
    // sechost!LsaLookupOpenLocalPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupOpenLocalPolicy(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "LsaLookupOpenLocalPolicy[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupOpenLocalPolicy(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "LsaLookupOpenLocalPolicy[alt_flags_invalid]");
    // sechost!LsaLookupSids
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupSids(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaLookupSids[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupSids(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "LsaLookupSids[calib_invalid_handle_scratch]");
    // sechost!LsaLookupSids2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupSids2(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaLookupSids2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupSids2(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0xC000000DULL, false, 0x0U, "LsaLookupSids2[calib_invalid_handle_scratch]");
    // sechost!LsaLookupTranslateNames
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupTranslateNames(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaLookupTranslateNames[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupTranslateNames(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(3U), bank.Scratch<void**>(4U), bank.Scratch<void**>(5U)), 0xC0030005ULL, false, 0x0U, "LsaLookupTranslateNames[calib_invalid_handle_scratch]");
    // sechost!LsaLookupTranslateSids
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupTranslateSids(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaLookupTranslateSids[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupTranslateSids(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U), bank.Scratch<void**>(3U), bank.Scratch<void**>(4U)), 0xC000000DULL, false, 0x0U, "LsaLookupTranslateSids[calib_invalid_handle_scratch]");
    // sechost!LsaLookupUserAccountType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupUserAccountType(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0xC000000DULL, false, 0x0U, "LsaLookupUserAccountType[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupUserAccountType(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<std::uint32_t*>(1U, 32U)), 0xC000000DULL, false, 0x0U, "LsaLookupUserAccountType[calib_typed_sized32]");
    // sechost!LsaOpenPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenPolicy(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(3U)), 0x0ULL, false, 0x0U, "LsaOpenPolicy[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenPolicy(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(3U)), 0xC0000022ULL, false, 0x0U, "LsaOpenPolicy[alt_flags_invalid]");
    // sechost!LsaOpenSecret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenSecret(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaOpenSecret[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenSecret(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaOpenSecret[alt_flags_invalid]");
}

TEST(Func_Cap3_SecHost, Group_07)
{
    RaiiBank bank;
    // sechost!LsaQueryInformationPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryInformationPolicy(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(2U)), 0xC0030004ULL, false, 0x0U, "LsaQueryInformationPolicy[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryInformationPolicy(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0xC0030004ULL, false, 0x0U, "LsaQueryInformationPolicy[invalid_handle_scratch]");
    // sechost!LsaQuerySecret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQuerySecret(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<LARGE_INTEGER*>(2U), bank.Scratch<void*>(3U), bank.Scratch<LARGE_INTEGER*>(4U)), 0xC0020003ULL, false, 0x0U, "LsaQuerySecret[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQuerySecret(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<LARGE_INTEGER*>(0ULL), FromBits<void*>(0ULL), FromBits<LARGE_INTEGER*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaQuerySecret[null_zero]");
    // sechost!LsaRemoveAccountRights
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaRemoveAccountRights(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaRemoveAccountRights[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaRemoveAccountRights(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC0000008ULL, false, 0x0U, "LsaRemoveAccountRights[null_ptr_flag1]");
    // sechost!LsaRetrievePrivateData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaRetrievePrivateData(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xC0030009ULL, false, 0x0U, "LsaRetrievePrivateData[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaRetrievePrivateData(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaRetrievePrivateData[null_zero]");
    // sechost!LsaSetInformationPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetInformationPolicy(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0xC0030004ULL, false, 0x0U, "LsaSetInformationPolicy[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetInformationPolicy(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0xC0030004ULL, false, 0x0U, "LsaSetInformationPolicy[invalid_handle_scratch]");
    // sechost!LsaSetSecret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetSecret(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xC0020003ULL, false, 0x0U, "LsaSetSecret[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetSecret(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetSecret[null_zero]");
    // sechost!LsaStorePrivateData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaStorePrivateData(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xC0030009ULL, false, 0x0U, "LsaStorePrivateData[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaStorePrivateData(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaStorePrivateData[null_zero]");
    // sechost!NotifyServiceStatusChange
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyServiceStatusChange(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "NotifyServiceStatusChange[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyServiceStatusChange(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "NotifyServiceStatusChange[invalid_handle_scratch]");
    // sechost!NotifyServiceStatusChangeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyServiceStatusChangeA(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "NotifyServiceStatusChangeA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyServiceStatusChangeA(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "NotifyServiceStatusChangeA[invalid_handle_scratch]");
    // sechost!NotifyServiceStatusChangeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyServiceStatusChangeW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "NotifyServiceStatusChangeW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyServiceStatusChangeW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "NotifyServiceStatusChangeW[invalid_handle_scratch]");
    // sechost!OpenSCManagerA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenSCManagerA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6BAU, "OpenSCManagerA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenSCManagerA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x7BU, "OpenSCManagerA[alt_flags_1]");
    // sechost!OpenServiceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenServiceA(FromBits<SC_HANDLE>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "OpenServiceA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenServiceA(InvalidHandle<SC_HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "OpenServiceA[calib_invalid_handle_scratch]");
    // sechost!OpenTraceFromBufferStream
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenTraceFromBufferStream(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceFromBufferStream[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenTraceFromBufferStream(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceFromBufferStream[invalid_handle_scratch]");
    // sechost!OpenTraceFromFile
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenTraceFromFile(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceFromFile[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenTraceFromFile(FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceFromFile[calib_nonexistent_path]");
    // sechost!OpenTraceFromRealTimeLogger
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenTraceFromRealTimeLogger(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceFromRealTimeLogger[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenTraceFromRealTimeLogger(FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceFromRealTimeLogger[calib_nonexistent_path]");
    // sechost!OpenTraceFromRealTimeLoggerWithAllocationOptions
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenTraceFromRealTimeLoggerWithAllocationOptions(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(1U), FromBits<std::uintptr_t>(0ULL), InvalidHandle<HANDLE>(), bank.Scratch<void*>(4U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceFromRealTimeLoggerWithAllocationOptions[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenTraceFromRealTimeLoggerWithAllocationOptions(FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<const void*>(1U), FromBits<std::uintptr_t>(0ULL), InvalidHandle<HANDLE>(), bank.Scratch<void*>(4U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceFromRealTimeLoggerWithAllocationOptions[calib_nonexistent_path]");
    // sechost!OpenTraceW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenTraceW(bank.Scratch<void*>(0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenTraceW(FromBits<void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceW[null_zero]");
    // sechost!ProcessTrace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcessTrace(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<FILETIME*>(2U), bank.Scratch<FILETIME*>(3U)), 0x6ULL, false, 0x0U, "ProcessTrace[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcessTrace(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<FILETIME*>(2U), bank.Scratch<FILETIME*>(3U)), 0x18ULL, false, 0x0U, "ProcessTrace[invalid_handle_scratch]");
    // sechost!ProcessTraceAddBufferToBufferStream
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcessTraceAddBufferToBufferStream(InvalidHandle<std::uint64_t>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "ProcessTraceAddBufferToBufferStream[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcessTraceAddBufferToBufferStream(InvalidHandle<std::uint64_t>(), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "ProcessTraceAddBufferToBufferStream[invalid_handle_scratch]");
    // sechost!QueryAllTracesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryAllTracesA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "QueryAllTracesA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryAllTracesA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(2U, kScratchBytes)), 0x57ULL, false, 0x0U, "QueryAllTracesA[calib_scratch_cap_256]");
    // sechost!QueryAllTracesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryAllTracesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "QueryAllTracesW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryAllTracesW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(2U, kScratchBytes)), 0x57ULL, false, 0x0U, "QueryAllTracesW[calib_scratch_cap_256]");
    // sechost!QueryLocalUserServiceName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryLocalUserServiceName(FromBits<std::uintptr_t>(0ULL), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x57ULL, false, 0x0U, "QueryLocalUserServiceName[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryLocalUserServiceName(FromBits<std::uintptr_t>(0ULL), bank.Scratch<char*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x57ULL, false, 0x0U, "QueryLocalUserServiceName[calib_scratch_zero_len]");
    // sechost!QueryServiceConfig2W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceConfig2W(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x7CU, "QueryServiceConfig2W[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceConfig2W(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x7CU, "QueryServiceConfig2W[calib_invalid_handle_zero]");
    // sechost!QueryServiceConfigW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceConfigW(InvalidHandle<SC_HANDLE>(), bank.Scratch<QUERY_SERVICE_CONFIGW*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "QueryServiceConfigW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceConfigW(InvalidHandle<SC_HANDLE>(), FromBits<QUERY_SERVICE_CONFIGW*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "QueryServiceConfigW[calib_invalid_handle_zero]");
    // sechost!QueryServiceStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceStatus(InvalidHandle<SC_HANDLE>(), FromBits<SERVICE_STATUS*>(0ULL)), 0x0ULL, false, 0x6U, "QueryServiceStatus[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceStatus(InvalidHandle<SC_HANDLE>(), bank.Scratch<SERVICE_STATUS*>(1U)), 0x0ULL, false, 0x6U, "QueryServiceStatus[calib_invalid_handle_scratch]");
}

TEST(Func_Cap3_SecHost, Group_08)
{
    RaiiBank bank;
    // sechost!QueryServiceStatusEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceStatusEx(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x7AU, "QueryServiceStatusEx[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceStatusEx(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint8_t*>(2U, 64U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x0ULL, false, 0x6U, "QueryServiceStatusEx[calib_inv_h_scratch]");
    // sechost!QueryTraceProcessingHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryTraceProcessingHandle(InvalidHandle<std::uint64_t>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x6ULL, false, 0x0U, "QueryTraceProcessingHandle[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryTraceProcessingHandle(InvalidHandle<std::uint64_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(6U, kScratchBytes)), 0x6ULL, false, 0x0U, "QueryTraceProcessingHandle[sized_scratch_buf]");
    // sechost!QueryTransientObjectSecurityDescriptor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryTransientObjectSecurityDescriptor(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U)), 0xC0000034ULL, false, 0x0U, "QueryTransientObjectSecurityDescriptor[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryTransientObjectSecurityDescriptor(FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "QueryTransientObjectSecurityDescriptor[calib_null_zero]");
    // sechost!QueryUserServiceName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryUserServiceName(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x57ULL, false, 0x0U, "QueryUserServiceName[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryUserServiceName(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(3U), bank.Scratch<std::uint32_t*>(4U)), 0x57ULL, false, 0x0U, "QueryUserServiceName[calib_typed_scratch]");
    // sechost!QueryUserServiceNameForContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryUserServiceNameForContext(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint64_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x57ULL, false, 0x0U, "QueryUserServiceNameForContext[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryUserServiceNameForContext(FromBits<const wchar_t*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "QueryUserServiceNameForContext[calib_null_zero]");
    // sechost!RegisterTraceGuidsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTraceGuidsA(FromBits<void*>(0ULL), FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x57U, "RegisterTraceGuidsA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTraceGuidsA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(16ULL), bank.Scratch<void*>(4U), FromPtr<const char*>(kNonexistentAnsi), FromPtr<const char*>(kNonexistentAnsi), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x57U, "RegisterTraceGuidsA[opt_null_out]");
    // sechost!ReleaseIdentityProviderEnumContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleaseIdentityProviderEnumContext(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "ReleaseIdentityProviderEnumContext[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleaseIdentityProviderEnumContext(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "ReleaseIdentityProviderEnumContext[null_ptr_flag1]");
    // sechost!ReparseServiceConfig
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReparseServiceConfig(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x6ULL, false, 0x0U, "ReparseServiceConfig[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReparseServiceConfig(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x6ULL, false, 0x0U, "ReparseServiceConfig[alt_flags_invalid]");
    // sechost!RpcClientCapabilityCheck
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcClientCapabilityCheck(FromBits<wchar_t*>(1ULL)), 0x800706BDULL, false, 0x0U, "RpcClientCapabilityCheck[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRpcClientCapabilityCheck(FromBits<wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "RpcClientCapabilityCheck[calib_null_zero]");
    // sechost!ScSendSynchronousPowerMessage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScSendSynchronousPowerMessage(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "ScSendSynchronousPowerMessage[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScSendSynchronousPowerMessage(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "ScSendSynchronousPowerMessage[invalid_handle_scratch]");
    // sechost!SetLocalRpcServerInterfaceSecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLocalRpcServerInterfaceSecurity(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "SetLocalRpcServerInterfaceSecurity[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLocalRpcServerInterfaceSecurity(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U)), 0x80070490ULL, false, 0x0U, "SetLocalRpcServerInterfaceSecurity[invalid_handle_scratch]");
    // sechost!SetLocalRpcServerProtseqSecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLocalRpcServerProtseqSecurity(), 0x0ULL, false, 0x0U, "SetLocalRpcServerProtseqSecurity[zero_arg_idempotent]");
    // sechost!SetServiceObjectSecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetServiceObjectSecurity(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(2U, 64U)), 0x0ULL, false, 0x6U, "SetServiceObjectSecurity[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetServiceObjectSecurity(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x6U, "SetServiceObjectSecurity[calib_inv_h_sized32]");
    // sechost!SetServiceStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetServiceStatus(FromBits<SERVICE_STATUS_HANDLE>(1ULL), bank.Scratch<SERVICE_STATUS*>(1U)), 0x0ULL, false, 0x6U, "SetServiceStatus[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetServiceStatus(FromBits<SERVICE_STATUS_HANDLE>(0ULL), bank.Scratch<SERVICE_STATUS*>(1U)), 0x0ULL, false, 0x6U, "SetServiceStatus[invalid_handle_scratch]");
    // sechost!StartServiceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartServiceA(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<const char**>(0ULL)), 0x0ULL, false, 0x6U, "StartServiceA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartServiceA(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const char**>(2U)), 0x0ULL, false, 0x6U, "StartServiceA[invalid_handle_scratch]");
    // sechost!StartServiceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartServiceW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t**>(0ULL)), 0x0ULL, false, 0x6U, "StartServiceW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartServiceW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const wchar_t**>(2U)), 0x0ULL, false, 0x6U, "StartServiceW[invalid_handle_scratch]");
    // sechost!StartTraceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartTraceA(FromBits<std::uint64_t*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "StartTraceA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartTraceA(bank.Scratch<std::uint64_t*>(0U), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(2U)), 0x18ULL, false, 0x18U, "StartTraceA[invalid_handle_scratch]");
    // sechost!StartTraceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartTraceW(FromBits<std::uint64_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "StartTraceW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartTraceW(bank.Scratch<std::uint64_t*>(0U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U)), 0x18ULL, false, 0x18U, "StartTraceW[invalid_handle_scratch]");
    // sechost!StopTraceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStopTraceW(FromBits<std::uint64_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "StopTraceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStopTraceW(FromBits<std::uint64_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "StopTraceW[null_ptr_flag1]");
    // sechost!TraceConfigureLastBranchRecord
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceConfigureLastBranchRecord(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0x50CULL, false, 0x0U, "TraceConfigureLastBranchRecord[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceConfigureLastBranchRecord(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x1069ULL, false, 0x0U, "TraceConfigureLastBranchRecord[invalid_handle_scratch]");
    // sechost!TraceQueryInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceQueryInformation(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x32ULL, false, 0x0U, "TraceQueryInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceQueryInformation(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x32ULL, false, 0x0U, "TraceQueryInformation[null_zero]");
    // sechost!TraceSetInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceSetInformation(FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL)), 0x32ULL, false, 0x0U, "TraceSetInformation[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceSetInformation(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x32ULL, false, 0x0U, "TraceSetInformation[invalid_handle_scratch]");
    // sechost!WaitServiceState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWaitServiceState(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "WaitServiceState[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWaitServiceState(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "WaitServiceState[calib_invalid_handle_scratch]");
}
