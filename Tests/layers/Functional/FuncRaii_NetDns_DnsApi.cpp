/// @file FuncRaii_NetDns_DnsApi.cpp
/// @brief Strongly-typed C++23 RAII functional verification for `dnsapi.dll`.
///        Covers offline wire-packet serialization/extraction, DNS record copy/compare/free,
///        name validation & comparison, IPv6 reverse mapping, localhost NO_WIRE queries,
///        NetInfo_BuildEx/Copy/Query/Free, read-only cache/config/NRPT/proxy queries,
///        DnsGlobals data export, and Low-IL child-isolated mutator boundaries (zero wire I/O).

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <Windows.h>

#include "Layers/DnsApiExports.h"
#include "Layers/Ws2_32Exports.h"
#include "../../Common/OutcomeAssertions.h"
#include "../../Common/SubsystemFixtures.h"
#include "../../Common/TestFixtures.h"
#include "../../Common/TestHelpers.h"

#include <gtest/gtest.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace DNS = CbNt::Layers::DnsApi;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;
using CbNt::Testing::ExpectWin32Ok;

constexpr std::uint32_t kDnsQueryNoWire = 0x00000010U;
constexpr std::uint16_t kDnsTypeA = 1U;
constexpr std::uint32_t kDnsFreeFlat = 0U;
constexpr std::uint32_t kDnsFreeRecordList = 1U;
constexpr std::uintptr_t kInvalidSock = static_cast<std::uintptr_t>(~std::uintptr_t{ 0U });

[[nodiscard]] inline HANDLE BogusHandle() noexcept
{
    return std::bit_cast<HANDLE>(std::uintptr_t{ 0x0000DEADU });
}

[[nodiscard]] inline void* BogusVoidPtr() noexcept
{
    return std::bit_cast<void*>(std::uintptr_t{ 0x0000DEADU });
}

struct LocalDnsRecordA
{
    LocalDnsRecordA* pNext{ nullptr };
    const char* pName{ nullptr };
    std::uint16_t wType{ 0U };
    std::uint16_t wDataLength{ 0U };
    std::uint32_t dwFlags{ 0U };
    std::uint32_t dwTtl{ 0U };
    std::uint32_t dwReserved{ 0U };
    std::uint32_t ipAddress{ 0U };
};

struct LocalDnsCacheEntry
{
    LocalDnsCacheEntry* pNext{ nullptr };
    wchar_t* pszName{ nullptr };
    std::uint16_t wType{ 0U };
    std::uint16_t wDataLength{ 0U };
    std::uint32_t dwFlags{ 0U };
};

struct LocalDnsNameList
{
    std::uint32_t cNames{ 0U };
    wchar_t** ppwszNames{ nullptr };
};

struct LocalDnsProxyList
{
    std::uint32_t cProxies{ 0U };
    void* pProxies{ nullptr };
};

void FreeDnsCacheTableEntries(std::uintptr_t headBits) noexcept
{
    auto* cur = std::bit_cast<LocalDnsCacheEntry*>(headBits);
    while (cur != nullptr)
    {
        auto* const next = cur->pNext;
        if (cur->pszName != nullptr)
        {
            static_cast<void>(DNS::InvokeDnsFree(cur->pszName, kDnsFreeFlat));
        }
        static_cast<void>(DNS::InvokeDnsFree(cur, kDnsFreeFlat));
        cur = next;
    }
}

/// @brief Constructs a minimal RFC 1035 DNS wire response in Windows `DNS_MESSAGE_BUFFER` layout
///        (host-order header counts as required by `DnsExtractRecordsFromMessage_W/UTF8`) for
///        `localhost` -> `A 127.0.0.1` (43 bytes total).
[[nodiscard]] std::vector<std::uint8_t> BuildLocalhostWireResponse()
{
    return {
        // DNS_HEADER (12 bytes; Xid and counts in host byte order for DnsExtractRecordsFromMessage)
        0x34U, 0x12U, // Xid = 0x1234
        0x81U, 0x80U, // Response, RD=1, RA=1, RCODE=0
        0x01U, 0x00U, // QuestionCount = 1 (host order)
        0x01U, 0x00U, // AnswerCount = 1 (host order)
        0x00U, 0x00U, // NameServerCount = 0
        0x00U, 0x00U, // AdditionalCount = 0
        // Question: "localhost" (11 bytes) + QTYPE=A (2) + QCLASS=IN (2)
        0x09U, 'l', 'o', 'c', 'a', 'l', 'h', 'o', 's', 't', 0x00U,
        0x00U, 0x01U,
        0x00U, 0x01U,
        // Answer: ptr to offset 12 (0xC00C) + TYPE=A + CLASS=IN + TTL=60 + RDLEN=4 + 127.0.0.1
        0xC0U, 0x0CU,
        0x00U, 0x01U,
        0x00U, 0x01U,
        0x00U, 0x00U, 0x00U, 0x3CU,
        0x00U, 0x04U,
        0x7FU, 0x00U, 0x00U, 0x01U,
    };
}

// ============================================================================
// Isolated Child Worker: DNS global state, cache/DHCP, & Low-IL mutators
// ============================================================================
int ChildRaiiDnsGlobalAndRestrictedMutators()
{
    ChildOutcomeTracker v;
    Fix::ScopedWinsock wsa;
    v.VerifyCond(wsa.Valid(), "ScopedWinsock[dns_child]");

    // 1. Safe global/timeout/cache/trace/DHCP/captive-portal entrypoints inside isolated child
    v.VerifyVoid(DNS::InvokeAdaptiveTimeout_ClearInterfaceSpecificConfiguration(), "AdaptiveTimeout_ClearInterfaceSpecificConfiguration");
    v.VerifyVoid(DNS::InvokeAdaptiveTimeout_ResetAdaptiveTimeout(), "AdaptiveTimeout_ResetAdaptiveTimeout");
    v.VerifyVoid(DNS::InvokeCoalesce_UpdateNetVersion(), "Coalesce_UpdateNetVersion");
    v.VerifyVoid(DNS::InvokeDelaySortDAServerlist(), "DelaySortDAServerlist");
    v.VerifyVoid(DNS::InvokeFlushDnsPolicyUnreachableStatus(), "FlushDnsPolicyUnreachableStatus");
    v.VerifyVoid(DNS::InvokeDns_CacheServiceStopIssued(), "Dns_CacheServiceStopIssued");
    v.VerifyVoid(DNS::InvokeDnsUpdateCaptivePortalPresence(0U), "DnsUpdateCaptivePortalPresence[0]");
    v.VerifyVoid(DNS::InvokeDnsUpdateCaptivePortalPresence(1U), "DnsUpdateCaptivePortalPresence[1]");
    v.VerifyVoid(DNS::InvokeSecurity_ContextListTimeout(0), "Security_ContextListTimeout[0]");
    v.VerifyVoid(DNS::InvokeSecurity_ContextListTimeout(1), "Security_ContextListTimeout[1]");

    v.VerifyVoid(DNS::InvokeDnsTraceServerConfig(nullptr, 0, 0), "DnsTraceServerConfig[0]");
    v.VerifyVoid(DNS::InvokeDnsTraceServerConfig(nullptr, 1, 0), "DnsTraceServerConfig[1]");

    std::array<std::uint8_t, 64U> logEvtDesc{};
    v.VerifyVoid(DNS::InvokeDnsLogEvent(logEvtDesc.data(), 0U, nullptr, 0), "DnsLogEvent[zero_desc]");
    v.VerifyVoid(DNS::InvokeDnsLogEvent(logEvtDesc.data(), 0x20U, nullptr, 0), "DnsLogEvent[high_flags]");

    {
        const auto r1 = DNS::InvokeDnsAsyncRegisterTerm();
        v.VerifyCond(r1.has_value() && (*r1 == 0U || *r1 == 120U), "DnsAsyncRegisterTerm");
    }
    {
        const auto r1 = DNS::InvokeDnsDhcpRegisterInit();
        v.VerifyCond(r1.has_value() && (*r1 == 0U || *r1 == 120U || *r1 == 0x10DDU), "DnsDhcpRegisterInit");
    }
    {
        const auto r1 = DNS::InvokeDnsDhcpRegisterTerm();
        v.VerifyCond(r1.has_value() && (*r1 == 0U || *r1 == 120U), "DnsDhcpRegisterTerm");
    }
    {
        const auto r1 = DNS::InvokeDnsDhcpSrvRegisterInitEx(nullptr, 0U, 0U);
        v.VerifyCond(r1.has_value() && (*r1 == 0 || *r1 == 87 || *r1 == 120), "DnsDhcpSrvRegisterInitEx[0]");
        const auto r2 = DNS::InvokeDnsDhcpSrvRegisterInitEx(nullptr, 1U, 0U);
        v.VerifyCond(r2.has_value() && (*r2 == 0 || *r2 == 87 || *r2 == 120), "DnsDhcpSrvRegisterInitEx[1]");
    }
    {
        const auto r1 = DNS::InvokeDnsDhcpSrvRegisterTerm();
        v.VerifyCond(r1.has_value() && (*r1 == 0U || *r1 == 120U), "DnsDhcpSrvRegisterTerm");
    }
    {
        const auto r1 = DNS::InvokeDnsNotifyProxyConfigChangePrivate();
        v.VerifyCond(r1.has_value() && (*r1 == 0 || *r1 == 5 || *r1 == 72 || *r1 == 120), "DnsNotifyProxyConfigChangePrivate");
    }
    {
        const auto r1 = DNS::InvokeDnsNotifyResolver(0, nullptr);
        v.VerifyCond(r1.has_value() && (*r1 == 0U || *r1 == 120U), "DnsNotifyResolver");
    }
    {
        const auto r1 = DNS::InvokeDnsNotifyResolverEx(0U, 0U, 0U, 0U);
        v.VerifyCond(r1.has_value() && (*r1 == 0U || *r1 == 5U || *r1 == 87U || *r1 == 120U), "DnsNotifyResolverEx[0]");
        const auto r2 = DNS::InvokeDnsNotifyResolverEx(1U, 1U, 1U, 1U);
        v.VerifyCond(r2.has_value() && (*r2 == 0U || *r2 == 5U || *r2 == 87U || *r2 == 120U), "DnsNotifyResolverEx[1]");
    }
    {
        const auto r1 = DNS::InvokeDnsUpdateMachinePresence();
        v.VerifyCond(r1.has_value() && (*r1 == 0U || *r1 == 2U || *r1 == 5U || *r1 == 87U || *r1 == 120U || *r1 == 1168U || *r1 == 1722U), "DnsUpdateMachinePresence");
    }
    {
        const auto r1 = DNS::InvokeDns_CacheServiceInit();
        v.VerifyCond(r1.has_value() && (*r1 == 0U || *r1 == 120U), "Dns_CacheServiceInit");
    }
    {
        const auto r1 = DNS::InvokeTrace_Reset();
        v.VerifyCond(r1.has_value() && (*r1 == 0U || *r1 == 120U), "Trace_Reset");
    }
    {
        const auto r1 = DNS::InvokeDnsApiOnNetworkChange(0ULL);
        v.VerifyCond(r1.has_value() && (*r1 == 0U || *r1 == 5U || *r1 == 87U || *r1 == 120U), "DnsApiOnNetworkChange[0]");
        const auto r2 = DNS::InvokeDnsApiOnNetworkChange(1ULL);
        v.VerifyCond(r2.has_value() && (*r2 == 0U || *r2 == 5U || *r2 == 87U || *r2 == 120U), "DnsApiOnNetworkChange[1]");
    }
    {
        const auto r1 = DNS::InvokeDnsResolverOp(0U, 0U, nullptr);
        v.VerifyCond(r1.has_value() && (*r1 == 0U || *r1 == 5U || *r1 == 87U || *r1 == 120U), "DnsResolverOp[null]");
        const auto r2 = DNS::InvokeDnsResolverOp(0U, 0U, L"cbnt.invalid");
        v.VerifyCond(r2.has_value() && (*r2 == 0U || *r2 == 5U || *r2 == 87U || *r2 == 120U), "DnsResolverOp[sample]");
    }
    {
        const auto r1 = DNS::InvokeReg_ReadGlobalsEx(0U, nullptr);
        v.VerifyCond(r1.has_value() && (*r1 == 0 || *r1 == 120), "Reg_ReadGlobalsEx[0]");
    }

    // Safe resolver cache entry flushes on nonexistent `.invalid` domain
    v.VerifyBoolTrue(DNS::InvokeDnsFlushResolverCache(), "DnsFlushResolverCache[child]");
    v.VerifyBoolTrue(DNS::InvokeDnsFlushResolverCacheEntry_A("cbnt-raii-nonexistent.invalid"), "DnsFlushResolverCacheEntry_A");
    v.VerifyBoolTrue(DNS::InvokeDnsFlushResolverCacheEntry_UTF8("cbnt-raii-nonexistent.invalid"), "DnsFlushResolverCacheEntry_UTF8");
    v.VerifyBoolTrue(DNS::InvokeDnsFlushResolverCacheEntry_W(L"cbnt-raii-nonexistent.invalid"), "DnsFlushResolverCacheEntry_W");

    // 2. Low-IL restricted token boundary checks for policy, proxy, NRPT, & config mutators (zero host mutation!)
    {
        Fix::ScopedRestrictedThreadToken restricted;
        v.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken[dns]");

        {
            const auto rDel1 = DNS::InvokeDnsConnectionDeletePolicyEntries(0x7FFF0001U);
            v.VerifyCond(rDel1.has_value() && (*rDel1 == 0U || *rDel1 == 5U || *rDel1 == 87U || *rDel1 == 1168U), "DnsConnectionDeletePolicyEntries[tag1]");
            const auto rDel2 = DNS::InvokeDnsConnectionDeletePolicyEntries(0x7FFF0002U);
            v.VerifyCond(rDel2.has_value() && (*rDel2 == 0U || *rDel2 == 5U || *rDel2 == 87U || *rDel2 == 1168U), "DnsConnectionDeletePolicyEntries[tag2]");
        }
        {
            const auto rDelP1 = DNS::InvokeDnsConnectionDeletePolicyEntriesPrivate(0x7FFF0001U, 0U);
            v.VerifyCond(rDelP1.has_value() && (*rDelP1 == 0U || *rDelP1 == 5U || *rDelP1 == 87U || *rDelP1 == 120U || *rDelP1 == 1168U), "DnsConnectionDeletePolicyEntriesPrivate[tag1_0]");
            const auto rDelP2 = DNS::InvokeDnsConnectionDeletePolicyEntriesPrivate(0x7FFF0002U, 1U);
            v.VerifyCond(rDelP2.has_value() && (*rDelP2 == 0U || *rDelP2 == 5U || *rDelP2 == 87U || *rDelP2 == 120U || *rDelP2 == 1168U), "DnsConnectionDeletePolicyEntriesPrivate[tag2_1]");
        }

        v.VerifyWin32Err(DNS::InvokeDnsConnectionSetPolicyEntries(0U, nullptr), "DnsConnectionSetPolicyEntries[null]");
        v.VerifyWin32Err(DNS::InvokeDnsConnectionSetPolicyEntriesPrivate(0U, nullptr, 0U), "DnsConnectionSetPolicyEntriesPrivate[null]");

        v.VerifyWin32Err(DNS::InvokeDnsConnectionDeleteProxyInfo(nullptr, 0U), "DnsConnectionDeleteProxyInfo[null_0]");
        v.VerifyWin32Err(DNS::InvokeDnsConnectionDeleteProxyInfo(nullptr, 1U), "DnsConnectionDeleteProxyInfo[null_1]");

        std::array<std::uint8_t, 64U> proxyInfoBuf{};
        v.VerifyWin32Err(DNS::InvokeDnsConnectionSetProxyInfo(nullptr, 0U, nullptr), "DnsConnectionSetProxyInfo[null]");
        v.VerifyWin32Err(DNS::InvokeDnsConnectionSetProxyInfo(L"CbntNonexistentConn", 0U, proxyInfoBuf.data()), "DnsConnectionSetProxyInfo[invalid]");

        std::array<std::uint32_t, 16U> ifIdxBuf{};
        v.VerifyWin32Err(DNS::InvokeDnsConnectionUpdateIfIndexTable(nullptr), "DnsConnectionUpdateIfIndexTable[null]");
        {
            const auto rIf = DNS::InvokeDnsConnectionUpdateIfIndexTable(ifIdxBuf.data());
            v.VerifyCond(rIf.has_value() && (*rIf == 0U || *rIf == 5U || *rIf == 87U), "DnsConnectionUpdateIfIndexTable[empty]");
        }

        {
            const auto rDs0 = DNS::InvokeDnsDeleteSettings(0ULL);
            v.VerifyCond(rDs0.has_value() && (*rDs0 == 0U || *rDs0 == 5U || *rDs0 == 87U || *rDs0 == 120U), "DnsDeleteSettings[0]");
            const auto rDs1 = DNS::InvokeDnsDeleteSettings(1ULL);
            v.VerifyCond(rDs1.has_value() && (*rDs1 == 0U || *rDs1 == 5U || *rDs1 == 87U || *rDs1 == 120U), "DnsDeleteSettings[1]");
        }

        v.VerifyWin32Err(DNS::InvokeDnsDeleteWellKnownServerProperty(0U, 0), "DnsDeleteWellKnownServerProperty[null_0]");
        v.VerifyWin32Err(DNS::InvokeDnsDeleteWellKnownServerProperty(0U, 1), "DnsDeleteWellKnownServerProperty[null_1]");
        v.VerifyWin32Err(DNS::InvokeDnsSetWellKnownServerProperty(0U, 0, 0U), "DnsSetWellKnownServerProperty[null_0]");
        v.VerifyWin32Err(DNS::InvokeDnsSetWellKnownServerProperty(std::bit_cast<std::uintptr_t>(static_cast<const wchar_t*>(L"127.0.0.1")), 0, 0U), "DnsSetWellKnownServerProperty[loopback]");
        v.VerifyWin32Err(DNS::InvokeDnsDhcpRegisterAddrs(0U), "DnsDhcpRegisterAddrs[null]");

        v.VerifyWin32Err(DNS::InvokeDnsRemoveNrptRule(nullptr), "DnsRemoveNrptRule[null]");
        v.VerifyWin32Err(DNS::InvokeDnsRemoveNrptRule(L"CbntNonexistentNrptRule"), "DnsRemoveNrptRule[missing]");

        v.VerifyWin32Err(DNS::InvokeDnsSetApplicationSettings(0, L"CbntNonexistentApp", 0U), "DnsSetApplicationSettings[missing_1]");
        v.VerifyWin32Err(DNS::InvokeDnsSetApplicationSettings(1, nullptr, 0U), "DnsSetApplicationSettings[count1_null]");

        v.VerifyWin32Err(DNS::InvokeDnsSetConfigDword(0, L"CbntNonexistentAdapter", 0), "DnsSetConfigDword[missing_1]");
        v.VerifyWin32Err(DNS::InvokeDnsSetConfigDword(1, L"CbntNonexistentAdapter", 1), "DnsSetConfigDword[missing_2]");

        std::array<std::uint8_t, 16U> cfgData{};
        v.VerifyWin32Err(DNS::InvokeDnsSetConfigValue(0, L"CbntNonexistentAdapter", 0U, cfgData.data(), 0U), "DnsSetConfigValue[missing_1]");
        v.VerifyWin32Err(DNS::InvokeDnsSetConfigValue(1, L"CbntNonexistentAdapter", 4U, cfgData.data(), 4U), "DnsSetConfigValue[missing_2]");

        v.VerifyWin32Err(DNS::InvokeDnsSetNrptRules(1U, 0U, 0U, 0U), "DnsSetNrptRules[1]");
        v.VerifyWin32Err(DNS::InvokeDnsSetNrptRules(2U, 0U, 0U, 1U), "DnsSetNrptRules[2]");
        v.VerifyWin32Err(DNS::InvokeDnsSetSettings(0U), "DnsSetSettings[null]");

        v.VerifyWin32Err(DNS::InvokeDnsModifyRecordsInSet_A(nullptr, nullptr, 0U, BogusHandle(), nullptr, nullptr), "DnsModifyRecordsInSet_A[null]");
        v.VerifyWin32Err(DNS::InvokeDnsModifyRecordsInSet_UTF8(nullptr, nullptr, 0U, BogusHandle(), nullptr, nullptr), "DnsModifyRecordsInSet_UTF8[null]");
        v.VerifyWin32Err(DNS::InvokeDnsModifyRecordsInSet_W(nullptr, nullptr, 0U, BogusHandle(), nullptr, nullptr), "DnsModifyRecordsInSet_W[null]");
        v.VerifyWin32Err(DNS::InvokeDnsReplaceRecordSetA(nullptr, 0U, BogusHandle(), nullptr, nullptr), "DnsReplaceRecordSetA[null]");
        v.VerifyWin32Err(DNS::InvokeDnsReplaceRecordSetUTF8(nullptr, 0U, BogusHandle(), nullptr, nullptr), "DnsReplaceRecordSetUTF8[null]");
        v.VerifyWin32Err(DNS::InvokeDnsReplaceRecordSetW(nullptr, 0U, BogusHandle(), nullptr, nullptr), "DnsReplaceRecordSetW[null]");

        std::array<std::uint64_t, 8U> zeroCert{};
        {
            const auto isAcceptableZtStatus = [](const auto& r) noexcept -> bool {
                if (!r.has_value()) { return r.error().code == CbNt::LoadErrorCode::ExportNotFound; }
                const auto v64 = static_cast<std::uint64_t>(*r);
                return v64 == 0ULL || v64 == 5ULL || v64 == 50ULL || v64 == 87ULL || v64 == 120ULL
                    || v64 == 1060ULL || v64 == 1062ULL || v64 == 1722ULL || v64 == 1753ULL
                    || (v64 & 0x80000000ULL) != 0ULL;
            };
            const auto rZt1 = DNS::InvokeDnsZtHelperProcessClientCerts(0U, 0U);
            v.VerifyCond(isAcceptableZtStatus(rZt1), "DnsZtHelperProcessClientCerts[zero]");
            const auto rZt2 = DNS::InvokeDnsZtHelperProcessClientCerts(0x7FFF0001U, std::bit_cast<std::uintptr_t>(zeroCert.data()));
            v.VerifyCond(isAcceptableZtStatus(rZt2), "DnsZtHelperProcessClientCerts[bogus]");
        }
    }

    return v.ExitCode();
}

const Fix::ChildSpecRegistrar g_regRaiiDnsIsolated(
    "raii_netdns_dnsapi_isolated",
    &ChildRaiiDnsGlobalAndRestrictedMutators);

} // namespace

// ============================================================================
// 1. DnsApi: Offline Wire Packets, Record Lifecycle, Names, & NO_WIRE Queries
// ============================================================================
TEST(Func_Raii_NetDns_DnsApi, WirePacketsRecordsNamesAndLocalhostQueries)
{
    Fix::ScopedWinsock wsa;
    ASSERT_TRUE(wsa.Valid());
    {
        // One-time warm-up of lazy dnsapi/rpcrt4 process handles so isolated/shuffled runs measure true test delta.
        void* warmRec = nullptr;
        if (const auto rWarm = DNS::InvokeDnsQuery_W(L"localhost", kDnsTypeA, kDnsQueryNoWire, nullptr, &warmRec, nullptr); rWarm.has_value() && *rWarm == 0 && warmRec != nullptr)
        {
            static_cast<void>(DNS::InvokeDnsRecordListFree(warmRec, kDnsFreeRecordList));
        }
    }
    Fix::ScopedHandleLeakGuard leakGuard{};

    // A. DnsGlobals data export presence & pointer identity consistency
    {
        const auto dgData = DNS::ResolveDnsGlobalsData();
        const auto dgAddr = DNS::ResolveDnsGlobalsAddress();
        ASSERT_TRUE(dgData.has_value());
        ASSERT_TRUE(dgAddr.has_value());
        EXPECT_NE(*dgData, nullptr);
        EXPECT_EQ(*dgData, static_cast<const void*>(*dgAddr));
    }

    // B. Heap allocator round-trip: DnsApiAlloc -> DnsApiRealloc -> DnsApiFree
    {
        const auto p1Res = DNS::InvokeDnsApiAlloc(32U);
        ASSERT_TRUE(p1Res.has_value());
        ASSERT_NE(*p1Res, nullptr);
        const auto p2Res = DNS::InvokeDnsApiRealloc(*p1Res, 128U);
        ASSERT_TRUE(p2Res.has_value());
        ASSERT_NE(*p2Res, nullptr);
        ExpectVoidOk(DNS::InvokeDnsApiFree(*p2Res), "DnsApiFree[reallocated]");
        ExpectPtrNull(DNS::InvokeDnsApiRealloc(nullptr, 0U), "DnsApiRealloc[null_zero]");
    }

    // C. Two-phase buffer sizing for DnsWriteQuestionToBuffer_W & _UTF8
    {
        std::uint32_t reqLenW = 4U;
        std::array<std::uint8_t, 4U> tinyW{};
        ExpectBoolFalse(DNS::InvokeDnsWriteQuestionToBuffer_W(tinyW.data(), &reqLenW, L"localhost", kDnsTypeA, 0x1234U, 1), "DnsWriteQuestionToBuffer_W[size_query]");
        ASSERT_GT(reqLenW, 4U);
        std::vector<std::uint8_t> bufW(reqLenW + 32U, 0U);
        std::uint32_t capW = static_cast<std::uint32_t>(bufW.size());
        ExpectBoolTrue(DNS::InvokeDnsWriteQuestionToBuffer_W(bufW.data(), &capW, L"localhost", kDnsTypeA, 0x1234U, 1), "DnsWriteQuestionToBuffer_W[fill_rd1]");
        capW = static_cast<std::uint32_t>(bufW.size());
        ExpectBoolTrue(DNS::InvokeDnsWriteQuestionToBuffer_W(bufW.data(), &capW, L"localhost", kDnsTypeA, 0x1235U, 0), "DnsWriteQuestionToBuffer_W[fill_rd0]");

        std::uint32_t reqLenU = 4U;
        std::array<std::uint8_t, 4U> tinyU{};
        ExpectBoolFalse(DNS::InvokeDnsWriteQuestionToBuffer_UTF8(tinyU.data(), &reqLenU, "localhost", kDnsTypeA, 0x2234U, 1), "DnsWriteQuestionToBuffer_UTF8[size_query]");
        ASSERT_GT(reqLenU, 4U);
        std::vector<std::uint8_t> bufU(reqLenU + 32U, 0U);
        std::uint32_t capU = static_cast<std::uint32_t>(bufU.size());
        ExpectBoolTrue(DNS::InvokeDnsWriteQuestionToBuffer_UTF8(bufU.data(), &capU, "localhost", kDnsTypeA, 0x2234U, 1), "DnsWriteQuestionToBuffer_UTF8[fill_rd1]");
        capU = static_cast<std::uint32_t>(bufU.size());
        ExpectBoolTrue(DNS::InvokeDnsWriteQuestionToBuffer_UTF8(bufU.data(), &capU, "localhost", kDnsTypeA, 0x2235U, 0), "DnsWriteQuestionToBuffer_UTF8[fill_rd0]");
    }

    // D. Real offline DNS wire response extraction: DnsExtractRecordsFromMessage_W & _UTF8 + DnsRecordListFree
    {
        auto wire = BuildLocalhostWireResponse();
        void* extractedW = nullptr;
        ExpectWin32Ok(
            DNS::InvokeDnsExtractRecordsFromMessage_W(wire.data(), static_cast<std::uint16_t>(wire.size()), &extractedW),
            "DnsExtractRecordsFromMessage_W[live]");
        ASSERT_NE(extractedW, nullptr);
        ExpectVoidOk(DNS::InvokeDnsRecordListFree(extractedW, kDnsFreeRecordList), "DnsRecordListFree[extractedW]");
        ExpectWin32Err(DNS::InvokeDnsExtractRecordsFromMessage_W(nullptr, 0U, nullptr), "DnsExtractRecordsFromMessage_W[null]");

        void* extractedU = nullptr;
        ExpectWin32Ok(
            DNS::InvokeDnsExtractRecordsFromMessage_UTF8(wire.data(), static_cast<std::uint16_t>(wire.size()), &extractedU),
            "DnsExtractRecordsFromMessage_UTF8[live]");
        ASSERT_NE(extractedU, nullptr);
        ExpectVoidOk(DNS::InvokeDnsRecordListFree(extractedU, kDnsFreeRecordList), "DnsRecordListFree[extractedU]");
        ExpectWin32Err(DNS::InvokeDnsExtractRecordsFromMessage_UTF8(nullptr, 0U, nullptr), "DnsExtractRecordsFromMessage_UTF8[null]");

        // Dns_ParseMessage & Dns_BuildPacket & Dns_FreeMsgBuf
        std::array<std::int64_t, 32U> parseOut{};
        ExpectWin32Err(DNS::InvokeDns_ParseMessage(parseOut.data(), 0U, 0, 0U, 0), "Dns_ParseMessage[null_msg_0]");
        ExpectWin32Err(DNS::InvokeDns_ParseMessage(parseOut.data(), 0U, 1, 1U, 0), "Dns_ParseMessage[null_msg_1]");

        char qName1[] = "localhost";
        const auto pkt1 = DNS::InvokeDns_BuildPacket(nullptr, 0, qName1, kDnsTypeA, nullptr, 0U, 0U);
        ASSERT_TRUE(pkt1.has_value());
        ASSERT_NE(*pkt1, std::uintptr_t{ 0U });
        ExpectVoidOk(DNS::InvokeDns_FreeMsgBuf(std::bit_cast<char*>(*pkt1)), "Dns_FreeMsgBuf[pkt1]");

        const auto pkt2 = DNS::InvokeDns_BuildPacket(nullptr, 0, nullptr, 0U, nullptr, 0U, 0U);
        ASSERT_TRUE(pkt2.has_value());
        ASSERT_NE(*pkt2, std::uintptr_t{ 0U });
        ExpectVoidOk(DNS::InvokeDns_FreeMsgBuf(std::bit_cast<char*>(*pkt2)), "Dns_FreeMsgBuf[pkt2]");

        ExpectVoidOk(DNS::InvokeDns_FreeMsgBuf(nullptr), "Dns_FreeMsgBuf[null]");
    }

    // E. Record Copy/Compare/Detach/IsFlat/Unmap/Build_W
    {
        LocalDnsRecordA srcRec{};
        srcRec.pName = "localhost";
        srcRec.wType = kDnsTypeA;
        srcRec.wDataLength = 4U;
        srcRec.dwTtl = 60U;
        srcRec.ipAddress = 0x0100007FU;

        // srcRec.pName is narrow UTF-8 ("localhost"); convert UTF-8 (2) -> Unicode (1) so copied records are valid Unicode DNS_RECORDs.
        const auto copyRes = DNS::InvokeDnsRecordCopyEx(&srcRec, 2U, 1U);
        ASSERT_TRUE(copyRes.has_value());
        ASSERT_NE(*copyRes, nullptr);
        void* const copyPtr = *copyRes;

        const auto setCopyRes = DNS::InvokeDnsRecordSetCopyEx(&srcRec, 2U, 1U);
        ASSERT_TRUE(setCopyRes.has_value());
        ASSERT_NE(*setCopyRes, nullptr);
        void* const setCopyPtr = *setCopyRes;

        void* diff1 = nullptr;
        void* diff2 = nullptr;
        ExpectBoolTrue(DNS::InvokeDnsRecordSetCompare(copyPtr, setCopyPtr, &diff1, &diff2), "DnsRecordSetCompare[equal]");
        ExpectBoolFalse(DNS::InvokeDnsRecordSetCompare(nullptr, nullptr, nullptr, nullptr), "DnsRecordSetCompare[null]");

        ExpectPtrNull(DNS::InvokeDnsRecordSetDetach(setCopyPtr), "DnsRecordSetDetach[single_rec]");
        ExpectPtrNull(DNS::InvokeDnsRecordSetDetach(nullptr), "DnsRecordSetDetach[null]");

        std::int32_t isFlat = -1;
        ExpectWin32Ok(DNS::InvokeDnsIsFlatRecord(copyPtr, 0ULL, &isFlat), "DnsIsFlatRecord[live]");
        ExpectWin32Err(DNS::InvokeDnsIsFlatRecord(nullptr, 0ULL, nullptr), "DnsIsFlatRecord[null]");

        ExpectValEq(DNS::InvokeDnsRecordListUnmapV4MappedAAAAInPlace(0U), 0ULL, "DnsRecordListUnmapV4MappedAAAAInPlace[null]");
        // dnsapi!DnsRecordCopyEx dereferences pRecord+0x14 without a null check; exercise UTF-8 -> UTF-8 live copy instead.
        const auto copyUtf8Res = DNS::InvokeDnsRecordCopyEx(&srcRec, 2U, 2U);
        ExpectPtrNonNull(copyUtf8Res, "DnsRecordCopyEx[utf8_to_utf8]");
        if (copyUtf8Res.has_value() && *copyUtf8Res != nullptr)
        {
            ExpectVoidOk(DNS::InvokeDnsRecordListFree(*copyUtf8Res, kDnsFreeRecordList), "DnsRecordListFree[copyUtf8]");
        }
        ExpectPtrNull(DNS::InvokeDnsRecordSetCopyEx(nullptr, 0U, 0U), "DnsRecordSetCopyEx[null]");

        ExpectVoidOk(DNS::InvokeDnsRecordListFree(copyPtr, kDnsFreeRecordList), "DnsRecordListFree[copy]");
        ExpectVoidOk(DNS::InvokeDnsRecordListFree(setCopyPtr, kDnsFreeRecordList), "DnsRecordListFree[setCopy]");

        ExpectPtrNull(DNS::InvokeDnsRecordBuild_W(0U, nullptr, 0U, 0, 0U, 0U, 0U), "DnsRecordBuild_W[null]");
        ExpectPtrNull(DNS::InvokeDnsRecordBuild_W(0U, L"localhost", 0U, 0, 0U, 1U, 0U), "DnsRecordBuild_W[invalid_type]");
    }

    // F. Name validation, comparison, IPv6 reverse, & DnsStringToAddress
    {
        ExpectWin32Ok(DNS::InvokeDnsValidateName_UTF8("localhost.local", 0U), "DnsValidateName_UTF8[valid_domain]");
        ExpectWin32Err(DNS::InvokeDnsValidateName_UTF8("", 0U), "DnsValidateName_UTF8[empty]");
        ExpectWin32Err(DNS::InvokeDnsValidateName_UTF8(nullptr, 1U), "DnsValidateName_UTF8[null]");

        ExpectValNe(DNS::InvokeDnsNameCompareEx_W(L"localhost", L"LOCALHOST", 0U), 0ULL, "DnsNameCompareEx_W[equal]");
        ExpectValEq(DNS::InvokeDnsNameCompareEx_W(L"a.local", L"b.local", 0U), 0ULL, "DnsNameCompareEx_W[diff]");
        ExpectValNe(DNS::InvokeDnsNameCompareEx_UTF8("localhost", "LOCALHOST", 0U), 0ULL, "DnsNameCompareEx_UTF8[equal]");
        ExpectValEq(DNS::InvokeDnsNameCompareEx_UTF8("a.local", "b.local", 0U), 0ULL, "DnsNameCompareEx_UTF8[diff]");

        const char* u1 = "localhost";
        const char* u2 = "LOCALHOST";
        const char* u3 = "other.local";
        ExpectBoolTrue(DNS::InvokeDnsNameCompare_UTF8(std::bit_cast<const wchar_t*>(u1), std::bit_cast<const wchar_t*>(u2)), "DnsNameCompare_UTF8[equal]");
        ExpectBoolFalse(DNS::InvokeDnsNameCompare_UTF8(std::bit_cast<const wchar_t*>(u1), std::bit_cast<const wchar_t*>(u3)), "DnsNameCompare_UTF8[diff]");

        GUID ip6Out{};
        ExpectBoolFalse(DNS::InvokeDnsIp6ReverseNameToAddressW(&ip6Out, L"not_a_reverse_name"), "DnsIp6ReverseNameToAddressW[invalid]");

        std::array<std::uint32_t, 16U> addrOut{};
        std::int32_t out1 = static_cast<std::int32_t>(addrOut.size() * sizeof(std::uint32_t));
        std::int32_t out2 = 0;
        ExpectBoolFalse(DNS::InvokeDnsStringToAddress(addrOut.data(), &out1, L"cbnt_invalid_addr_1", &out2, 0, 0), "DnsStringToAddress[invalid_ansi]");
        out1 = static_cast<std::int32_t>(addrOut.size() * sizeof(std::uint32_t));
        ExpectBoolFalse(DNS::InvokeDnsStringToAddress(addrOut.data(), &out1, L"cbnt_invalid_addr_2", &out2, 1, 0), "DnsStringToAddress[invalid_wide]");
    }

    // G. Offline NO_WIRE localhost queries (DnsQuery_A/W/UTF8) + DnsQueryEx/Raw/Cancel/Service/Multicast boundaries
    {
        void* recA = nullptr;
        const auto rQA = DNS::InvokeDnsQuery_A("localhost", kDnsTypeA, kDnsQueryNoWire, nullptr, &recA, nullptr);
        ASSERT_TRUE(rQA.has_value());
        EXPECT_TRUE(*rQA == 0 || *rQA == 9501 || *rQA == 9003);
        if (*rQA == 0 && recA != nullptr)
        {
            ExpectVoidOk(DNS::InvokeDnsRecordListFree(recA, kDnsFreeRecordList), "DnsRecordListFree[qA]");
        }
        ExpectWin32Err(DNS::InvokeDnsQuery_A("", 0xFFFFU, 0xFFFFFFFFU, nullptr, &recA, nullptr), "DnsQuery_A[invalid_opts]");

        void* recW = nullptr;
        const auto rQW = DNS::InvokeDnsQuery_W(L"localhost", kDnsTypeA, kDnsQueryNoWire, nullptr, &recW, nullptr);
        ASSERT_TRUE(rQW.has_value());
        EXPECT_TRUE(*rQW == 0 || *rQW == 9501 || *rQW == 9003);
        if (*rQW == 0 && recW != nullptr)
        {
            ExpectVoidOk(DNS::InvokeDnsRecordListFree(recW, kDnsFreeRecordList), "DnsRecordListFree[qW]");
        }
        ExpectWin32Err(DNS::InvokeDnsQuery_W(L"", 0xFFFFU, 0xFFFFFFFFU, nullptr, &recW, nullptr), "DnsQuery_W[invalid_opts]");

        void* recU = nullptr;
        const auto rQU = DNS::InvokeDnsQuery_UTF8("localhost", kDnsTypeA, kDnsQueryNoWire, nullptr, &recU, nullptr);
        ASSERT_TRUE(rQU.has_value());
        EXPECT_TRUE(*rQU == 0 || *rQU == 9501 || *rQU == 9003);
        if (*rQU == 0 && recU != nullptr)
        {
            ExpectVoidOk(DNS::InvokeDnsRecordListFree(recU, kDnsFreeRecordList), "DnsRecordListFree[qU]");
        }
        ExpectWin32Err(DNS::InvokeDnsQuery_UTF8("", 0xFFFFU, 0xFFFFFFFFU, nullptr, &recU, nullptr), "DnsQuery_UTF8[invalid_opts]");

        ExpectWin32Err(DNS::InvokeDnsQueryEx(nullptr, nullptr, nullptr), "DnsQueryEx[null]");
        ExpectWin32Err(DNS::InvokeDnsCancelQuery(nullptr), "DnsCancelQuery[null]");
        ExpectWin32Err(DNS::InvokeDnsQueryRaw(nullptr, nullptr), "DnsQueryRaw[null]");
        ExpectWin32Err(DNS::InvokeDnsCancelQueryRaw(nullptr), "DnsCancelQueryRaw[null]");
        ExpectVoidOk(DNS::InvokeDnsQueryRawResultFree(nullptr), "DnsQueryRawResultFree[null]");

        ExpectWin32Err(DNS::InvokeDnsStartMulticastQuery(nullptr, nullptr), "DnsStartMulticastQuery[null]");
        std::array<std::uint8_t, 64U> mcastReq{};
        std::array<std::uint8_t, 640U> mcastHandle{};
        ExpectWin32Err(DNS::InvokeDnsStartMulticastQuery(mcastReq.data(), mcastHandle.data()), "DnsStartMulticastQuery[invalid]");
        ExpectWin32Err(DNS::InvokeDnsStopMulticastQuery(nullptr), "DnsStopMulticastQuery[null]");

        // DNS-SD service construct/copy/free + browse/register/resolve negative boundaries
        std::uint32_t loIp4 = 0x0100007FU;
        const auto svcRes = DNS::InvokeDnsServiceConstructInstance(L"cbnt._http._tcp.local", L"localhost", &loIp4, nullptr, 8080U, 0U, 0U, 0U, nullptr, nullptr);
        ASSERT_TRUE(svcRes.has_value());
        ASSERT_NE(*svcRes, nullptr);
        const auto svcCopyRes = DNS::InvokeDnsServiceCopyInstance(*svcRes);
        ASSERT_TRUE(svcCopyRes.has_value());
        ASSERT_NE(*svcCopyRes, nullptr);
        ExpectVoidOk(DNS::InvokeDnsServiceFreeInstance(*svcCopyRes), "DnsServiceFreeInstance[copy]");
        ExpectVoidOk(DNS::InvokeDnsServiceFreeInstance(*svcRes), "DnsServiceFreeInstance[orig]");
        ExpectPtrNull(DNS::InvokeDnsServiceConstructInstance(nullptr, nullptr, nullptr, nullptr, 0U, 0U, 0U, 0U, nullptr, nullptr), "DnsServiceConstructInstance[null]");
        ExpectPtrNull(DNS::InvokeDnsServiceCopyInstance(nullptr), "DnsServiceCopyInstance[null]");

        ExpectWin32Err(DNS::InvokeDnsServiceBrowse(nullptr, nullptr), "DnsServiceBrowse[null]");
        ExpectWin32Err(DNS::InvokeDnsServiceBrowseCancel(nullptr), "DnsServiceBrowseCancel[null]");
        ExpectWin32Err(DNS::InvokeDnsServiceRegister(nullptr, nullptr), "DnsServiceRegister[null]");
        ExpectWin32Err(DNS::InvokeDnsServiceRegisterCancel(nullptr), "DnsServiceRegisterCancel[null]");
        ExpectWin32Err(DNS::InvokeDnsServiceDeRegister(nullptr, nullptr), "DnsServiceDeRegister[null]");
        ExpectWin32Err(DNS::InvokeDnsServiceResolve(nullptr, nullptr), "DnsServiceResolve[null]");
        ExpectWin32Err(DNS::InvokeDnsServiceResolveCancel(nullptr), "DnsServiceResolveCancel[null]");
    }

    EXPECT_LE(leakGuard.DeltaHandles(), 32);
}

// ============================================================================
// 2. DnsApi: NetInfo, Read-Only Cache/Config/NRPT/Proxy/ZT, & QueryBlob/Socket
// ============================================================================
TEST(Func_Raii_NetDns_DnsApi, NetInfoCacheConfigNrptProxyAndSocketHelpers)
{
    Fix::ScopedWinsock wsa;
    ASSERT_TRUE(wsa.Valid());
    Fix::ScopedHandleLeakGuard leakGuard{};

    // A. Live NetInfo_BuildEx -> NetInfo_Copy -> NetInfo_CopyNetworkIndex -> NetInfo_* queries -> NetInfo_Free
    {
        void* netInfo = nullptr;
        const auto rBuild = DNS::InvokeNetInfo_BuildEx(0U, nullptr, &netInfo);
        ASSERT_TRUE(rBuild.has_value());
        if (*rBuild == 0 && netInfo != nullptr)
        {
            const auto rCopy = DNS::InvokeNetInfo_Copy(static_cast<void**>(netInfo));
            ASSERT_TRUE(rCopy.has_value());
            if (*rCopy != nullptr)
            {
                ExpectVoidOk(DNS::InvokeNetInfo_Free(*rCopy), "NetInfo_Free[copy]");
            }
            const auto rCopyIdx = DNS::InvokeNetInfo_CopyNetworkIndex(static_cast<void**>(netInfo), 0);
            ASSERT_TRUE(rCopyIdx.has_value());
            if (*rCopyIdx != nullptr)
            {
                ExpectVoidOk(DNS::InvokeNetInfo_Free(*rCopyIdx), "NetInfo_Free[copyIdx]");
            }
            const auto rIfIdx = DNS::InvokeNetInfo_GetAdapterByInterfaceIndex(netInfo, 1U, 0);
            ASSERT_TRUE(rIfIdx.has_value());
            EXPECT_GE(*rIfIdx, -1);

            const auto rByName = DNS::InvokeNetInfo_GetAdapterByName(static_cast<void**>(netInfo), L"cbnt_nonexistent_adapter");
            ASSERT_TRUE(rByName.has_value());
            EXPECT_EQ(*rByName, 0);

            const auto rIsAddr = DNS::InvokeNetInfo_IsAddrConfig(static_cast<void**>(netInfo), 2);
            ASSERT_TRUE(rIsAddr.has_value());
            EXPECT_LE(*rIsAddr, 1);

            ExpectVoidOk(DNS::InvokeNetInfo_Free(netInfo), "NetInfo_Free[orig]");
        }

        // Negative null/empty boundaries for all NetInfo_* functions
        ExpectPtrNull(DNS::InvokeNetInfo_Copy(nullptr), "NetInfo_Copy[null]");
        std::array<void*, 32U> zeroNiPtrs{};
        ExpectPtrNull(DNS::InvokeNetInfo_Copy(zeroNiPtrs.data()), "NetInfo_Copy[zero]");
        ExpectPtrNull(DNS::InvokeNetInfo_CopyNetworkIndex(nullptr, 1), "NetInfo_CopyNetworkIndex[null]");
        ExpectPtrNull(DNS::InvokeNetInfo_CopyNetworkIndex(zeroNiPtrs.data(), 1), "NetInfo_CopyNetworkIndex[zero]");

        std::array<std::uint8_t, 512U> zeroNiBuf{};
        const auto rPerNet = DNS::InvokeNetInfo_CreatePerNetworkNetinfo(nullptr, zeroNiBuf.data());
        ASSERT_TRUE(rPerNet.has_value());
        EXPECT_TRUE(*rPerNet == 0U || *rPerNet == 87U || *rPerNet == 120U || *rPerNet == 9852U);

        ExpectValEq(DNS::InvokeNetInfo_GetAdapterByInterfaceIndex(zeroNiBuf.data(), 0U, 0), 0ULL, "NetInfo_GetAdapterByInterfaceIndex[zero]");
        ExpectValEq(DNS::InvokeNetInfo_GetAdapterByName(nullptr, L"cbnt_nonexistent_adapter"), 0ULL, "NetInfo_GetAdapterByName[null]");
        ExpectBoolFalse(DNS::InvokeNetInfo_IsAddrConfig(zeroNiPtrs.data(), 1), "NetInfo_IsAddrConfig[type_a_zero]");
        ExpectBoolFalse(DNS::InvokeNetInfo_IsAddrConfig(nullptr, 0), "NetInfo_IsAddrConfig[null]");
    }

    // B. Read-only Config, Cache, AppSettings, NRPT, Policy, Proxy, WellKnown, & ZT free helpers
    {
        // DnsGetCacheDataTable (NEVER pass nullptr — AVs on Build 26340!) & DnsGetCacheDataTableEx
        std::uint64_t cacheHead = 0U;
        const auto rCache = DNS::InvokeDnsGetCacheDataTable(&cacheHead);
        ASSERT_TRUE(rCache.has_value());
        EXPECT_LE(*rCache, 1U);
        if (*rCache != 0U && cacheHead != 0U)
        {
            FreeDnsCacheTableEntries(static_cast<std::uintptr_t>(cacheHead));
        }

        void* cacheExHead = nullptr;
        const auto rCacheExNull = DNS::InvokeDnsGetCacheDataTableEx(0ULL, nullptr);
        ASSERT_TRUE(rCacheExNull.has_value());
        EXPECT_TRUE(*rCacheExNull == 0U || *rCacheExNull == 87U || *rCacheExNull == 120U);
        const auto rCacheEx = DNS::InvokeDnsGetCacheDataTableEx(0ULL, &cacheExHead);
        ASSERT_TRUE(rCacheEx.has_value());
        EXPECT_TRUE(*rCacheEx == 0U || *rCacheEx == 1U || *rCacheEx == 87U || *rCacheEx == 120U);
        if (cacheExHead != nullptr)
        {
            FreeDnsCacheTableEntries(std::bit_cast<std::uintptr_t>(cacheExHead));
        }

        // DnsGetCacheRecords (drop_to_0!)
        void* cacheRecs = nullptr;
        ExpectWin32Err(DNS::InvokeDnsGetCacheRecords(0ULL, nullptr), "DnsGetCacheRecords[null]");
        const auto rCacheRecs = DNS::InvokeDnsGetCacheRecords(1ULL, &cacheRecs);
        ASSERT_TRUE(rCacheRecs.has_value());
        EXPECT_TRUE(*rCacheRecs == 0U || *rCacheRecs == 87U);
        if (*rCacheRecs == 0U && cacheRecs != nullptr)
        {
            ExpectVoidOk(DNS::InvokeDnsRecordListFree(cacheRecs, kDnsFreeRecordList), "DnsRecordListFree[cacheRecs]");
        }

        // DnsGetApplicationSettings (drop_to_0!)
        std::uint32_t appVer = 0U;
        std::uint64_t appFlags = 0U;
        ExpectWin32Ok(DNS::InvokeDnsGetApplicationSettings(&appVer, &appFlags, 0U), "DnsGetApplicationSettings[live]");
        ExpectWin32Err(DNS::InvokeDnsGetApplicationSettings(nullptr, nullptr, 0U), "DnsGetApplicationSettings[null]");

        // DnsGetPrimaryDomainName_A, DnsQueryConfigDword, DnsQueryConfigAllocEx, DnsIsZtEnabled, Util_IsRunningOnXboxOne
        const auto rPdn = DNS::InvokeDnsGetPrimaryDomainName_A();
        ASSERT_TRUE(rPdn.has_value());
        const std::uintptr_t pdnBits = *rPdn;
        EXPECT_TRUE(*rPdn == 0U || std::strlen(std::bit_cast<const char*>(*rPdn)) > 0U);
        if (pdnBits != 0U)
        {
            ExpectVoidOk(DNS::InvokeDnsApiFree(std::bit_cast<void*>(pdnBits)), "DnsApiFree[pdn]");
        }
        ExpectValEq(DNS::InvokeDnsQueryConfigDword(0U, nullptr), 0ULL, "DnsQueryConfigDword[null]");
        ExpectValEq(DNS::InvokeDnsQueryConfigAllocEx(0xFFFFFFFFU, L"", 0U), 0ULL, "DnsQueryConfigAllocEx[invalid]");
        ExpectValEq(DNS::InvokeDnsIsZtEnabled(), 0ULL, "DnsIsZtEnabled[check]");
        ExpectValEq(DNS::InvokeUtil_IsRunningOnXboxOne(), 0ULL, "Util_IsRunningOnXboxOne[check]");

        // DnsGetNrptRuleNamesList + DnsFreeNrptRuleNamesList (drop_to_0 + extra_drop_to_1_w32_only!) + DnsGetNrptRule (drop_to_0!)
        std::uint64_t nrptList = 0U;
        std::uint32_t nrptCount = 0U;
        ExpectWin32Ok(DNS::InvokeDnsGetNrptRuleNamesList(&nrptList, &nrptCount), "DnsGetNrptRuleNamesList[live]");
        void* nrptPtr = std::bit_cast<void*>(static_cast<std::uintptr_t>(nrptList));
        const std::uint32_t freeNrptCount = (nrptPtr != nullptr) ? nrptCount : 0U;
        ExpectVoidOk(DNS::InvokeDnsFreeNrptRuleNamesList(&nrptPtr, freeNrptCount), "DnsFreeNrptRuleNamesList[live]");
        EXPECT_EQ(nrptPtr, nullptr);
        ExpectVoidOk(DNS::InvokeDnsFreeNrptRuleNamesList(nullptr, 0U), "DnsFreeNrptRuleNamesList[null_0]");
        ExpectVoidOk(DNS::InvokeDnsFreeNrptRuleNamesList(nullptr, 1U), "DnsFreeNrptRuleNamesList[null_1]");
        ExpectWin32Err(DNS::InvokeDnsGetNrptRuleNamesList(nullptr, nullptr), "DnsGetNrptRuleNamesList[null]");

        std::array<std::uint8_t, 128U> nrptBuf{};
        ExpectWin32Err(DNS::InvokeDnsGetNrptRule(nullptr, nullptr), "DnsGetNrptRule[null]");
        ExpectWin32Err(DNS::InvokeDnsGetNrptRule(L"CbntNonexistentNrptRule", nrptBuf.data()), "DnsGetNrptRule[missing]");

        // DnsGetPolicyTableInfo (drop_to_0!) & DnsGetPolicyTableInfoPrivate (ambiguous!)
        std::uint64_t polOut64 = 0U;
        std::int32_t polOutInt = 0;
        ExpectWin32Err(DNS::InvokeDnsGetPolicyTableInfo(nullptr, 0, nullptr, nullptr), "DnsGetPolicyTableInfo[null]");
        ExpectWin32Err(DNS::InvokeDnsGetPolicyTableInfo(L"cbnt-nonexistent.invalid", 0, &polOut64, &polOutInt), "DnsGetPolicyTableInfo[missing]");

        {
            const auto rPolPriv = DNS::InvokeDnsGetPolicyTableInfoPrivate(nullptr, '\0', nullptr, nullptr);
            ASSERT_TRUE(rPolPriv.has_value());
            EXPECT_TRUE(*rPolPriv == 0U || *rPolPriv == 87U || *rPolPriv == 120U);
        }

        // DnsConnectionGetNameList/FreeNameList, GetProxyList/FreeProxyList, GetProxyInfo/FreeProxyInfo, GetProxyInfoForHostUrl/Ex
        LocalDnsNameList dnl{};
        ExpectWin32Ok(DNS::InvokeDnsConnectionGetNameList(&dnl), "DnsConnectionGetNameList[live]");
        ExpectVoidOk(DNS::InvokeDnsConnectionFreeNameList(&dnl), "DnsConnectionFreeNameList[live]");
        ExpectVoidOk(DNS::InvokeDnsConnectionFreeNameList(nullptr), "DnsConnectionFreeNameList[null]");

        LocalDnsProxyList dpl{};
        ExpectWin32Ok(DNS::InvokeDnsConnectionGetProxyList(L"CbntNonexistentConn", &dpl), "DnsConnectionGetProxyList[live]");
        ExpectVoidOk(DNS::InvokeDnsConnectionFreeProxyList(&dpl), "DnsConnectionFreeProxyList[live]");
        ExpectVoidOk(DNS::InvokeDnsConnectionFreeProxyList(nullptr), "DnsConnectionFreeProxyList[null]");

        std::array<std::uint8_t, 256U> dpiBuf{};
        ExpectWin32Err(DNS::InvokeDnsConnectionGetProxyInfo(nullptr, 0U, nullptr), "DnsConnectionGetProxyInfo[null]");
        ExpectVoidOk(DNS::InvokeDnsConnectionFreeProxyInfo(nullptr), "DnsConnectionFreeProxyInfo[null]");
        ExpectVoidOk(DNS::InvokeDnsConnectionFreeProxyInfo(dpiBuf.data()), "DnsConnectionFreeProxyInfo[empty]");
        ExpectVoidOk(DNS::InvokeDnsConnectionFreeProxyInfoEx(nullptr), "DnsConnectionFreeProxyInfoEx[null]");

        std::array<std::uint8_t, 64U> selCtx{};
        std::array<std::uint8_t, 256U> hostProxyOut{};
        ExpectWin32Err(DNS::InvokeDnsConnectionGetProxyInfoForHostUrl(nullptr, nullptr, 0U, 0U, nullptr), "DnsConnectionGetProxyInfoForHostUrl[null]");
        ExpectWin32Err(DNS::InvokeDnsConnectionGetProxyInfoForHostUrl(L"http://cbnt.invalid/", selCtx.data(), 64U, 0x41U, hostProxyOut.data()), "DnsConnectionGetProxyInfoForHostUrl[missing]");

        std::array<wchar_t, 32U> hostUrlBuf{};
        std::array<std::uint16_t, 16U> outWords{};
        ExpectWin32Err(DNS::InvokeDnsConnectionGetProxyInfoForHostUrlEx(nullptr, nullptr, 0U, 0U, nullptr, nullptr), "DnsConnectionGetProxyInfoForHostUrlEx[null]");
        ExpectWin32Err(DNS::InvokeDnsConnectionGetProxyInfoForHostUrlEx(hostUrlBuf.data(), selCtx.data(), 64U, 0x41U, outWords.data(), hostProxyOut.data()), "DnsConnectionGetProxyInfoForHostUrlEx[missing]");

        ExpectWin32Err(DNS::InvokeDnsGetProxyInformation(L"cbnt.invalid", nullptr, nullptr, nullptr, nullptr), "DnsGetProxyInformation[null]");
        ExpectWin32Err(DNS::InvokeDnsGetProxyInformationEx(L"cbnt.invalid", 0ULL, nullptr, nullptr, nullptr, nullptr), "DnsGetProxyInformationEx[null]");

        // DnsGetDdrInfo (drop_to_0!), DnsGetDdrInfoCancel, DnsResolverQueryHvsi (drop_to_0!)
        std::array<wchar_t, 32U> ddrBuf{};
        std::array<std::uint32_t, 64U> ddrParam{};
        ddrParam[0] = 256U;
        ExpectWin32Err(DNS::InvokeDnsGetDdrInfo(nullptr, nullptr, nullptr), "DnsGetDdrInfo[null]");
        ExpectWin32Err(DNS::InvokeDnsGetDdrInfo(ddrBuf.data(), ddrParam.data(), BogusVoidPtr()), "DnsGetDdrInfo[invalid]");
        ExpectWin32Err(DNS::InvokeDnsGetDdrInfoCancel(nullptr), "DnsGetDdrInfoCancel[null]");

        ExpectWin32Err(DNS::InvokeDnsResolverQueryHvsi(nullptr, 0U, 0, 0, 0, 0U, 0U, 0U), "DnsResolverQueryHvsi[null]");
        ExpectWin32Err(DNS::InvokeDnsResolverQueryHvsi(L"", 0U, 0, 0, 0, 0U, 0U, 0U), "DnsResolverQueryHvsi[empty]");

        // Well-known / custom / network / adapter / ZT / policy / Reg_FreeUpdateInfo free helpers
        ExpectWin32Err(DNS::InvokeDnsGetSettings(0U), "DnsGetSettings[null]");
        std::array<std::uint64_t, 8U> wkPropOut{};
        ExpectWin32Err(DNS::InvokeDnsGetWellKnownServerProperty(0U, 0, wkPropOut.data()), "DnsGetWellKnownServerProperty[null_0]");
        ExpectWin32Err(DNS::InvokeDnsGetWellKnownServerProperty(0U, 1, wkPropOut.data()), "DnsGetWellKnownServerProperty[null_1]");
        ExpectWin32Err(DNS::InvokeDnsGetWellKnownServers(0ULL, nullptr, nullptr), "DnsGetWellKnownServers[null]");

        void* dummyFreePtr = nullptr;
        ExpectValEq(DNS::InvokeDnsFreeCustomServers(nullptr, nullptr), 0ULL, "DnsFreeCustomServers[null]");
        ExpectValEq(DNS::InvokeDnsFreeCustomServers(nullptr, &dummyFreePtr), 0ULL, "DnsFreeCustomServers[null_cnt]");
        ExpectVoidOk(DNS::InvokeDnsFreeNetworkServers(nullptr, nullptr), "DnsFreeNetworkServers[null]");
        ExpectVoidOk(DNS::InvokeDnsFreeNetworkServers(nullptr, &dummyFreePtr), "DnsFreeNetworkServers[null_cnt]");
        ExpectVoidOk(DNS::InvokeDnsFreeAdaptersInfo(0U, nullptr), "DnsFreeAdaptersInfo[0]");
        ExpectVoidOk(DNS::InvokeDnsFreeAdaptersInfo(1U, nullptr), "DnsFreeAdaptersInfo[1]");
        ExpectVoidOk(DNS::InvokeDnsFreeNrptRule(0U), "DnsFreeNrptRule[null]");
        ExpectVoidOk(DNS::InvokeDnsFreePolicyConfig(0U), "DnsFreePolicyConfig[null]");
        ExpectVoidOk(DNS::InvokeDnsFreeWellKnownServerProperty(nullptr), "DnsFreeWellKnownServerProperty[null]");
        ExpectVoidOk(DNS::InvokeDnsFreeWellKnownServerPropertyEx(nullptr, 0), "DnsFreeWellKnownServerPropertyEx[0]");
        ExpectVoidOk(DNS::InvokeDnsFreeWellKnownServerPropertyEx(nullptr, 1), "DnsFreeWellKnownServerPropertyEx[1]");
        ExpectVoidOk(DNS::InvokeDnsFreeWellKnownServers(0U, nullptr), "DnsFreeWellKnownServers[0]");
        ExpectVoidOk(DNS::InvokeDnsFreeWellKnownServers(1U, nullptr), "DnsFreeWellKnownServers[1]");
        ExpectVoidOk(DNS::InvokeDnsFreeZtClientCertConfig(nullptr), "DnsFreeZtClientCertConfig[null]");
        ExpectVoidOk(DNS::InvokeDnsFreeZtConfig(nullptr), "DnsFreeZtConfig[null]");
        ExpectVoidOk(DNS::InvokeDnsFreeZtRules(0U, nullptr), "DnsFreeZtRules[0]");
        ExpectVoidOk(DNS::InvokeDnsFreeZtRules(1U, nullptr), "DnsFreeZtRules[1]");
        ExpectVoidOk(DNS::InvokeDnsFreeZtSettings(nullptr), "DnsFreeZtSettings[null]");
        ExpectVoidOk(DNS::InvokeDnsFreeZtTrustedCa(nullptr), "DnsFreeZtTrustedCa[null]");
        ExpectVoidOk(DNS::InvokeDnsFreeZtTrustedServers(0U, nullptr), "DnsFreeZtTrustedServers[0]");
        ExpectVoidOk(DNS::InvokeDnsFreeZtTrustedServers(1U, nullptr), "DnsFreeZtTrustedServers[1]");
        ExpectVoidOk(DNS::InvokeReg_FreeUpdateInfo(nullptr, 0), "Reg_FreeUpdateInfo[0]");
        ExpectVoidOk(DNS::InvokeReg_FreeUpdateInfo(nullptr, 1), "Reg_FreeUpdateInfo[1]");

        // Server validation offline boundaries
        ExpectWin32Err(DNS::InvokeDnsValidateServer_A(0U, L"", 0), "DnsValidateServer_A[null]");
        ExpectWin32Err(DNS::InvokeDnsValidateServer_W(0U, L"", 0), "DnsValidateServer_W[null]");
        ExpectWin32Err(DNS::InvokeDnsValidateServerArray_A(0U, L"", 0), "DnsValidateServerArray_A[null]");
        ExpectWin32Err(DNS::InvokeDnsValidateServerArray_W(0U, L"", 0), "DnsValidateServerArray_W[null]");
        ExpectWin32Err(DNS::InvokeDnsValidateServerStatus(nullptr, L"cbnt.invalid", nullptr), "DnsValidateServerStatus[null]");

        // Faz_AreServerListsInSameNameSpace (drop_to_0!)
        std::array<wchar_t, 32U> fazBuf{};
        std::array<std::uint8_t, 64U> fazList{};
        CbNt::Testing::ExpectBoolFlag(DNS::InvokeFaz_AreServerListsInSameNameSpace(fazBuf.data(), fazList.data(), fazList.data()), "Faz_AreServerListsInSameNameSpace[empty_1]");
        ExpectBoolFalse(DNS::InvokeFaz_AreServerListsInSameNameSpace(fazBuf.data(), nullptr, nullptr), "Faz_AreServerListsInSameNameSpace[empty_2]");
    }

    // C. AddRefQueryBlobEx / DeRefQueryBlobEx refcount round-trip + Query_InProcSetCompletion + Socket_Create / ClearMessageSockets
    {
        std::array<std::int32_t, 256U> qBlob{};
        qBlob[0] = 10; // refcount > 1 so DeRefQueryBlobEx never frees stack memory
        ExpectVoidOk(DNS::InvokeAddRefQueryBlobEx(qBlob.data(), "raii", 0U, 1), "AddRefQueryBlobEx[live]");
        ExpectVoidOk(DNS::InvokeDeRefQueryBlobEx(qBlob.data(), "raii", 0U, 1), "DeRefQueryBlobEx[live]");
        EXPECT_EQ(qBlob[0], 10);
        ExpectVoidOk(DNS::InvokeAddRefQueryBlobEx(nullptr, "raii", 0U, 0), "AddRefQueryBlobEx[null]");
        ExpectVoidOk(DNS::InvokeDeRefQueryBlobEx(nullptr, "raii", 0U, 0), "DeRefQueryBlobEx[null]");

        // Query_InProcSetCompletion writes flags at +0x308 (x64) / +0x24C (Win32); Socket_ClearMessageSockets writes +0xD8 (x64) / +0xB0 (Win32).
        std::vector<std::uint8_t> qCompBuf(2048U, 0U);
        ExpectVoidOk(DNS::InvokeQuery_InProcSetCompletion(qCompBuf.data()), "Query_InProcSetCompletion[zero]");

        std::vector<std::uint64_t> msgSockBuf(64U, 0U);
        ExpectVoidOk(DNS::InvokeSocket_ClearMessageSockets(msgSockBuf.data()), "Socket_ClearMessageSockets[zero]");

        const auto udpSockRes = DNS::InvokeSocket_Create(AF_INET, SOCK_DGRAM, nullptr, 0U, 0U);
        ASSERT_TRUE(udpSockRes.has_value());
        EXPECT_NE(*udpSockRes, kInvalidSock);
        if (*udpSockRes != 0U && *udpSockRes != kInvalidSock)
        {
            ExpectValEq(CbNt::Layers::Ws2_32::Invokeclosesocket(*udpSockRes), 0ULL, "closesocket[dns_udp]");
        }
        ExpectValEq(DNS::InvokeSocket_Create(0U, 0U, L"", 0U, 0U), 0ULL, "Socket_Create[invalid]");
    }

    EXPECT_LE(leakGuard.DeltaHandles(), 32);
}

// ============================================================================
// 3. Child-Isolated Low-IL DNS Global State & Policy/Config Mutators
// ============================================================================
TEST(Func_Raii_NetDns_DnsApi, ChildIsolatedDnsGlobalAndRestrictedMutators)
{
    const auto res = Fix::RunSelfChildProbe("raii_netdns_dnsapi_isolated", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut);
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}
