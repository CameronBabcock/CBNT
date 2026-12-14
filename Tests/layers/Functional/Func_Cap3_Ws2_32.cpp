/// @file Func_Cap3_Ws2_32.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `ws2_32.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/Ws2_32Exports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::Ws2_32;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_Ws2_32, Group_01)
{
    RaiiBank bank;
    ScopedWsaInit wsaGuard;
    ASSERT_TRUE(wsaGuard.Valid());
    // ws2_32!FreeAddrInfoEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeAddrInfoEx(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "FreeAddrInfoEx[null_zero]");
    // ws2_32!FreeAddrInfoExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeAddrInfoExW(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "FreeAddrInfoExW[null_zero]");
    // ws2_32!FreeAddrInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeAddrInfoW(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "FreeAddrInfoW[null_zero]");
    // ws2_32!GetAddrInfoExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAddrInfoExA(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), bank.SizedStruct<const void*>(4U, 256U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<OVERLAPPED*>(7U), bank.Scratch<void*>(8U), bank.Scratch<HANDLE*>(9U)), 0x2726ULL, false, 0x2726U, "GetAddrInfoExA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAddrInfoExA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(1ULL), InvalidGuidPtr<GUID*>(), bank.Scratch<const void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<OVERLAPPED*>(7U), bank.Scratch<void*>(8U), bank.Scratch<HANDLE*>(9U)), 0x2726ULL, false, 0x2726U, "GetAddrInfoExA[alt_flags_1]");
    // ws2_32!GetAddrInfoExCancel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAddrInfoExCancel(FromBits<HANDLE*>(0ULL)), 0x6ULL, false, 0x0U, "GetAddrInfoExCancel[null_zero]");
    // ws2_32!GetAddrInfoExOverlappedResult
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAddrInfoExOverlappedResult(bank.Scratch<OVERLAPPED*>(0U)), 0x0ULL, false, 0x0U, "GetAddrInfoExOverlappedResult[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAddrInfoExOverlappedResult(FromBits<OVERLAPPED*>(0ULL)), 0x2726ULL, false, 0x0U, "GetAddrInfoExOverlappedResult[null_zero]");
    // ws2_32!GetAddrInfoExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAddrInfoExW(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), bank.SizedStruct<const void*>(4U, 256U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<OVERLAPPED*>(7U), bank.Scratch<void*>(8U), bank.Scratch<HANDLE*>(9U)), 0x2726ULL, false, 0x2726U, "GetAddrInfoExW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAddrInfoExW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL), InvalidGuidPtr<GUID*>(), bank.Scratch<const void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<OVERLAPPED*>(7U), bank.Scratch<void*>(8U), bank.Scratch<HANDLE*>(9U)), 0x2726ULL, false, 0x2726U, "GetAddrInfoExW[alt_flags_1]");
    // ws2_32!GetAddrInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAddrInfoW(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.SizedStruct<const void*>(2U, 256U), bank.Scratch<void*>(3U)), 0x277DULL, false, 0x277DU, "GetAddrInfoW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAddrInfoW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "GetAddrInfoW[invalid_handle_scratch]");
    // ws2_32!GetHostNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetHostNameW(bank.Scratch<wchar_t*>(0U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "GetHostNameW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetHostNameW(bank.Scratch<wchar_t*>(0U), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x271EU, "GetHostNameW[invalid_handle_scratch]");
    // ws2_32!GetNameInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNameInfoW(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::int32_t>(kScratchBytes), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<wchar_t*>(4U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x273FULL, false, 0x273FU, "GetNameInfoW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNameInfoW(bank.Scratch<const void*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(4U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x273FULL, false, 0x273FU, "GetNameInfoW[invalid_handle_scratch]");
    // ws2_32!InetNtopW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInetNtopW(FromBits<std::int32_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x273FU, "InetNtopW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInetNtopW(FromBits<std::int32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x273FU, "InetNtopW[calib_null_zero]");
    // ws2_32!InetPtonW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInetPtonW(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U)), 0xFFFFFFFFULL, false, 0x273FU, "InetPtonW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInetPtonW(FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x271EU, "InetPtonW[calib_null_zero]");
    // ws2_32!ProcessSocketNotifications
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcessSocketNotifications(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x57U, "ProcessSocketNotifications[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeProcessSocketNotifications(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x2726ULL, false, 0x2726U, "ProcessSocketNotifications[calib_invalid_handle_scratch]");
    // ws2_32!SetAddrInfoExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetAddrInfoExA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), FromBits<void*>(0ULL), FromBits<OVERLAPPED*>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE*>(0ULL)), 0x2AFCULL, false, 0x2AFCU, "SetAddrInfoExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetAddrInfoExA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), bank.Scratch<void*>(8U), bank.Scratch<OVERLAPPED*>(9U), bank.Scratch<void*>(10U), bank.Scratch<HANDLE*>(11U)), 0x2726ULL, false, 0x0U, "SetAddrInfoExA[invalid_handle_scratch]");
    // ws2_32!SetAddrInfoExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetAddrInfoExW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), FromBits<void*>(0ULL), FromBits<OVERLAPPED*>(0ULL), FromBits<void*>(0ULL), FromBits<HANDLE*>(0ULL)), 0x2AFCULL, false, 0x2AFCU, "SetAddrInfoExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetAddrInfoExW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<GUID*>(), bank.Scratch<void*>(8U), bank.Scratch<OVERLAPPED*>(9U), bank.Scratch<void*>(10U), bank.Scratch<HANDLE*>(11U)), 0x2726ULL, false, 0x0U, "SetAddrInfoExW[invalid_handle_scratch]");
    // ws2_32!WPUCompleteOverlappedRequest
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWPUCompleteOverlappedRequest(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.SizedStruct<void*>(1U, 64U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<std::int32_t*>(4U, 64U)), 0xFFFFFFFFULL, false, 0x0U, "WPUCompleteOverlappedRequest[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWPUCompleteOverlappedRequest(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(16ULL), bank.SizedStruct<std::int32_t*>(4U, 32U)), 0xFFFFFFFFULL, false, 0x0U, "WPUCompleteOverlappedRequest[calib_inv_h_sized32]");
    // ws2_32!WPUGetProviderPathEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWPUGetProviderPathEx(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::int32_t*>(2U, kScratchBytes), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0xFFFFFFFFULL, false, 0x0U, "WPUGetProviderPathEx[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWPUGetProviderPathEx(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::int32_t*>(2U, 0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0xFFFFFFFFULL, false, 0x0U, "WPUGetProviderPathEx[invalid_handle_scratch]");
    // ws2_32!WSAAccept
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWSAAccept(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::int32_t*>(2U, 0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSAAccept[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWSAAccept(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), bank.OutLen<std::int32_t*>(2U, 0ULL), bank.Scratch<void*>(3U), FromBits<std::uintptr_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSAAccept[invalid_handle_scratch]");
    // ws2_32!WSAAddressToStringA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAAddressToStringA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xFFFFFFFFULL, false, 0x2726U, "WSAAddressToStringA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAAddressToStringA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<char*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xFFFFFFFFULL, false, 0x2726U, "WSAAddressToStringA[invalid_handle_scratch]");
    // ws2_32!WSAAddressToStringW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAAddressToStringW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xFFFFFFFFULL, false, 0x2726U, "WSAAddressToStringW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAAddressToStringW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<wchar_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0xFFFFFFFFULL, false, 0x2726U, "WSAAddressToStringW[invalid_handle_scratch]");
    // ws2_32!WSAAdvertiseProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAAdvertiseProvider(InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x2726U, "WSAAdvertiseProvider[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAAdvertiseProvider(InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(1U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAAdvertiseProvider[invalid_handle_scratch]");
    // ws2_32!WSACancelBlockingCall
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSACancelBlockingCall(), 0xFFFFFFFFULL, false, 0x273DU, "WSACancelBlockingCall[zero_arg_idempotent]");
    // ws2_32!WSAConnect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAConnect(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::int32_t>(kScratchBytes), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0xFFFFFFFFULL, false, 0x0U, "WSAConnect[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAConnect(FromBits<std::uintptr_t>(0ULL), bank.Scratch<const void*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0xFFFFFFFFULL, false, 0x0U, "WSAConnect[invalid_handle_scratch]");
    // ws2_32!WSAConnectByList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAConnectByList(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WSAConnectByList[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAConnectByList(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U), bank.Scratch<const void*>(6U), bank.Scratch<void*>(7U)), 0x0ULL, false, 0x0U, "WSAConnectByList[invalid_handle_scratch]");
    // ws2_32!WSAConnectByNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAConnectByNameA(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WSAConnectByNameA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAConnectByNameA(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<void*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.Scratch<void*>(6U), bank.Scratch<const void*>(7U), bank.Scratch<void*>(8U)), 0x0ULL, false, 0x0U, "WSAConnectByNameA[invalid_handle_scratch]");
}

TEST(Func_Cap3_Ws2_32, Group_02)
{
    RaiiBank bank;
    ScopedWsaInit wsaGuard;
    ASSERT_TRUE(wsaGuard.Valid());
    // ws2_32!WSAConnectByNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAConnectByNameW(FromBits<std::uintptr_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WSAConnectByNameW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAConnectByNameW(FromBits<std::uintptr_t>(0ULL), bank.Scratch<wchar_t*>(1U), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<void*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL), bank.Scratch<void*>(6U), bank.Scratch<const void*>(7U), bank.Scratch<void*>(8U)), 0x0ULL, false, 0x0U, "WSAConnectByNameW[invalid_handle_scratch]");
    // ws2_32!WSADuplicateSocketA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSADuplicateSocketA(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0xFFFFFFFFULL, false, 0x0U, "WSADuplicateSocketA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSADuplicateSocketA(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0xFFFFFFFFULL, false, 0x0U, "WSADuplicateSocketA[invalid_handle_scratch]");
    // ws2_32!WSADuplicateSocketW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSADuplicateSocketW(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0xFFFFFFFFULL, false, 0x0U, "WSADuplicateSocketW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSADuplicateSocketW(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0xFFFFFFFFULL, false, 0x0U, "WSADuplicateSocketW[invalid_handle_scratch]");
    // ws2_32!WSAEnumNetworkEvents
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAEnumNetworkEvents(FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xFFFFFFFFULL, false, 0x0U, "WSAEnumNetworkEvents[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAEnumNetworkEvents(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xFFFFFFFFULL, false, 0x0U, "WSAEnumNetworkEvents[invalid_handle_scratch]");
    // ws2_32!WSAGetOverlappedResult
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAGetOverlappedResult(FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x0U, "WSAGetOverlappedResult[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAGetOverlappedResult(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x0U, "WSAGetOverlappedResult[invalid_handle_scratch]");
    // ws2_32!WSAGetQOSByName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAGetQOSByName(FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x2736U, "WSAGetQOSByName[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAGetQOSByName(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x2736U, "WSAGetQOSByName[invalid_handle_scratch]");
    // ws2_32!WSAHtonl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAHtonl(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSAHtonl[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAHtonl(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSAHtonl[invalid_handle_scratch]");
    // ws2_32!WSAHtons
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAHtons(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint16_t>(1ULL), bank.Scratch<std::uint16_t*>(2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSAHtons[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAHtons(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint16_t>(0ULL), bank.Scratch<std::uint16_t*>(2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSAHtons[invalid_handle_scratch]");
    // ws2_32!WSAInstallServiceClassA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAInstallServiceClassA(bank.Scratch<void*>(0U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAInstallServiceClassA[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAInstallServiceClassA(FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x2726U, "WSAInstallServiceClassA[null_zero]");
    // ws2_32!WSAInstallServiceClassW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAInstallServiceClassW(bank.Scratch<void*>(0U)), 0xFFFFFFFFULL, false, 0x57U, "WSAInstallServiceClassW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAInstallServiceClassW(FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x2726U, "WSAInstallServiceClassW[null_zero]");
    // ws2_32!WSAIoctl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAIoctl(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x2736U, "WSAIoctl[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAIoctl(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U)), 0xFFFFFFFFULL, false, 0x2736U, "WSAIoctl[invalid_handle_scratch]");
    // ws2_32!WSAIsBlocking
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAIsBlocking(), 0x0ULL, false, 0x0U, "WSAIsBlocking[calib_zero_arg]");
    // ws2_32!WSAJoinLeaf
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWSAJoinLeaf(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::int32_t>(kScratchBytes), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSAJoinLeaf[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWSAJoinLeaf(FromBits<std::uintptr_t>(0ULL), bank.Scratch<const void*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSAJoinLeaf[invalid_handle_scratch]");
    // ws2_32!WSALookupServiceBeginA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSALookupServiceBeginA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<HANDLE*>(2U)), 0xFFFFFFFFULL, false, 0x57U, "WSALookupServiceBeginA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSALookupServiceBeginA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<HANDLE*>(2U)), 0xFFFFFFFFULL, false, 0x57U, "WSALookupServiceBeginA[invalid_handle_scratch]");
    // ws2_32!WSALookupServiceBeginW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSALookupServiceBeginW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<HANDLE*>(2U)), 0xFFFFFFFFULL, false, 0x57U, "WSALookupServiceBeginW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSALookupServiceBeginW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<HANDLE*>(2U)), 0xFFFFFFFFULL, false, 0x57U, "WSALookupServiceBeginW[invalid_handle_scratch]");
    // ws2_32!WSALookupServiceEnd
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSALookupServiceEnd(FromBits<HANDLE>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "WSALookupServiceEnd[null_zero]");
    // ws2_32!WSALookupServiceNextA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSALookupServiceNextA(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x271EU, "WSALookupServiceNextA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSALookupServiceNextA(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void*>(3U)), 0xFFFFFFFFULL, false, 0x271EU, "WSALookupServiceNextA[invalid_handle_scratch]");
    // ws2_32!WSALookupServiceNextW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSALookupServiceNextW(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x271EU, "WSALookupServiceNextW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSALookupServiceNextW(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<void*>(3U)), 0xFFFFFFFFULL, false, 0x271EU, "WSALookupServiceNextW[invalid_handle_scratch]");
    // ws2_32!WSANSPIoctl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSANSPIoctl(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x2726U, "WSANSPIoctl[null_zero]");
    // ws2_32!WSANtohl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSANtohl(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSANtohl[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSANtohl(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSANtohl[invalid_handle_scratch]");
    // ws2_32!WSANtohs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSANtohs(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint16_t>(1ULL), bank.Scratch<std::uint16_t*>(2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSANtohs[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSANtohs(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint16_t>(0ULL), bank.Scratch<std::uint16_t*>(2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSANtohs[invalid_handle_scratch]");
    // ws2_32!WSAPoll
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAPoll(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x2736U, "WSAPoll[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAPoll(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x2726U, "WSAPoll[invalid_handle_scratch]");
    // ws2_32!WSAProviderCompleteAsyncCall
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAProviderCompleteAsyncCall(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x277CU, "WSAProviderCompleteAsyncCall[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAProviderCompleteAsyncCall(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x277CU, "WSAProviderCompleteAsyncCall[invalid_handle_scratch]");
    // ws2_32!WSAProviderConfigChange
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAProviderConfigChange(FromBits<HANDLE*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x271EU, "WSAProviderConfigChange[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAProviderConfigChange(FromBits<HANDLE*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0xFFFFFFFFULL, false, 0x271EU, "WSAProviderConfigChange[null_first_out_scratch]");
    // ws2_32!WSARecv
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSARecv(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x2736U, "WSARecv[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSARecv(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0xFFFFFFFFULL, false, 0x2736U, "WSARecv[invalid_handle_scratch]");
}

TEST(Func_Cap3_Ws2_32, Group_03)
{
    RaiiBank bank;
    ScopedWsaInit wsaGuard;
    ASSERT_TRUE(wsaGuard.Valid());
    // ws2_32!WSARecvDisconnect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSARecvDisconnect(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x2736U, "WSARecvDisconnect[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSARecvDisconnect(FromBits<std::uintptr_t>(1ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x2736U, "WSARecvDisconnect[null_ptr_flag1]");
    // ws2_32!WSARecvFrom
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSARecvFrom(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::int32_t*>(6U, 0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x2736U, "WSARecvFrom[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSARecvFrom(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), bank.OutLen<std::int32_t*>(6U, 0ULL), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U)), 0xFFFFFFFFULL, false, 0x2736U, "WSARecvFrom[invalid_handle_scratch]");
    // ws2_32!WSARemoveServiceClass
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSARemoveServiceClass(FromBits<GUID*>(0ULL)), 0xFFFFFFFFULL, false, 0x2726U, "WSARemoveServiceClass[null_zero]");
    // ws2_32!WSAResetEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAResetEvent(FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "WSAResetEvent[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAResetEvent(InvalidHandle<void*>()), 0x0ULL, false, 0x6U, "WSAResetEvent[calib_invalid_handle_zero]");
    // ws2_32!WSASendDisconnect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSASendDisconnect(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x2736U, "WSASendDisconnect[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSASendDisconnect(FromBits<std::uintptr_t>(1ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x2736U, "WSASendDisconnect[null_ptr_flag1]");
    // ws2_32!WSASendMsg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSASendMsg(InvalidHandle<std::uintptr_t>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x2736U, "WSASendMsg[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSASendMsg(InvalidHandle<std::uintptr_t>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0xFFFFFFFFULL, false, 0x2736U, "WSASendMsg[invalid_handle_scratch]");
    // ws2_32!WSASendTo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSASendTo(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x2736U, "WSASendTo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSASendTo(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(5U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U)), 0xFFFFFFFFULL, false, 0x2736U, "WSASendTo[invalid_handle_scratch]");
    // ws2_32!WSASetBlockingHook
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWSASetBlockingHook(FromBits<void*>(0ULL)), { 0x0ULL, 0x10000ULL }, "WSASetBlockingHook[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWSASetBlockingHook(FromBits<void*>(0ULL)), { 0x0ULL, 0x10000ULL }, "WSASetBlockingHook[null_zero]");
    // ws2_32!WSASetEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSASetEvent(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x6U, "WSASetEvent[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSASetEvent(FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "WSASetEvent[null_zero]");
    // ws2_32!WSASetServiceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSASetServiceA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x276CU, "WSASetServiceA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSASetServiceA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x276CU, "WSASetServiceA[invalid_handle_scratch]");
    // ws2_32!WSASetServiceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSASetServiceW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x276CU, "WSASetServiceW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSASetServiceW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x276CU, "WSASetServiceW[invalid_handle_scratch]");
    // ws2_32!WSASocketA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWSASocketA(FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSASocketA[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWSASocketA(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSASocketA[invalid_handle_scratch]");
    // ws2_32!WSAStringToAddressA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAStringToAddressA(FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::int32_t*>(4U, 0ULL)), 0xFFFFFFFFULL, false, 0x271EU, "WSAStringToAddressA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAStringToAddressA(bank.Scratch<char*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::int32_t*>(4U, 0ULL)), 0xFFFFFFFFULL, false, 0x2726U, "WSAStringToAddressA[invalid_handle_scratch]");
    // ws2_32!WSAStringToAddressW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAStringToAddressW(FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::int32_t*>(4U, 0ULL)), 0xFFFFFFFFULL, false, 0x2726U, "WSAStringToAddressW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAStringToAddressW(bank.Scratch<wchar_t*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.OutLen<std::int32_t*>(4U, 0ULL)), 0xFFFFFFFFULL, false, 0x2726U, "WSAStringToAddressW[invalid_handle_scratch]");
    // ws2_32!WSAUnadvertiseProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAUnadvertiseProvider(InvalidGuidPtr<const GUID*>()), 0xFFFFFFFFULL, false, 0x277CU, "WSAUnadvertiseProvider[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSAUnadvertiseProvider(FromBits<const GUID*>(1ULL)), 0xFFFFFFFFULL, false, 0x277CU, "WSAUnadvertiseProvider[arg0_one]");
    // ws2_32!WSAUnhookBlockingHook
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWSAUnhookBlockingHook(), { 0x0ULL, 0xFFFFFFFFULL }, "WSAUnhookBlockingHook[zero_arg_idempotent]");
    // ws2_32!WSApSetPostRoutine
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSApSetPostRoutine(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "WSApSetPostRoutine[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSApSetPostRoutine(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WSApSetPostRoutine[null_zero]");
    // ws2_32!WSCDeinstallProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCDeinstallProvider(FromBits<GUID*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCDeinstallProvider[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCDeinstallProvider(FromBits<GUID*>(0ULL), bank.Scratch<std::int32_t*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "WSCDeinstallProvider[null_first_out_scratch]");
    // ws2_32!WSCDeinstallProvider32
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCDeinstallProvider32(FromBits<GUID*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCDeinstallProvider32[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCDeinstallProvider32(FromBits<GUID*>(0ULL), bank.Scratch<std::int32_t*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "WSCDeinstallProvider32[null_first_out_scratch]");
#else
    { const auto missing = API::ResolveWSCDeinstallProvider32(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ws2_32!WSCDeinstallProviderEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCDeinstallProviderEx(FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::uintptr_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCDeinstallProviderEx[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCDeinstallProviderEx(FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::uintptr_t>(2ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCDeinstallProviderEx[null_ptr_flag2]");
    // ws2_32!WSCGetApplicationCategory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCGetApplicationCategory(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.OutLen<std::int32_t*>(5U, 0ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetApplicationCategory[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCGetApplicationCategory(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::int32_t*>(5U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetApplicationCategory[calib_empty_str]");
    // ws2_32!WSCGetProviderInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCGetProviderInfo(FromBits<GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), bank.OutLen<std::size_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::int32_t*>(5U, 0ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCGetProviderInfo(InvalidHandle<GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), bank.OutLen<std::size_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(5U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderInfo[calib_invalid_handle_scratch]");
    // ws2_32!WSCGetProviderInfo32
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCGetProviderInfo32(InvalidHandle<GUID*>(), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), bank.OutLen<std::size_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(5U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderInfo32[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCGetProviderInfo32(InvalidHandle<GUID*>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderInfo32[calib_invalid_handle_zero]");
#else
    { const auto missing = API::ResolveWSCGetProviderInfo32(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ws2_32!WSCGetProviderPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCGetProviderPath(FromBits<GUID*>(0ULL), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::int32_t*>(2U, 0ULL), bank.OutLen<std::int32_t*>(3U, 0ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderPath[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCGetProviderPath(InvalidHandle<GUID*>(), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::int32_t*>(2U, 0ULL), bank.Scratch<std::int32_t*>(3U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderPath[calib_invalid_handle_scratch]");
    // ws2_32!WSCGetProviderPath32
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCGetProviderPath32(InvalidHandle<void*>(), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::int32_t*>(2U, 0ULL), bank.Scratch<std::int32_t*>(3U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderPath32[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCGetProviderPath32(InvalidHandle<void*>(), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderPath32[calib_invalid_handle_zero]");
#else
    { const auto missing = API::ResolveWSCGetProviderPath32(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
}

TEST(Func_Cap3_Ws2_32, Group_04)
{
    RaiiBank bank;
    ScopedWsaInit wsaGuard;
    ASSERT_TRUE(wsaGuard.Valid());
    // ws2_32!WSCInstallProviderAndChains64_32
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCInstallProviderAndChains64_32(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x2726ULL, false, 0x0U, "WSCInstallProviderAndChains64_32[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCInstallProviderAndChains64_32(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(7U), bank.Scratch<std::int32_t*>(8U)), 0xFFFFFFFFULL, false, 0x0U, "WSCInstallProviderAndChains64_32[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveWSCInstallProviderAndChains64_32(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ws2_32!WSCInstallProviderEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCInstallProviderEx(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(6U)), 0xFFFFFFFFULL, false, 0x0U, "WSCInstallProviderEx[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCInstallProviderEx(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(6U)), 0xFFFFFFFFULL, false, 0x0U, "WSCInstallProviderEx[invalid_handle_scratch]");
    // ws2_32!WSCSetApplicationCategoryEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCSetApplicationCategoryEx(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<std::int32_t*>(6U), FromBits<std::uintptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCSetApplicationCategoryEx[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCSetApplicationCategoryEx(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<std::int32_t*>(6U), FromBits<std::uintptr_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCSetApplicationCategoryEx[alt_flags_1]");
    // ws2_32!WSCSetProviderInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCSetProviderInfo(FromBits<GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCSetProviderInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCSetProviderInfo(InvalidHandle<GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(5U)), 0xFFFFFFFFULL, false, 0x0U, "WSCSetProviderInfo[calib_invalid_handle_scratch]");
    // ws2_32!WSCSetProviderInfo32
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCSetProviderInfo32(FromBits<GUID*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCSetProviderInfo32[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCSetProviderInfo32(InvalidHandle<GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(5U)), 0xFFFFFFFFULL, false, 0x0U, "WSCSetProviderInfo32[calib_invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveWSCSetProviderInfo32(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ws2_32!WSCUnInstallNameSpace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCUnInstallNameSpace(FromBits<GUID*>(0ULL)), 0xFFFFFFFFULL, false, 0x271EU, "WSCUnInstallNameSpace[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCUnInstallNameSpace(FromBits<GUID*>(1ULL)), 0xFFFFFFFFULL, false, 0x271EU, "WSCUnInstallNameSpace[arg0_one]");
    // ws2_32!WSCUnInstallNameSpace32
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCUnInstallNameSpace32(FromBits<GUID*>(0ULL)), 0xFFFFFFFFULL, false, 0x271EU, "WSCUnInstallNameSpace32[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCUnInstallNameSpace32(FromBits<GUID*>(1ULL)), 0xFFFFFFFFULL, false, 0x271EU, "WSCUnInstallNameSpace32[arg0_one]");
#else
    { const auto missing = API::ResolveWSCUnInstallNameSpace32(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ws2_32!WSCUnInstallNameSpaceEx2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCUnInstallNameSpaceEx2(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCUnInstallNameSpaceEx2[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCUnInstallNameSpaceEx2(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "WSCUnInstallNameSpaceEx2[null_zero]");
    // ws2_32!WSCUpdateProviderEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCUpdateProviderEx(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.SizedStruct<const std::uint16_t*>(5U, 256U)), 0xFFFFFFFFULL, false, 0x0U, "WSCUpdateProviderEx[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCUpdateProviderEx(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<const std::uint16_t*>(5U)), 0xFFFFFFFFULL, false, 0x0U, "WSCUpdateProviderEx[alt_flags_1]");
    // ws2_32!WSCWriteProviderOrder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCWriteProviderOrder(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL)), 0x2726ULL, false, 0x0U, "WSCWriteProviderOrder[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCWriteProviderOrder(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL)), 0x2726ULL, false, 0x0U, "WSCWriteProviderOrder[invalid_handle_scratch]");
    // ws2_32!WSCWriteProviderOrder32
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCWriteProviderOrder32(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL)), 0x2726ULL, false, 0x0U, "WSCWriteProviderOrder32[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWSCWriteProviderOrder32(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL)), 0x2726ULL, false, 0x0U, "WSCWriteProviderOrder32[invalid_handle_scratch]");
#else
    { const auto missing = API::ResolveWSCWriteProviderOrder32(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ws2_32!WSCWriteProviderOrderEx
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWSCWriteProviderOrderEx(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSCWriteProviderOrderEx[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWSCWriteProviderOrderEx(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSCWriteProviderOrderEx[calib_null_zero]");
    // ws2_32!WahCloseApcHelper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahCloseApcHelper(FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "WahCloseApcHelper[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahCloseApcHelper(FromBits<std::uintptr_t>(1ULL)), 0x57ULL, false, 0x0U, "WahCloseApcHelper[null_ptr_flag1]");
    // ws2_32!WahCloseHandleHelper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahCloseHandleHelper(FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "WahCloseHandleHelper[null_zero]");
    // ws2_32!WahCloseNotificationHandleHelper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahCloseNotificationHandleHelper(FromBits<const std::uint16_t*>(0ULL)), 0x57ULL, false, 0x0U, "WahCloseNotificationHandleHelper[calib_null_zero]");
    // ws2_32!WahCloseSocketHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahCloseSocketHandle(FromBits<HANDLE*>(0ULL), FromBits<HANDLE>(0ULL)), 0x57ULL, false, 0x0U, "WahCloseSocketHandle[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahCloseSocketHandle(FromBits<HANDLE*>(0ULL), FromBits<HANDLE>(1ULL)), 0x57ULL, false, 0x0U, "WahCloseSocketHandle[null_first_out_flag1]");
    // ws2_32!WahCloseThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahCloseThread(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "WahCloseThread[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahCloseThread(FromBits<std::uintptr_t>(1ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "WahCloseThread[null_ptr_flag1]");
    // ws2_32!WahCompleteRequest
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahCompleteRequest(FromBits<HANDLE*>(0ULL), bank.LiveFile<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "WahCompleteRequest[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahCompleteRequest(bank.Scratch<HANDLE*>(0U), InvalidHandle<HANDLE>(), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "WahCompleteRequest[invalid_handle_scratch]");
    // ws2_32!WahCreateNotificationHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahCreateNotificationHandle(bank.SizedStruct<const std::uint16_t*>(0U, 256U), bank.Scratch<HANDLE*>(1U)), 0x57ULL, false, 0x0U, "WahCreateNotificationHandle[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahCreateNotificationHandle(bank.Scratch<const std::uint16_t*>(0U), bank.Scratch<HANDLE*>(1U)), 0x57ULL, false, 0x0U, "WahCreateNotificationHandle[invalid_handle_scratch]");
    // ws2_32!WahCreateSocketHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahCreateSocketHandle(FromBits<HANDLE*>(1ULL), FromBits<HANDLE*>(0ULL)), 0x57ULL, false, 0x0U, "WahCreateSocketHandle[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahCreateSocketHandle(FromBits<HANDLE*>(2ULL), FromBits<HANDLE*>(0ULL)), 0x57ULL, false, 0x0U, "WahCreateSocketHandle[arg0_two]");
    // ws2_32!WahDisableNonIFSHandleSupport
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahDisableNonIFSHandleSupport(), 0x0ULL, false, 0x0U, "WahDisableNonIFSHandleSupport[zero_arg_idempotent]");
    // ws2_32!WahEnableNonIFSHandleSupport
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahEnableNonIFSHandleSupport(), 0x0ULL, false, 0x420U, "WahEnableNonIFSHandleSupport[zero_arg_idempotent]");
    // ws2_32!WahNotifyAllProcesses
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahNotifyAllProcesses(bank.SizedStruct<const std::uint16_t*>(0U, 256U)), 0x57ULL, false, 0x0U, "WahNotifyAllProcesses[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahNotifyAllProcesses(bank.Scratch<const std::uint16_t*>(0U)), 0x57ULL, false, 0x0U, "WahNotifyAllProcesses[invalid_handle_scratch]");
    // ws2_32!WahOpenApcHelper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahOpenApcHelper(bank.Scratch<std::uint64_t*>(0U)), 0x0ULL, false, 0x0U, "WahOpenApcHelper[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahOpenApcHelper(FromBits<std::uint64_t*>(0ULL)), 0x57ULL, false, 0x0U, "WahOpenApcHelper[calib_null_zero]");
    // ws2_32!WahOpenCurrentThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahOpenCurrentThread(FromBits<std::uintptr_t>(1ULL), bank.Scratch<HANDLE*>(1U)), 0x57ULL, false, 0x0U, "WahOpenCurrentThread[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahOpenCurrentThread(FromBits<std::uintptr_t>(0ULL), bank.Scratch<HANDLE*>(1U)), 0x57ULL, false, 0x0U, "WahOpenCurrentThread[invalid_handle_scratch]");
}

TEST(Func_Cap3_Ws2_32, Group_05)
{
    RaiiBank bank;
    ScopedWsaInit wsaGuard;
    ASSERT_TRUE(wsaGuard.Valid());
    // ws2_32!WahOpenHandleHelper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahOpenHandleHelper(FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "WahOpenHandleHelper[calib_null_zero]");
    // ws2_32!WahOpenNotificationHandleHelper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahOpenNotificationHandleHelper(bank.Scratch<void**>(0U)), 0x0ULL, false, 0x0U, "WahOpenNotificationHandleHelper[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahOpenNotificationHandleHelper(FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "WahOpenNotificationHandleHelper[calib_null_zero]");
    // ws2_32!WahQueueUserApc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahQueueUserApc(FromBits<std::uintptr_t>(1ULL), bank.Scratch<HANDLE*>(1U), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(1ULL)), 0x57ULL, false, 0x0U, "WahQueueUserApc[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahQueueUserApc(FromBits<std::uintptr_t>(0ULL), bank.Scratch<HANDLE*>(1U), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "WahQueueUserApc[invalid_handle_scratch]");
    // ws2_32!WahReferenceContextByHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahReferenceContextByHandle(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x6U, "WahReferenceContextByHandle[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahReferenceContextByHandle(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x6U, "WahReferenceContextByHandle[alt_flags_invalid]");
    // ws2_32!WahWaitForNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahWaitForNotification(FromBits<const std::uint16_t*>(0ULL), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "WahWaitForNotification[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWahWaitForNotification(bank.Scratch<const std::uint16_t*>(0U), InvalidHandle<HANDLE>(), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x0U, "WahWaitForNotification[invalid_handle_scratch]");
    // ws2_32!__WSAFDIsSet
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_WSAFDIsSet(FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "__WSAFDIsSet[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_WSAFDIsSet(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "__WSAFDIsSet[alt_flags_invalid]");
    // ws2_32!gethostbyaddr
    bank.ResetError();
    ExpectExactOutcome(API::Invokegethostbyaddr(FromBits<const char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x2726U, "gethostbyaddr[null_zero]");
    // ws2_32!gethostbyname
    bank.ResetError();
    ExpectExactOutcome(API::Invokegethostbyname(FromPtr<const char*>(kAlphaAnsi)), 0x0ULL, false, 0x2AF9U, "gethostbyname[sized_scratch_buf]");
    // ws2_32!gethostname
    bank.ResetError();
    ExpectExactOutcome(API::Invokegethostname(bank.Scratch<char*>(0U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "gethostname[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokegethostname(bank.Scratch<char*>(0U), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x271EU, "gethostname[invalid_handle_scratch]");
    // ws2_32!getnameinfo
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetnameinfo(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::int32_t>(kScratchBytes), bank.SizedStruct<char*>(2U, 256U), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<char*>(4U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x273FULL, false, 0x273FU, "getnameinfo[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetnameinfo(bank.Scratch<const void*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(4U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x273FULL, false, 0x273FU, "getnameinfo[invalid_handle_scratch]");
    // ws2_32!getpeername
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetpeername(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::int32_t*>(2U, 0ULL)), 0xFFFFFFFFULL, false, 0x2736U, "getpeername[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetpeername(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), bank.OutLen<std::int32_t*>(2U, 0ULL)), 0xFFFFFFFFULL, false, 0x2736U, "getpeername[invalid_handle_scratch]");
    // ws2_32!getprotobyname
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetprotobyname(FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x2AFCU, "getprotobyname[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetprotobyname(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x2AFCU, "getprotobyname[invalid_handle_scratch]");
    // ws2_32!getprotobynumber
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetprotobynumber(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x2AFCU, "getprotobynumber[alt_flags_invalid]");
    // ws2_32!getservbyname
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetservbyname(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x2AFCU, "getservbyname[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetservbyname(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x2AFCU, "getservbyname[invalid_handle_scratch]");
    // ws2_32!getservbyport
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetservbyport(FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x2AFCU, "getservbyport[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetservbyport(FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x2AFCU, "getservbyport[invalid_handle_scratch]");
    // ws2_32!getsockopt
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetsockopt(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<char*>(0ULL), bank.OutLen<std::int32_t*>(4U, 0ULL)), 0xFFFFFFFFULL, false, 0x2736U, "getsockopt[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetsockopt(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(3U), bank.OutLen<std::int32_t*>(4U, 0ULL)), 0xFFFFFFFFULL, false, 0x2736U, "getsockopt[invalid_handle_scratch]");
    // ws2_32!ioctlsocket
    bank.ResetError();
    ExpectExactOutcome(API::Invokeioctlsocket(FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint32_t*>(2U)), 0xFFFFFFFFULL, false, 0x2736U, "ioctlsocket[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokeioctlsocket(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U)), 0xFFFFFFFFULL, false, 0x2736U, "ioctlsocket[invalid_handle_scratch]");
    // ws2_32!select
    bank.ResetError();
    ExpectExactOutcome(API::Invokeselect(FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.SizedStruct<const void*>(4U, 256U)), 0xFFFFFFFFULL, false, 0x2726U, "select[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokeselect(FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<const void*>(4U)), 0xFFFFFFFFULL, false, 0x2726U, "select[invalid_handle_scratch]");
}
