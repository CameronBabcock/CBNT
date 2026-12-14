/// @file Func_Cap3_WinHttp.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `winhttp.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/WinHttpExports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::WinHttp;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_WinHttp, Group_01)
{
    RaiiBank bank;
    // winhttp!DllCanUnloadNow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllCanUnloadNow(), 0x1ULL, false, 0x0U, "DllCanUnloadNow[zero_arg_idempotent]");
    // winhttp!DllGetClassObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllGetClassObject(InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>(), FromBits<void**>(0ULL)), 0x80040111ULL, false, 0x0U, "DllGetClassObject[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllGetClassObject(InvalidGuidPtr<const GUID*>(), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(2U)), 0x80040111ULL, false, 0x0U, "DllGetClassObject[invalid_handle_scratch]");
    // winhttp!WinHttpAddRequestHeadersEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpAddRequestHeadersEx(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(5U)), 0x57ULL, false, 0x0U, "WinHttpAddRequestHeadersEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpAddRequestHeadersEx(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x57ULL, false, 0x0U, "WinHttpAddRequestHeadersEx[invalid_handle_scratch]");
    // winhttp!WinHttpConnectionDeletePolicyEntries
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionDeletePolicyEntries(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "WinHttpConnectionDeletePolicyEntries[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionDeletePolicyEntries(InvalidHandle<void*>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x6ULL, false, 0x0U, "WinHttpConnectionDeletePolicyEntries[calib_inv_h_scratch]");
    // winhttp!WinHttpConnectionDeleteProxyInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionDeleteProxyInfo(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpConnectionDeleteProxyInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionDeleteProxyInfo(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(2ULL)), 0x57ULL, false, 0x0U, "WinHttpConnectionDeleteProxyInfo[null_ptr_flag2]");
    // winhttp!WinHttpConnectionFreeNameList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionFreeNameList(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WinHttpConnectionFreeNameList[null_zero]");
    // winhttp!WinHttpConnectionFreeProxyInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionFreeProxyInfo(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WinHttpConnectionFreeProxyInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionFreeProxyInfo(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WinHttpConnectionFreeProxyInfo[null_zero]");
    // winhttp!WinHttpConnectionFreeProxyList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionFreeProxyList(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WinHttpConnectionFreeProxyList[null_zero]");
    // winhttp!WinHttpConnectionGetNameList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionGetNameList(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "WinHttpConnectionGetNameList[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionGetNameList(bank.SizedStruct<void*>(0U, 32U)), 0x0ULL, false, 0x0U, "WinHttpConnectionGetNameList[calib_typed_sized32]");
    // winhttp!WinHttpConnectionGetProxyInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionGetProxyInfo(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 256U)), 0x2ULL, false, 0x0U, "WinHttpConnectionGetProxyInfo[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionGetProxyInfo(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 256U)), 0x2ULL, false, 0x0U, "WinHttpConnectionGetProxyInfo[calib_typed_scratch]");
    // winhttp!WinHttpConnectionGetProxyList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionGetProxyList(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "WinHttpConnectionGetProxyList[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionGetProxyList(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "WinHttpConnectionGetProxyList[calib_typed_scratch]");
    // winhttp!WinHttpConnectionOnlyConvert
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionOnlyConvert(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "WinHttpConnectionOnlyConvert[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionOnlyConvert(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "WinHttpConnectionOnlyConvert[invalid_handle_scratch]");
    // winhttp!WinHttpConnectionOnlyReceive
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionOnlyReceive(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpConnectionOnlyReceive[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionOnlyReceive(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpConnectionOnlyReceive[invalid_handle_scratch]");
    // winhttp!WinHttpConnectionOnlySend
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionOnlySend(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpConnectionOnlySend[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionOnlySend(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpConnectionOnlySend[null_zero]");
    // winhttp!WinHttpConnectionSetProxyInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionSetProxyInfo(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpConnectionSetProxyInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionSetProxyInfo(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U)), 0x57ULL, false, 0x0U, "WinHttpConnectionSetProxyInfo[calib_typed_alpha_cap256]");
    // winhttp!WinHttpConnectionUpdateIfIndexTable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionUpdateIfIndexTable(InvalidHandle<void*>(), bank.SizedStruct<void*>(1U, 64U)), 0x6ULL, false, 0x0U, "WinHttpConnectionUpdateIfIndexTable[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpConnectionUpdateIfIndexTable(InvalidHandle<void*>(), bank.SizedStruct<void*>(1U, 32U)), 0x6ULL, false, 0x0U, "WinHttpConnectionUpdateIfIndexTable[calib_inv_h_sized32]");
    // winhttp!WinHttpCrackUrl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpCrackUrl(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, true, 0x57U, "WinHttpCrackUrl[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpCrackUrl(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x57U, "WinHttpCrackUrl[calib_null_zero]");
    // winhttp!WinHttpCreateProxyList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpCreateProxyList(FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL), bank.Scratch<void**>(2U)), 0x0ULL, false, 0x0U, "WinHttpCreateProxyList[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpCreateProxyList(FromBits<std::uint64_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpCreateProxyList[null_zero]");
    // winhttp!WinHttpCreateProxyManager
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpCreateProxyManager(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U)), 0x57ULL, false, 0x0U, "WinHttpCreateProxyManager[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpCreateProxyManager(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(2U, 32U), bank.SizedStruct<void**>(3U, 32U)), 0x57ULL, false, 0x0U, "WinHttpCreateProxyManager[calib_typed_sized32]");
    // winhttp!WinHttpCreateProxyResult
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpCreateProxyResult(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<void**>(5U)), 0x0ULL, false, 0x0U, "WinHttpCreateProxyResult[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpCreateProxyResult(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<void**>(5U)), 0x0ULL, false, 0x0U, "WinHttpCreateProxyResult[calib_typed_scratch]");
    // winhttp!WinHttpCreateUiCompatibleProxyString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpCreateUiCompatibleProxyString(FromBits<const wchar_t*>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpCreateUiCompatibleProxyString[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpCreateUiCompatibleProxyString(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void**>(1U)), 0x0ULL, false, 0x0U, "WinHttpCreateUiCompatibleProxyString[calib_typed_alpha_cap256]");
    // winhttp!WinHttpCreateUrl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpCreateUrl(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, true, 0x57U, "WinHttpCreateUrl[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpCreateUrl(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, true, 0x57U, "WinHttpCreateUrl[calib_scratch_cap_256]");
    // winhttp!WinHttpDetectAutoProxyConfigUrl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpDetectAutoProxyConfigUrl(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(1U)), 0x0ULL, true, 0x57U, "WinHttpDetectAutoProxyConfigUrl[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpDetectAutoProxyConfigUrl(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, true, 0x57U, "WinHttpDetectAutoProxyConfigUrl[invalid_handle_scratch]");
    // winhttp!WinHttpFreeProxyResult
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpFreeProxyResult(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WinHttpFreeProxyResult[calib_null_zero]");
    // winhttp!WinHttpFreeProxyResultEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpFreeProxyResultEx(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WinHttpFreeProxyResultEx[calib_null_zero]");
}

TEST(Func_Cap3_WinHttp, Group_02)
{
    RaiiBank bank;
    // winhttp!WinHttpFreeProxySettings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpFreeProxySettings(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WinHttpFreeProxySettings[calib_null_zero]");
    // winhttp!WinHttpFreeProxySettingsEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpFreeProxySettingsEx(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpFreeProxySettingsEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpFreeProxySettingsEx(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WinHttpFreeProxySettingsEx[null_ptr_flag1]");
    // winhttp!WinHttpFreeQueryConnectionGroupResult
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpFreeQueryConnectionGroupResult(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WinHttpFreeQueryConnectionGroupResult[calib_null_zero]");
    // winhttp!WinHttpGetDefaultProxyConfiguration
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetDefaultProxyConfiguration(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "WinHttpGetDefaultProxyConfiguration[invalid_handle_scratch]");
    // winhttp!WinHttpGetIEProxyConfigForCurrentUser
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetIEProxyConfigForCurrentUser(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "WinHttpGetIEProxyConfigForCurrentUser[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetIEProxyConfigForCurrentUser(FromBits<void*>(0ULL)), 0x0ULL, true, 0x57U, "WinHttpGetIEProxyConfigForCurrentUser[null_zero]");
    // winhttp!WinHttpGetProxyForUrl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxyForUrl(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, true, 0x6U, "WinHttpGetProxyForUrl[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxyForUrl(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, true, 0x57U, "WinHttpGetProxyForUrl[invalid_handle_scratch]");
    // winhttp!WinHttpGetProxyForUrlEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxyForUrlEx(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6ULL, false, 0x0U, "WinHttpGetProxyForUrlEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxyForUrlEx(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpGetProxyForUrlEx[invalid_handle_scratch]");
    // winhttp!WinHttpGetProxyForUrlEx2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxyForUrlEx2(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6ULL, false, 0x0U, "WinHttpGetProxyForUrlEx2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxyForUrlEx2(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpGetProxyForUrlEx2[invalid_handle_scratch]");
    // winhttp!WinHttpGetProxyForUrlHvsi
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxyForUrlHvsi(bank.Scratch<void*>(0U), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint8_t*>(5U), bank.Scratch<std::int32_t*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void**>(8U)), 0x57ULL, false, 0x0U, "WinHttpGetProxyForUrlHvsi[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxyForUrlHvsi(bank.Scratch<void*>(0U), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(5U), bank.Scratch<std::int32_t*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void**>(8U)), 0x57ULL, false, 0x0U, "WinHttpGetProxyForUrlHvsi[invalid_handle_scratch]");
    // winhttp!WinHttpGetProxyResult
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxyResult(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x6ULL, false, 0x0U, "WinHttpGetProxyResult[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxyResult(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x6ULL, false, 0x0U, "WinHttpGetProxyResult[null_zero]");
    // winhttp!WinHttpGetProxyResultEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxyResultEx(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x6ULL, false, 0x0U, "WinHttpGetProxyResultEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxyResultEx(FromBits<void*>(1ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpGetProxyResultEx[arg0_one]");
    // winhttp!WinHttpGetProxySettingsEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxySettingsEx(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpGetProxySettingsEx[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxySettingsEx(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpGetProxySettingsEx[calib_invalid_handle_zero]");
    // winhttp!WinHttpGetProxySettingsResultEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxySettingsResultEx(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpGetProxySettingsResultEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxySettingsResultEx(FromBits<void*>(1ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpGetProxySettingsResultEx[arg0_one]");
    // winhttp!WinHttpGetProxySettingsVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxySettingsVersion(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpGetProxySettingsVersion[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetProxySettingsVersion(InvalidHandle<void*>(), bank.Scratch<std::uint32_t*>(1U)), 0x6ULL, false, 0x0U, "WinHttpGetProxySettingsVersion[calib_invalid_handle_scratch]");
    // winhttp!WinHttpGetTunnelSocket
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpGetTunnelSocket(bank.Scratch<void*>(0U), FromBits<std::uint64_t*>(0ULL), FromBits<void**>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpGetTunnelSocket[opt_null_out]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWinHttpGetTunnelSocket(bank.Scratch<void*>(0U), bank.Scratch<std::uint64_t*>(1U), bank.Scratch<void**>(2U), bank.Scratch<std::uint32_t*>(3U)), { 0x6ULL, 0x57ULL, 0x2F8CULL }, "WinHttpGetTunnelSocket[invalid_handle_scratch]");
    // winhttp!WinHttpPacJsWorkerMain
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpPacJsWorkerMain(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<std::uint16_t*>(1U)), 0x57ULL, false, 0x0U, "WinHttpPacJsWorkerMain[calib_typed_scratch]");
    // winhttp!WinHttpProbeConnectivity
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWinHttpProbeConnectivity(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), bank.Scratch<wchar_t*>(2U), bank.Scratch<wchar_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::int32_t*>(5U)), { 0x6ULL, 0x57ULL, 0x2F8CULL }, "WinHttpProbeConnectivity[invalid_handle_scratch]");
    // winhttp!WinHttpProtocolCompleteUpgrade
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpProtocolCompleteUpgrade(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "WinHttpProtocolCompleteUpgrade[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpProtocolCompleteUpgrade(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "WinHttpProtocolCompleteUpgrade[null_zero]");
    // winhttp!WinHttpProtocolReceive
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpProtocolReceive(FromBits<void*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpProtocolReceive[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpProtocolReceive(InvalidHandle<void*>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x57ULL, false, 0x0U, "WinHttpProtocolReceive[calib_invalid_handle_scratch]");
    // winhttp!WinHttpProtocolSend
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpProtocolSend(FromBits<void*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpProtocolSend[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpProtocolSend(InvalidHandle<void*>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpProtocolSend[calib_invalid_handle_scratch]");
    // winhttp!WinHttpQueryAuthSchemes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpQueryAuthSchemes(bank.Scratch<void*>(0U), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, true, 0x6U, "WinHttpQueryAuthSchemes[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpQueryAuthSchemes(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, true, 0x6U, "WinHttpQueryAuthSchemes[invalid_handle_scratch]");
    // winhttp!WinHttpQueryConnectionGroup
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpQueryConnectionGroup(FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL)), 0x6ULL, false, 0x0U, "WinHttpQueryConnectionGroup[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpQueryConnectionGroup(InvalidHandle<void*>(), InvalidGuidPtr<const GUID*>(), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(3U)), 0x6ULL, false, 0x0U, "WinHttpQueryConnectionGroup[calib_invalid_handle_scratch]");
    // winhttp!WinHttpReadDataEx
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWinHttpReadDataEx(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), { 0x6ULL, 0x57ULL, 0x2F8CULL }, "WinHttpReadDataEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeWinHttpReadDataEx(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U)), { 0x6ULL, 0x57ULL, 0x2F8CULL }, "WinHttpReadDataEx[invalid_handle_scratch]");
    // winhttp!WinHttpReadProxySettings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpReadProxySettings(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpReadProxySettings[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpReadProxySettings(InvalidHandle<void*>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.OutLen<std::int32_t*>(5U, 0ULL), bank.Scratch<void*>(6U)), 0x57ULL, false, 0x0U, "WinHttpReadProxySettings[calib_invalid_handle_scratch]");
    // winhttp!WinHttpReadProxySettingsHvsi
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpReadProxySettingsHvsi(FromBits<void*>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpReadProxySettingsHvsi[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpReadProxySettingsHvsi(bank.Scratch<void*>(0U), bank.Scratch<const std::uint16_t*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<std::int32_t*>(6U), bank.Scratch<void*>(7U)), 0x6ULL, false, 0x0U, "WinHttpReadProxySettingsHvsi[calib_typed_scratch]");
}

TEST(Func_Cap3_WinHttp, Group_03)
{
    RaiiBank bank;
    // winhttp!WinHttpRefreshProxySettings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpRefreshProxySettings(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpRefreshProxySettings[calib_null_zero]");
    // winhttp!WinHttpRegisterProxyChangeNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpRegisterProxyChangeNotification(FromBits<std::uint64_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x7EULL, false, 0x7EU, "WinHttpRegisterProxyChangeNotification[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpRegisterProxyChangeNotification(FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x57ULL, false, 0x0U, "WinHttpRegisterProxyChangeNotification[invalid_handle_scratch]");
    // winhttp!WinHttpResetAutoProxy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpResetAutoProxy(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "WinHttpResetAutoProxy[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpResetAutoProxy(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "WinHttpResetAutoProxy[calib_invalid_handle_zero]");
    // winhttp!WinHttpResolverGetProxyForUrl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpResolverGetProxyForUrl(FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpResolverGetProxyForUrl[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpResolverGetProxyForUrl(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpResolverGetProxyForUrl[null_zero]");
    // winhttp!WinHttpSetCredentials
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpSetCredentials(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x0ULL, true, 0x6U, "WinHttpSetCredentials[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpSetCredentials(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(5U)), 0x0ULL, true, 0x57U, "WinHttpSetCredentials[invalid_handle_scratch]");
    // winhttp!WinHttpSetDefaultProxyConfiguration
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpSetDefaultProxyConfiguration(bank.Scratch<void*>(0U)), 0x0ULL, true, 0x57U, "WinHttpSetDefaultProxyConfiguration[invalid_handle_scratch]");
    // winhttp!WinHttpSetSecureLegacyServersAppCompat
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpSetSecureLegacyServersAppCompat(), 0x0ULL, false, 0x0U, "WinHttpSetSecureLegacyServersAppCompat[zero_arg_idempotent]");
    // winhttp!WinHttpUnregisterProxyChangeNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpUnregisterProxyChangeNotification(FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpUnregisterProxyChangeNotification[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpUnregisterProxyChangeNotification(bank.Scratch<void*>(0U)), 0x57ULL, false, 0x0U, "WinHttpUnregisterProxyChangeNotification[calib_typed_scratch]");
    // winhttp!WinHttpWebSocketCompleteUpgrade
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpWebSocketCompleteUpgrade(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "WinHttpWebSocketCompleteUpgrade[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpWebSocketCompleteUpgrade(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "WinHttpWebSocketCompleteUpgrade[invalid_handle_scratch]");
    // winhttp!WinHttpWriteData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpWriteData(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x0U, "WinHttpWriteData[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpWriteData(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x0U, "WinHttpWriteData[invalid_handle_scratch]");
    // winhttp!WinHttpWriteProxySettings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpWriteProxySettings(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "WinHttpWriteProxySettings[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWinHttpWriteProxySettings(InvalidHandle<void*>(), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "WinHttpWriteProxySettings[calib_invalid_handle_scratch]");
}
