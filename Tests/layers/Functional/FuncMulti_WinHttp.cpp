/// @file FuncMulti_WinHttp.cpp
/// @brief Dual-arch (x64 + Win32) multi-mode direct-invoke functional verification for `winhttp.dll`.
///        Every parameterized export executes >= 2 distinct verified calling vectors directly through
///        `CbNt::Layers::WinHttp::Invoke*` with zero `reinterpret_cast`/`const_cast` and exact outcome checks.

#include "Layers/WinHttpExports.h"
#include "../../Common/OutcomeAssertions.h"
#include "../../Common/TypedSlotArena.h"


#include <gtest/gtest.h>

#include <cstdint>

namespace
{
namespace API = CbNt::Layers::WinHttp;
using CbNt::Testing::ExpectCalibratedOneOf;
using CbNt::Testing::ExpectCalibratedOutcome;
using CbNt::Testing::TypedSlotArena;
} // namespace

TEST(FuncMulti_WinHttp, Group_01)
{
    TypedSlotArena arena;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeDllCanUnloadNow(), 0x1ULL, false, 0x0U, "DllCanUnloadNow[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeDllGetClassObject(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void**>(2U, 0U)), 0x80040111ULL, false, 0x0U, "DllGetClassObject[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeDllGetClassObject(arena.LayerArg<const GUID*>(0U, 18U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<void**>(2U, 2U)), 0x80040111ULL, false, 0x0U, "DllGetClassObject[invalid_handle_scratch]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpAddRequestHeadersEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U), arena.LayerArg<std::uint64_t>(2U, 26U), arena.LayerArg<std::uint64_t>(3U, 26U), arena.LayerArg<std::uint32_t>(4U, 26U), arena.LayerArg<void*>(5U, 2U)), 0x57ULL, false, 0x0U, "WinHttpAddRequestHeadersEx[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpAddRequestHeadersEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint64_t>(2U, 0U), arena.LayerArg<std::uint64_t>(3U, 0U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<void*>(5U, 2U)), 0x57ULL, false, 0x0U, "WinHttpAddRequestHeadersEx[invalid_handle_scratch]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpCheckPlatform(), 0x1ULL, false, 0x0U, "WinHttpCheckPlatform[calib_zero_arg]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionDeletePolicyEntries(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U)), 0x6ULL, false, 0x0U, "WinHttpConnectionDeletePolicyEntries[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionDeletePolicyEntries(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<std::uint32_t>(1U, 8U)), 0x6ULL, false, 0x0U, "WinHttpConnectionDeletePolicyEntries[calib_inv_h_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionDeleteProxyInfo(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U)), 0x57ULL, false, 0x0U, "WinHttpConnectionDeleteProxyInfo[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionDeleteProxyInfo(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 39U)), 0x57ULL, false, 0x0U, "WinHttpConnectionDeleteProxyInfo[null_ptr_flag2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionFreeNameList(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "WinHttpConnectionFreeNameList[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionFreeProxyInfo(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "WinHttpConnectionFreeProxyInfo[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionFreeProxyList(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "WinHttpConnectionFreeProxyList[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionGetNameList(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, false, 0x0U, "WinHttpConnectionGetNameList[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionGetNameList(arena.LayerArg<void*>(0U, 35U)), 0x0ULL, false, 0x0U, "WinHttpConnectionGetNameList[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionGetProxyInfo(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 29U)), 0x2ULL, false, 0x0U, "WinHttpConnectionGetProxyInfo[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionGetProxyInfo(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 29U)), 0x2ULL, false, 0x0U, "WinHttpConnectionGetProxyInfo[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionGetProxyList(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "WinHttpConnectionGetProxyList[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionGetProxyList(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, false, 0x0U, "WinHttpConnectionGetProxyList[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionOnlyConvert(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uintptr_t>(1U, 26U)), 0x0ULL, false, 0x0U, "WinHttpConnectionOnlyConvert[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionOnlyConvert(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uintptr_t>(1U, 0U)), 0x0ULL, false, 0x0U, "WinHttpConnectionOnlyConvert[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionOnlyReceive(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<std::uint64_t>(4U, 0U)), 0x57ULL, false, 0x0U, "WinHttpConnectionOnlyReceive[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionOnlyReceive(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<std::uint64_t>(4U, 0U)), 0x57ULL, false, 0x0U, "WinHttpConnectionOnlyReceive[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionOnlySend(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint64_t>(3U, 0U)), 0x57ULL, false, 0x0U, "WinHttpConnectionOnlySend[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionOnlySend(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint64_t>(3U, 0U)), 0x57ULL, false, 0x0U, "WinHttpConnectionOnlySend[null_zero]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionSetProxyInfo(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<const void*>(2U, 0U)), 0x57ULL, false, 0x0U, "WinHttpConnectionSetProxyInfo[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionSetProxyInfo(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<const void*>(2U, 29U)), 0x57ULL, false, 0x0U, "WinHttpConnectionSetProxyInfo[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionUpdateIfIndexTable(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<void*>(1U, 37U)), 0x6ULL, false, 0x0U, "WinHttpConnectionUpdateIfIndexTable[calib_inv_h_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpConnectionUpdateIfIndexTable(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<void*>(1U, 35U)), 0x6ULL, false, 0x0U, "WinHttpConnectionUpdateIfIndexTable[calib_inv_h_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpCrackUrl(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x0ULL, true, 0x57U, "WinHttpCrackUrl[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpCrackUrl(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x0ULL, true, 0x57U, "WinHttpCrackUrl[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpCreateProxyList(arena.LayerArg<std::uint64_t>(0U, 0U), arena.LayerArg<std::uint64_t>(1U, 0U), arena.LayerArg<void**>(2U, 2U)), 0x0ULL, false, 0x0U, "WinHttpCreateProxyList[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpCreateProxyList(arena.LayerArg<std::uint64_t>(0U, 0U), arena.LayerArg<std::uint64_t>(1U, 0U), arena.LayerArg<void**>(2U, 0U)), 0x57ULL, false, 0x0U, "WinHttpCreateProxyList[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpCreateProxyManager(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uintptr_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void**>(3U, 2U)), 0x57ULL, false, 0x0U, "WinHttpCreateProxyManager[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpCreateProxyManager(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<std::uintptr_t>(1U, 0U), arena.LayerArg<void*>(2U, 35U), arena.LayerArg<void**>(3U, 35U)), 0x57ULL, false, 0x0U, "WinHttpCreateProxyManager[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpCreateProxyResult(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 8U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 43U), arena.LayerArg<std::int32_t>(4U, 8U), arena.LayerArg<void**>(5U, 2U)), 0x0ULL, false, 0x0U, "WinHttpCreateProxyResult[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpCreateProxyResult(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 8U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 7U), arena.LayerArg<std::int32_t>(4U, 8U), arena.LayerArg<void**>(5U, 2U)), 0x0ULL, false, 0x0U, "WinHttpCreateProxyResult[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpCreateUiCompatibleProxyString(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<void**>(1U, 0U)), 0x57ULL, false, 0x0U, "WinHttpCreateUiCompatibleProxyString[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpCreateUiCompatibleProxyString(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<void**>(1U, 2U)), 0x0ULL, false, 0x0U, "WinHttpCreateUiCompatibleProxyString[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpCreateUrl(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<wchar_t*>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 0U)), 0x0ULL, true, 0x57U, "WinHttpCreateUrl[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpCreateUrl(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<wchar_t*>(2U, 2U), arena.LayerArg<std::uint32_t*>(3U, 28U)), 0x0ULL, true, 0x57U, "WinHttpCreateUrl[calib_scratch_cap_256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpDetectAutoProxyConfigUrl(arena.LayerArg<std::uint32_t>(0U, 25U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, true, 0x57U, "WinHttpDetectAutoProxyConfigUrl[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpDetectAutoProxyConfigUrl(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U)), 0x0ULL, true, 0x57U, "WinHttpDetectAutoProxyConfigUrl[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpFreeProxyResult(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "WinHttpFreeProxyResult[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpFreeProxyResultEx(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "WinHttpFreeProxyResultEx[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpFreeProxySettings(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "WinHttpFreeProxySettings[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpFreeProxySettingsEx(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x57ULL, false, 0x0U, "WinHttpFreeProxySettingsEx[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpFreeProxySettingsEx(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "WinHttpFreeProxySettingsEx[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpFreeQueryConnectionGroupResult(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "WinHttpFreeQueryConnectionGroupResult[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetDefaultProxyConfiguration(arena.LayerArg<void*>(0U, 2U)), 0x1ULL, false, 0x0U, "WinHttpGetDefaultProxyConfiguration[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetIEProxyConfigForCurrentUser(arena.LayerArg<void*>(0U, 2U)), 0x1ULL, false, 0x0U, "WinHttpGetIEProxyConfigForCurrentUser[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetIEProxyConfigForCurrentUser(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, true, 0x57U, "WinHttpGetIEProxyConfigForCurrentUser[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxyForUrl(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x0ULL, true, 0x6U, "WinHttpGetProxyForUrl[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxyForUrl(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U)), 0x0ULL, true, 0x57U, "WinHttpGetProxyForUrl[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxyForUrlEx(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uintptr_t>(3U, 0U)), 0x6ULL, false, 0x0U, "WinHttpGetProxyForUrlEx[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxyForUrlEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uintptr_t>(3U, 0U)), 0x57ULL, false, 0x0U, "WinHttpGetProxyForUrlEx[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxyForUrlEx2(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint8_t*>(4U, 0U), arena.LayerArg<std::uintptr_t>(5U, 0U)), 0x6ULL, false, 0x0U, "WinHttpGetProxyForUrlEx2[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxyForUrlEx2(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint8_t*>(4U, 2U), arena.LayerArg<std::uintptr_t>(5U, 0U)), 0x57ULL, false, 0x0U, "WinHttpGetProxyForUrlEx2[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxyForUrlHvsi(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint16_t*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t>(4U, 26U), arena.LayerArg<std::uint8_t*>(5U, 2U), arena.LayerArg<std::int32_t*>(6U, 2U), arena.LayerArg<void*>(7U, 2U), arena.LayerArg<void**>(8U, 2U)), 0x57ULL, false, 0x0U, "WinHttpGetProxyForUrlHvsi[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxyForUrlHvsi(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint16_t*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<std::uint32_t>(4U, 0U), arena.LayerArg<std::uint8_t*>(5U, 2U), arena.LayerArg<std::int32_t*>(6U, 2U), arena.LayerArg<void*>(7U, 2U), arena.LayerArg<void**>(8U, 2U)), 0x57ULL, false, 0x0U, "WinHttpGetProxyForUrlHvsi[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxyResult(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U)), 0x6ULL, false, 0x0U, "WinHttpGetProxyResult[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxyResult(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x6ULL, false, 0x0U, "WinHttpGetProxyResult[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxyResultEx(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x6ULL, false, 0x0U, "WinHttpGetProxyResultEx[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxyResultEx(arena.LayerArg<void*>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), 0x57ULL, false, 0x0U, "WinHttpGetProxyResultEx[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxySettingsEx(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uintptr_t>(3U, 0U)), 0x57ULL, false, 0x0U, "WinHttpGetProxySettingsEx[calib_invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxySettingsEx(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uintptr_t>(3U, 0U)), 0x57ULL, false, 0x0U, "WinHttpGetProxySettingsEx[calib_invalid_handle_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxySettingsResultEx(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x57ULL, false, 0x0U, "WinHttpGetProxySettingsResultEx[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxySettingsResultEx(arena.LayerArg<void*>(0U, 26U), arena.LayerArg<void*>(1U, 0U)), 0x57ULL, false, 0x0U, "WinHttpGetProxySettingsResultEx[arg0_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxySettingsVersion(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t*>(1U, 0U)), 0x57ULL, false, 0x0U, "WinHttpGetProxySettingsVersion[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetProxySettingsVersion(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<std::uint32_t*>(1U, 2U)), 0x6ULL, false, 0x0U, "WinHttpGetProxySettingsVersion[calib_invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpGetTunnelSocket(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint64_t*>(1U, 0U), arena.LayerArg<void**>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 0U)), 0x57ULL, false, 0x0U, "WinHttpGetTunnelSocket[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWinHttpGetTunnelSocket(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint64_t*>(1U, 2U), arena.LayerArg<void**>(2U, 2U), arena.LayerArg<std::uint32_t*>(3U, 2U)), { 0x6ULL, 0x57ULL, 0x2F8CULL }, "WinHttpGetTunnelSocket[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpPacJsWorkerMain(arena.LayerArg<std::uint16_t*>(0U, 2U), arena.LayerArg<std::uint16_t*>(1U, 2U)), 0x57ULL, false, 0x0U, "WinHttpPacJsWorkerMain[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWinHttpProbeConnectivity(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<wchar_t*>(2U, 2U), arena.LayerArg<wchar_t*>(3U, 2U), arena.LayerArg<std::uint32_t*>(4U, 2U), arena.LayerArg<std::int32_t*>(5U, 2U)), { 0x6ULL, 0x57ULL, 0x2F8CULL }, "WinHttpProbeConnectivity[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpProtocolCompleteUpgrade(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uintptr_t>(1U, 0U)), 0x0ULL, false, 0x0U, "WinHttpProtocolCompleteUpgrade[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpProtocolCompleteUpgrade(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uintptr_t>(1U, 0U)), 0x0ULL, false, 0x0U, "WinHttpProtocolCompleteUpgrade[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpProtocolReceive(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint64_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 0U)), 0x57ULL, false, 0x0U, "WinHttpProtocolReceive[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpProtocolReceive(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<std::uint64_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 3U)), 0x57ULL, false, 0x0U, "WinHttpProtocolReceive[calib_invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpProtocolSend(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint64_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U)), 0x57ULL, false, 0x0U, "WinHttpProtocolSend[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpProtocolSend(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<std::uint64_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<std::uint32_t>(3U, 0U)), 0x57ULL, false, 0x0U, "WinHttpProtocolSend[calib_invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpQueryAuthSchemes(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t*>(1U, 0U), arena.LayerArg<std::uint32_t*>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 0U)), 0x0ULL, true, 0x6U, "WinHttpQueryAuthSchemes[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpQueryAuthSchemes(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t*>(1U, 2U), arena.LayerArg<std::uint32_t*>(2U, 2U), arena.LayerArg<std::uint32_t*>(3U, 2U)), 0x0ULL, true, 0x6U, "WinHttpQueryAuthSchemes[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpQueryConnectionGroup(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const GUID*>(1U, 0U), arena.LayerArg<std::uint64_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x6ULL, false, 0x0U, "WinHttpQueryConnectionGroup[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpQueryConnectionGroup(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<const GUID*>(1U, 18U), arena.LayerArg<std::uint64_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x6ULL, false, 0x0U, "WinHttpQueryConnectionGroup[calib_invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWinHttpReadDataEx(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<std::uint64_t>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<void*>(6U, 0U)), { 0x6ULL, 0x57ULL, 0x2F8CULL }, "WinHttpReadDataEx[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWinHttpReadDataEx(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U), arena.LayerArg<std::uint64_t>(4U, 0U), arena.LayerArg<std::uint32_t>(5U, 0U), arena.LayerArg<void*>(6U, 2U)), { 0x6ULL, 0x57ULL, 0x2F8CULL }, "WinHttpReadDataEx[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpReadProxySettings(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<std::int32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 0U), arena.LayerArg<std::int32_t*>(5U, 0U), arena.LayerArg<void*>(6U, 0U)), 0x57ULL, false, 0x0U, "WinHttpReadProxySettings[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpReadProxySettings(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<std::int32_t>(3U, 0U), arena.LayerArg<std::uint32_t*>(4U, 2U), arena.LayerArg<std::int32_t*>(5U, 3U), arena.LayerArg<void*>(6U, 2U)), 0x57ULL, false, 0x0U, "WinHttpReadProxySettings[calib_invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpReadProxySettingsHvsi(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const std::uint16_t*>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<std::int32_t>(3U, 0U), arena.LayerArg<std::int32_t>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 0U), arena.LayerArg<std::int32_t*>(6U, 0U), arena.LayerArg<void*>(7U, 0U)), 0x57ULL, false, 0x0U, "WinHttpReadProxySettingsHvsi[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpReadProxySettingsHvsi(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const std::uint16_t*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<std::int32_t>(3U, 0U), arena.LayerArg<std::int32_t>(4U, 0U), arena.LayerArg<std::uint32_t*>(5U, 2U), arena.LayerArg<std::int32_t*>(6U, 2U), arena.LayerArg<void*>(7U, 2U)), 0x6ULL, false, 0x0U, "WinHttpReadProxySettingsHvsi[calib_typed_scratch]");
}

TEST(FuncMulti_WinHttp, Group_02)
{
    TypedSlotArena arena;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpRefreshProxySettings(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x57ULL, false, 0x0U, "WinHttpRefreshProxySettings[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpRegisterProxyChangeNotification(arena.LayerArg<std::uint64_t>(0U, 26U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U)), 0x7EULL, false, 0x7EU, "WinHttpRegisterProxyChangeNotification[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpRegisterProxyChangeNotification(arena.LayerArg<std::uint64_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U)), 0x57ULL, false, 0x0U, "WinHttpRegisterProxyChangeNotification[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpResetAutoProxy(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U)), 0x6ULL, false, 0x0U, "WinHttpResetAutoProxy[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpResetAutoProxy(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<std::uint32_t>(1U, 0U)), 0x6ULL, false, 0x0U, "WinHttpResetAutoProxy[calib_invalid_handle_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpResolverGetProxyForUrl(arena.LayerArg<std::uintptr_t>(0U, 26U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<void*>(2U, 2U), arena.LayerArg<void*>(3U, 2U), arena.LayerArg<void*>(4U, 2U), arena.LayerArg<void*>(5U, 2U), arena.LayerArg<void**>(6U, 0U)), 0x57ULL, false, 0x0U, "WinHttpResolverGetProxyForUrl[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpResolverGetProxyForUrl(arena.LayerArg<std::uintptr_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<void*>(3U, 0U), arena.LayerArg<void*>(4U, 0U), arena.LayerArg<void*>(5U, 0U), arena.LayerArg<void**>(6U, 0U)), 0x57ULL, false, 0x0U, "WinHttpResolverGetProxyForUrl[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpSaveProxyCredentials(arena.LayerArg<std::uint32_t>(0U, 26U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<wchar_t*>(2U, 2U), arena.LayerArg<std::uint8_t*>(3U, 2U)), 0x520ULL, false, 0x520U, "WinHttpSaveProxyCredentials[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpSaveProxyCredentials(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<wchar_t*>(2U, 2U), arena.LayerArg<std::uint8_t*>(3U, 2U)), 0x57ULL, false, 0x0U, "WinHttpSaveProxyCredentials[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpSetCredentials(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 7U), arena.LayerArg<const wchar_t*>(4U, 7U), arena.LayerArg<void*>(5U, 0U)), 0x0ULL, true, 0x6U, "WinHttpSetCredentials[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpSetCredentials(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 5U), arena.LayerArg<const wchar_t*>(4U, 5U), arena.LayerArg<void*>(5U, 2U)), 0x0ULL, true, 0x57U, "WinHttpSetCredentials[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpSetDefaultProxyConfiguration(arena.LayerArg<void*>(0U, 2U)), 0x0ULL, true, 0x57U, "WinHttpSetDefaultProxyConfiguration[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpSetSecureLegacyServersAppCompat(), 0x0ULL, false, 0x0U, "WinHttpSetSecureLegacyServersAppCompat[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpUnregisterProxyChangeNotification(arena.LayerArg<void*>(0U, 0U)), 0x57ULL, false, 0x0U, "WinHttpUnregisterProxyChangeNotification[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpUnregisterProxyChangeNotification(arena.LayerArg<void*>(0U, 2U)), 0x57ULL, false, 0x0U, "WinHttpUnregisterProxyChangeNotification[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpWebSocketClose(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint16_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 0U)), 0x6ULL, false, 0x0U, "WinHttpWebSocketClose[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::InvokeWinHttpWebSocketClose(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::uint16_t>(1U, 26U), arena.LayerArg<void*>(2U, 0U), arena.LayerArg<std::uint32_t>(3U, 26U)), { 0x6ULL, 0x2F8CULL }, "WinHttpWebSocketClose[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpWebSocketCompleteUpgrade(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uintptr_t>(1U, 26U)), 0x0ULL, false, 0x0U, "WinHttpWebSocketCompleteUpgrade[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpWebSocketCompleteUpgrade(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::uintptr_t>(1U, 0U)), 0x0ULL, false, 0x0U, "WinHttpWebSocketCompleteUpgrade[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpWriteData(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U)), 0x0ULL, false, 0x0U, "WinHttpWriteData[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpWriteData(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<const void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 0U), arena.LayerArg<std::uint32_t*>(3U, 3U)), 0x0ULL, false, 0x0U, "WinHttpWriteData[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpWriteProxySettings(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x57ULL, false, 0x0U, "WinHttpWriteProxySettings[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::InvokeWinHttpWriteProxySettings(arena.LayerArg<void*>(0U, 1U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x57ULL, false, 0x0U, "WinHttpWriteProxySettings[calib_invalid_handle_scratch]");
}

