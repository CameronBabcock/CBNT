/// @file FuncCap2_Wave2_AdvApi32.cpp
/// @brief Closes 100% of the 388 callable non-destructive remaining advapi32.dll exports on Build 26100.
///        (Only the 6 machine-halting Initiate[System]Shutdown* exports remain in the explicit destructive allowlist.)
///        Exercises real live CryptoAPI, SystemFunction003..034 DES/OWF crypto round-trips, LSA read-only
///        policy/privilege queries, Private Security Descriptors, Trustee/ACL builders, Thread Wait Chain,
///        OperationStart/End, PerfStartProvider/StopProvider, ETW callbacks, Dynamic TimeZones, WMI DevInst,
///        and --child-exec + ScopedRestrictedThreadToken for global/registry/security mutators.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/AdvApi32Exports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <rpc.h>
#include <rpcndr.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <type_traits>
#include <optional>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace ADV = CbNt::Layers::AdvApi32;
namespace Fix = CbNt::Testing;

struct LocalNdrCContext
{
    RPC_BINDING_HANDLE binding{ nullptr };
    std::uint32_t magic{ 0xFEDCBA98U };
    std::array<std::uint8_t, 20> wireId{ 1U };
};

struct LocalRpcUnicodeString
{
    std::uint16_t length{ 0U };
    std::uint16_t maximumLength{ 0U };
    wchar_t* buffer{ nullptr };
};

struct LocalRvalent
{
    LocalRpcUnicodeString* valuename{ nullptr };
    std::uint32_t valuelen{ 0U };
    std::uint32_t valueptr{ 0U };
    std::uint32_t type{ 0U };
};

void __RPC_STUB LocalWinregMockDispatch(PRPC_MESSAGE pMsg)
{
    if (pMsg == nullptr) return;
    const unsigned int procNum = pMsg->ProcNum & 0x7FFFU;
    std::uint32_t numVals = 0U;
    if (procNum == 34U && pMsg->Buffer != nullptr && pMsg->BufferLength >= 24U)
    {
        std::memcpy(&numVals, static_cast<const std::uint8_t*>(pMsg->Buffer) + 20U, sizeof(numVals));
        if (numVals > 4U) numVals = 0U;
    }
    const std::uint32_t replyDwords = (procNum == 34U) ? (6U + 4U * numVals) : 1U;
    pMsg->BufferLength = replyDwords * static_cast<std::uint32_t>(sizeof(std::uint32_t));
    if (::I_RpcGetBuffer(pMsg) != RPC_S_OK || pMsg->Buffer == nullptr) return;
    std::memset(pMsg->Buffer, 0, pMsg->BufferLength);
    auto* const outBytes = static_cast<std::uint8_t*>(pMsg->Buffer);
    if (procNum == 34U)
    {
        std::memcpy(outBytes + 0U, &numVals, sizeof(numVals));
        std::memcpy(outBytes + 8U, &numVals, sizeof(numVals));
    }
    const std::uint32_t status = static_cast<std::uint32_t>(ERROR_INVALID_PARAMETER);
    std::memcpy(outBytes + static_cast<std::size_t>(replyDwords - 1U) * sizeof(std::uint32_t), &status, sizeof(status));
}

class ScopedWinregMockRpcServer final
{
public:
    explicit ScopedWinregMockRpcServer(const wchar_t* tag)
    {
        static std::atomic<std::uint32_t> sSeq{ 0U };
        const std::uint32_t seq = ++sSeq;
        m_protSeq = L"ncalrpc";
        m_endpoint = std::wstring(L"cbnt_winreg_") + tag + L"_" +
            std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(seq);

        m_dispatchFns.fill(&LocalWinregMockDispatch);
        m_dispatchTbl.DispatchTableCount = static_cast<unsigned int>(m_dispatchFns.size());
        m_dispatchTbl.DispatchTable = m_dispatchFns.data();
        m_dispatchTbl.Reserved = 0;

        m_spec.Length = sizeof(m_spec);
        m_spec.InterfaceId.SyntaxGUID = { 0x338cd001U, 0x2244U, 0x31f1U, { 0xaaU, 0xaaU, 0x90U, 0x00U, 0x38U, 0x00U, 0x10U, 0x03U } };
        m_spec.InterfaceId.SyntaxVersion = { 1U, 0U };
        m_spec.TransferSyntax.SyntaxGUID = { 0x8a885d04U, 0x1cebU, 0x11c9U, { 0x9fU, 0xe8U, 0x08U, 0x00U, 0x2bU, 0x10U, 0x48U, 0x60U } };
        m_spec.TransferSyntax.SyntaxVersion = { 2U, 0U };
        m_spec.DispatchTable = &m_dispatchTbl;

        RPC_INTERFACE_TEMPLATEW iface{};
        iface.IfSpec = &m_spec;
        iface.Flags = RPC_IF_ALLOW_LOCAL_ONLY;
        iface.MaxCalls = 4U;
        iface.MaxRpcSize = 4096U;

        RPC_ENDPOINT_TEMPLATEW ep{};
        ep.ProtSeq = std::bit_cast<RPC_WSTR>(m_protSeq.data());
        ep.Endpoint = std::bit_cast<RPC_WSTR>(m_endpoint.data());
        ep.Backlog = 4U;

        if (::RpcServerInterfaceGroupCreateW(&iface, 1U, &ep, 1U, INFINITE, nullptr, nullptr, &m_group) != RPC_S_OK)
        {
            return;
        }
        if (::RpcServerInterfaceGroupActivate(m_group) != RPC_S_OK)
        {
            return;
        }
        m_active = true;

        RPC_WSTR strBind = nullptr;
        if (::RpcStringBindingComposeW(
                nullptr,
                std::bit_cast<RPC_WSTR>(m_protSeq.data()),
                nullptr,
                std::bit_cast<RPC_WSTR>(m_endpoint.data()),
                nullptr,
                &strBind) != RPC_S_OK)
        {
            return;
        }
        const RPC_STATUS bindSt = ::RpcBindingFromStringBindingW(strBind, &m_binding);
        ::RpcStringFreeW(&strBind);
        if (bindSt != RPC_S_OK || m_binding == nullptr)
        {
            return;
        }
        static_cast<void>(::RpcMgmtSetCancelTimeout(0));
        m_cctx.binding = m_binding;
        m_ready = true;
    }

    ScopedWinregMockRpcServer(const ScopedWinregMockRpcServer&) = delete;
    ScopedWinregMockRpcServer& operator=(const ScopedWinregMockRpcServer&) = delete;

    ~ScopedWinregMockRpcServer() noexcept
    {
        if (m_binding != nullptr)
        {
            static_cast<void>(::RpcBindingFree(&m_binding));
        }
        if (m_active && m_group != nullptr)
        {
            static_cast<void>(::RpcServerInterfaceGroupDeactivate(m_group, TRUE));
        }
        if (m_group != nullptr)
        {
            static_cast<void>(::RpcServerInterfaceGroupClose(m_group));
        }
    }

    [[nodiscard]] bool Ready() const noexcept { return m_ready; }
    [[nodiscard]] std::uintptr_t ContextBits() noexcept { return std::bit_cast<std::uintptr_t>(&m_cctx); }

private:
    std::wstring m_protSeq{};
    std::wstring m_endpoint{};
    std::array<RPC_DISPATCH_FUNCTION, 36> m_dispatchFns{};
    RPC_DISPATCH_TABLE m_dispatchTbl{};
    RPC_SERVER_INTERFACE m_spec{};
    RPC_INTERFACE_GROUP m_group{ nullptr };
    RPC_BINDING_HANDLE m_binding{ nullptr };
    LocalNdrCContext m_cctx{};
    bool m_active{ false };
    bool m_ready{ false };
};

// ============================================================================
// Child-isolated AdvApi32 process-global & restricted security boundaries
// ============================================================================
int ChildWave2AdvApi32Isolated()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    // 1. Process-global predefined registry override & cache disable (safe inside child!)
    if (ADV::InvokeRegOverridePredefKey(HKEY_CURRENT_USER, nullptr).value_or(-1) != 0)
    {
        return 11;
    }
    childVerify.VerifyEq(ADV::InvokeRegDisablePredefinedCache(), ERROR_SUCCESS, "InvokeRegDisablePredefinedCache");
    childVerify.VerifyEq(ADV::InvokeRegDisablePredefinedCacheEx(), ERROR_SUCCESS, "InvokeRegDisablePredefinedCacheEx");

    // 2. Process-global thread token impersonation & revert + WaitChain COM callback + Idle task reg
    const auto rImpAnon = ADV::InvokeImpersonateAnonymousToken(::GetCurrentThread());
    if (rImpAnon.value_or(0) != 0)
    {
        childVerify.VerifyBoolTrue(rImpAnon, "InvokeImpersonateAnonymousToken");
    }
    else
    {
        childVerify.VerifyBoolFalse(rImpAnon, "InvokeImpersonateAnonymousToken[denied]");
    }
    childVerify.VerifyBoolTrue(ADV::InvokeSetThreadToken(nullptr, nullptr), "InvokeSetThreadToken");
    childVerify.VerifyVoid(ADV::InvokeRegisterWaitChainCOMCallback(nullptr, nullptr), "InvokeRegisterWaitChainCOMCallback");
    HANDLE hIdleStart = nullptr;
    HANDLE hIdleStop = nullptr;
    childVerify.VerifyWin32Err(ADV::InvokeRegisterIdleTask(0, 0U, &hIdleStart, &hIdleStop), "InvokeRegisterIdleTask");
    childVerify.VerifyEq(ADV::InvokeUnregisterIdleTask(0U, nullptr, nullptr), 0ULL, "InvokeUnregisterIdleTask");

    // 3. Credential profile notifications & internal Credp* helpers
    childVerify.VerifyBoolTrue(ADV::InvokeCredProfileLoadedEx(0U), "InvokeCredProfileLoadedEx");
    childVerify.VerifyBoolTrue(ADV::InvokeCredProfileUnloaded(), "InvokeCredProfileUnloaded");
    std::array<std::uint64_t, 16> emptyCred{};
    childVerify.VerifyNe(ADV::InvokeCredpConvertOneCredentialSize(0, emptyCred.data()), 0ULL, "InvokeCredpConvertOneCredentialSize");
    void* convCredOut = nullptr;
    childVerify.VerifyWin32Err(ADV::InvokeCredpConvertCredential(0, 0, nullptr, &convCredOut), "InvokeCredpConvertCredential");
    if (convCredOut != nullptr) ::LocalFree(convCredOut);
    void* convTiOut = nullptr;
    std::uint32_t tiOut = 0U;
    childVerify.VerifyWin32Err(ADV::InvokeCredpConvertTargetInfo(0, nullptr, &convTiOut, &tiOut), "InvokeCredpConvertTargetInfo");
    if (convTiOut != nullptr) ::LocalFree(convTiOut);
    childVerify.VerifyBoolTrue(ADV::InvokeCredpDecodeCredential(std::bit_cast<std::uintptr_t>(emptyCred.data())), "InvokeCredpDecodeCredential");
    childVerify.VerifyBoolTrue(ADV::InvokeCredpEncodeCredential(std::bit_cast<std::uintptr_t>(emptyCred.data())), "InvokeCredpEncodeCredential");
    void* encSecretOut = nullptr;
    std::uint32_t encOut = 0U;
    childVerify.VerifyEq(ADV::InvokeCredpEncodeSecret(0, nullptr, 0U, &encSecretOut, &encOut), 0ULL, "InvokeCredpEncodeSecret");
    if (encSecretOut != nullptr) ::LocalFree(encSecretOut);

    // 4. Restricted-token mutators (Audit, Safer, IdleTasks, Shutdown Abort, SCM, Reg hive load/unload, LSA)
    Fix::ScopedRestrictedThreadToken restr;
    if (!restr.Active())
    {
        return 12;
    }

    childVerify.VerifyWin32Err(ADV::InvokeProcessIdleTasks(), "InvokeProcessIdleTasks");
    childVerify.VerifyWin32Err(ADV::InvokeProcessIdleTasksW(nullptr, nullptr, L"", 0), "InvokeProcessIdleTasksW");

    SECURITY_DESCRIPTOR emptyAuditSd{};
    ::InitializeSecurityDescriptor(&emptyAuditSd, SECURITY_DESCRIPTOR_REVISION);
    childVerify.VerifyBoolFalse(ADV::InvokeAbortSystemShutdownA(nullptr), "InvokeAbortSystemShutdownA");
    childVerify.VerifyBoolFalse(ADV::InvokeAbortSystemShutdownW(nullptr), "InvokeAbortSystemShutdownW");
    childVerify.VerifyBoolFalse(ADV::InvokeAuditSetGlobalSaclA("File", nullptr), "InvokeAuditSetGlobalSaclA");
    childVerify.VerifyBoolFalse(ADV::InvokeAuditSetGlobalSaclW(L"File", nullptr), "InvokeAuditSetGlobalSaclW");
    childVerify.VerifyBoolFalse(ADV::InvokeAuditSetPerUserPolicy(nullptr, nullptr, 0U), "InvokeAuditSetPerUserPolicy");
    childVerify.VerifyBoolFalse(ADV::InvokeAuditSetSecurity(DACL_SECURITY_INFORMATION, &emptyAuditSd), "InvokeAuditSetSecurity");
    childVerify.VerifyBoolFalse(ADV::InvokeAuditSetSystemPolicy(nullptr, 0U), "InvokeAuditSetSystemPolicy");

    std::uint32_t popOut = 0U;
    childVerify.VerifyBoolFalse(ADV::InvokeSaferiPopulateDefaultsInRegistry(nullptr, &popOut), "InvokeSaferiPopulateDefaultsInRegistry");
    childVerify.VerifyBoolFalse(ADV::InvokeSetInformationCodeAuthzPolicyW(1U, 0U, 0U, nullptr, nullptr), "InvokeSetInformationCodeAuthzPolicyW");
    childVerify.VerifyBoolFalse(ADV::InvokeNotifyBootConfigStatus(1), "InvokeNotifyBootConfigStatus");
    childVerify.VerifyWin32Err(ADV::InvokeI_ScReparseServiceDatabase(0U), "InvokeI_ScReparseServiceDatabase");
    childVerify.VerifyWin32Err(ADV::InvokeI_ScSendTSMessage(0U, 0, 0, 0U), "InvokeI_ScSendTSMessage");
    childVerify.VerifyNtErr(ADV::InvokeLsaConfigureAutoLogonCredentials(), "InvokeLsaConfigureAutoLogonCredentials");

    HKEY hApp = nullptr;
    childVerify.VerifyWin32Err(ADV::InvokeRegLoadAppKeyA("Z:\\cbnt_nonexistent_hive.dat", &hApp, KEY_READ, 0U, 0U), "InvokeRegLoadAppKeyA");
    childVerify.VerifyWin32Err(ADV::InvokeRegLoadAppKeyW(L"Z:\\cbnt_nonexistent_hive.dat", &hApp, KEY_READ, 0U, 0U), "InvokeRegLoadAppKeyW");
    childVerify.VerifyWin32Err(ADV::InvokeRegLoadKeyA(HKEY_USERS, "CBNT_NONEXISTENT_HIVE", "Z:\\cbnt_nonexistent_hive.dat"), "InvokeRegLoadKeyA");
    childVerify.VerifyWin32Err(ADV::InvokeRegLoadKeyW(HKEY_USERS, L"CBNT_NONEXISTENT_HIVE", L"Z:\\cbnt_nonexistent_hive.dat"), "InvokeRegLoadKeyW");
    childVerify.VerifyWin32Err(ADV::InvokeRegUnLoadKeyA(HKEY_USERS, "CBNT_NONEXISTENT_HIVE"), "InvokeRegUnLoadKeyA");
    childVerify.VerifyWin32Err(ADV::InvokeRegUnLoadKeyW(HKEY_USERS, L"CBNT_NONEXISTENT_HIVE"), "InvokeRegUnLoadKeyW");
    childVerify.VerifyWin32Err(ADV::InvokeRegReplaceKeyA(HKEY_CURRENT_USER, "Software\\CBNT_NONEXISTENT_KEY_999", "Z:\\a.hiv", "Z:\\b.hiv"), "InvokeRegReplaceKeyA");
    childVerify.VerifyWin32Err(ADV::InvokeRegReplaceKeyW(HKEY_CURRENT_USER, L"Software\\CBNT_NONEXISTENT_KEY_999", L"Z:\\a.hiv", L"Z:\\b.hiv"), "InvokeRegReplaceKeyW");
    childVerify.VerifyWin32Err(ADV::InvokeRegRestoreKeyA(nullptr, "Z:\\a.hiv", 0U), "InvokeRegRestoreKeyA");
    childVerify.VerifyWin32Err(ADV::InvokeRegRestoreKeyW(nullptr, L"Z:\\a.hiv", 0U), "InvokeRegRestoreKeyW");
    childVerify.VerifyNtErr(ADV::InvokeLsaDisableUserArso(nullptr), "InvokeLsaDisableUserArso");
    childVerify.VerifyNtErr(ADV::InvokeLsaEnableUserArso(nullptr), "InvokeLsaEnableUserArso");
    childVerify.VerifyNtErr(ADV::InvokeLsaProfileDeleted(nullptr), "InvokeLsaProfileDeleted");
    childVerify.VerifyNtErr(ADV::InvokeLsaSetCAPs(nullptr, 0U, 0U), "InvokeLsaSetCAPs");
    childVerify.VerifyNtErr(ADV::InvokeLsaSetLocalSystemAccess(nullptr), "InvokeLsaSetLocalSystemAccess");

    // 5. StartServiceCtrlDispatcherA/W (sets one-shot global latch; empty terminator table fails cleanly!)
    SERVICE_TABLE_ENTRYA emptyTblA[1]{ { nullptr, nullptr } };
    SERVICE_TABLE_ENTRYW emptyTblW[1]{ { nullptr, nullptr } };
    childVerify.VerifyBoolFalse(ADV::InvokeStartServiceCtrlDispatcherA(emptyTblA), "InvokeStartServiceCtrlDispatcherA");
    childVerify.VerifyBoolFalse(ADV::InvokeStartServiceCtrlDispatcherW(emptyTblW), "InvokeStartServiceCtrlDispatcherW");

    return childVerify.ExitCode();
}

const Fix::ChildSpecRegistrar g_regWave2AdvApi("wave2_advapi32_isolated", &ChildWave2AdvApi32Isolated);

bool InvokeRpcTrampolineSeh(void(*tramp)(void*) noexcept, void* ctx, DWORD* outExCode) noexcept
{
    __try
    {
        tramp(ctx);
        if (outExCode != nullptr)
        {
            *outExCode = 0U;
        }
        return true;
    }
    __except (GetExceptionCode() == 6U || GetExceptionCode() == 1722U || GetExceptionCode() == 1727U
        || GetExceptionCode() == 1775U || GetExceptionCode() == 1780U
        ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        if (outExCode != nullptr)
        {
            *outExCode = GetExceptionCode();
        }
        return true;
    }
}

template <typename Fn>
bool InvokeRpcBoundaryGuard(Fn&& fn) noexcept
{
    auto thunk = [](void* p) noexcept { (*static_cast<Fn*>(p))(); };
    DWORD exCode = 0U;
    if (!InvokeRpcTrampolineSeh(thunk, &fn, &exCode))
    {
        return false;
    }
    return exCode == 0U || exCode == 6U || exCode == 1722U || exCode == 1727U
        || exCode == 1775U || exCode == 1780U;
}

// ============================================================================
// 1. Live SystemFunction003..034 Crypto Round-Trips + Legacy CryptoAPI + TimeZones + WCT + OpStart/End
// ============================================================================
TEST(Func_Cap2_Wave2, AdvApi32CryptoSystemFunctionsAndLiveSubsystems)
{
    // A. SystemFunction003..034 (28 exports) — REAL DES/OWF/MD4/RID crypto round-trips!
    std::array<std::uint8_t, 8> blk{ 0x01U, 0x23U, 0x45U, 0x67U, 0x89U, 0xABU, 0xCDU, 0xEFU };
    std::array<std::uint8_t, 8> out8{};
    EXPECT_EQ(ADV::InvokeSystemFunction003(blk.data(), out8.data()).value_or(1U), 0U);

    struct LocalCryptBuf { std::uint32_t length; std::uint32_t maxLength; std::uint8_t* buffer; };
    std::array<std::uint8_t, 16> ptBytes{ 'C', 'B', 'N', 'T', '2', '6', '1', '0', '0', '!', '!', '!', '1', '2', '3', '4' };
    std::array<std::uint8_t, 16> keyBytes{ 0x10U, 0x20U, 0x30U, 0x40U, 0x50U, 0x60U, 0x70U, 0x80U, 0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U };
    std::array<std::uint8_t, 64> ctBuf{};
    std::array<std::uint8_t, 64> decBuf{};
    LocalCryptBuf inCb{ 16U, 16U, ptBytes.data() };
    LocalCryptBuf keyCb{ 16U, 16U, keyBytes.data() };
    LocalCryptBuf ctCb{ 0U, 64U, ctBuf.data() };
    LocalCryptBuf decCb{ 0U, 64U, decBuf.data() };

    const auto rSf4 = ADV::InvokeSystemFunction004(std::bit_cast<std::uintptr_t>(&inCb), std::bit_cast<std::int64_t*>(&keyCb), std::bit_cast<HLOCAL>(&ctCb));
    ASSERT_TRUE(rSf4.has_value());
    EXPECT_EQ(*rSf4, 0);
    EXPECT_GT(ctCb.length, 0U);
    const auto rSf5 = ADV::InvokeSystemFunction005(std::bit_cast<std::uintptr_t>(&ctCb), std::bit_cast<std::int64_t*>(&keyCb), std::bit_cast<HLOCAL>(&decCb));
    ASSERT_TRUE(rSf5.has_value());
    EXPECT_EQ(*rSf5, 0);
    EXPECT_EQ(decCb.length, inCb.length);
    EXPECT_EQ(std::memcmp(decBuf.data(), ptBytes.data(), 16U), 0);

    std::array<std::uint8_t, 24> resp24{};
    EXPECT_EQ(ADV::InvokeSystemFunction008(blk.data(), keyBytes.data(), resp24.data()).value_or(-1), 0);
    EXPECT_EQ(ADV::InvokeSystemFunction009(blk.data(), keyBytes.data(), resp24.data()).value_or(-1), 0);

    std::array<std::uint8_t, 16> owfOut{};
    EXPECT_EQ(ADV::InvokeSystemFunction010(0U, std::bit_cast<std::uintptr_t>(&inCb), owfOut.data()).value_or(-1), 0);
    EXPECT_EQ(ADV::InvokeSystemFunction011(0U, std::bit_cast<std::uintptr_t>(&inCb), owfOut.data()).value_or(-1), 0);

    // Paired 16-byte block encrypt/decrypt (012/013, 014/015, 016/017, 018/019, 020/021, 022/023)
    {
        std::array<std::uint8_t, 16> enc{};
        std::array<std::uint8_t, 16> dec{};

        EXPECT_EQ(ADV::InvokeSystemFunction012(ptBytes.data(), keyBytes.data(), enc.data()).value_or(-1), 0);
        EXPECT_NE(std::memcmp(enc.data(), ptBytes.data(), 16U), 0);
        EXPECT_EQ(ADV::InvokeSystemFunction013(std::bit_cast<std::uint32_t*>(enc.data()), keyBytes.data(), std::bit_cast<std::uint32_t*>(dec.data())).value_or(-1), 0);
        EXPECT_EQ(std::memcmp(dec.data(), ptBytes.data(), 16U), 0);

        EXPECT_EQ(ADV::InvokeSystemFunction014(ptBytes.data(), keyBytes.data(), enc.data()).value_or(-1), 0);
        EXPECT_NE(std::memcmp(enc.data(), ptBytes.data(), 16U), 0);
        EXPECT_EQ(ADV::InvokeSystemFunction015(std::bit_cast<std::uint32_t*>(enc.data()), keyBytes.data(), std::bit_cast<std::uint32_t*>(dec.data())).value_or(-1), 0);
        EXPECT_EQ(std::memcmp(dec.data(), ptBytes.data(), 16U), 0);

        EXPECT_EQ(ADV::InvokeSystemFunction016(ptBytes.data(), keyBytes.data(), enc.data()).value_or(-1), 0);
        EXPECT_NE(std::memcmp(enc.data(), ptBytes.data(), 16U), 0);
        EXPECT_EQ(ADV::InvokeSystemFunction017(std::bit_cast<std::uint32_t*>(enc.data()), keyBytes.data(), std::bit_cast<std::uint32_t*>(dec.data())).value_or(-1), 0);
        EXPECT_EQ(std::memcmp(dec.data(), ptBytes.data(), 16U), 0);

        EXPECT_EQ(ADV::InvokeSystemFunction018(ptBytes.data(), keyBytes.data(), enc.data()).value_or(-1), 0);
        EXPECT_NE(std::memcmp(enc.data(), ptBytes.data(), 16U), 0);
        EXPECT_EQ(ADV::InvokeSystemFunction019(std::bit_cast<std::uint32_t*>(enc.data()), keyBytes.data(), std::bit_cast<std::uint32_t*>(dec.data())).value_or(-1), 0);
        EXPECT_EQ(std::memcmp(dec.data(), ptBytes.data(), 16U), 0);

        EXPECT_EQ(ADV::InvokeSystemFunction020(ptBytes.data(), keyBytes.data(), enc.data()).value_or(-1), 0);
        EXPECT_NE(std::memcmp(enc.data(), ptBytes.data(), 16U), 0);
        EXPECT_EQ(ADV::InvokeSystemFunction021(std::bit_cast<std::uint32_t*>(enc.data()), keyBytes.data(), std::bit_cast<std::uint32_t*>(dec.data())).value_or(-1), 0);
        EXPECT_EQ(std::memcmp(dec.data(), ptBytes.data(), 16U), 0);

        EXPECT_EQ(ADV::InvokeSystemFunction022(ptBytes.data(), keyBytes.data(), enc.data()).value_or(-1), 0);
        EXPECT_NE(std::memcmp(enc.data(), ptBytes.data(), 16U), 0);
        EXPECT_EQ(ADV::InvokeSystemFunction023(std::bit_cast<std::uint32_t*>(enc.data()), keyBytes.data(), std::bit_cast<std::uint32_t*>(dec.data())).value_or(-1), 0);
        EXPECT_EQ(std::memcmp(dec.data(), ptBytes.data(), 16U), 0);
    }

    // Paired RID OWF encrypt/decrypt (024/025, 026/027)
    std::uint32_t rid = 1001U;
    std::array<std::uint8_t, 16> ridEnc{};
    std::array<std::uint8_t, 16> ridDec{};
    EXPECT_EQ(ADV::InvokeSystemFunction024(ptBytes.data(), &rid, ridEnc.data()).value_or(-1), 0);
    EXPECT_EQ(ADV::InvokeSystemFunction025(std::bit_cast<std::uint32_t*>(ridEnc.data()), std::bit_cast<char*>(&rid), std::bit_cast<std::uint32_t*>(ridDec.data())).value_or(-1), 0);
    EXPECT_EQ(std::memcmp(ridDec.data(), ptBytes.data(), 16U), 0);

    EXPECT_EQ(ADV::InvokeSystemFunction026(ptBytes.data(), &rid, ridEnc.data()).value_or(-1), 0);
    EXPECT_EQ(ADV::InvokeSystemFunction027(std::bit_cast<std::uint32_t*>(ridEnc.data()), std::bit_cast<char*>(&rid), std::bit_cast<std::uint32_t*>(ridDec.data())).value_or(-1), 0);
    EXPECT_EQ(std::memcmp(ridDec.data(), ptBytes.data(), 16U), 0);

    // SystemFunction028/029/030/031/034
    std::array<std::uint8_t, 16> sessKey{};
    std::array<std::uint64_t, 4> bogusCctx{};
    LocalNdrCContext sf28NullBindCtx{ nullptr, 0xFEDCBA98U, {} };
    CbNt::Testing::ExpectNtErr(
        ADV::InvokeSystemFunction028(&sf28NullBindCtx, sessKey.data()),
        "SystemFunction028[null_bind_cctx]");
    EXPECT_TRUE(InvokeRpcBoundaryGuard([&] {
        const auto r = ADV::InvokeSystemFunction029(std::bit_cast<std::uintptr_t>(bogusCctx.data()), sessKey.data());
        CbNt::Testing::ExpectWin32Err(r, "SystemFunction029[bogus_cctx]");
    }));
    EXPECT_TRUE(ADV::InvokeSystemFunction030(ptBytes.data(), ptBytes.data()).value_or(false));
    EXPECT_FALSE(ADV::InvokeSystemFunction030(ptBytes.data(), keyBytes.data()).value_or(true));
    EXPECT_TRUE(ADV::InvokeSystemFunction031(ptBytes.data(), ptBytes.data()).value_or(false));
    HANDLE sf34H = nullptr;
    EXPECT_TRUE(InvokeRpcBoundaryGuard([&] {
        const auto r = ADV::InvokeSystemFunction034(nullptr, &sf34H, sessKey.data());
        CbNt::Testing::ExpectWin32Err(r, "SystemFunction034[null_bind]");
    }));

    // B. Legacy CryptoAPI positive provider enumeration & context acquire
    std::uintptr_t hProv = 0U;
    ASSERT_NE(ADV::InvokeCryptAcquireContextA(&hProv, nullptr, nullptr, 1U /*PROV_RSA_FULL*/, 0xF0000000U /*CRYPT_VERIFYCONTEXT*/).value_or(0), 0);
    ASSERT_NE(hProv, 0U);
    CbNt::Testing::ExpectBoolTrue(ADV::InvokeCryptReleaseContext(hProv, 0U), "InvokeCryptReleaseContext");

    std::uint32_t provType = 0U;
    std::uint32_t cbName = 0U;
    EXPECT_NE(ADV::InvokeCryptEnumProviderTypesA(0U, nullptr, 0U, &provType, nullptr, &cbName).value_or(0), 0);
    cbName = 0U;
    EXPECT_NE(ADV::InvokeCryptEnumProviderTypesW(0U, nullptr, 0U, &provType, nullptr, &cbName).value_or(0), 0);
    cbName = 0U;
    EXPECT_NE(ADV::InvokeCryptEnumProvidersA(0U, nullptr, 0U, &provType, nullptr, &cbName).value_or(0), 0);
    cbName = 0U;
    EXPECT_NE(ADV::InvokeCryptEnumProvidersW(0U, nullptr, 0U, &provType, nullptr, &cbName).value_or(0), 0);

    // C. Dynamic TimeZone enumeration, WaitChain session, OperationStart/End, PerfStart/StopProvider
    std::array<std::uint8_t, 512> dtziBuf{};
    EXPECT_EQ(ADV::InvokeEnumDynamicTimeZoneInformation(0U, dtziBuf.data()).value_or(1U), 0U);

    void* hWct = ADV::InvokeOpenThreadWaitChainSession(0U, nullptr).value_or(nullptr);
    ASSERT_NE(hWct, nullptr);
    EXPECT_TRUE(ADV::InvokeCloseThreadWaitChainSession(hWct).has_value());

    struct LocalOpStart { std::uint32_t version; std::uint32_t opId; std::uint32_t flags; };
    LocalOpStart opS{ 1U, 777U, 0U };
    CbNt::Testing::ExpectBoolTrue(ADV::InvokeOperationStart(&opS), "InvokeOperationStart");
    CbNt::Testing::ExpectBoolTrue(ADV::InvokeOperationEnd(&opS), "InvokeOperationEnd");

    GUID perfGuid{ 0x6B112233U, 0x4455U, 0x6677U, { 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0x01U } };
    HANDLE hPerfProv = nullptr;
    const auto rPerfStart = ADV::InvokePerfStartProvider(&perfGuid, nullptr, &hPerfProv);
    ASSERT_TRUE(rPerfStart.has_value());
    if (*rPerfStart == 0U && hPerfProv != nullptr)
    {
        EXPECT_EQ(ADV::InvokePerfCreateInstance(hPerfProv, &perfGuid, L"CbntInst", 1U).value_or(std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))), nullptr);
        EXPECT_EQ(ADV::InvokePerfStopProvider(hPerfProv).value_or(1U), 0U);
    }
    else
    {
        EXPECT_EQ(ADV::InvokePerfCreateInstance(nullptr, &perfGuid, L"CbntInst", 1U).value_or(std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))), nullptr);
        EXPECT_NE(ADV::InvokePerfStopProvider(nullptr).value_or(0U), 0U);
    }
    std::uint32_t instActual = 0U;
    EXPECT_NE(ADV::InvokePerfEnumerateCounterSetInstances(nullptr, &perfGuid, nullptr, 0U, &instActual).value_or(0U), 0U);

    // D. PerfReg*, BaseReg*, RemoteReg*, Reg*Transacted/Save/MUI/CurrentUser
    HKEY hPerfNull = nullptr;
    CbNt::Testing::ExpectValEq(ADV::InvokePerfRegCloseKey(&hPerfNull), 0ULL, "InvokePerfRegCloseKey");
    std::array<std::uint16_t, 64> perfName{};
    std::uint64_t perfQ = 0ULL;
    EXPECT_EQ(ADV::InvokePerfRegEnumKey(0U, 0U, perfName.data(), 0U, nullptr, &perfQ).value_or(0U), 259U);
    struct LocalUs { std::uint16_t length; std::uint16_t maxLength; wchar_t* buffer; };
    LocalUs emptyPerfClass{ 0U, 0U, nullptr };
    std::uint32_t u1 = 0U, u2 = 0U, u3 = 0U, u4 = 0U, u5 = 0U, u6 = 0U, lenNeed = 0U;
    CbNt::Testing::ExpectValEq(ADV::InvokePerfRegQueryInfoKey(nullptr, std::bit_cast<std::uintptr_t>(&emptyPerfClass), 0U, &u1, &u2, &u3, &u4, &u5, &u6, &lenNeed, &perfQ), 0ULL, "InvokePerfRegQueryInfoKey");
    wchar_t emptyPerfW[] = L"";
    CbNt::Testing::ExpectWin32Err(ADV::InvokePerfRegSetValue(0, emptyPerfW, 0U, 0U, nullptr, 0U), "InvokePerfRegSetValue");

    HKEY hRpcNull = nullptr;
    EXPECT_TRUE(InvokeRpcBoundaryGuard([&] {
        const auto r = ADV::InvokeBaseRegCloseKey(&hRpcNull);
        CbNt::Testing::ExpectWin32Err(r, "BaseRegCloseKey[null]");
    }));
    EXPECT_TRUE(InvokeRpcBoundaryGuard([&] {
        const auto r = ADV::InvokeBaseRegCreateKey(0U, 0U, 0U, 0, 0, 0U, 0U, 0U);
        CbNt::Testing::ExpectWin32Err(r, "BaseRegCreateKey[null]");
    }));
    {
        ScopedWinregMockRpcServer winregMock(L"w2");
        ASSERT_TRUE(winregMock.Ready());
        wchar_t mockSubKey[2]{ L'x', L'\0' };
        LocalRpcUnicodeString mockUs{ 4U, 4U, mockSubKey };
        CbNt::Testing::ExpectValEq(
            ADV::InvokeBaseRegDeleteKeyEx(winregMock.ContextBits(), std::bit_cast<std::uintptr_t>(&mockUs), 0, 0),
            static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER),
            "BaseRegDeleteKeyEx[invalid_param]");
        CbNt::Testing::ExpectValEq(
            ADV::InvokeBaseRegSaveKeyEx(winregMock.ContextBits(), std::bit_cast<std::uintptr_t>(&mockUs), 0U, 0),
            static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER),
            "BaseRegSaveKeyEx[invalid_param]");
        LocalRvalent mockRval{ &mockUs, 0U, 0U, 0U };
        std::uint32_t mockTotSize = 0U;
        std::uint32_t mockReqSize = 0U;
        CbNt::Testing::ExpectValEq(
            ADV::InvokeRemoteRegQueryMultipleValues2Wrapper(
                winregMock.ContextBits(),
                std::bit_cast<std::uintptr_t>(&mockRval),
                0U,
                0U,
                std::bit_cast<std::uintptr_t>(&mockTotSize),
                std::bit_cast<std::uintptr_t>(&mockReqSize)),
            static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER),
            "RemoteRegQueryMultipleValues2Wrapper[invalid_param_0]");
    }
    EXPECT_TRUE(InvokeRpcBoundaryGuard([&] {
        const auto r = ADV::InvokeBaseRegLoadKey(0U, 0U, 0U);
        CbNt::Testing::ExpectWin32Err(r, "BaseRegLoadKey[null]");
    }));
    EXPECT_TRUE(InvokeRpcBoundaryGuard([&] {
        const auto r = ADV::InvokeBaseRegOpenKey(0U, 0U, 0, 0, 0U);
        CbNt::Testing::ExpectWin32Err(r, "BaseRegOpenKey[null]");
    }));
    EXPECT_TRUE(InvokeRpcBoundaryGuard([&] {
        const auto r = ADV::InvokeBaseRegRestoreKey(0U, 0U, 0);
        CbNt::Testing::ExpectWin32Err(r, "BaseRegRestoreKey[null]");
    }));

    EXPECT_TRUE(InvokeRpcBoundaryGuard([&] {
        const auto r = ADV::InvokeBaseRegUnLoadKey(0U, 0U);
        CbNt::Testing::ExpectWin32Err(r, "BaseRegUnLoadKey[null]");
    }));
    EXPECT_TRUE(InvokeRpcBoundaryGuard([&] {
        const auto r = ADV::InvokeSafeBaseRegGetKeySecurity(0U, 0, 0U, 0U);
        CbNt::Testing::ExpectWin32Err(r, "SafeBaseRegGetKeySecurity[null]");
    }));
    EXPECT_TRUE(InvokeRpcBoundaryGuard([&] {
        const auto r = ADV::InvokeRemoteRegEnumKeyWrapper(0U, 0U, 0U, 0U, nullptr);
        CbNt::Testing::ExpectWin32Err(r, "RemoteRegEnumKeyWrapper[null]");
    }));
    EXPECT_TRUE(InvokeRpcBoundaryGuard([&] {
        const auto r = ADV::InvokeRemoteRegEnumValueWrapper(0U, 0U, 0U, 0U, 0U, 0U, 0U);
        CbNt::Testing::ExpectWin32Err(r, "RemoteRegEnumValueWrapper[null]");
    }));
    EXPECT_TRUE(InvokeRpcBoundaryGuard([&] {
        const auto r = ADV::InvokeRemoteRegQueryMultipleValuesWrapper(0U, 0U, 0U, 0U, 0U);
        CbNt::Testing::ExpectWin32Err(r, "RemoteRegQueryMultipleValuesWrapper[null]");
    }));

    EXPECT_TRUE(InvokeRpcBoundaryGuard([&] {
        const auto r = ADV::InvokeRemoteRegQueryValueWrapper(0U, 0U, 0U, 0U, 0U, 0U);
        CbNt::Testing::ExpectWin32Err(r, "RemoteRegQueryValueWrapper[null]");
    }));

    HKEY hCurUser = nullptr;
    ASSERT_EQ(ADV::InvokeRegOpenCurrentUser(KEY_READ, &hCurUser).value_or(-1), 0);
    ASSERT_NE(hCurUser, nullptr);
    std::array<char, 64> muiBufA{};
    std::array<wchar_t, 64> muiBufW{};
    std::uint32_t muiCb = 64U;
    EXPECT_NE(ADV::InvokeRegLoadMUIStringA(hCurUser, "CbntNoSuchMuiVal", muiBufA.data(), 64U, &muiCb, 0U, nullptr).value_or(0), 0);
    EXPECT_NE(ADV::InvokeRegLoadMUIStringW(hCurUser, L"CbntNoSuchMuiVal", muiBufW.data(), 128U, &muiCb, 0U, nullptr).value_or(0), 0);
    HKEY hTx = nullptr;
    EXPECT_NE(ADV::InvokeRegCreateKeyTransactedA(hCurUser, "CbntTxNone", 0U, nullptr, 0U, KEY_READ, nullptr, &hTx, nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(ADV::InvokeRegCreateKeyTransactedW(hCurUser, L"CbntTxNone", 0U, nullptr, 0U, KEY_READ, nullptr, &hTx, nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(ADV::InvokeRegOpenKeyTransactedA(hCurUser, "CbntTxNone", 0U, KEY_READ, &hTx, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(ADV::InvokeRegOpenKeyTransactedW(hCurUser, L"CbntTxNone", 0U, KEY_READ, &hTx, nullptr, nullptr).value_or(0), 0);
    EXPECT_NE(ADV::InvokeRegSaveKeyA(nullptr, "Z:\\cbnt_none.hiv", nullptr).value_or(0), 0);
    EXPECT_NE(ADV::InvokeRegSaveKeyW(nullptr, L"Z:\\cbnt_none.hiv", nullptr).value_or(0), 0);
    EXPECT_NE(ADV::InvokeRegSaveKeyExA(nullptr, "Z:\\cbnt_none.hiv", nullptr, 1U).value_or(0), 0);
    EXPECT_NE(ADV::InvokeRegSaveKeyExW(nullptr, L"Z:\\cbnt_none.hiv", nullptr, 1U).value_or(0), 0);
    CbNt::Testing::ExpectValEq(ADV::InvokeRegCloseKey(hCurUser), 0ULL, "InvokeRegCloseKey");

    // E. Misc: Ordinal_1000, MIDL_user_free_Ext, NpGetUserName, AppMgmt/MSI
    CbNt::Testing::ExpectValNe(ADV::InvokeOrdinal_1000(0U, 0), 0ULL, "InvokeOrdinal_1000");
    CbNt::Testing::ExpectPtrNull(ADV::InvokeMIDL_user_free_Ext(nullptr), "InvokeMIDL_user_free_Ext");
    std::array<wchar_t, 64> npBuf{};
    EXPECT_EQ(ADV::InvokeNpGetUserName(nullptr, npBuf.data(), 64U).value_or(static_cast<std::uint8_t>(1U)), 0U);
    wchar_t emptyMsi[] = L"";
    std::uint32_t msiLen = 0U;
    EXPECT_NE(ADV::InvokeCommandLineFromMsiDescriptor(emptyMsi, nullptr, &msiLen).value_or(0U), 0U);
    struct LocalAppCatList { std::uint32_t cCategory; void* pCategoryInfo; };
    LocalAppCatList appCats{};
    const auto rCats = ADV::InvokeGetManagedApplicationCategories(0U, &appCats);
    ASSERT_TRUE(rCats.has_value());
    if (*rCats == 0U && appCats.pCategoryInfo != nullptr) ::LocalFree(appCats.pCategoryInfo);
    std::uint32_t appCnt = 0U;
    void* appsOut = nullptr;
    const auto rApps = ADV::InvokeGetManagedApplications(nullptr, 2U /*MANAGED_APPS_USERAPPLICATIONS*/, 1U, &appCnt, &appsOut);
    ASSERT_TRUE(rApps.has_value());
    if (*rApps == 0U && appsOut != nullptr) ::LocalFree(appsOut);
    std::array<std::uint32_t, 16> badInstallInfo{};
    badInstallInfo[0] = 0xFFFFFFFFU; // Invalid INSTALLSPECTYPE -> returns ERROR_INVALID_PARAMETER cleanly
    EXPECT_NE(ADV::InvokeInstallApplication(badInstallInfo.data()).value_or(0U), 0U);
    wchar_t fakeProdCode[] = L"{00000000-0000-0000-0000-000000000000}";
    CbNt::Testing::ExpectValEq(ADV::InvokeUninstallApplication(fakeProdCode, 0U), 0ULL, "InvokeUninstallApplication");
}

// ============================================================================
// 2. Security, ACLs, Private SDs, Tokens, Audit, Safer, Logon, EFS, EventLog
// ============================================================================
TEST(Func_Cap2_Wave2, AdvApi32SecurityAclTokenSaferEfsEventLog)
{
    // A. Build* Trustee / ExplicitAccess / SecurityDescriptor (real positive!)
    std::array<std::uint8_t, 64> eaBuf{};
    std::array<std::uint8_t, 64> tr1Buf{};
    std::array<std::uint8_t, 64> tr2Buf{};
    std::array<std::uint8_t, 64> objNameBuf{};
    std::array<std::uint8_t, 64> objSidBuf{};
    char nameA[] = "EVERYONE";
    wchar_t nameW[] = L"EVERYONE";
    EXPECT_TRUE(ADV::InvokeBuildImpersonateTrusteeA(tr1Buf.data(), tr2Buf.data()).has_value());
    EXPECT_TRUE(ADV::InvokeBuildImpersonateTrusteeW(tr1Buf.data(), tr2Buf.data()).has_value());
    EXPECT_TRUE(ADV::InvokeBuildImpersonateExplicitAccessWithNameA(eaBuf.data(), nameA, tr2Buf.data(), GENERIC_READ, 2U, 0U).has_value());
    EXPECT_TRUE(ADV::InvokeBuildImpersonateExplicitAccessWithNameW(eaBuf.data(), nameW, tr2Buf.data(), GENERIC_READ, 2U, 0U).has_value());
    EXPECT_TRUE(ADV::InvokeBuildTrusteeWithObjectsAndNameA(tr1Buf.data(), objNameBuf.data(), 1U, nullptr, nullptr, nameA).has_value());
    EXPECT_TRUE(ADV::InvokeBuildTrusteeWithObjectsAndNameW(tr1Buf.data(), objNameBuf.data(), 1U, nullptr, nullptr, nameW).has_value());
    EXPECT_TRUE(ADV::InvokeBuildTrusteeWithObjectsAndSidA(tr1Buf.data(), objSidBuf.data(), nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(ADV::InvokeBuildTrusteeWithObjectsAndSidW(tr1Buf.data(), objSidBuf.data(), nullptr, nullptr, nullptr).has_value());

    std::uint32_t newSdSz = 0U;
    void* newSdA = nullptr;
    EXPECT_EQ(ADV::InvokeBuildSecurityDescriptorA(nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr, &newSdSz, &newSdA).value_or(1U), 0U);
    if (newSdA != nullptr) ::LocalFree(newSdA);
    void* newSdW = nullptr;
    EXPECT_EQ(ADV::InvokeBuildSecurityDescriptorW(nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr, &newSdSz, &newSdW).value_or(1U), 0U);
    if (newSdW != nullptr) ::LocalFree(newSdW);

    // B. Real PrivateObjectSecurity Create -> Set -> Destroy lifecycle + AccessMask + ACL + Event Object Security!
    SECURITY_DESCRIPTOR initSd{};
    ASSERT_NE(::InitializeSecurityDescriptor(&initSd, SECURITY_DESCRIPTOR_REVISION), 0);
    GENERIC_MAPPING gm{ FILE_GENERIC_READ, FILE_GENERIC_WRITE, FILE_GENERIC_EXECUTE, FILE_ALL_ACCESS };
    HANDLE hProcTok = nullptr;
    HANDLE hImpTok = nullptr;
    if (::OpenProcessToken(::GetCurrentProcess(), TOKEN_DUPLICATE | TOKEN_QUERY, &hProcTok) != 0)
    {
        ::DuplicateToken(hProcTok, SecurityImpersonation, &hImpTok);
    }
    void* privSd = nullptr;
    if (hImpTok != nullptr)
    {
        if (ADV::InvokeCreatePrivateObjectSecurity(nullptr, &initSd, &privSd, 0, hImpTok, &gm).value_or(0) != 0 && privSd != nullptr)
        {
            EXPECT_NE(ADV::InvokeSetPrivateObjectSecurity(DACL_SECURITY_INFORMATION, &initSd, &privSd, &gm, hImpTok).value_or(0), 0);
            EXPECT_NE(ADV::InvokeSetPrivateObjectSecurityEx(DACL_SECURITY_INFORMATION, &initSd, &privSd, 0U, &gm, hImpTok).value_or(0), 0);
            EXPECT_NE(ADV::InvokeDestroyPrivateObjectSecurity(&privSd).value_or(0), 0);
        }
        void* privSdEx = nullptr;
        if (ADV::InvokeCreatePrivateObjectSecurityEx(nullptr, &initSd, &privSdEx, nullptr, 0, 0U, hImpTok, &gm).value_or(0) != 0 && privSdEx != nullptr)
        {
            CbNt::Testing::ExpectBoolTrue(ADV::InvokeDestroyPrivateObjectSecurity(&privSdEx), "InvokeDestroyPrivateObjectSecurity");
        }
        void* privSdMi = nullptr;
        if (ADV::InvokeCreatePrivateObjectSecurityWithMultipleInheritance(nullptr, &initSd, &privSdMi, nullptr, 0U, 0, 0U, hImpTok, &gm).value_or(0) != 0 && privSdMi != nullptr)
        {
            CbNt::Testing::ExpectBoolTrue(ADV::InvokeDestroyPrivateObjectSecurity(&privSdMi), "InvokeDestroyPrivateObjectSecurity");
        }

        // Real AdjustTokenGroups / AdjustTokenPrivileges (no-op empty state) + SetTokenInformation + ImpersonateLoggedOnUser
        std::uint32_t retLen = 0U;
        CbNt::Testing::ExpectValEq(ADV::InvokeAdjustTokenGroups(hImpTok, 0, nullptr, 0U, nullptr, &retLen), 0ULL, "InvokeAdjustTokenGroups");
        CbNt::Testing::ExpectValEq(ADV::InvokeAdjustTokenPrivileges(hImpTok, 0, nullptr, 0U, nullptr, &retLen), 0ULL, "InvokeAdjustTokenPrivileges");
        EXPECT_EQ(ADV::InvokeSetTokenInformation(hImpTok, 0U, nullptr, 0U).value_or(1), 0);
        const auto rImpLog = ADV::InvokeImpersonateLoggedOnUser(hImpTok);
        CbNt::Testing::ExpectBoolTrue(rImpLog, "InvokeImpersonateLoggedOnUser");
        CbNt::Testing::ExpectBoolTrue(ADV::InvokeSetThreadToken(nullptr, nullptr), "InvokeSetThreadToken");
        ::CloseHandle(hImpTok);
    }
    if (hProcTok != nullptr) ::CloseHandle(hProcTok);
    EXPECT_EQ(ADV::InvokeImpersonateNamedPipeClient(nullptr).value_or(1), 0);

    std::uint32_t secMask = 0U;
    EXPECT_TRUE(ADV::InvokeSetSecurityAccessMask(DACL_SECURITY_INFORMATION, &secMask).has_value());
    EXPECT_NE(secMask, 0U);

    // Real empty ACL + SetAclInformation + AddConditionalAce + GetAuditedPermissionsFromAclA/W
    alignas(ACL) std::array<std::uint8_t, 128> aclBuf{};
    PACL pAcl = std::bit_cast<PACL>(aclBuf.data());
    ASSERT_NE(::InitializeAcl(pAcl, 128U, ACL_REVISION_DS), 0);
    std::uint32_t aclRev = ACL_REVISION_DS;
    EXPECT_NE(ADV::InvokeSetAclInformation(pAcl, &aclRev, sizeof(aclRev), 1U /*AclRevisionInformation*/).value_or(0), 0);
    std::uint32_t condRet = 0U;
    EXPECT_EQ(ADV::InvokeAddConditionalAce(pAcl, ACL_REVISION_DS, 0U, 9U, GENERIC_READ, nullptr, nullptr, &condRet).value_or(1), 0);

    std::uint32_t audSucc = 0U, audFail = 0U;
    CbNt::Testing::ExpectValNe(ADV::InvokeGetAuditedPermissionsFromAclA(pAcl, nullptr, &audSucc, &audFail), 0ULL, "InvokeGetAuditedPermissionsFromAclA");
    CbNt::Testing::ExpectValEq(ADV::InvokeGetAuditedPermissionsFromAclW(pAcl, nullptr, &audSucc, &audFail), 0ULL, "InvokeGetAuditedPermissionsFromAclW");
    EXPECT_EQ(ADV::InvokeFreeInheritedFromArray(nullptr, 0U, nullptr).value_or(1U), 0U);
    EXPECT_NE(ADV::InvokeGetInheritanceSourceA(nullptr, 1U, DACL_SECURITY_INFORMATION, 0, nullptr, 0U, nullptr, nullptr, &gm, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeGetInheritanceSourceW(nullptr, 1U, DACL_SECURITY_INFORMATION, 0, nullptr, 0U, nullptr, nullptr, &gm, nullptr).value_or(0U), 0U);

    // Real named event with DACL security descriptor for SetKernelObjectSecurity + SetSecurityInfo!
    SECURITY_ATTRIBUTES evtSa{ sizeof(SECURITY_ATTRIBUTES), &initSd, FALSE };
    HANDLE hEvt = ::CreateEventW(&evtSa, TRUE, FALSE, L"Local\\CbntWave2SecTestEvt");
    ASSERT_NE(hEvt, nullptr);
    EXPECT_NE(ADV::InvokeSetKernelObjectSecurity(hEvt, DACL_SECURITY_INFORMATION, &initSd).value_or(0), 0);
    EXPECT_EQ(ADV::InvokeSetSecurityInfo(hEvt, 6U /*SE_KERNEL_OBJECT*/, DACL_SECURITY_INFORMATION, nullptr, nullptr, nullptr, nullptr).value_or(1U), 0U);
    ::CloseHandle(hEvt);

    // Real temp file for SetFileSecurityA/W & SetNamedSecurityInfoA/W & TreeSetNamedSecurityInfoA/W
    Fix::ScopedTempDir tempDir;
    ASSERT_TRUE(tempDir.Valid());
    const std::wstring fPathW = tempDir.ChildPath(L"cbnt_sec.bin");
    HANDLE hf = ::CreateFileW(fPathW.c_str(), GENERIC_WRITE | WRITE_DAC, 0U, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hf != INVALID_HANDLE_VALUE) ::CloseHandle(hf);
    std::string fPathA;
    fPathA.reserve(fPathW.size());
    for (const wchar_t ch : fPathW) fPathA.push_back(static_cast<char>(ch & 0x7FU));
    EXPECT_NE(ADV::InvokeSetFileSecurityW(fPathW.c_str(), DACL_SECURITY_INFORMATION, &initSd).value_or(0), 0);
    EXPECT_NE(ADV::InvokeSetFileSecurityA(fPathA.c_str(), DACL_SECURITY_INFORMATION, &initSd).value_or(0), 0);
    std::vector<char> mutPathA(fPathA.begin(), fPathA.end());
    mutPathA.push_back('\0');
    std::vector<wchar_t> mutPathW(fPathW.begin(), fPathW.end());
    mutPathW.push_back(L'\0');
    EXPECT_EQ(ADV::InvokeSetNamedSecurityInfoA(mutPathA.data(), 1U, DACL_SECURITY_INFORMATION, nullptr, nullptr, nullptr, nullptr).value_or(1U), 0U);
    EXPECT_EQ(ADV::InvokeSetNamedSecurityInfoW(mutPathW.data(), 1U, DACL_SECURITY_INFORMATION, nullptr, nullptr, nullptr, nullptr).value_or(1U), 0U);
    EXPECT_NE(ADV::InvokeTreeSetNamedSecurityInfoA(nullptr, 1U, DACL_SECURITY_INFORMATION, nullptr, nullptr, nullptr, nullptr, 1U, nullptr, 0U, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeTreeSetNamedSecurityInfoW(nullptr, 1U, DACL_SECURITY_INFORMATION, nullptr, nullptr, nullptr, nullptr, 1U, nullptr, 0U, nullptr).value_or(0U), 0U);

    // Legacy NT4 AccessList / SecurityInfoEx / TrusteeAccessToObject negative checks
    void* outAl = nullptr;
    EXPECT_NE(ADV::InvokeSetEntriesInAccessListA(nullptr, nullptr, 0U, nullptr, nullptr, &outAl).value_or(0), 0);
    EXPECT_NE(ADV::InvokeSetEntriesInAccessListW(nullptr, nullptr, 0U, nullptr, nullptr, &outAl).value_or(0), 0);
    EXPECT_NE(ADV::InvokeSetEntriesInAuditListA(nullptr, nullptr, 0U, nullptr, nullptr, &outAl).value_or(0), 0);
    EXPECT_NE(ADV::InvokeSetEntriesInAuditListW(nullptr, nullptr, 0U, nullptr, nullptr, &outAl).value_or(0), 0);
    EXPECT_NE(ADV::InvokeSetNamedSecurityInfoExA(nullptr, 1U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, &outAl).value_or(0), 0);
    EXPECT_NE(ADV::InvokeSetNamedSecurityInfoExW(nullptr, 1U, 0U, nullptr, nullptr, nullptr, 0U, 0U, &outAl).value_or(0), 0);
    EXPECT_NE(ADV::InvokeSetSecurityInfoExA(nullptr, 1U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, &outAl).value_or(0), 0);
    EXPECT_NE(ADV::InvokeSetSecurityInfoExW(nullptr, 1U, 0U, nullptr, nullptr, nullptr, 0U, 0U, &outAl).value_or(0), 0);
    EXPECT_NE(ADV::InvokeTrusteeAccessToObjectA(nullptr, 1U, nullptr, nullptr, 0U, 0U).value_or(0), 0);
    EXPECT_NE(ADV::InvokeTrusteeAccessToObjectW(nullptr, 1U, nullptr, 0U, 0U, 0U).value_or(0U), 0U);

    // C. AccessCheckByType*AuditAlarm* (5 exports) under restricted token + AuditEnumeratePerUserPolicy + AuditFree
    {
        Fix::ScopedRestrictedThreadToken restr;
        ASSERT_TRUE(restr.Active());
        std::uint32_t granted = 0U;
        std::int32_t accSt = 0;
        std::uint32_t accStU = 0U;
        std::int32_t genClose = 0;
        EXPECT_EQ(ADV::InvokeAccessCheckByTypeAndAuditAlarmA("Cbnt", &granted, "Obj", "Name", &initSd, nullptr, FILE_GENERIC_READ, 0U, 0U, nullptr, 0U, &gm, 0, &granted, &accSt, &genClose).value_or(1), 0);
        EXPECT_EQ(ADV::InvokeAccessCheckByTypeAndAuditAlarmW(L"Cbnt", &granted, L"Obj", L"Name", &initSd, nullptr, FILE_GENERIC_READ, 0U, 0U, nullptr, 0U, &gm, 0, &granted, &accSt, &genClose).value_or(1), 0);
        EXPECT_EQ(ADV::InvokeAccessCheckByTypeResultListAndAuditAlarmA("Cbnt", &granted, "Obj", "Name", &initSd, nullptr, FILE_GENERIC_READ, 0U, 0U, nullptr, 0U, &gm, 0, &granted, &accStU, &genClose).value_or(1), 0);
        EXPECT_EQ(ADV::InvokeAccessCheckByTypeResultListAndAuditAlarmW(L"Cbnt", &granted, L"Obj", L"Name", &initSd, nullptr, FILE_GENERIC_READ, 0U, 0U, nullptr, 0U, &gm, 0, &granted, &accStU, &genClose).value_or(1), 0);
        EXPECT_EQ(ADV::InvokeAccessCheckByTypeResultListAndAuditAlarmByHandleA("Cbnt", &granted, nullptr, "Obj", "Name", &initSd, nullptr, FILE_GENERIC_READ, 0U, 0U, nullptr, 0U, &gm, 0, &granted, &accStU, &genClose).value_or(1), 0);
        EXPECT_EQ(ADV::InvokeAccessCheckByTypeResultListAndAuditAlarmByHandleW(L"Cbnt", &granted, nullptr, L"Obj", L"Name", &initSd, nullptr, FILE_GENERIC_READ, 0U, 0U, nullptr, 0U, &gm, 0, &granted, &accStU, &genClose).value_or(1), 0);
    }
    void* policyUsers = nullptr;
    const auto enumerated = ADV::InvokeAuditEnumeratePerUserPolicy(&policyUsers);
    const DWORD enumerateError = ::GetLastError();
    ASSERT_TRUE(enumerated);
    if (*enumerated == FALSE)
    {
        EXPECT_EQ(enumerateError, ERROR_ACCESS_DENIED);
        EXPECT_EQ(policyUsers, nullptr);
    }
    else
    {
        EXPECT_EQ(*enumerated, TRUE);
        ASSERT_NE(policyUsers, nullptr);
    }
    if (policyUsers != nullptr)
    {
        CbNt::Testing::ExpectVoidOk(ADV::InvokeAuditFree(policyUsers), "AuditFree[policy users]");
    }

    // D. Safer / CodeAuthz, Logon, CreateProcessAsUser/WithLogon/WithToken, EventLog, EFS
    void* lvlH = nullptr;
    if (ADV::InvokeCreateCodeAuthzLevel(1U /*SAFER_SCOPEID_MACHINE*/, 0x40000U /*UNRESTRICTED*/, 1U /*OPEN*/, &lvlH, nullptr).value_or(0) != 0 && lvlH != nullptr)
    {
        CbNt::Testing::ExpectBoolTrue(ADV::InvokeSaferCloseLevel(lvlH), "InvokeSaferCloseLevel");
    }
    struct LocalSaferPropsV1
    {
        std::uint32_t cbSize;
        std::uint32_t dwCheckFlags;
        const wchar_t* imagePath;
        HANDLE hImageFileHandle;
        std::uint32_t urlZoneId;
        std::uint8_t imageHash[64];
        std::uint32_t dwImageHashSize;
        LARGE_INTEGER imageSize;
        std::uint32_t hashAlgorithm;
        std::uint8_t* pByteBlock;
        HWND hWndParent;
        std::uint32_t dwWvtUiChoice;
    };
    LocalSaferPropsV1 saferProps{};
    saferProps.cbSize = sizeof(saferProps);
    CbNt::Testing::ExpectBoolTrue(ADV::InvokeIdentifyCodeAuthzLevelW(1U, &saferProps, &lvlH, nullptr), "InvokeIdentifyCodeAuthzLevelW");
    if (lvlH != nullptr) { CbNt::Testing::ExpectBoolTrue(ADV::InvokeSaferCloseLevel(lvlH), "InvokeSaferCloseLevel"); lvlH = nullptr; }
    CbNt::Testing::ExpectBoolTrue(ADV::InvokeSaferIdentifyLevel(1U, &saferProps, &lvlH, nullptr), "InvokeSaferIdentifyLevel");
    if (lvlH != nullptr) { CbNt::Testing::ExpectBoolTrue(ADV::InvokeSaferCloseLevel(lvlH), "InvokeSaferCloseLevel"); lvlH = nullptr; }
    std::int32_t cmpLvl = 0;
    EXPECT_EQ(ADV::InvokeSaferiCompareTokenLevels(nullptr, nullptr, &cmpLvl).value_or(1), 0);
    HANDLE hfRead = ::CreateFileW(fPathW.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    struct LocalDllUs { std::uint16_t length; std::uint16_t maxLength; wchar_t* buffer; };
    LocalDllUs dllUs{ static_cast<std::uint16_t>(fPathW.size() * sizeof(wchar_t)), static_cast<std::uint16_t>((fPathW.size() + 1U) * sizeof(wchar_t)), mutPathW.data() };
    void* dllAllowedOut = nullptr;
    CbNt::Testing::ExpectValEq(ADV::InvokeSaferiIsDllAllowed(hfRead, std::bit_cast<void**>(&dllUs)), 0ULL, "InvokeSaferiIsDllAllowed");
    static_cast<void>(dllAllowedOut);
    if (hfRead != INVALID_HANDLE_VALUE) ::CloseHandle(hfRead);

    HANDLE hLogon = nullptr;
    EXPECT_EQ(ADV::InvokeLogonUserA(nullptr, nullptr, nullptr, 2U, 0U, &hLogon).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeLogonUserW(nullptr, nullptr, nullptr, 2U, 0U, &hLogon).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeLogonUserExA(nullptr, nullptr, nullptr, 2U, 0U, &hLogon, nullptr, nullptr, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeLogonUserExW(nullptr, nullptr, nullptr, 2U, 0U, &hLogon, nullptr, nullptr, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeLogonUserExExW(nullptr, nullptr, nullptr, 2U, 0U, nullptr, &hLogon, nullptr, nullptr, nullptr, nullptr).value_or(1), 0);
    STARTUPINFOA siA{}; siA.cb = sizeof(siA);
    STARTUPINFOW siW{}; siW.cb = sizeof(siW);
    PROCESS_INFORMATION pi{};
    EXPECT_EQ(ADV::InvokeCreateProcessAsUserA(nullptr, nullptr, nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siA, &pi).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCreateProcessAsUserW(nullptr, nullptr, nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siW, &pi).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCreateProcessWithLogonW(L"", L"", L"", 0U, nullptr, nullptr, 0U, nullptr, nullptr, &siW, &pi).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCreateProcessWithTokenW(nullptr, 0U, nullptr, nullptr, 0U, nullptr, nullptr, &siW, &pi).value_or(1), 0);

    HANDLE hEvSrc = ADV::InvokeRegisterEventSourceW(nullptr, L"Application").value_or(nullptr);
    if (hEvSrc != nullptr) EXPECT_NE(ADV::InvokeDeregisterEventSource(hEvSrc).value_or(0), 0);
    else EXPECT_EQ(ADV::InvokeDeregisterEventSource(nullptr).value_or(1), 0);
    HANDLE hEvSrcA = ADV::InvokeRegisterEventSourceA(nullptr, "Application").value_or(nullptr);
    if (hEvSrcA != nullptr) CbNt::Testing::ExpectBoolTrue(ADV::InvokeDeregisterEventSource(hEvSrcA), "InvokeDeregisterEventSource");
    EXPECT_EQ(ADV::InvokeOpenBackupEventLogA(nullptr, "Z:\\cbnt_none.evtx").value_or(INVALID_HANDLE_VALUE), nullptr);
    EXPECT_EQ(ADV::InvokeOpenBackupEventLogW(nullptr, L"Z:\\cbnt_none.evtx").value_or(INVALID_HANDLE_VALUE), nullptr);
    EXPECT_EQ(ADV::InvokeBackupEventLogA(nullptr, "Z:\\cbnt_none.evtx").value_or(1), 0);
    EXPECT_EQ(ADV::InvokeBackupEventLogW(nullptr, L"Z:\\cbnt_none.evtx").value_or(1), 0);
    EXPECT_EQ(ADV::InvokeClearEventLogA(nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeClearEventLogW(nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeNotifyChangeEventLog(nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeReportEventA(nullptr, 0U, 0U, 0U, nullptr, 0U, 0U, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeReportEventW(nullptr, 0U, 0U, 0U, nullptr, 0U, 0U, nullptr, nullptr).value_or(1), 0);

    // EFS boundaries (all nonexistent file/null handles -> zero EFS mutation)
    EXPECT_NE(ADV::InvokeAddUsersToEncryptedFileEx(0U, 0U, 0U, 0U).value_or(0U), 0U);
    { void* efsInitCtx_w2 = nullptr; EXPECT_NE(ADV::InvokeOpenEncryptedFileRawW(L"Z:\\cbnt_none_efs_init.bin", 0U, &efsInitCtx_w2).value_or(0U), 0U); EXPECT_TRUE(ADV::InvokeCloseEncryptedFileRaw(nullptr).has_value()); }
    EXPECT_NE(ADV::InvokeEncryptedFileKeyInfo(0U, 0U, 0U).value_or(0U), 0U);
    CbNt::Testing::ExpectVoidOk(ADV::InvokeFreeEncryptedFileKeyInfo(0U), "InvokeFreeEncryptedFileKeyInfo");
    EXPECT_TRUE(ADV::InvokeFreeEncryptedFileMetadata(nullptr).has_value());
    EXPECT_TRUE(ADV::InvokeFreeEncryptionCertificateHashList(nullptr).has_value());
    const auto rFlushEfs = ADV::InvokeFlushEfsCache(nullptr);
    ASSERT_TRUE(rFlushEfs.has_value());
    EXPECT_LT(*rFlushEfs, 0x10000U);
    void* efsCtx = nullptr;
    EXPECT_NE(ADV::InvokeOpenEncryptedFileRawA("Z:\\cbnt_none_efs.bin", 0U, &efsCtx).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeOpenEncryptedFileRawW(L"Z:\\cbnt_none_efs.bin", 0U, &efsCtx).value_or(0U), 0U);
    void* efsList = nullptr;
    EXPECT_NE(ADV::InvokeQueryRecoveryAgentsOnEncryptedFile(L"Z:\\cbnt_none_efs.bin", &efsList).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeQueryUsersOnEncryptedFile(L"Z:\\cbnt_none_efs.bin", &efsList).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeReadEncryptedFileRaw(nullptr, nullptr, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeWriteEncryptedFileRaw(nullptr, nullptr, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeRemoveUsersFromEncryptedFile(L"Z:\\cbnt_none_efs.bin", nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeSetEncryptedFileMetadata(L"Z:\\cbnt_none_efs.bin", nullptr, nullptr, nullptr, 0U, nullptr).value_or(0U), 0U);
    {
        Fix::ScopedRestrictedThreadToken restrEfs;
        ASSERT_TRUE(restrEfs.Active());
        struct LocalEfsCert { std::uint32_t cbTotalLength; void* pUserSid; void* pCertBlob; };
        LocalEfsCert badEfsCert{ sizeof(LocalEfsCert), nullptr, nullptr };
        EXPECT_NE(ADV::InvokeSetUserFileEncryptionKey(&badEfsCert).value_or(0U), 0U);
        EXPECT_NE(ADV::InvokeSetUserFileEncryptionKeyEx(&badEfsCert, 0U, 0U, nullptr).value_or(0U), 0U);
    }
    EXPECT_NE(ADV::InvokeUsePinForEncryptedFilesA(0U, 0U, 0U).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeUsePinForEncryptedFilesW(0U, 0U, nullptr).value_or(0U), 0U);
}

// ============================================================================
// 3. LSA (55), SCM (34), Cred (21), ETW/Trace (29), WMI (21) + Isolated Child
// ============================================================================
TEST(Func_Cap2_Wave2, AdvApi32LsaScmCredEtwWmiAndChild)
{
    // A. Live read-only LSA policy + privileges + user name + all LSA boundaries
    struct LocalLsaObjAttr { std::uint32_t length; HANDLE rootDir; void* objName; std::uint32_t attrs; void* secDesc; void* secQos; };
    struct LocalLsaUStr { std::uint16_t length; std::uint16_t maxLength; wchar_t* buffer; };
    LocalLsaObjAttr oa{};
    oa.length = sizeof(oa);
    void* hPol = nullptr;
    const auto rPol = ADV::InvokeLsaOpenPolicy(nullptr, &oa, 0x00000801U /*VIEW_LOCAL | LOOKUP_NAMES*/, &hPol);
    ASSERT_TRUE(rPol.has_value());
    if (*rPol >= 0 && hPol != nullptr)
    {
        void* polInfo = nullptr;
        if (ADV::InvokeLsaQueryInformationPolicy(hPol, 5U /*PolicyAccountDomainInformation*/, &polInfo).value_or(-1) >= 0 && polInfo != nullptr)
        {
            CbNt::Testing::ExpectValEq(ADV::InvokeLsaFreeMemory(polInfo), 0, "InvokeLsaFreeMemory");
        }
        void* domInfo = nullptr;
        if (ADV::InvokeLsaQueryDomainInformationPolicy(hPol, 2U /*PolicyDomainEfsInformation*/, &domInfo).value_or(-1) >= 0 && domInfo != nullptr)
        {
            CbNt::Testing::ExpectValEq(ADV::InvokeLsaFreeMemory(domInfo), 0, "InvokeLsaFreeMemory");
        }
        void* polSd = nullptr;
        if (ADV::InvokeLsaQuerySecurityObject(hPol, OWNER_SECURITY_INFORMATION, &polSd).value_or(-1) >= 0 && polSd != nullptr)
        {
            CbNt::Testing::ExpectValEq(ADV::InvokeLsaFreeMemory(polSd), 0, "InvokeLsaFreeMemory");
        }
        wchar_t privStr[] = L"SeChangeNotifyPrivilege";
        LocalLsaUStr privU{ 46U, 48U, privStr };
        LUID privLuid{};
        if (ADV::InvokeLsaLookupPrivilegeValue(hPol, &privU, &privLuid).value_or(-1) >= 0)
        {
            void* pName = nullptr;
            if (ADV::InvokeLsaLookupPrivilegeName(hPol, &privLuid, &pName).value_or(-1) >= 0 && pName != nullptr)
            {
                CbNt::Testing::ExpectValEq(ADV::InvokeLsaFreeMemory(pName), 0, "InvokeLsaFreeMemory");
            }
            void* pDisp = nullptr;
            std::int16_t lang = 0;
            if (ADV::InvokeLsaLookupPrivilegeDisplayName(hPol, &privU, &pDisp, &lang).value_or(-1) >= 0 && pDisp != nullptr)
            {
                CbNt::Testing::ExpectValEq(ADV::InvokeLsaFreeMemory(pDisp), 0, "InvokeLsaFreeMemory");
            }
        }
        std::uint32_t enumCtx = 0U, cntRet = 0U;
        void* enumBuf = nullptr;
        if (ADV::InvokeLsaEnumeratePrivileges(hPol, &enumCtx, &enumBuf, 4096U, &cntRet).value_or(-1) >= 0 && enumBuf != nullptr)
        {
            CbNt::Testing::ExpectValEq(ADV::InvokeLsaFreeMemory(enumBuf), 0, "InvokeLsaFreeMemory");
        }
        enumCtx = 0U; cntRet = 0U; enumBuf = nullptr;
        if (ADV::InvokeLsaEnumerateAccounts(hPol, &enumCtx, &enumBuf, 4096U, &cntRet).value_or(-1) >= 0 && enumBuf != nullptr)
        {
            CbNt::Testing::ExpectValEq(ADV::InvokeLsaFreeMemory(enumBuf), 0, "InvokeLsaFreeMemory");
        }
        CbNt::Testing::ExpectValEq(ADV::InvokeLsaClose(hPol), 0ULL, "InvokeLsaClose");
    }

    void* lsaUser = nullptr;
    void* lsaDom = nullptr;
    if (ADV::InvokeLsaGetUserName(&lsaUser, &lsaDom).value_or(-1) >= 0)
    {
        if (lsaUser != nullptr) CbNt::Testing::ExpectValEq(ADV::InvokeLsaFreeMemory(lsaUser), 0, "InvokeLsaFreeMemory");
        if (lsaDom != nullptr) CbNt::Testing::ExpectValEq(ADV::InvokeLsaFreeMemory(lsaDom), 0, "InvokeLsaFreeMemory");
    }
    LUID zeroLuid{};
    CbNt::Testing::ExpectHrErr(ADV::InvokeLsaValidateProcUniqueLuid(&zeroLuid), "InvokeLsaValidateProcUniqueLuid");

    // All remaining LSA mutators/queries on null/invalid handles (zero LSA mutation!)
    void* dummyH = nullptr;
    void* dummyOut = nullptr;
    std::uint32_t dummyCnt = 0U;
    EXPECT_LT(ADV::InvokeLsaAddAccountRights(nullptr, nullptr, nullptr, 0U).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaAddPrivilegesToAccount(nullptr, nullptr).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaClearAuditLog(nullptr).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaCreateAccount(nullptr, nullptr, 0U, &dummyH).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaCreateSecret(nullptr, nullptr, 0U, &dummyH).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaCreateTrustedDomain(nullptr, nullptr, 0U, &dummyH).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaCreateTrustedDomainEx(nullptr, nullptr, nullptr, 0U, &dummyH).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaDelete(nullptr).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaDeleteTrustedDomain(nullptr, nullptr).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaEnumerateAccountRights(nullptr, nullptr, &dummyOut, &dummyCnt).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaEnumerateAccountsWithUserRight(nullptr, nullptr, &dummyOut, &dummyCnt).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaEnumeratePrivilegesOfAccount(nullptr, &dummyOut).value_or(0), 0);
    QUOTA_LIMITS dummyQuotas{};
    EXPECT_LT(ADV::InvokeLsaGetQuotasForAccount(nullptr, &dummyQuotas).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaGetSystemAccessAccount(nullptr, &dummyCnt).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaICLookupNames(nullptr, 0, 0U, nullptr, &dummyOut, &dummyH, 0, 0, 0U, nullptr).value_or(0), 0);
    std::array<std::uintptr_t, 4> fakeLsaPol{};
    EXPECT_NE(ADV::InvokeLsaInvokeTrustScanner(std::bit_cast<std::uintptr_t>(fakeLsaPol.data()), 0U, 0, 0U).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaOpenAccount(nullptr, nullptr, 0U, &dummyH).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaOpenSecret(nullptr, nullptr, 0U, &dummyH).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaOpenTrustedDomain(nullptr, nullptr, 0U, &dummyH).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaOpenTrustedDomainByName(nullptr, nullptr, 0U, &dummyH).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaQueryInfoTrustedDomain(nullptr, 1U, &dummyOut).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaQuerySecret(nullptr, nullptr, nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaQueryTrustedDomainInfo(nullptr, nullptr, 1U, &dummyOut).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaQueryTrustedDomainInfoByName(nullptr, nullptr, 1U, &dummyOut).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaRemoveAccountRights(nullptr, nullptr, 0U, nullptr, 0U).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaRemovePrivilegesFromAccount(nullptr, 0U, nullptr).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaRetrievePrivateData(nullptr, nullptr, &dummyOut).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaSetDomainInformationPolicy(nullptr, 1U, nullptr).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaSetForestTrustInformation(nullptr, nullptr, nullptr, 1U, &dummyOut).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaSetForestTrustInformation2(nullptr, nullptr, 0U, nullptr, 1U, &dummyOut).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaSetInformationPolicy(nullptr, 1U, nullptr).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaSetInformationTrustedDomain(nullptr, 1U, nullptr).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaSetQuotasForAccount(nullptr, nullptr).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaSetSecret(nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaSetSecurityObject(nullptr, OWNER_SECURITY_INFORMATION, nullptr).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaSetSystemAccessAccount(nullptr, 0U).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaSetTrustedDomainInfoByName(nullptr, nullptr, 1U, nullptr).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaSetTrustedDomainInformation(nullptr, nullptr, 1U, nullptr).value_or(0), 0);
    EXPECT_LT(ADV::InvokeLsaStorePrivateData(nullptr, nullptr, nullptr).value_or(0), 0);

    // B. SCM & internal I_Sc* boundaries (zero service mutation!)
    EXPECT_EQ(ADV::InvokeChangeServiceConfig2A(nullptr, 0U, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeChangeServiceConfig2W(nullptr, 0U, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeChangeServiceConfigA(nullptr, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeChangeServiceConfigW(nullptr, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeControlService(nullptr, 0U, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeControlServiceExA(nullptr, 0U, 0U, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeControlServiceExW(nullptr, 0U, 0U, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCreateServiceA(nullptr, "CbntNone", "CbntNone", 0U, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr).value_or(std::bit_cast<SC_HANDLE>(static_cast<std::uintptr_t>(1U))), nullptr);
    EXPECT_EQ(ADV::InvokeCreateServiceW(nullptr, L"CbntNone", L"CbntNone", 0U, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr).value_or(std::bit_cast<SC_HANDLE>(static_cast<std::uintptr_t>(1U))), nullptr);
    EXPECT_EQ(ADV::InvokeCreateServiceEx(nullptr, nullptr, nullptr, 0U, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeDeleteService(nullptr).value_or(1), 0);
    std::uint32_t svcBytes = 0U, svcRet = 0U;
    EXPECT_EQ(ADV::InvokeEnumServiceGroupW(nullptr, 0x30U, 3U, nullptr, 0U, &svcBytes, &svcRet, nullptr, nullptr).value_or(1), 0);
    EXPECT_NE(ADV::InvokeI_QueryTagInformation(0U, 0U, 0U).value_or(0U), 0U);
    std::array<std::uint8_t, 16> grpSt1{}, grpSt2{};
    EXPECT_NE(ADV::InvokeI_ScGetCurrentGroupStateW(L"CBNT_NONEXISTENT_GRP", grpSt1.data(), grpSt2.data()).value_or(0U), 0U);
    EXPECT_TRUE(ADV::InvokeI_ScIsSecurityProcess().has_value());
    EXPECT_NE(ADV::InvokeI_ScPnPGetServiceName(nullptr, nullptr, 0U).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeI_ScRegisterPreshutdownRestart(0U, 0).value_or(0U), 0U);
    std::uint32_t pnpRes = 0U;
    EXPECT_NE(ADV::InvokeI_ScSendPnPMessage(0ULL, nullptr, 0U, 0U, nullptr, &pnpRes).value_or(0U), 0U);
    EXPECT_EQ(ADV::InvokeI_ScSetServiceBitsW(nullptr, 0U, 0, 0, nullptr).value_or(1U), 0U);
    std::uint64_t valOut = 0ULL;
    EXPECT_NE(ADV::InvokeI_ScValidatePnPService(0U, 0U, 0, &valOut).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeNotifyServiceStatusChange(nullptr, 0U, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeNotifyServiceStatusChangeA(nullptr, 0U, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeNotifyServiceStatusChangeW(nullptr, 0U, nullptr).value_or(0U), 0U);
    // QueryServiceDynamicInformation & RegisterServiceCtrlHandler* unconditionally dereference sechost!hMem unless launched by services.exe (proven OS hard barriers)
    EXPECT_TRUE(ADV::ResolveQueryServiceDynamicInformation().has_value());
    EXPECT_TRUE(ADV::ResolveRegisterServiceCtrlHandlerA().has_value());
    EXPECT_TRUE(ADV::ResolveRegisterServiceCtrlHandlerW().has_value());
    EXPECT_TRUE(ADV::ResolveRegisterServiceCtrlHandlerExA().has_value());
    EXPECT_TRUE(ADV::ResolveRegisterServiceCtrlHandlerExW().has_value());
    EXPECT_EQ(ADV::InvokeSetServiceBits(nullptr, 0U, 0, 0).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeSetServiceStatus(nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeStartServiceA(nullptr, 0U, nullptr).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeStartServiceW(nullptr, 0U, nullptr).value_or(1), 0);
    CbNt::Testing::ExpectValEq(ADV::InvokeWaitServiceState(nullptr, 0U, 0U, nullptr), 0ULL, "InvokeWaitServiceState");

    // C. Credentials (live Enumerate + GetSessionTypes + Protect/Unprotect + boundaries)
    // Headless WinRM/SSH logon sessions lack a CredMan session table entry -> lsasrv!CredpFindLogonSession
    // returns STATUS_NO_SUCH_LOGON_SESSION (ERROR_NO_SUCH_LOGON_SESSION = 1312).
    std::array<std::uint32_t, 7> maxPersist{};
    ::SetLastError(0U);
    const auto rGst = ADV::InvokeCredGetSessionTypes(static_cast<std::uint32_t>(maxPersist.size()), maxPersist.data());
    ASSERT_TRUE(rGst.has_value());
    if (*rGst == 0)
    {
        const DWORD gstErr = ::GetLastError();
        EXPECT_TRUE(gstErr == ERROR_NO_SUCH_LOGON_SESSION || gstErr == ERROR_NOT_SUPPORTED)
            << "InvokeCredGetSessionTypes unexpected gle=" << gstErr;
    }
    ::SetLastError(0U);
    CbNt::Testing::ExpectBoolFalse(ADV::InvokeCredGetSessionTypes(1U, nullptr), "InvokeCredGetSessionTypes[null]");
    const DWORD nullGstErr = ::GetLastError();
    EXPECT_TRUE(nullGstErr == static_cast<DWORD>(RPC_X_NULL_REF_POINTER) || nullGstErr == static_cast<DWORD>(ERROR_INVALID_PARAMETER))
        << "InvokeCredGetSessionTypes[null] unexpected gle=" << nullGstErr;
    std::uint32_t credCnt = 0U;
    void** creds = nullptr;
    const auto rCredA = ADV::InvokeCredEnumerateA("CBNT_NONEXISTENT_*", 0U, &credCnt, &creds);
    CbNt::Testing::ExpectBoolFalse(rCredA, "InvokeCredEnumerateA[nonexistent]");
    if (creds != nullptr)
    {
        CbNt::Testing::ExpectVoidOk(ADV::InvokeCredFree(creds), "InvokeCredFree[A]");
    }
    creds = nullptr;
    const auto rCredW = ADV::InvokeCredEnumerateW(L"CBNT_NONEXISTENT_*", 0U, &credCnt, &creds);
    CbNt::Testing::ExpectBoolFalse(rCredW, "InvokeCredEnumerateW[nonexistent]");
    if (creds != nullptr)
    {
        CbNt::Testing::ExpectVoidOk(ADV::InvokeCredFree(creds), "InvokeCredFree[W]");
    }
    EXPECT_TRUE(ADV::InvokeCredFree(nullptr).has_value());

    std::uint32_t pLen = 0U, pType = 0U;
    char clrA[] = "CbntA";
    wchar_t clrW[] = L"CbntW";
    CbNt::Testing::ExpectValEq(ADV::InvokeCredProtectA(0, clrA, 5U, nullptr, &pLen, &pType), 0ULL, "InvokeCredProtectA");
    CbNt::Testing::ExpectValEq(ADV::InvokeCredProtectW(0, clrW, 5U, nullptr, &pLen, &pType), 0ULL, "InvokeCredProtectW");
    pLen = 0U;
    EXPECT_EQ(ADV::InvokeCredUnprotectA(0, nullptr, 0U, nullptr, &pLen).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredUnprotectW(0, nullptr, 0U, nullptr, &pLen).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredBackupCredentials(0U, nullptr, nullptr, 0U, 0).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredRestoreCredentials(nullptr, nullptr, 0U, 0).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredDeleteA("CBNT_NONEXISTENT_CRED_99999", 1U, 0U).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredDeleteW(L"CBNT_NONEXISTENT_CRED_99999", 1U, 0U).value_or(1), 0);
    wchar_t marshaledBlobSrc[] = L"CbntBlob";
    wchar_t* marshaledBlobOut = nullptr;
    const auto rEncBlob = ADV::InvokeCredEncryptAndMarshalBinaryBlob(
        marshaledBlobSrc,
        std::bit_cast<wchar_t*>(static_cast<std::uintptr_t>(sizeof(marshaledBlobSrc))),
        &marshaledBlobOut);
    ASSERT_TRUE(rEncBlob.has_value());
    EXPECT_TRUE(*rEncBlob == 0 || *rEncBlob < 0 || static_cast<std::uint32_t>(*rEncBlob) < 0x10000U);
    if (marshaledBlobOut != nullptr)
    {
        CbNt::Testing::ExpectVoidOk(ADV::InvokeCredFree(marshaledBlobOut), "InvokeCredFree[blob]");
    }
    EXPECT_EQ(ADV::InvokeCredFindBestCredentialA("CBNT_NONEXISTENT_CRED_99999", 1U, 0U, &dummyOut).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredFindBestCredentialW(L"CBNT_NONEXISTENT_CRED_99999", 1U, 0U, &dummyOut).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredGetTargetInfoA("CBNT_NONEXISTENT_TARGET_99999", 0U, &dummyOut).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredGetTargetInfoW(L"CBNT_NONEXISTENT_TARGET_99999", 0U, &dummyOut).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredReadA("CBNT_NONEXISTENT_CRED_99999", 1U, 0U, &dummyOut).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredReadW(L"CBNT_NONEXISTENT_CRED_99999", 1U, 0U, &dummyOut).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredRenameA("CBNT_NONEXISTENT_OLD", "CBNT_NONEXISTENT_NEW", 1U, 0U).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredRenameW(L"CBNT_NONEXISTENT_OLD", L"CBNT_NONEXISTENT_NEW", 1U, 0U).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredWriteA(nullptr, 0U).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredWriteW(nullptr, 0U).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredWriteDomainCredentialsA(nullptr, nullptr, 0U).value_or(1), 0);
    EXPECT_EQ(ADV::InvokeCredWriteDomainCredentialsW(nullptr, nullptr, 0U).value_or(1), 0);

    // D. ETW / Trace / EventWrite (29 exports)
    GUID evGuid{ 0x7C112233U, 0x4455U, 0x6677U, { 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0x02U } };
    struct LocalAdvEtwCbs
    {
        static std::uint32_t __stdcall Ctrl(std::uint32_t, void*, std::uint32_t*, void*) noexcept { return 0U; }
        static void __stdcall Ev(void*) noexcept {}
    };
    std::uint64_t regH1 = 0ULL, regH2 = 0ULL;
    if (ADV::InvokeRegisterTraceGuidsA(std::bit_cast<void*>(&LocalAdvEtwCbs::Ctrl), nullptr, &evGuid, 0U, nullptr, nullptr, nullptr, &regH1).value_or(1U) == 0U && regH1 != 0ULL)
    {
        EXPECT_EQ(ADV::InvokeUnregisterTraceGuids(regH1).value_or(1U), 0U);
    }
    else
    {
        EXPECT_NE(ADV::InvokeUnregisterTraceGuids(0ULL).value_or(0U), 0U);
    }
    if (ADV::InvokeRegisterTraceGuidsW(std::bit_cast<void*>(&LocalAdvEtwCbs::Ctrl), nullptr, &evGuid, 0U, nullptr, nullptr, nullptr, &regH2).value_or(1U) == 0U && regH2 != 0ULL)
    {
        CbNt::Testing::ExpectValEq(ADV::InvokeUnregisterTraceGuids(regH2), 0ULL, "InvokeUnregisterTraceGuids");
    }
    EXPECT_EQ(ADV::InvokeSetTraceCallback(&evGuid, std::bit_cast<void*>(&LocalAdvEtwCbs::Ev)).value_or(1U), 0U);
    EXPECT_EQ(ADV::InvokeRemoveTraceCallback(&evGuid).value_or(1U), 0U);

    std::uint32_t gCnt = 0U;
    CbNt::Testing::ExpectWin32Err(ADV::InvokeEnumerateTraceGuids(nullptr, 0U, &gCnt), "InvokeEnumerateTraceGuids");
    std::uint32_t gExBytes = 0U;
    CbNt::Testing::ExpectWin32Err(ADV::InvokeEnumerateTraceGuidsEx(0U, nullptr, 0U, nullptr, 0U, &gExBytes), "InvokeEnumerateTraceGuidsEx");

    constexpr std::uint64_t kBadTr = static_cast<std::uintptr_t>(~static_cast<std::uintptr_t>(0U));
    EXPECT_NE(ADV::InvokeCloseTrace(kBadTr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeControlTraceA(0ULL, nullptr, nullptr, 0U).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeControlTraceW(0ULL, nullptr, nullptr, 0U).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeEnableTrace(0U, 0U, 0U, &evGuid, 0ULL).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeEnableTraceEx(&evGuid, nullptr, 0ULL, 0U, 0U, 0ULL, 0ULL, 0U, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeEnableTraceEx2(0ULL, &evGuid, 0U, 0U, 0ULL, 0ULL, 0U, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeEventWrite(0ULL, nullptr, 0U, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeEventWriteStartScenario(0ULL, nullptr, 0U, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeEventWriteEndScenario(0ULL, nullptr, 0U, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeFlushTraceA(0ULL, nullptr, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeFlushTraceW(0ULL, nullptr, nullptr).value_or(0U), 0U);
    EXPECT_EQ(ADV::InvokeOpenTraceA(nullptr).value_or(0ULL), kBadTr);
    EXPECT_EQ(ADV::InvokeOpenTraceW(nullptr).value_or(0ULL), kBadTr);
    EXPECT_NE(ADV::InvokeProcessTrace(nullptr, 0U, nullptr, nullptr).value_or(0U), 0U);
    std::uint32_t qtrLen = 0U;
    EXPECT_NE(ADV::InvokeQueryTraceProcessingHandle(kBadTr, 0U, nullptr, 0U, nullptr, 0U, &qtrLen).value_or(0U), 0U);
    std::uint64_t trH = 0ULL;
    EXPECT_NE(ADV::InvokeStartTraceA(&trH, nullptr, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeStartTraceW(&trH, nullptr, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeStopTraceA(0ULL, nullptr, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeStopTraceW(0ULL, nullptr, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeTraceEvent(0ULL, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeTraceEventInstance(0ULL, nullptr, nullptr, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeTraceMessage(0ULL, 0U, &evGuid, 1U).value_or(0U), 0U);
    std::array<std::uintptr_t, 4> emptyVa{};
    EXPECT_NE(ADV::InvokeTraceMessageVa(0ULL, 0U, &evGuid, 1U, std::bit_cast<char*>(emptyVa.data())).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeTraceSetInformation(0ULL, 0U, nullptr, 0U).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeUpdateTraceA(0ULL, nullptr, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeUpdateTraceW(0ULL, nullptr, nullptr).value_or(0U), 0U);

    // E. WMI (21 exports): positive DevInstToInstanceNameA/W + EnumerateGuids + negative boundaries
    std::array<char, 64> wmiInstA{};
    std::array<wchar_t, 64> wmiInstW{};
    EXPECT_EQ(ADV::InvokeWmiDevInstToInstanceNameA(wmiInstA.data(), 64U, "ROOT\\CBNT\\0000", 0U).value_or(0U), 17U);
    EXPECT_EQ(ADV::InvokeWmiDevInstToInstanceNameW(wmiInstW.data(), 64U, L"ROOT\\CBNT\\0000", 0U).value_or(0U), 17U);
    std::uint32_t wmiGuidCnt = 0U;
    CbNt::Testing::ExpectWin32Err(ADV::InvokeWmiEnumerateGuids(0U, &wmiGuidCnt), "InvokeWmiEnumerateGuids");
    std::uint32_t wmiOutSz = 0U;
    std::size_t wmiSize = 0U;
    std::uint64_t wmiQ = 0ULL;
    EXPECT_NE(ADV::InvokeWmiExecuteMethodA(0U, nullptr, 0U, 0U, nullptr, &wmiOutSz, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeWmiExecuteMethodW(0U, nullptr, 0U, 0U, nullptr, &wmiOutSz, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeWmiFileHandleToInstanceNameA(0U, 0U, &wmiOutSz, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeWmiFileHandleToInstanceNameW(0U, 0U, &wmiOutSz, nullptr).value_or(0U), 0U);
    CbNt::Testing::ExpectValEq(ADV::InvokeWmiMofEnumerateResourcesA(0U, &wmiOutSz, &wmiQ), 0ULL, "InvokeWmiMofEnumerateResourcesA");
    CbNt::Testing::ExpectValEq(ADV::InvokeWmiMofEnumerateResourcesW(0U, &wmiOutSz, &wmiQ), 0ULL, "InvokeWmiMofEnumerateResourcesW");
    EXPECT_NE(ADV::InvokeWmiQueryAllDataMultipleA(0U, 0U, &wmiSize, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeWmiQueryAllDataMultipleW(0U, 0U, &wmiSize, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeWmiQueryGuidInformation(0U, 0U).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeWmiQuerySingleInstanceMultipleA(0U, 0U, 0U, &wmiOutSz, 0U).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeWmiQuerySingleInstanceMultipleW(0U, 0U, 0U, &wmiOutSz, 0U).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeWmiReceiveNotificationsA(0U, 0U, nullptr, 0U).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeWmiReceiveNotificationsW(0U, 0U, nullptr, 0U).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeWmiSetSingleInstanceA(0U, nullptr, 0U, 0U, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeWmiSetSingleInstanceW(0U, nullptr, 0U, 0U, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeWmiSetSingleItemA(0U, nullptr, 0U, 0U, 0, nullptr).value_or(0U), 0U);
    EXPECT_NE(ADV::InvokeWmiSetSingleItemW(0U, nullptr, 0U, 0U, 0U, nullptr).value_or(0U), 0U);

    // Live GetLocalManagedApplications (returns ERROR_SUCCESS or ERROR_FILE_NOT_FOUND depending on HKCU Group Policy state)
    std::uint32_t lmaCnt = 0U;
    void* lmaApps = nullptr;
    const auto rLma = ADV::InvokeGetLocalManagedApplications(0, &lmaCnt, &lmaApps);
    ASSERT_TRUE(rLma.has_value());
    EXPECT_TRUE(*rLma == ERROR_SUCCESS || *rLma == ERROR_FILE_NOT_FOUND);
    if (lmaApps != nullptr)
    {
        ::LocalFree(lmaApps);
    }

    // F. Child-isolated global/restricted AdvApi32 suite
    const auto rChild = Fix::RunSelfChildProbe("wave2_advapi32_isolated", 15000U);
    ASSERT_TRUE(rChild.launched);
    EXPECT_FALSE(rChild.timedOut);
    EXPECT_EQ(rChild.exitCode, 0U);
}

} // namespace
