/// @file Func_Cap3_AdvApi32.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `advapi32.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/AdvApi32Exports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::AdvApi32;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_AdvApi32, Group_01)
{
    RaiiBank bank;
    // advapi32!Ordinal_1000
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1000(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "Ordinal_1000[null_zero]");
    // advapi32!AbortSystemShutdownA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAbortSystemShutdownA(FromBits<char*>(0ULL)), 0x0ULL, false, 0x5U, "AbortSystemShutdownA[null_zero]");
    // advapi32!AbortSystemShutdownW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAbortSystemShutdownW(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x5U, "AbortSystemShutdownW[null_zero]");
    // advapi32!AccessCheck
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheck(FromBits<void*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "AccessCheck[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheck(bank.SizedStruct<void*>(0U, 256U), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.OutLen<std::uint32_t*>(5U, kScratchBytes), bank.Scratch<std::uint32_t*>(6U), bank.SizedStruct<std::int32_t*>(7U, 256U)), 0x0ULL, false, 0x6U, "AccessCheck[calib_typed_alpha_cap256]");
    // advapi32!AccessCheckAndAuditAlarmA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckAndAuditAlarmA(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<void*>(1U), bank.Scratch<char*>(2U), bank.Scratch<char*>(3U), bank.SizedStruct<void*>(4U, 256U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<GENERIC_MAPPING*>(6U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<std::uint32_t*>(8U), bank.SizedStruct<std::int32_t*>(9U, 256U), bank.Scratch<std::int32_t*>(10U)), 0x0ULL, false, 0x522U, "AccessCheckAndAuditAlarmA[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckAndAuditAlarmA(FromPtr<const char*>(kSampleAnsi), bank.Scratch<void*>(1U), bank.Scratch<char*>(2U), bank.Scratch<char*>(3U), bank.SizedStruct<void*>(4U, 256U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<GENERIC_MAPPING*>(6U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<std::uint32_t*>(8U), bank.SizedStruct<std::int32_t*>(9U, 256U), bank.Scratch<std::int32_t*>(10U)), 0x0ULL, false, 0x522U, "AccessCheckAndAuditAlarmA[calib_typed_scratch]");
    // advapi32!AccessCheckAndAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckAndAuditAlarmW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U), bank.Scratch<wchar_t*>(3U), bank.SizedStruct<void*>(4U, 256U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<GENERIC_MAPPING*>(6U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<std::uint32_t*>(8U), bank.SizedStruct<std::int32_t*>(9U, 256U), bank.Scratch<std::int32_t*>(10U)), 0x0ULL, false, 0x522U, "AccessCheckAndAuditAlarmW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckAndAuditAlarmW(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U), bank.Scratch<wchar_t*>(3U), bank.SizedStruct<void*>(4U, 256U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<GENERIC_MAPPING*>(6U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<std::uint32_t*>(8U), bank.SizedStruct<std::int32_t*>(9U, 256U), bank.Scratch<std::int32_t*>(10U)), 0x0ULL, false, 0x522U, "AccessCheckAndAuditAlarmW[calib_typed_scratch]");
    // advapi32!AccessCheckByType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByType(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<OBJECT_TYPE_LIST*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<GENERIC_MAPPING*>(0ULL), FromBits<PRIVILEGE_SET*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "AccessCheckByType[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByType(bank.SizedStruct<void*>(0U, 256U), bank.Scratch<void*>(1U), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<OBJECT_TYPE_LIST*>(4U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<GENERIC_MAPPING*>(6U), bank.Scratch<PRIVILEGE_SET*>(7U), bank.OutLen<std::uint32_t*>(8U, kScratchBytes), bank.Scratch<std::uint32_t*>(9U), bank.SizedStruct<std::int32_t*>(10U, 256U)), 0x0ULL, false, 0x6U, "AccessCheckByType[calib_typed_alpha_cap256]");
    // advapi32!AccessCheckByTypeAndAuditAlarmA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByTypeAndAuditAlarmA(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<void*>(1U), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<OBJECT_TYPE_LIST*>(9U), FromBits<std::uint32_t>(0ULL), bank.Scratch<GENERIC_MAPPING*>(11U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(13U), bank.Scratch<std::int32_t*>(14U), bank.Scratch<std::int32_t*>(15U)), 0x0ULL, false, 0x522U, "AccessCheckByTypeAndAuditAlarmA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByTypeAndAuditAlarmA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(1U), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<OBJECT_TYPE_LIST*>(9U), FromBits<std::uint32_t>(1ULL), bank.Scratch<GENERIC_MAPPING*>(11U), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint32_t*>(13U), bank.Scratch<std::int32_t*>(14U), bank.Scratch<std::int32_t*>(15U)), 0x0ULL, false, 0x519U, "AccessCheckByTypeAndAuditAlarmA[alt_flags_1]");
    // advapi32!AccessCheckByTypeAndAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByTypeAndAuditAlarmW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<OBJECT_TYPE_LIST*>(9U), FromBits<std::uint32_t>(0ULL), bank.Scratch<GENERIC_MAPPING*>(11U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(13U), bank.Scratch<std::int32_t*>(14U), bank.Scratch<std::int32_t*>(15U)), 0x0ULL, false, 0x522U, "AccessCheckByTypeAndAuditAlarmW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByTypeAndAuditAlarmW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<OBJECT_TYPE_LIST*>(9U), FromBits<std::uint32_t>(1ULL), bank.Scratch<GENERIC_MAPPING*>(11U), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint32_t*>(13U), bank.Scratch<std::int32_t*>(14U), bank.Scratch<std::int32_t*>(15U)), 0x0ULL, false, 0x519U, "AccessCheckByTypeAndAuditAlarmW[alt_flags_1]");
    // advapi32!AccessCheckByTypeResultList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByTypeResultList(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<OBJECT_TYPE_LIST*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<GENERIC_MAPPING*>(0ULL), FromBits<PRIVILEGE_SET*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "AccessCheckByTypeResultList[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByTypeResultList(bank.SizedStruct<void*>(0U, 256U), bank.Scratch<void*>(1U), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<OBJECT_TYPE_LIST*>(4U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<GENERIC_MAPPING*>(6U), bank.Scratch<PRIVILEGE_SET*>(7U), bank.OutLen<std::uint32_t*>(8U, kScratchBytes), bank.Scratch<std::uint32_t*>(9U), bank.SizedStruct<std::uint32_t*>(10U, 256U)), 0x0ULL, false, 0x6U, "AccessCheckByTypeResultList[calib_typed_alpha_cap256]");
    // advapi32!AccessCheckByTypeResultListAndAuditAlarmA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByTypeResultListAndAuditAlarmA(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<void*>(1U), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<OBJECT_TYPE_LIST*>(9U), FromBits<std::uint32_t>(0ULL), bank.Scratch<GENERIC_MAPPING*>(11U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(13U), bank.Scratch<std::uint32_t*>(14U), bank.Scratch<std::int32_t*>(15U)), 0x0ULL, false, 0x57U, "AccessCheckByTypeResultListAndAuditAlarmA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByTypeResultListAndAuditAlarmA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(1U), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<OBJECT_TYPE_LIST*>(9U), FromBits<std::uint32_t>(1ULL), bank.Scratch<GENERIC_MAPPING*>(11U), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint32_t*>(13U), bank.Scratch<std::uint32_t*>(14U), bank.Scratch<std::int32_t*>(15U)), 0x0ULL, false, 0x519U, "AccessCheckByTypeResultListAndAuditAlarmA[alt_flags_1]");
    // advapi32!AccessCheckByTypeResultListAndAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByTypeResultListAndAuditAlarmW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<OBJECT_TYPE_LIST*>(9U), FromBits<std::uint32_t>(0ULL), bank.Scratch<GENERIC_MAPPING*>(11U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(13U), bank.Scratch<std::uint32_t*>(14U), bank.Scratch<std::int32_t*>(15U)), 0x0ULL, false, 0x57U, "AccessCheckByTypeResultListAndAuditAlarmW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByTypeResultListAndAuditAlarmW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<OBJECT_TYPE_LIST*>(9U), FromBits<std::uint32_t>(1ULL), bank.Scratch<GENERIC_MAPPING*>(11U), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint32_t*>(13U), bank.Scratch<std::uint32_t*>(14U), bank.Scratch<std::int32_t*>(15U)), 0x0ULL, false, 0x519U, "AccessCheckByTypeResultListAndAuditAlarmW[alt_flags_1]");
    // advapi32!AddAccessAllowedAceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessAllowedAceEx(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x539U, "AddAccessAllowedAceEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessAllowedAceEx(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x539U, "AddAccessAllowedAceEx[invalid_handle_scratch]");
    // advapi32!AddAccessAllowedObjectAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessAllowedObjectAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), InvalidGuidPtr<GUID*>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x539U, "AddAccessAllowedObjectAce[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessAllowedObjectAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), InvalidGuidPtr<GUID*>(), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x539U, "AddAccessAllowedObjectAce[invalid_handle_scratch]");
    // advapi32!AddAccessDeniedAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessDeniedAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x539U, "AddAccessDeniedAce[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessDeniedAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x539U, "AddAccessDeniedAce[invalid_handle_scratch]");
    // advapi32!AddAccessDeniedAceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessDeniedAceEx(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x539U, "AddAccessDeniedAceEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessDeniedAceEx(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x539U, "AddAccessDeniedAceEx[invalid_handle_scratch]");
    // advapi32!AddAccessDeniedObjectAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessDeniedObjectAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), InvalidGuidPtr<GUID*>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x539U, "AddAccessDeniedObjectAce[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessDeniedObjectAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), InvalidGuidPtr<GUID*>(), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x539U, "AddAccessDeniedObjectAce[invalid_handle_scratch]");
    // advapi32!AddAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "AddAce[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "AddAce[invalid_handle_scratch]");
    // advapi32!AddAuditAccessAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAuditAccessAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x539U, "AddAuditAccessAce[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAuditAccessAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x539U, "AddAuditAccessAce[invalid_handle_scratch]");
    // advapi32!AddAuditAccessAceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAuditAccessAceEx(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x539U, "AddAuditAccessAceEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAuditAccessAceEx(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x539U, "AddAuditAccessAceEx[invalid_handle_scratch]");
    // advapi32!AddAuditAccessObjectAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAuditAccessObjectAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), InvalidGuidPtr<GUID*>(), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x539U, "AddAuditAccessObjectAce[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAuditAccessObjectAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), InvalidGuidPtr<GUID*>(), bank.Scratch<void*>(6U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x539U, "AddAuditAccessObjectAce[invalid_handle_scratch]");
    // advapi32!AddConditionalAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddConditionalAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL)), 0x0ULL, false, 0x57U, "AddConditionalAce[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddConditionalAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), bank.Scratch<wchar_t*>(6U), bank.OutLen<std::uint32_t*>(7U, kScratchBytes)), 0x0ULL, false, 0x57U, "AddConditionalAce[sized_scratch_buf]");
    // advapi32!AddMandatoryAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddMandatoryAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x539U, "AddMandatoryAce[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddMandatoryAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x539U, "AddMandatoryAce[invalid_handle_scratch]");
    // advapi32!AddUsersToEncryptedFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddUsersToEncryptedFile(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AddUsersToEncryptedFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddUsersToEncryptedFile(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U)), 0x57ULL, false, 0x57U, "AddUsersToEncryptedFile[invalid_handle_scratch]");
    // advapi32!AddUsersToEncryptedFileEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddUsersToEncryptedFileEx(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "AddUsersToEncryptedFileEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddUsersToEncryptedFileEx(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "AddUsersToEncryptedFileEx[arg0_one]");
}

TEST(Func_Cap3_AdvApi32, Group_02)
{
    RaiiBank bank;
    // advapi32!AdjustTokenGroups
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustTokenGroups(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "AdjustTokenGroups[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustTokenGroups(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "AdjustTokenGroups[null_ptr_flag1]");
    // advapi32!AdjustTokenPrivileges
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustTokenPrivileges(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "AdjustTokenPrivileges[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustTokenPrivileges(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "AdjustTokenPrivileges[null_ptr_flag1]");
    // advapi32!AreAnyAccessesGranted
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAreAnyAccessesGranted(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "AreAnyAccessesGranted[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAreAnyAccessesGranted(FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "AreAnyAccessesGranted[calib_scalar_neg42]");
    // advapi32!AuditComputeEffectivePolicyBySid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditComputeEffectivePolicyBySid(FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "AuditComputeEffectivePolicyBySid[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditComputeEffectivePolicyBySid(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x522U, "AuditComputeEffectivePolicyBySid[calib_typed_alpha_cap256]");
    // advapi32!AuditComputeEffectivePolicyByToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditComputeEffectivePolicyByToken(FromBits<HANDLE>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "AuditComputeEffectivePolicyByToken[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditComputeEffectivePolicyByToken(InvalidHandle<HANDLE>(), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "AuditComputeEffectivePolicyByToken[calib_invalid_handle_scratch]");
    // advapi32!AuditLookupCategoryIdFromCategoryGuid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditLookupCategoryIdFromCategoryGuid(FromBits<const GUID*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "AuditLookupCategoryIdFromCategoryGuid[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditLookupCategoryIdFromCategoryGuid(InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "AuditLookupCategoryIdFromCategoryGuid[calib_typed_scratch]");
    // advapi32!AuditQueryGlobalSaclA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQueryGlobalSaclA(FromBits<const char*>(0ULL), FromBits<ACL**>(0ULL)), 0x0ULL, false, 0x57U, "AuditQueryGlobalSaclA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQueryGlobalSaclA(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<ACL**>(1U)), 0x0ULL, false, 0x522U, "AuditQueryGlobalSaclA[calib_typed_alpha_cap256]");
    // advapi32!AuditQueryGlobalSaclW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQueryGlobalSaclW(FromBits<const wchar_t*>(0ULL), FromBits<ACL**>(0ULL)), 0x0ULL, false, 0x57U, "AuditQueryGlobalSaclW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQueryGlobalSaclW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<ACL**>(1U)), 0x0ULL, false, 0x522U, "AuditQueryGlobalSaclW[calib_typed_alpha_cap256]");
    // advapi32!AuditQueryPerUserPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQueryPerUserPolicy(FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "AuditQueryPerUserPolicy[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQueryPerUserPolicy(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x539U, "AuditQueryPerUserPolicy[calib_typed_alpha_cap256]");
    // advapi32!AuditQuerySystemPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQuerySystemPolicy(FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "AuditQuerySystemPolicy[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditQuerySystemPolicy(InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x522U, "AuditQuerySystemPolicy[calib_typed_alpha_cap256]");
    // advapi32!AuditSetGlobalSaclA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditSetGlobalSaclA(FromBits<const char*>(0ULL), FromBits<ACL*>(0ULL)), 0x0ULL, false, 0x57U, "AuditSetGlobalSaclA[null_zero]");
    // advapi32!AuditSetGlobalSaclW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditSetGlobalSaclW(FromBits<const wchar_t*>(0ULL), FromBits<ACL*>(0ULL)), 0x0ULL, false, 0x57U, "AuditSetGlobalSaclW[null_zero]");
    // advapi32!AuditSetPerUserPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditSetPerUserPolicy(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "AuditSetPerUserPolicy[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditSetPerUserPolicy(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "AuditSetPerUserPolicy[null_ptr_flag1]");
    // advapi32!AuditSetSystemPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditSetSystemPolicy(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6F4U, "AuditSetSystemPolicy[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAuditSetSystemPolicy(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6F4U, "AuditSetSystemPolicy[null_ptr_flag1]");
    // advapi32!BackupEventLogA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBackupEventLogA(FromBits<HANDLE>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x6U, "BackupEventLogA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBackupEventLogA(FromBits<HANDLE>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x6U, "BackupEventLogA[null_first_out_scratch]");
    // advapi32!BackupEventLogW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBackupEventLogW(FromBits<HANDLE>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x6U, "BackupEventLogW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBackupEventLogW(FromBits<HANDLE>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x6U, "BackupEventLogW[null_first_out_scratch]");
    // advapi32!BaseRegCreateKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegCreateKey(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6EFULL, false, 0x0U, "BaseRegCreateKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegCreateKey(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x6ULL, false, 0x0U, "BaseRegCreateKey[null_ptr_flag1]");
    // advapi32!BaseRegDeleteValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegDeleteValue(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL)), 0x6ULL, false, 0x0U, "BaseRegDeleteValue[calib_scalar_ch_a]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegDeleteValue(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6EFULL, false, 0x0U, "BaseRegDeleteValue[calib_typed_scratch]");
    // advapi32!BaseRegFlushKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegFlushKey(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7'))), 0x6ULL, false, 0x0U, "BaseRegFlushKey[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegFlushKey(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A'))), 0x6ULL, false, 0x0U, "BaseRegFlushKey[calib_scalar_ch_a]");
    // advapi32!BaseRegGetVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegGetVersion(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uintptr_t>(2ULL)), 0x6ULL, false, 0x0U, "BaseRegGetVersion[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegGetVersion(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL)), 0x6ULL, false, 0x0U, "BaseRegGetVersion[calib_scalar_ch_a]");
    // advapi32!BaseRegLoadKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegLoadKey(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6EFULL, false, 0x0U, "BaseRegLoadKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegLoadKey(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x6ULL, false, 0x0U, "BaseRegLoadKey[null_ptr_flag1]");
    // advapi32!BaseRegOpenKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegOpenKey(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x6ULL, false, 0x0U, "BaseRegOpenKey[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegOpenKey(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x6ULL, false, 0x0U, "BaseRegOpenKey[alt_flags_invalid]");
    // advapi32!BaseRegRestoreKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegRestoreKey(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x6EFULL, false, 0x0U, "BaseRegRestoreKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegRestoreKey(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x6ULL, false, 0x0U, "BaseRegRestoreKey[null_ptr_flag1]");
    // advapi32!BaseRegSetKeySecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegSetKeySecurity(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::int32_t>(2ULL), FromBits<std::uintptr_t>(2ULL)), 0x6ULL, false, 0x0U, "BaseRegSetKeySecurity[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegSetKeySecurity(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x6ULL, false, 0x0U, "BaseRegSetKeySecurity[calib_scalar_ch_a]");
    // advapi32!BaseRegSetValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegSetValue(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uintptr_t>(2ULL), FromBits<std::int32_t>(2ULL), FromBits<std::uintptr_t>(2ULL), FromBits<std::int32_t>(2ULL)), 0x6ULL, false, 0x0U, "BaseRegSetValue[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegSetValue(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x6ULL, false, 0x0U, "BaseRegSetValue[calib_scalar_ch_a]");
}

TEST(Func_Cap3_AdvApi32, Group_03)
{
    RaiiBank bank;
    // advapi32!BaseRegUnLoadKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegUnLoadKey(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6EFULL, false, 0x0U, "BaseRegUnLoadKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseRegUnLoadKey(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x6ULL, false, 0x0U, "BaseRegUnLoadKey[null_ptr_flag1]");
    // advapi32!BuildExplicitAccessWithNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildExplicitAccessWithNameA(bank.Scratch<void*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "BuildExplicitAccessWithNameA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildExplicitAccessWithNameA(bank.Scratch<void*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "BuildExplicitAccessWithNameA[alt_flags_invalid]");
    // advapi32!BuildExplicitAccessWithNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildExplicitAccessWithNameW(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "BuildExplicitAccessWithNameW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildExplicitAccessWithNameW(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "BuildExplicitAccessWithNameW[alt_flags_invalid]");
    // advapi32!BuildImpersonateExplicitAccessWithNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildImpersonateExplicitAccessWithNameA(bank.Scratch<void*>(0U), bank.Scratch<char*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "BuildImpersonateExplicitAccessWithNameA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildImpersonateExplicitAccessWithNameA(bank.Scratch<void*>(0U), bank.Scratch<char*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "BuildImpersonateExplicitAccessWithNameA[alt_flags_invalid]");
    // advapi32!BuildImpersonateExplicitAccessWithNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildImpersonateExplicitAccessWithNameW(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "BuildImpersonateExplicitAccessWithNameW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildImpersonateExplicitAccessWithNameW(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "BuildImpersonateExplicitAccessWithNameW[alt_flags_invalid]");
    // advapi32!BuildImpersonateTrusteeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildImpersonateTrusteeA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "BuildImpersonateTrusteeA[invalid_handle_scratch]");
    // advapi32!BuildImpersonateTrusteeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildImpersonateTrusteeW(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "BuildImpersonateTrusteeW[invalid_handle_scratch]");
    // advapi32!BuildSecurityDescriptorA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildSecurityDescriptorA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.OutLen<std::uint32_t*>(7U, 0ULL), bank.Scratch<void*>(8U)), 0x53AULL, false, 0x0U, "BuildSecurityDescriptorA[invalid_handle_scratch]");
    // advapi32!BuildSecurityDescriptorW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildSecurityDescriptorW(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.OutLen<std::uint32_t*>(7U, kScratchBytes), bank.Scratch<void*>(8U)), 0x53AULL, false, 0x0U, "BuildSecurityDescriptorW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildSecurityDescriptorW(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.OutLen<std::uint32_t*>(7U, 0ULL), bank.Scratch<void*>(8U)), 0x53AULL, false, 0x0U, "BuildSecurityDescriptorW[alt_flags_1]");
    // advapi32!BuildTrusteeWithNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildTrusteeWithNameA(bank.Scratch<void*>(0U), bank.Scratch<char*>(1U)), 0x0ULL, false, 0x0U, "BuildTrusteeWithNameA[invalid_handle_scratch]");
    // advapi32!BuildTrusteeWithNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildTrusteeWithNameW(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U)), 0x0ULL, false, 0x0U, "BuildTrusteeWithNameW[invalid_handle_scratch]");
    // advapi32!BuildTrusteeWithObjectsAndNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildTrusteeWithObjectsAndNameA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<char*>(3U), bank.Scratch<char*>(4U), bank.Scratch<char*>(5U)), 0x0ULL, false, 0x0U, "BuildTrusteeWithObjectsAndNameA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildTrusteeWithObjectsAndNameA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<char*>(3U), bank.Scratch<char*>(4U), bank.Scratch<char*>(5U)), 0x0ULL, false, 0x0U, "BuildTrusteeWithObjectsAndNameA[alt_flags_invalid]");
    // advapi32!BuildTrusteeWithObjectsAndNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildTrusteeWithObjectsAndNameW(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<wchar_t*>(3U), bank.Scratch<wchar_t*>(4U), bank.Scratch<wchar_t*>(5U)), 0x0ULL, false, 0x0U, "BuildTrusteeWithObjectsAndNameW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildTrusteeWithObjectsAndNameW(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<wchar_t*>(3U), bank.Scratch<wchar_t*>(4U), bank.Scratch<wchar_t*>(5U)), 0x0ULL, false, 0x0U, "BuildTrusteeWithObjectsAndNameW[alt_flags_invalid]");
    // advapi32!BuildTrusteeWithObjectsAndSidA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildTrusteeWithObjectsAndSidA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), InvalidGuidPtr<GUID*>(), InvalidGuidPtr<GUID*>(), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "BuildTrusteeWithObjectsAndSidA[invalid_handle_scratch]");
    // advapi32!BuildTrusteeWithObjectsAndSidW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildTrusteeWithObjectsAndSidW(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), InvalidGuidPtr<GUID*>(), InvalidGuidPtr<GUID*>(), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "BuildTrusteeWithObjectsAndSidW[invalid_handle_scratch]");
    // advapi32!BuildTrusteeWithSidA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildTrusteeWithSidA(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "BuildTrusteeWithSidA[invalid_handle_scratch]");
    // advapi32!BuildTrusteeWithSidW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildTrusteeWithSidW(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "BuildTrusteeWithSidW[invalid_handle_scratch]");
    // advapi32!CancelOverlappedAccess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCancelOverlappedAccess(FromBits<char*>(0ULL)), 0x57ULL, false, 0x0U, "CancelOverlappedAccess[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCancelOverlappedAccess(bank.Scratch<char*>(0U)), 0x57ULL, false, 0x0U, "CancelOverlappedAccess[calib_scratch_zero_len]");
    // advapi32!ChangeServiceConfig2A
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfig2A(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "ChangeServiceConfig2A[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfig2A(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "ChangeServiceConfig2A[null_ptr_flag1]");
    // advapi32!ChangeServiceConfig2W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfig2W(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "ChangeServiceConfig2W[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfig2W(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "ChangeServiceConfig2W[null_ptr_flag1]");
    // advapi32!ChangeServiceConfigA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfigA(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x6U, "ChangeServiceConfigA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfigA(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x6U, "ChangeServiceConfigA[null_ptr_flag1]");
    // advapi32!ChangeServiceConfigW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfigW(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x6U, "ChangeServiceConfigW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeServiceConfigW(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x6U, "ChangeServiceConfigW[null_ptr_flag1]");
    // advapi32!CheckForHiberboot
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckForHiberboot(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint8_t>(0ULL)), 0x6F4ULL, false, 0x6F4U, "CheckForHiberboot[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckForHiberboot(bank.Scratch<std::uint8_t*>(0U), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x0U, "CheckForHiberboot[calib_NullOrEmpty]");
    // advapi32!CheckTokenMembership
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckTokenMembership(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.OutLen<std::int32_t*>(2U, 0ULL)), 0x0ULL, false, 0x6U, "CheckTokenMembership[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckTokenMembership(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<std::int32_t*>(2U)), 0x0ULL, false, 0x6U, "CheckTokenMembership[calib_invalid_handle_scratch]");
    // advapi32!ClearEventLogA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearEventLogA(FromBits<HANDLE>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x6U, "ClearEventLogA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearEventLogA(FromBits<HANDLE>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x6U, "ClearEventLogA[null_first_out_scratch]");
}

TEST(Func_Cap3_AdvApi32, Group_04)
{
    RaiiBank bank;
    // advapi32!ClearEventLogW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearEventLogW(FromBits<HANDLE>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x6U, "ClearEventLogW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearEventLogW(FromBits<HANDLE>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x6U, "ClearEventLogW[null_first_out_scratch]");
    // advapi32!CloseCodeAuthzLevel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseCodeAuthzLevel(FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "CloseCodeAuthzLevel[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseCodeAuthzLevel(InvalidHandle<void*>()), 0x0ULL, false, 0x6U, "CloseCodeAuthzLevel[calib_invalid_handle_zero]");
    // advapi32!CloseTrace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseTrace(FromBits<std::uint64_t>(0ULL)), 0x6ULL, false, 0x0U, "CloseTrace[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseTrace(FromBits<std::uint64_t>(1ULL)), 0x6ULL, false, 0x0U, "CloseTrace[null_ptr_flag1]");
    // advapi32!CommandLineFromMsiDescriptor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCommandLineFromMsiDescriptor(FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x57ULL, false, 0x0U, "CommandLineFromMsiDescriptor[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCommandLineFromMsiDescriptor(bank.Scratch<wchar_t*>(0U), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x57ULL, false, 0x0U, "CommandLineFromMsiDescriptor[invalid_handle_scratch]");
    // advapi32!ComputeAccessTokenFromCodeAuthzLevel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeComputeAccessTokenFromCodeAuthzLevel(InvalidHandle<void*>(), InvalidHandle<HANDLE>(), FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "ComputeAccessTokenFromCodeAuthzLevel[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeComputeAccessTokenFromCodeAuthzLevel(InvalidHandle<void*>(), InvalidHandle<HANDLE>(), bank.Scratch<HANDLE*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "ComputeAccessTokenFromCodeAuthzLevel[calib_invalid_handle_scratch]");
    // advapi32!ControlService
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlService(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SERVICE_STATUS*>(0ULL)), 0x0ULL, false, 0x6U, "ControlService[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlService(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<SERVICE_STATUS*>(0ULL)), 0x0ULL, false, 0x6U, "ControlService[null_ptr_flag1]");
    // advapi32!ControlServiceExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlServiceExA(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x7CU, "ControlServiceExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlServiceExA(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "ControlServiceExA[null_ptr_flag1]");
    // advapi32!ControlServiceExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlServiceExW(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x7CU, "ControlServiceExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlServiceExW(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "ControlServiceExW[null_ptr_flag1]");
    // advapi32!ControlTraceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlTraceA(FromBits<std::uint64_t>(0ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x57U, "ControlTraceA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlTraceA(FromBits<std::uint64_t>(1ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x57U, "ControlTraceA[null_ptr_flag1]");
    // advapi32!ControlTraceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlTraceW(FromBits<std::uint64_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x57U, "ControlTraceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlTraceW(FromBits<std::uint64_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x57U, "ControlTraceW[null_ptr_flag1]");
    // advapi32!ConvertAccessToSecurityDescriptorA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertAccessToSecurityDescriptorA(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "ConvertAccessToSecurityDescriptorA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertAccessToSecurityDescriptorA(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), bank.Scratch<char*>(2U), bank.Scratch<char*>(3U), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "ConvertAccessToSecurityDescriptorA[calib_typed_sized32]");
    // advapi32!ConvertSDToStringSDDomainW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSDToStringSDDomainW(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t**>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "ConvertSDToStringSDDomainW[calib_null_zero]");
    // advapi32!ConvertSecurityDescriptorToAccessA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSecurityDescriptorToAccessA(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL), FromBits<char**>(0ULL), FromBits<char**>(0ULL)), 0x57ULL, false, 0x0U, "ConvertSecurityDescriptorToAccessA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSecurityDescriptorToAccessA(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.Scratch<void**>(4U), bank.Scratch<char**>(5U), bank.Scratch<char**>(6U)), 0x57ULL, false, 0x0U, "ConvertSecurityDescriptorToAccessA[calib_scratch_zero_len]");
    // advapi32!ConvertSecurityDescriptorToAccessNamedA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSecurityDescriptorToAccessNamedA(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.Scratch<void**>(4U), bank.Scratch<char**>(5U), bank.Scratch<char**>(6U)), 0x51CULL, false, 0x0U, "ConvertSecurityDescriptorToAccessNamedA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSecurityDescriptorToAccessNamedA(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL), FromBits<char**>(0ULL), FromBits<char**>(0ULL)), 0x57ULL, false, 0x0U, "ConvertSecurityDescriptorToAccessNamedA[calib_null_zero]");
    // advapi32!ConvertSecurityDescriptorToAccessNamedW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSecurityDescriptorToAccessNamedW(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.Scratch<void**>(4U), bank.Scratch<void**>(5U), bank.Scratch<void**>(6U)), 0x51CULL, false, 0x0U, "ConvertSecurityDescriptorToAccessNamedW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSecurityDescriptorToAccessNamedW(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "ConvertSecurityDescriptorToAccessNamedW[calib_null_zero]");
    // advapi32!ConvertSecurityDescriptorToAccessW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSecurityDescriptorToAccessW(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "ConvertSecurityDescriptorToAccessW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSecurityDescriptorToAccessW(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.Scratch<void**>(4U), bank.Scratch<void**>(5U), bank.Scratch<void**>(6U)), 0x57ULL, false, 0x0U, "ConvertSecurityDescriptorToAccessW[calib_typed_scratch]");
    // advapi32!ConvertSecurityDescriptorToStringSecurityDescriptorW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSecurityDescriptorToStringSecurityDescriptorW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "ConvertSecurityDescriptorToStringSecurityDescriptorW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSecurityDescriptorToStringSecurityDescriptorW(bank.SizedStruct<void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(3U, 256U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x0ULL, false, 0x519U, "ConvertSecurityDescriptorToStringSecurityDescriptorW[calib_typed_alpha_cap256]");
    // advapi32!ConvertStringSidToSidW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertStringSidToSidW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "ConvertStringSidToSidW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertStringSidToSidW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x539U, "ConvertStringSidToSidW[calib_typed_alpha_cap256]");
    // advapi32!CreateCodeAuthzLevel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateCodeAuthzLevel(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x3E6U, "CreateCodeAuthzLevel[null_zero]");
    // advapi32!CreatePrivateObjectSecurityEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePrivateObjectSecurityEx(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), InvalidGuidPtr<GUID*>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<GENERIC_MAPPING*>(0ULL)), 0x0ULL, false, 0x6U, "CreatePrivateObjectSecurityEx[size_query_zero_buf]");
    // advapi32!CreatePrivateObjectSecurityWithMultipleInheritance
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePrivateObjectSecurityWithMultipleInheritance(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<GUID**>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<GENERIC_MAPPING*>(0ULL)), 0x0ULL, false, 0x6U, "CreatePrivateObjectSecurityWithMultipleInheritance[size_query_zero_buf]");
    // advapi32!CreateProcessAsUserW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateProcessAsUserW(FromBits<HANDLE>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<STARTUPINFOW*>(0ULL), FromBits<PROCESS_INFORMATION*>(0ULL)), 0x0ULL, false, 0x57U, "CreateProcessAsUserW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateProcessAsUserW(FromBits<HANDLE>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<STARTUPINFOW*>(0ULL), FromBits<PROCESS_INFORMATION*>(0ULL)), 0x0ULL, false, 0x57U, "CreateProcessAsUserW[null_ptr_flag1]");
    // advapi32!CreateProcessWithLogonW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateProcessWithLogonW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<STARTUPINFOW*>(0ULL), FromBits<PROCESS_INFORMATION*>(0ULL)), 0x0ULL, false, 0x57U, "CreateProcessWithLogonW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateProcessWithLogonW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<STARTUPINFOW*>(0ULL), FromBits<PROCESS_INFORMATION*>(0ULL)), 0x0ULL, false, 0x57U, "CreateProcessWithLogonW[null_ptr_flag1]");
    // advapi32!CreateProcessWithTokenW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateProcessWithTokenW(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<STARTUPINFOW*>(0ULL), FromBits<PROCESS_INFORMATION*>(0ULL)), 0x0ULL, false, 0x57U, "CreateProcessWithTokenW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateProcessWithTokenW(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<STARTUPINFOW*>(0ULL), FromBits<PROCESS_INFORMATION*>(0ULL)), 0x0ULL, false, 0x57U, "CreateProcessWithTokenW[null_ptr_flag1]");
    // advapi32!CreateServiceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateServiceA(FromBits<SC_HANDLE>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x6U, "CreateServiceA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateServiceA(FromBits<SC_HANDLE>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x6U, "CreateServiceA[null_ptr_flag1]");
}

TEST(Func_Cap3_AdvApi32, Group_05)
{
    RaiiBank bank;
    // advapi32!CreateServiceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateServiceEx(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "CreateServiceEx[null_zero]");
    // advapi32!CreateServiceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateServiceW(FromBits<SC_HANDLE>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x6U, "CreateServiceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateServiceW(FromBits<SC_HANDLE>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x6U, "CreateServiceW[null_ptr_flag1]");
    // advapi32!CreateTraceInstanceId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateTraceInstanceId(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U)), 0x57ULL, false, 0x57U, "CreateTraceInstanceId[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateTraceInstanceId(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "CreateTraceInstanceId[null_zero]");
    // advapi32!CreateWellKnownSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateWellKnownSid(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x7AU, "CreateWellKnownSid[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateWellKnownSid(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "CreateWellKnownSid[null_zero]");
    // advapi32!CredBackupCredentials
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredBackupCredentials(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kSampleAnsi), InvalidHandle<HLOCAL>(), FromBits<std::size_t>(0ULL), FromBits<char>(0ULL)), 0x0ULL, false, 0x5U, "CredBackupCredentials[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredBackupCredentials(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), InvalidHandle<HLOCAL>(), FromBits<std::size_t>(0ULL), FromBits<char>(0ULL)), 0x0ULL, false, 0x5U, "CredBackupCredentials[invalid_handle_scratch]");
    // advapi32!CredDeleteA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredDeleteA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CredDeleteA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredDeleteA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "CredDeleteA[null_ptr_flag1]");
    // advapi32!CredDeleteW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredDeleteW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CredDeleteW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredDeleteW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "CredDeleteW[null_ptr_flag1]");
    // advapi32!CredFindBestCredentialA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredFindBestCredentialA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x520U, "CredFindBestCredentialA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredFindBestCredentialA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x520U, "CredFindBestCredentialA[invalid_handle_scratch]");
    // advapi32!CredFindBestCredentialW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredFindBestCredentialW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x520U, "CredFindBestCredentialW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredFindBestCredentialW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x520U, "CredFindBestCredentialW[invalid_handle_scratch]");
    // advapi32!CredGetTargetInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredGetTargetInfoA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x520U, "CredGetTargetInfoA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredGetTargetInfoA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x520U, "CredGetTargetInfoA[invalid_handle_scratch]");
    // advapi32!CredGetTargetInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredGetTargetInfoW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x520U, "CredGetTargetInfoW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredGetTargetInfoW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x520U, "CredGetTargetInfoW[invalid_handle_scratch]");
    // advapi32!CredIsMarshaledCredentialA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredIsMarshaledCredentialA(FromBits<const char*>(0ULL)), 0x0ULL, false, 0x57U, "CredIsMarshaledCredentialA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredIsMarshaledCredentialA(FromPtr<const char*>(kAlphaAnsi)), 0x0ULL, false, 0x57U, "CredIsMarshaledCredentialA[calib_typed_alpha_cap256]");
    // advapi32!CredIsMarshaledCredentialW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredIsMarshaledCredentialW(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "CredIsMarshaledCredentialW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredIsMarshaledCredentialW(FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x57U, "CredIsMarshaledCredentialW[calib_typed_alpha_cap256]");
    // advapi32!CredProfileLoadedEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredProfileLoadedEx(FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "CredProfileLoadedEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredProfileLoadedEx(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "CredProfileLoadedEx[alt_flags_invalid]");
    // advapi32!CredProtectA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredProtectA(FromBits<std::int32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "CredProtectA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredProtectA(FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U)), 0x1ULL, false, 0x0U, "CredProtectA[invalid_handle_scratch]");
    // advapi32!CredProtectW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredProtectW(FromBits<std::int32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "CredProtectW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredProtectW(FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U)), 0x1ULL, false, 0x0U, "CredProtectW[invalid_handle_scratch]");
    // advapi32!CredReadA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x520U, "CredReadA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x520U, "CredReadA[invalid_handle_scratch]");
    // advapi32!CredReadByTokenHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadByTokenHandle(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kAlphaAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x5U, "CredReadByTokenHandle[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadByTokenHandle(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x5U, "CredReadByTokenHandle[calib_typed_scratch]");
    // advapi32!CredReadW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x520U, "CredReadW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredReadW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x520U, "CredReadW[invalid_handle_scratch]");
    // advapi32!CredRenameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredRenameA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x32U, "CredRenameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredRenameA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x32U, "CredRenameA[invalid_handle_scratch]");
    // advapi32!CredRenameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredRenameW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x32U, "CredRenameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredRenameW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x32U, "CredRenameW[invalid_handle_scratch]");
    // advapi32!CredRestoreCredentials
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredRestoreCredentials(FromPtr<const char*>(kSampleAnsi), InvalidHandle<HLOCAL>(), FromBits<std::size_t>(0ULL), FromBits<char>(0ULL)), 0x0ULL, false, 0x520U, "CredRestoreCredentials[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredRestoreCredentials(FromPtr<const char*>(kEmptyAnsi), InvalidHandle<HLOCAL>(), FromBits<std::size_t>(0ULL), FromBits<char>(0ULL)), 0x0ULL, false, 0x520U, "CredRestoreCredentials[invalid_handle_scratch]");
    // advapi32!CredUnmarshalCredentialA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredUnmarshalCredentialA(FromBits<const char*>(0ULL), FromBits<const void*>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x57U, "CredUnmarshalCredentialA[calib_null_zero]");
    // advapi32!CredUnprotectA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredUnprotectA(FromBits<std::int32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x57U, "CredUnprotectA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredUnprotectA(FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x1ULL, false, 0x57U, "CredUnprotectA[invalid_handle_scratch]");
    // advapi32!CredUnprotectW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredUnprotectW(FromBits<std::int32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x57U, "CredUnprotectW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredUnprotectW(FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x1ULL, false, 0x57U, "CredUnprotectW[invalid_handle_scratch]");
}

TEST(Func_Cap3_AdvApi32, Group_06)
{
    RaiiBank bank;
    // advapi32!CredWriteA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteA(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CredWriteA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteA(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "CredWriteA[null_ptr_flag1]");
    // advapi32!CredWriteDomainCredentialsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteDomainCredentialsA(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CredWriteDomainCredentialsA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteDomainCredentialsA(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "CredWriteDomainCredentialsA[null_ptr_flag1]");
    // advapi32!CredWriteDomainCredentialsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteDomainCredentialsW(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CredWriteDomainCredentialsW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteDomainCredentialsW(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "CredWriteDomainCredentialsW[null_ptr_flag1]");
    // advapi32!CredWriteW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteW(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CredWriteW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredWriteW(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "CredWriteW[null_ptr_flag1]");
    // advapi32!CredpConvertCredential
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredpConvertCredential(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "CredpConvertCredential[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredpConvertCredential(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "CredpConvertCredential[invalid_handle_scratch]");
    // advapi32!CredpConvertOneCredentialSize
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCredpConvertOneCredentialSize(FromBits<std::int32_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U)), { 0x58ULL, 0x38ULL }, "CredpConvertOneCredentialSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCredpConvertOneCredentialSize(FromBits<std::int32_t>(1ULL), bank.Scratch<const void*>(1U)), { 0x58ULL, 0x38ULL }, "CredpConvertOneCredentialSize[alt_flags_1]");
    // advapi32!CredpConvertTargetInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredpConvertTargetInfo(FromBits<std::int32_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x0U, "CredpConvertTargetInfo[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredpConvertTargetInfo(FromBits<std::int32_t>(1ULL), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x0U, "CredpConvertTargetInfo[alt_flags_1]");
    // advapi32!CredpEncodeSecret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredpEncodeSecret(FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::size_t>(kScratchBytes), bank.Scratch<void*>(3U), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x0U, "CredpEncodeSecret[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCredpEncodeSecret(FromBits<std::int32_t>(1ULL), bank.Scratch<void*>(1U), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x0U, "CredpEncodeSecret[alt_flags_1]");
    // advapi32!CryptAcquireContextA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptAcquireContextA(FromBits<std::uintptr_t*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x80090014U, "CryptAcquireContextA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptAcquireContextA(bank.Scratch<std::uintptr_t*>(0U), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x80090014U, "CryptAcquireContextA[invalid_handle_scratch]");
    // advapi32!CryptDecrypt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptDecrypt(InvalidHandle<std::uintptr_t>(), InvalidHandle<std::uintptr_t>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "CryptDecrypt[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptDecrypt(InvalidHandle<std::uintptr_t>(), InvalidHandle<std::uintptr_t>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint8_t*>(4U, 256U), bank.OutLen<std::uint32_t*>(5U, kScratchBytes)), 0x0ULL, false, 0x57U, "CryptDecrypt[calib_invalid_handle_cap256]");
    // advapi32!CryptDeriveKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptDeriveKey(InvalidHandle<std::uintptr_t>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uintptr_t*>(4U, 64U)), 0x0ULL, false, 0x57U, "CryptDeriveKey[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptDeriveKey(InvalidHandle<std::uintptr_t>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uintptr_t*>(4U, 32U)), 0x0ULL, false, 0x57U, "CryptDeriveKey[calib_inv_h_sized32]");
    // advapi32!CryptEncrypt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptEncrypt(InvalidHandle<std::uintptr_t>(), InvalidHandle<std::uintptr_t>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint8_t*>(4U, 256U), bank.OutLen<std::uint32_t*>(5U, kScratchBytes), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "CryptEncrypt[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptEncrypt(InvalidHandle<std::uintptr_t>(), InvalidHandle<std::uintptr_t>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CryptEncrypt[calib_invalid_handle_scratch]");
    // advapi32!CryptEnumProviderTypesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptEnumProviderTypesA(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x0ULL, false, 0x57U, "CryptEnumProviderTypesA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptEnumProviderTypesA(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<char*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x0ULL, false, 0x57U, "CryptEnumProviderTypesA[invalid_handle_scratch]");
    // advapi32!CryptEnumProviderTypesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptEnumProviderTypesW(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x0ULL, false, 0x57U, "CryptEnumProviderTypesW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptEnumProviderTypesW(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<wchar_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x0ULL, false, 0x57U, "CryptEnumProviderTypesW[invalid_handle_scratch]");
    // advapi32!CryptEnumProvidersA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptEnumProvidersA(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x0ULL, false, 0x57U, "CryptEnumProvidersA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptEnumProvidersA(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<char*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x0ULL, false, 0x57U, "CryptEnumProvidersA[invalid_handle_scratch]");
    // advapi32!CryptEnumProvidersW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptEnumProvidersW(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x0ULL, false, 0x57U, "CryptEnumProvidersW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptEnumProvidersW(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<wchar_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x0ULL, false, 0x57U, "CryptEnumProvidersW[invalid_handle_scratch]");
    // advapi32!CryptGenRandom
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptGenRandom(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0x0ULL, false, 0x57U, "CryptGenRandom[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptGenRandom(InvalidHandle<std::uintptr_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U)), 0x0ULL, false, 0x57U, "CryptGenRandom[calib_invalid_handle_scratch]");
    // advapi32!CryptImportKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptImportKey(FromBits<std::uintptr_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x57U, "CryptImportKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptImportKey(InvalidHandle<std::uintptr_t>(), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uintptr_t*>(5U)), 0x0ULL, false, 0x57U, "CryptImportKey[calib_invalid_handle_scratch]");
    // advapi32!CryptSetProvParam
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSetProvParam(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CryptSetProvParam[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSetProvParam(InvalidHandle<std::uintptr_t>(), FromBits<std::uint32_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CryptSetProvParam[calib_invalid_handle_zero]");
    // advapi32!CryptSetProviderA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSetProviderA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CryptSetProviderA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSetProviderA(FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CryptSetProviderA[calib_typed_alpha_cap256]");
    // advapi32!CryptSetProviderExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSetProviderExA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CryptSetProviderExA[calib_null_zero]");
    // advapi32!CryptSetProviderExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSetProviderExW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CryptSetProviderExW[calib_null_zero]");
    // advapi32!CryptSetProviderW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSetProviderW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CryptSetProviderW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCryptSetProviderW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CryptSetProviderW[calib_null_zero]");
    // advapi32!CveEventWrite
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCveEventWrite(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "CveEventWrite[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCveEventWrite(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "CveEventWrite[invalid_handle_scratch]");
    // advapi32!DecryptFileA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDecryptFileA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x3U, "DecryptFileA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDecryptFileA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x3U, "DecryptFileA[null_ptr_flag1]");
}

TEST(Func_Cap3_AdvApi32, Group_07)
{
    RaiiBank bank;
    // advapi32!DecryptFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDecryptFileW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "DecryptFileW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDecryptFileW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "DecryptFileW[null_ptr_flag1]");
    // advapi32!DeleteAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "DeleteAce[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "DeleteAce[null_ptr_flag1]");
    // advapi32!DeleteService
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteService(FromBits<SC_HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "DeleteService[null_zero]");
    // advapi32!DuplicateEncryptionInfoFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateEncryptionInfoFile(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL)), 0x5ULL, false, 0x0U, "DuplicateEncryptionInfoFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateEncryptionInfoFile(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const SECURITY_ATTRIBUTES*>(4U)), 0x57ULL, false, 0x57U, "DuplicateEncryptionInfoFile[invalid_handle_scratch]");
    // advapi32!DuplicateToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateToken(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "DuplicateToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateToken(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "DuplicateToken[null_zero]");
    // advapi32!DuplicateTokenEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateTokenEx(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x57U, "DuplicateTokenEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateTokenEx(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x57U, "DuplicateTokenEx[null_zero]");
    // advapi32!EnableTrace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableTrace(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x57U, "EnableTrace[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableTrace(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint64_t>(1ULL)), 0x57ULL, false, 0x57U, "EnableTrace[null_ptr_flag1]");
    // advapi32!EnableTraceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableTraceEx(FromBits<const GUID*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "EnableTraceEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableTraceEx(FromBits<const GUID*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint8_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "EnableTraceEx[null_ptr_flag1]");
    // advapi32!EnableTraceEx2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableTraceEx2(FromBits<std::uint64_t>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "EnableTraceEx2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableTraceEx2(FromBits<std::uint64_t>(1ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint8_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "EnableTraceEx2[null_ptr_flag1]");
    // advapi32!EncryptFileA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEncryptFileA(FromBits<const char*>(0ULL)), 0x0ULL, false, 0x57U, "EncryptFileA[calib_null_zero]");
    // advapi32!EncryptFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEncryptFileW(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "EncryptFileW[calib_null_zero]");
    // advapi32!EncryptedFileKeyInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEncryptedFileKeyInfo(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x57ULL, false, 0x0U, "EncryptedFileKeyInfo[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEncryptedFileKeyInfo(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "EncryptedFileKeyInfo[null_zero]");
    // advapi32!EncryptionDisable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEncryptionDisable(FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "EncryptionDisable[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEncryptionDisable(FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "EncryptionDisable[null_ptr_flag1]");
    // advapi32!EnumDynamicTimeZoneInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDynamicTimeZoneInformation(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "EnumDynamicTimeZoneInformation[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDynamicTimeZoneInformation(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "EnumDynamicTimeZoneInformation[invalid_handle_scratch]");
    // advapi32!EnumServiceGroupW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumServiceGroupW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x6U, "EnumServiceGroupW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumServiceGroupW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.Scratch<void*>(6U), bank.Scratch<std::uint32_t*>(7U), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x6U, "EnumServiceGroupW[invalid_handle_scratch]");
    // advapi32!EnumServicesStatusA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumServicesStatusA(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "EnumServicesStatusA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumServicesStatusA(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<std::uint32_t*>(7U)), 0x0ULL, false, 0x6U, "EnumServicesStatusA[invalid_handle_scratch]");
    // advapi32!EnumServicesStatusExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumServicesStatusExA(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL), FromBits<std::uint32_t*>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x6U, "EnumServicesStatusExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumServicesStatusExA(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL), bank.Scratch<std::uint32_t*>(8U), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x6U, "EnumServicesStatusExA[invalid_handle_scratch]");
    // advapi32!EnumServicesStatusExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumServicesStatusExW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL), FromBits<std::uint32_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x6U, "EnumServicesStatusExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumServicesStatusExW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL), bank.Scratch<std::uint32_t*>(8U), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x6U, "EnumServicesStatusExW[invalid_handle_scratch]");
    // advapi32!EnumServicesStatusW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumServicesStatusW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ENUM_SERVICE_STATUSW*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "EnumServicesStatusW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumServicesStatusW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<ENUM_SERVICE_STATUSW*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<std::uint32_t*>(7U)), 0x0ULL, false, 0x6U, "EnumServicesStatusW[invalid_handle_scratch]");
    // advapi32!EnumerateTraceGuids
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateTraceGuids(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x57ULL, false, 0x57U, "EnumerateTraceGuids[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateTraceGuids(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x57ULL, false, 0x57U, "EnumerateTraceGuids[invalid_handle_scratch]");
    // advapi32!EnumerateTraceGuidsEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateTraceGuidsEx(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x7AULL, false, 0x7AU, "EnumerateTraceGuidsEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateTraceGuidsEx(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x7AULL, false, 0x7AU, "EnumerateTraceGuidsEx[invalid_handle_scratch]");
    // advapi32!EqualPrefixSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEqualPrefixSid(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x1ULL, false, 0x0U, "EqualPrefixSid[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEqualPrefixSid(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U)), 0x1ULL, false, 0x0U, "EqualPrefixSid[calib_typed_sized32]");
    // advapi32!EventAccessControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventAccessControl(InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL)), 0x57ULL, false, 0x57U, "EventAccessControl[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventAccessControl(InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL)), 0x539ULL, false, 0x539U, "EventAccessControl[invalid_handle_scratch]");
    // advapi32!EventAccessRemove
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventAccessRemove(FromBits<GUID*>(0ULL)), 0x57ULL, false, 0x57U, "EventAccessRemove[calib_null_zero]");
    // advapi32!EventActivityIdControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventActivityIdControl(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), InvalidGuidPtr<GUID*>()), 0x57ULL, false, 0x57U, "EventActivityIdControl[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventActivityIdControl(FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>()), 0x57ULL, false, 0x57U, "EventActivityIdControl[invalid_handle_scratch]");
}

TEST(Func_Cap3_AdvApi32, Group_08)
{
    RaiiBank bank;
    // advapi32!EventEnabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventEnabled(FromBits<std::uint64_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "EventEnabled[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventEnabled(FromBits<std::uint64_t>(1ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "EventEnabled[null_ptr_flag1]");
    // advapi32!EventProviderEnabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventProviderEnabled(FromBits<std::uint64_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x0U, "EventProviderEnabled[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventProviderEnabled(FromBits<std::uint64_t>(1ULL), FromBits<std::uint8_t>(1ULL), FromBits<std::uint64_t>(1ULL)), 0x0ULL, false, 0x0U, "EventProviderEnabled[null_ptr_flag1]");
    // advapi32!EventSetInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventSetInformation(InvalidHandle<std::uint64_t>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x6U, "EventSetInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventSetInformation(InvalidHandle<std::uint64_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x6U, "EventSetInformation[invalid_handle_scratch]");
    // advapi32!EventWrite
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWrite(InvalidHandle<std::uint64_t>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "EventWrite[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWrite(InvalidHandle<std::uint64_t>(), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x6ULL, false, 0x0U, "EventWrite[invalid_handle_scratch]");
    // advapi32!EventWriteEndScenario
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteEndScenario(InvalidHandle<std::uint64_t>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "EventWriteEndScenario[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteEndScenario(InvalidHandle<std::uint64_t>(), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x6ULL, false, 0x0U, "EventWriteEndScenario[invalid_handle_scratch]");
    // advapi32!EventWriteEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteEx(InvalidHandle<std::uint64_t>(), FromBits<const void*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "EventWriteEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteEx(InvalidHandle<std::uint64_t>(), bank.Scratch<const void*>(1U), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U)), 0x6ULL, false, 0x0U, "EventWriteEx[invalid_handle_scratch]");
    // advapi32!EventWriteStartScenario
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteStartScenario(FromBits<std::uint64_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "EventWriteStartScenario[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteStartScenario(FromBits<std::uint64_t>(1ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "EventWriteStartScenario[null_ptr_flag1]");
    // advapi32!EventWriteString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteString(InvalidHandle<std::uint64_t>(), FromBits<std::uint8_t>(0ULL), InvalidHandle<std::uint64_t>(), FromPtr<const wchar_t*>(kSampleWide)), 0x6ULL, false, 0x0U, "EventWriteString[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteString(InvalidHandle<std::uint64_t>(), FromBits<std::uint8_t>(0ULL), InvalidHandle<std::uint64_t>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x6ULL, false, 0x0U, "EventWriteString[invalid_handle_scratch]");
    // advapi32!EventWriteTransfer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteTransfer(InvalidHandle<std::uint64_t>(), FromBits<const void*>(0ULL), InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "EventWriteTransfer[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteTransfer(InvalidHandle<std::uint64_t>(), bank.Scratch<const void*>(1U), InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x6ULL, false, 0x0U, "EventWriteTransfer[invalid_handle_scratch]");
    // advapi32!FileEncryptionStatusA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFileEncryptionStatusA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "FileEncryptionStatusA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFileEncryptionStatusA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x3U, "FileEncryptionStatusA[invalid_handle_scratch]");
    // advapi32!FileEncryptionStatusW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFileEncryptionStatusW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "FileEncryptionStatusW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFileEncryptionStatusW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x3U, "FileEncryptionStatusW[invalid_handle_scratch]");
    // advapi32!FlushEfsCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushEfsCache(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "FlushEfsCache[null_zero]");
    // advapi32!FlushTraceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushTraceA(FromBits<std::uint64_t>(0ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "FlushTraceA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushTraceA(FromBits<std::uint64_t>(1ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "FlushTraceA[null_ptr_flag1]");
    // advapi32!FlushTraceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushTraceW(FromBits<std::uint64_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "FlushTraceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushTraceW(FromBits<std::uint64_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "FlushTraceW[null_ptr_flag1]");
    // advapi32!FreeEncryptedFileMetadata
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeEncryptedFileMetadata(FromBits<std::uint8_t*>(0ULL)), 0x0ULL, false, 0x0U, "FreeEncryptedFileMetadata[null_zero]");
    // advapi32!FreeEncryptionCertificateHashList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeEncryptionCertificateHashList(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "FreeEncryptionCertificateHashList[null_zero]");
    // advapi32!FreeInheritedFromArray
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeInheritedFromArray(FromBits<void*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "FreeInheritedFromArray[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeInheritedFromArray(FromBits<void*>(0ULL), FromBits<std::uint16_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "FreeInheritedFromArray[null_first_out_scratch]");
    // advapi32!GetAccessPermissionsForObjectA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAccessPermissionsForObjectA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "GetAccessPermissionsForObjectA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAccessPermissionsForObjectA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "GetAccessPermissionsForObjectA[calib_null_zero]");
    // advapi32!GetAccessPermissionsForObjectW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAccessPermissionsForObjectW(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "GetAccessPermissionsForObjectW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAccessPermissionsForObjectW(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "GetAccessPermissionsForObjectW[calib_null_zero]");
    // advapi32!GetAuditedPermissionsFromAclA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAuditedPermissionsFromAclA(bank.Scratch<ACL*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x539ULL, false, 0x57U, "GetAuditedPermissionsFromAclA[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAuditedPermissionsFromAclA(bank.Scratch<ACL*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x539ULL, false, 0x57U, "GetAuditedPermissionsFromAclA[invalid_handle_scratch]");
    // advapi32!GetAuditedPermissionsFromAclW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAuditedPermissionsFromAclW(bank.Scratch<ACL*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x0U, "GetAuditedPermissionsFromAclW[invalid_handle_scratch]");
    // advapi32!GetEffectiveRightsFromAclA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEffectiveRightsFromAclA(bank.Scratch<ACL*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t*>(0ULL)), 0x539ULL, false, 0x57U, "GetEffectiveRightsFromAclA[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEffectiveRightsFromAclA(FromBits<ACL*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetEffectiveRightsFromAclA[calib_null_zero]");
    // advapi32!GetEffectiveRightsFromAclW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEffectiveRightsFromAclW(bank.Scratch<ACL*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "GetEffectiveRightsFromAclW[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEffectiveRightsFromAclW(bank.SizedStruct<ACL*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<std::uint32_t*>(2U, 32U)), 0x0ULL, false, 0x0U, "GetEffectiveRightsFromAclW[calib_typed_sized32]");
    // advapi32!GetEncryptedFileMetadata
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEncryptedFileMetadata(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<std::uint8_t*>(2U)), 0x32ULL, false, 0x0U, "GetEncryptedFileMetadata[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEncryptedFileMetadata(FromBits<const wchar_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0x32ULL, false, 0x0U, "GetEncryptedFileMetadata[calib_null_zero]");
    // advapi32!GetExplicitEntriesFromAclA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExplicitEntriesFromAclA(FromBits<ACL*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "GetExplicitEntriesFromAclA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExplicitEntriesFromAclA(bank.Scratch<ACL*>(0U), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "GetExplicitEntriesFromAclA[calib_scratch_cap_256]");
}

TEST(Func_Cap3_AdvApi32, Group_09)
{
    RaiiBank bank;
    // advapi32!GetExplicitEntriesFromAclW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExplicitEntriesFromAclW(FromBits<ACL*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "GetExplicitEntriesFromAclW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExplicitEntriesFromAclW(bank.Scratch<ACL*>(0U), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "GetExplicitEntriesFromAclW[calib_scratch_cap_256]");
    // advapi32!GetInformationCodeAuthzLevelW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetInformationCodeAuthzLevelW(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x6U, "GetInformationCodeAuthzLevelW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetInformationCodeAuthzLevelW(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetInformationCodeAuthzLevelW[calib_invalid_handle_zero]");
    // advapi32!GetInformationCodeAuthzPolicyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetInformationCodeAuthzPolicyW(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetInformationCodeAuthzPolicyW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetInformationCodeAuthzPolicyW(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x57U, "GetInformationCodeAuthzPolicyW[calib_scratch_cap_256]");
    // advapi32!GetInheritanceSourceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetInheritanceSourceA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void**>(4U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<ACL*>(6U), FromBits<void*>(0ULL), bank.Scratch<GENERIC_MAPPING*>(8U), bank.Scratch<void*>(9U)), 0x78ULL, false, 0x0U, "GetInheritanceSourceA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetInheritanceSourceA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void**>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<ACL*>(6U), FromBits<void*>(0ULL), bank.Scratch<GENERIC_MAPPING*>(8U), bank.Scratch<void*>(9U)), 0x78ULL, false, 0x0U, "GetInheritanceSourceA[invalid_handle_scratch]");
    // advapi32!GetInheritanceSourceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetInheritanceSourceW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<GUID**>(4U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<ACL*>(6U), FromBits<void*>(0ULL), bank.Scratch<GENERIC_MAPPING*>(8U), bank.Scratch<void*>(9U)), 0x57ULL, false, 0x0U, "GetInheritanceSourceW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetInheritanceSourceW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<GUID**>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<ACL*>(6U), FromBits<void*>(0ULL), bank.Scratch<GENERIC_MAPPING*>(8U), bank.Scratch<void*>(9U)), 0x57ULL, false, 0x0U, "GetInheritanceSourceW[invalid_handle_scratch]");
    // advapi32!GetLocalManagedApplicationData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLocalManagedApplicationData(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "GetLocalManagedApplicationData[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLocalManagedApplicationData(bank.Scratch<wchar_t*>(0U), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x0U, "GetLocalManagedApplicationData[calib_typed_sized32]");
    // advapi32!GetNamedSecurityInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedSecurityInfoA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void**>(7U)), 0x57ULL, false, 0x0U, "GetNamedSecurityInfoA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedSecurityInfoA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "GetNamedSecurityInfoA[calib_null_zero]");
    // advapi32!GetNamedSecurityInfoExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedSecurityInfoExA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<char>(1ULL), bank.Scratch<char*>(3U), bank.Scratch<char*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<char**>(7U), bank.Scratch<char**>(8U)), 0x4B4ULL, false, 0x0U, "GetNamedSecurityInfoExA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedSecurityInfoExA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<char**>(0ULL), FromBits<char**>(0ULL)), 0x57ULL, false, 0x0U, "GetNamedSecurityInfoExA[calib_null_zero]");
    // advapi32!GetNamedSecurityInfoExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedSecurityInfoExW(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<char>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<wchar_t**>(7U), bank.Scratch<wchar_t**>(8U)), 0x4B4ULL, false, 0x0U, "GetNamedSecurityInfoExW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedSecurityInfoExW(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<wchar_t**>(0ULL), FromBits<wchar_t**>(0ULL)), 0x57ULL, false, 0x0U, "GetNamedSecurityInfoExW[calib_null_zero]");
    // advapi32!GetNamedSecurityInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedSecurityInfoW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<ACL**>(5U), bank.Scratch<ACL**>(6U), bank.Scratch<void**>(7U)), 0x57ULL, false, 0x0U, "GetNamedSecurityInfoW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedSecurityInfoW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL**>(0ULL), FromBits<ACL**>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "GetNamedSecurityInfoW[calib_null_zero]");
    // advapi32!GetNumberOfEventLogRecords
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumberOfEventLogRecords(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetNumberOfEventLogRecords[calib_null_zero]");
    // advapi32!GetOldestEventLogRecord
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOldestEventLogRecord(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetOldestEventLogRecord[calib_null_zero]");
    // advapi32!GetPrivateObjectSecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPrivateObjectSecurity(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x7AU, "GetPrivateObjectSecurity[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPrivateObjectSecurity(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x1ULL, false, 0x0U, "GetPrivateObjectSecurity[calib_scratch_cap_256]");
    // advapi32!GetSecurityDescriptorControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorControl(bank.Scratch<void*>(0U), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorControl[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorControl(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorControl[calib_scratch_zero_len]");
    // advapi32!GetSecurityDescriptorGroup
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorGroup(bank.Scratch<void*>(0U), FromBits<void*>(0ULL), bank.OutLen<std::int32_t*>(2U, 0ULL)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorGroup[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorGroup(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::int32_t*>(2U)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorGroup[calib_scratch_zero_len]");
    // advapi32!GetSecurityDescriptorLength
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetSecurityDescriptorLength(bank.Scratch<void*>(0U)), { 0x28ULL, 0x14ULL }, "GetSecurityDescriptorLength[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetSecurityDescriptorLength(bank.SizedStruct<void*>(0U, 256U)), { 0x28ULL, 0x14ULL }, "GetSecurityDescriptorLength[calib_typed_scratch]");
    // advapi32!GetSecurityDescriptorOwner
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorOwner(bank.Scratch<void*>(0U), FromBits<void*>(0ULL), bank.OutLen<std::int32_t*>(2U, 0ULL)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorOwner[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorOwner(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::int32_t*>(2U)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorOwner[calib_scratch_zero_len]");
    // advapi32!GetSecurityDescriptorRMControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorRMControl(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U)), 0xDULL, false, 0x0U, "GetSecurityDescriptorRMControl[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorRMControl(bank.SizedStruct<void*>(0U, 256U), bank.Scratch<std::uint8_t*>(1U)), 0xDULL, false, 0x0U, "GetSecurityDescriptorRMControl[calib_typed_scratch]");
    // advapi32!GetSecurityDescriptorSacl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorSacl(bank.Scratch<void*>(0U), bank.OutLen<std::int32_t*>(1U, 0ULL), FromBits<ACL**>(0ULL), bank.OutLen<std::int32_t*>(3U, 0ULL)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorSacl[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorSacl(bank.Scratch<void*>(0U), bank.Scratch<std::int32_t*>(1U), bank.Scratch<ACL**>(2U), bank.Scratch<std::int32_t*>(3U)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorSacl[calib_scratch_zero_len]");
    // advapi32!GetSecurityInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityInfo(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<ACL**>(5U), bank.Scratch<ACL**>(6U), bank.Scratch<void**>(7U)), 0x57ULL, false, 0x0U, "GetSecurityInfo[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityInfo(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL**>(0ULL), FromBits<ACL**>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "GetSecurityInfo[calib_invalid_handle_zero]");
    // advapi32!GetSecurityInfoExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityInfoExA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<char>(1ULL), bank.Scratch<char*>(3U), bank.Scratch<char*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<char**>(7U), bank.Scratch<char**>(8U)), 0x4B4ULL, false, 0x0U, "GetSecurityInfoExA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityInfoExA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<char**>(0ULL), FromBits<char**>(0ULL)), 0x6ULL, false, 0x0U, "GetSecurityInfoExA[calib_null_zero]");
    // advapi32!GetSecurityInfoExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityInfoExW(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<char>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<wchar_t**>(7U), bank.Scratch<wchar_t**>(8U)), 0x4B4ULL, false, 0x0U, "GetSecurityInfoExW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityInfoExW(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<wchar_t**>(0ULL), FromBits<wchar_t**>(0ULL)), 0x6ULL, false, 0x0U, "GetSecurityInfoExW[calib_null_zero]");
    // advapi32!GetServiceDisplayNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetServiceDisplayNameA(InvalidHandle<SC_HANDLE>(), FromPtr<const char*>(kNonexistentAnsi), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "GetServiceDisplayNameA[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetServiceDisplayNameA(InvalidHandle<SC_HANDLE>(), FromPtr<const char*>(kSampleAnsi), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetServiceDisplayNameA[calib_inv_h_scratch]");
    // advapi32!GetServiceDisplayNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetServiceDisplayNameW(InvalidHandle<SC_HANDLE>(), FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "GetServiceDisplayNameW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetServiceDisplayNameW(InvalidHandle<SC_HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetServiceDisplayNameW[calib_inv_h_scratch]");
    // advapi32!GetServiceKeyNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetServiceKeyNameA(InvalidHandle<SC_HANDLE>(), FromPtr<const char*>(kNonexistentAnsi), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "GetServiceKeyNameA[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetServiceKeyNameA(InvalidHandle<SC_HANDLE>(), FromPtr<const char*>(kSampleAnsi), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetServiceKeyNameA[calib_inv_h_scratch]");
}

TEST(Func_Cap3_AdvApi32, Group_10)
{
    RaiiBank bank;
    // advapi32!GetSidIdentifierAuthority
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSidIdentifierAuthority(FromBits<void*>(1ULL)), 0x3ULL, false, 0x0U, "GetSidIdentifierAuthority[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSidIdentifierAuthority(FromBits<void*>(0ULL)), 0x2ULL, false, 0x0U, "GetSidIdentifierAuthority[calib_null_zero]");
    // advapi32!GetSidSubAuthorityCount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSidSubAuthorityCount(FromBits<void*>(1ULL)), 0x2ULL, false, 0x0U, "GetSidSubAuthorityCount[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSidSubAuthorityCount(FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "GetSidSubAuthorityCount[calib_null_zero]");
    // advapi32!GetStringConditionFromBinary
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStringConditionFromBinary(bank.Scratch<std::uint8_t*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetStringConditionFromBinary[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStringConditionFromBinary(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetStringConditionFromBinary[calib_null_zero]");
    // advapi32!GetThreadWaitChain
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadWaitChain(InvalidHandle<void*>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U), bank.Scratch<std::int32_t*>(6U)), 0x0ULL, false, 0x57U, "GetThreadWaitChain[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadWaitChain(InvalidHandle<void*>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetThreadWaitChain[calib_invalid_handle_zero]");
    // advapi32!GetTrusteeNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTrusteeNameA(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "GetTrusteeNameA[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTrusteeNameA(bank.SizedStruct<void*>(0U, 32U)), 0x0ULL, false, 0x0U, "GetTrusteeNameA[calib_typed_sized32]");
    // advapi32!GetTrusteeNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTrusteeNameW(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "GetTrusteeNameW[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTrusteeNameW(bank.SizedStruct<void*>(0U, 32U)), 0x0ULL, false, 0x0U, "GetTrusteeNameW[calib_typed_sized32]");
    // advapi32!GetTrusteeTypeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTrusteeTypeA(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GetTrusteeTypeA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTrusteeTypeA(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "GetTrusteeTypeA[calib_scratch_zero_len]");
    // advapi32!GetTrusteeTypeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTrusteeTypeW(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GetTrusteeTypeW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTrusteeTypeW(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "GetTrusteeTypeW[calib_scratch_zero_len]");
    // advapi32!GetUserNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserNameA(FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x7AU, "GetUserNameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserNameA(bank.Scratch<char*>(0U), bank.OutLen<std::uint32_t*>(1U, kScratchBytes)), 0x1ULL, false, 0x0U, "GetUserNameA[sized_scratch_buf]");
    // advapi32!I_QueryTagInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_QueryTagInformation(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x57ULL, false, 0x0U, "I_QueryTagInformation[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_QueryTagInformation(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "I_QueryTagInformation[null_zero]");
    // advapi32!I_ScGetCurrentGroupStateW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScGetCurrentGroupStateW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0x32ULL, false, 0x0U, "I_ScGetCurrentGroupStateW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScGetCurrentGroupStateW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<std::uint8_t*>(2U)), 0x32ULL, false, 0x0U, "I_ScGetCurrentGroupStateW[invalid_handle_scratch]");
    // advapi32!I_ScIsSecurityProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScIsSecurityProcess(), 0x0ULL, false, 0x0U, "I_ScIsSecurityProcess[zero_arg_idempotent]");
    // advapi32!I_ScQueryServiceConfig
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScQueryServiceConfig(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 256U)), 0x6ULL, false, 0x0U, "I_ScQueryServiceConfig[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScQueryServiceConfig(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x6ULL, false, 0x0U, "I_ScQueryServiceConfig[calib_invalid_handle_scratch]");
    // advapi32!I_ScSetServiceBitsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScSetServiceBitsA(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<char*>(0ULL)), 0x0ULL, false, 0x32U, "I_ScSetServiceBitsA[calib_invalid_handle_zero]");
    // advapi32!I_ScSetServiceBitsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScSetServiceBitsW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "I_ScSetServiceBitsW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeI_ScSetServiceBitsW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "I_ScSetServiceBitsW[null_ptr_flag1]");
    // advapi32!ImpersonateAnonymousToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImpersonateAnonymousToken(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "ImpersonateAnonymousToken[null_zero]");
    // advapi32!ImpersonateLoggedOnUser
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImpersonateLoggedOnUser(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "ImpersonateLoggedOnUser[null_zero]");
    // advapi32!ImpersonateNamedPipeClient
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImpersonateNamedPipeClient(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "ImpersonateNamedPipeClient[null_zero]");
    // advapi32!ImpersonateSelf
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImpersonateSelf(FromBits<std::uint32_t>(2ULL)), 0x1ULL, false, 0x0U, "ImpersonateSelf[null_ptr_flag2]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImpersonateSelf(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x542U, "ImpersonateSelf[null_ptr_invalid_flag]");
    // advapi32!IsValidAcl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidAcl(FromBits<ACL*>(1ULL)), 0x0ULL, false, 0x538U, "IsValidAcl[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidAcl(FromBits<ACL*>(0ULL)), 0x0ULL, false, 0x538U, "IsValidAcl[calib_NullOrEmpty]");
    // advapi32!IsValidRelativeSecurityDescriptor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidRelativeSecurityDescriptor(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x53AU, "IsValidRelativeSecurityDescriptor[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidRelativeSecurityDescriptor(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x53AU, "IsValidRelativeSecurityDescriptor[calib_null_zero]");
    // advapi32!IsWellKnownSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWellKnownSid(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "IsWellKnownSid[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWellKnownSid(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "IsWellKnownSid[calib_NullOrEmpty]");
    // advapi32!LockServiceDatabase
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLockServiceDatabase(FromBits<SC_HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "LockServiceDatabase[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLockServiceDatabase(InvalidHandle<SC_HANDLE>()), 0x0ULL, false, 0x6U, "LockServiceDatabase[calib_invalid_handle_zero]");
    // advapi32!LogonUserA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLogonUserA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<HANDLE*>(5U)), 0x0ULL, false, 0x57U, "LogonUserA[null_first_out_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLogonUserA(FromBits<const char*>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HANDLE*>(5U)), 0x0ULL, false, 0x57U, "LogonUserA[null_first_out_scratch]");
    // advapi32!LogonUserExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLogonUserExA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<QUOTA_LIMITS*>(0ULL)), 0x0ULL, false, 0x57U, "LogonUserExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLogonUserExA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<HANDLE*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<QUOTA_LIMITS*>(0ULL)), 0x0ULL, false, 0x57U, "LogonUserExA[null_ptr_flag1]");
}

TEST(Func_Cap3_AdvApi32, Group_11)
{
    RaiiBank bank;
    // advapi32!LogonUserExExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLogonUserExExW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE*>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "LogonUserExExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLogonUserExExW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<HANDLE*>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "LogonUserExExW[null_ptr_flag1]");
    // advapi32!LogonUserExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLogonUserExW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<QUOTA_LIMITS*>(0ULL)), 0x0ULL, false, 0x57U, "LogonUserExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLogonUserExW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<HANDLE*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<QUOTA_LIMITS*>(0ULL)), 0x0ULL, false, 0x57U, "LogonUserExW[null_ptr_flag1]");
    // advapi32!LogonUserW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLogonUserW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<HANDLE*>(5U)), 0x0ULL, false, 0x57U, "LogonUserW[null_first_out_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLogonUserW(FromBits<const wchar_t*>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HANDLE*>(5U)), 0x0ULL, false, 0x57U, "LogonUserW[null_first_out_scratch]");
    // advapi32!LookupAccountNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountNameA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6BAU, "LookupAccountNameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountNameA(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.Scratch<char*>(4U), bank.OutLen<std::uint32_t*>(5U, kScratchBytes), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x6BAU, "LookupAccountNameA[sized_scratch_buf]");
    // advapi32!LookupAccountNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountNameW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6BAU, "LookupAccountNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountNameW(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.Scratch<wchar_t*>(4U), bank.OutLen<std::uint32_t*>(5U, kScratchBytes), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x6BAU, "LookupAccountNameW[sized_scratch_buf]");
    // advapi32!LookupAccountSidA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountSidA(FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6BAU, "LookupAccountSidA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountSidA(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<void*>(1U), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.Scratch<char*>(4U), bank.OutLen<std::uint32_t*>(5U, kScratchBytes), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x6BAU, "LookupAccountSidA[sized_scratch_buf]");
    // advapi32!LookupAccountSidW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountSidW(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6BAU, "LookupAccountSidW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupAccountSidW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<wchar_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x57U, "LookupAccountSidW[invalid_handle_scratch]");
    // advapi32!LookupPrivilegeDisplayNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupPrivilegeDisplayNameA(FromPtr<const char*>(kNonexistentAnsi), FromPtr<const char*>(kNonexistentAnsi), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x6BAU, "LookupPrivilegeDisplayNameA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupPrivilegeDisplayNameA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x521U, "LookupPrivilegeDisplayNameA[calib_empty_str]");
    // advapi32!LookupPrivilegeDisplayNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupPrivilegeDisplayNameW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x521U, "LookupPrivilegeDisplayNameW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupPrivilegeDisplayNameW(FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x6BAU, "LookupPrivilegeDisplayNameW[calib_NullOrEmpty]");
    // advapi32!LookupPrivilegeNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupPrivilegeNameA(FromPtr<const char*>(kNonexistentAnsi), FromBits<void*>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6BAU, "LookupPrivilegeNameA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupPrivilegeNameA(FromPtr<const char*>(kSampleAnsi), bank.Scratch<void*>(1U), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6BAU, "LookupPrivilegeNameA[calib_sample_str]");
    // advapi32!LookupPrivilegeValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupPrivilegeValueA(FromPtr<const char*>(kNonexistentAnsi), FromPtr<const char*>(kNonexistentAnsi), FromBits<LUID*>(0ULL)), 0x0ULL, false, 0x6BAU, "LookupPrivilegeValueA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupPrivilegeValueA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<LUID*>(2U)), 0x0ULL, false, 0x521U, "LookupPrivilegeValueA[calib_empty_str]");
    // advapi32!LsaAddAccountRights
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaAddAccountRights(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaAddAccountRights[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaAddAccountRights(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC0000008ULL, false, 0x0U, "LsaAddAccountRights[null_ptr_flag1]");
    // advapi32!LsaAddPrivilegesToAccount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaAddPrivilegesToAccount(FromBits<void*>(0ULL), FromBits<PRIVILEGE_SET*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaAddPrivilegesToAccount[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaAddPrivilegesToAccount(FromBits<void*>(0ULL), bank.Scratch<PRIVILEGE_SET*>(1U)), 0xC0000008ULL, false, 0x0U, "LsaAddPrivilegesToAccount[null_first_out_scratch]");
    // advapi32!LsaClearAuditLog
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaClearAuditLog(bank.Scratch<void*>(0U)), 0xC0030004ULL, false, 0x0U, "LsaClearAuditLog[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaClearAuditLog(FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaClearAuditLog[null_zero]");
    // advapi32!LsaClose
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaClose(FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaClose[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaClose(InvalidHandle<void*>()), 0xC0000008ULL, false, 0x0U, "LsaClose[calib_invalid_handle_zero]");
    // advapi32!LsaConfigureAutoLogonCredentials
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaConfigureAutoLogonCredentials(), 0xC0000061ULL, false, 0x0U, "LsaConfigureAutoLogonCredentials[zero_arg_idempotent]");
    // advapi32!LsaCreateAccount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaCreateAccount(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaCreateAccount[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaCreateAccount(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaCreateAccount[alt_flags_invalid]");
    // advapi32!LsaCreateSecret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaCreateSecret(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaCreateSecret[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaCreateSecret(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaCreateSecret[alt_flags_invalid]");
    // advapi32!LsaCreateTrustedDomain
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaCreateTrustedDomain(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaCreateTrustedDomain[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaCreateTrustedDomain(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaCreateTrustedDomain[alt_flags_invalid]");
    // advapi32!LsaCreateTrustedDomainEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaCreateTrustedDomainEx(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaCreateTrustedDomainEx[null_zero]");
    // advapi32!LsaDelete
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaDelete(FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaDelete[null_zero]");
    // advapi32!LsaDeleteTrustedDomain
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaDeleteTrustedDomain(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaDeleteTrustedDomain[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaDeleteTrustedDomain(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0xC0000008ULL, false, 0x0U, "LsaDeleteTrustedDomain[null_first_out_scratch]");
    // advapi32!LsaDisableUserArso
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaDisableUserArso(FromBits<const void*>(0ULL)), 0xC0030009ULL, false, 0x0U, "LsaDisableUserArso[null_zero]");
    // advapi32!LsaEnableUserArso
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnableUserArso(FromBits<const void*>(0ULL)), 0xC0030009ULL, false, 0x0U, "LsaEnableUserArso[null_zero]");
    // advapi32!LsaEnumerateAccountRights
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumerateAccountRights(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0xC0000008ULL, false, 0x0U, "LsaEnumerateAccountRights[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumerateAccountRights(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0xC0030004ULL, false, 0x0U, "LsaEnumerateAccountRights[invalid_handle_scratch]");
}

TEST(Func_Cap3_AdvApi32, Group_12)
{
    RaiiBank bank;
    // advapi32!LsaEnumerateAccounts
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumerateAccounts(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000008ULL, false, 0x0U, "LsaEnumerateAccounts[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumerateAccounts(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0030004ULL, false, 0x0U, "LsaEnumerateAccounts[invalid_handle_scratch]");
    // advapi32!LsaEnumerateAccountsWithUserRight
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumerateAccountsWithUserRight(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0xC0000008ULL, false, 0x0U, "LsaEnumerateAccountsWithUserRight[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumerateAccountsWithUserRight(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0xC0030004ULL, false, 0x0U, "LsaEnumerateAccountsWithUserRight[invalid_handle_scratch]");
    // advapi32!LsaEnumeratePrivileges
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumeratePrivileges(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000008ULL, false, 0x0U, "LsaEnumeratePrivileges[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumeratePrivileges(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0030004ULL, false, 0x0U, "LsaEnumeratePrivileges[invalid_handle_scratch]");
    // advapi32!LsaEnumeratePrivilegesOfAccount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumeratePrivilegesOfAccount(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0xC0030004ULL, false, 0x0U, "LsaEnumeratePrivilegesOfAccount[invalid_handle_scratch]");
    // advapi32!LsaEnumerateTrustedDomains
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumerateTrustedDomains(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0030004ULL, false, 0x0U, "LsaEnumerateTrustedDomains[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumerateTrustedDomains(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaEnumerateTrustedDomains[null_zero]");
    // advapi32!LsaEnumerateTrustedDomainsEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumerateTrustedDomainsEx(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0030004ULL, false, 0x0U, "LsaEnumerateTrustedDomainsEx[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaEnumerateTrustedDomainsEx(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaEnumerateTrustedDomainsEx[null_zero]");
    // advapi32!LsaGetAppliedCAPIDs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaGetAppliedCAPIDs(FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaGetAppliedCAPIDs[calib_null_zero]");
    // advapi32!LsaGetDeviceRegistrationInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaGetDeviceRegistrationInfo(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "LsaGetDeviceRegistrationInfo[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaGetDeviceRegistrationInfo(FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaGetDeviceRegistrationInfo[calib_null_zero]");
    // advapi32!LsaGetQuotasForAccount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaGetQuotasForAccount(bank.Scratch<void*>(0U), bank.Scratch<QUOTA_LIMITS*>(1U)), 0xC0030004ULL, false, 0x0U, "LsaGetQuotasForAccount[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaGetQuotasForAccount(FromBits<void*>(0ULL), FromBits<QUOTA_LIMITS*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaGetQuotasForAccount[null_zero]");
    // advapi32!LsaGetRemoteUserName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaGetRemoteUserName(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "LsaGetRemoteUserName[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaGetRemoteUserName(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x0U, "LsaGetRemoteUserName[calib_typed_sized32]");
    // advapi32!LsaGetSystemAccessAccount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaGetSystemAccessAccount(bank.Scratch<void*>(0U), FromBits<std::uint32_t*>(0ULL)), 0xC0030004ULL, false, 0x0U, "LsaGetSystemAccessAccount[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaGetSystemAccessAccount(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0xC0030004ULL, false, 0x0U, "LsaGetSystemAccessAccount[invalid_handle_scratch]");
    // advapi32!LsaGetUserName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaGetUserName(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "LsaGetUserName[invalid_handle_scratch]");
    // advapi32!LsaICLookupNames
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaICLookupNames(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::int32_t>(0ULL), FromBits<char>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(9U)), 0xC0030004ULL, false, 0x0U, "LsaICLookupNames[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaICLookupNames(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::int32_t>(1ULL), FromBits<char>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(9U)), 0xC0030004ULL, false, 0x0U, "LsaICLookupNames[alt_flags_1]");
    // advapi32!LsaICLookupSids
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaICLookupSids(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaICLookupSids[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaICLookupSids(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint32_t*>(8U)), 0xC000000DULL, false, 0x0U, "LsaICLookupSids[calib_invalid_handle_scratch]");
    // advapi32!LsaICLookupSidsWithCreds
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaICLookupSidsWithCreds(FromBits<const wchar_t*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaICLookupSidsWithCreds[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaICLookupSidsWithCreds(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(11U)), 0xC000000DULL, false, 0x0U, "LsaICLookupSidsWithCreds[calib_typed_alpha_cap256]");
    // advapi32!LsaIsUserArsoAllowed
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaIsUserArsoAllowed(bank.Scratch<std::uint32_t*>(0U)), 0x0ULL, false, 0x0U, "LsaIsUserArsoAllowed[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaIsUserArsoAllowed(bank.SizedStruct<std::uint32_t*>(0U, 32U)), 0x0ULL, false, 0x0U, "LsaIsUserArsoAllowed[calib_typed_sized32]");
    // advapi32!LsaLookupNames
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupNames(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0xC0030004ULL, false, 0x0U, "LsaLookupNames[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupNames(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaLookupNames[null_zero]");
    // advapi32!LsaLookupNames2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupNames2(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0xC0030004ULL, false, 0x0U, "LsaLookupNames2[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupNames2(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaLookupNames2[null_zero]");
    // advapi32!LsaLookupPrivilegeDisplayName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupPrivilegeDisplayName(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::int16_t*>(3U)), 0xC0030004ULL, false, 0x0U, "LsaLookupPrivilegeDisplayName[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupPrivilegeDisplayName(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int16_t*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaLookupPrivilegeDisplayName[null_zero]");
    // advapi32!LsaLookupPrivilegeName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupPrivilegeName(bank.Scratch<void*>(0U), bank.Scratch<LUID*>(1U), bank.Scratch<void*>(2U)), 0xC0030004ULL, false, 0x0U, "LsaLookupPrivilegeName[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupPrivilegeName(FromBits<void*>(0ULL), FromBits<LUID*>(0ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaLookupPrivilegeName[null_zero]");
    // advapi32!LsaLookupPrivilegeValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupPrivilegeValue(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<LUID*>(2U)), 0xC0030004ULL, false, 0x0U, "LsaLookupPrivilegeValue[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupPrivilegeValue(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<LUID*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaLookupPrivilegeValue[null_zero]");
    // advapi32!LsaLookupSids
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupSids(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaLookupSids[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupSids(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "LsaLookupSids[calib_invalid_handle_scratch]");
    // advapi32!LsaLookupSids2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupSids2(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaLookupSids2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaLookupSids2(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0xC000000DULL, false, 0x0U, "LsaLookupSids2[calib_invalid_handle_scratch]");
    // advapi32!LsaManageSidNameMapping
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaManageSidNameMapping(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "LsaManageSidNameMapping[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaManageSidNameMapping(FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaManageSidNameMapping[calib_null_zero]");
    // advapi32!LsaOpenAccount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenAccount(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaOpenAccount[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenAccount(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaOpenAccount[alt_flags_invalid]");
}

TEST(Func_Cap3_AdvApi32, Group_13)
{
    RaiiBank bank;
    // advapi32!LsaOpenPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenPolicy(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(3U)), 0xC0000022ULL, false, 0x0U, "LsaOpenPolicy[alt_flags_invalid]");
    // advapi32!LsaOpenPolicySce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenPolicySce(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(3U)), 0xC0000061ULL, false, 0x0U, "LsaOpenPolicySce[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenPolicySce(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(3U)), 0xC0000061ULL, false, 0x0U, "LsaOpenPolicySce[alt_flags_invalid]");
    // advapi32!LsaOpenSecret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenSecret(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaOpenSecret[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenSecret(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaOpenSecret[alt_flags_invalid]");
    // advapi32!LsaOpenTrustedDomain
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenTrustedDomain(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaOpenTrustedDomain[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenTrustedDomain(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaOpenTrustedDomain[alt_flags_invalid]");
    // advapi32!LsaOpenTrustedDomainByName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenTrustedDomainByName(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaOpenTrustedDomainByName[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaOpenTrustedDomainByName(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaOpenTrustedDomainByName[alt_flags_invalid]");
    // advapi32!LsaProfileDeleted
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaProfileDeleted(FromBits<const void*>(0ULL)), 0xC0030009ULL, false, 0x0U, "LsaProfileDeleted[null_zero]");
    // advapi32!LsaPurgeLocalSystemAccessTable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaPurgeLocalSystemAccessTable(), 0xC00000BBULL, false, 0x0U, "LsaPurgeLocalSystemAccessTable[calib_zero_arg_v2]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaPurgeLocalSystemAccessTable(), 0xC00000BBULL, false, 0x0U, "LsaPurgeLocalSystemAccessTable[zero_arg_idempotent_repeat]");
    // advapi32!LsaQueryCAPs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryCAPs(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0xC000000DULL, false, 0x0U, "LsaQueryCAPs[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryCAPs(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0xC000000DULL, false, 0x0U, "LsaQueryCAPs[calib_NullOrEmpty]");
    // advapi32!LsaQueryDomainInformationPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryDomainInformationPolicy(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(2U)), 0xC0030004ULL, false, 0x0U, "LsaQueryDomainInformationPolicy[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryDomainInformationPolicy(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0xC0030004ULL, false, 0x0U, "LsaQueryDomainInformationPolicy[invalid_handle_scratch]");
    // advapi32!LsaQueryForestTrustInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryForestTrustInformation(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xC0030004ULL, false, 0x0U, "LsaQueryForestTrustInformation[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryForestTrustInformation(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaQueryForestTrustInformation[null_zero]");
    // advapi32!LsaQueryForestTrustInformation2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryForestTrustInformation2(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0xC0030004ULL, false, 0x0U, "LsaQueryForestTrustInformation2[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryForestTrustInformation2(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaQueryForestTrustInformation2[null_zero]");
    // advapi32!LsaQueryInfoTrustedDomain
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryInfoTrustedDomain(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(2U)), 0xC0030004ULL, false, 0x0U, "LsaQueryInfoTrustedDomain[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryInfoTrustedDomain(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0xC0030004ULL, false, 0x0U, "LsaQueryInfoTrustedDomain[invalid_handle_scratch]");
    // advapi32!LsaQueryInformationPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryInformationPolicy(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(2U)), 0xC0030004ULL, false, 0x0U, "LsaQueryInformationPolicy[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryInformationPolicy(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0xC0030004ULL, false, 0x0U, "LsaQueryInformationPolicy[invalid_handle_scratch]");
    // advapi32!LsaQueryLocalSystemAccess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryLocalSystemAccess(bank.Scratch<void*>(0U), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0xC00000BBULL, false, 0x0U, "LsaQueryLocalSystemAccess[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryLocalSystemAccess(bank.OutLen<void*>(0U, kScratchBytes), bank.Scratch<std::uint32_t*>(1U)), 0xC00000BBULL, false, 0x0U, "LsaQueryLocalSystemAccess[calib_typed_alpha_cap256]");
    // advapi32!LsaQueryLocalSystemAccessAll
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryLocalSystemAccessAll(bank.Scratch<void*>(0U)), 0xC00000BBULL, false, 0x0U, "LsaQueryLocalSystemAccessAll[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryLocalSystemAccessAll(bank.SizedStruct<void*>(0U, 32U)), 0xC00000BBULL, false, 0x0U, "LsaQueryLocalSystemAccessAll[calib_typed_sized32]");
    // advapi32!LsaQuerySecret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQuerySecret(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<LARGE_INTEGER*>(2U), bank.Scratch<void*>(3U), bank.Scratch<LARGE_INTEGER*>(4U)), 0xC0020003ULL, false, 0x0U, "LsaQuerySecret[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQuerySecret(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<LARGE_INTEGER*>(0ULL), FromBits<void*>(0ULL), FromBits<LARGE_INTEGER*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaQuerySecret[null_zero]");
    // advapi32!LsaQuerySecurityObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQuerySecurityObject(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(2U)), 0xC0030004ULL, false, 0x0U, "LsaQuerySecurityObject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQuerySecurityObject(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0xC0030004ULL, false, 0x0U, "LsaQuerySecurityObject[invalid_handle_scratch]");
    // advapi32!LsaQueryTrustedDomainInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryTrustedDomainInfo(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaQueryTrustedDomainInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryTrustedDomainInfo(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaQueryTrustedDomainInfo[invalid_handle_scratch]");
    // advapi32!LsaQueryTrustedDomainInfoByName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryTrustedDomainInfoByName(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaQueryTrustedDomainInfoByName[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaQueryTrustedDomainInfoByName(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(3U)), 0xC0030004ULL, false, 0x0U, "LsaQueryTrustedDomainInfoByName[invalid_handle_scratch]");
    // advapi32!LsaRemoveAccountRights
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaRemoveAccountRights(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaRemoveAccountRights[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaRemoveAccountRights(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC0000008ULL, false, 0x0U, "LsaRemoveAccountRights[null_ptr_flag1]");
    // advapi32!LsaRemovePrivilegesFromAccount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaRemovePrivilegesFromAccount(FromBits<void*>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<PRIVILEGE_SET*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaRemovePrivilegesFromAccount[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaRemovePrivilegesFromAccount(FromBits<void*>(0ULL), FromBits<std::uint8_t>(1ULL), FromBits<PRIVILEGE_SET*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaRemovePrivilegesFromAccount[null_ptr_flag1]");
    // advapi32!LsaRetrievePrivateData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaRetrievePrivateData(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xC0030009ULL, false, 0x0U, "LsaRetrievePrivateData[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaRetrievePrivateData(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaRetrievePrivateData[null_zero]");
    // advapi32!LsaSetCAPs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetCAPs(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000061ULL, false, 0x0U, "LsaSetCAPs[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetCAPs(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "LsaSetCAPs[null_ptr_flag1]");
    // advapi32!LsaSetDomainInformationPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetDomainInformationPolicy(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetDomainInformationPolicy[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetDomainInformationPolicy(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetDomainInformationPolicy[null_ptr_flag1]");
    // advapi32!LsaSetForestTrustInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetForestTrustInformation(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaSetForestTrustInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetForestTrustInformation(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t>(1ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaSetForestTrustInformation[null_ptr_flag1]");
}

TEST(Func_Cap3_AdvApi32, Group_14)
{
    RaiiBank bank;
    // advapi32!LsaSetForestTrustInformation2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetForestTrustInformation2(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaSetForestTrustInformation2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetForestTrustInformation2(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint8_t>(1ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LsaSetForestTrustInformation2[null_ptr_flag1]");
    // advapi32!LsaSetInformationPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetInformationPolicy(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetInformationPolicy[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetInformationPolicy(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetInformationPolicy[null_ptr_flag1]");
    // advapi32!LsaSetInformationTrustedDomain
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetInformationTrustedDomain(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetInformationTrustedDomain[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetInformationTrustedDomain(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetInformationTrustedDomain[null_ptr_flag1]");
    // advapi32!LsaSetLocalSystemAccess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetLocalSystemAccess(FromBits<void*>(0ULL)), 0xC0030009ULL, false, 0x0U, "LsaSetLocalSystemAccess[null_zero]");
    // advapi32!LsaSetQuotasForAccount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetQuotasForAccount(FromBits<void*>(0ULL), FromBits<QUOTA_LIMITS*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetQuotasForAccount[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetQuotasForAccount(FromBits<void*>(0ULL), bank.Scratch<QUOTA_LIMITS*>(1U)), 0xC0000008ULL, false, 0x0U, "LsaSetQuotasForAccount[null_first_out_scratch]");
    // advapi32!LsaSetSecret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetSecret(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetSecret[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetSecret(FromBits<void*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xC0000008ULL, false, 0x0U, "LsaSetSecret[null_first_out_scratch]");
    // advapi32!LsaSetSecurityObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetSecurityObject(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetSecurityObject[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetSecurityObject(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetSecurityObject[null_ptr_flag1]");
    // advapi32!LsaSetSystemAccessAccount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetSystemAccessAccount(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetSystemAccessAccount[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetSystemAccessAccount(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetSystemAccessAccount[null_ptr_flag1]");
    // advapi32!LsaSetTrustedDomainInfoByName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetTrustedDomainInfoByName(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetTrustedDomainInfoByName[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetTrustedDomainInfoByName(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetTrustedDomainInfoByName[null_ptr_flag1]");
    // advapi32!LsaSetTrustedDomainInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetTrustedDomainInformation(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetTrustedDomainInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaSetTrustedDomainInformation(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaSetTrustedDomainInformation[null_ptr_flag1]");
    // advapi32!LsaStorePrivateData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaStorePrivateData(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "LsaStorePrivateData[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaStorePrivateData(FromBits<void*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xC0000008ULL, false, 0x0U, "LsaStorePrivateData[null_first_out_scratch]");
    // advapi32!LsaValidateProcUniqueLuid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLsaValidateProcUniqueLuid(FromBits<const void*>(0ULL)), 0xC0030009ULL, false, 0x0U, "LsaValidateProcUniqueLuid[null_zero]");
    // advapi32!MIDL_user_free_Ext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMIDL_user_free_Ext(FromBits<HLOCAL>(0ULL)), 0x0ULL, false, 0x0U, "MIDL_user_free_Ext[null_zero]");
    // advapi32!MakeAbsoluteSD
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMakeAbsoluteSD(FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(8U, 0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(10U, 0ULL)), 0x0ULL, false, 0x57U, "MakeAbsoluteSD[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMakeAbsoluteSD(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<void*>(7U), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.Scratch<void*>(9U), bank.OutLen<std::uint32_t*>(10U, 0ULL)), 0x0ULL, false, 0x551U, "MakeAbsoluteSD[invalid_handle_scratch]");
    // advapi32!MakeAbsoluteSD2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMakeAbsoluteSD2(FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x57U, "MakeAbsoluteSD2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMakeAbsoluteSD2(bank.Scratch<void*>(0U), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x57U, "MakeAbsoluteSD2[invalid_handle_scratch]");
    // advapi32!NotifyChangeEventLog
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyChangeEventLog(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "NotifyChangeEventLog[null_zero]");
    // advapi32!NotifyServiceStatusChange
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyServiceStatusChange(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "NotifyServiceStatusChange[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyServiceStatusChange(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "NotifyServiceStatusChange[invalid_handle_scratch]");
    // advapi32!NotifyServiceStatusChangeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyServiceStatusChangeA(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "NotifyServiceStatusChangeA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyServiceStatusChangeA(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "NotifyServiceStatusChangeA[invalid_handle_scratch]");
    // advapi32!NotifyServiceStatusChangeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyServiceStatusChangeW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "NotifyServiceStatusChangeW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyServiceStatusChangeW(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "NotifyServiceStatusChangeW[invalid_handle_scratch]");
    // advapi32!NpGetUserName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNpGetUserName(InvalidHandle<HANDLE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "NpGetUserName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNpGetUserName(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "NpGetUserName[invalid_handle_scratch]");
    // advapi32!ObjectCloseAuditAlarmA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectCloseAuditAlarmA(FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "ObjectCloseAuditAlarmA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectCloseAuditAlarmA(FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x522U, "ObjectCloseAuditAlarmA[null_ptr_flag1]");
    // advapi32!ObjectCloseAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectCloseAuditAlarmW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "ObjectCloseAuditAlarmW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectCloseAuditAlarmW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x522U, "ObjectCloseAuditAlarmW[null_ptr_flag1]");
    // advapi32!ObjectDeleteAuditAlarmA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectDeleteAuditAlarmA(FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "ObjectDeleteAuditAlarmA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectDeleteAuditAlarmA(FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x522U, "ObjectDeleteAuditAlarmA[null_ptr_flag1]");
    // advapi32!ObjectDeleteAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectDeleteAuditAlarmW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "ObjectDeleteAuditAlarmW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectDeleteAuditAlarmW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x522U, "ObjectDeleteAuditAlarmW[null_ptr_flag1]");
    // advapi32!ObjectOpenAuditAlarmA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectOpenAuditAlarmA(FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<void*>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<PRIVILEGE_SET*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x522U, "ObjectOpenAuditAlarmA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectOpenAuditAlarmA(FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<PRIVILEGE_SET*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x522U, "ObjectOpenAuditAlarmA[calib_null_zero]");
}

TEST(Func_Cap3_AdvApi32, Group_15)
{
    RaiiBank bank;
    // advapi32!ObjectOpenAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectOpenAuditAlarmW(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<PRIVILEGE_SET*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x522U, "ObjectOpenAuditAlarmW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectOpenAuditAlarmW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<PRIVILEGE_SET*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x522U, "ObjectOpenAuditAlarmW[calib_null_zero]");
    // advapi32!ObjectPrivilegeAuditAlarmA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectPrivilegeAuditAlarmA(FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<PRIVILEGE_SET*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x522U, "ObjectPrivilegeAuditAlarmA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectPrivilegeAuditAlarmA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(1U), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<PRIVILEGE_SET*>(4U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x522U, "ObjectPrivilegeAuditAlarmA[invalid_handle_scratch]");
    // advapi32!ObjectPrivilegeAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectPrivilegeAuditAlarmW(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<PRIVILEGE_SET*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x522U, "ObjectPrivilegeAuditAlarmW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectPrivilegeAuditAlarmW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<PRIVILEGE_SET*>(4U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x522U, "ObjectPrivilegeAuditAlarmW[invalid_handle_scratch]");
    // advapi32!OpenEncryptedFileRawA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenEncryptedFileRawA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "OpenEncryptedFileRawA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenEncryptedFileRawA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0x57ULL, false, 0x57U, "OpenEncryptedFileRawA[invalid_handle_scratch]");
    // advapi32!OpenProcessToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenProcessToken(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "OpenProcessToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenProcessToken(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "OpenProcessToken[null_zero]");
    // advapi32!OpenServiceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenServiceW(FromBits<SC_HANDLE>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "OpenServiceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenServiceW(InvalidHandle<SC_HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "OpenServiceW[calib_invalid_handle_scratch]");
    // advapi32!OpenThreadToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenThreadToken(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "OpenThreadToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenThreadToken(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "OpenThreadToken[null_zero]");
    // advapi32!OpenTraceA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenTraceA(bank.Scratch<void*>(0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceA[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenTraceA(FromBits<void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceA[null_zero]");
    // advapi32!OpenTraceW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenTraceW(bank.Scratch<void*>(0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenTraceW(FromBits<void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenTraceW[null_zero]");
    // advapi32!PerfAddCounters
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfAddCounters(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfAddCounters[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfAddCounters(InvalidHandle<HANDLE>(), bank.OutLen<void*>(1U, 0ULL), FromBits<std::uint32_t>(16ULL)), 0x57ULL, false, 0x0U, "PerfAddCounters[calib_inv_h_sized32]");
    // advapi32!PerfCloseQueryHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfCloseQueryHandle(FromBits<HANDLE>(0ULL)), 0x57ULL, false, 0x0U, "PerfCloseQueryHandle[null_zero]");
    // advapi32!PerfDecrementULongCounterValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfDecrementULongCounterValue(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfDecrementULongCounterValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfDecrementULongCounterValue(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfDecrementULongCounterValue[calib_invalid_handle_zero]");
    // advapi32!PerfDecrementULongLongCounterValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfDecrementULongLongCounterValue(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfDecrementULongLongCounterValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfDecrementULongLongCounterValue(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfDecrementULongLongCounterValue[calib_invalid_handle_zero]");
    // advapi32!PerfDeleteCounters
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfDeleteCounters(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfDeleteCounters[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfDeleteCounters(InvalidHandle<HANDLE>(), bank.OutLen<void*>(1U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfDeleteCounters[calib_invalid_handle_scratch]");
    // advapi32!PerfDeleteInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfDeleteInstance(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "PerfDeleteInstance[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfDeleteInstance(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "PerfDeleteInstance[calib_invalid_handle_zero]");
    // advapi32!PerfEnumerateCounterSet
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfEnumerateCounterSet(FromPtr<const wchar_t*>(kSampleWide), InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x6BAULL, false, 0x0U, "PerfEnumerateCounterSet[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokePerfEnumerateCounterSet(FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<GUID*>(), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), { 0x5ULL, 0x8ULL, 0xEAULL }, "PerfEnumerateCounterSet[invalid_handle_scratch]");
    // advapi32!PerfEnumerateCounterSetInstances
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfEnumerateCounterSetInstances(FromPtr<const wchar_t*>(kSampleWide), InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x6BAULL, false, 0x35U, "PerfEnumerateCounterSetInstances[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokePerfEnumerateCounterSetInstances(FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), { 0x5ULL, 0x1068ULL }, "PerfEnumerateCounterSetInstances[invalid_handle_scratch]");
    // advapi32!PerfIncrementULongCounterValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfIncrementULongCounterValue(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfIncrementULongCounterValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfIncrementULongCounterValue(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfIncrementULongCounterValue[calib_invalid_handle_zero]");
    // advapi32!PerfIncrementULongLongCounterValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfIncrementULongLongCounterValue(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfIncrementULongLongCounterValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfIncrementULongLongCounterValue(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfIncrementULongLongCounterValue[calib_invalid_handle_zero]");
    // advapi32!PerfOpenQueryHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfOpenQueryHandle(FromPtr<const wchar_t*>(kSampleWide), FromBits<HANDLE*>(0ULL)), 0x57ULL, false, 0x0U, "PerfOpenQueryHandle[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfOpenQueryHandle(FromBits<const wchar_t*>(0ULL), FromBits<HANDLE*>(0ULL)), 0x57ULL, false, 0x0U, "PerfOpenQueryHandle[calib_null_zero]");
    // advapi32!PerfQueryCounterData
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfQueryCounterData(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "PerfQueryCounterData[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfQueryCounterData(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "PerfQueryCounterData[null_zero]");
    // advapi32!PerfQueryCounterInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfQueryCounterInfo(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "PerfQueryCounterInfo[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfQueryCounterInfo(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "PerfQueryCounterInfo[null_zero]");
    // advapi32!PerfQueryCounterSetRegistrationInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfQueryCounterSetRegistrationInfo(FromPtr<const wchar_t*>(kSampleWide), InvalidGuidPtr<const GUID*>(), InvalidHandle<std::uint32_t>(), InvalidHandle<std::uint32_t>(), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x6BAULL, false, 0x35U, "PerfQueryCounterSetRegistrationInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokePerfQueryCounterSetRegistrationInfo(FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<const GUID*>(), InvalidHandle<std::uint32_t>(), InvalidHandle<std::uint32_t>(), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL)), { 0x5ULL, 0x1068ULL }, "PerfQueryCounterSetRegistrationInfo[invalid_handle_scratch]");
    // advapi32!PerfQueryInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfQueryInstance(FromBits<HANDLE>(0ULL), FromBits<const GUID*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "PerfQueryInstance[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfQueryInstance(InvalidHandle<HANDLE>(), FromBits<const GUID*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "PerfQueryInstance[calib_invalid_handle_zero]");
    // advapi32!PerfRegEnumKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfRegEnumKey(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint16_t*>(2U), FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint16_t*>(4U), bank.Scratch<std::uint64_t*>(5U)), 0x103ULL, false, 0x0U, "PerfRegEnumKey[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfRegEnumKey(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint16_t*>(2U), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint16_t*>(4U), bank.Scratch<std::uint64_t*>(5U)), 0x103ULL, false, 0x0U, "PerfRegEnumKey[alt_flags_invalid]");
}

TEST(Func_Cap3_AdvApi32, Group_16)
{
    RaiiBank bank;
    // advapi32!PerfRegEnumValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfRegEnumValue(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 64U), bank.SizedStruct<std::uint32_t*>(3U, 64U), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.SizedStruct<std::uint8_t*>(5U, 64U), bank.SizedStruct<std::uint32_t*>(6U, 64U), bank.SizedStruct<std::uint32_t*>(7U, 64U)), 0x57ULL, false, 0x0U, "PerfRegEnumValue[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfRegEnumValue(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U), bank.SizedStruct<std::uint32_t*>(3U, 32U), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.SizedStruct<std::uint8_t*>(5U, 32U), bank.SizedStruct<std::uint32_t*>(6U, 32U), bank.SizedStruct<std::uint32_t*>(7U, 32U)), 0x57ULL, false, 0x0U, "PerfRegEnumValue[calib_inv_h_sized32]");
    // advapi32!PerfRegQueryValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfRegQueryValue(FromBits<HKEY>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "PerfRegQueryValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfRegQueryValue(InvalidHandle<HKEY>(), bank.SizedStruct<const void*>(1U, 64U), bank.SizedStruct<std::uint32_t*>(2U, 64U), bank.SizedStruct<std::uint32_t*>(3U, 64U), bank.SizedStruct<std::uint8_t*>(4U, 64U), bank.SizedStruct<std::uint32_t*>(5U, 64U), bank.SizedStruct<std::uint32_t*>(6U, 64U)), 0x57ULL, false, 0x0U, "PerfRegQueryValue[calib_inv_h_scratch]");
    // advapi32!PerfRegSetValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfRegSetValue(FromBits<std::int32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x3F2ULL, false, 0x0U, "PerfRegSetValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfRegSetValue(FromBits<std::int32_t>(1ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x3F2ULL, false, 0x0U, "PerfRegSetValue[null_ptr_flag1]");
    // advapi32!PerfSetCounterRefValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetCounterRefValue(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(16ULL), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x0U, "PerfSetCounterRefValue[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetCounterRefValue(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "PerfSetCounterRefValue[null_zero]");
    // advapi32!PerfSetCounterSetInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetCounterSetInfo(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfSetCounterSetInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetCounterSetInfo(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfSetCounterSetInfo[calib_invalid_handle_scratch]");
    // advapi32!PerfSetULongCounterValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetULongCounterValue(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfSetULongCounterValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetULongCounterValue(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfSetULongCounterValue[calib_invalid_handle_zero]");
    // advapi32!PerfSetULongLongCounterValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetULongLongCounterValue(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfSetULongLongCounterValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetULongLongCounterValue(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfSetULongLongCounterValue[calib_invalid_handle_zero]");
    // advapi32!PerfStartProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfStartProvider(FromBits<GUID*>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE*>(0ULL)), 0x57ULL, false, 0x0U, "PerfStartProvider[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfStartProvider(FromBits<GUID*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<HANDLE*>(2U)), 0x57ULL, false, 0x0U, "PerfStartProvider[null_first_out_scratch]");
    // advapi32!PerfStartProviderEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfStartProviderEx(FromBits<GUID*>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE*>(0ULL)), 0x57ULL, false, 0x0U, "PerfStartProviderEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfStartProviderEx(InvalidHandle<GUID*>(), FromBits<void*>(0ULL), FromBits<HANDLE*>(0ULL)), 0x57ULL, false, 0x0U, "PerfStartProviderEx[calib_invalid_handle_zero]");
    // advapi32!PrivilegeCheck
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivilegeCheck(InvalidHandle<HANDLE>(), bank.OutLen<PRIVILEGE_SET*>(1U, kScratchBytes), bank.SizedStruct<std::int32_t*>(2U, 64U)), 0x0ULL, false, 0x6U, "PrivilegeCheck[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivilegeCheck(InvalidHandle<HANDLE>(), bank.OutLen<PRIVILEGE_SET*>(1U, 0ULL), bank.SizedStruct<std::int32_t*>(2U, 32U)), 0x0ULL, false, 0x6U, "PrivilegeCheck[calib_inv_h_sized32]");
    // advapi32!PrivilegedServiceAuditAlarmA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivilegedServiceAuditAlarmA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), InvalidHandle<HANDLE>(), FromBits<PRIVILEGE_SET*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x522U, "PrivilegedServiceAuditAlarmA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivilegedServiceAuditAlarmA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), InvalidHandle<HANDLE>(), bank.Scratch<PRIVILEGE_SET*>(3U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x522U, "PrivilegedServiceAuditAlarmA[invalid_handle_scratch]");
    // advapi32!PrivilegedServiceAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivilegedServiceAuditAlarmW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), InvalidHandle<HANDLE>(), FromBits<PRIVILEGE_SET*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x522U, "PrivilegedServiceAuditAlarmW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivilegedServiceAuditAlarmW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), InvalidHandle<HANDLE>(), bank.Scratch<PRIVILEGE_SET*>(3U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x522U, "PrivilegedServiceAuditAlarmW[invalid_handle_scratch]");
    // advapi32!ProcessTrace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcessTrace(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL)), 0x18ULL, false, 0x0U, "ProcessTrace[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcessTrace(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL)), 0x57ULL, false, 0x0U, "ProcessTrace[null_ptr_flag1]");
    // advapi32!QueryAllTracesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryAllTracesA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "QueryAllTracesA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryAllTracesA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(2U, kScratchBytes)), 0x57ULL, false, 0x0U, "QueryAllTracesA[calib_scratch_cap_256]");
    // advapi32!QueryAllTracesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryAllTracesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "QueryAllTracesW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryAllTracesW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(2U, kScratchBytes)), 0x57ULL, false, 0x0U, "QueryAllTracesW[calib_scratch_cap_256]");
    // advapi32!QueryLocalUserServiceName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryLocalUserServiceName(FromBits<std::uintptr_t>(0ULL), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x57ULL, false, 0x0U, "QueryLocalUserServiceName[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryLocalUserServiceName(FromBits<std::uintptr_t>(0ULL), bank.Scratch<char*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x57ULL, false, 0x0U, "QueryLocalUserServiceName[calib_scratch_zero_len]");
    // advapi32!QueryRecoveryAgentsOnEncryptedFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryRecoveryAgentsOnEncryptedFile(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "QueryRecoveryAgentsOnEncryptedFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryRecoveryAgentsOnEncryptedFile(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U)), 0x57ULL, false, 0x57U, "QueryRecoveryAgentsOnEncryptedFile[invalid_handle_scratch]");
    // advapi32!QueryServiceConfig2W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceConfig2W(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x7CU, "QueryServiceConfig2W[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceConfig2W(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x7CU, "QueryServiceConfig2W[calib_invalid_handle_zero]");
    // advapi32!QueryServiceConfigW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceConfigW(InvalidHandle<SC_HANDLE>(), bank.Scratch<QUERY_SERVICE_CONFIGW*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "QueryServiceConfigW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceConfigW(InvalidHandle<SC_HANDLE>(), FromBits<QUERY_SERVICE_CONFIGW*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "QueryServiceConfigW[calib_invalid_handle_zero]");
    // advapi32!QueryServiceLockStatusA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceLockStatusA(InvalidHandle<SC_HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "QueryServiceLockStatusA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceLockStatusA(InvalidHandle<SC_HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "QueryServiceLockStatusA[calib_invalid_handle_zero]");
    // advapi32!QueryServiceLockStatusW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceLockStatusW(InvalidHandle<SC_HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "QueryServiceLockStatusW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceLockStatusW(InvalidHandle<SC_HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "QueryServiceLockStatusW[calib_invalid_handle_zero]");
    // advapi32!QueryServiceStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceStatus(InvalidHandle<SC_HANDLE>(), FromBits<SERVICE_STATUS*>(0ULL)), 0x0ULL, false, 0x6U, "QueryServiceStatus[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceStatus(InvalidHandle<SC_HANDLE>(), bank.Scratch<SERVICE_STATUS*>(1U)), 0x0ULL, false, 0x6U, "QueryServiceStatus[calib_invalid_handle_scratch]");
    // advapi32!QueryServiceStatusEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceStatusEx(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x7AU, "QueryServiceStatusEx[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryServiceStatusEx(InvalidHandle<SC_HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint8_t*>(2U, 64U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x0ULL, false, 0x6U, "QueryServiceStatusEx[calib_inv_h_scratch]");
    // advapi32!QueryTraceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryTraceA(FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kNonexistentAnsi), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "QueryTraceA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryTraceA(FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(2U)), 0x18ULL, false, 0x18U, "QueryTraceA[calib_empty_str]");
    // advapi32!QueryTraceProcessingHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryTraceProcessingHandle(InvalidHandle<std::uint64_t>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x6ULL, false, 0x0U, "QueryTraceProcessingHandle[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryTraceProcessingHandle(InvalidHandle<std::uint64_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(6U, kScratchBytes)), 0x6ULL, false, 0x0U, "QueryTraceProcessingHandle[sized_scratch_buf]");
}

TEST(Func_Cap3_AdvApi32, Group_17)
{
    RaiiBank bank;
    // advapi32!QueryTraceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryTraceW(FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "QueryTraceW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryTraceW(FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U)), 0x18ULL, false, 0x18U, "QueryTraceW[calib_empty_str]");
    // advapi32!QueryUserServiceName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryUserServiceName(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x57ULL, false, 0x0U, "QueryUserServiceName[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryUserServiceName(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(3U), bank.Scratch<std::uint32_t*>(4U)), 0x57ULL, false, 0x0U, "QueryUserServiceName[calib_scratch_zero_len]");
    // advapi32!QueryUserServiceNameForContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryUserServiceNameForContext(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint64_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x57ULL, false, 0x0U, "QueryUserServiceNameForContext[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryUserServiceNameForContext(FromBits<const wchar_t*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "QueryUserServiceNameForContext[calib_null_zero]");
    // advapi32!QueryUsersOnEncryptedFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryUsersOnEncryptedFile(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "QueryUsersOnEncryptedFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryUsersOnEncryptedFile(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U)), 0x57ULL, false, 0x57U, "QueryUsersOnEncryptedFile[invalid_handle_scratch]");
    // advapi32!ReadEncryptedFileRaw
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadEncryptedFileRaw(FromBits<void*>(1ULL), FromBits<void*>(1ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "ReadEncryptedFileRaw[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadEncryptedFileRaw(FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "ReadEncryptedFileRaw[invalid_handle_scratch]");
    // advapi32!ReadEventLogA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadEventLogA(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "ReadEventLogA[null_zero]");
    // advapi32!ReadEventLogW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadEventLogW(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "ReadEventLogW[null_zero]");
    // advapi32!RegCopyTreeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCopyTreeA(InvalidHandle<HKEY>(), FromBits<const char*>(0ULL), InvalidHandle<HKEY>()), 0x6ULL, false, 0x0U, "RegCopyTreeA[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCopyTreeA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), InvalidHandle<HKEY>()), 0x6ULL, false, 0x0U, "RegCopyTreeA[calib_invalid_handle_scratch]");
    // advapi32!RegCopyTreeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCopyTreeW(InvalidHandle<HKEY>(), FromBits<const wchar_t*>(0ULL), InvalidHandle<HKEY>()), 0x6ULL, false, 0x0U, "RegCopyTreeW[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCopyTreeW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), InvalidHandle<HKEY>()), 0x6ULL, false, 0x0U, "RegCopyTreeW[calib_invalid_handle_scratch]");
    // advapi32!RegCreateKeyExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x3F2ULL, false, 0x0U, "RegCreateKeyExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegCreateKeyExA[null_ptr_flag1]");
    // advapi32!RegCreateKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x3F2ULL, false, 0x0U, "RegCreateKeyExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegCreateKeyExW[null_ptr_flag1]");
    // advapi32!RegCreateKeyTransactedA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyTransactedA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x1A2CULL, false, 0x0U, "RegCreateKeyTransactedA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyTransactedA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "RegCreateKeyTransactedA[null_ptr_flag1]");
    // advapi32!RegCreateKeyTransactedW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyTransactedW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x1A2CULL, false, 0x0U, "RegCreateKeyTransactedW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyTransactedW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "RegCreateKeyTransactedW[null_ptr_flag1]");
    // advapi32!RegCreateKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<HKEY*>(0ULL)), 0x57ULL, false, 0x0U, "RegCreateKeyW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), bank.Scratch<HKEY*>(2U)), 0x3F2ULL, false, 0x0U, "RegCreateKeyW[null_first_out_flag1]");
    // advapi32!RegDeleteKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL)), 0x57ULL, false, 0x0U, "RegDeleteKeyA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyA(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi)), 0x6ULL, false, 0x0U, "RegDeleteKeyA[calib_inv_h_scratch]");
    // advapi32!RegDeleteKeyExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "RegDeleteKeyExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExA(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteKeyExA[calib_inv_h_scratch]");
    // advapi32!RegDeleteKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "RegDeleteKeyExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteKeyExW[calib_inv_h_scratch]");
    // advapi32!RegDeleteKeyTransactedA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyTransactedA(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), bank.SizedStruct<void*>(5U, 64U)), 0x57ULL, false, 0x0U, "RegDeleteKeyTransactedA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyTransactedA(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), bank.SizedStruct<void*>(5U, 32U)), 0x57ULL, false, 0x0U, "RegDeleteKeyTransactedA[calib_inv_h_sized32]");
    // advapi32!RegDeleteKeyTransactedW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyTransactedW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), bank.SizedStruct<void*>(5U, 64U)), 0x57ULL, false, 0x0U, "RegDeleteKeyTransactedW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyTransactedW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), bank.SizedStruct<void*>(5U, 32U)), 0x57ULL, false, 0x0U, "RegDeleteKeyTransactedW[calib_inv_h_sized32]");
    // advapi32!RegDeleteTreeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteTreeW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteTreeW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteTreeW(FromBits<HKEY>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x6ULL, false, 0x0U, "RegDeleteTreeW[null_first_out_scratch]");
    // advapi32!RegDeleteValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteValueA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteValueA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteValueA(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi)), 0x6ULL, false, 0x0U, "RegDeleteValueA[calib_inv_h_scratch]");
    // advapi32!RegDeleteValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteValueW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteValueW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteValueW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide)), 0x6ULL, false, 0x0U, "RegDeleteValueW[calib_inv_h_scratch]");
    // advapi32!RegDisableReflectionKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDisableReflectionKey(FromBits<HKEY>(0ULL)), 0x0ULL, false, 0x0U, "RegDisableReflectionKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDisableReflectionKey(InvalidHandle<HKEY>()), 0x0ULL, false, 0x0U, "RegDisableReflectionKey[calib_invalid_handle_zero]");
    // advapi32!RegEnableReflectionKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnableReflectionKey(FromBits<HKEY>(0ULL)), 0x0ULL, false, 0x0U, "RegEnableReflectionKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnableReflectionKey(InvalidHandle<HKEY>()), 0x0ULL, false, 0x0U, "RegEnableReflectionKey[calib_invalid_handle_zero]");
    // advapi32!RegEnumKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x6ULL, false, 0x0U, "RegEnumKeyA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(16ULL)), 0x6ULL, false, 0x0U, "RegEnumKeyA[calib_inv_h_sized32]");
}

TEST(Func_Cap3_AdvApi32, Group_18)
{
    RaiiBank bank;
    // advapi32!RegEnumKeyExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyExA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.Scratch<char*>(5U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes), bank.SizedStruct<FILETIME*>(7U, 64U)), 0x57ULL, false, 0x0U, "RegEnumKeyExA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyExA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.Scratch<char*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.SizedStruct<FILETIME*>(7U, 32U)), 0x57ULL, false, 0x0U, "RegEnumKeyExA[calib_inv_h_sized32]");
    // advapi32!RegEnumKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyExW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.Scratch<wchar_t*>(5U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes), bank.SizedStruct<FILETIME*>(7U, 64U)), 0x57ULL, false, 0x0U, "RegEnumKeyExW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyExW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.Scratch<wchar_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.SizedStruct<FILETIME*>(7U, 32U)), 0x57ULL, false, 0x0U, "RegEnumKeyExW[calib_inv_h_sized32]");
    // advapi32!RegEnumKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x6ULL, false, 0x0U, "RegEnumKeyW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(16ULL)), 0x6ULL, false, 0x0U, "RegEnumKeyW[calib_inv_h_sized32]");
    // advapi32!RegEnumValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumValueW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.SizedStruct<std::uint32_t*>(5U, 64U), bank.SizedStruct<std::uint8_t*>(6U, 64U), bank.OutLen<std::uint32_t*>(7U, kScratchBytes)), 0x57ULL, false, 0x0U, "RegEnumValueW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumValueW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.SizedStruct<std::uint32_t*>(5U, 32U), bank.SizedStruct<std::uint8_t*>(6U, 32U), bank.OutLen<std::uint32_t*>(7U, 0ULL)), 0x57ULL, false, 0x0U, "RegEnumValueW[calib_inv_h_sized32]");
    // advapi32!RegGetValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegGetValueA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegGetValueA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegGetValueA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x57ULL, false, 0x0U, "RegGetValueA[calib_invalid_handle_scratch]");
    // advapi32!RegGetValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegGetValueW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegGetValueW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegGetValueW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x57ULL, false, 0x0U, "RegGetValueW[calib_invalid_handle_scratch]");
    // advapi32!RegLoadAppKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegLoadAppKeyA(FromBits<const char*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "RegLoadAppKeyA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegLoadAppKeyA(FromBits<const char*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x0U, "RegLoadAppKeyA[null_ptr_flag1]");
    // advapi32!RegLoadAppKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegLoadAppKeyW(FromBits<const wchar_t*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "RegLoadAppKeyW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegLoadAppKeyW(FromBits<const wchar_t*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x0U, "RegLoadAppKeyW[null_ptr_flag1]");
    // advapi32!RegLoadKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegLoadKeyA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x6ULL, false, 0x0U, "RegLoadKeyA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegLoadKeyA(FromBits<HKEY>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x6ULL, false, 0x0U, "RegLoadKeyA[null_first_out_scratch]");
    // advapi32!RegLoadKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegLoadKeyW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegLoadKeyW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegLoadKeyW(FromBits<HKEY>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x6ULL, false, 0x0U, "RegLoadKeyW[null_first_out_scratch]");
    // advapi32!RegLoadMUIStringA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegLoadMUIStringA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const char*>(0ULL)), 0x78ULL, false, 0x0U, "RegLoadMUIStringA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegLoadMUIStringA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const char*>(0ULL)), 0x78ULL, false, 0x0U, "RegLoadMUIStringA[null_ptr_flag1]");
    // advapi32!RegLoadMUIStringW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegLoadMUIStringW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegLoadMUIStringW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegLoadMUIStringW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegLoadMUIStringW[null_ptr_flag1]");
    // advapi32!RegNotifyChangeKeyValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegNotifyChangeKeyValue(FromBits<HKEY>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegNotifyChangeKeyValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegNotifyChangeKeyValue(InvalidHandle<HKEY>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegNotifyChangeKeyValue[calib_invalid_handle_scratch]");
    // advapi32!RegOpenCurrentUser
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeRegOpenCurrentUser(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<HKEY*>(1U)), { 0x5ULL, 0x57ULL }, "RegOpenCurrentUser[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenCurrentUser(FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(1U)), 0x5ULL, false, 0x0U, "RegOpenCurrentUser[invalid_handle_scratch]");
    // advapi32!RegOpenKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyA(bank.LiveRegKey<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<HKEY*>(0ULL)), 0x57ULL, false, 0x0U, "RegOpenKeyA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<HKEY*>(0ULL)), 0x57ULL, false, 0x0U, "RegOpenKeyA[null_zero]");
    // advapi32!RegOpenKeyExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExA(bank.LiveRegKey<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL)), 0x57ULL, false, 0x0U, "RegOpenKeyExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(4U)), 0x6ULL, false, 0x0U, "RegOpenKeyExA[invalid_handle_scratch]");
    // advapi32!RegOpenKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExW(bank.LiveRegKey<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL)), 0x57ULL, false, 0x0U, "RegOpenKeyExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(4U)), 0x6ULL, false, 0x0U, "RegOpenKeyExW[invalid_handle_scratch]");
    // advapi32!RegOpenKeyTransactedA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyTransactedA(bank.LiveRegKey<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "RegOpenKeyTransactedA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyTransactedA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(4U), InvalidHandle<HANDLE>(), bank.Scratch<void*>(6U)), 0x57ULL, false, 0x0U, "RegOpenKeyTransactedA[invalid_handle_scratch]");
    // advapi32!RegOpenKeyTransactedW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyTransactedW(bank.LiveRegKey<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "RegOpenKeyTransactedW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyTransactedW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(4U), InvalidHandle<HANDLE>(), bank.Scratch<void*>(6U)), 0x57ULL, false, 0x0U, "RegOpenKeyTransactedW[invalid_handle_scratch]");
    // advapi32!RegOpenKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyW(bank.LiveRegKey<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<HKEY*>(0ULL)), 0x57ULL, false, 0x0U, "RegOpenKeyW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<HKEY*>(0ULL)), 0x57ULL, false, 0x0U, "RegOpenKeyW[null_zero]");
    // advapi32!RegOverridePredefKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOverridePredefKey(bank.LiveRegKey<HKEY>(), bank.LiveRegKey<HKEY>()), 0x6ULL, false, 0x0U, "RegOverridePredefKey[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOverridePredefKey(InvalidHandle<HKEY>(), InvalidHandle<HKEY>()), 0x6ULL, false, 0x0U, "RegOverridePredefKey[invalid_handle_scratch]");
    // advapi32!RegQueryInfoKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryInfoKeyW(InvalidHandle<HKEY>(), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.OutLen<std::uint32_t*>(9U, 0ULL), bank.OutLen<std::uint32_t*>(10U, 0ULL), bank.Scratch<FILETIME*>(11U)), 0x57ULL, false, 0x0U, "RegQueryInfoKeyW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryInfoKeyW(InvalidHandle<HKEY>(), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<std::uint32_t*>(7U), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.OutLen<std::uint32_t*>(9U, 0ULL), bank.OutLen<std::uint32_t*>(10U, 0ULL), bank.Scratch<FILETIME*>(11U)), 0x57ULL, false, 0x0U, "RegQueryInfoKeyW[calib_invalid_handle_scratch]");
    // advapi32!RegQueryMultipleValuesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryMultipleValuesA(FromBits<HKEY>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegQueryMultipleValuesA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryMultipleValuesA(InvalidHandle<HKEY>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x6ULL, false, 0x0U, "RegQueryMultipleValuesA[calib_InvalidHandle]");
    // advapi32!RegQueryMultipleValuesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryMultipleValuesW(FromBits<HKEY>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegQueryMultipleValuesW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryMultipleValuesW(InvalidHandle<HKEY>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x6ULL, false, 0x0U, "RegQueryMultipleValuesW[calib_InvalidHandle]");
    // advapi32!RegQueryValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryValueA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegQueryValueA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryValueA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(2U), bank.OutLen<std::int32_t*>(3U, 0ULL)), 0x6ULL, false, 0x0U, "RegQueryValueA[calib_InvalidHandle]");
}

TEST(Func_Cap3_AdvApi32, Group_19)
{
    RaiiBank bank;
    // advapi32!RegQueryValueExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryValueExA(InvalidHandle<HKEY>(), FromPtr<const char*>(kNonexistentAnsi), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint8_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x57ULL, false, 0x0U, "RegQueryValueExA[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryValueExA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint8_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x57ULL, false, 0x0U, "RegQueryValueExA[calib_invalid_handle_scratch]");
    // advapi32!RegQueryValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryValueW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegQueryValueW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryValueW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::int32_t*>(3U, 0ULL)), 0x6ULL, false, 0x0U, "RegQueryValueW[calib_InvalidHandle]");
    // advapi32!RegReplaceKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegReplaceKeyA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x6ULL, false, 0x0U, "RegReplaceKeyA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegReplaceKeyA(FromBits<HKEY>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x6ULL, false, 0x0U, "RegReplaceKeyA[null_first_out_scratch]");
    // advapi32!RegReplaceKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegReplaceKeyW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegReplaceKeyW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegReplaceKeyW(FromBits<HKEY>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x6ULL, false, 0x0U, "RegReplaceKeyW[null_first_out_scratch]");
    // advapi32!RegRestoreKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegRestoreKeyA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegRestoreKeyA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegRestoreKeyA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x6ULL, false, 0x0U, "RegRestoreKeyA[null_ptr_flag1]");
    // advapi32!RegRestoreKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegRestoreKeyW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegRestoreKeyW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegRestoreKeyW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x6ULL, false, 0x0U, "RegRestoreKeyW[null_ptr_flag1]");
    // advapi32!RegSaveKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegSaveKeyA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL)), 0x6ULL, false, 0x0U, "RegSaveKeyA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegSaveKeyA(FromBits<HKEY>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<const SECURITY_ATTRIBUTES*>(0ULL)), 0x6ULL, false, 0x0U, "RegSaveKeyA[null_first_out_scratch]");
    // advapi32!RegSaveKeyExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegSaveKeyExA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegSaveKeyExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegSaveKeyExA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x6ULL, false, 0x0U, "RegSaveKeyExA[null_ptr_flag1]");
    // advapi32!RegSaveKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegSaveKeyExW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegSaveKeyExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegSaveKeyExW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x6ULL, false, 0x0U, "RegSaveKeyExW[null_ptr_flag1]");
    // advapi32!RegSaveKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegSaveKeyW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL)), 0x6ULL, false, 0x0U, "RegSaveKeyW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegSaveKeyW(FromBits<HKEY>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<const SECURITY_ATTRIBUTES*>(0ULL)), 0x6ULL, false, 0x0U, "RegSaveKeyW[null_first_out_scratch]");
    // advapi32!RegSetKeySecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegSetKeySecurity(FromBits<HKEY>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x6ULL, false, 0x0U, "RegSetKeySecurity[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegSetKeySecurity(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "RegSetKeySecurity[calib_invalid_handle_scratch]");
    // advapi32!RegSetValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegSetValueA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "RegSetValueA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegSetValueA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "RegSetValueA[calib_invalid_handle_scratch]");
    // advapi32!RegSetValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegSetValueW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "RegSetValueW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegSetValueW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "RegSetValueW[calib_invalid_handle_scratch]");
    // advapi32!RegUnLoadKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegUnLoadKeyA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL)), 0x6ULL, false, 0x0U, "RegUnLoadKeyA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegUnLoadKeyA(FromBits<HKEY>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0x6ULL, false, 0x0U, "RegUnLoadKeyA[null_first_out_scratch]");
    // advapi32!RegUnLoadKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegUnLoadKeyW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegUnLoadKeyW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegUnLoadKeyW(FromBits<HKEY>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x6ULL, false, 0x0U, "RegUnLoadKeyW[null_first_out_scratch]");
    // advapi32!RegisterEventSourceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterEventSourceA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x57U, "RegisterEventSourceA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterEventSourceA(FromBits<const char*>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x57U, "RegisterEventSourceA[null_first_out_scratch]");
    // advapi32!RegisterEventSourceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterEventSourceW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "RegisterEventSourceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterEventSourceW(FromBits<const wchar_t*>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x57U, "RegisterEventSourceW[null_first_out_scratch]");
    // advapi32!RegisterTraceGuidsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTraceGuidsA(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x57U, "RegisterTraceGuidsA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTraceGuidsA(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x57U, "RegisterTraceGuidsA[null_ptr_flag1]");
    // advapi32!RegisterTraceGuidsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTraceGuidsW(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x57U, "RegisterTraceGuidsW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTraceGuidsW(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x57U, "RegisterTraceGuidsW[null_ptr_flag1]");
    // advapi32!RegisterWaitChainCOMCallback
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterWaitChainCOMCallback(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "RegisterWaitChainCOMCallback[null_zero]");
    // advapi32!RemoteRegEnumKeyWrapper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoteRegEnumKeyWrapper(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(4U)), 0x6EFULL, false, 0x0U, "RemoteRegEnumKeyWrapper[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoteRegEnumKeyWrapper(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(4U)), 0x6EFULL, false, 0x0U, "RemoteRegEnumKeyWrapper[invalid_handle_scratch]");
    // advapi32!RemoteRegEnumValueWrapper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoteRegEnumValueWrapper(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x6EFULL, false, 0x0U, "RemoteRegEnumValueWrapper[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoteRegEnumValueWrapper(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x6ULL, false, 0x0U, "RemoteRegEnumValueWrapper[alt_flags_invalid]");
    // advapi32!RemoteRegQueryInfoKeyWrapper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoteRegQueryInfoKeyWrapper(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x6ULL, false, 0x0U, "RemoteRegQueryInfoKeyWrapper[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoteRegQueryInfoKeyWrapper(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6ULL, false, 0x0U, "RemoteRegQueryInfoKeyWrapper[invalid_handle_scratch]");
    // advapi32!RemoteRegQueryMultipleValuesWrapper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoteRegQueryMultipleValuesWrapper(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x6ULL, false, 0x0U, "RemoteRegQueryMultipleValuesWrapper[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoteRegQueryMultipleValuesWrapper(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6EFULL, false, 0x0U, "RemoteRegQueryMultipleValuesWrapper[null_zero]");
    // advapi32!RemoteRegQueryValueWrapper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoteRegQueryValueWrapper(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x6EFULL, false, 0x0U, "RemoteRegQueryValueWrapper[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoteRegQueryValueWrapper(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x6ULL, false, 0x0U, "RemoteRegQueryValueWrapper[alt_flags_invalid]");
}

TEST(Func_Cap3_AdvApi32, Group_20)
{
    RaiiBank bank;
    // advapi32!RemoveUsersFromEncryptedFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveUsersFromEncryptedFile(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0xCBU, "RemoveUsersFromEncryptedFile[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveUsersFromEncryptedFile(FromBits<const wchar_t*>(0ULL), bank.Scratch<void*>(1U)), 0x57ULL, false, 0x0U, "RemoveUsersFromEncryptedFile[null_first_out_scratch]");
    // advapi32!ReportEventA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReportEventA(FromBits<HANDLE>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "ReportEventA[null_zero]");
    // advapi32!ReportEventW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReportEventW(FromBits<HANDLE>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "ReportEventW[null_zero]");
    // advapi32!RevertToSelf
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRevertToSelf(), 0x1ULL, false, 0x0U, "RevertToSelf[zero_arg_idempotent]");
    // advapi32!SafeBaseRegGetKeySecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSafeBaseRegGetKeySecurity(FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x6ULL, false, 0x0U, "SafeBaseRegGetKeySecurity[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSafeBaseRegGetKeySecurity(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x6ULL, false, 0x0U, "SafeBaseRegGetKeySecurity[alt_flags_invalid]");
    // advapi32!SaferComputeTokenFromLevel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferComputeTokenFromLevel(InvalidHandle<void*>(), InvalidHandle<HANDLE>(), FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SaferComputeTokenFromLevel[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferComputeTokenFromLevel(InvalidHandle<void*>(), InvalidHandle<HANDLE>(), bank.Scratch<HANDLE*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "SaferComputeTokenFromLevel[calib_invalid_handle_scratch]");
    // advapi32!SaferGetLevelInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferGetLevelInformation(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "SaferGetLevelInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferGetLevelInformation(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x6U, "SaferGetLevelInformation[calib_invalid_handle_scratch]");
    // advapi32!SaferGetPolicyInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferGetPolicyInformation(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SaferGetPolicyInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferGetPolicyInformation(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SaferGetPolicyInformation[calib_null_zero]");
    // advapi32!SaferIdentifyLevel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferIdentifyLevel(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x57U, "SaferIdentifyLevel[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferIdentifyLevel(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x1ULL, false, 0x2U, "SaferIdentifyLevel[invalid_handle_scratch]");
    // advapi32!SaferRecordEventLogEntry
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferRecordEventLogEntry(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SaferRecordEventLogEntry[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferRecordEventLogEntry(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "SaferRecordEventLogEntry[calib_typed_scratch]");
    // advapi32!SaferSetLevelInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferSetLevelInformation(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SaferSetLevelInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferSetLevelInformation(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SaferSetLevelInformation[calib_invalid_handle_zero]");
    // advapi32!SaferSetPolicyInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferSetPolicyInformation(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SaferSetPolicyInformation[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferSetPolicyInformation(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SaferSetPolicyInformation[null_ptr_flag1]");
    // advapi32!SaferiCompareTokenLevels
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferiCompareTokenLevels(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "SaferiCompareTokenLevels[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferiCompareTokenLevels(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(2U)), 0x0ULL, false, 0x490U, "SaferiCompareTokenLevels[invalid_handle_scratch]");
    // advapi32!SaferiPopulateDefaultsInRegistry
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferiPopulateDefaultsInRegistry(bank.Scratch<void*>(0U), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "SaferiPopulateDefaultsInRegistry[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferiPopulateDefaultsInRegistry(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "SaferiPopulateDefaultsInRegistry[invalid_handle_scratch]");
    // advapi32!SaferiRecordEventLogEntry
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferiRecordEventLogEntry(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SaferiRecordEventLogEntry[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferiRecordEventLogEntry(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "SaferiRecordEventLogEntry[calib_typed_scratch]");
    // advapi32!SaferiSearchMatchingHashRules
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferiSearchMatchingHashRules(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint64_t*>(1U), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::uint32_t*>(5U)), 0x0ULL, false, 0x57U, "SaferiSearchMatchingHashRules[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaferiSearchMatchingHashRules(FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "SaferiSearchMatchingHashRules[calib_null_zero]");
    // advapi32!SetEncryptedFileMetadata
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEncryptedFileMetadata(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x32ULL, false, 0x0U, "SetEncryptedFileMetadata[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEncryptedFileMetadata(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<std::uint8_t*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x32ULL, false, 0x0U, "SetEncryptedFileMetadata[invalid_handle_scratch]");
    // advapi32!SetEntriesInAccessListA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEntriesInAccessListA(bank.Scratch<char*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<char*>(3U), bank.Scratch<void*>(4U), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "SetEntriesInAccessListA[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEntriesInAccessListA(FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "SetEntriesInAccessListA[null_zero]");
    // advapi32!SetEntriesInAccessListW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEntriesInAccessListW(FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "SetEntriesInAccessListW[null_zero]");
    // advapi32!SetEntriesInAclA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEntriesInAclA(FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(1U), bank.Scratch<ACL*>(2U), bank.Scratch<ACL**>(3U)), 0x57ULL, false, 0x0U, "SetEntriesInAclA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEntriesInAclA(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<ACL*>(2U), bank.Scratch<ACL**>(3U)), 0x57ULL, false, 0x0U, "SetEntriesInAclA[invalid_handle_scratch]");
    // advapi32!SetEntriesInAclW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEntriesInAclW(FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(1U), bank.Scratch<ACL*>(2U), bank.Scratch<ACL**>(3U)), 0x57ULL, false, 0x0U, "SetEntriesInAclW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEntriesInAclW(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<ACL*>(2U), bank.Scratch<ACL**>(3U)), 0x57ULL, false, 0x0U, "SetEntriesInAclW[invalid_handle_scratch]");
    // advapi32!SetEntriesInAuditListA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEntriesInAuditListA(bank.Scratch<char*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<char*>(3U), bank.Scratch<void*>(4U), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "SetEntriesInAuditListA[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEntriesInAuditListA(FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "SetEntriesInAuditListA[null_zero]");
    // advapi32!SetEntriesInAuditListW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEntriesInAuditListW(FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "SetEntriesInAuditListW[null_zero]");
    // advapi32!SetFileSecurityA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFileSecurityA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x7BU, "SetFileSecurityA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFileSecurityA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x7BU, "SetFileSecurityA[null_ptr_flag1]");
    // advapi32!SetFileSecurityW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFileSecurityW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x7BU, "SetFileSecurityW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFileSecurityW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x7BU, "SetFileSecurityW[null_ptr_flag1]");
}

TEST(Func_Cap3_AdvApi32, Group_21)
{
    RaiiBank bank;
    // advapi32!SetInformationCodeAuthzLevelW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetInformationCodeAuthzLevelW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetInformationCodeAuthzLevelW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetInformationCodeAuthzLevelW(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetInformationCodeAuthzLevelW[calib_invalid_handle_zero]");
    // advapi32!SetInformationCodeAuthzPolicyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetInformationCodeAuthzPolicyW(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SetInformationCodeAuthzPolicyW[null_zero]");
    // advapi32!SetKernelObjectSecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetKernelObjectSecurity(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x3E6U, "SetKernelObjectSecurity[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetKernelObjectSecurity(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x3E6U, "SetKernelObjectSecurity[null_ptr_flag1]");
    // advapi32!SetNamedSecurityInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetNamedSecurityInfoA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL*>(0ULL), FromBits<ACL*>(0ULL)), 0x57ULL, false, 0x0U, "SetNamedSecurityInfoA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetNamedSecurityInfoA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL*>(0ULL), FromBits<ACL*>(0ULL)), 0x57ULL, false, 0x0U, "SetNamedSecurityInfoA[null_ptr_flag1]");
    // advapi32!SetNamedSecurityInfoExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetNamedSecurityInfoExA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "SetNamedSecurityInfoExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetNamedSecurityInfoExA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "SetNamedSecurityInfoExA[null_ptr_flag1]");
    // advapi32!SetNamedSecurityInfoExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetNamedSecurityInfoExW(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "SetNamedSecurityInfoExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetNamedSecurityInfoExW(FromBits<char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "SetNamedSecurityInfoExW[null_ptr_flag1]");
    // advapi32!SetNamedSecurityInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetNamedSecurityInfoW(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL*>(0ULL), FromBits<ACL*>(0ULL)), 0x57ULL, false, 0x0U, "SetNamedSecurityInfoW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetNamedSecurityInfoW(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL*>(0ULL), FromBits<ACL*>(0ULL)), 0x57ULL, false, 0x0U, "SetNamedSecurityInfoW[null_ptr_flag1]");
    // advapi32!SetSecurityDescriptorControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetSecurityDescriptorControl(FromBits<void*>(0ULL), FromBits<std::uint16_t>(1ULL), FromBits<std::uint16_t>(1ULL)), 0x0ULL, false, 0x57U, "SetSecurityDescriptorControl[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetSecurityDescriptorControl(FromBits<void*>(0ULL), FromBits<std::uint16_t>(2ULL), FromBits<std::uint16_t>(2ULL)), 0x0ULL, false, 0x57U, "SetSecurityDescriptorControl[null_ptr_flag2]");
    // advapi32!SetSecurityInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetSecurityInfo(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL*>(0ULL), FromBits<ACL*>(0ULL)), 0x6ULL, false, 0x0U, "SetSecurityInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetSecurityInfo(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL*>(0ULL), FromBits<ACL*>(0ULL)), 0x6ULL, false, 0x0U, "SetSecurityInfo[null_ptr_flag1]");
    // advapi32!SetSecurityInfoExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetSecurityInfoExA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<void**>(0ULL)), 0x6ULL, false, 0x0U, "SetSecurityInfoExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetSecurityInfoExA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<void**>(0ULL)), 0x6ULL, false, 0x0U, "SetSecurityInfoExA[null_ptr_flag1]");
    // advapi32!SetSecurityInfoExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetSecurityInfoExW(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void**>(0ULL)), 0x6ULL, false, 0x0U, "SetSecurityInfoExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetSecurityInfoExW(FromBits<char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<void**>(0ULL)), 0x6ULL, false, 0x0U, "SetSecurityInfoExW[null_ptr_flag1]");
    // advapi32!SetServiceBits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetServiceBits(FromBits<SERVICE_STATUS_HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetServiceBits[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetServiceBits(FromBits<SERVICE_STATUS_HANDLE>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0xDU, "SetServiceBits[null_ptr_flag1]");
    // advapi32!SetServiceStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetServiceStatus(FromBits<SERVICE_STATUS_HANDLE>(0ULL), FromBits<SERVICE_STATUS*>(0ULL)), 0x0ULL, false, 0x6U, "SetServiceStatus[null_zero]");
    // advapi32!SetTokenInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTokenInformation(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetTokenInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTokenInformation(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "SetTokenInformation[null_ptr_flag1]");
    // advapi32!SetUserFileEncryptionKeyEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetUserFileEncryptionKeyEx(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x0U, "SetUserFileEncryptionKeyEx[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetUserFileEncryptionKeyEx(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x0U, "SetUserFileEncryptionKeyEx[invalid_handle_scratch]");
    // advapi32!StartServiceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartServiceA(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const char**>(0ULL)), 0x0ULL, false, 0x6U, "StartServiceA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartServiceA(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const char**>(0ULL)), 0x0ULL, false, 0x6U, "StartServiceA[null_ptr_flag1]");
    // advapi32!StartServiceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartServiceW(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t**>(0ULL)), 0x0ULL, false, 0x6U, "StartServiceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartServiceW(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t**>(0ULL)), 0x0ULL, false, 0x6U, "StartServiceW[null_ptr_flag1]");
    // advapi32!StartTraceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartTraceA(FromBits<std::uint64_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "StartTraceA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartTraceA(FromBits<std::uint64_t*>(0ULL), FromBits<const char*>(0ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x57U, "StartTraceA[null_first_out_flag1]");
    // advapi32!StartTraceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartTraceW(FromBits<std::uint64_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "StartTraceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartTraceW(FromBits<std::uint64_t*>(0ULL), FromBits<const wchar_t*>(0ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x57U, "StartTraceW[null_first_out_flag1]");
    // advapi32!StopTraceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStopTraceA(FromBits<std::uint64_t>(0ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "StopTraceA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStopTraceA(FromBits<std::uint64_t>(1ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "StopTraceA[null_ptr_flag1]");
    // advapi32!StopTraceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStopTraceW(FromBits<std::uint64_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "StopTraceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStopTraceW(FromBits<std::uint64_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "StopTraceW[null_ptr_flag1]");
    // advapi32!SystemFunction001
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction001(bank.Scratch<std::uint8_t*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<std::uint8_t*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction001[invalid_handle_scratch]");
    // advapi32!SystemFunction002
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction002(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction002[invalid_handle_scratch]");
    // advapi32!SystemFunction003
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction003(bank.Scratch<std::uint8_t*>(0U), bank.Scratch<std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "SystemFunction003[invalid_handle_scratch]");
    // advapi32!SystemFunction006
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction006(bank.Scratch<std::uint8_t*>(0U), bank.Scratch<std::uint8_t*>(1U)), 0x0ULL, false, 0x80090017U, "SystemFunction006[invalid_handle_scratch]");
}

TEST(Func_Cap3_AdvApi32, Group_22)
{
    RaiiBank bank;
    // advapi32!SystemFunction007
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction007(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "SystemFunction007[invalid_handle_scratch]");
    // advapi32!SystemFunction008
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction008(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction008[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction008(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction008[invalid_handle_scratch]");
    // advapi32!SystemFunction009
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction009(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction009[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction009(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction009[invalid_handle_scratch]");
    // advapi32!SystemFunction012
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction012(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction012[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction012(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction012[invalid_handle_scratch]");
    // advapi32!SystemFunction013
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction013(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction013[invalid_handle_scratch]");
    // advapi32!SystemFunction014
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction014(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction014[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction014(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction014[invalid_handle_scratch]");
    // advapi32!SystemFunction015
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction015(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction015[invalid_handle_scratch]");
    // advapi32!SystemFunction016
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction016(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction016[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction016(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction016[invalid_handle_scratch]");
    // advapi32!SystemFunction017
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction017(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction017[invalid_handle_scratch]");
    // advapi32!SystemFunction018
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction018(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction018[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction018(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction018[invalid_handle_scratch]");
    // advapi32!SystemFunction019
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction019(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction019[invalid_handle_scratch]");
    // advapi32!SystemFunction020
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction020(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction020[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction020(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction020[invalid_handle_scratch]");
    // advapi32!SystemFunction021
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction021(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction021[invalid_handle_scratch]");
    // advapi32!SystemFunction022
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction022(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction022[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction022(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction022[invalid_handle_scratch]");
    // advapi32!SystemFunction023
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction023(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint8_t*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction023[invalid_handle_scratch]");
    // advapi32!SystemFunction024
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction024(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const std::uint32_t*>(1U, 256U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction024[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction024(bank.Scratch<const void*>(0U), bank.Scratch<const std::uint32_t*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction024[invalid_handle_scratch]");
    // advapi32!SystemFunction025
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction025(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<char*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction025[invalid_handle_scratch]");
    // advapi32!SystemFunction026
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction026(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const std::uint32_t*>(1U, 256U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction026[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction026(bank.Scratch<const void*>(0U), bank.Scratch<const std::uint32_t*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction026[invalid_handle_scratch]");
    // advapi32!SystemFunction027
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction027(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<char*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "SystemFunction027[invalid_handle_scratch]");
    // advapi32!SystemFunction031
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction031(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U)), 0x1ULL, false, 0x0U, "SystemFunction031[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction031(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U)), 0x1ULL, false, 0x0U, "SystemFunction031[invalid_handle_scratch]");
    // advapi32!SystemFunction032
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction032(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U)), 0x0ULL, false, 0x0U, "SystemFunction032[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction032(bank.Scratch<void*>(0U), FromBits<const void*>(1ULL)), 0x0ULL, false, 0x0U, "SystemFunction032[opt_null_out]");
    // advapi32!SystemFunction033
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction033(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U)), 0x0ULL, false, 0x0U, "SystemFunction033[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction033(bank.Scratch<void*>(0U), FromBits<const void*>(1ULL)), 0x0ULL, false, 0x0U, "SystemFunction033[opt_null_out]");
    // advapi32!SystemFunction034
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction034(bank.Scratch<void*>(0U), bank.Scratch<HANDLE*>(1U), bank.Scratch<void*>(2U)), 0xC0020003ULL, false, 0x0U, "SystemFunction034[invalid_handle_scratch]");
    // advapi32!SystemFunction040
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction040(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SystemFunction040[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction040(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "SystemFunction040[invalid_handle_scratch]");
    // advapi32!SystemFunction041
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction041(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SystemFunction041[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSystemFunction041(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "SystemFunction041[invalid_handle_scratch]");
}

TEST(Func_Cap3_AdvApi32, Group_23)
{
    RaiiBank bank;
    // advapi32!TraceEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceEvent(InvalidHandle<std::uint64_t>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "TraceEvent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceEvent(InvalidHandle<std::uint64_t>(), bank.Scratch<void*>(1U)), 0x6ULL, false, 0x0U, "TraceEvent[invalid_handle_scratch]");
    // advapi32!TraceEventInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceEventInstance(InvalidHandle<std::uint64_t>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "TraceEventInstance[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceEventInstance(InvalidHandle<std::uint64_t>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x0U, "TraceEventInstance[invalid_handle_scratch]");
    // advapi32!TraceMessageVa
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceMessageVa(InvalidHandle<std::uint64_t>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U), FromBits<std::uint16_t>(0ULL), bank.Scratch<void*>(4U)), 0x6ULL, false, 0x0U, "TraceMessageVa[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceMessageVa(InvalidHandle<std::uint64_t>(), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(2U), FromBits<std::uint16_t>(1ULL), bank.Scratch<void*>(4U)), 0x6ULL, false, 0x0U, "TraceMessageVa[alt_flags_1]");
    // advapi32!TraceQueryInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceQueryInformation(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x32ULL, false, 0x0U, "TraceQueryInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceQueryInformation(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x32ULL, false, 0x0U, "TraceQueryInformation[null_zero]");
    // advapi32!TraceSetInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceSetInformation(FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL)), 0x32ULL, false, 0x0U, "TraceSetInformation[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceSetInformation(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x32ULL, false, 0x0U, "TraceSetInformation[invalid_handle_scratch]");
    // advapi32!TreeResetNamedSecurityInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTreeResetNamedSecurityInfoA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL*>(0ULL), FromBits<ACL*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x78ULL, false, 0x0U, "TreeResetNamedSecurityInfoA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTreeResetNamedSecurityInfoA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL*>(0ULL), FromBits<ACL*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x78ULL, false, 0x0U, "TreeResetNamedSecurityInfoA[null_ptr_flag1]");
    // advapi32!TreeResetNamedSecurityInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTreeResetNamedSecurityInfoW(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL*>(0ULL), FromBits<ACL*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "TreeResetNamedSecurityInfoW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTreeResetNamedSecurityInfoW(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL*>(0ULL), FromBits<ACL*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "TreeResetNamedSecurityInfoW[null_ptr_flag1]");
    // advapi32!TreeSetNamedSecurityInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTreeSetNamedSecurityInfoA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL*>(0ULL), FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x78ULL, false, 0x0U, "TreeSetNamedSecurityInfoA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTreeSetNamedSecurityInfoA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL*>(0ULL), FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x78ULL, false, 0x0U, "TreeSetNamedSecurityInfoA[null_ptr_flag1]");
    // advapi32!TreeSetNamedSecurityInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTreeSetNamedSecurityInfoW(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL*>(0ULL), FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "TreeSetNamedSecurityInfoW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTreeSetNamedSecurityInfoW(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ACL*>(0ULL), FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "TreeSetNamedSecurityInfoW[null_ptr_flag1]");
    // advapi32!TrusteeAccessToObjectA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTrusteeAccessToObjectA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<char*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x4B4ULL, false, 0x0U, "TrusteeAccessToObjectA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTrusteeAccessToObjectA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "TrusteeAccessToObjectA[invalid_handle_scratch]");
    // advapi32!TrusteeAccessToObjectW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTrusteeAccessToObjectW(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "TrusteeAccessToObjectW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTrusteeAccessToObjectW(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "TrusteeAccessToObjectW[invalid_handle_scratch]");
    // advapi32!UnlockServiceDatabase
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnlockServiceDatabase(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x42FU, "UnlockServiceDatabase[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnlockServiceDatabase(FromBits<void*>(1ULL)), 0x0ULL, false, 0x42FU, "UnlockServiceDatabase[arg0_one]");
    // advapi32!UnregisterIdleTask
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterIdleTask(FromBits<std::uintptr_t>(0ULL), FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "UnregisterIdleTask[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterIdleTask(FromBits<std::uintptr_t>(1ULL), FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "UnregisterIdleTask[null_ptr_flag1]");
    // advapi32!UpdateTraceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateTraceA(FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "UpdateTraceA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateTraceA(FromBits<std::uint64_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(2U)), 0x18ULL, false, 0x18U, "UpdateTraceA[invalid_handle_scratch]");
    // advapi32!UpdateTraceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateTraceW(FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "UpdateTraceW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateTraceW(FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U)), 0x18ULL, false, 0x18U, "UpdateTraceW[invalid_handle_scratch]");
    // advapi32!UsePinForEncryptedFilesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUsePinForEncryptedFilesA(FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0xCBU, "UsePinForEncryptedFilesA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUsePinForEncryptedFilesA(FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "UsePinForEncryptedFilesA[arg0_one]");
    // advapi32!UsePinForEncryptedFilesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUsePinForEncryptedFilesW(FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x57ULL, false, 0x0U, "UsePinForEncryptedFilesW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUsePinForEncryptedFilesW(FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x57ULL, false, 0x0U, "UsePinForEncryptedFilesW[invalid_handle_scratch]");
    // advapi32!WaitServiceState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWaitServiceState(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "WaitServiceState[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWaitServiceState(FromBits<SC_HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "WaitServiceState[null_ptr_flag1]");
    // advapi32!WmiCloseBlock
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiCloseBlock(FromBits<HANDLE>(0ULL)), 0xBADF00DULL, false, 0x0U, "WmiCloseBlock[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiCloseBlock(InvalidHandle<HANDLE>()), 0xBADF00DULL, false, 0x0U, "WmiCloseBlock[calib_invalid_handle_zero]");
    // advapi32!WmiDevInstToInstanceNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiDevInstToInstanceNameA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "WmiDevInstToInstanceNameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiDevInstToInstanceNameA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL)), 0x16ULL, false, 0x0U, "WmiDevInstToInstanceNameA[sized_scratch_buf]");
    // advapi32!WmiDevInstToInstanceNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiDevInstToInstanceNameW(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "WmiDevInstToInstanceNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiDevInstToInstanceNameW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL)), 0x16ULL, false, 0x0U, "WmiDevInstToInstanceNameW[sized_scratch_buf]");
    // advapi32!WmiEnumerateGuids
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiEnumerateGuids(FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint32_t*>(1U)), 0xEAULL, false, 0xEAU, "WmiEnumerateGuids[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiEnumerateGuids(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0xEAULL, false, 0xEAU, "WmiEnumerateGuids[invalid_handle_scratch]");
    // advapi32!WmiExecuteMethodA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiExecuteMethodA(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), InvalidHandle<HLOCAL>()), 0x57ULL, false, 0x57U, "WmiExecuteMethodA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiExecuteMethodA(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<std::uint32_t*>(5U), InvalidHandle<HLOCAL>()), 0x6ULL, false, 0x6U, "WmiExecuteMethodA[invalid_handle_scratch]");
    // advapi32!WmiExecuteMethodW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiExecuteMethodW(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), InvalidHandle<HLOCAL>()), 0x57ULL, false, 0x57U, "WmiExecuteMethodW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiExecuteMethodW(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<std::uint32_t*>(5U), InvalidHandle<HLOCAL>()), 0x6ULL, false, 0x6U, "WmiExecuteMethodW[invalid_handle_scratch]");
    // advapi32!WmiFileHandleToInstanceNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiFileHandleToInstanceNameA(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<char*>(3U)), 0x6ULL, false, 0x6U, "WmiFileHandleToInstanceNameA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiFileHandleToInstanceNameA(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<char*>(3U)), 0x6ULL, false, 0x6U, "WmiFileHandleToInstanceNameA[alt_flags_invalid]");
}

TEST(Func_Cap3_AdvApi32, Group_24)
{
    RaiiBank bank;
    // advapi32!WmiFileHandleToInstanceNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiFileHandleToInstanceNameW(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<wchar_t*>(3U)), 0x6ULL, false, 0x6U, "WmiFileHandleToInstanceNameW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiFileHandleToInstanceNameW(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<wchar_t*>(3U)), 0x6ULL, false, 0x6U, "WmiFileHandleToInstanceNameW[alt_flags_invalid]");
    // advapi32!WmiNotificationRegistrationA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiNotificationRegistrationA(bank.Scratch<std::uint32_t*>(0U), FromBits<char>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x57ULL, false, 0x57U, "WmiNotificationRegistrationA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiNotificationRegistrationA(bank.Scratch<std::uint32_t*>(0U), FromBits<char>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1074ULL, false, 0x1074U, "WmiNotificationRegistrationA[invalid_handle_scratch]");
    // advapi32!WmiNotificationRegistrationW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiNotificationRegistrationW(bank.Scratch<std::uint32_t*>(0U), FromBits<char>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x57ULL, false, 0x57U, "WmiNotificationRegistrationW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiNotificationRegistrationW(bank.Scratch<std::uint32_t*>(0U), FromBits<char>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1074ULL, false, 0x1074U, "WmiNotificationRegistrationW[invalid_handle_scratch]");
    // advapi32!WmiOpenBlock
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiOpenBlock(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x57ULL, false, 0x57U, "WmiOpenBlock[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiOpenBlock(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<HANDLE*>(0ULL)), 0x57ULL, false, 0x57U, "WmiOpenBlock[null_ptr_flag1]");
    // advapi32!WmiQueryAllDataMultipleA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiQueryAllDataMultipleA(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::size_t*>(2U, 0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x57U, "WmiQueryAllDataMultipleA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiQueryAllDataMultipleA(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::size_t*>(2U, 0ULL), bank.Scratch<std::uint32_t*>(3U)), 0x57ULL, false, 0x57U, "WmiQueryAllDataMultipleA[invalid_handle_scratch]");
    // advapi32!WmiQueryAllDataMultipleW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiQueryAllDataMultipleW(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::size_t*>(2U, 0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x57U, "WmiQueryAllDataMultipleW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiQueryAllDataMultipleW(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::size_t*>(2U, 0ULL), bank.Scratch<std::uint32_t*>(3U)), 0x57ULL, false, 0x57U, "WmiQueryAllDataMultipleW[invalid_handle_scratch]");
    // advapi32!WmiQueryGuidInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiQueryGuidInformation(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x6ULL, false, 0x6U, "WmiQueryGuidInformation[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiQueryGuidInformation(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x6ULL, false, 0x6U, "WmiQueryGuidInformation[alt_flags_invalid]");
    // advapi32!WmiQuerySingleInstanceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiQuerySingleInstanceA(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "WmiQuerySingleInstanceA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiQuerySingleInstanceA(InvalidHandle<void*>(), FromPtr<const char*>(kEmptyAnsi), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void*>(3U)), 0x6ULL, false, 0x6U, "WmiQuerySingleInstanceA[calib_invalid_handle_scratch]");
    // advapi32!WmiQuerySingleInstanceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiQuerySingleInstanceW(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "WmiQuerySingleInstanceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiQuerySingleInstanceW(InvalidHandle<void*>(), FromPtr<const wchar_t*>(kSampleWide), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.SizedStruct<void*>(3U, 64U)), 0x6ULL, false, 0x6U, "WmiQuerySingleInstanceW[calib_inv_h_scratch]");
    // advapi32!WmiSetSingleInstanceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiSetSingleInstanceA(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "WmiSetSingleInstanceA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiSetSingleInstanceA(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(4U)), 0x6ULL, false, 0x6U, "WmiSetSingleInstanceA[invalid_handle_scratch]");
    // advapi32!WmiSetSingleInstanceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiSetSingleInstanceW(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(kScratchBytes), bank.Scratch<void*>(4U)), 0x6ULL, false, 0x6U, "WmiSetSingleInstanceW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiSetSingleInstanceW(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(4U)), 0x6ULL, false, 0x6U, "WmiSetSingleInstanceW[invalid_handle_scratch]");
    // advapi32!WmiSetSingleItemA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiSetSingleItemA(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "WmiSetSingleItemA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiSetSingleItemA(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(5U)), 0x6ULL, false, 0x6U, "WmiSetSingleItemA[invalid_handle_scratch]");
    // advapi32!WmiSetSingleItemW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiSetSingleItemW(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(kScratchBytes), bank.Scratch<void*>(5U)), 0x6ULL, false, 0x6U, "WmiSetSingleItemW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWmiSetSingleItemW(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(5U)), 0x6ULL, false, 0x6U, "WmiSetSingleItemW[invalid_handle_scratch]");
}
