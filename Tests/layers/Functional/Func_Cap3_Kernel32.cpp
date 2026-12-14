/// @file Func_Cap3_Kernel32.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `kernel32.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/Kernel32Exports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::Kernel32;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_Kernel32, Group_01)
{
    RaiiBank bank;
    // kernel32!AddIntegrityLabelToBoundaryDescriptor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddIntegrityLabelToBoundaryDescriptor(bank.Scratch<HANDLE*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "AddIntegrityLabelToBoundaryDescriptor[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddIntegrityLabelToBoundaryDescriptor(FromBits<HANDLE*>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "AddIntegrityLabelToBoundaryDescriptor[arg0_one]");
    // kernel32!AddLocalAlternateComputerNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddLocalAlternateComputerNameA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(1ULL)), 0x57ULL, false, 0x0U, "AddLocalAlternateComputerNameA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddLocalAlternateComputerNameA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x57ULL, false, 0x0U, "AddLocalAlternateComputerNameA[alt_flags_invalid]");
    // kernel32!AddLocalAlternateComputerNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddLocalAlternateComputerNameW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(1ULL)), 0x57ULL, false, 0x0U, "AddLocalAlternateComputerNameW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddLocalAlternateComputerNameW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x57ULL, false, 0x0U, "AddLocalAlternateComputerNameW[alt_flags_invalid]");
    // kernel32!AddRefActCtx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddRefActCtx(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "AddRefActCtx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddRefActCtx(FromBits<HANDLE>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "AddRefActCtx[arg0_max]");
    // kernel32!AddRefActCtxWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddRefActCtxWorker(bank.Scratch<std::uint32_t*>(0U)), 0x0ULL, false, 0x0U, "AddRefActCtxWorker[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddRefActCtxWorker(FromBits<std::uint32_t*>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "AddRefActCtxWorker[arg0_max]");
    // kernel32!AddResourceAttributeAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddResourceAttributeAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, false, 0x538U, "AddResourceAttributeAce[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddResourceAttributeAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<const void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x0ULL, false, 0x539U, "AddResourceAttributeAce[invalid_handle_scratch]");
    // kernel32!AddSIDToBoundaryDescriptor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddSIDToBoundaryDescriptor(bank.Scratch<HANDLE*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "AddSIDToBoundaryDescriptor[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddSIDToBoundaryDescriptor(FromBits<HANDLE*>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "AddSIDToBoundaryDescriptor[arg0_one]");
    // kernel32!AddScopedPolicyIDAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddScopedPolicyIDAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x539U, "AddScopedPolicyIDAce[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddScopedPolicyIDAce(bank.Scratch<ACL*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x539U, "AddScopedPolicyIDAce[invalid_handle_scratch]");
    // kernel32!AdjustCalendarDate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustCalendarDate(bank.Scratch<std::uint32_t*>(0U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "AdjustCalendarDate[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustCalendarDate(bank.Scratch<std::uint32_t*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "AdjustCalendarDate[invalid_handle_scratch]");
    // kernel32!AllocateUserPhysicalPages
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAllocateUserPhysicalPages(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "AllocateUserPhysicalPages[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAllocateUserPhysicalPages(InvalidHandle<HANDLE>(), bank.Scratch<std::uintptr_t*>(1U), bank.Scratch<std::uintptr_t*>(2U)), 0x1ULL, false, 0x0U, "AllocateUserPhysicalPages[invalid_handle_scratch]");
    // kernel32!AllocateUserPhysicalPagesNuma
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAllocateUserPhysicalPagesNuma(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x3E6U, "AllocateUserPhysicalPagesNuma[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAllocateUserPhysicalPagesNuma(InvalidHandle<HANDLE>(), bank.Scratch<std::uintptr_t*>(1U), bank.Scratch<std::uintptr_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "AllocateUserPhysicalPagesNuma[invalid_handle_scratch]");
    // kernel32!AppPolicyGetClrCompat
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetClrCompat(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetClrCompat[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetClrCompat(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetClrCompat[invalid_handle_scratch]");
    // kernel32!AppPolicyGetCreateFileAccess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetCreateFileAccess(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetCreateFileAccess[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetCreateFileAccess(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetCreateFileAccess[invalid_handle_scratch]");
    // kernel32!AppPolicyGetLifecycleManagement
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetLifecycleManagement(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetLifecycleManagement[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetLifecycleManagement(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetLifecycleManagement[invalid_handle_scratch]");
    // kernel32!AppPolicyGetMediaFoundationCodecLoading
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetMediaFoundationCodecLoading(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetMediaFoundationCodecLoading[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetMediaFoundationCodecLoading(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetMediaFoundationCodecLoading[invalid_handle_scratch]");
    // kernel32!AppPolicyGetProcessTerminationMethod
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetProcessTerminationMethod(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetProcessTerminationMethod[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetProcessTerminationMethod(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetProcessTerminationMethod[invalid_handle_scratch]");
    // kernel32!AppPolicyGetShowDeveloperDiagnostic
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetShowDeveloperDiagnostic(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetShowDeveloperDiagnostic[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetShowDeveloperDiagnostic(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetShowDeveloperDiagnostic[invalid_handle_scratch]");
    // kernel32!AppPolicyGetThreadInitializationType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetThreadInitializationType(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetThreadInitializationType[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetThreadInitializationType(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetThreadInitializationType[invalid_handle_scratch]");
    // kernel32!AppPolicyGetWindowingModel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetWindowingModel(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "AppPolicyGetWindowingModel[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppPolicyGetWindowingModel(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0xD0000008ULL, false, 0x0U, "AppPolicyGetWindowingModel[invalid_handle_scratch]");
    // kernel32!AppXGetOSMaxVersionTested
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXGetOSMaxVersionTested(bank.SizedStruct<const std::uint16_t*>(0U, 256U), bank.Scratch<std::uint64_t*>(1U)), 0x80070002ULL, false, 0x0U, "AppXGetOSMaxVersionTested[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppXGetOSMaxVersionTested(bank.Scratch<const std::uint16_t*>(0U), bank.Scratch<std::uint64_t*>(1U)), 0x800700EAULL, false, 0x5U, "AppXGetOSMaxVersionTested[invalid_handle_scratch]");
    // kernel32!ApplicationRecoveryFinished
    bank.ResetError();
    ExpectExactOutcome(API::InvokeApplicationRecoveryFinished(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "ApplicationRecoveryFinished[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeApplicationRecoveryFinished(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "ApplicationRecoveryFinished[alt_flags_invalid]");
    // kernel32!ApplicationRecoveryInProgress
    bank.ResetError();
    ExpectExactOutcome(API::InvokeApplicationRecoveryInProgress(bank.Scratch<std::int32_t*>(0U)), 0x80004005ULL, false, 0x0U, "ApplicationRecoveryInProgress[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeApplicationRecoveryInProgress(FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ApplicationRecoveryInProgress[calib_null_zero]");
    // kernel32!AreFileApisANSI
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAreFileApisANSI(), 0x1ULL, false, 0x0U, "AreFileApisANSI[calib_ZeroArgQuery]");
    // kernel32!AssignProcessToJobObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssignProcessToJobObject(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "AssignProcessToJobObject[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssignProcessToJobObject(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "AssignProcessToJobObject[null_zero]");
    // kernel32!BackupReadEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBackupReadEx(bank.LiveFile<HANDLE>(), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), FromBits<std::size_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), bank.Scratch<void**>(5U)), 0x1ULL, false, 0x0U, "BackupReadEx[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBackupReadEx(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint8_t*>(2U), FromBits<std::size_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void**>(5U)), 0x1ULL, false, 0x0U, "BackupReadEx[alt_flags_1]");
}

TEST(Func_Cap3_Kernel32, Group_02)
{
    RaiiBank bank;
    // kernel32!BackupWriteEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBackupWriteEx(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void**>(5U)), 0x1ULL, false, 0x0U, "BackupWriteEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBackupWriteEx(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void**>(5U)), 0x1ULL, false, 0x0U, "BackupWriteEx[invalid_handle_scratch]");
    // kernel32!BaseCheckAppcompatCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCheckAppcompatCache(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "BaseCheckAppcompatCache[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCheckAppcompatCache(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "BaseCheckAppcompatCache[alt_flags_invalid]");
    // kernel32!BaseCheckAppcompatCacheEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCheckAppcompatCacheEx(FromPtr<const wchar_t*>(kSampleWide), bank.LiveFile<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "BaseCheckAppcompatCacheEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCheckAppcompatCacheEx(FromPtr<const wchar_t*>(kEmptyWide), InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U)), 0x0ULL, false, 0x0U, "BaseCheckAppcompatCacheEx[invalid_handle_scratch]");
    // kernel32!BaseCheckAppcompatCacheExWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCheckAppcompatCacheExWorker(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "BaseCheckAppcompatCacheExWorker[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCheckAppcompatCacheExWorker(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "BaseCheckAppcompatCacheExWorker[alt_flags_invalid]");
    // kernel32!BaseCheckAppcompatCacheWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCheckAppcompatCacheWorker(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "BaseCheckAppcompatCacheWorker[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCheckAppcompatCacheWorker(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "BaseCheckAppcompatCacheWorker[alt_flags_invalid]");
    // kernel32!BaseCheckElevation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCheckElevation(InvalidHandle<HANDLE>(), bank.LiveFile<HANDLE>(), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::int32_t*>(3U), bank.Scratch<void*>(4U), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(6U), FromBits<std::uint8_t>(0ULL), InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(9U), bank.Scratch<std::int32_t*>(10U), bank.Scratch<std::uint32_t*>(11U)), 0x0ULL, false, 0x0U, "BaseCheckElevation[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCheckElevation(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::int32_t*>(3U), bank.Scratch<void*>(4U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(6U), FromBits<std::uint8_t>(1ULL), InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(9U), bank.Scratch<std::int32_t*>(10U), bank.Scratch<std::uint32_t*>(11U)), 0x0ULL, false, 0x0U, "BaseCheckElevation[alt_flags_1]");
    // kernel32!BaseCleanupAppcompatCacheSupportWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCleanupAppcompatCacheSupportWorker(FromBits<std::uintptr_t>(0ULL)), 0x1ULL, false, 0x0U, "BaseCleanupAppcompatCacheSupportWorker[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseCleanupAppcompatCacheSupportWorker(FromBits<std::uintptr_t>(1ULL)), 0x1ULL, false, 0x0U, "BaseCleanupAppcompatCacheSupportWorker[null_ptr_flag1]");
    // kernel32!BaseDllReadWriteIniFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseDllReadWriteIniFile(FromBits<char>(0ULL), FromBits<char>(0ULL), FromBits<char>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BaseDllReadWriteIniFile[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseDllReadWriteIniFile(FromBits<char>(0ULL), FromBits<char>(0ULL), FromBits<char>(0ULL), bank.Scratch<wchar_t*>(3U), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), bank.Scratch<wchar_t*>(6U), bank.Scratch<std::uint32_t*>(7U)), 0xC00000BAULL, false, 0x7BU, "BaseDllReadWriteIniFile[calib_sample_str]");
    // kernel32!BaseDumpAppcompatCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseDumpAppcompatCache(), 0x0ULL, false, 0x0U, "BaseDumpAppcompatCache[zero_arg_idempotent]");
    // kernel32!BaseDumpAppcompatCacheWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseDumpAppcompatCacheWorker(), 0x0ULL, false, 0x0U, "BaseDumpAppcompatCacheWorker[zero_arg_idempotent]");
    // kernel32!BaseElevationPostProcessing
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseElevationPostProcessing(FromBits<char>(1ULL), FromBits<std::int16_t>(1ULL), InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "BaseElevationPostProcessing[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseElevationPostProcessing(FromBits<char>(0ULL), FromBits<std::int16_t>(0ULL), InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "BaseElevationPostProcessing[invalid_handle_scratch]");
    // kernel32!BaseFormatTimeOut
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseFormatTimeOut(bank.Scratch<std::uint64_t*>(0U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "BaseFormatTimeOut[alt_flags_invalid]");
    // kernel32!BaseGenerateAppCompatData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseGenerateAppCompatData(FromBits<std::uint16_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "BaseGenerateAppCompatData[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseGenerateAppCompatData(FromBits<std::uint16_t>(1ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "BaseGenerateAppCompatData[arg0_one]");
    // kernel32!BaseGetNamedObjectDirectory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseGetNamedObjectDirectory(FromBits<std::uint64_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "BaseGetNamedObjectDirectory[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseGetNamedObjectDirectory(bank.Scratch<std::uint64_t*>(0U)), 0x0ULL, false, 0x0U, "BaseGetNamedObjectDirectory[calib_typed_scratch]");
    // kernel32!BaseIsAppcompatInfrastructureDisabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseIsAppcompatInfrastructureDisabled(), 0x0ULL, false, 0x0U, "BaseIsAppcompatInfrastructureDisabled[zero_arg_idempotent]");
    // kernel32!BaseIsAppcompatInfrastructureDisabledWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseIsAppcompatInfrastructureDisabledWorker(), 0x0ULL, false, 0x0U, "BaseIsAppcompatInfrastructureDisabledWorker[zero_arg_idempotent]");
    // kernel32!BaseIsDosApplication
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseIsDosApplication(bank.Scratch<const void*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "BaseIsDosApplication[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseIsDosApplication(bank.Scratch<const void*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "BaseIsDosApplication[alt_flags_invalid]");
    // kernel32!BaseQueryModuleData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseQueryModuleData(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "BaseQueryModuleData[null_zero]");
    // kernel32!BaseReadAppCompatDataForProcessWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseReadAppCompatDataForProcessWorker(InvalidHandle<HANDLE>(), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "BaseReadAppCompatDataForProcessWorker[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseReadAppCompatDataForProcessWorker(InvalidHandle<HANDLE>(), bank.Scratch<std::uint64_t*>(1U), bank.Scratch<std::uint64_t*>(2U)), 0x6ULL, false, 0x6U, "BaseReadAppCompatDataForProcessWorker[invalid_handle_scratch]");
    // kernel32!BaseSetLastNTError
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseSetLastNTError(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0xFFFFFFFFU, "BaseSetLastNTError[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseSetLastNTError(FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "BaseSetLastNTError[calib_null_zero]");
    // kernel32!BaseUpdateAppcompatCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseUpdateAppcompatCache(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "BaseUpdateAppcompatCache[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseUpdateAppcompatCache(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "BaseUpdateAppcompatCache[invalid_handle_scratch]");
    // kernel32!BaseUpdateAppcompatCacheWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseUpdateAppcompatCacheWorker(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "BaseUpdateAppcompatCacheWorker[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseUpdateAppcompatCacheWorker(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "BaseUpdateAppcompatCacheWorker[invalid_handle_scratch]");
    // kernel32!BaseUpdateVDMEntry
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseUpdateVDMEntry(FromBits<std::int32_t>(1ULL), bank.Scratch<std::int64_t*>(1U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "BaseUpdateVDMEntry[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBaseUpdateVDMEntry(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::int64_t*>(1U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "BaseUpdateVDMEntry[alt_flags_invalid]");
    // kernel32!Basep8BitStringToDynamicUnicodeString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasep8BitStringToDynamicUnicodeString(bank.Scratch<void*>(0U), FromPtr<const char*>(kAlphaAnsi)), 0x1ULL, false, 0x0U, "Basep8BitStringToDynamicUnicodeString[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasep8BitStringToDynamicUnicodeString(bank.Scratch<void*>(0U), FromPtr<const char*>(kSampleAnsi)), 0x1ULL, false, 0x0U, "Basep8BitStringToDynamicUnicodeString[calib_typed_scratch]");
    // kernel32!BasepAllocateActivationContextActivationBlock
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepAllocateActivationContextActivationBlock(FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0xC00000F2ULL, false, 0x0U, "BasepAllocateActivationContextActivationBlock[null_zero]");
}

TEST(Func_Cap3_Kernel32, Group_03)
{
    RaiiBank bank;
    // kernel32!BasepAnsiStringToDynamicUnicodeString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepAnsiStringToDynamicUnicodeString(bank.Scratch<void*>(0U), FromPtr<const char*>(kAlphaAnsi)), 0x1ULL, false, 0x0U, "BasepAnsiStringToDynamicUnicodeString[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepAnsiStringToDynamicUnicodeString(bank.Scratch<void*>(0U), FromPtr<const char*>(kSampleAnsi)), 0x1ULL, false, 0x0U, "BasepAnsiStringToDynamicUnicodeString[calib_typed_scratch]");
    // kernel32!BasepAppContainerEnvironmentExtension
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepAppContainerEnvironmentExtension(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xC0000001ULL, false, 0x0U, "BasepAppContainerEnvironmentExtension[invalid_handle_scratch]");
    // kernel32!BasepAppXExtension
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepAppXExtension(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0xC0000145ULL, false, 0x0U, "BasepAppXExtension[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepAppXExtension(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "BasepAppXExtension[null_zero]");
    // kernel32!BasepCheckAppCompat
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepCheckAppCompat(bank.LiveFile<HANDLE>(), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::int64_t*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x0U, "BasepCheckAppCompat[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepCheckAppCompat(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::int64_t*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x0U, "BasepCheckAppCompat[invalid_handle_scratch]");
    // kernel32!BasepCheckPplSupport
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepCheckPplSupport(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x800B0100U, "BasepCheckPplSupport[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepCheckPplSupport(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::uint32_t*>(1U, 32U)), 0x0ULL, false, 0x800B0100U, "BasepCheckPplSupport[calib_typed_sized32]");
    // kernel32!BasepCheckWebBladeHashes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepCheckWebBladeHashes(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "BasepCheckWebBladeHashes[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepCheckWebBladeHashes(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "BasepCheckWebBladeHashes[calib_invalid_handle_zero]");
    // kernel32!BasepCheckWinSaferRestrictions
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepCheckWinSaferRestrictions(FromBits<HANDLE>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void**>(0ULL)), 0xC000000DULL, false, 0x0U, "BasepCheckWinSaferRestrictions[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepCheckWinSaferRestrictions(InvalidHandle<HANDLE>(), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void**>(3U)), 0xC000000DULL, false, 0x0U, "BasepCheckWinSaferRestrictions[calib_invalid_handle_scratch]");
    // kernel32!BasepCopyEncryption
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepCopyEncryption(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "BasepCopyEncryption[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepCopyEncryption(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<std::uint32_t*>(2U, 32U)), 0x0ULL, false, 0x57U, "BasepCopyEncryption[calib_typed_sized32]");
    // kernel32!BasepGetAppCompatData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepGetAppCompatData(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U), FromPtr<const wchar_t*>(kAlphaWide), bank.SizedStruct<const std::uint64_t*>(5U, 256U), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int16_t>(0ULL), bank.Scratch<void*>(8U), FromBits<std::int32_t>(0ULL), bank.Scratch<void**>(10U), bank.OutLen<std::uint32_t*>(11U, kScratchBytes), bank.Scratch<std::uint64_t*>(12U), bank.Scratch<std::uint32_t*>(13U), bank.Scratch<void*>(14U)), 0x1ULL, false, 0x0U, "BasepGetAppCompatData[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepGetAppCompatData(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const std::uint64_t*>(5U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int16_t>(1ULL), bank.Scratch<void*>(8U), FromBits<std::int32_t>(1ULL), bank.Scratch<void**>(10U), bank.OutLen<std::uint32_t*>(11U, 0ULL), bank.Scratch<std::uint64_t*>(12U), bank.Scratch<std::uint32_t*>(13U), bank.Scratch<void*>(14U)), 0x1ULL, false, 0x0U, "BasepGetAppCompatData[alt_flags_1]");
    // kernel32!BasepGetComputerNameFromNtPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepGetComputerNameFromNtPath(bank.Scratch<void*>(0U), bank.LiveFile<HANDLE>(), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0xA1ULL, false, 0x0U, "BasepGetComputerNameFromNtPath[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepGetComputerNameFromNtPath(bank.Scratch<void*>(0U), FromBits<HANDLE>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t*>(0ULL)), 0xA1ULL, false, 0x0U, "BasepGetComputerNameFromNtPath[opt_null_out]");
    // kernel32!BasepGetExeArchType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepGetExeArchType(bank.Scratch<std::int16_t*>(0U), InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kAlphaWide)), 0xC0000008ULL, false, 0x0U, "BasepGetExeArchType[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepGetExeArchType(bank.Scratch<std::int16_t*>(0U), InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide)), 0xC0000008ULL, false, 0x0U, "BasepGetExeArchType[calib_typed_scratch]");
    // kernel32!BasepGetPackageActivationTokenForFilePath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepGetPackageActivationTokenForFilePath(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x78ULL, false, 0x0U, "BasepGetPackageActivationTokenForFilePath[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepGetPackageActivationTokenForFilePath(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x78ULL, false, 0x0U, "BasepGetPackageActivationTokenForFilePath[calib_null_zero]");
    // kernel32!BasepGetPackageActivationTokenForSxS
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepGetPackageActivationTokenForSxS(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x78ULL, false, 0x0U, "BasepGetPackageActivationTokenForSxS[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepGetPackageActivationTokenForSxS(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x78ULL, false, 0x0U, "BasepGetPackageActivationTokenForSxS[calib_null_zero]");
    // kernel32!BasepGetPackagedAppInfoForFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepGetPackagedAppInfoForFile(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(1ULL), bank.Scratch<void**>(3U)), 0xC0070003ULL, false, 0x0U, "BasepGetPackagedAppInfoForFile[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepGetPackagedAppInfoForFile(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(3U)), 0xC0070003ULL, false, 0x0U, "BasepGetPackagedAppInfoForFile[alt_flags_invalid]");
    // kernel32!BasepInitAppCompatData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepInitAppCompatData(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "BasepInitAppCompatData[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepInitAppCompatData(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "BasepInitAppCompatData[alt_flags_invalid]");
    // kernel32!BasepIsProcessAllowed
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepIsProcessAllowed(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "BasepIsProcessAllowed[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepIsProcessAllowed(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "BasepIsProcessAllowed[calib_null_zero]");
    // kernel32!BasepQueryModuleChpeSettings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepQueryModuleChpeSettings(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void**>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int64_t*>(0ULL)), 0x57ULL, false, 0x0U, "BasepQueryModuleChpeSettings[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepQueryModuleChpeSettings(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void**>(6U), bank.Scratch<std::int32_t*>(7U), bank.Scratch<void**>(8U), bank.Scratch<std::uint32_t*>(9U), bank.Scratch<std::int64_t*>(10U)), 0x57ULL, false, 0x0U, "BasepQueryModuleChpeSettings[calib_sample_str]");
    // kernel32!BasepReportFault
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepReportFault(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x8ULL, false, 0x0U, "BasepReportFault[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBasepReportFault(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x8ULL, false, 0x0U, "BasepReportFault[calib_typed_scratch]");
    // kernel32!BeginUpdateResourceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBeginUpdateResourceA(FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x2U, "BeginUpdateResourceA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBeginUpdateResourceA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "BeginUpdateResourceA[invalid_handle_scratch]");
    // kernel32!BeginUpdateResourceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBeginUpdateResourceW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x2U, "BeginUpdateResourceW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBeginUpdateResourceW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "BeginUpdateResourceW[invalid_handle_scratch]");
    // kernel32!BuildCommDCBA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildCommDCBA(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "BuildCommDCBA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildCommDCBA(FromPtr<const char*>(kNonexistentAnsi), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "BuildCommDCBA[opt_null_out]");
    // kernel32!BuildCommDCBAndTimeoutsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildCommDCBAndTimeoutsA(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<DCB*>(1U), bank.SizedStruct<COMMTIMEOUTS*>(2U, 256U)), 0x0ULL, false, 0x57U, "BuildCommDCBAndTimeoutsA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildCommDCBAndTimeoutsA(FromPtr<const char*>(kNonexistentAnsi), bank.Scratch<DCB*>(1U), FromBits<COMMTIMEOUTS*>(1ULL)), 0x0ULL, false, 0x57U, "BuildCommDCBAndTimeoutsA[opt_null_out]");
    // kernel32!BuildCommDCBAndTimeoutsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildCommDCBAndTimeoutsW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<DCB*>(1U), bank.SizedStruct<COMMTIMEOUTS*>(2U, 256U)), 0x0ULL, false, 0x57U, "BuildCommDCBAndTimeoutsW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildCommDCBAndTimeoutsW(FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<DCB*>(1U), FromBits<COMMTIMEOUTS*>(1ULL)), 0x0ULL, false, 0x57U, "BuildCommDCBAndTimeoutsW[opt_null_out]");
    // kernel32!BuildCommDCBW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildCommDCBW(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<DCB*>(1U)), 0x0ULL, false, 0x57U, "BuildCommDCBW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildCommDCBW(FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<DCB*>(1U)), 0x0ULL, false, 0x57U, "BuildCommDCBW[opt_null_out]");
    // kernel32!CallNamedPipeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCallNamedPipeA(FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CallNamedPipeA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCallNamedPipeA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x3U, "CallNamedPipeA[invalid_handle_scratch]");
}

TEST(Func_Cap3_Kernel32, Group_04)
{
    RaiiBank bank;
    // kernel32!CallNamedPipeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCallNamedPipeW(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CallNamedPipeW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCallNamedPipeW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x3U, "CallNamedPipeW[invalid_handle_scratch]");
    // kernel32!CancelDeviceWakeupRequest
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCancelDeviceWakeupRequest(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x1U, "CancelDeviceWakeupRequest[calib_invalid_handle_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCancelDeviceWakeupRequest(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x1U, "CancelDeviceWakeupRequest[calib_null_zero]");
    // kernel32!CancelTimerQueueTimer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCancelTimerQueueTimer(InvalidHandle<HANDLE>(), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x57U, "CancelTimerQueueTimer[calib_invalid_handle_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCancelTimerQueueTimer(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x57U, "CancelTimerQueueTimer[calib_null_zero]");
    // kernel32!CancelWaitableTimer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCancelWaitableTimer(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "CancelWaitableTimer[calib_invalid_handle_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCancelWaitableTimer(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "CancelWaitableTimer[calib_null_zero]");
    // kernel32!CeipIsOptedIn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCeipIsOptedIn(), 0x0ULL, false, 0x0U, "CeipIsOptedIn[zero_arg_idempotent]");
    // kernel32!ChangeTimerQueueTimer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeTimerQueueTimer(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "ChangeTimerQueueTimer[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeTimerQueueTimer(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "ChangeTimerQueueTimer[null_zero]");
    // kernel32!CheckForReadOnlyResource
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckForReadOnlyResource(bank.Scratch<std::uint64_t*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "CheckForReadOnlyResource[alt_flags_invalid]");
    // kernel32!CheckForReadOnlyResourceFilter
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckForReadOnlyResourceFilter(FromBits<void*>(1ULL)), 0x0ULL, false, 0x0U, "CheckForReadOnlyResourceFilter[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckForReadOnlyResourceFilter(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CheckForReadOnlyResourceFilter[calib_NullOrEmpty]");
    // kernel32!CheckRemoteDebuggerPresent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckRemoteDebuggerPresent(InvalidHandle<HANDLE>(), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "CheckRemoteDebuggerPresent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckRemoteDebuggerPresent(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "CheckRemoteDebuggerPresent[invalid_handle_scratch]");
    // kernel32!ClearCommBreak
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearCommBreak(bank.LiveFile<HANDLE>()), 0x0ULL, false, 0x57U, "ClearCommBreak[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearCommBreak(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "ClearCommBreak[null_zero]");
    // kernel32!ClearCommError
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearCommError(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<COMSTAT*>(0ULL)), 0x0ULL, false, 0x6U, "ClearCommError[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearCommError(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<COMSTAT*>(2U)), 0x0ULL, false, 0x6U, "ClearCommError[calib_invalid_handle_scratch]");
    // kernel32!CloseConsoleHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseConsoleHandle(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "CloseConsoleHandle[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseConsoleHandle(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "CloseConsoleHandle[calib_invalid_handle_zero]");
    // kernel32!CloseIoRing
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseIoRing(FromBits<void*>(0ULL)), 0x80070006ULL, false, 0x0U, "CloseIoRing[null_zero]");
    // kernel32!ClosePackageInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClosePackageInfo(FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "ClosePackageInfo[null_zero]");
    // kernel32!ClosePseudoConsole
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClosePseudoConsole(FromBits<HPCON>(0ULL)), 0x0ULL, false, 0x0U, "ClosePseudoConsole[null_zero]");
    // kernel32!CloseState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseState(FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "CloseState[null_zero]");
    // kernel32!CommConfigDialogA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCommConfigDialogA(FromBits<const char*>(0ULL), FromBits<HWND>(0ULL), FromBits<COMMCONFIG*>(0ULL)), 0x0ULL, false, 0x57U, "CommConfigDialogA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCommConfigDialogA(FromBits<const char*>(0ULL), FromBits<HWND>(1ULL), FromBits<COMMCONFIG*>(0ULL)), 0x0ULL, false, 0x57U, "CommConfigDialogA[null_first_out_flag1]");
    // kernel32!CommConfigDialogW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCommConfigDialogW(FromBits<const wchar_t*>(0ULL), FromBits<HWND>(0ULL), FromBits<COMMCONFIG*>(0ULL)), 0x0ULL, false, 0x57U, "CommConfigDialogW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCommConfigDialogW(FromBits<const wchar_t*>(0ULL), FromBits<HWND>(1ULL), FromBits<COMMCONFIG*>(0ULL)), 0x0ULL, false, 0x57U, "CommConfigDialogW[null_first_out_flag1]");
    // kernel32!ConsoleMenuControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConsoleMenuControl(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "ConsoleMenuControl[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConsoleMenuControl(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x6U, "ConsoleMenuControl[alt_flags_invalid]");
    // kernel32!ContinueDebugEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeContinueDebugEvent(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "ContinueDebugEvent[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeContinueDebugEvent(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "ContinueDebugEvent[alt_flags_invalid]");
    // kernel32!ConvertSystemTimeToCalDateTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSystemTimeToCalDateTime(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "ConvertSystemTimeToCalDateTime[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertSystemTimeToCalDateTime(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "ConvertSystemTimeToCalDateTime[null_zero]");
    // kernel32!CopyContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyContext(bank.Scratch<CONTEXT*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<CONTEXT*>(2U)), 0x0ULL, false, 0x57U, "CopyContext[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyContext(bank.Scratch<CONTEXT*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<CONTEXT*>(2U)), 0x0ULL, false, 0x57U, "CopyContext[invalid_handle_scratch]");
    // kernel32!CopyLZFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyLZFile(FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x6U, "CopyLZFile[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyLZFile(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x6U, "CopyLZFile[alt_flags_invalid]");
    // kernel32!CreateActCtxA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateActCtxA(bank.SizedStruct<const void*>(0U, 256U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateActCtxA[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateActCtxA(bank.Scratch<const void*>(0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateActCtxA[invalid_handle_scratch]");
    // kernel32!CreateActCtxWWorker
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateActCtxWWorker(bank.Scratch<std::uint32_t*>(0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateActCtxWWorker[invalid_handle_scratch]");
}

TEST(Func_Cap3_Kernel32, Group_05)
{
    RaiiBank bank;
    // kernel32!CreateBoundaryDescriptorA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateBoundaryDescriptorA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "CreateBoundaryDescriptorA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateBoundaryDescriptorA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateBoundaryDescriptorA[invalid_handle_scratch]");
    // kernel32!CreateBoundaryDescriptorW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateBoundaryDescriptorW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "CreateBoundaryDescriptorW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateBoundaryDescriptorW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateBoundaryDescriptorW[invalid_handle_scratch]");
    // kernel32!CreateDirectory2A
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateDirectory2A(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateDirectory2A[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateDirectory2A(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(4U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateDirectory2A[invalid_handle_scratch]");
    // kernel32!CreateDirectory2W
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateDirectory2W(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateDirectory2W[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateDirectory2W(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(4U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateDirectory2W[invalid_handle_scratch]");
    // kernel32!CreateFile2
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFile2(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const CREATEFILE2_EXTENDED_PARAMETERS*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFile2[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFile2(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const CREATEFILE2_EXTENDED_PARAMETERS*>(4U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFile2[invalid_handle_scratch]");
    // kernel32!CreateFile3
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFile3(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFile3[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFile3(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFile3[invalid_handle_scratch]");
    // kernel32!CreateFileA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFileA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.LiveFile<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFileA[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFileA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFileA[invalid_handle_scratch]");
    // kernel32!CreateFileMappingA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMappingA(bank.LiveFile<HANDLE>(), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x57U, "CreateFileMappingA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMappingA(FromBits<HANDLE>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x57U, "CreateFileMappingA[null_zero]");
    // kernel32!CreateFileMappingFromApp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMappingFromApp(bank.LiveFile<HANDLE>(), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x57U, "CreateFileMappingFromApp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMappingFromApp(FromBits<HANDLE>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "CreateFileMappingFromApp[null_zero]");
    // kernel32!CreateFileMappingNumaA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMappingNumaA(bank.LiveFile<HANDLE>(), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateFileMappingNumaA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMappingNumaA(FromBits<HANDLE>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateFileMappingNumaA[null_zero]");
    // kernel32!CreateFileMappingNumaW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMappingNumaW(bank.LiveFile<HANDLE>(), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateFileMappingNumaW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMappingNumaW(FromBits<HANDLE>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateFileMappingNumaW[null_zero]");
    // kernel32!CreateFileMappingW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMappingW(bank.LiveFile<HANDLE>(), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x57U, "CreateFileMappingW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFileMappingW(FromBits<HANDLE>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "CreateFileMappingW[null_zero]");
    // kernel32!CreateFileTransactedA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFileTransactedA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.LiveFile<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint16_t*>(0ULL), FromBits<void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFileTransactedA[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFileTransactedA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<std::uint16_t*>(8U), bank.Scratch<void*>(9U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFileTransactedA[invalid_handle_scratch]");
    // kernel32!CreateFileTransactedW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFileTransactedW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.LiveFile<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint16_t*>(0ULL), FromBits<void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFileTransactedW[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFileTransactedW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<std::uint16_t*>(8U), bank.Scratch<void*>(9U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFileTransactedW[invalid_handle_scratch]");
    // kernel32!CreateFileW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFileW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.LiveFile<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFileW[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateFileW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateFileW[invalid_handle_scratch]");
    // kernel32!CreateJobSet
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateJobSet(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x32U, "CreateJobSet[null_zero]");
    // kernel32!CreateMailslotA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateMailslotA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(3U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateMailslotA[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateMailslotA(FromPtr<const char*>(kNonexistentAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(3U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateMailslotA[calib_nonexistent_path]");
    // kernel32!CreateMailslotW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateMailslotW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(3U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateMailslotW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateMailslotW(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(3U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateMailslotW[calib_nonexistent_path]");
    // kernel32!CreateMemoryResourceNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateMemoryResourceNotification(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "CreateMemoryResourceNotification[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateMemoryResourceNotification(FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x57U, "CreateMemoryResourceNotification[arg0_neg42]");
    // kernel32!CreateNamedPipeA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateNamedPipeA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateNamedPipeA[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateNamedPipeA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(7U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateNamedPipeA[invalid_handle_scratch]");
    // kernel32!CreateNamedPipeW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateNamedPipeW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateNamedPipeW[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateNamedPipeW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<SECURITY_ATTRIBUTES*>(7U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateNamedPipeW[invalid_handle_scratch]");
    // kernel32!CreatePrivateNamespaceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePrivateNamespaceA(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<void*>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x3E6U, "CreatePrivateNamespaceA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePrivateNamespaceA(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<void*>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x57U, "CreatePrivateNamespaceA[null_zero]");
    // kernel32!CreatePrivateNamespaceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePrivateNamespaceW(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x3E6U, "CreatePrivateNamespaceW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePrivateNamespaceW(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "CreatePrivateNamespaceW[null_zero]");
    // kernel32!CreatePseudoConsole
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePseudoConsole(FromBits<COORD>(0ULL), InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CreatePseudoConsole[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePseudoConsole(FromBits<COORD>(0ULL), InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x80070006ULL, false, 0x0U, "CreatePseudoConsole[invalid_handle_scratch]");
    // kernel32!CreateSemaphoreA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSemaphoreA(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x57U, "CreateSemaphoreA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSemaphoreA(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x57U, "CreateSemaphoreA[null_zero]");
}

TEST(Func_Cap3_Kernel32, Group_06)
{
    RaiiBank bank;
    // kernel32!CreateSemaphoreExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSemaphoreExA(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateSemaphoreExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSemaphoreExA(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateSemaphoreExA[null_zero]");
    // kernel32!CreateSemaphoreW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSemaphoreW(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x57U, "CreateSemaphoreW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSemaphoreW(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "CreateSemaphoreW[null_zero]");
    // kernel32!CreateTapePartition
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateTapePartition(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x6U, "CreateTapePartition[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateTapePartition(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(kScratchBytes)), 0x6ULL, false, 0x6U, "CreateTapePartition[calib_inv_h_scratch]");
    // kernel32!CreateToolhelp32Snapshot
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCreateToolhelp32Snapshot(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "CreateToolhelp32Snapshot[alt_flags_1]");
    // kernel32!CreateUmsCompletionList
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateUmsCompletionList(FromBits<void*>(0ULL)), 0x0ULL, false, 0x32U, "CreateUmsCompletionList[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateUmsCompletionList(FromBits<void*>(1ULL)), 0x0ULL, false, 0x32U, "CreateUmsCompletionList[arg0_one]");
#else
    { const auto missing = API::ResolveCreateUmsCompletionList(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!CreateUmsThreadContext
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateUmsThreadContext(FromBits<void*>(0ULL)), 0x0ULL, false, 0x32U, "CreateUmsThreadContext[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateUmsThreadContext(FromBits<void*>(1ULL)), 0x0ULL, false, 0x32U, "CreateUmsThreadContext[arg0_one]");
#else
    { const auto missing = API::ResolveCreateUmsThreadContext(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!CreateWaitableTimerExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateWaitableTimerExA(FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "CreateWaitableTimerExA[null_ptr_invalid_flag]");
    // kernel32!DebugActiveProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDebugActiveProcess(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "DebugActiveProcess[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDebugActiveProcess(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x5U, "DebugActiveProcess[alt_flags_invalid]");
    // kernel32!DebugActiveProcessStop
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDebugActiveProcessStop(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "DebugActiveProcessStop[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDebugActiveProcessStop(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "DebugActiveProcessStop[null_ptr_flag1]");
    // kernel32!DebugSetProcessKillOnExit
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDebugSetProcessKillOnExit(FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "DebugSetProcessKillOnExit[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDebugSetProcessKillOnExit(FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "DebugSetProcessKillOnExit[null_ptr_flag1]");
    // kernel32!DeleteProcThreadAttributeList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteProcThreadAttributeList(FromBits<LPPROC_THREAD_ATTRIBUTE_LIST>(0ULL)), 0x0ULL, false, 0x0U, "DeleteProcThreadAttributeList[null_zero]");
    // kernel32!DeleteSynchronizationBarrier
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteSynchronizationBarrier(FromBits<SYNCHRONIZATION_BARRIER*>(0ULL)), 0x1ULL, false, 0x0U, "DeleteSynchronizationBarrier[null_zero]");
    // kernel32!DeleteTimerQueue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteTimerQueue(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "DeleteTimerQueue[null_zero]");
    // kernel32!DeleteUmsCompletionList
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteUmsCompletionList(FromBits<void*>(0ULL)), 0x0ULL, false, 0x32U, "DeleteUmsCompletionList[null_zero]");
#else
    { const auto missing = API::ResolveDeleteUmsCompletionList(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!DeleteUmsThreadContext
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteUmsThreadContext(FromBits<void*>(0ULL)), 0x0ULL, false, 0x32U, "DeleteUmsThreadContext[null_zero]");
#else
    { const auto missing = API::ResolveDeleteUmsThreadContext(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!DeleteVolumeMountPointA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteVolumeMountPointA(FromBits<const char*>(0ULL)), 0x0ULL, false, 0x7BU, "DeleteVolumeMountPointA[null_zero]");
    // kernel32!DeleteVolumeMountPointW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteVolumeMountPointW(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "DeleteVolumeMountPointW[null_zero]");
    // kernel32!DequeueUmsCompletionListItems
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDequeueUmsCompletionListItems(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x32U, "DequeueUmsCompletionListItems[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDequeueUmsCompletionListItems(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x32U, "DequeueUmsCompletionListItems[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveDequeueUmsCompletionListItems(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!DosPathToSessionPathA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDosPathToSessionPathA(FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<char**>(0ULL)), 0x0ULL, false, 0x57U, "DosPathToSessionPathA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDosPathToSessionPathA(FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char**>(2U)), 0x1ULL, false, 0x0U, "DosPathToSessionPathA[invalid_handle_scratch]");
    // kernel32!DosPathToSessionPathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDosPathToSessionPathW(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t**>(0ULL)), 0x0ULL, false, 0x57U, "DosPathToSessionPathW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDosPathToSessionPathW(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t**>(2U)), 0x1ULL, false, 0x0U, "DosPathToSessionPathW[invalid_handle_scratch]");
    // kernel32!DuplicateConsoleHandle
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeDuplicateConsoleHandle(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "DuplicateConsoleHandle[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeDuplicateConsoleHandle(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "DuplicateConsoleHandle[null_zero]");
    // kernel32!DuplicateEncryptionInfoFileExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateEncryptionInfoFileExt(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0xCBU, "DuplicateEncryptionInfoFileExt[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateEncryptionInfoFileExt(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "DuplicateEncryptionInfoFileExt[arg0_one]");
    // kernel32!DuplicateHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateHandle(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "DuplicateHandle[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateHandle(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "DuplicateHandle[null_zero]");
    // kernel32!DuplicatePackageVirtualizationContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicatePackageVirtualizationContext(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x80070006ULL, false, 0x0U, "DuplicatePackageVirtualizationContext[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicatePackageVirtualizationContext(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x80070057ULL, false, 0x0U, "DuplicatePackageVirtualizationContext[invalid_handle_scratch]");
    // kernel32!EnableThreadProfiling
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableThreadProfiling(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x6ULL, false, 0x0U, "EnableThreadProfiling[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableThreadProfiling(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), bank.Scratch<HANDLE*>(3U)), 0x6ULL, false, 0x0U, "EnableThreadProfiling[calib_invalid_handle_scratch]");
}

TEST(Func_Cap3_Kernel32, Group_07)
{
    RaiiBank bank;
    // kernel32!EnterSynchronizationBarrier
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnterSynchronizationBarrier(FromBits<SYNCHRONIZATION_BARRIER*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "EnterSynchronizationBarrier[calib_null_zero]");
    // kernel32!EnterUmsSchedulingMode
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnterUmsSchedulingMode(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x32U, "EnterUmsSchedulingMode[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnterUmsSchedulingMode(FromBits<void*>(0ULL)), 0x0ULL, false, 0x32U, "EnterUmsSchedulingMode[null_zero]");
#else
    { const auto missing = API::ResolveEnterUmsSchedulingMode(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!EnumCalendarInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoA[alt_flags_1]");
    // kernel32!EnumCalendarInfoExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoExA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoExA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoExA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoExA[alt_flags_1]");
    // kernel32!EnumCalendarInfoExEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoExEx(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoExEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoExEx(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoExEx[invalid_handle_scratch]");
    // kernel32!EnumCalendarInfoExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoExW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoExW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoExW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoExW[alt_flags_1]");
    // kernel32!EnumCalendarInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumCalendarInfoW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumCalendarInfoW[alt_flags_1]");
    // kernel32!EnumDateFormatsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsA[alt_flags_invalid]");
    // kernel32!EnumDateFormatsExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsExA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsExA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsExA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsExA[alt_flags_invalid]");
    // kernel32!EnumDateFormatsExEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsExEx(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsExEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsExEx(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsExEx[invalid_handle_scratch]");
    // kernel32!EnumDateFormatsExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsExW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsExW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsExW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsExW[alt_flags_invalid]");
    // kernel32!EnumDateFormatsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDateFormatsW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumDateFormatsW[alt_flags_invalid]");
    // kernel32!EnumLanguageGroupLocalesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumLanguageGroupLocalesA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumLanguageGroupLocalesA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumLanguageGroupLocalesA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumLanguageGroupLocalesA[alt_flags_invalid]");
    // kernel32!EnumLanguageGroupLocalesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumLanguageGroupLocalesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumLanguageGroupLocalesW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumLanguageGroupLocalesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumLanguageGroupLocalesW[alt_flags_invalid]");
    // kernel32!EnumSystemCodePagesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemCodePagesA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumSystemCodePagesA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemCodePagesA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumSystemCodePagesA[alt_flags_invalid]");
    // kernel32!EnumSystemCodePagesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemCodePagesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumSystemCodePagesW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemCodePagesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumSystemCodePagesW[alt_flags_invalid]");
    // kernel32!EnumSystemGeoID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemGeoID(FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "EnumSystemGeoID[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemGeoID(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "EnumSystemGeoID[alt_flags_invalid]");
    // kernel32!EnumSystemGeoNames
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemGeoNames(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumSystemGeoNames[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemGeoNames(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumSystemGeoNames[alt_flags_invalid]");
    // kernel32!EnumSystemLanguageGroupsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLanguageGroupsA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumSystemLanguageGroupsA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLanguageGroupsA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumSystemLanguageGroupsA[alt_flags_invalid]");
    // kernel32!EnumSystemLanguageGroupsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLanguageGroupsW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumSystemLanguageGroupsW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLanguageGroupsW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumSystemLanguageGroupsW[alt_flags_invalid]");
    // kernel32!EnumSystemLocalesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLocalesA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumSystemLocalesA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLocalesA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumSystemLocalesA[alt_flags_invalid]");
    // kernel32!EnumSystemLocalesEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLocalesEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::intptr_t>(1ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x57U, "EnumSystemLocalesEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLocalesEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x57U, "EnumSystemLocalesEx[invalid_handle_scratch]");
    // kernel32!EnumSystemLocalesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLocalesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumSystemLocalesW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumSystemLocalesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumSystemLocalesW[alt_flags_invalid]");
    // kernel32!EnumTimeFormatsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumTimeFormatsA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumTimeFormatsA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumTimeFormatsA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x3ECU, "EnumTimeFormatsA[alt_flags_invalid]");
    // kernel32!EnumTimeFormatsEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumTimeFormatsEx(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumTimeFormatsEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumTimeFormatsEx(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumTimeFormatsEx[invalid_handle_scratch]");
}

TEST(Func_Cap3_Kernel32, Group_08)
{
    RaiiBank bank;
    // kernel32!EnumTimeFormatsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumTimeFormatsW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumTimeFormatsW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumTimeFormatsW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumTimeFormatsW[alt_flags_invalid]");
    // kernel32!EnumUILanguagesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumUILanguagesA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumUILanguagesA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumUILanguagesA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumUILanguagesA[alt_flags_invalid]");
    // kernel32!EnumUILanguagesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumUILanguagesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x57U, "EnumUILanguagesW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumUILanguagesW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "EnumUILanguagesW[alt_flags_invalid]");
    // kernel32!EnumerateLocalComputerNamesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateLocalComputerNamesA(FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), bank.Scratch<char*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x57ULL, false, 0x0U, "EnumerateLocalComputerNamesA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateLocalComputerNamesA(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0xEAULL, false, 0xEAU, "EnumerateLocalComputerNamesA[invalid_handle_scratch]");
    // kernel32!EnumerateLocalComputerNamesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateLocalComputerNamesW(FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), bank.Scratch<wchar_t*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x57ULL, false, 0x0U, "EnumerateLocalComputerNamesW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumerateLocalComputerNamesW(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0xEAULL, false, 0xEAU, "EnumerateLocalComputerNamesW[invalid_handle_scratch]");
    // kernel32!EraseTape
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEraseTape(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x6ULL, false, 0x6U, "EraseTape[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEraseTape(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x6ULL, false, 0x6U, "EraseTape[null_zero]");
    // kernel32!EscapeCommFunction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEscapeCommFunction(bank.LiveFile<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "EscapeCommFunction[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEscapeCommFunction(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "EscapeCommFunction[null_zero]");
    // kernel32!ExecuteUmsThread
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExecuteUmsThread(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x32U, "ExecuteUmsThread[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExecuteUmsThread(FromBits<void*>(0ULL)), 0x0ULL, false, 0x32U, "ExecuteUmsThread[null_zero]");
#else
    { const auto missing = API::ResolveExecuteUmsThread(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!FindActCtxSectionGuidWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindActCtxSectionGuidWorker(FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x57U, "FindActCtxSectionGuidWorker[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindActCtxSectionGuidWorker(FromBits<std::int32_t>(0ULL), InvalidGuidPtr<void*>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), InvalidGuidPtr<void*>(), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x57U, "FindActCtxSectionGuidWorker[calib_typed_scratch]");
    // kernel32!FindActCtxSectionStringWWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindActCtxSectionStringWWorker(FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x57U, "FindActCtxSectionStringWWorker[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindActCtxSectionStringWWorker(FromBits<std::int32_t>(0ULL), InvalidGuidPtr<void*>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x57U, "FindActCtxSectionStringWWorker[calib_typed_alpha_cap256]");
    // kernel32!FindFirstChangeNotificationA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstChangeNotificationA(FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstChangeNotificationA[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstChangeNotificationA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstChangeNotificationA[invalid_handle_scratch]");
    // kernel32!FindFirstChangeNotificationW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstChangeNotificationW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstChangeNotificationW[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstChangeNotificationW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstChangeNotificationW[invalid_handle_scratch]");
    // kernel32!FindFirstFileNameTransactedW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileNameTransactedW(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<wchar_t*>(3U), InvalidHandle<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileNameTransactedW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileNameTransactedW(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<wchar_t*>(3U), InvalidHandle<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileNameTransactedW[calib_typed_scratch]");
    // kernel32!FindFirstFileTransactedA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileTransactedA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileTransactedA[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileTransactedA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileTransactedA[invalid_handle_scratch]");
    // kernel32!FindFirstFileTransactedW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileTransactedW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileTransactedW[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstFileTransactedW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstFileTransactedW[invalid_handle_scratch]");
    // kernel32!FindFirstStreamTransactedW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstStreamTransactedW(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 256U), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstStreamTransactedW[calib_typed_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstStreamTransactedW(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstStreamTransactedW[calib_typed_sized32]");
    // kernel32!FindFirstVolumeMountPointA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstVolumeMountPointA(FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstVolumeMountPointA[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstVolumeMountPointA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstVolumeMountPointA[invalid_handle_scratch]");
    // kernel32!FindFirstVolumeMountPointW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstVolumeMountPointW(FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstVolumeMountPointW[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeFindFirstVolumeMountPointW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "FindFirstVolumeMountPointW[invalid_handle_scratch]");
    // kernel32!FindNextChangeNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindNextChangeNotification(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "FindNextChangeNotification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindNextChangeNotification(FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x6U, "FindNextChangeNotification[arg0_one]");
    // kernel32!FindPackagesByPackageFamily
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindPackagesByPackageFamily(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<wchar_t*>(5U), bank.Scratch<std::uint32_t*>(6U)), 0x57ULL, false, 0x0U, "FindPackagesByPackageFamily[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindPackagesByPackageFamily(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "FindPackagesByPackageFamily[null_zero]");
    // kernel32!FindResourceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindResourceW(FromBits<HMODULE>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x714U, "FindResourceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindResourceW(InvalidHandle<HMODULE>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x714U, "FindResourceW[calib_invalid_handle_scratch]");
    // kernel32!FindStringOrdinal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindStringOrdinal(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "FindStringOrdinal[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindStringOrdinal(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(kScratchBytes), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(kScratchBytes), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0xFFFFFFFFULL, false, 0x57U, "FindStringOrdinal[calib_typed_alpha_cap256]");
    // kernel32!FlsGetValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlsGetValue(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "FlsGetValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlsGetValue(FromBits<std::uint32_t>(2ULL)), 0x0ULL, false, 0x0U, "FlsGetValue[null_ptr_flag2]");
    // kernel32!FlushFileBuffers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushFileBuffers(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "FlushFileBuffers[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushFileBuffers(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "FlushFileBuffers[calib_invalid_handle_zero]");
    // kernel32!FlushInstructionCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushInstructionCache(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x1ULL, false, 0x0U, "FlushInstructionCache[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushInstructionCache(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL), FromBits<std::size_t>(1ULL)), 0x1ULL, false, 0x0U, "FlushInstructionCache[null_ptr_flag1]");
}

TEST(Func_Cap3_Kernel32, Group_09)
{
    RaiiBank bank;
    // kernel32!FlushProcessWriteBuffers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushProcessWriteBuffers(), 0x0ULL, false, 0x0U, "FlushProcessWriteBuffers[zero_arg_idempotent]");
    // kernel32!FlushViewOfFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushViewOfFile(FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x1E7U, "FlushViewOfFile[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushViewOfFile(FromBits<const void*>(0ULL), FromBits<std::size_t>(1ULL)), 0x0ULL, false, 0x1E7U, "FlushViewOfFile[null_ptr_flag1]");
    // kernel32!FormatMessageW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFormatMessageW(FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "FormatMessageW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFormatMessageW(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(4U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x57U, "FormatMessageW[calib_scratch_cap_256]");
    // kernel32!FreeMemoryJobObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeMemoryJobObject(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "FreeMemoryJobObject[null_zero]");
    // kernel32!FreeUserPhysicalPages
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeUserPhysicalPages(FromBits<HANDLE>(0ULL), FromBits<std::uintptr_t*>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "FreeUserPhysicalPages[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeUserPhysicalPages(FromBits<HANDLE>(0ULL), bank.Scratch<std::uintptr_t*>(1U), bank.Scratch<std::uintptr_t*>(2U)), 0x0ULL, false, 0x57U, "FreeUserPhysicalPages[null_first_out_scratch]");
    // kernel32!GetAppContainerAce
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppContainerAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x57U, "GetAppContainerAce[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppContainerAce(FromBits<ACL*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetAppContainerAce[calib_null_zero]");
    // kernel32!GetAppContainerNamedObjectPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppContainerNamedObjectPath(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x57U, "GetAppContainerNamedObjectPath[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppContainerNamedObjectPath(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetAppContainerNamedObjectPath[calib_invalid_handle_zero]");
    // kernel32!GetApplicationRecoveryCallback
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetApplicationRecoveryCallback(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetApplicationRecoveryCallback[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetApplicationRecoveryCallback(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), bank.Scratch<void**>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U)), 0x80070057ULL, false, 0x0U, "GetApplicationRecoveryCallback[invalid_handle_scratch]");
    // kernel32!GetApplicationRecoveryCallbackWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetApplicationRecoveryCallbackWorker(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetApplicationRecoveryCallbackWorker[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetApplicationRecoveryCallbackWorker(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<std::uint64_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U)), { 0x80070006ULL, 0xD0000008ULL }, "GetApplicationRecoveryCallbackWorker[invalid_handle_scratch]");
    // kernel32!GetApplicationRestartSettings
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetApplicationRestartSettings(InvalidHandle<HANDLE>(), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint32_t*>(0ULL)), { 0x80070006ULL, 0xD0000008ULL }, "GetApplicationRestartSettings[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetApplicationRestartSettings(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<std::uint32_t*>(3U)), { 0x80070006ULL, 0xD0000008ULL }, "GetApplicationRestartSettings[invalid_handle_scratch]");
    // kernel32!GetApplicationRestartSettingsWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetApplicationRestartSettingsWorker(InvalidHandle<HANDLE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetApplicationRestartSettingsWorker[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetApplicationRestartSettingsWorker(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U)), { 0x80070006ULL, 0xD0000008ULL }, "GetApplicationRestartSettingsWorker[invalid_handle_scratch]");
    // kernel32!GetApplicationUserModelId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetApplicationUserModelId(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<wchar_t*>(0ULL)), 0x6ULL, false, 0x6U, "GetApplicationUserModelId[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetApplicationUserModelId(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0x6ULL, false, 0x6U, "GetApplicationUserModelId[invalid_handle_scratch]");
    // kernel32!GetAtomNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAtomNameA(FromBits<std::uint16_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0xEAU, "GetAtomNameA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAtomNameA(FromBits<std::uint16_t>(0ULL), bank.Scratch<char*>(1U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "GetAtomNameA[calib_scratch_cap_256]");
    // kernel32!GetBinaryType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetBinaryType(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x7BU, "GetBinaryType[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetBinaryType(FromBits<const char*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x7BU, "GetBinaryType[calib_null_zero]");
    // kernel32!GetComPlusPackageInstallStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetComPlusPackageInstallStatus(), 0x1ULL, false, 0x0U, "GetComPlusPackageInstallStatus[zero_arg_idempotent]");
    // kernel32!GetCommConfig
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommConfig(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x57U, "GetCommConfig[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommConfig(InvalidHandle<HANDLE>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetCommConfig[calib_invalid_handle_zero]");
    // kernel32!GetCommMask
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommMask(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x6U, "GetCommMask[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommMask(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "GetCommMask[calib_invalid_handle_scratch]");
    // kernel32!GetCommModemStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommModemStatus(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x6U, "GetCommModemStatus[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommModemStatus(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "GetCommModemStatus[calib_invalid_handle_scratch]");
    // kernel32!GetCommProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommProperties(bank.LiveFile<HANDLE>(), bank.SizedStruct<COMMPROP*>(1U, 256U)), 0x0ULL, false, 0x57U, "GetCommProperties[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommProperties(InvalidHandle<HANDLE>(), bank.Scratch<COMMPROP*>(1U)), 0x0ULL, false, 0x6U, "GetCommProperties[calib_InvalidHandle]");
    // kernel32!GetCommState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommState(InvalidHandle<HANDLE>(), bank.SizedStruct<DCB*>(1U, 64U)), 0x0ULL, false, 0x6U, "GetCommState[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommState(InvalidHandle<HANDLE>(), bank.SizedStruct<DCB*>(1U, 32U)), 0x0ULL, false, 0x6U, "GetCommState[calib_inv_h_sized32]");
    // kernel32!GetCommTimeouts
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommTimeouts(InvalidHandle<HANDLE>(), bank.Scratch<COMMTIMEOUTS*>(1U)), 0x0ULL, false, 0x6U, "GetCommTimeouts[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCommTimeouts(InvalidHandle<HANDLE>(), FromBits<COMMTIMEOUTS*>(0ULL)), 0x0ULL, false, 0x6U, "GetCommTimeouts[calib_invalid_handle_zero]");
    // kernel32!GetCompressedFileSizeTransactedA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCompressedFileSizeTransactedA(FromPtr<const char*>(kEmptyAnsi), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<HANDLE>(0ULL)), 0xFFFFFFFFULL, false, 0x1A2CU, "GetCompressedFileSizeTransactedA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCompressedFileSizeTransactedA(FromBits<const char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<HANDLE>(0ULL)), 0xFFFFFFFFULL, false, 0x1A2CU, "GetCompressedFileSizeTransactedA[calib_null_zero]");
    // kernel32!GetCompressedFileSizeTransactedW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCompressedFileSizeTransactedW(FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<HANDLE>(0ULL)), 0xFFFFFFFFULL, false, 0x1A2CU, "GetCompressedFileSizeTransactedW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCompressedFileSizeTransactedW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<HANDLE>(0ULL)), 0xFFFFFFFFULL, false, 0x1A2CU, "GetCompressedFileSizeTransactedW[calib_null_zero]");
    // kernel32!GetConsoleCharType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConsoleCharType(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x4001U, "GetConsoleCharType[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConsoleCharType(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x4001U, "GetConsoleCharType[calib_null_zero]");
    // kernel32!GetConsoleCursorMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConsoleCursorMode(FromBits<std::uintptr_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x4001U, "GetConsoleCursorMode[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConsoleCursorMode(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x4001U, "GetConsoleCursorMode[calib_null_zero]");
}

TEST(Func_Cap3_Kernel32, Group_10)
{
    RaiiBank bank;
    // kernel32!GetConsoleFontInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConsoleFontInfo(FromBits<std::uintptr_t>(0ULL), FromBits<char>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x4001U, "GetConsoleFontInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConsoleFontInfo(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<char>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetConsoleFontInfo[calib_scalar_neg42]");
    // kernel32!GetConsoleHardwareState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConsoleHardwareState(FromBits<std::uintptr_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x4001U, "GetConsoleHardwareState[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConsoleHardwareState(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x4001U, "GetConsoleHardwareState[calib_null_zero]");
    // kernel32!GetConsoleKeyboardLayoutNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConsoleKeyboardLayoutNameA(FromBits<wchar_t*>(1ULL)), 0x0ULL, false, 0x4001U, "GetConsoleKeyboardLayoutNameA[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConsoleKeyboardLayoutNameA(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x4001U, "GetConsoleKeyboardLayoutNameA[calib_NullOrEmpty]");
    // kernel32!GetConsoleKeyboardLayoutNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConsoleKeyboardLayoutNameW(FromBits<wchar_t*>(1ULL)), 0x0ULL, false, 0x4001U, "GetConsoleKeyboardLayoutNameW[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConsoleKeyboardLayoutNameW(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x4001U, "GetConsoleKeyboardLayoutNameW[calib_NullOrEmpty]");
    // kernel32!GetConsoleNlsMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConsoleNlsMode(FromBits<std::uintptr_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x4001U, "GetConsoleNlsMode[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetConsoleNlsMode(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x4001U, "GetConsoleNlsMode[calib_null_zero]");
    // kernel32!GetCurrentActCtx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentActCtx(FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x57U, "GetCurrentActCtx[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentActCtx(bank.Scratch<HANDLE*>(0U)), 0x1ULL, false, 0x0U, "GetCurrentActCtx[calib_scratch_zero_len]");
    // kernel32!GetCurrentActCtxWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentActCtxWorker(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "GetCurrentActCtxWorker[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentActCtxWorker(FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetCurrentActCtxWorker[calib_null_zero]");
    // kernel32!GetCurrentApplicationUserModelId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentApplicationUserModelId(FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentApplicationUserModelId[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentApplicationUserModelId(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), bank.Scratch<wchar_t*>(1U)), 0x3D57ULL, false, 0x0U, "GetCurrentApplicationUserModelId[calib_scratch_cap_256]");
    // kernel32!GetCurrentPackageFamilyName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageFamilyName(FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageFamilyName[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageFamilyName(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), bank.Scratch<wchar_t*>(1U)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageFamilyName[calib_scratch_cap_256]");
    // kernel32!GetCurrentPackageFullName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageFullName(FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageFullName[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageFullName(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), bank.Scratch<wchar_t*>(1U)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageFullName[calib_scratch_cap_256]");
    // kernel32!GetCurrentPackageId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageId(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageId[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageId(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), bank.Scratch<std::uint8_t*>(1U)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageId[calib_scratch_cap_256]");
    // kernel32!GetCurrentPackageInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageInfo(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<std::uint8_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x3D54ULL, false, 0x0U, "GetCurrentPackageInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackageInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackageInfo[calib_null_zero]");
    // kernel32!GetCurrentPackagePath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackagePath(bank.OutLen<std::uint32_t*>(0U, 0ULL), bank.Scratch<wchar_t*>(1U)), 0x3D54ULL, false, 0x0U, "GetCurrentPackagePath[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPackagePath(FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetCurrentPackagePath[calib_null_zero]");
    // kernel32!GetCurrentThread
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetCurrentThread(), { 0xFFFFFFFFFFFFFFFEULL, 0xFFFFFFFEULL }, "GetCurrentThread[zero_arg_idempotent]");
    // kernel32!GetCurrentThreadStackLimits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentThreadStackLimits(bank.Scratch<std::uintptr_t*>(0U), bank.Scratch<std::uintptr_t*>(1U)), 0x0ULL, false, 0x0U, "GetCurrentThreadStackLimits[invalid_handle_scratch]");
    // kernel32!GetCurrentUmsThread
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentUmsThread(), 0x0ULL, false, 0x32U, "GetCurrentUmsThread[zero_arg_idempotent]");
#else
    { const auto missing = API::ResolveGetCurrentUmsThread(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!GetDateFormatAWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDateFormatAWorker(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(5U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "GetDateFormatAWorker[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDateFormatAWorker(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(3U), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(5U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x3ECU, "GetDateFormatAWorker[alt_flags_1]");
    // kernel32!GetDateFormatWWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDateFormatWWorker(bank.Scratch<std::uint32_t*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<wchar_t*>(4U), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "GetDateFormatWWorker[sized_scratch_buf]");
    // kernel32!GetDefaultCommConfigA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDefaultCommConfigA(FromPtr<const char*>(kSampleAnsi), FromBits<COMMCONFIG*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x57U, "GetDefaultCommConfigA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDefaultCommConfigA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<COMMCONFIG*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x57U, "GetDefaultCommConfigA[invalid_handle_scratch]");
    // kernel32!GetDefaultCommConfigW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDefaultCommConfigW(FromPtr<const wchar_t*>(kSampleWide), FromBits<COMMCONFIG*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x57U, "GetDefaultCommConfigW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDefaultCommConfigW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<COMMCONFIG*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x57U, "GetDefaultCommConfigW[invalid_handle_scratch]");
    // kernel32!GetDevicePowerState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDevicePowerState(InvalidHandle<HANDLE>(), bank.OutLen<std::int32_t*>(1U, 0ULL)), 0x0ULL, false, 0x6U, "GetDevicePowerState[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDevicePowerState(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "GetDevicePowerState[calib_invalid_handle_scratch]");
    // kernel32!GetDurationFormat
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDurationFormat(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const SYSTEMTIME*>(0ULL), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x4ULL, false, 0x0U, "GetDurationFormat[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDurationFormat(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const SYSTEMTIME*>(2U), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(5U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "GetDurationFormat[invalid_handle_scratch]");
    // kernel32!GetDurationFormatEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDurationFormatEx(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<const SYSTEMTIME*>(0ULL), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetDurationFormatEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDurationFormatEx(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<const SYSTEMTIME*>(2U), FromBits<std::uint64_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(5U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "GetDurationFormatEx[invalid_handle_scratch]");
    // kernel32!GetEncryptedFileVersionExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEncryptedFileVersionExt(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetEncryptedFileVersionExt[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEncryptedFileVersionExt(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x57ULL, false, 0xCBU, "GetEncryptedFileVersionExt[calib_scratch_zero_len]");
    // kernel32!GetExitCodeProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExitCodeProcess(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetExitCodeProcess[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExitCodeProcess(FromBits<HANDLE>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "GetExitCodeProcess[null_first_out_scratch]");
}

TEST(Func_Cap3_Kernel32, Group_11)
{
    RaiiBank bank;
    // kernel32!GetExitCodeThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExitCodeThread(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "GetExitCodeThread[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExitCodeThread(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetExitCodeThread[calib_invalid_handle_zero]");
    // kernel32!GetExpandedNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExpandedNameA(bank.Scratch<char*>(0U), bank.Scratch<char*>(1U)), 0xFFFFFFF9ULL, false, 0xDU, "GetExpandedNameA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExpandedNameA(FromBits<char*>(0ULL), FromBits<char*>(0ULL)), 0xFFFFFFF9ULL, false, 0xDU, "GetExpandedNameA[calib_null_zero]");
    // kernel32!GetFileAttributesTransactedA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileAttributesTransactedA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x1A2CU, "GetFileAttributesTransactedA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileAttributesTransactedA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x1A2CU, "GetFileAttributesTransactedA[calib_null_zero]");
    // kernel32!GetFileAttributesTransactedW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileAttributesTransactedW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x1A2CU, "GetFileAttributesTransactedW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileAttributesTransactedW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x1A2CU, "GetFileAttributesTransactedW[calib_null_zero]");
    // kernel32!GetFileBandwidthReservation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileBandwidthReservation(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::int32_t*>(3U, 0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x0ULL, false, 0x6U, "GetFileBandwidthReservation[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileBandwidthReservation(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::int32_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<std::uint32_t*>(5U)), 0x0ULL, false, 0x6U, "GetFileBandwidthReservation[calib_invalid_handle_scratch]");
    // kernel32!GetFileInformationByHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileInformationByHandle(InvalidHandle<HANDLE>(), bank.Scratch<BY_HANDLE_FILE_INFORMATION*>(1U)), 0x0ULL, false, 0x6U, "GetFileInformationByHandle[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileInformationByHandle(InvalidHandle<HANDLE>(), FromBits<BY_HANDLE_FILE_INFORMATION*>(0ULL)), 0x0ULL, false, 0x6U, "GetFileInformationByHandle[calib_invalid_handle_zero]");
    // kernel32!GetFileInformationByName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileInformationByName(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "GetFileInformationByName[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileInformationByName(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "GetFileInformationByName[calib_empty_str]");
    // kernel32!GetFileMUIInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileMUIInfo(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x57U, "GetFileMUIInfo[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileMUIInfo(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetFileMUIInfo[calib_null_zero]");
    // kernel32!GetFileMUIPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileMUIPath(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<wchar_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint64_t*>(6U, 0ULL)), 0x0ULL, false, 0x57U, "GetFileMUIPath[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileMUIPath(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetFileMUIPath[calib_null_zero]");
    // kernel32!GetFileSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileSize(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0xFFFFFFFFULL, false, 0x6U, "GetFileSize[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileSize(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "GetFileSize[calib_invalid_handle_zero]");
    // kernel32!GetFileSizeEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileSizeEx(InvalidHandle<HANDLE>(), bank.Scratch<LARGE_INTEGER*>(1U)), 0x0ULL, false, 0x6U, "GetFileSizeEx[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileSizeEx(InvalidHandle<HANDLE>(), bank.OutLen<LARGE_INTEGER*>(1U, 0ULL)), 0x0ULL, false, 0x6U, "GetFileSizeEx[calib_invalid_handle_scratch]");
    // kernel32!GetFileTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileTime(InvalidHandle<HANDLE>(), bank.Scratch<FILETIME*>(1U), bank.Scratch<FILETIME*>(2U), bank.Scratch<FILETIME*>(3U)), 0x0ULL, false, 0x6U, "GetFileTime[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileTime(InvalidHandle<HANDLE>(), FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL)), 0x0ULL, false, 0x6U, "GetFileTime[calib_invalid_handle_zero]");
    // kernel32!GetFileType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileType(bank.LiveFile<HANDLE>()), 0x1ULL, false, 0x0U, "GetFileType[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileType(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "GetFileType[calib_InvalidHandle]");
    // kernel32!GetFirmwareEnvironmentVariableA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFirmwareEnvironmentVariableA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetFirmwareEnvironmentVariableA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFirmwareEnvironmentVariableA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetFirmwareEnvironmentVariableA[calib_null_zero]");
    // kernel32!GetFirmwareEnvironmentVariableExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFirmwareEnvironmentVariableExA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x57U, "GetFirmwareEnvironmentVariableExA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFirmwareEnvironmentVariableExA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetFirmwareEnvironmentVariableExA[calib_null_zero]");
    // kernel32!GetFirmwareEnvironmentVariableExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFirmwareEnvironmentVariableExW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x57U, "GetFirmwareEnvironmentVariableExW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFirmwareEnvironmentVariableExW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetFirmwareEnvironmentVariableExW[calib_null_zero]");
    // kernel32!GetFirmwareEnvironmentVariableW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFirmwareEnvironmentVariableW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetFirmwareEnvironmentVariableW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFirmwareEnvironmentVariableW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetFirmwareEnvironmentVariableW[calib_null_zero]");
    // kernel32!GetFirmwareType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFirmwareType(FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetFirmwareType[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFirmwareType(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "GetFirmwareType[calib_scratch_zero_len]");
    // kernel32!GetFullPathNameTransactedA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFullPathNameTransactedA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.Scratch<void*>(3U), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x1A2CU, "GetFullPathNameTransactedA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFullPathNameTransactedA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x1A2CU, "GetFullPathNameTransactedA[calib_null_zero]");
    // kernel32!GetFullPathNameTransactedW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFullPathNameTransactedW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.Scratch<void*>(3U), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x1A2CU, "GetFullPathNameTransactedW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFullPathNameTransactedW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x1A2CU, "GetFullPathNameTransactedW[calib_null_zero]");
    // kernel32!GetHandleInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetHandleInformation(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x6U, "GetHandleInformation[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetHandleInformation(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "GetHandleInformation[calib_invalid_handle_scratch]");
    // kernel32!GetIoRingInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIoRingInfo(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0x80070006ULL, false, 0x0U, "GetIoRingInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIoRingInfo(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070006ULL, false, 0x0U, "GetIoRingInfo[calib_null_zero]");
    // kernel32!GetLargePageMinimum
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLargePageMinimum(), 0x200000ULL, false, 0x0U, "GetLargePageMinimum[calib_ZeroArgQuery]");
    // kernel32!GetLastError
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLastError(), 0xBADF00DULL, false, 0x0U, "GetLastError[zero_arg_idempotent]");
    // kernel32!GetLogicalProcessorInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLogicalProcessorInformation(FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x7AU, "GetLogicalProcessorInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLogicalProcessorInformation(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetLogicalProcessorInformation[calib_null_zero]");
}

TEST(Func_Cap3_Kernel32, Group_12)
{
    RaiiBank bank;
    // kernel32!GetLogicalProcessorInformationEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLogicalProcessorInformationEx(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x7AU, "GetLogicalProcessorInformationEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLogicalProcessorInformationEx(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetLogicalProcessorInformationEx[calib_null_zero]");
    // kernel32!GetLongPathNameTransactedA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLongPathNameTransactedA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x1A2CU, "GetLongPathNameTransactedA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLongPathNameTransactedA(FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x1A2CU, "GetLongPathNameTransactedA[calib_null_zero]");
    // kernel32!GetLongPathNameTransactedW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLongPathNameTransactedW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x1A2CU, "GetLongPathNameTransactedW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLongPathNameTransactedW(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x1A2CU, "GetLongPathNameTransactedW[calib_null_zero]");
    // kernel32!GetMachineTypeAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMachineTypeAttributes(FromBits<std::uint16_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "GetMachineTypeAttributes[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMachineTypeAttributes(FromBits<std::uint16_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(1U, 256U)), 0x0ULL, false, 0x0U, "GetMachineTypeAttributes[calib_typed_scratch]");
    // kernel32!GetMaximumProcessorGroupCount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMaximumProcessorGroupCount(), 0x1ULL, false, 0x7AU, "GetMaximumProcessorGroupCount[zero_arg_idempotent]");
    // kernel32!GetMemoryErrorHandlingCapabilities
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMemoryErrorHandlingCapabilities(bank.OutLen<std::uint32_t*>(0U, 0ULL)), 0x1ULL, false, 0x490U, "GetMemoryErrorHandlingCapabilities[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMemoryErrorHandlingCapabilities(bank.Scratch<std::uint32_t*>(0U)), 0x1ULL, false, 0x490U, "GetMemoryErrorHandlingCapabilities[calib_scratch_zero_len]");
    // kernel32!GetModuleFileNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleFileNameA(InvalidHandle<HMODULE>(), bank.OutLen<char*>(1U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetModuleFileNameA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleFileNameA(InvalidHandle<HMODULE>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetModuleFileNameA[calib_invalid_handle_zero]");
    // kernel32!GetModuleFileNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleFileNameW(InvalidHandle<HMODULE>(), bank.OutLen<wchar_t*>(1U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetModuleFileNameW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleFileNameW(InvalidHandle<HMODULE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetModuleFileNameW[calib_invalid_handle_zero]");
    // kernel32!GetModuleHandleA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleHandleA(FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x7EU, "GetModuleHandleA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleHandleA(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x7EU, "GetModuleHandleA[invalid_handle_scratch]");
    // kernel32!GetModuleHandleExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleHandleExA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<HMODULE*>(0ULL)), 0x0ULL, false, 0x57U, "GetModuleHandleExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleHandleExA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<HMODULE*>(2U)), 0x0ULL, false, 0x7EU, "GetModuleHandleExA[invalid_handle_scratch]");
    // kernel32!GetModuleHandleExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleHandleExW(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<HMODULE*>(0ULL)), 0x0ULL, false, 0x57U, "GetModuleHandleExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleHandleExW(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<HMODULE*>(2U)), 0x0ULL, false, 0x7EU, "GetModuleHandleExW[invalid_handle_scratch]");
    // kernel32!GetModuleHandleW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleHandleW(FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x7EU, "GetModuleHandleW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetModuleHandleW(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x7EU, "GetModuleHandleW[invalid_handle_scratch]");
    // kernel32!GetNamedPipeAttribute
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeAttribute(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::size_t*>(4U, 0ULL)), 0x0ULL, false, 0x6U, "GetNamedPipeAttribute[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeAttribute(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.SizedStruct<void*>(3U, 64U), bank.OutLen<std::size_t*>(4U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetNamedPipeAttribute[calib_inv_h_scratch]");
    // kernel32!GetNamedPipeClientComputerNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeClientComputerNameA(InvalidHandle<HANDLE>(), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetNamedPipeClientComputerNameA[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeClientComputerNameA(InvalidHandle<HANDLE>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetNamedPipeClientComputerNameA[calib_invalid_handle_zero]");
    // kernel32!GetNamedPipeClientComputerNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeClientComputerNameW(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetNamedPipeClientComputerNameW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeClientComputerNameW(InvalidHandle<HANDLE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetNamedPipeClientComputerNameW[calib_invalid_handle_zero]");
    // kernel32!GetNamedPipeClientProcessId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeClientProcessId(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetNamedPipeClientProcessId[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeClientProcessId(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "GetNamedPipeClientProcessId[invalid_handle_scratch]");
    // kernel32!GetNamedPipeClientSessionId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeClientSessionId(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x6U, "GetNamedPipeClientSessionId[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeClientSessionId(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "GetNamedPipeClientSessionId[calib_invalid_handle_scratch]");
    // kernel32!GetNamedPipeHandleStateA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeHandleStateA(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<char*>(5U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetNamedPipeHandleStateA[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeHandleStateA(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<char*>(5U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetNamedPipeHandleStateA[calib_invalid_handle_scratch]");
    // kernel32!GetNamedPipeHandleStateW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeHandleStateW(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<wchar_t*>(5U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetNamedPipeHandleStateW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeHandleStateW(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<wchar_t*>(5U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetNamedPipeHandleStateW[calib_invalid_handle_scratch]");
    // kernel32!GetNamedPipeServerProcessId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeServerProcessId(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetNamedPipeServerProcessId[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeServerProcessId(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "GetNamedPipeServerProcessId[invalid_handle_scratch]");
    // kernel32!GetNamedPipeServerSessionId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeServerSessionId(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x6U, "GetNamedPipeServerSessionId[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNamedPipeServerSessionId(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "GetNamedPipeServerSessionId[calib_invalid_handle_scratch]");
    // kernel32!GetNativeSystemInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNativeSystemInfo(bank.SizedStruct<SYSTEM_INFO*>(0U, 256U)), 0x0ULL, false, 0x0U, "GetNativeSystemInfo[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNativeSystemInfo(bank.SizedStruct<SYSTEM_INFO*>(0U, 32U)), 0x0ULL, false, 0x0U, "GetNativeSystemInfo[calib_typed_sized32]");
    // kernel32!GetNextUmsListItem
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNextUmsListItem(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x32U, "GetNextUmsListItem[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNextUmsListItem(FromBits<void*>(0ULL)), 0x0ULL, false, 0x32U, "GetNextUmsListItem[null_zero]");
#else
    { const auto missing = API::ResolveGetNextUmsListItem(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!GetNextVDMCommand
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNextVDMCommand(FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x5U, "GetNextVDMCommand[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNextVDMCommand(bank.Scratch<HANDLE*>(0U)), 0x0ULL, false, 0x0U, "GetNextVDMCommand[calib_scratch_zero_len]");
    // kernel32!GetNumaAvailableMemoryNode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaAvailableMemoryNode(FromBits<std::uint8_t>(1ULL), bank.OutLen<std::uint64_t*>(1U, 0ULL)), 0x0ULL, false, 0x57U, "GetNumaAvailableMemoryNode[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaAvailableMemoryNode(FromBits<std::uint8_t>(0ULL), bank.OutLen<std::uint64_t*>(1U, 0ULL)), 0x1ULL, false, 0x0U, "GetNumaAvailableMemoryNode[calib_scratch_zero_len]");
}

TEST(Func_Cap3_Kernel32, Group_13)
{
    RaiiBank bank;
    // kernel32!GetNumaAvailableMemoryNodeEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaAvailableMemoryNodeEx(FromBits<std::uint16_t>(1ULL), bank.OutLen<std::uint64_t*>(1U, 0ULL)), 0x0ULL, false, 0x57U, "GetNumaAvailableMemoryNodeEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaAvailableMemoryNodeEx(FromBits<std::uint16_t>(0ULL), bank.OutLen<std::uint64_t*>(1U, 0ULL)), 0x1ULL, false, 0x0U, "GetNumaAvailableMemoryNodeEx[calib_scratch_zero_len]");
    // kernel32!GetNumaHighestNodeNumber
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaHighestNodeNumber(bank.Scratch<std::uint32_t*>(0U)), 0x1ULL, false, 0x0U, "GetNumaHighestNodeNumber[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaHighestNodeNumber(bank.SizedStruct<std::uint32_t*>(0U, 32U)), 0x1ULL, false, 0x0U, "GetNumaHighestNodeNumber[calib_typed_sized32]");
    // kernel32!GetNumaNodeNumberFromHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaNodeNumberFromHandle(FromBits<HANDLE>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetNumaNodeNumberFromHandle[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaNodeNumberFromHandle(InvalidHandle<HANDLE>(), bank.Scratch<std::uint16_t*>(1U)), 0x0ULL, false, 0x6U, "GetNumaNodeNumberFromHandle[calib_InvalidHandle]");
    // kernel32!GetNumaNodeProcessorMask
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaNodeProcessorMask(FromBits<std::uint8_t>(1ULL), bank.Scratch<std::uint64_t*>(1U)), 0x0ULL, false, 0x57U, "GetNumaNodeProcessorMask[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaNodeProcessorMask(FromBits<std::uint8_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint64_t*>(1U)), 0x0ULL, false, 0x57U, "GetNumaNodeProcessorMask[alt_flags_invalid]");
    // kernel32!GetNumaNodeProcessorMask2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaNodeProcessorMask2(FromBits<std::uint16_t>(1ULL), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL), bank.Scratch<std::uint16_t*>(3U)), 0x0ULL, false, 0x57U, "GetNumaNodeProcessorMask2[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaNodeProcessorMask2(FromBits<std::uint16_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL), bank.Scratch<std::uint16_t*>(3U)), 0x0ULL, false, 0x57U, "GetNumaNodeProcessorMask2[alt_flags_invalid]");
    // kernel32!GetNumaNodeProcessorMaskEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaNodeProcessorMaskEx(FromBits<std::uint16_t>(1ULL), FromBits<GROUP_AFFINITY*>(0ULL)), 0x0ULL, false, 0x57U, "GetNumaNodeProcessorMaskEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaNodeProcessorMaskEx(FromBits<std::uint16_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<GROUP_AFFINITY*>(0ULL)), 0x0ULL, false, 0x57U, "GetNumaNodeProcessorMaskEx[alt_flags_invalid]");
    // kernel32!GetNumaProcessorNode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaProcessorNode(FromBits<std::uint8_t>(1ULL), bank.Scratch<std::uint8_t*>(1U)), 0x1ULL, false, 0x0U, "GetNumaProcessorNode[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaProcessorNode(FromBits<std::uint8_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint8_t*>(1U)), 0x0ULL, false, 0x57U, "GetNumaProcessorNode[alt_flags_invalid]");
    // kernel32!GetNumaProximityNode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaProximityNode(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint8_t*>(1U)), 0x0ULL, false, 0x490U, "GetNumaProximityNode[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaProximityNode(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(1U)), 0x1ULL, false, 0x0U, "GetNumaProximityNode[calib_scratch_zero_len]");
    // kernel32!GetNumaProximityNodeEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaProximityNodeEx(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint16_t*>(1U)), 0x0ULL, false, 0x490U, "GetNumaProximityNodeEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNumaProximityNodeEx(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint16_t*>(1U)), 0x0ULL, false, 0x490U, "GetNumaProximityNodeEx[alt_flags_invalid]");
    // kernel32!GetOverlappedResult
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOverlappedResult(InvalidHandle<HANDLE>(), bank.SizedStruct<OVERLAPPED*>(1U, 64U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x13DU, "GetOverlappedResult[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOverlappedResult(InvalidHandle<HANDLE>(), bank.SizedStruct<OVERLAPPED*>(1U, 32U), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x13DU, "GetOverlappedResult[calib_inv_h_sized32]");
    // kernel32!GetOverlappedResultEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOverlappedResultEx(InvalidHandle<HANDLE>(), bank.SizedStruct<OVERLAPPED*>(1U, 64U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetOverlappedResultEx[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOverlappedResultEx(InvalidHandle<HANDLE>(), bank.SizedStruct<OVERLAPPED*>(1U, 32U), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetOverlappedResultEx[calib_inv_h_sized32]");
    // kernel32!GetPackageApplicationIds
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageApplicationIds(bank.Scratch<void*>(0U), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<std::uint8_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x3D57ULL, false, 0x0U, "GetPackageApplicationIds[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageApplicationIds(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageApplicationIds[calib_null_zero]");
    // kernel32!GetPackageFamilyName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageFamilyName(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<wchar_t*>(0ULL)), 0x6ULL, false, 0x6U, "GetPackageFamilyName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageFamilyName(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0x6ULL, false, 0x6U, "GetPackageFamilyName[invalid_handle_scratch]");
    // kernel32!GetPackageFullName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageFullName(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<wchar_t*>(0ULL)), 0x6ULL, false, 0x6U, "GetPackageFullName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageFullName(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0x6ULL, false, 0x6U, "GetPackageFullName[invalid_handle_scratch]");
    // kernel32!GetPackageId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageId(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<std::uint8_t*>(0ULL)), 0x6ULL, false, 0x6U, "GetPackageId[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageId(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<std::uint8_t*>(2U)), 0x6ULL, false, 0x6U, "GetPackageId[invalid_handle_scratch]");
    // kernel32!GetPackageInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageInfo(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<std::uint8_t*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x57ULL, false, 0x0U, "GetPackageInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackageInfo(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackageInfo[calib_null_zero]");
    // kernel32!GetPackagePath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagePath(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<wchar_t*>(3U)), 0x57ULL, false, 0x0U, "GetPackagePath[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagePath(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackagePath[calib_null_zero]");
    // kernel32!GetPackagePathByFullName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagePathByFullName(FromPtr<const wchar_t*>(kNonexistentWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0x57ULL, false, 0x0U, "GetPackagePathByFullName[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagePathByFullName(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetPackagePathByFullName[calib_null_zero]");
    // kernel32!GetPackagesByPackageFamily
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagesByPackageFamily(FromPtr<const wchar_t*>(kNonexistentWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<wchar_t*>(4U)), 0x57ULL, false, 0x0U, "GetPackagesByPackageFamily[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPackagesByPackageFamily(FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<wchar_t*>(4U)), 0xEAULL, false, 0x0U, "GetPackagesByPackageFamily[calib_empty_str]");
    // kernel32!GetPrivateProfileSectionA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPrivateProfileSectionA(FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x57U, "GetPrivateProfileSectionA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPrivateProfileSectionA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x5U, "GetPrivateProfileSectionA[invalid_handle_scratch]");
    // kernel32!GetPrivateProfileSectionNamesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPrivateProfileSectionNamesA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x57U, "GetPrivateProfileSectionNamesA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPrivateProfileSectionNamesA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x5U, "GetPrivateProfileSectionNamesA[invalid_handle_scratch]");
    // kernel32!GetProcAddress
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcAddress(bank.LiveModule<HMODULE>(), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x7FU, "GetProcAddress[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcAddress(InvalidHandle<HMODULE>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x7EU, "GetProcAddress[invalid_handle_scratch]");
    // kernel32!GetProcessDEPPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessDEPPolicy(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessDEPPolicy[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessDEPPolicy(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::int32_t*>(2U)), 0x0ULL, false, 0x6U, "GetProcessDEPPolicy[invalid_handle_scratch]");
    // kernel32!GetProcessDefaultCpuSetMasks
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessDefaultCpuSetMasks(InvalidHandle<HANDLE>(), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessDefaultCpuSetMasks[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessDefaultCpuSetMasks(FromBits<HANDLE>(0ULL), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessDefaultCpuSetMasks[null_zero]");
    // kernel32!GetProcessDefaultCpuSets
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessDefaultCpuSets(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "GetProcessDefaultCpuSets[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessDefaultCpuSets(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetProcessDefaultCpuSets[sized_scratch_buf]");
}

TEST(Func_Cap3_Kernel32, Group_14)
{
    RaiiBank bank;
    // kernel32!GetProcessGroupAffinity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessGroupAffinity(FromBits<HANDLE>(0ULL), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<std::uint16_t*>(2U)), 0x0ULL, false, 0x6U, "GetProcessGroupAffinity[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessGroupAffinity(InvalidHandle<HANDLE>(), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<std::uint16_t*>(2U)), 0x0ULL, false, 0x6U, "GetProcessGroupAffinity[invalid_handle_scratch]");
    // kernel32!GetProcessHandleCount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessHandleCount(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetProcessHandleCount[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessHandleCount(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x6U, "GetProcessHandleCount[invalid_handle_scratch]");
    // kernel32!GetProcessId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessId(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "GetProcessId[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessId(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessId[null_zero]");
    // kernel32!GetProcessIdOfThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessIdOfThread(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessIdOfThread[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessIdOfThread(FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x6U, "GetProcessIdOfThread[arg0_one]");
    // kernel32!GetProcessIoCounters
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessIoCounters(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessIoCounters[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessIoCounters(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "GetProcessIoCounters[invalid_handle_scratch]");
    // kernel32!GetProcessMitigationPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessMitigationPolicy(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x57U, "GetProcessMitigationPolicy[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessMitigationPolicy(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x57U, "GetProcessMitigationPolicy[invalid_handle_scratch]");
    // kernel32!GetProcessPriorityBoost
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessPriorityBoost(InvalidHandle<HANDLE>(), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessPriorityBoost[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessPriorityBoost(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "GetProcessPriorityBoost[invalid_handle_scratch]");
    // kernel32!GetProcessTimes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessTimes(InvalidHandle<HANDLE>(), FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessTimes[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessTimes(InvalidHandle<HANDLE>(), bank.Scratch<FILETIME*>(1U), bank.Scratch<FILETIME*>(2U), bank.Scratch<FILETIME*>(3U), bank.Scratch<FILETIME*>(4U)), 0x0ULL, false, 0x6U, "GetProcessTimes[invalid_handle_scratch]");
    // kernel32!GetProcessVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessVersion(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "GetProcessVersion[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessVersion(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "GetProcessVersion[alt_flags_invalid]");
    // kernel32!GetProcessWorkingSetSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessWorkingSetSize(InvalidHandle<HANDLE>(), bank.OutLen<std::size_t*>(1U, kScratchBytes), bank.OutLen<std::size_t*>(2U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetProcessWorkingSetSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessWorkingSetSize(InvalidHandle<HANDLE>(), bank.OutLen<std::size_t*>(1U, 0ULL), bank.OutLen<std::size_t*>(2U, 0ULL)), 0x0ULL, false, 0x6U, "GetProcessWorkingSetSize[invalid_handle_scratch]");
    // kernel32!GetProcessWorkingSetSizeEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessWorkingSetSizeEx(InvalidHandle<HANDLE>(), bank.OutLen<std::size_t*>(1U, 0ULL), bank.OutLen<std::size_t*>(2U, 0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessWorkingSetSizeEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessWorkingSetSizeEx(FromBits<HANDLE>(0ULL), FromBits<std::size_t*>(0ULL), FromBits<std::size_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetProcessWorkingSetSizeEx[null_zero]");
    // kernel32!GetProcessesInVirtualizationContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessesInVirtualizationContext(FromPtr<const wchar_t*>(kSampleWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<void**>(0ULL)), 0x6F4ULL, false, 0x0U, "GetProcessesInVirtualizationContext[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessesInVirtualizationContext(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0x6F4ULL, false, 0x0U, "GetProcessesInVirtualizationContext[null_zero]");
    // kernel32!GetProcessorSystemCycleTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessorSystemCycleTime(FromBits<std::uint16_t>(0ULL), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x7AU, "GetProcessorSystemCycleTime[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessorSystemCycleTime(FromBits<std::uint16_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetProcessorSystemCycleTime[calib_null_zero]");
    // kernel32!GetProductInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProductInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "GetProductInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProductInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x0ULL, false, 0x0U, "GetProductInfo[calib_scratch_cap_256]");
    // kernel32!GetProfileIntA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProfileIntA(FromPtr<const char*>(kNonexistentAnsi), FromPtr<const char*>(kNonexistentAnsi), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x2U, "GetProfileIntA[calib_nonexistent_path]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProfileIntA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetProfileIntA[calib_null_zero]");
    // kernel32!GetProfileIntW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProfileIntW(FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x2U, "GetProfileIntW[calib_nonexistent_path]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProfileIntW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetProfileIntW[calib_null_zero]");
    // kernel32!GetProfileSectionA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProfileSectionA(FromPtr<const char*>(kNonexistentAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x2U, "GetProfileSectionA[calib_nonexistent_path]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProfileSectionA(FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetProfileSectionA[calib_null_zero]");
    // kernel32!GetProfileSectionW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProfileSectionW(FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x2U, "GetProfileSectionW[calib_nonexistent_path]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProfileSectionW(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetProfileSectionW[calib_null_zero]");
    // kernel32!GetProfileStringA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProfileStringA(FromPtr<const char*>(kNonexistentAnsi), FromPtr<const char*>(kNonexistentAnsi), FromPtr<const char*>(kNonexistentAnsi), bank.Scratch<char*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x2U, "GetProfileStringA[calib_nonexistent_path]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProfileStringA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetProfileStringA[calib_null_zero]");
    // kernel32!GetProfileStringW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProfileStringW(FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x2U, "GetProfileStringW[calib_nonexistent_path]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProfileStringW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetProfileStringW[calib_null_zero]");
    // kernel32!GetStagedPackagePathByFullName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStagedPackagePathByFullName(FromPtr<const wchar_t*>(kNonexistentWide), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0x57ULL, false, 0x0U, "GetStagedPackagePathByFullName[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStagedPackagePathByFullName(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "GetStagedPackagePathByFullName[calib_null_zero]");
    // kernel32!GetStateFolder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStateFolder(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x57U, "GetStateFolder[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStateFolder(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x57U, "GetStateFolder[calib_scratch_zero_len]");
    // kernel32!GetSystemAppDataKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemAppDataKey(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetSystemAppDataKey[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemAppDataKey(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetSystemAppDataKey[calib_scalar_one]");
    // kernel32!GetSystemCpuSetInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemCpuSetInformation(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GetSystemCpuSetInformation[size_query_zero_buf]");
    // kernel32!GetSystemFileCacheSize
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetSystemFileCacheSize(bank.OutLen<std::size_t*>(0U, kScratchBytes), bank.OutLen<std::size_t*>(1U, kScratchBytes), bank.Scratch<std::uint32_t*>(2U)), { 0x1ULL, 0x0ULL }, "GetSystemFileCacheSize[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGetSystemFileCacheSize(bank.OutLen<std::size_t*>(0U, 0ULL), bank.OutLen<std::size_t*>(1U, 0ULL), bank.Scratch<std::uint32_t*>(2U)), { 0x1ULL, 0x0ULL }, "GetSystemFileCacheSize[calib_scratch_zero_len]");
}

TEST(Func_Cap3_Kernel32, Group_15)
{
    RaiiBank bank;
    // kernel32!GetSystemFirmwareTable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemFirmwareTable(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x1U, "GetSystemFirmwareTable[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemFirmwareTable(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x1U, "GetSystemFirmwareTable[calib_scratch_cap_256]");
    // kernel32!GetSystemInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemInfo(bank.SizedStruct<SYSTEM_INFO*>(0U, 256U)), 0x0ULL, false, 0x0U, "GetSystemInfo[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemInfo(bank.SizedStruct<SYSTEM_INFO*>(0U, 32U)), 0x0ULL, false, 0x0U, "GetSystemInfo[calib_typed_sized32]");
    // kernel32!GetSystemPowerStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemPowerStatus(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "GetSystemPowerStatus[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemPowerStatus(bank.SizedStruct<void*>(0U, 256U)), 0x1ULL, false, 0x0U, "GetSystemPowerStatus[calib_typed_scratch]");
    // kernel32!GetSystemRegistryQuota
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemRegistryQuota(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x1ULL, false, 0x0U, "GetSystemRegistryQuota[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemRegistryQuota(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x1ULL, false, 0x0U, "GetSystemRegistryQuota[calib_scratch_zero_len]");
    // kernel32!GetSystemTimes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemTimes(bank.Scratch<FILETIME*>(0U), bank.Scratch<FILETIME*>(1U), bank.Scratch<FILETIME*>(2U)), 0x1ULL, false, 0x0U, "GetSystemTimes[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemTimes(FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL), FromBits<FILETIME*>(0ULL)), 0x1ULL, false, 0x0U, "GetSystemTimes[null_zero]");
    // kernel32!GetTapeParameters
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTapeParameters(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void*>(3U)), 0xEAULL, false, 0x0U, "GetTapeParameters[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTapeParameters(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.SizedStruct<void*>(3U, 64U)), 0x6ULL, false, 0x6U, "GetTapeParameters[calib_inv_h_scratch]");
    // kernel32!GetTapePosition
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTapePosition(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x6ULL, false, 0x6U, "GetTapePosition[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTapePosition(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint32_t*>(2U, 64U), bank.SizedStruct<std::uint32_t*>(3U, 64U), bank.SizedStruct<std::uint32_t*>(4U, 64U)), 0x6ULL, false, 0x6U, "GetTapePosition[calib_inv_h_scratch]");
    // kernel32!GetTapeStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTapeStatus(FromBits<HANDLE>(1ULL)), 0x6ULL, false, 0x6U, "GetTapeStatus[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTapeStatus(InvalidHandle<HANDLE>()), 0x6ULL, false, 0x6U, "GetTapeStatus[calib_InvalidHandle]");
    // kernel32!GetThreadContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadContext(InvalidHandle<HANDLE>(), bank.Scratch<CONTEXT*>(1U)), 0x0ULL, false, 0x6U, "GetThreadContext[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadContext(InvalidHandle<HANDLE>(), FromBits<CONTEXT*>(0ULL)), 0x0ULL, false, 0x6U, "GetThreadContext[calib_invalid_handle_zero]");
    // kernel32!GetThreadDescription
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadDescription(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t**>(1U)), 0xD0000008ULL, false, 0x0U, "GetThreadDescription[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadDescription(InvalidHandle<HANDLE>(), bank.OutLen<wchar_t**>(1U, kScratchBytes)), 0xD0000008ULL, false, 0x0U, "GetThreadDescription[calib_inv_h_scratch]");
    // kernel32!GetThreadErrorMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadErrorMode(), 0x0ULL, false, 0x0U, "GetThreadErrorMode[zero_arg_idempotent]");
    // kernel32!GetThreadGroupAffinity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadGroupAffinity(InvalidHandle<HANDLE>(), bank.Scratch<GROUP_AFFINITY*>(1U)), 0x0ULL, false, 0x6U, "GetThreadGroupAffinity[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadGroupAffinity(InvalidHandle<HANDLE>(), FromBits<GROUP_AFFINITY*>(0ULL)), 0x0ULL, false, 0x0U, "GetThreadGroupAffinity[calib_invalid_handle_zero]");
    // kernel32!GetThreadIOPendingFlag
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadIOPendingFlag(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "GetThreadIOPendingFlag[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadIOPendingFlag(InvalidHandle<HANDLE>(), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetThreadIOPendingFlag[calib_invalid_handle_zero]");
    // kernel32!GetThreadId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadId(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "GetThreadId[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadId(FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x6U, "GetThreadId[arg0_one]");
    // kernel32!GetThreadPriorityBoost
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadPriorityBoost(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "GetThreadPriorityBoost[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadPriorityBoost(InvalidHandle<HANDLE>(), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetThreadPriorityBoost[calib_invalid_handle_zero]");
    // kernel32!GetThreadSelectedCpuSetMasks
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadSelectedCpuSetMasks(InvalidHandle<HANDLE>(), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetThreadSelectedCpuSetMasks[calib_invalid_handle_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadSelectedCpuSetMasks(FromBits<HANDLE>(0ULL), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetThreadSelectedCpuSetMasks[calib_null_zero]");
    // kernel32!GetThreadSelectedCpuSets
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadSelectedCpuSets(InvalidHandle<HANDLE>(), bank.SizedStruct<std::uint32_t*>(1U, 64U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetThreadSelectedCpuSets[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadSelectedCpuSets(InvalidHandle<HANDLE>(), bank.SizedStruct<std::uint32_t*>(1U, 32U), FromBits<std::uint32_t>(16ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "GetThreadSelectedCpuSets[calib_inv_h_sized32]");
    // kernel32!GetThreadTimes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadTimes(InvalidHandle<HANDLE>(), bank.SizedStruct<FILETIME*>(1U, 256U), bank.SizedStruct<FILETIME*>(2U, 256U), bank.SizedStruct<FILETIME*>(3U, 256U), bank.SizedStruct<FILETIME*>(4U, 256U)), 0x0ULL, false, 0x6U, "GetThreadTimes[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadTimes(InvalidHandle<HANDLE>(), bank.Scratch<FILETIME*>(1U), bank.Scratch<FILETIME*>(2U), bank.Scratch<FILETIME*>(3U), bank.Scratch<FILETIME*>(4U)), 0x0ULL, false, 0x6U, "GetThreadTimes[calib_invalid_handle_scratch]");
    // kernel32!GetTimeFormatAWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTimeFormatAWorker(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(5U), FromBits<std::int32_t>(kScratchBytes)), 0x15ULL, false, 0x0U, "GetTimeFormatAWorker[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTimeFormatAWorker(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(3U), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(5U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "GetTimeFormatAWorker[alt_flags_1]");
    // kernel32!GetTimeFormatWWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTimeFormatWWorker(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint16_t*>(2U), bank.Scratch<char*>(3U), bank.Scratch<wchar_t*>(4U), FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "GetTimeFormatWWorker[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTimeFormatWWorker(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint16_t*>(2U), bank.Scratch<char*>(3U), bank.Scratch<wchar_t*>(4U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x7AU, "GetTimeFormatWWorker[alt_flags_invalid]");
    // kernel32!GetUmsCompletionListEvent
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUmsCompletionListEvent(bank.Scratch<void*>(0U), bank.Scratch<HANDLE*>(1U)), 0x0ULL, false, 0x32U, "GetUmsCompletionListEvent[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUmsCompletionListEvent(FromBits<void*>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x32U, "GetUmsCompletionListEvent[null_zero]");
#else
    { const auto missing = API::ResolveGetUmsCompletionListEvent(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!GetUmsSystemThreadInformation
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUmsSystemThreadInformation(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x32U, "GetUmsSystemThreadInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUmsSystemThreadInformation(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x32U, "GetUmsSystemThreadInformation[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveGetUmsSystemThreadInformation(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!GetVDMCurrentDirectories
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetVDMCurrentDirectories(FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(1U)), 0x0ULL, false, 0x57U, "GetVDMCurrentDirectories[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetVDMCurrentDirectories(FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetVDMCurrentDirectories[calib_null_zero]");
    // kernel32!GetVersionExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetVersionExA(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x7AU, "GetVersionExA[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetVersionExA(bank.SizedStruct<void*>(0U, 256U)), 0x0ULL, false, 0x7AU, "GetVersionExA[calib_typed_scratch]");
    // kernel32!GetVersionExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetVersionExW(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x7AU, "GetVersionExW[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetVersionExW(bank.SizedStruct<void*>(0U, 256U)), 0x0ULL, false, 0x7AU, "GetVersionExW[calib_typed_scratch]");
}

TEST(Func_Cap3_Kernel32, Group_16)
{
    RaiiBank bank;
    // kernel32!GetWriteWatch
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWriteWatch(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x3E6U, "GetWriteWatch[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWriteWatch(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::size_t>(kScratchBytes), bank.Scratch<void*>(3U), bank.OutLen<std::uintptr_t*>(4U, kScratchBytes), bank.Scratch<std::uint32_t*>(5U)), 0xFFFFFFFFULL, false, 0x57U, "GetWriteWatch[calib_scratch_cap_256]");
    // kernel32!GlobalFix
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGlobalFix(FromBits<HGLOBAL>(0ULL)), 0x0ULL, false, 0x0U, "GlobalFix[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGlobalFix(FromBits<HGLOBAL>(1ULL)), 0x0ULL, false, 0x0U, "GlobalFix[arg0_one]");
    // kernel32!GlobalGetAtomNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGlobalGetAtomNameA(FromBits<std::uint16_t>(0ULL), bank.Scratch<char*>(1U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "GlobalGetAtomNameA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGlobalGetAtomNameA(FromBits<std::uint16_t>(0ULL), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0xEAU, "GlobalGetAtomNameA[invalid_handle_scratch]");
    // kernel32!GlobalMemoryStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGlobalMemoryStatus(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "GlobalMemoryStatus[invalid_handle_scratch]");
    // kernel32!GlobalUnWire
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGlobalUnWire(FromBits<HGLOBAL>(0ULL)), 0x1ULL, false, 0x0U, "GlobalUnWire[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGlobalUnWire(FromBits<HGLOBAL>(1ULL)), 0x1ULL, false, 0x0U, "GlobalUnWire[arg0_one]");
    // kernel32!GlobalUnfix
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGlobalUnfix(FromBits<HGLOBAL>(0ULL)), 0x0ULL, false, 0x0U, "GlobalUnfix[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGlobalUnfix(FromBits<HGLOBAL>(1ULL)), 0x0ULL, false, 0x0U, "GlobalUnfix[arg0_one]");
    // kernel32!Heap32First
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeap32First(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x18U, "Heap32First[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeap32First(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x18U, "Heap32First[invalid_handle_scratch]");
    // kernel32!Heap32ListFirst
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeap32ListFirst(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x18U, "Heap32ListFirst[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeap32ListFirst(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x18U, "Heap32ListFirst[calib_invalid_handle_scratch]");
    // kernel32!Heap32ListNext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeap32ListNext(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x18U, "Heap32ListNext[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeap32ListNext(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x18U, "Heap32ListNext[calib_invalid_handle_scratch]");
    // kernel32!Heap32Next
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeap32Next(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x18U, "Heap32Next[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeap32Next(FromBits<void*>(0ULL)), 0x0ULL, false, 0x18U, "Heap32Next[calib_null_zero]");
    // kernel32!HeapQueryInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeapQueryInformation(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::size_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "HeapQueryInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeapQueryInformation(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(4U, 0ULL)), 0x0ULL, false, 0x3E6U, "HeapQueryInformation[calib_invalid_handle_scratch]");
    // kernel32!HeapSetInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeapSetInformation(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x7AU, "HeapSetInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeapSetInformation(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x7AU, "HeapSetInformation[calib_invalid_handle_zero]");
    // kernel32!HeapSummary
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeapSummary(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 64U)), 0x0ULL, false, 0x57U, "HeapSummary[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHeapSummary(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x57U, "HeapSummary[calib_inv_h_sized32]");
    // kernel32!IdnToAscii
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIdnToAscii(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x7BU, "IdnToAscii[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIdnToAscii(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(kScratchBytes), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x7BU, "IdnToAscii[calib_typed_alpha_cap256]");
    // kernel32!IdnToNameprepUnicode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIdnToNameprepUnicode(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x7BU, "IdnToNameprepUnicode[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIdnToNameprepUnicode(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(kScratchBytes), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x7BU, "IdnToNameprepUnicode[calib_typed_alpha_cap256]");
    // kernel32!IdnToUnicode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIdnToUnicode(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x7BU, "IdnToUnicode[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIdnToUnicode(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(kScratchBytes), bank.Scratch<wchar_t*>(3U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x7BU, "IdnToUnicode[calib_typed_alpha_cap256]");
    // kernel32!InitAtomTable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitAtomTable(FromBits<std::uint32_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "InitAtomTable[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitAtomTable(FromBits<std::uint32_t>(16ULL)), 0x1ULL, false, 0x0U, "InitAtomTable[opt_null_out]");
    // kernel32!InitializeConditionVariable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeConditionVariable(bank.Scratch<CONDITION_VARIABLE*>(0U)), 0x0ULL, false, 0x0U, "InitializeConditionVariable[invalid_handle_scratch]");
    // kernel32!InitializeContext2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeContext2(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x57U, "InitializeContext2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeContext2(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x57U, "InitializeContext2[invalid_handle_scratch]");
    // kernel32!InitializeSListHead
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeSListHead(bank.Scratch<SLIST_HEADER*>(0U)), 0x0ULL, false, 0x0U, "InitializeSListHead[invalid_handle_scratch]");
    // kernel32!InitializeSynchronizationBarrier
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeSynchronizationBarrier(bank.Scratch<SYNCHRONIZATION_BARRIER*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "InitializeSynchronizationBarrier[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeSynchronizationBarrier(bank.Scratch<SYNCHRONIZATION_BARRIER*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "InitializeSynchronizationBarrier[invalid_handle_scratch]");
    // kernel32!InstallELAMCertificateInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInstallELAMCertificateInfo(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "InstallELAMCertificateInfo[null_zero]");
    // kernel32!InterlockedFlushSList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInterlockedFlushSList(bank.Scratch<SLIST_HEADER*>(0U)), 0x0ULL, false, 0x0U, "InterlockedFlushSList[calib_scratch_zero_len]");
    // kernel32!InterlockedPopEntrySList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInterlockedPopEntrySList(bank.Scratch<SLIST_HEADER*>(0U)), 0x0ULL, false, 0x0U, "InterlockedPopEntrySList[calib_scratch_zero_len]");
    // kernel32!InterlockedPushEntrySList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInterlockedPushEntrySList(bank.Scratch<SLIST_HEADER*>(0U), bank.Scratch<SLIST_ENTRY*>(1U)), 0x0ULL, false, 0x0U, "InterlockedPushEntrySList[calib_scratch_zero_len]");
}

TEST(Func_Cap3_Kernel32, Group_17)
{
    RaiiBank bank;
    // kernel32!InterlockedPushListSListEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInterlockedPushListSListEx(bank.Scratch<SLIST_HEADER*>(0U), bank.Scratch<SLIST_ENTRY*>(1U), bank.Scratch<SLIST_ENTRY*>(2U), FromBits<std::uint32_t>(16ULL)), 0x0ULL, false, 0x0U, "InterlockedPushListSListEx[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInterlockedPushListSListEx(bank.Scratch<SLIST_HEADER*>(0U), bank.Scratch<SLIST_ENTRY*>(1U), bank.Scratch<SLIST_ENTRY*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "InterlockedPushListSListEx[calib_scratch_cap_256]");
    // kernel32!InvalidateConsoleDIBits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInvalidateConsoleDIBits(FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint64_t*>(1U)), 0x0ULL, false, 0x6U, "InvalidateConsoleDIBits[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInvalidateConsoleDIBits(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint64_t*>(1U)), 0x0ULL, false, 0x6U, "InvalidateConsoleDIBits[alt_flags_invalid]");
    // kernel32!IsBadCodePtr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsBadCodePtr(FromBits<void*>(1ULL)), 0x1ULL, false, 0x0U, "IsBadCodePtr[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsBadCodePtr(FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "IsBadCodePtr[null_zero]");
    // kernel32!IsBadHugeReadPtr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsBadHugeReadPtr(bank.Scratch<const void*>(0U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "IsBadHugeReadPtr[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsBadHugeReadPtr(FromBits<const void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "IsBadHugeReadPtr[calib_null_zero]");
    // kernel32!IsBadHugeWritePtr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsBadHugeWritePtr(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "IsBadHugeWritePtr[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsBadHugeWritePtr(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "IsBadHugeWritePtr[calib_scratch_cap_256]");
    // kernel32!IsBadReadPtr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsBadReadPtr(bank.Scratch<const void*>(0U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "IsBadReadPtr[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsBadReadPtr(FromBits<const void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "IsBadReadPtr[calib_null_zero]");
    // kernel32!IsBadStringPtrA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsBadStringPtrA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "IsBadStringPtrA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsBadStringPtrA(FromBits<const char*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "IsBadStringPtrA[calib_null_zero]");
    // kernel32!IsBadStringPtrW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsBadStringPtrW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "IsBadStringPtrW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsBadStringPtrW(FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "IsBadStringPtrW[calib_null_zero]");
    // kernel32!IsBadWritePtr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsBadWritePtr(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "IsBadWritePtr[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsBadWritePtr(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "IsBadWritePtr[calib_scratch_cap_256]");
    // kernel32!IsCalendarLeapDay
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsCalendarLeapDay(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "IsCalendarLeapDay[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsCalendarLeapDay(FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "IsCalendarLeapDay[calib_typed_alpha_cap256]");
    // kernel32!IsCalendarLeapMonth
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsCalendarLeapMonth(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "IsCalendarLeapMonth[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsCalendarLeapMonth(FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "IsCalendarLeapMonth[calib_typed_alpha_cap256]");
    // kernel32!IsCalendarLeapYear
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsCalendarLeapYear(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "IsCalendarLeapYear[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsCalendarLeapYear(FromBits<std::uint32_t>(kScratchBytes), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "IsCalendarLeapYear[calib_typed_alpha_cap256]");
    // kernel32!IsEnclaveTypeSupported
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsEnclaveTypeSupported(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "IsEnclaveTypeSupported[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsEnclaveTypeSupported(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "IsEnclaveTypeSupported[alt_flags_invalid]");
    // kernel32!IsIoRingOpSupported
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsIoRingOpSupported(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "IsIoRingOpSupported[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsIoRingOpSupported(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "IsIoRingOpSupported[calib_NullOrEmpty]");
    // kernel32!IsNativeVhdBoot
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsNativeVhdBoot(FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "IsNativeVhdBoot[calib_null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeIsNativeVhdBoot(bank.Scratch<std::int32_t*>(0U)), { 0x1ULL, 0x0ULL }, "IsNativeVhdBoot[calib_scratch_zero_len]");
    // kernel32!IsProcessCritical
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsProcessCritical(InvalidHandle<HANDLE>(), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "IsProcessCritical[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsProcessCritical(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "IsProcessCritical[invalid_handle_scratch]");
    // kernel32!IsProcessorFeaturePresent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsProcessorFeaturePresent(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "IsProcessorFeaturePresent[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsProcessorFeaturePresent(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "IsProcessorFeaturePresent[alt_flags_invalid]");
    // kernel32!IsUserCetAvailableInEnvironment
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeIsUserCetAvailableInEnvironment(FromBits<std::uint32_t>(0ULL)), { 0x1ULL, 0x0ULL }, "IsUserCetAvailableInEnvironment[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsUserCetAvailableInEnvironment(FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "IsUserCetAvailableInEnvironment[calib_scalar_neg42]");
    // kernel32!IsValidCalDateTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidCalDateTime(bank.OutLen<std::uint32_t*>(0U, 0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "IsValidCalDateTime[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidCalDateTime(FromBits<std::uint32_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "IsValidCalDateTime[calib_null_zero]");
    // kernel32!IsWow64GuestMachineSupported
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWow64GuestMachineSupported(FromBits<std::uint16_t>(0ULL), bank.OutLen<std::int32_t*>(1U, 0ULL)), 0x0ULL, false, 0x0U, "IsWow64GuestMachineSupported[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWow64GuestMachineSupported(FromBits<std::uint16_t>(0ULL), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x0U, "IsWow64GuestMachineSupported[calib_scratch_zero_len]");
    // kernel32!IsWow64Process
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWow64Process(InvalidHandle<HANDLE>(), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "IsWow64Process[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWow64Process(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "IsWow64Process[invalid_handle_scratch]");
    // kernel32!IsWow64Process2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWow64Process2(InvalidHandle<HANDLE>(), FromBits<std::uint16_t*>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x0ULL, false, 0x6U, "IsWow64Process2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWow64Process2(InvalidHandle<HANDLE>(), FromBits<std::uint16_t*>(0ULL), bank.Scratch<std::uint16_t*>(2U)), 0x0ULL, false, 0x6U, "IsWow64Process2[invalid_handle_scratch]");
    // kernel32!K32EmptyWorkingSet
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EmptyWorkingSet(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "K32EmptyWorkingSet[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EmptyWorkingSet(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "K32EmptyWorkingSet[null_zero]");
    // kernel32!K32EnumDeviceDrivers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EnumDeviceDrivers(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(2U, kScratchBytes)), 0x1ULL, false, 0x0U, "K32EnumDeviceDrivers[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EnumDeviceDrivers(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(16ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x1ULL, false, 0x0U, "K32EnumDeviceDrivers[calib_typed_scratch]");
    // kernel32!K32EnumProcessModules
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EnumProcessModules(InvalidHandle<HANDLE>(), FromBits<HMODULE*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "K32EnumProcessModules[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EnumProcessModules(InvalidHandle<HANDLE>(), bank.Scratch<HMODULE*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "K32EnumProcessModules[invalid_handle_scratch]");
}

TEST(Func_Cap3_Kernel32, Group_18)
{
    RaiiBank bank;
    // kernel32!K32EnumProcessModulesEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EnumProcessModulesEx(InvalidHandle<HANDLE>(), FromBits<HMODULE*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32EnumProcessModulesEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32EnumProcessModulesEx(InvalidHandle<HANDLE>(), bank.Scratch<HMODULE*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32EnumProcessModulesEx[invalid_handle_scratch]");
    // kernel32!K32GetDeviceDriverBaseNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverBaseNameA(FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "K32GetDeviceDriverBaseNameA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverBaseNameA(bank.Scratch<void*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x6U, "K32GetDeviceDriverBaseNameA[calib_typed_alpha_cap256]");
    // kernel32!K32GetDeviceDriverBaseNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverBaseNameW(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "K32GetDeviceDriverBaseNameW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverBaseNameW(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x6U, "K32GetDeviceDriverBaseNameW[calib_typed_alpha_cap256]");
    // kernel32!K32GetDeviceDriverFileNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverFileNameA(FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "K32GetDeviceDriverFileNameA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverFileNameA(bank.Scratch<void*>(0U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x6U, "K32GetDeviceDriverFileNameA[calib_typed_alpha_cap256]");
    // kernel32!K32GetDeviceDriverFileNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverFileNameW(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "K32GetDeviceDriverFileNameW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetDeviceDriverFileNameW(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x6U, "K32GetDeviceDriverFileNameW[calib_typed_alpha_cap256]");
    // kernel32!K32GetModuleBaseNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleBaseNameA(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "K32GetModuleBaseNameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleBaseNameA(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "K32GetModuleBaseNameA[invalid_handle_scratch]");
    // kernel32!K32GetModuleBaseNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleBaseNameW(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetModuleBaseNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleBaseNameW(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetModuleBaseNameW[invalid_handle_scratch]");
    // kernel32!K32GetModuleFileNameExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleFileNameExA(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "K32GetModuleFileNameExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleFileNameExA(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "K32GetModuleFileNameExA[invalid_handle_scratch]");
    // kernel32!K32GetModuleFileNameExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleFileNameExW(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "K32GetModuleFileNameExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleFileNameExW(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "K32GetModuleFileNameExW[invalid_handle_scratch]");
    // kernel32!K32GetModuleInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleInformation(InvalidHandle<HANDLE>(), bank.LiveModule<HMODULE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "K32GetModuleInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetModuleInformation(InvalidHandle<HANDLE>(), InvalidHandle<HMODULE>(), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "K32GetModuleInformation[invalid_handle_scratch]");
    // kernel32!K32GetPerformanceInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetPerformanceInfo(bank.SizedStruct<void*>(0U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "K32GetPerformanceInfo[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetPerformanceInfo(bank.SizedStruct<void*>(0U, 256U), FromBits<std::uint32_t>(16ULL)), 0x0ULL, false, 0x18U, "K32GetPerformanceInfo[calib_typed_scratch]");
    // kernel32!K32GetProcessImageFileNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetProcessImageFileNameA(InvalidHandle<HANDLE>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetProcessImageFileNameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetProcessImageFileNameA(InvalidHandle<HANDLE>(), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetProcessImageFileNameA[invalid_handle_scratch]");
    // kernel32!K32GetProcessImageFileNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetProcessImageFileNameW(InvalidHandle<HANDLE>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetProcessImageFileNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetProcessImageFileNameW(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetProcessImageFileNameW[invalid_handle_scratch]");
    // kernel32!K32GetProcessMemoryInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetProcessMemoryInfo(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "K32GetProcessMemoryInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetProcessMemoryInfo(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "K32GetProcessMemoryInfo[invalid_handle_scratch]");
    // kernel32!K32GetWsChanges
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetWsChanges(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetWsChanges[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetWsChanges(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "K32GetWsChanges[invalid_handle_scratch]");
    // kernel32!K32GetWsChangesEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetWsChangesEx(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x6U, "K32GetWsChangesEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32GetWsChangesEx(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes)), 0x0ULL, false, 0x6U, "K32GetWsChangesEx[sized_scratch_buf]");
    // kernel32!K32InitializeProcessForWsWatch
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32InitializeProcessForWsWatch(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "K32InitializeProcessForWsWatch[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32InitializeProcessForWsWatch(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "K32InitializeProcessForWsWatch[null_zero]");
    // kernel32!K32QueryWorkingSet
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32QueryWorkingSet(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "K32QueryWorkingSet[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32QueryWorkingSet(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "K32QueryWorkingSet[invalid_handle_scratch]");
    // kernel32!K32QueryWorkingSetEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32QueryWorkingSetEx(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "K32QueryWorkingSetEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeK32QueryWorkingSetEx(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x18U, "K32QueryWorkingSetEx[null_zero]");
    // kernel32!LZClose
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZClose(FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "LZClose[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZClose(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x6U, "LZClose[null_ptr_flag1]");
    // kernel32!LZCopy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZCopy(FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x6U, "LZCopy[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZCopy(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x6U, "LZCopy[alt_flags_invalid]");
    // kernel32!LZCreateFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZCreateFileW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "LZCreateFileW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZCreateFileW(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(4U)), 0xFFFFFFFFULL, false, 0x57U, "LZCreateFileW[sized_scratch_buf]");
    // kernel32!LZDone
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZDone(), 0x0ULL, false, 0x0U, "LZDone[zero_arg_idempotent]");
    // kernel32!LZInit
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZInit(FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x6U, "LZInit[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZInit(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x6U, "LZInit[alt_flags_invalid]");
    // kernel32!LZOpenFileA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZOpenFileA(bank.Scratch<char*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint16_t>(1ULL)), 0xFFFFFFFFULL, false, 0xDU, "LZOpenFileA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZOpenFileA(bank.Scratch<char*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint16_t>(0ULL)), 0xFFFFFFFFULL, false, 0xDU, "LZOpenFileA[invalid_handle_scratch]");
}

TEST(Func_Cap3_Kernel32, Group_19)
{
    RaiiBank bank;
    // kernel32!LZOpenFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZOpenFileW(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint16_t>(1ULL)), 0xFFFFFFFFULL, false, 0xDU, "LZOpenFileW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZOpenFileW(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint16_t>(0ULL)), 0xFFFFFFFFULL, false, 0xDU, "LZOpenFileW[invalid_handle_scratch]");
    // kernel32!LZRead
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZRead(FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(1U), FromBits<std::int32_t>(kScratchBytes)), 0xFFFFFFFFULL, false, 0x6U, "LZRead[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZRead(FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "LZRead[invalid_handle_scratch]");
    // kernel32!LZSeek
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZSeek(FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x6U, "LZSeek[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZSeek(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "LZSeek[alt_flags_invalid]");
    // kernel32!LZStart
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLZStart(), 0x1ULL, false, 0x0U, "LZStart[zero_arg_idempotent]");
    // kernel32!LoadAppInitDlls
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadAppInitDlls(), 0x0ULL, false, 0x5U, "LoadAppInitDlls[zero_arg_idempotent]");
    // kernel32!LoadPackagedLibrary
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadPackagedLibrary(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x3D54U, "LoadPackagedLibrary[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadPackagedLibrary(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "LoadPackagedLibrary[invalid_handle_scratch]");
    // kernel32!LoadResource
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadResource(FromBits<HMODULE>(0ULL), FromBits<HRSRC>(0ULL)), 0x0ULL, false, 0x57U, "LoadResource[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadResource(InvalidHandle<HMODULE>(), InvalidHandle<HRSRC>()), 0x0ULL, false, 0x714U, "LoadResource[calib_invalid_handle_scratch]");
    // kernel32!LoadStringBaseExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadStringBaseExW(InvalidHandle<HMODULE>(), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "LoadStringBaseExW[calib_invalid_handle_zero]");
    // kernel32!LoadStringBaseW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadStringBaseW(InvalidHandle<HMODULE>(), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "LoadStringBaseW[calib_invalid_handle_zero]");
    // kernel32!LocalFileTimeToLocalSystemTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalFileTimeToLocalSystemTime(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const FILETIME*>(1U, 256U), bank.Scratch<SYSTEMTIME*>(2U)), 0x1ULL, false, 0x0U, "LocalFileTimeToLocalSystemTime[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalFileTimeToLocalSystemTime(bank.Scratch<const void*>(0U), bank.Scratch<const FILETIME*>(1U), bank.Scratch<SYSTEMTIME*>(2U)), 0x1ULL, false, 0x0U, "LocalFileTimeToLocalSystemTime[invalid_handle_scratch]");
    // kernel32!LocalSystemTimeToLocalFileTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalSystemTimeToLocalFileTime(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const SYSTEMTIME*>(1U, 256U), bank.Scratch<FILETIME*>(2U)), 0x0ULL, false, 0x57U, "LocalSystemTimeToLocalFileTime[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocalSystemTimeToLocalFileTime(bank.Scratch<const void*>(0U), bank.Scratch<const SYSTEMTIME*>(1U), bank.Scratch<FILETIME*>(2U)), 0x0ULL, false, 0x57U, "LocalSystemTimeToLocalFileTime[invalid_handle_scratch]");
    // kernel32!LocateXStateFeature
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocateXStateFeature(bank.Scratch<CONTEXT*>(0U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, kScratchBytes)), 0x0ULL, false, 0x0U, "LocateXStateFeature[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLocateXStateFeature(bank.Scratch<CONTEXT*>(0U), FromBits<std::uint32_t>(1ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x0U, "LocateXStateFeature[alt_flags_1]");
    // kernel32!MapUserPhysicalPages
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapUserPhysicalPages(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x57U, "MapUserPhysicalPages[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapUserPhysicalPages(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uintptr_t*>(2U)), 0x0ULL, false, 0x57U, "MapUserPhysicalPages[calib_typed_scratch]");
    // kernel32!MapUserPhysicalPagesScatter
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapUserPhysicalPagesScatter(FromBits<void**>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x1ULL, false, 0x0U, "MapUserPhysicalPagesScatter[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapUserPhysicalPagesScatter(bank.Scratch<void**>(0U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uintptr_t*>(2U)), 0x1ULL, false, 0x0U, "MapUserPhysicalPagesScatter[calib_typed_scratch]");
    // kernel32!MapViewOfFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFile(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x6U, "MapViewOfFile[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFile(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x6U, "MapViewOfFile[calib_inv_h_scratch]");
    // kernel32!MapViewOfFileEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFileEx(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "MapViewOfFileEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFileEx(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x6U, "MapViewOfFileEx[calib_invalid_handle_scratch]");
    // kernel32!MapViewOfFileExNuma
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFileExNuma(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "MapViewOfFileExNuma[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFileExNuma(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "MapViewOfFileExNuma[calib_invalid_handle_scratch]");
    // kernel32!MapViewOfFileFromApp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFileFromApp(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x6U, "MapViewOfFileFromApp[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapViewOfFileFromApp(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint64_t>(0ULL), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x6U, "MapViewOfFileFromApp[calib_inv_h_scratch]");
    // kernel32!Module32First
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModule32First(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Module32First[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModule32First(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "Module32First[calib_invalid_handle_scratch]");
    // kernel32!Module32FirstW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModule32FirstW(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x18U, "Module32FirstW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModule32FirstW(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x18U, "Module32FirstW[calib_invalid_handle_scratch]");
    // kernel32!Module32Next
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModule32Next(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0xDU, "Module32Next[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModule32Next(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0xDU, "Module32Next[calib_invalid_handle_scratch]");
    // kernel32!Module32NextW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModule32NextW(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x18U, "Module32NextW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModule32NextW(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x18U, "Module32NextW[calib_invalid_handle_scratch]");
    // kernel32!NeedCurrentDirectoryForExePathA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNeedCurrentDirectoryForExePathA(FromPtr<const char*>(kSampleAnsi)), 0x1ULL, false, 0x0U, "NeedCurrentDirectoryForExePathA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNeedCurrentDirectoryForExePathA(FromPtr<const char*>(kAlphaAnsi)), 0x1ULL, false, 0x0U, "NeedCurrentDirectoryForExePathA[sized_scratch_buf]");
    // kernel32!NeedCurrentDirectoryForExePathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNeedCurrentDirectoryForExePathW(FromPtr<const wchar_t*>(kSampleWide)), 0x1ULL, false, 0x0U, "NeedCurrentDirectoryForExePathW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNeedCurrentDirectoryForExePathW(FromPtr<const wchar_t*>(kAlphaWide)), 0x1ULL, false, 0x0U, "NeedCurrentDirectoryForExePathW[sized_scratch_buf]");
    // kernel32!NlsCheckPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsCheckPolicy(FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "NlsCheckPolicy[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsCheckPolicy(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "NlsCheckPolicy[calib_typed_alpha_cap256]");
}

TEST(Func_Cap3_Kernel32, Group_20)
{
    RaiiBank bank;
    // kernel32!NlsUpdateLocale
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsUpdateLocale(FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "NlsUpdateLocale[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsUpdateLocale(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(0ULL)), 0x3ECULL, false, 0x0U, "NlsUpdateLocale[calib_typed_alpha_cap256]");
    // kernel32!NlsUpdateSystemLocale
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsUpdateSystemLocale(FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "NlsUpdateSystemLocale[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNlsUpdateSystemLocale(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(0ULL)), 0x3ECULL, false, 0x0U, "NlsUpdateSystemLocale[calib_typed_alpha_cap256]");
    // kernel32!NotifyMountMgr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyMountMgr(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x5U, "NotifyMountMgr[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyMountMgr(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NotifyMountMgr[invalid_handle_scratch]");
    // kernel32!NotifyUILanguageChange
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyUILanguageChange(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "NotifyUILanguageChange[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyUILanguageChange(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x57U, "NotifyUILanguageChange[invalid_handle_scratch]");
    // kernel32!NtVdm64CreateProcessInternalW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtVdm64CreateProcessInternalW(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0xD8U, "NtVdm64CreateProcessInternalW[null_first_out_scratch]");
    // kernel32!OOBEComplete
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOOBEComplete(bank.Scratch<std::int32_t*>(0U)), 0x1ULL, false, 0x0U, "OOBEComplete[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOOBEComplete(FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "OOBEComplete[calib_null_zero]");
    // kernel32!OfferVirtualMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOfferVirtualMemory(bank.Scratch<void*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "OfferVirtualMemory[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOfferVirtualMemory(bank.Scratch<void*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "OfferVirtualMemory[invalid_handle_scratch]");
    // kernel32!OpenConsoleW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenConsoleW(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenConsoleW[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenConsoleW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenConsoleW[invalid_handle_scratch]");
    // kernel32!OpenConsoleWStub
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenConsoleWStub(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenConsoleWStub[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenConsoleWStub(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenConsoleWStub[invalid_handle_scratch]");
    // kernel32!OpenEventA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenEventA(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x2U, "OpenEventA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenEventA(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x6U, "OpenEventA[invalid_handle_scratch]");
    // kernel32!OpenFileById
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenFileById(InvalidHandle<HANDLE>(), bank.SizedStruct<void*>(1U, 64U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<SECURITY_ATTRIBUTES*>(4U, 64U), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenFileById[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOpenFileById(InvalidHandle<HANDLE>(), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<SECURITY_ATTRIBUTES*>(4U, 32U), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "OpenFileById[calib_inv_h_sized32]");
    // kernel32!OpenFileMappingA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenFileMappingA(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x2U, "OpenFileMappingA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenFileMappingA(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x6U, "OpenFileMappingA[invalid_handle_scratch]");
    // kernel32!OpenFileMappingW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenFileMappingW(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x2U, "OpenFileMappingW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenFileMappingW(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x6U, "OpenFileMappingW[invalid_handle_scratch]");
    // kernel32!OpenJobObjectA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenJobObjectA(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x2U, "OpenJobObjectA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenJobObjectA(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x6U, "OpenJobObjectA[invalid_handle_scratch]");
    // kernel32!OpenJobObjectW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenJobObjectW(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x2U, "OpenJobObjectW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenJobObjectW(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x6U, "OpenJobObjectW[invalid_handle_scratch]");
    // kernel32!OpenMutexA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenMutexA(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x2U, "OpenMutexA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenMutexA(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x6U, "OpenMutexA[invalid_handle_scratch]");
    // kernel32!OpenPackageInfoByFullName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenPackageInfoByFullName(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "OpenPackageInfoByFullName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenPackageInfoByFullName(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0xEAULL, false, 0x0U, "OpenPackageInfoByFullName[invalid_handle_scratch]");
    // kernel32!OpenPrivateNamespaceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenPrivateNamespaceA(FromBits<void*>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x3E6U, "OpenPrivateNamespaceA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenPrivateNamespaceA(FromBits<void*>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x57U, "OpenPrivateNamespaceA[null_zero]");
    // kernel32!OpenPrivateNamespaceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenPrivateNamespaceW(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x3E6U, "OpenPrivateNamespaceW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenPrivateNamespaceW(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "OpenPrivateNamespaceW[null_zero]");
    // kernel32!OpenProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenProcess(FromBits<std::uint32_t>(1ULL), InvalidHandle<std::int32_t>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "OpenProcess[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenProcess(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "OpenProcess[invalid_handle_scratch]");
    // kernel32!OpenProcessToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenProcessToken(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "OpenProcessToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenProcessToken(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "OpenProcessToken[null_zero]");
    // kernel32!OpenSemaphoreA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenSemaphoreA(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x2U, "OpenSemaphoreA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenSemaphoreA(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x6U, "OpenSemaphoreA[invalid_handle_scratch]");
    // kernel32!OpenState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenState(), 0x0ULL, false, 0x3D54U, "OpenState[zero_arg_idempotent]");
    // kernel32!OpenStateExplicit
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenStateExplicit(FromBits<std::uintptr_t>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "OpenStateExplicit[null_zero]");
    // kernel32!OpenThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenThread(FromBits<std::uint32_t>(1ULL), InvalidHandle<std::int32_t>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "OpenThread[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenThread(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "OpenThread[invalid_handle_scratch]");
}

TEST(Func_Cap3_Kernel32, Group_21)
{
    RaiiBank bank;
    // kernel32!OpenThreadToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenThreadToken(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "OpenThreadToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenThreadToken(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x3E6U, "OpenThreadToken[null_zero]");
    // kernel32!OpenWaitableTimerA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenWaitableTimerA(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x57U, "OpenWaitableTimerA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenWaitableTimerA(FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x57U, "OpenWaitableTimerA[null_ptr_flag1]");
    // kernel32!OpenWaitableTimerW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenWaitableTimerW(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "OpenWaitableTimerW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenWaitableTimerW(FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "OpenWaitableTimerW[null_ptr_flag1]");
    // kernel32!OutputDebugStringA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOutputDebugStringA(FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "OutputDebugStringA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOutputDebugStringA(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "OutputDebugStringA[invalid_handle_scratch]");
    // kernel32!OutputDebugStringW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOutputDebugStringW(FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "OutputDebugStringW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOutputDebugStringW(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "OutputDebugStringW[invalid_handle_scratch]");
    // kernel32!PeekNamedPipe
    bank.ResetError();
    ExpectExactOutcome(API::InvokePeekNamedPipe(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "PeekNamedPipe[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePeekNamedPipe(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::uint32_t*>(5U)), 0x0ULL, false, 0x6U, "PeekNamedPipe[calib_invalid_handle_scratch]");
    // kernel32!PowerClearRequest
    bank.ResetError();
    ExpectExactOutcome(API::InvokePowerClearRequest(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "PowerClearRequest[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePowerClearRequest(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "PowerClearRequest[null_zero]");
    // kernel32!PowerCreateRequest
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokePowerCreateRequest(bank.Scratch<REASON_CONTEXT*>(0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "PowerCreateRequest[invalid_handle_scratch]");
    // kernel32!PowerSetRequest
    bank.ResetError();
    ExpectExactOutcome(API::InvokePowerSetRequest(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "PowerSetRequest[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePowerSetRequest(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "PowerSetRequest[null_zero]");
    // kernel32!PrefetchVirtualMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrefetchVirtualMemory(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), FromBits<WIN32_MEMORY_RANGE_ENTRY*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "PrefetchVirtualMemory[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrefetchVirtualMemory(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), bank.Scratch<WIN32_MEMORY_RANGE_ENTRY*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "PrefetchVirtualMemory[invalid_handle_scratch]");
    // kernel32!PrepareTape
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrepareTape(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x6ULL, false, 0x6U, "PrepareTape[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrepareTape(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x6ULL, false, 0x6U, "PrepareTape[null_zero]");
    // kernel32!PrivCopyFileExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivCopyFileExW(FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "PrivCopyFileExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivCopyFileExW(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::int32_t*>(4U), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "PrivCopyFileExW[invalid_handle_scratch]");
    // kernel32!PrivMoveFileIdentityW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivMoveFileIdentityW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x2U, "PrivMoveFileIdentityW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivMoveFileIdentityW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x3U, "PrivMoveFileIdentityW[invalid_handle_scratch]");
    // kernel32!Process32First
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcess32First(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x18U, "Process32First[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcess32First(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x18U, "Process32First[calib_invalid_handle_scratch]");
    // kernel32!Process32FirstW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcess32FirstW(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x18U, "Process32FirstW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcess32FirstW(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x18U, "Process32FirstW[calib_invalid_handle_scratch]");
    // kernel32!Process32Next
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcess32Next(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x18U, "Process32Next[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcess32Next(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x18U, "Process32Next[calib_invalid_handle_scratch]");
    // kernel32!Process32NextW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcess32NextW(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x18U, "Process32NextW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcess32NextW(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x18U, "Process32NextW[calib_invalid_handle_scratch]");
    // kernel32!ProcessIdToSessionId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcessIdToSessionId(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x57U, "ProcessIdToSessionId[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcessIdToSessionId(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x57U, "ProcessIdToSessionId[invalid_handle_scratch]");
    // kernel32!PssCaptureSnapshot
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssCaptureSnapshot(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x6ULL, false, 0x0U, "PssCaptureSnapshot[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssCaptureSnapshot(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x0U, "PssCaptureSnapshot[alt_flags_invalid]");
    // kernel32!PssDuplicateSnapshot
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssDuplicateSnapshot(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), InvalidHandle<HANDLE>(), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(1ULL)), 0x6ULL, false, 0x0U, "PssDuplicateSnapshot[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssDuplicateSnapshot(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), InvalidHandle<HANDLE>(), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x6ULL, false, 0x0U, "PssDuplicateSnapshot[alt_flags_invalid]");
    // kernel32!PssQuerySnapshot
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssQuerySnapshot(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "PssQuerySnapshot[null_zero]");
    // kernel32!PssWalkMarkerGetPosition
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssWalkMarkerGetPosition(FromBits<void*>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x6ULL, false, 0x0U, "PssWalkMarkerGetPosition[null_zero]");
    // kernel32!PssWalkMarkerRewind
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssWalkMarkerRewind(FromBits<void*>(0ULL)), 0x6ULL, false, 0x0U, "PssWalkMarkerRewind[null_zero]");
    // kernel32!PssWalkMarkerSeek
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssWalkMarkerSeek(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6ULL, false, 0x0U, "PssWalkMarkerSeek[null_zero]");
    // kernel32!PssWalkMarkerSeekToBeginning
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssWalkMarkerSeekToBeginning(FromBits<void*>(0ULL)), 0x6ULL, false, 0x0U, "PssWalkMarkerSeekToBeginning[null_zero]");
}

TEST(Func_Cap3_Kernel32, Group_22)
{
    RaiiBank bank;
    // kernel32!PssWalkMarkerSetPosition
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssWalkMarkerSetPosition(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6ULL, false, 0x0U, "PssWalkMarkerSetPosition[null_zero]");
    // kernel32!PssWalkMarkerTell
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssWalkMarkerTell(FromBits<void*>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x6ULL, false, 0x0U, "PssWalkMarkerTell[null_zero]");
    // kernel32!PssWalkSnapshot
    bank.ResetError();
    ExpectExactOutcome(API::InvokePssWalkSnapshot(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "PssWalkSnapshot[null_zero]");
    // kernel32!PulseEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokePulseEvent(bank.LiveEvent<HANDLE>()), 0x1ULL, false, 0x0U, "PulseEvent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePulseEvent(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "PulseEvent[null_zero]");
    // kernel32!PurgeComm
    bank.ResetError();
    ExpectExactOutcome(API::InvokePurgeComm(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "PurgeComm[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePurgeComm(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "PurgeComm[calib_invalid_handle_zero]");
    // kernel32!QueryActCtxSettingsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryActCtxSettingsW(FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<wchar_t*>(4U), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(6U, 0ULL)), 0x0ULL, false, 0x57U, "QueryActCtxSettingsW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryActCtxSettingsW(FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(4U), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(6U, 0ULL)), 0x0ULL, false, 0x57U, "QueryActCtxSettingsW[calib_empty_str]");
    // kernel32!QueryActCtxSettingsWWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryActCtxSettingsWWorker(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(4U), FromBits<std::size_t>(0ULL), bank.OutLen<void*>(6U, 0ULL)), 0x0ULL, false, 0x57U, "QueryActCtxSettingsWWorker[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryActCtxSettingsWWorker(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "QueryActCtxSettingsWWorker[calib_null_zero]");
    // kernel32!QueryActCtxW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryActCtxW(FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(6U, 0ULL)), 0x0ULL, false, 0x57U, "QueryActCtxW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryActCtxW(FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::size_t*>(0ULL)), 0x0ULL, false, 0x57U, "QueryActCtxW[calib_null_zero]");
    // kernel32!QueryActCtxWWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryActCtxWWorker(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "QueryActCtxWWorker[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryActCtxWWorker(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::size_t>(0ULL), bank.OutLen<void*>(6U, kScratchBytes)), 0x0ULL, false, 0x57U, "QueryActCtxWWorker[calib_scratch_cap_256]");
    // kernel32!QueryDepthSList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryDepthSList(bank.Scratch<SLIST_HEADER*>(0U)), 0x0ULL, false, 0x0U, "QueryDepthSList[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeQueryDepthSList(bank.SizedStruct<SLIST_HEADER*>(0U, 32U)), { 0x20ULL, 0x0ULL }, "QueryDepthSList[calib_typed_sized32]");
    // kernel32!QueryDosDeviceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryDosDeviceA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "QueryDosDeviceA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryDosDeviceA(FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "QueryDosDeviceA[calib_null_zero]");
    // kernel32!QueryDosDeviceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryDosDeviceW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "QueryDosDeviceW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryDosDeviceW(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "QueryDosDeviceW[calib_null_zero]");
    // kernel32!QueryFullProcessImageNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryFullProcessImageNameA(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "QueryFullProcessImageNameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryFullProcessImageNameA(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x6U, "QueryFullProcessImageNameA[sized_scratch_buf]");
    // kernel32!QueryFullProcessImageNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryFullProcessImageNameW(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x6U, "QueryFullProcessImageNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryFullProcessImageNameW(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x6U, "QueryFullProcessImageNameW[sized_scratch_buf]");
    // kernel32!QueryIdleProcessorCycleTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryIdleProcessorCycleTime(bank.OutLen<std::uint32_t*>(0U, 0ULL), FromBits<std::uint64_t*>(0ULL)), 0x1ULL, false, 0x0U, "QueryIdleProcessorCycleTime[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryIdleProcessorCycleTime(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), bank.Scratch<std::uint64_t*>(1U)), 0x1ULL, false, 0x0U, "QueryIdleProcessorCycleTime[sized_scratch_buf]");
    // kernel32!QueryIdleProcessorCycleTimeEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryIdleProcessorCycleTimeEx(FromBits<std::uint16_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<std::uint64_t*>(0ULL)), 0x1ULL, false, 0x0U, "QueryIdleProcessorCycleTimeEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryIdleProcessorCycleTimeEx(FromBits<std::uint16_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), bank.Scratch<std::uint64_t*>(2U)), 0x1ULL, false, 0x0U, "QueryIdleProcessorCycleTimeEx[sized_scratch_buf]");
    // kernel32!QueryIoRingCapabilities
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryIoRingCapabilities(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "QueryIoRingCapabilities[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryIoRingCapabilities(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "QueryIoRingCapabilities[calib_scratch_zero_len]");
    // kernel32!QueryMemoryResourceNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryMemoryResourceNotification(InvalidHandle<HANDLE>(), bank.OutLen<std::int32_t*>(1U, 0ULL)), 0x0ULL, false, 0x6U, "QueryMemoryResourceNotification[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryMemoryResourceNotification(InvalidHandle<HANDLE>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x6U, "QueryMemoryResourceNotification[calib_invalid_handle_scratch]");
    // kernel32!QueryProcessAffinityUpdateMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryProcessAffinityUpdateMode(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "QueryProcessAffinityUpdateMode[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryProcessAffinityUpdateMode(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x6U, "QueryProcessAffinityUpdateMode[invalid_handle_scratch]");
    // kernel32!QueryProcessCycleTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryProcessCycleTime(InvalidHandle<HANDLE>(), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x6U, "QueryProcessCycleTime[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryProcessCycleTime(InvalidHandle<HANDLE>(), bank.Scratch<std::uint64_t*>(1U)), 0x0ULL, false, 0x6U, "QueryProcessCycleTime[invalid_handle_scratch]");
    // kernel32!QueryProtectedPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryProtectedPolicy(InvalidGuidPtr<const GUID*>(), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x490U, "QueryProtectedPolicy[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryProtectedPolicy(FromBits<const GUID*>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x490U, "QueryProtectedPolicy[calib_null_zero]");
    // kernel32!QueryThreadCycleTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryThreadCycleTime(InvalidHandle<HANDLE>(), bank.Scratch<std::uint64_t*>(1U)), 0x0ULL, false, 0x6U, "QueryThreadCycleTime[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryThreadCycleTime(InvalidHandle<HANDLE>(), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x6U, "QueryThreadCycleTime[calib_invalid_handle_zero]");
    // kernel32!QueryThreadProfiling
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryThreadProfiling(InvalidHandle<HANDLE>(), bank.Scratch<std::uint8_t*>(1U)), 0x6ULL, false, 0x0U, "QueryThreadProfiling[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryThreadProfiling(InvalidHandle<HANDLE>(), FromBits<std::uint8_t*>(0ULL)), 0x6ULL, false, 0x0U, "QueryThreadProfiling[calib_invalid_handle_zero]");
    // kernel32!QueryThreadpoolStackInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryThreadpoolStackInformation(FromBits<PTP_POOL>(1ULL), FromBits<PTP_POOL_STACK_INFORMATION>(0ULL)), 0x0ULL, false, 0x57U, "QueryThreadpoolStackInformation[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryThreadpoolStackInformation(bank.Scratch<PTP_POOL>(0U), bank.Scratch<PTP_POOL_STACK_INFORMATION>(1U)), 0x0ULL, false, 0x6U, "QueryThreadpoolStackInformation[calib_NullOrEmpty]");
    // kernel32!QueryUmsThreadInformation
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryUmsThreadInformation(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x32U, "QueryUmsThreadInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryUmsThreadInformation(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x32U, "QueryUmsThreadInformation[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveQueryUmsThreadInformation(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
}

TEST(Func_Cap3_Kernel32, Group_23)
{
    RaiiBank bank;
    // kernel32!QuirkGetData2Worker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkGetData2Worker(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkGetData2Worker[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkGetData2Worker(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkGetData2Worker[calib_NullOrEmpty]");
    // kernel32!QuirkGetDataWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkGetDataWorker(FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkGetDataWorker[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkGetDataWorker(FromBits<std::int32_t>(2ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkGetDataWorker[arg0_two]");
    // kernel32!QuirkIsEnabled2Worker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabled2Worker(FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x1ULL, false, 0x0U, "QuirkIsEnabled2Worker[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabled2Worker(FromBits<std::uint32_t>(1ULL), FromBits<HANDLE>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x1ULL, false, 0x0U, "QuirkIsEnabled2Worker[null_ptr_flag1]");
    // kernel32!QuirkIsEnabled3Worker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabled3Worker(FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "QuirkIsEnabled3Worker[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabled3Worker(FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "QuirkIsEnabled3Worker[null_ptr_flag1]");
    // kernel32!QuirkIsEnabledForPackage2Worker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForPackage2Worker(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint64_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t*>(0ULL)), 0x80070490ULL, false, 0x0U, "QuirkIsEnabledForPackage2Worker[null_ptr_invalid_flag]");
    // kernel32!QuirkIsEnabledForPackage3Worker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForPackage3Worker(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForPackage3Worker[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForPackage3Worker(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForPackage3Worker[null_ptr_flag1]");
    // kernel32!QuirkIsEnabledForPackage4Worker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForPackage4Worker(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForPackage4Worker[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForPackage4Worker(FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForPackage4Worker[null_ptr_flag1]");
    // kernel32!QuirkIsEnabledForPackageWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForPackageWorker(FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForPackageWorker[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForPackageWorker(FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForPackageWorker[null_ptr_flag1]");
    // kernel32!QuirkIsEnabledForProcessWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForProcessWorker(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForProcessWorker[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuirkIsEnabledForProcessWorker(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "QuirkIsEnabledForProcessWorker[null_ptr_flag1]");
    // kernel32!ReOpenFile
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeReOpenFile(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "ReOpenFile[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeReOpenFile(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "ReOpenFile[calib_inv_h_scratch]");
    // kernel32!ReadDirectoryChangesExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadDirectoryChangesExW(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<OVERLAPPED*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "ReadDirectoryChangesExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadDirectoryChangesExW(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.Scratch<OVERLAPPED*>(6U), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "ReadDirectoryChangesExW[invalid_handle_scratch]");
    // kernel32!ReadDirectoryChangesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadDirectoryChangesW(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<OVERLAPPED*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "ReadDirectoryChangesW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadDirectoryChangesW(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.Scratch<OVERLAPPED*>(6U), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "ReadDirectoryChangesW[invalid_handle_scratch]");
    // kernel32!ReadProcessMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadProcessMemory(InvalidHandle<HANDLE>(), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(4U, 0ULL)), 0x1ULL, false, 0x0U, "ReadProcessMemory[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadProcessMemory(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(4U, 0ULL)), 0x1ULL, false, 0x0U, "ReadProcessMemory[invalid_handle_scratch]");
    // kernel32!ReadThreadProfilingData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadThreadProfilingData(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 64U)), 0x6F8ULL, false, 0x0U, "ReadThreadProfilingData[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReadThreadProfilingData(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), 0x6F8ULL, false, 0x0U, "ReadThreadProfilingData[calib_inv_h_sized32]");
    // kernel32!ReclaimVirtualMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReclaimVirtualMemory(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::size_t>(kScratchBytes)), 0x57ULL, false, 0x0U, "ReclaimVirtualMemory[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReclaimVirtualMemory(bank.Scratch<const void*>(0U), FromBits<std::size_t>(0ULL)), 0x57ULL, false, 0x0U, "ReclaimVirtualMemory[invalid_handle_scratch]");
    // kernel32!RegCloseKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCloseKey(FromBits<HKEY>(0ULL)), 0x6ULL, false, 0x0U, "RegCloseKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCloseKey(InvalidHandle<HKEY>()), 0x6ULL, false, 0x0U, "RegCloseKey[calib_invalid_handle_zero]");
    // kernel32!RegCopyTreeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCopyTreeW(InvalidHandle<HKEY>(), FromBits<const wchar_t*>(0ULL), InvalidHandle<HKEY>()), 0x6ULL, false, 0x0U, "RegCopyTreeW[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCopyTreeW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), InvalidHandle<HKEY>()), 0x6ULL, false, 0x0U, "RegCopyTreeW[calib_invalid_handle_scratch]");
    // kernel32!RegCreateKeyExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x3F2ULL, false, 0x0U, "RegCreateKeyExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegCreateKeyExA[null_ptr_flag1]");
    // kernel32!RegCreateKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x3F2ULL, false, 0x0U, "RegCreateKeyExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegCreateKeyExW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const SECURITY_ATTRIBUTES*>(0ULL), FromBits<HKEY*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegCreateKeyExW[null_ptr_flag1]");
    // kernel32!RegDeleteKeyExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "RegDeleteKeyExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExA(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteKeyExA[calib_inv_h_scratch]");
    // kernel32!RegDeleteKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "RegDeleteKeyExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteKeyExW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteKeyExW[calib_inv_h_scratch]");
    // kernel32!RegDeleteTreeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteTreeA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteTreeA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteTreeA(FromBits<HKEY>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0x6ULL, false, 0x0U, "RegDeleteTreeA[null_first_out_scratch]");
    // kernel32!RegDeleteTreeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteTreeW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteTreeW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteTreeW(FromBits<HKEY>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x6ULL, false, 0x0U, "RegDeleteTreeW[null_first_out_scratch]");
    // kernel32!RegDeleteValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteValueA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteValueA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteValueA(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi)), 0x6ULL, false, 0x0U, "RegDeleteValueA[calib_inv_h_scratch]");
    // kernel32!RegDeleteValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteValueW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x6ULL, false, 0x0U, "RegDeleteValueW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDeleteValueW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide)), 0x6ULL, false, 0x0U, "RegDeleteValueW[calib_inv_h_scratch]");
}

TEST(Func_Cap3_Kernel32, Group_24)
{
    RaiiBank bank;
    // kernel32!RegDisablePredefinedCacheEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegDisablePredefinedCacheEx(), 0x0ULL, false, 0x0U, "RegDisablePredefinedCacheEx[zero_arg_idempotent]");
    // kernel32!RegEnumKeyExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyExA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.Scratch<char*>(5U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes), bank.SizedStruct<FILETIME*>(7U, 64U)), 0x57ULL, false, 0x0U, "RegEnumKeyExA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyExA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.Scratch<char*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.SizedStruct<FILETIME*>(7U, 32U)), 0x57ULL, false, 0x0U, "RegEnumKeyExA[calib_inv_h_sized32]");
    // kernel32!RegEnumKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyExW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.Scratch<wchar_t*>(5U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes), bank.SizedStruct<FILETIME*>(7U, 64U)), 0x57ULL, false, 0x0U, "RegEnumKeyExW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumKeyExW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.Scratch<wchar_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.SizedStruct<FILETIME*>(7U, 32U)), 0x57ULL, false, 0x0U, "RegEnumKeyExW[calib_inv_h_sized32]");
    // kernel32!RegEnumValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumValueA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.SizedStruct<std::uint32_t*>(5U, 64U), bank.SizedStruct<std::uint8_t*>(6U, 64U), bank.OutLen<std::uint32_t*>(7U, kScratchBytes)), 0x57ULL, false, 0x0U, "RegEnumValueA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumValueA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.SizedStruct<std::uint32_t*>(5U, 32U), bank.SizedStruct<std::uint8_t*>(6U, 32U), bank.OutLen<std::uint32_t*>(7U, 0ULL)), 0x57ULL, false, 0x0U, "RegEnumValueA[calib_inv_h_sized32]");
    // kernel32!RegEnumValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumValueW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.SizedStruct<std::uint32_t*>(5U, 64U), bank.SizedStruct<std::uint8_t*>(6U, 64U), bank.OutLen<std::uint32_t*>(7U, kScratchBytes)), 0x57ULL, false, 0x0U, "RegEnumValueW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegEnumValueW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.SizedStruct<std::uint32_t*>(5U, 32U), bank.SizedStruct<std::uint8_t*>(6U, 32U), bank.OutLen<std::uint32_t*>(7U, 0ULL)), 0x57ULL, false, 0x0U, "RegEnumValueW[calib_inv_h_sized32]");
    // kernel32!RegGetValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegGetValueA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegGetValueA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegGetValueA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x57ULL, false, 0x0U, "RegGetValueA[calib_invalid_handle_scratch]");
    // kernel32!RegGetValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegGetValueW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "RegGetValueW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegGetValueW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x57ULL, false, 0x0U, "RegGetValueW[calib_invalid_handle_scratch]");
    // kernel32!RegNotifyChangeKeyValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegNotifyChangeKeyValue(FromBits<HKEY>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegNotifyChangeKeyValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegNotifyChangeKeyValue(InvalidHandle<HKEY>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL)), 0x6ULL, false, 0x0U, "RegNotifyChangeKeyValue[calib_invalid_handle_scratch]");
    // kernel32!RegOpenCurrentUser
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeRegOpenCurrentUser(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<HKEY*>(1U)), { 0x5ULL, 0x57ULL }, "RegOpenCurrentUser[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenCurrentUser(FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(1U)), 0x5ULL, false, 0x0U, "RegOpenCurrentUser[invalid_handle_scratch]");
    // kernel32!RegOpenKeyExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExA(bank.LiveRegKey<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL)), 0x57ULL, false, 0x0U, "RegOpenKeyExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(4U)), 0x6ULL, false, 0x0U, "RegOpenKeyExA[invalid_handle_scratch]");
    // kernel32!RegOpenKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExW(bank.LiveRegKey<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY*>(0ULL)), 0x57ULL, false, 0x0U, "RegOpenKeyExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenKeyExW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(4U)), 0x6ULL, false, 0x0U, "RegOpenKeyExW[invalid_handle_scratch]");
    // kernel32!RegOpenUserClassesRoot
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenUserClassesRoot(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<HKEY*>(3U, 64U)), 0x6ULL, false, 0x0U, "RegOpenUserClassesRoot[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegOpenUserClassesRoot(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<HKEY*>(3U, 32U)), 0x6ULL, false, 0x0U, "RegOpenUserClassesRoot[calib_inv_h_sized32]");
    // kernel32!RegQueryInfoKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryInfoKeyA(InvalidHandle<HKEY>(), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.OutLen<std::uint32_t*>(9U, 0ULL), bank.OutLen<std::uint32_t*>(10U, 0ULL), bank.Scratch<void*>(11U)), 0x57ULL, false, 0x0U, "RegQueryInfoKeyA[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryInfoKeyA(InvalidHandle<HKEY>(), bank.Scratch<char*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<std::uint32_t*>(7U), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.OutLen<std::uint32_t*>(9U, 0ULL), bank.OutLen<std::uint32_t*>(10U, 0ULL), bank.Scratch<void*>(11U)), 0x57ULL, false, 0x0U, "RegQueryInfoKeyA[calib_invalid_handle_scratch]");
    // kernel32!RegQueryInfoKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryInfoKeyW(InvalidHandle<HKEY>(), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.OutLen<std::uint32_t*>(9U, 0ULL), bank.OutLen<std::uint32_t*>(10U, 0ULL), bank.Scratch<FILETIME*>(11U)), 0x57ULL, false, 0x0U, "RegQueryInfoKeyW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryInfoKeyW(InvalidHandle<HKEY>(), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<std::uint32_t*>(7U), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.OutLen<std::uint32_t*>(9U, 0ULL), bank.OutLen<std::uint32_t*>(10U, 0ULL), bank.Scratch<FILETIME*>(11U)), 0x57ULL, false, 0x0U, "RegQueryInfoKeyW[calib_invalid_handle_scratch]");
    // kernel32!RegQueryValueExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryValueExA(InvalidHandle<HKEY>(), FromPtr<const char*>(kNonexistentAnsi), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint8_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x57ULL, false, 0x0U, "RegQueryValueExA[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryValueExA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint8_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x57ULL, false, 0x0U, "RegQueryValueExA[calib_invalid_handle_scratch]");
    // kernel32!RegQueryValueExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryValueExW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kNonexistentWide), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint8_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x57ULL, false, 0x0U, "RegQueryValueExW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegQueryValueExW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint8_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x57ULL, false, 0x0U, "RegQueryValueExW[calib_invalid_handle_scratch]");
    // kernel32!RegisterApplicationRestart
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterApplicationRestart(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "RegisterApplicationRestart[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterApplicationRestart(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "RegisterApplicationRestart[null_ptr_flag1]");
    // kernel32!RegisterConsoleIME
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterConsoleIME(FromBits<HWND>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x78U, "RegisterConsoleIME[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterConsoleIME(InvalidHwnd<HWND>(), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x78U, "RegisterConsoleIME[calib_invalid_handle_zero]");
    // kernel32!RegisterConsoleOS2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterConsoleOS2(FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x4001U, "RegisterConsoleOS2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterConsoleOS2(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x4001U, "RegisterConsoleOS2[null_ptr_flag1]");
    // kernel32!RegisterConsoleVDM
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterConsoleVDM(FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x4001U, "RegisterConsoleVDM[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterConsoleVDM(FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x4001U, "RegisterConsoleVDM[null_ptr_flag1]");
    // kernel32!RegisterWowBaseHandlers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterWowBaseHandlers(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "RegisterWowBaseHandlers[null_zero]");
    // kernel32!RegisterWowExec
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterWowExec(FromBits<std::uintptr_t>(0ULL)), 0xC0000225ULL, false, 0x0U, "RegisterWowExec[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterWowExec(FromBits<std::uintptr_t>(1ULL)), 0xC0000225ULL, false, 0x0U, "RegisterWowExec[null_ptr_flag1]");
    // kernel32!ReleaseActCtxWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleaseActCtxWorker(FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "ReleaseActCtxWorker[null_zero]");
    // kernel32!ReleaseMutex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleaseMutex(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "ReleaseMutex[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleaseMutex(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "ReleaseMutex[calib_invalid_handle_zero]");
    // kernel32!ReleasePseudoConsole
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleasePseudoConsole(FromBits<HPCON>(0ULL)), 0x80070057ULL, false, 0x0U, "ReleasePseudoConsole[null_zero]");
}

TEST(Func_Cap3_Kernel32, Group_25)
{
    RaiiBank bank;
    // kernel32!ReleaseSemaphore
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleaseSemaphore(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "ReleaseSemaphore[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleaseSemaphore(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), bank.OutLen<std::int32_t*>(2U, 0ULL)), 0x0ULL, false, 0x57U, "ReleaseSemaphore[calib_invalid_handle_scratch]");
    // kernel32!RemoveLocalAlternateComputerNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveLocalAlternateComputerNameA(FromBits<const char*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "RemoveLocalAlternateComputerNameA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveLocalAlternateComputerNameA(FromBits<const char*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x57ULL, false, 0x0U, "RemoveLocalAlternateComputerNameA[null_ptr_flag1]");
    // kernel32!RemoveLocalAlternateComputerNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveLocalAlternateComputerNameW(FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "RemoveLocalAlternateComputerNameW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveLocalAlternateComputerNameW(FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x57ULL, false, 0x0U, "RemoveLocalAlternateComputerNameW[null_ptr_flag1]");
    // kernel32!ReplacePartitionUnit
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReplacePartitionUnit(bank.Scratch<wchar_t*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x522U, "ReplacePartitionUnit[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReplacePartitionUnit(bank.Scratch<wchar_t*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x522U, "ReplacePartitionUnit[invalid_handle_scratch]");
    // kernel32!RequestDeviceWakeup
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRequestDeviceWakeup(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x1U, "RequestDeviceWakeup[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRequestDeviceWakeup(FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x1U, "RequestDeviceWakeup[arg0_one]");
    // kernel32!RequestWakeupLatency
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRequestWakeupLatency(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x1U, "RequestWakeupLatency[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRequestWakeupLatency(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x1U, "RequestWakeupLatency[alt_flags_invalid]");
    // kernel32!ResetEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResetEvent(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "ResetEvent[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResetEvent(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "ResetEvent[calib_invalid_handle_zero]");
    // kernel32!ResetWriteWatch
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResetWriteWatch(FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "ResetWriteWatch[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResetWriteWatch(FromBits<void*>(0ULL), FromBits<std::size_t>(1ULL)), 0xFFFFFFFFULL, false, 0x57U, "ResetWriteWatch[null_ptr_flag1]");
    // kernel32!ResizePseudoConsole
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResizePseudoConsole(bank.Scratch<HPCON>(0U), FromBits<COORD>(kScratchBytes)), 0x80070006ULL, false, 0x6U, "ResizePseudoConsole[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResizePseudoConsole(bank.Scratch<HPCON>(0U), FromBits<COORD>(0ULL)), 0x80070006ULL, false, 0x6U, "ResizePseudoConsole[invalid_handle_scratch]");
    // kernel32!ResolveDelayLoadedAPI
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResolveDelayLoadedAPI(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "ResolveDelayLoadedAPI[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResolveDelayLoadedAPI(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "ResolveDelayLoadedAPI[alt_flags_invalid]");
    // kernel32!ResolveDelayLoadsFromDll
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResolveDelayLoadsFromDll(FromBits<void*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uintptr_t>(0ULL)), 0xC0000135ULL, false, 0x0U, "ResolveDelayLoadsFromDll[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResolveDelayLoadsFromDll(bank.Scratch<void*>(0U), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uintptr_t>(0ULL)), 0xC0000135ULL, false, 0x0U, "ResolveDelayLoadsFromDll[invalid_handle_scratch]");
    // kernel32!ResumeThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResumeThread(FromBits<HANDLE>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "ResumeThread[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResumeThread(FromBits<HANDLE>(1ULL)), 0xFFFFFFFFULL, false, 0x6U, "ResumeThread[arg0_one]");
    // kernel32!RtlCaptureContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlCaptureContext(bank.Scratch<CONTEXT*>(0U)), 0x0ULL, false, 0x0U, "RtlCaptureContext[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlCaptureContext(bank.SizedStruct<CONTEXT*>(0U, 32U)), 0x0ULL, false, 0x0U, "RtlCaptureContext[calib_typed_sized32]");
    // kernel32!RtlCompareMemory
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlCompareMemory(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "RtlCompareMemory[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlCompareMemory(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "RtlCompareMemory[calib_null_zero]");
#else
    { const auto missing = API::ResolveRtlCompareMemory(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!RtlCopyMemory
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlCopyMemory(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "RtlCopyMemory[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlCopyMemory(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "RtlCopyMemory[calib_scratch_cap_256]");
#else
    { const auto missing = API::ResolveRtlCopyMemory(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!RtlFillMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlFillMemory(FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x0U, "RtlFillMemory[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlFillMemory(bank.Scratch<void*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x0U, "RtlFillMemory[calib_scratch_cap_256]");
    // kernel32!RtlInstallFunctionTableCallback
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlInstallFunctionTableCallback(FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "RtlInstallFunctionTableCallback[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlInstallFunctionTableCallback(FromBits<std::uint64_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "RtlInstallFunctionTableCallback[null_ptr_flag1]");
#else
    { const auto missing = API::ResolveRtlInstallFunctionTableCallback(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!RtlIsEcCode
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlIsEcCode(FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x0U, "RtlIsEcCode[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlIsEcCode(FromBits<std::uint64_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "RtlIsEcCode[calib_scalar_neg42]");
#else
    { const auto missing = API::ResolveRtlIsEcCode(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!RtlLookupFunctionEntry
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlLookupFunctionEntry(FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "RtlLookupFunctionEntry[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlLookupFunctionEntry(FromBits<std::uint64_t>(0ULL), bank.Scratch<std::uint64_t*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "RtlLookupFunctionEntry[calib_scratch_zero_len]");
#else
    { const auto missing = API::ResolveRtlLookupFunctionEntry(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!RtlMoveMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlMoveMemory(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "RtlMoveMemory[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlMoveMemory(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "RtlMoveMemory[calib_scratch_cap_256]");
    // kernel32!RtlVirtualUnwind2
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlVirtualUnwind2(FromBits<std::uint32_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<const void*>(0ULL), bank.Scratch<CONTEXT*>(4U), bank.Scratch<std::uint8_t*>(5U), bank.Scratch<void**>(6U), bank.Scratch<std::uint64_t*>(7U), bank.Scratch<void*>(8U), bank.Scratch<std::uint64_t*>(9U), bank.Scratch<std::uint64_t*>(10U), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlVirtualUnwind2[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlVirtualUnwind2(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint64_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint64_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<const void*>(0ULL), bank.Scratch<CONTEXT*>(4U), bank.Scratch<std::uint8_t*>(5U), bank.Scratch<void**>(6U), bank.Scratch<std::uint64_t*>(7U), bank.Scratch<void*>(8U), bank.Scratch<std::uint64_t*>(9U), bank.Scratch<std::uint64_t*>(10U), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xC000000DULL, false, 0x0U, "RtlVirtualUnwind2[alt_flags_invalid]");
#else
    { const auto missing = API::ResolveRtlVirtualUnwind2(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!RtlZeroMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlZeroMemory(FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "RtlZeroMemory[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRtlZeroMemory(bank.Scratch<void*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "RtlZeroMemory[calib_scratch_cap_256]");
    // kernel32!SearchPathA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSearchPathA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<char**>(0ULL)), 0x0ULL, false, 0x2U, "SearchPathA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSearchPathA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(4U), bank.Scratch<char**>(5U)), 0x0ULL, false, 0x57U, "SearchPathA[invalid_handle_scratch]");
    // kernel32!SearchPathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSearchPathW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x2U, "SearchPathW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSearchPathW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x57U, "SearchPathW[invalid_handle_scratch]");
    // kernel32!SetCachedSigningLevel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCachedSigningLevel(FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.LiveFile<HANDLE>()), 0x0ULL, false, 0x57U, "SetCachedSigningLevel[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCachedSigningLevel(FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x57U, "SetCachedSigningLevel[null_zero]");
}

TEST(Func_Cap3_Kernel32, Group_26)
{
    RaiiBank bank;
    // kernel32!SetCommBreak
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCommBreak(bank.LiveFile<HANDLE>()), 0x0ULL, false, 0x57U, "SetCommBreak[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCommBreak(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "SetCommBreak[null_zero]");
    // kernel32!SetCommMask
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCommMask(bank.LiveFile<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetCommMask[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCommMask(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetCommMask[null_zero]");
    // kernel32!SetCommState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCommState(FromBits<HANDLE>(0ULL), FromBits<DCB*>(0ULL)), 0x0ULL, false, 0x6U, "SetCommState[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCommState(InvalidHandle<HANDLE>(), FromBits<DCB*>(0ULL)), 0x0ULL, false, 0x6U, "SetCommState[calib_invalid_handle_zero]");
    // kernel32!SetDefaultCommConfigA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDefaultCommConfigA(FromBits<const char*>(0ULL), FromBits<const COMMCONFIG*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetDefaultCommConfigA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDefaultCommConfigA(FromBits<const char*>(0ULL), FromBits<const COMMCONFIG*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "SetDefaultCommConfigA[null_ptr_flag1]");
    // kernel32!SetDefaultCommConfigW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDefaultCommConfigW(FromBits<const wchar_t*>(0ULL), FromBits<const COMMCONFIG*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetDefaultCommConfigW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDefaultCommConfigW(FromBits<const wchar_t*>(0ULL), FromBits<const COMMCONFIG*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "SetDefaultCommConfigW[null_ptr_flag1]");
    // kernel32!SetEndOfFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEndOfFile(bank.LiveFile<HANDLE>()), 0x0ULL, false, 0x5U, "SetEndOfFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEndOfFile(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "SetEndOfFile[null_zero]");
    // kernel32!SetEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEvent(bank.LiveEvent<HANDLE>()), 0x1ULL, false, 0x0U, "SetEvent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEvent(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "SetEvent[null_zero]");
    // kernel32!SetFirmwareEnvironmentVariableA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFirmwareEnvironmentVariableA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetFirmwareEnvironmentVariableA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFirmwareEnvironmentVariableA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetFirmwareEnvironmentVariableA[null_zero]");
    // kernel32!SetFirmwareEnvironmentVariableExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFirmwareEnvironmentVariableExA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetFirmwareEnvironmentVariableExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFirmwareEnvironmentVariableExA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetFirmwareEnvironmentVariableExA[null_zero]");
    // kernel32!SetFirmwareEnvironmentVariableExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFirmwareEnvironmentVariableExW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetFirmwareEnvironmentVariableExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFirmwareEnvironmentVariableExW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetFirmwareEnvironmentVariableExW[null_zero]");
    // kernel32!SetFirmwareEnvironmentVariableW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFirmwareEnvironmentVariableW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetFirmwareEnvironmentVariableW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFirmwareEnvironmentVariableW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetFirmwareEnvironmentVariableW[null_zero]");
    // kernel32!SetHandleInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetHandleInformation(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "SetHandleInformation[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetHandleInformation(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetHandleInformation[null_zero]");
    // kernel32!SetIoRingCompletionEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetIoRingCompletionEvent(FromBits<void*>(0ULL), bank.LiveEvent<HANDLE>()), 0x80070006ULL, false, 0x0U, "SetIoRingCompletionEvent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetIoRingCompletionEvent(bank.Scratch<void*>(0U), InvalidHandle<HANDLE>()), 0x80070006ULL, false, 0x0U, "SetIoRingCompletionEvent[invalid_handle_scratch]");
    // kernel32!SetLastConsoleEventActive
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLastConsoleEventActive(), 0xC0074001ULL, false, 0x0U, "SetLastConsoleEventActive[zero_arg_idempotent]");
    // kernel32!SetLocalPrimaryComputerNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLocalPrimaryComputerNameA(FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "SetLocalPrimaryComputerNameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLocalPrimaryComputerNameA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "SetLocalPrimaryComputerNameA[invalid_handle_scratch]");
    // kernel32!SetLocalPrimaryComputerNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLocalPrimaryComputerNameW(bank.Scratch<wchar_t*>(0U), FromBits<std::int32_t>(1ULL)), 0x57ULL, false, 0x0U, "SetLocalPrimaryComputerNameW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLocalPrimaryComputerNameW(bank.Scratch<wchar_t*>(0U), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "SetLocalPrimaryComputerNameW[invalid_handle_scratch]");
    // kernel32!SetMessageWaitingIndicator
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMessageWaitingIndicator(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x1U, "SetMessageWaitingIndicator[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMessageWaitingIndicator(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x1U, "SetMessageWaitingIndicator[calib_inv_h_scratch]");
    // kernel32!SetNamedPipeHandleState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetNamedPipeHandleState(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x1ULL, false, 0x0U, "SetNamedPipeHandleState[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetNamedPipeHandleState(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x1ULL, false, 0x0U, "SetNamedPipeHandleState[calib_invalid_handle_zero]");
    // kernel32!SetProcessAffinityUpdateMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProcessAffinityUpdateMode(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetProcessAffinityUpdateMode[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProcessAffinityUpdateMode(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "SetProcessAffinityUpdateMode[null_ptr_flag1]");
    // kernel32!SetProcessDefaultCpuSetMasks
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProcessDefaultCpuSetMasks(FromBits<HANDLE>(0ULL), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL)), 0x0ULL, false, 0x6U, "SetProcessDefaultCpuSetMasks[null_zero]");
    // kernel32!SetTapeParameters
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTapeParameters(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x6ULL, false, 0x6U, "SetTapeParameters[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTapeParameters(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x6ULL, false, 0x6U, "SetTapeParameters[calib_invalid_handle_scratch]");
    // kernel32!SetTapePosition
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTapePosition(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x6ULL, false, 0x6U, "SetTapePosition[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTapePosition(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x6ULL, false, 0x6U, "SetTapePosition[null_zero]");
    // kernel32!SetThreadContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetThreadContext(FromBits<HANDLE>(0ULL), FromBits<const CONTEXT*>(0ULL)), 0x0ULL, false, 0x6U, "SetThreadContext[null_zero]");
    // kernel32!SetThreadSelectedCpuSetMasks
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetThreadSelectedCpuSetMasks(FromBits<HANDLE>(0ULL), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL)), 0x0ULL, false, 0x6U, "SetThreadSelectedCpuSetMasks[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetThreadSelectedCpuSetMasks(InvalidHandle<HANDLE>(), FromBits<GROUP_AFFINITY*>(0ULL), FromBits<std::uint16_t>(0ULL)), 0x0ULL, false, 0x6U, "SetThreadSelectedCpuSetMasks[calib_invalid_handle_zero]");
    // kernel32!SetUmsThreadInformation
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetUmsThreadInformation(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x32U, "SetUmsThreadInformation[null_zero]");
#else
    { const auto missing = API::ResolveSetUmsThreadInformation(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
}

TEST(Func_Cap3_Kernel32, Group_27)
{
    RaiiBank bank;
    // kernel32!SetVDMCurrentDirectories
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSetVDMCurrentDirectories(FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL)), { 0x1ULL, 0x0ULL }, "SetVDMCurrentDirectories[null_zero]");
    // kernel32!SetVolumeLabelA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetVolumeLabelA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x7BU, "SetVolumeLabelA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetVolumeLabelA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x3U, "SetVolumeLabelA[invalid_handle_scratch]");
    // kernel32!SetVolumeLabelW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetVolumeLabelW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x7BU, "SetVolumeLabelW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetVolumeLabelW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x3U, "SetVolumeLabelW[invalid_handle_scratch]");
    // kernel32!SetVolumeMountPointA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetVolumeMountPointA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x7BU, "SetVolumeMountPointA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetVolumeMountPointA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x57U, "SetVolumeMountPointA[invalid_handle_scratch]");
    // kernel32!SetVolumeMountPointW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetVolumeMountPointW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x7BU, "SetVolumeMountPointW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetVolumeMountPointW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x57U, "SetVolumeMountPointW[invalid_handle_scratch]");
    // kernel32!SetVolumeMountPointWStub
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetVolumeMountPointWStub(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x7BU, "SetVolumeMountPointWStub[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetVolumeMountPointWStub(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x57U, "SetVolumeMountPointWStub[invalid_handle_scratch]");
    // kernel32!SetWaitableTimer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWaitableTimer(FromBits<HANDLE>(0ULL), FromBits<const LARGE_INTEGER*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetWaitableTimer[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWaitableTimer(FromBits<HANDLE>(0ULL), FromBits<const LARGE_INTEGER*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "SetWaitableTimer[null_ptr_flag1]");
    // kernel32!SetWaitableTimerEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWaitableTimerEx(FromBits<HANDLE>(0ULL), FromBits<const LARGE_INTEGER*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<REASON_CONTEXT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetWaitableTimerEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWaitableTimerEx(FromBits<HANDLE>(0ULL), FromBits<const LARGE_INTEGER*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<REASON_CONTEXT*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "SetWaitableTimerEx[null_ptr_flag1]");
    // kernel32!SetupComm
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetupComm(bank.LiveFile<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetupComm[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetupComm(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetupComm[null_zero]");
    // kernel32!SignalObjectAndWait
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSignalObjectAndWait(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SignalObjectAndWait[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSignalObjectAndWait(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x6U, "SignalObjectAndWait[null_ptr_flag1]");
    // kernel32!SizeofResource
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSizeofResource(FromBits<HMODULE>(0ULL), FromBits<HRSRC>(0ULL)), 0x0ULL, false, 0x57U, "SizeofResource[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSizeofResource(InvalidHandle<HMODULE>(), InvalidHandle<HRSRC>()), 0x0ULL, false, 0x714U, "SizeofResource[calib_invalid_handle_scratch]");
    // kernel32!SortGetHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSortGetHandle(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "SortGetHandle[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSortGetHandle(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "SortGetHandle[invalid_handle_scratch]");
    // kernel32!SuspendThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSuspendThread(FromBits<HANDLE>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SuspendThread[null_zero]");
    // kernel32!TerminateJobObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTerminateJobObject(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "TerminateJobObject[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTerminateJobObject(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "TerminateJobObject[null_ptr_flag1]");
    // kernel32!TermsrvConvertSysRootToUserDir
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvConvertSysRootToUserDir(FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0xC0000135ULL, false, 0x0U, "TermsrvConvertSysRootToUserDir[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvConvertSysRootToUserDir(InvalidHandle<void*>(), bank.Scratch<const void*>(1U)), 0xC0000135ULL, false, 0x0U, "TermsrvConvertSysRootToUserDir[calib_invalid_handle_scratch]");
    // kernel32!TermsrvCreateRegEntry
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvCreateRegEntry(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "TermsrvCreateRegEntry[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvCreateRegEntry(InvalidHandle<HANDLE>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "TermsrvCreateRegEntry[calib_invalid_handle_zero]");
    // kernel32!TermsrvDeleteKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvDeleteKey(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "TermsrvDeleteKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvDeleteKey(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "TermsrvDeleteKey[calib_invalid_handle_zero]");
    // kernel32!TermsrvDeleteValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvDeleteValue(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "TermsrvDeleteValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvDeleteValue(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x0U, "TermsrvDeleteValue[calib_invalid_handle_scratch]");
    // kernel32!TermsrvGetPreSetValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvGetPreSetValue(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC0000135ULL, false, 0x0U, "TermsrvGetPreSetValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvGetPreSetValue(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0xC0000135ULL, false, 0x0U, "TermsrvGetPreSetValue[calib_invalid_handle_scratch]");
    // kernel32!TermsrvGetWindowsDirectoryA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvGetWindowsDirectoryA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "TermsrvGetWindowsDirectoryA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvGetWindowsDirectoryA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "TermsrvGetWindowsDirectoryA[invalid_handle_scratch]");
    // kernel32!TermsrvGetWindowsDirectoryW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvGetWindowsDirectoryW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "TermsrvGetWindowsDirectoryW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvGetWindowsDirectoryW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "TermsrvGetWindowsDirectoryW[invalid_handle_scratch]");
    // kernel32!TermsrvOpenRegEntry
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvOpenRegEntry(FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "TermsrvOpenRegEntry[calib_null_zero]");
    // kernel32!TermsrvOpenUserClasses
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvOpenUserClasses(FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x0U, "TermsrvOpenUserClasses[null_zero]");
    // kernel32!TermsrvRestoreKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvRestoreKey(InvalidHandle<HANDLE>(), bank.LiveFile<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "TermsrvRestoreKey[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvRestoreKey(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "TermsrvRestoreKey[invalid_handle_scratch]");
    // kernel32!TermsrvSetKeySecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvSetKeySecurity(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "TermsrvSetKeySecurity[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvSetKeySecurity(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "TermsrvSetKeySecurity[calib_invalid_handle_zero]");
}

TEST(Func_Cap3_Kernel32, Group_28)
{
    RaiiBank bank;
    // kernel32!TermsrvSetValueKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvSetValueKey(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "TermsrvSetValueKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvSetValueKey(InvalidHandle<HANDLE>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "TermsrvSetValueKey[calib_invalid_handle_zero]");
    // kernel32!TermsrvSyncUserIniFileExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvSyncUserIniFileExt(FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "TermsrvSyncUserIniFileExt[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTermsrvSyncUserIniFileExt(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "TermsrvSyncUserIniFileExt[invalid_handle_scratch]");
    // kernel32!Thread32First
    bank.ResetError();
    ExpectExactOutcome(API::InvokeThread32First(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x18U, "Thread32First[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeThread32First(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x18U, "Thread32First[calib_invalid_handle_scratch]");
    // kernel32!Thread32Next
    bank.ResetError();
    ExpectExactOutcome(API::InvokeThread32Next(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x18U, "Thread32Next[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeThread32Next(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x18U, "Thread32Next[calib_invalid_handle_scratch]");
    // kernel32!TlsFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTlsFree(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "TlsFree[null_ptr_invalid_flag]");
    // kernel32!TlsGetValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTlsGetValue(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "TlsGetValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTlsGetValue(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "TlsGetValue[null_ptr_flag1]");
    // kernel32!TlsGetValue2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTlsGetValue2(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "TlsGetValue2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTlsGetValue2(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "TlsGetValue2[null_ptr_flag1]");
    // kernel32!TlsSetValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTlsSetValue(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "TlsSetValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTlsSetValue(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "TlsSetValue[null_ptr_flag1]");
    // kernel32!Toolhelp32ReadProcessMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeToolhelp32ReadProcessMemory(FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(4U, 0ULL)), 0x0ULL, false, 0x57U, "Toolhelp32ReadProcessMemory[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeToolhelp32ReadProcessMemory(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(4U, 0ULL)), 0x0ULL, false, 0x57U, "Toolhelp32ReadProcessMemory[invalid_handle_scratch]");
    // kernel32!TransactNamedPipe
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTransactNamedPipe(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<OVERLAPPED*>(0ULL)), 0x0ULL, false, 0x6U, "TransactNamedPipe[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTransactNamedPipe(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.Scratch<OVERLAPPED*>(6U)), 0x0ULL, false, 0x6U, "TransactNamedPipe[calib_invalid_handle_scratch]");
    // kernel32!TransmitCommChar
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTransmitCommChar(FromBits<HANDLE>(0ULL), FromBits<char>(0ULL)), 0x0ULL, false, 0x6U, "TransmitCommChar[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTransmitCommChar(InvalidHandle<HANDLE>(), FromBits<char>(kScratchBytes)), 0x0ULL, false, 0x6U, "TransmitCommChar[calib_inv_h_scratch]");
    // kernel32!UTRegister
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUTRegister(FromBits<HMODULE>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<void**>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "UTRegister[null_zero]");
    // kernel32!UTUnRegister
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUTUnRegister(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "UTUnRegister[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUTUnRegister(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "UTUnRegister[null_ptr_flag1]");
    // kernel32!UmsThreadYield
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUmsThreadYield(FromBits<void*>(0ULL)), 0x0ULL, false, 0x32U, "UmsThreadYield[null_zero]");
#else
    { const auto missing = API::ResolveUmsThreadYield(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!UnmapViewOfFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnmapViewOfFile(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x1E7U, "UnmapViewOfFile[null_zero]");
    // kernel32!UnmapViewOfFileEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnmapViewOfFileEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x1E7U, "UnmapViewOfFileEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnmapViewOfFileEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x1E7U, "UnmapViewOfFileEx[null_ptr_flag1]");
    // kernel32!UnregisterApplicationRestart
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterApplicationRestart(), 0x0ULL, false, 0x0U, "UnregisterApplicationRestart[zero_arg_idempotent]");
    // kernel32!UnregisterConsoleIME
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterConsoleIME(), 0x0ULL, false, 0x78U, "UnregisterConsoleIME[zero_arg_idempotent]");
    // kernel32!UnregisterWait
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterWait(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "UnregisterWait[null_zero]");
    // kernel32!UpdateCalendarDayOfWeek
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateCalendarDayOfWeek(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x57U, "UpdateCalendarDayOfWeek[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateCalendarDayOfWeek(FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "UpdateCalendarDayOfWeek[calib_null_zero]");
    // kernel32!UpdateProcThreadAttribute
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateProcThreadAttribute(bank.Scratch<LPPROC_THREAD_ATTRIBUTE_LIST>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::size_t>(kScratchBytes), bank.Scratch<void*>(5U), bank.OutLen<std::size_t*>(6U, kScratchBytes)), 0x0ULL, false, 0x1FU, "UpdateProcThreadAttribute[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateProcThreadAttribute(bank.Scratch<LPPROC_THREAD_ATTRIBUTE_LIST>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(3U), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(5U), bank.OutLen<std::size_t*>(6U, 0ULL)), 0x0ULL, false, 0x1FU, "UpdateProcThreadAttribute[alt_flags_1]");
    // kernel32!UpdateResourceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateResourceA(FromBits<HANDLE>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "UpdateResourceA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateResourceA(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint16_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "UpdateResourceA[calib_invalid_handle_scratch]");
    // kernel32!UpdateResourceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateResourceW(FromBits<HANDLE>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "UpdateResourceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateResourceW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint16_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "UpdateResourceW[calib_invalid_handle_scratch]");
    // kernel32!VDMConsoleOperation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVDMConsoleOperation(FromBits<std::int32_t>(1ULL), bank.Scratch<std::int64_t*>(1U)), 0x0ULL, false, 0x4001U, "VDMConsoleOperation[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVDMConsoleOperation(FromBits<std::int32_t>(0ULL), bank.Scratch<std::int64_t*>(1U)), 0x0ULL, false, 0x4001U, "VDMConsoleOperation[invalid_handle_scratch]");
    // kernel32!VDMOperationStarted
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVDMOperationStarted(FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "VDMOperationStarted[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVDMOperationStarted(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "VDMOperationStarted[null_ptr_flag1]");
}

TEST(Func_Cap3_Kernel32, Group_29)
{
    RaiiBank bank;
    // kernel32!VerSetConditionMask
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVerSetConditionMask(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x0U, "VerSetConditionMask[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVerSetConditionMask(FromBits<std::uint64_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x0U, "VerSetConditionMask[calib_scalar_neg42]");
    // kernel32!VerifyConsoleIoHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVerifyConsoleIoHandle(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "VerifyConsoleIoHandle[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVerifyConsoleIoHandle(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "VerifyConsoleIoHandle[calib_scalar_neg42]");
    // kernel32!VerifyVersionInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVerifyVersionInfoA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0xA0U, "VerifyVersionInfoA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVerifyVersionInfoA(bank.SizedStruct<void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0xA0U, "VerifyVersionInfoA[calib_typed_scratch]");
    // kernel32!VerifyVersionInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVerifyVersionInfoW(bank.Scratch<OSVERSIONINFOEXW*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0xA0U, "VerifyVersionInfoW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVerifyVersionInfoW(FromBits<OSVERSIONINFOEXW*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0xA0U, "VerifyVersionInfoW[calib_null_zero]");
    // kernel32!VirtualFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVirtualFree(FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "VirtualFree[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVirtualFree(FromBits<void*>(0ULL), FromBits<std::size_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "VirtualFree[null_ptr_flag1]");
    // kernel32!VirtualProtect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVirtualProtect(bank.Scratch<void*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x57U, "VirtualProtect[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVirtualProtect(bank.Scratch<void*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x57U, "VirtualProtect[invalid_handle_scratch]");
    // kernel32!VirtualQuery
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeVirtualQuery(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<MEMORY_BASIC_INFORMATION*>(1U), FromBits<std::size_t>(kScratchBytes)), { 0x30ULL, 0x1CULL }, "VirtualQuery[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVirtualQuery(bank.Scratch<const void*>(0U), bank.Scratch<MEMORY_BASIC_INFORMATION*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x18U, "VirtualQuery[invalid_handle_scratch]");
    // kernel32!VirtualQueryEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVirtualQueryEx(InvalidHandle<HANDLE>(), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x18U, "VirtualQueryEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVirtualQueryEx(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x18U, "VirtualQueryEx[invalid_handle_scratch]");
    // kernel32!WaitNamedPipeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWaitNamedPipeA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0xA1U, "WaitNamedPipeA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWaitNamedPipeA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0xA1U, "WaitNamedPipeA[null_ptr_flag1]");
    // kernel32!WerGetFlagsWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWerGetFlagsWorker(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "WerGetFlagsWorker[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWerGetFlagsWorker(InvalidHandle<HANDLE>(), bank.Scratch<std::uint32_t*>(1U)), { 0x80070006ULL, 0xD0000008ULL }, "WerGetFlagsWorker[invalid_handle_scratch]");
    // kernel32!WerpInitiateRemoteRecovery
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWerpInitiateRemoteRecovery(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "WerpInitiateRemoteRecovery[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWerpInitiateRemoteRecovery(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "WerpInitiateRemoteRecovery[null_zero]");
    // kernel32!WerpLaunchAeDebug
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWerpLaunchAeDebug(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070006ULL, false, 0x6U, "WerpLaunchAeDebug[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWerpLaunchAeDebug(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uintptr_t>(0ULL)), 0x80070006ULL, false, 0x6U, "WerpLaunchAeDebug[invalid_handle_scratch]");
    // kernel32!Wow64EnableWow64FsRedirection
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWow64EnableWow64FsRedirection(FromBits<std::uint8_t>(0ULL)), { 0x0ULL, 0x1ULL }, "Wow64EnableWow64FsRedirection[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWow64EnableWow64FsRedirection(FromBits<std::uint8_t>(1ULL)), { 0x0ULL, 0x1ULL }, "Wow64EnableWow64FsRedirection[null_ptr_flag1]");
    // kernel32!Wow64GetThreadContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWow64GetThreadContext(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "Wow64GetThreadContext[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWow64GetThreadContext(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "Wow64GetThreadContext[calib_invalid_handle_scratch]");
    // kernel32!Wow64GetThreadSelectorEntry
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWow64GetThreadSelectorEntry(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(2U, 64U)), 0x0ULL, false, 0x0U, "Wow64GetThreadSelectorEntry[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWow64GetThreadSelectorEntry(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x0U, "Wow64GetThreadSelectorEntry[calib_inv_h_sized32]");
    // kernel32!Wow64SetThreadContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWow64SetThreadContext(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x6U, "Wow64SetThreadContext[null_zero]");
    // kernel32!Wow64SuspendThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWow64SuspendThread(FromBits<HANDLE>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "Wow64SuspendThread[null_zero]");
    // kernel32!WriteProcessMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteProcessMemory(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(4U, 0ULL)), 0x0ULL, false, 0x6U, "WriteProcessMemory[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteProcessMemory(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<const void*>(2U), FromBits<std::size_t>(0ULL), bank.OutLen<std::size_t*>(4U, 0ULL)), 0x0ULL, false, 0x6U, "WriteProcessMemory[invalid_handle_scratch]");
    // kernel32!WriteTapemark
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteTapemark(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x6ULL, false, 0x6U, "WriteTapemark[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWriteTapemark(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x6ULL, false, 0x6U, "WriteTapemark[calib_inv_h_scratch]");
    // kernel32!ZombifyActCtx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeZombifyActCtx(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x57U, "ZombifyActCtx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeZombifyActCtx(FromBits<HANDLE>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "ZombifyActCtx[arg0_max]");
    // kernel32!ZombifyActCtxWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeZombifyActCtxWorker(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "ZombifyActCtxWorker[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeZombifyActCtxWorker(FromBits<void*>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "ZombifyActCtxWorker[arg0_max]");
    // kernel32!__misaligned_access
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_misaligned_access(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "__misaligned_access[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_misaligned_access(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "__misaligned_access[alt_flags_invalid]");
#else
    { const auto missing = API::Resolve_misaligned_access(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!_hread
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_hread(FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0xFFFFFFFFULL, false, 0x6U, "_hread[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_hread(FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "_hread[invalid_handle_scratch]");
    // kernel32!_hwrite
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_hwrite(FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "_hwrite[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_hwrite(FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "_hwrite[invalid_handle_scratch]");
    // kernel32!timeBeginPeriod
    CbNt::Testing::ExpectValEq(API::InvoketimeBeginPeriod(0U), 97ULL, "timeBeginPeriod[zero_invalid]");
    CbNt::Testing::ExpectValEq(API::InvoketimeBeginPeriod(16U), 0ULL, "timeBeginPeriod[16ms]");
    CbNt::Testing::ExpectValEq(API::InvoketimeEndPeriod(16U), 0ULL, "timeEndPeriod[balance_16ms]");
}

TEST(Func_Cap3_Kernel32, Group_30)
{
    RaiiBank bank;
    // kernel32!timeEndPeriod
    CbNt::Testing::ExpectValEq(API::InvoketimeEndPeriod(0U), 97ULL, "timeEndPeriod[zero_invalid]");
    CbNt::Testing::ExpectValEq(API::InvoketimeBeginPeriod(16U), 0ULL, "timeBeginPeriod[pair_16ms]");
    CbNt::Testing::ExpectValEq(API::InvoketimeEndPeriod(16U), 0ULL, "timeEndPeriod[pair_16ms]");
    // kernel32!timeGetDevCaps
    bank.ResetError();
    ExpectExactOutcome(API::InvoketimeGetDevCaps(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "timeGetDevCaps[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvoketimeGetDevCaps(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x61ULL, false, 0x0U, "timeGetDevCaps[invalid_handle_scratch]");
    // kernel32!timeGetSystemTime
    bank.ResetError();
    ExpectExactOutcome(API::InvoketimeGetSystemTime(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "timeGetSystemTime[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvoketimeGetSystemTime(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x81ULL, false, 0x0U, "timeGetSystemTime[invalid_handle_scratch]");
    // kernel32!uaw_lstrcmpW
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::Invokeuaw_lstrcmpW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "uaw_lstrcmpW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokeuaw_lstrcmpW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "uaw_lstrcmpW[calib_null_zero]");
#else
    { const auto missing = API::Resolveuaw_lstrcmpW(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!uaw_lstrcmpiW
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::Invokeuaw_lstrcmpiW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "uaw_lstrcmpiW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokeuaw_lstrcmpiW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "uaw_lstrcmpiW[calib_null_zero]");
#else
    { const auto missing = API::Resolveuaw_lstrcmpiW(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!uaw_lstrlenW
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::Invokeuaw_lstrlenW(bank.SizedStruct<const void*>(0U, 256U)), 0x1ULL, false, 0x0U, "uaw_lstrlenW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokeuaw_lstrlenW(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "uaw_lstrlenW[calib_null_zero]");
#else
    { const auto missing = API::Resolveuaw_lstrlenW(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!uaw_wcsicmp
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::Invokeuaw_wcsicmp(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x0U, "uaw_wcsicmp[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokeuaw_wcsicmp(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "uaw_wcsicmp[calib_NullOrEmpty]");
#else
    { const auto missing = API::Resolveuaw_wcsicmp(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // kernel32!uaw_wcslen
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::Invokeuaw_wcslen(FromPtr<const wchar_t*>(kAlphaWide)), 0x13ULL, false, 0x0U, "uaw_wcslen[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokeuaw_wcslen(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "uaw_wcslen[calib_NullOrEmpty]");
#else
    { const auto missing = API::Resolveuaw_wcslen(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
}
