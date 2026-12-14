/// @file Func_Cap3_DnsApi.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `dnsapi.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/DnsApiExports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::DnsApi;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_DnsApi, Group_01)
{
    RaiiBank bank;
    // dnsapi!AdaptiveTimeout_ClearInterfaceSpecificConfiguration
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdaptiveTimeout_ClearInterfaceSpecificConfiguration(), 0x0ULL, false, 0x0U, "AdaptiveTimeout_ClearInterfaceSpecificConfiguration[zero_arg_idempotent]");
    // dnsapi!AdaptiveTimeout_ResetAdaptiveTimeout
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdaptiveTimeout_ResetAdaptiveTimeout(), 0x0ULL, false, 0x0U, "AdaptiveTimeout_ResetAdaptiveTimeout[zero_arg_idempotent]");
    // dnsapi!AddRefQueryBlobEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddRefQueryBlobEx(FromBits<std::int32_t*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "AddRefQueryBlobEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddRefQueryBlobEx(bank.Scratch<std::int32_t*>(0U), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "AddRefQueryBlobEx[invalid_handle_scratch]");
    // dnsapi!Coalesce_UpdateNetVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoalesce_UpdateNetVersion(), 0x0ULL, false, 0x0U, "Coalesce_UpdateNetVersion[calib_zero_arg_v2]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoalesce_UpdateNetVersion(), 0x0ULL, false, 0x0U, "Coalesce_UpdateNetVersion[zero_arg_idempotent_repeat]");
    // dnsapi!DeRefQueryBlobEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeRefQueryBlobEx(FromBits<std::int32_t*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DeRefQueryBlobEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeRefQueryBlobEx(bank.Scratch<std::int32_t*>(0U), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DeRefQueryBlobEx[invalid_handle_scratch]");
    // dnsapi!DelaySortDAServerlist
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDelaySortDAServerlist(), 0x0ULL, false, 0x0U, "DelaySortDAServerlist[zero_arg_idempotent]");
    // dnsapi!DnsApiRealloc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsApiRealloc(FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsApiRealloc[calib_null_zero]");
    // dnsapi!DnsCancelQuery
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsCancelQuery(FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsCancelQuery[null_zero]");
    // dnsapi!DnsCancelQueryRaw
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsCancelQueryRaw(FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsCancelQueryRaw[null_zero]");
    // dnsapi!DnsConnectionDeletePolicyEntries
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionDeletePolicyEntries(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsConnectionDeletePolicyEntries[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionDeletePolicyEntries(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "DnsConnectionDeletePolicyEntries[calib_scalar_ch_7]");
    // dnsapi!DnsConnectionDeleteProxyInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionDeleteProxyInfo(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "DnsConnectionDeleteProxyInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionDeleteProxyInfo(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x0U, "DnsConnectionDeleteProxyInfo[null_ptr_flag1]");
    // dnsapi!DnsConnectionFreeNameList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionFreeNameList(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DnsConnectionFreeNameList[calib_null_zero]");
    // dnsapi!DnsConnectionFreeProxyInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionFreeProxyInfo(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DnsConnectionFreeProxyInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionFreeProxyInfo(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DnsConnectionFreeProxyInfo[calib_null_zero]");
    // dnsapi!DnsConnectionFreeProxyInfoEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionFreeProxyInfoEx(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DnsConnectionFreeProxyInfoEx[calib_null_zero]");
    // dnsapi!DnsConnectionFreeProxyList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionFreeProxyList(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DnsConnectionFreeProxyList[calib_null_zero]");
    // dnsapi!DnsConnectionGetNameList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionGetNameList(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DnsConnectionGetNameList[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionGetNameList(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "DnsConnectionGetNameList[calib_typed_scratch]");
    // dnsapi!DnsConnectionGetProxyInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionGetProxyInfo(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsConnectionGetProxyInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionGetProxyInfo(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 256U)), 0x2ULL, false, 0x0U, "DnsConnectionGetProxyInfo[calib_typed_alpha_cap256]");
    // dnsapi!DnsConnectionGetProxyInfoForHostUrl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionGetProxyInfoForHostUrl(FromBits<const wchar_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsConnectionGetProxyInfoForHostUrl[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionGetProxyInfoForHostUrl(FromPtr<const wchar_t*>(kUrlWide), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(4U, 256U)), 0x490ULL, false, 0x0U, "DnsConnectionGetProxyInfoForHostUrl[calib_typed_alpha_cap256]");
    // dnsapi!DnsConnectionGetProxyInfoForHostUrlEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionGetProxyInfoForHostUrlEx(FromBits<wchar_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsConnectionGetProxyInfoForHostUrlEx[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionGetProxyInfoForHostUrlEx(bank.Scratch<wchar_t*>(0U), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<std::uint16_t*>(4U), bank.SizedStruct<void*>(5U, 256U)), 0x490ULL, false, 0x0U, "DnsConnectionGetProxyInfoForHostUrlEx[calib_typed_alpha_cap256]");
    // dnsapi!DnsConnectionGetProxyList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionGetProxyList(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsConnectionGetProxyList[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionGetProxyList(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "DnsConnectionGetProxyList[calib_typed_alpha_cap256]");
    // dnsapi!DnsConnectionSetPolicyEntries
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionSetPolicyEntries(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "DnsConnectionSetPolicyEntries[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionSetPolicyEntries(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "DnsConnectionSetPolicyEntries[invalid_handle_scratch]");
    // dnsapi!DnsConnectionSetProxyInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionSetProxyInfo(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsConnectionSetProxyInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionSetProxyInfo(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U)), 0x57ULL, false, 0x0U, "DnsConnectionSetProxyInfo[calib_typed_alpha_cap256]");
    // dnsapi!DnsConnectionUpdateIfIndexTable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionUpdateIfIndexTable(FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsConnectionUpdateIfIndexTable[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsConnectionUpdateIfIndexTable(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "DnsConnectionUpdateIfIndexTable[calib_typed_scratch]");
    // dnsapi!DnsDeleteSettings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsDeleteSettings(FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsDeleteSettings[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsDeleteSettings(FromBits<std::uint64_t>(1ULL)), 0x0ULL, false, 0x0U, "DnsDeleteSettings[calib_scalar_one]");
    // dnsapi!DnsDeleteWellKnownServerProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsDeleteWellKnownServerProperty(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x6F4ULL, false, 0x0U, "DnsDeleteWellKnownServerProperty[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsDeleteWellKnownServerProperty(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(1ULL)), 0x6F4ULL, false, 0x0U, "DnsDeleteWellKnownServerProperty[null_first_out_flag1]");
}

TEST(Func_Cap3_DnsApi, Group_02)
{
    RaiiBank bank;
    // dnsapi!DnsDhcpRegisterAddrs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsDhcpRegisterAddrs(FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "DnsDhcpRegisterAddrs[calib_null_zero]");
    // dnsapi!DnsDhcpRegisterInit
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsDhcpRegisterInit(), 0x0ULL, false, 0x0U, "DnsDhcpRegisterInit[zero_arg_idempotent]");
    // dnsapi!DnsDhcpRegisterTerm
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsDhcpRegisterTerm(), 0x0ULL, false, 0x0U, "DnsDhcpRegisterTerm[zero_arg_idempotent]");
    // dnsapi!DnsDhcpSrvRegisterInitEx
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeDnsDhcpSrvRegisterInitEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(0ULL)), { 0x0ULL, 0x57ULL }, "DnsDhcpSrvRegisterInitEx[null_cred_flag1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeDnsDhcpSrvRegisterInitEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0x0ULL, 0x57ULL }, "DnsDhcpSrvRegisterInitEx[null_zero]");
    // dnsapi!DnsDhcpSrvRegisterTerm
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsDhcpSrvRegisterTerm(), 0x0ULL, false, 0x0U, "DnsDhcpSrvRegisterTerm[zero_arg_idempotent]");
    // dnsapi!DnsExtractRecordsFromMessage_UTF8
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsExtractRecordsFromMessage_UTF8(FromBits<void*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsExtractRecordsFromMessage_UTF8[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsExtractRecordsFromMessage_UTF8(bank.Scratch<void*>(0U), FromBits<std::uint16_t>(kScratchBytes), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "DnsExtractRecordsFromMessage_UTF8[calib_typed_alpha_cap256]");
    // dnsapi!DnsExtractRecordsFromMessage_W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsExtractRecordsFromMessage_W(FromBits<void*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsExtractRecordsFromMessage_W[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsExtractRecordsFromMessage_W(bank.Scratch<void*>(0U), FromBits<std::uint16_t>(kScratchBytes), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "DnsExtractRecordsFromMessage_W[calib_typed_alpha_cap256]");
    // dnsapi!DnsFlushResolverCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFlushResolverCache(), 0x1ULL, false, 0x0U, "DnsFlushResolverCache[zero_arg_idempotent]");
    // dnsapi!DnsFlushResolverCacheEntry_A
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFlushResolverCacheEntry_A(FromPtr<const char*>(kSampleAnsi)), 0x1ULL, false, 0x0U, "DnsFlushResolverCacheEntry_A[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFlushResolverCacheEntry_A(FromPtr<const char*>(kEmptyAnsi)), 0x1ULL, false, 0x57U, "DnsFlushResolverCacheEntry_A[invalid_handle_scratch]");
    // dnsapi!DnsFlushResolverCacheEntry_UTF8
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFlushResolverCacheEntry_UTF8(FromPtr<const char*>(kSampleAnsi)), 0x1ULL, false, 0x0U, "DnsFlushResolverCacheEntry_UTF8[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFlushResolverCacheEntry_UTF8(FromPtr<const char*>(kEmptyAnsi)), 0x1ULL, false, 0x57U, "DnsFlushResolverCacheEntry_UTF8[invalid_handle_scratch]");
    // dnsapi!DnsFlushResolverCacheEntry_W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFlushResolverCacheEntry_W(FromPtr<const wchar_t*>(kSampleWide)), 0x1ULL, false, 0x0U, "DnsFlushResolverCacheEntry_W[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFlushResolverCacheEntry_W(FromPtr<const wchar_t*>(kEmptyWide)), 0x1ULL, false, 0x0U, "DnsFlushResolverCacheEntry_W[invalid_handle_scratch]");
    // dnsapi!DnsFreeAdaptersInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeAdaptersInfo(FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeAdaptersInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeAdaptersInfo(FromBits<std::uint32_t>(1ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeAdaptersInfo[null_ptr_flag1]");
    // dnsapi!DnsFreeCustomServers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeCustomServers(FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeCustomServers[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeCustomServers(FromBits<std::uint32_t*>(0ULL), bank.Scratch<void**>(1U)), 0x0ULL, false, 0x0U, "DnsFreeCustomServers[null_first_out_scratch]");
    // dnsapi!DnsFreeNetworkServers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeNetworkServers(FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeNetworkServers[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeNetworkServers(FromBits<std::uint32_t*>(0ULL), bank.Scratch<void**>(1U)), 0x0ULL, false, 0x0U, "DnsFreeNetworkServers[null_first_out_scratch]");
    // dnsapi!DnsFreeNrptRule
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeNrptRule(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeNrptRule[calib_typed_scratch]");
    // dnsapi!DnsFreeNrptRuleNamesList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeNrptRuleNamesList(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeNrptRuleNamesList[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeNrptRuleNamesList(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "DnsFreeNrptRuleNamesList[null_ptr_flag1]");
    // dnsapi!DnsFreePolicyConfig
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreePolicyConfig(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreePolicyConfig[calib_typed_scratch]");
    // dnsapi!DnsFreeWellKnownServerProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeWellKnownServerProperty(FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeWellKnownServerProperty[calib_null_zero]");
    // dnsapi!DnsFreeWellKnownServerPropertyEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeWellKnownServerPropertyEx(FromBits<void**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeWellKnownServerPropertyEx[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeWellKnownServerPropertyEx(FromBits<void**>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "DnsFreeWellKnownServerPropertyEx[null_ptr_flag1]");
    // dnsapi!DnsFreeWellKnownServers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeWellKnownServers(FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeWellKnownServers[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeWellKnownServers(FromBits<std::uint32_t>(1ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeWellKnownServers[null_ptr_flag1]");
    // dnsapi!DnsFreeZtClientCertConfig
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeZtClientCertConfig(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeZtClientCertConfig[calib_null_zero]");
    // dnsapi!DnsFreeZtConfig
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeZtConfig(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeZtConfig[calib_null_zero]");
    // dnsapi!DnsFreeZtRules
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeZtRules(FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeZtRules[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeZtRules(FromBits<std::uint32_t>(1ULL), FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeZtRules[null_ptr_flag1]");
    // dnsapi!DnsFreeZtSettings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeZtSettings(FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeZtSettings[calib_null_zero]");
    // dnsapi!DnsFreeZtTrustedCa
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeZtTrustedCa(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeZtTrustedCa[calib_null_zero]");
}

TEST(Func_Cap3_DnsApi, Group_03)
{
    RaiiBank bank;
    // dnsapi!DnsFreeZtTrustedServers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeZtTrustedServers(FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeZtTrustedServers[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsFreeZtTrustedServers(FromBits<std::uint32_t>(1ULL), FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "DnsFreeZtTrustedServers[null_ptr_flag1]");
    // dnsapi!DnsGetApplicationSettings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetApplicationSettings(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "DnsGetApplicationSettings[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetApplicationSettings(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint64_t*>(1U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsGetApplicationSettings[calib_typed_scratch]");
    // dnsapi!DnsGetCacheRecords
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeDnsGetCacheRecords(FromBits<std::uint64_t>(1ULL), bank.Scratch<void**>(1U)), { 0x0ULL, 0x57ULL }, "DnsGetCacheRecords[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetCacheRecords(FromBits<std::uint64_t>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "DnsGetCacheRecords[calib_null_zero]");
    // dnsapi!DnsGetDdrInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetDdrInfo(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsGetDdrInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetDdrInfo(bank.Scratch<wchar_t*>(0U), bank.SizedStruct<std::uint32_t*>(1U, 256U), InvalidHandle<void*>()), 0x57ULL, false, 0x0U, "DnsGetDdrInfo[calib_typed_scratch]");
    // dnsapi!DnsGetDdrInfoCancel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetDdrInfoCancel(FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsGetDdrInfoCancel[null_zero]");
    // dnsapi!DnsGetNrptRule
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetNrptRule(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsGetNrptRule[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetNrptRule(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U)), 0x2ULL, false, 0x0U, "DnsGetNrptRule[calib_typed_alpha_cap256]");
    // dnsapi!DnsGetNrptRuleNamesList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetNrptRuleNamesList(FromBits<std::uint64_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "DnsGetNrptRuleNamesList[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetNrptRuleNamesList(bank.Scratch<std::uint64_t*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "DnsGetNrptRuleNamesList[calib_typed_scratch]");
    // dnsapi!DnsGetPolicyTableInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetPolicyTableInfo(FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x57ULL, false, 0x0U, "DnsGetPolicyTableInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetPolicyTableInfo(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint64_t*>(2U), bank.Scratch<std::int32_t*>(3U)), 0x10D8ULL, false, 0x0U, "DnsGetPolicyTableInfo[calib_typed_alpha_cap256]");
    // dnsapi!DnsGetProxyInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetProxyInformation(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsGetProxyInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetProxyInformation(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x57ULL, false, 0x0U, "DnsGetProxyInformation[invalid_handle_scratch]");
    // dnsapi!DnsGetProxyInformationEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetProxyInformationEx(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsGetProxyInformationEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetProxyInformationEx(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x57ULL, false, 0x0U, "DnsGetProxyInformationEx[invalid_handle_scratch]");
    // dnsapi!DnsGetSettings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetSettings(FromBits<std::uintptr_t>(0ULL)), 0x6F4ULL, false, 0x0U, "DnsGetSettings[null_zero]");
    // dnsapi!DnsGetWellKnownServerProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetWellKnownServerProperty(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint64_t*>(2U)), 0x6F4ULL, false, 0x0U, "DnsGetWellKnownServerProperty[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetWellKnownServerProperty(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<std::uint64_t*>(2U, 32U)), 0x6F4ULL, false, 0x0U, "DnsGetWellKnownServerProperty[calib_typed_sized32]");
    // dnsapi!DnsGetWellKnownServers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetWellKnownServers(FromBits<std::uint64_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "DnsGetWellKnownServers[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsGetWellKnownServers(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0x57ULL, false, 0x0U, "DnsGetWellKnownServers[calib_null_zero]");
    // dnsapi!DnsIp6ReverseNameToAddressW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsIp6ReverseNameToAddressW(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x0U, "DnsIp6ReverseNameToAddressW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsIp6ReverseNameToAddressW(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "DnsIp6ReverseNameToAddressW[calib_typed_scratch]");
    // dnsapi!DnsIsFlatRecord
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsIsFlatRecord(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(1ULL), bank.Scratch<std::int32_t*>(2U)), 0x57ULL, false, 0x0U, "DnsIsFlatRecord[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsIsFlatRecord(FromBits<void*>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x57ULL, false, 0x0U, "DnsIsFlatRecord[calib_null_zero]");
    // dnsapi!DnsIsZtEnabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsIsZtEnabled(), 0x0ULL, false, 0x0U, "DnsIsZtEnabled[calib_zero_arg]");
    // dnsapi!DnsLogEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsLogEvent(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int64_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsLogEvent[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsLogEvent(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int64_t*>(2U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsLogEvent[calib_typed_scratch]");
    // dnsapi!DnsModifyRecordsInSet_A
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsModifyRecordsInSet_A(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsModifyRecordsInSet_A[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsModifyRecordsInSet_A(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x57ULL, false, 0x0U, "DnsModifyRecordsInSet_A[invalid_handle_scratch]");
    // dnsapi!DnsModifyRecordsInSet_UTF8
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsModifyRecordsInSet_UTF8(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsModifyRecordsInSet_UTF8[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsModifyRecordsInSet_UTF8(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x57ULL, false, 0x0U, "DnsModifyRecordsInSet_UTF8[invalid_handle_scratch]");
    // dnsapi!DnsModifyRecordsInSet_W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsModifyRecordsInSet_W(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsModifyRecordsInSet_W[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsModifyRecordsInSet_W(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x57ULL, false, 0x0U, "DnsModifyRecordsInSet_W[invalid_handle_scratch]");
    // dnsapi!DnsNameCompareEx_UTF8
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsNameCompareEx_UTF8(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), 0x4ULL, false, 0x57U, "DnsNameCompareEx_UTF8[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsNameCompareEx_UTF8(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x4ULL, false, 0x0U, "DnsNameCompareEx_UTF8[calib_null_zero]");
    // dnsapi!DnsNameCompareEx_W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsNameCompareEx_W(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0ULL)), 0x4ULL, false, 0x57U, "DnsNameCompareEx_W[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsNameCompareEx_W(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x4ULL, false, 0x0U, "DnsNameCompareEx_W[calib_null_zero]");
    // dnsapi!DnsNameCompare_UTF8
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsNameCompare_UTF8(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x1ULL, false, 0x0U, "DnsNameCompare_UTF8[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsNameCompare_UTF8(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x1ULL, false, 0x0U, "DnsNameCompare_UTF8[calib_null_zero]");
    // dnsapi!DnsNotifyProxyConfigChangePrivate
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeDnsNotifyProxyConfigChangePrivate(), { 0x0ULL, 0x5ULL, 0x48ULL }, "DnsNotifyProxyConfigChangePrivate[zero_arg_idempotent]");
    // dnsapi!DnsNotifyResolver
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsNotifyResolver(FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DnsNotifyResolver[null_zero]");
}

TEST(Func_Cap3_DnsApi, Group_04)
{
    RaiiBank bank;
    // dnsapi!DnsNotifyResolverEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsNotifyResolverEx(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "DnsNotifyResolverEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsNotifyResolverEx(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "DnsNotifyResolverEx[alt_flags_invalid]");
    // dnsapi!DnsQueryConfigAllocEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsQueryConfigAllocEx(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, true, 0x57U, "DnsQueryConfigAllocEx[alt_flags_invalid]");
    // dnsapi!DnsQueryConfigDword
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsQueryConfigDword(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "DnsQueryConfigDword[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsQueryConfigDword(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "DnsQueryConfigDword[invalid_handle_scratch]");
    // dnsapi!DnsQueryEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsQueryEx(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x57ULL, false, 0x0U, "DnsQueryEx[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsQueryEx(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsQueryEx[null_zero]");
    // dnsapi!DnsQueryRaw
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsQueryRaw(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x57ULL, false, 0x0U, "DnsQueryRaw[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsQueryRaw(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsQueryRaw[null_zero]");
    // dnsapi!DnsQueryRawResultFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsQueryRawResultFree(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DnsQueryRawResultFree[null_zero]");
    // dnsapi!DnsQuery_A
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsQuery_A(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint16_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void**>(5U)), 0x0ULL, false, 0x0U, "DnsQuery_A[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsQuery_A(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint16_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void**>(5U)), 0x57ULL, false, 0x57U, "DnsQuery_A[alt_flags_invalid]");
    // dnsapi!DnsQuery_UTF8
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsQuery_UTF8(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint16_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void**>(5U)), 0x0ULL, false, 0x0U, "DnsQuery_UTF8[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsQuery_UTF8(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint16_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void**>(5U)), 0x57ULL, false, 0x57U, "DnsQuery_UTF8[alt_flags_invalid]");
    // dnsapi!DnsQuery_W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsQuery_W(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint16_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void**>(5U)), 0x0ULL, false, 0x0U, "DnsQuery_W[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsQuery_W(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint16_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void**>(5U)), 0x57ULL, false, 0x0U, "DnsQuery_W[alt_flags_invalid]");
    // dnsapi!DnsRecordBuild_W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsRecordBuild_W(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint8_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, true, 0x254FU, "DnsRecordBuild_W[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsRecordBuild_W(FromBits<std::uintptr_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, true, 0xDU, "DnsRecordBuild_W[calib_null_zero]");
    // dnsapi!DnsRecordCopyEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsRecordCopyEx(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsRecordCopyEx[invalid_handle_scratch]");
    // dnsapi!DnsRecordListUnmapV4MappedAAAAInPlace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsRecordListUnmapV4MappedAAAAInPlace(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsRecordListUnmapV4MappedAAAAInPlace[calib_null_zero]");
    // dnsapi!DnsRecordSetCompare
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsRecordSetCompare(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DnsRecordSetCompare[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsRecordSetCompare(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x1ULL, false, 0x0U, "DnsRecordSetCompare[calib_scratch_zero_len]");
    // dnsapi!DnsRecordSetCopyEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsRecordSetCopyEx(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsRecordSetCopyEx[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsRecordSetCopyEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsRecordSetCopyEx[calib_null_zero]");
    // dnsapi!DnsRecordSetDetach
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsRecordSetDetach(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DnsRecordSetDetach[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsRecordSetDetach(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "DnsRecordSetDetach[calib_typed_scratch]");
    // dnsapi!DnsRemoveNrptRule
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsRemoveNrptRule(FromBits<const wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "DnsRemoveNrptRule[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsRemoveNrptRule(FromPtr<const wchar_t*>(kAlphaWide)), 0x2ULL, false, 0x0U, "DnsRemoveNrptRule[calib_typed_alpha_cap256]");
    // dnsapi!DnsReplaceRecordSetA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsReplaceRecordSetA(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsReplaceRecordSetA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsReplaceRecordSetA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x57ULL, false, 0x0U, "DnsReplaceRecordSetA[invalid_handle_scratch]");
    // dnsapi!DnsReplaceRecordSetUTF8
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsReplaceRecordSetUTF8(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsReplaceRecordSetUTF8[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsReplaceRecordSetUTF8(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x57ULL, false, 0x0U, "DnsReplaceRecordSetUTF8[invalid_handle_scratch]");
    // dnsapi!DnsReplaceRecordSetW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsReplaceRecordSetW(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsReplaceRecordSetW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsReplaceRecordSetW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x57ULL, false, 0x0U, "DnsReplaceRecordSetW[invalid_handle_scratch]");
    // dnsapi!DnsResolverOp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsResolverOp(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "DnsResolverOp[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsResolverOp(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "DnsResolverOp[calib_sample_str]");
    // dnsapi!DnsResolverQueryHvsi
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsResolverQueryHvsi(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint16_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6F4ULL, false, 0x0U, "DnsResolverQueryHvsi[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsResolverQueryHvsi(FromBits<const wchar_t*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6F4ULL, false, 0x0U, "DnsResolverQueryHvsi[null_zero]");
    // dnsapi!DnsServiceBrowse
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceBrowse(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x57ULL, false, 0x0U, "DnsServiceBrowse[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceBrowse(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsServiceBrowse[null_zero]");
    // dnsapi!DnsServiceBrowseCancel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceBrowseCancel(FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsServiceBrowseCancel[null_zero]");
    // dnsapi!DnsServiceConstructInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceConstructInstance(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t**>(0ULL), FromBits<const wchar_t**>(0ULL)), 0x0ULL, false, 0x0U, "DnsServiceConstructInstance[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceConstructInstance(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<const wchar_t**>(8U), bank.Scratch<const wchar_t**>(9U)), 0x0ULL, false, 0x0U, "DnsServiceConstructInstance[calib_typed_alpha_cap256]");
    // dnsapi!DnsServiceCopyInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceCopyInstance(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DnsServiceCopyInstance[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceCopyInstance(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "DnsServiceCopyInstance[calib_typed_scratch]");
}

TEST(Func_Cap3_DnsApi, Group_05)
{
    RaiiBank bank;
    // dnsapi!DnsServiceDeRegister
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceDeRegister(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x57ULL, false, 0x0U, "DnsServiceDeRegister[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceDeRegister(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsServiceDeRegister[null_zero]");
    // dnsapi!DnsServiceRegister
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceRegister(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x57ULL, false, 0x0U, "DnsServiceRegister[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceRegister(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsServiceRegister[null_zero]");
    // dnsapi!DnsServiceRegisterCancel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceRegisterCancel(FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsServiceRegisterCancel[null_zero]");
    // dnsapi!DnsServiceResolve
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceResolve(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x57ULL, false, 0x0U, "DnsServiceResolve[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceResolve(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsServiceResolve[null_zero]");
    // dnsapi!DnsServiceResolveCancel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsServiceResolveCancel(FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsServiceResolveCancel[null_zero]");
    // dnsapi!DnsSetApplicationSettings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsSetApplicationSettings(FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsSetApplicationSettings[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsSetApplicationSettings(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "DnsSetApplicationSettings[calib_sample_str]");
    // dnsapi!DnsSetConfigDword
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsSetConfigDword(FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsSetConfigDword[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsSetConfigDword(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "DnsSetConfigDword[calib_sample_str]");
    // dnsapi!DnsSetConfigValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsSetConfigValue(FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsSetConfigValue[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsSetConfigValue(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "DnsSetConfigValue[calib_sample_str]");
    // dnsapi!DnsSetNrptRules
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsSetNrptRules(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "DnsSetNrptRules[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsSetNrptRules(FromBits<std::uintptr_t>(2ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "DnsSetNrptRules[arg0_two]");
    // dnsapi!DnsSetSettings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsSetSettings(FromBits<std::uintptr_t>(0ULL)), 0x6F4ULL, false, 0x0U, "DnsSetSettings[null_zero]");
    // dnsapi!DnsSetWellKnownServerProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsSetWellKnownServerProperty(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6F4ULL, false, 0x0U, "DnsSetWellKnownServerProperty[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsSetWellKnownServerProperty(FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x6F4ULL, false, 0x0U, "DnsSetWellKnownServerProperty[arg0_one]");
    // dnsapi!DnsStartMulticastQuery
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsStartMulticastQuery(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsStartMulticastQuery[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsStartMulticastQuery(bank.Scratch<void*>(0U), InvalidHandle<void*>()), 0x57ULL, false, 0x0U, "DnsStartMulticastQuery[calib_typed_scratch]");
    // dnsapi!DnsStopMulticastQuery
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsStopMulticastQuery(bank.Scratch<void*>(0U)), 0x57ULL, false, 0x0U, "DnsStopMulticastQuery[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsStopMulticastQuery(FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "DnsStopMulticastQuery[null_zero]");
    // dnsapi!DnsStringToAddress
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsStringToAddress(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::int32_t*>(1U), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::int32_t*>(3U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, true, 0x2550U, "DnsStringToAddress[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsStringToAddress(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::int32_t*>(1U), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<std::int32_t*>(3U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, true, 0x2550U, "DnsStringToAddress[calib_typed_scratch]");
    // dnsapi!DnsTraceServerConfig
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsTraceServerConfig(bank.Scratch<void**>(0U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "DnsTraceServerConfig[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsTraceServerConfig(bank.Scratch<void**>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DnsTraceServerConfig[invalid_handle_scratch]");
    // dnsapi!DnsUpdateCaptivePortalPresence
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsUpdateCaptivePortalPresence(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "DnsUpdateCaptivePortalPresence[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsUpdateCaptivePortalPresence(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "DnsUpdateCaptivePortalPresence[alt_flags_invalid]");
    // dnsapi!DnsValidateName_UTF8
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsValidateName_UTF8(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), 0x7BULL, false, 0x0U, "DnsValidateName_UTF8[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsValidateName_UTF8(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x7BULL, false, 0x0U, "DnsValidateName_UTF8[calib_null_zero]");
    // dnsapi!DnsValidateServerArray_A
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsValidateServerArray_A(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "DnsValidateServerArray_A[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsValidateServerArray_A(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x57U, "DnsValidateServerArray_A[invalid_handle_scratch]");
    // dnsapi!DnsValidateServerArray_W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsValidateServerArray_W(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "DnsValidateServerArray_W[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsValidateServerArray_W(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "DnsValidateServerArray_W[invalid_handle_scratch]");
    // dnsapi!DnsValidateServerStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsValidateServerStatus(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "DnsValidateServerStatus[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsValidateServerStatus(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "DnsValidateServerStatus[invalid_handle_scratch]");
    // dnsapi!DnsValidateServer_A
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsValidateServer_A(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "DnsValidateServer_A[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsValidateServer_A(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x57U, "DnsValidateServer_A[invalid_handle_scratch]");
    // dnsapi!DnsValidateServer_W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsValidateServer_W(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "DnsValidateServer_W[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsValidateServer_W(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "DnsValidateServer_W[invalid_handle_scratch]");
    // dnsapi!DnsWriteQuestionToBuffer_UTF8
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsWriteQuestionToBuffer_UTF8(bank.Scratch<void*>(0U), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "DnsWriteQuestionToBuffer_UTF8[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsWriteQuestionToBuffer_UTF8(bank.Scratch<void*>(0U), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "DnsWriteQuestionToBuffer_UTF8[calib_typed_scratch]");
    // dnsapi!DnsWriteQuestionToBuffer_W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsWriteQuestionToBuffer_W(bank.Scratch<void*>(0U), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "DnsWriteQuestionToBuffer_W[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDnsWriteQuestionToBuffer_W(bank.Scratch<void*>(0U), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "DnsWriteQuestionToBuffer_W[calib_typed_scratch]");
    // dnsapi!Dns_BuildPacket
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDns_BuildPacket(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(1ULL), bank.Scratch<char*>(2U), FromBits<std::uint16_t>(1ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, true, 0xDU, "Dns_BuildPacket[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDns_BuildPacket(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<char*>(2U), FromBits<std::uint16_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, true, 0xDU, "Dns_BuildPacket[alt_flags_invalid]");
}

TEST(Func_Cap3_DnsApi, Group_06)
{
    RaiiBank bank;
    // dnsapi!Dns_CacheServiceStopIssued
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDns_CacheServiceStopIssued(), 0x0ULL, false, 0x0U, "Dns_CacheServiceStopIssued[calib_zero_arg_v2]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDns_CacheServiceStopIssued(), 0x0ULL, false, 0x0U, "Dns_CacheServiceStopIssued[zero_arg_idempotent_repeat]");
    // dnsapi!Dns_FreeMsgBuf
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDns_FreeMsgBuf(FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "Dns_FreeMsgBuf[calib_null_zero]");
    // dnsapi!Dns_ParseMessage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDns_ParseMessage(bank.Scratch<std::int64_t*>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "Dns_ParseMessage[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDns_ParseMessage(bank.SizedStruct<std::int64_t*>(0U, 32U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "Dns_ParseMessage[calib_typed_sized32]");
    // dnsapi!Faz_AreServerListsInSameNameSpace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFaz_AreServerListsInSameNameSpace(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "Faz_AreServerListsInSameNameSpace[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFaz_AreServerListsInSameNameSpace(FromBits<wchar_t*>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Faz_AreServerListsInSameNameSpace[arg0_one]");
    // dnsapi!FlushDnsPolicyUnreachableStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlushDnsPolicyUnreachableStatus(), 0x0ULL, false, 0x0U, "FlushDnsPolicyUnreachableStatus[zero_arg_idempotent]");
    // dnsapi!NetInfo_Copy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNetInfo_Copy(bank.Scratch<void**>(0U)), 0x0ULL, false, 0x0U, "NetInfo_Copy[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNetInfo_Copy(FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "NetInfo_Copy[calib_null_zero]");
    // dnsapi!NetInfo_CopyNetworkIndex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNetInfo_CopyNetworkIndex(bank.Scratch<void**>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NetInfo_CopyNetworkIndex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNetInfo_CopyNetworkIndex(FromBits<void**>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NetInfo_CopyNetworkIndex[opt_null_out]");
    // dnsapi!Query_InProcSetCompletion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQuery_InProcSetCompletion(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "Query_InProcSetCompletion[invalid_handle_scratch]");
    // dnsapi!Reg_FreeUpdateInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReg_FreeUpdateInfo(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Reg_FreeUpdateInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReg_FreeUpdateInfo(FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "Reg_FreeUpdateInfo[null_ptr_flag1]");
    // dnsapi!Security_ContextListTimeout
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSecurity_ContextListTimeout(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "Security_ContextListTimeout[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSecurity_ContextListTimeout(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Security_ContextListTimeout[alt_flags_invalid]");
    // dnsapi!Socket_ClearMessageSockets
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSocket_ClearMessageSockets(bank.Scratch<std::uint64_t*>(0U)), 0x0ULL, false, 0x0U, "Socket_ClearMessageSockets[invalid_handle_scratch]");
    // dnsapi!Socket_Create
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSocket_Create(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint16_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Socket_Create[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSocket_Create(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint16_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Socket_Create[invalid_handle_scratch]");
    // dnsapi!Trace_Reset
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTrace_Reset(), 0x0ULL, false, 0x0U, "Trace_Reset[zero_arg_idempotent]");
    // dnsapi!Util_IsRunningOnXboxOne
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUtil_IsRunningOnXboxOne(), 0x0ULL, false, 0x0U, "Util_IsRunningOnXboxOne[zero_arg_idempotent]");
}
