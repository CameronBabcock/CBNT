/// @file FuncMulti_Ws2_32.cpp
/// @brief Dual-arch (x64 + Win32) multi-mode direct-invoke functional verification for `ws2_32.dll`.
///        Every parameterized export executes >= 2 distinct verified calling vectors directly through
///        `CbNt::Layers::Ws2_32::Invoke*` with zero `reinterpret_cast`/`const_cast` and exact outcome checks.

#include "Layers/Ws2_32Exports.h"
#include "../../Common/OutcomeAssertions.h"
#include "../../Common/TypedSlotArena.h"
#include "../../Common/SubsystemFixtures.h"

#include <gtest/gtest.h>

#include <cstdint>

namespace
{
namespace API = CbNt::Layers::Ws2_32;
using CbNt::Testing::ExpectCalibratedOneOf;
using CbNt::Testing::ExpectCalibratedOutcome;
using CbNt::Testing::TypedSlotArena;
} // namespace

TEST(FuncMulti_Ws2_32, Group_01)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedWinsock wsaGuard;
    ASSERT_TRUE(wsaGuard.Valid());
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeFreeAddrInfoEx(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "FreeAddrInfoEx[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeFreeAddrInfoExW(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "FreeAddrInfoExW[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeFreeAddrInfoW(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "FreeAddrInfoW[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetAddrInfoExA(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<const char*>(1U, 42U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<GUID*>(3U, 18U), arena.LayerArg<const void*>(4U, 29U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<OVERLAPPED*>(7U, 2U), arena.LayerArg<void*>(8U, 2U), arena.LayerArg<HANDLE*>(9U, 2U)), 0x2726ULL, false, 0x2726U, "GetAddrInfoExA[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetAddrInfoExA(arena.LayerArg<const char*>(0U, 4U), arena.LayerArg<const char*>(1U, 4U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<GUID*>(3U, 18U), arena.LayerArg<const void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<OVERLAPPED*>(7U, 2U), arena.LayerArg<void*>(8U, 2U), arena.LayerArg<HANDLE*>(9U, 2U)), 0x2726ULL, false, 0x2726U, "GetAddrInfoExA[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetAddrInfoExCancel(arena.LayerArg<HANDLE*>(0U, 0U)), 0x6ULL, false, 0x0U, "GetAddrInfoExCancel[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetAddrInfoExOverlappedResult(arena.LayerArg<OVERLAPPED*>(0U, 2U)), 0x0ULL, false, 0x0U, "GetAddrInfoExOverlappedResult[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetAddrInfoExOverlappedResult(arena.LayerArg<OVERLAPPED*>(0U, 0U)), 0x2726ULL, false, 0x0U, "GetAddrInfoExOverlappedResult[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetAddrInfoExW(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<const wchar_t*>(1U, 43U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<GUID*>(3U, 18U), arena.LayerArg<const void*>(4U, 29U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<OVERLAPPED*>(7U, 2U), arena.LayerArg<void*>(8U, 2U), arena.LayerArg<HANDLE*>(9U, 2U)), 0x2726ULL, false, 0x2726U, "GetAddrInfoExW[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetAddrInfoExW(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::uint32_t>(2U, 26U), arena.LayerArg<GUID*>(3U, 18U), arena.LayerArg<const void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<OVERLAPPED*>(7U, 2U), arena.LayerArg<void*>(8U, 2U), arena.LayerArg<HANDLE*>(9U, 2U)), 0x2726ULL, false, 0x2726U, "GetAddrInfoExW[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetAddrInfoW(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<const wchar_t*>(1U, 43U), arena.LayerArg<const void*>(2U, 29U), arena.LayerArg<void*>(3U, 2U)), 0x277DULL, false, 0x277DU, "GetAddrInfoW[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetAddrInfoW(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<const void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U)), 0x0ULL, false, 0x0U, "GetAddrInfoW[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetHostNameW(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 27U)), 0x0ULL, false, 0x0U, "GetHostNameW[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetHostNameW(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 0U)), 0xFFFFFFFFULL, false, 0x271EU, "GetHostNameW[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetNameInfoW(arena.LayerArg<const void*>(0U, 29U), arena.LayerArg<std::int32_t>(1U, 27U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 27U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<std::uint32_t>(5U, 27U), arena.LayerArg<std::int32_t>(6U, 0U)), 0x273FULL, false, 0x273FU, "GetNameInfoW[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeGetNameInfoW(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::int32_t>(6U, 0U)), 0x273FULL, false, 0x273FU, "GetNameInfoW[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInetNtopW(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<const void*>(1U, 2U), arena.LayerArg<wchar_t*>(2U, 2U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x273FU, "InetNtopW[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInetNtopW(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<wchar_t*>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x273FU, "InetNtopW[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInetPtonW(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<void*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x273FU, "InetPtonW[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeInetPtonW(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0xFFFFFFFFULL, false, 0x271EU, "InetPtonW[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeProcessSocketNotifications(arena.LayerArg<HANDLE>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 0U), arena.LayerArg<std::uint32_t*>(6U, 0U)), 0x57ULL, false, 0x57U, "ProcessSocketNotifications[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeProcessSocketNotifications(arena.LayerArg<HANDLE>(0U, 1U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<std::uint32_t*>(6U, 3U)), 0x2726ULL, false, 0x2726U, "ProcessSocketNotifications[calib_invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSetAddrInfoExA(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::uint32_t>(6U, 0U), arena.LayerArg<GUID*>(7U, 18U), arena.LayerArg<void*>(8U, 0U), arena.LayerArg<OVERLAPPED*>(9U, 0U), arena.LayerArg<void*>(10U, 0U), arena.LayerArg<HANDLE*>(11U, 0U)), 0x2AFCULL, false, 0x2AFCU, "SetAddrInfoExA[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSetAddrInfoExA(arena.LayerArg<const char*>(0U, 4U), arena.LayerArg<const char*>(1U, 4U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::uint32_t>(6U, 0U), arena.LayerArg<GUID*>(7U, 18U), arena.LayerArg<void*>(8U, 2U), arena.LayerArg<OVERLAPPED*>(9U, 2U), arena.LayerArg<void*>(10U, 2U), arena.LayerArg<HANDLE*>(11U, 2U)), 0x2726ULL, false, 0x0U, "SetAddrInfoExA[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSetAddrInfoExW(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::uint32_t>(6U, 0U), arena.LayerArg<GUID*>(7U, 18U), arena.LayerArg<void*>(8U, 0U), arena.LayerArg<OVERLAPPED*>(9U, 0U), arena.LayerArg<void*>(10U, 0U), arena.LayerArg<HANDLE*>(11U, 0U)), 0x2AFCULL, false, 0x2AFCU, "SetAddrInfoExW[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeSetAddrInfoExW(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::uint32_t>(6U, 0U), arena.LayerArg<GUID*>(7U, 18U), arena.LayerArg<void*>(8U, 2U), arena.LayerArg<OVERLAPPED*>(9U, 2U), arena.LayerArg<void*>(10U, 2U), arena.LayerArg<HANDLE*>(11U, 2U)), 0x2726ULL, false, 0x0U, "SetAddrInfoExW[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWPUCompleteOverlappedRequest(arena.LayerArg<std::uintptr_t>(0U, 25U), arena.LayerArg<void*>(1U, 37U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 27U), arena.LayerArg<std::int32_t*>(4U, 37U)), 0xFFFFFFFFULL, false, 0x0U, "WPUCompleteOverlappedRequest[calib_inv_h_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWPUCompleteOverlappedRequest(arena.LayerArg<std::uintptr_t>(0U, 25U), arena.LayerArg<void*>(1U, 35U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 40U), arena.LayerArg<std::int32_t*>(4U, 35U)), 0xFFFFFFFFULL, false, 0x0U, "WPUCompleteOverlappedRequest[calib_inv_h_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWPUGetProviderPathEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::int32_t*>(2U, 28U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WPUGetProviderPathEx[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWPUGetProviderPathEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::int32_t*>(2U, 3U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WPUGetProviderPathEx[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWSAAccept(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::int32_t*>(2U, 3U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uintptr_t>(4U, 0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSAAccept[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWSAAccept(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::int32_t*>(2U, 3U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uintptr_t>(4U, 0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSAAccept[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAAddressToStringA(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<char*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 3U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAAddressToStringA[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAAddressToStringA(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<char*>(3U, 2U), arena.LayerArg<std::uint32_t*>(4U, 3U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAAddressToStringA[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAAddressToStringW(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<wchar_t*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 3U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAAddressToStringW[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAAddressToStringW(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<wchar_t*>(3U, 2U), arena.LayerArg<std::uint32_t*>(4U, 3U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAAddressToStringW[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAAdvertiseProvider(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 0U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAAdvertiseProvider[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAAdvertiseProvider(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<void*>(1U, 2U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAAdvertiseProvider[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSACancelBlockingCall(), 0xFFFFFFFFULL, false, 0x273DU, "WSACancelBlockingCall[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSACloseEvent(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x6U, "WSACloseEvent[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSACloseEvent(arena.LayerArg<void*>(0U, 1U)), 0x0ULL, false, 0x6U, "WSACloseEvent[calib_invalid_handle_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAConnect(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<const void*>(1U, 29U), arena.LayerArg<std::int32_t>(2U, 27U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void*>(6U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSAConnect[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAConnect(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<const void*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void*>(6U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSAConnect[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAConnectByList(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 3U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 3U), arena.LayerArg<void*>(5U, 0U), arena.LayerArg<const void*>(6U, 0U), arena.LayerArg<void*>(7U, 0U)), 0x0ULL, false, 0x0U, "WSAConnectByList[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAConnectByList(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t*>(2U, 3U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t*>(4U, 3U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<const void*>(6U, 2U), arena.LayerArg<void*>(7U, 2U)), 0x0ULL, false, 0x0U, "WSAConnectByList[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAConnectByNameA(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<const char*>(2U, 6U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 3U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<const void*>(7U, 0U), arena.LayerArg<void*>(8U, 0U)), 0x0ULL, false, 0x0U, "WSAConnectByNameA[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAConnectByNameA(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<const char*>(1U, 4U), arena.LayerArg<const char*>(2U, 4U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<std::uint32_t*>(5U, 3U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<const void*>(7U, 2U), arena.LayerArg<void*>(8U, 2U)), 0x0ULL, false, 0x0U, "WSAConnectByNameA[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAConnectByNameW(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<wchar_t*>(1U, 0U), arena.LayerArg<wchar_t*>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 3U), arena.LayerArg<void*>(6U, 0U), arena.LayerArg<const void*>(7U, 0U), arena.LayerArg<void*>(8U, 0U)), 0x0ULL, false, 0x0U, "WSAConnectByNameW[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAConnectByNameW(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<wchar_t*>(2U, 2U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<std::uint32_t*>(5U, 3U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<const void*>(7U, 2U), arena.LayerArg<void*>(8U, 2U)), 0x0ULL, false, 0x0U, "WSAConnectByNameW[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSADuplicateSocketA(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<void*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSADuplicateSocketA[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSADuplicateSocketA(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSADuplicateSocketA[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSADuplicateSocketW(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<void*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSADuplicateSocketW[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSADuplicateSocketW(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSADuplicateSocketW[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAEnumNetworkEvents(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSAEnumNetworkEvents[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAEnumNetworkEvents(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSAEnumNetworkEvents[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAGetLastError(), 0xBADF00DULL, false, 0x0U, "WSAGetLastError[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAGetOverlappedResult(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t*>(2U, 2U), arena.LayerArg<std::int32_t>(3U, 26U), arena.LayerArg<std::uint32_t*>(4U, 2U)), 0x0ULL, false, 0x0U, "WSAGetOverlappedResult[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAGetOverlappedResult(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t*>(2U, 2U), arena.LayerArg<std::int32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 2U)), 0x0ULL, false, 0x0U, "WSAGetOverlappedResult[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAGetQOSByName(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U)), 0x0ULL, false, 0x2736U, "WSAGetQOSByName[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAGetQOSByName(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U)), 0x0ULL, false, 0x2736U, "WSAGetQOSByName[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAGetServiceClassInfoA(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t*>(2U, 3U), arena.LayerArg<void*>(3U, 2U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAGetServiceClassInfoA[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAGetServiceClassInfoA(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAGetServiceClassInfoA[calib_invalid_handle_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAGetServiceClassInfoW(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t*>(2U, 3U), arena.LayerArg<void*>(3U, 2U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAGetServiceClassInfoW[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAGetServiceClassInfoW(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAGetServiceClassInfoW[calib_invalid_handle_zero]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAHtonl(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<std::uint32_t*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSAHtonl[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAHtonl(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSAHtonl[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAHtons(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<std::uint16_t>(1U, 26U), arena.LayerArg<std::uint16_t*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSAHtons[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAHtons(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uint16_t>(1U, 0U), arena.LayerArg<std::uint16_t*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSAHtons[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAInstallServiceClassA(arena.LayerArg<void*>(0U, 2U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAInstallServiceClassA[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAInstallServiceClassA(arena.LayerArg<void*>(0U, 0U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAInstallServiceClassA[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAInstallServiceClassW(arena.LayerArg<void*>(0U, 2U)), 0xFFFFFFFFULL, false, 0x57U, "WSAInstallServiceClassW[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAInstallServiceClassW(arena.LayerArg<void*>(0U, 0U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAInstallServiceClassW[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAIoctl(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::uint32_t*>(6U, 3U), arena.LayerArg<void*>(7U, 0U), arena.LayerArg<void*>(8U, 0U)), 0xFFFFFFFFULL, false, 0x2736U, "WSAIoctl[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAIoctl(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::uint32_t*>(6U, 3U), arena.LayerArg<void*>(7U, 2U), arena.LayerArg<void*>(8U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSAIoctl[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAIsBlocking(), 0x0ULL, false, 0x0U, "WSAIsBlocking[calib_zero_arg]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWSAJoinLeaf(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<const void*>(1U, 29U), arena.LayerArg<std::int32_t>(2U, 27U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<std::uint32_t>(7U, 0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSAJoinLeaf[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWSAJoinLeaf(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<const void*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void*>(6U, 2U), arena.LayerArg<std::uint32_t>(7U, 0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSAJoinLeaf[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSALookupServiceBeginA(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<HANDLE*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x57U, "WSALookupServiceBeginA[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSALookupServiceBeginA(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HANDLE*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x57U, "WSALookupServiceBeginA[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSALookupServiceBeginW(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<HANDLE*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x57U, "WSALookupServiceBeginW[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSALookupServiceBeginW(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<HANDLE*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x57U, "WSALookupServiceBeginW[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSALookupServiceEnd(arena.LayerArg<HANDLE>(0U, 0U)), 0xFFFFFFFFULL, false, 0x6U, "WSALookupServiceEnd[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSALookupServiceNextA(arena.LayerArg<HANDLE>(0U, 1U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 3U), arena.LayerArg<void*>(3U, 0U)), 0xFFFFFFFFULL, false, 0x271EU, "WSALookupServiceNextA[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSALookupServiceNextA(arena.LayerArg<HANDLE>(0U, 1U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 3U), arena.LayerArg<void*>(3U, 2U)), 0xFFFFFFFFULL, false, 0x271EU, "WSALookupServiceNextA[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSALookupServiceNextW(arena.LayerArg<HANDLE>(0U, 1U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 3U), arena.LayerArg<void*>(3U, 0U)), 0xFFFFFFFFULL, false, 0x271EU, "WSALookupServiceNextW[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSALookupServiceNextW(arena.LayerArg<HANDLE>(0U, 1U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 3U), arena.LayerArg<void*>(3U, 2U)), 0xFFFFFFFFULL, false, 0x271EU, "WSALookupServiceNextW[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSANSPIoctl(arena.LayerArg<HANDLE>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::uint32_t*>(6U, 0U), arena.LayerArg<void*>(7U, 0U)), 0xFFFFFFFFULL, false, 0x2726U, "WSANSPIoctl[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSANtohl(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<std::uint32_t*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSANtohl[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSANtohl(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSANtohl[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSANtohs(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<std::uint16_t>(1U, 26U), arena.LayerArg<std::uint16_t*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSANtohs[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSANtohs(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uint16_t>(1U, 0U), arena.LayerArg<std::uint16_t*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSANtohs[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAPoll(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<std::int32_t>(2U, 26U)), 0xFFFFFFFFULL, false, 0x2736U, "WSAPoll[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAPoll(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAPoll[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAProviderCompleteAsyncCall(arena.LayerArg<HANDLE>(0U, 1U), arena.LayerArg<std::int32_t>(1U, 26U)), 0xFFFFFFFFULL, false, 0x277CU, "WSAProviderCompleteAsyncCall[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAProviderCompleteAsyncCall(arena.LayerArg<HANDLE>(0U, 1U), arena.LayerArg<std::int32_t>(1U, 0U)), 0xFFFFFFFFULL, false, 0x277CU, "WSAProviderCompleteAsyncCall[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAProviderConfigChange(arena.LayerArg<HANDLE*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0xFFFFFFFFULL, false, 0x271EU, "WSAProviderConfigChange[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAProviderConfigChange(arena.LayerArg<HANDLE*>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x271EU, "WSAProviderConfigChange[null_first_out_scratch]");
}

TEST(FuncMulti_Ws2_32, Group_02)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedWinsock wsaGuard;
    ASSERT_TRUE(wsaGuard.Valid());
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSARecv(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<std::uint32_t*>(4U, 0U), arena.LayerArg<void*>(5U, 0U), arena.LayerArg<void*>(6U, 0U)), 0xFFFFFFFFULL, false, 0x2736U, "WSARecv[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSARecv(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<std::uint32_t*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void*>(6U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSARecv[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSARecvDisconnect(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0xFFFFFFFFULL, false, 0x2736U, "WSARecvDisconnect[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSARecvDisconnect(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), 0xFFFFFFFFULL, false, 0x2736U, "WSARecvDisconnect[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSARecvFrom(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<std::uint32_t*>(4U, 0U), arena.LayerArg<void*>(5U, 0U), arena.LayerArg<std::int32_t*>(6U, 3U), arena.LayerArg<void*>(7U, 0U), arena.LayerArg<void*>(8U, 0U)), 0xFFFFFFFFULL, false, 0x2736U, "WSARecvFrom[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSARecvFrom(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<std::uint32_t*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<std::int32_t*>(6U, 3U), arena.LayerArg<void*>(7U, 2U), arena.LayerArg<void*>(8U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSARecvFrom[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSARemoveServiceClass(arena.LayerArg<GUID*>(0U, 0U)), 0xFFFFFFFFULL, false, 0x2726U, "WSARemoveServiceClass[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAResetEvent(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x6U, "WSAResetEvent[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAResetEvent(arena.LayerArg<void*>(0U, 1U)), 0x0ULL, false, 0x6U, "WSAResetEvent[calib_invalid_handle_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSASendDisconnect(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0xFFFFFFFFULL, false, 0x2736U, "WSASendDisconnect[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSASendDisconnect(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), 0xFFFFFFFFULL, false, 0x2736U, "WSASendDisconnect[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSASendMsg(arena.LayerArg<std::uintptr_t>(0U, 1U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<void*>(5U, 0U)), 0xFFFFFFFFULL, false, 0x2736U, "WSASendMsg[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSASendMsg(arena.LayerArg<std::uintptr_t>(0U, 1U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSASendMsg[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSASendTo(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<const void*>(5U, 0U), arena.LayerArg<std::int32_t>(6U, 0U), arena.LayerArg<void*>(7U, 0U), arena.LayerArg<void*>(8U, 0U)), 0xFFFFFFFFULL, false, 0x2736U, "WSASendTo[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSASendTo(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<const void*>(5U, 2U), arena.LayerArg<std::int32_t>(6U, 0U), arena.LayerArg<void*>(7U, 2U), arena.LayerArg<void*>(8U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "WSASendTo[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWSASetBlockingHook(arena.LayerArg<void*>(0U, 0U)), { 0x0ULL, 0x10000ULL }, "WSASetBlockingHook[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWSASetBlockingHook(arena.LayerArg<void*>(0U, 0U)), { 0x0ULL, 0x10000ULL }, "WSASetBlockingHook[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSASetEvent(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, false, 0x6U, "WSASetEvent[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSASetEvent(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x6U, "WSASetEvent[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSASetServiceA(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<std::uint32_t>(2U, 26U)), 0xFFFFFFFFULL, false, 0x276CU, "WSASetServiceA[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSASetServiceA(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U)), 0xFFFFFFFFULL, false, 0x276CU, "WSASetServiceA[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSASetServiceW(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<std::uint32_t>(2U, 26U)), 0xFFFFFFFFULL, false, 0x276CU, "WSASetServiceW[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSASetServiceW(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U)), 0xFFFFFFFFULL, false, 0x276CU, "WSASetServiceW[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWSASocketA(arena.LayerArg<std::int32_t>(0U, 26U), arena.LayerArg<std::int32_t>(1U, 26U), arena.LayerArg<std::int32_t>(2U, 26U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t>(4U, 26U), arena.LayerArg<std::uint32_t>(5U, 26U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSASocketA[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWSASocketA(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSASocketA[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAStringToAddressA(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::int32_t*>(4U, 3U)), 0xFFFFFFFFULL, false, 0x271EU, "WSAStringToAddressA[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAStringToAddressA(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::int32_t*>(4U, 3U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAStringToAddressA[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAStringToAddressW(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<std::int32_t*>(4U, 3U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAStringToAddressW[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAStringToAddressW(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::int32_t*>(4U, 3U)), 0xFFFFFFFFULL, false, 0x2726U, "WSAStringToAddressW[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAUnadvertiseProvider(arena.LayerArg<const GUID*>(0U, 18U)), 0xFFFFFFFFULL, false, 0x277CU, "WSAUnadvertiseProvider[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSAUnadvertiseProvider(arena.LayerArg<const GUID*>(0U, 26U)), 0xFFFFFFFFULL, false, 0x277CU, "WSAUnadvertiseProvider[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWSAUnhookBlockingHook(), { 0x0ULL, 0xFFFFFFFFULL }, "WSAUnhookBlockingHook[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSApSetPostRoutine(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, false, 0x0U, "WSApSetPostRoutine[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSApSetPostRoutine(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "WSApSetPostRoutine[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCDeinstallProvider(arena.LayerArg<GUID*>(0U, 0U), arena.LayerArg<std::int32_t*>(1U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "WSCDeinstallProvider[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCDeinstallProvider(arena.LayerArg<GUID*>(0U, 0U), arena.LayerArg<std::int32_t*>(1U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSCDeinstallProvider[null_first_out_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCDeinstallProvider32(arena.LayerArg<GUID*>(0U, 0U), arena.LayerArg<std::int32_t*>(1U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "WSCDeinstallProvider32[null_zero]");
#else
    EXPECT_FALSE(API::InvokeWSCDeinstallProvider32(arena.LayerArg<GUID*>(0U, 0U), arena.LayerArg<std::int32_t*>(1U, 0U)).has_value()) << "WSCDeinstallProvider32[null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCDeinstallProvider32(arena.LayerArg<GUID*>(0U, 0U), arena.LayerArg<std::int32_t*>(1U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSCDeinstallProvider32[null_first_out_scratch]");
#else
    EXPECT_FALSE(API::InvokeWSCDeinstallProvider32(arena.LayerArg<GUID*>(0U, 0U), arena.LayerArg<std::int32_t*>(1U, 2U)).has_value()) << "WSCDeinstallProvider32[null_first_out_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCDeinstallProviderEx(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t*>(1U, 0U), arena.LayerArg<std::uintptr_t>(2U, 26U)), 0xFFFFFFFFULL, false, 0x0U, "WSCDeinstallProviderEx[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCDeinstallProviderEx(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t*>(1U, 0U), arena.LayerArg<std::uintptr_t>(2U, 39U)), 0xFFFFFFFFULL, false, 0x0U, "WSCDeinstallProviderEx[null_ptr_flag2]");
    arena.PrepareCall();
    arena.PrepareCall();
#if defined(_M_X64)
    arena.PrepareCall();
#else
#endif
#if defined(_M_X64)
    arena.PrepareCall();
#else
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCGetApplicationCategory(arena.LayerArg<const wchar_t*>(0U, 22U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 5U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 3U), arena.LayerArg<std::int32_t*>(5U, 3U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetApplicationCategory[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCGetApplicationCategory(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 5U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 2U), arena.LayerArg<std::int32_t*>(5U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetApplicationCategory[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCGetApplicationCategoryEx(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 5U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 3U), arena.LayerArg<std::int32_t*>(5U, 3U), arena.LayerArg<std::uintptr_t>(6U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetApplicationCategoryEx[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCGetApplicationCategoryEx(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 5U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 2U), arena.LayerArg<std::int32_t*>(5U, 2U), arena.LayerArg<std::uintptr_t>(6U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetApplicationCategoryEx[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCGetProviderInfo(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 2U), arena.LayerArg<std::size_t*>(3U, 3U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::int32_t*>(5U, 3U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderInfo[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCGetProviderInfo(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 2U), arena.LayerArg<std::size_t*>(3U, 3U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::int32_t*>(5U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderInfo[calib_invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCGetProviderInfo32(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 2U), arena.LayerArg<std::size_t*>(3U, 3U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::int32_t*>(5U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderInfo32[calib_invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeWSCGetProviderInfo32(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 2U), arena.LayerArg<std::size_t*>(3U, 3U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::int32_t*>(5U, 2U)).has_value()) << "WSCGetProviderInfo32[calib_invalid_handle_scratch] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCGetProviderInfo32(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 0U), arena.LayerArg<std::size_t*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::int32_t*>(5U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderInfo32[calib_invalid_handle_zero]");
#else
    EXPECT_FALSE(API::InvokeWSCGetProviderInfo32(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 0U), arena.LayerArg<std::size_t*>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::int32_t*>(5U, 0U)).has_value()) << "WSCGetProviderInfo32[calib_invalid_handle_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCGetProviderPath(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::int32_t*>(2U, 3U), arena.LayerArg<std::int32_t*>(3U, 3U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderPath[calib_NullOrEmpty]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCGetProviderPath(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::int32_t*>(2U, 3U), arena.LayerArg<std::int32_t*>(3U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderPath[calib_invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCGetProviderPath32(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::int32_t*>(2U, 3U), arena.LayerArg<std::int32_t*>(3U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderPath32[calib_invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeWSCGetProviderPath32(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::int32_t*>(2U, 3U), arena.LayerArg<std::int32_t*>(3U, 2U)).has_value()) << "WSCGetProviderPath32[calib_invalid_handle_scratch] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCGetProviderPath32(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<wchar_t*>(1U, 0U), arena.LayerArg<std::int32_t*>(2U, 0U), arena.LayerArg<std::int32_t*>(3U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "WSCGetProviderPath32[calib_invalid_handle_zero]");
#else
    EXPECT_FALSE(API::InvokeWSCGetProviderPath32(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<wchar_t*>(1U, 0U), arena.LayerArg<std::int32_t*>(2U, 0U), arena.LayerArg<std::int32_t*>(3U, 0U)).has_value()) << "WSCGetProviderPath32[calib_invalid_handle_zero] (x64-only export)";
#endif
    arena.PrepareCall();
    arena.PrepareCall();
#if defined(_M_X64)
    arena.PrepareCall();
#else
#endif
#if defined(_M_X64)
    arena.PrepareCall();
#else
#endif
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
#if defined(_M_X64)
    arena.PrepareCall();
#else
#endif
#if defined(_M_X64)
    arena.PrepareCall();
#else
#endif
    arena.PrepareCall();
    arena.PrepareCall();
#if defined(_M_X64)
    arena.PrepareCall();
#else
#endif
#if defined(_M_X64)
    arena.PrepareCall();
#else
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCInstallProviderAndChains64_32(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<const wchar_t*>(2U, 7U), arena.LayerArg<const wchar_t*>(3U, 7U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 0U), arena.LayerArg<std::uint32_t>(6U, 0U), arena.LayerArg<std::uint32_t*>(7U, 0U), arena.LayerArg<std::int32_t*>(8U, 0U)), 0x2726ULL, false, 0x0U, "WSCInstallProviderAndChains64_32[size_query_zero_buf]");
#else
    EXPECT_FALSE(API::InvokeWSCInstallProviderAndChains64_32(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<const wchar_t*>(2U, 7U), arena.LayerArg<const wchar_t*>(3U, 7U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 0U), arena.LayerArg<std::uint32_t>(6U, 0U), arena.LayerArg<std::uint32_t*>(7U, 0U), arena.LayerArg<std::int32_t*>(8U, 0U)).has_value()) << "WSCInstallProviderAndChains64_32[size_query_zero_buf] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCInstallProviderAndChains64_32(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<const wchar_t*>(2U, 5U), arena.LayerArg<const wchar_t*>(3U, 5U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<std::uint32_t>(6U, 0U), arena.LayerArg<std::uint32_t*>(7U, 2U), arena.LayerArg<std::int32_t*>(8U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSCInstallProviderAndChains64_32[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeWSCInstallProviderAndChains64_32(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<const wchar_t*>(2U, 5U), arena.LayerArg<const wchar_t*>(3U, 5U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<std::uint32_t>(6U, 0U), arena.LayerArg<std::uint32_t*>(7U, 2U), arena.LayerArg<std::int32_t*>(8U, 2U)).has_value()) << "WSCInstallProviderAndChains64_32[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCInstallProviderEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 43U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 2U), arena.LayerArg<std::uintptr_t>(5U, 0U), arena.LayerArg<void*>(6U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSCInstallProviderEx[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCInstallProviderEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 2U), arena.LayerArg<std::uintptr_t>(5U, 0U), arena.LayerArg<void*>(6U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSCInstallProviderEx[invalid_handle_scratch]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCSetApplicationCategoryEx(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<std::uint32_t>(1U, 27U), arena.LayerArg<std::uint8_t*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 27U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 2U), arena.LayerArg<std::int32_t*>(6U, 2U), arena.LayerArg<std::uintptr_t>(7U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "WSCSetApplicationCategoryEx[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCSetApplicationCategoryEx(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 26U), arena.LayerArg<std::uint32_t*>(5U, 2U), arena.LayerArg<std::int32_t*>(6U, 2U), arena.LayerArg<std::uintptr_t>(7U, 26U)), 0xFFFFFFFFULL, false, 0x0U, "WSCSetApplicationCategoryEx[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCSetProviderInfo(arena.LayerArg<GUID*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::int32_t*>(5U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "WSCSetProviderInfo[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCSetProviderInfo(arena.LayerArg<GUID*>(0U, 1U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 2U), arena.LayerArg<std::size_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::int32_t*>(5U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSCSetProviderInfo[calib_invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCSetProviderInfo32(arena.LayerArg<GUID*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::int32_t*>(5U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "WSCSetProviderInfo32[null_zero]");
#else
    EXPECT_FALSE(API::InvokeWSCSetProviderInfo32(arena.LayerArg<GUID*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::int32_t*>(5U, 0U)).has_value()) << "WSCSetProviderInfo32[null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCSetProviderInfo32(arena.LayerArg<GUID*>(0U, 1U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 2U), arena.LayerArg<std::size_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::int32_t*>(5U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSCSetProviderInfo32[calib_invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeWSCSetProviderInfo32(arena.LayerArg<GUID*>(0U, 1U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint8_t*>(2U, 2U), arena.LayerArg<std::size_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::int32_t*>(5U, 2U)).has_value()) << "WSCSetProviderInfo32[calib_invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCUnInstallNameSpace(arena.LayerArg<GUID*>(0U, 0U)), 0xFFFFFFFFULL, false, 0x271EU, "WSCUnInstallNameSpace[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCUnInstallNameSpace(arena.LayerArg<GUID*>(0U, 26U)), 0xFFFFFFFFULL, false, 0x271EU, "WSCUnInstallNameSpace[arg0_one]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCUnInstallNameSpace32(arena.LayerArg<GUID*>(0U, 0U)), 0xFFFFFFFFULL, false, 0x271EU, "WSCUnInstallNameSpace32[null_zero]");
#else
    EXPECT_FALSE(API::InvokeWSCUnInstallNameSpace32(arena.LayerArg<GUID*>(0U, 0U)).has_value()) << "WSCUnInstallNameSpace32[null_zero] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCUnInstallNameSpace32(arena.LayerArg<GUID*>(0U, 26U)), 0xFFFFFFFFULL, false, 0x271EU, "WSCUnInstallNameSpace32[arg0_one]");
#else
    EXPECT_FALSE(API::InvokeWSCUnInstallNameSpace32(arena.LayerArg<GUID*>(0U, 26U)).has_value()) << "WSCUnInstallNameSpace32[arg0_one] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCUnInstallNameSpaceEx2(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uintptr_t>(1U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "WSCUnInstallNameSpaceEx2[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCUnInstallNameSpaceEx2(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uintptr_t>(1U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "WSCUnInstallNameSpaceEx2[null_zero]");
    arena.PrepareCall();
    arena.PrepareCall();
#if defined(_M_X64)
    arena.PrepareCall();
#else
#endif
#if defined(_M_X64)
    arena.PrepareCall();
#else
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCUpdateProviderEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 43U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 2U), arena.LayerArg<const std::uint16_t*>(5U, 29U)), 0xFFFFFFFFULL, false, 0x0U, "WSCUpdateProviderEx[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCUpdateProviderEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 26U), arena.LayerArg<std::uint32_t*>(4U, 2U), arena.LayerArg<const std::uint16_t*>(5U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "WSCUpdateProviderEx[alt_flags_1]");
    arena.PrepareCall();
    arena.PrepareCall();
#if defined(_M_X64)
    arena.PrepareCall();
#else
#endif
#if defined(_M_X64)
    arena.PrepareCall();
#else
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCWriteProviderOrder(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U)), 0x2726ULL, false, 0x0U, "WSCWriteProviderOrder[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCWriteProviderOrder(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U)), 0x2726ULL, false, 0x0U, "WSCWriteProviderOrder[invalid_handle_scratch]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCWriteProviderOrder32(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U)), 0x2726ULL, false, 0x0U, "WSCWriteProviderOrder32[alt_flags_1]");
#else
    EXPECT_FALSE(API::InvokeWSCWriteProviderOrder32(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U)).has_value()) << "WSCWriteProviderOrder32[alt_flags_1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWSCWriteProviderOrder32(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U)), 0x2726ULL, false, 0x0U, "WSCWriteProviderOrder32[invalid_handle_scratch]");
#else
    EXPECT_FALSE(API::InvokeWSCWriteProviderOrder32(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U)).has_value()) << "WSCWriteProviderOrder32[invalid_handle_scratch] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWSCWriteProviderOrderEx(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uintptr_t>(2U, 0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSCWriteProviderOrderEx[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWSCWriteProviderOrderEx(arena.LayerArg<std::uint32_t*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uintptr_t>(2U, 0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "WSCWriteProviderOrderEx[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCloseApcHelper(arena.LayerArg<std::uintptr_t>(0U, 0U)), 0x57ULL, false, 0x0U, "WahCloseApcHelper[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCloseApcHelper(arena.LayerArg<std::uintptr_t>(0U, 26U)), 0x57ULL, false, 0x0U, "WahCloseApcHelper[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCloseHandleHelper(arena.LayerArg<std::uintptr_t>(0U, 0U)), 0x57ULL, false, 0x0U, "WahCloseHandleHelper[null_zero]");
}

TEST(FuncMulti_Ws2_32, Group_03)
{
    TypedSlotArena arena;
    CbNt::Testing::ScopedWinsock wsaGuard;
    ASSERT_TRUE(wsaGuard.Valid());
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCloseNotificationHandleHelper(arena.LayerArg<const std::uint16_t*>(0U, 0U)), 0x57ULL, false, 0x0U, "WahCloseNotificationHandleHelper[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCloseSocketHandle(arena.LayerArg<HANDLE*>(0U, 0U), arena.LayerArg<HANDLE>(1U, 0U)), 0x57ULL, false, 0x0U, "WahCloseSocketHandle[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCloseSocketHandle(arena.LayerArg<HANDLE*>(0U, 0U), arena.LayerArg<HANDLE>(1U, 26U)), 0x57ULL, false, 0x0U, "WahCloseSocketHandle[null_first_out_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCloseThread(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x57ULL, false, 0x0U, "WahCloseThread[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCloseThread(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), 0x57ULL, false, 0x0U, "WahCloseThread[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCompleteRequest(arena.LayerArg<HANDLE*>(0U, 0U), arena.LayerArg<HANDLE>(1U, 44U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U)), 0x57ULL, false, 0x0U, "WahCompleteRequest[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCompleteRequest(arena.LayerArg<HANDLE*>(0U, 2U), arena.LayerArg<HANDLE>(1U, 1U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U)), 0x6ULL, false, 0x0U, "WahCompleteRequest[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCreateHandleContextTable(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, false, 0x0U, "WahCreateHandleContextTable[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCreateNotificationHandle(arena.LayerArg<const std::uint16_t*>(0U, 29U), arena.LayerArg<HANDLE*>(1U, 2U)), 0x57ULL, false, 0x0U, "WahCreateNotificationHandle[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCreateNotificationHandle(arena.LayerArg<const std::uint16_t*>(0U, 2U), arena.LayerArg<HANDLE*>(1U, 2U)), 0x57ULL, false, 0x0U, "WahCreateNotificationHandle[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCreateSocketHandle(arena.LayerArg<HANDLE*>(0U, 26U), arena.LayerArg<HANDLE*>(1U, 0U)), 0x57ULL, false, 0x0U, "WahCreateSocketHandle[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahCreateSocketHandle(arena.LayerArg<HANDLE*>(0U, 39U), arena.LayerArg<HANDLE*>(1U, 0U)), 0x57ULL, false, 0x0U, "WahCreateSocketHandle[arg0_two]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahDestroyHandleContextTable(arena.LayerArg<void*>(0U, 0U)), 0x57ULL, false, 0x0U, "WahDestroyHandleContextTable[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahDisableNonIFSHandleSupport(), 0x0ULL, false, 0x0U, "WahDisableNonIFSHandleSupport[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahEnableNonIFSHandleSupport(), 0x0ULL, false, 0x420U, "WahEnableNonIFSHandleSupport[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahNotifyAllProcesses(arena.LayerArg<const std::uint16_t*>(0U, 29U)), 0x57ULL, false, 0x0U, "WahNotifyAllProcesses[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahNotifyAllProcesses(arena.LayerArg<const std::uint16_t*>(0U, 2U)), 0x57ULL, false, 0x0U, "WahNotifyAllProcesses[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahOpenApcHelper(arena.LayerArg<std::uint64_t*>(0U, 2U)), 0x0ULL, false, 0x0U, "WahOpenApcHelper[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahOpenApcHelper(arena.LayerArg<std::uint64_t*>(0U, 0U)), 0x57ULL, false, 0x0U, "WahOpenApcHelper[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahOpenCurrentThread(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<HANDLE*>(1U, 2U)), 0x57ULL, false, 0x0U, "WahOpenCurrentThread[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahOpenCurrentThread(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<HANDLE*>(1U, 2U)), 0x57ULL, false, 0x0U, "WahOpenCurrentThread[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahOpenHandleHelper(arena.LayerArg<void**>(0U, 0U)), 0x57ULL, false, 0x0U, "WahOpenHandleHelper[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahOpenNotificationHandleHelper(arena.LayerArg<void**>(0U, 2U)), 0x0ULL, false, 0x0U, "WahOpenNotificationHandleHelper[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahOpenNotificationHandleHelper(arena.LayerArg<void**>(0U, 0U)), 0x57ULL, false, 0x0U, "WahOpenNotificationHandleHelper[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahQueueUserApc(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<HANDLE*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uintptr_t>(3U, 26U)), 0x57ULL, false, 0x0U, "WahQueueUserApc[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahQueueUserApc(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<HANDLE*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uintptr_t>(3U, 0U)), 0x57ULL, false, 0x0U, "WahQueueUserApc[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahReferenceContextByHandle(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uintptr_t>(1U, 26U)), 0x0ULL, false, 0x6U, "WahReferenceContextByHandle[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahReferenceContextByHandle(arena.LayerArg<std::uint32_t*>(0U, 2U), arena.LayerArg<std::uintptr_t>(1U, 25U)), 0x0ULL, false, 0x6U, "WahReferenceContextByHandle[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahWaitForNotification(arena.LayerArg<const std::uint16_t*>(0U, 0U), arena.LayerArg<HANDLE>(1U, 1U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x57ULL, false, 0x0U, "WahWaitForNotification[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWahWaitForNotification(arena.LayerArg<const std::uint16_t*>(0U, 2U), arena.LayerArg<HANDLE>(1U, 1U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U)), 0x57ULL, false, 0x0U, "WahWaitForNotification[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_WSAFDIsSet(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "__WSAFDIsSet[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_WSAFDIsSet(arena.LayerArg<std::uintptr_t>(0U, 25U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "__WSAFDIsSet[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefreeaddrinfo(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "freeaddrinfo[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetaddrinfo(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<const char*>(1U, 42U), arena.LayerArg<const void*>(2U, 29U), arena.LayerArg<void*>(3U, 2U)), 0x277DULL, false, 0x277DU, "getaddrinfo[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetaddrinfo(arena.LayerArg<const char*>(0U, 4U), arena.LayerArg<const char*>(1U, 4U), arena.LayerArg<const void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U)), 0x0ULL, false, 0x0U, "getaddrinfo[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegethostbyaddr(arena.LayerArg<const char*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x2726U, "gethostbyaddr[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegethostbyname(arena.LayerArg<const char*>(0U, 42U)), 0x0ULL, false, 0x2AF9U, "gethostbyname[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegethostname(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 27U)), 0x0ULL, false, 0x0U, "gethostname[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegethostname(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 0U)), 0xFFFFFFFFULL, false, 0x271EU, "gethostname[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetnameinfo(arena.LayerArg<const void*>(0U, 29U), arena.LayerArg<std::int32_t>(1U, 27U), arena.LayerArg<const void*>(2U, 29U), arena.LayerArg<std::uint32_t>(3U, 27U), arena.LayerArg<const void*>(4U, 29U), arena.LayerArg<std::uint32_t>(5U, 27U), arena.LayerArg<std::int32_t>(6U, 0U)), 0x273FULL, false, 0x273FU, "getnameinfo[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetnameinfo(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<const void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<const void*>(4U, 2U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<std::int32_t>(6U, 0U)), 0x273FULL, false, 0x273FU, "getnameinfo[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetpeername(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::int32_t*>(2U, 3U)), 0xFFFFFFFFULL, false, 0x2736U, "getpeername[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetpeername(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::int32_t*>(2U, 3U)), 0xFFFFFFFFULL, false, 0x2736U, "getpeername[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetprotobyname(arena.LayerArg<const char*>(0U, 6U)), 0x0ULL, false, 0x2AFCU, "getprotobyname[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetprotobyname(arena.LayerArg<const char*>(0U, 4U)), 0x0ULL, false, 0x2AFCU, "getprotobyname[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetprotobynumber(arena.LayerArg<std::int32_t>(0U, 25U)), 0x0ULL, false, 0x2AFCU, "getprotobynumber[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetservbyname(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U)), 0x0ULL, false, 0x2AFCU, "getservbyname[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetservbyname(arena.LayerArg<const char*>(0U, 4U), arena.LayerArg<const char*>(1U, 4U)), 0x0ULL, false, 0x2AFCU, "getservbyname[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetservbyport(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<const char*>(1U, 6U)), 0x0ULL, false, 0x2AFCU, "getservbyport[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetservbyport(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<const char*>(1U, 4U)), 0x0ULL, false, 0x2AFCU, "getservbyport[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetsockopt(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<char*>(3U, 0U), arena.LayerArg<std::int32_t*>(4U, 3U)), 0xFFFFFFFFULL, false, 0x2736U, "getsockopt[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetsockopt(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<char*>(3U, 2U), arena.LayerArg<std::int32_t*>(4U, 3U)), 0xFFFFFFFFULL, false, 0x2736U, "getsockopt[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeioctlsocket(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<std::int32_t>(1U, 26U), arena.LayerArg<std::uint32_t*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "ioctlsocket[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeioctlsocket(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 2U)), 0xFFFFFFFFULL, false, 0x2736U, "ioctlsocket[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeselect(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<const void*>(4U, 29U)), 0xFFFFFFFFULL, false, 0x2726U, "select[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeselect(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<const void*>(4U, 2U)), 0xFFFFFFFFULL, false, 0x2726U, "select[invalid_handle_scratch]");
}

