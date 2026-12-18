/// @file FuncCap2_Wave2_DnsDbgHelp.cpp
/// @brief Exercises DNS record classification, conversion and debugger helper calls.
///        Uses real RAII Winsock + DbgHelp symbol session on current process + loaded image,
///        live WinDbgExtensionDllInit extension dispatch in --child-exec, real DIA version probe,
///        and ScopedRestrictedThreadToken for privileged DNS configuration boundaries.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/DbgHelpExports.h>
#include <Layers/DnsApiExports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>
#include <TestHelpers.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace DNS = CbNt::Layers::DnsApi;
namespace DBG = CbNt::Layers::DbgHelp;
namespace Fix = CbNt::Testing;

// ============================================================================
// Child-isolated DnsApi global/service/winsock/policy workers
// ============================================================================
int ChildWave2DnsGlobalAndRestricted()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    Fix::ScopedWinsock wsa;
    if (!wsa.Valid())
    {
        return 10;
    }

    // Safe global / cache / adaptive-timeout / trace-reset / DHCP init-term APIs
    static_cast<void>(DNS::InvokeAdaptiveTimeout_ClearInterfaceSpecificConfiguration());
    static_cast<void>(DNS::InvokeAdaptiveTimeout_ResetAdaptiveTimeout());
    static_cast<void>(DNS::InvokeDelaySortDAServerlist());
    { const auto r = DNS::InvokeDnsAsyncRegisterTerm(); childVerify.VerifyCond(r.has_value() && (*r == 0U || *r == 120U), "DnsAsyncRegisterTerm"); }
    childVerify.VerifyValIn(DNS::InvokeDnsDhcpRegisterInit(), { 0ULL, 120ULL }, "InvokeDnsDhcpRegisterInit");
    childVerify.VerifyValIn(DNS::InvokeDnsDhcpRegisterTerm(), { 0ULL, 120ULL }, "InvokeDnsDhcpRegisterTerm");
    { const auto r = DNS::InvokeDnsDhcpSrvRegisterInitEx(nullptr, 0U, 0U); childVerify.VerifyCond(r.has_value() && (*r == 0 || *r == 120), "DnsDhcpSrvRegisterInitEx"); }
    childVerify.VerifyValIn(DNS::InvokeDnsDhcpSrvRegisterTerm(), { 0ULL, 120ULL }, "InvokeDnsDhcpSrvRegisterTerm");
    childVerify.VerifyBoolTrue(DNS::InvokeDnsFlushResolverCacheEntry_A("cbnt-nonexistent.invalid"), "InvokeDnsFlushResolverCacheEntry_A");
    childVerify.VerifyBoolTrue(DNS::InvokeDnsFlushResolverCacheEntry_UTF8("cbnt-nonexistent.invalid"), "InvokeDnsFlushResolverCacheEntry_UTF8");
    childVerify.VerifyBoolTrue(DNS::InvokeDnsFlushResolverCacheEntry_W(L"cbnt-nonexistent.invalid"), "InvokeDnsFlushResolverCacheEntry_W");
    childVerify.VerifyBoolTrue(DNS::InvokeDnsFlushResolverCache(), "InvokeDnsFlushResolverCache");
    { const auto r = DNS::InvokeDnsNotifyProxyConfigChangePrivate(); childVerify.VerifyCond(r.has_value() && (*r == 0 || *r == 120), "DnsNotifyProxyConfigChangePrivate"); }
    childVerify.VerifyValIn(DNS::InvokeDnsNotifyResolver(0, nullptr), { 0ULL, 120ULL }, "InvokeDnsNotifyResolver");
    childVerify.VerifyValIn(DNS::InvokeDnsNotifyResolverEx(0U, 0U, 0U, 0U), { 0ULL, 120ULL }, "InvokeDnsNotifyResolverEx");
    static_cast<void>(DNS::InvokeDnsUpdateCaptivePortalPresence(0U));
    { const auto r = DNS::InvokeDnsUpdateMachinePresence(); childVerify.VerifyCond(r.has_value() && (*r == 0U || *r == 120U), "DnsUpdateMachinePresence"); }
    childVerify.VerifyWin32Err(DNS::InvokeDnsZtNotifyDnscache(0U, nullptr, 0U), "InvokeDnsZtNotifyDnscache");
    static_cast<void>(DNS::InvokeFlushDnsPolicyUnreachableStatus());
    static_cast<void>(DNS::InvokeSecurity_ContextListTimeout(0));
    childVerify.VerifyValIn(DNS::InvokeTrace_Reset(), { 0ULL, 120ULL }, "InvokeTrace_Reset");
    { const auto r = DNS::InvokeDns_CacheServiceInit(); childVerify.VerifyCond(r.has_value() && (*r == 0U || *r == 120U), "Dns_CacheServiceInit"); }

    // Restricted-token configuration mutators (invalid/null args + Low-IL token -> zero host mutation)
    {
        Fix::ScopedRestrictedThreadToken restr;
        if (!restr.Active())
        {
            return 11;
        }
        GUID bogusGuid{ 0x11223344U, 0x5566U, 0x7788U, { 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x01U } };
        if (DNS::InvokeDnsConnectionSetPolicyEntries(0U, nullptr).value_or(0U) == 0U) return 12;
        childVerify.VerifyWin32Err(DNS::InvokeDnsConnectionSetPolicyEntriesPrivate(0U, nullptr, 0U), "DnsConnectionSetPolicyEntriesPrivate[null]");
        if (DNS::InvokeDnsDeleteWellKnownServerProperty(0U, 0).value_or(0U) == 0U) return 14;
        if (DNS::InvokeDnsSetWellKnownServerProperty(0U, 0, 0U).value_or(0U) == 0U) return 15;
        if (DNS::InvokeDnsSetInterfaceSettings(bogusGuid, nullptr).value_or(0U) == 0U) return 16;
        if (DNS::InvokeDnsSetSettings(0U).value_or(0U) == 0U) return 17;
    }

    // Socket/Winsock cleanup APIs are void no-op stubs (`ret 0`) on Build 26100
    // (leaving EAX/RAX untouched) and return 0/1/120 on Build 26340; verify clean
    // invocation with zero Win32 error side effects inside the isolated child.
    auto verifyVoidCleanupStub = [](const auto& res) -> bool {
        if (!res.has_value())
        {
            return false;
        }
        const DWORD gle = ::GetLastError();
        return (gle == 0U || gle == ERROR_CALL_NOT_IMPLEMENTED);
    };
    ::SetLastError(0U);
    if (!verifyVoidCleanupStub(DNS::InvokeSocket_CacheCleanup())) return 18;
    ::SetLastError(0U);
    if (!verifyVoidCleanupStub(DNS::InvokeSocket_CleanupWinsock())) return 19;
    ::SetLastError(0U);
    if (!verifyVoidCleanupStub(DNS::InvokeDns_CleanupWinsock())) return 20;
    return childVerify.ExitCode();
}

// ============================================================================
// Child-isolated DbgHelp WinDbg extension dispatch + interrupt/callback tests
// ============================================================================
std::atomic<std::uint32_t> g_windbgOutCalls{ 0U };

void __cdecl CbntExtOutput(const char*, ...) noexcept
{
    g_windbgOutCalls.fetch_add(1U, std::memory_order_relaxed);
}

std::uint64_t __stdcall CbntExtGetExpression(const char*) noexcept
{
    return 0ULL;
}

void __stdcall CbntExtGetSymbol(std::uint64_t, unsigned char* buf, std::uint64_t* disp) noexcept
{
    if (buf != nullptr) buf[0] = 0U;
    if (disp != nullptr) *disp = 0ULL;
}

std::uint32_t __stdcall CbntExtDisasm(std::uint64_t*, char* buf, std::uint32_t) noexcept
{
    if (buf != nullptr) buf[0] = '\0';
    return 0U;
}

std::uint32_t __stdcall CbntExtCheckControlC() noexcept
{
    return 1U;
}

std::uint32_t __stdcall CbntExtReadMemory(std::uint64_t, void*, std::uint32_t, std::uint32_t* read) noexcept
{
    if (read != nullptr) *read = 0U;
    return 0U;
}

std::uint32_t __stdcall CbntExtWriteMemory(std::uint64_t, const void*, std::uint32_t, std::uint32_t* written) noexcept
{
    if (written != nullptr) *written = 0U;
    return 0U;
}

std::uint32_t __stdcall CbntExtGetThreadContext(std::uint32_t, void*, std::uint32_t) noexcept
{
    return 0U;
}

std::uint32_t __stdcall CbntExtSetThreadContext(std::uint32_t, void*, std::uint32_t) noexcept
{
    return 0U;
}

std::uint32_t __stdcall CbntExtIoctl(std::uint16_t, void*, std::uint32_t) noexcept
{
    return 0U;
}

std::uint32_t __stdcall CbntExtStackTrace(std::uint64_t, std::uint64_t, std::uint64_t, void*, std::uint32_t) noexcept
{
    return 0U;
}

struct LocalWinDbgExtApis64
{
    std::uint32_t nSize;
    void(__cdecl* lpOutputRoutine)(const char*, ...);
    std::uint64_t(__stdcall* lpGetExpressionRoutine)(const char*);
    void(__stdcall* lpGetSymbolRoutine)(std::uint64_t, unsigned char*, std::uint64_t*);
    std::uint32_t(__stdcall* lpDisasmRoutine)(std::uint64_t*, char*, std::uint32_t);
    std::uint32_t(__stdcall* lpCheckControlCRoutine)();
    std::uint32_t(__stdcall* lpReadProcessMemoryRoutine)(std::uint64_t, void*, std::uint32_t, std::uint32_t*);
    std::uint32_t(__stdcall* lpWriteProcessMemoryRoutine)(std::uint64_t, const void*, std::uint32_t, std::uint32_t*);
    std::uint32_t(__stdcall* lpGetThreadContextRoutine)(std::uint32_t, void*, std::uint32_t);
    std::uint32_t(__stdcall* lpSetThreadContextRoutine)(std::uint32_t, void*, std::uint32_t);
    std::uint32_t(__stdcall* lpIoctlRoutine)(std::uint16_t, void*, std::uint32_t);
    std::uint32_t(__stdcall* lpStackTraceRoutine)(std::uint64_t, std::uint64_t, std::uint64_t, void*, std::uint32_t);
};

int ChildWave2DbgHelpExtensionsAndCallbacks()
{
    LocalWinDbgExtApis64 extApis{};
    extApis.nSize = static_cast<std::uint32_t>(sizeof(extApis));
    extApis.lpOutputRoutine = &CbntExtOutput;
    extApis.lpGetExpressionRoutine = &CbntExtGetExpression;
    extApis.lpGetSymbolRoutine = &CbntExtGetSymbol;
    extApis.lpDisasmRoutine = &CbntExtDisasm;
    extApis.lpCheckControlCRoutine = &CbntExtCheckControlC;
    extApis.lpReadProcessMemoryRoutine = &CbntExtReadMemory;
    extApis.lpWriteProcessMemoryRoutine = &CbntExtWriteMemory;
    extApis.lpGetThreadContextRoutine = &CbntExtGetThreadContext;
    extApis.lpSetThreadContextRoutine = &CbntExtSetThreadContext;
    extApis.lpIoctlRoutine = &CbntExtIoctl;
    extApis.lpStackTraceRoutine = &CbntExtStackTrace;

    g_windbgOutCalls.store(0U, std::memory_order_relaxed);
    if (!DBG::InvokeWinDbgExtensionDllInit(&extApis, 10U, 0U).has_value()) return 30;

    HANDLE hProc = ::GetCurrentProcess();
    HANDLE hThread = ::GetCurrentThread();
    static_cast<void>(DBG::Invoke_EFN_DumpImage(0ULL, 0U));
    static_cast<void>(DBG::Invokeblock(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokechksym(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokedh(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokefptr(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokehomedir(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokeinlinedbg(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokeitoldyouso(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokelmi(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokelminfo(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokelmsourcesinfo(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokeomap(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokeoptdbgdump(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokeoptdbgdumpaddr(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokesrcfiles(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokestack_force_ebp(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokestackdbg(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokesym(hProc, hThread, 0ULL, 0U, ""));
    static_cast<void>(DBG::Invokevc7fpo(hProc, hThread, 0ULL, 0U, ""));

    // Global interrupt & source-path callbacks in isolated child
    static_cast<void>(DBG::InvokeSetCheckUserInterruptShared(nullptr));
    static_cast<void>(DBG::InvokeSymRegisterGetSourcePathPartCallback(nullptr, nullptr));
    static_cast<void>(DBG::InvokeSymRegisterSourceFileUrlListCallback(nullptr, nullptr));

    return (g_windbgOutCalls.load(std::memory_order_relaxed) > 0U) ? 0 : 31;
}

const Fix::ChildSpecRegistrar g_regWave2Dns("wave2_dns_global_restricted", &ChildWave2DnsGlobalAndRestricted);
const Fix::ChildSpecRegistrar g_regWave2DbgExt("wave2_dbghelp_windbg_ext", &ChildWave2DbgHelpExtensionsAndCallbacks);

// ============================================================================
// 1. DnsApi (97 remaining) -> 100% callable Build 26100
// ============================================================================
TEST(Func_Cap2_Wave2, DnsApiCompleteRemaining)
{
    Fix::ScopedWinsock wsa;
    ASSERT_TRUE(wsa.Valid());

    GUID bogusGuid{ 0x22334455U, 0x6677U, 0x8899U, { 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x11U, 0x22U } };

    // A. Cancellation, Free, Query, RecordSet, Multicast, Service, UpdateTest, ValidateServer boundaries
    EXPECT_NE(DNS::InvokeDnsCancelQuery(nullptr).value_or(0), 0);
    EXPECT_NE(DNS::InvokeDnsCancelQueryRaw(nullptr).value_or(0), 0);
    EXPECT_NE(DNS::InvokeDnsGetDdrInfoCancel(nullptr).value_or(0U), 0U);

    std::array<std::uint8_t, 128> dhcpParams{};
    EXPECT_NE(DNS::InvokeDnsDhcpSrvRegisterHostAddrEx(std::bit_cast<std::uintptr_t>(dhcpParams.data())).value_or(0U), 0U);
    EXPECT_NE(DNS::InvokeDnsDhcpSrvRegisterHostNameEx({}, nullptr, 0U, 0U, nullptr, nullptr, nullptr, 0U, 0, 0, nullptr).value_or(0U), 0U);

    EXPECT_TRUE(DNS::InvokeDnsFreeAdaptersInfo(0U, nullptr).has_value());
    EXPECT_TRUE(DNS::InvokeDnsFreeZtRules(0U, nullptr).has_value());
    EXPECT_TRUE(DNS::InvokeDnsFreeZtTrustedServers(0U, nullptr).has_value());

    std::array<std::uint8_t, 128> ifSettingsBuf{};
    EXPECT_NE(DNS::InvokeDnsGetInterfaceSettings(bogusGuid, ifSettingsBuf.data()).value_or(0U), 0U);
    EXPECT_NE(DNS::InvokeDnsGetInterfaceSettingsInProc(bogusGuid, ifSettingsBuf.data()).value_or(0), 0);
    std::uint32_t netSrvCnt = 0U;
    void* netSrvs = nullptr;
    const auto rNetSrvs = DNS::InvokeDnsGetNetworkServers(bogusGuid, &netSrvCnt, &netSrvs);
    ASSERT_TRUE(rNetSrvs.has_value());
    EXPECT_LT(*rNetSrvs, 0x10000U);
    if (netSrvs != nullptr)
    {
        static_cast<void>(DNS::InvokeDnsApiFree(netSrvs));
    }

    struct LocalDnsProxyInfo
    {
        std::uint32_t version;
        std::uint32_t proxyInfoType;
        wchar_t* proxyName;
        wchar_t* proxyExceptions;
    };
    LocalDnsProxyInfo pInfo{};
    pInfo.version = 1U;
    const auto rPxy = DNS::InvokeDnsGetProxyInformation(L"localhost", &pInfo, nullptr, nullptr, nullptr);
    ASSERT_TRUE(rPxy.has_value());
    EXPECT_LT(*rPxy, 0x10000U);
    if (pInfo.proxyName != nullptr) static_cast<void>(DNS::InvokeDnsFreeProxyName(pInfo.proxyName));
    if (pInfo.proxyExceptions != nullptr) static_cast<void>(DNS::InvokeDnsFreeProxyName(pInfo.proxyExceptions));
    pInfo = {};
    pInfo.version = 1U;
    const auto rPxyEx = DNS::InvokeDnsGetProxyInformationEx(L"localhost", 0ULL, &pInfo, nullptr, nullptr, nullptr);
    ASSERT_TRUE(rPxyEx.has_value());
    EXPECT_LT(*rPxyEx, 0x10000U);
    if (pInfo.proxyName != nullptr) static_cast<void>(DNS::InvokeDnsFreeProxyName(pInfo.proxyName));
    if (pInfo.proxyExceptions != nullptr) static_cast<void>(DNS::InvokeDnsFreeProxyName(pInfo.proxyExceptions));

    struct LocalDnsSettings { std::uint32_t version; std::uint64_t flags; wchar_t* hostname; wchar_t* domain; wchar_t* searchList; std::uint32_t sdnsFlags; std::uint32_t pad; };
    LocalDnsSettings dnsCfg{};
    dnsCfg.version = 1U;
    CbNt::Testing::ExpectValEq(DNS::InvokeDnsGetSettings(std::bit_cast<std::uintptr_t>(&dnsCfg)), 0ULL, "InvokeDnsGetSettings");

    EXPECT_NE(DNS::InvokeDnsModifyRecordsInSet_A(nullptr, nullptr, 0U, nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(DNS::InvokeDnsModifyRecordsInSet_UTF8(nullptr, nullptr, 0U, nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(DNS::InvokeDnsModifyRecordsInSet_W(nullptr, nullptr, 0U, nullptr, nullptr, nullptr).value_or(0), 0);

    EXPECT_NE(DNS::InvokeDnsQueryEx(nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(DNS::InvokeDnsQueryRaw(nullptr, nullptr).value_or(0), 0);
    EXPECT_TRUE(DNS::InvokeDnsQueryRawResultFree(nullptr).has_value());

    EXPECT_NE(DNS::InvokeDnsReplaceRecordSetA(nullptr, 0U, nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(DNS::InvokeDnsReplaceRecordSetUTF8(nullptr, 0U, nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(DNS::InvokeDnsReplaceRecordSetW(nullptr, 0U, nullptr, nullptr, nullptr).value_or(0), 0);

    EXPECT_NE(DNS::InvokeDnsServiceBrowse(nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(DNS::InvokeDnsServiceBrowseCancel(nullptr).value_or(0), 0);
    EXPECT_NE(DNS::InvokeDnsServiceDeRegister(nullptr, nullptr).value_or(0U), 0U);
    EXPECT_NE(DNS::InvokeDnsServiceRegister(nullptr, nullptr).value_or(0U), 0U);
    EXPECT_NE(DNS::InvokeDnsServiceRegisterCancel(nullptr).value_or(0U), 0U);
    EXPECT_NE(DNS::InvokeDnsServiceResolve(nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(DNS::InvokeDnsServiceResolveCancel(nullptr).value_or(0), 0);
    EXPECT_NE(DNS::InvokeDnsStopMulticastQuery(nullptr).value_or(0), 0);

    EXPECT_TRUE(DNS::InvokeDnsTraceServerConfig(nullptr, 0, 0).has_value());
    EXPECT_NE(DNS::InvokeDnsUpdateTest_A(nullptr, nullptr, 0, nullptr).value_or(0U), 0U);
    EXPECT_NE(DNS::InvokeDnsUpdateTest_UTF8(nullptr, nullptr, 0, nullptr).value_or(0U), 0U);
    EXPECT_NE(DNS::InvokeDnsUpdateTest_W(nullptr, nullptr, 0, nullptr).value_or(0U), 0U);

    EXPECT_NE(DNS::InvokeDnsValidateServer_A(0U, nullptr, 0).value_or(0U), 0U);
    EXPECT_NE(DNS::InvokeDnsValidateServer_W(0U, nullptr, 0).value_or(0U), 0U);
    EXPECT_NE(DNS::InvokeDnsValidateServerArray_A(0U, nullptr, 0).value_or(0U), 0U);
    EXPECT_NE(DNS::InvokeDnsValidateServerArray_W(0U, nullptr, 0).value_or(0U), 0U);
    std::uint32_t srvSt = 0U;
    EXPECT_NE(DNS::InvokeDnsValidateServerStatus(nullptr, nullptr, &srvSt).value_or(0), 0);

    const auto builtPkt = DNS::InvokeDns_BuildPacket(nullptr, 0, nullptr, 0U, nullptr, 0U, 0U);
    ASSERT_TRUE(builtPkt.has_value());
    if (*builtPkt != 0U)
    {
        static_cast<void>(DNS::InvokeDnsApiFree(std::bit_cast<void*>(*builtPkt)));
    }
    std::array<std::int32_t, 512> localQBlob{};
    CbNt::Testing::ExpectValNe(DNS::InvokeLocal_GetRecordsForLocalNameEx(localQBlob.data(), 0, L"localhost", 0U, 0), 0ULL, "InvokeLocal_GetRecordsForLocalNameEx");

    // B. Real NetInfo_BuildEx -> live NetInfo_* suite -> NetInfo_Clean -> NetInfo_Free!
    void* netInfo = nullptr;
    const auto rNi = DNS::InvokeNetInfo_BuildEx(0U, nullptr, &netInfo);
    ASSERT_TRUE(rNi.has_value());
    EXPECT_EQ(*rNi == 0, netInfo != nullptr);
    if (netInfo != nullptr)
    {
        { const auto rTc = DNS::InvokeNetInfo_IsTcpipConfigChange(std::bit_cast<std::uintptr_t>(netInfo)); ASSERT_TRUE(rTc.has_value()); EXPECT_LE(*rTc, 1U); }
        CbNt::Testing::ExpectVoidOk(DNS::InvokeNetInfo_ResetServerPriorities(static_cast<void**>(netInfo), 0), "InvokeNetInfo_ResetServerPriorities");
        std::array<std::uint8_t, 64> addrBuf{};
        { const auto ai = DNS::InvokeNetInfo_GetAdapterByAddress(std::bit_cast<std::uintptr_t>(netInfo), addrBuf.data(), 0); ASSERT_TRUE(ai.has_value()) << "InvokeNetInfo_GetAdapterByAddress"; EXPECT_GE(*ai, -1); EXPECT_LT(*ai, 4096); }
        { const auto rUc = DNS::InvokeNetInfo_UpdateDnsInterfaceConfigChange(std::bit_cast<std::uintptr_t>(netInfo)); ASSERT_TRUE(rUc.has_value()); EXPECT_TRUE(*rUc == 0U || *rUc == 87U || *rUc == 120U); }
        std::int64_t npOut64 = 0LL;
        std::uint32_t npOut32 = 0U;
        { const auto rNp = DNS::InvokeNetInfo_UpdateNetworkProperties(0U, 0, 0, netInfo, 0U, &npOut64, &npOut32); ASSERT_TRUE(rNp.has_value()); EXPECT_TRUE(*rNp == 0U || *rNp == 87U || *rNp == 120U); }
        { const auto rSr = DNS::InvokeNetInfo_UpdateServerReachability(std::bit_cast<std::uintptr_t>(netInfo), 0U, nullptr); ASSERT_TRUE(rSr.has_value()); EXPECT_TRUE(*rSr == 0U || *rSr == 87U || *rSr == 120U); }
        CbNt::Testing::ExpectVoidOk(DNS::InvokeNetInfo_Clean(static_cast<void**>(netInfo), 0), "InvokeNetInfo_Clean");
        EXPECT_TRUE(DNS::InvokeNetInfo_Free(netInfo).has_value());
    }
    else
    {
        CbNt::Testing::ExpectBoolFalse(DNS::InvokeNetInfo_IsTcpipConfigChange(0U), "NetInfo_IsTcpipConfigChange[null]");
        CbNt::Testing::ExpectVoidOk(DNS::InvokeNetInfo_ResetServerPriorities(nullptr, 0), "InvokeNetInfo_ResetServerPriorities");
        { const auto ai = DNS::InvokeNetInfo_GetAdapterByAddress(0U, nullptr, 0); ASSERT_TRUE(ai.has_value()) << "InvokeNetInfo_GetAdapterByAddress"; EXPECT_GE(*ai, -1); EXPECT_LT(*ai, 4096); }
        { const auto rUc0 = DNS::InvokeNetInfo_UpdateDnsInterfaceConfigChange(0U); ASSERT_TRUE(rUc0.has_value()); EXPECT_TRUE(*rUc0 == 0U || *rUc0 == 87U || *rUc0 == 120U); }
        std::array<std::uint8_t, 256> dummyNi{};
        std::int64_t npOut64 = 0LL;
        std::uint32_t npOut32 = 0U;
        { const auto rNp0 = DNS::InvokeNetInfo_UpdateNetworkProperties(0U, 0, 0, dummyNi.data(), 0U, &npOut64, &npOut32); ASSERT_TRUE(rNp0.has_value()); EXPECT_TRUE(*rNp0 == 0U || *rNp0 == 87U || *rNp0 == 120U); }
        { const auto rSr0 = DNS::InvokeNetInfo_UpdateServerReachability(0U, 0U, nullptr); ASSERT_TRUE(rSr0.has_value()); EXPECT_TRUE(*rSr0 == 0U || *rSr0 == 87U || *rSr0 == 120U); }
        std::array<void*, 64> dummyNiPtrs{};
        CbNt::Testing::ExpectVoidOk(DNS::InvokeNetInfo_Clean(dummyNiPtrs.data(), 0), "InvokeNetInfo_Clean");
        EXPECT_TRUE(DNS::InvokeNetInfo_Free(nullptr).has_value());
    }

    // C. Query_*, Reg_*, Send_MessagePrivateEx, and real Socket_* UDP socket lifecycle!
    std::array<std::uint64_t, 256> dummyQBlob{};
    {
        auto* q32 = std::bit_cast<std::int32_t*>(dummyQBlob.data());
#if defined(_M_X64)
        constexpr std::size_t kCsIdx = 44U; // +0xB0 on x64 (verified in dnsapi!Query_CancelBroadcast)
#else
        constexpr std::size_t kCsIdx = 36U; // +0x90 on Win32 (verified in dnsapi!Query_CancelBroadcast)
#endif
        auto* qCs = std::bit_cast<LPCRITICAL_SECTION>(q32 + kCsIdx);
        ASSERT_NE(::InitializeCriticalSectionEx(qCs, 0U, CRITICAL_SECTION_NO_DEBUG_INFO), 0);
        const auto savedDbg = qCs->DebugInfo;
        q32[0] = 10;              // refcount > 1 so DeRefQueryBlobEx never frees stack memory
        q32[147] = 0x00020082;    // Win32 already-cancelled bits
        q32[148] = 0x00020082;
        q32[149] = 0x00020082;
        q32[196] = 0x00020082;    // x64 already-cancelled bits (bit 1, bit 7, bit 17)
        CbNt::Testing::ExpectValIn(DNS::InvokeQuery_Cancel(q32, 0, 0), { 0ULL, 120ULL }, "InvokeQuery_Cancel");
        if (qCs->DebugInfo == savedDbg)
        {
            ::DeleteCriticalSection(qCs);
        }
        dummyQBlob.fill(0ULL);
    }
    EXPECT_TRUE(DNS::InvokeQuery_InProcSetCompletion(std::bit_cast<void**>(dummyQBlob.data())).has_value());
    // Set query flags at +0xC0 (Win32), +0x100 (x64 Build 26100), and +0x108 (x64 Build 26340) to 0x4200
    // -> Query_Main cleanly rejects invalid flags before touching global lists!
    dummyQBlob[24] = 0x4200ULL;
    dummyQBlob[32] = 0x4200ULL;
    dummyQBlob[33] = 0x4200ULL;
    CbNt::Testing::ExpectValIn(DNS::InvokeQuery_Main(std::bit_cast<std::uint32_t*>(dummyQBlob.data())), { 0ULL, 120ULL }, "InvokeQuery_Main");
    dummyQBlob[24] = 0ULL;
    dummyQBlob[32] = 0ULL;
    dummyQBlob[33] = 0ULL;
    { const auto rRg = DNS::InvokeReg_ReadGlobalsEx(0U, nullptr); ASSERT_TRUE(rRg.has_value()); EXPECT_TRUE(*rRg == 0 || *rRg == 120); }
    std::array<std::uint64_t, 8> updInfoBuf{};
    CbNt::Testing::ExpectWin32Err(DNS::InvokeReg_ReadUpdateInfo(L"CbntNonexistentIf", updInfoBuf.data()), "InvokeReg_ReadUpdateInfo");
    std::array<std::uint8_t, 64> dummySa{};
    CbNt::Testing::ExpectValNe(DNS::InvokeSend_MessagePrivateEx(dummyQBlob.data(), dummySa.data(), 0U, 0), 0ULL, "InvokeSend_MessagePrivateEx");

    constexpr std::uintptr_t kInvalidSock = ~static_cast<std::uintptr_t>(0U);
    const std::uintptr_t udpSock = DNS::InvokeSocket_Create(2U /*AF_INET*/, 2U /*SOCK_DGRAM*/, nullptr, 0U, 0U).value_or(kInvalidSock);
    if (udpSock != 0U && udpSock != kInvalidSock)
    {
        CbNt::Testing::ExpectValEq(DNS::InvokeSocket_SetTtl(udpSock, 2U, 4U, 0, 0), 0ULL, "InvokeSocket_SetTtl");
        CbNt::Testing::ExpectValEq(DNS::InvokeSocket_SetMulticastLoopBack(udpSock, 2U, 0U), 0ULL, "InvokeSocket_SetMulticastLoopBack");
        CbNt::Testing::ExpectValNe(DNS::InvokeSocket_SetMulticastInterface(udpSock, 2U, 0U, 0U), 0ULL, "InvokeSocket_SetMulticastInterface");
        CbNt::Testing::ExpectValNe(DNS::InvokeSocket_JoinMulticast(udpSock, 0U, 2U, 0, 0), 0ULL, "InvokeSocket_JoinMulticast");
        CbNt::Testing::ExpectValNe(DNS::InvokeSocket_TcpListen(kInvalidSock), 0ULL, "InvokeSocket_TcpListen");
        EXPECT_TRUE(DNS::InvokeSocket_CloseEx(udpSock, 0U).has_value());
    }
    else
    {
        EXPECT_NE(DNS::InvokeSocket_SetTtl(kInvalidSock, 2U, 4U, 0, 0).value_or(0U), 0U);
        EXPECT_NE(DNS::InvokeSocket_SetMulticastLoopBack(kInvalidSock, 2U, 0U).value_or(0U), 0U);
        EXPECT_NE(DNS::InvokeSocket_SetMulticastInterface(kInvalidSock, 2U, 0U, 0U).value_or(0U), 0U);
        EXPECT_NE(DNS::InvokeSocket_JoinMulticast(kInvalidSock, 0U, 2U, 0, 0).value_or(0U), 0U);
        EXPECT_NE(DNS::InvokeSocket_TcpListen(kInvalidSock).value_or(0U), 0U);
        EXPECT_TRUE(DNS::InvokeSocket_CloseEx(kInvalidSock, 0U).has_value());
    }
    EXPECT_NE(DNS::InvokeSocket_RecvFrom(kInvalidSock, 0, 0U, 0, nullptr, nullptr, nullptr, nullptr, 0U, nullptr).value_or(0U), 0U);
    EXPECT_TRUE(DNS::InvokeSocket_ClearMessageSockets(dummyQBlob.data()).has_value());

    // D. Child-isolated global/restricted DnsApi suite
    const auto rChild = Fix::RunSelfChildProbe("wave2_dns_global_restricted", 15000U);
    ASSERT_TRUE(rChild.launched);
    EXPECT_FALSE(rChild.timedOut);
    EXPECT_EQ(rChild.exitCode, 0U) << rChild.output;
}

struct LocalMockServiceManagerVtbl
{
    std::int32_t(__stdcall* QueryInterface)(void*, const GUID*, void**);
    std::uint32_t(__stdcall* AddRef)(void*);
    std::uint32_t(__stdcall* Release)(void*);
};

struct LocalMockServiceManager
{
    const LocalMockServiceManagerVtbl* lpVtbl;
    std::atomic<std::uint32_t> addRefCalls{ 0U };
    std::atomic<std::uint32_t> releaseCalls{ 0U };
};

std::int32_t __stdcall CbntSvcMgrQI(void*, const GUID*, void** ppv) noexcept
{
    if (ppv != nullptr) *ppv = nullptr;
    return static_cast<std::int32_t>(0x80004002U); // E_NOINTERFACE
}

std::uint32_t __stdcall CbntSvcMgrAddRef(void* self) noexcept
{
    auto* obj = static_cast<LocalMockServiceManager*>(self);
    return obj->addRefCalls.fetch_add(1U, std::memory_order_relaxed) + 1U;
}

std::uint32_t __stdcall CbntSvcMgrRelease(void* self) noexcept
{
    auto* obj = static_cast<LocalMockServiceManager*>(self);
    obj->releaseCalls.fetch_add(1U, std::memory_order_relaxed);
    return 1U;
}

const LocalMockServiceManagerVtbl g_mockSvcMgrVtbl{
    &CbntSvcMgrQI,
    &CbntSvcMgrAddRef,
    &CbntSvcMgrRelease,
};

// ============================================================================
// 2. DbgHelp (123 remaining) -> 100% callable Build 26100
// ============================================================================
TEST(Func_Cap2_Wave2, DbgHelpCompleteRemaining)
{
    HANDLE hProc = ::GetCurrentProcess();
    HANDLE hThread = ::GetCurrentThread();

    // Keep mock IUnknown alive past SymCleanup (which calls Release() on the stored service manager)
    LocalMockServiceManager mockSvcMgr{ &g_mockSvcMgrVtbl };

    // Use an empty local temp directory + disable symsrv autodetect/image-search so DbgHelp never queries MSDL over the network!
    Fix::ScopedTempDir emptySymDir;
    ASSERT_TRUE(emptySymDir.Valid());
    const std::wstring symDirW = emptySymDir.Path();
    std::string symDirA;
    symDirA.reserve(symDirW.size());
    for (const wchar_t ch : symDirW) symDirA.push_back(static_cast<char>(ch & 0x7FU));

    const auto prevOpts = DBG::InvokeSymGetOptions().value();
    ::CbNt::Testing::ExpectValEq(DBG::InvokeSymSetOptions(
        0x00000004U /*SYMOPT_DEFERRED_LOADS*/ |
        0x00080000U /*SYMOPT_NO_PROMPTS*/ |
        0x00100000U /*SYMOPT_NO_IMAGE_SEARCH*/ |
        0x01000000U /*SYMOPT_DISABLE_SYMSRV_AUTODETECT*/), 0x00000004U | 0x00080000U | 0x00100000U | 0x01000000U, "SymSetOptions");

    // Real RAII symbol session on current process with empty local search path and fInvadeProcess=0
    const auto initOk = DBG::InvokeSymInitializeW(hProc, symDirW.c_str(), 0);
    ASSERT_TRUE(initOk.has_value());
    const bool didInit = (*initOk != 0);
    const std::uint64_t selfBase = std::bit_cast<std::uintptr_t>(::GetModuleHandleW(nullptr));
    const std::uint32_t selfBase32 = static_cast<std::uint32_t>(selfBase & 0xFFFFFFFFULL);

    // A. Positive dbghelp(DIA_VERSION) query (verified from decomp!)
    struct LocalDbhDiaQuery { std::uint32_t cmd; std::uint32_t cbSize; std::uint32_t diaVer; };
    LocalDbhDiaQuery diaQ{ 2U, 12U, 0U };
    EXPECT_NE(DBG::Invokedbghelp(0U, &diaQ).value_or(0), 0);
    EXPECT_EQ(DBG::Invokedbghelp(0U, nullptr).value_or(1), 0);

    // B. Ordinals 1101..1120 (real live Sym session + valid IMAGEHLP_LINE64 SizeOfStruct=40 for 1104/1108/1115/1116)
    struct LocalDbgEnumCb
    {
        static std::int32_t __stdcall Enum2(void*, void*) noexcept { return 0; }
        static std::int32_t __stdcall Enum3(void*, std::uint32_t, void*) noexcept { return 0; }
        static std::int32_t __stdcall Enum4(const void*, std::uint32_t, std::uint32_t, void*) noexcept { return 0; }
    };
    CbNt::Testing::ExpectValEq(DBG::InvokeOrdinal_1101(hProc, selfBase, nullptr, nullptr, 0U, nullptr, 0U, std::bit_cast<void*>(&LocalDbgEnumCb::Enum2), nullptr), 0ULL, "InvokeOrdinal_1101");
    CbNt::Testing::ExpectValEq(DBG::InvokeOrdinal_1102(hProc, selfBase, nullptr, nullptr, 0U, nullptr, 0U, std::bit_cast<void*>(&LocalDbgEnumCb::Enum2), nullptr), 0ULL, "InvokeOrdinal_1102");
    std::array<std::uint8_t, 64> ordLineBuf{};
    const std::uint32_t ordLineSz = 40U;
    std::memcpy(ordLineBuf.data(), &ordLineSz, sizeof(ordLineSz));
    std::int32_t ordInt = 0;
    CbNt::Testing::ExpectValEq(DBG::InvokeOrdinal_1104(hProc, nullptr, nullptr, 0U, nullptr, &ordInt, ordLineBuf.data()), 0ULL, "InvokeOrdinal_1104");
    CbNt::Testing::ExpectValEq(DBG::InvokeOrdinal_1108(hProc, nullptr, nullptr, 0U, nullptr, &ordInt, ordLineBuf.data()), 0ULL, "InvokeOrdinal_1108");
    std::uint32_t ordU32 = 0U;
    CbNt::Testing::ExpectValEq(DBG::InvokeOrdinal_1115(hProc, selfBase, 0U, nullptr, 0ULL, &ordU32, ordLineBuf.data()), 0ULL, "InvokeOrdinal_1115");
    CbNt::Testing::ExpectValEq(DBG::InvokeOrdinal_1116(hProc, selfBase, 0U, nullptr, 0ULL, &ordU32, ordLineBuf.data()), 0ULL, "InvokeOrdinal_1116");
    CbNt::Testing::ExpectBoolTrue(DBG::InvokeOrdinal_1117(hProc, selfBase, "*", nullptr, std::bit_cast<void*>(&LocalDbgEnumCb::Enum3), nullptr), "InvokeOrdinal_1117");
    CbNt::Testing::ExpectBoolTrue(DBG::InvokeOrdinal_1118(hProc, selfBase, L"*", nullptr, std::bit_cast<void*>(&LocalDbgEnumCb::Enum3), nullptr), "InvokeOrdinal_1118");
    std::int32_t hasMore = 0;
    CbNt::Testing::ExpectValNe(DBG::InvokeOrdinal_1119(hProc, selfBase, 0U, &hasMore), 0ULL, "InvokeOrdinal_1119");
    CbNt::Testing::ExpectValEq(DBG::InvokeOrdinal_1120(hProc, selfBase, 0ULL, std::bit_cast<void*>(&LocalDbgEnumCb::Enum3), nullptr), 0ULL, "InvokeOrdinal_1120");

    // C. UserDump (invalid null path -> FALSE cleanly), FindDebugInfoFileEx/W, FindFileInPath/SearchPath, RemoveInvalidModuleList, ReportSymbolLoadSummary
    EXPECT_EQ(DBG::InvokeDbgHelpCreateUserDump(nullptr, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeDbgHelpCreateUserDumpW(nullptr, nullptr, nullptr).value_or(1), 0);
    std::array<char, MAX_PATH> pathBufA{};
    std::array<wchar_t, MAX_PATH> pathBufW{};
    HANDLE hDbgA = DBG::InvokeFindDebugInfoFileEx("cbnt_missing_999.dbg", symDirA.c_str(), pathBufA.data(), nullptr, nullptr).value_or(nullptr);
    if (hDbgA != nullptr && hDbgA != INVALID_HANDLE_VALUE) ::CloseHandle(hDbgA);
    HANDLE hDbgW = DBG::InvokeFindDebugInfoFileExW(L"cbnt_missing_999.dbg", symDirW.c_str(), pathBufW.data(), nullptr, nullptr).value_or(nullptr);
    if (hDbgW != nullptr && hDbgW != INVALID_HANDLE_VALUE) ::CloseHandle(hDbgW);
    EXPECT_EQ(DBG::InvokeFindFileInPath(hProc, symDirA.c_str(), "cbnt_missing_999.pdb", nullptr, 0U, 0U, 0U, pathBufA.data()).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeFindFileInSearchPath(hProc, symDirA.c_str(), "cbnt_missing_999.pdb", 0U, 0U, 0U, pathBufA.data()).value_or(1), 0);
    EXPECT_TRUE(DBG::InvokeRemoveInvalidModuleList(hProc).has_value());
    CbNt::Testing::ExpectBoolTrue(DBG::InvokeReportSymbolLoadSummary(hProc, L"cbnt_none.dll", nullptr), "InvokeReportSymbolLoadSummary");

    // D. Legacy 32-bit StackWalk & Sym*32 / Inline / Source / Token / Line / Scope / Type / Srv APIs
    std::array<std::uint8_t, 512> sfBuf{};
    CONTEXT ctx{};
    ctx.ContextFlags = CONTEXT_CONTROL;
    ::RtlCaptureContext(&ctx);
    CbNt::Testing::ExpectBoolTrue(DBG::InvokeStackWalk(0x014CU /*I386*/, hProc, hThread, sfBuf.data(), &ctx, nullptr, nullptr, nullptr, nullptr), "InvokeStackWalk");

    std::array<std::uint8_t, 16> srcData{ 'c', 'b', 'n', 't' };
    CbNt::Testing::ExpectValEq(DBG::InvokeSymAddSourceStream(hProc, selfBase, "cbnt_s1", srcData.data(), srcData.size()), 0ULL, "InvokeSymAddSourceStream");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymAddSourceStreamA(hProc, selfBase, "cbnt_s2", srcData.data(), srcData.size()), 0ULL, "InvokeSymAddSourceStreamA");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymAddSourceStreamW(hProc, selfBase, L"cbnt_s3", srcData.data(), srcData.size()), 0ULL, "InvokeSymAddSourceStreamW");

    CbNt::Testing::ExpectValEq(DBG::InvokeSymAddrIncludeInlineTrace(hProc, selfBase), 0ULL, "InvokeSymAddrIncludeInlineTrace");
    CbNt::Testing::ExpectValNe(DBG::InvokeSymCompareInlineTrace(hProc, selfBase, 0U, 0ULL, selfBase, 0ULL), 0ULL, "InvokeSymCompareInlineTrace");
    std::uint32_t curCtx = 0U;
    std::uint32_t curFrame = 0U;
    CbNt::Testing::ExpectValEq(DBG::InvokeSymQueryInlineTrace(hProc, selfBase, 0U, 0ULL, selfBase, &curCtx, &curFrame), 0ULL, "InvokeSymQueryInlineTrace");

    CbNt::Testing::ExpectValEq(DBG::InvokeSymEnumSourceFileTokens(hProc, selfBase, std::bit_cast<void*>(&LocalDbgEnumCb::Enum2)), 0ULL, "InvokeSymEnumSourceFileTokens");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymEnumSourceLines(hProc, selfBase, nullptr, nullptr, 0U, 0U, std::bit_cast<void*>(&LocalDbgEnumCb::Enum2), nullptr), 0ULL, "InvokeSymEnumSourceLines");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymEnumSourceLinesW(hProc, selfBase, nullptr, nullptr, 0U, 0U, std::bit_cast<void*>(&LocalDbgEnumCb::Enum2), nullptr), 0ULL, "InvokeSymEnumSourceLinesW");
    CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymEnumerateSymbols(hProc, selfBase32, std::bit_cast<void*>(&LocalDbgEnumCb::Enum4), nullptr), "InvokeSymEnumerateSymbols");
    CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymEnumerateSymbolsW(hProc, selfBase32, std::bit_cast<void*>(&LocalDbgEnumCb::Enum4), nullptr), "InvokeSymEnumerateSymbolsW");

    HANDLE hFind1 = DBG::InvokeSymFindDebugInfoFile(hProc, "cbnt_missing_999.dbg", pathBufA.data(), nullptr, nullptr).value_or(nullptr);
    if (hFind1 != nullptr && hFind1 != INVALID_HANDLE_VALUE) ::CloseHandle(hFind1);
    HANDLE hFind2 = DBG::InvokeSymFindDebugInfoFileW(hProc, L"cbnt_missing_999.dbg", pathBufW.data(), nullptr, nullptr).value_or(nullptr);
    if (hFind2 != nullptr && hFind2 != INVALID_HANDLE_VALUE) ::CloseHandle(hFind2);
    HANDLE hFind3 = DBG::InvokeSymFindExecutableImage(hProc, "cbnt_missing_999.exe", pathBufA.data(), nullptr, nullptr).value_or(nullptr);
    if (hFind3 != nullptr && hFind3 != INVALID_HANDLE_VALUE) ::CloseHandle(hFind3);
    HANDLE hFind4 = DBG::InvokeSymFindExecutableImageW(hProc, L"cbnt_missing_999.exe", pathBufW.data(), nullptr, nullptr).value_or(nullptr);
    if (hFind4 != nullptr && hFind4 != INVALID_HANDLE_VALUE) ::CloseHandle(hFind4);
    EXPECT_EQ(DBG::InvokeSymFindFileInPath(hProc, symDirA.c_str(), "cbnt_missing_999.pdb", nullptr, 0U, 0U, 0U, pathBufA.data(), nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymFindFileInPathW(hProc, symDirW.c_str(), L"cbnt_missing_999.pdb", nullptr, 0U, 0U, 0U, pathBufW.data(), nullptr, nullptr).value_or(1), 0);

    std::array<std::uint8_t, 512> symBuf{};
    std::uint32_t symStructSz = 88U; // sizeof(SYMBOL_INFO)
    std::memcpy(symBuf.data(), &symStructSz, sizeof(symStructSz));
    std::uint64_t disp64 = 0ULL;
    CbNt::Testing::ExpectValEq(DBG::InvokeSymFromInlineContext(hProc, selfBase, 0U, &disp64, symBuf.data()), 0ULL, "InvokeSymFromInlineContext");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymFromInlineContextW(hProc, selfBase, 0U, &disp64, symBuf.data()), 0ULL, "InvokeSymFromInlineContextW");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymFromToken(hProc, selfBase, 0x06000001U, symBuf.data()), 0ULL, "InvokeSymFromToken");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymFromTokenW(hProc, selfBase, 0x06000001U, symBuf.data()), 0ULL, "InvokeSymFromTokenW");

    CbNt::Testing::ExpectPtrNull(DBG::InvokeSymFunctionTableAccess(hProc, selfBase32), "InvokeSymFunctionTableAccess");
    std::array<std::uint64_t, 8> lineOffs{};
    CbNt::Testing::ExpectValIn(DBG::InvokeSymGetFileLineOffsets64(hProc, "cbnt_none", "cbnt_none.cpp", lineOffs.data(), 8U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeSymGetFileLineOffsets64");

    std::array<std::uint8_t, 64> lineBuf{};
    std::uint32_t line32Sz = 24U;
    std::memcpy(lineBuf.data(), &line32Sz, sizeof(line32Sz));
    std::uint32_t disp32 = 0U;
    std::int32_t dispS32 = 0;
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLineFromAddr(hProc, selfBase32, &disp32, lineBuf.data()), 0ULL, "InvokeSymGetLineFromAddr");
    {
        const auto rEx = DBG::InvokeSymGetLineFromAddrEx(hProc, selfBase, nullptr, &disp32, lineBuf.data());
#if defined(_M_X64)
        CbNt::Testing::ExpectBoolFalse(rEx, "InvokeSymGetLineFromAddrEx");
#else
        // These four named DbgHelp exports are absent from the Win32 PE.
        ASSERT_FALSE(rEx);
        EXPECT_EQ(rEx.error().code, CbNt::LoadErrorCode::ExportNotFound);
        EXPECT_EQ(rEx.error().win32Error, ERROR_PROC_NOT_FOUND);
#endif
    }
    std::uint32_t line64Sz = 40U;
    std::memcpy(lineBuf.data(), &line64Sz, sizeof(line64Sz));
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLineFromInlineContext(hProc, selfBase, 0U, selfBase, &disp32, lineBuf.data()), 0ULL, "InvokeSymGetLineFromInlineContext");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLineFromInlineContextW(hProc, selfBase, 0U, selfBase, &disp32, lineBuf.data()), 0ULL, "InvokeSymGetLineFromInlineContextW");
    std::memcpy(lineBuf.data(), &line32Sz, sizeof(line32Sz));
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLineFromName(hProc, "cbnt_none", "cbnt_none.cpp", 1U, &dispS32, lineBuf.data()), 0ULL, "InvokeSymGetLineFromName");
    std::memcpy(lineBuf.data(), &line64Sz, sizeof(line64Sz));
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLineFromName64(hProc, "cbnt_none", "cbnt_none.cpp", 1U, &dispS32, lineBuf.data()), 0ULL, "InvokeSymGetLineFromName64");
    {
        const auto rEx = DBG::InvokeSymGetLineFromNameEx(hProc, "cbnt_none", "cbnt_none.cpp", 1U, nullptr, &dispS32, lineBuf.data());
#if defined(_M_X64)
        CbNt::Testing::ExpectBoolFalse(rEx, "InvokeSymGetLineFromNameEx");
#else
        // These four named DbgHelp exports are absent from the Win32 PE.
        ASSERT_FALSE(rEx);
        EXPECT_EQ(rEx.error().code, CbNt::LoadErrorCode::ExportNotFound);
        EXPECT_EQ(rEx.error().win32Error, ERROR_PROC_NOT_FOUND);
#endif
    }
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLineFromNameW64(hProc, L"cbnt_none", L"cbnt_none.cpp", 1U, &dispS32, lineBuf.data()), 0ULL, "InvokeSymGetLineFromNameW64");
    std::memcpy(lineBuf.data(), &line32Sz, sizeof(line32Sz));
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLineNext(hProc, lineBuf.data()), 0ULL, "InvokeSymGetLineNext");
    {
        const auto rEx = DBG::InvokeSymGetLineNextEx(hProc, nullptr, lineBuf.data());
#if defined(_M_X64)
        CbNt::Testing::ExpectBoolFalse(rEx, "InvokeSymGetLineNextEx");
#else
        // These four named DbgHelp exports are absent from the Win32 PE.
        ASSERT_FALSE(rEx);
        EXPECT_EQ(rEx.error().code, CbNt::LoadErrorCode::ExportNotFound);
        EXPECT_EQ(rEx.error().win32Error, ERROR_PROC_NOT_FOUND);
#endif
    }
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLinePrev(hProc, lineBuf.data()), 0ULL, "InvokeSymGetLinePrev");
    {
        const auto rEx = DBG::InvokeSymGetLinePrevEx(hProc, nullptr, lineBuf.data());
#if defined(_M_X64)
        CbNt::Testing::ExpectBoolFalse(rEx, "InvokeSymGetLinePrevEx");
#else
        // These four named DbgHelp exports are absent from the Win32 PE.
        ASSERT_FALSE(rEx);
        EXPECT_EQ(rEx.error().code, CbNt::LoadErrorCode::ExportNotFound);
        EXPECT_EQ(rEx.error().win32Error, ERROR_PROC_NOT_FOUND);
#endif
    }

    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetModuleBase(hProc, selfBase32), 0ULL, "InvokeSymGetModuleBase");
    std::array<std::uint8_t, 1024> modInfoBuf{};
    std::uint32_t modInfoSz = 584U;
    std::memcpy(modInfoBuf.data(), &modInfoSz, sizeof(modInfoSz));
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetModuleInfo(hProc, selfBase32, modInfoBuf.data()), 0ULL, "InvokeSymGetModuleInfo");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetModuleInfoW(hProc, selfBase32, modInfoBuf.data()), 0ULL, "InvokeSymGetModuleInfoW");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetScope(hProc, selfBase, 0U, symBuf.data()), 0ULL, "InvokeSymGetScope");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetScopeW(hProc, selfBase, 0U, symBuf.data()), 0ULL, "InvokeSymGetScopeW");

    EXPECT_EQ(DBG::InvokeSymGetSourceFile(hProc, selfBase, nullptr, "cbnt_none.cpp", pathBufA.data(), MAX_PATH).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymGetSourceFileW(hProc, selfBase, nullptr, L"cbnt_none.cpp", pathBufW.data(), MAX_PATH).value_or(1), 0);
    std::uint32_t csumType = 0U;
    std::array<std::uint8_t, 64> csumBuf{};
    std::uint32_t csumWritten = 0U;
    EXPECT_EQ(DBG::InvokeSymGetSourceFileChecksum(hProc, selfBase, "cbnt_none.cpp", &csumType, csumBuf.data(), 64U, &csumWritten).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymGetSourceFileChecksumW(hProc, selfBase, L"cbnt_none.cpp", &csumType, csumBuf.data(), 64U, &csumWritten).value_or(1), 0);

    void* tok = nullptr;
    std::uint32_t tokSz = 0U;
    EXPECT_EQ(DBG::InvokeSymGetSourceFileToken(hProc, selfBase, "cbnt_none.cpp", &tok, &tokSz).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymGetSourceFileTokenW(hProc, selfBase, L"cbnt_none.cpp", &tok, &tokSz).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymGetSourceFileTokenByTokenName(hProc, selfBase, "cbnt_none.cpp", "cbnt", nullptr, &tok, &tokSz).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymGetSourceFileTokenByTokenNameW(hProc, selfBase, L"cbnt_none.cpp", L"cbnt", nullptr, &tok, &tokSz).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymGetSourceFileFromToken(hProc, nullptr, nullptr, pathBufA.data(), MAX_PATH).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymGetSourceFileFromTokenW(hProc, nullptr, nullptr, pathBufW.data(), MAX_PATH).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymGetSourceFileFromTokenByTokenName(hProc, nullptr, "cbnt", nullptr, pathBufA.data(), MAX_PATH).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymGetSourceFileFromTokenByTokenNameW(hProc, nullptr, L"cbnt", nullptr, pathBufW.data(), MAX_PATH).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymGetSourceVarFromToken(hProc, nullptr, nullptr, "cbnt", pathBufA.data(), MAX_PATH).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymGetSourceVarFromTokenW(hProc, nullptr, nullptr, L"cbnt", pathBufW.data(), MAX_PATH).value_or(1), 0);

    std::array<std::uint8_t, 512> oldSymBuf{};
    std::uint32_t oldSymSz = 32U;
    std::memcpy(oldSymBuf.data(), &oldSymSz, sizeof(oldSymSz));
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetSymFromAddr(hProc, selfBase32, &disp32, oldSymBuf.data()), 0ULL, "InvokeSymGetSymFromAddr");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetSymFromName(hProc, "cbnt_nonexistent_sym_999", oldSymBuf.data()), 0ULL, "InvokeSymGetSymFromName");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetSymNext(hProc, oldSymBuf.data()), 0ULL, "InvokeSymGetSymNext");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetSymPrev(hProc, oldSymBuf.data()), 0ULL, "InvokeSymGetSymPrev");

    std::array<char, MAX_PATH> dbgFileBufA{};
    std::array<wchar_t, MAX_PATH> dbgFileBufW{};
    EXPECT_EQ(DBG::InvokeSymGetSymbolFile(hProc, symDirA.c_str(), "cbnt_none.exe", 0U, pathBufA.data(), MAX_PATH, dbgFileBufA.data(), MAX_PATH).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymGetSymbolFileW(hProc, symDirW.c_str(), L"cbnt_none.exe", 0U, pathBufW.data(), MAX_PATH, dbgFileBufW.data(), MAX_PATH).value_or(1), 0);

    std::uint32_t typeInfoOut = 0U;
    EXPECT_EQ(DBG::InvokeSymGetTypeInfo(hProc, selfBase, 0U, 0U, &typeInfoOut).value_or(1), 0);
    std::array<std::uint8_t, 64> typeExParams{};
    EXPECT_EQ(DBG::InvokeSymGetTypeInfoEx(hProc, selfBase, typeExParams.data()).value_or(1), 0);

    EXPECT_EQ(DBG::InvokeSymLoadModule(hProc, nullptr, "cbnt_missing_999.dll", nullptr, 0U, 0U).value_or(1U), 0U);
    EXPECT_EQ(DBG::InvokeSymLoadModule64(hProc, nullptr, "cbnt_missing_999.dll", nullptr, 0ULL, 0U).value_or(1ULL), 0ULL);
    EXPECT_EQ(DBG::InvokeSymUnloadModule(hProc, 0U).value_or(1), 0);

    CbNt::Testing::ExpectValEq(DBG::InvokeSymRegisterCallback(hProc, nullptr, nullptr), 0ULL, "InvokeSymRegisterCallback");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymRegisterFunctionEntryCallback(hProc, nullptr, nullptr), 0ULL, "InvokeSymRegisterFunctionEntryCallback");
    CbNt::Testing::ExpectValEq(DBG::InvokeSymSetContext(hProc, sfBuf.data(), &ctx), 0ULL, "InvokeSymSetContext");
    EXPECT_EQ(DBG::InvokeSymSetDiaSession(hProc, selfBase, nullptr).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymSetScopeFromIndex(hProc, selfBase, 0U).value_or(1), 0);
    EXPECT_EQ(DBG::InvokeSymSetScopeFromInlineContext(hProc, selfBase, 0U).value_or(1), 0);
    EXPECT_NE(DBG::InvokeSymSetServiceManager(hProc, &mockSvcMgr).value_or(0), 0);
    EXPECT_GE(mockSvcMgr.addRefCalls.load(std::memory_order_relaxed), 1U);

    EXPECT_EQ(DBG::InvokeSymSrvDeltaName(hProc, symDirA.c_str(), "pdb", "a.pdb", "b.pdb").value_or(""), nullptr);
    EXPECT_EQ(DBG::InvokeSymSrvDeltaNameW(hProc, symDirW.c_str(), L"pdb", L"a.pdb", L"b.pdb").value_or(L""), nullptr);
    EXPECT_EQ(DBG::InvokeSymSrvGetSupplement(hProc, symDirA.c_str(), "node", "file").value_or(""), nullptr);
    EXPECT_EQ(DBG::InvokeSymSrvGetSupplementW(hProc, symDirW.c_str(), L"node", L"file").value_or(L""), nullptr);
    EXPECT_EQ(DBG::InvokeSymSrvStoreFile(hProc, symDirA.c_str(), "cbnt_missing_999.pdb", 0U).value_or(""), nullptr);
    EXPECT_EQ(DBG::InvokeSymSrvStoreFileW(hProc, symDirW.c_str(), L"cbnt_missing_999.pdb", 0U).value_or(L""), nullptr);
    EXPECT_EQ(DBG::InvokeSymSrvStoreSupplement(hProc, symDirA.c_str(), "node", "cbnt_missing_999.pdb", 0U).value_or(""), nullptr);
    EXPECT_EQ(DBG::InvokeSymSrvStoreSupplementW(hProc, symDirW.c_str(), L"node", L"cbnt_missing_999.pdb", 0U).value_or(L""), nullptr);

    if (didInit)
    {
        CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymCleanup(hProc), "InvokeSymCleanup");
        EXPECT_GE(mockSvcMgr.releaseCalls.load(std::memory_order_relaxed), 1U);
    }
    CbNt::Testing::ExpectValEq(DBG::InvokeSymSetOptions(prevOpts), prevOpts, "InvokeSymSetOptions");
    static_cast<void>(DBG::InvokeSetSymLoadError(0U));

    // E. Child-isolated WinDbg extension suite (22 exports: WinDbgExtensionDllInit, _EFN_DumpImage, block..vc7fpo, callbacks)
    const auto rExt = Fix::RunSelfChildProbe("wave2_dbghelp_windbg_ext", 15000U);
    ASSERT_TRUE(rExt.launched);
    EXPECT_FALSE(rExt.timedOut);
    EXPECT_EQ(rExt.exitCode, 0U);
}

// These stateless operations have working implementations on Build 26100.
// Build 26340 returns fixed results and leaves both conversion buffers alone.
TEST(Func_Cap2_Wave2, DnsRecordTypesAndEncoding)
{
    const auto build = Fix::GetVerifiedWindowsBuildNumber();
    ASSERT_GT(build, 0U);
    const bool retired = build == 26340U;
    EXPECT_EQ(DNS::InvokeDnsIsAMailboxType(1U).value(), 0);
    EXPECT_EQ(DNS::InvokeDnsIsNSECType(1U).value(), 0);
    EXPECT_EQ(DNS::InvokeDnsIsAMailboxType(7U).value() != 0, !retired);
    EXPECT_EQ(DNS::InvokeDnsIsNSECType(47U).value() != 0, !retired);
    EXPECT_EQ(DNS::InvokeDnsIsStatusRcode(9003).value() != 0U, !retired);
    EXPECT_EQ(DNS::InvokeDnsIsStatusRcode(0).value(), 0U);
    EXPECT_EQ(DNS::InvokeDnsMapRcodeToStatus(3U).value(), retired ? 120 : 9003);
    EXPECT_EQ(DNS::InvokeDnsMapRcodeToStatus(0U).value(), retired ? 120 : 0);

    constexpr std::array<char, 4> ascii{ 'c', 'b', 'n', 't' };
    constexpr std::array<wchar_t, 4> unicode{ L'c', L'b', L'n', L't' };
    std::array<char, 8> bytes{};
    std::array<wchar_t, 8> wide{};
    bytes.fill('#');
    wide.fill(L'#');
    ASSERT_EQ(DNS::InvokeDnsUnicodeToUtf8(unicode.data(), 4, bytes.data(), 4).value(), retired ? 0 : 4);
    ASSERT_EQ(DNS::InvokeDnsUtf8ToUnicode(ascii.data(), 4, wide.data(), 4).value(), retired ? 0 : 4);
    for (std::size_t i = 0; i < wide.size(); ++i)
    {
        EXPECT_EQ(bytes[i], !retired && i < 4U ? ascii[i] : '#');
        EXPECT_EQ(wide[i], !retired && i < 4U ? unicode[i] : L'#');
    }
}

} // namespace
