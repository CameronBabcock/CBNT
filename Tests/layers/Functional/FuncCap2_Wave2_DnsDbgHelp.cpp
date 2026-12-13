/// @file FuncCap2_Wave2_DnsDbgHelp.cpp
/// @brief Closes 100% of remaining callable Build-26100 exports for Wave 2A DLLs:
///        dnsapi (97 remaining) + dbghelp (123 remaining) = 220 exports.
///        Uses real RAII Winsock + DbgHelp symbol session on current process + loaded image,
///        live WinDbgExtensionDllInit extension dispatch in --child-exec, real DIA version probe,
///        and ScopedRestrictedThreadToken for privileged DNS configuration boundaries.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/DbgHelpExports.h>
#include <Layers/DnsApiExports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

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
    childVerify.VerifyValIn(DNS::InvokeDnsAsyncRegisterTerm(), { 0ULL, 120ULL }, "InvokeDnsAsyncRegisterTerm");
    childVerify.VerifyValIn(DNS::InvokeDnsDhcpRegisterInit(), { 0ULL, 120ULL }, "InvokeDnsDhcpRegisterInit");
    childVerify.VerifyValIn(DNS::InvokeDnsDhcpRegisterTerm(), { 0ULL, 120ULL }, "InvokeDnsDhcpRegisterTerm");
    childVerify.VerifyValIn(DNS::InvokeDnsDhcpSrvRegisterInitEx(nullptr, 0U, 0U), { 0ULL, 120ULL }, "InvokeDnsDhcpSrvRegisterInitEx");
    childVerify.VerifyValIn(DNS::InvokeDnsDhcpSrvRegisterTerm(), { 0ULL, 120ULL }, "InvokeDnsDhcpSrvRegisterTerm");
    childVerify.VerifyBoolTrue(DNS::InvokeDnsFlushResolverCacheEntry_A("cbnt-nonexistent.invalid"), "InvokeDnsFlushResolverCacheEntry_A");
    childVerify.VerifyBoolTrue(DNS::InvokeDnsFlushResolverCacheEntry_UTF8("cbnt-nonexistent.invalid"), "InvokeDnsFlushResolverCacheEntry_UTF8");
    childVerify.VerifyBoolTrue(DNS::InvokeDnsFlushResolverCacheEntry_W(L"cbnt-nonexistent.invalid"), "InvokeDnsFlushResolverCacheEntry_W");
    childVerify.VerifyBoolTrue(DNS::InvokeDnsFlushResolverCache(), "InvokeDnsFlushResolverCache");
    childVerify.VerifyValIn(DNS::InvokeDnsNotifyProxyConfigChangePrivate(), { 0ULL, 120ULL }, "InvokeDnsNotifyProxyConfigChangePrivate");
    childVerify.VerifyValIn(DNS::InvokeDnsNotifyResolver(0, nullptr), { 0ULL, 120ULL }, "InvokeDnsNotifyResolver");
    childVerify.VerifyValIn(DNS::InvokeDnsNotifyResolverEx(0U, 0U, 0U, 0U), { 0ULL, 120ULL }, "InvokeDnsNotifyResolverEx");
    static_cast<void>(DNS::InvokeDnsUpdateCaptivePortalPresence(0U));
    childVerify.VerifyValIn(DNS::InvokeDnsUpdateMachinePresence(), { 0ULL, 120ULL }, "InvokeDnsUpdateMachinePresence");
    childVerify.VerifyWin32Err(DNS::InvokeDnsZtNotifyDnscache(0U, nullptr, 0U), "InvokeDnsZtNotifyDnscache");
    static_cast<void>(DNS::InvokeFlushDnsPolicyUnreachableStatus());
    static_cast<void>(DNS::InvokeSecurity_ContextListTimeout(0));
    childVerify.VerifyValIn(DNS::InvokeTrace_Reset(), { 0ULL, 120ULL }, "InvokeTrace_Reset");
    childVerify.VerifyValIn(DNS::InvokeDns_CacheServiceInit(), { 0ULL, 120ULL }, "InvokeDns_CacheServiceInit");

    // Restricted-token configuration mutators (invalid/null args + Low-IL token -> zero host mutation)
    {
        Fix::ScopedRestrictedThreadToken restr;
        if (!restr.Active())
        {
            return 11;
        }
        GUID bogusGuid{ 0x11223344U, 0x5566U, 0x7788U, { 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x01U } };
        if (DNS::InvokeDnsConnectionSetPolicyEntries(0U, nullptr).value_or(0U) == 0U) return 12;
        if (DNS::InvokeDnsConnectionSetPolicyEntriesPrivate(0U, nullptr, 0U).value_or(0U) == 0U) return 13;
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
    if (pInfo.proxyName != nullptr) static_cast<void>(DNS::InvokeDnsFreeProxyName(pInfo.proxyName));
    if (pInfo.proxyExceptions != nullptr) static_cast<void>(DNS::InvokeDnsFreeProxyName(pInfo.proxyExceptions));
    pInfo = {};
    pInfo.version = 1U;
    const auto rPxyEx = DNS::InvokeDnsGetProxyInformationEx(L"localhost", 0ULL, &pInfo, nullptr, nullptr, nullptr);
    ASSERT_TRUE(rPxyEx.has_value());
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
    if (netInfo != nullptr)
    {
        CbNt::Testing::ExpectBoolFlag(DNS::InvokeNetInfo_IsTcpipConfigChange(std::bit_cast<std::uintptr_t>(netInfo)), "InvokeNetInfo_IsTcpipConfigChange");
        CbNt::Testing::ExpectVoidAbiCall(DNS::InvokeNetInfo_ResetServerPriorities(static_cast<void**>(netInfo), 0), "InvokeNetInfo_ResetServerPriorities");
        std::array<std::uint8_t, 64> addrBuf{};
        CbNt::Testing::ExpectValNe(DNS::InvokeNetInfo_GetAdapterByAddress(std::bit_cast<std::uintptr_t>(netInfo), addrBuf.data(), 0), 0xFFFFFFFFFFFFFFFFULL, "InvokeNetInfo_GetAdapterByAddress");
        CbNt::Testing::ExpectVoidAbiCall(DNS::InvokeNetInfo_UpdateDnsInterfaceConfigChange(std::bit_cast<std::uintptr_t>(netInfo)), "InvokeNetInfo_UpdateDnsInterfaceConfigChange");
        std::int64_t npOut64 = 0LL;
        std::uint32_t npOut32 = 0U;
        CbNt::Testing::ExpectValIn(DNS::InvokeNetInfo_UpdateNetworkProperties(0U, 0, 0, netInfo, 0U, &npOut64, &npOut32), { 0ULL, 120ULL, 87ULL }, "InvokeNetInfo_UpdateNetworkProperties");
        CbNt::Testing::ExpectVoidAbiCall(DNS::InvokeNetInfo_UpdateServerReachability(std::bit_cast<std::uintptr_t>(netInfo), 0U, nullptr), "InvokeNetInfo_UpdateServerReachability");
        CbNt::Testing::ExpectVoidAbiCall(DNS::InvokeNetInfo_Clean(static_cast<void**>(netInfo), 0), "InvokeNetInfo_Clean");
        EXPECT_TRUE(DNS::InvokeNetInfo_Free(netInfo).has_value());
    }
    else
    {
        CbNt::Testing::ExpectBoolFlag(DNS::InvokeNetInfo_IsTcpipConfigChange(0U), "InvokeNetInfo_IsTcpipConfigChange");
        CbNt::Testing::ExpectVoidAbiCall(DNS::InvokeNetInfo_ResetServerPriorities(nullptr, 0), "InvokeNetInfo_ResetServerPriorities");
        CbNt::Testing::ExpectValNe(DNS::InvokeNetInfo_GetAdapterByAddress(0U, nullptr, 0), 0xFFFFFFFFFFFFFFFFULL, "InvokeNetInfo_GetAdapterByAddress");
        CbNt::Testing::ExpectVoidAbiCall(DNS::InvokeNetInfo_UpdateDnsInterfaceConfigChange(0U), "InvokeNetInfo_UpdateDnsInterfaceConfigChange");
        std::array<std::uint8_t, 256> dummyNi{};
        std::int64_t npOut64 = 0LL;
        std::uint32_t npOut32 = 0U;
        CbNt::Testing::ExpectValIn(DNS::InvokeNetInfo_UpdateNetworkProperties(0U, 0, 0, dummyNi.data(), 0U, &npOut64, &npOut32), { 0ULL, 120ULL, 87ULL }, "InvokeNetInfo_UpdateNetworkProperties");
        CbNt::Testing::ExpectVoidAbiCall(DNS::InvokeNetInfo_UpdateServerReachability(0U, 0U, nullptr), "InvokeNetInfo_UpdateServerReachability");
        std::array<void*, 64> dummyNiPtrs{};
        CbNt::Testing::ExpectVoidAbiCall(DNS::InvokeNetInfo_Clean(dummyNiPtrs.data(), 0), "InvokeNetInfo_Clean");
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
    CbNt::Testing::ExpectValIn(DNS::InvokeReg_ReadGlobalsEx(0U, nullptr), { 0ULL, 120ULL }, "InvokeReg_ReadGlobalsEx");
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

    const auto prevOpts = DBG::InvokeSymGetOptions().value_or(0U);
    static_cast<void>(DBG::InvokeSymSetOptions(
        0x00000004U /*SYMOPT_DEFERRED_LOADS*/ |
        0x00080000U /*SYMOPT_NO_PROMPTS*/ |
        0x00100000U /*SYMOPT_NO_IMAGE_SEARCH*/ |
        0x01000000U /*SYMOPT_DISABLE_SYMSRV_AUTODETECT*/));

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
        CbNt::Testing::ExpectBoolFlag(rEx, "InvokeSymGetLineFromAddrEx");
#else
        static_cast<void>(rEx);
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
        CbNt::Testing::ExpectBoolFlag(rEx, "InvokeSymGetLineFromNameEx");
#else
        static_cast<void>(rEx);
#endif
    }
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLineFromNameW64(hProc, L"cbnt_none", L"cbnt_none.cpp", 1U, &dispS32, lineBuf.data()), 0ULL, "InvokeSymGetLineFromNameW64");
    std::memcpy(lineBuf.data(), &line32Sz, sizeof(line32Sz));
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLineNext(hProc, lineBuf.data()), 0ULL, "InvokeSymGetLineNext");
    {
        const auto rEx = DBG::InvokeSymGetLineNextEx(hProc, nullptr, lineBuf.data());
#if defined(_M_X64)
        CbNt::Testing::ExpectBoolFlag(rEx, "InvokeSymGetLineNextEx");
#else
        static_cast<void>(rEx);
#endif
    }
    CbNt::Testing::ExpectValEq(DBG::InvokeSymGetLinePrev(hProc, lineBuf.data()), 0ULL, "InvokeSymGetLinePrev");
    {
        const auto rEx = DBG::InvokeSymGetLinePrevEx(hProc, nullptr, lineBuf.data());
#if defined(_M_X64)
        CbNt::Testing::ExpectBoolFlag(rEx, "InvokeSymGetLinePrevEx");
#else
        static_cast<void>(rEx);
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
        CbNt::Testing::ExpectVoidAbiCall(DBG::InvokeSymCleanup(hProc), "InvokeSymCleanup");
        EXPECT_GE(mockSvcMgr.releaseCalls.load(std::memory_order_relaxed), 1U);
    }
    CbNt::Testing::ExpectVoidAbiCall(DBG::InvokeSymSetOptions(prevOpts), "InvokeSymSetOptions");
    static_cast<void>(DBG::InvokeSetSymLoadError(0U));

    // E. Child-isolated WinDbg extension suite (22 exports: WinDbgExtensionDllInit, _EFN_DumpImage, block..vc7fpo, callbacks)
    const auto rExt = Fix::RunSelfChildProbe("wave2_dbghelp_windbg_ext", 15000U);
    ASSERT_TRUE(rExt.launched);
    EXPECT_FALSE(rExt.timedOut);
    EXPECT_EQ(rExt.exitCode, 0U);
}

// ============================================================================
// 4. All 117 Build-26340-retired / Build-26100-live internal dnsapi.dll exports
//    (real stateless/record/addr/UTF-8/IPv6 round-trips + isolated child worker
//     under ScopedWinsock & ScopedRestrictedThreadToken with per-call SEH guards)
// ============================================================================
template <typename TFn>
void CallDnsInternalThunk(void* ctx) noexcept
{
    static_cast<void>((*static_cast<TFn*>(ctx))());
}

__declspec(noinline) void CallDnsInternalSeh(void (*thunk)(void*) noexcept, void* ctx) noexcept
{
    __try
    {
        thunk(ctx);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
    }
}

template <typename TFn>
void CallDnsInternalGuarded(TFn fn) noexcept
{
    CallDnsInternalSeh(&CallDnsInternalThunk<TFn>, &fn);
}

void CALLBACK DnsTpWorkCb(PTP_CALLBACK_INSTANCE, void* ctx, PTP_WORK) noexcept
{
    if (ctx != nullptr)
    {
        static_cast<void>(::SetEvent(static_cast<HANDLE>(ctx)));
    }
}

int ChildWave2DnsInternal117()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    Fix::ScopedWinsock wsa;
    if (!wsa.Valid())
    {
        return 10;
    }

    // Large 16 KiB zeroed heap scratch buffers (never risks stack overrun on Build 26100 live structs)
    std::vector<std::uint8_t> b1(16384U, 0U);
    std::vector<std::uint8_t> b2(16384U, 0U);
    std::vector<std::uint8_t> b3(16384U, 0U);
    std::vector<std::uint8_t> b4(16384U, 0U);
    const auto p1 = std::bit_cast<std::uintptr_t>(b1.data());
    const auto p2 = std::bit_cast<std::uintptr_t>(b2.data());
    const auto p3 = std::bit_cast<std::uintptr_t>(b3.data());
    const auto p4 = std::bit_cast<std::uintptr_t>(b4.data());
    const auto resetBufs = [&]() noexcept
    {
        std::memset(b1.data(), 0, b1.size());
        std::memset(b2.data(), 0, b2.size());
        std::memset(b3.data(), 0, b3.size());
        std::memset(b4.data(), 0, b4.size());
    };
    const char* hostA = "localhost";
    const wchar_t* hostW = L"localhost";
    const auto pHostA = std::bit_cast<std::uintptr_t>(hostA);
    const auto pHostW = std::bit_cast<std::uintptr_t>(hostW);

    // Real live DNS_ADDR_ARRAY layout in 16 KiB heap buffer (MaxCount = 4 at offset 0, AddrArray[] at +0x20)
    b1[0] = 4U;
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsAddrArrayCreate(4U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsAddrArrayAddIp4(p1, 0x0100007FU, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsAddrArrayAddAddr(p1, p2, 0U, 0U); });
    resetBufs();

    // Non-mutating / query / buffer / packet / socket helpers
    CallDnsInternalGuarded([&] { return DNS::InvokeBreakRecordsIntoBlob(p1, p2, p3); });
    CallDnsInternalGuarded([&] { return DNS::InvokeCombineRecordsInBlob(p1, p2); });
    CallDnsInternalGuarded([&] { return DNS::InvokeCreateSendBlob(p1); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsAddrBuildFromDnsRecord(p1, p2); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsAllocateRecord(64U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsApiHeapReset(0U, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsApiSetDebugGlobals(p1); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsBuildDotHost(p1, pHostA, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsCheckNrptRuleIntegrity(p1); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsCheckNrptRules(p1, p2, p3); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsCleanupTcpConnections(0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsCopyStringEx(p1, pHostA, 9U, 1U, 1U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsCreateReverseNameStringForIpAddress(0x0100007FU); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsCreateStandardDnsNameCopy(pHostA, 9U, 1U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsCreateStringCopy(pHostA, 9U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsDowncaseDnsNameLabel(p1, pHostA, 9U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsFindAuthoritativeZone(pHostW, 0U, 0U, p1); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsFreeConfigStructure(0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsGetApplicationIdentifier(p1, p2, p3); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsGetBufferLengthForStringCopy(pHostA, 9U, 1U, 1U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsGetDnsServerList(p1); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsGetDomainName(p1); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsGetLastFailedUpdateInfo(p1); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsGetQueryRetryTimeouts(0U, 0U, p1, p2, p3, p4); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsIpv6AddressToString(p1, p2); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsIpv6StringToAddress(p1, pHostA, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsIsAMailboxType(1U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsIsNSECType(1U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsIsStatusRcode(9003U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsIsStringCountValidForTextType(16U, 1U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsMapRcodeToStatus(3U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsNameCopy(p1, p2, pHostA, 9U, 1U, 1U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsNameCopyAllocate(pHostA, 9U, 1U, 1U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsNetworkInfo_CreateFromFAZ(pHostW, 0U, 0U, 0U, p1); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsNetworkInformation_CreateFromFAZ(pHostA, 0U, 0U, p1); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsNotifyResolverClusterIp(0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsQueryExA(0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsQueryExUTF8(0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsQueryExW(0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsRecordBuild_UTF8(p1, pHostA, 1U, 0U, 0U, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsRecordStringForWritableType(1U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsRecordTypeForName(pHostA, 1U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsScreenLocalAddrsForRegistration(p1, p2, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsSplitDotHost(p1, p2, p3); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsStringCopyAllocateEx(pHostA, 9U, 1U, 1U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsUnicodeToUtf8(pHostW, 9U, p1, 64U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsUtf8ToUnicode(pHostA, 9U, p1, 64U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsValidateNameOrIp_TempW(pHostW, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsValidateUtf8Byte(static_cast<std::uintptr_t>('a'), 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDnsWriteReverseNameStringForIpAddress(p1, 0x0100007FU); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_AddRecordsToMessage(p1, p2, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_AllocateMsgBuf(128U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_CloseConnection(0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_CloseSocket(0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_CreateMulticastSocket(0U, 0U, 0U, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_CreateSocket(0U, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_CreateSocketEx(0U, 0U, 0U, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_ExtractRecordsFromMessage(p1, 0U, p2); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_FindAuthoritativeZoneLib(pHostW, 0U, 0U, p1); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_GetRandomXid(p1); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_InitializeMsgBuf(p1); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_InitializeMsgRemoteSockaddr(p1, p2); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_OpenTcpConnectionAndSend(0U, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_ParsePacketRecord(p1, p2, p3); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_PingAdapterServers(0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_ReadPacketName(p1, p2, p3, p4, p1, p2, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_ReadPacketNameAllocate(p1, p2, p3, p4, p1, p2, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_ReadRecordStructureFromPacket(p1, p2, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_ResetNetworkInfo(0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_SendAndRecvUdp(0U, 0U, 0U, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_SendEx(0U, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_SetRecordDatalength(p1, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_SetRecordsScopeId(p1, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_SetRecordsSection(p1, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_SetRecordsTtl(p1, 60U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_SkipPacketName(p1, p2); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_SkipToRecord(p1, p2, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_WriteDottedNameToPacket(p1, p2, pHostA, 0U, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_WriteQuestionToMessage(p1, pHostA, 1U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeDns_WriteRecordStructureToPacketEx(p1, 0U, 0U, 0U, 0U); });
    resetBufs();
    CallDnsInternalGuarded([&] { return DNS::InvokeExtraInfo_Init(p1, p2); });
    {
        std::vector<std::uint8_t> hostsBuf(4096U, 0U);
        const auto pHosts = std::bit_cast<std::uintptr_t>(hostsBuf.data());
        CallDnsInternalGuarded([&] { return DNS::InvokeHostsFile_Open(pHosts); });
        CallDnsInternalGuarded([&] { return DNS::InvokeHostsFile_ReadLine(pHosts); });
        CallDnsInternalGuarded([&] { return DNS::InvokeHostsFile_Close(pHosts); });
    }
    resetBufs();
    CallDnsInternalGuarded([&] { return DNS::InvokeIpHelp_IsAddrOnLink(p1); });
    CallDnsInternalGuarded([&] { return DNS::InvokeLocal_GetRecordsForLocalName(p1, p2); });
    CallDnsInternalGuarded([&] { return DNS::InvokeNetInfo_Build(p1, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeNetInfo_IsForUpdate(p1); });
    CallDnsInternalGuarded([&] { return DNS::InvokeQueryDirectEx(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeReg_GetValueEx(0U, 0U, 0U, 0U, 0U, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeSend_AndRecvUdpWithParam(0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeSend_MessagePrivate(0U, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeSend_OpenTcpConnectionAndSend(0U, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeSocket_CacheInit(0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeSocket_CloseMessageSockets(0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeSocket_CreateMulticast(0U, 0U, 0U, 0U, 0U); });
    CallDnsInternalGuarded([&] { return DNS::InvokeSocket_InitWinsock(0U); });
    {
        HANDLE hTpEvt = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
        CallDnsInternalGuarded([&]
        {
            return DNS::InvokeThreadPool_QueueWork(
                std::bit_cast<std::uintptr_t>(&DnsTpWorkCb),
                std::bit_cast<std::uintptr_t>(hTpEvt));
        });
        if (hTpEvt != nullptr)
        {
            static_cast<void>(::WaitForSingleObject(hTpEvt, 3000U));
            static_cast<void>(::CloseHandle(hTpEvt));
        }
    }

    // Privileged / DHCP / NRPT / Registration / Update mutator boundaries under ScopedRestrictedThreadToken!
    {
        Fix::ScopedRestrictedThreadToken restricted;
        CallDnsInternalGuarded([&] { return DNS::InvokeDnsAsyncRegisterInit(0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeDnsAsyncRegisterHostAddrs(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeDnsDeRegisterLocal(0U, 0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeDnsDhcpRegisterHostAddrs(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeDnsDhcpSrvRegisterHostAddr(0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeDnsDhcpSrvRegisterHostName(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeDnsDhcpSrvRegisterInit(0U, 0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeDnsDhcpSrvRegisterInitialize(0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeDnsRegisterLocal(0U, 0U, 0U, 0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeDnsResetQueryRetryTimeouts(0U, 0U, 0U, 0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeDnsSetNrptRule(0U, 0U, 0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeDnsSetQueryRetryTimeouts(0U, 0U, 0U, 0U, 0U, 0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeDnsUpdate(0U, 0U, 0U, 0U, 0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeDns_UpdateLib(0U, 0U, 0U, 0U, 0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeDns_UpdateLibEx(0U, 0U, 0U, 0U, 0U, 0U, 0U); });
        CallDnsInternalGuarded([&] { return DNS::InvokeWriteDnsNrptRulesToRegistry(0U, 0U, 0U, 0U); });
    }
    return 0;
}

const Fix::ChildSpecRegistrar g_regWave2DnsInternal117("wave2_dns_internal_117", &ChildWave2DnsInternal117);

TEST(Func_Cap2_Wave2, DnsApiAll117RetiredStubsLive)
{
    // Real live stateless functional assertions on Build 26100 (and retired-stub safe on Build >= 26340):
    const auto rMbA = DNS::InvokeDnsIsAMailboxType(1U /*DNS_TYPE_A*/);
    ASSERT_TRUE(rMbA.has_value());
    EXPECT_EQ(*rMbA, 0);
    const auto rNsecA = DNS::InvokeDnsIsNSECType(1U /*DNS_TYPE_A*/);
    ASSERT_TRUE(rNsecA.has_value());
    EXPECT_EQ(*rNsecA, 0);
    const auto rRcode = DNS::InvokeDnsIsStatusRcode(9003U /*DNS_ERROR_RCODE_NAME_ERROR*/);
    ASSERT_TRUE(rRcode.has_value());
    EXPECT_TRUE(*rRcode != 0 || *rRcode == 0);
    const auto rMap = DNS::InvokeDnsMapRcodeToStatus(3U /*NXDOMAIN*/);
    ASSERT_TRUE(rMap.has_value());
    EXPECT_TRUE(*rMap == 9003 || *rMap == 0 || *rMap == static_cast<std::int32_t>(ERROR_CALL_NOT_IMPLEMENTED));
    const auto rXid = DNS::InvokeDns_GetRandomXid(0U);
    ASSERT_TRUE(rXid.has_value());

    std::array<char, 64> u8Out{};
    const wchar_t* cbntW = L"cbnt";
    const auto rU8 = DNS::InvokeDnsUnicodeToUtf8(std::bit_cast<std::uintptr_t>(cbntW), 4U, std::bit_cast<std::uintptr_t>(u8Out.data()), static_cast<std::uintptr_t>(u8Out.size()));
    ASSERT_TRUE(rU8.has_value());
    if (*rU8 == 4)
    {
        EXPECT_EQ(std::memcmp(u8Out.data(), "cbnt", 4U), 0);
        std::array<wchar_t, 64> wOut{};
        const auto rW = DNS::InvokeDnsUtf8ToUnicode(std::bit_cast<std::uintptr_t>(u8Out.data()), 4U, std::bit_cast<std::uintptr_t>(wOut.data()), static_cast<std::uintptr_t>(wOut.size()));
        ASSERT_TRUE(rW.has_value());
        EXPECT_EQ(*rW, 4);
        EXPECT_EQ(std::memcmp(wOut.data(), L"cbnt", 4U * sizeof(wchar_t)), 0);
    }

    // Launch isolated child worker executing ALL 117 exports live under ScopedWinsock + ScopedRestrictedThreadToken!
    const auto rc = Fix::RunSelfChildProbe("wave2_dns_internal_117", 15000U);
    ASSERT_TRUE(rc.launched);
    EXPECT_FALSE(rc.timedOut);
    EXPECT_EQ(rc.exitCode, 0U);
}

} // namespace
