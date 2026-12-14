/// @file Func_Cap3_KernelBase.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `kernelbase.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/KernelBaseExports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::KernelBase;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_KernelBase, Group_01)
{
    RaiiBank bank;
    // kernelbase!AccessCheckAndAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckAndAuditAlarmW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U), bank.Scratch<wchar_t*>(3U), bank.SizedStruct<void*>(4U, 256U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<GENERIC_MAPPING*>(6U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<std::uint32_t*>(8U), bank.SizedStruct<std::int32_t*>(9U, 256U), bank.Scratch<std::int32_t*>(10U)), 0x0ULL, false, 0x522U, "AccessCheckAndAuditAlarmW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckAndAuditAlarmW(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U), bank.Scratch<wchar_t*>(3U), bank.SizedStruct<void*>(4U, 256U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<GENERIC_MAPPING*>(6U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<std::uint32_t*>(8U), bank.SizedStruct<std::int32_t*>(9U, 256U), bank.Scratch<std::int32_t*>(10U)), 0x0ULL, false, 0x522U, "AccessCheckAndAuditAlarmW[calib_typed_scratch]");
    // kernelbase!AccessCheckByTypeAndAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByTypeAndAuditAlarmW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<OBJECT_TYPE_LIST*>(9U), FromBits<std::uint32_t>(0ULL), bank.Scratch<GENERIC_MAPPING*>(11U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(13U), bank.Scratch<std::int32_t*>(14U), bank.Scratch<std::int32_t*>(15U)), 0x0ULL, false, 0x522U, "AccessCheckByTypeAndAuditAlarmW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByTypeAndAuditAlarmW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<OBJECT_TYPE_LIST*>(9U), FromBits<std::uint32_t>(1ULL), bank.Scratch<GENERIC_MAPPING*>(11U), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint32_t*>(13U), bank.Scratch<std::int32_t*>(14U), bank.Scratch<std::int32_t*>(15U)), 0x0ULL, false, 0x519U, "AccessCheckByTypeAndAuditAlarmW[alt_flags_1]");
    // kernelbase!AccessCheckByTypeResultListAndAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByTypeResultListAndAuditAlarmW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<OBJECT_TYPE_LIST*>(9U), FromBits<std::uint32_t>(0ULL), bank.Scratch<GENERIC_MAPPING*>(11U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(13U), bank.Scratch<std::uint32_t*>(14U), bank.Scratch<std::int32_t*>(15U)), 0x0ULL, false, 0x57U, "AccessCheckByTypeResultListAndAuditAlarmW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAccessCheckByTypeResultListAndAuditAlarmW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<OBJECT_TYPE_LIST*>(9U), FromBits<std::uint32_t>(1ULL), bank.Scratch<GENERIC_MAPPING*>(11U), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint32_t*>(13U), bank.Scratch<std::uint32_t*>(14U), bank.Scratch<std::int32_t*>(15U)), 0x0ULL, false, 0x519U, "AccessCheckByTypeResultListAndAuditAlarmW[alt_flags_1]");
    // kernelbase!AcquireStateLock
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAcquireStateLock(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "AcquireStateLock[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAcquireStateLock(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x6U, "AcquireStateLock[null_first_out_flag1]");
    // kernelbase!AddAccessAllowedAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessAllowedAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x539U, "AddAccessAllowedAce[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessAllowedAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x539U, "AddAccessAllowedAce[invalid_handle_scratch]");
    // kernelbase!AddAccessAllowedObjectAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessAllowedObjectAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), InvalidGuidPtr<GUID*>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x539U, "AddAccessAllowedObjectAce[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessAllowedObjectAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), InvalidGuidPtr<GUID*>(), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x539U, "AddAccessAllowedObjectAce[invalid_handle_scratch]");
    // kernelbase!AddAccessDeniedObjectAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessDeniedObjectAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), InvalidGuidPtr<GUID*>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x539U, "AddAccessDeniedObjectAce[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAccessDeniedObjectAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), InvalidGuidPtr<GUID*>(), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x539U, "AddAccessDeniedObjectAce[invalid_handle_scratch]");
    // kernelbase!AddAuditAccessAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAuditAccessAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x539U, "AddAuditAccessAce[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAuditAccessAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x539U, "AddAuditAccessAce[invalid_handle_scratch]");
    // kernelbase!AddAuditAccessAceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAuditAccessAceEx(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x539U, "AddAuditAccessAceEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAuditAccessAceEx(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x539U, "AddAuditAccessAceEx[invalid_handle_scratch]");
    // kernelbase!AddAuditAccessObjectAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAuditAccessObjectAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), InvalidGuidPtr<GUID*>(), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x539U, "AddAuditAccessObjectAce[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddAuditAccessObjectAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), InvalidGuidPtr<GUID*>(), bank.Scratch<void*>(6U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x539U, "AddAuditAccessObjectAce[invalid_handle_scratch]");
    // kernelbase!AddExtensionProgId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddExtensionProgId(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x80070057ULL, false, 0x0U, "AddExtensionProgId[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddExtensionProgId(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x80070057ULL, false, 0x0U, "AddExtensionProgId[invalid_handle_scratch]");
    // kernelbase!AddPackageNameAliasesByPackageDependency
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddPackageNameAliasesByPackageDependency(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "AddPackageNameAliasesByPackageDependency[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddPackageNameAliasesByPackageDependency(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0x80070057ULL, false, 0x0U, "AddPackageNameAliasesByPackageDependency[invalid_handle_scratch]");
    // kernelbase!AddPackageNameAliasesByPackageFullName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddPackageNameAliasesByPackageFullName(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "AddPackageNameAliasesByPackageFullName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddPackageNameAliasesByPackageFullName(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0x80070057ULL, false, 0x0U, "AddPackageNameAliasesByPackageFullName[invalid_handle_scratch]");
    // kernelbase!AddRefActCtx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddRefActCtx(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "AddRefActCtx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddRefActCtx(FromBits<HANDLE>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "AddRefActCtx[arg0_max]");
    // kernelbase!AddResourceAttributeAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddResourceAttributeAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, false, 0x538U, "AddResourceAttributeAce[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddResourceAttributeAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<const void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, false, 0x539U, "AddResourceAttributeAce[invalid_handle_scratch]");
    // kernelbase!AddSIDToBoundaryDescriptor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddSIDToBoundaryDescriptor(bank.Scratch<HANDLE*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "AddSIDToBoundaryDescriptor[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddSIDToBoundaryDescriptor(FromBits<HANDLE*>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "AddSIDToBoundaryDescriptor[arg0_one]");
    // kernelbase!AddScopedPolicyIDAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddScopedPolicyIDAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x539U, "AddScopedPolicyIDAce[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddScopedPolicyIDAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x539U, "AddScopedPolicyIDAce[invalid_handle_scratch]");
    // kernelbase!AdjustTokenGroups
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustTokenGroups(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "AdjustTokenGroups[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustTokenGroups(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "AdjustTokenGroups[null_ptr_flag1]");
    // kernelbase!AdjustTokenPrivileges
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustTokenPrivileges(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "AdjustTokenPrivileges[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustTokenPrivileges(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "AdjustTokenPrivileges[null_ptr_flag1]");
    // kernelbase!AllocateAndInitializeSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAllocateAndInitializeSid(bank.Scratch<void*>(0U), FromBits<std::uint8_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(10U)), 0x1ULL, false, 0x0U, "AllocateAndInitializeSid[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAllocateAndInitializeSid(bank.Scratch<void*>(0U), FromBits<std::uint8_t>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(10U)), 0x1ULL, false, 0x0U, "AllocateAndInitializeSid[alt_flags_1]");
    // kernelbase!AllocateUserPhysicalPages
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAllocateUserPhysicalPages(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "AllocateUserPhysicalPages[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAllocateUserPhysicalPages(InvalidHandle<HANDLE>(), bank.Scratch<std::uintptr_t*>(1U), bank.Scratch<std::uintptr_t*>(2U)), 0x1ULL, false, 0x0U, "AllocateUserPhysicalPages[invalid_handle_scratch]");
    // kernelbase!AllocateUserPhysicalPages2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAllocateUserPhysicalPages2(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x3E6U, "AllocateUserPhysicalPages2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAllocateUserPhysicalPages2(FromBits<HANDLE>(0ULL), FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x3E6U, "AllocateUserPhysicalPages2[null_zero]");
    // kernelbase!AllocateUserPhysicalPagesNuma
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAllocateUserPhysicalPagesNuma(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x3E6U, "AllocateUserPhysicalPagesNuma[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAllocateUserPhysicalPagesNuma(InvalidHandle<HANDLE>(), bank.Scratch<std::uintptr_t*>(1U), bank.Scratch<std::uintptr_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "AllocateUserPhysicalPagesNuma[invalid_handle_scratch]");
    // kernelbase!AppContainerDeriveSidFromMoniker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppContainerDeriveSidFromMoniker(FromPtr<const char*>(kSampleAnsi), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "AppContainerDeriveSidFromMoniker[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppContainerDeriveSidFromMoniker(FromBits<const char*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "AppContainerDeriveSidFromMoniker[null_zero]");
    // kernelbase!AppContainerLookupDisplayNameMrtReference
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppContainerLookupDisplayNameMrtReference(bank.Scratch<void*>(0U), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "AppContainerLookupDisplayNameMrtReference[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppContainerLookupDisplayNameMrtReference(bank.Scratch<void*>(0U), bank.Scratch<std::uint64_t*>(1U)), 0x8007109AULL, false, 0x0U, "AppContainerLookupDisplayNameMrtReference[invalid_handle_scratch]");
}

TEST(Func_Cap3_KernelBase, Group_02)
{
    RaiiBank bank;
    // kernelbase!AppContainerLookupMoniker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppContainerLookupMoniker(bank.Scratch<void*>(0U), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "AppContainerLookupMoniker[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppContainerLookupMoniker(bank.Scratch<void*>(0U), bank.Scratch<std::uint64_t*>(1U)), 0x8007109AULL, false, 0x0U, "AppContainerLookupMoniker[invalid_handle_scratch]");
    // kernelbase!AppContainerRegisterSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppContainerRegisterSid(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x80070057ULL, false, 0x0U, "AppContainerRegisterSid[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppContainerRegisterSid(FromBits<void*>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x80070057ULL, false, 0x0U, "AppContainerRegisterSid[null_first_out_scratch]");
    // kernelbase!AppContainerUnregisterSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppContainerUnregisterSid(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "AppContainerUnregisterSid[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppContainerUnregisterSid(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "AppContainerUnregisterSid[null_zero]");
    // kernelbase!AppPolicyGetClrCompat
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetClrCompat(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetClrCompat[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetClrCompat(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetClrCompat[invalid_handle_scratch]");
    // kernelbase!AppPolicyGetCreateFileAccess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetCreateFileAccess(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetCreateFileAccess[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetCreateFileAccess(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetCreateFileAccess[invalid_handle_scratch]");
    // kernelbase!AppPolicyGetLifecycleManagement
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetLifecycleManagement(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetLifecycleManagement[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetLifecycleManagement(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetLifecycleManagement[invalid_handle_scratch]");
    // kernelbase!AppPolicyGetMediaFoundationCodecLoading
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetMediaFoundationCodecLoading(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetMediaFoundationCodecLoading[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetMediaFoundationCodecLoading(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetMediaFoundationCodecLoading[invalid_handle_scratch]");
    // kernelbase!AppPolicyGetProcessTerminationMethod
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetProcessTerminationMethod(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetProcessTerminationMethod[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetProcessTerminationMethod(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetProcessTerminationMethod[invalid_handle_scratch]");
    // kernelbase!AppPolicyGetShowDeveloperDiagnostic
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetShowDeveloperDiagnostic(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetShowDeveloperDiagnostic[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetShowDeveloperDiagnostic(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetShowDeveloperDiagnostic[invalid_handle_scratch]");
    // kernelbase!AppPolicyGetThreadInitializationType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetThreadInitializationType(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetThreadInitializationType[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetThreadInitializationType(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetThreadInitializationType[invalid_handle_scratch]");
    // kernelbase!AppPolicyGetWindowingModel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetWindowingModel(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetWindowingModel[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetWindowingModel(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetWindowingModel[invalid_handle_scratch]");
    // kernelbase!AppXCheckPplSupport
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXCheckPplSupport(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x800B0100U, "AppXCheckPplSupport[invalid_handle_scratch]");
    // kernelbase!AppXGetApplicationData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXGetApplicationData(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "AppXGetApplicationData[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXGetApplicationData(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<std::uint64_t*>(2U), bank.Scratch<std::uint64_t*>(3U), bank.Scratch<std::uint64_t*>(4U), bank.Scratch<std::uint64_t*>(5U), bank.Scratch<void**>(6U), bank.Scratch<std::uint32_t*>(7U)), 0x80070057ULL, false, 0x0U, "AppXGetApplicationData[invalid_handle_scratch]");
    // kernelbase!AppXGetDevelopmentMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXGetDevelopmentMode(bank.SizedStruct<const std::uint16_t*>(0U, 256U), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "AppXGetDevelopmentMode[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXGetDevelopmentMode(bank.Scratch<const std::uint16_t*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x800700EAULL, false, 0x0U, "AppXGetDevelopmentMode[invalid_handle_scratch]");
    // kernelbase!AppXGetOSMaxVersionTested
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXGetOSMaxVersionTested(bank.SizedStruct<const std::uint16_t*>(0U, 256U), bank.Scratch<std::uint64_t*>(1U)), 0x80070002ULL, false, 0x0U, "AppXGetOSMaxVersionTested[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXGetOSMaxVersionTested(bank.Scratch<const std::uint16_t*>(0U), bank.Scratch<std::uint64_t*>(1U)), 0x800700EAULL, false, 0x0U, "AppXGetOSMaxVersionTested[invalid_handle_scratch]");
    // kernelbase!AppXGetPackageCapabilities
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXGetPackageCapabilities(bank.Scratch<std::uint16_t*>(0U), FromBits<std::int32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "AppXGetPackageCapabilities[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXGetPackageCapabilities(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<std::int32_t*>(1U), bank.Scratch<std::uint64_t*>(2U), bank.Scratch<std::int32_t*>(3U)), 0x80070057ULL, false, 0x5U, "AppXGetPackageCapabilities[invalid_handle_scratch]");
    // kernelbase!AppXGetPackageSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXGetPackageSid(bank.SizedStruct<const std::uint16_t*>(0U, 256U), bank.Scratch<std::uint64_t*>(1U)), 0x80070002ULL, false, 0x0U, "AppXGetPackageSid[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXGetPackageSid(bank.Scratch<const std::uint16_t*>(0U), bank.Scratch<std::uint64_t*>(1U)), 0x800700EAULL, false, 0x0U, "AppXGetPackageSid[invalid_handle_scratch]");
    // kernelbase!AppXLookupDisplayName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXLookupDisplayName(bank.Scratch<void*>(0U), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "AppXLookupDisplayName[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXLookupDisplayName(bank.Scratch<void*>(0U), bank.Scratch<std::uint64_t*>(1U)), 0x8007109AULL, false, 0x0U, "AppXLookupDisplayName[invalid_handle_scratch]");
    // kernelbase!AppXLookupMoniker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXLookupMoniker(bank.Scratch<void*>(0U), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "AppXLookupMoniker[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXLookupMoniker(bank.Scratch<void*>(0U), bank.Scratch<std::uint64_t*>(1U)), 0x8007109AULL, false, 0x0U, "AppXLookupMoniker[invalid_handle_scratch]");
    // kernelbase!AppXPreCreationExtension
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXPreCreationExtension(InvalidHandle<HANDLE>(), FromBits<std::uint16_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<char>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "AppXPreCreationExtension[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXPreCreationExtension(InvalidHandle<HANDLE>(), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(0ULL), FromBits<char>(0ULL), bank.Scratch<void**>(5U), bank.Scratch<std::uint64_t*>(6U)), 0xC0000145ULL, false, 0x0U, "AppXPreCreationExtension[invalid_handle_scratch]");
    // kernelbase!ApplicationUserModelIdFromProductId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeApplicationUserModelIdFromProductId(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x32ULL, false, 0x0U, "ApplicationUserModelIdFromProductId[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeApplicationUserModelIdFromProductId(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x32ULL, false, 0x0U, "ApplicationUserModelIdFromProductId[alt_flags_invalid]");
    // kernelbase!AreExternalFeatureDependenciesEnabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAreExternalFeatureDependenciesEnabled(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "AreExternalFeatureDependenciesEnabled[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAreExternalFeatureDependenciesEnabled(FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "AreExternalFeatureDependenciesEnabled[calib_scalar_neg42]");
    // kernelbase!AreFileApisANSI
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAreFileApisANSI(), 0x1ULL, false, 0x0U, "AreFileApisANSI[calib_ZeroArgQuery]");
    // kernelbase!ArmFeatureUsageSubscriberFlushNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeArmFeatureUsageSubscriberFlushNotification(), 0x0ULL, false, 0x0U, "ArmFeatureUsageSubscriberFlushNotification[zero_arg_idempotent]");
    // kernelbase!BaseCheckAppcompatCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCheckAppcompatCache(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "BaseCheckAppcompatCache[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCheckAppcompatCache(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "BaseCheckAppcompatCache[alt_flags_invalid]");
}

TEST(Func_Cap3_KernelBase, Group_03)
{
    RaiiBank bank;
    // kernelbase!BaseCheckAppcompatCacheEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCheckAppcompatCacheEx(FromPtr<const wchar_t*>(kSampleWide), bank.LiveFile<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "BaseCheckAppcompatCacheEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCheckAppcompatCacheEx(FromPtr<const wchar_t*>(kEmptyWide), InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U)), 0x0ULL, false, 0x0U, "BaseCheckAppcompatCacheEx[invalid_handle_scratch]");
    // kernelbase!BaseDumpAppcompatCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseDumpAppcompatCache(), 0x0ULL, false, 0x0U, "BaseDumpAppcompatCache[zero_arg_idempotent]");
    // kernelbase!BaseGetNamedObjectDirectory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseGetNamedObjectDirectory(FromBits<void**>(0ULL)), 0xC000000DULL, false, 0x0U, "BaseGetNamedObjectDirectory[calib_null_zero]");
    // kernelbase!BaseIsAppcompatInfrastructureDisabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseIsAppcompatInfrastructureDisabled(), 0x0ULL, false, 0x0U, "BaseIsAppcompatInfrastructureDisabled[zero_arg_idempotent]");
    // kernelbase!BaseMarkFileForDelete
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseMarkFileForDelete(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BaseMarkFileForDelete[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseMarkFileForDelete(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "BaseMarkFileForDelete[calib_invalid_handle_zero]");
    // kernelbase!BaseUpdateAppcompatCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseUpdateAppcompatCache(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "BaseUpdateAppcompatCache[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseUpdateAppcompatCache(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "BaseUpdateAppcompatCache[invalid_handle_scratch]");
    // kernelbase!BasepAdjustObjectAttributesForPrivateNamespace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepAdjustObjectAttributesForPrivateNamespace(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "BasepAdjustObjectAttributesForPrivateNamespace[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepAdjustObjectAttributesForPrivateNamespace(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "BasepAdjustObjectAttributesForPrivateNamespace[calib_scalar_ch_a]");
    // kernelbase!BasepCopyFileCallback
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepCopyFileCallback(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "BasepCopyFileCallback[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepCopyFileCallback(FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x1ULL, false, 0x0U, "BasepCopyFileCallback[null_zero]");
    // kernelbase!BasepCopyFileExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepCopyFileExW(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::int32_t*>(4U), bank.LiveEvent<HANDLE>(), bank.Scratch<HANDLE*>(6U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HANDLE*>(9U), bank.Scratch<HANDLE*>(10U), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(14U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "BasepCopyFileExW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepCopyFileExW(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::int32_t*>(4U), InvalidHandle<HANDLE>(), bank.Scratch<HANDLE*>(6U), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<HANDLE*>(9U), bank.Scratch<HANDLE*>(10U), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::int32_t*>(14U), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x57U, "BasepCopyFileExW[alt_flags_1]");
    // kernelbase!BasepNotifyTrackingService
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepNotifyTrackingService(bank.Scratch<HANDLE*>(0U), FromBits<const void*>(1ULL), FromBits<HANDLE>(0ULL), bank.Scratch<void*>(3U)), 0xC0000008ULL, false, 0x0U, "BasepNotifyTrackingService[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepNotifyTrackingService(bank.Scratch<HANDLE*>(0U), bank.Scratch<const void*>(1U), InvalidHandle<HANDLE>(), bank.Scratch<void*>(3U)), 0xC0000008ULL, false, 0x0U, "BasepNotifyTrackingService[invalid_handle_scratch]");
    // kernelbase!CLOSE_LOCAL_HANDLE_INTERNAL
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCLOSE_LOCAL_HANDLE_INTERNAL(FromBits<HANDLE>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "CLOSE_LOCAL_HANDLE_INTERNAL[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCLOSE_LOCAL_HANDLE_INTERNAL(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U)), 0x0ULL, false, 0x0U, "CLOSE_LOCAL_HANDLE_INTERNAL[calib_invalid_handle_scratch]");
    // kernelbase!CeipIsOptedIn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCeipIsOptedIn(), 0x0ULL, false, 0x5U, "CeipIsOptedIn[zero_arg_idempotent]");
    // kernelbase!ChangeTimerQueueTimer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeTimerQueueTimer(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "ChangeTimerQueueTimer[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeTimerQueueTimer(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "ChangeTimerQueueTimer[null_zero]");
    // kernelbase!CheckGroupPolicyEnabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckGroupPolicyEnabled(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "CheckGroupPolicyEnabled[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckGroupPolicyEnabled(FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "CheckGroupPolicyEnabled[calib_null_zero]");
    // kernelbase!CheckIfStateChangeNotificationExists
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckIfStateChangeNotificationExists(FromBits<std::uint16_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "CheckIfStateChangeNotificationExists[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckIfStateChangeNotificationExists(bank.Scratch<std::uint16_t*>(0U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "CheckIfStateChangeNotificationExists[calib_scratch_zero_len]");
    // kernelbase!CheckIsMSIXPackage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckIsMSIXPackage(FromPtr<const wchar_t*>(kNonexistentWide), bank.OutLen<std::int32_t*>(1U, 0ULL)), 0x0ULL, false, 0x0U, "CheckIsMSIXPackage[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckIsMSIXPackage(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::int32_t*>(1U)), 0x800700EAULL, false, 0x0U, "CheckIsMSIXPackage[calib_empty_str]");
    // kernelbase!CheckRemoteDebuggerPresent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckRemoteDebuggerPresent(InvalidHandle<HANDLE>(), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "CheckRemoteDebuggerPresent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckRemoteDebuggerPresent(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "CheckRemoteDebuggerPresent[invalid_handle_scratch]");
    // kernelbase!ClearCommBreak
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearCommBreak(bank.LiveFile<HANDLE>()), 0x0ULL, false, 0x57U, "ClearCommBreak[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearCommBreak(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "ClearCommBreak[null_zero]");
    // kernelbase!ClearCommError
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearCommError(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<COMSTAT*>(0ULL)), 0x0ULL, false, 0x6U, "ClearCommError[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearCommError(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<COMSTAT*>(2U)), 0x0ULL, false, 0x6U, "ClearCommError[calib_invalid_handle_scratch]");
    // kernelbase!CloseHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseHandle(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "CloseHandle[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseHandle(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "CloseHandle[calib_inv_h_zero]");
    // kernelbase!CloseIoRing
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseIoRing(FromBits<void*>(0ULL)), 0x80070006ULL, false, 0x0U, "CloseIoRing[null_zero]");
    // kernelbase!ClosePackageInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClosePackageInfo(FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "ClosePackageInfo[null_zero]");
    // kernelbase!ClosePseudoConsole
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClosePseudoConsole(FromBits<HPCON>(0ULL)), 0x0ULL, false, 0x0U, "ClosePseudoConsole[null_zero]");
    // kernelbase!CloseStateChangeNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseStateChangeNotification(FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "CloseStateChangeNotification[null_zero]");
    // kernelbase!CloseStateContainer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseStateContainer(FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "CloseStateContainer[null_zero]");
}

TEST(Func_Cap3_KernelBase, Group_04)
{
    RaiiBank bank;
    // kernelbase!CloseStateLock
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseStateLock(FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "CloseStateLock[null_zero]");
    // kernelbase!CommandLineToArgvW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCommandLineToArgvW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "CommandLineToArgvW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCommandLineToArgvW(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "CommandLineToArgvW[opt_null_out]");
    // kernelbase!CommitStateAtom
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCommitStateAtom(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "CommitStateAtom[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCommitStateAtom(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "CommitStateAtom[arg0_one]");
    // kernelbase!CompareObjectHandles
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCompareObjectHandles(InvalidHandle<HANDLE>(), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "CompareObjectHandles[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCompareObjectHandles(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "CompareObjectHandles[calib_invalid_handle_scratch]");
    // kernelbase!ConnectNamedPipe
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConnectNamedPipe(FromBits<HANDLE>(0ULL), FromBits<OVERLAPPED*>(0ULL)), 0x0ULL, false, 0x6U, "ConnectNamedPipe[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConnectNamedPipe(InvalidHandle<HANDLE>(), bank.Scratch<OVERLAPPED*>(1U)), 0x0ULL, false, 0x6U, "ConnectNamedPipe[calib_invalid_handle_scratch]");
    // kernelbase!ContinueDebugEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeContinueDebugEvent(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "ContinueDebugEvent[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeContinueDebugEvent(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "ContinueDebugEvent[alt_flags_invalid]");
    // kernelbase!ConvertAuxiliaryCounterToPerformanceCounter
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertAuxiliaryCounterToPerformanceCounter(FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x800703E6ULL, false, 0x0U, "ConvertAuxiliaryCounterToPerformanceCounter[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertAuxiliaryCounterToPerformanceCounter(FromBits<std::uint64_t>(0ULL), bank.OutLen<std::uint64_t*>(1U, 0ULL), bank.Scratch<std::uint64_t*>(2U)), 0x80004001ULL, false, 0x0U, "ConvertAuxiliaryCounterToPerformanceCounter[calib_scratch_zero_len]");
    // kernelbase!ConvertDefaultLocale
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertDefaultLocale(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7'))), 0x437ULL, false, 0x0U, "ConvertDefaultLocale[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertDefaultLocale(FromBits<std::uint32_t>(1ULL)), 0x401ULL, false, 0x0U, "ConvertDefaultLocale[calib_scalar_one]");
    // kernelbase!ConvertPerformanceCounterToAuxiliaryCounter
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertPerformanceCounterToAuxiliaryCounter(FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x800703E6ULL, false, 0x0U, "ConvertPerformanceCounterToAuxiliaryCounter[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertPerformanceCounterToAuxiliaryCounter(FromBits<std::uint64_t>(0ULL), bank.OutLen<std::uint64_t*>(1U, 0ULL), bank.Scratch<std::uint64_t*>(2U)), 0x80004001ULL, false, 0x0U, "ConvertPerformanceCounterToAuxiliaryCounter[calib_scratch_zero_len]");
    // kernelbase!CopyContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyContext(bank.Scratch<CONTEXT*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<CONTEXT*>(2U)), 0x0ULL, false, 0x57U, "CopyContext[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyContext(bank.Scratch<CONTEXT*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<CONTEXT*>(2U)), 0x0ULL, false, 0x57U, "CopyContext[invalid_handle_scratch]");
    // kernelbase!CopyMemoryNonTemporal
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyMemoryNonTemporal(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "CopyMemoryNonTemporal[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyMemoryNonTemporal(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "CopyMemoryNonTemporal[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveCopyMemoryNonTemporal(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernelbase!CopySid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopySid(FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x1ULL, false, 0x0U, "CopySid[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopySid(FromBits<std::uint32_t>(16ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x1ULL, false, 0x0U, "CopySid[opt_null_out]");
    // kernelbase!CouldMultiUserAppsBehaviorBePossibleForPackage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCouldMultiUserAppsBehaviorBePossibleForPackage(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CouldMultiUserAppsBehaviorBePossibleForPackage[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCouldMultiUserAppsBehaviorBePossibleForPackage(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "CouldMultiUserAppsBehaviorBePossibleForPackage[calib_typed_scratch]");
    // kernelbase!CreateActCtxW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateActCtxW(bank.SizedStruct<const void*>(0U, 256U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateActCtxW[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateActCtxW(bank.Scratch<const void*>(0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateActCtxW[invalid_handle_scratch]");
    // kernelbase!CreateAppSiloToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateAppSiloToken(FromBits<HANDLE>(0ULL), FromBits<void**>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x57U, "CreateAppSiloToken[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateAppSiloToken(InvalidHandle<HANDLE>(), FromBits<void**>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x57U, "CreateAppSiloToken[calib_invalid_handle_zero]");
    // kernelbase!CreateBoundaryDescriptorW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateBoundaryDescriptorW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "CreateBoundaryDescriptorW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateBoundaryDescriptorW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateBoundaryDescriptorW[invalid_handle_scratch]");
    // kernelbase!CreateDirectory2A
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateDirectory2A(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateDirectory2A[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateDirectory2A(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(4U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateDirectory2A[invalid_handle_scratch]");
    // kernelbase!CreateDirectory2W
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateDirectory2W(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateDirectory2W[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateDirectory2W(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(4U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateDirectory2W[invalid_handle_scratch]");
    // kernelbase!CreateFile2
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFile2(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const CREATEFILE2_EXTENDED_PARAMETERS*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFile2[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFile2(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const CREATEFILE2_EXTENDED_PARAMETERS*>(4U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFile2[invalid_handle_scratch]");
    // kernelbase!CreateFile2FromAppW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFile2FromAppW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFile2FromAppW[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFile2FromAppW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFile2FromAppW[invalid_handle_scratch]");
    // kernelbase!CreateFile3
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFile3(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFile3[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFile3(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFile3[invalid_handle_scratch]");
    // kernelbase!CreateFileA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFileA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.LiveFile<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFileA[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFileA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFileA[invalid_handle_scratch]");
    // kernelbase!CreateFileFromAppW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFileFromAppW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.LiveFile<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFileFromAppW[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFileFromAppW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFileFromAppW[invalid_handle_scratch]");
    // kernelbase!CreateFileMapping2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMapping2(bank.LiveFile<HANDLE>(), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateFileMapping2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMapping2(FromBits<HANDLE>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateFileMapping2[null_zero]");
    // kernelbase!CreateFileMappingFromApp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMappingFromApp(bank.LiveFile<HANDLE>(), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x57U, "CreateFileMappingFromApp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMappingFromApp(FromBits<HANDLE>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "CreateFileMappingFromApp[null_zero]");
}

TEST(Func_Cap3_KernelBase, Group_05)
{
    RaiiBank bank;
    // kernelbase!CreateFileMappingNumaW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMappingNumaW(bank.LiveFile<HANDLE>(), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateFileMappingNumaW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMappingNumaW(FromBits<HANDLE>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateFileMappingNumaW[null_zero]");
    // kernelbase!CreateMemoryResourceNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateMemoryResourceNotification(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "CreateMemoryResourceNotification[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateMemoryResourceNotification(FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x57U, "CreateMemoryResourceNotification[arg0_neg42]");
    // kernelbase!CreateNamedPipeW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateNamedPipeW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateNamedPipeW[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateNamedPipeW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(7U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateNamedPipeW[invalid_handle_scratch]");
    // kernelbase!CreatePrivateNamespaceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePrivateNamespaceW(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x3E6U, "CreatePrivateNamespaceW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePrivateNamespaceW(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "CreatePrivateNamespaceW[null_zero]");
    // kernelbase!CreatePrivateObjectSecurityEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePrivateObjectSecurityEx(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), InvalidGuidPtr<GUID*>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<GENERIC_MAPPING*>(0ULL)), 0x0ULL, false, 0x6U, "CreatePrivateObjectSecurityEx[size_query_zero_buf]");
    // kernelbase!CreatePrivateObjectSecurityWithMultipleInheritance
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePrivateObjectSecurityWithMultipleInheritance(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<GUID**>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<GENERIC_MAPPING*>(0ULL)), 0x0ULL, false, 0x6U, "CreatePrivateObjectSecurityWithMultipleInheritance[size_query_zero_buf]");
    // kernelbase!CreatePseudoConsole
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePseudoConsole(FromBits<COORD>(0ULL), InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CreatePseudoConsole[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePseudoConsole(FromBits<COORD>(0ULL), InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x80070006ULL, false, 0x0U, "CreatePseudoConsole[invalid_handle_scratch]");
    // kernelbase!CreatePseudoConsoleAsUser
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePseudoConsoleAsUser(FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<HANDLE>(0ULL)), 0x80070057ULL, false, 0x0U, "CreatePseudoConsoleAsUser[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePseudoConsoleAsUser(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL)), 0x80070057ULL, false, 0x0U, "CreatePseudoConsoleAsUser[null_zero]");
    // kernelbase!CreateSemaphoreExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSemaphoreExW(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateSemaphoreExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSemaphoreExW(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateSemaphoreExW[null_zero]");
    // kernelbase!CreateStateChangeNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateStateChangeNotification(FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "CreateStateChangeNotification[null_zero]");
    // kernelbase!CreateStateContainer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateStateContainer(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "CreateStateContainer[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateStateContainer(FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateStateContainer[arg0_one]");
    // kernelbase!CreateStateLock
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateStateLock(FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "CreateStateLock[null_zero]");
    // kernelbase!CreateStateSubcontainer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateStateSubcontainer(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "CreateStateSubcontainer[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateStateSubcontainer(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "CreateStateSubcontainer[invalid_handle_scratch]");
    // kernelbase!CreateWaitableTimerExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateWaitableTimerExW(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "CreateWaitableTimerExW[null_ptr_invalid_flag]");
    // kernelbase!CveEventWrite
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCveEventWrite(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "CveEventWrite[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCveEventWrite(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "CveEventWrite[invalid_handle_scratch]");
    // kernelbase!DebugActiveProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDebugActiveProcess(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "DebugActiveProcess[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDebugActiveProcess(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x5U, "DebugActiveProcess[alt_flags_invalid]");
    // kernelbase!DebugActiveProcessStop
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDebugActiveProcessStop(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "DebugActiveProcessStop[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDebugActiveProcessStop(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "DebugActiveProcessStop[null_ptr_flag1]");
    // kernelbase!DecodeRemotePointer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDecodeRemotePointer(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0xD0000008ULL, false, 0x0U, "DecodeRemotePointer[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDecodeRemotePointer(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U)), 0xD0000008ULL, false, 0x0U, "DecodeRemotePointer[invalid_handle_scratch]");
    // kernelbase!DelayLoadFailureHookLookup
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDelayLoadFailureHookLookup(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "DelayLoadFailureHookLookup[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDelayLoadFailureHookLookup(FromBits<const char*>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "DelayLoadFailureHookLookup[null_first_out_scratch]");
    // kernelbase!DeleteAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "DeleteAce[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "DeleteAce[null_ptr_flag1]");
    // kernelbase!DeleteBoundaryDescriptor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteBoundaryDescriptor(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "DeleteBoundaryDescriptor[null_zero]");
    // kernelbase!DeletePackageDependency
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeletePackageDependency(FromBits<const wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "DeletePackageDependency[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeletePackageDependency(FromBits<const wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "DeletePackageDependency[null_zero]");
    // kernelbase!DeleteProcThreadAttributeList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteProcThreadAttributeList(FromBits<LPPROC_THREAD_ATTRIBUTE_LIST>(0ULL)), 0x0ULL, false, 0x0U, "DeleteProcThreadAttributeList[null_zero]");
    // kernelbase!DeleteStateAtomValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteStateAtomValue(FromBits<std::uint16_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "DeleteStateAtomValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteStateAtomValue(FromBits<std::uint16_t*>(0ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x6U, "DeleteStateAtomValue[null_ptr_flag1]");
    // kernelbase!DeleteStateContainer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteStateContainer(FromBits<std::uint16_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "DeleteStateContainer[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteStateContainer(FromBits<std::uint16_t*>(0ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x6U, "DeleteStateContainer[null_ptr_flag1]");
}

TEST(Func_Cap3_KernelBase, Group_06)
{
    RaiiBank bank;
    // kernelbase!DeleteStateContainerValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteStateContainerValue(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "DeleteStateContainerValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteStateContainerValue(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x6U, "DeleteStateContainerValue[null_first_out_flag1]");
    // kernelbase!DeleteSynchronizationBarrier
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteSynchronizationBarrier(FromBits<SYNCHRONIZATION_BARRIER*>(0ULL)), 0x1ULL, false, 0x0U, "DeleteSynchronizationBarrier[null_zero]");
    // kernelbase!DeleteTimerQueue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteTimerQueue(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "DeleteTimerQueue[null_zero]");
    // kernelbase!DeleteTimerQueueEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteTimerQueueEx(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "DeleteTimerQueueEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteTimerQueueEx(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x6U, "DeleteTimerQueueEx[null_first_out_flag1]");
    // kernelbase!DeleteTimerQueueTimer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteTimerQueueTimer(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x57U, "DeleteTimerQueueTimer[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteTimerQueueTimer(InvalidHandle<HANDLE>(), FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x57U, "DeleteTimerQueueTimer[calib_invalid_handle_zero]");
    // kernelbase!DeleteVolumeMountPointW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteVolumeMountPointW(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "DeleteVolumeMountPointW[null_zero]");
    // kernelbase!DeriveCapabilitySidsFromName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeriveCapabilitySidsFromName(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void**>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<void**>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x1ULL, false, 0x0U, "DeriveCapabilitySidsFromName[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeriveCapabilitySidsFromName(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void**>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void**>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x1ULL, false, 0x0U, "DeriveCapabilitySidsFromName[invalid_handle_scratch]");
    // kernelbase!DiscardVirtualMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDiscardVirtualMemory(bank.Scratch<void*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x57ULL, false, 0x0U, "DiscardVirtualMemory[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDiscardVirtualMemory(bank.Scratch<void*>(0U), FromBits<std::size_t>(0ULL)), 0x57ULL, false, 0x0U, "DiscardVirtualMemory[invalid_handle_scratch]");
    // kernelbase!DsCrackNamesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDsCrackNamesW(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DsCrackNamesW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDsCrackNamesW(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(5U), bank.Scratch<void*>(6U)), 0x57ULL, false, 0x0U, "DsCrackNamesW[calib_invalid_handle_scratch]");
    // kernelbase!DsFreeDomainControllerInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDsFreeDomainControllerInfoW(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DsFreeDomainControllerInfoW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDsFreeDomainControllerInfoW(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DsFreeDomainControllerInfoW[null_ptr_flag1]");
    // kernelbase!DsGetDomainControllerInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDsGetDomainControllerInfoW(FromBits<HANDLE>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "DsGetDomainControllerInfoW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDsGetDomainControllerInfoW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void**>(4U)), 0x57ULL, false, 0x0U, "DsGetDomainControllerInfoW[calib_invalid_handle_scratch]");
    // kernelbase!DsMakePasswordCredentialsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDsMakePasswordCredentialsW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "DsMakePasswordCredentialsW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDsMakePasswordCredentialsW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "DsMakePasswordCredentialsW[invalid_handle_scratch]");
    // kernelbase!DsReadNgcKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDsReadNgcKeyW(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "DsReadNgcKeyW[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDsReadNgcKeyW(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint64_t*>(3U)), 0x57ULL, false, 0x0U, "DsReadNgcKeyW[invalid_handle_scratch]");
    // kernelbase!DsUnBindW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDsUnBindW(bank.Scratch<HANDLE*>(0U)), 0x0ULL, false, 0x0U, "DsUnBindW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDsUnBindW(FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x0U, "DsUnBindW[calib_null_zero]");
    // kernelbase!DsWriteNgcKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDsWriteNgcKeyW(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "DsWriteNgcKeyW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDsWriteNgcKeyW(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "DsWriteNgcKeyW[arg0_one]");
    // kernelbase!DuplicateHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateHandle(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "DuplicateHandle[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateHandle(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "DuplicateHandle[null_zero]");
    // kernelbase!DuplicateStateContainerHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateStateContainerHandle(FromBits<HKEY*>(0ULL)), 0x0ULL, false, 0x6U, "DuplicateStateContainerHandle[null_zero]");
    // kernelbase!DuplicateToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateToken(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "DuplicateToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateToken(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "DuplicateToken[null_zero]");
    // kernelbase!DuplicateTokenEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateTokenEx(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x57U, "DuplicateTokenEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateTokenEx(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x57U, "DuplicateTokenEx[null_zero]");
    // kernelbase!EmptyWorkingSet
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEmptyWorkingSet(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "EmptyWorkingSet[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEmptyWorkingSet(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "EmptyWorkingSet[null_zero]");
    // kernelbase!EncodeRemotePointer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEncodeRemotePointer(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0xD0000008ULL, false, 0x0U, "EncodeRemotePointer[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEncodeRemotePointer(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U)), 0xD0000008ULL, false, 0x0U, "EncodeRemotePointer[invalid_handle_scratch]");
    // kernelbase!EnterSynchronizationBarrier
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnterSynchronizationBarrier(FromBits<SYNCHRONIZATION_BARRIER*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "EnterSynchronizationBarrier[calib_null_zero]");
    // kernelbase!EnumCalendarInfoExEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoExEx(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoExEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoExEx(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoExEx[invalid_handle_scratch]");
    // kernelbase!EnumCalendarInfoExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoExW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoExW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoExW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoExW[alt_flags_1]");
    // kernelbase!EnumCalendarInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoW[alt_flags_1]");
}

TEST(Func_Cap3_KernelBase, Group_07)
{
    RaiiBank bank;
    // kernelbase!EnumDateFormatsExEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsExEx(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsExEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsExEx(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsExEx[invalid_handle_scratch]");
    // kernelbase!EnumDateFormatsExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsExW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsExW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsExW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsExW[alt_flags_invalid]");
    // kernelbase!EnumDateFormatsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsW[alt_flags_invalid]");
    // kernelbase!EnumDeviceDrivers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDeviceDrivers(FromBits<void**>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x1ULL, false, 0x0U, "EnumDeviceDrivers[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDeviceDrivers(bank.Scratch<void**>(0U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x1ULL, false, 0x0U, "EnumDeviceDrivers[invalid_handle_scratch]");
    // kernelbase!EnumDynamicTimeZoneInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDynamicTimeZoneInformation(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "EnumDynamicTimeZoneInformation[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDynamicTimeZoneInformation(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "EnumDynamicTimeZoneInformation[invalid_handle_scratch]");
    // kernelbase!EnumLanguageGroupLocalesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumLanguageGroupLocalesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumLanguageGroupLocalesW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumLanguageGroupLocalesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumLanguageGroupLocalesW[alt_flags_invalid]");
    // kernelbase!EnumProcessModules
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumProcessModules(InvalidHandle<HANDLE>(), FromBits<HMODULE*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "EnumProcessModules[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumProcessModules(InvalidHandle<HANDLE>(), bank.Scratch<HMODULE*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "EnumProcessModules[invalid_handle_scratch]");
    // kernelbase!EnumProcessModulesEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumProcessModulesEx(InvalidHandle<HANDLE>(), FromBits<HMODULE*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "EnumProcessModulesEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumProcessModulesEx(InvalidHandle<HANDLE>(), bank.Scratch<HMODULE*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "EnumProcessModulesEx[invalid_handle_scratch]");
    // kernelbase!EnumProcesses
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumProcesses(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "EnumProcesses[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumProcesses(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "EnumProcesses[null_ptr_flag1]");
    // kernelbase!EnumSystemCodePagesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemCodePagesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumSystemCodePagesW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemCodePagesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumSystemCodePagesW[alt_flags_invalid]");
    // kernelbase!EnumSystemGeoID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemGeoID(FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "EnumSystemGeoID[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemGeoID(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "EnumSystemGeoID[alt_flags_invalid]");
    // kernelbase!EnumSystemGeoNames
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemGeoNames(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumSystemGeoNames[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemGeoNames(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumSystemGeoNames[alt_flags_invalid]");
    // kernelbase!EnumSystemLanguageGroupsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLanguageGroupsW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumSystemLanguageGroupsW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLanguageGroupsW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumSystemLanguageGroupsW[alt_flags_invalid]");
    // kernelbase!EnumSystemLocalesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLocalesA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumSystemLocalesA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLocalesA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumSystemLocalesA[alt_flags_invalid]");
    // kernelbase!EnumSystemLocalesEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLocalesEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::intptr_t>(1ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x57U, "EnumSystemLocalesEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLocalesEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x57U, "EnumSystemLocalesEx[invalid_handle_scratch]");
    // kernelbase!EnumSystemLocalesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLocalesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumSystemLocalesW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLocalesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumSystemLocalesW[alt_flags_invalid]");
    // kernelbase!EnumTimeFormatsEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumTimeFormatsEx(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumTimeFormatsEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumTimeFormatsEx(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumTimeFormatsEx[invalid_handle_scratch]");
    // kernelbase!EnumTimeFormatsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumTimeFormatsW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumTimeFormatsW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumTimeFormatsW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumTimeFormatsW[alt_flags_invalid]");
    // kernelbase!EnumUILanguagesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumUILanguagesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumUILanguagesW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumUILanguagesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumUILanguagesW[alt_flags_invalid]");
    // kernelbase!EnumerateExtensionNames
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateExtensionNames(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::uint16_t*>(3U), FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint16_t*>(5U)), 0x80070057ULL, false, 0x0U, "EnumerateExtensionNames[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateExtensionNames(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::uint16_t*>(3U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint16_t*>(5U)), 0x80070057ULL, false, 0x0U, "EnumerateExtensionNames[invalid_handle_scratch]");
    // kernelbase!EnumerateStateAtomValues
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateStateAtomValues(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "EnumerateStateAtomValues[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateStateAtomValues(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumerateStateAtomValues[arg0_one]");
    // kernelbase!EnumerateStateContainerItems
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateStateContainerItems(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x57U, "EnumerateStateContainerItems[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateStateContainerItems(FromBits<HKEY>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "EnumerateStateContainerItems[null_zero]");
    // kernelbase!EscapeCommFunction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEscapeCommFunction(bank.LiveFile<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "EscapeCommFunction[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEscapeCommFunction(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "EscapeCommFunction[null_zero]");
    // kernelbase!EventActivityIdControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventActivityIdControl(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), InvalidGuidPtr<GUID*>()), 0x57ULL, false, 0x57U, "EventActivityIdControl[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventActivityIdControl(FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>()), 0x57ULL, false, 0x57U, "EventActivityIdControl[invalid_handle_scratch]");
    // kernelbase!EventEnabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventEnabled(FromBits<std::uint64_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "EventEnabled[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventEnabled(FromBits<std::uint64_t>(1ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "EventEnabled[null_ptr_flag1]");
}

TEST(Func_Cap3_KernelBase, Group_08)
{
    RaiiBank bank;
    // kernelbase!EventProviderEnabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventProviderEnabled(FromBits<std::uint64_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x0U, "EventProviderEnabled[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventProviderEnabled(FromBits<std::uint64_t>(1ULL), FromBits<std::uint8_t>(1ULL), FromBits<std::uint64_t>(1ULL)), 0x0ULL, false, 0x0U, "EventProviderEnabled[null_ptr_flag1]");
    // kernelbase!EventRegister
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventRegister(FromBits<const GUID*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x57U, "EventRegister[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventRegister(FromBits<const GUID*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x57U, "EventRegister[null_first_out_scratch]");
    // kernelbase!EventSetInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventSetInformation(InvalidHandle<std::uint64_t>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x6U, "EventSetInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventSetInformation(InvalidHandle<std::uint64_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x6U, "EventSetInformation[invalid_handle_scratch]");
    // kernelbase!EventUnregister
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventUnregister(FromBits<std::uint64_t>(0ULL)), 0x6ULL, false, 0x6U, "EventUnregister[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventUnregister(FromBits<std::uint64_t>(1ULL)), 0x6ULL, false, 0x6U, "EventUnregister[null_ptr_flag1]");
    // kernelbase!EventWrite
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWrite(InvalidHandle<std::uint64_t>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "EventWrite[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWrite(InvalidHandle<std::uint64_t>(), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x6ULL, false, 0x0U, "EventWrite[invalid_handle_scratch]");
    // kernelbase!EventWriteEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteEx(InvalidHandle<std::uint64_t>(), FromBits<const void*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "EventWriteEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteEx(InvalidHandle<std::uint64_t>(), bank.Scratch<const void*>(1U), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U)), 0x6ULL, false, 0x0U, "EventWriteEx[invalid_handle_scratch]");
    // kernelbase!EventWriteString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteString(InvalidHandle<std::uint64_t>(), FromBits<std::uint8_t>(0ULL), InvalidHandle<std::uint64_t>(), FromPtr<const wchar_t*>(kSampleWide)), 0x6ULL, false, 0x0U, "EventWriteString[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteString(InvalidHandle<std::uint64_t>(), FromBits<std::uint8_t>(0ULL), InvalidHandle<std::uint64_t>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x6ULL, false, 0x0U, "EventWriteString[invalid_handle_scratch]");
    // kernelbase!EventWriteTransfer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteTransfer(InvalidHandle<std::uint64_t>(), FromBits<const void*>(0ULL), InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "EventWriteTransfer[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEventWriteTransfer(InvalidHandle<std::uint64_t>(), bank.Scratch<const void*>(1U), InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x6ULL, false, 0x0U, "EventWriteTransfer[invalid_handle_scratch]");
    // kernelbase!FindFirstChangeNotificationA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstChangeNotificationA(FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstChangeNotificationA[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstChangeNotificationA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstChangeNotificationA[invalid_handle_scratch]");
    // kernelbase!FindFirstChangeNotificationW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstChangeNotificationW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstChangeNotificationW[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstChangeNotificationW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstChangeNotificationW[invalid_handle_scratch]");
    // kernelbase!FindFirstFileA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<WIN32_FIND_DATAA*>(1U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileA[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileA(FromBits<const char*>(0ULL), FromBits<WIN32_FIND_DATAA*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileA[null_zero]");
    // kernelbase!FindFirstFileExA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileExA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(1ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileExA[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileExA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileExA[invalid_handle_scratch]");
    // kernelbase!FindFirstFileExFromAppW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileExFromAppW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(1ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileExFromAppW[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileExFromAppW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileExFromAppW[invalid_handle_scratch]");
    // kernelbase!FindFirstFileNameW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileNameW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileNameW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void*>(3U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileNameW[invalid_handle_scratch]");
    // kernelbase!FindFirstFileW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<WIN32_FIND_DATAW*>(1U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileW(FromBits<const wchar_t*>(0ULL), FromBits<WIN32_FIND_DATAW*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileW[null_zero]");
    // kernelbase!FindFirstStreamW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstStreamW(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstStreamW[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstStreamW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstStreamW[invalid_handle_scratch]");
    // kernelbase!FindFirstVolumeW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstVolumeW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstVolumeW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstVolumeW(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstVolumeW[null_zero]");
    // kernelbase!FindNextChangeNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindNextChangeNotification(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "FindNextChangeNotification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindNextChangeNotification(FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x6U, "FindNextChangeNotification[arg0_one]");
    // kernelbase!FindPackageDependency
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindPackageDependency(FromBits<std::int64_t*>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "FindPackageDependency[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindPackageDependency(FromBits<std::int64_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "FindPackageDependency[calib_null_zero]");
    // kernelbase!FindPackagesByPackageFamily
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindPackagesByPackageFamily(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<wchar_t*>(5U), bank.Scratch<std::uint32_t*>(6U)), 0x57ULL, false, 0x0U, "FindPackagesByPackageFamily[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindPackagesByPackageFamily(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<wchar_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x57ULL, false, 0x0U, "FindPackagesByPackageFamily[calib_NullOrEmpty]");
    // kernelbase!FindVolumeClose
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindVolumeClose(FromBits<HANDLE>(0ULL)), 0x1ULL, false, 0x0U, "FindVolumeClose[null_zero]");
    // kernelbase!FlushInstructionCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushInstructionCache(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x1ULL, false, 0x0U, "FlushInstructionCache[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushInstructionCache(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL), FromBits<std::size_t>(1ULL)), 0x1ULL, false, 0x0U, "FlushInstructionCache[null_ptr_flag1]");
    // kernelbase!FlushProcessWriteBuffers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushProcessWriteBuffers(), 0x0ULL, false, 0x0U, "FlushProcessWriteBuffers[zero_arg_idempotent]");
    // kernelbase!FlushViewOfFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushViewOfFile(FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x1E7U, "FlushViewOfFile[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushViewOfFile(FromBits<const void*>(0ULL), FromBits<std::size_t>(1ULL)), 0x0ULL, false, 0x1E7U, "FlushViewOfFile[null_ptr_flag1]");
    // kernelbase!FormatMessageA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFormatMessageA(FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "FormatMessageA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFormatMessageA(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(4U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x57U, "FormatMessageA[calib_scratch_cap_256]");
}

TEST(Func_Cap3_KernelBase, Group_09)
{
    RaiiBank bank;
    // kernelbase!FreeGPOListInternalA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeGPOListInternalA(FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "FreeGPOListInternalA[null_zero]");
    // kernelbase!FreeGPOListInternalW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeGPOListInternalW(FromBits<HLOCAL>(0ULL)), 0x1ULL, false, 0x0U, "FreeGPOListInternalW[null_zero]");
    // kernelbase!FreeSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeSid(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "FreeSid[null_zero]");
    // kernelbase!FreeUserPhysicalPages
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeUserPhysicalPages(FromBits<HANDLE>(0ULL), FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "FreeUserPhysicalPages[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeUserPhysicalPages(FromBits<HANDLE>(0ULL), bank.Scratch<std::uintptr_t*>(1U), bank.Scratch<std::uintptr_t*>(2U)), 0x0ULL, false, 0x57U, "FreeUserPhysicalPages[null_first_out_scratch]");
    // kernelbase!GetAlternatePackageRoots
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAlternatePackageRoots(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x80004001U, "GetAlternatePackageRoots[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAlternatePackageRoots(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x80004001U, "GetAlternatePackageRoots[calib_scalar_neg42]");
    // kernelbase!GetAppContainerAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppContainerAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x57U, "GetAppContainerAce[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppContainerAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetAppContainerAce[calib_null_zero]");
    // kernelbase!GetAppContainerNamedObjectPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppContainerNamedObjectPath(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x57U, "GetAppContainerNamedObjectPath[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppContainerNamedObjectPath(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetAppContainerNamedObjectPath[calib_invalid_handle_zero]");
    // kernelbase!GetAppDataFolder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppDataFolder(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetAppDataFolder[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppDataFolder(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetAppDataFolder[calib_scalar_neg42]");
    // kernelbase!GetAppModelVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppModelVersion(FromBits<std::int64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetAppModelVersion[calib_null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetAppModelVersion(bank.Scratch<std::int64_t*>(0U)), { 0x0ULL, 0x80070002ULL }, "GetAppModelVersion[calib_scratch_zero_len]");
    // kernelbase!GetApplicationRecoveryCallback
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetApplicationRecoveryCallback(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetApplicationRecoveryCallback[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetApplicationRecoveryCallback(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), bank.Scratch<void**>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U)), 0x80070057ULL, false, 0x0U, "GetApplicationRecoveryCallback[invalid_handle_scratch]");
    // kernelbase!GetApplicationRestartSettings
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetApplicationRestartSettings(InvalidHandle<HANDLE>(), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint32_t*>(0ULL)), { 0x80070006ULL, 0xD0000008ULL }, "GetApplicationRestartSettings[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetApplicationRestartSettings(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<std::uint32_t*>(3U)), { 0x80070006ULL, 0xD0000008ULL }, "GetApplicationRestartSettings[invalid_handle_scratch]");
    // kernelbase!GetApplicationUserModelId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetApplicationUserModelId(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<wchar_t*>(0ULL)), 0x6ULL, false, 0x6U, "GetApplicationUserModelId[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetApplicationUserModelId(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0x6ULL, false, 0x6U, "GetApplicationUserModelId[invalid_handle_scratch]");
    // kernelbase!GetApplicationUserModelIdFromToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetApplicationUserModelIdFromToken(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0x6ULL, false, 0x0U, "GetApplicationUserModelIdFromToken[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetApplicationUserModelIdFromToken(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetApplicationUserModelIdFromToken[calib_invalid_handle_zero]");
    // kernelbase!GetAppliedGPOListInternalA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppliedGPOListInternalA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "GetAppliedGPOListInternalA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppliedGPOListInternalA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void**>(4U)), 0x539ULL, false, 0x539U, "GetAppliedGPOListInternalA[calib_empty_str]");
    // kernelbase!GetAppliedGPOListInternalW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppliedGPOListInternalW(FromBits<std::int32_t>(0ULL), FromPtr<const std::uint16_t*>(kEmptyWide), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void**>(4U)), 0x539ULL, false, 0x539U, "GetAppliedGPOListInternalW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppliedGPOListInternalW(FromBits<std::int32_t>(0ULL), FromPtr<const std::uint16_t*>(kSampleWide), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void**>(4U)), 0x539ULL, false, 0x539U, "GetAppliedGPOListInternalW[calib_sample_str]");
    // kernelbase!GetCPFileNameFromRegistry
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCPFileNameFromRegistry(FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "GetCPFileNameFromRegistry[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCPFileNameFromRegistry(FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "GetCPFileNameFromRegistry[calib_NullOrEmpty]");
    // kernelbase!GetCalendar
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCalendar(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "GetCalendar[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCalendar(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetCalendar[calib_InvalidHandle]");
    // kernelbase!GetCommConfig
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommConfig(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x57U, "GetCommConfig[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommConfig(InvalidHandle<HANDLE>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetCommConfig[calib_invalid_handle_zero]");
    // kernelbase!GetCommMask
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommMask(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x6U, "GetCommMask[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommMask(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "GetCommMask[calib_invalid_handle_scratch]");
    // kernelbase!GetCommModemStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommModemStatus(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x6U, "GetCommModemStatus[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommModemStatus(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "GetCommModemStatus[calib_invalid_handle_scratch]");
    // kernelbase!GetCommProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommProperties(bank.LiveFile<HANDLE>(), bank.SizedStruct<COMMPROP*>(1U, 256U)), 0x0ULL, false, 0x57U, "GetCommProperties[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommProperties(InvalidHandle<HANDLE>(), bank.Scratch<COMMPROP*>(1U)), 0x0ULL, false, 0x6U, "GetCommProperties[calib_InvalidHandle]");
    // kernelbase!GetCommState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommState(InvalidHandle<HANDLE>(), bank.SizedStruct<DCB*>(1U, 64U)), 0x0ULL, false, 0x6U, "GetCommState[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommState(InvalidHandle<HANDLE>(), bank.SizedStruct<DCB*>(1U, 32U)), 0x0ULL, false, 0x6U, "GetCommState[calib_inv_h_sized32]");
    // kernelbase!GetCommTimeouts
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommTimeouts(InvalidHandle<HANDLE>(), bank.Scratch<COMMTIMEOUTS*>(1U)), 0x0ULL, false, 0x6U, "GetCommTimeouts[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommTimeouts(InvalidHandle<HANDLE>(), FromBits<COMMTIMEOUTS*>(0ULL)), 0x0ULL, false, 0x6U, "GetCommTimeouts[calib_invalid_handle_zero]");
    // kernelbase!GetCurrentActCtx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentActCtx(FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x57U, "GetCurrentActCtx[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentActCtx(bank.Scratch<HANDLE*>(0U)), 0x1ULL, false, 0x0U, "GetCurrentActCtx[calib_scratch_zero_len]");
    // kernelbase!GetCurrentApplicationUserModelId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentApplicationUserModelId(FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentApplicationUserModelId[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentApplicationUserModelId(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), bank.Scratch<wchar_t*>(1U)), 0x3D57ULL, false, 0x0U, "GetCurrentApplicationUserModelId[calib_scratch_cap_256]");
}

TEST(Func_Cap3_KernelBase, Group_10)
{
    RaiiBank bank;
    // kernelbase!GetCurrentPackageApplicationContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageApplicationContext(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageApplicationContext[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageApplicationContext(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageApplicationContext[calib_NullOrEmpty]");
    // kernelbase!GetCurrentPackageApplicationResourcesContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageApplicationResourcesContext(FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint64_t*>(2U)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageApplicationResourcesContext[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageApplicationResourcesContext(FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageApplicationResourcesContext[calib_NullOrEmpty]");
    // kernelbase!GetCurrentPackageContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageContext(FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<void**>(2U)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageContext[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageContext(FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageContext[calib_NullOrEmpty]");
    // kernelbase!GetCurrentPackageFamilyName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageFamilyName(FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageFamilyName[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageFamilyName(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), bank.Scratch<wchar_t*>(1U)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageFamilyName[calib_scratch_cap_256]");
    // kernelbase!GetCurrentPackageFullName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageFullName(FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageFullName[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageFullName(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), bank.Scratch<wchar_t*>(1U)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageFullName[calib_scratch_cap_256]");
    // kernelbase!GetCurrentPackageGlobalizationContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageGlobalizationContext(FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint64_t*>(2U)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageGlobalizationContext[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageGlobalizationContext(FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageGlobalizationContext[calib_NullOrEmpty]");
    // kernelbase!GetCurrentPackageId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageId(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageId[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageId(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), bank.Scratch<std::uint8_t*>(1U)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageId[calib_scratch_cap_256]");
    // kernelbase!GetCurrentPackageInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageInfo(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<std::uint8_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageInfo[calib_null_zero]");
    // kernelbase!GetCurrentPackageInfo2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageInfo2(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<std::uint8_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageInfo2[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageInfo2(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageInfo2[calib_null_zero]");
    // kernelbase!GetCurrentPackageInfo3
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageInfo3(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<std::uint8_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x80073D54ULL, false, 0x0U, "GetCurrentPackageInfo3[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageInfo3(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetCurrentPackageInfo3[calib_null_zero]");
    // kernelbase!GetCurrentPackageInfo_PackageNameAliases
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageInfo_PackageNameAliases(FromBits<std::int32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<std::uint64_t*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x0U, "GetCurrentPackageInfo_PackageNameAliases[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageInfo_PackageNameAliases(FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetCurrentPackageInfo_PackageNameAliases[calib_null_zero]");
    // kernelbase!GetCurrentPackagePath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackagePath(bank.OutLen<std::uint32_t*>(0U, 0ULL), bank.Scratch<wchar_t*>(1U)), 0x3D54ULL, false, 0x0U, "GetCurrentPackagePath[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackagePath(FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackagePath[calib_null_zero]");
    // kernelbase!GetCurrentPackagePath2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackagePath2(FromBits<std::int32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromPtr<const wchar_t*>(kNonexistentWide)), 0x3D54ULL, false, 0x0U, "GetCurrentPackagePath2[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackagePath2(FromBits<std::int32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x3D54ULL, false, 0x0U, "GetCurrentPackagePath2[calib_empty_str]");
    // kernelbase!GetCurrentPackageResourcesContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageResourcesContext(FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint64_t*>(2U)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageResourcesContext[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageResourcesContext(FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageResourcesContext[calib_NullOrEmpty]");
    // kernelbase!GetCurrentPackageSecurityContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageSecurityContext(FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint64_t*>(1U)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageSecurityContext[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageSecurityContext(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageSecurityContext[calib_NullOrEmpty]");
    // kernelbase!GetCurrentProcess
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetCurrentProcess(), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "GetCurrentProcess[calib_zero_arg]");
    // kernelbase!GetCurrentTargetPlatformContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentTargetPlatformContext(FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint64_t*>(1U)), 0x3D54ULL, false, 0x0U, "GetCurrentTargetPlatformContext[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentTargetPlatformContext(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentTargetPlatformContext[calib_NullOrEmpty]");
    // kernelbase!GetCurrentThread
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetCurrentThread(), { 0xFFFFFFFFFFFFFFFEULL, 0xFFFFFFFEULL }, "GetCurrentThread[zero_arg_idempotent]");
    // kernelbase!GetCurrentThreadStackLimits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentThreadStackLimits(bank.Scratch<std::uintptr_t*>(0U), bank.Scratch<std::uintptr_t*>(1U)), 0x0ULL, false, 0x0U, "GetCurrentThreadStackLimits[invalid_handle_scratch]");
    // kernelbase!GetDeviceDriverBaseNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDeviceDriverBaseNameA(FromBits<void*>(0ULL), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetDeviceDriverBaseNameA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDeviceDriverBaseNameA(FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetDeviceDriverBaseNameA[calib_null_zero]");
    // kernelbase!GetDeviceDriverBaseNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDeviceDriverBaseNameW(FromBits<void*>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetDeviceDriverBaseNameW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDeviceDriverBaseNameW(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetDeviceDriverBaseNameW[calib_null_zero]");
    // kernelbase!GetDeviceDriverFileNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDeviceDriverFileNameA(FromBits<void*>(0ULL), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetDeviceDriverFileNameA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDeviceDriverFileNameA(FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetDeviceDriverFileNameA[calib_null_zero]");
    // kernelbase!GetDeviceDriverFileNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDeviceDriverFileNameW(FromBits<void*>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetDeviceDriverFileNameW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDeviceDriverFileNameW(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetDeviceDriverFileNameW[calib_null_zero]");
    // kernelbase!GetDiskSpaceInformationWCOS
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDiskSpaceInformationWCOS(bank.OutLen<std::uint64_t*>(0U, 0ULL), bank.OutLen<std::uint64_t*>(1U, 0ULL), bank.OutLen<std::uint64_t*>(2U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070032ULL, false, 0x0U, "GetDiskSpaceInformationWCOS[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDiskSpaceInformationWCOS(FromBits<std::uint64_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070032ULL, false, 0x0U, "GetDiskSpaceInformationWCOS[calib_null_zero]");
    // kernelbase!GetDurationFormatEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDurationFormatEx(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<const SYSTEMTIME*>(0ULL), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetDurationFormatEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDurationFormatEx(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<const SYSTEMTIME*>(2U), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(5U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "GetDurationFormatEx[invalid_handle_scratch]");
}

TEST(Func_Cap3_KernelBase, Group_11)
{
    RaiiBank bank;
    // kernelbase!GetDynamicTimeZoneInformationEffectiveYears
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDynamicTimeZoneInformationEffectiveYears(bank.Scratch<void*>(0U), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x2ULL, false, 0x0U, "GetDynamicTimeZoneInformationEffectiveYears[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDynamicTimeZoneInformationEffectiveYears(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetDynamicTimeZoneInformationEffectiveYears[calib_null_zero]");
    // kernelbase!GetEffectivePackageStatusForUser
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEffectivePackageStatusForUser(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kNonexistentWide), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x57ULL, false, 0x0U, "GetEffectivePackageStatusForUser[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEffectivePackageStatusForUser(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(2U)), 0x57ULL, false, 0x0U, "GetEffectivePackageStatusForUser[calib_invalid_handle_scratch]");
    // kernelbase!GetEffectivePackageStatusForUserSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEffectivePackageStatusForUserSid(FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x57ULL, false, 0x0U, "GetEffectivePackageStatusForUserSid[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEffectivePackageStatusForUserSid(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetEffectivePackageStatusForUserSid[calib_null_zero]");
    // kernelbase!GetExitCodeProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExitCodeProcess(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetExitCodeProcess[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExitCodeProcess(FromBits<HANDLE>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "GetExitCodeProcess[null_first_out_scratch]");
    // kernelbase!GetExitCodeThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExitCodeThread(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "GetExitCodeThread[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExitCodeThread(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetExitCodeThread[calib_invalid_handle_zero]");
    // kernelbase!GetExtensionApplicationUserModelId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExtensionApplicationUserModelId(bank.Scratch<std::uint16_t*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(4U)), 0x80070057ULL, false, 0x0U, "GetExtensionApplicationUserModelId[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExtensionApplicationUserModelId(FromBits<std::uint16_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetExtensionApplicationUserModelId[calib_null_zero]");
    // kernelbase!GetExtensionProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExtensionProperty(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<wchar_t*>(1U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(3U), FromPtr<const std::uint16_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(6U)), 0x80070057ULL, false, 0x0U, "GetExtensionProperty[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExtensionProperty(FromBits<std::uint16_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetExtensionProperty[calib_null_zero]");
    // kernelbase!GetExtensionProperty2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExtensionProperty2(FromBits<std::uint16_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetExtensionProperty2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExtensionProperty2(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<wchar_t*>(1U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(3U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(6U), bank.Scratch<std::uint32_t*>(7U)), 0x80070057ULL, false, 0x0U, "GetExtensionProperty2[invalid_handle_scratch]");
    // kernelbase!GetFileAttributesExFromAppW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileAttributesExFromAppW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x3U, "GetFileAttributesExFromAppW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileAttributesExFromAppW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x3U, "GetFileAttributesExFromAppW[calib_null_zero]");
    // kernelbase!GetFileInformationByHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileInformationByHandle(InvalidHandle<HANDLE>(), bank.Scratch<BY_HANDLE_FILE_INFORMATION*>(1U)), 0x0ULL, false, 0x6U, "GetFileInformationByHandle[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileInformationByHandle(InvalidHandle<HANDLE>(), FromBits<BY_HANDLE_FILE_INFORMATION*>(0ULL)), 0x0ULL, false, 0x6U, "GetFileInformationByHandle[calib_invalid_handle_zero]");
    // kernelbase!GetFileInformationByName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileInformationByName(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "GetFileInformationByName[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileInformationByName(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "GetFileInformationByName[calib_empty_str]");
    // kernelbase!GetFileMUIInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileMUIInfo(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x57U, "GetFileMUIInfo[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileMUIInfo(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetFileMUIInfo[calib_null_zero]");
    // kernelbase!GetFileMUIPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileMUIPath(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<wchar_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint64_t*>(6U, 0ULL)), 0x0ULL, false, 0x57U, "GetFileMUIPath[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileMUIPath(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetFileMUIPath[calib_null_zero]");
    // kernelbase!GetFileSecurityW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileSecurityW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x7BU, "GetFileSecurityW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileSecurityW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x7BU, "GetFileSecurityW[calib_null_zero]");
    // kernelbase!GetFileSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileSize(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0xFFFFFFFFULL, false, 0x6U, "GetFileSize[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileSize(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "GetFileSize[calib_invalid_handle_zero]");
    // kernelbase!GetFileTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileTime(InvalidHandle<HANDLE>(), bank.Scratch<FILETIME*>(1U), bank.Scratch<FILETIME*>(2U), bank.Scratch<FILETIME*>(3U)), 0x0ULL, false, 0x6U, "GetFileTime[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileTime(InvalidHandle<HANDLE>(), FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL)), 0x0ULL, false, 0x6U, "GetFileTime[calib_invalid_handle_zero]");
    // kernelbase!GetFileType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileType(bank.LiveFile<HANDLE>()), 0x1ULL, false, 0x0U, "GetFileType[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileType(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "GetFileType[calib_InvalidHandle]");
    // kernelbase!GetFileVersionInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoA(FromPtr<const char*>(kNonexistentAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x7AU, "GetFileVersionInfoA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x7AU, "GetFileVersionInfoA[calib_empty_str]");
    // kernelbase!GetFileVersionInfoByHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoByHandle(FromBits<char>(0ULL), FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x57U, "GetFileVersionInfoByHandle[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoByHandle(FromBits<char>(0ULL), FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetFileVersionInfoByHandle[calib_null_zero]");
    // kernelbase!GetFileVersionInfoExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoExA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kNonexistentAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x7AU, "GetFileVersionInfoExA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoExA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x7AU, "GetFileVersionInfoExA[calib_empty_str]");
    // kernelbase!GetFileVersionInfoExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoExW(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x7AU, "GetFileVersionInfoExW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoExW(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x7AU, "GetFileVersionInfoExW[calib_empty_str]");
    // kernelbase!GetFileVersionInfoSizeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoSizeA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x2U, "GetFileVersionInfoSizeA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoSizeA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x714U, "GetFileVersionInfoSizeA[invalid_handle_scratch]");
    // kernelbase!GetFileVersionInfoSizeExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoSizeExA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x2U, "GetFileVersionInfoSizeExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoSizeExA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x714U, "GetFileVersionInfoSizeExA[invalid_handle_scratch]");
    // kernelbase!GetFileVersionInfoSizeExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoSizeExW(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x2U, "GetFileVersionInfoSizeExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoSizeExW(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x714U, "GetFileVersionInfoSizeExW[invalid_handle_scratch]");
    // kernelbase!GetFileVersionInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoW(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x7AU, "GetFileVersionInfoW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileVersionInfoW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x7AU, "GetFileVersionInfoW[calib_empty_str]");
}

TEST(Func_Cap3_KernelBase, Group_12)
{
    RaiiBank bank;
    // kernelbase!GetGPOListInternalW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetGPOListInternalW(FromBits<std::uintptr_t>(0ULL), bank.Scratch<const std::uint16_t*>(1U), bank.Scratch<const std::uint16_t*>(2U), bank.Scratch<const std::uint16_t*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x57U, "GetGPOListInternalW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetGPOListInternalW(FromBits<std::uintptr_t>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x57U, "GetGPOListInternalW[calib_null_zero]");
    // kernelbase!GetHivePath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetHivePath(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x57U, "GetHivePath[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetHivePath(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x57U, "GetHivePath[calib_scratch_zero_len]");
    // kernelbase!GetIdForPackageDependencyContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIdForPackageDependencyContext(bank.Scratch<void*>(0U), FromBits<wchar_t**>(0ULL)), 0x80070057ULL, false, 0x0U, "GetIdForPackageDependencyContext[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIdForPackageDependencyContext(FromBits<void*>(0ULL), FromBits<wchar_t**>(0ULL)), 0x80070057ULL, false, 0x0U, "GetIdForPackageDependencyContext[calib_null_zero]");
    // kernelbase!GetIoRingInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIoRingInfo(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0x80070006ULL, false, 0x0U, "GetIoRingInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIoRingInfo(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070006ULL, false, 0x0U, "GetIoRingInfo[calib_null_zero]");
    // kernelbase!GetKernelObjectSecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKernelObjectSecurity(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x6U, "GetKernelObjectSecurity[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKernelObjectSecurity(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "GetKernelObjectSecurity[calib_invalid_handle_zero]");
    // kernelbase!GetLargePageMinimum
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLargePageMinimum(), 0x200000ULL, false, 0x0U, "GetLargePageMinimum[calib_ZeroArgQuery]");
    // kernelbase!GetLastError
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLastError(), 0xBADF00DULL, false, 0x0U, "GetLastError[zero_arg_idempotent]");
    // kernelbase!GetLengthSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLengthSid(bank.Scratch<void*>(0U)), 0x8ULL, false, 0x0U, "GetLengthSid[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLengthSid(bank.SizedStruct<void*>(0U, 32U)), 0x8ULL, false, 0x0U, "GetLengthSid[calib_typed_sized32]");
    // kernelbase!GetLocaleInfoHelper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLocaleInfoHelper(bank.OutLen<std::uint32_t*>(0U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x3ECU, "GetLocaleInfoHelper[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLocaleInfoHelper(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), FromBits<std::uintptr_t>(kScratchBytes)), 0x0ULL, false, 0x3ECU, "GetLocaleInfoHelper[calib_scratch_cap_256]");
    // kernelbase!GetLogicalProcessorInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLogicalProcessorInformation(FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x7AU, "GetLogicalProcessorInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLogicalProcessorInformation(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetLogicalProcessorInformation[calib_null_zero]");
    // kernelbase!GetMachineTypeAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMachineTypeAttributes(FromBits<std::uint16_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "GetMachineTypeAttributes[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMachineTypeAttributes(FromBits<std::uint16_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(1U, 256U)), 0x0ULL, false, 0x0U, "GetMachineTypeAttributes[calib_typed_scratch]");
    // kernelbase!GetMemoryErrorHandlingCapabilities
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMemoryErrorHandlingCapabilities(bank.OutLen<std::uint32_t*>(0U, 0ULL)), 0x1ULL, false, 0x490U, "GetMemoryErrorHandlingCapabilities[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMemoryErrorHandlingCapabilities(bank.Scratch<std::uint32_t*>(0U)), 0x1ULL, false, 0x490U, "GetMemoryErrorHandlingCapabilities[calib_scratch_zero_len]");
    // kernelbase!GetMemoryNumaClosestInitiatorNode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMemoryNumaClosestInitiatorNode(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC00000BBULL, false, 0x0U, "GetMemoryNumaClosestInitiatorNode[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMemoryNumaClosestInitiatorNode(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0xC00000BBULL, false, 0x0U, "GetMemoryNumaClosestInitiatorNode[calib_scratch_zero_len]");
    // kernelbase!GetMemoryNumaPerformanceInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMemoryNumaPerformanceInformation(FromBits<std::uint32_t>(1ULL), FromBits<std::uint8_t>(1ULL), bank.Scratch<void**>(2U)), 0xC00000BBULL, false, 0x0U, "GetMemoryNumaPerformanceInformation[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMemoryNumaPerformanceInformation(FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL), bank.Scratch<void**>(2U)), 0xC00000BBULL, false, 0x0U, "GetMemoryNumaPerformanceInformation[calib_NullOrEmpty]");
    // kernelbase!GetModuleBaseNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleBaseNameA(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetModuleBaseNameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleBaseNameA(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetModuleBaseNameA[invalid_handle_scratch]");
    // kernelbase!GetModuleBaseNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleBaseNameW(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetModuleBaseNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleBaseNameW(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetModuleBaseNameW[invalid_handle_scratch]");
    // kernelbase!GetModuleFileNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleFileNameA(InvalidHandle<HMODULE>(), bank.OutLen<char*>(1U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetModuleFileNameA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleFileNameA(InvalidHandle<HMODULE>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetModuleFileNameA[calib_invalid_handle_zero]");
    // kernelbase!GetModuleFileNameExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleFileNameExA(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetModuleFileNameExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleFileNameExA(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetModuleFileNameExA[invalid_handle_scratch]");
    // kernelbase!GetModuleFileNameExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleFileNameExW(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetModuleFileNameExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleFileNameExW(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetModuleFileNameExW[invalid_handle_scratch]");
    // kernelbase!GetModuleHandleA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleHandleA(FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x7EU, "GetModuleHandleA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleHandleA(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x7EU, "GetModuleHandleA[invalid_handle_scratch]");
    // kernelbase!GetModuleHandleExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleHandleExA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<HMODULE*>(0ULL)), 0x0ULL, false, 0x57U, "GetModuleHandleExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleHandleExA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<HMODULE*>(2U)), 0x0ULL, false, 0x7EU, "GetModuleHandleExA[invalid_handle_scratch]");
    // kernelbase!GetModuleHandleExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleHandleExW(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<HMODULE*>(0ULL)), 0x0ULL, false, 0x57U, "GetModuleHandleExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleHandleExW(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<HMODULE*>(2U)), 0x0ULL, false, 0x7EU, "GetModuleHandleExW[invalid_handle_scratch]");
    // kernelbase!GetModuleInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleInformation(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetModuleInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleInformation(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetModuleInformation[invalid_handle_scratch]");
    // kernelbase!GetNamedPipeAttribute
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeAttribute(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::size_t*>(4U, 0ULL)), 0x0ULL, false, 0x6U, "GetNamedPipeAttribute[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeAttribute(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.SizedStruct<void*>(3U, 64U), bank.OutLen<std::size_t*>(4U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetNamedPipeAttribute[calib_inv_h_scratch]");
    // kernelbase!GetNamedPipeClientComputerNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeClientComputerNameW(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetNamedPipeClientComputerNameW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeClientComputerNameW(InvalidHandle<HANDLE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetNamedPipeClientComputerNameW[calib_invalid_handle_zero]");
}

TEST(Func_Cap3_KernelBase, Group_13)
{
    RaiiBank bank;
    // kernelbase!GetNativeSystemInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNativeSystemInfo(bank.SizedStruct<SYSTEM_INFO*>(0U, 256U)), 0x0ULL, false, 0x0U, "GetNativeSystemInfo[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNativeSystemInfo(bank.SizedStruct<SYSTEM_INFO*>(0U, 32U)), 0x0ULL, false, 0x0U, "GetNativeSystemInfo[calib_typed_sized32]");
    // kernelbase!GetNextFgPolicyRefreshInfoInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNextFgPolicyRefreshInfoInternal(bank.Scratch<const std::uint16_t*>(0U), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "GetNextFgPolicyRefreshInfoInternal[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNextFgPolicyRefreshInfoInternal(FromPtr<const std::uint16_t*>(kEmptyWide), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "GetNextFgPolicyRefreshInfoInternal[calib_empty_str]");
    // kernelbase!GetNumaHighestNodeNumber
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaHighestNodeNumber(bank.Scratch<std::uint32_t*>(0U)), 0x1ULL, false, 0x0U, "GetNumaHighestNodeNumber[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaHighestNodeNumber(bank.SizedStruct<std::uint32_t*>(0U, 32U)), 0x1ULL, false, 0x0U, "GetNumaHighestNodeNumber[calib_typed_sized32]");
    // kernelbase!GetNumaNodeProcessorMask2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaNodeProcessorMask2(FromBits<std::uint16_t>(1ULL), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL), bank.Scratch<std::uint16_t*>(3U)), 0x0ULL, false, 0x57U, "GetNumaNodeProcessorMask2[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaNodeProcessorMask2(FromBits<std::uint16_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL), bank.Scratch<std::uint16_t*>(3U)), 0x0ULL, false, 0x57U, "GetNumaNodeProcessorMask2[alt_flags_invalid]");
    // kernelbase!GetNumaNodeProcessorMaskEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaNodeProcessorMaskEx(FromBits<std::uint16_t>(1ULL), FromBits<GROUP_AFFINITY*>(0ULL)), 0x0ULL, false, 0x57U, "GetNumaNodeProcessorMaskEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaNodeProcessorMaskEx(FromBits<std::uint16_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<GROUP_AFFINITY*>(0ULL)), 0x0ULL, false, 0x57U, "GetNumaNodeProcessorMaskEx[alt_flags_invalid]");
    // kernelbase!GetNumaProximityNodeEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaProximityNodeEx(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint16_t*>(1U)), 0x0ULL, false, 0x490U, "GetNumaProximityNodeEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaProximityNodeEx(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint16_t*>(1U)), 0x0ULL, false, 0x490U, "GetNumaProximityNodeEx[alt_flags_invalid]");
    // kernelbase!GetOsManufacturingMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOsManufacturingMode(bank.OutLen<std::int32_t*>(0U, 0ULL)), 0x1ULL, false, 0x0U, "GetOsManufacturingMode[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOsManufacturingMode(FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetOsManufacturingMode[calib_null_zero]");
    // kernelbase!GetOsSafeBootMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOsSafeBootMode(bank.OutLen<std::uint32_t*>(0U, 0ULL)), 0x1ULL, false, 0x0U, "GetOsSafeBootMode[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOsSafeBootMode(bank.Scratch<std::uint32_t*>(0U)), 0x1ULL, false, 0x0U, "GetOsSafeBootMode[calib_scratch_zero_len]");
    // kernelbase!GetOverlappedResultEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOverlappedResultEx(InvalidHandle<HANDLE>(), bank.SizedStruct<OVERLAPPED*>(1U, 64U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetOverlappedResultEx[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOverlappedResultEx(InvalidHandle<HANDLE>(), bank.SizedStruct<OVERLAPPED*>(1U, 32U), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetOverlappedResultEx[calib_inv_h_sized32]");
    // kernelbase!GetPackageApplicationContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageApplicationContext(FromBits<void*>(0ULL), bank.Scratch<const void*>(1U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageApplicationContext[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageApplicationContext(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageApplicationContext[calib_null_zero]");
    // kernelbase!GetPackageApplicationIds
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageApplicationIds(bank.Scratch<void*>(0U), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<std::uint8_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x3D57ULL, false, 0x0U, "GetPackageApplicationIds[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageApplicationIds(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageApplicationIds[calib_null_zero]");
    // kernelbase!GetPackageApplicationProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageApplicationProperty(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x57ULL, false, 0x0U, "GetPackageApplicationProperty[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageApplicationProperty(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageApplicationProperty[calib_null_zero]");
    // kernelbase!GetPackageApplicationPropertyString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageApplicationPropertyString(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x57ULL, false, 0x0U, "GetPackageApplicationPropertyString[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageApplicationPropertyString(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageApplicationPropertyString[calib_null_zero]");
    // kernelbase!GetPackageApplicationResourcesContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageApplicationResourcesContext(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageApplicationResourcesContext[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageApplicationResourcesContext(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageApplicationResourcesContext[calib_NullOrEmpty]");
    // kernelbase!GetPackageContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageContext(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageContext[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageContext(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageContext[calib_scalar_neg42]");
    // kernelbase!GetPackageDependencyInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageDependencyInformation(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<wchar_t**>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t**>(0ULL), FromBits<void*>(0ULL), FromBits<FILETIME*>(0ULL)), 0x80070490ULL, false, 0x0U, "GetPackageDependencyInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageDependencyInformation(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U), bank.Scratch<wchar_t**>(2U), bank.Scratch<std::uint64_t*>(3U), FromBits<void*>(0ULL), bank.Scratch<void*>(5U), bank.Scratch<wchar_t**>(6U), bank.Scratch<void*>(7U), bank.Scratch<FILETIME*>(8U)), 0x80070490ULL, false, 0x0U, "GetPackageDependencyInformation[invalid_handle_scratch]");
    // kernelbase!GetPackageFamilyName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageFamilyName(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<wchar_t*>(0ULL)), 0x6ULL, false, 0x6U, "GetPackageFamilyName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageFamilyName(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0x6ULL, false, 0x6U, "GetPackageFamilyName[invalid_handle_scratch]");
    // kernelbase!GetPackageFamilyNameFromFilePath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageFamilyNameFromFilePath(bank.SizedStruct<const std::uint16_t*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(2U)), 0x80070002ULL, false, 0x0U, "GetPackageFamilyNameFromFilePath[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageFamilyNameFromFilePath(bank.Scratch<const std::uint16_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(2U)), 0x80070003ULL, false, 0x0U, "GetPackageFamilyNameFromFilePath[invalid_handle_scratch]");
    // kernelbase!GetPackageFamilyNameFromToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageFamilyNameFromToken(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0x6ULL, false, 0x0U, "GetPackageFamilyNameFromToken[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageFamilyNameFromToken(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageFamilyNameFromToken[calib_invalid_handle_zero]");
    // kernelbase!GetPackageFullName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageFullName(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<wchar_t*>(0ULL)), 0x6ULL, false, 0x6U, "GetPackageFullName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageFullName(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0x6ULL, false, 0x6U, "GetPackageFullName[invalid_handle_scratch]");
    // kernelbase!GetPackageFullNameFromToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageFullNameFromToken(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0x6ULL, false, 0x0U, "GetPackageFullNameFromToken[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageFullNameFromToken(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageFullNameFromToken[calib_invalid_handle_zero]");
    // kernelbase!GetPackageGlobalizationContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageGlobalizationContext(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageGlobalizationContext[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageGlobalizationContext(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageGlobalizationContext[calib_NullOrEmpty]");
    // kernelbase!GetPackageGlobalizationProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageGlobalizationProperty(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::int32_t*>(3U, 0ULL)), 0x57ULL, false, 0x0U, "GetPackageGlobalizationProperty[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageGlobalizationProperty(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageGlobalizationProperty[calib_null_zero]");
    // kernelbase!GetPackageId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageId(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<std::uint8_t*>(0ULL)), 0x6ULL, false, 0x6U, "GetPackageId[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageId(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<std::uint8_t*>(2U)), 0x6ULL, false, 0x6U, "GetPackageId[invalid_handle_scratch]");
    // kernelbase!GetPackageInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageInfo(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint8_t*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x57ULL, false, 0x0U, "GetPackageInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageInfo(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageInfo[calib_null_zero]");
}

TEST(Func_Cap3_KernelBase, Group_14)
{
    RaiiBank bank;
    // kernelbase!GetPackageInfo2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageInfo2(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageInfo2[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageInfo2(bank.SizedStruct<void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.Scratch<std::uint8_t*>(4U), bank.OutLen<std::uint32_t*>(5U, kScratchBytes)), 0x57ULL, false, 0x0U, "GetPackageInfo2[calib_typed_alpha_cap256]");
    // kernelbase!GetPackageInfo3
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageInfo3(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetPackageInfo3[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageInfo3(bank.SizedStruct<void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.Scratch<void*>(4U), bank.OutLen<std::uint32_t*>(5U, kScratchBytes)), 0x80070057ULL, false, 0x0U, "GetPackageInfo3[calib_typed_alpha_cap256]");
    // kernelbase!GetPackageNameAliasesByPackageFullName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageNameAliasesByPackageFullName(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint64_t*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x80070057ULL, false, 0x0U, "GetPackageNameAliasesByPackageFullName[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageNameAliasesByPackageFullName(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint64_t*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "GetPackageNameAliasesByPackageFullName[calib_empty_str]");
    // kernelbase!GetPackageOSMaxVersionTested
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageOSMaxVersionTested(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageOSMaxVersionTested[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageOSMaxVersionTested(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageOSMaxVersionTested[calib_NullOrEmpty]");
    // kernelbase!GetPackagePath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagePath(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<wchar_t*>(3U)), 0x57ULL, false, 0x0U, "GetPackagePath[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagePath(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackagePath[calib_null_zero]");
    // kernelbase!GetPackagePathByFullName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagePathByFullName(FromPtr<const wchar_t*>(kNonexistentWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0x57ULL, false, 0x0U, "GetPackagePathByFullName[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagePathByFullName(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackagePathByFullName[calib_null_zero]");
    // kernelbase!GetPackagePathByFullName2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagePathByFullName2(FromBits<const wchar_t*>(0ULL), bank.Scratch<std::uint32_t>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<wchar_t*>(3U)), 0x57ULL, false, 0x0U, "GetPackagePathByFullName2[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagePathByFullName2(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<wchar_t*>(3U)), 0xEAULL, false, 0x0U, "GetPackagePathByFullName2[calib_empty_str]");
    // kernelbase!GetPackagePathOnVolume
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagePathOnVolume(FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint16_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<std::uint8_t*>(3U)), 0x57ULL, false, 0x0U, "GetPackagePathOnVolume[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagePathOnVolume(FromBits<std::uint32_t>(0ULL), FromPtr<const std::uint16_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint8_t*>(3U)), 0x57ULL, false, 0x0U, "GetPackagePathOnVolume[calib_empty_str]");
    // kernelbase!GetPackageProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageProperty(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<char*>(3U)), 0x57ULL, false, 0x0U, "GetPackageProperty[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageProperty(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<char*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageProperty[calib_null_zero]");
    // kernelbase!GetPackagePropertyString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagePropertyString(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<char*>(3U)), 0x57ULL, false, 0x0U, "GetPackagePropertyString[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagePropertyString(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<char*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackagePropertyString[calib_null_zero]");
    // kernelbase!GetPackageResourcesContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageResourcesContext(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageResourcesContext[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageResourcesContext(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageResourcesContext[calib_NullOrEmpty]");
    // kernelbase!GetPackageResourcesProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageResourcesProperty(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x57ULL, false, 0x0U, "GetPackageResourcesProperty[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageResourcesProperty(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageResourcesProperty[calib_null_zero]");
    // kernelbase!GetPackageSecurityContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageSecurityContext(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageSecurityContext[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageSecurityContext(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageSecurityContext[calib_NullOrEmpty]");
    // kernelbase!GetPackageSecurityProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageSecurityProperty(bank.Scratch<std::uint16_t*>(0U), FromBits<std::int32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageSecurityProperty[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageSecurityProperty(FromBits<std::uint16_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageSecurityProperty[calib_null_zero]");
    // kernelbase!GetPackageStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageStatus(FromPtr<const wchar_t*>(kNonexistentWide), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x57ULL, false, 0x0U, "GetPackageStatus[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageStatus(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(1U)), 0x57ULL, false, 0x0U, "GetPackageStatus[calib_empty_str]");
    // kernelbase!GetPackageStatusForUser
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageStatusForUser(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageStatusForUser[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageStatusForUser(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageStatusForUser[calib_invalid_handle_zero]");
    // kernelbase!GetPackageStatusForUserSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageStatusForUserSid(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromPtr<const std::uint16_t*>(kEmptyWide)), 0x57ULL, false, 0x0U, "GetPackageStatusForUserSid[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageStatusForUserSid(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const std::uint16_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageStatusForUserSid[calib_null_zero]");
    // kernelbase!GetPackageTargetPlatformProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageTargetPlatformProperty(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageTargetPlatformProperty[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageTargetPlatformProperty(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageTargetPlatformProperty[calib_null_zero]");
    // kernelbase!GetPackageVolumeSisPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageVolumeSisPath(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<std::uint8_t*>(2U)), 0x490ULL, false, 0x0U, "GetPackageVolumeSisPath[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageVolumeSisPath(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageVolumeSisPath[calib_null_zero]");
    // kernelbase!GetPackagedDataForFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagedDataForFile(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<void**>(3U)), 0xC0070003ULL, false, 0x0U, "GetPackagedDataForFile[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagedDataForFile(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void**>(3U, 32U)), 0xC0070003ULL, false, 0x0U, "GetPackagedDataForFile[calib_typed_sized32]");
    // kernelbase!GetPackagesByPackageFamily
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagesByPackageFamily(FromPtr<const wchar_t*>(kNonexistentWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<wchar_t*>(4U)), 0x57ULL, false, 0x0U, "GetPackagesByPackageFamily[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagesByPackageFamily(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackagesByPackageFamily[calib_null_zero]");
    // kernelbase!GetPerformanceInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPerformanceInfo(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "GetPerformanceInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPerformanceInfo(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "GetPerformanceInfo[calib_scratch_zero_len]");
    // kernelbase!GetPersistedFileLocationW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPersistedFileLocationW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xEAULL, false, 0x0U, "GetPersistedFileLocationW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPersistedFileLocationW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xEAULL, false, 0x0U, "GetPersistedFileLocationW[calib_empty_str]");
    // kernelbase!GetPersistedRegistryLocationW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPersistedRegistryLocationW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xEAULL, false, 0x0U, "GetPersistedRegistryLocationW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPersistedRegistryLocationW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xEAULL, false, 0x0U, "GetPersistedRegistryLocationW[calib_empty_str]");
    // kernelbase!GetPersistedRegistryValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPersistedRegistryValueW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL)), 0x57ULL, false, 0x0U, "GetPersistedRegistryValueW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPersistedRegistryValueW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(7U)), 0x57ULL, false, 0x0U, "GetPersistedRegistryValueW[calib_empty_str]");
}

TEST(Func_Cap3_KernelBase, Group_15)
{
    RaiiBank bank;
    // kernelbase!GetPhysicallyInstalledSystemMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPhysicallyInstalledSystemMemory(FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetPhysicallyInstalledSystemMemory[null_zero]");
    // kernelbase!GetPreviousFgPolicyRefreshInfoInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPreviousFgPolicyRefreshInfoInternal(bank.Scratch<const std::uint16_t*>(0U), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "GetPreviousFgPolicyRefreshInfoInternal[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPreviousFgPolicyRefreshInfoInternal(FromPtr<const std::uint16_t*>(kEmptyWide), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "GetPreviousFgPolicyRefreshInfoInternal[calib_empty_str]");
    // kernelbase!GetPriorityClass
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPriorityClass(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "GetPriorityClass[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPriorityClass(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "GetPriorityClass[null_zero]");
    // kernelbase!GetPrivateObjectSecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPrivateObjectSecurity(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x7AU, "GetPrivateObjectSecurity[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPrivateObjectSecurity(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x1ULL, false, 0x0U, "GetPrivateObjectSecurity[calib_scratch_cap_256]");
    // kernelbase!GetProcAddress
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcAddress(bank.LiveModule<HMODULE>(), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x7FU, "GetProcAddress[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcAddress(InvalidHandle<HMODULE>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x7EU, "GetProcAddress[invalid_handle_scratch]");
    // kernelbase!GetProcAddressForCaller
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcAddressForCaller(bank.Scratch<void*>(0U), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x7EU, "GetProcAddressForCaller[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcAddressForCaller(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0xB6U, "GetProcAddressForCaller[calib_null_zero]");
    // kernelbase!GetProcessDefaultCpuSetMasks
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessDefaultCpuSetMasks(InvalidHandle<HANDLE>(), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessDefaultCpuSetMasks[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessDefaultCpuSetMasks(FromBits<HANDLE>(0ULL), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessDefaultCpuSetMasks[null_zero]");
    // kernelbase!GetProcessDefaultCpuSets
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessDefaultCpuSets(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "GetProcessDefaultCpuSets[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessDefaultCpuSets(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetProcessDefaultCpuSets[sized_scratch_buf]");
    // kernelbase!GetProcessGroupAffinity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessGroupAffinity(FromBits<HANDLE>(0ULL), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<std::uint16_t*>(2U)), 0x0ULL, false, 0x6U, "GetProcessGroupAffinity[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessGroupAffinity(InvalidHandle<HANDLE>(), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<std::uint16_t*>(2U)), 0x0ULL, false, 0x6U, "GetProcessGroupAffinity[invalid_handle_scratch]");
    // kernelbase!GetProcessHandleCount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessHandleCount(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetProcessHandleCount[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessHandleCount(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x6U, "GetProcessHandleCount[invalid_handle_scratch]");
    // kernelbase!GetProcessId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessId(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "GetProcessId[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessId(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessId[null_zero]");
    // kernelbase!GetProcessIdOfThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessIdOfThread(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessIdOfThread[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessIdOfThread(FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x6U, "GetProcessIdOfThread[arg0_one]");
    // kernelbase!GetProcessImageFileNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessImageFileNameA(InvalidHandle<HANDLE>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessImageFileNameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessImageFileNameA(InvalidHandle<HANDLE>(), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessImageFileNameA[invalid_handle_scratch]");
    // kernelbase!GetProcessImageFileNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessImageFileNameW(InvalidHandle<HANDLE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessImageFileNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessImageFileNameW(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessImageFileNameW[invalid_handle_scratch]");
    // kernelbase!GetProcessMemoryInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessMemoryInfo(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetProcessMemoryInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessMemoryInfo(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetProcessMemoryInfo[invalid_handle_scratch]");
    // kernelbase!GetProcessPriorityBoost
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessPriorityBoost(InvalidHandle<HANDLE>(), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessPriorityBoost[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessPriorityBoost(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "GetProcessPriorityBoost[invalid_handle_scratch]");
    // kernelbase!GetProcessTimes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessTimes(InvalidHandle<HANDLE>(), FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessTimes[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessTimes(InvalidHandle<HANDLE>(), bank.Scratch<FILETIME*>(1U), bank.Scratch<FILETIME*>(2U), bank.Scratch<FILETIME*>(3U), bank.Scratch<FILETIME*>(4U)), 0x0ULL, false, 0x6U, "GetProcessTimes[invalid_handle_scratch]");
    // kernelbase!GetProcessVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessVersion(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "GetProcessVersion[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessVersion(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "GetProcessVersion[alt_flags_invalid]");
    // kernelbase!GetProcessWorkingSetSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessWorkingSetSize(InvalidHandle<HANDLE>(), bank.OutLen<std::size_t*>(1U, kScratchBytes), bank.OutLen<std::size_t*>(2U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetProcessWorkingSetSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessWorkingSetSize(InvalidHandle<HANDLE>(), bank.OutLen<std::size_t*>(1U, 0ULL), bank.OutLen<std::size_t*>(2U, 0ULL)), 0x0ULL, false, 0x6U, "GetProcessWorkingSetSize[invalid_handle_scratch]");
    // kernelbase!GetProcessWorkingSetSizeEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessWorkingSetSizeEx(InvalidHandle<HANDLE>(), bank.OutLen<std::size_t*>(1U, 0ULL), bank.OutLen<std::size_t*>(2U, 0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessWorkingSetSizeEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessWorkingSetSizeEx(FromBits<HANDLE>(0ULL), FromBits<std::size_t*>(0ULL), FromBits<std::size_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessWorkingSetSizeEx[null_zero]");
    // kernelbase!GetProcessesUsingPackageDependency
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessesUsingPackageDependency(FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetProcessesUsingPackageDependency[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessesUsingPackageDependency(FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetProcessesUsingPackageDependency[calib_null_zero]");
    // kernelbase!GetProcessorSystemCycleTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessorSystemCycleTime(FromBits<std::uint16_t>(0ULL), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x7AU, "GetProcessorSystemCycleTime[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessorSystemCycleTime(FromBits<std::uint16_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetProcessorSystemCycleTime[calib_null_zero]");
    // kernelbase!GetProductInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProductInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "GetProductInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProductInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x0ULL, false, 0x0U, "GetProductInfo[calib_scratch_cap_256]");
    // kernelbase!GetProtocolAumid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProtocolAumid(bank.Scratch<std::uint16_t*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(3U)), 0x80070057ULL, false, 0x0U, "GetProtocolAumid[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProtocolAumid(FromBits<std::uint16_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetProtocolAumid[calib_null_zero]");
    // kernelbase!GetProtocolProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProtocolProperty(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<void*>(0ULL), bank.Scratch<const std::uint16_t*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(5U)), 0x80070057ULL, false, 0x0U, "GetProtocolProperty[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProtocolProperty(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), FromPtr<const std::uint16_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(5U)), 0x80070057ULL, false, 0x0U, "GetProtocolProperty[calib_empty_str]");
}

TEST(Func_Cap3_KernelBase, Group_16)
{
    RaiiBank bank;
    // kernelbase!GetPtrCalDataArray
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPtrCalDataArray(FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetPtrCalDataArray[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPtrCalDataArray(FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetPtrCalDataArray[calib_scalar_neg42]");
    // kernelbase!GetPublisherCacheFolder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPublisherCacheFolder(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetPublisherCacheFolder[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPublisherCacheFolder(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetPublisherCacheFolder[calib_scalar_neg42]");
    // kernelbase!GetPublisherRootFolder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPublisherRootFolder(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetPublisherRootFolder[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPublisherRootFolder(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetPublisherRootFolder[calib_scalar_one]");
    // kernelbase!GetRegistryValueWithFallbackW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRegistryValueWithFallbackW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<HKEY>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<void*>(7U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(9U, 0ULL)), 0x57ULL, false, 0x0U, "GetRegistryValueWithFallbackW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRegistryValueWithFallbackW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(6U), bank.Scratch<void*>(7U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(9U, 0ULL)), 0x57ULL, false, 0x0U, "GetRegistryValueWithFallbackW[calib_invalid_handle_scratch]");
    // kernelbase!GetResolvedPackageFullNameForPackageDependency
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetResolvedPackageFullNameForPackageDependency(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t**>(1U)), 0x0ULL, false, 0x0U, "GetResolvedPackageFullNameForPackageDependency[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetResolvedPackageFullNameForPackageDependency(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t**>(0ULL)), 0x80070057ULL, false, 0x0U, "GetResolvedPackageFullNameForPackageDependency[calib_null_zero]");
    // kernelbase!GetResolvedPackageFullNameForPackageDependency2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetResolvedPackageFullNameForPackageDependency2(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t**>(1U)), 0x80070490ULL, false, 0x0U, "GetResolvedPackageFullNameForPackageDependency2[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetResolvedPackageFullNameForPackageDependency2(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t**>(1U)), 0x80070490ULL, false, 0x0U, "GetResolvedPackageFullNameForPackageDependency2[calib_typed_alpha_cap256]");
    // kernelbase!GetRoamingLastObservedChangeTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRoamingLastObservedChangeTime(FromBits<std::uint16_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetRoamingLastObservedChangeTime[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRoamingLastObservedChangeTime(bank.Scratch<std::uint16_t*>(0U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetRoamingLastObservedChangeTime[calib_scratch_zero_len]");
    // kernelbase!GetSecureSystemAppDataFolder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecureSystemAppDataFolder(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetSecureSystemAppDataFolder[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecureSystemAppDataFolder(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetSecureSystemAppDataFolder[calib_scalar_neg42]");
    // kernelbase!GetSecurityDescriptorControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorControl(bank.Scratch<void*>(0U), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorControl[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorControl(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorControl[calib_scratch_zero_len]");
    // kernelbase!GetSecurityDescriptorDacl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorDacl(bank.Scratch<void*>(0U), bank.OutLen<std::int32_t*>(1U, 0ULL), FromBits<ACL**>(0ULL), bank.OutLen<std::int32_t*>(3U, 0ULL)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorDacl[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorDacl(bank.Scratch<void*>(0U), bank.Scratch<std::int32_t*>(1U), bank.Scratch<ACL**>(2U), bank.Scratch<std::int32_t*>(3U)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorDacl[calib_scratch_zero_len]");
    // kernelbase!GetSecurityDescriptorGroup
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorGroup(bank.Scratch<void*>(0U), FromBits<void*>(0ULL), bank.OutLen<std::int32_t*>(2U, 0ULL)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorGroup[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorGroup(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::int32_t*>(2U)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorGroup[calib_scratch_zero_len]");
    // kernelbase!GetSecurityDescriptorLength
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetSecurityDescriptorLength(bank.Scratch<void*>(0U)), { 0x28ULL, 0x14ULL }, "GetSecurityDescriptorLength[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetSecurityDescriptorLength(bank.SizedStruct<void*>(0U, 256U)), { 0x28ULL, 0x14ULL }, "GetSecurityDescriptorLength[calib_typed_scratch]");
    // kernelbase!GetSecurityDescriptorOwner
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorOwner(bank.Scratch<void*>(0U), FromBits<void*>(0ULL), bank.OutLen<std::int32_t*>(2U, 0ULL)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorOwner[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorOwner(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::int32_t*>(2U)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorOwner[calib_scratch_zero_len]");
    // kernelbase!GetSecurityDescriptorRMControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorRMControl(bank.Scratch<void*>(0U), bank.Scratch<std::uint8_t*>(1U)), 0xDULL, false, 0x0U, "GetSecurityDescriptorRMControl[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorRMControl(bank.SizedStruct<void*>(0U, 256U), bank.Scratch<std::uint8_t*>(1U)), 0xDULL, false, 0x0U, "GetSecurityDescriptorRMControl[calib_typed_scratch]");
    // kernelbase!GetSecurityDescriptorSacl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorSacl(bank.Scratch<void*>(0U), bank.OutLen<std::int32_t*>(1U, 0ULL), FromBits<ACL**>(0ULL), bank.OutLen<std::int32_t*>(3U, 0ULL)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorSacl[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSecurityDescriptorSacl(bank.Scratch<void*>(0U), bank.Scratch<std::int32_t*>(1U), bank.Scratch<ACL**>(2U), bank.Scratch<std::int32_t*>(3U)), 0x0ULL, false, 0x519U, "GetSecurityDescriptorSacl[calib_scratch_zero_len]");
    // kernelbase!GetSerializedAtomBytes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSerializedAtomBytes(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetSerializedAtomBytes[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSerializedAtomBytes(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetSerializedAtomBytes[calib_scalar_neg42]");
    // kernelbase!GetSharedLocalFolder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSharedLocalFolder(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetSharedLocalFolder[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSharedLocalFolder(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetSharedLocalFolder[calib_scalar_neg42]");
    // kernelbase!GetSidIdentifierAuthority
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSidIdentifierAuthority(FromBits<void*>(1ULL)), 0x3ULL, false, 0x0U, "GetSidIdentifierAuthority[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSidIdentifierAuthority(FromBits<void*>(0ULL)), 0x2ULL, false, 0x0U, "GetSidIdentifierAuthority[calib_null_zero]");
    // kernelbase!GetSidLengthRequired
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSidLengthRequired(FromBits<std::uint8_t>(0ULL)), 0x8ULL, false, 0x0U, "GetSidLengthRequired[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSidLengthRequired(FromBits<std::uint8_t>(kScratchBytes)), 0x8ULL, false, 0x0U, "GetSidLengthRequired[calib_typed_alpha_cap256]");
    // kernelbase!GetSidSubAuthorityCount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSidSubAuthorityCount(FromBits<void*>(1ULL)), 0x2ULL, false, 0x0U, "GetSidSubAuthorityCount[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSidSubAuthorityCount(FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "GetSidSubAuthorityCount[calib_null_zero]");
    // kernelbase!GetStagedPackageOrigin
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStagedPackageOrigin(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "GetStagedPackageOrigin[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStagedPackageOrigin(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U)), 0xEAULL, false, 0x0U, "GetStagedPackageOrigin[calib_empty_str]");
    // kernelbase!GetStagedPackagePathByFullName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStagedPackagePathByFullName(FromPtr<const wchar_t*>(kNonexistentWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0x57ULL, false, 0x0U, "GetStagedPackagePathByFullName[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStagedPackagePathByFullName(FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0xEAULL, false, 0x0U, "GetStagedPackagePathByFullName[calib_empty_str]");
    // kernelbase!GetStagedPackagePathByFullName2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStagedPackagePathByFullName2(bank.Scratch<const wchar_t*>(0U), bank.Scratch<std::uint32_t>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromPtr<wchar_t*>(kEmptyAnsi)), 0xEAULL, false, 0x0U, "GetStagedPackagePathByFullName2[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStagedPackagePathByFullName2(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<wchar_t*>(3U)), 0xEAULL, false, 0x0U, "GetStagedPackagePathByFullName2[calib_empty_str]");
    // kernelbase!GetStateContainerDepth
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStateContainerDepth(bank.Scratch<std::uint16_t*>(0U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetStateContainerDepth[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStateContainerDepth(FromBits<std::uint16_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetStateContainerDepth[calib_null_zero]");
    // kernelbase!GetStateFolder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStateFolder(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetStateFolder[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStateFolder(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x57U, "GetStateFolder[calib_scratch_cap_256]");
}

TEST(Func_Cap3_KernelBase, Group_17)
{
    RaiiBank bank;
    // kernelbase!GetStateRootFolder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStateRootFolder(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetStateRootFolder[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStateRootFolder(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetStateRootFolder[calib_scalar_neg42]");
    // kernelbase!GetStateRootFolderBase
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStateRootFolderBase(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetStateRootFolderBase[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStateRootFolderBase(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetStateRootFolderBase[calib_scalar_neg42]");
    // kernelbase!GetStateSettingsFolder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStateSettingsFolder(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetStateSettingsFolder[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStateSettingsFolder(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetStateSettingsFolder[calib_scalar_neg42]");
    // kernelbase!GetStateVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStateVersion(FromBits<void**>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.OutLen<std::int32_t*>(2U, 0ULL)), 0x0ULL, false, 0x6U, "GetStateVersion[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStateVersion(FromBits<void**>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetStateVersion[calib_null_zero]");
    // kernelbase!GetStdHandle
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetStdHandle(InvalidHandle<std::uint32_t>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "GetStdHandle[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetStdHandle(FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "GetStdHandle[null_zero]");
    // kernelbase!GetStringTableEntry
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStringTableEntry(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(0ULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "GetStringTableEntry[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStringTableEntry(FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x10ULL, false, 0x0U, "GetStringTableEntry[calib_scratch_cap_256]");
    // kernelbase!GetSystemAppDataFolder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemAppDataFolder(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetSystemAppDataFolder[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemAppDataFolder(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetSystemAppDataFolder[calib_scalar_neg42]");
    // kernelbase!GetSystemAppDataKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemAppDataKey(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetSystemAppDataKey[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemAppDataKey(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetSystemAppDataKey[calib_scalar_neg42]");
    // kernelbase!GetSystemCpuSetInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemCpuSetInformation(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetSystemCpuSetInformation[size_query_zero_buf]");
    // kernelbase!GetSystemFileCacheSize
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetSystemFileCacheSize(bank.OutLen<std::size_t*>(0U, kScratchBytes), bank.OutLen<std::size_t*>(1U, kScratchBytes), bank.Scratch<std::uint32_t*>(2U)), { 0x1ULL, 0x0ULL }, "GetSystemFileCacheSize[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetSystemFileCacheSize(bank.OutLen<std::size_t*>(0U, 0ULL), bank.OutLen<std::size_t*>(1U, 0ULL), bank.Scratch<std::uint32_t*>(2U)), { 0x1ULL, 0x0ULL }, "GetSystemFileCacheSize[calib_scratch_zero_len]");
    // kernelbase!GetSystemFirmwareTable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemFirmwareTable(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x1U, "GetSystemFirmwareTable[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemFirmwareTable(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x1U, "GetSystemFirmwareTable[calib_scratch_cap_256]");
    // kernelbase!GetSystemLeapSecondInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemLeapSecondInformation(bank.OutLen<std::int32_t*>(0U, 0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x1ULL, false, 0x0U, "GetSystemLeapSecondInformation[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemLeapSecondInformation(bank.Scratch<std::int32_t*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x1ULL, false, 0x0U, "GetSystemLeapSecondInformation[calib_scratch_zero_len]");
    // kernelbase!GetSystemMetadataPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemMetadataPath(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetSystemMetadataPath[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemMetadataPath(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x7AULL, false, 0x0U, "GetSystemMetadataPath[calib_typed_scratch]");
    // kernelbase!GetSystemMetadataPathForPackage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemMetadataPathForPackage(bank.Scratch<std::uint16_t*>(0U), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x57ULL, false, 0x0U, "GetSystemMetadataPathForPackage[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemMetadataPathForPackage(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetSystemMetadataPathForPackage[calib_null_zero]");
    // kernelbase!GetSystemMetadataPathForPackageFamily
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemMetadataPathForPackageFamily(bank.Scratch<void*>(0U), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetSystemMetadataPathForPackageFamily[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemMetadataPathForPackageFamily(FromBits<void*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetSystemMetadataPathForPackageFamily[calib_null_zero]");
    // kernelbase!GetSystemStateRootFolder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemStateRootFolder(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x80004001U, "GetSystemStateRootFolder[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemStateRootFolder(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x80004001U, "GetSystemStateRootFolder[calib_scalar_neg42]");
    // kernelbase!GetSystemTimes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemTimes(bank.Scratch<FILETIME*>(0U), bank.Scratch<FILETIME*>(1U), bank.Scratch<FILETIME*>(2U)), 0x1ULL, false, 0x0U, "GetSystemTimes[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemTimes(FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL)), 0x1ULL, false, 0x0U, "GetSystemTimes[null_zero]");
    // kernelbase!GetTargetPlatformContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTargetPlatformContext(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetTargetPlatformContext[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTargetPlatformContext(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetTargetPlatformContext[calib_NullOrEmpty]");
    // kernelbase!GetThreadContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadContext(InvalidHandle<HANDLE>(), bank.Scratch<CONTEXT*>(1U)), 0x0ULL, false, 0x6U, "GetThreadContext[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadContext(InvalidHandle<HANDLE>(), FromBits<CONTEXT*>(0ULL)), 0x0ULL, false, 0x6U, "GetThreadContext[calib_invalid_handle_zero]");
    // kernelbase!GetThreadDescription
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadDescription(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t**>(1U)), 0xD0000008ULL, false, 0x0U, "GetThreadDescription[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadDescription(InvalidHandle<HANDLE>(), bank.OutLen<wchar_t**>(1U, kScratchBytes)), 0xD0000008ULL, false, 0x0U, "GetThreadDescription[calib_inv_h_scratch]");
    // kernelbase!GetThreadErrorMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadErrorMode(), 0x0ULL, false, 0x0U, "GetThreadErrorMode[zero_arg_idempotent]");
    // kernelbase!GetThreadGroupAffinity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadGroupAffinity(InvalidHandle<HANDLE>(), bank.Scratch<GROUP_AFFINITY*>(1U)), 0x0ULL, false, 0x6U, "GetThreadGroupAffinity[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadGroupAffinity(InvalidHandle<HANDLE>(), FromBits<GROUP_AFFINITY*>(0ULL)), 0x0ULL, false, 0x0U, "GetThreadGroupAffinity[calib_invalid_handle_zero]");
    // kernelbase!GetThreadIOPendingFlag
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadIOPendingFlag(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "GetThreadIOPendingFlag[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadIOPendingFlag(InvalidHandle<HANDLE>(), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetThreadIOPendingFlag[calib_invalid_handle_zero]");
    // kernelbase!GetThreadId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadId(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "GetThreadId[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadId(FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x6U, "GetThreadId[arg0_one]");
    // kernelbase!GetThreadIdealProcessorEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadIdealProcessorEx(FromBits<HANDLE>(0ULL), FromBits<PROCESSOR_NUMBER*>(1ULL)), 0x0ULL, false, 0x3E6U, "GetThreadIdealProcessorEx[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadIdealProcessorEx(InvalidHandle<HANDLE>(), FromBits<PROCESSOR_NUMBER*>(0ULL)), 0x0ULL, false, 0x6U, "GetThreadIdealProcessorEx[invalid_handle_scratch]");
}

TEST(Func_Cap3_KernelBase, Group_18)
{
    RaiiBank bank;
    // kernelbase!GetThreadPriority
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadPriority(FromBits<HANDLE>(1ULL)), 0x7FFFFFFFULL, false, 0x6U, "GetThreadPriority[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadPriority(InvalidHandle<HANDLE>()), 0x7FFFFFFFULL, false, 0x6U, "GetThreadPriority[calib_invalid_handle_zero]");
    // kernelbase!GetThreadPriorityBoost
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadPriorityBoost(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "GetThreadPriorityBoost[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadPriorityBoost(InvalidHandle<HANDLE>(), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetThreadPriorityBoost[calib_invalid_handle_zero]");
    // kernelbase!GetThreadSelectedCpuSetMasks
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadSelectedCpuSetMasks(InvalidHandle<HANDLE>(), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetThreadSelectedCpuSetMasks[calib_invalid_handle_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadSelectedCpuSetMasks(FromBits<HANDLE>(0ULL), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetThreadSelectedCpuSetMasks[calib_null_zero]");
    // kernelbase!GetThreadSelectedCpuSets
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadSelectedCpuSets(InvalidHandle<HANDLE>(), bank.SizedStruct<std::uint32_t*>(1U, 64U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetThreadSelectedCpuSets[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadSelectedCpuSets(InvalidHandle<HANDLE>(), bank.SizedStruct<std::uint32_t*>(1U, 32U), FromBits<std::uint32_t>(16ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "GetThreadSelectedCpuSets[calib_inv_h_sized32]");
    // kernelbase!GetThreadTimes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadTimes(InvalidHandle<HANDLE>(), bank.SizedStruct<FILETIME*>(1U, 256U), bank.SizedStruct<FILETIME*>(2U, 256U), bank.SizedStruct<FILETIME*>(3U, 256U), bank.SizedStruct<FILETIME*>(4U, 256U)), 0x0ULL, false, 0x6U, "GetThreadTimes[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadTimes(InvalidHandle<HANDLE>(), bank.Scratch<FILETIME*>(1U), bank.Scratch<FILETIME*>(2U), bank.Scratch<FILETIME*>(3U), bank.Scratch<FILETIME*>(4U)), 0x0ULL, false, 0x6U, "GetThreadTimes[calib_invalid_handle_scratch]");
    // kernelbase!GetTraceEnableFlags
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTraceEnableFlags(FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x6U, "GetTraceEnableFlags[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTraceEnableFlags(FromBits<std::uint64_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x6U, "GetTraceEnableFlags[calib_scalar_neg42]");
    // kernelbase!GetTraceEnableLevel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTraceEnableLevel(FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x6U, "GetTraceEnableLevel[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTraceEnableLevel(FromBits<std::uint64_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x6U, "GetTraceEnableLevel[calib_scalar_neg42]");
    // kernelbase!GetTraceLoggerHandle
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetTraceLoggerHandle(bank.Scratch<void*>(0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "GetTraceLoggerHandle[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetTraceLoggerHandle(FromBits<void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "GetTraceLoggerHandle[calib_null_zero]");
    // kernelbase!GetUserInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserInfo(FromBits<void*>(0ULL), FromBits<HANDLE>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetUserInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserInfo(FromBits<void*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetUserInfo[calib_null_zero]");
    // kernelbase!GetUserInfoWord
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserInfoWord(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::int16_t*>(2U, 64U)), 0x0ULL, false, 0x0U, "GetUserInfoWord[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserInfoWord(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::int16_t*>(2U, 32U)), 0x0ULL, false, 0x0U, "GetUserInfoWord[calib_inv_h_sized32]");
    // kernelbase!GetUserOverrideString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserOverrideString(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), FromBits<HANDLE>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetUserOverrideString[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserOverrideString(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(3U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetUserOverrideString[calib_invalid_handle_scratch]");
    // kernelbase!GetUserOverrideWord
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserOverrideWord(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::int16_t*>(3U, 64U)), 0x0ULL, false, 0x0U, "GetUserOverrideWord[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserOverrideWord(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::int16_t*>(3U, 32U)), 0x0ULL, false, 0x0U, "GetUserOverrideWord[calib_inv_h_sized32]");
    // kernelbase!GetVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetVersion(), 0x23F00206ULL, false, 0x0U, "GetVersion[calib_zero_arg]");
    // kernelbase!GetVersionExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetVersionExA(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x7AU, "GetVersionExA[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetVersionExA(bank.SizedStruct<void*>(0U, 256U)), 0x0ULL, false, 0x7AU, "GetVersionExA[calib_typed_scratch]");
    // kernelbase!GetVersionExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetVersionExW(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x7AU, "GetVersionExW[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetVersionExW(bank.SizedStruct<void*>(0U, 256U)), 0x0ULL, false, 0x7AU, "GetVersionExW[calib_typed_scratch]");
    // kernelbase!GetWindowsAccountDomainSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowsAccountDomainSid(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x539U, "GetWindowsAccountDomainSid[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowsAccountDomainSid(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x539U, "GetWindowsAccountDomainSid[calib_null_zero]");
    // kernelbase!GetWriteWatch
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWriteWatch(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x3E6U, "GetWriteWatch[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWriteWatch(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::size_t>(kScratchBytes), bank.Scratch<void*>(3U), bank.OutLen<std::uintptr_t*>(4U, kScratchBytes), bank.Scratch<std::uint32_t*>(5U)), 0xFFFFFFFFULL, false, 0x57U, "GetWriteWatch[calib_scratch_cap_256]");
    // kernelbase!GetWsChanges
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWsChanges(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetWsChanges[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWsChanges(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetWsChanges[invalid_handle_scratch]");
    // kernelbase!GetWsChangesEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWsChangesEx(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x6U, "GetWsChangesEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWsChangesEx(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetWsChangesEx[sized_scratch_buf]");
    // kernelbase!GetXStateFeaturesMask
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetXStateFeaturesMask(bank.Scratch<CONTEXT*>(0U), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x32U, "GetXStateFeaturesMask[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetXStateFeaturesMask(bank.Scratch<CONTEXT*>(0U), bank.Scratch<std::uint64_t*>(1U)), 0x0ULL, false, 0x32U, "GetXStateFeaturesMask[calib_scratch_zero_len]");
    // kernelbase!GlobalFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGlobalFree(FromBits<HGLOBAL>(0ULL)), 0x0ULL, false, 0x0U, "GlobalFree[null_zero]");
    // kernelbase!GlobalHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGlobalHandle(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x6U, "GlobalHandle[calib_null_zero]");
    // kernelbase!GlobalLock
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGlobalLock(FromBits<HGLOBAL>(0ULL)), 0x0ULL, false, 0x0U, "GlobalLock[null_zero]");
    // kernelbase!GlobalMemoryStatusEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGlobalMemoryStatusEx(bank.Scratch<MEMORYSTATUSEX*>(0U)), 0x0ULL, false, 0x57U, "GlobalMemoryStatusEx[invalid_handle_scratch]");
    // kernelbase!GuardCheckLongJumpTarget
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGuardCheckLongJumpTarget(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "GuardCheckLongJumpTarget[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGuardCheckLongJumpTarget(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "GuardCheckLongJumpTarget[invalid_handle_scratch]");
}

TEST(Func_Cap3_KernelBase, Group_19)
{
    RaiiBank bank;
    // kernelbase!HashData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHashData(bank.Scratch<std::uint8_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "HashData[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHashData(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "HashData[calib_null_zero]");
    // kernelbase!HeapDestroy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeapDestroy(FromBits<HANDLE>(0ULL)), 0x1ULL, false, 0x0U, "HeapDestroy[null_zero]");
    // kernelbase!HeapQueryInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeapQueryInformation(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::size_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "HeapQueryInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeapQueryInformation(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(4U, 0ULL)), 0x0ULL, false, 0x3E6U, "HeapQueryInformation[calib_invalid_handle_scratch]");
    // kernelbase!HeapSetInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeapSetInformation(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x7AU, "HeapSetInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeapSetInformation(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x7AU, "HeapSetInformation[calib_invalid_handle_zero]");
    // kernelbase!HeapSummary
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeapSummary(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 64U)), 0x0ULL, false, 0x57U, "HeapSummary[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeapSummary(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x57U, "HeapSummary[calib_inv_h_sized32]");
    // kernelbase!IdnToAscii
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIdnToAscii(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x7BU, "IdnToAscii[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIdnToAscii(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(kScratchBytes), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x7BU, "IdnToAscii[calib_typed_alpha_cap256]");
    // kernelbase!IdnToNameprepUnicode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIdnToNameprepUnicode(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x7BU, "IdnToNameprepUnicode[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIdnToNameprepUnicode(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(kScratchBytes), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x7BU, "IdnToNameprepUnicode[calib_typed_alpha_cap256]");
    // kernelbase!IdnToUnicode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIdnToUnicode(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x7BU, "IdnToUnicode[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIdnToUnicode(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(kScratchBytes), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x7BU, "IdnToUnicode[calib_typed_alpha_cap256]");
    // kernelbase!ImpersonateNamedPipeClient
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImpersonateNamedPipeClient(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "ImpersonateNamedPipeClient[null_zero]");
    // kernelbase!InitializeAcl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeAcl(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "InitializeAcl[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeAcl(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "InitializeAcl[invalid_handle_scratch]");
    // kernelbase!InitializeConditionVariable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeConditionVariable(bank.Scratch<CONDITION_VARIABLE*>(0U)), 0x0ULL, false, 0x0U, "InitializeConditionVariable[invalid_handle_scratch]");
    // kernelbase!InitializeContext2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeContext2(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x57U, "InitializeContext2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeContext2(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x57U, "InitializeContext2[invalid_handle_scratch]");
    // kernelbase!InitializeProcessForWsWatch
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeProcessForWsWatch(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "InitializeProcessForWsWatch[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeProcessForWsWatch(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "InitializeProcessForWsWatch[null_zero]");
    // kernelbase!InitializeSListHead
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeSListHead(bank.Scratch<SLIST_HEADER*>(0U)), 0x0ULL, false, 0x0U, "InitializeSListHead[invalid_handle_scratch]");
    // kernelbase!InitializeSecurityDescriptor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeSecurityDescriptor(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "InitializeSecurityDescriptor[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeSecurityDescriptor(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x519U, "InitializeSecurityDescriptor[invalid_handle_scratch]");
    // kernelbase!InitializeSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeSid(bank.Scratch<void*>(0U), bank.Scratch<SID_IDENTIFIER_AUTHORITY*>(1U), FromBits<std::uint8_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "InitializeSid[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeSid(bank.Scratch<void*>(0U), bank.Scratch<SID_IDENTIFIER_AUTHORITY*>(1U), FromBits<std::uint8_t>(16ULL)), 0x0ULL, false, 0x57U, "InitializeSid[opt_null_out]");
    // kernelbase!InitializeSynchronizationBarrier
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeSynchronizationBarrier(bank.Scratch<SYNCHRONIZATION_BARRIER*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "InitializeSynchronizationBarrier[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeSynchronizationBarrier(bank.Scratch<SYNCHRONIZATION_BARRIER*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "InitializeSynchronizationBarrier[invalid_handle_scratch]");
    // kernelbase!InstallELAMCertificateInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInstallELAMCertificateInfo(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "InstallELAMCertificateInfo[null_zero]");
    // kernelbase!InterlockedFlushSList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInterlockedFlushSList(bank.Scratch<SLIST_HEADER*>(0U)), 0x0ULL, false, 0x0U, "InterlockedFlushSList[calib_scratch_zero_len]");
    // kernelbase!InterlockedPopEntrySList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInterlockedPopEntrySList(bank.Scratch<SLIST_HEADER*>(0U)), 0x0ULL, false, 0x0U, "InterlockedPopEntrySList[calib_scratch_zero_len]");
    // kernelbase!InterlockedPushListSListEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInterlockedPushListSListEx(bank.Scratch<SLIST_HEADER*>(0U), bank.Scratch<SLIST_ENTRY*>(1U), bank.Scratch<SLIST_ENTRY*>(2U), FromBits<std::uint32_t>(16ULL)), 0x0ULL, false, 0x0U, "InterlockedPushListSListEx[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInterlockedPushListSListEx(bank.Scratch<SLIST_HEADER*>(0U), bank.Scratch<SLIST_ENTRY*>(1U), bank.Scratch<SLIST_ENTRY*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "InterlockedPushListSListEx[calib_scratch_cap_256]");
    // kernelbase!Internal_EnumCalendarInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumCalendarInfo(FromBits<void*>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "Internal_EnumCalendarInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumCalendarInfo(FromBits<void*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "Internal_EnumCalendarInfo[null_zero]");
    // kernelbase!Internal_EnumDateFormats
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumDateFormats(FromBits<void*>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "Internal_EnumDateFormats[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumDateFormats(bank.Scratch<void*>(0U), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x3ECU, "Internal_EnumDateFormats[alt_flags_invalid]");
    // kernelbase!Internal_EnumLanguageGroupLocales
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumLanguageGroupLocales(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "Internal_EnumLanguageGroupLocales[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumLanguageGroupLocales(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "Internal_EnumLanguageGroupLocales[invalid_handle_scratch]");
    // kernelbase!Internal_EnumSystemCodePages
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumSystemCodePages(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "Internal_EnumSystemCodePages[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumSystemCodePages(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "Internal_EnumSystemCodePages[alt_flags_invalid]");
}

TEST(Func_Cap3_KernelBase, Group_20)
{
    RaiiBank bank;
    // kernelbase!Internal_EnumSystemLanguageGroups
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumSystemLanguageGroups(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "Internal_EnumSystemLanguageGroups[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumSystemLanguageGroups(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "Internal_EnumSystemLanguageGroups[invalid_handle_scratch]");
    // kernelbase!Internal_EnumSystemLocales
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumSystemLocales(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::intptr_t>(1ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x57U, "Internal_EnumSystemLocales[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumSystemLocales(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::intptr_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x57U, "Internal_EnumSystemLocales[invalid_handle_scratch]");
    // kernelbase!Internal_EnumTimeFormats
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumTimeFormats(FromBits<void*>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x57U, "Internal_EnumTimeFormats[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumTimeFormats(FromBits<void*>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "Internal_EnumTimeFormats[invalid_handle_scratch]");
    // kernelbase!Internal_EnumUILanguages
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumUILanguages(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "Internal_EnumUILanguages[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternal_EnumUILanguages(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "Internal_EnumUILanguages[invalid_handle_scratch]");
    // kernelbase!InternetTimeFromSystemTimeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternetTimeFromSystemTimeA(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "InternetTimeFromSystemTimeA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternetTimeFromSystemTimeA(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "InternetTimeFromSystemTimeA[invalid_handle_scratch]");
    // kernelbase!InternetTimeFromSystemTimeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternetTimeFromSystemTimeW(bank.SizedStruct<const SYSTEMTIME*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "InternetTimeFromSystemTimeW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternetTimeFromSystemTimeW(bank.Scratch<const SYSTEMTIME*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "InternetTimeFromSystemTimeW[invalid_handle_scratch]");
    // kernelbase!InvalidateAppModelVersionCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInvalidateAppModelVersionCache(), 0x0ULL, false, 0x0U, "InvalidateAppModelVersionCache[zero_arg_idempotent]");
    // kernelbase!IsDeveloperModeEnabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsDeveloperModeEnabled(FromBits<std::int32_t*>(0ULL)), 0x80004003ULL, false, 0x0U, "IsDeveloperModeEnabled[calib_null_zero]");
    // kernelbase!IsDeveloperModePolicyApplied
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsDeveloperModePolicyApplied(bank.OutLen<std::uint32_t*>(0U, 0ULL)), 0x0ULL, false, 0x0U, "IsDeveloperModePolicyApplied[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsDeveloperModePolicyApplied(bank.Scratch<std::uint32_t*>(0U)), 0x0ULL, false, 0x0U, "IsDeveloperModePolicyApplied[calib_scratch_zero_len]");
    // kernelbase!IsEnclaveTypeSupported
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsEnclaveTypeSupported(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "IsEnclaveTypeSupported[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsEnclaveTypeSupported(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "IsEnclaveTypeSupported[alt_flags_invalid]");
    // kernelbase!IsInternetESCEnabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsInternetESCEnabled(), 0x0ULL, false, 0x0U, "IsInternetESCEnabled[zero_arg_idempotent]");
    // kernelbase!IsIoRingOpSupported
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsIoRingOpSupported(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "IsIoRingOpSupported[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsIoRingOpSupported(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "IsIoRingOpSupported[calib_NullOrEmpty]");
    // kernelbase!IsMrtResourceRedirectionEnabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsMrtResourceRedirectionEnabled(FromPtr<const std::uint16_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(1U)), 0x800700EAULL, false, 0x0U, "IsMrtResourceRedirectionEnabled[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsMrtResourceRedirectionEnabled(FromBits<const std::uint16_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x800700EAULL, false, 0x0U, "IsMrtResourceRedirectionEnabled[calib_null_zero]");
    // kernelbase!IsOnDemandRegistrationSupportedForExtensionCategory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsOnDemandRegistrationSupportedForExtensionCategory(FromBits<std::uint16_t*>(1ULL), FromBits<std::uint8_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "IsOnDemandRegistrationSupportedForExtensionCategory[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsOnDemandRegistrationSupportedForExtensionCategory(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "IsOnDemandRegistrationSupportedForExtensionCategory[calib_NullOrEmpty]");
    // kernelbase!IsProcessCritical
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsProcessCritical(InvalidHandle<HANDLE>(), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "IsProcessCritical[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsProcessCritical(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "IsProcessCritical[invalid_handle_scratch]");
    // kernelbase!IsProcessInJob
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsProcessInJob(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "IsProcessInJob[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsProcessInJob(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(2U)), 0x0ULL, false, 0x6U, "IsProcessInJob[invalid_handle_scratch]");
    // kernelbase!IsProcessorFeaturePresent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsProcessorFeaturePresent(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "IsProcessorFeaturePresent[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsProcessorFeaturePresent(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "IsProcessorFeaturePresent[alt_flags_invalid]");
    // kernelbase!IsSideloadingEnabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsSideloadingEnabled(FromBits<std::uint32_t*>(0ULL)), 0x80004003ULL, false, 0x0U, "IsSideloadingEnabled[calib_null_zero]");
    // kernelbase!IsSideloadingPolicyApplied
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsSideloadingPolicyApplied(bank.OutLen<std::uint32_t*>(0U, 0ULL)), 0x0ULL, false, 0x0U, "IsSideloadingPolicyApplied[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsSideloadingPolicyApplied(bank.Scratch<std::uint32_t*>(0U)), 0x0ULL, false, 0x0U, "IsSideloadingPolicyApplied[calib_scratch_zero_len]");
    // kernelbase!IsSyncForegroundPolicyRefresh
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsSyncForegroundPolicyRefresh(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.Scratch<const std::uint16_t*>(2U)), 0x1ULL, false, 0x0U, "IsSyncForegroundPolicyRefresh[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsSyncForegroundPolicyRefresh(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<const std::uint16_t*>(2U)), 0x1ULL, false, 0x0U, "IsSyncForegroundPolicyRefresh[calib_typed_scratch]");
    // kernelbase!IsThreadAFiber
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsThreadAFiber(), 0x0ULL, false, 0x0U, "IsThreadAFiber[zero_arg_idempotent]");
    // kernelbase!IsTokenRestricted
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsTokenRestricted(FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x6U, "IsTokenRestricted[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsTokenRestricted(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "IsTokenRestricted[calib_InvalidHandle]");
    // kernelbase!IsUserCetAvailableInEnvironment
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeIsUserCetAvailableInEnvironment(FromBits<std::uint32_t>(0ULL)), { 0x1ULL, 0x0ULL }, "IsUserCetAvailableInEnvironment[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsUserCetAvailableInEnvironment(FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "IsUserCetAvailableInEnvironment[calib_scalar_neg42]");
    // kernelbase!IsValidRelativeSecurityDescriptor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidRelativeSecurityDescriptor(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x53AU, "IsValidRelativeSecurityDescriptor[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidRelativeSecurityDescriptor(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x53AU, "IsValidRelativeSecurityDescriptor[calib_null_zero]");
    // kernelbase!IsWellKnownSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWellKnownSid(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "IsWellKnownSid[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWellKnownSid(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "IsWellKnownSid[calib_NullOrEmpty]");
}

TEST(Func_Cap3_KernelBase, Group_21)
{
    RaiiBank bank;
    // kernelbase!IsWow64GuestMachineSupported
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWow64GuestMachineSupported(FromBits<std::uint16_t>(0ULL), bank.OutLen<std::int32_t*>(1U, 0ULL)), 0x0ULL, false, 0x0U, "IsWow64GuestMachineSupported[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWow64GuestMachineSupported(FromBits<std::uint16_t>(0ULL), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x0U, "IsWow64GuestMachineSupported[calib_scratch_zero_len]");
    // kernelbase!IsWow64Process
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWow64Process(InvalidHandle<HANDLE>(), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "IsWow64Process[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWow64Process(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "IsWow64Process[invalid_handle_scratch]");
    // kernelbase!IsWow64Process2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWow64Process2(InvalidHandle<HANDLE>(), FromBits<std::uint16_t*>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "IsWow64Process2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWow64Process2(InvalidHandle<HANDLE>(), FromBits<std::uint16_t*>(0ULL), bank.Scratch<std::uint16_t*>(2U)), 0x0ULL, false, 0x6U, "IsWow64Process2[invalid_handle_scratch]");
    // kernelbase!K32EmptyWorkingSet
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EmptyWorkingSet(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "K32EmptyWorkingSet[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EmptyWorkingSet(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "K32EmptyWorkingSet[null_zero]");
    // kernelbase!K32EnumDeviceDrivers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EnumDeviceDrivers(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(2U, kScratchBytes)), 0x1ULL, false, 0x0U, "K32EnumDeviceDrivers[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EnumDeviceDrivers(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(16ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x1ULL, false, 0x0U, "K32EnumDeviceDrivers[calib_typed_scratch]");
    // kernelbase!K32EnumProcessModules
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EnumProcessModules(InvalidHandle<HANDLE>(), FromBits<HMODULE*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "K32EnumProcessModules[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EnumProcessModules(InvalidHandle<HANDLE>(), bank.Scratch<HMODULE*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "K32EnumProcessModules[invalid_handle_scratch]");
    // kernelbase!K32EnumProcessModulesEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EnumProcessModulesEx(InvalidHandle<HANDLE>(), FromBits<HMODULE*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32EnumProcessModulesEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EnumProcessModulesEx(InvalidHandle<HANDLE>(), bank.Scratch<HMODULE*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32EnumProcessModulesEx[invalid_handle_scratch]");
    // kernelbase!K32GetDeviceDriverBaseNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverBaseNameA(FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "K32GetDeviceDriverBaseNameA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverBaseNameA(bank.Scratch<void*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x6U, "K32GetDeviceDriverBaseNameA[calib_typed_alpha_cap256]");
    // kernelbase!K32GetDeviceDriverBaseNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverBaseNameW(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "K32GetDeviceDriverBaseNameW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverBaseNameW(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x6U, "K32GetDeviceDriverBaseNameW[calib_typed_alpha_cap256]");
    // kernelbase!K32GetDeviceDriverFileNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverFileNameA(FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "K32GetDeviceDriverFileNameA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverFileNameA(bank.Scratch<void*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x6U, "K32GetDeviceDriverFileNameA[calib_typed_alpha_cap256]");
    // kernelbase!K32GetDeviceDriverFileNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverFileNameW(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "K32GetDeviceDriverFileNameW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverFileNameW(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x6U, "K32GetDeviceDriverFileNameW[calib_typed_alpha_cap256]");
    // kernelbase!K32GetModuleBaseNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleBaseNameA(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "K32GetModuleBaseNameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleBaseNameA(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "K32GetModuleBaseNameA[invalid_handle_scratch]");
    // kernelbase!K32GetModuleBaseNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleBaseNameW(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetModuleBaseNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleBaseNameW(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetModuleBaseNameW[invalid_handle_scratch]");
    // kernelbase!K32GetModuleFileNameExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleFileNameExA(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "K32GetModuleFileNameExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleFileNameExA(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "K32GetModuleFileNameExA[invalid_handle_scratch]");
    // kernelbase!K32GetModuleFileNameExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleFileNameExW(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "K32GetModuleFileNameExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleFileNameExW(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "K32GetModuleFileNameExW[invalid_handle_scratch]");
    // kernelbase!K32GetModuleInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleInformation(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "K32GetModuleInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleInformation(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "K32GetModuleInformation[invalid_handle_scratch]");
    // kernelbase!K32GetPerformanceInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetPerformanceInfo(bank.SizedStruct<void*>(0U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "K32GetPerformanceInfo[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetPerformanceInfo(bank.SizedStruct<void*>(0U, 256U), FromBits<std::uint32_t>(16ULL)), 0x0ULL, false, 0x18U, "K32GetPerformanceInfo[calib_typed_scratch]");
    // kernelbase!K32GetProcessImageFileNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetProcessImageFileNameA(InvalidHandle<HANDLE>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetProcessImageFileNameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetProcessImageFileNameA(InvalidHandle<HANDLE>(), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetProcessImageFileNameA[invalid_handle_scratch]");
    // kernelbase!K32GetProcessImageFileNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetProcessImageFileNameW(InvalidHandle<HANDLE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetProcessImageFileNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetProcessImageFileNameW(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetProcessImageFileNameW[invalid_handle_scratch]");
    // kernelbase!K32GetProcessMemoryInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetProcessMemoryInfo(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "K32GetProcessMemoryInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetProcessMemoryInfo(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "K32GetProcessMemoryInfo[invalid_handle_scratch]");
    // kernelbase!K32GetWsChanges
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetWsChanges(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetWsChanges[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetWsChanges(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetWsChanges[invalid_handle_scratch]");
    // kernelbase!K32GetWsChangesEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetWsChangesEx(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x6U, "K32GetWsChangesEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetWsChangesEx(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes)), 0x0ULL, false, 0x6U, "K32GetWsChangesEx[sized_scratch_buf]");
    // kernelbase!K32InitializeProcessForWsWatch
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32InitializeProcessForWsWatch(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "K32InitializeProcessForWsWatch[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32InitializeProcessForWsWatch(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "K32InitializeProcessForWsWatch[null_zero]");
    // kernelbase!K32QueryWorkingSet
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32QueryWorkingSet(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "K32QueryWorkingSet[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32QueryWorkingSet(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "K32QueryWorkingSet[invalid_handle_scratch]");
    // kernelbase!K32QueryWorkingSetEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32QueryWorkingSetEx(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "K32QueryWorkingSetEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32QueryWorkingSetEx(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "K32QueryWorkingSetEx[null_zero]");
}

TEST(Func_Cap3_KernelBase, Group_22)
{
    RaiiBank bank;
    // kernelbase!KernelbasePostInit
    bank.ResetError();
    ExpectExactOutcome(API::InvokeKernelbasePostInit(), 0x0ULL, false, 0x0U, "KernelbasePostInit[zero_arg_idempotent]");
    // kernelbase!LoadAppInitDlls
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadAppInitDlls(), 0x0ULL, false, 0x0U, "LoadAppInitDlls[zero_arg_idempotent]");
    // kernelbase!LoadEnclaveImageA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadEnclaveImageA(FromBits<void*>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "LoadEnclaveImageA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadEnclaveImageA(bank.Scratch<void*>(0U), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "LoadEnclaveImageA[invalid_handle_scratch]");
    // kernelbase!LoadEnclaveImageW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadEnclaveImageW(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "LoadEnclaveImageW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadEnclaveImageW(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "LoadEnclaveImageW[invalid_handle_scratch]");
    // kernelbase!LoadPackagedLibrary
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadPackagedLibrary(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x3D54U, "LoadPackagedLibrary[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadPackagedLibrary(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "LoadPackagedLibrary[invalid_handle_scratch]");
    // kernelbase!LoadResource
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadResource(FromBits<HMODULE>(0ULL), FromBits<HRSRC>(0ULL)), 0x0ULL, false, 0x57U, "LoadResource[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadResource(InvalidHandle<HMODULE>(), InvalidHandle<HRSRC>()), 0x0ULL, false, 0x714U, "LoadResource[calib_invalid_handle_scratch]");
    // kernelbase!LoadStringA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadStringA(InvalidHandle<HINSTANCE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x714U, "LoadStringA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadStringA(InvalidHandle<HINSTANCE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<char*>(2U, 256U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x714U, "LoadStringA[calib_invalid_handle_cap256]");
    // kernelbase!LoadStringBaseExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadStringBaseExW(InvalidHandle<HMODULE>(), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "LoadStringBaseExW[calib_invalid_handle_zero]");
    // kernelbase!LoadStringByReference
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadStringByReference(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, false, 0x57U, "LoadStringByReference[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadStringByReference(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, false, 0xDU, "LoadStringByReference[invalid_handle_scratch]");
    // kernelbase!LoadStringW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadStringW(InvalidHandle<HINSTANCE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<wchar_t*>(2U, 256U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x714U, "LoadStringW[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadStringW(InvalidHandle<HINSTANCE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x714U, "LoadStringW[calib_invalid_handle_scratch]");
    // kernelbase!LocalFileTimeToLocalSystemTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalFileTimeToLocalSystemTime(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const FILETIME*>(1U, 256U), bank.Scratch<SYSTEMTIME*>(2U)), 0x1ULL, false, 0x0U, "LocalFileTimeToLocalSystemTime[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalFileTimeToLocalSystemTime(bank.Scratch<const void*>(0U), bank.Scratch<const FILETIME*>(1U), bank.Scratch<SYSTEMTIME*>(2U)), 0x1ULL, false, 0x0U, "LocalFileTimeToLocalSystemTime[invalid_handle_scratch]");
    // kernelbase!LocalSystemTimeToLocalFileTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalSystemTimeToLocalFileTime(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const SYSTEMTIME*>(1U, 256U), bank.Scratch<FILETIME*>(2U)), 0x0ULL, false, 0x57U, "LocalSystemTimeToLocalFileTime[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalSystemTimeToLocalFileTime(bank.Scratch<const void*>(0U), bank.Scratch<const SYSTEMTIME*>(1U), bank.Scratch<FILETIME*>(2U)), 0x0ULL, false, 0x57U, "LocalSystemTimeToLocalFileTime[invalid_handle_scratch]");
    // kernelbase!LocateXStateFeature
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocateXStateFeature(bank.Scratch<CONTEXT*>(0U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, kScratchBytes)), 0x0ULL, false, 0x0U, "LocateXStateFeature[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocateXStateFeature(bank.Scratch<CONTEXT*>(0U), FromBits<std::uint32_t>(1ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x0U, "LocateXStateFeature[alt_flags_1]");
    // kernelbase!LogStagedFeatureUsage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLogStagedFeatureUsage(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x0U, "LogStagedFeatureUsage[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLogStagedFeatureUsage(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x0U, "LogStagedFeatureUsage[invalid_handle_scratch]");
    // kernelbase!MakeAbsoluteSD
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMakeAbsoluteSD(FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(8U, 0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(10U, 0ULL)), 0x0ULL, false, 0x57U, "MakeAbsoluteSD[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMakeAbsoluteSD(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<void*>(7U), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.Scratch<void*>(9U), bank.OutLen<std::uint32_t*>(10U, 0ULL)), 0x0ULL, false, 0x551U, "MakeAbsoluteSD[invalid_handle_scratch]");
    // kernelbase!MakeAbsoluteSD2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMakeAbsoluteSD2(FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x57U, "MakeAbsoluteSD2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMakeAbsoluteSD2(bank.Scratch<void*>(0U), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x57U, "MakeAbsoluteSD2[invalid_handle_scratch]");
    // kernelbase!MakeSelfRelativeSD
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMakeSelfRelativeSD(FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x57U, "MakeSelfRelativeSD[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMakeSelfRelativeSD(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x7AU, "MakeSelfRelativeSD[invalid_handle_scratch]");
    // kernelbase!MapGenericMask
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapGenericMask(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<GENERIC_MAPPING*>(1U)), 0x0ULL, false, 0x0U, "MapGenericMask[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapGenericMask(bank.SizedStruct<std::uint32_t*>(0U, 32U), bank.SizedStruct<GENERIC_MAPPING*>(1U, 32U)), 0x0ULL, false, 0x0U, "MapGenericMask[calib_typed_sized32]");
    // kernelbase!MapPredefinedHandleInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapPredefinedHandleInternal(InvalidHandle<HKEY>(), bank.SizedStruct<HKEY*>(1U, 64U), bank.SizedStruct<HKEY*>(2U, 64U), bank.SizedStruct<void*>(3U, 64U)), 0x0ULL, false, 0x0U, "MapPredefinedHandleInternal[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapPredefinedHandleInternal(InvalidHandle<HKEY>(), bank.SizedStruct<HKEY*>(1U, 32U), bank.SizedStruct<HKEY*>(2U, 32U), bank.SizedStruct<void*>(3U, 32U)), 0x0ULL, false, 0x0U, "MapPredefinedHandleInternal[calib_inv_h_sized32]");
    // kernelbase!MapUserPhysicalPages
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapUserPhysicalPages(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x57U, "MapUserPhysicalPages[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapUserPhysicalPages(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uintptr_t*>(2U)), 0x0ULL, false, 0x57U, "MapUserPhysicalPages[calib_typed_scratch]");
    // kernelbase!MapViewOfFile3
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFile3(bank.LiveFile<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "MapViewOfFile3[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFile3(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<void*>(2U), FromBits<std::uint64_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "MapViewOfFile3[invalid_handle_scratch]");
    // kernelbase!MapViewOfFile3FromApp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFile3FromApp(bank.LiveFile<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "MapViewOfFile3FromApp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFile3FromApp(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<void*>(2U), FromBits<std::uint64_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "MapViewOfFile3FromApp[invalid_handle_scratch]");
    // kernelbase!MapViewOfFileEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFileEx(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "MapViewOfFileEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFileEx(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x6U, "MapViewOfFileEx[calib_invalid_handle_scratch]");
    // kernelbase!MapViewOfFileExNuma
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFileExNuma(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "MapViewOfFileExNuma[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFileExNuma(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "MapViewOfFileExNuma[calib_invalid_handle_scratch]");
    // kernelbase!MapViewOfFileFromApp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFileFromApp(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x6U, "MapViewOfFileFromApp[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFileFromApp(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint64_t>(0ULL), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x6U, "MapViewOfFileFromApp[calib_inv_h_scratch]");
}

TEST(Func_Cap3_KernelBase, Group_23)
{
    RaiiBank bank;
    // kernelbase!MapViewOfFileNuma2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFileNuma2(bank.LiveFile<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "MapViewOfFileNuma2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFileNuma2(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "MapViewOfFileNuma2[invalid_handle_scratch]");
    // kernelbase!MsixIsSystemPackageByPackageFullName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMsixIsSystemPackageByPackageFullName(bank.Scratch<const std::uint16_t*>(0U), bank.Scratch<std::int32_t*>(1U)), 0x80070057ULL, false, 0x0U, "MsixIsSystemPackageByPackageFullName[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMsixIsSystemPackageByPackageFullName(bank.SizedStruct<const std::uint16_t*>(0U, 32U), bank.SizedStruct<std::int32_t*>(1U, 32U)), 0x80070057ULL, false, 0x0U, "MsixIsSystemPackageByPackageFullName[calib_typed_sized32]");
    // kernelbase!NamedPipeEventEnum
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNamedPipeEventEnum(InvalidHandle<HANDLE>(), bank.SizedStruct<std::uint32_t*>(1U, 64U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "NamedPipeEventEnum[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNamedPipeEventEnum(InvalidHandle<HANDLE>(), bank.SizedStruct<std::uint32_t*>(1U, 32U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "NamedPipeEventEnum[calib_inv_h_sized32]");
    // kernelbase!NamedPipeEventSelect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNamedPipeEventSelect(bank.LiveFile<HANDLE>(), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x1U, "NamedPipeEventSelect[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNamedPipeEventSelect(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "NamedPipeEventSelect[null_zero]");
    // kernelbase!NeedCurrentDirectoryForExePathA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNeedCurrentDirectoryForExePathA(FromPtr<const char*>(kSampleAnsi)), 0x1ULL, false, 0x0U, "NeedCurrentDirectoryForExePathA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNeedCurrentDirectoryForExePathA(FromPtr<const char*>(kAlphaAnsi)), 0x1ULL, false, 0x0U, "NeedCurrentDirectoryForExePathA[sized_scratch_buf]");
    // kernelbase!NeedCurrentDirectoryForExePathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNeedCurrentDirectoryForExePathW(FromPtr<const wchar_t*>(kSampleWide)), 0x1ULL, false, 0x0U, "NeedCurrentDirectoryForExePathW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNeedCurrentDirectoryForExePathW(FromPtr<const wchar_t*>(kAlphaWide)), 0x1ULL, false, 0x0U, "NeedCurrentDirectoryForExePathW[sized_scratch_buf]");
    // kernelbase!NlsCheckPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsCheckPolicy(FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "NlsCheckPolicy[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsCheckPolicy(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "NlsCheckPolicy[calib_typed_alpha_cap256]");
    // kernelbase!NlsDispatchAnsiEnumProc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsDispatchAnsiEnumProc(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<wchar_t*>(3U), bank.Scratch<wchar_t*>(4U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<wchar_t*>(7U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NlsDispatchAnsiEnumProc[alt_flags_invalid]");
    // kernelbase!NlsIsUserDefaultLocale
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsIsUserDefaultLocale(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "NlsIsUserDefaultLocale[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsIsUserDefaultLocale(FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x0U, "NlsIsUserDefaultLocale[arg0_one]");
    // kernelbase!NlsUpdateLocale
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsUpdateLocale(FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "NlsUpdateLocale[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsUpdateLocale(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(0ULL)), 0x3ECULL, false, 0x0U, "NlsUpdateLocale[calib_typed_alpha_cap256]");
    // kernelbase!NlsUpdateSystemLocale
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsUpdateSystemLocale(FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "NlsUpdateSystemLocale[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsUpdateSystemLocale(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(0ULL)), 0x3ECULL, false, 0x0U, "NlsUpdateSystemLocale[calib_typed_alpha_cap256]");
    // kernelbase!NotifyFeatureToggleUsage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyFeatureToggleUsage(FromBits<std::uint32_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NotifyFeatureToggleUsage[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyFeatureToggleUsage(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint64_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NotifyFeatureToggleUsage[alt_flags_invalid]");
    // kernelbase!NotifyMountMgr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyMountMgr(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x5U, "NotifyMountMgr[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyMountMgr(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NotifyMountMgr[invalid_handle_scratch]");
    // kernelbase!NotifyRedirectedStringChange
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyRedirectedStringChange(FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "NotifyRedirectedStringChange[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyRedirectedStringChange(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "NotifyRedirectedStringChange[alt_flags_invalid]");
    // kernelbase!ObjectCloseAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectCloseAuditAlarmW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "ObjectCloseAuditAlarmW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectCloseAuditAlarmW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x522U, "ObjectCloseAuditAlarmW[null_ptr_flag1]");
    // kernelbase!ObjectDeleteAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectDeleteAuditAlarmW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "ObjectDeleteAuditAlarmW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectDeleteAuditAlarmW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x522U, "ObjectDeleteAuditAlarmW[null_ptr_flag1]");
    // kernelbase!ObjectOpenAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectOpenAuditAlarmW(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<PRIVILEGE_SET*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x522U, "ObjectOpenAuditAlarmW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectOpenAuditAlarmW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<PRIVILEGE_SET*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x522U, "ObjectOpenAuditAlarmW[calib_null_zero]");
    // kernelbase!ObjectPrivilegeAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectPrivilegeAuditAlarmW(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<PRIVILEGE_SET*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x522U, "ObjectPrivilegeAuditAlarmW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeObjectPrivilegeAuditAlarmW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<PRIVILEGE_SET*>(4U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x522U, "ObjectPrivilegeAuditAlarmW[invalid_handle_scratch]");
    // kernelbase!OfferVirtualMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOfferVirtualMemory(bank.Scratch<void*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "OfferVirtualMemory[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOfferVirtualMemory(bank.Scratch<void*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "OfferVirtualMemory[invalid_handle_scratch]");
    // kernelbase!OpenCommPort
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenCommPort(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenCommPort[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenCommPort(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenCommPort[alt_flags_invalid]");
    // kernelbase!OpenDedicatedMemoryPartition
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenDedicatedMemoryPartition(FromBits<HANDLE>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "OpenDedicatedMemoryPartition[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenDedicatedMemoryPartition(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "OpenDedicatedMemoryPartition[calib_inv_h_scratch]");
    // kernelbase!OpenEventA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenEventA(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x2U, "OpenEventA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenEventA(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x6U, "OpenEventA[invalid_handle_scratch]");
    // kernelbase!OpenEventW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenEventW(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x2U, "OpenEventW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenEventW(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x6U, "OpenEventW[invalid_handle_scratch]");
    // kernelbase!OpenFileById
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenFileById(InvalidHandle<HANDLE>(), bank.SizedStruct<void*>(1U, 64U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<SECURITY_ATTRIBUTES*>(4U, 64U), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenFileById[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenFileById(InvalidHandle<HANDLE>(), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<SECURITY_ATTRIBUTES*>(4U, 32U), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenFileById[calib_inv_h_sized32]");
    // kernelbase!OpenFileMappingFromApp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenFileMappingFromApp(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x57U, "OpenFileMappingFromApp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenFileMappingFromApp(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x57U, "OpenFileMappingFromApp[invalid_handle_scratch]");
}

TEST(Func_Cap3_KernelBase, Group_24)
{
    RaiiBank bank;
    // kernelbase!OpenFileMappingW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenFileMappingW(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x2U, "OpenFileMappingW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenFileMappingW(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x6U, "OpenFileMappingW[invalid_handle_scratch]");
    // kernelbase!OpenGlobalizationUserSettingsKey
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenGlobalizationUserSettingsKey(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(1U), bank.Scratch<HANDLE*>(2U)), { 0xC0000022ULL, 0xC000000DULL }, "OpenGlobalizationUserSettingsKey[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenGlobalizationUserSettingsKey(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<HANDLE*>(2U)), 0xC0000022ULL, false, 0x0U, "OpenGlobalizationUserSettingsKey[invalid_handle_scratch]");
    // kernelbase!OpenMutexW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenMutexW(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x2U, "OpenMutexW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenMutexW(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x6U, "OpenMutexW[invalid_handle_scratch]");
    // kernelbase!OpenPackageInfoByFullName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenPackageInfoByFullName(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "OpenPackageInfoByFullName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenPackageInfoByFullName(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0xEAULL, false, 0x0U, "OpenPackageInfoByFullName[invalid_handle_scratch]");
    // kernelbase!OpenPackageInfoByFullNameForMachine
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenPackageInfoByFullNameForMachine(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "OpenPackageInfoByFullNameForMachine[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenPackageInfoByFullNameForMachine(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "OpenPackageInfoByFullNameForMachine[invalid_handle_scratch]");
    // kernelbase!OpenPackageInfoByFullNameForUser
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenPackageInfoByFullNameForUser(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "OpenPackageInfoByFullNameForUser[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenPackageInfoByFullNameForUser(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0xEAULL, false, 0x0U, "OpenPackageInfoByFullNameForUser[invalid_handle_scratch]");
    // kernelbase!OpenPrivateNamespaceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenPrivateNamespaceW(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x3E6U, "OpenPrivateNamespaceW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenPrivateNamespaceW(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "OpenPrivateNamespaceW[null_zero]");
    // kernelbase!OpenProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenProcess(FromBits<std::uint32_t>(1ULL), InvalidHandle<std::int32_t>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "OpenProcess[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenProcess(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "OpenProcess[invalid_handle_scratch]");
    // kernelbase!OpenProcessToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenProcessToken(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "OpenProcessToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenProcessToken(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "OpenProcessToken[null_zero]");
    // kernelbase!OpenRegKey
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenRegKey(bank.Scratch<HANDLE*>(0U), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<char>(0xFFFFFFFFFFFFFFFFULL)), { 0xC0000022ULL, 0xC000000DULL }, "OpenRegKey[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenRegKey(bank.Scratch<HANDLE*>(0U), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<char>(0ULL)), 0xC0000022ULL, false, 0x0U, "OpenRegKey[invalid_handle_scratch]");
    // kernelbase!OpenSemaphoreW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenSemaphoreW(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x2U, "OpenSemaphoreW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenSemaphoreW(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x6U, "OpenSemaphoreW[invalid_handle_scratch]");
    // kernelbase!OpenState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenState(), 0x0ULL, false, 0x3D54U, "OpenState[zero_arg_idempotent]");
    // kernelbase!OpenStateAtom
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenStateAtom(FromBits<wchar_t*>(0ULL), bank.LiveRegKey<HKEY>()), 0x0ULL, false, 0x6U, "OpenStateAtom[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenStateAtom(FromBits<wchar_t*>(0ULL), FromBits<HKEY>(0ULL)), 0x0ULL, false, 0x6U, "OpenStateAtom[null_zero]");
    // kernelbase!OpenStateExplicit
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenStateExplicit(FromBits<std::uintptr_t>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "OpenStateExplicit[null_zero]");
    // kernelbase!OpenStateExplicitForUserSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenStateExplicitForUserSid(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "OpenStateExplicitForUserSid[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenStateExplicitForUserSid(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "OpenStateExplicitForUserSid[arg0_one]");
    // kernelbase!OpenStateExplicitForUserSidString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenStateExplicitForUserSidString(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "OpenStateExplicitForUserSidString[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenStateExplicitForUserSidString(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "OpenStateExplicitForUserSidString[arg0_one]");
    // kernelbase!OpenThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenThread(FromBits<std::uint32_t>(1ULL), InvalidHandle<std::int32_t>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "OpenThread[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenThread(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "OpenThread[invalid_handle_scratch]");
    // kernelbase!OpenThreadToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenThreadToken(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "OpenThreadToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenThreadToken(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "OpenThreadToken[null_zero]");
    // kernelbase!OpenWaitableTimerW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenWaitableTimerW(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "OpenWaitableTimerW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenWaitableTimerW(FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "OpenWaitableTimerW[null_ptr_flag1]");
    // kernelbase!OutputDebugStringA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOutputDebugStringA(FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "OutputDebugStringA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOutputDebugStringA(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "OutputDebugStringA[invalid_handle_scratch]");
    // kernelbase!OutputDebugStringW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOutputDebugStringW(FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "OutputDebugStringW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOutputDebugStringW(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "OutputDebugStringW[invalid_handle_scratch]");
    // kernelbase!OverrideRoamingDataModificationTimesInRange
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOverrideRoamingDataModificationTimesInRange(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x57U, "OverrideRoamingDataModificationTimesInRange[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOverrideRoamingDataModificationTimesInRange(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x6U, "OverrideRoamingDataModificationTimesInRange[null_zero]");
    // kernelbase!PackageFamilyNameFromProductId
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackageFamilyNameFromProductId(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<std::uint16_t*>(2U)), 0x0ULL, false, 0x0U, "PackageFamilyNameFromProductId[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackageFamilyNameFromProductId(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<std::uint16_t*>(2U)), 0x7AULL, false, 0x0U, "PackageFamilyNameFromProductId[invalid_handle_scratch]");
    // kernelbase!PackageFullNameFromProductId
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackageFullNameFromProductId(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x32ULL, false, 0x0U, "PackageFullNameFromProductId[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackageFullNameFromProductId(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x32ULL, false, 0x0U, "PackageFullNameFromProductId[alt_flags_invalid]");
    // kernelbase!PackageIdFromProductId
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackageIdFromProductId(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x32ULL, false, 0x0U, "PackageIdFromProductId[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackageIdFromProductId(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x32ULL, false, 0x0U, "PackageIdFromProductId[alt_flags_invalid]");
}

TEST(Func_Cap3_KernelBase, Group_25)
{
    RaiiBank bank;
    // kernelbase!PackageIsEffectiveSupportedUsersMultiple
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackageIsEffectiveSupportedUsersMultiple(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "PackageIsEffectiveSupportedUsersMultiple[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackageIsEffectiveSupportedUsersMultiple(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "PackageIsEffectiveSupportedUsersMultiple[calib_typed_scratch]");
    // kernelbase!PackagePublisherAddUserIfNecessary
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackagePublisherAddUserIfNecessary(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U)), 0x80070057ULL, false, 0x0U, "PackagePublisherAddUserIfNecessary[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackagePublisherAddUserIfNecessary(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void**>(2U, 32U)), 0x80070057ULL, false, 0x0U, "PackagePublisherAddUserIfNecessary[calib_typed_sized32]");
    // kernelbase!PackagePublisherIdFromPublisher
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackagePublisherIdFromPublisher(FromBits<void*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "PackagePublisherIdFromPublisher[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackagePublisherIdFromPublisher(bank.Scratch<void*>(0U), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x57ULL, false, 0x0U, "PackagePublisherIdFromPublisher[calib_typed_scratch]");
    // kernelbase!PackageRelativeApplicationIdFromProductId
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackageRelativeApplicationIdFromProductId(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x32ULL, false, 0x0U, "PackageRelativeApplicationIdFromProductId[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackageRelativeApplicationIdFromProductId(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x32ULL, false, 0x0U, "PackageRelativeApplicationIdFromProductId[alt_flags_invalid]");
    // kernelbase!PackageSidFromFamilyName
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackageSidFromFamilyName(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x57ULL, false, 0x0U, "PackageSidFromFamilyName[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackageSidFromFamilyName(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<std::uint16_t*>(1U)), 0x57ULL, false, 0x0U, "PackageSidFromFamilyName[calib_typed_scratch]");
    // kernelbase!PackageSidFromProductId
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackageSidFromProductId(FromBits<const void*>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "PackageSidFromProductId[calib_null_zero]");
    // kernelbase!ParseURLA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeParseURLA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(1U)), 0x80070057ULL, false, 0x0U, "ParseURLA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeParseURLA(FromBits<const char*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "ParseURLA[calib_null_zero]");
    // kernelbase!ParseURLW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeParseURLW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U)), 0x80070057ULL, false, 0x0U, "ParseURLW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeParseURLW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "ParseURLW[calib_null_zero]");
    // kernelbase!PathAllocCanonicalize
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathAllocCanonicalize(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t**>(0ULL)), 0x80070057ULL, false, 0x0U, "PathAllocCanonicalize[calib_null_zero]");
    // kernelbase!PathAllocCombine
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathAllocCombine(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t**>(0ULL)), 0x80070057ULL, false, 0x0U, "PathAllocCombine[calib_null_zero]");
    // kernelbase!PathCchAddBackslash
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchAddBackslash(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "PathCchAddBackslash[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchAddBackslash(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL)), 0x8007007AULL, false, 0x0U, "PathCchAddBackslash[calib_scratch_zero_len]");
    // kernelbase!PathCchAddBackslashEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchAddBackslashEx(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes), bank.Scratch<wchar_t**>(2U), bank.OutLen<std::size_t*>(3U, kScratchBytes)), 0x1ULL, false, 0x0U, "PathCchAddBackslashEx[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchAddBackslashEx(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<wchar_t**>(2U), bank.OutLen<std::size_t*>(3U, 0ULL)), 0x8007007AULL, false, 0x0U, "PathCchAddBackslashEx[calib_scratch_zero_len]");
    // kernelbase!PathCchAddExtension
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchAddExtension(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x80070057ULL, false, 0x0U, "PathCchAddExtension[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchAddExtension(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchAddExtension[calib_null_zero]");
    // kernelbase!PathCchAppend
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchAppend(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x80070057ULL, false, 0x0U, "PathCchAppend[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchAppend(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchAppend[calib_null_zero]");
    // kernelbase!PathCchAppendEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchAppendEx(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchAppendEx[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchAppendEx(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchAppendEx[calib_null_zero]");
    // kernelbase!PathCchCanonicalize
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchCanonicalize(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x80070057ULL, false, 0x0U, "PathCchCanonicalize[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchCanonicalize(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchCanonicalize[calib_null_zero]");
    // kernelbase!PathCchCanonicalizeEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchCanonicalizeEx(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchCanonicalizeEx[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchCanonicalizeEx(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchCanonicalizeEx[calib_null_zero]");
    // kernelbase!PathCchCombine
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchCombine(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x80070057ULL, false, 0x0U, "PathCchCombine[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchCombine(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchCombine[calib_null_zero]");
    // kernelbase!PathCchCombineEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchCombineEx(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchCombineEx[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchCombineEx(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchCombineEx[calib_null_zero]");
    // kernelbase!PathCchFindExtension
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchFindExtension(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL), bank.Scratch<const wchar_t**>(2U)), 0x80070057ULL, false, 0x0U, "PathCchFindExtension[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchFindExtension(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::size_t>(0ULL), bank.Scratch<const wchar_t**>(2U)), 0x80070057ULL, false, 0x0U, "PathCchFindExtension[calib_nonexistent_path]");
    // kernelbase!PathCchRemoveBackslash
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchRemoveBackslash(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "PathCchRemoveBackslash[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchRemoveBackslash(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchRemoveBackslash[calib_scratch_zero_len]");
    // kernelbase!PathCchRemoveBackslashEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchRemoveBackslashEx(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes), bank.Scratch<wchar_t**>(2U), bank.OutLen<std::size_t*>(3U, kScratchBytes)), 0x1ULL, false, 0x0U, "PathCchRemoveBackslashEx[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchRemoveBackslashEx(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<wchar_t**>(2U), bank.OutLen<std::size_t*>(3U, 0ULL)), 0x80070057ULL, false, 0x0U, "PathCchRemoveBackslashEx[calib_scratch_zero_len]");
    // kernelbase!PathCchRemoveExtension
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchRemoveExtension(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchRemoveExtension[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchRemoveExtension(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "PathCchRemoveExtension[calib_scratch_cap_256]");
    // kernelbase!PathCchRemoveFileSpec
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchRemoveFileSpec(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchRemoveFileSpec[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchRemoveFileSpec(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "PathCchRemoveFileSpec[calib_scratch_cap_256]");
    // kernelbase!PathCchRenameExtension
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchRenameExtension(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x80070057ULL, false, 0x0U, "PathCchRenameExtension[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchRenameExtension(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchRenameExtension[calib_null_zero]");
}

TEST(Func_Cap3_KernelBase, Group_26)
{
    RaiiBank bank;
    // kernelbase!PathCchSkipRoot
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchSkipRoot(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const wchar_t**>(1U)), 0x80070057ULL, false, 0x0U, "PathCchSkipRoot[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchSkipRoot(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t**>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchSkipRoot[calib_null_zero]");
    // kernelbase!PathCchStripPrefix
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchStripPrefix(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchStripPrefix[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchStripPrefix(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "PathCchStripPrefix[calib_scratch_cap_256]");
    // kernelbase!PathCchStripToRoot
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchStripToRoot(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCchStripToRoot[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCchStripToRoot(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x80070057ULL, false, 0x0U, "PathCchStripToRoot[calib_scratch_cap_256]");
    // kernelbase!PathCreateFromUrlAlloc
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCreateFromUrlAlloc(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t**>(1U), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCreateFromUrlAlloc[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCreateFromUrlAlloc(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<wchar_t**>(1U), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCreateFromUrlAlloc[calib_sample_str]");
    // kernelbase!PathFileExistsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFileExistsA(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x3U, "PathFileExistsA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFileExistsA(FromBits<const char*>(0ULL)), 0x0ULL, false, 0x0U, "PathFileExistsA[calib_null_zero]");
    // kernelbase!PathFileExistsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFileExistsW(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x3U, "PathFileExistsW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFileExistsW(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "PathFileExistsW[calib_null_zero]");
    // kernelbase!PathIsUNCEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsUNCEx(FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "PathIsUNCEx[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsUNCEx(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "PathIsUNCEx[calib_empty_str]");
    // kernelbase!PathIsValidCharA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsValidCharA(FromBits<std::uint8_t>(0ULL), FromBits<std::int16_t>(0ULL)), 0x0ULL, false, 0x0U, "PathIsValidCharA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsValidCharA(FromBits<std::uint8_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::int16_t>(0ULL)), 0x0ULL, false, 0x0U, "PathIsValidCharA[calib_scalar_neg42]");
    // kernelbase!PathIsValidCharW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsValidCharW(FromBits<std::uint16_t>(0ULL), FromBits<std::int16_t>(0ULL)), 0x0ULL, false, 0x0U, "PathIsValidCharW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsValidCharW(FromBits<std::uint16_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::int16_t>(0ULL)), 0x0ULL, false, 0x0U, "PathIsValidCharW[calib_scalar_neg42]");
    // kernelbase!PathSearchAndQualifyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathSearchAndQualifyA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathSearchAndQualifyA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathSearchAndQualifyA(FromPtr<const char*>(kNonexistentAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathSearchAndQualifyA[calib_nonexistent_path]");
    // kernelbase!PathSearchAndQualifyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathSearchAndQualifyW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathSearchAndQualifyW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathSearchAndQualifyW(FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathSearchAndQualifyW[calib_nonexistent_path]");
    // kernelbase!PathUnExpandEnvStringsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUnExpandEnvStringsA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathUnExpandEnvStringsA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUnExpandEnvStringsA(FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathUnExpandEnvStringsA[calib_null_zero]");
    // kernelbase!PathUnExpandEnvStringsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUnExpandEnvStringsW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathUnExpandEnvStringsW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUnExpandEnvStringsW(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathUnExpandEnvStringsW[calib_null_zero]");
    // kernelbase!PcwAddQueryItem
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokePcwAddQueryItem(InvalidHandle<HANDLE>(), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::uint8_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), bank.SizedStruct<const void*>(4U, 256U), FromBits<std::uint32_t>(0ULL), InvalidHandle<std::uint64_t>(), bank.Scratch<std::uint32_t*>(7U)), { 0xC0000005ULL, 0xC0000206ULL, 0xC000000DULL, 0xC0000008ULL }, "PcwAddQueryItem[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokePcwAddQueryItem(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U), FromBits<std::uint8_t>(1ULL), bank.Scratch<const void*>(3U), bank.Scratch<const void*>(4U), FromBits<std::uint32_t>(1ULL), InvalidHandle<std::uint64_t>(), bank.Scratch<std::uint32_t*>(7U)), { 0xC0000005ULL, 0xC0000206ULL, 0xC000000DULL, 0xC0000008ULL }, "PcwAddQueryItem[alt_flags_1]");
    // kernelbase!PcwCollectData
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwCollectData(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint32_t*>(3U)), 0xC0000008ULL, false, 0x0U, "PcwCollectData[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwCollectData(FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U)), 0xC0000008ULL, false, 0x0U, "PcwCollectData[alt_flags_1]");
    // kernelbase!PcwCompleteNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwCompleteNotification(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xC0000008ULL, false, 0x0U, "PcwCompleteNotification[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwCompleteNotification(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "PcwCompleteNotification[invalid_handle_scratch]");
    // kernelbase!PcwCreateQuery
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwCreateQuery(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(1ULL)), 0xC0000008ULL, false, 0x0U, "PcwCreateQuery[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwCreateQuery(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0xC0000024ULL, false, 0x0U, "PcwCreateQuery[alt_flags_invalid]");
    // kernelbase!PcwDisconnectCounterSet
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwDisconnectCounterSet(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "PcwDisconnectCounterSet[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwDisconnectCounterSet(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(1ULL)), 0xC0000008ULL, false, 0x0U, "PcwDisconnectCounterSet[null_ptr_flag1]");
    // kernelbase!PcwIsNotifierAlive
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwIsNotifierAlive(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint64_t*>(2U)), 0xC0000008ULL, false, 0x0U, "PcwIsNotifierAlive[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwIsNotifierAlive(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint64_t*>(2U)), 0xC0000024ULL, false, 0x0U, "PcwIsNotifierAlive[alt_flags_invalid]");
    // kernelbase!PcwReadNotificationData
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwReadNotificationData(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint32_t*>(3U)), 0xC0000008ULL, false, 0x0U, "PcwReadNotificationData[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwReadNotificationData(FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U)), 0xC0000008ULL, false, 0x0U, "PcwReadNotificationData[alt_flags_1]");
    // kernelbase!PcwRegisterCounterSet
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwRegisterCounterSet(FromBits<void*>(0ULL), bank.Scratch<void*>(1U), FromBits<HANDLE>(1ULL)), 0xC0000008ULL, false, 0x0U, "PcwRegisterCounterSet[null_first_out_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwRegisterCounterSet(FromBits<void*>(0ULL), bank.Scratch<void*>(1U), FromBits<HANDLE>(0ULL)), 0xC0000008ULL, false, 0x0U, "PcwRegisterCounterSet[null_first_out_scratch]");
    // kernelbase!PcwRemoveQueryItem
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwRemoveQueryItem(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "PcwRemoveQueryItem[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwRemoveQueryItem(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xC0000008ULL, false, 0x0U, "PcwRemoveQueryItem[null_ptr_flag1]");
    // kernelbase!PcwSendNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwSendNotification(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint64_t*>(2U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint32_t*>(7U)), 0xC0000008ULL, false, 0x0U, "PcwSendNotification[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwSendNotification(FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint64_t*>(2U), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(7U)), 0xC0000008ULL, false, 0x0U, "PcwSendNotification[alt_flags_1]");
    // kernelbase!PcwSendStatelessNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwSendStatelessNotification(bank.Scratch<std::int16_t*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint64_t*>(2U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint32_t*>(7U)), 0xC0000206ULL, false, 0x0U, "PcwSendStatelessNotification[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwSendStatelessNotification(bank.Scratch<std::int16_t*>(0U), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint64_t*>(2U), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(7U)), 0xC0000206ULL, false, 0x0U, "PcwSendStatelessNotification[alt_flags_1]");
    // kernelbase!PcwSetQueryItemUserData
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwSetQueryItemUserData(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0xC0000008ULL, false, 0x0U, "PcwSetQueryItemUserData[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePcwSetQueryItemUserData(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0xC0000024ULL, false, 0x0U, "PcwSetQueryItemUserData[alt_flags_invalid]");
}

TEST(Func_Cap3_KernelBase, Group_27)
{
    RaiiBank bank;
    // kernelbase!PerfCreateInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfCreateInstance(FromBits<HANDLE>(0ULL), FromBits<const GUID*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "PerfCreateInstance[null_zero]");
    // kernelbase!PerfDecrementULongCounterValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfDecrementULongCounterValue(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfDecrementULongCounterValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfDecrementULongCounterValue(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfDecrementULongCounterValue[calib_invalid_handle_zero]");
    // kernelbase!PerfDecrementULongLongCounterValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfDecrementULongLongCounterValue(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfDecrementULongLongCounterValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfDecrementULongLongCounterValue(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfDecrementULongLongCounterValue[calib_invalid_handle_zero]");
    // kernelbase!PerfDeleteInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfDeleteInstance(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "PerfDeleteInstance[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfDeleteInstance(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "PerfDeleteInstance[calib_invalid_handle_zero]");
    // kernelbase!PerfIncrementULongCounterValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfIncrementULongCounterValue(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfIncrementULongCounterValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfIncrementULongCounterValue(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfIncrementULongCounterValue[calib_invalid_handle_zero]");
    // kernelbase!PerfIncrementULongLongCounterValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfIncrementULongLongCounterValue(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfIncrementULongLongCounterValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfIncrementULongLongCounterValue(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfIncrementULongLongCounterValue[calib_invalid_handle_zero]");
    // kernelbase!PerfQueryInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfQueryInstance(FromBits<HANDLE>(0ULL), FromBits<const GUID*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "PerfQueryInstance[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfQueryInstance(InvalidHandle<HANDLE>(), FromBits<const GUID*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "PerfQueryInstance[calib_invalid_handle_zero]");
    // kernelbase!PerfSetCounterRefValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetCounterRefValue(FromBits<HANDLE>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(16ULL), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x0U, "PerfSetCounterRefValue[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetCounterRefValue(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "PerfSetCounterRefValue[null_zero]");
    // kernelbase!PerfSetCounterSetInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetCounterSetInfo(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfSetCounterSetInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetCounterSetInfo(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfSetCounterSetInfo[calib_invalid_handle_scratch]");
    // kernelbase!PerfSetULongCounterValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetULongCounterValue(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfSetULongCounterValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetULongCounterValue(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfSetULongCounterValue[calib_invalid_handle_zero]");
    // kernelbase!PerfSetULongLongCounterValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetULongLongCounterValue(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfSetULongLongCounterValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfSetULongLongCounterValue(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "PerfSetULongLongCounterValue[calib_invalid_handle_zero]");
    // kernelbase!PerfStartProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfStartProvider(FromBits<GUID*>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE*>(0ULL)), 0x57ULL, false, 0x0U, "PerfStartProvider[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfStartProvider(FromBits<GUID*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<HANDLE*>(2U)), 0x57ULL, false, 0x0U, "PerfStartProvider[null_first_out_scratch]");
    // kernelbase!PerfStartProviderEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfStartProviderEx(FromBits<GUID*>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE*>(0ULL)), 0x57ULL, false, 0x0U, "PerfStartProviderEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePerfStartProviderEx(FromBits<GUID*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<HANDLE*>(2U)), 0x57ULL, false, 0x0U, "PerfStartProviderEx[null_first_out_scratch]");
    // kernelbase!PoolPerAppKeyStateInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokePoolPerAppKeyStateInternal(), 0x0ULL, false, 0x0U, "PoolPerAppKeyStateInternal[zero_arg_idempotent]");
    // kernelbase!PrefetchVirtualMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrefetchVirtualMemory(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), FromBits<WIN32_MEMORY_RANGE_ENTRY*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "PrefetchVirtualMemory[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrefetchVirtualMemory(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), bank.Scratch<WIN32_MEMORY_RANGE_ENTRY*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "PrefetchVirtualMemory[invalid_handle_scratch]");
    // kernelbase!PrivCopyFileExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivCopyFileExW(FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "PrivCopyFileExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivCopyFileExW(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::int32_t*>(4U), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "PrivCopyFileExW[invalid_handle_scratch]");
    // kernelbase!PrivilegeCheck
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivilegeCheck(InvalidHandle<HANDLE>(), bank.OutLen<PRIVILEGE_SET*>(1U, kScratchBytes), bank.SizedStruct<std::int32_t*>(2U, 64U)), 0x0ULL, false, 0x6U, "PrivilegeCheck[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivilegeCheck(InvalidHandle<HANDLE>(), bank.OutLen<PRIVILEGE_SET*>(1U, 0ULL), bank.SizedStruct<std::int32_t*>(2U, 32U)), 0x0ULL, false, 0x6U, "PrivilegeCheck[calib_inv_h_sized32]");
    // kernelbase!PrivilegedServiceAuditAlarmW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivilegedServiceAuditAlarmW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), InvalidHandle<HANDLE>(), FromBits<PRIVILEGE_SET*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x522U, "PrivilegedServiceAuditAlarmW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivilegedServiceAuditAlarmW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), InvalidHandle<HANDLE>(), bank.Scratch<PRIVILEGE_SET*>(3U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x522U, "PrivilegedServiceAuditAlarmW[invalid_handle_scratch]");
    // kernelbase!ProcessIdToSessionId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcessIdToSessionId(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x57U, "ProcessIdToSessionId[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcessIdToSessionId(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x57U, "ProcessIdToSessionId[invalid_handle_scratch]");
    // kernelbase!ProductIdFromPackageFamilyName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProductIdFromPackageFamilyName(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x32ULL, false, 0x0U, "ProductIdFromPackageFamilyName[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProductIdFromPackageFamilyName(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x32ULL, false, 0x0U, "ProductIdFromPackageFamilyName[alt_flags_invalid]");
    // kernelbase!PsmEqualApplication
    CbNt::Testing::ExpectBoolTrue(API::InvokePsmEqualApplication(L"CbntPkgA+App1", L"CbntPkgA+App1"), "PsmEqualApplication[equal]");
    CbNt::Testing::ExpectBoolFalse(API::InvokePsmEqualApplication(L"CbntPkgA+App1", L"CbntPkgA+App2"), "PsmEqualApplication[unequal]");
    // kernelbase!PsmEqualPackage
    CbNt::Testing::ExpectBoolTrue(API::InvokePsmEqualPackage(L"CbntPkgA+App1", L"CbntPkgA+App2"), "PsmEqualPackage[equal]");
    CbNt::Testing::ExpectBoolFalse(API::InvokePsmEqualPackage(L"CbntPkgA+App1", L"CbntPkgB+App1"), "PsmEqualPackage[unequal]");
    // kernelbase!PsmGetApplicationNameFromKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmGetApplicationNameFromKey(FromPtr<const wchar_t*>(kSampleWide), FromBits<char*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000090AULL, false, 0x0U, "PsmGetApplicationNameFromKey[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmGetApplicationNameFromKey(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<char*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0xC000090AULL, false, 0x0U, "PsmGetApplicationNameFromKey[sized_scratch_buf]");
    // kernelbase!PsmGetAumidFromKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmGetAumidFromKey(FromPtr<const wchar_t*>(kSampleWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<void*>(0ULL)), 0xC000090AULL, false, 0x0U, "PsmGetAumidFromKey[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmGetAumidFromKey(FromPtr<const wchar_t*>(kAlphaWide), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), bank.Scratch<void*>(2U)), 0xC000090AULL, false, 0x0U, "PsmGetAumidFromKey[sized_scratch_buf]");
    // kernelbase!PsmGetDynamicIdFromKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmGetDynamicIdFromKey(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U)), 0xC000090AULL, false, 0x0U, "PsmGetDynamicIdFromKey[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmGetDynamicIdFromKey(FromBits<wchar_t*>(0xFFFFFFFFFFFFFFFFULL), FromBits<void*>(0ULL)), 0xC000090AULL, false, 0x0U, "PsmGetDynamicIdFromKey[arg0_max]");
}

TEST(Func_Cap3_KernelBase, Group_28)
{
    RaiiBank bank;
    // kernelbase!PsmGetKeyFromProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmGetKeyFromProcess(InvalidHandle<HANDLE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0xC0000008ULL, false, 0x0U, "PsmGetKeyFromProcess[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmGetKeyFromProcess(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint64_t*>(3U)), 0xC0000008ULL, false, 0x0U, "PsmGetKeyFromProcess[invalid_handle_scratch]");
    // kernelbase!PsmGetKeyFromToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmGetKeyFromToken(FromBits<HANDLE>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0xC0000008ULL, false, 0x0U, "PsmGetKeyFromToken[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmGetKeyFromToken(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint64_t*>(3U)), 0xC0000008ULL, false, 0x0U, "PsmGetKeyFromToken[calib_invalid_handle_scratch]");
    // kernelbase!PsmGetPackageFullNameFromKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmGetPackageFullNameFromKey(FromPtr<const wchar_t*>(kSampleWide), FromBits<char*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000090AULL, false, 0x0U, "PsmGetPackageFullNameFromKey[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmGetPackageFullNameFromKey(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<char*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0xC000090AULL, false, 0x0U, "PsmGetPackageFullNameFromKey[sized_scratch_buf]");
    // kernelbase!PsmIsChildKey
    CbNt::Testing::ExpectBoolFalse(API::InvokePsmIsChildKey(L"CbntPkgA+App1", L"CbntPkgA+App1"), "PsmIsChildKey[same_non_dynamic]");
    CbNt::Testing::ExpectBoolFalse(API::InvokePsmIsChildKey(L"CbntPkgA+App1", L"CbntPkgA+App2"), "PsmIsChildKey[different_app]");
    // kernelbase!PsmIsDynamicKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmIsDynamicKey(FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "PsmIsDynamicKey[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmIsDynamicKey(FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x0U, "PsmIsDynamicKey[sized_scratch_buf]");
    // kernelbase!PsmIsValidKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmIsValidKey(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x0U, "PsmIsValidKey[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePsmIsValidKey(FromBits<wchar_t*>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "PsmIsValidKey[arg0_max]");
    // kernelbase!PssCaptureSnapshot
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssCaptureSnapshot(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x6ULL, false, 0x0U, "PssCaptureSnapshot[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssCaptureSnapshot(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x0U, "PssCaptureSnapshot[alt_flags_invalid]");
    // kernelbase!PssDuplicateSnapshot
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssDuplicateSnapshot(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), InvalidHandle<HANDLE>(), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(1ULL)), 0x6ULL, false, 0x0U, "PssDuplicateSnapshot[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssDuplicateSnapshot(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), InvalidHandle<HANDLE>(), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x6ULL, false, 0x0U, "PssDuplicateSnapshot[alt_flags_invalid]");
    // kernelbase!PssQuerySnapshot
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssQuerySnapshot(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "PssQuerySnapshot[null_zero]");
    // kernelbase!PssWalkMarkerGetPosition
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssWalkMarkerGetPosition(FromBits<void*>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x6ULL, false, 0x0U, "PssWalkMarkerGetPosition[null_zero]");
    // kernelbase!PssWalkMarkerSeekToBeginning
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssWalkMarkerSeekToBeginning(FromBits<void*>(0ULL)), 0x6ULL, false, 0x0U, "PssWalkMarkerSeekToBeginning[null_zero]");
    // kernelbase!PssWalkMarkerSetPosition
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssWalkMarkerSetPosition(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6ULL, false, 0x0U, "PssWalkMarkerSetPosition[null_zero]");
    // kernelbase!PssWalkSnapshot
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssWalkSnapshot(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "PssWalkSnapshot[null_zero]");
    // kernelbase!PublishStateChangeNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokePublishStateChangeNotification(bank.Scratch<std::uint16_t*>(0U)), 0x0ULL, false, 0x57U, "PublishStateChangeNotification[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePublishStateChangeNotification(FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "PublishStateChangeNotification[null_zero]");
    // kernelbase!PublisherFromPackageFullName
    bank.ResetError();
    ExpectExactOutcome(API::InvokePublisherFromPackageFullName(bank.SizedStruct<const std::uint16_t*>(0U, 256U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<char*>(2U)), 0x80070490ULL, false, 0x0U, "PublisherFromPackageFullName[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePublisherFromPackageFullName(bank.Scratch<const std::uint16_t*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<char*>(2U)), 0x800700EAULL, false, 0x0U, "PublisherFromPackageFullName[invalid_handle_scratch]");
    // kernelbase!PulseEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokePulseEvent(bank.LiveEvent<HANDLE>()), 0x1ULL, false, 0x0U, "PulseEvent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePulseEvent(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "PulseEvent[null_zero]");
    // kernelbase!PurgeComm
    bank.ResetError();
    ExpectExactOutcome(API::InvokePurgeComm(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "PurgeComm[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePurgeComm(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "PurgeComm[calib_invalid_handle_zero]");
    // kernelbase!QISearch
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQISearch(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<void**>(0ULL)), 0x80004003ULL, false, 0x0U, "QISearch[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQISearch(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(3U)), 0x80004002ULL, false, 0x0U, "QISearch[invalid_handle_scratch]");
    // kernelbase!QueryActCtxSettingsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryActCtxSettingsW(FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<wchar_t*>(4U), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(6U, 0ULL)), 0x0ULL, false, 0x57U, "QueryActCtxSettingsW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryActCtxSettingsW(FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(4U), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(6U, 0ULL)), 0x0ULL, false, 0x57U, "QueryActCtxSettingsW[calib_empty_str]");
    // kernelbase!QueryActCtxW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryActCtxW(FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(6U, 0ULL)), 0x0ULL, false, 0x57U, "QueryActCtxW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryActCtxW(FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::size_t*>(0ULL)), 0x0ULL, false, 0x57U, "QueryActCtxW[calib_null_zero]");
    // kernelbase!QueryAuxiliaryCounterFrequency
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryAuxiliaryCounterFrequency(bank.Scratch<std::uint64_t*>(0U)), 0x80004001ULL, false, 0x0U, "QueryAuxiliaryCounterFrequency[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryAuxiliaryCounterFrequency(FromBits<std::uint64_t*>(0ULL)), 0x800703E6ULL, false, 0x0U, "QueryAuxiliaryCounterFrequency[calib_null_zero]");
    // kernelbase!QueryDosDeviceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryDosDeviceW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "QueryDosDeviceW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryDosDeviceW(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "QueryDosDeviceW[calib_null_zero]");
    // kernelbase!QueryFullProcessImageNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryFullProcessImageNameA(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "QueryFullProcessImageNameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryFullProcessImageNameA(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x6U, "QueryFullProcessImageNameA[sized_scratch_buf]");
    // kernelbase!QueryFullProcessImageNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryFullProcessImageNameW(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "QueryFullProcessImageNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryFullProcessImageNameW(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x6U, "QueryFullProcessImageNameW[sized_scratch_buf]");
    // kernelbase!QueryGlobalizationUserSettingsStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryGlobalizationUserSettingsStatus(bank.Scratch<void*>(0U), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x0U, "QueryGlobalizationUserSettingsStatus[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryGlobalizationUserSettingsStatus(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "QueryGlobalizationUserSettingsStatus[calib_scratch_zero_len]");
}

TEST(Func_Cap3_KernelBase, Group_29)
{
    RaiiBank bank;
    // kernelbase!QueryIdleProcessorCycleTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryIdleProcessorCycleTime(bank.OutLen<std::uint32_t*>(0U, 0ULL), FromBits<std::uint64_t*>(0ULL)), 0x1ULL, false, 0x0U, "QueryIdleProcessorCycleTime[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryIdleProcessorCycleTime(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), bank.Scratch<std::uint64_t*>(1U)), 0x1ULL, false, 0x0U, "QueryIdleProcessorCycleTime[sized_scratch_buf]");
    // kernelbase!QueryIdleProcessorCycleTimeEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryIdleProcessorCycleTimeEx(FromBits<std::uint16_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<std::uint64_t*>(0ULL)), 0x1ULL, false, 0x0U, "QueryIdleProcessorCycleTimeEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryIdleProcessorCycleTimeEx(FromBits<std::uint16_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), bank.Scratch<std::uint64_t*>(2U)), 0x1ULL, false, 0x0U, "QueryIdleProcessorCycleTimeEx[sized_scratch_buf]");
    // kernelbase!QueryIoRingCapabilities
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryIoRingCapabilities(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "QueryIoRingCapabilities[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryIoRingCapabilities(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "QueryIoRingCapabilities[calib_scratch_zero_len]");
    // kernelbase!QueryMemoryResourceNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryMemoryResourceNotification(InvalidHandle<HANDLE>(), bank.OutLen<std::int32_t*>(1U, 0ULL)), 0x0ULL, false, 0x6U, "QueryMemoryResourceNotification[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryMemoryResourceNotification(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "QueryMemoryResourceNotification[calib_invalid_handle_scratch]");
    // kernelbase!QueryOptionalDelayLoadedAPI
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryOptionalDelayLoadedAPI(bank.LiveModule<HMODULE>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7EU, "QueryOptionalDelayLoadedAPI[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryOptionalDelayLoadedAPI(bank.LiveModule<HMODULE>(), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7EU, "QueryOptionalDelayLoadedAPI[sized_scratch_buf]");
    // kernelbase!QueryPartitionInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryPartitionInformation(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "QueryPartitionInformation[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryPartitionInformation(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "QueryPartitionInformation[calib_invalid_handle_zero]");
    // kernelbase!QueryProcessAffinityUpdateMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryProcessAffinityUpdateMode(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "QueryProcessAffinityUpdateMode[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryProcessAffinityUpdateMode(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "QueryProcessAffinityUpdateMode[invalid_handle_scratch]");
    // kernelbase!QueryProcessCycleTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryProcessCycleTime(InvalidHandle<HANDLE>(), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x6U, "QueryProcessCycleTime[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryProcessCycleTime(InvalidHandle<HANDLE>(), bank.Scratch<std::uint64_t*>(1U)), 0x0ULL, false, 0x6U, "QueryProcessCycleTime[invalid_handle_scratch]");
    // kernelbase!QueryProtectedPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryProtectedPolicy(InvalidGuidPtr<const GUID*>(), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x490U, "QueryProtectedPolicy[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryProtectedPolicy(FromBits<const GUID*>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x490U, "QueryProtectedPolicy[calib_null_zero]");
    // kernelbase!QuerySecurityAccessMask
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuerySecurityAccessMask(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x0U, "QuerySecurityAccessMask[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuerySecurityAccessMask(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "QuerySecurityAccessMask[calib_scratch_zero_len]");
    // kernelbase!QueryStateAtomValueInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryStateAtomValueInfo(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "QueryStateAtomValueInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryStateAtomValueInfo(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "QueryStateAtomValueInfo[calib_scalar_neg42]");
    // kernelbase!QueryStateContainerItemInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryStateContainerItemInfo(FromBits<void*>(0ULL), bank.Scratch<char*>(1U), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "QueryStateContainerItemInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryStateContainerItemInfo(FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "QueryStateContainerItemInfo[calib_null_zero]");
    // kernelbase!QueryThreadCycleTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryThreadCycleTime(InvalidHandle<HANDLE>(), bank.Scratch<std::uint64_t*>(1U)), 0x0ULL, false, 0x6U, "QueryThreadCycleTime[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryThreadCycleTime(InvalidHandle<HANDLE>(), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x6U, "QueryThreadCycleTime[calib_invalid_handle_zero]");
    // kernelbase!QueryThreadpoolStackInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryThreadpoolStackInformation(FromBits<PTP_POOL>(1ULL), FromBits<PTP_POOL_STACK_INFORMATION>(0ULL)), 0x0ULL, false, 0x57U, "QueryThreadpoolStackInformation[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryThreadpoolStackInformation(bank.Scratch<PTP_POOL>(0U), bank.Scratch<PTP_POOL_STACK_INFORMATION>(1U)), 0x0ULL, false, 0x6U, "QueryThreadpoolStackInformation[calib_NullOrEmpty]");
    // kernelbase!QueryVirtualMemoryInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryVirtualMemoryInformation(InvalidHandle<HANDLE>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(5U, 0ULL)), 0x0ULL, false, 0x18U, "QueryVirtualMemoryInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryVirtualMemoryInformation(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(5U, 0ULL)), 0x0ULL, false, 0x18U, "QueryVirtualMemoryInformation[invalid_handle_scratch]");
    // kernelbase!QueryWorkingSet
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryWorkingSet(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "QueryWorkingSet[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryWorkingSet(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "QueryWorkingSet[invalid_handle_scratch]");
    // kernelbase!QueryWorkingSetEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryWorkingSetEx(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "QueryWorkingSetEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryWorkingSetEx(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "QueryWorkingSetEx[null_zero]");
    // kernelbase!QuirkGetData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkGetData(FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkGetData[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkGetData(FromBits<std::int32_t>(2ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkGetData[arg0_two]");
    // kernelbase!QuirkGetData2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkGetData2(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkGetData2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkGetData2(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkGetData2[calib_NullOrEmpty]");
    // kernelbase!QuirkIsEnabled2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabled2(FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x1ULL, false, 0x0U, "QuirkIsEnabled2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabled2(FromBits<std::uint32_t>(1ULL), FromBits<HANDLE>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x1ULL, false, 0x0U, "QuirkIsEnabled2[null_ptr_flag1]");
    // kernelbase!QuirkIsEnabledForPackage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForPackage(FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForPackage[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForPackage(FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForPackage[null_ptr_flag1]");
    // kernelbase!QuirkIsEnabledForPackage2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForPackage2(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint64_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t*>(0ULL)), 0x80070490ULL, false, 0x0U, "QuirkIsEnabledForPackage2[null_ptr_invalid_flag]");
    // kernelbase!QuirkIsEnabledForPackage3
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForPackage3(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForPackage3[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForPackage3(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForPackage3[null_ptr_flag1]");
    // kernelbase!QuirkIsEnabledForPackage4
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForPackage4(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForPackage4[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForPackage4(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForPackage4[null_ptr_flag1]");
    // kernelbase!QuirkIsEnabledForProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForProcess(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForProcess[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForProcess(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForProcess[null_ptr_flag1]");
}

TEST(Func_Cap3_KernelBase, Group_30)
{
    RaiiBank bank;
    // kernelbase!ReOpenFile
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeReOpenFile(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "ReOpenFile[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeReOpenFile(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "ReOpenFile[calib_inv_h_scratch]");
    // kernelbase!ReadDirectoryChangesExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadDirectoryChangesExW(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<OVERLAPPED*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "ReadDirectoryChangesExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadDirectoryChangesExW(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.Scratch<OVERLAPPED*>(6U), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "ReadDirectoryChangesExW[invalid_handle_scratch]");
    // kernelbase!ReadDirectoryChangesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadDirectoryChangesW(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<OVERLAPPED*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "ReadDirectoryChangesW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadDirectoryChangesW(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.Scratch<OVERLAPPED*>(6U), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "ReadDirectoryChangesW[invalid_handle_scratch]");
    // kernelbase!ReadProcessMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadProcessMemory(InvalidHandle<HANDLE>(), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(4U, 0ULL)), 0x1ULL, false, 0x0U, "ReadProcessMemory[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadProcessMemory(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(4U, 0ULL)), 0x1ULL, false, 0x0U, "ReadProcessMemory[invalid_handle_scratch]");
    // kernelbase!ReadStateAtomValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadStateAtomValue(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<char>(0ULL)), 0x0ULL, false, 0x6U, "ReadStateAtomValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadStateAtomValue(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<char>(0ULL)), 0x0ULL, false, 0x57U, "ReadStateAtomValue[arg0_one]");
    // kernelbase!ReadStateContainerValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadStateContainerValue(FromBits<std::uintptr_t>(0ULL), bank.Scratch<char*>(1U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "ReadStateContainerValue[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadStateContainerValue(FromBits<std::uintptr_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "ReadStateContainerValue[null_zero]");
    // kernelbase!ReclaimVirtualMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReclaimVirtualMemory(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::size_t>(kScratchBytes)), 0x57ULL, false, 0x0U, "ReclaimVirtualMemory[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReclaimVirtualMemory(bank.Scratch<const void*>(0U), FromBits<std::size_t>(0ULL)), 0x57ULL, false, 0x0U, "ReclaimVirtualMemory[invalid_handle_scratch]");
    // kernelbase!RecordFeatureUsage2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRecordFeatureUsage2(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "RecordFeatureUsage2[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRecordFeatureUsage2(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "RecordFeatureUsage2[invalid_handle_scratch]");
    // kernelbase!RefreshPackageInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRefreshPackageInfo(bank.Scratch<wchar_t*>(0U)), 0x80073D54ULL, false, 0x0U, "RefreshPackageInfo[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRefreshPackageInfo(FromBits<wchar_t*>(1ULL)), 0x80073D54ULL, false, 0x0U, "RefreshPackageInfo[arg0_one]");
    // kernelbase!RefreshPolicyExInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRefreshPolicyExInternal(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "RefreshPolicyExInternal[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRefreshPolicyExInternal(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "RefreshPolicyExInternal[alt_flags_invalid]");
    // kernelbase!RefreshPolicyInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRefreshPolicyInternal(FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "RefreshPolicyInternal[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRefreshPolicyInternal(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "RefreshPolicyInternal[alt_flags_invalid]");
    // kernelbase!RegCloseKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCloseKey(FromBits<HKEY>(0ULL)), 0x6ULL, false, 0x0U, "RegCloseKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCloseKey(InvalidHandle<HKEY>()), 0x6ULL, false, 0x0U, "RegCloseKey[calib_invalid_handle_zero]");
    // kernelbase!RegCopyTreeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCopyTreeW(InvalidHandle<HKEY>(), FromBits<const wchar_t*>(0ULL), InvalidHandle<HKEY>()), 0x6ULL, false, 0x0U, "RegCopyTreeW[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCopyTreeW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), InvalidHandle<HKEY>()), 0x6ULL, false, 0x0U, "RegCopyTreeW[calib_invalid_handle_scratch]");
    // kernelbase!RegCreateKeyExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x3F2ULL, false, 0x0U, "RegCreateKeyExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegCreateKeyExA[null_ptr_flag1]");
    // kernelbase!RegCreateKeyExInternalA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExInternalA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<HANDLE>(0ULL)), 0x3F2ULL, false, 0x0U, "RegCreateKeyExInternalA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExInternalA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<HANDLE>(0ULL)), 0x57ULL, false, 0x0U, "RegCreateKeyExInternalA[null_ptr_flag1]");
    // kernelbase!RegCreateKeyExInternalW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExInternalW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<HANDLE>(0ULL)), 0x3F2ULL, false, 0x0U, "RegCreateKeyExInternalW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExInternalW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<HANDLE>(0ULL)), 0x57ULL, false, 0x0U, "RegCreateKeyExInternalW[null_ptr_flag1]");
    // kernelbase!RegCreateKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x3F2ULL, false, 0x0U, "RegCreateKeyExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegCreateKeyExW[null_ptr_flag1]");
    // kernelbase!RegDeleteKeyExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "RegDeleteKeyExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExA(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteKeyExA[calib_inv_h_scratch]");
    // kernelbase!RegDeleteKeyExInternalA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExInternalA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL)), 0x57ULL, false, 0x0U, "RegDeleteKeyExInternalA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExInternalA(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), 0x6ULL, false, 0x0U, "RegDeleteKeyExInternalA[calib_inv_h_scratch]");
    // kernelbase!RegDeleteKeyExInternalW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExInternalW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL)), 0x57ULL, false, 0x0U, "RegDeleteKeyExInternalW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExInternalW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), 0x6ULL, false, 0x0U, "RegDeleteKeyExInternalW[calib_inv_h_scratch]");
    // kernelbase!RegDeleteKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "RegDeleteKeyExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteKeyExW[calib_inv_h_scratch]");
    // kernelbase!RegDeleteKeyValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyValueA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteKeyValueA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyValueA(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x6ULL, false, 0x0U, "RegDeleteKeyValueA[calib_inv_h_scratch]");
    // kernelbase!RegDeleteKeyValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyValueW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteKeyValueW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyValueW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x6ULL, false, 0x0U, "RegDeleteKeyValueW[calib_inv_h_scratch]");
    // kernelbase!RegDeleteTreeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteTreeA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteTreeA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteTreeA(FromBits<HKEY>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0x6ULL, false, 0x0U, "RegDeleteTreeA[null_first_out_scratch]");
    // kernelbase!RegDeleteTreeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteTreeW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteTreeW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteTreeW(FromBits<HKEY>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x6ULL, false, 0x0U, "RegDeleteTreeW[null_first_out_scratch]");
}

TEST(Func_Cap3_KernelBase, Group_31)
{
    RaiiBank bank;
    // kernelbase!RegDeleteValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteValueA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteValueA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteValueA(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi)), 0x6ULL, false, 0x0U, "RegDeleteValueA[calib_inv_h_scratch]");
    // kernelbase!RegDeleteValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteValueW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteValueW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteValueW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide)), 0x6ULL, false, 0x0U, "RegDeleteValueW[calib_inv_h_scratch]");
    // kernelbase!RegDisablePredefinedCacheEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDisablePredefinedCacheEx(), 0x0ULL, false, 0x0U, "RegDisablePredefinedCacheEx[zero_arg_idempotent]");
    // kernelbase!RegEnumKeyExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyExA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.Scratch<char*>(5U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes), bank.SizedStruct<FILETIME*>(7U, 64U)), 0x57ULL, false, 0x0U, "RegEnumKeyExA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyExA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.Scratch<char*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.SizedStruct<FILETIME*>(7U, 32U)), 0x57ULL, false, 0x0U, "RegEnumKeyExA[calib_inv_h_sized32]");
    // kernelbase!RegEnumKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyExW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.Scratch<wchar_t*>(5U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes), bank.SizedStruct<FILETIME*>(7U, 64U)), 0x57ULL, false, 0x0U, "RegEnumKeyExW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyExW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.Scratch<wchar_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.SizedStruct<FILETIME*>(7U, 32U)), 0x57ULL, false, 0x0U, "RegEnumKeyExW[calib_inv_h_sized32]");
    // kernelbase!RegEnumValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumValueA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.SizedStruct<std::uint32_t*>(5U, 64U), bank.SizedStruct<std::uint8_t*>(6U, 64U), bank.OutLen<std::uint32_t*>(7U, kScratchBytes)), 0x57ULL, false, 0x0U, "RegEnumValueA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumValueA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.SizedStruct<std::uint32_t*>(5U, 32U), bank.SizedStruct<std::uint8_t*>(6U, 32U), bank.OutLen<std::uint32_t*>(7U, 0ULL)), 0x57ULL, false, 0x0U, "RegEnumValueA[calib_inv_h_sized32]");
    // kernelbase!RegEnumValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumValueW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.SizedStruct<std::uint32_t*>(5U, 64U), bank.SizedStruct<std::uint8_t*>(6U, 64U), bank.OutLen<std::uint32_t*>(7U, kScratchBytes)), 0x57ULL, false, 0x0U, "RegEnumValueW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumValueW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.SizedStruct<std::uint32_t*>(5U, 32U), bank.SizedStruct<std::uint8_t*>(6U, 32U), bank.OutLen<std::uint32_t*>(7U, 0ULL)), 0x57ULL, false, 0x0U, "RegEnumValueW[calib_inv_h_sized32]");
    // kernelbase!RegGetKeySecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegGetKeySecurity(FromBits<HKEY>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegGetKeySecurity[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegGetKeySecurity(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x6ULL, false, 0x0U, "RegGetKeySecurity[calib_invalid_handle_scratch]");
    // kernelbase!RegGetValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegGetValueA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegGetValueA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegGetValueA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x57ULL, false, 0x0U, "RegGetValueA[calib_invalid_handle_scratch]");
    // kernelbase!RegGetValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegGetValueW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegGetValueW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegGetValueW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x57ULL, false, 0x0U, "RegGetValueW[calib_invalid_handle_scratch]");
    // kernelbase!RegKrnGetAppKeyLoaded
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegKrnGetAppKeyLoaded(), 0x0ULL, false, 0x0U, "RegKrnGetAppKeyLoaded[zero_arg_idempotent]");
    // kernelbase!RegKrnGetTermsrvRegistryExtensionFlags
    { const auto f1 = API::InvokeRegKrnGetTermsrvRegistryExtensionFlags(); const auto f2 = API::InvokeRegKrnGetTermsrvRegistryExtensionFlags(); ASSERT_TRUE(f1.has_value()); ASSERT_TRUE(f2.has_value()); EXPECT_EQ(*f1, *f2); EXPECT_EQ((static_cast<std::uint64_t>(*f1) & ~0xFFFFFFFFULL), 0ULL); }
    // kernelbase!RegKrnSetDllHasThreadStateGlobal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegKrnSetDllHasThreadStateGlobal(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "RegKrnSetDllHasThreadStateGlobal[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegKrnSetDllHasThreadStateGlobal(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "RegKrnSetDllHasThreadStateGlobal[alt_flags_invalid]");
    // kernelbase!RegKrnSetTermsrvRegistryExtensionFlags
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegKrnSetTermsrvRegistryExtensionFlags(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "RegKrnSetTermsrvRegistryExtensionFlags[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegKrnSetTermsrvRegistryExtensionFlags(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "RegKrnSetTermsrvRegistryExtensionFlags[alt_flags_invalid]");
    // kernelbase!RegNotifyChangeKeyValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegNotifyChangeKeyValue(FromBits<HKEY>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegNotifyChangeKeyValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegNotifyChangeKeyValue(InvalidHandle<HKEY>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegNotifyChangeKeyValue[calib_invalid_handle_scratch]");
    // kernelbase!RegOpenCurrentUser
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeRegOpenCurrentUser(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<HKEY*>(1U)), { 0x5ULL, 0x57ULL }, "RegOpenCurrentUser[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenCurrentUser(FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(1U)), 0x5ULL, false, 0x0U, "RegOpenCurrentUser[invalid_handle_scratch]");
    // kernelbase!RegOpenKeyExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExA(bank.LiveRegKey<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL)), 0x57ULL, false, 0x0U, "RegOpenKeyExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(4U)), 0x6ULL, false, 0x0U, "RegOpenKeyExA[invalid_handle_scratch]");
    // kernelbase!RegOpenKeyExInternalA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExInternalA(bank.LiveRegKey<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL), InvalidHandle<HANDLE>()), 0x57ULL, false, 0x0U, "RegOpenKeyExInternalA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExInternalA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HANDLE*>(4U), InvalidHandle<HANDLE>()), 0x6ULL, false, 0x0U, "RegOpenKeyExInternalA[invalid_handle_scratch]");
    // kernelbase!RegOpenKeyExInternalW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExInternalW(bank.LiveRegKey<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL), InvalidHandle<HANDLE>()), 0x57ULL, false, 0x0U, "RegOpenKeyExInternalW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExInternalW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HANDLE*>(4U), InvalidHandle<HANDLE>()), 0x6ULL, false, 0x0U, "RegOpenKeyExInternalW[invalid_handle_scratch]");
    // kernelbase!RegOpenKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExW(bank.LiveRegKey<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL)), 0x57ULL, false, 0x0U, "RegOpenKeyExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(4U)), 0x6ULL, false, 0x0U, "RegOpenKeyExW[invalid_handle_scratch]");
    // kernelbase!RegOpenUserClassesRoot
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenUserClassesRoot(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<HKEY*>(3U, 64U)), 0x6ULL, false, 0x0U, "RegOpenUserClassesRoot[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenUserClassesRoot(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<HKEY*>(3U, 32U)), 0x6ULL, false, 0x0U, "RegOpenUserClassesRoot[calib_inv_h_sized32]");
    // kernelbase!RegQueryInfoKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryInfoKeyA(InvalidHandle<HKEY>(), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.OutLen<std::uint32_t*>(9U, 0ULL), bank.OutLen<std::uint32_t*>(10U, 0ULL), bank.Scratch<void*>(11U)), 0x57ULL, false, 0x0U, "RegQueryInfoKeyA[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryInfoKeyA(InvalidHandle<HKEY>(), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<std::uint32_t*>(7U), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.OutLen<std::uint32_t*>(9U, 0ULL), bank.OutLen<std::uint32_t*>(10U, 0ULL), bank.Scratch<void*>(11U)), 0x57ULL, false, 0x0U, "RegQueryInfoKeyA[calib_invalid_handle_scratch]");
    // kernelbase!RegQueryInfoKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryInfoKeyW(InvalidHandle<HKEY>(), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.OutLen<std::uint32_t*>(9U, 0ULL), bank.OutLen<std::uint32_t*>(10U, 0ULL), bank.Scratch<FILETIME*>(11U)), 0x57ULL, false, 0x0U, "RegQueryInfoKeyW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryInfoKeyW(InvalidHandle<HKEY>(), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<std::uint32_t*>(7U), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.OutLen<std::uint32_t*>(9U, 0ULL), bank.OutLen<std::uint32_t*>(10U, 0ULL), bank.Scratch<FILETIME*>(11U)), 0x57ULL, false, 0x0U, "RegQueryInfoKeyW[calib_invalid_handle_scratch]");
    // kernelbase!RegQueryMultipleValuesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryMultipleValuesA(FromBits<HKEY>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegQueryMultipleValuesA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryMultipleValuesA(InvalidHandle<HKEY>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x6ULL, false, 0x0U, "RegQueryMultipleValuesA[calib_InvalidHandle]");
    // kernelbase!RegQueryMultipleValuesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryMultipleValuesW(FromBits<HKEY>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegQueryMultipleValuesW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryMultipleValuesW(InvalidHandle<HKEY>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x6ULL, false, 0x0U, "RegQueryMultipleValuesW[calib_InvalidHandle]");
}

TEST(Func_Cap3_KernelBase, Group_32)
{
    RaiiBank bank;
    // kernelbase!RegQueryValueExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryValueExA(InvalidHandle<HKEY>(), FromPtr<const char*>(kNonexistentAnsi), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint8_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x57ULL, false, 0x0U, "RegQueryValueExA[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryValueExA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint8_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x57ULL, false, 0x0U, "RegQueryValueExA[calib_invalid_handle_scratch]");
    // kernelbase!RegQueryValueExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryValueExW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kNonexistentWide), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint8_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x57ULL, false, 0x0U, "RegQueryValueExW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryValueExW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint8_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x57ULL, false, 0x0U, "RegQueryValueExW[calib_invalid_handle_scratch]");
    // kernelbase!RegisterApplicationRestart
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterApplicationRestart(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "RegisterApplicationRestart[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterApplicationRestart(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "RegisterApplicationRestart[null_ptr_flag1]");
    // kernelbase!RegisterGPNotificationInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterGPNotificationInternal(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "RegisterGPNotificationInternal[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterGPNotificationInternal(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "RegisterGPNotificationInternal[null_ptr_flag1]");
    // kernelbase!RegisterStateChangeNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterStateChangeNotification(FromBits<std::uint16_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "RegisterStateChangeNotification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterStateChangeNotification(FromBits<std::uint16_t*>(0ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x6U, "RegisterStateChangeNotification[null_ptr_flag1]");
    // kernelbase!RegisterStateLock
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterStateLock(FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "RegisterStateLock[null_zero]");
    // kernelbase!RegisterTraceGuidsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTraceGuidsW(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x57U, "RegisterTraceGuidsW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTraceGuidsW(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x57U, "RegisterTraceGuidsW[null_ptr_flag1]");
    // kernelbase!ReleasePackagedDataForFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleasePackagedDataForFile(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "ReleasePackagedDataForFile[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleasePackagedDataForFile(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "ReleasePackagedDataForFile[null_zero]");
    // kernelbase!ReleasePseudoConsole
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleasePseudoConsole(FromBits<HPCON>(0ULL)), 0x80070057ULL, false, 0x0U, "ReleasePseudoConsole[null_zero]");
    // kernelbase!ReleaseStateLock
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleaseStateLock(FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "ReleaseStateLock[null_zero]");
    // kernelbase!RemapPredefinedHandleInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemapPredefinedHandleInternal(InvalidHandle<std::int32_t>(), InvalidHandle<HANDLE>()), 0xC0000008ULL, false, 0x0U, "RemapPredefinedHandleInternal[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemapPredefinedHandleInternal(FromBits<std::int32_t>(0ULL), FromBits<HANDLE>(0ULL)), 0xC0000008ULL, false, 0x0U, "RemapPredefinedHandleInternal[null_zero]");
    // kernelbase!RemoveExtensionProgIds
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveExtensionProgIds(FromBits<std::uint16_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "RemoveExtensionProgIds[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveExtensionProgIds(FromBits<std::uint16_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "RemoveExtensionProgIds[null_zero]");
    // kernelbase!RemovePackageDependency
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemovePackageDependency(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "RemovePackageDependency[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemovePackageDependency(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "RemovePackageDependency[null_zero]");
    // kernelbase!RemovePackageStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemovePackageStatus(FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "RemovePackageStatus[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemovePackageStatus(FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "RemovePackageStatus[null_zero]");
    // kernelbase!RemovePackageStatusForUser
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemovePackageStatusForUser(FromBits<std::uintptr_t>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "RemovePackageStatusForUser[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemovePackageStatusForUser(FromBits<std::uintptr_t>(1ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "RemovePackageStatusForUser[null_ptr_flag1]");
    // kernelbase!ResetEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResetEvent(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "ResetEvent[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResetEvent(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "ResetEvent[calib_invalid_handle_zero]");
    // kernelbase!ResetState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResetState(FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "ResetState[null_zero]");
    // kernelbase!ResetWriteWatch
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResetWriteWatch(FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "ResetWriteWatch[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResetWriteWatch(FromBits<void*>(0ULL), FromBits<std::size_t>(1ULL)), 0xFFFFFFFFULL, false, 0x57U, "ResetWriteWatch[null_ptr_flag1]");
    // kernelbase!ResizePseudoConsole
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResizePseudoConsole(bank.Scratch<HPCON>(0U), FromBits<COORD>(kScratchBytes)), 0x80070006ULL, false, 0x6U, "ResizePseudoConsole[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResizePseudoConsole(bank.Scratch<HPCON>(0U), FromBits<COORD>(0ULL)), 0x80070006ULL, false, 0x6U, "ResizePseudoConsole[invalid_handle_scratch]");
    // kernelbase!ResolveDelayLoadedAPI
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResolveDelayLoadedAPI(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "ResolveDelayLoadedAPI[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResolveDelayLoadedAPI(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "ResolveDelayLoadedAPI[alt_flags_1]");
    // kernelbase!ResolveDelayLoadsFromDll
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResolveDelayLoadsFromDll(FromBits<void*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL)), 0xC0000135ULL, false, 0x0U, "ResolveDelayLoadsFromDll[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResolveDelayLoadsFromDll(bank.Scratch<void*>(0U), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), 0xC0000135ULL, false, 0x0U, "ResolveDelayLoadsFromDll[invalid_handle_scratch]");
    // kernelbase!ResumeThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResumeThread(FromBits<HANDLE>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "ResumeThread[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResumeThread(FromBits<HANDLE>(1ULL)), 0xFFFFFFFFULL, false, 0x6U, "ResumeThread[arg0_one]");
    // kernelbase!SHCoCreateInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCoCreateInstance(FromPtr<const wchar_t*>(kAlphaWide), InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(2U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x800401F3ULL, false, 0x0U, "SHCoCreateInstance[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCoCreateInstance(FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(2U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x800401F3ULL, false, 0x0U, "SHCoCreateInstance[invalid_handle_scratch]");
    // kernelbase!SHExpandEnvironmentStringsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHExpandEnvironmentStringsA(FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHExpandEnvironmentStringsA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHExpandEnvironmentStringsA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHExpandEnvironmentStringsA[invalid_handle_scratch]");
    // kernelbase!SHExpandEnvironmentStringsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHExpandEnvironmentStringsW(FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "SHExpandEnvironmentStringsW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHExpandEnvironmentStringsW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "SHExpandEnvironmentStringsW[invalid_handle_scratch]");
}

TEST(Func_Cap3_KernelBase, Group_33)
{
    RaiiBank bank;
    // kernelbase!SHLoadIndirectStringInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHLoadIndirectStringInternal(FromBits<const std::uint16_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x80070057ULL, false, 0x0U, "SHLoadIndirectStringInternal[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHLoadIndirectStringInternal(bank.Scratch<const std::uint16_t*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x0U, "SHLoadIndirectStringInternal[invalid_handle_scratch]");
    // kernelbase!SHRegCreateUSKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegCreateUSKeyA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x57U, "SHRegCreateUSKeyA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegCreateUSKeyA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x57U, "SHRegCreateUSKeyA[null_ptr_flag1]");
    // kernelbase!SHRegCreateUSKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegCreateUSKeyW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegCreateUSKeyW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegCreateUSKeyW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x0U, "SHRegCreateUSKeyW[null_ptr_flag1]");
    // kernelbase!SHRegDeleteEmptyUSKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteEmptyUSKeyA(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x57U, "SHRegDeleteEmptyUSKeyA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteEmptyUSKeyA(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x57U, "SHRegDeleteEmptyUSKeyA[null_ptr_flag1]");
    // kernelbase!SHRegDeleteEmptyUSKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteEmptyUSKeyW(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegDeleteEmptyUSKeyW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteEmptyUSKeyW(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x0U, "SHRegDeleteEmptyUSKeyW[null_ptr_flag1]");
    // kernelbase!SHRegDeleteUSValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteUSValueA(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x57U, "SHRegDeleteUSValueA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteUSValueA(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x57U, "SHRegDeleteUSValueA[null_ptr_flag1]");
    // kernelbase!SHRegDeleteUSValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteUSValueW(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegDeleteUSValueW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteUSValueW(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x0U, "SHRegDeleteUSValueW[null_ptr_flag1]");
    // kernelbase!SHRegEnumUSKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSKeyA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSKeyA[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSKeyA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSKeyA[calib_typed_scratch]");
    // kernelbase!SHRegEnumUSKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSKeyW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSKeyW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSKeyW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSKeyW[calib_typed_scratch]");
    // kernelbase!SHRegEnumUSValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSValueA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.Scratch<std::uint32_t*>(4U), bank.SizedStruct<void*>(5U, 256U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSValueA[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSValueA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint32_t*>(4U), bank.SizedStruct<void*>(5U, 256U), bank.OutLen<std::uint32_t*>(6U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSValueA[calib_typed_scratch]");
    // kernelbase!SHRegEnumUSValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSValueW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.Scratch<std::uint32_t*>(4U), bank.SizedStruct<void*>(5U, 256U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSValueW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSValueW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint32_t*>(4U), bank.SizedStruct<void*>(5U, 256U), bank.OutLen<std::uint32_t*>(6U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSValueW[calib_typed_scratch]");
    // kernelbase!SHRegGetBoolUSValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetBoolUSValueA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "SHRegGetBoolUSValueA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetBoolUSValueA(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHRegGetBoolUSValueA[calib_typed_alpha_cap256]");
    // kernelbase!SHRegGetBoolUSValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetBoolUSValueW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHRegGetBoolUSValueW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetBoolUSValueW(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHRegGetBoolUSValueW[calib_typed_alpha_cap256]");
    // kernelbase!SHRegGetUSValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetUSValueA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x57U, "SHRegGetUSValueA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetUSValueA(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<std::uint32_t*>(2U), bank.SizedStruct<void*>(3U, 256U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(6U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "SHRegGetUSValueA[calib_typed_alpha_cap256]");
    // kernelbase!SHRegGetUSValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetUSValueW(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::uint32_t*>(2U), bank.SizedStruct<void*>(3U, 256U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(6U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "SHRegGetUSValueW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetUSValueW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<std::uint32_t*>(2U), bank.SizedStruct<void*>(3U, 256U), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(6U, 256U), FromBits<std::uint32_t>(16ULL)), 0x2ULL, false, 0x0U, "SHRegGetUSValueW[calib_typed_scratch]");
    // kernelbase!SHRegOpenUSKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegOpenUSKeyA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegOpenUSKeyA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegOpenUSKeyA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegOpenUSKeyA[invalid_handle_scratch]");
    // kernelbase!SHRegOpenUSKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegOpenUSKeyW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegOpenUSKeyW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegOpenUSKeyW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegOpenUSKeyW[invalid_handle_scratch]");
    // kernelbase!SHRegQueryInfoUSKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryInfoUSKeyA(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegQueryInfoUSKeyA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryInfoUSKeyA(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<std::uint32_t*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegQueryInfoUSKeyA[calib_typed_alpha_cap256]");
    // kernelbase!SHRegQueryInfoUSKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryInfoUSKeyW(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegQueryInfoUSKeyW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryInfoUSKeyW(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<std::uint32_t*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegQueryInfoUSKeyW[calib_typed_alpha_cap256]");
    // kernelbase!SHRegQueryUSValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryUSValueA(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegQueryUSValueA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryUSValueA(bank.Scratch<void*>(0U), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<std::uint32_t*>(2U), bank.SizedStruct<void*>(3U, 256U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(6U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "SHRegQueryUSValueA[calib_typed_alpha_cap256]");
    // kernelbase!SHRegQueryUSValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryUSValueW(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegQueryUSValueW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryUSValueW(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::uint32_t*>(2U), bank.SizedStruct<void*>(3U, 256U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(6U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "SHRegQueryUSValueW[calib_typed_alpha_cap256]");
    // kernelbase!SHRegSetUSValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegSetUSValueA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x57U, "SHRegSetUSValueA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegSetUSValueA(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegSetUSValueA[calib_typed_alpha_cap256]");
    // kernelbase!SHRegSetUSValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegSetUSValueW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegSetUSValueW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegSetUSValueW(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegSetUSValueW[calib_typed_alpha_cap256]");
    // kernelbase!SHRegWriteUSValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegWriteUSValueA(bank.Scratch<void*>(0U), FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegWriteUSValueA[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegWriteUSValueA(bank.Scratch<void*>(0U), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegWriteUSValueA[calib_typed_scratch]");
    // kernelbase!SHRegWriteUSValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegWriteUSValueW(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegWriteUSValueW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegWriteUSValueW(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegWriteUSValueW[calib_typed_scratch]");
}

TEST(Func_Cap3_KernelBase, Group_34)
{
    RaiiBank bank;
    // kernelbase!SaveAlternatePackageRootPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaveAlternatePackageRootPath(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x80004001U, "SaveAlternatePackageRootPath[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaveAlternatePackageRootPath(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x80004001U, "SaveAlternatePackageRootPath[alt_flags_invalid]");
    // kernelbase!SaveStateRootFolderPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaveStateRootFolderPath(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x80004001U, "SaveStateRootFolderPath[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaveStateRootFolderPath(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x80004001U, "SaveStateRootFolderPath[alt_flags_invalid]");
    // kernelbase!SearchPathA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSearchPathA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<char**>(0ULL)), 0x0ULL, false, 0x2U, "SearchPathA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSearchPathA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(4U), bank.Scratch<char**>(5U)), 0x0ULL, false, 0x57U, "SearchPathA[invalid_handle_scratch]");
    // kernelbase!SearchPathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSearchPathW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x2U, "SearchPathW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSearchPathW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x57U, "SearchPathW[invalid_handle_scratch]");
    // kernelbase!SetCachedSigningLevel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCachedSigningLevel(FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.LiveFile<HANDLE>()), 0x0ULL, false, 0x57U, "SetCachedSigningLevel[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCachedSigningLevel(FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x57U, "SetCachedSigningLevel[null_zero]");
    // kernelbase!SetCommBreak
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCommBreak(bank.LiveFile<HANDLE>()), 0x0ULL, false, 0x57U, "SetCommBreak[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCommBreak(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "SetCommBreak[null_zero]");
    // kernelbase!SetCommMask
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCommMask(bank.LiveFile<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetCommMask[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCommMask(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetCommMask[null_zero]");
    // kernelbase!SetCommState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCommState(FromBits<HANDLE>(0ULL), FromBits<DCB*>(0ULL)), 0x0ULL, false, 0x6U, "SetCommState[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCommState(InvalidHandle<HANDLE>(), FromBits<DCB*>(0ULL)), 0x0ULL, false, 0x6U, "SetCommState[calib_invalid_handle_zero]");
    // kernelbase!SetExtensionProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetExtensionProperty(FromBits<std::uint16_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "SetExtensionProperty[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetExtensionProperty(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<wchar_t*>(1U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(3U), bank.Scratch<const std::uint16_t*>(4U), bank.Scratch<const std::uint8_t*>(5U)), 0x80070057ULL, false, 0x0U, "SetExtensionProperty[invalid_handle_scratch]");
    // kernelbase!SetHandleInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetHandleInformation(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "SetHandleInformation[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetHandleInformation(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetHandleInformation[null_zero]");
    // kernelbase!SetIoRingCompletionEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetIoRingCompletionEvent(FromBits<void*>(0ULL), bank.LiveEvent<HANDLE>()), 0x80070006ULL, false, 0x0U, "SetIoRingCompletionEvent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetIoRingCompletionEvent(bank.Scratch<void*>(0U), InvalidHandle<HANDLE>()), 0x80070006ULL, false, 0x0U, "SetIoRingCompletionEvent[invalid_handle_scratch]");
    // kernelbase!SetKernelObjectSecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetKernelObjectSecurity(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x3E6U, "SetKernelObjectSecurity[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetKernelObjectSecurity(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x3E6U, "SetKernelObjectSecurity[null_ptr_flag1]");
    // kernelbase!SetLastConsoleEventActive
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLastConsoleEventActive(), 0xC0074001ULL, false, 0x0U, "SetLastConsoleEventActive[zero_arg_idempotent]");
    // kernelbase!SetProcessAffinityUpdateMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProcessAffinityUpdateMode(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetProcessAffinityUpdateMode[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProcessAffinityUpdateMode(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "SetProcessAffinityUpdateMode[null_ptr_flag1]");
    // kernelbase!SetProcessDefaultCpuSetMasks
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProcessDefaultCpuSetMasks(FromBits<HANDLE>(0ULL), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL)), 0x0ULL, false, 0x6U, "SetProcessDefaultCpuSetMasks[null_zero]");
    // kernelbase!SetProcessGroupAffinity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProcessGroupAffinity(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x3E6U, "SetProcessGroupAffinity[null_zero]");
    // kernelbase!SetProtocolProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProtocolProperty(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), bank.SizedStruct<const std::uint16_t*>(3U, 256U), bank.SizedStruct<const std::uint8_t*>(4U, 256U)), 0x80070057ULL, false, 0x0U, "SetProtocolProperty[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProtocolProperty(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), bank.Scratch<const std::uint16_t*>(3U), bank.Scratch<const std::uint8_t*>(4U)), 0x80070057ULL, false, 0x0U, "SetProtocolProperty[invalid_handle_scratch]");
    // kernelbase!SetRoamingLastObservedChangeTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetRoamingLastObservedChangeTime(FromBits<std::uint16_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "SetRoamingLastObservedChangeTime[null_zero]");
    // kernelbase!SetSecurityDescriptorControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetSecurityDescriptorControl(FromBits<void*>(0ULL), FromBits<std::uint16_t>(1ULL), FromBits<std::uint16_t>(1ULL)), 0x0ULL, false, 0x57U, "SetSecurityDescriptorControl[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetSecurityDescriptorControl(FromBits<void*>(0ULL), FromBits<std::uint16_t>(2ULL), FromBits<std::uint16_t>(2ULL)), 0x0ULL, false, 0x57U, "SetSecurityDescriptorControl[null_ptr_flag2]");
    // kernelbase!SetStateVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetStateVersion(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetStateVersion[null_zero]");
    // kernelbase!SetThreadContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetThreadContext(FromBits<HANDLE>(0ULL), FromBits<const CONTEXT*>(0ULL)), 0x0ULL, false, 0x6U, "SetThreadContext[null_zero]");
    // kernelbase!SetThreadPreferredUILanguages2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetThreadPreferredUILanguages2(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SetThreadPreferredUILanguages2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetThreadPreferredUILanguages2(FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "SetThreadPreferredUILanguages2[null_ptr_flag1]");
    // kernelbase!SetThreadSelectedCpuSetMasks
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetThreadSelectedCpuSetMasks(FromBits<HANDLE>(0ULL), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL)), 0x0ULL, false, 0x6U, "SetThreadSelectedCpuSetMasks[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetThreadSelectedCpuSetMasks(InvalidHandle<HANDLE>(), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL)), 0x0ULL, false, 0x6U, "SetThreadSelectedCpuSetMasks[calib_invalid_handle_zero]");
    // kernelbase!SetTokenInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTokenInformation(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetTokenInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTokenInformation(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "SetTokenInformation[null_ptr_flag1]");
    // kernelbase!SetWaitableTimer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWaitableTimer(FromBits<HANDLE>(0ULL), FromBits<const LARGE_INTEGER*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetWaitableTimer[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWaitableTimer(FromBits<HANDLE>(0ULL), FromBits<const LARGE_INTEGER*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "SetWaitableTimer[null_ptr_flag1]");
}

TEST(Func_Cap3_KernelBase, Group_35)
{
    RaiiBank bank;
    // kernelbase!SetWaitableTimerEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWaitableTimerEx(FromBits<HANDLE>(0ULL), FromBits<const LARGE_INTEGER*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<REASON_CONTEXT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetWaitableTimerEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWaitableTimerEx(FromBits<HANDLE>(0ULL), FromBits<const LARGE_INTEGER*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<REASON_CONTEXT*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "SetWaitableTimerEx[null_ptr_flag1]");
    // kernelbase!SetupComm
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetupComm(bank.LiveFile<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetupComm[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetupComm(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetupComm[null_zero]");
    // kernelbase!SignalObjectAndWait
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSignalObjectAndWait(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SignalObjectAndWait[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSignalObjectAndWait(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x6U, "SignalObjectAndWait[null_ptr_flag1]");
    // kernelbase!SizeofResource
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSizeofResource(FromBits<HMODULE>(0ULL), FromBits<HRSRC>(0ULL)), 0x0ULL, false, 0x57U, "SizeofResource[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSizeofResource(InvalidHandle<HMODULE>(), InvalidHandle<HRSRC>()), 0x0ULL, false, 0x714U, "SizeofResource[calib_invalid_handle_scratch]");
    // kernelbase!SpecialMBToWC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSpecialMBToWC(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "SpecialMBToWC[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSpecialMBToWC(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "SpecialMBToWC[alt_flags_invalid]");
    // kernelbase!SubmitIoRing
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSubmitIoRing(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(3U)), 0x80070006ULL, false, 0x0U, "SubmitIoRing[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSubmitIoRing(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U)), 0x80070006ULL, false, 0x0U, "SubmitIoRing[invalid_handle_scratch]");
    // kernelbase!SubscribeStateChangeNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSubscribeStateChangeNotification(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "SubscribeStateChangeNotification[null_zero]");
    // kernelbase!SuspendThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSuspendThread(FromBits<HANDLE>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SuspendThread[null_zero]");
    // kernelbase!TerminateEnclave
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTerminateEnclave(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x1E7U, "TerminateEnclave[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTerminateEnclave(FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x1E7U, "TerminateEnclave[null_ptr_flag1]");
    // kernelbase!TestControlReporting
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTestControlReporting(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "TestControlReporting[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTestControlReporting(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "TestControlReporting[calib_typed_scratch]");
    // kernelbase!TestQueryData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTestQueryData(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "TestQueryData[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTestQueryData(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U)), 0x0ULL, false, 0x0U, "TestQueryData[calib_typed_sized32]");
    // kernelbase!TestRecoverResults
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTestRecoverResults(FromBits<void**>(0ULL)), 0x8000FFFFULL, false, 0x0U, "TestRecoverResults[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTestRecoverResults(bank.Scratch<void**>(0U)), 0x80070005ULL, false, 0x0U, "TestRecoverResults[calib_typed_scratch]");
    // kernelbase!TestReport
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTestReport(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "TestReport[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTestReport(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "TestReport[calib_null_zero]");
    // kernelbase!TestUnlockData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTestUnlockData(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "TestUnlockData[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTestUnlockData(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U), bank.SizedStruct<void*>(3U, 32U)), 0x0ULL, false, 0x0U, "TestUnlockData[calib_typed_sized32]");
    // kernelbase!TlsGetValue2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTlsGetValue2(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "TlsGetValue2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTlsGetValue2(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "TlsGetValue2[null_ptr_flag1]");
    // kernelbase!TraceEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceEvent(InvalidHandle<std::uint64_t>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "TraceEvent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceEvent(InvalidHandle<std::uint64_t>(), bank.Scratch<void*>(1U)), 0x6ULL, false, 0x0U, "TraceEvent[invalid_handle_scratch]");
    // kernelbase!TraceMessageVa
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceMessageVa(InvalidHandle<std::uint64_t>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U), FromBits<std::uint16_t>(0ULL), bank.Scratch<void*>(4U)), 0x6ULL, false, 0x0U, "TraceMessageVa[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceMessageVa(InvalidHandle<std::uint64_t>(), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(2U), FromBits<std::uint16_t>(1ULL), bank.Scratch<void*>(4U)), 0x6ULL, false, 0x0U, "TraceMessageVa[alt_flags_1]");
    // kernelbase!TransactNamedPipe
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTransactNamedPipe(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<OVERLAPPED*>(0ULL)), 0x0ULL, false, 0x6U, "TransactNamedPipe[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTransactNamedPipe(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.Scratch<OVERLAPPED*>(6U)), 0x0ULL, false, 0x6U, "TransactNamedPipe[calib_invalid_handle_scratch]");
    // kernelbase!TransmitCommChar
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTransmitCommChar(FromBits<HANDLE>(0ULL), FromBits<char>(0ULL)), 0x0ULL, false, 0x6U, "TransmitCommChar[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTransmitCommChar(InvalidHandle<HANDLE>(), FromBits<char>(kScratchBytes)), 0x0ULL, false, 0x6U, "TransmitCommChar[calib_inv_h_scratch]");
    // kernelbase!UnmapViewOfFile2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnmapViewOfFile2(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "UnmapViewOfFile2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnmapViewOfFile2(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "UnmapViewOfFile2[null_ptr_flag1]");
    // kernelbase!UnmapViewOfFileEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnmapViewOfFileEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x1E7U, "UnmapViewOfFileEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnmapViewOfFileEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x1E7U, "UnmapViewOfFileEx[null_ptr_flag1]");
    // kernelbase!UnregisterApplicationRestart
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterApplicationRestart(), 0x0ULL, false, 0x0U, "UnregisterApplicationRestart[zero_arg_idempotent]");
    // kernelbase!UnregisterGPNotificationInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterGPNotificationInternal(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x2U, "UnregisterGPNotificationInternal[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterGPNotificationInternal(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x2U, "UnregisterGPNotificationInternal[null_ptr_flag1]");
    // kernelbase!UnregisterStateChangeNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterStateChangeNotification(FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "UnregisterStateChangeNotification[null_zero]");
    // kernelbase!UnregisterStateLock
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterStateLock(FromBits<std::uint16_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "UnregisterStateLock[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterStateLock(FromBits<std::uint16_t*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x6U, "UnregisterStateLock[null_ptr_flag1]");
}

TEST(Func_Cap3_KernelBase, Group_36)
{
    RaiiBank bank;
    // kernelbase!UnregisterTraceGuids
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterTraceGuids(FromBits<std::uint64_t>(0ULL)), 0x6ULL, false, 0x6U, "UnregisterTraceGuids[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterTraceGuids(FromBits<std::uint64_t>(1ULL)), 0x6ULL, false, 0x6U, "UnregisterTraceGuids[null_ptr_flag1]");
    // kernelbase!UnsubscribeStateChangeNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnsubscribeStateChangeNotification(bank.Scratch<std::uint16_t*>(0U)), 0x1ULL, false, 0x0U, "UnsubscribeStateChangeNotification[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnsubscribeStateChangeNotification(FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "UnsubscribeStateChangeNotification[calib_null_zero]");
    // kernelbase!UpdatePackageStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdatePackageStatus(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(1ULL)), 0x57ULL, false, 0x0U, "UpdatePackageStatus[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdatePackageStatus(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "UpdatePackageStatus[invalid_handle_scratch]");
    // kernelbase!UpdatePackageStatusForUser
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdatePackageStatusForUser(FromBits<std::uintptr_t>(1ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x0U, "UpdatePackageStatusForUser[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdatePackageStatusForUser(FromBits<std::uintptr_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x0U, "UpdatePackageStatusForUser[invalid_handle_scratch]");
    // kernelbase!UpdatePackageStatusForUserSid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdatePackageStatusForUserSid(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), bank.SizedStruct<const std::uint16_t*>(2U, 256U), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "UpdatePackageStatusForUserSid[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdatePackageStatusForUserSid(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), bank.Scratch<const std::uint16_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "UpdatePackageStatusForUserSid[invalid_handle_scratch]");
    // kernelbase!UpdateProcThreadAttribute
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateProcThreadAttribute(bank.Scratch<LPPROC_THREAD_ATTRIBUTE_LIST>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::size_t>(kScratchBytes), bank.Scratch<void*>(5U), bank.OutLen<std::size_t*>(6U, kScratchBytes)), 0x0ULL, false, 0x1FU, "UpdateProcThreadAttribute[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateProcThreadAttribute(bank.Scratch<LPPROC_THREAD_ATTRIBUTE_LIST>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(3U), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(5U), bank.OutLen<std::size_t*>(6U, 0ULL)), 0x0ULL, false, 0x1FU, "UpdateProcThreadAttribute[alt_flags_1]");
    // kernelbase!UrlFixupW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUrlFixupW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "UrlFixupW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUrlFixupW(FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "UrlFixupW[calib_nonexistent_path]");
    // kernelbase!VerFindFileA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVerFindFileA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(4U), bank.OutLen<std::uint32_t*>(5U, kScratchBytes), bank.Scratch<char*>(6U), bank.OutLen<std::uint32_t*>(7U, kScratchBytes)), 0x1ULL, false, 0x5U, "VerFindFileA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVerFindFileA(FromBits<std::uint32_t>(1ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.Scratch<char*>(6U), bank.OutLen<std::uint32_t*>(7U, 0ULL)), 0x4ULL, false, 0x3U, "VerFindFileA[alt_flags_1]");
    // kernelbase!VerFindFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVerFindFileW(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL)), 0x4ULL, false, 0x5U, "VerFindFileW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVerFindFileW(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t*>(4U), bank.OutLen<std::uint32_t*>(5U, kScratchBytes), bank.Scratch<wchar_t*>(6U), bank.OutLen<std::uint32_t*>(7U, kScratchBytes)), 0x1ULL, false, 0x5U, "VerFindFileW[sized_scratch_buf]");
    // kernelbase!VerSetConditionMask
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVerSetConditionMask(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x0U, "VerSetConditionMask[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVerSetConditionMask(FromBits<std::uint64_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x0U, "VerSetConditionMask[calib_scalar_neg42]");
    // kernelbase!VirtualQueryEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVirtualQueryEx(InvalidHandle<HANDLE>(), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x18U, "VirtualQueryEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVirtualQueryEx(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x18U, "VirtualQueryEx[invalid_handle_scratch]");
    // kernelbase!WTSGetServiceSessionId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWTSGetServiceSessionId(), 0x0ULL, false, 0x0U, "WTSGetServiceSessionId[zero_arg_idempotent]");
    // kernelbase!WTSIsServerContainer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWTSIsServerContainer(), 0x0ULL, false, 0x0U, "WTSIsServerContainer[zero_arg_idempotent]");
    // kernelbase!WakeByAddressAll
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWakeByAddressAll(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "WakeByAddressAll[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWakeByAddressAll(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "WakeByAddressAll[alt_flags_invalid]");
    // kernelbase!WakeByAddressSingle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWakeByAddressSingle(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "WakeByAddressSingle[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWakeByAddressSingle(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "WakeByAddressSingle[alt_flags_invalid]");
    // kernelbase!WerGetFlags
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWerGetFlags(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "WerGetFlags[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWerGetFlags(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), { 0x80070006ULL, 0xD0000008ULL }, "WerGetFlags[invalid_handle_scratch]");
    // kernelbase!WilFailureNotifyWatchers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWilFailureNotifyWatchers(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint64_t*>(2U)), 0x0ULL, false, 0x0U, "WilFailureNotifyWatchers[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWilFailureNotifyWatchers(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x0U, "WilFailureNotifyWatchers[null_zero]");
    // kernelbase!WilFailureWatcherResume
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWilFailureWatcherResume(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "WilFailureWatcherResume[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWilFailureWatcherResume(FromBits<void*>(1ULL)), 0x0ULL, false, 0x0U, "WilFailureWatcherResume[arg0_one]");
    // kernelbase!WilFailureWatcherSuspend
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWilFailureWatcherSuspend(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WilFailureWatcherSuspend[null_zero]");
    // kernelbase!Wow64EnableWow64FsRedirection
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWow64EnableWow64FsRedirection(FromBits<std::uint8_t>(0ULL)), { 0x0ULL, 0x1ULL }, "Wow64EnableWow64FsRedirection[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWow64EnableWow64FsRedirection(FromBits<std::uint8_t>(1ULL)), { 0x0ULL, 0x1ULL }, "Wow64EnableWow64FsRedirection[null_ptr_flag1]");
    // kernelbase!Wow64GetThreadContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWow64GetThreadContext(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "Wow64GetThreadContext[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWow64GetThreadContext(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "Wow64GetThreadContext[calib_invalid_handle_scratch]");
    // kernelbase!Wow64SetThreadContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWow64SetThreadContext(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x6U, "Wow64SetThreadContext[null_zero]");
    // kernelbase!Wow64SetThreadDefaultGuestMachine
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWow64SetThreadDefaultGuestMachine(FromBits<std::uint16_t>(0ULL)), 0x14CULL, false, 0x0U, "Wow64SetThreadDefaultGuestMachine[null_zero]");
    // kernelbase!Wow64SuspendThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWow64SuspendThread(FromBits<HANDLE>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "Wow64SuspendThread[null_zero]");
    // kernelbase!WriteProcessMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteProcessMemory(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(4U, 0ULL)), 0x0ULL, false, 0x6U, "WriteProcessMemory[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteProcessMemory(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<const void*>(2U), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(4U, 0ULL)), 0x0ULL, false, 0x6U, "WriteProcessMemory[invalid_handle_scratch]");
}

TEST(Func_Cap3_KernelBase, Group_37)
{
    RaiiBank bank;
    // kernelbase!WriteStateAtomValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteStateAtomValue(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "WriteStateAtomValue[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteStateAtomValue(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<const void*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "WriteStateAtomValue[invalid_handle_scratch]");
    // kernelbase!WriteStateContainerValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteStateContainerValue(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "WriteStateContainerValue[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteStateContainerValue(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<const void*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "WriteStateContainerValue[invalid_handle_scratch]");
    // kernelbase!ZombifyActCtx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeZombifyActCtx(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x57U, "ZombifyActCtx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeZombifyActCtx(FromBits<HANDLE>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "ZombifyActCtx[arg0_max]");
    // kernelbase!_GetMUIStringFromCache
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_GetMUIStringFromCache(FromBits<HANDLE>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "_GetMUIStringFromCache[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_GetMUIStringFromCache(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(5U)), 0x3F1ULL, false, 0x0U, "_GetMUIStringFromCache[calib_invalid_handle_scratch]");
    // kernelbase!_OpenMuiStringCache
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_OpenMuiStringCache(FromBits<HKEY*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "_OpenMuiStringCache[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_OpenMuiStringCache(bank.Scratch<HKEY*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0xA1ULL, false, 0x0U, "_OpenMuiStringCache[invalid_handle_scratch]");
    // kernelbase!__FC_Query_Config
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_FC_Query_Config(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "__FC_Query_Config[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_FC_Query_Config(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "__FC_Query_Config[alt_flags_invalid]");
    // kernelbase!__FC_Query_System
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_FC_Query_System(), 0x0ULL, false, 0x0U, "__FC_Query_System[zero_arg_idempotent]");
    // kernelbase!__FC_Report
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_FC_Report(FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<char>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x7EU, "__FC_Report[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_FC_Report(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<char>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x7EU, "__FC_Report[alt_flags_invalid]");
    // kernelbase!__FC_Unsubscribe
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_FC_Unsubscribe(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "__FC_Unsubscribe[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_FC_Unsubscribe(FromBits<void*>(1ULL)), 0x0ULL, false, 0x0U, "__FC_Unsubscribe[arg0_one]");
    // kernelbase!__misaligned_access
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_misaligned_access(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "__misaligned_access[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_misaligned_access(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "__misaligned_access[alt_flags_invalid]");
#else
    { const auto missing = API::Resolve_misaligned_access(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernelbase!_amsg_exit
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_amsg_exit(FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_amsg_exit[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_amsg_exit(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "_amsg_exit[null_ptr_flag1]");
    // kernelbase!hgets
    bank.ResetError();
    ExpectExactOutcome(API::Invokehgets(FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL), bank.LiveFile<HANDLE>()), 0x0ULL, false, 0x0U, "hgets[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokehgets(bank.Scratch<char*>(0U), FromBits<std::int32_t>(0ULL), InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "hgets[invalid_handle_scratch]");
}
