/// @file Func_Cap3_NtDll.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `ntdll.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Native/WindowsNative.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace NT = CbNt::Native;
using namespace CbNt::Native;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

#if defined(_M_AMD64)

TEST(Func_Cap3_NtDll, Group_01)
{
    RaiiBank bank;
    // ntdll!LdrEnumerateLoadedModules
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrEnumerateLoadedModules(FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrEnumerateLoadedModules[null_zero]");
    // ntdll!LdrFindEntryForAddress
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrFindEntryForAddress(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC0000135ULL, false, 0x0U, "LdrFindEntryForAddress[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrFindEntryForAddress(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0xC0000135ULL, false, 0x0U, "LdrFindEntryForAddress[null_first_out_scratch]");
    // ntdll!LdrFindResourceDirectory_U
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrFindResourceDirectory_U(FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.SampleWideBuf<const wchar_t*>(), FromBits<void*>(0ULL)), 0xC00000F1ULL, false, 0x0U, "LdrFindResourceDirectory_U[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrFindResourceDirectory_U(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.EmptyWideBuf<const wchar_t*>(), bank.Scratch<void*>(3U)), 0xC00000F1ULL, false, 0x0U, "LdrFindResourceDirectory_U[invalid_handle_scratch]");
    // ntdll!LdrFindResourceEx_U
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrFindResourceEx_U(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U)), 0xC00000F1ULL, false, 0x0U, "LdrFindResourceEx_U[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrFindResourceEx_U(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0xC00000F1ULL, false, 0x0U, "LdrFindResourceEx_U[invalid_handle_scratch]");
    // ntdll!LdrFindResource_U
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrFindResource_U(FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.SampleWideBuf<const wchar_t*>(), FromBits<void*>(0ULL)), 0xC00000F1ULL, false, 0x0U, "LdrFindResource_U[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrFindResource_U(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.EmptyWideBuf<const wchar_t*>(), bank.Scratch<void*>(3U)), 0xC00000F1ULL, false, 0x0U, "LdrFindResource_U[invalid_handle_scratch]");
    // ntdll!LdrGetDllHandle
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrGetDllHandle(bank.SampleWideBuf<const wchar_t*>(), FromBits<std::uint32_t*>(0ULL), bank.SampleUstr<UnicodeString*>(), FromBits<void**>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrGetDllHandle[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrGetDllHandle(bank.SampleWideBuf<const wchar_t*>(), bank.Scratch<std::uint32_t*>(1U), bank.SampleUstr<UnicodeString*>(), bank.Scratch<void**>(3U)), 0xC0000135ULL, false, 0x0U, "LdrGetDllHandle[sized_scratch_buf]");
    // ntdll!LdrGetDllHandleEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrGetDllHandleEx(FromBits<std::uint32_t>(0x7FFFFFFFULL), bank.EmptyWideBuf<const wchar_t*>(), FromBits<ULongPtr>(0x7FFFFFFFULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "LdrGetDllHandleEx[alt_flags_invalid]");
    // ntdll!LdrGetDllPath
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrGetDllPath(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "LdrGetDllPath[alt_flags_invalid]");
    // ntdll!LdrGetFileNameFromLoadAsDataTable
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrGetFileNameFromLoadAsDataTable(FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrGetFileNameFromLoadAsDataTable[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrGetFileNameFromLoadAsDataTable(FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrGetFileNameFromLoadAsDataTable[null_ptr_flag1]");
    // ntdll!LdrGetProcedureAddress
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrGetProcedureAddress(FromBits<void*>(0ULL), bank.Scratch<AnsiString*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(3U)), 0xC0000135ULL, false, 0x0U, "LdrGetProcedureAddress[null_first_out_scratch]");
    // ntdll!LdrLoadAlternateResourceModule
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrLoadAlternateResourceModule(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT*>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrLoadAlternateResourceModule[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrLoadAlternateResourceModule(FromBits<void*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<SizeT*>(3U)), 0xC000000DULL, false, 0x0U, "LdrLoadAlternateResourceModule[null_first_out_scratch]");
    // ntdll!LdrLoadAlternateResourceModuleEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrLoadAlternateResourceModuleEx(FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT*>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrLoadAlternateResourceModuleEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrLoadAlternateResourceModuleEx(FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT*>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrLoadAlternateResourceModuleEx[null_ptr_flag1]");
    // ntdll!LdrQueryImageFileExecutionOptions
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrQueryImageFileExecutionOptions(bank.SampleUstr<const UnicodeString*>(), bank.SampleWideBuf<const wchar_t*>(), FromBits<SizeT>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC0000034ULL, false, 0x0U, "LdrQueryImageFileExecutionOptions[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrQueryImageFileExecutionOptions(bank.NonexistUstr<const UnicodeString*>(), bank.EmptyWideBuf<const wchar_t*>(), FromBits<SizeT>(0ULL), bank.Scratch<void*>(3U), FromBits<SizeT>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC0000034ULL, false, 0x0U, "LdrQueryImageFileExecutionOptions[invalid_handle_scratch]");
    // ntdll!LdrQueryImageFileExecutionOptionsEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrQueryImageFileExecutionOptionsEx(bank.SampleUstr<const UnicodeString*>(), bank.SampleWideBuf<const wchar_t*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<NtBoolean>(0ULL)), 0xC0000034ULL, false, 0x0U, "LdrQueryImageFileExecutionOptionsEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrQueryImageFileExecutionOptionsEx(bank.NonexistUstr<const UnicodeString*>(), bank.EmptyWideBuf<const wchar_t*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<NtBoolean>(0ULL)), 0xC0000034ULL, false, 0x0U, "LdrQueryImageFileExecutionOptionsEx[invalid_handle_scratch]");
    // ntdll!LdrQueryModuleServiceTags
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrQueryModuleServiceTags(bank.Scratch<void*>(0U), FromBits<ULongPtr>(1ULL), bank.Scratch<void*>(2U)), 0xC0000135ULL, false, 0x0U, "LdrQueryModuleServiceTags[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrQueryModuleServiceTags(bank.Scratch<void*>(0U), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(2U)), 0xC0000135ULL, false, 0x0U, "LdrQueryModuleServiceTags[invalid_handle_scratch]");
    // ntdll!LdrQueryOptionalDelayLoadedAPI
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrQueryOptionalDelayLoadedAPI(FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "LdrQueryOptionalDelayLoadedAPI[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrQueryOptionalDelayLoadedAPI(FromBits<void*>(0ULL), FromBits<char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0xC000000DULL, false, 0x0U, "LdrQueryOptionalDelayLoadedAPI[null_ptr_invalid_flag]");
    // ntdll!LdrQueryProcessModuleInformation
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrQueryProcessModuleInformation(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0xC0000004ULL, false, 0x0U, "LdrQueryProcessModuleInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrQueryProcessModuleInformation(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0xC0000004ULL, false, 0x0U, "LdrQueryProcessModuleInformation[invalid_handle_scratch]");
    // ntdll!LdrResFindResource
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrResFindResource(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrResFindResource[null_zero]");
    // ntdll!LdrResFindResourceDirectory
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrResFindResourceDirectory(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrResFindResourceDirectory[null_zero]");
    // ntdll!LdrResGetRCConfig
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrResGetRCConfig(FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrResGetRCConfig[null_zero]");
    // ntdll!LdrResRelease
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrResRelease(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrResRelease[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrResRelease(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "LdrResRelease[null_ptr_flag1]");
    // ntdll!LdrResSearchResource
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrResSearchResource(bank.Scratch<NtHandle*>(0U), bank.SizedStruct<const void*>(1U, 256U), FromBits<SizeT>(256ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U)), 0xC00000F1ULL, false, 0x0U, "LdrResSearchResource[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrResSearchResource(bank.Scratch<NtHandle*>(0U), bank.Scratch<const void*>(1U), FromBits<SizeT>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U)), 0xC00000F1ULL, false, 0x0U, "LdrResSearchResource[invalid_handle_scratch]");
    // ntdll!LdrResolveDelayLoadsFromDll
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrResolveDelayLoadsFromDll(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<ULongPtr>(1ULL)), 0xC000000DULL, false, 0x0U, "LdrResolveDelayLoadsFromDll[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrResolveDelayLoadsFromDll(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0xC000000DULL, false, 0x0U, "LdrResolveDelayLoadsFromDll[null_ptr_invalid_flag]");
    // ntdll!LdrRscIsTypeExist
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrRscIsTypeExist(InvalidHandle<NtHandle>(), bank.SampleWideBuf<const wchar_t*>(), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrRscIsTypeExist[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrRscIsTypeExist(FromBits<NtHandle>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrRscIsTypeExist[null_zero]");
    // ntdll!LdrpResGetMappingSize
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrpResGetMappingSize(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrpResGetMappingSize[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrpResGetMappingSize(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(1ULL)), 0xC000000DULL, false, 0x0U, "LdrpResGetMappingSize[null_ptr_flag1]");
}

TEST(Func_Cap3_NtDll, Group_02)
{
    RaiiBank bank;
    // ntdll!LdrpResGetResourceDirectory
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeLdrpResGetResourceDirectory(FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "LdrpResGetResourceDirectory[null_zero]");
    // ntdll!NtAcceptConnectPort
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtAcceptConnectPort(bank.Scratch<NtHandle*>(0U), bank.Scratch<void*>(1U), bank.Scratch<PortMessage*>(2U), FromBits<NtBoolean>(1ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0xC000000DULL, false, 0x0U, "NtAcceptConnectPort[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtAcceptConnectPort(bank.Scratch<NtHandle*>(0U), bank.Scratch<void*>(1U), bank.Scratch<PortMessage*>(2U), FromBits<NtBoolean>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0xC000000DULL, false, 0x0U, "NtAcceptConnectPort[invalid_handle_scratch]");
    // ntdll!NtAccessCheckByTypeResultList
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtAccessCheckByTypeResultList(FromBits<void*>(0ULL), FromBits<void*>(0ULL), InvalidHandle<NtHandle>(), FromBits<AccessMask>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(8U, 0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<NtStatus*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtAccessCheckByTypeResultList[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtAccessCheckByTypeResultList(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), InvalidHandle<NtHandle>(), FromBits<AccessMask>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.Scratch<std::uint32_t*>(9U), bank.Scratch<NtStatus*>(10U)), 0xC000000DULL, false, 0x0U, "NtAccessCheckByTypeResultList[invalid_handle_scratch]");
    // ntdll!NtAcquireCrossVmMutant
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtAcquireCrossVmMutant(InvalidHandle<NtHandle>(), FromBits<void*>(0ULL)), 0xC0000024ULL, false, 0x0U, "NtAcquireCrossVmMutant[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtAcquireCrossVmMutant(InvalidHandle<NtHandle>(), bank.Scratch<void*>(1U)), 0xC0000024ULL, false, 0x0U, "NtAcquireCrossVmMutant[invalid_handle_scratch]");
    // ntdll!NtAddAtomEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtAddAtomEx(FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "NtAddAtomEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtAddAtomEx(FromBits<const void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "NtAddAtomEx[null_ptr_flag1]");
    // ntdll!NtAdjustTokenClaimsAndDeviceGroups
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtAdjustTokenClaimsAndDeviceGroups(FromBits<NtHandle>(0ULL), FromBits<NtBoolean>(0ULL), FromBits<NtBoolean>(0ULL), FromBits<NtBoolean>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC0000002ULL, false, 0x0U, "NtAdjustTokenClaimsAndDeviceGroups[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtAdjustTokenClaimsAndDeviceGroups(FromBits<NtHandle>(0ULL), FromBits<NtBoolean>(1ULL), FromBits<NtBoolean>(1ULL), FromBits<NtBoolean>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0xC0000002ULL, false, 0x0U, "NtAdjustTokenClaimsAndDeviceGroups[null_ptr_flag1]");
    // ntdll!NtAllocateUserPhysicalPagesEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtAllocateUserPhysicalPagesEx(FromBits<NtHandle>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "NtAllocateUserPhysicalPagesEx[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtAllocateUserPhysicalPagesEx(FromBits<NtHandle>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0xC000000DULL, false, 0x0U, "NtAllocateUserPhysicalPagesEx[null_ptr_invalid_flag]");
    // ntdll!NtApphelpCacheControl
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtApphelpCacheControl(FromBits<LockOperation>(0ULL), bank.SizedStruct<const void*>(1U, 256U)), 0xC000000DULL, false, 0x0U, "NtApphelpCacheControl[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtApphelpCacheControl(FromBits<LockOperation>(0ULL), bank.Scratch<const void*>(1U)), 0xC000000DULL, false, 0x0U, "NtApphelpCacheControl[invalid_handle_scratch]");
    // ntdll!NtAreMappedFilesTheSame
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtAreMappedFilesTheSame(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC0000141ULL, false, 0x0U, "NtAreMappedFilesTheSame[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtAreMappedFilesTheSame(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0xC0000141ULL, false, 0x0U, "NtAreMappedFilesTheSame[null_first_out_scratch]");
    // ntdll!NtCreateIoRing
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateIoRing(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC00000F0ULL, false, 0x0U, "NtCreateIoRing[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateIoRing(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0xC00000F0ULL, false, 0x0U, "NtCreateIoRing[null_ptr_flag1]");
    // ntdll!NtCreateJobSet
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateJobSet(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC00000BBULL, false, 0x0U, "NtCreateJobSet[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateJobSet(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC00000BBULL, false, 0x0U, "NtCreateJobSet[null_ptr_flag1]");
    // ntdll!NtCreateProcess
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateProcess(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtBoolean>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL)), 0xC000000DULL, false, 0x0U, "NtCreateProcess[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateProcess(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtBoolean>(1ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL)), 0xC000000DULL, false, 0x0U, "NtCreateProcess[null_ptr_flag1]");
    // ntdll!NtCreateProcessEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateProcessEx(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "NtCreateProcessEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateProcessEx(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL), FromBits<ULongPtr>(1ULL)), 0xC000000DULL, false, 0x0U, "NtCreateProcessEx[null_ptr_flag1]");
    // ntdll!NtCreateProfile
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateProfile(FromBits<NtHandle*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<KProfileSource>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC00000F5ULL, false, 0x0U, "NtCreateProfile[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateProfile(FromBits<NtHandle*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<KProfileSource>(1ULL), FromBits<ULongPtr>(1ULL)), 0xC000000DULL, false, 0x0U, "NtCreateProfile[null_ptr_flag1]");
    // ntdll!NtCreateProfileEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateProfileEx(FromBits<NtHandle*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<KProfileSource>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<void*>(0ULL)), 0xC00000F5ULL, false, 0x0U, "NtCreateProfileEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateProfileEx(FromBits<NtHandle*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<KProfileSource>(1ULL), FromBits<std::uint16_t>(1ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtCreateProfileEx[null_ptr_flag1]");
    // ntdll!NtCreateSectionEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateSectionEx(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC00000F4ULL, false, 0x0U, "NtCreateSectionEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateSectionEx(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<NtHandle>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC00000F4ULL, false, 0x0U, "NtCreateSectionEx[null_ptr_flag1]");
    // ntdll!NtCreateThread
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateThread(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<ClientId*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<NtBoolean>(0ULL)), 0xC000000DULL, false, 0x0U, "NtCreateThread[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtCreateThread(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<ClientId*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<NtBoolean>(1ULL)), 0xC000000DULL, false, 0x0U, "NtCreateThread[null_ptr_flag1]");
    // ntdll!NtDirectGraphicsCall
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDirectGraphicsCall(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000002ULL, false, 0x0U, "NtDirectGraphicsCall[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtDirectGraphicsCall(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000002ULL, false, 0x0U, "NtDirectGraphicsCall[invalid_handle_scratch]");
    // ntdll!NtEnumerateTransactionObject
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtEnumerateTransactionObject(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC000000DULL, false, 0x0U, "NtEnumerateTransactionObject[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtEnumerateTransactionObject(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC000000DULL, false, 0x0U, "NtEnumerateTransactionObject[invalid_handle_scratch]");
    // ntdll!NtFilterTokenEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFilterTokenEx(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SampleUstr<UnicodeString*>(), FromBits<std::uint32_t>(0ULL), bank.SampleUstr<UnicodeString*>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<NtHandle*>(0ULL)), 0xC0000002ULL, false, 0x0U, "NtFilterTokenEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtFilterTokenEx(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL), bank.NonexistUstr<UnicodeString*>(), FromBits<std::uint32_t>(0ULL), bank.NonexistUstr<UnicodeString*>(), bank.Scratch<void*>(9U), bank.Scratch<void*>(10U), bank.Scratch<void*>(11U), bank.Scratch<void*>(12U), bank.Scratch<NtHandle*>(13U)), 0xC0000002ULL, false, 0x0U, "NtFilterTokenEx[invalid_handle_scratch]");
    // ntdll!NtGetCachedSigningLevel
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGetCachedSigningLevel(InvalidHandle<NtHandle>(), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtGetCachedSigningLevel[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGetCachedSigningLevel(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtGetCachedSigningLevel[null_zero]");
    // ntdll!NtGetMUIRegistryInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGetMUIRegistryInfo(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "NtGetMUIRegistryInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGetMUIRegistryInfo(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "NtGetMUIRegistryInfo[invalid_handle_scratch]");
    // ntdll!NtGetNlsSectionPtr
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGetNlsSectionPtr(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL), bank.OutLen<SizeT*>(4U, 0ULL)), 0xC000000DULL, false, 0x0U, "NtGetNlsSectionPtr[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtGetNlsSectionPtr(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U), bank.Scratch<void**>(3U), bank.OutLen<SizeT*>(4U, 0ULL)), 0xC00000F1ULL, false, 0x0U, "NtGetNlsSectionPtr[invalid_handle_scratch]");
    // ntdll!NtLockVirtualMemory
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtLockVirtualMemory(FromBits<NtHandle>(0ULL), FromBits<void**>(0ULL), FromBits<SizeT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "NtLockVirtualMemory[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtLockVirtualMemory(FromBits<NtHandle>(0ULL), FromBits<void**>(0ULL), FromBits<SizeT*>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0xC000000DULL, false, 0x0U, "NtLockVirtualMemory[null_ptr_invalid_flag]");
    // ntdll!NtMapCMFModule
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtMapCMFModule(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0xC000000DULL, false, 0x0U, "NtMapCMFModule[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtMapCMFModule(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0xC000000DULL, false, 0x0U, "NtMapCMFModule[null_ptr_flag1]");
}

TEST(Func_Cap3_NtDll, Group_03)
{
    RaiiBank bank;
    // ntdll!NtMapUserPhysicalPages
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtMapUserPhysicalPages(FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr*>(0ULL)), 0xC00000F0ULL, false, 0x0U, "NtMapUserPhysicalPages[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtMapUserPhysicalPages(FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr*>(0ULL)), 0xC00000EFULL, false, 0x0U, "NtMapUserPhysicalPages[null_ptr_flag1]");
    // ntdll!NtOpenEnlistment
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtOpenEnlistment(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<NtHandle>(0ULL), FromBits<GUID*>(0ULL), FromBits<ObjectAttributes*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtOpenEnlistment[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtOpenEnlistment(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<NtHandle>(0ULL), FromBits<GUID*>(0ULL), FromBits<ObjectAttributes*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtOpenEnlistment[null_ptr_flag1]");
    // ntdll!NtOpenEventPair
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtOpenEventPair(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL)), 0xC0000002ULL, false, 0x0U, "NtOpenEventPair[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtOpenEventPair(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL)), 0xC0000002ULL, false, 0x0U, "NtOpenEventPair[null_ptr_flag1]");
    // ntdll!NtOpenKeyEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtOpenKeyEx(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC00000F2ULL, false, 0x0U, "NtOpenKeyEx[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtOpenKeyEx(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0x7FFFFFFFULL), FromBits<ObjectAttributes*>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0xC00000F2ULL, false, 0x0U, "NtOpenKeyEx[null_ptr_invalid_flag]");
    // ntdll!NtOpenResourceManager
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtOpenResourceManager(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<NtHandle>(0ULL), FromBits<GUID*>(0ULL), FromBits<ObjectAttributes*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtOpenResourceManager[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtOpenResourceManager(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<NtHandle>(0ULL), FromBits<GUID*>(0ULL), FromBits<ObjectAttributes*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtOpenResourceManager[null_ptr_flag1]");
    // ntdll!NtOpenTransaction
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtOpenTransaction(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<GUID*>(0ULL), FromBits<NtHandle>(0ULL)), 0xC000000DULL, false, 0x0U, "NtOpenTransaction[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtOpenTransaction(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<GUID*>(0ULL), FromBits<NtHandle>(0ULL)), 0xC000000DULL, false, 0x0U, "NtOpenTransaction[null_ptr_flag1]");
    // ntdll!NtQueryAuxiliaryCounterFrequency
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryAuxiliaryCounterFrequency(bank.OutLen<std::uint64_t*>(0U, 256ULL)), 0xC00000BBULL, false, 0x0U, "NtQueryAuxiliaryCounterFrequency[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryAuxiliaryCounterFrequency(bank.OutLen<std::uint64_t*>(0U, 0ULL)), 0xC00000BBULL, false, 0x0U, "NtQueryAuxiliaryCounterFrequency[invalid_handle_scratch]");
    // ntdll!NtQueryDefaultLocale
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryDefaultLocale(FromBits<NtBoolean>(1ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "NtQueryDefaultLocale[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryDefaultLocale(FromBits<NtBoolean>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "NtQueryDefaultLocale[invalid_handle_scratch]");
    // ntdll!NtQueryDefaultUILanguage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryDefaultUILanguage(bank.Scratch<std::uint16_t*>(0U)), 0x0ULL, false, 0x0U, "NtQueryDefaultUILanguage[invalid_handle_scratch]");
    // ntdll!NtQueryDirectoryFileEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryDirectoryFileEx(InvalidHandle<NtHandle>(), InvalidHandle<NtHandle>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.Iosb<IoStatusBlock*>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<FileInformationClass>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SampleUstr<UnicodeString*>()), 0xC0000003ULL, false, 0x0U, "NtQueryDirectoryFileEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryDirectoryFileEx(InvalidHandle<NtHandle>(), InvalidHandle<NtHandle>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.Iosb<IoStatusBlock*>(), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), FromBits<FileInformationClass>(0ULL), FromBits<std::uint32_t>(0ULL), bank.NonexistUstr<UnicodeString*>()), 0xC0000003ULL, false, 0x0U, "NtQueryDirectoryFileEx[invalid_handle_scratch]");
    // ntdll!NtQueryInformationByName
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryInformationByName(bank.NonexistObjAttr<ObjectAttributes*>(), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<FileInformationClass>(0ULL)), 0xC0000003ULL, false, 0x0U, "NtQueryInformationByName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryInformationByName(bank.NonexistObjAttr<ObjectAttributes*>(), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<FileInformationClass>(0ULL)), 0xC0000003ULL, false, 0x0U, "NtQueryInformationByName[invalid_handle_scratch]");
    // ntdll!NtQueryIntervalProfile
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryIntervalProfile(FromBits<KProfileSource>(1ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "NtQueryIntervalProfile[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryIntervalProfile(FromBits<KProfileSource>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "NtQueryIntervalProfile[invalid_handle_scratch]");
    // ntdll!NtQueryLicenseValue
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryLicenseValue(bank.SampleUstr<UnicodeString*>(), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000034ULL, false, 0x0U, "NtQueryLicenseValue[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQueryLicenseValue(bank.NonexistUstr<UnicodeString*>(), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000034ULL, false, 0x0U, "NtQueryLicenseValue[invalid_handle_scratch]");
    // ntdll!NtQuerySecurityAttributesToken
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQuerySecurityAttributesToken(InvalidHandle<NtHandle>(), bank.SampleUstr<UnicodeString*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC000000DULL, false, 0x0U, "NtQuerySecurityAttributesToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQuerySecurityAttributesToken(InvalidHandle<NtHandle>(), bank.NonexistUstr<UnicodeString*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC000000DULL, false, 0x0U, "NtQuerySecurityAttributesToken[invalid_handle_scratch]");
    // ntdll!NtQuerySecurityPolicy
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQuerySecurityPolicy(bank.NonexistUstr<const UnicodeString*>(), bank.NonexistUstr<const UnicodeString*>(), bank.NonexistUstr<const UnicodeString*>(), bank.Scratch<SecureSettingValueType*>(3U), bank.Scratch<void*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC000000DULL, false, 0x0U, "NtQuerySecurityPolicy[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQuerySecurityPolicy(FromBits<const UnicodeString*>(0ULL), FromBits<const UnicodeString*>(0ULL), FromBits<const UnicodeString*>(0ULL), FromBits<SecureSettingValueType*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtQuerySecurityPolicy[null_zero]");
    // ntdll!NtQuerySystemInformationEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQuerySystemInformationEx(FromBits<SystemInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC000000DULL, false, 0x0U, "NtQuerySystemInformationEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtQuerySystemInformationEx(FromBits<SystemInformationClass>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC000000DULL, false, 0x0U, "NtQuerySystemInformationEx[invalid_handle_scratch]");
    // ntdll!NtReadRequestData
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtReadRequestData(InvalidHandle<NtHandle>(), FromBits<PortMessage*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), bank.OutLen<SizeT*>(5U, 0ULL)), 0xC00000BBULL, false, 0x0U, "NtReadRequestData[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtReadRequestData(InvalidHandle<NtHandle>(), bank.Scratch<PortMessage*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<SizeT>(0ULL), bank.OutLen<SizeT*>(5U, 0ULL)), 0xC00000BBULL, false, 0x0U, "NtReadRequestData[invalid_handle_scratch]");
    // ntdll!NtSetCachedSigningLevel
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetCachedSigningLevel(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<NtHandle*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<NtHandle>(0ULL)), 0xC00000F2ULL, false, 0x0U, "NtSetCachedSigningLevel[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetCachedSigningLevel(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<NtHandle*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<NtHandle>(0ULL)), 0xC00000F0ULL, false, 0x0U, "NtSetCachedSigningLevel[null_ptr_flag1]");
    // ntdll!NtSetCachedSigningLevel2
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetCachedSigningLevel2(FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<NtHandle*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL)), 0xC00000F2ULL, false, 0x0U, "NtSetCachedSigningLevel2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetCachedSigningLevel2(FromBits<std::uint32_t>(1ULL), FromBits<std::uint8_t>(1ULL), FromBits<NtHandle*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL)), 0xC00000F0ULL, false, 0x0U, "NtSetCachedSigningLevel2[null_ptr_flag1]");
    // ntdll!NtSetInformationIoRing
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetInformationIoRing(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC0000003ULL, false, 0x0U, "NtSetInformationIoRing[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetInformationIoRing(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0xC0000004ULL, false, 0x0U, "NtSetInformationIoRing[null_ptr_flag1]");
    // ntdll!NtSetInformationVirtualMemory
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetInformationVirtualMemory(FromBits<NtHandle>(0ULL), FromBits<VirtualMemoryInformationClass>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC00000F3ULL, false, 0x0U, "NtSetInformationVirtualMemory[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetInformationVirtualMemory(FromBits<NtHandle>(0ULL), FromBits<VirtualMemoryInformationClass>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC00000F3ULL, false, 0x0U, "NtSetInformationVirtualMemory[null_ptr_flag1]");
    // ntdll!NtSetInformationWorkerFactory
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetInformationWorkerFactory(FromBits<NtHandle>(0ULL), FromBits<WorkerFactoryInfoClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000003ULL, false, 0x0U, "NtSetInformationWorkerFactory[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetInformationWorkerFactory(FromBits<NtHandle>(0ULL), FromBits<WorkerFactoryInfoClass>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC0000003ULL, false, 0x0U, "NtSetInformationWorkerFactory[null_ptr_flag1]");
    // ntdll!NtSetLdtEntries
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetLdtEntries(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000002ULL, false, 0x0U, "NtSetLdtEntries[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetLdtEntries(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xC0000002ULL, false, 0x0U, "NtSetLdtEntries[null_ptr_flag1]");
    // ntdll!NtSetThreadExecutionState
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtSetThreadExecutionState(FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtSetThreadExecutionState[null_ptr_invalid_flag]");
    // ntdll!NtTraceControl
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtTraceControl(FromBits<TraceInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC0000010ULL, false, 0x0U, "NtTraceControl[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtTraceControl(FromBits<TraceInformationClass>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC0000010ULL, false, 0x0U, "NtTraceControl[invalid_handle_scratch]");
}

TEST(Func_Cap3_NtDll, Group_04)
{
    RaiiBank bank;
    // ntdll!NtTraceEvent
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtTraceEvent(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), FromBits<SizeT>(0ULL), FromBits<const void*>(0ULL)), 0xC000000DULL, false, 0x0U, "NtTraceEvent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtTraceEvent(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), FromBits<SizeT>(0ULL), bank.Scratch<const void*>(3U)), 0xC000000DULL, false, 0x0U, "NtTraceEvent[invalid_handle_scratch]");
    // ntdll!NtTranslateFilePath
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtTranslateFilePath(bank.SizedStruct<const void*>(0U, 256U), FromBits<SizeT>(256ULL), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0xC000000DULL, false, 0x0U, "NtTranslateFilePath[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtTranslateFilePath(bank.Scratch<const void*>(0U), FromBits<SizeT>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0xC000000DULL, false, 0x0U, "NtTranslateFilePath[invalid_handle_scratch]");
    // ntdll!NtUnlockVirtualMemory
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUnlockVirtualMemory(InvalidHandle<NtHandle>(), FromBits<void**>(0ULL), bank.OutLen<SizeT*>(2U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "NtUnlockVirtualMemory[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtUnlockVirtualMemory(InvalidHandle<NtHandle>(), bank.Scratch<void**>(1U), bank.OutLen<SizeT*>(2U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "NtUnlockVirtualMemory[invalid_handle_scratch]");
    // ntdll!NtWriteRequestData
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtWriteRequestData(FromBits<NtHandle>(0ULL), FromBits<PortMessage*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<SizeT*>(0ULL)), 0xC00000BBULL, false, 0x0U, "NtWriteRequestData[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeNtWriteRequestData(FromBits<NtHandle>(0ULL), FromBits<PortMessage*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<SizeT*>(0ULL)), 0xC00000BBULL, false, 0x0U, "NtWriteRequestData[null_ptr_flag1]");
    // ntdll!RtlActivateActivationContext
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlActivateActivationContext(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "RtlActivateActivationContext[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlActivateActivationContext(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlActivateActivationContext[null_zero]");
    // ntdll!RtlActivateActivationContextEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlActivateActivationContextEx(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "RtlActivateActivationContextEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlActivateActivationContextEx(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "RtlActivateActivationContextEx[invalid_handle_scratch]");
    // ntdll!RtlAddAce
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlAddAce(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlAddAce[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlAddAce(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlAddAce[null_ptr_flag1]");
    // ntdll!RtlAddActionToRXact
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlAddActionToRXact(FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlAddActionToRXact[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlAddActionToRXact(FromBits<void*>(0ULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<const void*>(0ULL), FromBits<SizeT>(0x7FFFFFFFULL)), 0xC000000DULL, false, 0x0U, "RtlAddActionToRXact[null_ptr_invalid_flag]");
    // ntdll!RtlAddAttributeActionToRXact
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlAddAttributeActionToRXact(FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlAddAttributeActionToRXact[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlAddAttributeActionToRXact(FromBits<void*>(0ULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<const void*>(0ULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<const void*>(0ULL), FromBits<SizeT>(0x7FFFFFFFULL)), 0xC000000DULL, false, 0x0U, "RtlAddAttributeActionToRXact[null_ptr_invalid_flag]");
    // ntdll!RtlAddResourceAttributeAce
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlAddResourceAttributeAce(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlAddResourceAttributeAce[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlAddResourceAttributeAce(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlAddResourceAttributeAce[null_ptr_flag1]");
    // ntdll!RtlCapabilityCheckForSingleSessionSku
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCapabilityCheckForSingleSessionSku(InvalidHandle<NtHandle>(), FromBits<const std::uint16_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlCapabilityCheckForSingleSessionSku[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCapabilityCheckForSingleSessionSku(FromBits<NtHandle>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlCapabilityCheckForSingleSessionSku[null_zero]");
    // ntdll!RtlCmEncodeMemIoResource
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCmEncodeMemIoResource(bank.Scratch<void*>(0U), FromBits<std::uint8_t>(0ULL), FromBits<std::uint64_t>(256ULL), FromBits<std::uint64_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlCmEncodeMemIoResource[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCmEncodeMemIoResource(bank.Scratch<void*>(0U), FromBits<std::uint8_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlCmEncodeMemIoResource[invalid_handle_scratch]");
    // ntdll!RtlCompareString
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCompareString(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "RtlCompareString[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCompareString(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "RtlCompareString[alt_flags_invalid]");
    // ntdll!RtlComputeImportTableHash
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlComputeImportTableHash(InvalidHandle<NtHandle>(), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0xC0000058ULL, false, 0x0U, "RtlComputeImportTableHash[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlComputeImportTableHash(InvalidHandle<NtHandle>(), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(2U)), 0xC0000058ULL, false, 0x0U, "RtlComputeImportTableHash[invalid_handle_scratch]");
    // ntdll!RtlConvertHostPerfCounterToPerfCounter
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlConvertHostPerfCounterToPerfCounter(FromBits<std::uint64_t>(256ULL), FromBits<std::uint64_t>(0ULL), bank.OutLen<std::uint64_t*>(2U, 256ULL)), 0xC0000001ULL, false, 0x0U, "RtlConvertHostPerfCounterToPerfCounter[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlConvertHostPerfCounterToPerfCounter(FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL), bank.OutLen<std::uint64_t*>(2U, 0ULL)), 0xC0000001ULL, false, 0x0U, "RtlConvertHostPerfCounterToPerfCounter[invalid_handle_scratch]");
    // ntdll!RtlConvertLCIDToString
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlConvertLCIDToString(FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(256ULL), bank.Scratch<wchar_t*>(2U), bank.Scratch<wchar_t*>(3U), bank.Scratch<wchar_t*>(4U)), 0x80000005ULL, false, 0x0U, "RtlConvertLCIDToString[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlConvertLCIDToString(FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), bank.Scratch<wchar_t*>(2U), bank.Scratch<wchar_t*>(3U), bank.Scratch<wchar_t*>(4U)), 0x80000005ULL, false, 0x0U, "RtlConvertLCIDToString[invalid_handle_scratch]");
    // ntdll!RtlConvertSidToUnicodeString
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlConvertSidToUnicodeString(bank.SampleUstr<UnicodeString*>(), FromBits<void*>(0ULL), FromBits<NtBoolean>(0ULL)), 0xC0000078ULL, false, 0x0U, "RtlConvertSidToUnicodeString[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlConvertSidToUnicodeString(bank.NonexistUstr<UnicodeString*>(), bank.Scratch<void*>(1U), FromBits<NtBoolean>(0ULL)), 0xC0000078ULL, false, 0x0U, "RtlConvertSidToUnicodeString[invalid_handle_scratch]");
    // ntdll!RtlConvertToAutoInheritSecurityObject
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlConvertToAutoInheritSecurityObject(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), InvalidGuidPtr<GUID*>(), FromBits<NtBoolean>(1ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "RtlConvertToAutoInheritSecurityObject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlConvertToAutoInheritSecurityObject(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), InvalidGuidPtr<GUID*>(), FromBits<NtBoolean>(0x7FFFFFFFULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "RtlConvertToAutoInheritSecurityObject[alt_flags_invalid]");
    // ntdll!RtlCreateActivationContext
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCreateActivationContext(FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlCreateActivationContext[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCreateActivationContext(FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlCreateActivationContext[null_ptr_flag1]");
    // ntdll!RtlCreateProcessParameters
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCreateProcessParameters(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlCreateProcessParameters[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCreateProcessParameters(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlCreateProcessParameters[null_ptr_flag1]");
    // ntdll!RtlCreateProcessReflection
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCreateProcessReflection(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL), FromBits<NtHandle*>(0ULL)), 0xC00000F0ULL, false, 0x0U, "RtlCreateProcessReflection[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCreateProcessReflection(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<void*>(0ULL), FromBits<NtHandle*>(0ULL)), 0xC00000F0ULL, false, 0x0U, "RtlCreateProcessReflection[null_ptr_invalid_flag]");
    // ntdll!RtlCreateServiceSid
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCreateServiceSid(FromBits<void*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlCreateServiceSid[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCreateServiceSid(FromBits<void*>(0ULL), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "RtlCreateServiceSid[null_first_out_scratch]");
    // ntdll!RtlCreateVirtualAccountSid
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCreateVirtualAccountSid(FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlCreateVirtualAccountSid[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlCreateVirtualAccountSid(FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<std::uint16_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlCreateVirtualAccountSid[null_ptr_flag1]");
    // ntdll!RtlDeleteAce
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlDeleteAce(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlDeleteAce[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlDeleteAce(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlDeleteAce[null_ptr_flag1]");
    // ntdll!RtlDeregisterWaitEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlDeregisterWaitEx(FromBits<const void*>(0ULL), FromBits<NtHandle>(0ULL)), 0xC00000EFULL, false, 0x0U, "RtlDeregisterWaitEx[null_zero]");
}

TEST(Func_Cap3_NtDll, Group_05)
{
    RaiiBank bank;
    // ntdll!RtlDetermineDosPathNameType_U
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlDetermineDosPathNameType_U(bank.OutLen<wchar_t*>(0U, 256ULL)), 0x5ULL, false, 0x0U, "RtlDetermineDosPathNameType_U[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlDetermineDosPathNameType_U(bank.OutLen<wchar_t*>(0U, 0ULL)), 0x5ULL, false, 0x0U, "RtlDetermineDosPathNameType_U[invalid_handle_scratch]");
    // ntdll!RtlDosApplyFileIsolationRedirection_Ustr
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlDosApplyFileIsolationRedirection_Ustr(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.SizedStruct<const void*>(5U, 256U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U)), 0xC000000DULL, false, 0x0U, "RtlDosApplyFileIsolationRedirection_Ustr[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlDosApplyFileIsolationRedirection_Ustr(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<const void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U)), 0xC000000DULL, false, 0x0U, "RtlDosApplyFileIsolationRedirection_Ustr[invalid_handle_scratch]");
    // ntdll!RtlDosSearchPath_Ustr
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlDosSearchPath_Ustr(bank.NonexistObjAttr<ObjectAttributes*>(), bank.SampleUstr<UnicodeString*>(), bank.SampleUstr<UnicodeString*>(), bank.SampleUstr<UnicodeString*>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlDosSearchPath_Ustr[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlDosSearchPath_Ustr(bank.NonexistObjAttr<ObjectAttributes*>(), bank.NonexistUstr<UnicodeString*>(), bank.NonexistUstr<UnicodeString*>(), bank.NonexistUstr<UnicodeString*>(), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U)), 0xC000000DULL, false, 0x0U, "RtlDosSearchPath_Ustr[invalid_handle_scratch]");
    // ntdll!RtlDuplicateUnicodeString
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlDuplicateUnicodeString(FromBits<UnicodeString*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlDuplicateUnicodeString[null_zero]");
    // ntdll!RtlEmptyAtomTable
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlEmptyAtomTable(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0xC000000DULL, false, 0x0U, "RtlEmptyAtomTable[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlEmptyAtomTable(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlEmptyAtomTable[null_zero]");
    // ntdll!RtlEqualString
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlEqualString(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<ULongPtr>(1ULL)), 0x1ULL, false, 0x0U, "RtlEqualString[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlEqualString(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x1ULL, false, 0x0U, "RtlEqualString[alt_flags_invalid]");
    // ntdll!RtlFindAceByType
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindAceByType(bank.Scratch<void*>(0U), FromBits<ULongPtr>(1ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "RtlFindAceByType[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindAceByType(bank.Scratch<void*>(0U), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "RtlFindAceByType[invalid_handle_scratch]");
    // ntdll!RtlFindActivationContextSectionGuid
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindActivationContextSectionGuid(FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL)), 0xC0150001ULL, false, 0x0U, "RtlFindActivationContextSectionGuid[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindActivationContextSectionGuid(FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "RtlFindActivationContextSectionGuid[invalid_handle_scratch]");
    // ntdll!RtlFindActivationContextSectionString
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindActivationContextSectionString(FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlFindActivationContextSectionString[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindActivationContextSectionString(FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "RtlFindActivationContextSectionString[invalid_handle_scratch]");
    // ntdll!RtlFindClearBitsAndSet
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindClearBitsAndSet(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "RtlFindClearBitsAndSet[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindClearBitsAndSet(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "RtlFindClearBitsAndSet[alt_flags_invalid]");
    // ntdll!RtlFindClearBitsEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindClearBitsEx(bank.Scratch<void*>(0U), FromBits<ULongPtr>(256ULL), FromBits<ULongPtr>(256ULL)), 0xFFFFFFFFULL, false, 0x0U, "RtlFindClearBitsEx[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindClearBitsEx(bank.Scratch<void*>(0U), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "RtlFindClearBitsEx[invalid_handle_scratch]");
    // ntdll!RtlFindClearRuns
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindClearRuns(bank.Scratch<void*>(0U), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x0ULL, false, 0x0U, "RtlFindClearRuns[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindClearRuns(bank.Scratch<void*>(0U), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "RtlFindClearRuns[alt_flags_invalid]");
    // ntdll!RtlFindExportedRoutineByName
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindExportedRoutineByName(FromBits<void*>(0ULL), bank.SampleAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "RtlFindExportedRoutineByName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindExportedRoutineByName(bank.Scratch<void*>(0U), bank.EmptyAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "RtlFindExportedRoutineByName[invalid_handle_scratch]");
    // ntdll!RtlFindLastBackwardRunClear
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindLastBackwardRunClear(bank.Scratch<void*>(0U), FromBits<ULongPtr>(1ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "RtlFindLastBackwardRunClear[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindLastBackwardRunClear(bank.Scratch<void*>(0U), FromBits<ULongPtr>(0x7FFFFFFFULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "RtlFindLastBackwardRunClear[alt_flags_invalid]");
    // ntdll!RtlFindLeastSignificantBit
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindLeastSignificantBit(FromBits<std::uint64_t>(1ULL)), 0x0ULL, false, 0x0U, "RtlFindLeastSignificantBit[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindLeastSignificantBit(FromBits<std::uint64_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "RtlFindLeastSignificantBit[alt_flags_invalid]");
    // ntdll!RtlFindMessage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindMessage(bank.Scratch<void*>(0U), FromBits<ULongPtr>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U)), 0xC0000089ULL, false, 0x0U, "RtlFindMessage[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindMessage(bank.Scratch<void*>(0U), FromBits<ULongPtr>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0xC0000089ULL, false, 0x0U, "RtlFindMessage[invalid_handle_scratch]");
    // ntdll!RtlFindMostSignificantBit
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindMostSignificantBit(FromBits<std::uint64_t>(1ULL)), 0x0ULL, false, 0x0U, "RtlFindMostSignificantBit[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindMostSignificantBit(FromBits<std::uint64_t>(0x7FFFFFFFULL)), 0x1EULL, false, 0x0U, "RtlFindMostSignificantBit[alt_flags_invalid]");
    // ntdll!RtlFindNextForwardRunClear
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindNextForwardRunClear(bank.Scratch<void*>(0U), FromBits<ULongPtr>(1ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "RtlFindNextForwardRunClear[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFindNextForwardRunClear(bank.Scratch<void*>(0U), FromBits<ULongPtr>(0x7FFFFFFFULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "RtlFindNextForwardRunClear[alt_flags_invalid]");
    // ntdll!RtlFlsAllocEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFlsAllocEx(FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlFlsAllocEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFlsAllocEx(FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlFlsAllocEx[null_ptr_flag1]");
    // ntdll!RtlFlsGetValue
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFlsGetValue(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0xC000000DULL, false, 0x0U, "RtlFlsGetValue[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFlsGetValue(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlFlsGetValue[null_zero]");
    // ntdll!RtlFlushNonVolatileMemory
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFlushNonVolatileMemory(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlFlushNonVolatileMemory[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFlushNonVolatileMemory(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlFlushNonVolatileMemory[null_ptr_flag1]");
    // ntdll!RtlFlushNonVolatileMemoryRanges
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFlushNonVolatileMemoryRanges(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlFlushNonVolatileMemoryRanges[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlFlushNonVolatileMemoryRanges(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlFlushNonVolatileMemoryRanges[null_ptr_flag1]");
    // ntdll!RtlGetAce
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetAce(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "RtlGetAce[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetAce(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0x7FFFFFFFULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "RtlGetAce[alt_flags_invalid]");
    // ntdll!RtlGetAcesBufferSize
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetAcesBufferSize(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "RtlGetAcesBufferSize[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetAcesBufferSize(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlGetAcesBufferSize[null_zero]");
    // ntdll!RtlGetAppContainerNamedObjectPath
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetAppContainerNamedObjectPath(InvalidHandle<NtHandle>(), bank.Scratch<void*>(1U), bank.NonexistUstr<UnicodeString*>(), bank.NonexistUstr<UnicodeString*>()), 0xC0000030ULL, false, 0x0U, "RtlGetAppContainerNamedObjectPath[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetAppContainerNamedObjectPath(FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<UnicodeString*>(0ULL), FromBits<UnicodeString*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlGetAppContainerNamedObjectPath[null_zero]");
}

TEST(Func_Cap3_NtDll, Group_06)
{
    RaiiBank bank;
    // ntdll!RtlGetDaclSecurityDescriptor
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetDaclSecurityDescriptor(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0xC0000058ULL, false, 0x0U, "RtlGetDaclSecurityDescriptor[invalid_handle_scratch]");
    // ntdll!RtlGetEnabledExtendedFeatures
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetEnabledExtendedFeatures(FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x0U, "RtlGetEnabledExtendedFeatures[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetEnabledExtendedFeatures(FromBits<std::uint64_t>(1ULL)), 0x1ULL, false, 0x0U, "RtlGetEnabledExtendedFeatures[null_ptr_flag1]");
    // ntdll!RtlGetExtendedContextLength2
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetExtendedContextLength2(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 256ULL), FromBits<std::uint64_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlGetExtendedContextLength2[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetExtendedContextLength2(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<std::uint64_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlGetExtendedContextLength2[invalid_handle_scratch]");
    // ntdll!RtlGetFeatureToggleConfiguration
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetFeatureToggleConfiguration(FromBits<std::uint32_t>(1ULL), FromBits<std::uint64_t>(1ULL), bank.Scratch<void*>(2U)), 0x1ULL, false, 0x0U, "RtlGetFeatureToggleConfiguration[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetFeatureToggleConfiguration(FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "RtlGetFeatureToggleConfiguration[invalid_handle_scratch]");
    // ntdll!RtlGetFileMUIPath
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetFileMUIPath(bank.SampleWideBuf<const wchar_t*>(), bank.SampleWideBuf<const wchar_t*>(), bank.SampleWideBuf<const wchar_t*>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlGetFileMUIPath[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetFileMUIPath(bank.EmptyWideBuf<const wchar_t*>(), bank.EmptyWideBuf<const wchar_t*>(), bank.EmptyWideBuf<const wchar_t*>(), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0xC000000DULL, false, 0x0U, "RtlGetFileMUIPath[invalid_handle_scratch]");
    // ntdll!RtlGetGroupSecurityDescriptor
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetGroupSecurityDescriptor(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xC0000058ULL, false, 0x0U, "RtlGetGroupSecurityDescriptor[invalid_handle_scratch]");
    // ntdll!RtlGetLastNtStatus
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetLastNtStatus(), 0x0ULL, false, 0x0U, "RtlGetLastNtStatus[zero_arg_idempotent]");
    // ntdll!RtlGetLastWin32Error
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetLastWin32Error(), 0xBADF00DULL, false, 0x0U, "RtlGetLastWin32Error[zero_arg_idempotent]");
    // ntdll!RtlGetLocaleFileMappingAddress
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetLocaleFileMappingAddress(FromBits<void**>(0ULL), FromBits<LocaleId*>(0ULL), FromBits<LARGE_INTEGER*>(0ULL)), 0xC00000EFULL, false, 0x0U, "RtlGetLocaleFileMappingAddress[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetLocaleFileMappingAddress(FromBits<void**>(0ULL), bank.Scratch<LocaleId*>(1U), bank.Scratch<LARGE_INTEGER*>(2U)), 0xC00000EFULL, false, 0x0U, "RtlGetLocaleFileMappingAddress[null_first_out_scratch]");
    // ntdll!RtlGetNativeSystemInformation
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetNativeSystemInformation(FromBits<SystemInformationClass>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x80000002ULL, false, 0x0U, "RtlGetNativeSystemInformation[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetNativeSystemInformation(FromBits<SystemInformationClass>(0x7FFFFFFFULL), FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0x80000002ULL, false, 0x0U, "RtlGetNativeSystemInformation[alt_flags_invalid]");
    // ntdll!RtlGetOwnerSecurityDescriptor
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetOwnerSecurityDescriptor(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xC0000058ULL, false, 0x0U, "RtlGetOwnerSecurityDescriptor[invalid_handle_scratch]");
    // ntdll!RtlGetPersistedStateLocation
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetPersistedStateLocation(bank.SampleWideBuf<const wchar_t*>(), bank.SampleWideBuf<const wchar_t*>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC0000034ULL, false, 0x0U, "RtlGetPersistedStateLocation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetPersistedStateLocation(bank.EmptyWideBuf<const wchar_t*>(), bank.EmptyWideBuf<const wchar_t*>(), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x0U, "RtlGetPersistedStateLocation[invalid_handle_scratch]");
    // ntdll!RtlGetProcessPreferredUILanguages
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetProcessPreferredUILanguages(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "RtlGetProcessPreferredUILanguages[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetProcessPreferredUILanguages(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U)), 0xC0000023ULL, false, 0x0U, "RtlGetProcessPreferredUILanguages[invalid_handle_scratch]");
    // ntdll!RtlGetSessionProperties
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetSessionProperties(FromBits<ULongPtr>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "RtlGetSessionProperties[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetSessionProperties(FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "RtlGetSessionProperties[invalid_handle_scratch]");
    // ntdll!RtlGetSystemGlobalData
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetSystemGlobalData(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(256ULL)), 0xC000000DULL, false, 0x0U, "RtlGetSystemGlobalData[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetSystemGlobalData(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlGetSystemGlobalData[invalid_handle_scratch]");
    // ntdll!RtlGetSystemPreferredUILanguages
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetSystemPreferredUILanguages(FromBits<std::uint32_t>(1ULL), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U)), 0xC0000034ULL, false, 0x0U, "RtlGetSystemPreferredUILanguages[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetSystemPreferredUILanguages(FromBits<std::uint32_t>(0x7FFFFFFFULL), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U)), 0xC0000034ULL, false, 0x0U, "RtlGetSystemPreferredUILanguages[alt_flags_invalid]");
    // ntdll!RtlGetThreadLangIdByIndex
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetThreadLangIdByIndex(FromBits<ULongPtr>(1ULL), FromBits<NtBoolean>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "RtlGetThreadLangIdByIndex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetThreadLangIdByIndex(FromBits<ULongPtr>(0ULL), FromBits<NtBoolean>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0xC0000225ULL, false, 0x0U, "RtlGetThreadLangIdByIndex[invalid_handle_scratch]");
    // ntdll!RtlGetThreadPreferredUILanguages
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetThreadPreferredUILanguages(bank.SampleWideBuf<const wchar_t*>(), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlGetThreadPreferredUILanguages[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetThreadPreferredUILanguages(bank.EmptyWideBuf<const wchar_t*>(), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "RtlGetThreadPreferredUILanguages[invalid_handle_scratch]");
    // ntdll!RtlGetThreadWorkOnBehalfTicket
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetThreadWorkOnBehalfTicket(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "RtlGetThreadWorkOnBehalfTicket[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetThreadWorkOnBehalfTicket(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0xC00000F0ULL, false, 0x0U, "RtlGetThreadWorkOnBehalfTicket[alt_flags_invalid]");
    // ntdll!RtlGetTokenNamedObjectPath
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetTokenNamedObjectPath(InvalidHandle<NtHandle>(), bank.SampleUstr<UnicodeString*>(), bank.SampleUstr<UnicodeString*>()), 0x0ULL, false, 0x0U, "RtlGetTokenNamedObjectPath[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetTokenNamedObjectPath(InvalidHandle<NtHandle>(), bank.NonexistUstr<UnicodeString*>(), bank.NonexistUstr<UnicodeString*>()), 0x0ULL, false, 0x0U, "RtlGetTokenNamedObjectPath[invalid_handle_scratch]");
    // ntdll!RtlGetUILanguageInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetUILanguageInfo(FromBits<std::uint32_t>(1ULL), bank.Scratch<wchar_t*>(1U), bank.Scratch<wchar_t*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "RtlGetUILanguageInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetUILanguageInfo(FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(1U), bank.Scratch<wchar_t*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "RtlGetUILanguageInfo[invalid_handle_scratch]");
    // ntdll!RtlGetUserPreferredUILanguages
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetUserPreferredUILanguages(FromBits<std::uint32_t>(1ULL), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U)), 0xC0000034ULL, false, 0x0U, "RtlGetUserPreferredUILanguages[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetUserPreferredUILanguages(FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U)), 0xC0000034ULL, false, 0x0U, "RtlGetUserPreferredUILanguages[invalid_handle_scratch]");
    // ntdll!RtlGetVersion
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlGetVersion(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "RtlGetVersion[invalid_handle_scratch]");
    // ntdll!RtlIncrementCorrelationVector
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIncrementCorrelationVector(bank.SizedStruct<const void*>(0U, 256U)), 0xC000000DULL, false, 0x0U, "RtlIncrementCorrelationVector[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIncrementCorrelationVector(bank.Scratch<const void*>(0U)), 0xC000000DULL, false, 0x0U, "RtlIncrementCorrelationVector[invalid_handle_scratch]");
    // ntdll!RtlInitBarrier
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlInitBarrier(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlInitBarrier[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlInitBarrier(FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlInitBarrier[null_ptr_flag1]");
}

TEST(Func_Cap3_NtDll, Group_07)
{
    RaiiBank bank;
    // ntdll!RtlInitNlsTables
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlInitNlsTables(FromBits<std::uint16_t*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "RtlInitNlsTables[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlInitNlsTables(FromBits<std::uint16_t*>(0ULL), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<std::uint16_t*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "RtlInitNlsTables[null_first_out_scratch]");
    // ntdll!RtlInitializeAtomPackage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlInitializeAtomPackage(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "RtlInitializeAtomPackage[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlInitializeAtomPackage(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "RtlInitializeAtomPackage[null_ptr_flag1]");
    // ntdll!RtlInitializeCriticalSectionEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlInitializeCriticalSectionEx(FromBits<RtlCriticalSection*>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0xC00000F1ULL, false, 0x0U, "RtlInitializeCriticalSectionEx[null_ptr_invalid_flag]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlInitializeCriticalSectionEx(FromBits<RtlCriticalSection*>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0xC00000F1ULL, false, 0x0U, "RtlInitializeCriticalSectionEx[null_ptr_neg42]");
    // ntdll!RtlInitializeExtendedContext2
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlInitializeExtendedContext2(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint64_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlInitializeExtendedContext2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlInitializeExtendedContext2(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint64_t>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlInitializeExtendedContext2[null_ptr_flag1]");
    // ntdll!RtlInitializeNtUserPfn
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlInitializeNtUserPfn(FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlInitializeNtUserPfn[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlInitializeNtUserPfn(FromBits<const void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlInitializeNtUserPfn[null_ptr_flag1]");
    // ntdll!RtlIoEncodeMemIoResource
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIoEncodeMemIoResource(bank.Scratch<void*>(0U), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(256ULL), FromBits<ULongPtr>(256ULL), FromBits<ULongPtr>(256ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlIoEncodeMemIoResource[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIoEncodeMemIoResource(bank.Scratch<void*>(0U), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlIoEncodeMemIoResource[invalid_handle_scratch]");
    // ntdll!RtlIpv4AddressToStringExW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIpv4AddressToStringExW(FromBits<const void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlIpv4AddressToStringExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIpv4AddressToStringExW(FromBits<const void*>(0ULL), bank.Scratch<wchar_t*>(1U), bank.Scratch<wchar_t*>(2U), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "RtlIpv4AddressToStringExW[null_first_out_scratch]");
    // ntdll!RtlIpv6AddressToStringExW
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIpv6AddressToStringExW(FromBits<const void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<const void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlIpv6AddressToStringExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIpv6AddressToStringExW(FromBits<const void*>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<const void*>(0ULL), bank.Scratch<wchar_t*>(3U), bank.Scratch<void*>(4U)), 0xC000000DULL, false, 0x0U, "RtlIpv6AddressToStringExW[null_first_out_scratch]");
    // ntdll!RtlIsCloudFilesPlaceholder
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIsCloudFilesPlaceholder(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0x7FF7C28F6700ULL, false, 0x0U, "RtlIsCloudFilesPlaceholder[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIsCloudFilesPlaceholder(FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x7FF7C28F6700ULL, false, 0x0U, "RtlIsCloudFilesPlaceholder[alt_flags_invalid]");
    // ntdll!RtlIsEcCode
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIsEcCode(FromBits<std::uint64_t>(1ULL)), 0x7FF7C28F6700ULL, false, 0x0U, "RtlIsEcCode[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIsEcCode(FromBits<std::uint64_t>(0x7FFFFFFFULL)), 0x7FF7C28F6700ULL, false, 0x0U, "RtlIsEcCode[alt_flags_invalid]");
    // ntdll!RtlIsFeatureEnabledForEnterprise
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIsFeatureEnabledForEnterprise(FromBits<ULongPtr>(0ULL)), 0xC0000001ULL, false, 0x0U, "RtlIsFeatureEnabledForEnterprise[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIsFeatureEnabledForEnterprise(FromBits<ULongPtr>(1ULL)), 0xC0000001ULL, false, 0x0U, "RtlIsFeatureEnabledForEnterprise[null_ptr_flag1]");
    // ntdll!RtlIsNonEmptyDirectoryReparsePointAllowed
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIsNonEmptyDirectoryReparsePointAllowed(FromBits<ULongPtr>(1ULL)), 0x7FF7C28F6700ULL, false, 0x0U, "RtlIsNonEmptyDirectoryReparsePointAllowed[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIsNonEmptyDirectoryReparsePointAllowed(FromBits<ULongPtr>(0x7FFFFFFFULL)), 0x7FF7C28F6701ULL, false, 0x0U, "RtlIsNonEmptyDirectoryReparsePointAllowed[alt_flags_invalid]");
    // ntdll!RtlIsPartialPlaceholder
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIsPartialPlaceholder(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x7FF7C28F6700ULL, false, 0x0U, "RtlIsPartialPlaceholder[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIsPartialPlaceholder(FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0x7FF7C28F6701ULL, false, 0x0U, "RtlIsPartialPlaceholder[alt_flags_invalid]");
    // ntdll!RtlIsPartialPlaceholderFileInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIsPartialPlaceholderFileInfo(bank.SizedStruct<const std::uint32_t*>(0U, 256U), FromBits<ULongPtr>(256ULL), bank.Scratch<void*>(2U)), 0xC0000003ULL, false, 0x0U, "RtlIsPartialPlaceholderFileInfo[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIsPartialPlaceholderFileInfo(bank.Scratch<const std::uint32_t*>(0U), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(2U)), 0xC00000BBULL, false, 0x0U, "RtlIsPartialPlaceholderFileInfo[invalid_handle_scratch]");
    // ntdll!RtlIsUntrustedObject
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIsUntrustedObject(InvalidHandle<NtHandle>(), FromBits<ULongPtr>(1ULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "RtlIsUntrustedObject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlIsUntrustedObject(InvalidHandle<NtHandle>(), FromBits<ULongPtr>(0x7FFFFFFFULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "RtlIsUntrustedObject[alt_flags_invalid]");
    // ntdll!RtlLengthSecurityDescriptor
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlLengthSecurityDescriptor(bank.Scratch<void*>(0U)), 0x28ULL, false, 0x0U, "RtlLengthSecurityDescriptor[invalid_handle_scratch]");
    // ntdll!RtlLoadString
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlLoadString(FromBits<NtHandle*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlLoadString[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlLoadString(FromBits<NtHandle*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlLoadString[null_ptr_flag1]");
    // ntdll!RtlLockModuleSection
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlLockModuleSection(FromBits<ULongPtr>(0ULL)), 0xC0000225ULL, false, 0x0U, "RtlLockModuleSection[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlLockModuleSection(FromBits<ULongPtr>(1ULL)), 0xC0000225ULL, false, 0x0U, "RtlLockModuleSection[null_ptr_flag1]");
    // ntdll!RtlLookupAtomInAtomTable
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlLookupAtomInAtomTable(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U)), 0xC000000DULL, false, 0x0U, "RtlLookupAtomInAtomTable[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlLookupAtomInAtomTable(FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlLookupAtomInAtomTable[null_zero]");
    // ntdll!RtlLookupFunctionEntry
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlLookupFunctionEntry(FromBits<std::uint64_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "RtlLookupFunctionEntry[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlLookupFunctionEntry(FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "RtlLookupFunctionEntry[invalid_handle_scratch]");
    // ntdll!RtlMakeSelfRelativeSD
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlMakeSelfRelativeSD(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.OutLen<void*>(2U, 0ULL)), 0xC0000023ULL, false, 0x0U, "RtlMakeSelfRelativeSD[invalid_handle_scratch]");
    // ntdll!RtlNormalizeString
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlNormalizeString(FromBits<std::uint32_t>(0ULL), bank.SampleWideBuf<const wchar_t*>(), FromBits<std::int32_t>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::int32_t*>(4U, 0ULL)), 0xC000000DULL, false, 0x0U, "RtlNormalizeString[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlNormalizeString(FromBits<std::uint32_t>(0ULL), bank.EmptyWideBuf<const wchar_t*>(), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::int32_t*>(4U, 0ULL)), 0xC000000DULL, false, 0x0U, "RtlNormalizeString[invalid_handle_scratch]");
    // ntdll!RtlNtPathNameToDosPathName
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlNtPathNameToDosPathName(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "RtlNtPathNameToDosPathName[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlNtPathNameToDosPathName(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlNtPathNameToDosPathName[null_zero]");
    // ntdll!RtlNtStatusToDosError
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlNtStatusToDosError(FromBits<NtStatus>(1ULL)), 0x2DBULL, false, 0x0U, "RtlNtStatusToDosError[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlNtStatusToDosError(FromBits<NtStatus>(0x7FFFFFFFULL)), 0x7FFFFFFFULL, false, 0x0U, "RtlNtStatusToDosError[alt_flags_invalid]");
    // ntdll!RtlNtStatusToDosErrorNoTeb
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlNtStatusToDosErrorNoTeb(FromBits<NtStatus>(1ULL)), 0x2DBULL, false, 0x0U, "RtlNtStatusToDosErrorNoTeb[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlNtStatusToDosErrorNoTeb(FromBits<NtStatus>(0x7FFFFFFFULL)), 0x7FFFFFFFULL, false, 0x0U, "RtlNtStatusToDosErrorNoTeb[alt_flags_invalid]");
}

TEST(Func_Cap3_NtDll, Group_08)
{
    RaiiBank bank;
    // ntdll!RtlNumberOfClearBitsInRange
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlNumberOfClearBitsInRange(bank.Scratch<void*>(0U), FromBits<NtBoolean>(1ULL), FromBits<NtBoolean>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "RtlNumberOfClearBitsInRange[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlNumberOfClearBitsInRange(bank.Scratch<void*>(0U), FromBits<NtBoolean>(0x7FFFFFFFULL), FromBits<NtBoolean>(0x7FFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "RtlNumberOfClearBitsInRange[alt_flags_invalid]");
    // ntdll!RtlPinAtomInAtomTable
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlPinAtomInAtomTable(bank.Scratch<void*>(0U), FromBits<ULongPtr>(256ULL)), 0xC000000DULL, false, 0x0U, "RtlPinAtomInAtomTable[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlPinAtomInAtomTable(bank.Scratch<void*>(0U), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlPinAtomInAtomTable[invalid_handle_scratch]");
    // ntdll!RtlQueryActivationContextApplicationSettings
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryActivationContextApplicationSettings(FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), bank.SampleWideBuf<const wchar_t*>(), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0xC0150008ULL, false, 0x0U, "RtlQueryActivationContextApplicationSettings[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryActivationContextApplicationSettings(FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), bank.EmptyWideBuf<const wchar_t*>(), bank.Scratch<void*>(4U), bank.Scratch<const void*>(5U), bank.Scratch<void*>(6U)), 0xC0150008ULL, false, 0x0U, "RtlQueryActivationContextApplicationSettings[invalid_handle_scratch]");
    // ntdll!RtlQueryAllFeatureConfigurations
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryAllFeatureConfigurations(FromBits<ULongPtr>(0x7FFFFFFFULL), bank.Scratch<void*>(1U), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0xC000000DULL, false, 0x0U, "RtlQueryAllFeatureConfigurations[alt_flags_invalid]");
    // ntdll!RtlQueryAllInternalFeatureConfigurations
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryAllInternalFeatureConfigurations(FromBits<ULongPtr>(0x7FFFFFFFULL), bank.Scratch<void*>(1U), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0x7FFFFFFFULL)), 0xC000000DULL, false, 0x0U, "RtlQueryAllInternalFeatureConfigurations[alt_flags_invalid]");
    // ntdll!RtlQueryAtomInAtomTable
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryAtomInAtomTable(bank.Scratch<void*>(0U), FromBits<ULongPtr>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0xC000000DULL, false, 0x0U, "RtlQueryAtomInAtomTable[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryAtomInAtomTable(bank.Scratch<void*>(0U), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0xC000000DULL, false, 0x0U, "RtlQueryAtomInAtomTable[invalid_handle_scratch]");
    // ntdll!RtlQueryFeatureConfiguration
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryFeatureConfiguration(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint64_t*>(2U), bank.Scratch<void*>(3U)), 0xC0000225ULL, false, 0x0U, "RtlQueryFeatureConfiguration[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryFeatureConfiguration(FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<std::uint32_t>(0x7FFFFFFFULL), bank.Scratch<std::uint64_t*>(2U), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "RtlQueryFeatureConfiguration[alt_flags_invalid]");
    // ntdll!RtlQueryInformationActivationContext
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryInformationActivationContext(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0xC00000EFULL, false, 0x0U, "RtlQueryInformationActivationContext[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryInformationActivationContext(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0xC00000EFULL, false, 0x0U, "RtlQueryInformationActivationContext[invalid_handle_scratch]");
    // ntdll!RtlQueryInformationActiveActivationContext
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryInformationActiveActivationContext(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "RtlQueryInformationActiveActivationContext[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryInformationActiveActivationContext(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "RtlQueryInformationActiveActivationContext[null_zero]");
    // ntdll!RtlQueryInterfaceMemoryStream
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryInterfaceMemoryStream(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<void**>(0ULL)), 0x80004001ULL, false, 0x0U, "RtlQueryInterfaceMemoryStream[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryInterfaceMemoryStream(bank.Scratch<void*>(0U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(2U)), 0x80004001ULL, false, 0x0U, "RtlQueryInterfaceMemoryStream[invalid_handle_scratch]");
    // ntdll!RtlQueryInternalFeatureConfiguration
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryInternalFeatureConfiguration(FromBits<ULongPtr>(0ULL), InvalidHandle<NtHandle>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlQueryInternalFeatureConfiguration[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryInternalFeatureConfiguration(FromBits<ULongPtr>(1ULL), InvalidHandle<NtHandle>(), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "RtlQueryInternalFeatureConfiguration[alt_flags_1]");
    // ntdll!RtlQueryModuleInformation
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryModuleInformation(FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), bank.OutLen<const void*>(2U, 0ULL)), 0xC00000F0ULL, false, 0x0U, "RtlQueryModuleInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryModuleInformation(bank.Scratch<void*>(0U), FromBits<ULongPtr>(0ULL), bank.OutLen<const void*>(2U, 0ULL)), 0xC00000F0ULL, false, 0x0U, "RtlQueryModuleInformation[invalid_handle_scratch]");
    // ntdll!RtlQueryPerformanceCounter
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryPerformanceCounter(bank.OutLen<LARGE_INTEGER*>(0U, 256ULL)), 0x1ULL, false, 0x0U, "RtlQueryPerformanceCounter[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryPerformanceCounter(bank.OutLen<LARGE_INTEGER*>(0U, 0ULL)), 0x1ULL, false, 0x0U, "RtlQueryPerformanceCounter[invalid_handle_scratch]");
    // ntdll!RtlQueryPerformanceFrequency
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryPerformanceFrequency(bank.Scratch<LARGE_INTEGER*>(0U)), 0x1ULL, false, 0x0U, "RtlQueryPerformanceFrequency[invalid_handle_scratch]");
    // ntdll!RtlQueryPropertyStore
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryPropertyStore(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void*>(1U)), 0xC0000225ULL, false, 0x0U, "RtlQueryPropertyStore[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryPropertyStore(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U)), 0xC0000225ULL, false, 0x0U, "RtlQueryPropertyStore[invalid_handle_scratch]");
    // ntdll!RtlQueryProtectedPolicy
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryProtectedPolicy(InvalidGuidPtr<const GUID*>(), FromBits<ULongPtr*>(0ULL)), 0xC0000225ULL, false, 0x0U, "RtlQueryProtectedPolicy[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryProtectedPolicy(InvalidGuidPtr<const GUID*>(), bank.Scratch<ULongPtr*>(1U)), 0xC0000225ULL, false, 0x0U, "RtlQueryProtectedPolicy[invalid_handle_scratch]");
    // ntdll!RtlQueryRegistryValues
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryRegistryValues(FromBits<std::uint32_t>(0ULL), bank.SampleWideBuf<const wchar_t*>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000003BULL, false, 0x0U, "RtlQueryRegistryValues[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryRegistryValues(FromBits<std::uint32_t>(0ULL), bank.EmptyWideBuf<const wchar_t*>(), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0xC000003BULL, false, 0x0U, "RtlQueryRegistryValues[invalid_handle_scratch]");
    // ntdll!RtlQueryRegistryValuesEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryRegistryValuesEx(InvalidHandle<NtHandle>(), bank.SampleWideBuf<const wchar_t*>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "RtlQueryRegistryValuesEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryRegistryValuesEx(InvalidHandle<NtHandle>(), bank.EmptyWideBuf<const wchar_t*>(), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "RtlQueryRegistryValuesEx[invalid_handle_scratch]");
    // ntdll!RtlQueryResourcePolicy
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryResourcePolicy(FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(1ULL), bank.Scratch<void*>(2U), FromBits<ULongPtr>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlQueryResourcePolicy[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryResourcePolicy(FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(2U), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlQueryResourcePolicy[invalid_handle_scratch]");
    // ntdll!RtlQueryThreadProfiling
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryThreadProfiling(InvalidHandle<NtHandle>(), FromBits<NtBoolean*>(0ULL)), 0x0ULL, false, 0x0U, "RtlQueryThreadProfiling[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryThreadProfiling(InvalidHandle<NtHandle>(), bank.Scratch<NtBoolean*>(1U)), 0x0ULL, false, 0x0U, "RtlQueryThreadProfiling[invalid_handle_scratch]");
    // ntdll!RtlQueryValidationRunlevel
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryValidationRunlevel(bank.SampleUstr<UnicodeString*>()), 0x0ULL, false, 0x0U, "RtlQueryValidationRunlevel[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlQueryValidationRunlevel(bank.NonexistUstr<UnicodeString*>()), 0x0ULL, false, 0x0U, "RtlQueryValidationRunlevel[invalid_handle_scratch]");
    // ntdll!RtlReportExceptionEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlReportExceptionEx(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL)), 0xC00000EFULL, false, 0x0U, "RtlReportExceptionEx[null_zero]");
    // ntdll!RtlReportSilentProcessExit
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlReportSilentProcessExit(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlReportSilentProcessExit[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlReportSilentProcessExit(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlReportSilentProcessExit[null_ptr_flag1]");
    // ntdll!RtlSelfRelativeToAbsoluteSD2
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlSelfRelativeToAbsoluteSD2(FromBits<SizeT>(256ULL), bank.Scratch<void*>(1U)), 0xC000000DULL, false, 0x0U, "RtlSelfRelativeToAbsoluteSD2[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlSelfRelativeToAbsoluteSD2(FromBits<SizeT>(0ULL), bank.Scratch<void*>(1U)), 0xC00000EFULL, false, 0x0U, "RtlSelfRelativeToAbsoluteSD2[invalid_handle_scratch]");
    // ntdll!RtlSidDominates
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlSidDominates(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "RtlSidDominates[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlSidDominates(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "RtlSidDominates[invalid_handle_scratch]");
}

TEST(Func_Cap3_NtDll, Group_09)
{
    RaiiBank bank;
    // ntdll!RtlSidDominatesForTrust
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlSidDominatesForTrust(bank.OutLen<const std::uint8_t*>(0U, 256ULL), bank.OutLen<const std::uint8_t*>(1U, 256ULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "RtlSidDominatesForTrust[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlSidDominatesForTrust(bank.OutLen<const std::uint8_t*>(0U, 0ULL), bank.OutLen<const std::uint8_t*>(1U, 0ULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "RtlSidDominatesForTrust[invalid_handle_scratch]");
    // ntdll!RtlSidHashInitialize
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlSidHashInitialize(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlSidHashInitialize[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlSidHashInitialize(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlSidHashInitialize[null_ptr_flag1]");
    // ntdll!RtlSidHashLookup
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlSidHashLookup(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U)), 0x0ULL, false, 0x0U, "RtlSidHashLookup[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlSidHashLookup(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x0U, "RtlSidHashLookup[invalid_handle_scratch]");
    // ntdll!RtlStringFromGUIDEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlStringFromGUIDEx(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<NtBoolean>(1ULL)), 0x0ULL, false, 0x0U, "RtlStringFromGUIDEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlStringFromGUIDEx(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<NtBoolean>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "RtlStringFromGUIDEx[alt_flags_invalid]");
    // ntdll!RtlSwitchedVVI
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlSwitchedVVI(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlSwitchedVVI[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlSwitchedVVI(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlSwitchedVVI[null_zero]");
    // ntdll!RtlUTF8ToUnicodeN
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlUTF8ToUnicodeN(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC00000F2ULL, false, 0x0U, "RtlUTF8ToUnicodeN[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlUTF8ToUnicodeN(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<const void*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "RtlUTF8ToUnicodeN[invalid_handle_scratch]");
    // ntdll!RtlUnicodeToCustomCPN
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlUnicodeToCustomCPN(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(3U), bank.SizedStruct<const std::uint32_t*>(4U, 256U), FromBits<ULongPtr>(256ULL)), 0x80000005ULL, false, 0x0U, "RtlUnicodeToCustomCPN[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlUnicodeToCustomCPN(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<const std::uint32_t*>(4U), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "RtlUnicodeToCustomCPN[invalid_handle_scratch]");
    // ntdll!RtlUnicodeToUTF8N
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlUnicodeToUTF8N(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.SampleWideBuf<const wchar_t*>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "RtlUnicodeToUTF8N[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlUnicodeToUTF8N(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.EmptyWideBuf<const wchar_t*>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "RtlUnicodeToUTF8N[invalid_handle_scratch]");
    // ntdll!RtlUpcaseUnicodeChar
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlUpcaseUnicodeChar(FromBits<wchar_t>(1ULL)), 0x1ULL, false, 0x0U, "RtlUpcaseUnicodeChar[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlUpcaseUnicodeChar(FromBits<wchar_t>(0x7FFFFFFFULL)), 0xFFFFULL, false, 0x0U, "RtlUpcaseUnicodeChar[alt_flags_invalid]");
    // ntdll!RtlUpcaseUnicodeToCustomCPN
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlUpcaseUnicodeToCustomCPN(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(3U), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "RtlUpcaseUnicodeToCustomCPN[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlUpcaseUnicodeToCustomCPN(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(3U), FromBits<ULongPtr>(0x7FFFFFFFULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "RtlUpcaseUnicodeToCustomCPN[alt_flags_invalid]");
    // ntdll!RtlValidateHeap
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlValidateHeap(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U)), 0x0ULL, false, 0x0U, "RtlValidateHeap[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlValidateHeap(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(2U)), 0x0ULL, false, 0x0U, "RtlValidateHeap[alt_flags_1]");
    // ntdll!RtlVerifyVersionInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlVerifyVersionInfo(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint64_t>(1ULL)), 0x0ULL, false, 0x0U, "RtlVerifyVersionInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlVerifyVersionInfo(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlVerifyVersionInfo[invalid_handle_scratch]");
    // ntdll!RtlVirtualUnwind2
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlVirtualUnwind2(FromBits<std::uint32_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<void*>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<NtBoolean*>(5U), FromBits<void**>(0ULL), bank.Scratch<std::uint64_t*>(7U), bank.Scratch<void*>(8U), bank.Scratch<std::uint64_t*>(9U), bank.Scratch<std::uint64_t*>(10U), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlVirtualUnwind2[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlVirtualUnwind2(FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<std::uint64_t>(0x7FFFFFFFULL), FromBits<std::uint64_t>(0x7FFFFFFFULL), FromBits<void*>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<NtBoolean*>(5U), FromBits<void**>(0ULL), bank.Scratch<std::uint64_t*>(7U), bank.Scratch<void*>(8U), bank.Scratch<std::uint64_t*>(9U), bank.Scratch<std::uint64_t*>(10U), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0xC000000DULL, false, 0x0U, "RtlVirtualUnwind2[alt_flags_invalid]");
    // ntdll!RtlWaitOnAddress
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlWaitOnAddress(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<LARGE_INTEGER*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlWaitOnAddress[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlWaitOnAddress(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0x7FFFFFFFULL), FromBits<LARGE_INTEGER*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlWaitOnAddress[null_ptr_invalid_flag]");
    // ntdll!RtlWow64CallFunction64
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlWow64CallFunction64(FromBits<std::uint32_t>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(256ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(256ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC0000002ULL, false, 0x0U, "RtlWow64CallFunction64[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlWow64CallFunction64(FromBits<std::uint32_t>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0xC0000002ULL, false, 0x0U, "RtlWow64CallFunction64[alt_flags_1]");
    // ntdll!RtlWow64GetCpuAreaInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlWow64GetCpuAreaInfo(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "RtlWow64GetCpuAreaInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlWow64GetCpuAreaInfo(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0x7FFFFFFFULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "RtlWow64GetCpuAreaInfo[alt_flags_invalid]");
    // ntdll!RtlWow64GetThreadSelectorEntry
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlWow64GetThreadSelectorEntry(InvalidHandle<NtHandle>(), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL)), 0xC0000004ULL, false, 0x0U, "RtlWow64GetThreadSelectorEntry[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlWow64GetThreadSelectorEntry(InvalidHandle<NtHandle>(), bank.Scratch<void*>(1U), FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(3U)), 0xC0000004ULL, false, 0x0U, "RtlWow64GetThreadSelectorEntry[invalid_handle_scratch]");
    // ntdll!RtlWriteNonVolatileMemory
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlWriteNonVolatileMemory(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlWriteNonVolatileMemory[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlWriteNonVolatileMemory(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlWriteNonVolatileMemory[null_ptr_flag1]");
    // ntdll!RtlZombifyActivationContext
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlZombifyActivationContext(FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlZombifyActivationContext[null_zero]");
    // ntdll!RtlpApplyLengthFunction
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpApplyLengthFunction(FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), bank.Scratch<std::uint16_t*>(2U), FromBits<ULongPtr>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlpApplyLengthFunction[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpApplyLengthFunction(FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), bank.Scratch<std::uint16_t*>(2U), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpApplyLengthFunction[invalid_handle_scratch]");
    // ntdll!RtlpConvertAbsoluteToRelativeSecurityAttribute
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpConvertAbsoluteToRelativeSecurityAttribute(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0xC000000DULL, false, 0x0U, "RtlpConvertAbsoluteToRelativeSecurityAttribute[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpConvertAbsoluteToRelativeSecurityAttribute(FromBits<std::uint16_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpConvertAbsoluteToRelativeSecurityAttribute[null_zero]");
    // ntdll!RtlpConvertCultureNamesToLCIDs
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpConvertCultureNamesToLCIDs(FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpConvertCultureNamesToLCIDs[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpConvertCultureNamesToLCIDs(FromBits<wchar_t*>(1ULL), FromBits<wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpConvertCultureNamesToLCIDs[arg0_one]");
    // ntdll!RtlpConvertLCIDsToCultureNames
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpConvertLCIDsToCultureNames(FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpConvertLCIDsToCultureNames[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpConvertLCIDsToCultureNames(FromBits<wchar_t*>(1ULL), FromBits<wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpConvertLCIDsToCultureNames[arg0_one]");
    // ntdll!RtlpConvertRelativeToAbsoluteSecurityAttribute
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpConvertRelativeToAbsoluteSecurityAttribute(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpConvertRelativeToAbsoluteSecurityAttribute[null_zero]");
    // ntdll!RtlpEnsureBufferSize
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpEnsureBufferSize(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpEnsureBufferSize[null_zero]");
}

TEST(Func_Cap3_NtDll, Group_10)
{
    RaiiBank bank;
    // ntdll!RtlpGetLCIDFromLangInfoNode
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpGetLCIDFromLangInfoNode(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpGetLCIDFromLangInfoNode[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpGetLCIDFromLangInfoNode(FromBits<void*>(0x7FFFFFFFULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpGetLCIDFromLangInfoNode[arg0_max]");
    // ntdll!RtlpGetNameFromLangInfoNode
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpGetNameFromLangInfoNode(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xC00000E5ULL, false, 0x0U, "RtlpGetNameFromLangInfoNode[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpGetNameFromLangInfoNode(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpGetNameFromLangInfoNode[null_zero]");
    // ntdll!RtlpGetSystemDefaultUILanguage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpGetSystemDefaultUILanguage(FromBits<std::uint16_t*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpGetSystemDefaultUILanguage[null_zero]");
    // ntdll!RtlpGetUserOrMachineUILanguage4NLS
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpGetUserOrMachineUILanguage4NLS(InvalidHandle<NtHandle>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xC0000023ULL, false, 0x0U, "RtlpGetUserOrMachineUILanguage4NLS[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpGetUserOrMachineUILanguage4NLS(FromBits<NtHandle>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC0000034ULL, false, 0x0U, "RtlpGetUserOrMachineUILanguage4NLS[arg0_one]");
    // ntdll!RtlpInitializeLangRegistryInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpInitializeLangRegistryInfo(FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpInitializeLangRegistryInfo[null_zero]");
    // ntdll!RtlpIsQualifiedLanguage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpIsQualifiedLanguage(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL)), 0xC0000001ULL, false, 0x0U, "RtlpIsQualifiedLanguage[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpIsQualifiedLanguage(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0xC0000001ULL, false, 0x0U, "RtlpIsQualifiedLanguage[invalid_handle_scratch]");
    // ntdll!RtlpLoadMachineUIByPolicy
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpLoadMachineUIByPolicy(FromBits<SizeT>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpLoadMachineUIByPolicy[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpLoadMachineUIByPolicy(FromBits<SizeT>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpLoadMachineUIByPolicy[null_ptr_flag1]");
    // ntdll!RtlpLoadUserUIByPolicy
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpLoadUserUIByPolicy(FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpLoadUserUIByPolicy[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpLoadUserUIByPolicy(FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpLoadUserUIByPolicy[null_ptr_flag1]");
    // ntdll!RtlpMuiFreeLangRegistryInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpMuiFreeLangRegistryInfo(FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpMuiFreeLangRegistryInfo[null_zero]");
    // ntdll!RtlpMuiRegFreeRegistryInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpMuiRegFreeRegistryInfo(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpMuiRegFreeRegistryInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpMuiRegFreeRegistryInfo(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlpMuiRegFreeRegistryInfo[null_ptr_flag1]");
    // ntdll!RtlpMuiRegLoadRegistryInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpMuiRegLoadRegistryInfo(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpMuiRegLoadRegistryInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpMuiRegLoadRegistryInfo(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "RtlpMuiRegLoadRegistryInfo[null_ptr_flag1]");
    // ntdll!RtlpRefreshCachedUILanguage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpRefreshCachedUILanguage(FromBits<const wchar_t*>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpRefreshCachedUILanguage[null_zero]");
    // ntdll!RtlpSetInstallLanguage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpSetInstallLanguage(FromBits<ULongPtr>(0ULL), FromBits<const wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpSetInstallLanguage[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpSetInstallLanguage(FromBits<ULongPtr>(1ULL), FromBits<const wchar_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "RtlpSetInstallLanguage[null_ptr_flag1]");
    // ntdll!RtlpSetPreferredUILanguages
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeRtlpSetPreferredUILanguages(FromBits<NtHandle>(0ULL), bank.Scratch<NtHandle*>(1U), bank.Scratch<NtHandle*>(2U)), 0xC000000DULL, false, 0x0U, "RtlpSetPreferredUILanguages[null_first_out_scratch]");
    // ntdll!TpCallbackIndependent
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeTpCallbackIndependent(bank.Scratch<void*>(0U)), 0xC000000DULL, false, 0x0U, "TpCallbackIndependent[invalid_handle_scratch]");
    // ntdll!TpCallbackMayRunLong
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeTpCallbackMayRunLong(bank.Scratch<void*>(0U)), 0xC000000DULL, false, 0x0U, "TpCallbackMayRunLong[invalid_handle_scratch]");
    // ntdll!TpDisablePoolCallbackChecks
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeTpDisablePoolCallbackChecks(FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "TpDisablePoolCallbackChecks[null_zero]");
    // ntdll!TpQueryPoolStackInformation
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeTpQueryPoolStackInformation(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "TpQueryPoolStackInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeTpQueryPoolStackInformation(FromBits<void*>(1ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "TpQueryPoolStackInformation[arg0_one]");
    // ntdll!VerSetConditionMask
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeVerSetConditionMask(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x0U, "VerSetConditionMask[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeVerSetConditionMask(FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint8_t>(1ULL)), 0x8000000000000001ULL, false, 0x0U, "VerSetConditionMask[null_ptr_flag1]");
    // ntdll!ZwAcceptConnectPort
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAcceptConnectPort(bank.Scratch<NtHandle*>(0U), bank.Scratch<void*>(1U), bank.Scratch<PortMessage*>(2U), FromBits<NtBoolean>(1ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0xC000000DULL, false, 0x0U, "ZwAcceptConnectPort[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAcceptConnectPort(bank.Scratch<NtHandle*>(0U), bank.Scratch<void*>(1U), bank.Scratch<PortMessage*>(2U), FromBits<NtBoolean>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0xC000000DULL, false, 0x0U, "ZwAcceptConnectPort[invalid_handle_scratch]");
    // ntdll!ZwAccessCheckByTypeResultList
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAccessCheckByTypeResultList(FromBits<void*>(0ULL), FromBits<void*>(0ULL), InvalidHandle<NtHandle>(), FromBits<AccessMask>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(8U, 0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<NtStatus*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwAccessCheckByTypeResultList[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAccessCheckByTypeResultList(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), InvalidHandle<NtHandle>(), FromBits<AccessMask>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.OutLen<std::uint32_t*>(8U, 0ULL), bank.Scratch<std::uint32_t*>(9U), bank.Scratch<NtStatus*>(10U)), 0xC000000DULL, false, 0x0U, "ZwAccessCheckByTypeResultList[invalid_handle_scratch]");
    // ntdll!ZwAcquireCrossVmMutant
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAcquireCrossVmMutant(InvalidHandle<NtHandle>(), FromBits<void*>(0ULL)), 0xC0000024ULL, false, 0x0U, "ZwAcquireCrossVmMutant[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAcquireCrossVmMutant(InvalidHandle<NtHandle>(), bank.Scratch<void*>(1U)), 0xC0000024ULL, false, 0x0U, "ZwAcquireCrossVmMutant[invalid_handle_scratch]");
    // ntdll!ZwAddAtom
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAddAtom(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwAddAtom[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAddAtom(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint16_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwAddAtom[null_ptr_flag1]");
    // ntdll!ZwAddAtomEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAddAtomEx(FromBits<const void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwAddAtomEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAddAtomEx(FromBits<const void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "ZwAddAtomEx[null_ptr_flag1]");
    // ntdll!ZwAdjustTokenClaimsAndDeviceGroups
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAdjustTokenClaimsAndDeviceGroups(FromBits<NtHandle>(0ULL), FromBits<NtBoolean>(0ULL), FromBits<NtBoolean>(0ULL), FromBits<NtBoolean>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC0000002ULL, false, 0x0U, "ZwAdjustTokenClaimsAndDeviceGroups[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAdjustTokenClaimsAndDeviceGroups(FromBits<NtHandle>(0ULL), FromBits<NtBoolean>(1ULL), FromBits<NtBoolean>(1ULL), FromBits<NtBoolean>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr>(1ULL)), 0xC0000002ULL, false, 0x0U, "ZwAdjustTokenClaimsAndDeviceGroups[null_ptr_flag1]");
}

TEST(Func_Cap3_NtDll, Group_11)
{
    RaiiBank bank;
    // ntdll!ZwAllocateUserPhysicalPagesEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAllocateUserPhysicalPagesEx(FromBits<NtHandle>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "ZwAllocateUserPhysicalPagesEx[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAllocateUserPhysicalPagesEx(FromBits<NtHandle>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0xC000000DULL, false, 0x0U, "ZwAllocateUserPhysicalPagesEx[null_ptr_invalid_flag]");
    // ntdll!ZwApphelpCacheControl
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwApphelpCacheControl(FromBits<LockOperation>(0ULL), bank.SizedStruct<const void*>(1U, 256U)), 0xC000000DULL, false, 0x0U, "ZwApphelpCacheControl[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwApphelpCacheControl(FromBits<LockOperation>(0ULL), bank.Scratch<const void*>(1U)), 0xC000000DULL, false, 0x0U, "ZwApphelpCacheControl[invalid_handle_scratch]");
    // ntdll!ZwAreMappedFilesTheSame
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAreMappedFilesTheSame(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC0000141ULL, false, 0x0U, "ZwAreMappedFilesTheSame[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwAreMappedFilesTheSame(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0xC0000141ULL, false, 0x0U, "ZwAreMappedFilesTheSame[null_first_out_scratch]");
    // ntdll!ZwCompareSigningLevels
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCompareSigningLevels(FromBits<std::uint8_t>(1ULL), FromBits<std::uint8_t>(1ULL)), 0x0ULL, false, 0x0U, "ZwCompareSigningLevels[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCompareSigningLevels(FromBits<std::uint8_t>(0x7FFFFFFFULL), FromBits<std::uint8_t>(0x7FFFFFFFULL)), 0xC0000428ULL, false, 0x0U, "ZwCompareSigningLevels[alt_flags_invalid]");
    // ntdll!ZwCreateEventPair
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateEventPair(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL)), 0xC0000002ULL, false, 0x0U, "ZwCreateEventPair[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateEventPair(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL)), 0xC0000002ULL, false, 0x0U, "ZwCreateEventPair[null_ptr_flag1]");
    // ntdll!ZwCreateIoRing
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateIoRing(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC00000F0ULL, false, 0x0U, "ZwCreateIoRing[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateIoRing(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0xC00000F0ULL, false, 0x0U, "ZwCreateIoRing[null_ptr_flag1]");
    // ntdll!ZwCreateJobSet
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateJobSet(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC00000BBULL, false, 0x0U, "ZwCreateJobSet[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateJobSet(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC00000BBULL, false, 0x0U, "ZwCreateJobSet[null_ptr_flag1]");
    // ntdll!ZwCreateProcess
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateProcess(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtBoolean>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwCreateProcess[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateProcess(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtBoolean>(1ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwCreateProcess[null_ptr_flag1]");
    // ntdll!ZwCreateProcessEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateProcessEx(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwCreateProcessEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateProcessEx(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL), FromBits<NtHandle>(0ULL), FromBits<ULongPtr>(1ULL)), 0xC000000DULL, false, 0x0U, "ZwCreateProcessEx[null_ptr_flag1]");
    // ntdll!ZwCreateProfile
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateProfile(FromBits<NtHandle*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<KProfileSource>(0ULL), FromBits<ULongPtr>(0ULL)), 0xC00000F5ULL, false, 0x0U, "ZwCreateProfile[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateProfile(FromBits<NtHandle*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<KProfileSource>(1ULL), FromBits<ULongPtr>(1ULL)), 0xC000000DULL, false, 0x0U, "ZwCreateProfile[null_ptr_flag1]");
    // ntdll!ZwCreateProfileEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateProfileEx(FromBits<NtHandle*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<KProfileSource>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<void*>(0ULL)), 0xC00000F5ULL, false, 0x0U, "ZwCreateProfileEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateProfileEx(FromBits<NtHandle*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<KProfileSource>(1ULL), FromBits<std::uint16_t>(1ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwCreateProfileEx[null_ptr_flag1]");
    // ntdll!ZwCreateRegistryTransaction
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateRegistryTransaction(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "ZwCreateRegistryTransaction[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateRegistryTransaction(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0x7FFFFFFFULL), FromBits<ObjectAttributes*>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0xC000000DULL, false, 0x0U, "ZwCreateRegistryTransaction[null_ptr_invalid_flag]");
    // ntdll!ZwCreateSection
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateSection(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<LARGE_INTEGER*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<NtHandle>(0ULL)), 0xC00000F4ULL, false, 0x0U, "ZwCreateSection[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateSection(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<LARGE_INTEGER*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<NtHandle>(0ULL)), 0xC00000F4ULL, false, 0x0U, "ZwCreateSection[null_ptr_flag1]");
    // ntdll!ZwCreateSectionEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateSectionEx(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC00000F4ULL, false, 0x0U, "ZwCreateSectionEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateSectionEx(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<NtHandle>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC00000F4ULL, false, 0x0U, "ZwCreateSectionEx[null_ptr_flag1]");
    // ntdll!ZwCreateThread
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateThread(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<ClientId*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<NtBoolean>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwCreateThread[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwCreateThread(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<NtHandle>(0ULL), FromBits<ClientId*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<NtBoolean>(1ULL)), 0xC000000DULL, false, 0x0U, "ZwCreateThread[null_ptr_flag1]");
    // ntdll!ZwDirectGraphicsCall
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwDirectGraphicsCall(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000002ULL, false, 0x0U, "ZwDirectGraphicsCall[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwDirectGraphicsCall(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000002ULL, false, 0x0U, "ZwDirectGraphicsCall[invalid_handle_scratch]");
    // ntdll!ZwDuplicateToken
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwDuplicateToken(FromBits<NtHandle>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<NtBoolean>(0ULL), FromBits<NT::TokenType>(0ULL), FromBits<NtHandle*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwDuplicateToken[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwDuplicateToken(FromBits<NtHandle>(0ULL), FromBits<AccessMask>(0x7FFFFFFFULL), FromBits<ObjectAttributes*>(0ULL), FromBits<NtBoolean>(0x7FFFFFFFULL), FromBits<NT::TokenType>(0x7FFFFFFFULL), FromBits<NtHandle*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwDuplicateToken[null_ptr_invalid_flag]");
    // ntdll!ZwEnumerateTransactionObject
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwEnumerateTransactionObject(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC000000DULL, false, 0x0U, "ZwEnumerateTransactionObject[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwEnumerateTransactionObject(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC000000DULL, false, 0x0U, "ZwEnumerateTransactionObject[invalid_handle_scratch]");
    // ntdll!ZwFilterTokenEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwFilterTokenEx(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SampleUstr<UnicodeString*>(), FromBits<std::uint32_t>(0ULL), bank.SampleUstr<UnicodeString*>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<NtHandle*>(0ULL)), 0xC0000002ULL, false, 0x0U, "ZwFilterTokenEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwFilterTokenEx(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL), bank.NonexistUstr<UnicodeString*>(), FromBits<std::uint32_t>(0ULL), bank.NonexistUstr<UnicodeString*>(), bank.Scratch<void*>(9U), bank.Scratch<void*>(10U), bank.Scratch<void*>(11U), bank.Scratch<void*>(12U), bank.Scratch<NtHandle*>(13U)), 0xC0000002ULL, false, 0x0U, "ZwFilterTokenEx[invalid_handle_scratch]");
    // ntdll!ZwFindAtom
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwFindAtom(bank.SampleWideBuf<const wchar_t*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0xC0000033ULL, false, 0x0U, "ZwFindAtom[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwFindAtom(bank.EmptyWideBuf<const wchar_t*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(2U)), 0xC0000033ULL, false, 0x0U, "ZwFindAtom[invalid_handle_scratch]");
    // ntdll!ZwGetCachedSigningLevel
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwGetCachedSigningLevel(InvalidHandle<NtHandle>(), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwGetCachedSigningLevel[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwGetCachedSigningLevel(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwGetCachedSigningLevel[null_zero]");
    // ntdll!ZwGetMUIRegistryInfo
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwGetMUIRegistryInfo(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "ZwGetMUIRegistryInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwGetMUIRegistryInfo(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "ZwGetMUIRegistryInfo[invalid_handle_scratch]");
    // ntdll!ZwGetNlsSectionPtr
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwGetNlsSectionPtr(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL), bank.OutLen<SizeT*>(4U, 0ULL)), 0xC000000DULL, false, 0x0U, "ZwGetNlsSectionPtr[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwGetNlsSectionPtr(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U), bank.Scratch<void**>(3U), bank.OutLen<SizeT*>(4U, 0ULL)), 0xC00000F1ULL, false, 0x0U, "ZwGetNlsSectionPtr[invalid_handle_scratch]");
    // ntdll!ZwLockVirtualMemory
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwLockVirtualMemory(FromBits<NtHandle>(0ULL), FromBits<void**>(0ULL), FromBits<SizeT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwLockVirtualMemory[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwLockVirtualMemory(FromBits<NtHandle>(0ULL), FromBits<void**>(0ULL), FromBits<SizeT*>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0xC000000DULL, false, 0x0U, "ZwLockVirtualMemory[null_ptr_invalid_flag]");
    // ntdll!ZwMapCMFModule
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwMapCMFModule(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwMapCMFModule[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwMapCMFModule(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwMapCMFModule[null_ptr_flag1]");
}

TEST(Func_Cap3_NtDll, Group_12)
{
    RaiiBank bank;
    // ntdll!ZwMapUserPhysicalPages
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwMapUserPhysicalPages(FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<ULongPtr*>(0ULL)), 0xC00000F0ULL, false, 0x0U, "ZwMapUserPhysicalPages[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwMapUserPhysicalPages(FromBits<void*>(0ULL), FromBits<ULongPtr>(1ULL), FromBits<ULongPtr*>(0ULL)), 0xC00000EFULL, false, 0x0U, "ZwMapUserPhysicalPages[null_ptr_flag1]");
    // ntdll!ZwOpenEnlistment
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwOpenEnlistment(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<NtHandle>(0ULL), FromBits<GUID*>(0ULL), FromBits<ObjectAttributes*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwOpenEnlistment[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwOpenEnlistment(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<NtHandle>(0ULL), FromBits<GUID*>(0ULL), FromBits<ObjectAttributes*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwOpenEnlistment[null_ptr_flag1]");
    // ntdll!ZwOpenEventPair
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwOpenEventPair(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL)), 0xC0000002ULL, false, 0x0U, "ZwOpenEventPair[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwOpenEventPair(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL)), 0xC0000002ULL, false, 0x0U, "ZwOpenEventPair[null_ptr_flag1]");
    // ntdll!ZwOpenKeyEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwOpenKeyEx(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC00000F2ULL, false, 0x0U, "ZwOpenKeyEx[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwOpenKeyEx(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0x7FFFFFFFULL), FromBits<ObjectAttributes*>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0xC00000F2ULL, false, 0x0U, "ZwOpenKeyEx[null_ptr_invalid_flag]");
    // ntdll!ZwOpenResourceManager
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwOpenResourceManager(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<NtHandle>(0ULL), FromBits<GUID*>(0ULL), FromBits<ObjectAttributes*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwOpenResourceManager[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwOpenResourceManager(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<NtHandle>(0ULL), FromBits<GUID*>(0ULL), FromBits<ObjectAttributes*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwOpenResourceManager[null_ptr_flag1]");
    // ntdll!ZwOpenTransaction
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwOpenTransaction(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(0ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<GUID*>(0ULL), FromBits<NtHandle>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwOpenTransaction[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwOpenTransaction(FromBits<NtHandle*>(0ULL), FromBits<AccessMask>(1ULL), FromBits<ObjectAttributes*>(0ULL), FromBits<GUID*>(0ULL), FromBits<NtHandle>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwOpenTransaction[null_ptr_flag1]");
    // ntdll!ZwQueryAuxiliaryCounterFrequency
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryAuxiliaryCounterFrequency(bank.OutLen<std::uint64_t*>(0U, 256ULL)), 0xC00000BBULL, false, 0x0U, "ZwQueryAuxiliaryCounterFrequency[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryAuxiliaryCounterFrequency(bank.OutLen<std::uint64_t*>(0U, 0ULL)), 0xC00000BBULL, false, 0x0U, "ZwQueryAuxiliaryCounterFrequency[invalid_handle_scratch]");
    // ntdll!ZwQueryDefaultLocale
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryDefaultLocale(FromBits<NtBoolean>(1ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "ZwQueryDefaultLocale[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryDefaultLocale(FromBits<NtBoolean>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "ZwQueryDefaultLocale[invalid_handle_scratch]");
    // ntdll!ZwQueryDefaultUILanguage
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryDefaultUILanguage(bank.Scratch<std::uint16_t*>(0U)), 0x0ULL, false, 0x0U, "ZwQueryDefaultUILanguage[invalid_handle_scratch]");
    // ntdll!ZwQueryDirectoryFile
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryDirectoryFile(InvalidHandle<NtHandle>(), InvalidHandle<NtHandle>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.Iosb<IoStatusBlock*>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<FileInformationClass>(0ULL), FromBits<NtBoolean>(0ULL), bank.SampleUstr<UnicodeString*>(), FromBits<NtBoolean>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwQueryDirectoryFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryDirectoryFile(InvalidHandle<NtHandle>(), InvalidHandle<NtHandle>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.Iosb<IoStatusBlock*>(), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), FromBits<FileInformationClass>(0ULL), FromBits<NtBoolean>(0ULL), bank.NonexistUstr<UnicodeString*>(), FromBits<NtBoolean>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwQueryDirectoryFile[invalid_handle_scratch]");
    // ntdll!ZwQueryDirectoryFileEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryDirectoryFileEx(InvalidHandle<NtHandle>(), InvalidHandle<NtHandle>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.Iosb<IoStatusBlock*>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<FileInformationClass>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SampleUstr<UnicodeString*>()), 0xC0000003ULL, false, 0x0U, "ZwQueryDirectoryFileEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryDirectoryFileEx(InvalidHandle<NtHandle>(), InvalidHandle<NtHandle>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.Iosb<IoStatusBlock*>(), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), FromBits<FileInformationClass>(0ULL), FromBits<std::uint32_t>(0ULL), bank.NonexistUstr<UnicodeString*>()), 0xC0000003ULL, false, 0x0U, "ZwQueryDirectoryFileEx[invalid_handle_scratch]");
    // ntdll!ZwQueryEvent
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryEvent(InvalidHandle<NtHandle>(), FromBits<EventInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryEvent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryEvent(InvalidHandle<NtHandle>(), FromBits<EventInformationClass>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryEvent[invalid_handle_scratch]");
    // ntdll!ZwQueryInformationAtom
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationAtom(FromBits<std::uint16_t>(0ULL), FromBits<AtomInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryInformationAtom[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationAtom(FromBits<std::uint16_t>(0ULL), FromBits<AtomInformationClass>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryInformationAtom[invalid_handle_scratch]");
    // ntdll!ZwQueryInformationByName
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationByName(bank.NonexistObjAttr<ObjectAttributes*>(), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<FileInformationClass>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwQueryInformationByName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationByName(bank.NonexistObjAttr<ObjectAttributes*>(), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<FileInformationClass>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwQueryInformationByName[invalid_handle_scratch]");
    // ntdll!ZwQueryInformationEnlistment
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationEnlistment(InvalidHandle<NtHandle>(), FromBits<EnlistmentInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryInformationEnlistment[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationEnlistment(InvalidHandle<NtHandle>(), FromBits<EnlistmentInformationClass>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryInformationEnlistment[invalid_handle_scratch]");
    // ntdll!ZwQueryInformationFile
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationFile(InvalidHandle<NtHandle>(), bank.Iosb<IoStatusBlock*>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<FileInformationClass>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwQueryInformationFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationFile(InvalidHandle<NtHandle>(), bank.Iosb<IoStatusBlock*>(), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<FileInformationClass>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwQueryInformationFile[invalid_handle_scratch]");
    // ntdll!ZwQueryInformationJobObject
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationJobObject(InvalidHandle<NtHandle>(), FromBits<JobObjectInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000003ULL, false, 0x0U, "ZwQueryInformationJobObject[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationJobObject(InvalidHandle<NtHandle>(), FromBits<JobObjectInformationClass>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000003ULL, false, 0x0U, "ZwQueryInformationJobObject[invalid_handle_scratch]");
    // ntdll!ZwQueryInformationProcess
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationProcess(InvalidHandle<NtHandle>(), FromBits<ProcessInfoClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 256ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryInformationProcess[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationProcess(InvalidHandle<NtHandle>(), FromBits<ProcessInfoClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryInformationProcess[invalid_handle_scratch]");
    // ntdll!ZwQueryInformationThread
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationThread(InvalidHandle<NtHandle>(), FromBits<ThreadInfoClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryInformationThread[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationThread(InvalidHandle<NtHandle>(), FromBits<ThreadInfoClass>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryInformationThread[invalid_handle_scratch]");
    // ntdll!ZwQueryInformationToken
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationToken(InvalidHandle<NtHandle>(), FromBits<TokenInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000003ULL, false, 0x0U, "ZwQueryInformationToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationToken(InvalidHandle<NtHandle>(), FromBits<TokenInformationClass>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000003ULL, false, 0x0U, "ZwQueryInformationToken[invalid_handle_scratch]");
    // ntdll!ZwQueryInformationTransaction
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationTransaction(InvalidHandle<NtHandle>(), FromBits<TransactionInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryInformationTransaction[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationTransaction(InvalidHandle<NtHandle>(), FromBits<TransactionInformationClass>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryInformationTransaction[invalid_handle_scratch]");
    // ntdll!ZwQueryInformationTransactionManager
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationTransactionManager(InvalidHandle<NtHandle>(), FromBits<TransactionManagerInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryInformationTransactionManager[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationTransactionManager(InvalidHandle<NtHandle>(), FromBits<TransactionManagerInformationClass>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryInformationTransactionManager[invalid_handle_scratch]");
    // ntdll!ZwQueryInformationWorkerFactory
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationWorkerFactory(InvalidHandle<NtHandle>(), FromBits<WorkerFactoryInfoClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000003ULL, false, 0x0U, "ZwQueryInformationWorkerFactory[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryInformationWorkerFactory(InvalidHandle<NtHandle>(), FromBits<WorkerFactoryInfoClass>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000003ULL, false, 0x0U, "ZwQueryInformationWorkerFactory[invalid_handle_scratch]");
    // ntdll!ZwQueryIntervalProfile
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryIntervalProfile(FromBits<KProfileSource>(1ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "ZwQueryIntervalProfile[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryIntervalProfile(FromBits<KProfileSource>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "ZwQueryIntervalProfile[invalid_handle_scratch]");
    // ntdll!ZwQueryIoCompletion
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryIoCompletion(InvalidHandle<NtHandle>(), FromBits<IoCompletionInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryIoCompletion[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryIoCompletion(InvalidHandle<NtHandle>(), FromBits<IoCompletionInformationClass>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryIoCompletion[invalid_handle_scratch]");
}

TEST(Func_Cap3_NtDll, Group_13)
{
    RaiiBank bank;
    // ntdll!ZwQueryIoRingCapabilities
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryIoRingCapabilities(FromBits<std::uint32_t>(256ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "ZwQueryIoRingCapabilities[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryIoRingCapabilities(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0xC0000023ULL, false, 0x0U, "ZwQueryIoRingCapabilities[invalid_handle_scratch]");
    // ntdll!ZwQueryLicenseValue
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryLicenseValue(bank.SampleUstr<UnicodeString*>(), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000034ULL, false, 0x0U, "ZwQueryLicenseValue[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryLicenseValue(bank.NonexistUstr<UnicodeString*>(), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000034ULL, false, 0x0U, "ZwQueryLicenseValue[invalid_handle_scratch]");
    // ntdll!ZwQueryMutant
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryMutant(InvalidHandle<NtHandle>(), FromBits<MutantInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryMutant[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryMutant(InvalidHandle<NtHandle>(), FromBits<MutantInformationClass>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryMutant[invalid_handle_scratch]");
    // ntdll!ZwQueryPerformanceCounter
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryPerformanceCounter(bank.OutLen<LARGE_INTEGER*>(0U, 0ULL), FromBits<LARGE_INTEGER*>(0ULL)), 0x0ULL, false, 0x0U, "ZwQueryPerformanceCounter[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryPerformanceCounter(bank.OutLen<LARGE_INTEGER*>(0U, 0ULL), bank.Scratch<LARGE_INTEGER*>(1U)), 0x0ULL, false, 0x0U, "ZwQueryPerformanceCounter[invalid_handle_scratch]");
    // ntdll!ZwQuerySection
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQuerySection(InvalidHandle<NtHandle>(), FromBits<SectionInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), bank.OutLen<SizeT*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQuerySection[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQuerySection(InvalidHandle<NtHandle>(), FromBits<SectionInformationClass>(0ULL), bank.Scratch<void*>(2U), FromBits<SizeT>(0ULL), bank.OutLen<SizeT*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQuerySection[invalid_handle_scratch]");
    // ntdll!ZwQuerySecurityAttributesToken
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQuerySecurityAttributesToken(InvalidHandle<NtHandle>(), bank.SampleUstr<UnicodeString*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC000000DULL, false, 0x0U, "ZwQuerySecurityAttributesToken[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQuerySecurityAttributesToken(InvalidHandle<NtHandle>(), bank.NonexistUstr<UnicodeString*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC000000DULL, false, 0x0U, "ZwQuerySecurityAttributesToken[invalid_handle_scratch]");
    // ntdll!ZwQuerySecurityPolicy
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQuerySecurityPolicy(bank.NonexistUstr<const UnicodeString*>(), bank.NonexistUstr<const UnicodeString*>(), bank.NonexistUstr<const UnicodeString*>(), bank.Scratch<SecureSettingValueType*>(3U), bank.Scratch<void*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC000000DULL, false, 0x0U, "ZwQuerySecurityPolicy[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQuerySecurityPolicy(FromBits<const UnicodeString*>(0ULL), FromBits<const UnicodeString*>(0ULL), FromBits<const UnicodeString*>(0ULL), FromBits<SecureSettingValueType*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwQuerySecurityPolicy[null_zero]");
    // ntdll!ZwQuerySemaphore
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQuerySemaphore(InvalidHandle<NtHandle>(), FromBits<SemaphoreInformationClass>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQuerySemaphore[invalid_handle_scratch]");
    // ntdll!ZwQuerySystemInformation
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQuerySystemInformation(FromBits<SystemInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQuerySystemInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQuerySystemInformation(FromBits<SystemInformationClass>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQuerySystemInformation[invalid_handle_scratch]");
    // ntdll!ZwQuerySystemInformationEx
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQuerySystemInformationEx(FromBits<SystemInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC000000DULL, false, 0x0U, "ZwQuerySystemInformationEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQuerySystemInformationEx(FromBits<SystemInformationClass>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC000000DULL, false, 0x0U, "ZwQuerySystemInformationEx[invalid_handle_scratch]");
    // ntdll!ZwQuerySystemTime
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQuerySystemTime(bank.Scratch<LARGE_INTEGER*>(0U)), 0x0ULL, false, 0x0U, "ZwQuerySystemTime[invalid_handle_scratch]");
    // ntdll!ZwQueryVirtualMemory
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryVirtualMemory(InvalidHandle<NtHandle>(), FromBits<void*>(0ULL), FromBits<MemoryInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), bank.OutLen<SizeT*>(5U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryVirtualMemory[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryVirtualMemory(InvalidHandle<NtHandle>(), bank.Scratch<void*>(1U), FromBits<MemoryInformationClass>(0ULL), bank.Scratch<void*>(3U), FromBits<SizeT>(0ULL), bank.OutLen<SizeT*>(5U, 0ULL)), 0xC0000004ULL, false, 0x0U, "ZwQueryVirtualMemory[invalid_handle_scratch]");
    // ntdll!ZwQueryVolumeInformationFile
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryVolumeInformationFile(InvalidHandle<NtHandle>(), bank.Iosb<IoStatusBlock*>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<FsInformationClass>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwQueryVolumeInformationFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwQueryVolumeInformationFile(InvalidHandle<NtHandle>(), bank.Iosb<IoStatusBlock*>(), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<FsInformationClass>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwQueryVolumeInformationFile[invalid_handle_scratch]");
    // ntdll!ZwReadRequestData
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwReadRequestData(InvalidHandle<NtHandle>(), FromBits<PortMessage*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), bank.OutLen<SizeT*>(5U, 0ULL)), 0xC00000BBULL, false, 0x0U, "ZwReadRequestData[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwReadRequestData(InvalidHandle<NtHandle>(), bank.Scratch<PortMessage*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<SizeT>(0ULL), bank.OutLen<SizeT*>(5U, 0ULL)), 0xC00000BBULL, false, 0x0U, "ZwReadRequestData[invalid_handle_scratch]");
    // ntdll!ZwReleaseSemaphore
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwReleaseSemaphore(FromBits<NtHandle>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwReleaseSemaphore[null_zero]");
    // ntdll!ZwSetCachedSigningLevel
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetCachedSigningLevel(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<NtHandle*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<NtHandle>(0ULL)), 0xC00000F2ULL, false, 0x0U, "ZwSetCachedSigningLevel[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetCachedSigningLevel(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<NtHandle*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<NtHandle>(0ULL)), 0xC00000F0ULL, false, 0x0U, "ZwSetCachedSigningLevel[null_ptr_flag1]");
    // ntdll!ZwSetCachedSigningLevel2
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetCachedSigningLevel2(FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<NtHandle*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL)), 0xC00000F2ULL, false, 0x0U, "ZwSetCachedSigningLevel2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetCachedSigningLevel2(FromBits<std::uint32_t>(1ULL), FromBits<std::uint8_t>(1ULL), FromBits<NtHandle*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<NtHandle>(0ULL), FromBits<void*>(0ULL)), 0xC00000F0ULL, false, 0x0U, "ZwSetCachedSigningLevel2[null_ptr_flag1]");
    // ntdll!ZwSetInformationEnlistment
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationEnlistment(FromBits<NtHandle>(0ULL), FromBits<EnlistmentInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwSetInformationEnlistment[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationEnlistment(FromBits<NtHandle>(0ULL), FromBits<EnlistmentInformationClass>(0x7FFFFFFFULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0x7FFFFFFFULL)), 0xC0000003ULL, false, 0x0U, "ZwSetInformationEnlistment[null_ptr_invalid_flag]");
    // ntdll!ZwSetInformationFile
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationFile(FromBits<NtHandle>(0ULL), FromBits<IoStatusBlock*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<FileInformationClass>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwSetInformationFile[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationFile(FromBits<NtHandle>(0ULL), FromBits<IoStatusBlock*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<FileInformationClass>(1ULL)), 0xC0000003ULL, false, 0x0U, "ZwSetInformationFile[null_ptr_flag1]");
    // ntdll!ZwSetInformationIoRing
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationIoRing(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwSetInformationIoRing[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationIoRing(FromBits<NtHandle>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0xC0000004ULL, false, 0x0U, "ZwSetInformationIoRing[null_ptr_flag1]");
    // ntdll!ZwSetInformationKey
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationKey(FromBits<NtHandle>(0ULL), FromBits<KeySetInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000004ULL, false, 0x0U, "ZwSetInformationKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationKey(FromBits<NtHandle>(0ULL), FromBits<KeySetInformationClass>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC0000004ULL, false, 0x0U, "ZwSetInformationKey[null_ptr_flag1]");
    // ntdll!ZwSetInformationObject
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationObject(FromBits<NtHandle>(0ULL), FromBits<ObjectInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwSetInformationObject[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationObject(FromBits<NtHandle>(0ULL), FromBits<ObjectInformationClass>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC0000003ULL, false, 0x0U, "ZwSetInformationObject[null_ptr_flag1]");
    // ntdll!ZwSetInformationResourceManager
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationResourceManager(FromBits<NtHandle>(0ULL), FromBits<ResourceManagerInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwSetInformationResourceManager[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationResourceManager(FromBits<NtHandle>(0ULL), FromBits<ResourceManagerInformationClass>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC0000004ULL, false, 0x0U, "ZwSetInformationResourceManager[null_ptr_flag1]");
    // ntdll!ZwSetInformationTransaction
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationTransaction(FromBits<NtHandle>(0ULL), FromBits<TransactionInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwSetInformationTransaction[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationTransaction(FromBits<NtHandle>(0ULL), FromBits<TransactionInformationClass>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC0000004ULL, false, 0x0U, "ZwSetInformationTransaction[null_ptr_flag1]");
    // ntdll!ZwSetInformationTransactionManager
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationTransactionManager(FromBits<NtHandle>(0ULL), FromBits<TransactionManagerInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwSetInformationTransactionManager[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationTransactionManager(FromBits<NtHandle>(0ULL), FromBits<TransactionManagerInformationClass>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC0000003ULL, false, 0x0U, "ZwSetInformationTransactionManager[null_ptr_flag1]");
}

TEST(Func_Cap3_NtDll, Group_14)
{
    RaiiBank bank;
    // ntdll!ZwSetInformationVirtualMemory
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationVirtualMemory(FromBits<NtHandle>(0ULL), FromBits<VirtualMemoryInformationClass>(0ULL), FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC00000F3ULL, false, 0x0U, "ZwSetInformationVirtualMemory[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationVirtualMemory(FromBits<NtHandle>(0ULL), FromBits<VirtualMemoryInformationClass>(1ULL), FromBits<ULongPtr>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC00000F3ULL, false, 0x0U, "ZwSetInformationVirtualMemory[null_ptr_flag1]");
    // ntdll!ZwSetInformationWorkerFactory
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationWorkerFactory(FromBits<NtHandle>(0ULL), FromBits<WorkerFactoryInfoClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwSetInformationWorkerFactory[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetInformationWorkerFactory(FromBits<NtHandle>(0ULL), FromBits<WorkerFactoryInfoClass>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0xC0000003ULL, false, 0x0U, "ZwSetInformationWorkerFactory[null_ptr_flag1]");
    // ntdll!ZwSetLdtEntries
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetLdtEntries(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xC0000002ULL, false, 0x0U, "ZwSetLdtEntries[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetLdtEntries(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xC0000002ULL, false, 0x0U, "ZwSetLdtEntries[null_ptr_flag1]");
    // ntdll!ZwSetThreadExecutionState
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetThreadExecutionState(FromBits<std::uint32_t>(0x7FFFFFFFULL), FromBits<std::uint32_t*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwSetThreadExecutionState[null_ptr_invalid_flag]");
    // ntdll!ZwSetVolumeInformationFile
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetVolumeInformationFile(FromBits<NtHandle>(0ULL), FromBits<IoStatusBlock*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<FsInformationClass>(0ULL)), 0xC0000003ULL, false, 0x0U, "ZwSetVolumeInformationFile[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwSetVolumeInformationFile(FromBits<NtHandle>(0ULL), FromBits<IoStatusBlock*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<FsInformationClass>(1ULL)), 0xC0000003ULL, false, 0x0U, "ZwSetVolumeInformationFile[null_ptr_flag1]");
    // ntdll!ZwTraceControl
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwTraceControl(FromBits<TraceInformationClass>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC0000010ULL, false, 0x0U, "ZwTraceControl[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwTraceControl(FromBits<TraceInformationClass>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0xC0000010ULL, false, 0x0U, "ZwTraceControl[invalid_handle_scratch]");
    // ntdll!ZwTraceEvent
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwTraceEvent(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), FromBits<SizeT>(0ULL), FromBits<const void*>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwTraceEvent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwTraceEvent(InvalidHandle<NtHandle>(), FromBits<std::uint32_t>(0ULL), FromBits<SizeT>(0ULL), bank.Scratch<const void*>(3U)), 0xC000000DULL, false, 0x0U, "ZwTraceEvent[invalid_handle_scratch]");
    // ntdll!ZwTranslateFilePath
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwTranslateFilePath(bank.SizedStruct<const void*>(0U, 256U), FromBits<SizeT>(256ULL), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0xC000000DULL, false, 0x0U, "ZwTranslateFilePath[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwTranslateFilePath(bank.Scratch<const void*>(0U), FromBits<SizeT>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0xC000000DULL, false, 0x0U, "ZwTranslateFilePath[invalid_handle_scratch]");
    // ntdll!ZwUnlockVirtualMemory
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwUnlockVirtualMemory(InvalidHandle<NtHandle>(), FromBits<void**>(0ULL), bank.OutLen<SizeT*>(2U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwUnlockVirtualMemory[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwUnlockVirtualMemory(InvalidHandle<NtHandle>(), bank.Scratch<void**>(1U), bank.OutLen<SizeT*>(2U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "ZwUnlockVirtualMemory[invalid_handle_scratch]");
    // ntdll!ZwWriteRequestData
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwWriteRequestData(FromBits<NtHandle>(0ULL), FromBits<PortMessage*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<SizeT>(0ULL), FromBits<SizeT*>(0ULL)), 0xC00000BBULL, false, 0x0U, "ZwWriteRequestData[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::InvokeZwWriteRequestData(FromBits<NtHandle>(0ULL), FromBits<PortMessage*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<SizeT>(1ULL), FromBits<SizeT*>(0ULL)), 0xC00000BBULL, false, 0x0U, "ZwWriteRequestData[null_ptr_flag1]");
    // ntdll!_memccpy
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_memccpy(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::int32_t>(0ULL), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "_memccpy[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_memccpy(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "_memccpy[null_zero]");
    // ntdll!_memicmp
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_memicmp(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), FromBits<SizeT>(256ULL)), 0x0ULL, false, 0x0U, "_memicmp[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_memicmp(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "_memicmp[invalid_handle_scratch]");
    // ntdll!_strcmpi
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_strcmpi(bank.SampleAnsiBuf<const char*>(), bank.SampleAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "_strcmpi[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_strcmpi(bank.EmptyAnsiBuf<const char*>(), bank.EmptyAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "_strcmpi[invalid_handle_scratch]");
    // ntdll!_stricmp
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_stricmp(bank.SampleAnsiBuf<const char*>(), bank.SampleAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "_stricmp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_stricmp(bank.EmptyAnsiBuf<const char*>(), bank.EmptyAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "_stricmp[invalid_handle_scratch]");
    // ntdll!_strlwr_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_strlwr_s(bank.Scratch<char*>(0U), FromBits<SizeT>(256ULL)), 0x0ULL, false, 0x0U, "_strlwr_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_strlwr_s(bank.Scratch<char*>(0U), FromBits<SizeT>(0ULL)), 0x16ULL, false, 0x0U, "_strlwr_s[invalid_handle_scratch]");
    // ntdll!_strnicmp
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_strnicmp(bank.SampleAnsiBuf<const char*>(), bank.SampleAnsiBuf<const char*>(), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "_strnicmp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_strnicmp(bank.EmptyAnsiBuf<const char*>(), bank.EmptyAnsiBuf<const char*>(), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "_strnicmp[invalid_handle_scratch]");
    // ntdll!_strnset_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_strnset_s(bank.Scratch<char*>(0U), FromBits<SizeT>(256ULL), FromBits<std::int32_t>(0ULL), FromBits<SizeT>(256ULL)), 0x0ULL, false, 0x0U, "_strnset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_strnset_s(bank.Scratch<char*>(0U), FromBits<SizeT>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<SizeT>(0ULL)), 0x16ULL, false, 0x0U, "_strnset_s[invalid_handle_scratch]");
    // ntdll!_strset_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_strset_s(bank.Scratch<char*>(0U), FromBits<SizeT>(256ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_strset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_strset_s(bank.Scratch<char*>(0U), FromBits<SizeT>(0ULL), FromBits<std::int32_t>(0ULL)), 0x16ULL, false, 0x0U, "_strset_s[invalid_handle_scratch]");
    // ntdll!_strupr
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_strupr(FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "_strupr[null_zero]");
    // ntdll!_strupr_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_strupr_s(bank.Scratch<char*>(0U), FromBits<SizeT>(256ULL)), 0x0ULL, false, 0x0U, "_strupr_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_strupr_s(bank.Scratch<char*>(0U), FromBits<SizeT>(0ULL)), 0x16ULL, false, 0x0U, "_strupr_s[invalid_handle_scratch]");
    // ntdll!_wcslwr
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcslwr(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "_wcslwr[null_zero]");
    // ntdll!_wcslwr_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcslwr_s(bank.Scratch<wchar_t*>(0U), FromBits<SizeT>(256ULL)), 0x0ULL, false, 0x0U, "_wcslwr_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcslwr_s(bank.Scratch<wchar_t*>(0U), FromBits<SizeT>(0ULL)), 0x16ULL, false, 0x0U, "_wcslwr_s[invalid_handle_scratch]");
    // ntdll!_wcsnicmp
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcsnicmp(bank.SampleWideBuf<const wchar_t*>(), bank.SampleWideBuf<const wchar_t*>(), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "_wcsnicmp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcsnicmp(bank.EmptyWideBuf<const wchar_t*>(), bank.EmptyWideBuf<const wchar_t*>(), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "_wcsnicmp[invalid_handle_scratch]");
    // ntdll!_wcsnset_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcsnset_s(bank.Scratch<wchar_t*>(0U), FromBits<SizeT>(256ULL), FromBits<wchar_t>(0ULL), FromBits<SizeT>(256ULL)), 0x0ULL, false, 0x0U, "_wcsnset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcsnset_s(bank.Scratch<wchar_t*>(0U), FromBits<SizeT>(0ULL), FromBits<wchar_t>(0ULL), FromBits<SizeT>(0ULL)), 0x16ULL, false, 0x0U, "_wcsnset_s[invalid_handle_scratch]");
    // ntdll!_wcsset_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcsset_s(bank.Scratch<wchar_t*>(0U), FromBits<SizeT>(256ULL), FromBits<wchar_t>(0ULL)), 0x0ULL, false, 0x0U, "_wcsset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcsset_s(bank.Scratch<wchar_t*>(0U), FromBits<SizeT>(0ULL), FromBits<wchar_t>(0ULL)), 0x16ULL, false, 0x0U, "_wcsset_s[invalid_handle_scratch]");
}

TEST(Func_Cap3_NtDll, Group_15)
{
    RaiiBank bank;
    // ntdll!_wcstoi64
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcstoi64(bank.SampleWideBuf<const wchar_t*>(), FromBits<wchar_t**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x7BULL, false, 0x0U, "_wcstoi64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcstoi64(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_wcstoi64[null_zero]");
    // ntdll!_wcstoui64
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcstoui64(bank.SampleWideBuf<const wchar_t*>(), FromBits<wchar_t**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x7BULL, false, 0x0U, "_wcstoui64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcstoui64(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_wcstoui64[null_zero]");
    // ntdll!_wcsupr_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcsupr_s(bank.Scratch<wchar_t*>(0U), FromBits<SizeT>(256ULL)), 0x0ULL, false, 0x0U, "_wcsupr_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoke_wcsupr_s(bank.Scratch<wchar_t*>(0U), FromBits<SizeT>(0ULL)), 0x16ULL, false, 0x0U, "_wcsupr_s[invalid_handle_scratch]");
    // ntdll!abs
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeabs(FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "abs[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeabs(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x7FFFFFFFULL, false, 0x0U, "abs[alt_flags_invalid]");
    // ntdll!atoi
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeatoi(bank.SampleAnsiBuf<const char*>()), 0x7BULL, false, 0x0U, "atoi[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeatoi(bank.EmptyAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "atoi[invalid_handle_scratch]");
    // ntdll!atol
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeatol(bank.SampleAnsiBuf<const char*>()), 0x7BULL, false, 0x0U, "atol[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeatol(bank.EmptyAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "atol[invalid_handle_scratch]");
    // ntdll!isalnum
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisalnum(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "isalnum[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisalnum(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "isalnum[alt_flags_invalid]");
    // ntdll!isalpha
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisalpha(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "isalpha[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisalpha(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "isalpha[alt_flags_invalid]");
    // ntdll!iscntrl
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiscntrl(FromBits<std::int32_t>(1ULL)), 0x20ULL, false, 0x0U, "iscntrl[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiscntrl(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "iscntrl[alt_flags_invalid]");
    // ntdll!isdigit
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisdigit(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "isdigit[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisdigit(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "isdigit[alt_flags_invalid]");
    // ntdll!isgraph
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisgraph(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "isgraph[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisgraph(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "isgraph[alt_flags_invalid]");
    // ntdll!islower
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeislower(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "islower[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeislower(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "islower[alt_flags_invalid]");
    // ntdll!isprint
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisprint(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "isprint[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisprint(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "isprint[alt_flags_invalid]");
    // ntdll!ispunct
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeispunct(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "ispunct[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeispunct(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "ispunct[alt_flags_invalid]");
    // ntdll!isspace
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisspace(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "isspace[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisspace(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "isspace[alt_flags_invalid]");
    // ntdll!isupper
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisupper(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "isupper[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisupper(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "isupper[alt_flags_invalid]");
    // ntdll!iswalnum
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswalnum(FromBits<std::uint16_t>(1ULL)), 0x0ULL, false, 0x0U, "iswalnum[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswalnum(FromBits<std::uint16_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "iswalnum[alt_flags_invalid]");
    // ntdll!iswalpha
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswalpha(FromBits<std::uint16_t>(1ULL)), 0x0ULL, false, 0x0U, "iswalpha[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswalpha(FromBits<std::uint16_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "iswalpha[alt_flags_invalid]");
    // ntdll!iswascii
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswascii(FromBits<std::uint16_t>(1ULL)), 0x1ULL, false, 0x0U, "iswascii[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswascii(FromBits<std::uint16_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "iswascii[alt_flags_invalid]");
    // ntdll!iswctype
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswctype(FromBits<std::uint16_t>(1ULL), FromBits<std::uint16_t>(1ULL)), 0x0ULL, false, 0x0U, "iswctype[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswctype(FromBits<std::uint16_t>(0x7FFFFFFFULL), FromBits<std::uint16_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "iswctype[alt_flags_invalid]");
    // ntdll!iswdigit
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswdigit(FromBits<std::uint16_t>(1ULL)), 0x0ULL, false, 0x0U, "iswdigit[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswdigit(FromBits<std::uint16_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "iswdigit[alt_flags_invalid]");
    // ntdll!iswgraph
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswgraph(FromBits<std::uint16_t>(1ULL)), 0x0ULL, false, 0x0U, "iswgraph[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswgraph(FromBits<std::uint16_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "iswgraph[alt_flags_invalid]");
    // ntdll!iswlower
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswlower(FromBits<std::uint16_t>(1ULL)), 0x0ULL, false, 0x0U, "iswlower[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswlower(FromBits<std::uint16_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "iswlower[alt_flags_invalid]");
    // ntdll!iswprint
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswprint(FromBits<std::uint16_t>(1ULL)), 0x0ULL, false, 0x0U, "iswprint[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswprint(FromBits<std::uint16_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "iswprint[alt_flags_invalid]");
    // ntdll!iswspace
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswspace(FromBits<std::uint16_t>(1ULL)), 0x0ULL, false, 0x0U, "iswspace[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswspace(FromBits<std::uint16_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "iswspace[alt_flags_invalid]");
}

TEST(Func_Cap3_NtDll, Group_16)
{
    RaiiBank bank;
    // ntdll!iswxdigit
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswxdigit(FromBits<std::uint16_t>(1ULL)), 0x0ULL, false, 0x0U, "iswxdigit[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeiswxdigit(FromBits<std::uint16_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "iswxdigit[alt_flags_invalid]");
    // ntdll!isxdigit
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisxdigit(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "isxdigit[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokeisxdigit(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "isxdigit[alt_flags_invalid]");
    // ntdll!labs
    bank.ResetError();
    ExpectExactOutcome(NT::Invokelabs(FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "labs[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokelabs(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x7FFFFFFFULL, false, 0x0U, "labs[alt_flags_invalid]");
    // ntdll!memchr
    bank.ResetError();
    ExpectExactOutcome(NT::Invokememchr(bank.Scratch<const void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "memchr[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokememchr(FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "memchr[null_zero]");
    // ntdll!memcmp
    bank.ResetError();
    ExpectExactOutcome(NT::Invokememcmp(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x0U, "memcmp[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokememcmp(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x0U, "memcmp[invalid_handle_scratch]");
    // ntdll!memcpy
    bank.ResetError();
    ExpectExactOutcome(NT::Invokememcpy(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x0U, "memcpy[null_zero]");
    // ntdll!memcpy_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invokememcpy_s(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U), FromBits<std::uint64_t>(256ULL)), 0x22ULL, false, 0x0U, "memcpy_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokememcpy_s(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(0ULL), bank.Scratch<const void*>(2U), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x0U, "memcpy_s[invalid_handle_scratch]");
    // ntdll!memset
    bank.ResetError();
    ExpectExactOutcome(NT::Invokememset(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "memset[null_zero]");
    // ntdll!strcat_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrcat_s(FromBits<char*>(0ULL), FromBits<SizeT>(0ULL), bank.SampleAnsiBuf<const char*>()), 0x16ULL, false, 0x0U, "strcat_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrcat_s(bank.Scratch<char*>(0U), FromBits<SizeT>(0ULL), bank.EmptyAnsiBuf<const char*>()), 0x16ULL, false, 0x0U, "strcat_s[invalid_handle_scratch]");
    // ntdll!strchr
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrchr(bank.EmptyAnsiBuf<const char*>(), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "strchr[alt_flags_1]");
    // ntdll!strcmp
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrcmp(bank.SampleAnsiBuf<const char*>(), bank.SampleAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "strcmp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrcmp(bank.EmptyAnsiBuf<const char*>(), bank.EmptyAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "strcmp[invalid_handle_scratch]");
    // ntdll!strcpy_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrcpy_s(FromBits<char*>(0ULL), FromBits<SizeT>(0ULL), bank.SampleAnsiBuf<const char*>()), 0x16ULL, false, 0x0U, "strcpy_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrcpy_s(bank.Scratch<char*>(0U), FromBits<SizeT>(0ULL), bank.EmptyAnsiBuf<const char*>()), 0x16ULL, false, 0x0U, "strcpy_s[invalid_handle_scratch]");
    // ntdll!strcspn
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrcspn(bank.SampleAnsiBuf<const char*>(), bank.SampleAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "strcspn[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrcspn(bank.EmptyAnsiBuf<const char*>(), bank.EmptyAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "strcspn[invalid_handle_scratch]");
    // ntdll!strlen
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrlen(bank.SampleAnsiBuf<const char*>()), 0x3ULL, false, 0x0U, "strlen[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrlen(bank.EmptyAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "strlen[invalid_handle_scratch]");
    // ntdll!strncat
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrncat(FromBits<const std::uint64_t*>(0ULL), FromBits<const std::uint64_t*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "strncat[null_zero]");
    // ntdll!strncat_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrncat_s(FromBits<char*>(0ULL), FromBits<SizeT>(0ULL), bank.SampleAnsiBuf<const char*>(), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "strncat_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrncat_s(bank.Scratch<char*>(0U), FromBits<SizeT>(0ULL), bank.EmptyAnsiBuf<const char*>(), FromBits<SizeT>(0ULL)), 0x16ULL, false, 0x0U, "strncat_s[invalid_handle_scratch]");
    // ntdll!strncmp
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrncmp(bank.SampleAnsiBuf<const char*>(), bank.SampleAnsiBuf<const char*>(), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "strncmp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrncmp(bank.EmptyAnsiBuf<const char*>(), bank.EmptyAnsiBuf<const char*>(), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "strncmp[invalid_handle_scratch]");
    // ntdll!strncpy
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrncpy(FromBits<ULongPtr>(0ULL), bank.Scratch<void*>(1U), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "strncpy[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrncpy(FromBits<ULongPtr>(0ULL), FromBits<void*>(0ULL), FromBits<ULongPtr>(0ULL)), 0x0ULL, false, 0x0U, "strncpy[null_zero]");
    // ntdll!strncpy_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrncpy_s(FromBits<char*>(0ULL), FromBits<SizeT>(0ULL), bank.SampleAnsiBuf<const char*>(), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "strncpy_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrncpy_s(bank.Scratch<char*>(0U), FromBits<SizeT>(0ULL), bank.EmptyAnsiBuf<const char*>(), FromBits<SizeT>(0ULL)), 0x16ULL, false, 0x0U, "strncpy_s[invalid_handle_scratch]");
    // ntdll!strnlen
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrnlen(bank.Scratch<char*>(0U), FromBits<SizeT>(256ULL)), 0x0ULL, false, 0x0U, "strnlen[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrnlen(bank.Scratch<char*>(0U), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "strnlen[invalid_handle_scratch]");
    // ntdll!strpbrk
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrpbrk(bank.Scratch<char*>(0U), bank.SampleAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "strpbrk[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrpbrk(bank.Scratch<char*>(0U), bank.EmptyAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "strpbrk[invalid_handle_scratch]");
    // ntdll!strrchr
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrrchr(bank.EmptyAnsiBuf<const char*>(), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "strrchr[alt_flags_1]");
    // ntdll!strspn
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrspn(bank.SampleAnsiBuf<const char*>(), bank.SampleAnsiBuf<const char*>()), 0x3ULL, false, 0x0U, "strspn[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrspn(bank.EmptyAnsiBuf<const char*>(), bank.EmptyAnsiBuf<const char*>()), 0x0ULL, false, 0x0U, "strspn[invalid_handle_scratch]");
    // ntdll!strtok_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrtok_s(FromBits<char*>(0ULL), bank.SampleAnsiBuf<const char*>(), FromBits<char**>(0ULL)), 0x0ULL, false, 0x0U, "strtok_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrtok_s(FromBits<char*>(0ULL), FromBits<const char*>(0ULL), FromBits<char**>(0ULL)), 0x0ULL, false, 0x0U, "strtok_s[null_zero]");
    // ntdll!strtol
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrtol(bank.SampleAnsiBuf<const char*>(), FromBits<char**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x7BULL, false, 0x0U, "strtol[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrtol(FromBits<const char*>(0ULL), FromBits<char**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "strtol[null_zero]");
}

TEST(Func_Cap3_NtDll, Group_17)
{
    RaiiBank bank;
    // ntdll!strtoul
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrtoul(bank.SampleAnsiBuf<const char*>(), FromBits<char**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x7BULL, false, 0x0U, "strtoul[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokestrtoul(FromBits<const char*>(0ULL), FromBits<char**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "strtoul[null_zero]");
    // ntdll!tolower
    bank.ResetError();
    ExpectExactOutcome(NT::Invoketolower(FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "tolower[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoketolower(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x7FFFFFFFULL, false, 0x0U, "tolower[alt_flags_invalid]");
    // ntdll!toupper
    bank.ResetError();
    ExpectExactOutcome(NT::Invoketoupper(FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "toupper[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoketoupper(FromBits<std::int32_t>(0x7FFFFFFFULL)), 0x9FULL, false, 0x0U, "toupper[alt_flags_invalid]");
    // ntdll!towlower
    bank.ResetError();
    ExpectExactOutcome(NT::Invoketowlower(FromBits<std::uint16_t>(1ULL)), 0x1ULL, false, 0x0U, "towlower[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoketowlower(FromBits<std::uint16_t>(0x7FFFFFFFULL)), 0xFFFFULL, false, 0x0U, "towlower[alt_flags_invalid]");
    // ntdll!towupper
    bank.ResetError();
    ExpectExactOutcome(NT::Invoketowupper(FromBits<std::uint16_t>(1ULL)), 0x1ULL, false, 0x0U, "towupper[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invoketowupper(FromBits<std::uint16_t>(0x7FFFFFFFULL)), 0xFFFFULL, false, 0x0U, "towupper[alt_flags_invalid]");
    // ntdll!wcscat_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcscat_s(FromBits<wchar_t*>(0ULL), FromBits<SizeT>(0ULL), bank.SampleWideBuf<const wchar_t*>()), 0x16ULL, false, 0x0U, "wcscat_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcscat_s(bank.Scratch<wchar_t*>(0U), FromBits<SizeT>(0ULL), bank.EmptyWideBuf<const wchar_t*>()), 0x16ULL, false, 0x0U, "wcscat_s[invalid_handle_scratch]");
    // ntdll!wcschr
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcschr(bank.Scratch<wchar_t*>(0U), FromBits<wchar_t>(1ULL)), 0x0ULL, false, 0x0U, "wcschr[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcschr(bank.Scratch<wchar_t*>(0U), FromBits<wchar_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "wcschr[alt_flags_invalid]");
    // ntdll!wcscmp
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcscmp(bank.SampleWideBuf<const wchar_t*>(), bank.SampleWideBuf<const wchar_t*>()), 0x0ULL, false, 0x0U, "wcscmp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcscmp(bank.EmptyWideBuf<const wchar_t*>(), bank.EmptyWideBuf<const wchar_t*>()), 0x0ULL, false, 0x0U, "wcscmp[invalid_handle_scratch]");
    // ntdll!wcscpy_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcscpy_s(FromBits<wchar_t*>(0ULL), FromBits<SizeT>(0ULL), bank.SampleWideBuf<const wchar_t*>()), 0x16ULL, false, 0x0U, "wcscpy_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcscpy_s(bank.Scratch<wchar_t*>(0U), FromBits<SizeT>(0ULL), bank.EmptyWideBuf<const wchar_t*>()), 0x16ULL, false, 0x0U, "wcscpy_s[invalid_handle_scratch]");
    // ntdll!wcscspn
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcscspn(bank.SampleWideBuf<const wchar_t*>(), bank.Scratch<wchar_t*>(1U)), 0x3ULL, false, 0x0U, "wcscspn[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcscspn(bank.EmptyWideBuf<const wchar_t*>(), bank.Scratch<wchar_t*>(1U)), 0x0ULL, false, 0x0U, "wcscspn[invalid_handle_scratch]");
    // ntdll!wcslen
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcslen(bank.SampleWideBuf<const wchar_t*>()), 0x3ULL, false, 0x0U, "wcslen[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcslen(bank.EmptyWideBuf<const wchar_t*>()), 0x0ULL, false, 0x0U, "wcslen[invalid_handle_scratch]");
    // ntdll!wcsncat_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcsncat_s(FromBits<wchar_t*>(0ULL), FromBits<SizeT>(0ULL), bank.SampleWideBuf<const wchar_t*>(), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "wcsncat_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcsncat_s(bank.Scratch<wchar_t*>(0U), FromBits<SizeT>(0ULL), bank.EmptyWideBuf<const wchar_t*>(), FromBits<SizeT>(0ULL)), 0x16ULL, false, 0x0U, "wcsncat_s[invalid_handle_scratch]");
    // ntdll!wcsncmp
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcsncmp(bank.SampleWideBuf<const wchar_t*>(), bank.SampleWideBuf<const wchar_t*>(), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "wcsncmp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcsncmp(bank.EmptyWideBuf<const wchar_t*>(), bank.EmptyWideBuf<const wchar_t*>(), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "wcsncmp[invalid_handle_scratch]");
    // ntdll!wcsncpy
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcsncpy(FromBits<wchar_t*>(0ULL), bank.SampleWideBuf<const wchar_t*>(), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x0U, "wcsncpy[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcsncpy(FromBits<wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x0U, "wcsncpy[null_zero]");
    // ntdll!wcsncpy_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcsncpy_s(FromBits<wchar_t*>(0ULL), FromBits<SizeT>(0ULL), bank.SampleWideBuf<const wchar_t*>(), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "wcsncpy_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcsncpy_s(bank.Scratch<wchar_t*>(0U), FromBits<SizeT>(0ULL), bank.EmptyWideBuf<const wchar_t*>(), FromBits<SizeT>(0ULL)), 0x16ULL, false, 0x0U, "wcsncpy_s[invalid_handle_scratch]");
    // ntdll!wcsnlen
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcsnlen(bank.Scratch<wchar_t*>(0U), FromBits<SizeT>(256ULL)), 0x0ULL, false, 0x0U, "wcsnlen[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcsnlen(bank.Scratch<wchar_t*>(0U), FromBits<SizeT>(0ULL)), 0x0ULL, false, 0x0U, "wcsnlen[invalid_handle_scratch]");
    // ntdll!wcspbrk
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcspbrk(bank.SampleWideBuf<const wchar_t*>(), bank.Scratch<wchar_t*>(1U)), 0x0ULL, false, 0x0U, "wcspbrk[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcspbrk(bank.EmptyWideBuf<const wchar_t*>(), bank.Scratch<wchar_t*>(1U)), 0x0ULL, false, 0x0U, "wcspbrk[invalid_handle_scratch]");
    // ntdll!wcsrchr
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcsrchr(bank.Scratch<wchar_t*>(0U), FromBits<wchar_t>(1ULL)), 0x0ULL, false, 0x0U, "wcsrchr[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcsrchr(bank.Scratch<wchar_t*>(0U), FromBits<wchar_t>(0x7FFFFFFFULL)), 0x0ULL, false, 0x0U, "wcsrchr[alt_flags_invalid]");
    // ntdll!wcsspn
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcsspn(bank.SampleWideBuf<const wchar_t*>(), bank.Scratch<wchar_t*>(1U)), 0x0ULL, false, 0x0U, "wcsspn[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcsspn(bank.EmptyWideBuf<const wchar_t*>(), bank.Scratch<wchar_t*>(1U)), 0x0ULL, false, 0x0U, "wcsspn[invalid_handle_scratch]");
    // ntdll!wcstok_s
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcstok_s(FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t**>(0ULL)), 0x0ULL, false, 0x0U, "wcstok_s[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcstok_s(FromBits<wchar_t*>(1ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t**>(0ULL)), 0x0ULL, false, 0x0U, "wcstok_s[arg0_one]");
    // ntdll!wcstol
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcstol(bank.SampleWideBuf<const wchar_t*>(), FromBits<wchar_t**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x7BULL, false, 0x0U, "wcstol[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcstol(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "wcstol[null_zero]");
    // ntdll!wcstombs
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcstombs(FromBits<char*>(0ULL), bank.SampleWideBuf<const wchar_t*>(), FromBits<std::uint64_t>(0ULL)), 0x3ULL, false, 0x0U, "wcstombs[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcstombs(bank.Scratch<char*>(0U), bank.SampleWideBuf<const wchar_t*>(), FromBits<std::uint64_t>(0ULL)), 0xFFFFFFFFFFFFFFFFULL, false, 0x0U, "wcstombs[sized_scratch_buf]");
    // ntdll!wcstoul
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcstoul(bank.SampleWideBuf<const wchar_t*>(), FromBits<wchar_t**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x7BULL, false, 0x0U, "wcstoul[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(NT::Invokewcstoul(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "wcstoul[null_zero]");
}

#endif // defined(_M_AMD64)
