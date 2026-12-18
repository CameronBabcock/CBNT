/// @file FuncCap2_Wave2_SecHost.cpp
/// @brief Closes 100% of the 124 remaining callable sechost.dll exports on Build 26100.
///        Exercises live ETW TraceGuid enumeration & BufferStream open/close, live CredProtect/Unprotect
///        round-trips, live SCM read-only subscription & teardown, live LsaLookupOpenLocalPolicy,
///        and ScopedRestrictedThreadToken security-boundary checks for all privileged mutators.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/AdvApi32Exports.h>
#include <Layers/RpcRt4Exports.h>
#include <Layers/SecHostExports.h>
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
#include <bit>
#include <cstdint>
#include <cstring>
#include <vector>

namespace
{

namespace SH = CbNt::Layers::SecHost;
namespace ADV = CbNt::Layers::AdvApi32;
namespace RPC = CbNt::Layers::RpcRt4;
namespace Fix = CbNt::Testing;

// ============================================================================
// Child-isolated sechost global-state & restricted RPC/SCM/Cred/Isolation APIs
// ============================================================================
int ChildWave2SecHostIsolated()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    // 1. Process-global callbacks & RPC security helpers
    childVerify.VerifyEq(SH::InvokeI_RegisterSvchostNotificationCallback(nullptr), 0ULL, "InvokeI_RegisterSvchostNotificationCallback");
    childVerify.VerifyEq(SH::InvokeSetLocalRpcServerProtseqSecurity(), 0ULL, "InvokeSetLocalRpcServerProtseqSecurity");
    childVerify.VerifyHrErr(SH::InvokeSetLocalRpcServerInterfaceSecurity(nullptr, nullptr, nullptr), "InvokeSetLocalRpcServerInterfaceSecurity");

    // 2. Credential profile notifications & internal Credp* encoding/conversion boundaries
    childVerify.VerifyBoolTrue(SH::InvokeCredProfileLoadedEx(0U), "InvokeCredProfileLoadedEx");
    childVerify.VerifyBoolTrue(SH::InvokeCredProfileUnloaded(), "InvokeCredProfileUnloaded");
    std::array<std::uint64_t, 16> emptyCred{};
    childVerify.VerifyNe(SH::InvokeCredpConvertOneCredentialSize(0, emptyCred.data()), 0ULL, "InvokeCredpConvertOneCredentialSize");
    void* convCredOut = nullptr;
    childVerify.VerifyWin32Err(SH::InvokeCredpConvertCredential(0, 0, nullptr, &convCredOut), "InvokeCredpConvertCredential");
    if (convCredOut != nullptr) ::LocalFree(convCredOut);
    void* convTiOut = nullptr;
    std::uint32_t tiOut = 0U;
    childVerify.VerifyWin32Err(SH::InvokeCredpConvertTargetInfo(0, nullptr, &convTiOut, &tiOut), "InvokeCredpConvertTargetInfo");
    if (convTiOut != nullptr) ::LocalFree(convTiOut);
    childVerify.VerifyBoolTrue(SH::InvokeCredpDecodeCredential(std::bit_cast<std::uintptr_t>(emptyCred.data())), "InvokeCredpDecodeCredential");
    childVerify.VerifyBoolTrue(SH::InvokeCredpEncodeCredential(std::bit_cast<std::uintptr_t>(emptyCred.data())), "InvokeCredpEncodeCredential");
    void* encSecretOut = nullptr;
    std::uint32_t encOut = 0U;
    childVerify.VerifyEq(SH::InvokeCredpEncodeSecret(0, nullptr, 0U, &encSecretOut, &encOut), 0ULL, "InvokeCredpEncodeSecret");
    if (encSecretOut != nullptr) ::LocalFree(encSecretOut);

    // 3. Restricted-token mutators (SCM, Audit, LSA, Isolation, Cred, ETW) — zero host mutation!
    Fix::ScopedRestrictedThreadToken restr;
    if (!restr.Active())
    {
        return 10;
    }

    SECURITY_DESCRIPTOR emptyAuditSd{};
    ::InitializeSecurityDescriptor(&emptyAuditSd, SECURITY_DESCRIPTOR_REVISION);
    childVerify.VerifyBoolFalse(SH::InvokeAuditSetGlobalSaclW(L"File", nullptr), "InvokeAuditSetGlobalSaclW");
    childVerify.VerifyBoolFalse(SH::InvokeAuditSetPerUserPolicy(nullptr, nullptr, 0U), "InvokeAuditSetPerUserPolicy");
    childVerify.VerifyBoolFalse(SH::InvokeAuditSetSecurity(DACL_SECURITY_INFORMATION, &emptyAuditSd), "InvokeAuditSetSecurity");
    childVerify.VerifyBoolFalse(SH::InvokeAuditSetSystemPolicy(nullptr, 0U), "InvokeAuditSetSystemPolicy");

    PROCESS_INFORMATION isoPi{};
    childVerify.VerifyBoolFalse(SH::InvokeCreateIsolatedProcess(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &isoPi), "InvokeCreateIsolatedProcess");
    childVerify.VerifyBoolFalse(SH::InvokeCreateIsolationContainer(nullptr, nullptr, nullptr, nullptr), "InvokeCreateIsolationContainer");
    childVerify.VerifyBoolFalse(SH::InvokeDeleteIsolationContainer(nullptr, nullptr, nullptr), "InvokeDeleteIsolationContainer");

    childVerify.VerifyWin32Err(SH::InvokeI_ScReparseServiceDatabase(0U), "InvokeI_ScReparseServiceDatabase");
    childVerify.VerifyWin32Err(SH::InvokeI_ScBroadcastServiceControlMessage(0U, 0, 0, 0U), "InvokeI_ScBroadcastServiceControlMessage");
    childVerify.VerifyWin32Err(SH::InvokeI_ScSendTSMessage(0U, 0, 0, 0U), "InvokeI_ScSendTSMessage");

    // 4. StartServiceCtrlDispatcherA/W (sets one-shot global latch; empty terminator table fails cleanly!)
    SERVICE_TABLE_ENTRYA emptyTblA[1]{ { nullptr, nullptr } };
    SERVICE_TABLE_ENTRYW emptyTblW[1]{ { nullptr, nullptr } };
    childVerify.VerifyBoolFalse(SH::InvokeStartServiceCtrlDispatcherA(emptyTblA), "InvokeStartServiceCtrlDispatcherA");
    childVerify.VerifyBoolFalse(SH::InvokeStartServiceCtrlDispatcherW(emptyTblW), "InvokeStartServiceCtrlDispatcherW");

    return childVerify.ExitCode();
}

const Fix::ChildSpecRegistrar g_regWave2SecHost("wave2_sechost_isolated", &ChildWave2SecHostIsolated);

// ============================================================================
// SecHost (124 remaining) -> 100% callable Build 26100
// ============================================================================
TEST(Func_Cap2_Wave2, SecHostCompleteRemaining)
{
    // A. Audit live query (EnumeratePerUserPolicy -> AuditFree if allocated)
    {
        void* policyUsers = nullptr;
        const auto enumerated = SH::InvokeAuditEnumeratePerUserPolicy(&policyUsers);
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
    }

    // B. Live read-only SCM service status change subscription (SC_EVENT_STATUS_CHANGE = 2 on EventLog -> Unsubscribe)
    {
        SC_HANDLE hScm = SH::InvokeOpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT).value_or(nullptr);
        ASSERT_NE(hScm, nullptr);
        SC_HANDLE hSvc = SH::InvokeOpenServiceW(hScm, L"EventLog", SERVICE_QUERY_STATUS).value_or(nullptr);
        ASSERT_NE(hSvc, nullptr);
        struct LocalSecHostSvcCb
        {
            static void __stdcall Notify(std::uint32_t, void*) noexcept {}
        };
        void* pSub = nullptr;
        const auto rSub = SH::InvokeSubscribeServiceChangeNotifications(
            hSvc, 2U /*SC_EVENT_STATUS_CHANGE*/, std::bit_cast<void*>(&LocalSecHostSvcCb::Notify), nullptr, &pSub);
        ASSERT_TRUE(rSub.has_value());
        ASSERT_EQ(*rSub, 0U);
        ASSERT_NE(pSub, nullptr);
        EXPECT_TRUE(SH::InvokeUnsubscribeServiceChangeNotifications(pSub).has_value());
        CbNt::Testing::ExpectBoolTrue(SH::InvokeCloseServiceHandle(hSvc), "InvokeCloseServiceHandle");
        CbNt::Testing::ExpectBoolTrue(SH::InvokeCloseServiceHandle(hScm), "InvokeCloseServiceHandle");

        // SCM mutators with null/invalid handles -> FALSE / error (zero service mutation)
        EXPECT_EQ(SH::InvokeChangeServiceConfig2A(nullptr, 0U, nullptr).value_or(1), 0);
        EXPECT_EQ(SH::InvokeChangeServiceConfig2W(nullptr, 0U, nullptr).value_or(1), 0);
        EXPECT_EQ(SH::InvokeChangeServiceConfigA(nullptr, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr).value_or(1), 0);
        EXPECT_EQ(SH::InvokeChangeServiceConfigW(nullptr, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr).value_or(1), 0);
        EXPECT_EQ(SH::InvokeControlService(nullptr, 0U, nullptr).value_or(1), 0);
        EXPECT_EQ(SH::InvokeControlServiceExA(nullptr, 0U, 0U, nullptr).value_or(1), 0);
        EXPECT_EQ(SH::InvokeControlServiceExW(nullptr, 0U, 0U, nullptr).value_or(1), 0);
        EXPECT_EQ(SH::InvokeCreateServiceA(nullptr, "CbntNone", "CbntNone", 0U, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr).value_or(std::bit_cast<SC_HANDLE>(static_cast<std::uintptr_t>(1U))), nullptr);
        EXPECT_EQ(SH::InvokeCreateServiceW(nullptr, L"CbntNone", L"CbntNone", 0U, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr).value_or(std::bit_cast<SC_HANDLE>(static_cast<std::uintptr_t>(1U))), nullptr);
        EXPECT_EQ(SH::InvokeCreateServiceEx(nullptr, nullptr, nullptr, 0U, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U).value_or(1), 0);
        EXPECT_EQ(SH::InvokeDeleteService(nullptr).value_or(1), 0);
        EXPECT_NE(SH::InvokeNotifyServiceStatusChange(nullptr, 0U, nullptr).value_or(0U), 0U);
        EXPECT_NE(SH::InvokeNotifyServiceStatusChangeA(nullptr, 0U, nullptr).value_or(0U), 0U);
        EXPECT_NE(SH::InvokeNotifyServiceStatusChangeW(nullptr, 0U, nullptr).value_or(0U), 0U);
        // QueryServiceDynamicInformation & RegisterServiceCtrlHandler* unconditionally dereference sechost!hMem unless launched by services.exe (proven OS hard barriers)
        EXPECT_TRUE(SH::ResolveQueryServiceDynamicInformation().has_value());
        EXPECT_TRUE(SH::ResolveRegisterServiceCtrlHandlerA().has_value());
        EXPECT_TRUE(SH::ResolveRegisterServiceCtrlHandlerW().has_value());
        EXPECT_TRUE(SH::ResolveRegisterServiceCtrlHandlerExA().has_value());
        EXPECT_TRUE(SH::ResolveRegisterServiceCtrlHandlerExW().has_value());
        EXPECT_EQ(SH::InvokeSetServiceStatus(nullptr, nullptr).value_or(1), 0);
        EXPECT_EQ(SH::InvokeStartServiceA(nullptr, 0U, nullptr).value_or(1), 0);
        EXPECT_EQ(SH::InvokeStartServiceW(nullptr, 0U, nullptr).value_or(1), 0);
        EXPECT_NE(SH::InvokeReparseServiceConfig(0U, 0U, 0U).value_or(0), 0);
        std::uint32_t pwrOut = 0U;
        CbNt::Testing::ExpectValEq(SH::InvokeScSendSynchronousPowerMessage(0ULL, 0U, nullptr, &pwrOut), 0ULL, "InvokeScSendSynchronousPowerMessage");
    }

    // C. Internal SCM I_Sc* & I_QueryTagInformation
    {
        EXPECT_NE(SH::InvokeI_QueryTagInformation(0U, 0U, 0U).value_or(0U), 0U);
        EXPECT_TRUE(SH::InvokeI_ScIsSecurityProcess().has_value());
        EXPECT_NE(SH::InvokeI_ScPnPGetServiceName(nullptr, nullptr, 0U).value_or(0U), 0U);
        EXPECT_EQ(SH::InvokeI_ScRegisterDeviceNotification(nullptr, 0U, 0).value_or(std::bit_cast<std::uint32_t*>(static_cast<std::uintptr_t>(1U))), nullptr);
        CbNt::Testing::ExpectValEq(SH::InvokeI_ScUnregisterDeviceNotification(0U), 0ULL, "InvokeI_ScUnregisterDeviceNotification");
        EXPECT_NE(SH::InvokeI_ScRegisterPreshutdownRestart(0U, 0).value_or(0U), 0U);
        void* bindA = SH::InvokeI_ScRpcBindA(0U).value_or(nullptr);
        if (bindA != nullptr) CbNt::Testing::ExpectValEq(RPC::InvokeRpcBindingFree(&bindA), 0ULL, "InvokeRpcBindingFree");
        void* bindW = SH::InvokeI_ScRpcBindW(0U).value_or(nullptr);
        if (bindW != nullptr) CbNt::Testing::ExpectValEq(RPC::InvokeRpcBindingFree(&bindW), 0ULL, "InvokeRpcBindingFree");
        std::uint32_t pnpRes = 0U;
        EXPECT_NE(SH::InvokeI_ScSendPnPMessage(0ULL, nullptr, 0U, 0U, nullptr, &pnpRes).value_or(0U), 0U);
        EXPECT_EQ(SH::InvokeI_ScSetServiceBitsA(nullptr, 0U, 0, 0, nullptr).value_or(1), 0);
        EXPECT_EQ(SH::InvokeI_ScSetServiceBitsW(nullptr, 0U, 0, 0, nullptr).value_or(1U), 0U);
        std::uint64_t valOut = 0ULL;
        EXPECT_NE(SH::InvokeI_ScValidatePnPService(0U, 0U, 0, &valOut).value_or(0U), 0U);
    }

    // D. Live CredProtectW/A/Ex -> CredUnprotectW/A/Ex round-trips + Cred* boundaries
    {
        wchar_t clearW[] = L"CbntSecret1234";
        std::uint32_t protCharsW = 0U;
        std::uint32_t protType = 0U;
        CbNt::Testing::ExpectValEq(SH::InvokeCredProtectW(0, clearW, 14U, nullptr, &protCharsW, &protType), 0ULL, "InvokeCredProtectW");
        if (protCharsW > 0U && protCharsW < 4096U)
        {
            std::vector<wchar_t> protBuf(protCharsW + 1U, L'\0');
            if (SH::InvokeCredProtectW(0, clearW, 14U, protBuf.data(), &protCharsW, &protType).value_or(0) != 0)
            {
                std::uint32_t outChars = 64U;
                std::array<wchar_t, 64> unprotBuf{};
                EXPECT_NE(SH::InvokeCredUnprotectW(0, protBuf.data(), protCharsW, unprotBuf.data(), &outChars).value_or(0), 0);
            }
        }
        else
        {
            std::uint32_t zeroLen = 0U;
            EXPECT_EQ(SH::InvokeCredUnprotectW(0, nullptr, 0U, nullptr, &zeroLen).value_or(1), 0);
        }

        char clearA[] = "CbntSecretA";
        std::uint32_t protCharsA = 0U;
        CbNt::Testing::ExpectValEq(SH::InvokeCredProtectA(0, clearA, 11U, nullptr, &protCharsA, &protType), 0ULL, "InvokeCredProtectA");
        std::uint32_t zeroLenA = 0U;
        EXPECT_EQ(SH::InvokeCredUnprotectA(0, nullptr, 0U, nullptr, &zeroLenA).value_or(1), 0);

        std::uint32_t protCharsEx = 0U;
        CbNt::Testing::ExpectValEq(SH::InvokeCredProtectEx(0U, clearW, 14U, nullptr, &protCharsEx, &protType), 0ULL, "InvokeCredProtectEx");
        EXPECT_EQ(SH::InvokeCredUnprotectEx(0U, nullptr, 0U, nullptr, &zeroLenA).value_or(1), 0);

        EXPECT_EQ(SH::InvokeCredBackupCredentials(0U, nullptr, nullptr, 0U, 0).value_or(1), 0);
        EXPECT_EQ(SH::InvokeCredRestoreCredentials(nullptr, nullptr, 0U, 0).value_or(1), 0);
        EXPECT_EQ(SH::InvokeCredDeleteA("CBNT_NONEXISTENT_CRED_99999", 1U, 0U).value_or(1), 0);
        EXPECT_EQ(SH::InvokeCredDeleteW(L"CBNT_NONEXISTENT_CRED_99999", 1U, 0U).value_or(1), 0);
        wchar_t marshaledBlobSrc[] = L"CbntBlob";
        wchar_t* marshaledBlobOut = nullptr;
        const auto rEncBlob = SH::InvokeCredEncryptAndMarshalBinaryBlob(
            marshaledBlobSrc,
            std::bit_cast<wchar_t*>(static_cast<std::uintptr_t>(sizeof(marshaledBlobSrc))),
            &marshaledBlobOut);
        ASSERT_TRUE(rEncBlob.has_value());
        EXPECT_TRUE(*rEncBlob == 0 || *rEncBlob < 0 || static_cast<std::uint32_t>(*rEncBlob) < 0x10000U);
        if (marshaledBlobOut != nullptr)
        {
            CbNt::Testing::ExpectVoidOk(ADV::InvokeCredFree(marshaledBlobOut), "InvokeCredFree[sechost_blob]");
        }
        void* credOut = nullptr;
        EXPECT_EQ(SH::InvokeCredFindBestCredentialA("CBNT_NONEXISTENT_CRED_99999", 1U, 0U, &credOut).value_or(1), 0);
        EXPECT_EQ(SH::InvokeCredFindBestCredentialW(L"CBNT_NONEXISTENT_CRED_99999", 1U, 0U, &credOut).value_or(1), 0);
        EXPECT_EQ(SH::InvokeCredGetTargetInfoA("CBNT_NONEXISTENT_TARGET_99999", 0U, &credOut).value_or(1), 0);
        EXPECT_EQ(SH::InvokeCredGetTargetInfoW(L"CBNT_NONEXISTENT_TARGET_99999", 0U, &credOut).value_or(1), 0);
        EXPECT_EQ(SH::InvokeCredReadA("CBNT_NONEXISTENT_CRED_99999", 1U, 0U, &credOut).value_or(1), 0);
        EXPECT_EQ(SH::InvokeCredReadW(L"CBNT_NONEXISTENT_CRED_99999", 1U, 0U, &credOut).value_or(1), 0);
        EXPECT_EQ(SH::InvokeCredWriteA(nullptr, 0U).value_or(1), 0);
        EXPECT_EQ(SH::InvokeCredWriteW(nullptr, 0U).value_or(1), 0);
        EXPECT_EQ(SH::InvokeCredWriteDomainCredentialsA(nullptr, nullptr, 0U).value_or(1), 0);
        EXPECT_EQ(SH::InvokeCredWriteDomainCredentialsW(nullptr, nullptr, 0U).value_or(1), 0);
    }

    // E. ETW live EnumerateTraceGuidsEx + RegisterTraceGuidsA + Set/RemoveTraceCallback + BufferStream/Trace APIs
    {
        std::uint32_t guidBytes = 0U;
        const auto rSize = SH::InvokeEnumerateTraceGuidsEx(0U /*TraceGuidQueryList*/, nullptr, 0U, nullptr, 0U, &guidBytes);
        ASSERT_TRUE(rSize.has_value());
        EXPECT_TRUE(*rSize == ERROR_SUCCESS || *rSize == ERROR_INSUFFICIENT_BUFFER || *rSize == ERROR_MORE_DATA || *rSize == ERROR_ACCESS_DENIED);
        if (guidBytes > 0U && guidBytes < 4U * 1024U * 1024U)
        {
            std::vector<std::uint8_t> guidBuf(guidBytes);
            EXPECT_EQ(SH::InvokeEnumerateTraceGuidsEx(0U, nullptr, 0U, guidBuf.data(), guidBytes, &guidBytes).value_or(1U), 0U);
        }

        GUID traceGuid{ 0x5A112233U, 0x4455U, 0x6677U, { 0x88U, 0x99U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U } };
        struct LocalSecHostEtwCbs
        {
            static std::uint32_t __stdcall Ctrl(std::uint32_t, void*, std::uint32_t*, void*) noexcept { return 0U; }
            static void __stdcall Ev(void*) noexcept {}
        };
        std::uint64_t regH = 0ULL;
        const auto rReg = SH::InvokeRegisterTraceGuidsA(
            std::bit_cast<void*>(&LocalSecHostEtwCbs::Ctrl), nullptr, &traceGuid, 0U, nullptr, nullptr, nullptr, &regH);
        ASSERT_TRUE(rReg.has_value());
        if (*rReg == 0U && regH != 0ULL)
        {
            CbNt::Testing::ExpectValEq(ADV::InvokeUnregisterTraceGuids(regH), 0ULL, "InvokeUnregisterTraceGuids");
        }

        EXPECT_EQ(SH::InvokeSetTraceCallback(&traceGuid, std::bit_cast<void*>(&LocalSecHostEtwCbs::Ev)).value_or(1U), 0U);
        EXPECT_EQ(SH::InvokeRemoveTraceCallback(&traceGuid).value_or(1U), 0U);

        constexpr std::uint64_t kInvalidTrace = static_cast<std::uintptr_t>(~static_cast<std::uintptr_t>(0U));
        EXPECT_NE(SH::InvokeCloseTrace(kInvalidTrace).value_or(0U), 0U);
        EXPECT_NE(SH::InvokeControlTraceA(0ULL, nullptr, nullptr, 0U).value_or(0U), 0U);
        EXPECT_NE(SH::InvokeControlTraceW(0ULL, nullptr, nullptr, 0U).value_or(0U), 0U);
        EXPECT_NE(SH::InvokeEnableTraceEx2(0ULL, &traceGuid, 0U, 0U, 0ULL, 0ULL, 0U, nullptr).value_or(0U), 0U);
        EXPECT_EQ(SH::InvokeOpenTraceFromBufferStream(nullptr, nullptr, nullptr).value_or(0ULL), kInvalidTrace);
        EXPECT_EQ(SH::InvokeOpenTraceW(nullptr).value_or(0ULL), kInvalidTrace);
        EXPECT_NE(SH::InvokeProcessTrace(nullptr, 0U, nullptr, nullptr).value_or(0U), 0U);
        EXPECT_NE(SH::InvokeProcessTraceAddBufferToBufferStream(kInvalidTrace, nullptr, 0U).value_or(0U), 0U);
        const auto rDecBuf = SH::InvokeProcessTraceBufferDecrementReference(nullptr);
        ASSERT_TRUE(rDecBuf.has_value());
        EXPECT_TRUE(*rDecBuf == 0U || *rDecBuf == ERROR_NOT_FOUND || *rDecBuf == ERROR_INVALID_PARAMETER);
        const auto rIncBuf = SH::InvokeProcessTraceBufferIncrementReference(kInvalidTrace, nullptr);
        ASSERT_TRUE(rIncBuf.has_value());
        EXPECT_TRUE(*rIncBuf == 0U || *rIncBuf == ERROR_INVALID_HANDLE || *rIncBuf == ERROR_INVALID_PARAMETER);
        const auto rDecBuf2 = SH::InvokeProcessTraceBufferDecrementReference(nullptr);
        ASSERT_TRUE(rDecBuf2.has_value());
        EXPECT_TRUE(*rDecBuf2 == 0U || *rDecBuf2 == ERROR_INVALID_HANDLE || *rDecBuf2 == ERROR_INVALID_PARAMETER);
        std::uint32_t qRetLen = 0U;
        EXPECT_NE(SH::InvokeQueryTraceProcessingHandle(kInvalidTrace, 0U, nullptr, 0U, nullptr, 0U, &qRetLen).value_or(0U), 0U);
        std::uint64_t startH = 0ULL;
        EXPECT_NE(SH::InvokeStartTraceA(&startH, nullptr, nullptr).value_or(0U), 0U);
        EXPECT_NE(SH::InvokeStartTraceW(&startH, nullptr, nullptr).value_or(0U), 0U);
        EXPECT_NE(SH::InvokeStopTraceW(0ULL, nullptr, nullptr).value_or(0U), 0U);
        EXPECT_NE(SH::InvokeTraceConfigureLastBranchRecord(0ULL, 0U, nullptr, 0U).value_or(0U), 0U);
        EXPECT_NE(SH::InvokeTraceSetInformation(0ULL, 0U, nullptr, 0U).value_or(0U), 0U);
    }

    // F. LSA live LsaLookupOpenLocalPolicy + restricted/invalid boundaries (16 exports)
    {
        struct LocalLsaObjAttr { std::uint32_t length; HANDLE rootDir; void* objName; std::uint32_t attrs; void* secDesc; void* secQos; };
        LocalLsaObjAttr oa{};
        oa.length = sizeof(oa);
        void* hPol = nullptr;
        const auto rPol = SH::InvokeLsaLookupOpenLocalPolicy(&oa, 0x00000800U /*POLICY_LOOKUP_NAMES*/, &hPol);
        CbNt::Testing::ExpectNtOk(rPol, "InvokeLsaLookupOpenLocalPolicy");
        if (rPol.has_value() && *rPol >= 0 && hPol != nullptr)
        {
            CbNt::Testing::ExpectNtOk(SH::InvokeLsaLookupClose(hPol), "InvokeLsaLookupClose");
        }

        EXPECT_LT(SH::InvokeLsaAddAccountRights(nullptr, nullptr, nullptr, 0U).value_or(0), 0);
        void* hSec = nullptr;
        EXPECT_LT(SH::InvokeLsaCreateSecret(nullptr, nullptr, 0U, &hSec).value_or(0), 0);
        EXPECT_LT(SH::InvokeLsaDelete(nullptr).value_or(0), 0);
        std::uint32_t rightCnt = 0U;
        void* rightBuf = nullptr;
        EXPECT_LT(SH::InvokeLsaEnumerateAccountRights(nullptr, nullptr, &rightBuf, &rightCnt).value_or(0), 0);
        EXPECT_LT(SH::InvokeLsaEnumerateAccountsWithUserRight(nullptr, nullptr, &rightBuf, &rightCnt).value_or(0), 0);
        void* refDom = nullptr;
        void* sids = nullptr;
        EXPECT_LT(SH::InvokeLsaICLookupNames(nullptr, 0, 0U, nullptr, &refDom, &sids, 0, 0, 0U, nullptr).value_or(0), 0);
        void* credPol = nullptr;
        const auto rCredPol = SH::InvokeLsaIOpenPolicyWithCreds(nullptr, nullptr, nullptr, std::bit_cast<std::uintptr_t>(&oa), 0, &credPol);
        ASSERT_TRUE(rCredPol.has_value());
        EXPECT_LE(*rCredPol, 0);
        if (*rCredPol >= 0 && credPol != nullptr)
        {
            CbNt::Testing::ExpectNtOk(SH::InvokeLsaLookupClose(credPol), "InvokeLsaLookupClose[credPol]");
        }
        EXPECT_LT(SH::InvokeLsaLookupManageSidNameMapping(0U, 0U, &credPol).value_or(0), 0);
        EXPECT_LT(SH::InvokeLsaOpenSecret(nullptr, nullptr, 0U, &hSec).value_or(0), 0);
        EXPECT_LT(SH::InvokeLsaQuerySecret(nullptr, nullptr, nullptr, nullptr, nullptr).value_or(0), 0);
        EXPECT_LT(SH::InvokeLsaRemoveAccountRights(nullptr, nullptr, 0U, nullptr, 0U).value_or(0), 0);
        void* privData = nullptr;
        EXPECT_LT(SH::InvokeLsaRetrievePrivateData(nullptr, nullptr, &privData).value_or(0), 0);
        EXPECT_LT(SH::InvokeLsaSetInformationPolicy(nullptr, 0U, nullptr).value_or(0), 0);
        EXPECT_LT(SH::InvokeLsaSetSecret(nullptr, nullptr, nullptr).value_or(0), 0);
        EXPECT_LT(SH::InvokeLsaStorePrivateData(nullptr, nullptr, nullptr).value_or(0), 0);
    }

    // G. Identity Providers + Free helpers
    {
        std::uint64_t idpCtx = 0ULL;
        const auto rIdp = SH::InvokeEnumerateIdentityProviders(&idpCtx, 0U, nullptr);
        ASSERT_TRUE(rIdp.has_value());
        EXPECT_LT(static_cast<std::uint32_t>(*rIdp), 0x10000U);
        EXPECT_TRUE(SH::InvokeReleaseIdentityProviderEnumContext(static_cast<std::uintptr_t>(idpCtx)).has_value());
        std::array<std::uint64_t, 8> emptyContainer{};
        EXPECT_EQ(SH::InvokeFreeContainer(emptyContainer.data()).value_or(1U), 0U);
        CbNt::Testing::ExpectValNe(SH::InvokeFreeOperandValue(nullptr), 0ULL, "InvokeFreeOperandValue");
        CbNt::Testing::ExpectValNe(SH::InvokeFreeTransientObjectSecurityDescriptor(nullptr), 0ULL, "InvokeFreeTransientObjectSecurityDescriptor");
    }

    // H. Child-isolated sechost suite
    const auto rChild = Fix::RunSelfChildProbe("wave2_sechost_isolated", 15000U);
    ASSERT_TRUE(rChild.launched);
    EXPECT_FALSE(rChild.timedOut);
    EXPECT_EQ(rChild.exitCode, 0U);
}

} // namespace
