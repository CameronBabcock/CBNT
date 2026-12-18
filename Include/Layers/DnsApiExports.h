#pragma once
// clang-format off

/// @file DnsApiExports.h
/// @brief Complete Build 10.0.26340.10032 C++23 export catalog & oracle-verified dynamic resolvers for dnsapi.dll.
/// @note DNS client resolver & packet API.
///       Total exports: 353 | Typed wrappers: 352/352 (100.0%: 352 semantic + 0 guarded oracle slot-count) | SysWOW64 oracle-verified: 352 | Data: 1 | Untyped: 0 | Forwarded: 0 | Undocumented: 307 | Added in 26340: 3.

#include "LayerCommon.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace CbNt::Layers::DnsApi
{
inline constexpr const wchar_t* ModuleName = L"dnsapi.dll";
inline constexpr std::string_view ModuleId = "dnsapi";
inline constexpr std::size_t kExportCount = 353U;
inline constexpr std::size_t kTypedWrapperCount = 352U;
inline constexpr std::size_t kSemanticTypedCount = 352U;
inline constexpr std::size_t kOracleSlotCount = 0U;
inline constexpr std::size_t kOracleVerifiedCount = 352U;
inline constexpr std::size_t kDataExportCount = 1U;
inline constexpr std::size_t kRetiredForwarderCount = 0U;
inline constexpr std::size_t kUntypedExportCount = 0U;
inline constexpr std::size_t kForwardedCount = 0U;
inline constexpr std::size_t kUndocumentedCount = 307U;
inline constexpr std::size_t kAddedIn26340Count = 3U;

inline constexpr std::array<ExportDescriptor, 353U> kExports{{
    ExportDescriptor{ "AdaptiveTimeout_ClearInterfaceSpecificConfiguration", 11U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "AdaptiveTimeout_ResetAdaptiveTimeout", 12U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "AddRefQueryBlobEx", 13U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "BreakRecordsIntoBlob", 14U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "Coalesce_UpdateNetVersion", 15U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "CombineRecordsInBlob", 16U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "CreateSendBlob", 17U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DeRefQueryBlobEx", 18U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "DelaySortDAServerlist", 19U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "DnsAcquireContextHandle_A", 20U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DnsAcquireContextHandle_W", 21U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DnsAddrArrayAddAddr", 22U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 16, false },
    ExportDescriptor{ "DnsAddrArrayAddIp4", 23U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "DnsAddrArrayCreate", 24U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsAddrBuildFromDnsRecord", 25U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "DnsAllocateRecord", 26U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsApiAlloc", 27U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsApiAllocZero", 28U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsApiFree", 29U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsApiHeapReset", 30U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "DnsApiOnNetworkChange", 31U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "DnsApiRealloc", 32U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsApiSetDebugGlobals", 33U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsAsyncRegisterHostAddrs", 34U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::RetiredStubOracleVerified, 40, false },
    ExportDescriptor{ "DnsAsyncRegisterInit", 35U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsAsyncRegisterTerm", 36U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "DnsBuildDotHost", 37U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "DnsCancelQuery", 38U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DnsCancelQueryRaw", 39U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DnsCheckNrptRuleIntegrity", 40U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsCheckNrptRules", 41U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "DnsCleanupTcpConnections", 42U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsConnectionDeletePolicyEntries", 43U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsConnectionDeletePolicyEntriesByAppSid", 44U, ExportKind::Function, DocStatus::Undocumented, 26340U, 2, true, "", "General", AbiSource::DecompOracleVerified, -1, false },
    ExportDescriptor{ "DnsConnectionDeletePolicyEntriesPrivate", 45U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "DnsConnectionDeleteProxyInfo", 46U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsConnectionFreeNameList", 47U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsConnectionFreeProxyInfo", 48U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsConnectionFreeProxyInfoEx", 49U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsConnectionFreeProxyList", 50U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsConnectionGetHandleForHostUrlPrivate", 51U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "DnsConnectionGetNameList", 52U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsConnectionGetProxyInfo", 53U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsConnectionGetProxyInfoForHostUrl", 54U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "DnsConnectionGetProxyInfoForHostUrlEx", 55U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "DnsConnectionGetProxyList", 56U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsConnectionSetPolicyEntries", 57U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsConnectionSetPolicyEntriesPrivate", 58U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsConnectionSetProxyInfo", 59U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsConnectionUpdateIfIndexTable", 60U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsCopyStringEx", 61U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::RetiredStubOracleVerified, 20, false },
    ExportDescriptor{ "DnsCreateReverseNameStringForIpAddress", 62U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsCreateStandardDnsNameCopy", 63U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "DnsCreateStringCopy", 64U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "DnsDeRegisterLocal", 65U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "DnsDeleteSettings", 66U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::ManualOracleVerified, 8, false },
    ExportDescriptor{ "DnsDeleteWellKnownServerProperty", 67U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsDhcpRegisterAddrs", 68U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "DnsDhcpRegisterHostAddrs", 69U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::RetiredStubOracleVerified, 40, false },
    ExportDescriptor{ "DnsDhcpRegisterInit", 70U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "DnsDhcpRegisterTerm", 71U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "DnsDhcpRemoveRegistrations", 72U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "DnsDhcpSrvRegisterHostAddr", 73U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsDhcpSrvRegisterHostAddrEx", 74U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsDhcpSrvRegisterHostName", 75U, ExportKind::Function, DocStatus::Undocumented, 26100U, 12, true, "", "General", AbiSource::RetiredStubOracleVerified, 48, false },
    ExportDescriptor{ "DnsDhcpSrvRegisterHostNameEx", 76U, ExportKind::Function, DocStatus::Undocumented, 26100U, 11, true, "", "General", AbiSource::ManualOracleVerified, 60, false },
    ExportDescriptor{ "DnsDhcpSrvRegisterInit", 77U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "DnsDhcpSrvRegisterInitEx", 78U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsDhcpSrvRegisterInitialize", 79U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsDhcpSrvRegisterTerm", 80U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "DnsDisableIdnEncoding", 81U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "DnsDowncaseDnsNameLabel", 82U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 16, false },
    ExportDescriptor{ "DnsExtractRecordsFromMessage_UTF8", 83U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DnsExtractRecordsFromMessage_W", 84U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DnsFindAuthoritativeZone", 85U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 16, false },
    ExportDescriptor{ "DnsFlushResolverCache", 86U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "DnsFlushResolverCacheEntry_A", 87U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsFlushResolverCacheEntry_UTF8", 88U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsFlushResolverCacheEntry_W", 89U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsFree", 90U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DnsFreeAdaptersInfo", 91U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsFreeConfigStructure", 92U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "DnsFreeCustomServers", 93U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsFreeNetworkServers", 94U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsFreeNrptRule", 95U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsFreeNrptRuleNamesList", 96U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsFreePolicyConfig", 97U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsFreeProxyName", 98U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DnsFreeWellKnownServerProperty", 99U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsFreeWellKnownServerPropertyEx", 100U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsFreeWellKnownServers", 101U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsFreeZtClientCertConfig", 102U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsFreeZtConfig", 103U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsFreeZtRules", 104U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsFreeZtSettings", 105U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsFreeZtTrustedCa", 106U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsFreeZtTrustedServers", 107U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsGetAdaptersInfo", 108U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "DnsGetApplicationIdentifier", 109U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "DnsGetApplicationSettings", 110U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "DnsGetBufferLengthForStringCopy", 111U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 16, false },
    ExportDescriptor{ "DnsGetCacheDataTable", 112U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "DnsGetCacheDataTableEx", 113U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "DnsGetCacheRecords", 114U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "DnsGetDdrInfo", 115U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsGetDdrInfoCancel", 116U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsGetDdrInfoInternal", 117U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsGetDnsServerList", 118U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsGetDomainName", 119U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 0, false },
    ExportDescriptor{ "DnsGetInterfaceSettings", 120U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "DnsGetInterfaceSettingsInProc", 121U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "DnsGetLastFailedUpdateInfo", 122U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsGetNetworkServers", 123U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "DnsGetNrptRule", 124U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsGetNrptRuleNamesList", 125U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsGetPolicyTableInfo", 126U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "DnsGetPolicyTableInfoPrivate", 127U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "DnsGetPrimaryDomainName_A", 128U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "DnsGetProxyInfoPrivate", 129U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "DnsGetProxyInformation", 130U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "DnsGetProxyInformationEx", 131U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::ManualOracleVerified, 28, false },
    ExportDescriptor{ "DnsGetQueryRetryTimeouts", 132U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::RetiredStubOracleVerified, 24, false },
    ExportDescriptor{ "DnsGetSettings", 133U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsGetWellKnownServerProperty", 134U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsGetWellKnownServers", 135U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 16, false },
    ExportDescriptor{ "DnsGetZtClientCertConfig", 136U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "DnsGetZtConfig", 137U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsGetZtFilterIds", 138U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsGetZtRules", 139U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "DnsGetZtSettings", 140U, ExportKind::Function, DocStatus::Undocumented, 26340U, 5, true, "", "General", AbiSource::ManualOracleVerified, -1, false },
    ExportDescriptor{ "DnsGetZtTrustedCa", 141U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "DnsGetZtTrustedServers", 142U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "DnsGlobals", 143U, ExportKind::Data, DocStatus::Undocumented, 26100U, -1, false, "", "General", AbiSource::PeDataExport, -1, false },
    ExportDescriptor{ "DnsIp6AddressToReverseNameW", 144U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "DnsIp6ReverseNameToAddressW", 145U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsIpv6AddressToString", 146U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "DnsIpv6StringToAddress", 147U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "DnsIsAMailboxType", 148U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 0, false },
    ExportDescriptor{ "DnsIsFlatRecord", 149U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "DnsIsNSECType", 150U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 0, false },
    ExportDescriptor{ "DnsIsStatusRcode", 151U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 0, false },
    ExportDescriptor{ "DnsIsStringCountValidForTextType", 152U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "DnsIsZtEnabled", 10U, ExportKind::Function, DocStatus::Documented, 26100U, 0, true, "", "General", AbiSource::SdkOracleVerified, 0, false },
    ExportDescriptor{ "DnsLogEvent", 153U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "DnsMapRcodeToStatus", 154U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 0, false },
    ExportDescriptor{ "DnsModifyRecordsInSet_A", 155U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "DnsModifyRecordsInSet_UTF8", 156U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "DnsModifyRecordsInSet_W", 157U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "DnsNameCompareEx_A", 158U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "DnsNameCompareEx_UTF8", 159U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "DnsNameCompareEx_W", 160U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsNameCompare_A", 161U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DnsNameCompare_UTF8", 162U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsNameCompare_W", 163U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DnsNameCopy", 164U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::RetiredStubOracleVerified, 24, false },
    ExportDescriptor{ "DnsNameCopyAllocate", 165U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 16, false },
    ExportDescriptor{ "DnsNetworkInfo_CreateFromFAZ", 166U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::RetiredStubOracleVerified, 20, false },
    ExportDescriptor{ "DnsNetworkInformation_CreateFromFAZ", 167U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 16, false },
    ExportDescriptor{ "DnsNotifyProxyConfigChangePrivate", 168U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "DnsNotifyResolver", 169U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsNotifyResolverClusterIp", 170U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "DnsNotifyResolverEx", 171U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "DnsQueryConfig", 172U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "DnsQueryConfigAllocEx", 173U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsQueryConfigDword", 174U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "DnsQueryEx", 175U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DnsQueryExA", 176U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsQueryExUTF8", 177U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsQueryExW", 178U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsQueryRaw", 179U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DnsQueryRawResultFree", 180U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DnsQuery_A", 181U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "DnsQuery_UTF8", 182U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "DnsQuery_W", 183U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "DnsRecordBuild_UTF8", 184U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::RetiredStubOracleVerified, 28, false },
    ExportDescriptor{ "DnsRecordBuild_W", 185U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "DnsRecordCompare", 186U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DnsRecordCopyEx", 187U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DnsRecordListFree", 188U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DnsRecordListUnmapV4MappedAAAAInPlace", 189U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "DnsRecordSetCompare", 190U, ExportKind::Function, DocStatus::Documented, 26100U, 4, true, "", "General", AbiSource::SdkOracleVerified, 16, false },
    ExportDescriptor{ "DnsRecordSetCopyEx", 191U, ExportKind::Function, DocStatus::Documented, 26100U, 3, true, "", "General", AbiSource::SdkOracleVerified, 12, false },
    ExportDescriptor{ "DnsRecordSetDetach", 192U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsRecordStringForType", 193U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsRecordStringForWritableType", 194U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "DnsRecordTypeForName", 195U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "DnsRegisterLocal", 196U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 16, false },
    ExportDescriptor{ "DnsReleaseContextHandle", 197U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DnsRemoveNrptRule", 198U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsRemoveRegistrations", 199U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "DnsReplaceRecordSetA", 200U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "DnsReplaceRecordSetUTF8", 201U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "DnsReplaceRecordSetW", 202U, ExportKind::Function, DocStatus::Documented, 26100U, 5, true, "", "General", AbiSource::SdkOracleVerified, 20, false },
    ExportDescriptor{ "DnsResetQueryRetryTimeouts", 203U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 16, false },
    ExportDescriptor{ "DnsResolverOp", 204U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsResolverQueryHvsi", 205U, ExportKind::Function, DocStatus::Undocumented, 26100U, 8, true, "", "General", AbiSource::CrossDllOracleVerified, 32, false },
    ExportDescriptor{ "DnsScreenLocalAddrsForRegistration", 206U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "DnsServiceBrowse", 207U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DnsServiceBrowseCancel", 208U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DnsServiceConstructInstance", 209U, ExportKind::Function, DocStatus::Documented, 26100U, 10, true, "", "General", AbiSource::SdkOracleVerified, 40, false },
    ExportDescriptor{ "DnsServiceCopyInstance", 210U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DnsServiceDeRegister", 211U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DnsServiceFreeInstance", 212U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DnsServiceRegister", 213U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DnsServiceRegisterCancel", 214U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DnsServiceResolve", 215U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DnsServiceResolveCancel", 216U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DnsSetApplicationSettings", 217U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsSetConfigDword", 218U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsSetConfigValue", 219U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "DnsSetInterfaceSettings", 220U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 20, false },
    ExportDescriptor{ "DnsSetNrptRule", 221U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "DnsSetNrptRules", 222U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "DnsSetQueryRetryTimeouts", 223U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::RetiredStubOracleVerified, 24, false },
    ExportDescriptor{ "DnsSetSettings", 224U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsSetWellKnownServerProperty", 225U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsSetZtSettings", 226U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::ManualOracleVerified, 12, false },
    ExportDescriptor{ "DnsSplitDotHost", 227U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "DnsStartMulticastQuery", 228U, ExportKind::Function, DocStatus::Documented, 26100U, 2, true, "", "General", AbiSource::SdkOracleVerified, 8, false },
    ExportDescriptor{ "DnsStatusString", 229U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "DnsStopMulticastQuery", 230U, ExportKind::Function, DocStatus::Documented, 26100U, 1, true, "", "General", AbiSource::SdkOracleVerified, 4, false },
    ExportDescriptor{ "DnsStringCopyAllocateEx", 231U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 16, false },
    ExportDescriptor{ "DnsStringToAddress", 232U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::CrossDllOracleVerified, 24, false },
    ExportDescriptor{ "DnsTraceServerConfig", 233U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsUnicodeToUtf8", 234U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "DnsUpdate", 235U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::RetiredStubOracleVerified, 20, false },
    ExportDescriptor{ "DnsUpdateCaptivePortalPresence", 236U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "DnsUpdateMachinePresence", 237U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "DnsUpdateTest_A", 238U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "DnsUpdateTest_UTF8", 239U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "DnsUpdateTest_W", 240U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "DnsUtf8ToUnicode", 241U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "DnsValidateNameOrIp_TempW", 242U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "DnsValidateName_A", 243U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsValidateName_UTF8", 244U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsValidateName_W", 245U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsValidateServerArray_A", 246U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsValidateServerArray_W", 247U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsValidateServerStatus", 248U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsValidateServer_A", 249U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsValidateServer_W", 250U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "DnsValidateUtf8Byte", 251U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "DnsWriteQuestionToBuffer_UTF8", 252U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "DnsWriteQuestionToBuffer_W", 253U, ExportKind::Function, DocStatus::Documented, 26100U, 6, true, "", "General", AbiSource::SdkOracleVerified, 24, false },
    ExportDescriptor{ "DnsWriteReverseNameStringForIpAddress", 254U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "DnsWriteReverseNameStringForIpAddressW", 255U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "DnsZtHelperGetSettings", 256U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::ManualOracleVerified, 24, false },
    ExportDescriptor{ "DnsZtHelperProcessClientCerts", 257U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "DnsZtHelperPromoteConfig", 258U, ExportKind::Function, DocStatus::Undocumented, 26340U, 2, true, "", "General", AbiSource::DecompOracleVerified, -1, false },
    ExportDescriptor{ "DnsZtNotifyDnscache", 259U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "Dns_AddRecordsToMessage", 260U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "Dns_AllocateMsgBuf", 261U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "Dns_BuildPacket", 262U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "Dns_CacheServiceCleanup", 263U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "Dns_CacheServiceInit", 264U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "Dns_CacheServiceInitEx", 265U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "Dns_CacheServiceStopIssued", 266U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "Dns_CleanupWinsock", 267U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "Dns_CloseConnection", 268U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "Dns_CloseSocket", 269U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "Dns_CreateMulticastSocket", 270U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::RetiredStubOracleVerified, 20, false },
    ExportDescriptor{ "Dns_CreateSocket", 271U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "Dns_CreateSocketEx", 272U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::RetiredStubOracleVerified, 20, false },
    ExportDescriptor{ "Dns_ExtractRecordsFromMessage", 273U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "Dns_FindAuthoritativeZoneLib", 274U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 16, false },
    ExportDescriptor{ "Dns_FreeMsgBuf", 275U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "Dns_GetRandomXid", 276U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "Dns_InitializeMsgBuf", 277U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "Dns_InitializeMsgRemoteSockaddr", 278U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "Dns_InitializeWinsock", 279U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "Dns_OpenTcpConnectionAndSend", 280U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "Dns_ParseMessage", 281U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "Dns_ParsePacketRecord", 282U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "Dns_PingAdapterServers", 283U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "Dns_ReadPacketName", 284U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::RetiredStubOracleVerified, 20, false },
    ExportDescriptor{ "Dns_ReadPacketNameAllocate", 285U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::RetiredStubOracleVerified, 20, false },
    ExportDescriptor{ "Dns_ReadRecordStructureFromPacket", 286U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "Dns_RecvTcp", 287U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "Dns_ResetNetworkInfo", 288U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "Dns_SendAndRecvUdp", 289U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::RetiredStubOracleVerified, 20, false },
    ExportDescriptor{ "Dns_SendEx", 290U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "Dns_SetRecordDatalength", 291U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "Dns_SetRecordsScopeId", 292U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "Dns_SetRecordsSection", 293U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "Dns_SetRecordsTtl", 294U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "Dns_SkipPacketName", 295U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 0, false },
    ExportDescriptor{ "Dns_SkipToRecord", 296U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "Dns_UpdateLib", 297U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::RetiredStubOracleVerified, 20, false },
    ExportDescriptor{ "Dns_UpdateLibEx", 298U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::RetiredStubOracleVerified, 28, false },
    ExportDescriptor{ "Dns_WriteDottedNameToPacket", 299U, ExportKind::Function, DocStatus::Undocumented, 26100U, 6, true, "", "General", AbiSource::RetiredStubOracleVerified, 16, false },
    ExportDescriptor{ "Dns_WriteQuestionToMessage", 300U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 16, false },
    ExportDescriptor{ "Dns_WriteRecordStructureToPacketEx", 301U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::RetiredStubOracleVerified, 20, false },
    ExportDescriptor{ "ExtraInfo_Init", 302U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "Faz_AreServerListsInSameNameSpace", 303U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "FlushDnsPolicyUnreachableStatus", 304U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "GetCurrentTimeInSeconds", 305U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "HostsFile_Close", 306U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "HostsFile_Open", 307U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "HostsFile_ReadLine", 308U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "IpHelp_IsAddrOnLink", 309U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "Local_GetRecordsForLocalName", 310U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "Local_GetRecordsForLocalNameEx", 311U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "NetInfo_Build", 312U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "NetInfo_BuildEx", 313U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NetInfo_Clean", 314U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "NetInfo_Copy", 315U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "NetInfo_CopyNetworkIndex", 316U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "NetInfo_CreatePerNetworkNetinfo", 317U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "NetInfo_Free", 318U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "NetInfo_GetAdapterByAddress", 319U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NetInfo_GetAdapterByInterfaceIndex", 320U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "NetInfo_GetAdapterByName", 321U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "NetInfo_IsAddrConfig", 322U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "NetInfo_IsForUpdate", 323U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "NetInfo_IsTcpipConfigChange", 324U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "NetInfo_ResetServerPriorities", 325U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "NetInfo_UpdateDnsInterfaceConfigChange", 326U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::DecompOracleVerified, 4, false },
    ExportDescriptor{ "NetInfo_UpdateNetworkProperties", 327U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::CrossDllOracleVerified, 28, false },
    ExportDescriptor{ "NetInfo_UpdateServerReachability", 328U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::DecompOracleVerified, 12, false },
    ExportDescriptor{ "QueryDirectEx", 329U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::RetiredStubOracleVerified, 40, false },
    ExportDescriptor{ "Query_Cancel", 330U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "Query_InProcSetCompletion", 331U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "Query_Main", 332U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "Reg_FreeUpdateInfo", 333U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "Reg_GetValueEx", 334U, ExportKind::Function, DocStatus::Undocumented, 26100U, 7, true, "", "General", AbiSource::RetiredStubOracleVerified, 28, false },
    ExportDescriptor{ "Reg_ReadGlobalsEx", 335U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "Reg_ReadUpdateInfo", 336U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::CrossDllOracleVerified, 8, false },
    ExportDescriptor{ "Security_ContextListTimeout", 337U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "Send_AndRecvUdpWithParam", 338U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "Send_MessagePrivate", 339U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "Send_MessagePrivateEx", 340U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "Send_OpenTcpConnectionAndSend", 341U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::RetiredStubOracleVerified, 12, false },
    ExportDescriptor{ "Socket_CacheCleanup", 342U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "Socket_CacheInit", 343U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "Socket_CleanupWinsock", 344U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "Socket_ClearMessageSockets", 345U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "Socket_CloseEx", 346U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::DecompOracleVerified, 8, false },
    ExportDescriptor{ "Socket_CloseMessageSockets", 347U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "Socket_Create", 348U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "Socket_CreateMulticast", 349U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::RetiredStubOracleVerified, 20, false },
    ExportDescriptor{ "Socket_InitWinsock", 350U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::RetiredStubOracleVerified, 4, false },
    ExportDescriptor{ "Socket_JoinMulticast", 351U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "Socket_RecvFrom", 352U, ExportKind::Function, DocStatus::Undocumented, 26100U, 10, true, "", "General", AbiSource::CrossDllOracleVerified, 40, false },
    ExportDescriptor{ "Socket_SetMulticastInterface", 353U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::CrossDllOracleVerified, 16, false },
    ExportDescriptor{ "Socket_SetMulticastLoopBack", 354U, ExportKind::Function, DocStatus::Undocumented, 26100U, 3, true, "", "General", AbiSource::CrossDllOracleVerified, 12, false },
    ExportDescriptor{ "Socket_SetTtl", 355U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "Socket_TcpListen", 356U, ExportKind::Function, DocStatus::Undocumented, 26100U, 1, true, "", "General", AbiSource::CrossDllOracleVerified, 4, false },
    ExportDescriptor{ "ThreadPool_QueueWork", 357U, ExportKind::Function, DocStatus::Undocumented, 26100U, 2, true, "", "General", AbiSource::RetiredStubOracleVerified, 8, false },
    ExportDescriptor{ "Trace_Reset", 358U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::CrossDllOracleVerified, 0, false },
    ExportDescriptor{ "Update_ReplaceAddressRecordsW", 359U, ExportKind::Function, DocStatus::Undocumented, 26100U, 5, true, "", "General", AbiSource::CrossDllOracleVerified, 20, false },
    ExportDescriptor{ "Util_IsIp6Running", 360U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "Util_IsRunningOnXboxOne", 361U, ExportKind::Function, DocStatus::Undocumented, 26100U, 0, true, "", "General", AbiSource::DecompOracleVerified, 0, false },
    ExportDescriptor{ "WriteDnsNrptRulesToRegistry", 362U, ExportKind::Function, DocStatus::Undocumented, 26100U, 4, true, "", "General", AbiSource::RetiredStubOracleVerified, 16, false },
}};

/// @brief Dynamic wrapper for `AdaptiveTimeout_ClearInterfaceSpecificConfiguration` (ord=11 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnAdaptiveTimeout_ClearInterfaceSpecificConfiguration = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnAdaptiveTimeout_ClearInterfaceSpecificConfiguration, LoadError> ResolveAdaptiveTimeout_ClearInterfaceSpecificConfiguration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAdaptiveTimeout_ClearInterfaceSpecificConfiguration>(s_cache, ModuleName, "AdaptiveTimeout_ClearInterfaceSpecificConfiguration");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeAdaptiveTimeout_ClearInterfaceSpecificConfiguration() noexcept
{
    const auto fn = ResolveAdaptiveTimeout_ClearInterfaceSpecificConfiguration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `AdaptiveTimeout_ResetAdaptiveTimeout` (ord=12 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnAdaptiveTimeout_ResetAdaptiveTimeout = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnAdaptiveTimeout_ResetAdaptiveTimeout, LoadError> ResolveAdaptiveTimeout_ResetAdaptiveTimeout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAdaptiveTimeout_ResetAdaptiveTimeout>(s_cache, ModuleName, "AdaptiveTimeout_ResetAdaptiveTimeout");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeAdaptiveTimeout_ResetAdaptiveTimeout() noexcept
{
    const auto fn = ResolveAdaptiveTimeout_ResetAdaptiveTimeout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `AddRefQueryBlobEx` (ord=13 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnAddRefQueryBlobEx = void(CBNT_WINAPI*)(std::int32_t* mem, const char* text, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnAddRefQueryBlobEx, LoadError> ResolveAddRefQueryBlobEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnAddRefQueryBlobEx>(s_cache, ModuleName, "AddRefQueryBlobEx");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeAddRefQueryBlobEx(std::int32_t* mem, const char* text, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveAddRefQueryBlobEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mem, text, contextValue, value);
    return {};
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=14 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnBreakRecordsIntoBlob = void(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnBreakRecordsIntoBlob, LoadError> ResolveBreakRecordsIntoBlob() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnBreakRecordsIntoBlob>(s_cache, ModuleName, "BreakRecordsIntoBlob");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeBreakRecordsIntoBlob(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveBreakRecordsIntoBlob();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1, unused2, unused3);
    return {};
}
/// @brief Dynamic wrapper for `Coalesce_UpdateNetVersion` (ord=15 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnCoalesce_UpdateNetVersion = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnCoalesce_UpdateNetVersion, LoadError> ResolveCoalesce_UpdateNetVersion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCoalesce_UpdateNetVersion>(s_cache, ModuleName, "Coalesce_UpdateNetVersion");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCoalesce_UpdateNetVersion() noexcept
{
    const auto fn = ResolveCoalesce_UpdateNetVersion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=16 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnCombineRecordsInBlob = void(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnCombineRecordsInBlob, LoadError> ResolveCombineRecordsInBlob() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCombineRecordsInBlob>(s_cache, ModuleName, "CombineRecordsInBlob");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeCombineRecordsInBlob(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveCombineRecordsInBlob();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1, unused2);
    return {};
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=17 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnCreateSendBlob = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnCreateSendBlob, LoadError> ResolveCreateSendBlob() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnCreateSendBlob>(s_cache, ModuleName, "CreateSendBlob");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeCreateSendBlob(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveCreateSendBlob();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Dynamic wrapper for `DeRefQueryBlobEx` (ord=18 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnDeRefQueryBlobEx = void(CBNT_WINAPI*)(std::int32_t* mem, const char* text, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnDeRefQueryBlobEx, LoadError> ResolveDeRefQueryBlobEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDeRefQueryBlobEx>(s_cache, ModuleName, "DeRefQueryBlobEx");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDeRefQueryBlobEx(std::int32_t* mem, const char* text, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveDeRefQueryBlobEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mem, text, contextValue, value);
    return {};
}
/// @brief Dynamic wrapper for `DelaySortDAServerlist` (ord=19 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnDelaySortDAServerlist = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDelaySortDAServerlist, LoadError> ResolveDelaySortDAServerlist() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDelaySortDAServerlist>(s_cache, ModuleName, "DelaySortDAServerlist");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDelaySortDAServerlist() noexcept
{
    const auto fn = ResolveDelaySortDAServerlist();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Copies the supplied ANSI identity for a later DNS operation. Acquisition does not send a DNS update. (ord=20 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B)
using TFnDnsAcquireContextHandle_A = LONG(CBNT_WINAPI*)(DWORD credentialFlags, PVOID credentials, PHANDLE pContext);
[[nodiscard]] inline std::expected<TFnDnsAcquireContextHandle_A, LoadError> ResolveDnsAcquireContextHandle_A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsAcquireContextHandle_A>(s_cache, ModuleName, "DnsAcquireContextHandle_A");
}
[[nodiscard]] inline std::expected<LONG, LoadError> InvokeDnsAcquireContextHandle_A(DWORD credentialFlags, PVOID credentials, PHANDLE pContext) noexcept
{
    const auto fn = ResolveDnsAcquireContextHandle_A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(credentialFlags, credentials, pContext);
}
/// @brief Copies the supplied Unicode identity for a later DNS operation. Acquisition does not send a DNS update. (ord=21 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B)
using TFnDnsAcquireContextHandle_W = LONG(CBNT_WINAPI*)(DWORD credentialFlags, PVOID credentials, PHANDLE pContext);
[[nodiscard]] inline std::expected<TFnDnsAcquireContextHandle_W, LoadError> ResolveDnsAcquireContextHandle_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsAcquireContextHandle_W>(s_cache, ModuleName, "DnsAcquireContextHandle_W");
}
[[nodiscard]] inline std::expected<LONG, LoadError> InvokeDnsAcquireContextHandle_W(DWORD credentialFlags, PVOID credentials, PHANDLE pContext) noexcept
{
    const auto fn = ResolveDnsAcquireContextHandle_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(credentialFlags, credentials, pContext);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=22 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=16B)
using TFnDnsAddrArrayAddAddr = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnDnsAddrArrayAddAddr, LoadError> ResolveDnsAddrArrayAddAddr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsAddrArrayAddAddr>(s_cache, ModuleName, "DnsAddrArrayAddAddr");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsAddrArrayAddAddr(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveDnsAddrArrayAddAddr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=23 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDnsAddrArrayAddIp4 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDnsAddrArrayAddIp4, LoadError> ResolveDnsAddrArrayAddIp4() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsAddrArrayAddIp4>(s_cache, ModuleName, "DnsAddrArrayAddIp4");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsAddrArrayAddIp4(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDnsAddrArrayAddIp4();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=24 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsAddrArrayCreate = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsAddrArrayCreate, LoadError> ResolveDnsAddrArrayCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsAddrArrayCreate>(s_cache, ModuleName, "DnsAddrArrayCreate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsAddrArrayCreate(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsAddrArrayCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=25 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDnsAddrBuildFromDnsRecord = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDnsAddrBuildFromDnsRecord, LoadError> ResolveDnsAddrBuildFromDnsRecord() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsAddrBuildFromDnsRecord>(s_cache, ModuleName, "DnsAddrBuildFromDnsRecord");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsAddrBuildFromDnsRecord(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDnsAddrBuildFromDnsRecord();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=26 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsAllocateRecord = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsAllocateRecord, LoadError> ResolveDnsAllocateRecord() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsAllocateRecord>(s_cache, ModuleName, "DnsAllocateRecord");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsAllocateRecord(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsAllocateRecord();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Dynamic wrapper for `DnsApiAlloc` (ord=27 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsApiAlloc = void*(CBNT_WINAPI*)(std::size_t size);
[[nodiscard]] inline std::expected<TFnDnsApiAlloc, LoadError> ResolveDnsApiAlloc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsApiAlloc>(s_cache, ModuleName, "DnsApiAlloc");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeDnsApiAlloc(std::size_t size) noexcept
{
    const auto fn = ResolveDnsApiAlloc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(size);
}
/// @brief Dynamic wrapper for `DnsApiAllocZero` (ord=28 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsApiAllocZero = void*(CBNT_WINAPI*)(std::size_t size);
[[nodiscard]] inline std::expected<TFnDnsApiAllocZero, LoadError> ResolveDnsApiAllocZero() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsApiAllocZero>(s_cache, ModuleName, "DnsApiAllocZero");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeDnsApiAllocZero(std::size_t size) noexcept
{
    const auto fn = ResolveDnsApiAllocZero();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(size);
}
/// @brief Dynamic wrapper for `DnsApiFree` (ord=29 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsApiFree = void(CBNT_WINAPI*)(void* mem);
[[nodiscard]] inline std::expected<TFnDnsApiFree, LoadError> ResolveDnsApiFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsApiFree>(s_cache, ModuleName, "DnsApiFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsApiFree(void* mem) noexcept
{
    const auto fn = ResolveDnsApiFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mem);
    return {};
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=30 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDnsApiHeapReset = void(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDnsApiHeapReset, LoadError> ResolveDnsApiHeapReset() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsApiHeapReset>(s_cache, ModuleName, "DnsApiHeapReset");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsApiHeapReset(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDnsApiHeapReset();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1, unused2, unused3);
    return {};
}
/// @brief SysWOW64 [ebp+8..+0Ch] + WPP_SF_I confirms 8B flags (8B stdcall). (ord=31 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnDnsApiOnNetworkChange = std::uint32_t(CBNT_WINAPI*)(std::uint64_t flags);
[[nodiscard]] inline std::expected<TFnDnsApiOnNetworkChange, LoadError> ResolveDnsApiOnNetworkChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsApiOnNetworkChange>(s_cache, ModuleName, "DnsApiOnNetworkChange");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsApiOnNetworkChange(std::uint64_t flags) noexcept
{
    const auto fn = ResolveDnsApiOnNetworkChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Dynamic wrapper for `DnsApiRealloc` (ord=32 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsApiRealloc = void*(CBNT_WINAPI*)(void* mem, std::size_t dwBytes);
[[nodiscard]] inline std::expected<TFnDnsApiRealloc, LoadError> ResolveDnsApiRealloc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsApiRealloc>(s_cache, ModuleName, "DnsApiRealloc");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeDnsApiRealloc(void* mem, std::size_t dwBytes) noexcept
{
    const auto fn = ResolveDnsApiRealloc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mem, dwBytes);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=33 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsApiSetDebugGlobals = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsApiSetDebugGlobals, LoadError> ResolveDnsApiSetDebugGlobals() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsApiSetDebugGlobals>(s_cache, ModuleName, "DnsApiSetDebugGlobals");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsApiSetDebugGlobals(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsApiSetDebugGlobals();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=34 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=40B)
using TFnDnsAsyncRegisterHostAddrs = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8, std::uintptr_t unused9, std::uintptr_t unused10);
[[nodiscard]] inline std::expected<TFnDnsAsyncRegisterHostAddrs, LoadError> ResolveDnsAsyncRegisterHostAddrs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsAsyncRegisterHostAddrs>(s_cache, ModuleName, "DnsAsyncRegisterHostAddrs");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsAsyncRegisterHostAddrs(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8, std::uintptr_t unused9, std::uintptr_t unused10) noexcept
{
    const auto fn = ResolveDnsAsyncRegisterHostAddrs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5, unused6, unused7, unused8, unused9, unused10);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=35 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsAsyncRegisterInit = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsAsyncRegisterInit, LoadError> ResolveDnsAsyncRegisterInit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsAsyncRegisterInit>(s_cache, ModuleName, "DnsAsyncRegisterInit");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsAsyncRegisterInit(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsAsyncRegisterInit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Dynamic wrapper for `DnsAsyncRegisterTerm` (ord=36 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnDnsAsyncRegisterTerm = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDnsAsyncRegisterTerm, LoadError> ResolveDnsAsyncRegisterTerm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsAsyncRegisterTerm>(s_cache, ModuleName, "DnsAsyncRegisterTerm");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsAsyncRegisterTerm() noexcept
{
    const auto fn = ResolveDnsAsyncRegisterTerm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=37 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDnsBuildDotHost = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDnsBuildDotHost, LoadError> ResolveDnsBuildDotHost() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsBuildDotHost>(s_cache, ModuleName, "DnsBuildDotHost");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsBuildDotHost(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDnsBuildDotHost();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Dynamic wrapper for `DnsCancelQuery` (ord=38 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDnsCancelQuery = std::int32_t(CBNT_WINAPI*)(void* pCancelHandle);
[[nodiscard]] inline std::expected<TFnDnsCancelQuery, LoadError> ResolveDnsCancelQuery() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsCancelQuery>(s_cache, ModuleName, "DnsCancelQuery");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsCancelQuery(void* pCancelHandle) noexcept
{
    const auto fn = ResolveDnsCancelQuery();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCancelHandle);
}
/// @brief Dynamic wrapper for `DnsCancelQueryRaw` (ord=39 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDnsCancelQueryRaw = std::int32_t(CBNT_WINAPI*)(void* cancelHandle);
[[nodiscard]] inline std::expected<TFnDnsCancelQueryRaw, LoadError> ResolveDnsCancelQueryRaw() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsCancelQueryRaw>(s_cache, ModuleName, "DnsCancelQueryRaw");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsCancelQueryRaw(void* cancelHandle) noexcept
{
    const auto fn = ResolveDnsCancelQueryRaw();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cancelHandle);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=40 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsCheckNrptRuleIntegrity = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsCheckNrptRuleIntegrity, LoadError> ResolveDnsCheckNrptRuleIntegrity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsCheckNrptRuleIntegrity>(s_cache, ModuleName, "DnsCheckNrptRuleIntegrity");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsCheckNrptRuleIntegrity(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsCheckNrptRuleIntegrity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=41 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDnsCheckNrptRules = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDnsCheckNrptRules, LoadError> ResolveDnsCheckNrptRules() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsCheckNrptRules>(s_cache, ModuleName, "DnsCheckNrptRules");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsCheckNrptRules(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDnsCheckNrptRules();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=42 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsCleanupTcpConnections = void(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsCleanupTcpConnections, LoadError> ResolveDnsCleanupTcpConnections() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsCleanupTcpConnections>(s_cache, ModuleName, "DnsCleanupTcpConnections");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsCleanupTcpConnections(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsCleanupTcpConnections();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1);
    return {};
}
/// @brief Dynamic wrapper for `DnsConnectionDeletePolicyEntries` (ord=43 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsConnectionDeletePolicyEntries = std::uint32_t(CBNT_WINAPI*)(std::uint32_t policyEntryTag);
[[nodiscard]] inline std::expected<TFnDnsConnectionDeletePolicyEntries, LoadError> ResolveDnsConnectionDeletePolicyEntries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionDeletePolicyEntries>(s_cache, ModuleName, "DnsConnectionDeletePolicyEntries");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsConnectionDeletePolicyEntries(std::uint32_t policyEntryTag) noexcept
{
    const auto fn = ResolveDnsConnectionDeletePolicyEntries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyEntryTag);
}
/// @brief Exact x86 ABI verified via OneCore.Lib:_DnsConnectionDeletePolicyEntriesByAppSid@8. Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=44 | minBuild=26340 | abi=decomp_oracle_verified)
using TFnDnsConnectionDeletePolicyEntriesByAppSid = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint8_t* outputData);
[[nodiscard]] inline std::expected<TFnDnsConnectionDeletePolicyEntriesByAppSid, LoadError> ResolveDnsConnectionDeletePolicyEntriesByAppSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionDeletePolicyEntriesByAppSid>(s_cache, ModuleName, "DnsConnectionDeletePolicyEntriesByAppSid");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsConnectionDeletePolicyEntriesByAppSid(std::uint32_t flags, std::uint8_t* outputData) noexcept
{
    const auto fn = ResolveDnsConnectionDeletePolicyEntriesByAppSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outputData);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=45 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnDnsConnectionDeletePolicyEntriesPrivate = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnDnsConnectionDeletePolicyEntriesPrivate, LoadError> ResolveDnsConnectionDeletePolicyEntriesPrivate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionDeletePolicyEntriesPrivate>(s_cache, ModuleName, "DnsConnectionDeletePolicyEntriesPrivate");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsConnectionDeletePolicyEntriesPrivate(std::uint32_t flags, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveDnsConnectionDeletePolicyEntriesPrivate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, flags2);
}
/// @brief Dynamic wrapper for `DnsConnectionDeleteProxyInfo` (ord=46 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsConnectionDeleteProxyInfo = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pwszConnectionName, std::uint32_t type);
[[nodiscard]] inline std::expected<TFnDnsConnectionDeleteProxyInfo, LoadError> ResolveDnsConnectionDeleteProxyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionDeleteProxyInfo>(s_cache, ModuleName, "DnsConnectionDeleteProxyInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsConnectionDeleteProxyInfo(const wchar_t* pwszConnectionName, std::uint32_t type) noexcept
{
    const auto fn = ResolveDnsConnectionDeleteProxyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszConnectionName, type);
}
/// @brief Dynamic wrapper for `DnsConnectionFreeNameList` (ord=47 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsConnectionFreeNameList = void(CBNT_WINAPI*)(void* pNameList);
[[nodiscard]] inline std::expected<TFnDnsConnectionFreeNameList, LoadError> ResolveDnsConnectionFreeNameList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionFreeNameList>(s_cache, ModuleName, "DnsConnectionFreeNameList");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsConnectionFreeNameList(void* pNameList) noexcept
{
    const auto fn = ResolveDnsConnectionFreeNameList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pNameList);
    return {};
}
/// @brief Dynamic wrapper for `DnsConnectionFreeProxyInfo` (ord=48 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsConnectionFreeProxyInfo = void(CBNT_WINAPI*)(void* pProxyInfo);
[[nodiscard]] inline std::expected<TFnDnsConnectionFreeProxyInfo, LoadError> ResolveDnsConnectionFreeProxyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionFreeProxyInfo>(s_cache, ModuleName, "DnsConnectionFreeProxyInfo");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsConnectionFreeProxyInfo(void* pProxyInfo) noexcept
{
    const auto fn = ResolveDnsConnectionFreeProxyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pProxyInfo);
    return {};
}
/// @brief Dynamic wrapper for `DnsConnectionFreeProxyInfoEx` (ord=49 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsConnectionFreeProxyInfoEx = void(CBNT_WINAPI*)(void* pProxyInfoEx);
[[nodiscard]] inline std::expected<TFnDnsConnectionFreeProxyInfoEx, LoadError> ResolveDnsConnectionFreeProxyInfoEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionFreeProxyInfoEx>(s_cache, ModuleName, "DnsConnectionFreeProxyInfoEx");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsConnectionFreeProxyInfoEx(void* pProxyInfoEx) noexcept
{
    const auto fn = ResolveDnsConnectionFreeProxyInfoEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pProxyInfoEx);
    return {};
}
/// @brief Dynamic wrapper for `DnsConnectionFreeProxyList` (ord=50 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsConnectionFreeProxyList = void(CBNT_WINAPI*)(void* pProxyList);
[[nodiscard]] inline std::expected<TFnDnsConnectionFreeProxyList, LoadError> ResolveDnsConnectionFreeProxyList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionFreeProxyList>(s_cache, ModuleName, "DnsConnectionFreeProxyList");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsConnectionFreeProxyList(void* pProxyList) noexcept
{
    const auto fn = ResolveDnsConnectionFreeProxyList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pProxyList);
    return {};
}
/// @brief Dynamic wrapper for `DnsConnectionGetHandleForHostUrlPrivate` (ord=51 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnDnsConnectionGetHandleForHostUrlPrivate = std::uint32_t(CBNT_WINAPI*)(const wchar_t* wideText, const wchar_t* stringCopy_W, void* context, std::uint32_t flags, std::uint32_t* outValue, void** outPointer);
[[nodiscard]] inline std::expected<TFnDnsConnectionGetHandleForHostUrlPrivate, LoadError> ResolveDnsConnectionGetHandleForHostUrlPrivate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionGetHandleForHostUrlPrivate>(s_cache, ModuleName, "DnsConnectionGetHandleForHostUrlPrivate");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsConnectionGetHandleForHostUrlPrivate(const wchar_t* wideText, const wchar_t* stringCopy_W, void* context, std::uint32_t flags, std::uint32_t* outValue, void** outPointer) noexcept
{
    const auto fn = ResolveDnsConnectionGetHandleForHostUrlPrivate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideText, stringCopy_W, context, flags, outValue, outPointer);
}
/// @brief Dynamic wrapper for `DnsConnectionGetNameList` (ord=52 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsConnectionGetNameList = std::uint32_t(CBNT_WINAPI*)(void* pNameList);
[[nodiscard]] inline std::expected<TFnDnsConnectionGetNameList, LoadError> ResolveDnsConnectionGetNameList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionGetNameList>(s_cache, ModuleName, "DnsConnectionGetNameList");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsConnectionGetNameList(void* pNameList) noexcept
{
    const auto fn = ResolveDnsConnectionGetNameList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pNameList);
}
/// @brief Dynamic wrapper for `DnsConnectionGetProxyInfo` (ord=53 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsConnectionGetProxyInfo = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pwszConnectionName, std::uint32_t type, void* pProxyInfo);
[[nodiscard]] inline std::expected<TFnDnsConnectionGetProxyInfo, LoadError> ResolveDnsConnectionGetProxyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionGetProxyInfo>(s_cache, ModuleName, "DnsConnectionGetProxyInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsConnectionGetProxyInfo(const wchar_t* pwszConnectionName, std::uint32_t type, void* pProxyInfo) noexcept
{
    const auto fn = ResolveDnsConnectionGetProxyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszConnectionName, type, pProxyInfo);
}
/// @brief Dynamic wrapper for `DnsConnectionGetProxyInfoForHostUrl` (ord=54 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnDnsConnectionGetProxyInfoForHostUrl = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pwszHostUrl, std::uint8_t* pSelectionContext, std::uint32_t dwSelectionContextLength, std::uint32_t dwExplicitInterfaceIndex, void* pProxyInfoEx);
[[nodiscard]] inline std::expected<TFnDnsConnectionGetProxyInfoForHostUrl, LoadError> ResolveDnsConnectionGetProxyInfoForHostUrl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionGetProxyInfoForHostUrl>(s_cache, ModuleName, "DnsConnectionGetProxyInfoForHostUrl");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsConnectionGetProxyInfoForHostUrl(const wchar_t* pwszHostUrl, std::uint8_t* pSelectionContext, std::uint32_t dwSelectionContextLength, std::uint32_t dwExplicitInterfaceIndex, void* pProxyInfoEx) noexcept
{
    const auto fn = ResolveDnsConnectionGetProxyInfoForHostUrl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszHostUrl, pSelectionContext, dwSelectionContextLength, dwExplicitInterfaceIndex, pProxyInfoEx);
}
/// @brief Dynamic wrapper for `DnsConnectionGetProxyInfoForHostUrlEx` (ord=55 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnDnsConnectionGetProxyInfoForHostUrlEx = std::uint32_t(CBNT_WINAPI*)(wchar_t* pwszHostUrl, std::uint8_t* pSelectionContext, std::uint32_t dwSelectionContextLength, std::uint32_t dwExplicitInterfaceIndex, std::uint16_t* outputWords, void* pProxyInfoEx);
[[nodiscard]] inline std::expected<TFnDnsConnectionGetProxyInfoForHostUrlEx, LoadError> ResolveDnsConnectionGetProxyInfoForHostUrlEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionGetProxyInfoForHostUrlEx>(s_cache, ModuleName, "DnsConnectionGetProxyInfoForHostUrlEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsConnectionGetProxyInfoForHostUrlEx(wchar_t* pwszHostUrl, std::uint8_t* pSelectionContext, std::uint32_t dwSelectionContextLength, std::uint32_t dwExplicitInterfaceIndex, std::uint16_t* outputWords, void* pProxyInfoEx) noexcept
{
    const auto fn = ResolveDnsConnectionGetProxyInfoForHostUrlEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszHostUrl, pSelectionContext, dwSelectionContextLength, dwExplicitInterfaceIndex, outputWords, pProxyInfoEx);
}
/// @brief Dynamic wrapper for `DnsConnectionGetProxyList` (ord=56 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsConnectionGetProxyList = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pwszConnectionName, void* pProxyList);
[[nodiscard]] inline std::expected<TFnDnsConnectionGetProxyList, LoadError> ResolveDnsConnectionGetProxyList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionGetProxyList>(s_cache, ModuleName, "DnsConnectionGetProxyList");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsConnectionGetProxyList(const wchar_t* pwszConnectionName, void* pProxyList) noexcept
{
    const auto fn = ResolveDnsConnectionGetProxyList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszConnectionName, pProxyList);
}
/// @brief Dynamic wrapper for `DnsConnectionSetPolicyEntries` (ord=57 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsConnectionSetPolicyEntries = std::uint32_t(CBNT_WINAPI*)(std::uint32_t policyEntryTag, void* pPolicyEntryList);
[[nodiscard]] inline std::expected<TFnDnsConnectionSetPolicyEntries, LoadError> ResolveDnsConnectionSetPolicyEntries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionSetPolicyEntries>(s_cache, ModuleName, "DnsConnectionSetPolicyEntries");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsConnectionSetPolicyEntries(std::uint32_t policyEntryTag, void* pPolicyEntryList) noexcept
{
    const auto fn = ResolveDnsConnectionSetPolicyEntries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyEntryTag, pPolicyEntryList);
}
/// @brief Dynamic wrapper for `DnsConnectionSetPolicyEntriesPrivate` (ord=58 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsConnectionSetPolicyEntriesPrivate = std::uint32_t(CBNT_WINAPI*)(std::uint32_t flags, void* context, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnDnsConnectionSetPolicyEntriesPrivate, LoadError> ResolveDnsConnectionSetPolicyEntriesPrivate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionSetPolicyEntriesPrivate>(s_cache, ModuleName, "DnsConnectionSetPolicyEntriesPrivate");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsConnectionSetPolicyEntriesPrivate(std::uint32_t flags, void* context, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveDnsConnectionSetPolicyEntriesPrivate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, context, flags2);
}
/// @brief Dynamic wrapper for `DnsConnectionSetProxyInfo` (ord=59 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsConnectionSetProxyInfo = std::uint32_t(CBNT_WINAPI*)(const wchar_t* pwszConnectionName, std::uint32_t type, const void* pProxyInfo);
[[nodiscard]] inline std::expected<TFnDnsConnectionSetProxyInfo, LoadError> ResolveDnsConnectionSetProxyInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionSetProxyInfo>(s_cache, ModuleName, "DnsConnectionSetProxyInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsConnectionSetProxyInfo(const wchar_t* pwszConnectionName, std::uint32_t type, const void* pProxyInfo) noexcept
{
    const auto fn = ResolveDnsConnectionSetProxyInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pwszConnectionName, type, pProxyInfo);
}
/// @brief Dynamic wrapper for `DnsConnectionUpdateIfIndexTable` (ord=60 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsConnectionUpdateIfIndexTable = std::uint32_t(CBNT_WINAPI*)(void* pConnectionIfIndexEntries);
[[nodiscard]] inline std::expected<TFnDnsConnectionUpdateIfIndexTable, LoadError> ResolveDnsConnectionUpdateIfIndexTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsConnectionUpdateIfIndexTable>(s_cache, ModuleName, "DnsConnectionUpdateIfIndexTable");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsConnectionUpdateIfIndexTable(void* pConnectionIfIndexEntries) noexcept
{
    const auto fn = ResolveDnsConnectionUpdateIfIndexTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pConnectionIfIndexEntries);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=61 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=20B)
using TFnDnsCopyStringEx = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5);
[[nodiscard]] inline std::expected<TFnDnsCopyStringEx, LoadError> ResolveDnsCopyStringEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsCopyStringEx>(s_cache, ModuleName, "DnsCopyStringEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsCopyStringEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5) noexcept
{
    const auto fn = ResolveDnsCopyStringEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=62 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsCreateReverseNameStringForIpAddress = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsCreateReverseNameStringForIpAddress, LoadError> ResolveDnsCreateReverseNameStringForIpAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsCreateReverseNameStringForIpAddress>(s_cache, ModuleName, "DnsCreateReverseNameStringForIpAddress");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsCreateReverseNameStringForIpAddress(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsCreateReverseNameStringForIpAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=63 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDnsCreateStandardDnsNameCopy = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDnsCreateStandardDnsNameCopy, LoadError> ResolveDnsCreateStandardDnsNameCopy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsCreateStandardDnsNameCopy>(s_cache, ModuleName, "DnsCreateStandardDnsNameCopy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsCreateStandardDnsNameCopy(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDnsCreateStandardDnsNameCopy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=64 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDnsCreateStringCopy = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDnsCreateStringCopy, LoadError> ResolveDnsCreateStringCopy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsCreateStringCopy>(s_cache, ModuleName, "DnsCreateStringCopy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsCreateStringCopy(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDnsCreateStringCopy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=65 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDnsDeRegisterLocal = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDnsDeRegisterLocal, LoadError> ResolveDnsDeRegisterLocal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDeRegisterLocal>(s_cache, ModuleName, "DnsDeRegisterLocal");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsDeRegisterLocal(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDnsDeRegisterLocal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2);
}
/// @brief SysWOW64 [ebp+8..+0Ch] + 1-arg x64 decomp confirms 8B flags (8B stdcall). (ord=66 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=8B)
using TFnDnsDeleteSettings = std::uint32_t(CBNT_WINAPI*)(std::uint64_t flags);
[[nodiscard]] inline std::expected<TFnDnsDeleteSettings, LoadError> ResolveDnsDeleteSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDeleteSettings>(s_cache, ModuleName, "DnsDeleteSettings");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsDeleteSettings(std::uint64_t flags) noexcept
{
    const auto fn = ResolveDnsDeleteSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}
/// @brief Dynamic wrapper for `DnsDeleteWellKnownServerProperty` (ord=67 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsDeleteWellKnownServerProperty = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnDnsDeleteWellKnownServerProperty, LoadError> ResolveDnsDeleteWellKnownServerProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDeleteWellKnownServerProperty>(s_cache, ModuleName, "DnsDeleteWellKnownServerProperty");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsDeleteWellKnownServerProperty(std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveDnsDeleteWellKnownServerProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, value);
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=68 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnDnsDhcpRegisterAddrs = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnDnsDhcpRegisterAddrs, LoadError> ResolveDnsDhcpRegisterAddrs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDhcpRegisterAddrs>(s_cache, ModuleName, "DnsDhcpRegisterAddrs");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsDhcpRegisterAddrs(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveDnsDhcpRegisterAddrs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=69 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=40B)
using TFnDnsDhcpRegisterHostAddrs = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8, std::uintptr_t unused9, std::uintptr_t unused10);
[[nodiscard]] inline std::expected<TFnDnsDhcpRegisterHostAddrs, LoadError> ResolveDnsDhcpRegisterHostAddrs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDhcpRegisterHostAddrs>(s_cache, ModuleName, "DnsDhcpRegisterHostAddrs");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsDhcpRegisterHostAddrs(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8, std::uintptr_t unused9, std::uintptr_t unused10) noexcept
{
    const auto fn = ResolveDnsDhcpRegisterHostAddrs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5, unused6, unused7, unused8, unused9, unused10);
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=70 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnDnsDhcpRegisterInit = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDnsDhcpRegisterInit, LoadError> ResolveDnsDhcpRegisterInit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDhcpRegisterInit>(s_cache, ModuleName, "DnsDhcpRegisterInit");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsDhcpRegisterInit() noexcept
{
    const auto fn = ResolveDnsDhcpRegisterInit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=71 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnDnsDhcpRegisterTerm = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDnsDhcpRegisterTerm, LoadError> ResolveDnsDhcpRegisterTerm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDhcpRegisterTerm>(s_cache, ModuleName, "DnsDhcpRegisterTerm");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsDhcpRegisterTerm() noexcept
{
    const auto fn = ResolveDnsDhcpRegisterTerm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `DnsDhcpRemoveRegistrations` (ord=72 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnDnsDhcpRemoveRegistrations = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDnsDhcpRemoveRegistrations, LoadError> ResolveDnsDhcpRemoveRegistrations() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDhcpRemoveRegistrations>(s_cache, ModuleName, "DnsDhcpRemoveRegistrations");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsDhcpRemoveRegistrations() noexcept
{
    const auto fn = ResolveDnsDhcpRemoveRegistrations();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=73 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsDhcpSrvRegisterHostAddr = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsDhcpSrvRegisterHostAddr, LoadError> ResolveDnsDhcpSrvRegisterHostAddr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDhcpSrvRegisterHostAddr>(s_cache, ModuleName, "DnsDhcpSrvRegisterHostAddr");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsDhcpSrvRegisterHostAddr(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsDhcpSrvRegisterHostAddr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Dynamic wrapper for `DnsDhcpSrvRegisterHostAddrEx` (ord=74 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsDhcpSrvRegisterHostAddrEx = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnDnsDhcpSrvRegisterHostAddrEx, LoadError> ResolveDnsDhcpSrvRegisterHostAddrEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDhcpSrvRegisterHostAddrEx>(s_cache, ModuleName, "DnsDhcpSrvRegisterHostAddrEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsDhcpSrvRegisterHostAddrEx(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveDnsDhcpSrvRegisterHostAddrEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=75 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=48B)
using TFnDnsDhcpSrvRegisterHostName = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8, std::uintptr_t unused9, std::uintptr_t unused10, std::uintptr_t unused11, std::uintptr_t unused12);
[[nodiscard]] inline std::expected<TFnDnsDhcpSrvRegisterHostName, LoadError> ResolveDnsDhcpSrvRegisterHostName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDhcpSrvRegisterHostName>(s_cache, ModuleName, "DnsDhcpSrvRegisterHostName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsDhcpSrvRegisterHostName(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8, std::uintptr_t unused9, std::uintptr_t unused10, std::uintptr_t unused11, std::uintptr_t unused12) noexcept
{
    const auto fn = ResolveDnsDhcpSrvRegisterHostName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5, unused6, unused7, unused8, unused9, unused10, unused11, unused12);
}
/// @brief SysWOW64 ret 0x3C gap [ebp+8..+1Bh]=20B REGISTER_HOST_ENTRY + 10x4B args (11 args matching x64 decomp). (ord=76 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=60B)
using TFnDnsDhcpSrvRegisterHostNameEx = std::uint32_t(CBNT_WINAPI*)(HostAddrEntry20 hostAddress, const wchar_t* hostName, std::uint32_t leaseTime, std::uint32_t flags, void* callback, void* callbackParam, const wchar_t* dnsServerName, std::uint32_t serverCount, std::int32_t doForward, std::int32_t doReverse, void* credentials);
[[nodiscard]] inline std::expected<TFnDnsDhcpSrvRegisterHostNameEx, LoadError> ResolveDnsDhcpSrvRegisterHostNameEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDhcpSrvRegisterHostNameEx>(s_cache, ModuleName, "DnsDhcpSrvRegisterHostNameEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsDhcpSrvRegisterHostNameEx(HostAddrEntry20 hostAddress, const wchar_t* hostName, std::uint32_t leaseTime, std::uint32_t flags, void* callback, void* callbackParam, const wchar_t* dnsServerName, std::uint32_t serverCount, std::int32_t doForward, std::int32_t doReverse, void* credentials) noexcept
{
    const auto fn = ResolveDnsDhcpSrvRegisterHostNameEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hostAddress, hostName, leaseTime, flags, callback, callbackParam, dnsServerName, serverCount, doForward, doReverse, credentials);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=77 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDnsDhcpSrvRegisterInit = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDnsDhcpSrvRegisterInit, LoadError> ResolveDnsDhcpSrvRegisterInit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDhcpSrvRegisterInit>(s_cache, ModuleName, "DnsDhcpSrvRegisterInit");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsDhcpSrvRegisterInit(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDnsDhcpSrvRegisterInit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2);
}
/// @brief Dynamic wrapper for `DnsDhcpSrvRegisterInitEx` (ord=78 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsDhcpSrvRegisterInitEx = std::int32_t(CBNT_WINAPI*)(void* objectContext, std::uint32_t flags, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnDnsDhcpSrvRegisterInitEx, LoadError> ResolveDnsDhcpSrvRegisterInitEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDhcpSrvRegisterInitEx>(s_cache, ModuleName, "DnsDhcpSrvRegisterInitEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsDhcpSrvRegisterInitEx(void* objectContext, std::uint32_t flags, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveDnsDhcpSrvRegisterInitEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectContext, flags, flags2);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=79 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsDhcpSrvRegisterInitialize = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsDhcpSrvRegisterInitialize, LoadError> ResolveDnsDhcpSrvRegisterInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDhcpSrvRegisterInitialize>(s_cache, ModuleName, "DnsDhcpSrvRegisterInitialize");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsDhcpSrvRegisterInitialize(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsDhcpSrvRegisterInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Dynamic wrapper for `DnsDhcpSrvRegisterTerm` (ord=80 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnDnsDhcpSrvRegisterTerm = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDnsDhcpSrvRegisterTerm, LoadError> ResolveDnsDhcpSrvRegisterTerm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDhcpSrvRegisterTerm>(s_cache, ModuleName, "DnsDhcpSrvRegisterTerm");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsDhcpSrvRegisterTerm() noexcept
{
    const auto fn = ResolveDnsDhcpSrvRegisterTerm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=81 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnDnsDisableIdnEncoding = std::int32_t(CBNT_WINAPI*)(std::int32_t value, const wchar_t* text);
[[nodiscard]] inline std::expected<TFnDnsDisableIdnEncoding, LoadError> ResolveDnsDisableIdnEncoding() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDisableIdnEncoding>(s_cache, ModuleName, "DnsDisableIdnEncoding");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsDisableIdnEncoding(std::int32_t value, const wchar_t* text) noexcept
{
    const auto fn = ResolveDnsDisableIdnEncoding();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, text);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=82 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=16B)
using TFnDnsDowncaseDnsNameLabel = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnDnsDowncaseDnsNameLabel, LoadError> ResolveDnsDowncaseDnsNameLabel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsDowncaseDnsNameLabel>(s_cache, ModuleName, "DnsDowncaseDnsNameLabel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsDowncaseDnsNameLabel(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveDnsDowncaseDnsNameLabel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Dynamic wrapper for `DnsExtractRecordsFromMessage_UTF8` (ord=83 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnDnsExtractRecordsFromMessage_UTF8 = std::int32_t(CBNT_WINAPI*)(void* pDnsBuffer, std::uint16_t wMessageLength, void** ppRecord);
[[nodiscard]] inline std::expected<TFnDnsExtractRecordsFromMessage_UTF8, LoadError> ResolveDnsExtractRecordsFromMessage_UTF8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsExtractRecordsFromMessage_UTF8>(s_cache, ModuleName, "DnsExtractRecordsFromMessage_UTF8");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsExtractRecordsFromMessage_UTF8(void* pDnsBuffer, std::uint16_t wMessageLength, void** ppRecord) noexcept
{
    const auto fn = ResolveDnsExtractRecordsFromMessage_UTF8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDnsBuffer, wMessageLength, ppRecord);
}
/// @brief Dynamic wrapper for `DnsExtractRecordsFromMessage_W` (ord=84 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnDnsExtractRecordsFromMessage_W = std::int32_t(CBNT_WINAPI*)(void* pDnsBuffer, std::uint16_t wMessageLength, void** ppRecord);
[[nodiscard]] inline std::expected<TFnDnsExtractRecordsFromMessage_W, LoadError> ResolveDnsExtractRecordsFromMessage_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsExtractRecordsFromMessage_W>(s_cache, ModuleName, "DnsExtractRecordsFromMessage_W");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsExtractRecordsFromMessage_W(void* pDnsBuffer, std::uint16_t wMessageLength, void** ppRecord) noexcept
{
    const auto fn = ResolveDnsExtractRecordsFromMessage_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDnsBuffer, wMessageLength, ppRecord);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=85 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=16B)
using TFnDnsFindAuthoritativeZone = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnDnsFindAuthoritativeZone, LoadError> ResolveDnsFindAuthoritativeZone() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFindAuthoritativeZone>(s_cache, ModuleName, "DnsFindAuthoritativeZone");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsFindAuthoritativeZone(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveDnsFindAuthoritativeZone();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Dynamic wrapper for `DnsFlushResolverCache` (ord=86 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnDnsFlushResolverCache = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDnsFlushResolverCache, LoadError> ResolveDnsFlushResolverCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFlushResolverCache>(s_cache, ModuleName, "DnsFlushResolverCache");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsFlushResolverCache() noexcept
{
    const auto fn = ResolveDnsFlushResolverCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `DnsFlushResolverCacheEntry_A` (ord=87 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsFlushResolverCacheEntry_A = std::uintptr_t(CBNT_WINAPI*)(const char* text);
[[nodiscard]] inline std::expected<TFnDnsFlushResolverCacheEntry_A, LoadError> ResolveDnsFlushResolverCacheEntry_A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFlushResolverCacheEntry_A>(s_cache, ModuleName, "DnsFlushResolverCacheEntry_A");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsFlushResolverCacheEntry_A(const char* text) noexcept
{
    const auto fn = ResolveDnsFlushResolverCacheEntry_A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(text);
}
/// @brief Dynamic wrapper for `DnsFlushResolverCacheEntry_UTF8` (ord=88 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsFlushResolverCacheEntry_UTF8 = std::uintptr_t(CBNT_WINAPI*)(const char* pszDest);
[[nodiscard]] inline std::expected<TFnDnsFlushResolverCacheEntry_UTF8, LoadError> ResolveDnsFlushResolverCacheEntry_UTF8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFlushResolverCacheEntry_UTF8>(s_cache, ModuleName, "DnsFlushResolverCacheEntry_UTF8");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsFlushResolverCacheEntry_UTF8(const char* pszDest) noexcept
{
    const auto fn = ResolveDnsFlushResolverCacheEntry_UTF8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszDest);
}
/// @brief Dynamic wrapper for `DnsFlushResolverCacheEntry_W` (ord=89 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsFlushResolverCacheEntry_W = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* wideText);
[[nodiscard]] inline std::expected<TFnDnsFlushResolverCacheEntry_W, LoadError> ResolveDnsFlushResolverCacheEntry_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFlushResolverCacheEntry_W>(s_cache, ModuleName, "DnsFlushResolverCacheEntry_W");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsFlushResolverCacheEntry_W(const wchar_t* wideText) noexcept
{
    const auto fn = ResolveDnsFlushResolverCacheEntry_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideText);
}
/// @brief Dynamic wrapper for `DnsFree` (ord=90 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDnsFree = void(CBNT_WINAPI*)(void* pData, std::uint32_t freeType);
[[nodiscard]] inline std::expected<TFnDnsFree, LoadError> ResolveDnsFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFree>(s_cache, ModuleName, "DnsFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFree(void* pData, std::uint32_t freeType) noexcept
{
    const auto fn = ResolveDnsFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pData, freeType);
    return {};
}
/// @brief Dynamic wrapper for `DnsFreeAdaptersInfo` (ord=91 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsFreeAdaptersInfo = void(CBNT_WINAPI*)(std::uint32_t flags, void** outPointer);
[[nodiscard]] inline std::expected<TFnDnsFreeAdaptersInfo, LoadError> ResolveDnsFreeAdaptersInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeAdaptersInfo>(s_cache, ModuleName, "DnsFreeAdaptersInfo");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeAdaptersInfo(std::uint32_t flags, void** outPointer) noexcept
{
    const auto fn = ResolveDnsFreeAdaptersInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags, outPointer);
    return {};
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=92 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDnsFreeConfigStructure = void(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDnsFreeConfigStructure, LoadError> ResolveDnsFreeConfigStructure() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeConfigStructure>(s_cache, ModuleName, "DnsFreeConfigStructure");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeConfigStructure(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDnsFreeConfigStructure();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1, unused2);
    return {};
}
/// @brief Dynamic wrapper for `DnsFreeCustomServers` (ord=93 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsFreeCustomServers = std::int32_t(CBNT_WINAPI*)(std::uint32_t* outValue, void** outPointer);
[[nodiscard]] inline std::expected<TFnDnsFreeCustomServers, LoadError> ResolveDnsFreeCustomServers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeCustomServers>(s_cache, ModuleName, "DnsFreeCustomServers");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsFreeCustomServers(std::uint32_t* outValue, void** outPointer) noexcept
{
    const auto fn = ResolveDnsFreeCustomServers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outPointer);
}
/// @brief Dynamic wrapper for `DnsFreeNetworkServers` (ord=94 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsFreeNetworkServers = void(CBNT_WINAPI*)(std::uint32_t* outValue, void** outPointer);
[[nodiscard]] inline std::expected<TFnDnsFreeNetworkServers, LoadError> ResolveDnsFreeNetworkServers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeNetworkServers>(s_cache, ModuleName, "DnsFreeNetworkServers");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeNetworkServers(std::uint32_t* outValue, void** outPointer) noexcept
{
    const auto fn = ResolveDnsFreeNetworkServers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outValue, outPointer);
    return {};
}
/// @brief Dynamic wrapper for `DnsFreeNrptRule` (ord=95 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsFreeNrptRule = void(CBNT_WINAPI*)(std::uintptr_t mem);
[[nodiscard]] inline std::expected<TFnDnsFreeNrptRule, LoadError> ResolveDnsFreeNrptRule() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeNrptRule>(s_cache, ModuleName, "DnsFreeNrptRule");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeNrptRule(std::uintptr_t mem) noexcept
{
    const auto fn = ResolveDnsFreeNrptRule();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mem);
    return {};
}
/// @brief Dynamic wrapper for `DnsFreeNrptRuleNamesList` (ord=96 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsFreeNrptRuleNamesList = void(CBNT_WINAPI*)(void* targetObject, std::uint32_t cSubKeys);
[[nodiscard]] inline std::expected<TFnDnsFreeNrptRuleNamesList, LoadError> ResolveDnsFreeNrptRuleNamesList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeNrptRuleNamesList>(s_cache, ModuleName, "DnsFreeNrptRuleNamesList");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeNrptRuleNamesList(void* targetObject, std::uint32_t cSubKeys) noexcept
{
    const auto fn = ResolveDnsFreeNrptRuleNamesList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(targetObject, cSubKeys);
    return {};
}
/// @brief Dynamic wrapper for `DnsFreePolicyConfig` (ord=97 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsFreePolicyConfig = void(CBNT_WINAPI*)(std::uintptr_t mem);
[[nodiscard]] inline std::expected<TFnDnsFreePolicyConfig, LoadError> ResolveDnsFreePolicyConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreePolicyConfig>(s_cache, ModuleName, "DnsFreePolicyConfig");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreePolicyConfig(std::uintptr_t mem) noexcept
{
    const auto fn = ResolveDnsFreePolicyConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mem);
    return {};
}
/// @brief Releases a proxy name allocated by the DNS service library. The inspected implementation ignores null. (ord=98 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B)
using TFnDnsFreeProxyName = void(CBNT_WINAPI*)(PWSTR proxyName);
[[nodiscard]] inline std::expected<TFnDnsFreeProxyName, LoadError> ResolveDnsFreeProxyName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeProxyName>(s_cache, ModuleName, "DnsFreeProxyName");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeProxyName(PWSTR proxyName) noexcept
{
    const auto fn = ResolveDnsFreeProxyName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(proxyName);
    return {};
}
/// @brief Dynamic wrapper for `DnsFreeWellKnownServerProperty` (ord=99 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsFreeWellKnownServerProperty = void(CBNT_WINAPI*)(void** mem);
[[nodiscard]] inline std::expected<TFnDnsFreeWellKnownServerProperty, LoadError> ResolveDnsFreeWellKnownServerProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeWellKnownServerProperty>(s_cache, ModuleName, "DnsFreeWellKnownServerProperty");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeWellKnownServerProperty(void** mem) noexcept
{
    const auto fn = ResolveDnsFreeWellKnownServerProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mem);
    return {};
}
/// @brief Dynamic wrapper for `DnsFreeWellKnownServerPropertyEx` (ord=100 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsFreeWellKnownServerPropertyEx = void(CBNT_WINAPI*)(void** mem, std::int32_t value);
[[nodiscard]] inline std::expected<TFnDnsFreeWellKnownServerPropertyEx, LoadError> ResolveDnsFreeWellKnownServerPropertyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeWellKnownServerPropertyEx>(s_cache, ModuleName, "DnsFreeWellKnownServerPropertyEx");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeWellKnownServerPropertyEx(void** mem, std::int32_t value) noexcept
{
    const auto fn = ResolveDnsFreeWellKnownServerPropertyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mem, value);
    return {};
}
/// @brief Dynamic wrapper for `DnsFreeWellKnownServers` (ord=101 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsFreeWellKnownServers = void(CBNT_WINAPI*)(std::uint32_t flags, void** outPointer);
[[nodiscard]] inline std::expected<TFnDnsFreeWellKnownServers, LoadError> ResolveDnsFreeWellKnownServers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeWellKnownServers>(s_cache, ModuleName, "DnsFreeWellKnownServers");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeWellKnownServers(std::uint32_t flags, void** outPointer) noexcept
{
    const auto fn = ResolveDnsFreeWellKnownServers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags, outPointer);
    return {};
}
/// @brief Dynamic wrapper for `DnsFreeZtClientCertConfig` (ord=102 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsFreeZtClientCertConfig = void(CBNT_WINAPI*)(void* mem);
[[nodiscard]] inline std::expected<TFnDnsFreeZtClientCertConfig, LoadError> ResolveDnsFreeZtClientCertConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeZtClientCertConfig>(s_cache, ModuleName, "DnsFreeZtClientCertConfig");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeZtClientCertConfig(void* mem) noexcept
{
    const auto fn = ResolveDnsFreeZtClientCertConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mem);
    return {};
}
/// @brief Dynamic wrapper for `DnsFreeZtConfig` (ord=103 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsFreeZtConfig = void(CBNT_WINAPI*)(void* targetObject);
[[nodiscard]] inline std::expected<TFnDnsFreeZtConfig, LoadError> ResolveDnsFreeZtConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeZtConfig>(s_cache, ModuleName, "DnsFreeZtConfig");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeZtConfig(void* targetObject) noexcept
{
    const auto fn = ResolveDnsFreeZtConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(targetObject);
    return {};
}
/// @brief Dynamic wrapper for `DnsFreeZtRules` (ord=104 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsFreeZtRules = void(CBNT_WINAPI*)(std::uint32_t flags, char* buffer);
[[nodiscard]] inline std::expected<TFnDnsFreeZtRules, LoadError> ResolveDnsFreeZtRules() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeZtRules>(s_cache, ModuleName, "DnsFreeZtRules");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeZtRules(std::uint32_t flags, char* buffer) noexcept
{
    const auto fn = ResolveDnsFreeZtRules();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags, buffer);
    return {};
}
/// @brief Dynamic wrapper for `DnsFreeZtSettings` (ord=105 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsFreeZtSettings = void(CBNT_WINAPI*)(std::uint32_t* mem);
[[nodiscard]] inline std::expected<TFnDnsFreeZtSettings, LoadError> ResolveDnsFreeZtSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeZtSettings>(s_cache, ModuleName, "DnsFreeZtSettings");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeZtSettings(std::uint32_t* mem) noexcept
{
    const auto fn = ResolveDnsFreeZtSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mem);
    return {};
}
/// @brief Dynamic wrapper for `DnsFreeZtTrustedCa` (ord=106 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsFreeZtTrustedCa = void(CBNT_WINAPI*)(void* mem);
[[nodiscard]] inline std::expected<TFnDnsFreeZtTrustedCa, LoadError> ResolveDnsFreeZtTrustedCa() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeZtTrustedCa>(s_cache, ModuleName, "DnsFreeZtTrustedCa");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeZtTrustedCa(void* mem) noexcept
{
    const auto fn = ResolveDnsFreeZtTrustedCa();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mem);
    return {};
}
/// @brief Dynamic wrapper for `DnsFreeZtTrustedServers` (ord=107 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsFreeZtTrustedServers = void(CBNT_WINAPI*)(std::uint32_t flags, char* buffer);
[[nodiscard]] inline std::expected<TFnDnsFreeZtTrustedServers, LoadError> ResolveDnsFreeZtTrustedServers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsFreeZtTrustedServers>(s_cache, ModuleName, "DnsFreeZtTrustedServers");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsFreeZtTrustedServers(std::uint32_t flags, char* buffer) noexcept
{
    const auto fn = ResolveDnsFreeZtTrustedServers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags, buffer);
    return {};
}
/// @brief WPP_SF_DID confirms 8B second arg flags (24B stdcall). (ord=108 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnDnsGetAdaptersInfo = std::uint32_t(CBNT_WINAPI*)(std::uint32_t family, std::uint64_t flags, std::uint32_t interfaceIndex, void* reserved, void** outAdapters);
[[nodiscard]] inline std::expected<TFnDnsGetAdaptersInfo, LoadError> ResolveDnsGetAdaptersInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetAdaptersInfo>(s_cache, ModuleName, "DnsGetAdaptersInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetAdaptersInfo(std::uint32_t family, std::uint64_t flags, std::uint32_t interfaceIndex, void* reserved, void** outAdapters) noexcept
{
    const auto fn = ResolveDnsGetAdaptersInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(family, flags, interfaceIndex, reserved, outAdapters);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=109 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDnsGetApplicationIdentifier = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDnsGetApplicationIdentifier, LoadError> ResolveDnsGetApplicationIdentifier() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetApplicationIdentifier>(s_cache, ModuleName, "DnsGetApplicationIdentifier");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsGetApplicationIdentifier(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDnsGetApplicationIdentifier();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Dynamic wrapper for `DnsGetApplicationSettings` (ord=110 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B).
using TFnDnsGetApplicationSettings = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t* outValue, std::uint64_t* outQword, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnDnsGetApplicationSettings, LoadError> ResolveDnsGetApplicationSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetApplicationSettings>(s_cache, ModuleName, "DnsGetApplicationSettings");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsGetApplicationSettings(std::uint32_t* outValue, std::uint64_t* outQword, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveDnsGetApplicationSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outValue, outQword, contextValue);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=111 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=16B)
using TFnDnsGetBufferLengthForStringCopy = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnDnsGetBufferLengthForStringCopy, LoadError> ResolveDnsGetBufferLengthForStringCopy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetBufferLengthForStringCopy>(s_cache, ModuleName, "DnsGetBufferLengthForStringCopy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsGetBufferLengthForStringCopy(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveDnsGetBufferLengthForStringCopy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Dynamic wrapper for `DnsGetCacheDataTable` (ord=112 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnDnsGetCacheDataTable = std::uintptr_t(CBNT_WINAPI*)(std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnDnsGetCacheDataTable, LoadError> ResolveDnsGetCacheDataTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetCacheDataTable>(s_cache, ModuleName, "DnsGetCacheDataTable");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsGetCacheDataTable(std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveDnsGetCacheDataTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outQword);
}
/// @brief SysWOW64 [ebp+8..+0Ch] + WPP_SF_iq confirms 8B flags (12B stdcall). (ord=113 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnDnsGetCacheDataTableEx = std::uint32_t(CBNT_WINAPI*)(std::uint64_t flags, void** outTable);
[[nodiscard]] inline std::expected<TFnDnsGetCacheDataTableEx, LoadError> ResolveDnsGetCacheDataTableEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetCacheDataTableEx>(s_cache, ModuleName, "DnsGetCacheDataTableEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetCacheDataTableEx(std::uint64_t flags, void** outTable) noexcept
{
    const auto fn = ResolveDnsGetCacheDataTableEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outTable);
}
/// @brief SysWOW64 [ebp+8..+0Ch] + WPP_SF_iq confirms 8B flags (12B stdcall). (ord=114 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnDnsGetCacheRecords = std::uint32_t(CBNT_WINAPI*)(std::uint64_t flags, void** outRecords);
[[nodiscard]] inline std::expected<TFnDnsGetCacheRecords, LoadError> ResolveDnsGetCacheRecords() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetCacheRecords>(s_cache, ModuleName, "DnsGetCacheRecords");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetCacheRecords(std::uint64_t flags, void** outRecords) noexcept
{
    const auto fn = ResolveDnsGetCacheRecords();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outRecords);
}
/// @brief Dynamic wrapper for `DnsGetDdrInfo` (ord=115 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsGetDdrInfo = std::uint32_t(CBNT_WINAPI*)(wchar_t* wideBuffer, std::uint32_t* parameter, void* pCancelHandle);
[[nodiscard]] inline std::expected<TFnDnsGetDdrInfo, LoadError> ResolveDnsGetDdrInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetDdrInfo>(s_cache, ModuleName, "DnsGetDdrInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetDdrInfo(wchar_t* wideBuffer, std::uint32_t* parameter, void* pCancelHandle) noexcept
{
    const auto fn = ResolveDnsGetDdrInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideBuffer, parameter, pCancelHandle);
}
/// @brief Dynamic wrapper for `DnsGetDdrInfoCancel` (ord=116 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsGetDdrInfoCancel = std::uintptr_t(CBNT_WINAPI*)(void* pCancelHandle);
[[nodiscard]] inline std::expected<TFnDnsGetDdrInfoCancel, LoadError> ResolveDnsGetDdrInfoCancel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetDdrInfoCancel>(s_cache, ModuleName, "DnsGetDdrInfoCancel");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsGetDdrInfoCancel(void* pCancelHandle) noexcept
{
    const auto fn = ResolveDnsGetDdrInfoCancel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCancelHandle);
}
/// @brief Dynamic wrapper for `DnsGetDdrInfoInternal` (ord=117 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsGetDdrInfoInternal = std::uint32_t(CBNT_WINAPI*)(std::int16_t* outItem, std::int32_t value, void** outPointer);
[[nodiscard]] inline std::expected<TFnDnsGetDdrInfoInternal, LoadError> ResolveDnsGetDdrInfoInternal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetDdrInfoInternal>(s_cache, ModuleName, "DnsGetDdrInfoInternal");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetDdrInfoInternal(std::int16_t* outItem, std::int32_t value, void** outPointer) noexcept
{
    const auto fn = ResolveDnsGetDdrInfoInternal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outItem, value, outPointer);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=118 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsGetDnsServerList = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsGetDnsServerList, LoadError> ResolveDnsGetDnsServerList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetDnsServerList>(s_cache, ModuleName, "DnsGetDnsServerList");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsGetDnsServerList(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsGetDnsServerList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=119 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=0B)
using TFnDnsGetDomainName = char*(__fastcall*)(const char* domainName);
[[nodiscard]] inline std::expected<TFnDnsGetDomainName, LoadError> ResolveDnsGetDomainName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetDomainName>(s_cache, ModuleName, "DnsGetDomainName");
}
[[nodiscard]] inline std::expected<char*, LoadError> InvokeDnsGetDomainName(const char* domainName) noexcept
{
    const auto fn = ResolveDnsGetDomainName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(domainName);
}
/// @brief SysWOW64 [ebp+8..+17h] by-value GUID + [ebp+18h] settings (20B stdcall). (ord=120 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnDnsGetInterfaceSettings = std::uint32_t(CBNT_WINAPI*)(GUID interfaceGuid, void* settings);
[[nodiscard]] inline std::expected<TFnDnsGetInterfaceSettings, LoadError> ResolveDnsGetInterfaceSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetInterfaceSettings>(s_cache, ModuleName, "DnsGetInterfaceSettings");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetInterfaceSettings(GUID interfaceGuid, void* settings) noexcept
{
    const auto fn = ResolveDnsGetInterfaceSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(interfaceGuid, settings);
}
/// @brief SysWOW64 movups xmm0,[ebp+8] by-value GUID + [ebp+18h] settings (20B stdcall). (ord=121 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnDnsGetInterfaceSettingsInProc = std::int32_t(CBNT_WINAPI*)(GUID interfaceGuid, void* settings);
[[nodiscard]] inline std::expected<TFnDnsGetInterfaceSettingsInProc, LoadError> ResolveDnsGetInterfaceSettingsInProc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetInterfaceSettingsInProc>(s_cache, ModuleName, "DnsGetInterfaceSettingsInProc");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsGetInterfaceSettingsInProc(GUID interfaceGuid, void* settings) noexcept
{
    const auto fn = ResolveDnsGetInterfaceSettingsInProc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(interfaceGuid, settings);
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=122 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsGetLastFailedUpdateInfo = void(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsGetLastFailedUpdateInfo, LoadError> ResolveDnsGetLastFailedUpdateInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetLastFailedUpdateInfo>(s_cache, ModuleName, "DnsGetLastFailedUpdateInfo");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsGetLastFailedUpdateInfo(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsGetLastFailedUpdateInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1);
    return {};
}
/// @brief SysWOW64 lea esi,[ebp+8] by-value GUID + count/servers (24B stdcall). (ord=123 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnDnsGetNetworkServers = std::uint32_t(CBNT_WINAPI*)(GUID interfaceGuid, std::uint32_t* outCount, void** outServers);
[[nodiscard]] inline std::expected<TFnDnsGetNetworkServers, LoadError> ResolveDnsGetNetworkServers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetNetworkServers>(s_cache, ModuleName, "DnsGetNetworkServers");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetNetworkServers(GUID interfaceGuid, std::uint32_t* outCount, void** outServers) noexcept
{
    const auto fn = ResolveDnsGetNetworkServers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(interfaceGuid, outCount, outServers);
}
/// @brief Dynamic wrapper for `DnsGetNrptRule` (ord=124 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsGetNrptRule = std::int32_t(CBNT_WINAPI*)(const wchar_t* subKey, void* dst);
[[nodiscard]] inline std::expected<TFnDnsGetNrptRule, LoadError> ResolveDnsGetNrptRule() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetNrptRule>(s_cache, ModuleName, "DnsGetNrptRule");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsGetNrptRule(const wchar_t* subKey, void* dst) noexcept
{
    const auto fn = ResolveDnsGetNrptRule();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subKey, dst);
}
/// @brief Dynamic wrapper for `DnsGetNrptRuleNamesList` (ord=125 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsGetNrptRuleNamesList = std::int32_t(CBNT_WINAPI*)(std::uint64_t* outQword, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnDnsGetNrptRuleNamesList, LoadError> ResolveDnsGetNrptRuleNamesList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetNrptRuleNamesList>(s_cache, ModuleName, "DnsGetNrptRuleNamesList");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsGetNrptRuleNamesList(std::uint64_t* outQword, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveDnsGetNrptRuleNamesList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outQword, outValue);
}
/// @brief Dynamic wrapper for `DnsGetPolicyTableInfo` (ord=126 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnDnsGetPolicyTableInfo = std::uint32_t(CBNT_WINAPI*)(const wchar_t* src, std::int32_t value, std::uint64_t* outQword, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnDnsGetPolicyTableInfo, LoadError> ResolveDnsGetPolicyTableInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetPolicyTableInfo>(s_cache, ModuleName, "DnsGetPolicyTableInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetPolicyTableInfo(const wchar_t* src, std::int32_t value, std::uint64_t* outQword, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveDnsGetPolicyTableInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(src, value, outQword, outInt);
}
/// @brief Dynamic wrapper for `DnsGetPolicyTableInfoPrivate` (ord=127 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnDnsGetPolicyTableInfoPrivate = std::uint32_t(CBNT_WINAPI*)(wchar_t* src, char ch, void** outPointer, std::int32_t* outInt);
[[nodiscard]] inline std::expected<TFnDnsGetPolicyTableInfoPrivate, LoadError> ResolveDnsGetPolicyTableInfoPrivate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetPolicyTableInfoPrivate>(s_cache, ModuleName, "DnsGetPolicyTableInfoPrivate");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetPolicyTableInfoPrivate(wchar_t* src, char ch, void** outPointer, std::int32_t* outInt) noexcept
{
    const auto fn = ResolveDnsGetPolicyTableInfoPrivate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(src, ch, outPointer, outInt);
}
/// @brief Dynamic wrapper for `DnsGetPrimaryDomainName_A` (ord=128 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnDnsGetPrimaryDomainName_A = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDnsGetPrimaryDomainName_A, LoadError> ResolveDnsGetPrimaryDomainName_A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetPrimaryDomainName_A>(s_cache, ModuleName, "DnsGetPrimaryDomainName_A");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsGetPrimaryDomainName_A() noexcept
{
    const auto fn = ResolveDnsGetPrimaryDomainName_A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `DnsGetProxyInfoPrivate` (ord=129 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnDnsGetProxyInfoPrivate = std::uint32_t(CBNT_WINAPI*)(wchar_t* addressString, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnDnsGetProxyInfoPrivate, LoadError> ResolveDnsGetProxyInfoPrivate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetProxyInfoPrivate>(s_cache, ModuleName, "DnsGetProxyInfoPrivate");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetProxyInfoPrivate(wchar_t* addressString, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveDnsGetProxyInfoPrivate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addressString, contextValue, contextValue2, outValue);
}
/// @brief Dynamic wrapper for `DnsGetProxyInformation` (ord=130 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnDnsGetProxyInformation = std::uint32_t(CBNT_WINAPI*)(const wchar_t* hostName, void* proxyInformation, void* defaultProxyInformation, void* completionRoutine, void* completionContext);
[[nodiscard]] inline std::expected<TFnDnsGetProxyInformation, LoadError> ResolveDnsGetProxyInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetProxyInformation>(s_cache, ModuleName, "DnsGetProxyInformation");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetProxyInformation(const wchar_t* hostName, void* proxyInformation, void* defaultProxyInformation, void* completionRoutine, void* completionContext) noexcept
{
    const auto fn = ResolveDnsGetProxyInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hostName, proxyInformation, defaultProxyInformation, completionRoutine, completionContext);
}
/// @brief SysWOW64 [ebp+8]=hostName, [ebp+0Ch..+10h]=8B flags pushed to DnsGetProxyInformationRpc, [ebp+14h]=proxyInfo, [ebp+18h]=defaultProxyInfo, ret 0x1C (28B stdcall). (ord=131 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=28B)
using TFnDnsGetProxyInformationEx = std::uint32_t(CBNT_WINAPI*)(const wchar_t* hostName, std::uint64_t flags, void* proxyInformation, void* defaultProxyInformation, void* completionRoutine, void* completionContext);
[[nodiscard]] inline std::expected<TFnDnsGetProxyInformationEx, LoadError> ResolveDnsGetProxyInformationEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetProxyInformationEx>(s_cache, ModuleName, "DnsGetProxyInformationEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetProxyInformationEx(const wchar_t* hostName, std::uint64_t flags, void* proxyInformation, void* defaultProxyInformation, void* completionRoutine, void* completionContext) noexcept
{
    const auto fn = ResolveDnsGetProxyInformationEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hostName, flags, proxyInformation, defaultProxyInformation, completionRoutine, completionContext);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=132 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=24B)
using TFnDnsGetQueryRetryTimeouts = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6);
[[nodiscard]] inline std::expected<TFnDnsGetQueryRetryTimeouts, LoadError> ResolveDnsGetQueryRetryTimeouts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetQueryRetryTimeouts>(s_cache, ModuleName, "DnsGetQueryRetryTimeouts");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsGetQueryRetryTimeouts(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6) noexcept
{
    const auto fn = ResolveDnsGetQueryRetryTimeouts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5, unused6);
}
/// @brief Dynamic wrapper for `DnsGetSettings` (ord=133 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsGetSettings = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnDnsGetSettings, LoadError> ResolveDnsGetSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetSettings>(s_cache, ModuleName, "DnsGetSettings");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetSettings(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveDnsGetSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `DnsGetWellKnownServerProperty` (ord=134 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsGetWellKnownServerProperty = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int32_t value, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnDnsGetWellKnownServerProperty, LoadError> ResolveDnsGetWellKnownServerProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetWellKnownServerProperty>(s_cache, ModuleName, "DnsGetWellKnownServerProperty");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetWellKnownServerProperty(std::uintptr_t contextValue, std::int32_t value, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveDnsGetWellKnownServerProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, value, outQword);
}
/// @brief SysWOW64 [ebp+8..+0Ch] 8B flags + [ebp+10h]/[ebp+14h] out ptrs (16B stdcall). (ord=135 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=16B)
using TFnDnsGetWellKnownServers = std::uint32_t(CBNT_WINAPI*)(std::uint64_t flags, std::uint32_t* outCount, void** outServers);
[[nodiscard]] inline std::expected<TFnDnsGetWellKnownServers, LoadError> ResolveDnsGetWellKnownServers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetWellKnownServers>(s_cache, ModuleName, "DnsGetWellKnownServers");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetWellKnownServers(std::uint64_t flags, std::uint32_t* outCount, void** outServers) noexcept
{
    const auto fn = ResolveDnsGetWellKnownServers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outCount, outServers);
}
/// @brief Dynamic wrapper for `DnsGetZtClientCertConfig` (ord=136 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnDnsGetZtClientCertConfig = std::uint32_t(CBNT_WINAPI*)(std::int32_t value, std::uint32_t flags, std::uint32_t flags2, std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnDnsGetZtClientCertConfig, LoadError> ResolveDnsGetZtClientCertConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetZtClientCertConfig>(s_cache, ModuleName, "DnsGetZtClientCertConfig");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetZtClientCertConfig(std::int32_t value, std::uint32_t flags, std::uint32_t flags2, std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveDnsGetZtClientCertConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, flags, flags2, outQword);
}
/// @brief Dynamic wrapper for `DnsGetZtConfig` (ord=137 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsGetZtConfig = std::uint32_t(CBNT_WINAPI*)(std::int32_t value, std::int32_t value2, std::uint64_t* pAuthData);
[[nodiscard]] inline std::expected<TFnDnsGetZtConfig, LoadError> ResolveDnsGetZtConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetZtConfig>(s_cache, ModuleName, "DnsGetZtConfig");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetZtConfig(std::int32_t value, std::int32_t value2, std::uint64_t* pAuthData) noexcept
{
    const auto fn = ResolveDnsGetZtConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, value2, pAuthData);
}
/// @brief Dynamic wrapper for `DnsGetZtFilterIds` (ord=138 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsGetZtFilterIds = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnDnsGetZtFilterIds, LoadError> ResolveDnsGetZtFilterIds() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetZtFilterIds>(s_cache, ModuleName, "DnsGetZtFilterIds");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetZtFilterIds(std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveDnsGetZtFilterIds();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2);
}
/// @brief SysWOW64 mov eax,[ebp+0Ch]; or eax,[ebp+10h] proves 8B flags (24B stdcall). (ord=139 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnDnsGetZtRules = std::uint32_t(CBNT_WINAPI*)(std::uint32_t version, std::uint64_t flags, std::uint32_t ruleType, std::uint32_t* outCount, void** outRules);
[[nodiscard]] inline std::expected<TFnDnsGetZtRules, LoadError> ResolveDnsGetZtRules() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetZtRules>(s_cache, ModuleName, "DnsGetZtRules");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetZtRules(std::uint32_t version, std::uint64_t flags, std::uint32_t ruleType, std::uint32_t* outCount, void** outRules) noexcept
{
    const auto fn = ResolveDnsGetZtRules();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(version, flags, ruleType, outCount, outRules);
}
/// @brief Zero-Trust DNS helper sibling of DnsGetZtRules with 8B flags (24B stdcall). (ord=140 | minBuild=26340 | abi=manual_oracle_verified)
using TFnDnsGetZtSettings = std::uint32_t(CBNT_WINAPI*)(std::uint32_t version, std::uint64_t flags, std::uint32_t settingType, void* buffer, void* outSettings);
[[nodiscard]] inline std::expected<TFnDnsGetZtSettings, LoadError> ResolveDnsGetZtSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetZtSettings>(s_cache, ModuleName, "DnsGetZtSettings");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetZtSettings(std::uint32_t version, std::uint64_t flags, std::uint32_t settingType, void* buffer, void* outSettings) noexcept
{
    const auto fn = ResolveDnsGetZtSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(version, flags, settingType, buffer, outSettings);
}
/// @brief Zero-Trust DNS helper sibling of DnsGetZtRules with 8B flags (20B stdcall). (ord=141 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnDnsGetZtTrustedCa = std::uint32_t(CBNT_WINAPI*)(std::uint32_t version, std::uint64_t flags, std::uint32_t caType, void** outTrustedCa);
[[nodiscard]] inline std::expected<TFnDnsGetZtTrustedCa, LoadError> ResolveDnsGetZtTrustedCa() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetZtTrustedCa>(s_cache, ModuleName, "DnsGetZtTrustedCa");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetZtTrustedCa(std::uint32_t version, std::uint64_t flags, std::uint32_t caType, void** outTrustedCa) noexcept
{
    const auto fn = ResolveDnsGetZtTrustedCa();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(version, flags, caType, outTrustedCa);
}
/// @brief Zero-Trust DNS helper sibling of DnsGetZtRules with 8B flags (24B stdcall). (ord=142 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnDnsGetZtTrustedServers = std::uint32_t(CBNT_WINAPI*)(std::uint32_t version, std::uint64_t flags, std::uint32_t serverType, std::uint32_t* outCount, void** outServers);
[[nodiscard]] inline std::expected<TFnDnsGetZtTrustedServers, LoadError> ResolveDnsGetZtTrustedServers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsGetZtTrustedServers>(s_cache, ModuleName, "DnsGetZtTrustedServers");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsGetZtTrustedServers(std::uint32_t version, std::uint64_t flags, std::uint32_t serverType, std::uint32_t* outCount, void** outServers) noexcept
{
    const auto fn = ResolveDnsGetZtTrustedServers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(version, flags, serverType, outCount, outServers);
}
/// @brief Dynamic wrapper for `DnsGlobals` (ord=143 | minBuild=26100 | abi=pe_data_export).
[[nodiscard]] inline std::expected<const void*, LoadError> ResolveDnsGlobalsData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<const void*>(s_cache, ModuleName, "DnsGlobals");
}
[[nodiscard]] inline std::expected<void*, LoadError> ResolveDnsGlobalsAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<void*>(s_cache, ModuleName, "DnsGlobals");
}
/// @brief SysWOW64 4x movsd from [ebp+0Ch] confirms 16B by-value IP6_ADDRESS (20B stdcall). (ord=144 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnDnsIp6AddressToReverseNameW = wchar_t*(CBNT_WINAPI*)(wchar_t* buffer, GUID ip6Address);
[[nodiscard]] inline std::expected<TFnDnsIp6AddressToReverseNameW, LoadError> ResolveDnsIp6AddressToReverseNameW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsIp6AddressToReverseNameW>(s_cache, ModuleName, "DnsIp6AddressToReverseNameW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeDnsIp6AddressToReverseNameW(wchar_t* buffer, GUID ip6Address) noexcept
{
    const auto fn = ResolveDnsIp6AddressToReverseNameW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, ip6Address);
}
/// @brief Dynamic wrapper for `DnsIp6ReverseNameToAddressW` (ord=145 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsIp6ReverseNameToAddressW = std::int32_t(CBNT_WINAPI*)(void* terminator, const wchar_t* wideText);
[[nodiscard]] inline std::expected<TFnDnsIp6ReverseNameToAddressW, LoadError> ResolveDnsIp6ReverseNameToAddressW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsIp6ReverseNameToAddressW>(s_cache, ModuleName, "DnsIp6ReverseNameToAddressW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsIp6ReverseNameToAddressW(void* terminator, const wchar_t* wideText) noexcept
{
    const auto fn = ResolveDnsIp6ReverseNameToAddressW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(terminator, wideText);
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=146 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDnsIpv6AddressToString = void(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDnsIpv6AddressToString, LoadError> ResolveDnsIpv6AddressToString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsIpv6AddressToString>(s_cache, ModuleName, "DnsIpv6AddressToString");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsIpv6AddressToString(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDnsIpv6AddressToString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1, unused2);
    return {};
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=147 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDnsIpv6StringToAddress = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDnsIpv6StringToAddress, LoadError> ResolveDnsIpv6StringToAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsIpv6StringToAddress>(s_cache, ModuleName, "DnsIpv6StringToAddress");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsIpv6StringToAddress(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDnsIpv6StringToAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=148 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=0B)
using TFnDnsIsAMailboxType = std::int32_t(__fastcall*)(std::uint16_t recordType);
[[nodiscard]] inline std::expected<TFnDnsIsAMailboxType, LoadError> ResolveDnsIsAMailboxType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsIsAMailboxType>(s_cache, ModuleName, "DnsIsAMailboxType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsIsAMailboxType(std::uint16_t recordType) noexcept
{
    const auto fn = ResolveDnsIsAMailboxType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(recordType);
}
/// @brief Dynamic wrapper for `DnsIsFlatRecord` (ord=149 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnDnsIsFlatRecord = std::int32_t(CBNT_WINAPI*)(void* pRecord, std::uint64_t ullFlags, std::int32_t* pfFlat);
[[nodiscard]] inline std::expected<TFnDnsIsFlatRecord, LoadError> ResolveDnsIsFlatRecord() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsIsFlatRecord>(s_cache, ModuleName, "DnsIsFlatRecord");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsIsFlatRecord(void* pRecord, std::uint64_t ullFlags, std::int32_t* pfFlat) noexcept
{
    const auto fn = ResolveDnsIsFlatRecord();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRecord, ullFlags, pfFlat);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=150 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=0B)
using TFnDnsIsNSECType = std::int32_t(__fastcall*)(std::uint16_t recordType);
[[nodiscard]] inline std::expected<TFnDnsIsNSECType, LoadError> ResolveDnsIsNSECType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsIsNSECType>(s_cache, ModuleName, "DnsIsNSECType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsIsNSECType(std::uint16_t recordType) noexcept
{
    const auto fn = ResolveDnsIsNSECType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(recordType);
}
/// @brief Build 26340 ignores the legacy input slots and returns a false byte. (ord=151 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=0B)
using TFnDnsIsStatusRcode = std::uint8_t(__fastcall*)(std::int32_t status);
[[nodiscard]] inline std::expected<TFnDnsIsStatusRcode, LoadError> ResolveDnsIsStatusRcode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsIsStatusRcode>(s_cache, ModuleName, "DnsIsStatusRcode");
}
[[nodiscard]] inline std::expected<std::uint8_t, LoadError> InvokeDnsIsStatusRcode(std::int32_t status) noexcept
{
    const auto fn = ResolveDnsIsStatusRcode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(status);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=152 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDnsIsStringCountValidForTextType = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDnsIsStringCountValidForTextType, LoadError> ResolveDnsIsStringCountValidForTextType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsIsStringCountValidForTextType>(s_cache, ModuleName, "DnsIsStringCountValidForTextType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsIsStringCountValidForTextType(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDnsIsStringCountValidForTextType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2);
}
/// @brief Dynamic wrapper for `DnsIsZtEnabled` (ord=10 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=0B).
using TFnDnsIsZtEnabled = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDnsIsZtEnabled, LoadError> ResolveDnsIsZtEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsIsZtEnabled>(s_cache, ModuleName, "DnsIsZtEnabled");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsIsZtEnabled() noexcept
{
    const auto fn = ResolveDnsIsZtEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `DnsLogEvent` (ord=153 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnDnsLogEvent = void(CBNT_WINAPI*)(const void* eventDescriptor, std::uint32_t flags, std::int64_t* outInt64, std::int32_t value);
[[nodiscard]] inline std::expected<TFnDnsLogEvent, LoadError> ResolveDnsLogEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsLogEvent>(s_cache, ModuleName, "DnsLogEvent");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsLogEvent(const void* eventDescriptor, std::uint32_t flags, std::int64_t* outInt64, std::int32_t value) noexcept
{
    const auto fn = ResolveDnsLogEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(eventDescriptor, flags, outInt64, value);
    return {};
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=154 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=0B)
using TFnDnsMapRcodeToStatus = std::int32_t(__fastcall*)(std::uint8_t responseCode);
[[nodiscard]] inline std::expected<TFnDnsMapRcodeToStatus, LoadError> ResolveDnsMapRcodeToStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsMapRcodeToStatus>(s_cache, ModuleName, "DnsMapRcodeToStatus");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsMapRcodeToStatus(std::uint8_t responseCode) noexcept
{
    const auto fn = ResolveDnsMapRcodeToStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(responseCode);
}
/// @brief Dynamic wrapper for `DnsModifyRecordsInSet_A` (ord=155 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnDnsModifyRecordsInSet_A = std::int32_t(CBNT_WINAPI*)(void* pAddRecords, void* pDeleteRecords, std::uint32_t options, HANDLE hCredentials, void* pExtraList, void* pReserved);
[[nodiscard]] inline std::expected<TFnDnsModifyRecordsInSet_A, LoadError> ResolveDnsModifyRecordsInSet_A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsModifyRecordsInSet_A>(s_cache, ModuleName, "DnsModifyRecordsInSet_A");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsModifyRecordsInSet_A(void* pAddRecords, void* pDeleteRecords, std::uint32_t options, HANDLE hCredentials, void* pExtraList, void* pReserved) noexcept
{
    const auto fn = ResolveDnsModifyRecordsInSet_A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAddRecords, pDeleteRecords, options, hCredentials, pExtraList, pReserved);
}
/// @brief Dynamic wrapper for `DnsModifyRecordsInSet_UTF8` (ord=156 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnDnsModifyRecordsInSet_UTF8 = std::int32_t(CBNT_WINAPI*)(void* pAddRecords, void* pDeleteRecords, std::uint32_t options, HANDLE hCredentials, void* pExtraList, void* pReserved);
[[nodiscard]] inline std::expected<TFnDnsModifyRecordsInSet_UTF8, LoadError> ResolveDnsModifyRecordsInSet_UTF8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsModifyRecordsInSet_UTF8>(s_cache, ModuleName, "DnsModifyRecordsInSet_UTF8");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsModifyRecordsInSet_UTF8(void* pAddRecords, void* pDeleteRecords, std::uint32_t options, HANDLE hCredentials, void* pExtraList, void* pReserved) noexcept
{
    const auto fn = ResolveDnsModifyRecordsInSet_UTF8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAddRecords, pDeleteRecords, options, hCredentials, pExtraList, pReserved);
}
/// @brief Dynamic wrapper for `DnsModifyRecordsInSet_W` (ord=157 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnDnsModifyRecordsInSet_W = std::int32_t(CBNT_WINAPI*)(void* pAddRecords, void* pDeleteRecords, std::uint32_t options, HANDLE hCredentials, void* pExtraList, void* pReserved);
[[nodiscard]] inline std::expected<TFnDnsModifyRecordsInSet_W, LoadError> ResolveDnsModifyRecordsInSet_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsModifyRecordsInSet_W>(s_cache, ModuleName, "DnsModifyRecordsInSet_W");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsModifyRecordsInSet_W(void* pAddRecords, void* pDeleteRecords, std::uint32_t options, HANDLE hCredentials, void* pExtraList, void* pReserved) noexcept
{
    const auto fn = ResolveDnsModifyRecordsInSet_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pAddRecords, pDeleteRecords, options, hCredentials, pExtraList, pReserved);
}
/// @brief DNS ANSI name comparison (12B stdcall). (ord=158 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnDnsNameCompareEx_A = std::int32_t(CBNT_WINAPI*)(const char* name1, const char* name2, std::uint32_t reserved);
[[nodiscard]] inline std::expected<TFnDnsNameCompareEx_A, LoadError> ResolveDnsNameCompareEx_A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsNameCompareEx_A>(s_cache, ModuleName, "DnsNameCompareEx_A");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsNameCompareEx_A(const char* name1, const char* name2, std::uint32_t reserved) noexcept
{
    const auto fn = ResolveDnsNameCompareEx_A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(name1, name2, reserved);
}
/// @brief DNS UTF-8 name comparison (12B stdcall). (ord=159 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnDnsNameCompareEx_UTF8 = std::int32_t(CBNT_WINAPI*)(const char* name1, const char* name2, std::uint32_t reserved);
[[nodiscard]] inline std::expected<TFnDnsNameCompareEx_UTF8, LoadError> ResolveDnsNameCompareEx_UTF8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsNameCompareEx_UTF8>(s_cache, ModuleName, "DnsNameCompareEx_UTF8");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsNameCompareEx_UTF8(const char* name1, const char* name2, std::uint32_t reserved) noexcept
{
    const auto fn = ResolveDnsNameCompareEx_UTF8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(name1, name2, reserved);
}
/// @brief Dynamic wrapper for `DnsNameCompareEx_W` (ord=160 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsNameCompareEx_W = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* wideCharStr, const wchar_t* string2, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnDnsNameCompareEx_W, LoadError> ResolveDnsNameCompareEx_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsNameCompareEx_W>(s_cache, ModuleName, "DnsNameCompareEx_W");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsNameCompareEx_W(const wchar_t* wideCharStr, const wchar_t* string2, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveDnsNameCompareEx_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideCharStr, string2, contextValue);
}
/// @brief Dynamic wrapper for `DnsNameCompare_A` (ord=161 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDnsNameCompare_A = std::int32_t(CBNT_WINAPI*)(const char* pName1, const char* pName2);
[[nodiscard]] inline std::expected<TFnDnsNameCompare_A, LoadError> ResolveDnsNameCompare_A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsNameCompare_A>(s_cache, ModuleName, "DnsNameCompare_A");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsNameCompare_A(const char* pName1, const char* pName2) noexcept
{
    const auto fn = ResolveDnsNameCompare_A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pName1, pName2);
}
/// @brief Dynamic wrapper for `DnsNameCompare_UTF8` (ord=162 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsNameCompare_UTF8 = std::int32_t(CBNT_WINAPI*)(const wchar_t* string1, const wchar_t* string2);
[[nodiscard]] inline std::expected<TFnDnsNameCompare_UTF8, LoadError> ResolveDnsNameCompare_UTF8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsNameCompare_UTF8>(s_cache, ModuleName, "DnsNameCompare_UTF8");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsNameCompare_UTF8(const wchar_t* string1, const wchar_t* string2) noexcept
{
    const auto fn = ResolveDnsNameCompare_UTF8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2);
}
/// @brief Dynamic wrapper for `DnsNameCompare_W` (ord=163 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDnsNameCompare_W = std::int32_t(CBNT_WINAPI*)(const wchar_t* pName1, const wchar_t* pName2);
[[nodiscard]] inline std::expected<TFnDnsNameCompare_W, LoadError> ResolveDnsNameCompare_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsNameCompare_W>(s_cache, ModuleName, "DnsNameCompare_W");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsNameCompare_W(const wchar_t* pName1, const wchar_t* pName2) noexcept
{
    const auto fn = ResolveDnsNameCompare_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pName1, pName2);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=164 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=24B)
using TFnDnsNameCopy = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6);
[[nodiscard]] inline std::expected<TFnDnsNameCopy, LoadError> ResolveDnsNameCopy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsNameCopy>(s_cache, ModuleName, "DnsNameCopy");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsNameCopy(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6) noexcept
{
    const auto fn = ResolveDnsNameCopy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5, unused6);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=165 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=16B)
using TFnDnsNameCopyAllocate = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnDnsNameCopyAllocate, LoadError> ResolveDnsNameCopyAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsNameCopyAllocate>(s_cache, ModuleName, "DnsNameCopyAllocate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsNameCopyAllocate(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveDnsNameCopyAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=166 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=20B)
using TFnDnsNetworkInfo_CreateFromFAZ = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5);
[[nodiscard]] inline std::expected<TFnDnsNetworkInfo_CreateFromFAZ, LoadError> ResolveDnsNetworkInfo_CreateFromFAZ() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsNetworkInfo_CreateFromFAZ>(s_cache, ModuleName, "DnsNetworkInfo_CreateFromFAZ");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsNetworkInfo_CreateFromFAZ(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5) noexcept
{
    const auto fn = ResolveDnsNetworkInfo_CreateFromFAZ();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=167 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=16B)
using TFnDnsNetworkInformation_CreateFromFAZ = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnDnsNetworkInformation_CreateFromFAZ, LoadError> ResolveDnsNetworkInformation_CreateFromFAZ() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsNetworkInformation_CreateFromFAZ>(s_cache, ModuleName, "DnsNetworkInformation_CreateFromFAZ");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsNetworkInformation_CreateFromFAZ(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveDnsNetworkInformation_CreateFromFAZ();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Exact x86 ABI verified via OneCore.Lib:_DnsNotifyProxyConfigChangePrivate@0. Zero-arg stdcall verified by SysWOW64 ret 0 & Build 26340 disassembly. (ord=168 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B)
using TFnDnsNotifyProxyConfigChangePrivate = std::int32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDnsNotifyProxyConfigChangePrivate, LoadError> ResolveDnsNotifyProxyConfigChangePrivate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsNotifyProxyConfigChangePrivate>(s_cache, ModuleName, "DnsNotifyProxyConfigChangePrivate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsNotifyProxyConfigChangePrivate() noexcept
{
    const auto fn = ResolveDnsNotifyProxyConfigChangePrivate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `DnsNotifyResolver` (ord=169 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsNotifyResolver = std::uint32_t(CBNT_WINAPI*)(std::int32_t value, void* context);
[[nodiscard]] inline std::expected<TFnDnsNotifyResolver, LoadError> ResolveDnsNotifyResolver() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsNotifyResolver>(s_cache, ModuleName, "DnsNotifyResolver");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsNotifyResolver(std::int32_t value, void* context) noexcept
{
    const auto fn = ResolveDnsNotifyResolver();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, context);
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=170 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDnsNotifyResolverClusterIp = void(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDnsNotifyResolverClusterIp, LoadError> ResolveDnsNotifyResolverClusterIp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsNotifyResolverClusterIp>(s_cache, ModuleName, "DnsNotifyResolverClusterIp");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsNotifyResolverClusterIp(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDnsNotifyResolverClusterIp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1, unused2);
    return {};
}
/// @brief Dynamic wrapper for `DnsNotifyResolverEx` (ord=171 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnDnsNotifyResolverEx = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4);
[[nodiscard]] inline std::expected<TFnDnsNotifyResolverEx, LoadError> ResolveDnsNotifyResolverEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsNotifyResolverEx>(s_cache, ModuleName, "DnsNotifyResolverEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsNotifyResolverEx(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4) noexcept
{
    const auto fn = ResolveDnsNotifyResolverEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3, contextValue4);
}
/// @brief Dynamic wrapper for `DnsQueryConfig` (ord=172 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnDnsQueryConfig = std::int32_t(CBNT_WINAPI*)(std::uint32_t config, std::uint32_t flag, const wchar_t* pwsAdapterName, void* pReserved, void* pBuffer, std::uint32_t* pBufLen);
[[nodiscard]] inline std::expected<TFnDnsQueryConfig, LoadError> ResolveDnsQueryConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsQueryConfig>(s_cache, ModuleName, "DnsQueryConfig");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsQueryConfig(std::uint32_t config, std::uint32_t flag, const wchar_t* pwsAdapterName, void* pReserved, void* pBuffer, std::uint32_t* pBufLen) noexcept
{
    const auto fn = ResolveDnsQueryConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(config, flag, pwsAdapterName, pReserved, pBuffer, pBufLen);
}
/// @brief Dynamic wrapper for `DnsQueryConfigAllocEx` (ord=173 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsQueryConfigAllocEx = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t config, const wchar_t* pwsAdapterName, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnDnsQueryConfigAllocEx, LoadError> ResolveDnsQueryConfigAllocEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsQueryConfigAllocEx>(s_cache, ModuleName, "DnsQueryConfigAllocEx");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsQueryConfigAllocEx(std::uint32_t config, const wchar_t* pwsAdapterName, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveDnsQueryConfigAllocEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(config, pwsAdapterName, contextValue);
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=174 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnDnsQueryConfigDword = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, const wchar_t* text);
[[nodiscard]] inline std::expected<TFnDnsQueryConfigDword, LoadError> ResolveDnsQueryConfigDword() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsQueryConfigDword>(s_cache, ModuleName, "DnsQueryConfigDword");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsQueryConfigDword(std::uint32_t flags, const wchar_t* text) noexcept
{
    const auto fn = ResolveDnsQueryConfigDword();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, text);
}
/// @brief Dynamic wrapper for `DnsQueryEx` (ord=175 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnDnsQueryEx = std::int32_t(CBNT_WINAPI*)(void* pQueryRequest, void* pQueryResults, void* pCancelHandle);
[[nodiscard]] inline std::expected<TFnDnsQueryEx, LoadError> ResolveDnsQueryEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsQueryEx>(s_cache, ModuleName, "DnsQueryEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsQueryEx(void* pQueryRequest, void* pQueryResults, void* pCancelHandle) noexcept
{
    const auto fn = ResolveDnsQueryEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pQueryRequest, pQueryResults, pCancelHandle);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=176 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsQueryExA = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsQueryExA, LoadError> ResolveDnsQueryExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsQueryExA>(s_cache, ModuleName, "DnsQueryExA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsQueryExA(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsQueryExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=177 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsQueryExUTF8 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsQueryExUTF8, LoadError> ResolveDnsQueryExUTF8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsQueryExUTF8>(s_cache, ModuleName, "DnsQueryExUTF8");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsQueryExUTF8(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsQueryExUTF8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=178 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsQueryExW = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsQueryExW, LoadError> ResolveDnsQueryExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsQueryExW>(s_cache, ModuleName, "DnsQueryExW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsQueryExW(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsQueryExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Dynamic wrapper for `DnsQueryRaw` (ord=179 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDnsQueryRaw = std::int32_t(CBNT_WINAPI*)(void* queryRequest, void* cancelHandle);
[[nodiscard]] inline std::expected<TFnDnsQueryRaw, LoadError> ResolveDnsQueryRaw() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsQueryRaw>(s_cache, ModuleName, "DnsQueryRaw");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsQueryRaw(void* queryRequest, void* cancelHandle) noexcept
{
    const auto fn = ResolveDnsQueryRaw();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(queryRequest, cancelHandle);
}
/// @brief Dynamic wrapper for `DnsQueryRawResultFree` (ord=180 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDnsQueryRawResultFree = void(CBNT_WINAPI*)(void* queryResults);
[[nodiscard]] inline std::expected<TFnDnsQueryRawResultFree, LoadError> ResolveDnsQueryRawResultFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsQueryRawResultFree>(s_cache, ModuleName, "DnsQueryRawResultFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsQueryRawResultFree(void* queryResults) noexcept
{
    const auto fn = ResolveDnsQueryRawResultFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(queryResults);
    return {};
}
/// @brief Dynamic wrapper for `DnsQuery_A` (ord=181 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnDnsQuery_A = std::int32_t(CBNT_WINAPI*)(const char* pszName, std::uint16_t wType, std::uint32_t options, void* pExtra, void** ppQueryResults, void** pReserved);
[[nodiscard]] inline std::expected<TFnDnsQuery_A, LoadError> ResolveDnsQuery_A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsQuery_A>(s_cache, ModuleName, "DnsQuery_A");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsQuery_A(const char* pszName, std::uint16_t wType, std::uint32_t options, void* pExtra, void** ppQueryResults, void** pReserved) noexcept
{
    const auto fn = ResolveDnsQuery_A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszName, wType, options, pExtra, ppQueryResults, pReserved);
}
/// @brief Dynamic wrapper for `DnsQuery_UTF8` (ord=182 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnDnsQuery_UTF8 = std::int32_t(CBNT_WINAPI*)(const char* pszName, std::uint16_t wType, std::uint32_t options, void* pExtra, void** ppQueryResults, void** pReserved);
[[nodiscard]] inline std::expected<TFnDnsQuery_UTF8, LoadError> ResolveDnsQuery_UTF8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsQuery_UTF8>(s_cache, ModuleName, "DnsQuery_UTF8");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsQuery_UTF8(const char* pszName, std::uint16_t wType, std::uint32_t options, void* pExtra, void** ppQueryResults, void** pReserved) noexcept
{
    const auto fn = ResolveDnsQuery_UTF8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszName, wType, options, pExtra, ppQueryResults, pReserved);
}
/// @brief Dynamic wrapper for `DnsQuery_W` (ord=183 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnDnsQuery_W = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszName, std::uint16_t wType, std::uint32_t options, void* pExtra, void** ppQueryResults, void** pReserved);
[[nodiscard]] inline std::expected<TFnDnsQuery_W, LoadError> ResolveDnsQuery_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsQuery_W>(s_cache, ModuleName, "DnsQuery_W");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsQuery_W(const wchar_t* pszName, std::uint16_t wType, std::uint32_t options, void* pExtra, void** ppQueryResults, void** pReserved) noexcept
{
    const auto fn = ResolveDnsQuery_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszName, wType, options, pExtra, ppQueryResults, pReserved);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=184 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=28B)
using TFnDnsRecordBuild_UTF8 = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7);
[[nodiscard]] inline std::expected<TFnDnsRecordBuild_UTF8, LoadError> ResolveDnsRecordBuild_UTF8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRecordBuild_UTF8>(s_cache, ModuleName, "DnsRecordBuild_UTF8");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsRecordBuild_UTF8(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7) noexcept
{
    const auto fn = ResolveDnsRecordBuild_UTF8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5, unused6, unused7);
}
/// @brief Dynamic wrapper for `DnsRecordBuild_W` (ord=185 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnDnsRecordBuild_W = std::uint16_t*(CBNT_WINAPI*)(std::uintptr_t contextValue, const wchar_t* wideText, std::uintptr_t contextValue2, std::int32_t value, std::uint8_t byteValue, std::uint32_t flags, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnDnsRecordBuild_W, LoadError> ResolveDnsRecordBuild_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRecordBuild_W>(s_cache, ModuleName, "DnsRecordBuild_W");
}
[[nodiscard]] inline std::expected<std::uint16_t*, LoadError> InvokeDnsRecordBuild_W(std::uintptr_t contextValue, const wchar_t* wideText, std::uintptr_t contextValue2, std::int32_t value, std::uint8_t byteValue, std::uint32_t flags, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveDnsRecordBuild_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, wideText, contextValue2, value, byteValue, flags, contextValue3);
}
/// @brief Dynamic wrapper for `DnsRecordCompare` (ord=186 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDnsRecordCompare = std::int32_t(CBNT_WINAPI*)(void* pRecord1, void* pRecord2);
[[nodiscard]] inline std::expected<TFnDnsRecordCompare, LoadError> ResolveDnsRecordCompare() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRecordCompare>(s_cache, ModuleName, "DnsRecordCompare");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsRecordCompare(void* pRecord1, void* pRecord2) noexcept
{
    const auto fn = ResolveDnsRecordCompare();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRecord1, pRecord2);
}
/// @brief Dynamic wrapper for `DnsRecordCopyEx` (ord=187 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnDnsRecordCopyEx = void*(CBNT_WINAPI*)(void* pRecord, std::uint32_t charSetIn, std::uint32_t charSetOut);
[[nodiscard]] inline std::expected<TFnDnsRecordCopyEx, LoadError> ResolveDnsRecordCopyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRecordCopyEx>(s_cache, ModuleName, "DnsRecordCopyEx");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeDnsRecordCopyEx(void* pRecord, std::uint32_t charSetIn, std::uint32_t charSetOut) noexcept
{
    const auto fn = ResolveDnsRecordCopyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRecord, charSetIn, charSetOut);
}
/// @brief Dynamic wrapper for `DnsRecordListFree` (ord=188 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDnsRecordListFree = void(CBNT_WINAPI*)(void* pRecordList, std::uint32_t freeType);
[[nodiscard]] inline std::expected<TFnDnsRecordListFree, LoadError> ResolveDnsRecordListFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRecordListFree>(s_cache, ModuleName, "DnsRecordListFree");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsRecordListFree(void* pRecordList, std::uint32_t freeType) noexcept
{
    const auto fn = ResolveDnsRecordListFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pRecordList, freeType);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 4 & Build 26340 decomp (Rule-0). (ord=189 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B)
using TFnDnsRecordListUnmapV4MappedAAAAInPlace = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnDnsRecordListUnmapV4MappedAAAAInPlace, LoadError> ResolveDnsRecordListUnmapV4MappedAAAAInPlace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRecordListUnmapV4MappedAAAAInPlace>(s_cache, ModuleName, "DnsRecordListUnmapV4MappedAAAAInPlace");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsRecordListUnmapV4MappedAAAAInPlace(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveDnsRecordListUnmapV4MappedAAAAInPlace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `DnsRecordSetCompare` (ord=190 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=16B).
using TFnDnsRecordSetCompare = std::int32_t(CBNT_WINAPI*)(void* pRR1, void* pRR2, void** ppDiff1, void** ppDiff2);
[[nodiscard]] inline std::expected<TFnDnsRecordSetCompare, LoadError> ResolveDnsRecordSetCompare() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRecordSetCompare>(s_cache, ModuleName, "DnsRecordSetCompare");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsRecordSetCompare(void* pRR1, void* pRR2, void** ppDiff1, void** ppDiff2) noexcept
{
    const auto fn = ResolveDnsRecordSetCompare();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRR1, pRR2, ppDiff1, ppDiff2);
}
/// @brief Dynamic wrapper for `DnsRecordSetCopyEx` (ord=191 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=12B).
using TFnDnsRecordSetCopyEx = void*(CBNT_WINAPI*)(void* pRecordSet, std::uint32_t charSetIn, std::uint32_t charSetOut);
[[nodiscard]] inline std::expected<TFnDnsRecordSetCopyEx, LoadError> ResolveDnsRecordSetCopyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRecordSetCopyEx>(s_cache, ModuleName, "DnsRecordSetCopyEx");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeDnsRecordSetCopyEx(void* pRecordSet, std::uint32_t charSetIn, std::uint32_t charSetOut) noexcept
{
    const auto fn = ResolveDnsRecordSetCopyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRecordSet, charSetIn, charSetOut);
}
/// @brief Dynamic wrapper for `DnsRecordSetDetach` (ord=192 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsRecordSetDetach = void*(CBNT_WINAPI*)(void* pRecordList);
[[nodiscard]] inline std::expected<TFnDnsRecordSetDetach, LoadError> ResolveDnsRecordSetDetach() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRecordSetDetach>(s_cache, ModuleName, "DnsRecordSetDetach");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeDnsRecordSetDetach(void* pRecordList) noexcept
{
    const auto fn = ResolveDnsRecordSetDetach();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRecordList);
}
/// @brief Dynamic wrapper for `DnsRecordStringForType` (ord=193 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsRecordStringForType = const char*(CBNT_WINAPI*)(std::uint16_t codeUnit);
[[nodiscard]] inline std::expected<TFnDnsRecordStringForType, LoadError> ResolveDnsRecordStringForType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRecordStringForType>(s_cache, ModuleName, "DnsRecordStringForType");
}
[[nodiscard]] inline std::expected<const char*, LoadError> InvokeDnsRecordStringForType(std::uint16_t codeUnit) noexcept
{
    const auto fn = ResolveDnsRecordStringForType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(codeUnit);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=194 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDnsRecordStringForWritableType = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDnsRecordStringForWritableType, LoadError> ResolveDnsRecordStringForWritableType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRecordStringForWritableType>(s_cache, ModuleName, "DnsRecordStringForWritableType");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsRecordStringForWritableType(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDnsRecordStringForWritableType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Build 26340 ignores the legacy input slots and returns a zero 16-bit value. (ord=195 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDnsRecordTypeForName = std::uint16_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDnsRecordTypeForName, LoadError> ResolveDnsRecordTypeForName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRecordTypeForName>(s_cache, ModuleName, "DnsRecordTypeForName");
}
[[nodiscard]] inline std::expected<std::uint16_t, LoadError> InvokeDnsRecordTypeForName(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDnsRecordTypeForName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=196 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=16B)
using TFnDnsRegisterLocal = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnDnsRegisterLocal, LoadError> ResolveDnsRegisterLocal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRegisterLocal>(s_cache, ModuleName, "DnsRegisterLocal");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsRegisterLocal(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveDnsRegisterLocal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Disposes of the local identity and associated resources held by a DNS update context. (ord=197 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B)
using TFnDnsReleaseContextHandle = void(CBNT_WINAPI*)(HANDLE hContext);
[[nodiscard]] inline std::expected<TFnDnsReleaseContextHandle, LoadError> ResolveDnsReleaseContextHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsReleaseContextHandle>(s_cache, ModuleName, "DnsReleaseContextHandle");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsReleaseContextHandle(HANDLE hContext) noexcept
{
    const auto fn = ResolveDnsReleaseContextHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hContext);
    return {};
}
/// @brief Dynamic wrapper for `DnsRemoveNrptRule` (ord=198 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsRemoveNrptRule = std::int32_t(CBNT_WINAPI*)(const wchar_t* subKey);
[[nodiscard]] inline std::expected<TFnDnsRemoveNrptRule, LoadError> ResolveDnsRemoveNrptRule() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRemoveNrptRule>(s_cache, ModuleName, "DnsRemoveNrptRule");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsRemoveNrptRule(const wchar_t* subKey) noexcept
{
    const auto fn = ResolveDnsRemoveNrptRule();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subKey);
}
/// @brief Dynamic wrapper for `DnsRemoveRegistrations` (ord=199 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnDnsRemoveRegistrations = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDnsRemoveRegistrations, LoadError> ResolveDnsRemoveRegistrations() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsRemoveRegistrations>(s_cache, ModuleName, "DnsRemoveRegistrations");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsRemoveRegistrations() noexcept
{
    const auto fn = ResolveDnsRemoveRegistrations();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `DnsReplaceRecordSetA` (ord=200 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnDnsReplaceRecordSetA = std::int32_t(CBNT_WINAPI*)(void* pReplaceSet, std::uint32_t options, HANDLE hContext, void* pExtraInfo, void* pReserved);
[[nodiscard]] inline std::expected<TFnDnsReplaceRecordSetA, LoadError> ResolveDnsReplaceRecordSetA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsReplaceRecordSetA>(s_cache, ModuleName, "DnsReplaceRecordSetA");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsReplaceRecordSetA(void* pReplaceSet, std::uint32_t options, HANDLE hContext, void* pExtraInfo, void* pReserved) noexcept
{
    const auto fn = ResolveDnsReplaceRecordSetA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pReplaceSet, options, hContext, pExtraInfo, pReserved);
}
/// @brief Dynamic wrapper for `DnsReplaceRecordSetUTF8` (ord=201 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnDnsReplaceRecordSetUTF8 = std::int32_t(CBNT_WINAPI*)(void* pReplaceSet, std::uint32_t options, HANDLE hContext, void* pExtraInfo, void* pReserved);
[[nodiscard]] inline std::expected<TFnDnsReplaceRecordSetUTF8, LoadError> ResolveDnsReplaceRecordSetUTF8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsReplaceRecordSetUTF8>(s_cache, ModuleName, "DnsReplaceRecordSetUTF8");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsReplaceRecordSetUTF8(void* pReplaceSet, std::uint32_t options, HANDLE hContext, void* pExtraInfo, void* pReserved) noexcept
{
    const auto fn = ResolveDnsReplaceRecordSetUTF8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pReplaceSet, options, hContext, pExtraInfo, pReserved);
}
/// @brief Dynamic wrapper for `DnsReplaceRecordSetW` (ord=202 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=20B).
using TFnDnsReplaceRecordSetW = std::int32_t(CBNT_WINAPI*)(void* pReplaceSet, std::uint32_t options, HANDLE hContext, void* pExtraInfo, void* pReserved);
[[nodiscard]] inline std::expected<TFnDnsReplaceRecordSetW, LoadError> ResolveDnsReplaceRecordSetW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsReplaceRecordSetW>(s_cache, ModuleName, "DnsReplaceRecordSetW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsReplaceRecordSetW(void* pReplaceSet, std::uint32_t options, HANDLE hContext, void* pExtraInfo, void* pReserved) noexcept
{
    const auto fn = ResolveDnsReplaceRecordSetW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pReplaceSet, options, hContext, pExtraInfo, pReserved);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=203 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=16B)
using TFnDnsResetQueryRetryTimeouts = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnDnsResetQueryRetryTimeouts, LoadError> ResolveDnsResetQueryRetryTimeouts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsResetQueryRetryTimeouts>(s_cache, ModuleName, "DnsResetQueryRetryTimeouts");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsResetQueryRetryTimeouts(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveDnsResetQueryRetryTimeouts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Dynamic wrapper for `DnsResolverOp` (ord=204 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsResolverOp = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, const wchar_t* wideText);
[[nodiscard]] inline std::expected<TFnDnsResolverOp, LoadError> ResolveDnsResolverOp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsResolverOp>(s_cache, ModuleName, "DnsResolverOp");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsResolverOp(std::uintptr_t contextValue, std::uintptr_t contextValue2, const wchar_t* wideText) noexcept
{
    const auto fn = ResolveDnsResolverOp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, wideText);
}
/// @brief Dynamic wrapper for `DnsResolverQueryHvsi` (ord=205 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=32B).
using TFnDnsResolverQueryHvsi = std::int32_t(CBNT_WINAPI*)(const wchar_t* wideText, std::uint16_t codeUnit, std::int32_t value, std::int32_t value2, std::int32_t value3, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3);
[[nodiscard]] inline std::expected<TFnDnsResolverQueryHvsi, LoadError> ResolveDnsResolverQueryHvsi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsResolverQueryHvsi>(s_cache, ModuleName, "DnsResolverQueryHvsi");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsResolverQueryHvsi(const wchar_t* wideText, std::uint16_t codeUnit, std::int32_t value, std::int32_t value2, std::int32_t value3, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3) noexcept
{
    const auto fn = ResolveDnsResolverQueryHvsi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wideText, codeUnit, value, value2, value3, contextValue, contextValue2, contextValue3);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=206 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDnsScreenLocalAddrsForRegistration = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDnsScreenLocalAddrsForRegistration, LoadError> ResolveDnsScreenLocalAddrsForRegistration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsScreenLocalAddrsForRegistration>(s_cache, ModuleName, "DnsScreenLocalAddrsForRegistration");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsScreenLocalAddrsForRegistration(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDnsScreenLocalAddrsForRegistration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Dynamic wrapper for `DnsServiceBrowse` (ord=207 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDnsServiceBrowse = std::int32_t(CBNT_WINAPI*)(void* pRequest, void* pCancel);
[[nodiscard]] inline std::expected<TFnDnsServiceBrowse, LoadError> ResolveDnsServiceBrowse() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsServiceBrowse>(s_cache, ModuleName, "DnsServiceBrowse");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsServiceBrowse(void* pRequest, void* pCancel) noexcept
{
    const auto fn = ResolveDnsServiceBrowse();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRequest, pCancel);
}
/// @brief Dynamic wrapper for `DnsServiceBrowseCancel` (ord=208 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDnsServiceBrowseCancel = std::int32_t(CBNT_WINAPI*)(void* pCancelHandle);
[[nodiscard]] inline std::expected<TFnDnsServiceBrowseCancel, LoadError> ResolveDnsServiceBrowseCancel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsServiceBrowseCancel>(s_cache, ModuleName, "DnsServiceBrowseCancel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsServiceBrowseCancel(void* pCancelHandle) noexcept
{
    const auto fn = ResolveDnsServiceBrowseCancel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCancelHandle);
}
/// @brief Dynamic wrapper for `DnsServiceConstructInstance` (ord=209 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=40B).
using TFnDnsServiceConstructInstance = void*(CBNT_WINAPI*)(const wchar_t* pServiceName, const wchar_t* pHostName, void* pIp4, void* pIp6, std::uint16_t wPort, std::uint16_t wPriority, std::uint16_t wWeight, std::uint32_t dwPropertiesCount, const wchar_t** keys, const wchar_t** values);
[[nodiscard]] inline std::expected<TFnDnsServiceConstructInstance, LoadError> ResolveDnsServiceConstructInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsServiceConstructInstance>(s_cache, ModuleName, "DnsServiceConstructInstance");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeDnsServiceConstructInstance(const wchar_t* pServiceName, const wchar_t* pHostName, void* pIp4, void* pIp6, std::uint16_t wPort, std::uint16_t wPriority, std::uint16_t wWeight, std::uint32_t dwPropertiesCount, const wchar_t** keys, const wchar_t** values) noexcept
{
    const auto fn = ResolveDnsServiceConstructInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pServiceName, pHostName, pIp4, pIp6, wPort, wPriority, wWeight, dwPropertiesCount, keys, values);
}
/// @brief Dynamic wrapper for `DnsServiceCopyInstance` (ord=210 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDnsServiceCopyInstance = void*(CBNT_WINAPI*)(void* pOrig);
[[nodiscard]] inline std::expected<TFnDnsServiceCopyInstance, LoadError> ResolveDnsServiceCopyInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsServiceCopyInstance>(s_cache, ModuleName, "DnsServiceCopyInstance");
}
[[nodiscard]] inline std::expected<void*, LoadError> InvokeDnsServiceCopyInstance(void* pOrig) noexcept
{
    const auto fn = ResolveDnsServiceCopyInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pOrig);
}
/// @brief Dynamic wrapper for `DnsServiceDeRegister` (ord=211 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDnsServiceDeRegister = std::uint32_t(CBNT_WINAPI*)(void* pRequest, void* pCancel);
[[nodiscard]] inline std::expected<TFnDnsServiceDeRegister, LoadError> ResolveDnsServiceDeRegister() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsServiceDeRegister>(s_cache, ModuleName, "DnsServiceDeRegister");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsServiceDeRegister(void* pRequest, void* pCancel) noexcept
{
    const auto fn = ResolveDnsServiceDeRegister();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRequest, pCancel);
}
/// @brief Dynamic wrapper for `DnsServiceFreeInstance` (ord=212 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDnsServiceFreeInstance = void(CBNT_WINAPI*)(void* pInstance);
[[nodiscard]] inline std::expected<TFnDnsServiceFreeInstance, LoadError> ResolveDnsServiceFreeInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsServiceFreeInstance>(s_cache, ModuleName, "DnsServiceFreeInstance");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsServiceFreeInstance(void* pInstance) noexcept
{
    const auto fn = ResolveDnsServiceFreeInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pInstance);
    return {};
}
/// @brief Dynamic wrapper for `DnsServiceRegister` (ord=213 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDnsServiceRegister = std::uint32_t(CBNT_WINAPI*)(void* pRequest, void* pCancel);
[[nodiscard]] inline std::expected<TFnDnsServiceRegister, LoadError> ResolveDnsServiceRegister() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsServiceRegister>(s_cache, ModuleName, "DnsServiceRegister");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsServiceRegister(void* pRequest, void* pCancel) noexcept
{
    const auto fn = ResolveDnsServiceRegister();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRequest, pCancel);
}
/// @brief Dynamic wrapper for `DnsServiceRegisterCancel` (ord=214 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDnsServiceRegisterCancel = std::uint32_t(CBNT_WINAPI*)(void* pCancelHandle);
[[nodiscard]] inline std::expected<TFnDnsServiceRegisterCancel, LoadError> ResolveDnsServiceRegisterCancel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsServiceRegisterCancel>(s_cache, ModuleName, "DnsServiceRegisterCancel");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsServiceRegisterCancel(void* pCancelHandle) noexcept
{
    const auto fn = ResolveDnsServiceRegisterCancel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCancelHandle);
}
/// @brief Dynamic wrapper for `DnsServiceResolve` (ord=215 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDnsServiceResolve = std::int32_t(CBNT_WINAPI*)(void* pRequest, void* pCancel);
[[nodiscard]] inline std::expected<TFnDnsServiceResolve, LoadError> ResolveDnsServiceResolve() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsServiceResolve>(s_cache, ModuleName, "DnsServiceResolve");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsServiceResolve(void* pRequest, void* pCancel) noexcept
{
    const auto fn = ResolveDnsServiceResolve();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRequest, pCancel);
}
/// @brief Dynamic wrapper for `DnsServiceResolveCancel` (ord=216 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDnsServiceResolveCancel = std::int32_t(CBNT_WINAPI*)(void* pCancelHandle);
[[nodiscard]] inline std::expected<TFnDnsServiceResolveCancel, LoadError> ResolveDnsServiceResolveCancel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsServiceResolveCancel>(s_cache, ModuleName, "DnsServiceResolveCancel");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsServiceResolveCancel(void* pCancelHandle) noexcept
{
    const auto fn = ResolveDnsServiceResolveCancel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pCancelHandle);
}
/// @brief Dynamic wrapper for `DnsSetApplicationSettings` (ord=217 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsSetApplicationSettings = std::uintptr_t(CBNT_WINAPI*)(std::int32_t value, const wchar_t* mem, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnDnsSetApplicationSettings, LoadError> ResolveDnsSetApplicationSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsSetApplicationSettings>(s_cache, ModuleName, "DnsSetApplicationSettings");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsSetApplicationSettings(std::int32_t value, const wchar_t* mem, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveDnsSetApplicationSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, mem, contextValue);
}
/// @brief Dynamic wrapper for `DnsSetConfigDword` (ord=218 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsSetConfigDword = std::int32_t(CBNT_WINAPI*)(std::int32_t value, const wchar_t* addressString, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnDnsSetConfigDword, LoadError> ResolveDnsSetConfigDword() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsSetConfigDword>(s_cache, ModuleName, "DnsSetConfigDword");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsSetConfigDword(std::int32_t value, const wchar_t* addressString, std::int32_t value2) noexcept
{
    const auto fn = ResolveDnsSetConfigDword();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, addressString, value2);
}
/// @brief Dynamic wrapper for `DnsSetConfigValue` (ord=219 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnDnsSetConfigValue = std::int32_t(CBNT_WINAPI*)(std::int32_t value, const wchar_t* addressString, std::uint32_t dwType, std::uint8_t* data, std::uint32_t cbData);
[[nodiscard]] inline std::expected<TFnDnsSetConfigValue, LoadError> ResolveDnsSetConfigValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsSetConfigValue>(s_cache, ModuleName, "DnsSetConfigValue");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsSetConfigValue(std::int32_t value, const wchar_t* addressString, std::uint32_t dwType, std::uint8_t* data, std::uint32_t cbData) noexcept
{
    const auto fn = ResolveDnsSetConfigValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, addressString, dwType, data, cbData);
}
/// @brief SysWOW64 [ebp+8..+17h] by-value GUID + [ebp+18h] settings (20B stdcall). (ord=220 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=20B)
using TFnDnsSetInterfaceSettings = std::uint32_t(CBNT_WINAPI*)(GUID interfaceGuid, const void* settings);
[[nodiscard]] inline std::expected<TFnDnsSetInterfaceSettings, LoadError> ResolveDnsSetInterfaceSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsSetInterfaceSettings>(s_cache, ModuleName, "DnsSetInterfaceSettings");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsSetInterfaceSettings(GUID interfaceGuid, const void* settings) noexcept
{
    const auto fn = ResolveDnsSetInterfaceSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(interfaceGuid, settings);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=221 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDnsSetNrptRule = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDnsSetNrptRule, LoadError> ResolveDnsSetNrptRule() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsSetNrptRule>(s_cache, ModuleName, "DnsSetNrptRule");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsSetNrptRule(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDnsSetNrptRule();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Dynamic wrapper for `DnsSetNrptRules` (ord=222 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnDnsSetNrptRules = std::int32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnDnsSetNrptRules, LoadError> ResolveDnsSetNrptRules() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsSetNrptRules>(s_cache, ModuleName, "DnsSetNrptRules");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsSetNrptRules(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uint32_t flags) noexcept
{
    const auto fn = ResolveDnsSetNrptRules();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, contextValue2, contextValue3, flags);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=223 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=24B)
using TFnDnsSetQueryRetryTimeouts = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6);
[[nodiscard]] inline std::expected<TFnDnsSetQueryRetryTimeouts, LoadError> ResolveDnsSetQueryRetryTimeouts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsSetQueryRetryTimeouts>(s_cache, ModuleName, "DnsSetQueryRetryTimeouts");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsSetQueryRetryTimeouts(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6) noexcept
{
    const auto fn = ResolveDnsSetQueryRetryTimeouts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5, unused6);
}
/// @brief Dynamic wrapper for `DnsSetSettings` (ord=224 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsSetSettings = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnDnsSetSettings, LoadError> ResolveDnsSetSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsSetSettings>(s_cache, ModuleName, "DnsSetSettings");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsSetSettings(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveDnsSetSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `DnsSetWellKnownServerProperty` (ord=225 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsSetWellKnownServerProperty = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::int32_t value, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnDnsSetWellKnownServerProperty, LoadError> ResolveDnsSetWellKnownServerProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsSetWellKnownServerProperty>(s_cache, ModuleName, "DnsSetWellKnownServerProperty");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsSetWellKnownServerProperty(std::uintptr_t contextValue, std::int32_t value, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveDnsSetWellKnownServerProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, value, contextValue2);
}
/// @brief Zero-Trust DNS setter 2-arg x64 + 12B x86 stdcall with 8B flags. (ord=226 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=12B)
using TFnDnsSetZtSettings = std::uint32_t(CBNT_WINAPI*)(std::uint64_t flags, const void* settings);
[[nodiscard]] inline std::expected<TFnDnsSetZtSettings, LoadError> ResolveDnsSetZtSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsSetZtSettings>(s_cache, ModuleName, "DnsSetZtSettings");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsSetZtSettings(std::uint64_t flags, const void* settings) noexcept
{
    const auto fn = ResolveDnsSetZtSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, settings);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=227 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDnsSplitDotHost = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDnsSplitDotHost, LoadError> ResolveDnsSplitDotHost() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsSplitDotHost>(s_cache, ModuleName, "DnsSplitDotHost");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsSplitDotHost(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDnsSplitDotHost();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Dynamic wrapper for `DnsStartMulticastQuery` (ord=228 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=8B).
using TFnDnsStartMulticastQuery = std::int32_t(CBNT_WINAPI*)(void* pQueryRequest, void* pHandle);
[[nodiscard]] inline std::expected<TFnDnsStartMulticastQuery, LoadError> ResolveDnsStartMulticastQuery() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsStartMulticastQuery>(s_cache, ModuleName, "DnsStartMulticastQuery");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsStartMulticastQuery(void* pQueryRequest, void* pHandle) noexcept
{
    const auto fn = ResolveDnsStartMulticastQuery();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pQueryRequest, pHandle);
}
/// @brief Dynamic wrapper for `DnsStatusString` (ord=229 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnDnsStatusString = std::uintptr_t(__fastcall*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnDnsStatusString, LoadError> ResolveDnsStatusString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsStatusString>(s_cache, ModuleName, "DnsStatusString");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsStatusString(std::int32_t value) noexcept
{
    const auto fn = ResolveDnsStatusString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}
/// @brief Dynamic wrapper for `DnsStopMulticastQuery` (ord=230 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=4B).
using TFnDnsStopMulticastQuery = std::int32_t(CBNT_WINAPI*)(void* pHandle);
[[nodiscard]] inline std::expected<TFnDnsStopMulticastQuery, LoadError> ResolveDnsStopMulticastQuery() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsStopMulticastQuery>(s_cache, ModuleName, "DnsStopMulticastQuery");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsStopMulticastQuery(void* pHandle) noexcept
{
    const auto fn = ResolveDnsStopMulticastQuery();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pHandle);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=231 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=16B)
using TFnDnsStringCopyAllocateEx = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnDnsStringCopyAllocateEx, LoadError> ResolveDnsStringCopyAllocateEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsStringCopyAllocateEx>(s_cache, ModuleName, "DnsStringCopyAllocateEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsStringCopyAllocateEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveDnsStringCopyAllocateEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Dynamic wrapper for `DnsStringToAddress` (ord=232 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=24B).
using TFnDnsStringToAddress = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t* terminator, std::int32_t* outInt, const wchar_t* addressString, std::int32_t* outInt2, std::int32_t value, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnDnsStringToAddress, LoadError> ResolveDnsStringToAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsStringToAddress>(s_cache, ModuleName, "DnsStringToAddress");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsStringToAddress(std::uint32_t* terminator, std::int32_t* outInt, const wchar_t* addressString, std::int32_t* outInt2, std::int32_t value, std::int32_t value2) noexcept
{
    const auto fn = ResolveDnsStringToAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(terminator, outInt, addressString, outInt2, value, value2);
}
/// @brief Dynamic wrapper for `DnsTraceServerConfig` (ord=233 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsTraceServerConfig = void(CBNT_WINAPI*)(void** outPointer, std::int32_t value, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnDnsTraceServerConfig, LoadError> ResolveDnsTraceServerConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsTraceServerConfig>(s_cache, ModuleName, "DnsTraceServerConfig");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsTraceServerConfig(void** outPointer, std::int32_t value, std::int32_t value2) noexcept
{
    const auto fn = ResolveDnsTraceServerConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outPointer, value, value2);
    return {};
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=234 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDnsUnicodeToUtf8 = std::int32_t(__fastcall*)(const wchar_t* source, std::int32_t sourceCharacters, char* destination, std::int32_t capacityBytes);
[[nodiscard]] inline std::expected<TFnDnsUnicodeToUtf8, LoadError> ResolveDnsUnicodeToUtf8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsUnicodeToUtf8>(s_cache, ModuleName, "DnsUnicodeToUtf8");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsUnicodeToUtf8(const wchar_t* source, std::int32_t sourceCharacters, char* destination, std::int32_t capacityBytes) noexcept
{
    const auto fn = ResolveDnsUnicodeToUtf8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, sourceCharacters, destination, capacityBytes);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=235 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=20B)
using TFnDnsUpdate = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5);
[[nodiscard]] inline std::expected<TFnDnsUpdate, LoadError> ResolveDnsUpdate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsUpdate>(s_cache, ModuleName, "DnsUpdate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsUpdate(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5) noexcept
{
    const auto fn = ResolveDnsUpdate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5);
}
/// @brief Dynamic wrapper for `DnsUpdateCaptivePortalPresence` (ord=236 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDnsUpdateCaptivePortalPresence = void(CBNT_WINAPI*)(std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnDnsUpdateCaptivePortalPresence, LoadError> ResolveDnsUpdateCaptivePortalPresence() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsUpdateCaptivePortalPresence>(s_cache, ModuleName, "DnsUpdateCaptivePortalPresence");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDnsUpdateCaptivePortalPresence(std::uint32_t flags) noexcept
{
    const auto fn = ResolveDnsUpdateCaptivePortalPresence();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags);
    return {};
}
/// @brief Dynamic wrapper for `DnsUpdateMachinePresence` (ord=237 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnDnsUpdateMachinePresence = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDnsUpdateMachinePresence, LoadError> ResolveDnsUpdateMachinePresence() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsUpdateMachinePresence>(s_cache, ModuleName, "DnsUpdateMachinePresence");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsUpdateMachinePresence() noexcept
{
    const auto fn = ResolveDnsUpdateMachinePresence();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `DnsUpdateTest_A` (ord=238 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnDnsUpdateTest_A = std::uint32_t(CBNT_WINAPI*)(HANDLE handle, const char* multiByteStr, std::int32_t value, std::uint32_t* pExtra);
[[nodiscard]] inline std::expected<TFnDnsUpdateTest_A, LoadError> ResolveDnsUpdateTest_A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsUpdateTest_A>(s_cache, ModuleName, "DnsUpdateTest_A");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsUpdateTest_A(HANDLE handle, const char* multiByteStr, std::int32_t value, std::uint32_t* pExtra) noexcept
{
    const auto fn = ResolveDnsUpdateTest_A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, multiByteStr, value, pExtra);
}
/// @brief Dynamic wrapper for `DnsUpdateTest_UTF8` (ord=239 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnDnsUpdateTest_UTF8 = std::uint32_t(CBNT_WINAPI*)(HANDLE handle, const char* multiByteStr, std::int32_t value, std::uint32_t* pExtra);
[[nodiscard]] inline std::expected<TFnDnsUpdateTest_UTF8, LoadError> ResolveDnsUpdateTest_UTF8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsUpdateTest_UTF8>(s_cache, ModuleName, "DnsUpdateTest_UTF8");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsUpdateTest_UTF8(HANDLE handle, const char* multiByteStr, std::int32_t value, std::uint32_t* pExtra) noexcept
{
    const auto fn = ResolveDnsUpdateTest_UTF8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, multiByteStr, value, pExtra);
}
/// @brief Dynamic wrapper for `DnsUpdateTest_W` (ord=240 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnDnsUpdateTest_W = std::uint32_t(CBNT_WINAPI*)(HANDLE handle, const wchar_t* wideText, std::int32_t value, std::uint32_t* pExtra);
[[nodiscard]] inline std::expected<TFnDnsUpdateTest_W, LoadError> ResolveDnsUpdateTest_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsUpdateTest_W>(s_cache, ModuleName, "DnsUpdateTest_W");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsUpdateTest_W(HANDLE handle, const wchar_t* wideText, std::int32_t value, std::uint32_t* pExtra) noexcept
{
    const auto fn = ResolveDnsUpdateTest_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, wideText, value, pExtra);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=241 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDnsUtf8ToUnicode = std::int32_t(__fastcall*)(const char* source, std::int32_t sourceBytes, wchar_t* destination, std::int32_t capacityCharacters);
[[nodiscard]] inline std::expected<TFnDnsUtf8ToUnicode, LoadError> ResolveDnsUtf8ToUnicode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsUtf8ToUnicode>(s_cache, ModuleName, "DnsUtf8ToUnicode");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsUtf8ToUnicode(const char* source, std::int32_t sourceBytes, wchar_t* destination, std::int32_t capacityCharacters) noexcept
{
    const auto fn = ResolveDnsUtf8ToUnicode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, sourceBytes, destination, capacityCharacters);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=242 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDnsValidateNameOrIp_TempW = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDnsValidateNameOrIp_TempW, LoadError> ResolveDnsValidateNameOrIp_TempW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsValidateNameOrIp_TempW>(s_cache, ModuleName, "DnsValidateNameOrIp_TempW");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsValidateNameOrIp_TempW(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDnsValidateNameOrIp_TempW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2);
}
/// @brief Dynamic wrapper for `DnsValidateName_A` (ord=243 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsValidateName_A = std::int32_t(CBNT_WINAPI*)(const char* pszName, std::uint32_t format);
[[nodiscard]] inline std::expected<TFnDnsValidateName_A, LoadError> ResolveDnsValidateName_A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsValidateName_A>(s_cache, ModuleName, "DnsValidateName_A");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsValidateName_A(const char* pszName, std::uint32_t format) noexcept
{
    const auto fn = ResolveDnsValidateName_A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszName, format);
}
/// @brief Dynamic wrapper for `DnsValidateName_UTF8` (ord=244 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsValidateName_UTF8 = std::int32_t(CBNT_WINAPI*)(const char* pszName, std::uint32_t format);
[[nodiscard]] inline std::expected<TFnDnsValidateName_UTF8, LoadError> ResolveDnsValidateName_UTF8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsValidateName_UTF8>(s_cache, ModuleName, "DnsValidateName_UTF8");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsValidateName_UTF8(const char* pszName, std::uint32_t format) noexcept
{
    const auto fn = ResolveDnsValidateName_UTF8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszName, format);
}
/// @brief Dynamic wrapper for `DnsValidateName_W` (ord=245 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsValidateName_W = std::int32_t(CBNT_WINAPI*)(const wchar_t* pszName, std::uint32_t format);
[[nodiscard]] inline std::expected<TFnDnsValidateName_W, LoadError> ResolveDnsValidateName_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsValidateName_W>(s_cache, ModuleName, "DnsValidateName_W");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsValidateName_W(const wchar_t* pszName, std::uint32_t format) noexcept
{
    const auto fn = ResolveDnsValidateName_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pszName, format);
}
/// @brief Dynamic wrapper for `DnsValidateServerArray_A` (ord=246 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsValidateServerArray_A = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const wchar_t* wideCharStr, std::int32_t value);
[[nodiscard]] inline std::expected<TFnDnsValidateServerArray_A, LoadError> ResolveDnsValidateServerArray_A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsValidateServerArray_A>(s_cache, ModuleName, "DnsValidateServerArray_A");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsValidateServerArray_A(std::uintptr_t contextValue, const wchar_t* wideCharStr, std::int32_t value) noexcept
{
    const auto fn = ResolveDnsValidateServerArray_A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, wideCharStr, value);
}
/// @brief Dynamic wrapper for `DnsValidateServerArray_W` (ord=247 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsValidateServerArray_W = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const wchar_t* addressString, std::int32_t value);
[[nodiscard]] inline std::expected<TFnDnsValidateServerArray_W, LoadError> ResolveDnsValidateServerArray_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsValidateServerArray_W>(s_cache, ModuleName, "DnsValidateServerArray_W");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsValidateServerArray_W(std::uintptr_t contextValue, const wchar_t* addressString, std::int32_t value) noexcept
{
    const auto fn = ResolveDnsValidateServerArray_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, addressString, value);
}
/// @brief Dynamic wrapper for `DnsValidateServerStatus` (ord=248 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsValidateServerStatus = std::int32_t(CBNT_WINAPI*)(void* server, const wchar_t* queryName, std::uint32_t* serverStatus);
[[nodiscard]] inline std::expected<TFnDnsValidateServerStatus, LoadError> ResolveDnsValidateServerStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsValidateServerStatus>(s_cache, ModuleName, "DnsValidateServerStatus");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsValidateServerStatus(void* server, const wchar_t* queryName, std::uint32_t* serverStatus) noexcept
{
    const auto fn = ResolveDnsValidateServerStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(server, queryName, serverStatus);
}
/// @brief Dynamic wrapper for `DnsValidateServer_A` (ord=249 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsValidateServer_A = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const wchar_t* wideCharStr, std::int32_t value);
[[nodiscard]] inline std::expected<TFnDnsValidateServer_A, LoadError> ResolveDnsValidateServer_A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsValidateServer_A>(s_cache, ModuleName, "DnsValidateServer_A");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsValidateServer_A(std::uintptr_t contextValue, const wchar_t* wideCharStr, std::int32_t value) noexcept
{
    const auto fn = ResolveDnsValidateServer_A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, wideCharStr, value);
}
/// @brief Dynamic wrapper for `DnsValidateServer_W` (ord=250 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsValidateServer_W = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const wchar_t* addressString, std::int32_t value);
[[nodiscard]] inline std::expected<TFnDnsValidateServer_W, LoadError> ResolveDnsValidateServer_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsValidateServer_W>(s_cache, ModuleName, "DnsValidateServer_W");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsValidateServer_W(std::uintptr_t contextValue, const wchar_t* addressString, std::int32_t value) noexcept
{
    const auto fn = ResolveDnsValidateServer_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, addressString, value);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=251 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDnsValidateUtf8Byte = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDnsValidateUtf8Byte, LoadError> ResolveDnsValidateUtf8Byte() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsValidateUtf8Byte>(s_cache, ModuleName, "DnsValidateUtf8Byte");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsValidateUtf8Byte(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDnsValidateUtf8Byte();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2);
}
/// @brief Dynamic wrapper for `DnsWriteQuestionToBuffer_UTF8` (ord=252 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnDnsWriteQuestionToBuffer_UTF8 = std::int32_t(CBNT_WINAPI*)(void* pDnsBuffer, std::uint32_t* pdwBufferSize, const char* pszName, std::uint16_t wType, std::uint16_t xid, std::int32_t fRecursionDesired);
[[nodiscard]] inline std::expected<TFnDnsWriteQuestionToBuffer_UTF8, LoadError> ResolveDnsWriteQuestionToBuffer_UTF8() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsWriteQuestionToBuffer_UTF8>(s_cache, ModuleName, "DnsWriteQuestionToBuffer_UTF8");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsWriteQuestionToBuffer_UTF8(void* pDnsBuffer, std::uint32_t* pdwBufferSize, const char* pszName, std::uint16_t wType, std::uint16_t xid, std::int32_t fRecursionDesired) noexcept
{
    const auto fn = ResolveDnsWriteQuestionToBuffer_UTF8();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDnsBuffer, pdwBufferSize, pszName, wType, xid, fRecursionDesired);
}
/// @brief Dynamic wrapper for `DnsWriteQuestionToBuffer_W` (ord=253 | minBuild=26100 | abi=sdk_oracle_verified | syswow64Ret=24B).
using TFnDnsWriteQuestionToBuffer_W = std::int32_t(CBNT_WINAPI*)(void* pDnsBuffer, std::uint32_t* pdwBufferSize, const wchar_t* pszName, std::uint16_t wType, std::uint16_t xid, std::int32_t fRecursionDesired);
[[nodiscard]] inline std::expected<TFnDnsWriteQuestionToBuffer_W, LoadError> ResolveDnsWriteQuestionToBuffer_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsWriteQuestionToBuffer_W>(s_cache, ModuleName, "DnsWriteQuestionToBuffer_W");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsWriteQuestionToBuffer_W(void* pDnsBuffer, std::uint32_t* pdwBufferSize, const wchar_t* pszName, std::uint16_t wType, std::uint16_t xid, std::int32_t fRecursionDesired) noexcept
{
    const auto fn = ResolveDnsWriteQuestionToBuffer_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pDnsBuffer, pdwBufferSize, pszName, wType, xid, fRecursionDesired);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=254 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDnsWriteReverseNameStringForIpAddress = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDnsWriteReverseNameStringForIpAddress, LoadError> ResolveDnsWriteReverseNameStringForIpAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsWriteReverseNameStringForIpAddress>(s_cache, ModuleName, "DnsWriteReverseNameStringForIpAddress");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDnsWriteReverseNameStringForIpAddress(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDnsWriteReverseNameStringForIpAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2);
}
/// @brief Dynamic wrapper for `DnsWriteReverseNameStringForIpAddressW` (ord=255 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnDnsWriteReverseNameStringForIpAddressW = wchar_t*(CBNT_WINAPI*)(wchar_t* dstBuf, std::uint32_t flags);
[[nodiscard]] inline std::expected<TFnDnsWriteReverseNameStringForIpAddressW, LoadError> ResolveDnsWriteReverseNameStringForIpAddressW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsWriteReverseNameStringForIpAddressW>(s_cache, ModuleName, "DnsWriteReverseNameStringForIpAddressW");
}
[[nodiscard]] inline std::expected<wchar_t*, LoadError> InvokeDnsWriteReverseNameStringForIpAddressW(wchar_t* dstBuf, std::uint32_t flags) noexcept
{
    const auto fn = ResolveDnsWriteReverseNameStringForIpAddressW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dstBuf, flags);
}
/// @brief Zero-Trust DNS helper sibling of DnsGetZtRules with 8B flags (24B stdcall). (ord=256 | minBuild=26100 | abi=manual_oracle_verified | syswow64Ret=24B)
using TFnDnsZtHelperGetSettings = std::uint32_t(CBNT_WINAPI*)(std::uint32_t version, std::uint64_t flags, std::uint32_t settingType, void* buffer, void* outSettings);
[[nodiscard]] inline std::expected<TFnDnsZtHelperGetSettings, LoadError> ResolveDnsZtHelperGetSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsZtHelperGetSettings>(s_cache, ModuleName, "DnsZtHelperGetSettings");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsZtHelperGetSettings(std::uint32_t version, std::uint64_t flags, std::uint32_t settingType, void* buffer, void* outSettings) noexcept
{
    const auto fn = ResolveDnsZtHelperGetSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(version, flags, settingType, buffer, outSettings);
}
/// @brief Dynamic wrapper for `DnsZtHelperProcessClientCerts` (ord=257 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B).
using TFnDnsZtHelperProcessClientCerts = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t flags, std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnDnsZtHelperProcessClientCerts, LoadError> ResolveDnsZtHelperProcessClientCerts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsZtHelperProcessClientCerts>(s_cache, ModuleName, "DnsZtHelperProcessClientCerts");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsZtHelperProcessClientCerts(std::uint32_t flags, std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveDnsZtHelperProcessClientCerts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, contextValue);
}
/// @brief Exact x86 ABI verified via OneCore.Lib:_DnsZtHelperPromoteConfig@8. Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=258 | minBuild=26340 | abi=decomp_oracle_verified)
using TFnDnsZtHelperPromoteConfig = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnDnsZtHelperPromoteConfig, LoadError> ResolveDnsZtHelperPromoteConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsZtHelperPromoteConfig>(s_cache, ModuleName, "DnsZtHelperPromoteConfig");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDnsZtHelperPromoteConfig(std::uintptr_t contextValue, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveDnsZtHelperPromoteConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, outValue);
}
/// @brief Dynamic wrapper for `DnsZtNotifyDnscache` (ord=259 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDnsZtNotifyDnscache = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t contextValue, const wchar_t* wideText, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnDnsZtNotifyDnscache, LoadError> ResolveDnsZtNotifyDnscache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDnsZtNotifyDnscache>(s_cache, ModuleName, "DnsZtNotifyDnscache");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDnsZtNotifyDnscache(std::uintptr_t contextValue, const wchar_t* wideText, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveDnsZtNotifyDnscache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue, wideText, contextValue2);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=260 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDns_AddRecordsToMessage = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDns_AddRecordsToMessage, LoadError> ResolveDns_AddRecordsToMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_AddRecordsToMessage>(s_cache, ModuleName, "Dns_AddRecordsToMessage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_AddRecordsToMessage(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDns_AddRecordsToMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=261 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDns_AllocateMsgBuf = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDns_AllocateMsgBuf, LoadError> ResolveDns_AllocateMsgBuf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_AllocateMsgBuf>(s_cache, ModuleName, "Dns_AllocateMsgBuf");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_AllocateMsgBuf(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDns_AllocateMsgBuf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Dynamic wrapper for `Dns_BuildPacket` (ord=262 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnDns_BuildPacket = std::uintptr_t(CBNT_WINAPI*)(const wchar_t* src, std::int32_t value, char* pszName, std::uint16_t hostshort, void* mem, std::uint32_t flags, std::uint32_t flags2);
[[nodiscard]] inline std::expected<TFnDns_BuildPacket, LoadError> ResolveDns_BuildPacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_BuildPacket>(s_cache, ModuleName, "Dns_BuildPacket");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDns_BuildPacket(const wchar_t* src, std::int32_t value, char* pszName, std::uint16_t hostshort, void* mem, std::uint32_t flags, std::uint32_t flags2) noexcept
{
    const auto fn = ResolveDns_BuildPacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(src, value, pszName, hostshort, mem, flags, flags2);
}
/// @brief Dynamic wrapper for `Dns_CacheServiceCleanup` (ord=263 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnDns_CacheServiceCleanup = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDns_CacheServiceCleanup, LoadError> ResolveDns_CacheServiceCleanup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_CacheServiceCleanup>(s_cache, ModuleName, "Dns_CacheServiceCleanup");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDns_CacheServiceCleanup() noexcept
{
    const auto fn = ResolveDns_CacheServiceCleanup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `Dns_CacheServiceInit` (ord=264 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnDns_CacheServiceInit = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDns_CacheServiceInit, LoadError> ResolveDns_CacheServiceInit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_CacheServiceInit>(s_cache, ModuleName, "Dns_CacheServiceInit");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDns_CacheServiceInit() noexcept
{
    const auto fn = ResolveDns_CacheServiceInit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `Dns_CacheServiceInitEx` (ord=265 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnDns_CacheServiceInitEx = std::uint32_t(CBNT_WINAPI*)(std::int32_t value, void* ptrTypeRecord, std::size_t size);
[[nodiscard]] inline std::expected<TFnDns_CacheServiceInitEx, LoadError> ResolveDns_CacheServiceInitEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_CacheServiceInitEx>(s_cache, ModuleName, "Dns_CacheServiceInitEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDns_CacheServiceInitEx(std::int32_t value, void* ptrTypeRecord, std::size_t size) noexcept
{
    const auto fn = ResolveDns_CacheServiceInitEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, ptrTypeRecord, size);
}
/// @brief Dynamic wrapper for `Dns_CacheServiceStopIssued` (ord=266 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnDns_CacheServiceStopIssued = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDns_CacheServiceStopIssued, LoadError> ResolveDns_CacheServiceStopIssued() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_CacheServiceStopIssued>(s_cache, ModuleName, "Dns_CacheServiceStopIssued");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDns_CacheServiceStopIssued() noexcept
{
    const auto fn = ResolveDns_CacheServiceStopIssued();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `Dns_CleanupWinsock` (ord=267 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnDns_CleanupWinsock = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDns_CleanupWinsock, LoadError> ResolveDns_CleanupWinsock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_CleanupWinsock>(s_cache, ModuleName, "Dns_CleanupWinsock");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDns_CleanupWinsock() noexcept
{
    const auto fn = ResolveDns_CleanupWinsock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=268 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDns_CloseConnection = void(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDns_CloseConnection, LoadError> ResolveDns_CloseConnection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_CloseConnection>(s_cache, ModuleName, "Dns_CloseConnection");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDns_CloseConnection(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDns_CloseConnection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1);
    return {};
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=269 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDns_CloseSocket = void(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDns_CloseSocket, LoadError> ResolveDns_CloseSocket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_CloseSocket>(s_cache, ModuleName, "Dns_CloseSocket");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDns_CloseSocket(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDns_CloseSocket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1);
    return {};
}
/// @brief Build 26340 ignores the legacy input slots and returns INVALID_SOCKET. (ord=270 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=20B)
using TFnDns_CreateMulticastSocket = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5);
[[nodiscard]] inline std::expected<TFnDns_CreateMulticastSocket, LoadError> ResolveDns_CreateMulticastSocket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_CreateMulticastSocket>(s_cache, ModuleName, "Dns_CreateMulticastSocket");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDns_CreateMulticastSocket(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5) noexcept
{
    const auto fn = ResolveDns_CreateMulticastSocket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5);
}
/// @brief Build 26340 ignores the legacy input slots and returns INVALID_SOCKET. (ord=271 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDns_CreateSocket = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDns_CreateSocket, LoadError> ResolveDns_CreateSocket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_CreateSocket>(s_cache, ModuleName, "Dns_CreateSocket");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDns_CreateSocket(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDns_CreateSocket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Build 26340 ignores the legacy input slots and returns INVALID_SOCKET. (ord=272 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=20B)
using TFnDns_CreateSocketEx = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5);
[[nodiscard]] inline std::expected<TFnDns_CreateSocketEx, LoadError> ResolveDns_CreateSocketEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_CreateSocketEx>(s_cache, ModuleName, "Dns_CreateSocketEx");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDns_CreateSocketEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5) noexcept
{
    const auto fn = ResolveDns_CreateSocketEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=273 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDns_ExtractRecordsFromMessage = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDns_ExtractRecordsFromMessage, LoadError> ResolveDns_ExtractRecordsFromMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_ExtractRecordsFromMessage>(s_cache, ModuleName, "Dns_ExtractRecordsFromMessage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_ExtractRecordsFromMessage(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDns_ExtractRecordsFromMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=274 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=16B)
using TFnDns_FindAuthoritativeZoneLib = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnDns_FindAuthoritativeZoneLib, LoadError> ResolveDns_FindAuthoritativeZoneLib() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_FindAuthoritativeZoneLib>(s_cache, ModuleName, "Dns_FindAuthoritativeZoneLib");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_FindAuthoritativeZoneLib(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveDns_FindAuthoritativeZoneLib();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Dynamic wrapper for `Dns_FreeMsgBuf` (ord=275 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDns_FreeMsgBuf = void(CBNT_WINAPI*)(char* mem);
[[nodiscard]] inline std::expected<TFnDns_FreeMsgBuf, LoadError> ResolveDns_FreeMsgBuf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_FreeMsgBuf>(s_cache, ModuleName, "Dns_FreeMsgBuf");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDns_FreeMsgBuf(char* mem) noexcept
{
    const auto fn = ResolveDns_FreeMsgBuf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mem);
    return {};
}
/// @brief Build 26340 ignores the legacy input slots and returns a zero 16-bit value. (ord=276 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDns_GetRandomXid = std::uint16_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDns_GetRandomXid, LoadError> ResolveDns_GetRandomXid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_GetRandomXid>(s_cache, ModuleName, "Dns_GetRandomXid");
}
[[nodiscard]] inline std::expected<std::uint16_t, LoadError> InvokeDns_GetRandomXid(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDns_GetRandomXid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=277 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDns_InitializeMsgBuf = void(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDns_InitializeMsgBuf, LoadError> ResolveDns_InitializeMsgBuf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_InitializeMsgBuf>(s_cache, ModuleName, "Dns_InitializeMsgBuf");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDns_InitializeMsgBuf(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDns_InitializeMsgBuf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1);
    return {};
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=278 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDns_InitializeMsgRemoteSockaddr = void(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDns_InitializeMsgRemoteSockaddr, LoadError> ResolveDns_InitializeMsgRemoteSockaddr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_InitializeMsgRemoteSockaddr>(s_cache, ModuleName, "Dns_InitializeMsgRemoteSockaddr");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDns_InitializeMsgRemoteSockaddr(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDns_InitializeMsgRemoteSockaddr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1, unused2);
    return {};
}
/// @brief Dynamic wrapper for `Dns_InitializeWinsock` (ord=279 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnDns_InitializeWinsock = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnDns_InitializeWinsock, LoadError> ResolveDns_InitializeWinsock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_InitializeWinsock>(s_cache, ModuleName, "Dns_InitializeWinsock");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeDns_InitializeWinsock() noexcept
{
    const auto fn = ResolveDns_InitializeWinsock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=280 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDns_OpenTcpConnectionAndSend = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDns_OpenTcpConnectionAndSend, LoadError> ResolveDns_OpenTcpConnectionAndSend() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_OpenTcpConnectionAndSend>(s_cache, ModuleName, "Dns_OpenTcpConnectionAndSend");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_OpenTcpConnectionAndSend(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDns_OpenTcpConnectionAndSend();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Dynamic wrapper for `Dns_ParseMessage` (ord=281 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnDns_ParseMessage = std::uint32_t(CBNT_WINAPI*)(std::int64_t* dst, std::uintptr_t mem, std::int32_t value, std::uint32_t flags, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnDns_ParseMessage, LoadError> ResolveDns_ParseMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_ParseMessage>(s_cache, ModuleName, "Dns_ParseMessage");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDns_ParseMessage(std::int64_t* dst, std::uintptr_t mem, std::int32_t value, std::uint32_t flags, std::int32_t value2) noexcept
{
    const auto fn = ResolveDns_ParseMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dst, mem, value, flags, value2);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=282 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDns_ParsePacketRecord = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDns_ParsePacketRecord, LoadError> ResolveDns_ParsePacketRecord() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_ParsePacketRecord>(s_cache, ModuleName, "Dns_ParsePacketRecord");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_ParsePacketRecord(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDns_ParsePacketRecord();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=283 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDns_PingAdapterServers = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDns_PingAdapterServers, LoadError> ResolveDns_PingAdapterServers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_PingAdapterServers>(s_cache, ModuleName, "Dns_PingAdapterServers");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_PingAdapterServers(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDns_PingAdapterServers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=284 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=20B)
using TFnDns_ReadPacketName = std::uint8_t*(__fastcall*)(char* nameBuffer, std::uint16_t* nameLength, std::uint16_t* countName, std::uint16_t* countOffset, const std::uint8_t* packetName, const std::uint8_t* messageHead, const std::uint8_t* messageEnd);
[[nodiscard]] inline std::expected<TFnDns_ReadPacketName, LoadError> ResolveDns_ReadPacketName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_ReadPacketName>(s_cache, ModuleName, "Dns_ReadPacketName");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeDns_ReadPacketName(char* nameBuffer, std::uint16_t* nameLength, std::uint16_t* countName, std::uint16_t* countOffset, const std::uint8_t* packetName, const std::uint8_t* messageHead, const std::uint8_t* messageEnd) noexcept
{
    const auto fn = ResolveDns_ReadPacketName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nameBuffer, nameLength, countName, countOffset, packetName, messageHead, messageEnd);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=285 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=20B)
using TFnDns_ReadPacketNameAllocate = std::uint8_t*(__fastcall*)(char** outName, std::uint16_t* nameLength, std::uint16_t* countName, std::uint16_t* countOffset, const std::uint8_t* packetName, const std::uint8_t* messageHead, const std::uint8_t* messageEnd);
[[nodiscard]] inline std::expected<TFnDns_ReadPacketNameAllocate, LoadError> ResolveDns_ReadPacketNameAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_ReadPacketNameAllocate>(s_cache, ModuleName, "Dns_ReadPacketNameAllocate");
}
[[nodiscard]] inline std::expected<std::uint8_t*, LoadError> InvokeDns_ReadPacketNameAllocate(char** outName, std::uint16_t* nameLength, std::uint16_t* countName, std::uint16_t* countOffset, const std::uint8_t* packetName, const std::uint8_t* messageHead, const std::uint8_t* messageEnd) noexcept
{
    const auto fn = ResolveDns_ReadPacketNameAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outName, nameLength, countName, countOffset, packetName, messageHead, messageEnd);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=286 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDns_ReadRecordStructureFromPacket = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDns_ReadRecordStructureFromPacket, LoadError> ResolveDns_ReadRecordStructureFromPacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_ReadRecordStructureFromPacket>(s_cache, ModuleName, "Dns_ReadRecordStructureFromPacket");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_ReadRecordStructureFromPacket(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDns_ReadRecordStructureFromPacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Dynamic wrapper for `Dns_RecvTcp` (ord=287 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnDns_RecvTcp = std::uint32_t(CBNT_WINAPI*)(void* mem);
[[nodiscard]] inline std::expected<TFnDns_RecvTcp, LoadError> ResolveDns_RecvTcp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_RecvTcp>(s_cache, ModuleName, "Dns_RecvTcp");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeDns_RecvTcp(void* mem) noexcept
{
    const auto fn = ResolveDns_RecvTcp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mem);
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=288 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnDns_ResetNetworkInfo = void(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnDns_ResetNetworkInfo, LoadError> ResolveDns_ResetNetworkInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_ResetNetworkInfo>(s_cache, ModuleName, "Dns_ResetNetworkInfo");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDns_ResetNetworkInfo(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveDns_ResetNetworkInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1);
    return {};
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=289 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=20B)
using TFnDns_SendAndRecvUdp = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5);
[[nodiscard]] inline std::expected<TFnDns_SendAndRecvUdp, LoadError> ResolveDns_SendAndRecvUdp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_SendAndRecvUdp>(s_cache, ModuleName, "Dns_SendAndRecvUdp");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_SendAndRecvUdp(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5) noexcept
{
    const auto fn = ResolveDns_SendAndRecvUdp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=290 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDns_SendEx = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDns_SendEx, LoadError> ResolveDns_SendEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_SendEx>(s_cache, ModuleName, "Dns_SendEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_SendEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDns_SendEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=291 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDns_SetRecordDatalength = void(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDns_SetRecordDatalength, LoadError> ResolveDns_SetRecordDatalength() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_SetRecordDatalength>(s_cache, ModuleName, "Dns_SetRecordDatalength");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDns_SetRecordDatalength(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDns_SetRecordDatalength();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1, unused2);
    return {};
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=292 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDns_SetRecordsScopeId = void(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDns_SetRecordsScopeId, LoadError> ResolveDns_SetRecordsScopeId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_SetRecordsScopeId>(s_cache, ModuleName, "Dns_SetRecordsScopeId");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDns_SetRecordsScopeId(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDns_SetRecordsScopeId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1, unused2, unused3);
    return {};
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=293 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDns_SetRecordsSection = void(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDns_SetRecordsSection, LoadError> ResolveDns_SetRecordsSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_SetRecordsSection>(s_cache, ModuleName, "Dns_SetRecordsSection");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDns_SetRecordsSection(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDns_SetRecordsSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1, unused2);
    return {};
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=294 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnDns_SetRecordsTtl = void(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDns_SetRecordsTtl, LoadError> ResolveDns_SetRecordsTtl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_SetRecordsTtl>(s_cache, ModuleName, "Dns_SetRecordsTtl");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeDns_SetRecordsTtl(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDns_SetRecordsTtl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1, unused2);
    return {};
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=295 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=0B)
using TFnDns_SkipPacketName = std::int32_t(__fastcall*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnDns_SkipPacketName, LoadError> ResolveDns_SkipPacketName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_SkipPacketName>(s_cache, ModuleName, "Dns_SkipPacketName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_SkipPacketName(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveDns_SkipPacketName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=296 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnDns_SkipToRecord = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnDns_SkipToRecord, LoadError> ResolveDns_SkipToRecord() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_SkipToRecord>(s_cache, ModuleName, "Dns_SkipToRecord");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_SkipToRecord(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveDns_SkipToRecord();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=297 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=20B)
using TFnDns_UpdateLib = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5);
[[nodiscard]] inline std::expected<TFnDns_UpdateLib, LoadError> ResolveDns_UpdateLib() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_UpdateLib>(s_cache, ModuleName, "Dns_UpdateLib");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_UpdateLib(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5) noexcept
{
    const auto fn = ResolveDns_UpdateLib();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=298 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=28B)
using TFnDns_UpdateLibEx = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7);
[[nodiscard]] inline std::expected<TFnDns_UpdateLibEx, LoadError> ResolveDns_UpdateLibEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_UpdateLibEx>(s_cache, ModuleName, "Dns_UpdateLibEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_UpdateLibEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7) noexcept
{
    const auto fn = ResolveDns_UpdateLibEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5, unused6, unused7);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=299 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=16B)
using TFnDns_WriteDottedNameToPacket = std::int32_t(__fastcall*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6);
[[nodiscard]] inline std::expected<TFnDns_WriteDottedNameToPacket, LoadError> ResolveDns_WriteDottedNameToPacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_WriteDottedNameToPacket>(s_cache, ModuleName, "Dns_WriteDottedNameToPacket");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_WriteDottedNameToPacket(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6) noexcept
{
    const auto fn = ResolveDns_WriteDottedNameToPacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5, unused6);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=300 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=16B)
using TFnDns_WriteQuestionToMessage = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnDns_WriteQuestionToMessage, LoadError> ResolveDns_WriteQuestionToMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_WriteQuestionToMessage>(s_cache, ModuleName, "Dns_WriteQuestionToMessage");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_WriteQuestionToMessage(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveDns_WriteQuestionToMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=301 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=20B)
using TFnDns_WriteRecordStructureToPacketEx = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5);
[[nodiscard]] inline std::expected<TFnDns_WriteRecordStructureToPacketEx, LoadError> ResolveDns_WriteRecordStructureToPacketEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnDns_WriteRecordStructureToPacketEx>(s_cache, ModuleName, "Dns_WriteRecordStructureToPacketEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeDns_WriteRecordStructureToPacketEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5) noexcept
{
    const auto fn = ResolveDns_WriteRecordStructureToPacketEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5);
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=302 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnExtraInfo_Init = void(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnExtraInfo_Init, LoadError> ResolveExtraInfo_Init() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnExtraInfo_Init>(s_cache, ModuleName, "ExtraInfo_Init");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeExtraInfo_Init(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveExtraInfo_Init();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1, unused2);
    return {};
}
/// @brief Dynamic wrapper for `Faz_AreServerListsInSameNameSpace` (ord=303 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnFaz_AreServerListsInSameNameSpace = std::int32_t(CBNT_WINAPI*)(wchar_t* string2, void* serverListUnknownFormat, void* context);
[[nodiscard]] inline std::expected<TFnFaz_AreServerListsInSameNameSpace, LoadError> ResolveFaz_AreServerListsInSameNameSpace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFaz_AreServerListsInSameNameSpace>(s_cache, ModuleName, "Faz_AreServerListsInSameNameSpace");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeFaz_AreServerListsInSameNameSpace(wchar_t* string2, void* serverListUnknownFormat, void* context) noexcept
{
    const auto fn = ResolveFaz_AreServerListsInSameNameSpace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string2, serverListUnknownFormat, context);
}
/// @brief Dynamic wrapper for `FlushDnsPolicyUnreachableStatus` (ord=304 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnFlushDnsPolicyUnreachableStatus = void(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnFlushDnsPolicyUnreachableStatus, LoadError> ResolveFlushDnsPolicyUnreachableStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnFlushDnsPolicyUnreachableStatus>(s_cache, ModuleName, "FlushDnsPolicyUnreachableStatus");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeFlushDnsPolicyUnreachableStatus() noexcept
{
    const auto fn = ResolveFlushDnsPolicyUnreachableStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}
/// @brief Dynamic wrapper for `GetCurrentTimeInSeconds` (ord=305 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnGetCurrentTimeInSeconds = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnGetCurrentTimeInSeconds, LoadError> ResolveGetCurrentTimeInSeconds() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnGetCurrentTimeInSeconds>(s_cache, ModuleName, "GetCurrentTimeInSeconds");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeGetCurrentTimeInSeconds() noexcept
{
    const auto fn = ResolveGetCurrentTimeInSeconds();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=306 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnHostsFile_Close = void(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnHostsFile_Close, LoadError> ResolveHostsFile_Close() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHostsFile_Close>(s_cache, ModuleName, "HostsFile_Close");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeHostsFile_Close(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveHostsFile_Close();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1);
    return {};
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=307 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnHostsFile_Open = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnHostsFile_Open, LoadError> ResolveHostsFile_Open() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHostsFile_Open>(s_cache, ModuleName, "HostsFile_Open");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeHostsFile_Open(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveHostsFile_Open();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=308 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnHostsFile_ReadLine = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnHostsFile_ReadLine, LoadError> ResolveHostsFile_ReadLine() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnHostsFile_ReadLine>(s_cache, ModuleName, "HostsFile_ReadLine");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeHostsFile_ReadLine(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveHostsFile_ReadLine();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=309 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnIpHelp_IsAddrOnLink = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnIpHelp_IsAddrOnLink, LoadError> ResolveIpHelp_IsAddrOnLink() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnIpHelp_IsAddrOnLink>(s_cache, ModuleName, "IpHelp_IsAddrOnLink");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeIpHelp_IsAddrOnLink(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveIpHelp_IsAddrOnLink();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=310 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnLocal_GetRecordsForLocalName = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnLocal_GetRecordsForLocalName, LoadError> ResolveLocal_GetRecordsForLocalName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLocal_GetRecordsForLocalName>(s_cache, ModuleName, "Local_GetRecordsForLocalName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeLocal_GetRecordsForLocalName(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveLocal_GetRecordsForLocalName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2);
}
/// @brief Dynamic wrapper for `Local_GetRecordsForLocalNameEx` (ord=311 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnLocal_GetRecordsForLocalNameEx = std::uintptr_t(CBNT_WINAPI*)(std::int32_t* mem, wchar_t string2, const wchar_t* wideText, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnLocal_GetRecordsForLocalNameEx, LoadError> ResolveLocal_GetRecordsForLocalNameEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnLocal_GetRecordsForLocalNameEx>(s_cache, ModuleName, "Local_GetRecordsForLocalNameEx");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeLocal_GetRecordsForLocalNameEx(std::int32_t* mem, wchar_t string2, const wchar_t* wideText, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveLocal_GetRecordsForLocalNameEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mem, string2, wideText, contextValue, value);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=312 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnNetInfo_Build = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnNetInfo_Build, LoadError> ResolveNetInfo_Build() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_Build>(s_cache, ModuleName, "NetInfo_Build");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNetInfo_Build(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveNetInfo_Build();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2);
}
/// @brief Dynamic wrapper for `NetInfo_BuildEx` (ord=313 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNetInfo_BuildEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, std::uint32_t* outValue, void* context);
[[nodiscard]] inline std::expected<TFnNetInfo_BuildEx, LoadError> ResolveNetInfo_BuildEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_BuildEx>(s_cache, ModuleName, "NetInfo_BuildEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNetInfo_BuildEx(std::uint32_t flags, std::uint32_t* outValue, void* context) noexcept
{
    const auto fn = ResolveNetInfo_BuildEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outValue, context);
}
/// @brief Dynamic wrapper for `NetInfo_Clean` (ord=314 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnNetInfo_Clean = void(CBNT_WINAPI*)(void** outPointer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnNetInfo_Clean, LoadError> ResolveNetInfo_Clean() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_Clean>(s_cache, ModuleName, "NetInfo_Clean");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNetInfo_Clean(void** outPointer, std::int32_t value) noexcept
{
    const auto fn = ResolveNetInfo_Clean();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outPointer, value);
    return {};
}
/// @brief Dynamic wrapper for `NetInfo_Copy` (ord=315 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnNetInfo_Copy = void**(CBNT_WINAPI*)(void** outPointer);
[[nodiscard]] inline std::expected<TFnNetInfo_Copy, LoadError> ResolveNetInfo_Copy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_Copy>(s_cache, ModuleName, "NetInfo_Copy");
}
[[nodiscard]] inline std::expected<void**, LoadError> InvokeNetInfo_Copy(void** outPointer) noexcept
{
    const auto fn = ResolveNetInfo_Copy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer);
}
/// @brief Dynamic wrapper for `NetInfo_CopyNetworkIndex` (ord=316 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnNetInfo_CopyNetworkIndex = void**(CBNT_WINAPI*)(void** outPointer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnNetInfo_CopyNetworkIndex, LoadError> ResolveNetInfo_CopyNetworkIndex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_CopyNetworkIndex>(s_cache, ModuleName, "NetInfo_CopyNetworkIndex");
}
[[nodiscard]] inline std::expected<void**, LoadError> InvokeNetInfo_CopyNetworkIndex(void** outPointer, std::int32_t value) noexcept
{
    const auto fn = ResolveNetInfo_CopyNetworkIndex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer, value);
}
/// @brief Dynamic wrapper for `NetInfo_CreatePerNetworkNetinfo` (ord=317 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnNetInfo_CreatePerNetworkNetinfo = std::uint32_t(CBNT_WINAPI*)(void** outPointer, void* context);
[[nodiscard]] inline std::expected<TFnNetInfo_CreatePerNetworkNetinfo, LoadError> ResolveNetInfo_CreatePerNetworkNetinfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_CreatePerNetworkNetinfo>(s_cache, ModuleName, "NetInfo_CreatePerNetworkNetinfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeNetInfo_CreatePerNetworkNetinfo(void** outPointer, void* context) noexcept
{
    const auto fn = ResolveNetInfo_CreatePerNetworkNetinfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer, context);
}
/// @brief Dynamic wrapper for `NetInfo_Free` (ord=318 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnNetInfo_Free = void(CBNT_WINAPI*)(void* mem);
[[nodiscard]] inline std::expected<TFnNetInfo_Free, LoadError> ResolveNetInfo_Free() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_Free>(s_cache, ModuleName, "NetInfo_Free");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNetInfo_Free(void* mem) noexcept
{
    const auto fn = ResolveNetInfo_Free();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mem);
    return {};
}
/// @brief Dynamic wrapper for `NetInfo_GetAdapterByAddress` (ord=319 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNetInfo_GetAdapterByAddress = std::int32_t(CBNT_WINAPI*)(std::uintptr_t mem, void* buf1, std::int32_t value);
[[nodiscard]] inline std::expected<TFnNetInfo_GetAdapterByAddress, LoadError> ResolveNetInfo_GetAdapterByAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_GetAdapterByAddress>(s_cache, ModuleName, "NetInfo_GetAdapterByAddress");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNetInfo_GetAdapterByAddress(std::uintptr_t mem, void* buf1, std::int32_t value) noexcept
{
    const auto fn = ResolveNetInfo_GetAdapterByAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mem, buf1, value);
}
/// @brief Dynamic wrapper for `NetInfo_GetAdapterByInterfaceIndex` (ord=320 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnNetInfo_GetAdapterByInterfaceIndex = std::int32_t(CBNT_WINAPI*)(void* mem, std::uint32_t pdwBestIfIndex, std::int32_t value);
[[nodiscard]] inline std::expected<TFnNetInfo_GetAdapterByInterfaceIndex, LoadError> ResolveNetInfo_GetAdapterByInterfaceIndex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_GetAdapterByInterfaceIndex>(s_cache, ModuleName, "NetInfo_GetAdapterByInterfaceIndex");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNetInfo_GetAdapterByInterfaceIndex(void* mem, std::uint32_t pdwBestIfIndex, std::int32_t value) noexcept
{
    const auto fn = ResolveNetInfo_GetAdapterByInterfaceIndex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mem, pdwBestIfIndex, value);
}
/// @brief Dynamic wrapper for `NetInfo_GetAdapterByName` (ord=321 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnNetInfo_GetAdapterByName = std::int32_t(CBNT_WINAPI*)(void** mem, const wchar_t* wideText);
[[nodiscard]] inline std::expected<TFnNetInfo_GetAdapterByName, LoadError> ResolveNetInfo_GetAdapterByName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_GetAdapterByName>(s_cache, ModuleName, "NetInfo_GetAdapterByName");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNetInfo_GetAdapterByName(void** mem, const wchar_t* wideText) noexcept
{
    const auto fn = ResolveNetInfo_GetAdapterByName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mem, wideText);
}
/// @brief Dynamic wrapper for `NetInfo_IsAddrConfig` (ord=322 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnNetInfo_IsAddrConfig = std::int32_t(CBNT_WINAPI*)(void** outPointer, std::int16_t shortValue);
[[nodiscard]] inline std::expected<TFnNetInfo_IsAddrConfig, LoadError> ResolveNetInfo_IsAddrConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_IsAddrConfig>(s_cache, ModuleName, "NetInfo_IsAddrConfig");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNetInfo_IsAddrConfig(void** outPointer, std::int16_t shortValue) noexcept
{
    const auto fn = ResolveNetInfo_IsAddrConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outPointer, shortValue);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. (ord=323 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnNetInfo_IsForUpdate = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnNetInfo_IsForUpdate, LoadError> ResolveNetInfo_IsForUpdate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_IsForUpdate>(s_cache, ModuleName, "NetInfo_IsForUpdate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeNetInfo_IsForUpdate(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveNetInfo_IsForUpdate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Dynamic wrapper for `NetInfo_IsTcpipConfigChange` (ord=324 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnNetInfo_IsTcpipConfigChange = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnNetInfo_IsTcpipConfigChange, LoadError> ResolveNetInfo_IsTcpipConfigChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_IsTcpipConfigChange>(s_cache, ModuleName, "NetInfo_IsTcpipConfigChange");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeNetInfo_IsTcpipConfigChange(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveNetInfo_IsTcpipConfigChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `NetInfo_ResetServerPriorities` (ord=325 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnNetInfo_ResetServerPriorities = void(CBNT_WINAPI*)(void** outPointer, std::int32_t value);
[[nodiscard]] inline std::expected<TFnNetInfo_ResetServerPriorities, LoadError> ResolveNetInfo_ResetServerPriorities() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_ResetServerPriorities>(s_cache, ModuleName, "NetInfo_ResetServerPriorities");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeNetInfo_ResetServerPriorities(void** outPointer, std::int32_t value) noexcept
{
    const auto fn = ResolveNetInfo_ResetServerPriorities();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outPointer, value);
    return {};
}
/// @brief Dynamic wrapper for `NetInfo_UpdateDnsInterfaceConfigChange` (ord=326 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=4B).
using TFnNetInfo_UpdateDnsInterfaceConfigChange = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t contextValue);
[[nodiscard]] inline std::expected<TFnNetInfo_UpdateDnsInterfaceConfigChange, LoadError> ResolveNetInfo_UpdateDnsInterfaceConfigChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_UpdateDnsInterfaceConfigChange>(s_cache, ModuleName, "NetInfo_UpdateDnsInterfaceConfigChange");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeNetInfo_UpdateDnsInterfaceConfigChange(std::uintptr_t contextValue) noexcept
{
    const auto fn = ResolveNetInfo_UpdateDnsInterfaceConfigChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextValue);
}
/// @brief Dynamic wrapper for `NetInfo_UpdateNetworkProperties` (ord=327 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=28B).
using TFnNetInfo_UpdateNetworkProperties = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t flags, std::int32_t value, std::int32_t value2, void* context, std::uintptr_t contextValue, std::int64_t* outInt64, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnNetInfo_UpdateNetworkProperties, LoadError> ResolveNetInfo_UpdateNetworkProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_UpdateNetworkProperties>(s_cache, ModuleName, "NetInfo_UpdateNetworkProperties");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeNetInfo_UpdateNetworkProperties(std::uint32_t flags, std::int32_t value, std::int32_t value2, void* context, std::uintptr_t contextValue, std::int64_t* outInt64, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveNetInfo_UpdateNetworkProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, value, value2, context, contextValue, outInt64, outValue);
}
/// @brief Dynamic wrapper for `NetInfo_UpdateServerReachability` (ord=328 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=12B).
using TFnNetInfo_UpdateServerReachability = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t mem, std::uintptr_t contextValue, char* buffer);
[[nodiscard]] inline std::expected<TFnNetInfo_UpdateServerReachability, LoadError> ResolveNetInfo_UpdateServerReachability() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnNetInfo_UpdateServerReachability>(s_cache, ModuleName, "NetInfo_UpdateServerReachability");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeNetInfo_UpdateServerReachability(std::uintptr_t mem, std::uintptr_t contextValue, char* buffer) noexcept
{
    const auto fn = ResolveNetInfo_UpdateServerReachability();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mem, contextValue, buffer);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=329 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=40B)
using TFnQueryDirectEx = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8, std::uintptr_t unused9, std::uintptr_t unused10);
[[nodiscard]] inline std::expected<TFnQueryDirectEx, LoadError> ResolveQueryDirectEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQueryDirectEx>(s_cache, ModuleName, "QueryDirectEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeQueryDirectEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7, std::uintptr_t unused8, std::uintptr_t unused9, std::uintptr_t unused10) noexcept
{
    const auto fn = ResolveQueryDirectEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5, unused6, unused7, unused8, unused9, unused10);
}
/// @brief Dynamic wrapper for `Query_Cancel` (ord=330 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnQuery_Cancel = std::uintptr_t(CBNT_WINAPI*)(std::int32_t* mem, std::int32_t value, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnQuery_Cancel, LoadError> ResolveQuery_Cancel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQuery_Cancel>(s_cache, ModuleName, "Query_Cancel");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeQuery_Cancel(std::int32_t* mem, std::int32_t value, std::int32_t value2) noexcept
{
    const auto fn = ResolveQuery_Cancel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mem, value, value2);
}
/// @brief Dynamic wrapper for `Query_InProcSetCompletion` (ord=331 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnQuery_InProcSetCompletion = void(CBNT_WINAPI*)(void* mem);
[[nodiscard]] inline std::expected<TFnQuery_InProcSetCompletion, LoadError> ResolveQuery_InProcSetCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQuery_InProcSetCompletion>(s_cache, ModuleName, "Query_InProcSetCompletion");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeQuery_InProcSetCompletion(void* mem) noexcept
{
    const auto fn = ResolveQuery_InProcSetCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mem);
    return {};
}
/// @brief Dynamic wrapper for `Query_Main` (ord=332 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnQuery_Main = std::uint32_t(CBNT_WINAPI*)(std::uint32_t* mem);
[[nodiscard]] inline std::expected<TFnQuery_Main, LoadError> ResolveQuery_Main() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnQuery_Main>(s_cache, ModuleName, "Query_Main");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeQuery_Main(std::uint32_t* mem) noexcept
{
    const auto fn = ResolveQuery_Main();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mem);
}
/// @brief Dynamic wrapper for `Reg_FreeUpdateInfo` (ord=333 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnReg_FreeUpdateInfo = void(CBNT_WINAPI*)(void* mem, std::int32_t value);
[[nodiscard]] inline std::expected<TFnReg_FreeUpdateInfo, LoadError> ResolveReg_FreeUpdateInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReg_FreeUpdateInfo>(s_cache, ModuleName, "Reg_FreeUpdateInfo");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeReg_FreeUpdateInfo(void* mem, std::int32_t value) noexcept
{
    const auto fn = ResolveReg_FreeUpdateInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(mem, value);
    return {};
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=334 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=28B)
using TFnReg_GetValueEx = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7);
[[nodiscard]] inline std::expected<TFnReg_GetValueEx, LoadError> ResolveReg_GetValueEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReg_GetValueEx>(s_cache, ModuleName, "Reg_GetValueEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReg_GetValueEx(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5, std::uintptr_t unused6, std::uintptr_t unused7) noexcept
{
    const auto fn = ResolveReg_GetValueEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5, unused6, unused7);
}
/// @brief Dynamic wrapper for `Reg_ReadGlobalsEx` (ord=335 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnReg_ReadGlobalsEx = std::int32_t(CBNT_WINAPI*)(std::uint32_t flags, HKEY* mem);
[[nodiscard]] inline std::expected<TFnReg_ReadGlobalsEx, LoadError> ResolveReg_ReadGlobalsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReg_ReadGlobalsEx>(s_cache, ModuleName, "Reg_ReadGlobalsEx");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReg_ReadGlobalsEx(std::uint32_t flags, HKEY* mem) noexcept
{
    const auto fn = ResolveReg_ReadGlobalsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, mem);
}
/// @brief Dynamic wrapper for `Reg_ReadUpdateInfo` (ord=336 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=8B).
using TFnReg_ReadUpdateInfo = std::int32_t(CBNT_WINAPI*)(const wchar_t* sourceString, void* context);
[[nodiscard]] inline std::expected<TFnReg_ReadUpdateInfo, LoadError> ResolveReg_ReadUpdateInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnReg_ReadUpdateInfo>(s_cache, ModuleName, "Reg_ReadUpdateInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeReg_ReadUpdateInfo(const wchar_t* sourceString, void* context) noexcept
{
    const auto fn = ResolveReg_ReadUpdateInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceString, context);
}
/// @brief Dynamic wrapper for `Security_ContextListTimeout` (ord=337 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSecurity_ContextListTimeout = void(CBNT_WINAPI*)(std::int32_t value);
[[nodiscard]] inline std::expected<TFnSecurity_ContextListTimeout, LoadError> ResolveSecurity_ContextListTimeout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSecurity_ContextListTimeout>(s_cache, ModuleName, "Security_ContextListTimeout");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSecurity_ContextListTimeout(std::int32_t value) noexcept
{
    const auto fn = ResolveSecurity_ContextListTimeout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(value);
    return {};
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=338 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnSend_AndRecvUdpWithParam = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnSend_AndRecvUdpWithParam, LoadError> ResolveSend_AndRecvUdpWithParam() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSend_AndRecvUdpWithParam>(s_cache, ModuleName, "Send_AndRecvUdpWithParam");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSend_AndRecvUdpWithParam(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveSend_AndRecvUdpWithParam();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=339 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnSend_MessagePrivate = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnSend_MessagePrivate, LoadError> ResolveSend_MessagePrivate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSend_MessagePrivate>(s_cache, ModuleName, "Send_MessagePrivate");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSend_MessagePrivate(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveSend_MessagePrivate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Dynamic wrapper for `Send_MessagePrivateEx` (ord=340 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSend_MessagePrivateEx = std::uint32_t(CBNT_WINAPI*)(void* msgBuf_New, void* buf1, std::uintptr_t contextValue, std::int32_t value);
[[nodiscard]] inline std::expected<TFnSend_MessagePrivateEx, LoadError> ResolveSend_MessagePrivateEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSend_MessagePrivateEx>(s_cache, ModuleName, "Send_MessagePrivateEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSend_MessagePrivateEx(void* msgBuf_New, void* buf1, std::uintptr_t contextValue, std::int32_t value) noexcept
{
    const auto fn = ResolveSend_MessagePrivateEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(msgBuf_New, buf1, contextValue, value);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=341 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=12B)
using TFnSend_OpenTcpConnectionAndSend = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3);
[[nodiscard]] inline std::expected<TFnSend_OpenTcpConnectionAndSend, LoadError> ResolveSend_OpenTcpConnectionAndSend() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSend_OpenTcpConnectionAndSend>(s_cache, ModuleName, "Send_OpenTcpConnectionAndSend");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSend_OpenTcpConnectionAndSend(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3) noexcept
{
    const auto fn = ResolveSend_OpenTcpConnectionAndSend();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3);
}
/// @brief Dynamic wrapper for `Socket_CacheCleanup` (ord=342 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnSocket_CacheCleanup = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSocket_CacheCleanup, LoadError> ResolveSocket_CacheCleanup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_CacheCleanup>(s_cache, ModuleName, "Socket_CacheCleanup");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSocket_CacheCleanup() noexcept
{
    const auto fn = ResolveSocket_CacheCleanup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=343 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnSocket_CacheInit = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnSocket_CacheInit, LoadError> ResolveSocket_CacheInit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_CacheInit>(s_cache, ModuleName, "Socket_CacheInit");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSocket_CacheInit(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveSocket_CacheInit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Dynamic wrapper for `Socket_CleanupWinsock` (ord=344 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnSocket_CleanupWinsock = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnSocket_CleanupWinsock, LoadError> ResolveSocket_CleanupWinsock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_CleanupWinsock>(s_cache, ModuleName, "Socket_CleanupWinsock");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSocket_CleanupWinsock() noexcept
{
    const auto fn = ResolveSocket_CleanupWinsock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `Socket_ClearMessageSockets` (ord=345 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSocket_ClearMessageSockets = void(CBNT_WINAPI*)(std::uint64_t* outQword);
[[nodiscard]] inline std::expected<TFnSocket_ClearMessageSockets, LoadError> ResolveSocket_ClearMessageSockets() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_ClearMessageSockets>(s_cache, ModuleName, "Socket_ClearMessageSockets");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSocket_ClearMessageSockets(std::uint64_t* outQword) noexcept
{
    const auto fn = ResolveSocket_ClearMessageSockets();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outQword);
    return {};
}
/// @brief Exact-width types verified against SysWOW64 ret 8 & Build 26340 decomp (Rule-0). (ord=346 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=8B)
using TFnSocket_CloseEx = void(CBNT_WINAPI*)(std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnSocket_CloseEx, LoadError> ResolveSocket_CloseEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_CloseEx>(s_cache, ModuleName, "Socket_CloseEx");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSocket_CloseEx(std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveSocket_CloseEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextValue, contextValue2);
    return {};
}
/// @brief Build 26340 may record a trace event and returns without defining a result or changing caller storage. (ord=347 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnSocket_CloseMessageSockets = void(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnSocket_CloseMessageSockets, LoadError> ResolveSocket_CloseMessageSockets() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_CloseMessageSockets>(s_cache, ModuleName, "Socket_CloseMessageSockets");
}
[[nodiscard]] inline std::expected<void, LoadError> InvokeSocket_CloseMessageSockets(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveSocket_CloseMessageSockets();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unused1);
    return {};
}
/// @brief Dynamic wrapper for `Socket_Create` (ord=348 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSocket_Create = std::uintptr_t(CBNT_WINAPI*)(std::uint32_t af, std::uint32_t type, const wchar_t* targetHandle, std::uint16_t codeUnit, std::uint32_t dwFlags);
[[nodiscard]] inline std::expected<TFnSocket_Create, LoadError> ResolveSocket_Create() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_Create>(s_cache, ModuleName, "Socket_Create");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSocket_Create(std::uint32_t af, std::uint32_t type, const wchar_t* targetHandle, std::uint16_t codeUnit, std::uint32_t dwFlags) noexcept
{
    const auto fn = ResolveSocket_Create();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(af, type, targetHandle, codeUnit, dwFlags);
}
/// @brief Build 26340 ignores the legacy input slots and returns zero. It sets DNS_ERROR_NO_TCPIP. (ord=349 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=20B)
using TFnSocket_CreateMulticast = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5);
[[nodiscard]] inline std::expected<TFnSocket_CreateMulticast, LoadError> ResolveSocket_CreateMulticast() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_CreateMulticast>(s_cache, ModuleName, "Socket_CreateMulticast");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSocket_CreateMulticast(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4, std::uintptr_t unused5) noexcept
{
    const auto fn = ResolveSocket_CreateMulticast();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4, unused5);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=350 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=4B)
using TFnSocket_InitWinsock = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1);
[[nodiscard]] inline std::expected<TFnSocket_InitWinsock, LoadError> ResolveSocket_InitWinsock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_InitWinsock>(s_cache, ModuleName, "Socket_InitWinsock");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeSocket_InitWinsock(std::uintptr_t unused1) noexcept
{
    const auto fn = ResolveSocket_InitWinsock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1);
}
/// @brief Dynamic wrapper for `Socket_JoinMulticast` (ord=351 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSocket_JoinMulticast = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t s, std::uint32_t hostlong, std::uintptr_t contextValue, std::int32_t value, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnSocket_JoinMulticast, LoadError> ResolveSocket_JoinMulticast() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_JoinMulticast>(s_cache, ModuleName, "Socket_JoinMulticast");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSocket_JoinMulticast(std::uintptr_t s, std::uint32_t hostlong, std::uintptr_t contextValue, std::int32_t value, std::int32_t value2) noexcept
{
    const auto fn = ResolveSocket_JoinMulticast();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, hostlong, contextValue, value, value2);
}
/// @brief Dynamic wrapper for `Socket_RecvFrom` (ord=352 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=40B).
using TFnSocket_RecvFrom = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t mem, std::int32_t value, std::uintptr_t contextValue, std::int32_t value2, std::int32_t* outInt, const wchar_t* src, std::int32_t* outInt2, char* dst, std::uintptr_t contextValue2, std::uint32_t* outValue);
[[nodiscard]] inline std::expected<TFnSocket_RecvFrom, LoadError> ResolveSocket_RecvFrom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_RecvFrom>(s_cache, ModuleName, "Socket_RecvFrom");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSocket_RecvFrom(std::uintptr_t mem, std::int32_t value, std::uintptr_t contextValue, std::int32_t value2, std::int32_t* outInt, const wchar_t* src, std::int32_t* outInt2, char* dst, std::uintptr_t contextValue2, std::uint32_t* outValue) noexcept
{
    const auto fn = ResolveSocket_RecvFrom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mem, value, contextValue, value2, outInt, src, outInt2, dst, contextValue2, outValue);
}
/// @brief Dynamic wrapper for `Socket_SetMulticastInterface` (ord=353 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=16B).
using TFnSocket_SetMulticastInterface = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t s, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t hostlong);
[[nodiscard]] inline std::expected<TFnSocket_SetMulticastInterface, LoadError> ResolveSocket_SetMulticastInterface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_SetMulticastInterface>(s_cache, ModuleName, "Socket_SetMulticastInterface");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSocket_SetMulticastInterface(std::uintptr_t s, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uint32_t hostlong) noexcept
{
    const auto fn = ResolveSocket_SetMulticastInterface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, contextValue, contextValue2, hostlong);
}
/// @brief Dynamic wrapper for `Socket_SetMulticastLoopBack` (ord=354 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=12B).
using TFnSocket_SetMulticastLoopBack = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t s, std::uintptr_t contextValue, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnSocket_SetMulticastLoopBack, LoadError> ResolveSocket_SetMulticastLoopBack() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_SetMulticastLoopBack>(s_cache, ModuleName, "Socket_SetMulticastLoopBack");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSocket_SetMulticastLoopBack(std::uintptr_t s, std::uintptr_t contextValue, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveSocket_SetMulticastLoopBack();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, contextValue, contextValue2);
}
/// @brief Dynamic wrapper for `Socket_SetTtl` (ord=355 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnSocket_SetTtl = std::uint32_t(CBNT_WINAPI*)(std::uintptr_t s, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, std::int32_t value2);
[[nodiscard]] inline std::expected<TFnSocket_SetTtl, LoadError> ResolveSocket_SetTtl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_SetTtl>(s_cache, ModuleName, "Socket_SetTtl");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeSocket_SetTtl(std::uintptr_t s, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::int32_t value, std::int32_t value2) noexcept
{
    const auto fn = ResolveSocket_SetTtl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, contextValue, contextValue2, value, value2);
}
/// @brief Dynamic wrapper for `Socket_TcpListen` (ord=356 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=4B).
using TFnSocket_TcpListen = std::uintptr_t(CBNT_WINAPI*)(std::uintptr_t mem);
[[nodiscard]] inline std::expected<TFnSocket_TcpListen, LoadError> ResolveSocket_TcpListen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnSocket_TcpListen>(s_cache, ModuleName, "Socket_TcpListen");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeSocket_TcpListen(std::uintptr_t mem) noexcept
{
    const auto fn = ResolveSocket_TcpListen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mem);
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=357 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=8B)
using TFnThreadPool_QueueWork = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2);
[[nodiscard]] inline std::expected<TFnThreadPool_QueueWork, LoadError> ResolveThreadPool_QueueWork() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnThreadPool_QueueWork>(s_cache, ModuleName, "ThreadPool_QueueWork");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeThreadPool_QueueWork(std::uintptr_t unused1, std::uintptr_t unused2) noexcept
{
    const auto fn = ResolveThreadPool_QueueWork();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2);
}
/// @brief Dynamic wrapper for `Trace_Reset` (ord=358 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=0B).
using TFnTrace_Reset = std::uint32_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnTrace_Reset, LoadError> ResolveTrace_Reset() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnTrace_Reset>(s_cache, ModuleName, "Trace_Reset");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeTrace_Reset() noexcept
{
    const auto fn = ResolveTrace_Reset();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `Update_ReplaceAddressRecordsW` (ord=359 | minBuild=26100 | abi=cross_dll_oracle_verified | syswow64Ret=20B).
using TFnUpdate_ReplaceAddressRecordsW = std::uint32_t(CBNT_WINAPI*)(std::uint64_t* pRecordSet, std::int32_t value, std::uintptr_t contextValue, std::uint32_t* pExtra, std::uintptr_t contextValue2);
[[nodiscard]] inline std::expected<TFnUpdate_ReplaceAddressRecordsW, LoadError> ResolveUpdate_ReplaceAddressRecordsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUpdate_ReplaceAddressRecordsW>(s_cache, ModuleName, "Update_ReplaceAddressRecordsW");
}
[[nodiscard]] inline std::expected<std::uint32_t, LoadError> InvokeUpdate_ReplaceAddressRecordsW(std::uint64_t* pRecordSet, std::int32_t value, std::uintptr_t contextValue, std::uint32_t* pExtra, std::uintptr_t contextValue2) noexcept
{
    const auto fn = ResolveUpdate_ReplaceAddressRecordsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pRecordSet, value, contextValue, pExtra, contextValue2);
}
/// @brief Dynamic wrapper for `Util_IsIp6Running` (ord=360 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnUtil_IsIp6Running = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnUtil_IsIp6Running, LoadError> ResolveUtil_IsIp6Running() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUtil_IsIp6Running>(s_cache, ModuleName, "Util_IsIp6Running");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeUtil_IsIp6Running() noexcept
{
    const auto fn = ResolveUtil_IsIp6Running();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Dynamic wrapper for `Util_IsRunningOnXboxOne` (ord=361 | minBuild=26100 | abi=decomp_oracle_verified | syswow64Ret=0B).
using TFnUtil_IsRunningOnXboxOne = std::uintptr_t(CBNT_WINAPI*)();
[[nodiscard]] inline std::expected<TFnUtil_IsRunningOnXboxOne, LoadError> ResolveUtil_IsRunningOnXboxOne() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnUtil_IsRunningOnXboxOne>(s_cache, ModuleName, "Util_IsRunningOnXboxOne");
}
[[nodiscard]] inline std::expected<std::uintptr_t, LoadError> InvokeUtil_IsRunningOnXboxOne() noexcept
{
    const auto fn = ResolveUtil_IsRunningOnXboxOne();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}
/// @brief Build 26340 ignores the legacy input slots and returns ERROR_CALL_NOT_IMPLEMENTED. (ord=362 | minBuild=26100 | abi=retired_stub_oracle_verified | syswow64Ret=16B)
using TFnWriteDnsNrptRulesToRegistry = std::int32_t(CBNT_WINAPI*)(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4);
[[nodiscard]] inline std::expected<TFnWriteDnsNrptRulesToRegistry, LoadError> ResolveWriteDnsNrptRulesToRegistry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveLayerExportCached<TFnWriteDnsNrptRulesToRegistry>(s_cache, ModuleName, "WriteDnsNrptRulesToRegistry");
}
[[nodiscard]] inline std::expected<std::int32_t, LoadError> InvokeWriteDnsNrptRulesToRegistry(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3, std::uintptr_t unused4) noexcept
{
    const auto fn = ResolveWriteDnsNrptRulesToRegistry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unused1, unused2, unused3, unused4);
}
} // namespace CbNt::Layers::DnsApi
// clang-format on
