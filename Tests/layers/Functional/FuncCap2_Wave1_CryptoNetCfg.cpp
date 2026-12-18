/// @file FuncCap2_Wave1_CryptoNetCfg.cpp
/// @brief Closes 100% of remaining callable Build-26100 exports across Wave 1 DLLs:
///        bcrypt (6), ncrypt (11), winhttp (17), cfgmgr32 (55), crypt32 (55), ws2_32 (58) = 202 exports.
///        Uses real RAII fixtures, full positive I_Crypt*Lru* cache lifecycle, live Winsock/WinHttp
///        queries, and ScopedRestrictedThreadToken inside --child-exec subprocesses for privileged
///        security-boundary verification with zero host OS mutation.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/BCryptExports.h>
#include <Layers/CfgMgr32Exports.h>
#include <Layers/Crypt32Exports.h>
#include <Layers/NCryptExports.h>
#include <Layers/WinHttpExports.h>
#include <Layers/Ws2_32Exports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <combaseapi.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace BC = CbNt::Layers::BCrypt;
namespace NC = CbNt::Layers::NCrypt;
namespace WH = CbNt::Layers::WinHttp;
namespace CM = CbNt::Layers::CfgMgr32;
namespace C32 = CbNt::Layers::Crypt32;
namespace WS = CbNt::Layers::Ws2_32;
namespace Fix = CbNt::Testing;

constexpr bool NtOk(const std::int32_t st) noexcept
{
    return st >= 0;
}

// ============================================================================
// Helpers for Crypt32 LRU Cache full positive lifecycle
// ============================================================================
struct LocalCryptoBlob
{
    std::uint32_t cbData;
    std::uint8_t* pbData;
};

std::uint32_t WINAPI CbntLruHash(const void* pId) noexcept
{
    const auto* blob = static_cast<const LocalCryptoBlob*>(pId);
    if (blob == nullptr || blob->pbData == nullptr || blob->cbData == 0U)
    {
        return 0U;
    }
    std::uint32_t h = 2166136261U;
    for (std::uint32_t i = 0U; i < blob->cbData; ++i)
    {
        h ^= blob->pbData[i];
        h *= 16777619U;
    }
    return h;
}

std::atomic<std::uint32_t> g_lruFreeCount{ 0U };
std::atomic<std::uint32_t> g_lruWalkCount{ 0U };

void WINAPI CbntLruOnRemoval(void* /*pvData*/, void* /*pvRemovalCtxt*/) noexcept
{
    g_lruFreeCount.fetch_add(1U, std::memory_order_relaxed);
}

std::int32_t WINAPI CbntLruWalkCb(void* pvArg, void* /*hEntry*/) noexcept
{
    if (pvArg != nullptr)
    {
        g_lruWalkCount.fetch_add(1U, std::memory_order_relaxed);
    }
    return 1;
}

// CRYPT_LRU_CACHE_CONFIGURATION (x64 & Win32 ABI layout verified from crypt32!I_CryptCreateLruCache)
struct LocalLruCacheConfig
{
    std::uint32_t dwFlags;
    void(WINAPI* pfnFree)(void* pvData);
    std::uint32_t(WINAPI* pfnHash)(const void* pIdentifier);
    void(WINAPI* pfnOnRemoval)(void* pvData, void* pvRemovalContext);
    std::uint32_t cBuckets;
    std::uint32_t maxEntries;
};

// ============================================================================
// Child-isolated subprocess workers for state-mutating / restricted-token flows
// ============================================================================
int ChildWave1RestrictedSecurityBoundaries()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    Fix::ScopedRestrictedThreadToken restr;
    if (!restr.Active())
    {
        return 10;
    }

    // 1. WinHttpSetProxySettingsPerUser & WinHttpSetSecureLegacyServersAppCompat (process-local)
    const auto rPerUser = WH::InvokeWinHttpSetProxySettingsPerUser(1);
    if (!rPerUser.has_value() || *rPerUser == 0U)
    {
        return 11; // Must fail with ERROR_ACCESS_DENIED (5) under restricted Low-IL token
    }
    if (!WH::InvokeWinHttpSetSecureLegacyServersAppCompat().has_value())
    {
        return 12;
    }

    // 2. CfgMgr32 power scheme restoration under restricted token (must fail cleanly without mutating schemes)
    const auto rPwrAll = CM::InvokeCM_RestoreAll_DefaultPowerSchemes(0U);
    const auto rPwrOne = CM::InvokeCM_Restore_DefaultPowerScheme(0U, 0U);
    if (!rPwrAll.has_value() || *rPwrAll == 0U)
    {
        return 13;
    }
    if (!rPwrOne.has_value() || *rPwrOne == 0U)
    {
        return 14;
    }

    // 3. Ws2_32 WahEnableNonIFSHandleSupport / WahDisableNonIFSHandleSupport under restricted token
    const auto rEn = WS::InvokeWahEnableNonIFSHandleSupport();
    const auto rDis = WS::InvokeWahDisableNonIFSHandleSupport();
    if (!rEn.has_value() || *rEn == 0U)
    {
        return 15;
    }
    if (!rDis.has_value() || *rDis == 0U)
    {
        return 16;
    }

    // 4. Ws2_32 WSApSetPostRoutine (process-global) & WEP (stub)
    if (!WS::InvokeWSApSetPostRoutine(nullptr).has_value())
    {
        return 17;
    }
    if (!WS::InvokeWEP().has_value())
    {
        return 18;
    }

    // 5. Ws2_32 Winsock 1.1 blocking hook (WSASetBlockingHook / WSAUnhookBlockingHook)
    std::array<std::uint8_t, 512> wsaData{};
    if (WS::InvokeWSAStartup(0x0101U, wsaData.data()).value_or(-1) == 0)
    {
        struct LocalWsBlockingHook
        {
            static std::int32_t __stdcall Hook() noexcept { return 0; }
        };
        const auto prevHook = WS::InvokeWSASetBlockingHook(std::bit_cast<void*>(&LocalWsBlockingHook::Hook));
        const auto unh = WS::InvokeWSAUnhookBlockingHook();
        childVerify.VerifyWin32Ok(WS::InvokeWSACleanup(), "InvokeWSACleanup");
        if (!prevHook.has_value() || !unh.has_value())
        {
            return 19;
        }
    }

    // 6. Crypt32 process-global WNF flush enable
    const auto wnfRes = C32::InvokeI_CertWnfEnableFlushCache();
    if (!wnfRes.has_value() || *wnfRes == 0)
    {
        return 20;
    }

    return childVerify.ExitCode();
}

const Fix::ChildSpecRegistrar g_regWave1Restr("wave1_restricted_boundaries", &ChildWave1RestrictedSecurityBoundaries);

// ============================================================================
// 1. BCrypt (6 remaining) & NCrypt (11 remaining) -> 100% callable Build 26100
// ============================================================================
TEST(Func_Cap2_Wave1, BCryptAndNCryptCompleteRemaining)
{
    constexpr std::uint32_t kCryptLocal = 1U;
    constexpr std::uint32_t kBCryptHashInterface = 2U;
    const wchar_t* kMissingCtx = L"CBNT_NONEXISTENT_CNG_CTX_99999";

    // BCrypt (6 remaining): context configuration & auditing boundaries (all non-mutating)
    {
        Fix::ScopedRestrictedThreadToken restr;
        ASSERT_TRUE(restr.Active());
        EXPECT_FALSE(NtOk(BC::InvokeBCryptAddContextFunction(kCryptLocal, kMissingCtx, kBCryptHashInterface, L"SHA256", 0U).value_or(0)));
        EXPECT_FALSE(NtOk(BC::InvokeBCryptConfigureContextFunction(kCryptLocal, kMissingCtx, kBCryptHashInterface, L"SHA256", nullptr).value_or(0)));
        EXPECT_FALSE(NtOk(BC::InvokeBCryptDeleteContext(kCryptLocal, kMissingCtx).value_or(0)));
        EXPECT_FALSE(NtOk(BC::InvokeBCryptRemoveContextFunction(kCryptLocal, kMissingCtx, kBCryptHashInterface, L"SHA256").value_or(0)));
        EXPECT_FALSE(NtOk(BC::InvokeBCryptSetAuditingInterface(nullptr).value_or(0)));
        std::array<std::uint8_t, 4> dummyProp{};
        EXPECT_FALSE(NtOk(BC::InvokeBCryptSetContextFunctionProperty(
            kCryptLocal, kMissingCtx, kBCryptHashInterface, L"SHA256", L"CbntProp", 4U, dummyProp.data()).value_or(0)));

        // NCrypt (6 BCrypt forwarders + 5 NCrypt/Ssl exports = 11 remaining)
        EXPECT_FALSE(NtOk(NC::InvokeBCryptAddContextFunction(kCryptLocal, kMissingCtx, kBCryptHashInterface, L"SHA256", 0U).value_or(0)));
        EXPECT_FALSE(NtOk(NC::InvokeBCryptConfigureContextFunction(kCryptLocal, kMissingCtx, kBCryptHashInterface, L"SHA256", nullptr).value_or(0)));
        EXPECT_FALSE(NtOk(NC::InvokeBCryptDeleteContext(kCryptLocal, kMissingCtx).value_or(0)));
        EXPECT_FALSE(NtOk(NC::InvokeBCryptRemoveContextFunction(kCryptLocal, kMissingCtx, kBCryptHashInterface, L"SHA256").value_or(0)));
        EXPECT_FALSE(NtOk(NC::InvokeBCryptSetAuditingInterface(nullptr).value_or(0)));
        EXPECT_FALSE(NtOk(NC::InvokeBCryptSetContextFunctionProperty(
            kCryptLocal, kMissingCtx, kBCryptHashInterface, L"SHA256", L"CbntProp", 4U, dummyProp.data()).value_or(0)));

        void* hProt = nullptr;
        EXPECT_FALSE(NtOk(NC::InvokeNCryptOpenKeyProtector(&hProt, L"CBNT_NONEXISTENT_PROTECTOR", 0U).value_or(0)));
        EXPECT_FALSE(NtOk(NC::InvokeNCryptRegisterProtectionDescriptorName(nullptr, nullptr, 0U).value_or(0)));
        EXPECT_NE(NC::InvokeNCryptSetAuditingInterface(nullptr).value_or(0U), 0U);
    }

    // SslChangeNotify (always returns NTE_NOT_SUPPORTED = 0x80090029) & SslDeriveSessionTicketKey (real provider + null out -> NTE_INVALID_PARAMETER)
    EXPECT_EQ(static_cast<std::uint32_t>(NC::InvokeSslChangeNotify(0U, 0U).value_or(0)), 0x80090029U);
    NCRYPT_PROV_HANDLE hSslProv = 0U;
    if (NC::InvokeSslOpenProvider(&hSslProv, L"Microsoft SSL Protocol Provider", 0U).value_or(-1) == 0 && hSslProv != 0U)
    {
        EXPECT_FALSE(NtOk(NC::InvokeSslDeriveSessionTicketKey(std::bit_cast<std::uint32_t*>(hSslProv), 0U, 0U, 0U, 0U, 0, nullptr, 0).value_or(0)));
        CbNt::Testing::ExpectStatusZeroOrNeg(NC::InvokeSslFreeObject(hSslProv, 0U), "InvokeSslFreeObject");
    }
    else
    {
        std::array<std::uint32_t, 16> fakeProv{};
        EXPECT_FALSE(NtOk(NC::InvokeSslDeriveSessionTicketKey(fakeProv.data(), 0U, 0U, 0U, 0U, 0, nullptr, 0).value_or(0)));
    }
}

// ============================================================================
// 2. WinHttp (17 remaining) -> 100% callable Build 26100
// ============================================================================
TEST(Func_Cap2_Wave1, WinHttpCompleteRemaining)
{
    void* hSess = WH::InvokeWinHttpOpen(L"CBNT-Wave1/1.0", 1U /*NO_PROXY*/, nullptr, nullptr, 0U).value_or(nullptr);
    ASSERT_NE(hSess, nullptr);

    // 1. WinHttpDetectAutoProxyConfigUrl: invalid flags (0) -> FALSE + ERROR_INVALID_PARAMETER (87)
    wchar_t* autoUrl = nullptr;
    ::SetLastError(0U);
    EXPECT_EQ(WH::InvokeWinHttpDetectAutoProxyConfigUrl(0U, &autoUrl).value_or(1), 0);
    EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_PARAMETER));
    if (autoUrl != nullptr)
    {
        ::GlobalFree(autoUrl);
    }

    // 2. WinHttpGetProxyForUrl: invalid null options -> FALSE + ERROR_INVALID_PARAMETER (87)
    std::array<std::uint8_t, 64> proxyInfoBuf{};
    ::SetLastError(0U);
    EXPECT_EQ(WH::InvokeWinHttpGetProxyForUrl(hSess, L"http://127.0.0.1/", nullptr, proxyInfoBuf.data()).value_or(1), 0);
    EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_PARAMETER));

    // 3. Proxy resolver APIs on real resolver handle
    void* hAsyncSess = WH::InvokeWinHttpOpen(L"CBNT-Wave1-Async/1.0", 1U, nullptr, nullptr, 0x10000000U /*ASYNC*/).value_or(nullptr);
    ASSERT_NE(hAsyncSess, nullptr);
    void* hRes = nullptr;
    ASSERT_EQ(WH::InvokeWinHttpCreateProxyResolver(hAsyncSess, &hRes).value_or(1U), 0U);
    ASSERT_NE(hRes, nullptr);

    EXPECT_NE(WH::InvokeWinHttpGetProxyForUrlEx(hRes, nullptr, nullptr, 0U).value_or(0U), 0U);
    EXPECT_NE(WH::InvokeWinHttpGetProxyForUrlEx2(hRes, nullptr, nullptr, 0U, nullptr, 0U).value_or(0U), 0U);
    std::array<std::uint8_t, 64> proxyResBuf{};
    EXPECT_NE(WH::InvokeWinHttpGetProxyResult(hRes, proxyResBuf.data()).value_or(0U), 0U);
    EXPECT_NE(WH::InvokeWinHttpGetProxyResultEx(hRes, proxyResBuf.data()).value_or(0U), 0U);
    EXPECT_NE(WH::InvokeWinHttpGetProxySettingsResultEx(hRes, proxyResBuf.data()).value_or(0U), 0U);
    EXPECT_NE(WH::InvokeWinHttpFreeProxySettingsEx(0U, nullptr).value_or(0U), 0U);

    // 4. HVSI, ResolverGetProxyForUrl, TunnelSocket, ProbeConnectivity, SaveProxyCredentials, DeleteProxyInfo, SetDefaultProxyConfiguration
    std::int32_t hvsiInt = 0;
    void* hvsiOut = nullptr;
    EXPECT_NE(WH::InvokeWinHttpGetProxyForUrlHvsi(nullptr, nullptr, nullptr, nullptr, 0U, nullptr, &hvsiInt, nullptr, &hvsiOut).value_or(0U), 0U);
    void* resOut = nullptr;
    EXPECT_NE(WH::InvokeWinHttpResolverGetProxyForUrl(0U, nullptr, nullptr, nullptr, nullptr, nullptr, &resOut).value_or(0), 0);

    std::uint64_t tunSock = 0ULL;
    void* tunPtr = nullptr;
    std::uint32_t tunVal = 0U;
    EXPECT_NE(WH::InvokeWinHttpGetTunnelSocket(nullptr, &tunSock, &tunPtr, &tunVal).value_or(0U), 0U);

    std::uint32_t probeOut = 0U;
    std::int32_t probeInt = 0;
    EXPECT_NE(WH::InvokeWinHttpProbeConnectivity(nullptr, nullptr, nullptr, nullptr, &probeOut, &probeInt).value_or(0U), 0U);
    EXPECT_NE(WH::InvokeWinHttpSaveProxyCredentials(0U, nullptr, nullptr, nullptr).value_or(0U), 0U);
    EXPECT_NE(WH::InvokeWinHttpConnectionDeleteProxyInfo(L"CBNT_NONEXISTENT_CONN_99999", 1U).value_or(0U), 0U);
    struct LocalWinHttpProxyInfo { std::uint32_t dwAccessType; wchar_t* lpszProxy; wchar_t* lpszProxyBypass; };
    LocalWinHttpProxyInfo badProxyInfo{ 0xFFFFFFFFU, nullptr, nullptr };
    ::SetLastError(0U);
    EXPECT_EQ(WH::InvokeWinHttpSetDefaultProxyConfiguration(&badProxyInfo).value_or(1), 0);
    EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_PARAMETER));

    CbNt::Testing::ExpectBoolTrue(WH::InvokeWinHttpCloseHandle(hRes), "InvokeWinHttpCloseHandle");
    CbNt::Testing::ExpectBoolTrue(WH::InvokeWinHttpCloseHandle(hAsyncSess), "InvokeWinHttpCloseHandle");
    CbNt::Testing::ExpectBoolTrue(WH::InvokeWinHttpCloseHandle(hSess), "InvokeWinHttpCloseHandle");
}

// ============================================================================
// 3. CfgMgr32 (55 remaining) -> 100% callable Build 26100
// ============================================================================
TEST(Func_Cap2_Wave1, CfgMgr32CompleteRemaining)
{
    constexpr std::uint32_t kCrSuccess = 0U;
    constexpr std::uint32_t kCrFailure = 0x1FU;
    constexpr std::uint32_t kInvalidDevInst = 0U;
    GUID missingGuid{ 0x01020304U, 0x0506U, 0x0708U, { 0x09U, 0x0AU, 0x0BU, 0x0CU, 0x0DU, 0x0EU, 0x0FU, 0x10U } };

    // A. CMP_* positive/negative flows (verified from decomp)
    EXPECT_EQ(CM::InvokeCMP_RegisterServiceNotification(0U, 0U, 0U, 0U).value_or(-1), 0);
    EXPECT_EQ(CM::InvokeCMP_Report_LogOn(0U, ::GetCurrentProcessId()).value_or(0U), kCrFailure);
    EXPECT_EQ(CM::InvokeCMP_Report_LogOn(0x07020420U, ::GetCurrentProcessId()).value_or(1U), kCrSuccess);
    void* hNotif = nullptr;
    EXPECT_NE(CM::InvokeCMP_Register_Notification(nullptr, 0U, nullptr, nullptr, &hNotif).value_or(0U), kCrSuccess);

    // B. All PnP mutators under ScopedRestrictedThreadToken + invalid/sentinel args (zero PnP mutation!)
    {
        Fix::ScopedRestrictedThreadToken restr;
        ASSERT_TRUE(restr.Active());

        std::uint32_t needReb = 0U;
        std::uint32_t cchTarget = 0U;
        EXPECT_NE(CM::InvokeCM_Add_Driver_PackageW(nullptr, nullptr, 0U, nullptr, 0ULL, nullptr, &cchTarget, &needReb, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Add_Driver_Package_ExW(nullptr, nullptr, 0U, nullptr, 0ULL, nullptr, &cchTarget, &needReb, 0U, nullptr).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Delete_Driver_PackageW(nullptr, nullptr, 0ULL, &needReb, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Delete_Driver_Package_ExW(nullptr, nullptr, 0ULL, &needReb, 0U, nullptr).value_or(0U), kCrSuccess);

        std::uint32_t outDn = 0U;
        char emptyA[] = "";
        wchar_t emptyW[] = L"";
        EXPECT_NE(CM::InvokeCM_Create_DevNodeA(&outDn, emptyA, kInvalidDevInst, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Create_DevNodeW(&outDn, emptyW, kInvalidDevInst, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Create_DevNode_ExA(&outDn, emptyA, kInvalidDevInst, 0U, nullptr).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Create_DevNode_ExW(&outDn, emptyW, kInvalidDevInst, 0U, nullptr).value_or(0U), kCrSuccess);

        EXPECT_NE(CM::InvokeCM_Delete_Class_Key(&missingGuid, 0xFFFFFFFFU).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Delete_Class_Key_Ex(&missingGuid, 0xFFFFFFFFU, nullptr).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Delete_DevNode_Key_Ex(kInvalidDevInst, 0U, 0U, nullptr).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Delete_Device_Interface_KeyA(emptyA, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Delete_Device_Interface_KeyW(emptyW, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Delete_Device_Interface_Key_ExA(emptyA, 0U, nullptr).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Delete_Device_Interface_Key_ExW(emptyW, 0U, nullptr).value_or(0U), kCrSuccess);

        EXPECT_NE(CM::InvokeCM_Disable_DevNode(kInvalidDevInst, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Disable_DevNode_Ex(kInvalidDevInst, 0U, nullptr).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Enable_DevNode(kInvalidDevInst, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Enable_DevNode_Ex(kInvalidDevInst, 0U, nullptr).value_or(0U), kCrSuccess);

        EXPECT_NE(CM::InvokeCM_Export_Pnp_StateW(nullptr, nullptr, 0U, 0ULL, nullptr, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Install_DevNodeW(kInvalidDevInst, nullptr, nullptr, nullptr, 0ULL, &needReb, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Install_DevNode_ExW(kInvalidDevInst, nullptr, nullptr, nullptr, 0ULL, &needReb, 0U, nullptr).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Install_DriverW(nullptr, nullptr, nullptr, 0ULL, &needReb, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Uninstall_DriverW(nullptr, nullptr, nullptr, 0ULL, &needReb, 0U).value_or(0U), kCrSuccess);

        EXPECT_NE(CM::InvokeCM_Reenumerate_DevNode(kInvalidDevInst, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Reenumerate_DevNode_Ex(kInvalidDevInst, 0U, nullptr).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Request_Device_EjectA(kInvalidDevInst, nullptr, nullptr, 0U, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Request_Device_EjectW(kInvalidDevInst, nullptr, nullptr, 0U, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Request_Device_Eject_ExA(kInvalidDevInst, nullptr, nullptr, 0U, 0U, nullptr).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Request_Device_Eject_ExW(kInvalidDevInst, nullptr, nullptr, 0U, 0U, nullptr).value_or(0U), kCrSuccess);

        EXPECT_NE(CM::InvokeCM_Run_Detection(0xFFFFFFFFU).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Run_Detection_Ex(0xFFFFFFFFU, nullptr).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Set_Class_PropertyW(nullptr, nullptr, 0U, nullptr, 0U, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Set_Class_Property_ExW(nullptr, nullptr, 0U, nullptr, 0U, 0U, nullptr).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Setup_DevNode(kInvalidDevInst, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Setup_DevNode_Ex(kInvalidDevInst, 0U, nullptr).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Uninstall_DevNode(kInvalidDevInst, 0U).value_or(0U), kCrSuccess);
        EXPECT_NE(CM::InvokeCM_Uninstall_DevNode_Ex(kInvalidDevInst, 0U, nullptr).value_or(0U), kCrSuccess);

        EXPECT_LT(CM::InvokeDevSetObjectProperties(3U, nullptr, 0U, nullptr).value_or(0), 0);
    }

    // C. All 11 SwDevice* + SwMemFree: valid HeapAlloc'd sentinel HSWDEVICE (hFile=INVALID_HANDLE_VALUE, all else 0)
    //    exercises every DeviceIoControl error boundary cleanly AND lets SwDeviceClose HeapFree it on both x64 & Win32!
    void* hSw = nullptr;
    std::array<std::uint8_t, 128> badSwCreateInfo{};
    EXPECT_LT(CM::InvokeSwDeviceCreate(L"CbntEnum", L"HTREE\\ROOT\\0", badSwCreateInfo.data(), 0U, nullptr, nullptr, nullptr, &hSw).value_or(0), 0);

    void* fakeSwObj = ::HeapAlloc(::GetProcessHeap(), HEAP_ZERO_MEMORY, 256U);
    ASSERT_NE(fakeSwObj, nullptr);
    *static_cast<HANDLE*>(fakeSwObj) = INVALID_HANDLE_VALUE;
    std::uint32_t swAttrs = 0U;
    EXPECT_LT(CM::InvokeSwDeviceGetAttributes(static_cast<void**>(fakeSwObj), &swAttrs).value_or(0), 0);
    EXPECT_LT(CM::InvokeSwDeviceSetAttributes(static_cast<void**>(fakeSwObj), 0).value_or(0), 0);
    std::uint32_t swLife = 0U;
    EXPECT_LT(CM::InvokeSwDeviceGetLifetime(fakeSwObj, &swLife).value_or(0), 0);
    EXPECT_LT(CM::InvokeSwDeviceSetLifetime(fakeSwObj, 0U).value_or(0), 0);
    EXPECT_LT(CM::InvokeSwDevicePropertySet(fakeSwObj, 0U, nullptr).value_or(0), 0);
    EXPECT_LT(CM::InvokeSwDeviceInterfaceRegister(fakeSwObj, &missingGuid, nullptr, 0U, nullptr, 0, nullptr).value_or(0), 0);
    EXPECT_LT(CM::InvokeSwDeviceInterfaceSetState(fakeSwObj, L"\\\\?\\CBNT_NONE", 0).value_or(0), 0);
    EXPECT_LT(CM::InvokeSwDeviceInterfacePropertySet(fakeSwObj, L"\\\\?\\CBNT_NONE", 0U, nullptr).value_or(0), 0);
    EXPECT_TRUE(CM::InvokeSwDeviceClose(fakeSwObj).has_value()); // cleanly frees fakeSwObj via HeapFree
    EXPECT_TRUE(CM::InvokeSwMemFree(nullptr).has_value());
}

// ============================================================================
// 4. Crypt32 (55 remaining) -> 100% callable Build 26100
//    Includes full positive 17-API I_Crypt*Lru* cache lifecycle!
// ============================================================================
TEST(Func_Cap2_Wave1, Crypt32CompleteRemaining)
{
    // A. Stub ordinals 1001 & 1002 + retired OSS & SmartCard stubs
    EXPECT_EQ(C32::InvokeOrdinal_1001(nullptr).value_or(0U), 1U);
    EXPECT_EQ(C32::InvokeOrdinal_1002().value_or(-1), 0);

    ::SetLastError(0U);
    EXPECT_EQ(C32::InvokeI_CryptInstallOssGlobal(0U, 0U, 0U).value_or(1U), 0U);
    EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_FUNCTION));
    EXPECT_EQ(C32::InvokeI_CryptGetOssGlobal(0U).value_or(std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))), nullptr);
    EXPECT_EQ(C32::InvokeI_CryptUninstallOssGlobal(0U).value_or(1), 0);

    ::SetLastError(0U);
    EXPECT_EQ(C32::InvokeI_CryptRegisterSmartCardStore(0U, 0U, 0U, 0U, 0U).value_or(1), 0);
    EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_CALL_NOT_IMPLEMENTED));
    EXPECT_EQ(C32::InvokeI_CryptUnregisterSmartCardStore(0U).value_or(1), 0);
    LocalCryptoBlob emptyScBlob{ 0U, nullptr };
    EXPECT_EQ(C32::InvokeI_CryptAddSmartCardCertToStore(nullptr, std::bit_cast<std::uintptr_t>(&emptyScBlob), 0U, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(C32::InvokeI_CryptFindSmartCardCertInStore(nullptr, nullptr, 0U, nullptr).value_or(std::bit_cast<const void*>(static_cast<std::uintptr_t>(1U))), nullptr);

    // B. Full positive TLS & ASN.1 module slot lifecycle
    const std::uint32_t tlsEx = C32::InvokeI_CryptAllocTlsEx(0U).value_or(0U);
    ASSERT_NE(tlsEx, 0U);
    EXPECT_EQ(C32::InvokeI_CryptDetachTls(0).value_or(1), 0);
    EXPECT_NE(C32::InvokeI_CryptFreeTls(tlsEx, nullptr).value_or(0), 0);

    const std::uint32_t asnSlot = C32::InvokeI_CryptInstallAsn1Module(nullptr, 0U, nullptr).value_or(0U);
    ASSERT_NE(asnSlot, 0U);
    EXPECT_EQ(C32::InvokeI_CryptGetAsn1Encoder(0U).value_or(std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))), nullptr);
    EXPECT_EQ(C32::InvokeI_CryptGetAsn1Decoder(0U).value_or(std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))), nullptr);
    EXPECT_NE(C32::InvokeI_CryptUninstallAsn1Module(asnSlot).value_or(0), 0);

    // C. Full positive 17-API I_Crypt*Lru* in-memory LRU cache lifecycle!
    g_lruFreeCount.store(0U, std::memory_order_relaxed);
    g_lruWalkCount.store(0U, std::memory_order_relaxed);
    LocalLruCacheConfig cfg{};
    cfg.dwFlags = 0U;
    cfg.pfnFree = nullptr;
    cfg.pfnHash = &CbntLruHash;
    cfg.pfnOnRemoval = &CbntLruOnRemoval;
    cfg.cBuckets = 16U;
    cfg.maxEntries = 32U;

    void* hCache = nullptr;
    ASSERT_NE(C32::InvokeI_CryptCreateLruCache(std::bit_cast<std::uintptr_t>(&cfg), &hCache).value_or(0), 0);
    ASSERT_NE(hCache, nullptr);

    char key1Bytes[] = "cbnt-lru-k1";
    LocalCryptoBlob id1{ 11U, std::bit_cast<std::uint8_t*>(&key1Bytes[0]) };
    std::uint32_t val1 = 0x11223344U;
    void* hEntry1 = nullptr;
    ASSERT_NE(C32::InvokeI_CryptCreateLruEntry(
        std::bit_cast<std::uintptr_t>(hCache),
        std::bit_cast<void**>(&id1),
        &val1,
        &hEntry1).value_or(0), 0);
    ASSERT_NE(hEntry1, nullptr);

    EXPECT_TRUE(C32::InvokeI_CryptInsertLruEntry(static_cast<std::int32_t*>(hEntry1), nullptr).has_value());

    const auto gotData = C32::InvokeI_CryptGetLruEntryData(std::bit_cast<std::uintptr_t>(hEntry1)).value_or(0U);
    EXPECT_EQ(gotData, std::bit_cast<std::uintptr_t>(&val1));
    const auto gotId = C32::InvokeI_CryptGetLruEntryIdentifier(std::bit_cast<std::uintptr_t>(hEntry1)).value_or(0U);
    EXPECT_NE(gotId, 0U);

    const auto foundEntry = C32::InvokeI_CryptFindLruEntry(std::bit_cast<std::uintptr_t>(hCache), std::bit_cast<void**>(&id1)).value_or(0U);
    ASSERT_EQ(foundEntry, std::bit_cast<std::uintptr_t>(hEntry1));
    EXPECT_TRUE(C32::InvokeI_CryptReleaseLruEntry(std::bit_cast<HLOCAL>(foundEntry)).has_value());

    void* foundHandle2 = nullptr;
    void* foundDataPtr = C32::InvokeI_CryptFindLruEntryData(hCache, &id1, &foundHandle2).value_or(nullptr);
    EXPECT_EQ(foundDataPtr, &val1);
    ASSERT_NE(foundHandle2, nullptr);

    EXPECT_TRUE(C32::InvokeI_CryptAddRefLruEntry(static_cast<std::int32_t*>(hEntry1)).has_value());
    EXPECT_TRUE(C32::InvokeI_CryptReleaseLruEntry(static_cast<HLOCAL>(hEntry1)).has_value());
    EXPECT_TRUE(C32::InvokeI_CryptTouchLruEntry(hEntry1, 0).has_value());
    EXPECT_TRUE(C32::InvokeI_CryptDisableLruOfEntries(hCache).has_value());
    EXPECT_TRUE(C32::InvokeI_CryptEnableLruOfEntries(hCache, nullptr).has_value());

    // I_CryptEnumMatchingLruEntries consumes one ref on its pPrevEntry argument (like CertEnum* APIs):
    // AddRef before passing hEntry1 so our refcount stays perfectly balanced!
    EXPECT_TRUE(C32::InvokeI_CryptAddRefLruEntry(static_cast<std::int32_t*>(hEntry1)).has_value());
    void* nextMatch = C32::InvokeI_CryptEnumMatchingLruEntries(static_cast<void**>(hEntry1)).value_or(std::bit_cast<void*>(static_cast<std::uintptr_t>(1U)));
    EXPECT_EQ(nextMatch, nullptr);

    std::uint32_t walkArg = 1U;
    const auto rWalkLru = C32::InvokeI_CryptWalkAllLruCacheEntries(
        std::bit_cast<std::uintptr_t>(hCache),
        std::bit_cast<void*>(&CbntLruWalkCb),
        std::bit_cast<std::uintptr_t>(&walkArg));
    ASSERT_TRUE(rWalkLru.has_value());
    EXPECT_NE(std::bit_cast<std::uintptr_t>(*rWalkLru), ~std::uintptr_t{ 0U });
    EXPECT_GE(g_lruWalkCount.load(std::memory_order_relaxed), 1U);

    EXPECT_TRUE(C32::InvokeI_CryptReleaseLruEntry(static_cast<HLOCAL>(foundHandle2)).has_value());
    EXPECT_TRUE(C32::InvokeI_CryptRemoveLruEntry(static_cast<void**>(hEntry1), 0, nullptr).has_value());
    EXPECT_TRUE(C32::InvokeI_CryptReleaseLruEntry(static_cast<HLOCAL>(hEntry1)).has_value());
    EXPECT_TRUE(C32::InvokeI_CryptFlushLruCache(std::bit_cast<std::uintptr_t>(hCache), 0, nullptr).has_value());
    CbNt::Testing::ExpectPtrNonNull(C32::InvokeI_CryptFreeLruCache(hCache, 0, nullptr), "InvokeI_CryptFreeLruCache");
    EXPECT_GE(g_lruFreeCount.load(std::memory_order_relaxed), 1U);

    // D. Cert / CTL / OID / DefaultContext / Countersign / Locator / Diag / Protect boundaries
    //    Open a real live certificate from system ROOT store to verify CertEnumCertificateContextProperties & CTL entry creation live!
    void* hMemStore = C32::InvokeCertOpenStore(std::bit_cast<const char*>(static_cast<std::uintptr_t>(2U)), 0U, 0U, 0U, nullptr).value_or(nullptr);
    ASSERT_NE(hMemStore, nullptr);

    void* hRootStore = C32::InvokeCertOpenSystemStoreW(0U, L"ROOT").value_or(nullptr);
    const void* pRealCert = (hRootStore != nullptr) ? C32::InvokeCertEnumCertificatesInStore(hRootStore, nullptr).value_or(nullptr) : nullptr;
    ASSERT_NE(pRealCert, nullptr);

    ::SetLastError(0U);
    const auto firstProp = C32::InvokeCertEnumCertificateContextProperties(pRealCert, 0U);
    ASSERT_TRUE(firstProp.has_value());
    EXPECT_TRUE(*firstProp != 0U || ::GetLastError() == 0U);
    EXPECT_LE(*firstProp, 0xFFFFU);
    std::uint32_t cbCtlEntry = 0U;
    EXPECT_NE(C32::InvokeCertCreateCTLEntryFromCertificateContextProperties(pRealCert, 0U, nullptr, 0U, nullptr, nullptr, &cbCtlEntry).value_or(0), 0);
    EXPECT_GT(cbCtlEntry, 0U);
    void* nextSubj = nullptr;
    {
        // Build a real in-memory PKCS#7 CTL_CONTEXT via CryptEncodeObjectEx(PKCS_CTL=37) + CryptMsgOpenToEncode + CertCreateCTLContext
        char ctlUsageOid[] = "1.3.6.1.5.5.7.3.1";
        char* usagePtr = ctlUsageOid;
        char sha1Oid[] = "1.3.14.3.2.26";
        struct LocalCtlUsage
        {
            std::uint32_t cUsageId;
            char** rgpszUsageId;
        };
        struct LocalAlgId
        {
            char* pszObjId;
            LocalCryptoBlob parameters;
        };
        struct LocalCtlInfo
        {
            std::uint32_t dwVersion;
            LocalCtlUsage subjectUsage;
            LocalCryptoBlob listId;
            LocalCryptoBlob seqNum;
            FILETIME thisUpdate;
            FILETIME nextUpdate;
            LocalAlgId subjectAlgorithm;
            std::uint32_t cCtlEntry;
            void* rgCtlEntry;
            std::uint32_t cExtension;
            void* rgExtension;
        };
        LocalCtlInfo ctlInfo{};
        ctlInfo.subjectUsage.cUsageId = 1U;
        ctlInfo.subjectUsage.rgpszUsageId = &usagePtr;
        ctlInfo.thisUpdate.dwLowDateTime = 1U;
        ctlInfo.thisUpdate.dwHighDateTime = 0x01D00000U;
        ctlInfo.subjectAlgorithm.pszObjId = sha1Oid;
        std::uint8_t* ctlDer = nullptr;
        std::uint32_t cbCtlDer = 0U;
        ASSERT_NE(C32::InvokeCryptEncodeObjectEx(
            0x00010001U /*X509_ASN_ENCODING|PKCS_7_ASN_ENCODING*/,
            std::bit_cast<const char*>(static_cast<std::uintptr_t>(37U) /*PKCS_CTL*/),
            &ctlInfo, 0x8000U /*CRYPT_ENCODE_ALLOC_FLAG*/, nullptr, &ctlDer, &cbCtlDer).value_or(0), 0);
        ASSERT_NE(ctlDer, nullptr);

        struct LocalSignedEncodeInfo
        {
            std::uint32_t cbSize;
            std::uint32_t cSigners;
            void* rgSigners;
            std::uint32_t cCertEncoded;
            void* rgCertEncoded;
            std::uint32_t cCrlEncoded;
            void* rgCrlEncoded;
        };
        LocalSignedEncodeInfo sInfo{};
        sInfo.cbSize = sizeof(sInfo);
        char oidCtl[] = "1.3.6.1.4.1.311.10.1";
        void* hMsg = C32::InvokeCryptMsgOpenToEncode(0x00010001U, 0U, 2U /*CMSG_SIGNED*/, &sInfo, oidCtl, nullptr).value_or(nullptr);
        ASSERT_NE(hMsg, nullptr);
        ASSERT_NE(C32::InvokeCryptMsgUpdate(hMsg, ctlDer, cbCtlDer, 1).value_or(0), 0);
        std::uint32_t cbMsg = 0U;
        ASSERT_NE(C32::InvokeCryptMsgGetParam(hMsg, 2U /*CMSG_CONTENT_PARAM*/, 0U, nullptr, &cbMsg).value_or(0), 0);
        std::vector<std::uint8_t> msgBuf(cbMsg);
        ASSERT_NE(C32::InvokeCryptMsgGetParam(hMsg, 2U, 0U, msgBuf.data(), &cbMsg).value_or(0), 0);
        const void* pCtl = C32::InvokeCertCreateCTLContext(0x00010001U, msgBuf.data(), cbMsg).value_or(nullptr);
        ASSERT_NE(pCtl, nullptr);

        // Live call on real in-memory CTL_CONTEXT (empty subjects -> returns 0 + sets nextSubj=nullptr)
        EXPECT_EQ(C32::InvokeCertEnumSubjectInSortedCTL(pCtl, &nextSubj, nullptr, nullptr).value_or(1), 0);
        EXPECT_EQ(nextSubj, nullptr);

        // Live CryptMsgCountersign on real in-memory CMSG_SIGNED handle (0 countersigners -> FALSE cleanly)
        EXPECT_EQ(C32::InvokeCryptMsgCountersign(hMsg, 0U, 0U, nullptr).value_or(1), 0);

        CbNt::Testing::ExpectBoolTrue(C32::InvokeCertFreeCTLContext(pCtl), "InvokeCertFreeCTLContext");
        CbNt::Testing::ExpectBoolTrue(C32::InvokeCryptMsgClose(hMsg), "InvokeCryptMsgClose");
        ::LocalFree(ctlDer);
    }
    void* logoOut = nullptr;
    std::uint32_t cbLogo = 0U;
    EXPECT_EQ(C32::InvokeCertRetrieveLogoOrBiometricInfo(pRealCert, "1.3.6.1.5.5.7.1.12", 0U, 0U, 0U, nullptr, &logoOut, &cbLogo, nullptr).value_or(1), 0);
    if (logoOut != nullptr)
    {
        ::LocalFree(logoOut);
    }
    CbNt::Testing::ExpectBoolFlag(C32::InvokeCertFreeCertificateContext(pRealCert), "InvokeCertFreeCertificateContext");
    if (hRootStore != nullptr)
    {
        CbNt::Testing::ExpectBoolTrue(C32::InvokeCertCloseStore(hRootStore, 0U), "InvokeCertCloseStore");
    }
    std::uint32_t selCnt = 0U;
    void* selChains = nullptr;
    EXPECT_EQ(C32::InvokeCertSelectCertificateChains(nullptr, 0U, nullptr, 0U, nullptr, hMemStore, &selCnt, &selChains).value_or(0), 1);
    EXPECT_EQ(selCnt, 0U);
    if (selChains != nullptr)
    {
        static_cast<void>(C32::InvokeCertFreeCertificateChainList(static_cast<void**>(selChains)));
    }
    struct LocalRevStatus { std::uint32_t cbSize; std::uint32_t dwIndex; std::uint32_t dwError; std::uint32_t dwReason; std::int32_t fHasFreshnessTime; std::uint32_t dwFreshnessTime; };
    LocalRevStatus revSt{};
    revSt.cbSize = sizeof(revSt);
    EXPECT_EQ(C32::InvokeCertVerifyRevocation(1U, 1U, 0U, nullptr, 0U, nullptr, &revSt).value_or(0), 1);

    void* hOidSet = C32::InvokeCryptInitOIDFunctionSet("CryptDllEncodeObject", 0U).value_or(nullptr);
    ASSERT_NE(hOidSet, nullptr);
    void* defFnAddr = nullptr;
    void* hDefFn = nullptr;
    EXPECT_EQ(C32::InvokeCryptGetDefaultOIDFunctionAddress(hOidSet, 1U, L"cbnt_nonexistent_oid_999.dll", 0U, &defFnAddr, &hDefFn).value_or(1), 0);
    EXPECT_EQ(C32::InvokeCryptInstallOIDFunctionAddress(nullptr, 1U, "CbntNonexistentFunc", 0U, nullptr, 0U).value_or(0), 1);
    void* hDefCtx = nullptr;
    ASSERT_EQ(C32::InvokeCryptInstallDefaultContext(0U, 1U, nullptr, 0U, nullptr, &hDefCtx).value_or(0), 1);
    ASSERT_NE(hDefCtx, nullptr);
    EXPECT_EQ(C32::InvokeCryptUninstallDefaultContext(hDefCtx, 0U, nullptr).value_or(0), 1);

    {
        Fix::ScopedRestrictedThreadToken restr;
        ASSERT_TRUE(restr.Active());
        EXPECT_EQ(C32::InvokeCryptRegisterDefaultOIDFunction(1U, "CbntNoOpFunc", 0U, L"cbnt_none.dll").value_or(1), 0);
        EXPECT_EQ(C32::InvokeCryptUnregisterDefaultOIDFunction(1U, "CbntNoOpFunc", L"cbnt_none.dll").value_or(1), 0);
        EXPECT_EQ(C32::InvokeCryptRegisterOIDFunction(1U, "CbntNoOpFunc", "1.3.6.1.4.1.99999.1", L"cbnt_none.dll", "CbntFn").value_or(1), 0);
        EXPECT_EQ(C32::InvokeCryptUnregisterOIDFunction(1U, "CbntNoOpFunc", "1.3.6.1.4.1.99999.1").value_or(1), 0);
        EXPECT_EQ(C32::InvokeCryptSetOIDFunctionValue(1U, "CbntNoOpFunc", "1.3.6.1.4.1.99999.1", L"Val", REG_DWORD, nullptr, 0U).value_or(1), 0);
    }

    EXPECT_TRUE(C32::InvokeCryptObjectLocatorFree(nullptr).has_value());
    EXPECT_TRUE(C32::InvokeCryptObjectLocatorRelease(0U, nullptr).has_value());
    std::int64_t diagOut = 0LL;
    EXPECT_TRUE(C32::InvokeI_CertDiagControl(0xFFFFFFFFU, nullptr, &diagOut).has_value());
    std::array<std::uint8_t, 4> bogusSslDer{ 0x30U, 0x02U, 0x05U, 0x00U };
    void* sslOutPtr = nullptr;
    std::uint32_t sslOutCb = 0U;
    EXPECT_EQ(C32::InvokeI_CertProcessSslHandshake(bogusSslDer.data(), 4U, nullptr, 0U, &sslOutPtr, std::bit_cast<std::uintptr_t>(&sslOutCb)).value_or(1U), 0U);
    if (sslOutPtr != nullptr) ::LocalFree(sslOutPtr);
    void* protOutPtr = nullptr;
    std::uint32_t protOut = 0U;
    EXPECT_EQ(C32::InvokeI_CertProtectFunction(0xFFFFFFFFU, 0U, nullptr, nullptr, 0, &protOutPtr, &protOut).value_or(1U), 0U);
    if (protOutPtr != nullptr) ::LocalFree(protOutPtr);
    std::uint8_t* srvOut = nullptr;
    std::uint32_t srvOutSz = 0U;
    EXPECT_NE(C32::InvokeI_CertSrvProtectFunction(nullptr, 0xFFFFFFFFU, 0U, nullptr, nullptr, 0U, &srvOut, &srvOutSz, nullptr, nullptr).value_or(0U), 0U);

    CbNt::Testing::ExpectBoolTrue(C32::InvokeCertCloseStore(hMemStore, 0U), "InvokeCertCloseStore");
}

// ============================================================================
// 5. Ws2_32 (58 remaining) -> 100% callable Build 26100
// ============================================================================
TEST(Func_Cap2_Wave1, Ws2_32CompleteRemaining)
{
    Fix::ScopedWinsock wsa;
    ASSERT_TRUE(wsa.Valid());

    // A. Positive 32-bit/Ex catalog enumerations (size query + fill!)
    std::uint32_t nspLen32 = 0U;
    CbNt::Testing::ExpectNt26340OrErr(WS::InvokeWSCEnumNameSpaceProviders32(&nspLen32, nullptr), "InvokeWSCEnumNameSpaceProviders32");
    if (nspLen32 > 0U)
    {
        std::vector<std::uint8_t> buf(nspLen32);
        EXPECT_GT(WS::InvokeWSCEnumNameSpaceProviders32(&nspLen32, buf.data()).value_or(-1), 0);
    }
    std::uint32_t nspExLen32 = 0U;
    CbNt::Testing::ExpectNt26340OrErr(WS::InvokeWSCEnumNameSpaceProvidersEx32(&nspExLen32, nullptr), "InvokeWSCEnumNameSpaceProvidersEx32");
    if (nspExLen32 > 0U)
    {
        std::vector<std::uint8_t> buf(nspExLen32);
        EXPECT_GT(WS::InvokeWSCEnumNameSpaceProvidersEx32(&nspExLen32, buf.data()).value_or(-1), 0);
    }
    std::uint32_t protoLen32 = 0U;
    std::int32_t wscErr = 0;
    CbNt::Testing::ExpectNt26340OrErr(WS::InvokeWSCEnumProtocols32(nullptr, nullptr, &protoLen32, &wscErr), "InvokeWSCEnumProtocols32");
    if (protoLen32 > 0U)
    {
        std::vector<std::uint8_t> buf(protoLen32);
        EXPECT_GT(WS::InvokeWSCEnumProtocols32(nullptr, buf.data(), &protoLen32, &wscErr).value_or(-1), 0);
    }
    std::uint32_t protoExLen = 0U;
    CbNt::Testing::ExpectValIn(WS::InvokeWSCEnumProtocolsEx(nullptr, nullptr, &protoExLen, &wscErr, nullptr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeWSCEnumProtocolsEx");
    if (protoExLen > 0U)
    {
        std::vector<std::uint8_t> buf(protoExLen);
        EXPECT_NE(WS::InvokeWSCEnumProtocolsEx(nullptr, buf.data(), &protoExLen, &wscErr, nullptr).value_or(0U), 0U);
    }

    // B. GetAddrInfoExCancel / OverlappedResult / SetAddrInfoExA/W
    HANDLE cancelH = nullptr;
    EXPECT_NE(WS::InvokeGetAddrInfoExCancel(&cancelH).value_or(0), 0);
    OVERLAPPED ovZero{};
    EXPECT_EQ(WS::InvokeGetAddrInfoExOverlappedResult(&ovZero).value_or(-1), 0);
    EXPECT_NE(WS::InvokeSetAddrInfoExA(nullptr, nullptr, nullptr, 0U, nullptr, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(WS::InvokeSetAddrInfoExW(nullptr, nullptr, nullptr, 0U, nullptr, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr).value_or(0), 0);

    // C. Legacy WSAAsyncGet* + WSACancelAsyncRequest (real HWND_MESSAGE + immediate cancel!)
    Fix::ScopedMessageWindow msgWin;
    ASSERT_TRUE(msgWin.Valid());
    std::array<char, 1024> asyncBuf{};
    const std::array<char, 4> loopbackAddr{ 127, 0, 0, 1 };
    auto cancelIfValid = [](HANDLE h) noexcept {
        if (h != nullptr)
        {
            CbNt::Testing::ExpectValEq(WS::InvokeWSACancelAsyncRequest(h), 0ULL, "InvokeWSACancelAsyncRequest");
        }
    };
    const auto hGaAddr = WS::InvokeWSAAsyncGetHostByAddr(msgWin.Get(), WM_USER + 1U, loopbackAddr.data(), 4, 2, asyncBuf.data(), 1024);
    ASSERT_TRUE(hGaAddr.has_value());
    cancelIfValid(*hGaAddr);
    const auto hGaName = WS::InvokeWSAAsyncGetHostByName(msgWin.Get(), WM_USER + 2U, "localhost", asyncBuf.data(), 1024);
    ASSERT_TRUE(hGaName.has_value());
    cancelIfValid(*hGaName);
    const auto hGaPName = WS::InvokeWSAAsyncGetProtoByName(msgWin.Get(), WM_USER + 3U, "tcp", asyncBuf.data(), 1024);
    ASSERT_TRUE(hGaPName.has_value());
    cancelIfValid(*hGaPName);
    const auto hGaPNum = WS::InvokeWSAAsyncGetProtoByNumber(msgWin.Get(), WM_USER + 4U, 6, asyncBuf.data(), 1024);
    ASSERT_TRUE(hGaPNum.has_value());
    cancelIfValid(*hGaPNum);
    const auto hGaSName = WS::InvokeWSAAsyncGetServByName(msgWin.Get(), WM_USER + 5U, "http", "tcp", asyncBuf.data(), 1024);
    ASSERT_TRUE(hGaSName.has_value());
    cancelIfValid(*hGaSName);
    const auto hGaSPort = WS::InvokeWSAAsyncGetServByPort(msgWin.Get(), WM_USER + 6U, 0x5000, "tcp", asyncBuf.data(), 1024);
    ASSERT_TRUE(hGaSPort.has_value());
    cancelIfValid(*hGaSPort);
    const auto rCancelNull = WS::InvokeWSACancelAsyncRequest(nullptr);
    ASSERT_TRUE(rCancelNull.has_value());
    EXPECT_TRUE(*rCancelNull == 0 || *rCancelNull == -1);

    // D. WSAConnectByList / WSAConnectByNameA / W / WSAJoinLeaf / WSAGetQOSByName
    constexpr std::uintptr_t kInvalidSock = ~static_cast<std::uintptr_t>(0U);
    std::uint32_t locLen = 0U;
    std::uint32_t remLen = 0U;
    EXPECT_EQ(WS::InvokeWSAConnectByList(kInvalidSock, nullptr, &locLen, nullptr, &remLen, nullptr, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(WS::InvokeWSAConnectByNameA(kInvalidSock, nullptr, nullptr, &locLen, nullptr, &remLen, nullptr, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(WS::InvokeWSAConnectByNameW(kInvalidSock, nullptr, nullptr, &locLen, nullptr, &remLen, nullptr, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(WS::InvokeWSAJoinLeaf(kInvalidSock, nullptr, 0, nullptr, nullptr, nullptr, nullptr, 0U).value_or(0U), kInvalidSock);
    EXPECT_EQ(WS::InvokeWSAGetQOSByName(kInvalidSock, nullptr, nullptr).value_or(1), 0);

    // E. Service Class, Lookup A, NSPIoctl, AdvertiseProvider, ProviderCompleteAsyncCall, ProviderConfigChange
    GUID bogusGuid{ 0xAA112233U, 0x4455U, 0x6677U, { 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU } };
#if defined(_M_X64)
    std::array<char, 64> scBufA{};
    std::array<wchar_t, 64> scBufW{};
    std::uint32_t scLenA = static_cast<std::uint32_t>(scBufA.size());
    std::uint32_t scLenW = static_cast<std::uint32_t>(scBufW.size());
    EXPECT_EQ(WS::InvokeWSAGetServiceClassNameByClassIdA(&bogusGuid, scBufA.data(), &scLenA).value_or(0), -1);
    EXPECT_EQ(WS::InvokeWSAGetServiceClassNameByClassIdW(&bogusGuid, scBufW.data(), &scLenW).value_or(0), -1);
#else
    {
        const auto rSc = Fix::RunSelfChildProbe("crosshost_ws2_uninit", 15000U);
        ASSERT_TRUE(rSc.launched) << rSc.output;
        EXPECT_FALSE(rSc.timedOut) << rSc.output;
        EXPECT_EQ(rSc.exitCode, 0U) << rSc.output;
    }
#endif
    EXPECT_EQ(WS::InvokeWSAInstallServiceClassA(nullptr).value_or(0), -1);
    EXPECT_EQ(WS::InvokeWSAInstallServiceClassW(nullptr).value_or(0), -1);
    EXPECT_EQ(WS::InvokeWSARemoveServiceClass(&bogusGuid).value_or(0), -1);

    HANDLE hLookA = nullptr;
    std::array<std::uint8_t, 128> emptyQs{};
    EXPECT_EQ(WS::InvokeWSALookupServiceBeginA(emptyQs.data(), 0U, &hLookA).value_or(0), -1);
    std::uint32_t lookLen = 0U;
    EXPECT_EQ(WS::InvokeWSALookupServiceNextA(nullptr, 0U, &lookLen, nullptr).value_or(0), -1);
    std::uint32_t nspRet = 0U;
    EXPECT_EQ(WS::InvokeWSANSPIoctl(nullptr, 0U, nullptr, 0U, nullptr, 0U, &nspRet, nullptr).value_or(0), -1);
    EXPECT_EQ(WS::InvokeWSAAdvertiseProvider(&bogusGuid, nullptr).value_or(0), -1);
    EXPECT_NE(WS::InvokeWSAProviderCompleteAsyncCall(nullptr, 0).value_or(0), 0);
    HANDLE hProvCfg = nullptr;
    const auto rProvCfg = WS::InvokeWSAProviderConfigChange(&hProvCfg, nullptr, nullptr);
    ASSERT_TRUE(rProvCfg.has_value());
    EXPECT_EQ(*rProvCfg, 0);
    if (hProvCfg != nullptr && hProvCfg != INVALID_HANDLE_VALUE)
    {
        ::CloseHandle(hProvCfg);
    }

    // F. Restricted-token WSC catalog mutators (all 19 WSC* APIs, valid strings + Low-IL token -> zero catalog mutation!)
    //    Collect results inside restricted token scope and assert AFTER reverting token (so GTest never tries to create a thread under Low-IL!)
    CbNt::Testing::ChildOutcomeTracker wscVerify;
    {
        Fix::ScopedRestrictedThreadToken restr;
        ASSERT_TRUE(restr.Active());
        std::int32_t errOut = 0;
        std::uint32_t catId = 0U;
        std::uint32_t prevCat = 0U;
        wchar_t nsIdent[] = L"CbntRestrictedNs";
        wchar_t nsPath[] = L"Z:\\cbnt_nonexistent_nsp.dll";
        wscVerify.VerifyWin32Err(WS::InvokeWSCDeinstallProvider(&bogusGuid, &errOut), "WSCDeinstallProvider[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCDeinstallProviderEx(&bogusGuid, &errOut, 0U), "WSCDeinstallProviderEx[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCInstallNameSpace(nsIdent, nsPath, 12U, 1U, &bogusGuid), "WSCInstallNameSpace[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCInstallNameSpaceEx(nsIdent, nsPath, 12U, 1U, &bogusGuid, nullptr), "WSCInstallNameSpaceEx[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCInstallNameSpaceEx2(nsIdent, nsPath, 12U, 1U, &bogusGuid, nullptr, 0U), "WSCInstallNameSpaceEx2[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCInstallProvider(&bogusGuid, nsPath, nullptr, 0U, &errOut), "WSCInstallProvider[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCInstallProviderEx(&bogusGuid, nsPath, nullptr, 0U, &catId, 0U, nullptr), "WSCInstallProviderEx[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCSetApplicationCategory(nsPath, 27U, nullptr, 0U, 0U, &prevCat, &errOut), "WSCSetApplicationCategory[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCSetApplicationCategoryEx(nsPath, 27U, nullptr, 0U, 0U, &prevCat, &errOut, 0U), "WSCSetApplicationCategoryEx[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCUnInstallNameSpace(&bogusGuid), "WSCUnInstallNameSpace[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCUnInstallNameSpaceEx2(&bogusGuid, 0U), "WSCUnInstallNameSpaceEx2[restricted]");
        std::array<std::uint16_t, 32> wscExStruct{};
        wscVerify.VerifyWin32Err(WS::InvokeWSCUpdateProviderEx(&bogusGuid, nsPath, nullptr, 0U, &catId, wscExStruct.data()), "WSCUpdateProviderEx[restricted]");
#if defined(_M_X64)
        wscVerify.VerifyWin32Err(WS::InvokeWSCDeinstallProvider32(&bogusGuid, &errOut), "WSCDeinstallProvider32[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCInstallNameSpace32(nsIdent, nsPath, 12U, 1U, &bogusGuid), "WSCInstallNameSpace32[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCInstallNameSpaceEx32(nsIdent, nsPath, 12U, 1U, &bogusGuid, nullptr), "WSCInstallNameSpaceEx32[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCInstallProvider64_32(&bogusGuid, nsPath, nullptr, 0U, &errOut), "WSCInstallProvider64_32[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCInstallProviderAndChains64_32(&bogusGuid, nsPath, nullptr, nullptr, 0U, nullptr, 0U, &catId, &errOut), "WSCInstallProviderAndChains64_32[restricted]");
        wscVerify.VerifyWin32Err(WS::InvokeWSCUnInstallNameSpace32(&bogusGuid), "WSCUnInstallNameSpace32[restricted]");
#else
        wscVerify.VerifyCond(!WS::ResolveWSCDeinstallProvider32().has_value(), "WSCDeinstallProvider32[wow64_absent]");
        wscVerify.VerifyCond(!WS::ResolveWSCInstallNameSpace32().has_value(), "WSCInstallNameSpace32[wow64_absent]");
        wscVerify.VerifyCond(!WS::ResolveWSCInstallNameSpaceEx32().has_value(), "WSCInstallNameSpaceEx32[wow64_absent]");
        wscVerify.VerifyCond(!WS::ResolveWSCInstallProvider64_32().has_value(), "WSCInstallProvider64_32[wow64_absent]");
        wscVerify.VerifyCond(!WS::ResolveWSCInstallProviderAndChains64_32().has_value(), "WSCInstallProviderAndChains64_32[wow64_absent]");
        wscVerify.VerifyCond(!WS::ResolveWSCUnInstallNameSpace32().has_value(), "WSCUnInstallNameSpace32[wow64_absent]");
#endif
    }
    EXPECT_EQ(wscVerify.FailCount(), 0U);

    // G. WahQueueUserApc / WahWaitForNotification / WahWriteLSPEvent
    EXPECT_NE(WS::InvokeWahQueueUserApc(0U, nullptr, nullptr, 0U).value_or(0U), 0U);
    EXPECT_NE(WS::InvokeWahWaitForNotification(nullptr, nullptr, nullptr, nullptr).value_or(0U), 0U);
    CbNt::Testing::ExpectValNe(WS::InvokeWahWriteLSPEvent(0U, 0U), 0ULL, "InvokeWahWriteLSPEvent");

    // H. Child-isolated subprocess covering WinHttp/CfgMgr32/Ws2_32/Crypt32 restricted & global-state exports
    const auto rChild = Fix::RunSelfChildProbe("wave1_restricted_boundaries", 15000U);
    ASSERT_TRUE(rChild.launched);
    EXPECT_FALSE(rChild.timedOut);
    EXPECT_EQ(rChild.exitCode, 0U);
}

} // namespace
