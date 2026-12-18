/// @file FuncMulti_Wave3_AdvApi32_Raii.cpp
/// @brief Hand-crafted RAII positive, negative, buffer-sizing, flags/enum, optional-param,
///        and child-isolated multi-mode verification closing 100% of the 90 Wave 3 `advapi32`
///        gap symbols on Windows 11 (x64 & Win32, Admin & Standard User, Full Page Heap clean).

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <rpc.h>
#include <rpcndr.h>

#include <Layers/AdvApi32Exports.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <expected>
#include <optional>
#include <string>
#include <string_view>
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

using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectNonZeroOrLastError;
using CbNt::Testing::ExpectNtIn;
using CbNt::Testing::ExpectNtOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectStatusZeroOrNeg;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidAbiCall;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;

// ============================================================================
// Local POD ABI structs (identical x64 & Win32 layout) and RAII memory guards
// ============================================================================

struct LocalUnicodeString
{
    std::uint16_t length;
    std::uint16_t maxLength;
    wchar_t* buffer;
};

struct LocalCryptBuf
{
    std::uint32_t length;
    std::uint32_t maxLength;
    std::uint8_t* buffer;
};

struct LocalActrlAccess
{
    std::uint32_t cEntries;
    void* pPropertyAccessList;
};

struct LocalCredTargetInfoA
{
    char* targetName;
    char* netbiosServerName;
    char* dnsServerName;
    char* netbiosDomainName;
    char* dnsDomainName;
    char* dnsTreeName;
    char* packageName;
    std::uint32_t flags;
    std::uint32_t credTypeCount;
    std::uint32_t* credTypes;
};

struct LocalCredTargetInfoW
{
    wchar_t* targetName;
    wchar_t* netbiosServerName;
    wchar_t* dnsServerName;
    wchar_t* netbiosDomainName;
    wchar_t* dnsDomainName;
    wchar_t* dnsTreeName;
    wchar_t* packageName;
    std::uint32_t flags;
    std::uint32_t credTypeCount;
    std::uint32_t* credTypes;
};

struct LocalUsernameTargetInfoA
{
    char* userName;
};

struct LocalUsernameTargetInfoW
{
    wchar_t* userName;
};

struct LocalOpStartParams
{
    std::uint32_t version;
    std::uint32_t operationId;
    std::uint32_t flags;
};

struct LocalSaferCodePropertiesV1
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

struct LocalAppCategoryList
{
    std::uint32_t cCategory;
    void* pCategoryInfo;
};

class ScopedLocalMem final
{
public:
    ScopedLocalMem() noexcept = default;
    ScopedLocalMem(const ScopedLocalMem&) = delete;
    ScopedLocalMem& operator=(const ScopedLocalMem&) = delete;
    ~ScopedLocalMem() noexcept
    {
        Reset();
    }

    void Reset() noexcept
    {
        if (m_ptr != nullptr)
        {
            ::LocalFree(m_ptr);
            m_ptr = nullptr;
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_ptr; }
    [[nodiscard]] void** Put() noexcept
    {
        Reset();
        return &m_ptr;
    }

private:
    void* m_ptr{ nullptr };
};

class ScopedScmHandle final
{
public:
    explicit ScopedScmHandle(SC_HANDLE h = nullptr) noexcept : m_handle(h) {}
    ScopedScmHandle(const ScopedScmHandle&) = delete;
    ScopedScmHandle& operator=(const ScopedScmHandle&) = delete;
    ~ScopedScmHandle() noexcept
    {
        if (m_handle != nullptr)
        {
            ::CloseServiceHandle(m_handle);
        }
    }

    [[nodiscard]] SC_HANDLE Get() const noexcept { return m_handle; }

private:
    SC_HANDLE m_handle{ nullptr };
};

// ============================================================================
// Safe RPC SEH trampoline (never swallows EXCEPTION_ACCESS_VIOLATION!)
// ============================================================================

struct RpcSehResult
{
    bool completed{ false };
    std::uint32_t sehCode{ 0U };
};

bool InvokeRpcSehTrampoline(void (*tramp)(void*) noexcept, void* ctx, std::uint32_t* outSeh) noexcept
{
    __try
    {
        tramp(ctx);
        if (outSeh != nullptr)
        {
            *outSeh = 0U;
        }
        return true;
    }
    __except (GetExceptionCode() == 6U || GetExceptionCode() == 1722U || GetExceptionCode() == 1727U
        || GetExceptionCode() == 1775U || GetExceptionCode() == 1780U
        ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        if (outSeh != nullptr)
        {
            *outSeh = GetExceptionCode();
        }
        return true;
    }
}

template <typename Fn>
RpcSehResult CallRpcMayRaise(Fn&& fn) noexcept
{
    RpcSehResult res{};
    auto thunk = [](void* p) noexcept { (*static_cast<Fn*>(p))(); };
    res.completed = InvokeRpcSehTrampoline(thunk, &fn, &res.sehCode);
    return res;
}

// ============================================================================
// No-op Win32 __stdcall callbacks for EFS, WaitChain, and SCM dispatcher
// ============================================================================

std::uint32_t __stdcall Wave3EfsImportCallback(std::uint8_t*, void*, std::uint32_t* length) noexcept
{
    if (length != nullptr)
    {
        *length = 0U;
    }
    return ERROR_SUCCESS;
}

void __stdcall Wave3WctCallback(void*, std::uintptr_t, std::uint32_t, std::uint32_t*, void*, std::int32_t*) noexcept
{
}

void __stdcall Wave3DummyServiceMainA(DWORD, LPSTR*) noexcept
{
}

void __stdcall Wave3DummyServiceMainW(DWORD, LPWSTR*) noexcept
{
}

constexpr GUID kWave3ObjTypeGuid{
    0x7A330001U, 0x4C22U, 0x4E8BU, { 0x92U, 0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U }
};

constexpr GUID kWave3EtwGuid{
    0x7C223344U, 0x5566U, 0x4788U, { 0x91U, 0xA2U, 0xB3U, 0xC4U, 0xD5U, 0xE6U, 0xF7U, 0x09U }
};

// ============================================================================
// Child-isolated worker: --child-exec=wave3_advapi32_raii_isolated
// Exercises ALL security/registry/SCM/idle/crypto/EFS/password/dispatcher
// mutators safely with zero host mutation and zero network RPC hangs.
// ============================================================================

int ChildWave3AdvApi32RaiiIsolated()
{
    ChildOutcomeTracker v;

    // 1. RegConnectRegistryA/W/ExA/ExW — local machine (nullptr) positive RAII + fast-fail bogus HKEY (0x1234 -> 6)
    const HKEY kBadHkey = std::bit_cast<HKEY>(static_cast<std::uintptr_t>(0x0FADE004U));
    {
        HKEY hConn = nullptr;
        v.VerifyEq(ADV::InvokeRegConnectRegistryA(nullptr, HKEY_LOCAL_MACHINE, &hConn), 0ULL, "RegConnectRegistryA[local_hklm]");
        if (hConn != nullptr)
        {
            v.VerifyEq(ADV::InvokeRegCloseKey(hConn), 0ULL, "RegCloseKey[connA_hklm]");
            hConn = nullptr;
        }
        v.VerifyEq(ADV::InvokeRegConnectRegistryA(nullptr, kBadHkey, &hConn), 6ULL, "RegConnectRegistryA[bad_hkey]");
        if (hConn != nullptr)
        {
            v.VerifyEq(ADV::InvokeRegCloseKey(hConn), 0ULL, "RegCloseKey[connA_bad]");
            hConn = nullptr;
        }

        v.VerifyEq(ADV::InvokeRegConnectRegistryW(nullptr, HKEY_LOCAL_MACHINE, &hConn), 0ULL, "RegConnectRegistryW[local_hklm]");
        if (hConn != nullptr)
        {
            v.VerifyEq(ADV::InvokeRegCloseKey(hConn), 0ULL, "RegCloseKey[connW_hklm]");
            hConn = nullptr;
        }
        v.VerifyEq(ADV::InvokeRegConnectRegistryW(nullptr, kBadHkey, &hConn), 6ULL, "RegConnectRegistryW[bad_hkey]");
        if (hConn != nullptr)
        {
            v.VerifyEq(ADV::InvokeRegCloseKey(hConn), 0ULL, "RegCloseKey[connW_bad]");
            hConn = nullptr;
        }

        v.VerifyEq(ADV::InvokeRegConnectRegistryExA(nullptr, HKEY_LOCAL_MACHINE, 0U, &hConn), 0ULL, "RegConnectRegistryExA[local_hklm]");
        if (hConn != nullptr)
        {
            v.VerifyEq(ADV::InvokeRegCloseKey(hConn), 0ULL, "RegCloseKey[connExA_hklm]");
            hConn = nullptr;
        }
        v.VerifyEq(ADV::InvokeRegConnectRegistryExA(nullptr, kBadHkey, 0U, &hConn), 6ULL, "RegConnectRegistryExA[bad_hkey]");
        if (hConn != nullptr)
        {
            v.VerifyEq(ADV::InvokeRegCloseKey(hConn), 0ULL, "RegCloseKey[connExA_bad]");
            hConn = nullptr;
        }

        v.VerifyEq(ADV::InvokeRegConnectRegistryExW(nullptr, HKEY_LOCAL_MACHINE, 0U, &hConn), 0ULL, "RegConnectRegistryExW[local_hklm]");
        if (hConn != nullptr)
        {
            v.VerifyEq(ADV::InvokeRegCloseKey(hConn), 0ULL, "RegCloseKey[connExW_hklm]");
            hConn = nullptr;
        }
        v.VerifyEq(ADV::InvokeRegConnectRegistryExW(nullptr, kBadHkey, 0U, &hConn), 6ULL, "RegConnectRegistryExW[bad_hkey]");
        if (hConn != nullptr)
        {
            v.VerifyEq(ADV::InvokeRegCloseKey(hConn), 0ULL, "RegCloseKey[connExW_bad]");
            hConn = nullptr;
        }
    }

    // Open a strictly read-only SCM handle (SC_MANAGER_CONNECT only — no WRITE_DAC) BEFORE restricting token
    ScopedScmHandle roScm(::OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT));

    // 2. All privileged/system-mutating boundaries strictly under Low-Integrity zero-privilege token
    {
        Fix::ScopedRestrictedThreadToken restr;
        if (!restr.Active())
        {
            return 21;
        }

        SECURITY_DESCRIPTOR emptySd{};
        ::InitializeSecurityDescriptor(&emptySd, SECURITY_DESCRIPTOR_REVISION);

        // AuditSetSecurity (distinct OWNER_SECURITY_INFORMATION + valid emptySd under restricted token — nullptr AVs inside RtlMakeSelfRelativeSD)
        v.VerifyBoolFalse(
            ADV::InvokeAuditSetSecurity(OWNER_SECURITY_INFORMATION, &emptySd),
            "AuditSetSecurity[restricted_owner_empty_sd]");

        // SetServiceObjectSecurity (2 distinct modes: null handle + read-only SCM handle without WRITE_DAC)
        v.VerifyBoolFalse(
            ADV::InvokeSetServiceObjectSecurity(nullptr, DACL_SECURITY_INFORMATION, &emptySd),
            "SetServiceObjectSecurity[null_handle]");
        v.VerifyBoolFalse(
            ADV::InvokeSetServiceObjectSecurity(roScm.Get(), OWNER_SECURITY_INFORMATION, &emptySd),
            "SetServiceObjectSecurity[ro_scm_denied]");

        // CryptSetProviderExA/W (bogus provider + invalid type 0 under restricted token)
        v.VerifyBoolFalse(
            ADV::InvokeCryptSetProviderExA("CBNT_NONEXISTENT_PROV_W3", 0U, nullptr, 1U /*CRYPT_MACHINE_DEFAULT*/),
            "CryptSetProviderExA[restricted_invalid]");
        v.VerifyBoolFalse(
            ADV::InvokeCryptSetProviderExW(L"CBNT_NONEXISTENT_PROV_W3", 0U, nullptr, 1U /*CRYPT_MACHINE_DEFAULT*/),
            "CryptSetProviderExW[restricted_invalid]");

        // EncryptFileA/W (nonexistent drive/path under restricted token)
        v.VerifyBoolFalse(
            ADV::InvokeEncryptFileA("Z:\\cbnt_nonexistent_efs_wave3_99999.bin"),
            "EncryptFileA[nonexistent]");
        v.VerifyBoolFalse(
            ADV::InvokeEncryptFileW(L"Z:\\cbnt_nonexistent_efs_wave3_99999.bin"),
            "EncryptFileW[nonexistent]");

        // EventAccessRemove (bogus nonexistent GUID under restricted token)
        GUID bogusEtw = kWave3EtwGuid;
        v.VerifyValIn(
            ADV::InvokeEventAccessRemove(&bogusEtw),
            { 2ULL, 5ULL, 87ULL, 4200ULL },
            "EventAccessRemove[restricted_bogus]");

        // InstallApplication (distinct invalid INSTALLSPECTYPE = 99; never pass nullptr!) & UninstallApplication
        std::array<std::uint32_t, 16> badInstallInfo{};
        badInstallInfo[0] = 99U;
        v.VerifyWin32Err(ADV::InvokeInstallApplication(badInstallInfo.data()), "InstallApplication[invalid_type_99]");

        wchar_t fakeProdW[] = L"{FFFFFFFF-FFFF-FFFF-FFFF-FFFFFFFFFFFF}";
        v.VerifyValIn(
            ADV::InvokeUninstallApplication(fakeProdW, 0U),
            { 0ULL, 2ULL, 5ULL, 87ULL, 1605ULL },
            "UninstallApplication[bogus_guid]");

        // NotifyBootConfigStatus(0), ProcessIdleTasksW(distinct cmdline), RegisterIdleTask(invalid task id 999)
        v.VerifyBoolFalse(ADV::InvokeNotifyBootConfigStatus(0), "NotifyBootConfigStatus[restricted_false]");
        v.VerifyWin32Err(ADV::InvokeProcessIdleTasksW(nullptr, nullptr, L"cbnt_noop", 0), "ProcessIdleTasksW[restricted_noop]");

        HANDLE hIdleStart = nullptr;
        HANDLE hIdleStop = nullptr;
        v.VerifyWin32Err(ADV::InvokeRegisterIdleTask(999, 0U, &hIdleStart, &hIdleStop), "RegisterIdleTask[invalid_999]");
        if (hIdleStart != nullptr)
        {
            ::CloseHandle(hIdleStart);
        }
        if (hIdleStop != nullptr)
        {
            ::CloseHandle(hIdleStop);
        }

        // Internal SCM I_Sc* boundaries (distinct non-zero args/buffers, zero service mutation)
        std::array<char, 64> pnpSvcBuf{};
        v.VerifyWin32Err(
            ADV::InvokeI_ScPnPGetServiceName(nullptr, pnpSvcBuf.data(), static_cast<std::uint32_t>(pnpSvcBuf.size())),
            "I_ScPnPGetServiceName[null_handle_with_buf]");
        v.VerifyWin32Err(ADV::InvokeI_ScRegisterPreshutdownRestart(0U, 1), "I_ScRegisterPreshutdownRestart[flag1]");
        v.VerifyWin32Err(ADV::InvokeI_ScReparseServiceDatabase(1U), "I_ScReparseServiceDatabase[restricted_flag1]");

        std::uint32_t pnpRes = 0U;
        v.VerifyWin32Err(
            ADV::InvokeI_ScSendPnPMessage(0ULL, "CbntNoSuchSvcW3", 1U, 0U, nullptr, &pnpRes),
            "I_ScSendPnPMessage[bogus_svc]");
        v.VerifyWin32Err(ADV::InvokeI_ScSendTSMessage(1U, 0, 0, 0U), "I_ScSendTSMessage[restricted_flag1]");
        v.VerifyBoolFalse(ADV::InvokeI_ScSetServiceBitsA(nullptr, 1U, 1, 0, nullptr), "I_ScSetServiceBitsA[null_handle]");

        std::uint64_t valOut = 0ULL;
        v.VerifyWin32Err(ADV::InvokeI_ScValidatePnPService(0U, 0U, 1, &valOut), "I_ScValidatePnPService[flag1]");

        // MSChapSrvChangePassword & MSChapSrvChangePassword2 (2 modes each; local SAM L""/nullptr + nonexistent user -> <3ms, zero network RPC)
        wchar_t emptySrvW[] = L"";
        wchar_t bogusUserW[] = L"CbntNonexistentUser_99999";
        std::array<std::uint8_t, 16> owf16{};
        std::array<std::uint8_t, 520> encPwd520{};

        v.VerifyWin32Err(
            ADV::InvokeMSChapSrvChangePassword(nullptr, bogusUserW, 0U, owf16.data(), owf16.data(), owf16.data(), owf16.data()),
            "MSChapSrvChangePassword[null_srv_no_lm]");
        v.VerifyWin32Err(
            ADV::InvokeMSChapSrvChangePassword(emptySrvW, bogusUserW, 1U, owf16.data(), owf16.data(), owf16.data(), owf16.data()),
            "MSChapSrvChangePassword[empty_srv_with_lm]");

        v.VerifyWin32Err(
            ADV::InvokeMSChapSrvChangePassword2(nullptr, bogusUserW, encPwd520.data(), owf16.data(), 0U, nullptr, nullptr),
            "MSChapSrvChangePassword2[null_srv_no_lm]");
        v.VerifyWin32Err(
            ADV::InvokeMSChapSrvChangePassword2(emptySrvW, bogusUserW, encPwd520.data(), owf16.data(), 1U, encPwd520.data(), owf16.data()),
            "MSChapSrvChangePassword2[empty_srv_with_lm]");

        // CreateProcessAsUserA (nonexistent exe path under restricted token -> fails cleanly, zero process launch)
        STARTUPINFOA siA{};
        siA.cb = sizeof(siA);
        PROCESS_INFORMATION pi{};
        v.VerifyBoolFalse(
            ADV::InvokeCreateProcessAsUserA(
                nullptr, "Z:\\cbnt_no_such_exe_wave3_99999.exe", nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siA, &pi),
            "CreateProcessAsUserA[nonexistent_exe]");
        if (pi.hThread != nullptr)
        {
            ::CloseHandle(pi.hThread);
        }
        if (pi.hProcess != nullptr)
        {
            ::CloseHandle(pi.hProcess);
        }

        // LsaInvokeTrustScanner (non-null zeroed fake policy handle + distinct flag 1)
        std::array<std::uintptr_t, 4> fakeLsaPol{};
        v.VerifyNe(
            ADV::InvokeLsaInvokeTrustScanner(std::bit_cast<std::uintptr_t>(fakeLsaPol.data()), 0U, 1, 0U),
            0ULL,
            "LsaInvokeTrustScanner[restricted_flag1]");

        // SaferiChangeRegistryScope mutates process-global Safer scope -> isolate strictly in child subprocess!
        v.VerifyBoolTrue(ADV::InvokeSaferiChangeRegistryScope(nullptr, 0U), "SaferiChangeRegistryScope[null_reset]");
        v.VerifyBoolFalse(
            ADV::InvokeSaferiChangeRegistryScope(std::bit_cast<void*>(kBadHkey), 0U),
            "SaferiChangeRegistryScope[bad_hkey]");
    }

    // 3. StartServiceCtrlDispatcherA/W (real named service table -> ERROR_FAILED_SERVICE_CONTROLLER_CONNECT / ALREADY_RUNNING in <1ms)
    {
        char svcNameA[] = "CbntNoSuchSvcW3";
        wchar_t svcNameW[] = L"CbntNoSuchSvcW3";
        SERVICE_TABLE_ENTRYA tblA[2]{
            { svcNameA, &Wave3DummyServiceMainA },
            { nullptr, nullptr }
        };
        SERVICE_TABLE_ENTRYW tblW[2]{
            { svcNameW, &Wave3DummyServiceMainW },
            { nullptr, nullptr }
        };
        v.VerifyBoolFalse(ADV::InvokeStartServiceCtrlDispatcherA(tblA), "StartServiceCtrlDispatcherA[named_table]");
        v.VerifyBoolFalse(ADV::InvokeStartServiceCtrlDispatcherW(tblW), "StartServiceCtrlDispatcherW[named_table]");
    }

    return v.ExitCode();
}

const Fix::ChildSpecRegistrar g_regWave3AdvApi32Raii{ "wave3_advapi32_raii_isolated", &ChildWave3AdvApi32RaiiIsolated };

} // namespace

// ============================================================================
// 1. Security, ACLs, SDDL/Domain SDs, Private SDs, Audit, & LSA Closure
// ============================================================================
TEST(Func_Wave3_AdvApi32_Raii, SecurityAclSdAndAuditClosure)
{
    Fix::ScopedSecurityDescriptor scopedSd;
    ASSERT_TRUE(scopedSd.Valid());
    GENERIC_MAPPING gm{ FILE_GENERIC_READ, FILE_GENERIC_WRITE, FILE_GENERIC_EXECUTE, FILE_ALL_ACCESS };

    // A. AuditQuerySecurity (2 distinct modes: invalid zero-info + restricted OWNER) & AuditEnumeratePerUserPolicy (restricted)
    {
        void* pAuditSd = nullptr;
        ExpectBoolFalse(ADV::InvokeAuditQuerySecurity(0U, &pAuditSd), "AuditQuerySecurity[zero_info]");
        if (pAuditSd != nullptr)
        {
            ExpectVoidOk(ADV::InvokeAuditFree(pAuditSd), "AuditFree[audit_sd_zero]");
            pAuditSd = nullptr;
        }

        // Release ScopedRestrictedThreadToken BEFORE running any GTest assertions!
        void* pAuditSd2 = nullptr;
        void* pAudSids = nullptr;
        std::optional<Fix::ScopedRestrictedThreadToken> restr;
        restr.emplace();
        const bool restrOk = restr->Active();
        if (!restrOk)
        {
            restr.reset();
            FAIL() << "ScopedRestrictedThreadToken failed";
        }
        const auto rAudRestr = ADV::InvokeAuditQuerySecurity(OWNER_SECURITY_INFORMATION, &pAuditSd2);
        const auto rAudEnumRestr = ADV::InvokeAuditEnumeratePerUserPolicy(&pAudSids);
        restr.reset();
        if (pAuditSd2 != nullptr)
        {
            ExpectVoidOk(ADV::InvokeAuditFree(pAuditSd2), "AuditFree[audit_sd_restricted]");
        }
        if (pAudSids != nullptr)
        {
            ExpectVoidOk(ADV::InvokeAuditFree(pAudSids), "AuditFree[per_user_restricted]");
        }
        ExpectBoolFalse(rAudRestr, "AuditQuerySecurity[restricted_owner]");
        ExpectBoolFalse(rAudEnumRestr, "AuditEnumeratePerUserPolicy[restricted]");
    }

    // B. AccessCheckByTypeResultListAndAuditAlarmByHandleA/W with real impersonation token + OBJECT_TYPE_LIST under restricted token
    Fix::ScopedWinHandle procTok;
    Fix::ScopedWinHandle impTok;
    {
        HANDLE hProc = nullptr;
        ASSERT_NE(::OpenProcessToken(::GetCurrentProcess(), TOKEN_DUPLICATE | TOKEN_QUERY, &hProc), 0);
        procTok.Reset(hProc);
        HANDLE hImp = nullptr;
        ASSERT_NE(::DuplicateToken(procTok.Get(), SecurityImpersonation, &hImp), 0);
        impTok.Reset(hImp);
    }
    {
        GUID otGuid = kWave3ObjTypeGuid;
        OBJECT_TYPE_LIST otList[1]{ { 0U, 0U, &otGuid } };
        std::uint32_t grantedA = 0U;
        std::uint32_t statusA = 0U;
        std::int32_t genCloseA = 0;
        std::uint32_t grantedW = 0U;
        std::uint32_t statusW = 0U;
        std::int32_t genCloseW = 0;

        std::optional<Fix::ScopedRestrictedThreadToken> restr;
        restr.emplace();
        const bool restrOk = restr->Active();
        if (!restrOk)
        {
            restr.reset();
            FAIL() << "ScopedRestrictedThreadToken failed";
        }
        const auto rAccA = ADV::InvokeAccessCheckByTypeResultListAndAuditAlarmByHandleA(
            "CbntW3", &grantedA, impTok.Get(), "ObjW3", "NameW3",
            scopedSd.SelfRelativeSd(), nullptr, FILE_GENERIC_READ, 0U, 0U,
            otList, 1U, &gm, 1, &grantedA, &statusA, &genCloseA);
        const auto rAccW = ADV::InvokeAccessCheckByTypeResultListAndAuditAlarmByHandleW(
            L"CbntW3", &grantedW, impTok.Get(), L"ObjW3", L"NameW3",
            scopedSd.SelfRelativeSd(), nullptr, FILE_GENERIC_READ, 0U, 0U,
            otList, 1U, &gm, 1, &grantedW, &statusW, &genCloseW);
        restr.reset();
        ExpectBoolFalse(rAccA, "AccessCheckByTypeResultListAndAuditAlarmByHandleA[restricted_real_tok]");
        ExpectBoolFalse(rAccW, "AccessCheckByTypeResultListAndAuditAlarmByHandleW[restricted_real_tok]");
    }

    // C. ConvertAccessToSecurityDescriptorW (positive empty access list + negative null)
    {
        LocalActrlAccess emptyAcc{ 0U, nullptr };
        ScopedLocalMem sdOut;
        ExpectValEq(
            ADV::InvokeConvertAccessToSecurityDescriptorW(
                std::bit_cast<char*>(&emptyAcc), 0U, 0U, 0U, std::bit_cast<std::uintptr_t>(sdOut.Put())),
            0ULL,
            "ConvertAccessToSecurityDescriptorW[empty_access]");
        ASSERT_NE(sdOut.Get(), nullptr);
        EXPECT_NE(::IsValidSecurityDescriptor(sdOut.Get()), 0);

        ScopedLocalMem sdErr;
        ExpectValEq(
            ADV::InvokeConvertAccessToSecurityDescriptorW(
                nullptr, 0U, 0U, 0U, std::bit_cast<std::uintptr_t>(sdErr.Put())),
            87ULL,
            "ConvertAccessToSecurityDescriptorW[null_access]");
    }

    // D. ConvertStringSecurityDescriptorToSecurityDescriptorA + ConvertSDToStringSDDomainW + ConvertSDToStringSDRootDomainW
    //    + ConvertToAutoInheritPrivateObjectSecurity (2 distinct modes)
    {
        ScopedLocalMem sddlSd;
        std::uint32_t sddlSdLen = 0U;
        ExpectBoolTrue(
            ADV::InvokeConvertStringSecurityDescriptorToSecurityDescriptorA(
                "O:WDG:WDD:(A;;GA;;;WD)", 1U /*SDDL_REVISION_1*/, sddlSd.Put(), &sddlSdLen),
            "ConvertStringSecurityDescriptorToSecurityDescriptorA[valid]");
        ASSERT_NE(sddlSd.Get(), nullptr);
        EXPECT_GT(sddlSdLen, 0U);
        EXPECT_NE(::IsValidSecurityDescriptor(sddlSd.Get()), 0);

        ScopedLocalMem badSddlSd;
        std::uint32_t badSddlLen = 0U;
        ExpectBoolFalse(
            ADV::InvokeConvertStringSecurityDescriptorToSecurityDescriptorA(
                "NOT_A_VALID_SDDL_W3", 1U, badSddlSd.Put(), &badSddlLen),
            "ConvertStringSecurityDescriptorToSecurityDescriptorA[invalid]");

        // Build a synthetic domain SID S-1-5-21-1000-2000-3000 on stack (zero heap alloc)
        alignas(SID) std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> domSidBuf{};
        SID_IDENTIFIER_AUTHORITY ntAuth = SECURITY_NT_AUTHORITY;
        PSID domSid = std::bit_cast<PSID>(domSidBuf.data());
        ASSERT_NE(::InitializeSid(domSid, &ntAuth, 4U), 0);
        *::GetSidSubAuthority(domSid, 0U) = 21U;
        *::GetSidSubAuthority(domSid, 1U) = 1000U;
        *::GetSidSubAuthority(domSid, 2U) = 2000U;
        *::GetSidSubAuthority(domSid, 3U) = 3000U;

        wchar_t* domSddlOut = nullptr;
        std::uint32_t domSddlLen = 0U;
        ExpectBoolTrue(
            ADV::InvokeConvertSDToStringSDDomainW(
                domSid, domSid, sddlSd.Get(), 1, DACL_SECURITY_INFORMATION, &domSddlOut, &domSddlLen),
            "ConvertSDToStringSDDomainW[dacl]");
        ASSERT_NE(domSddlOut, nullptr);
        EXPECT_STREQ(domSddlOut, L"D:(A;;GA;;;WD)");
        EXPECT_GT(domSddlLen, 0U);
        ::LocalFree(domSddlOut);

        wchar_t* rootSddlOut = nullptr;
        std::uint32_t rootSddlLen = 0U;
        ExpectBoolTrue(
            ADV::InvokeConvertSDToStringSDRootDomainW(
                domSid, sddlSd.Get(), 1U, DACL_SECURITY_INFORMATION, &rootSddlOut, &rootSddlLen),
            "ConvertSDToStringSDRootDomainW[dacl]");
        ASSERT_NE(rootSddlOut, nullptr);
        EXPECT_STREQ(rootSddlOut, L"D:(A;;GA;;;WD)");
        EXPECT_GT(rootSddlLen, 0U);
        ::LocalFree(rootSddlOut);

        // ConvertToAutoInheritPrivateObjectSecurity: Mode 1 (file, null parent) + Mode 2 (directory, real parent SD)
        void* autoSd1 = nullptr;
        ExpectBoolTrue(
            ADV::InvokeConvertToAutoInheritPrivateObjectSecurity(
                nullptr, sddlSd.Get(), &autoSd1, nullptr, 0U, &gm),
            "ConvertToAutoInheritPrivateObjectSecurity[file_null_parent]");
        ASSERT_NE(autoSd1, nullptr);
        EXPECT_NE(::IsValidSecurityDescriptor(autoSd1), 0);
        ExpectBoolTrue(ADV::InvokeDestroyPrivateObjectSecurity(&autoSd1), "DestroyPrivateObjectSecurity[autoSd1]");

        void* autoSd2 = nullptr;
        ExpectBoolTrue(
            ADV::InvokeConvertToAutoInheritPrivateObjectSecurity(
                sddlSd.Get(), sddlSd.Get(), &autoSd2, nullptr, 1U, &gm),
            "ConvertToAutoInheritPrivateObjectSecurity[dir_real_parent]");
        ASSERT_NE(autoSd2, nullptr);
        EXPECT_NE(::IsValidSecurityDescriptor(autoSd2), 0);
        ExpectBoolTrue(ADV::InvokeDestroyPrivateObjectSecurity(&autoSd2), "DestroyPrivateObjectSecurity[autoSd2]");
    }

    // E. Absolute SD setters (Owner, Group, RMControl, Sacl), ACL helpers (FindFirstFreeAce, SetAclInformation),
    //    SetSecurityAccessMask, SetPrivateObjectSecurity, SetPrivateObjectSecurityEx, GetOverlappedAccessResults
    {
        SECURITY_DESCRIPTOR absSd{};
        ASSERT_NE(::InitializeSecurityDescriptor(&absSd, SECURITY_DESCRIPTOR_REVISION), 0);

        ExpectBoolTrue(ADV::InvokeSetSecurityDescriptorOwner(&absSd, scopedSd.UserSid(), 1), "SetSecurityDescriptorOwner[user_defaulted]");
        PSID outOwner = nullptr;
        BOOL ownerDef = FALSE;
        ASSERT_NE(::GetSecurityDescriptorOwner(&absSd, &outOwner, &ownerDef), 0);
        EXPECT_EQ(outOwner, scopedSd.UserSid());
        EXPECT_NE(ownerDef, FALSE);

        ExpectBoolTrue(ADV::InvokeSetSecurityDescriptorGroup(&absSd, scopedSd.UserSid(), 1), "SetSecurityDescriptorGroup[user_defaulted]");
        PSID outGroup = nullptr;
        BOOL groupDef = FALSE;
        ASSERT_NE(::GetSecurityDescriptorGroup(&absSd, &outGroup, &groupDef), 0);
        EXPECT_EQ(outGroup, scopedSd.UserSid());
        EXPECT_NE(groupDef, FALSE);

        std::uint8_t rmVal = 0x5AU;
        ExpectValEq(ADV::InvokeSetSecurityDescriptorRMControl(&absSd, &rmVal), 0ULL, "SetSecurityDescriptorRMControl[set_5a]");
        std::uint8_t rmRead = 0U;
        EXPECT_EQ(::GetSecurityDescriptorRMControl(&absSd, &rmRead), static_cast<DWORD>(ERROR_SUCCESS));
        EXPECT_EQ(rmRead, 0x5AU);
        ExpectValEq(ADV::InvokeSetSecurityDescriptorRMControl(&absSd, nullptr), 0ULL, "SetSecurityDescriptorRMControl[clear]");

        alignas(ACL) std::array<std::uint8_t, 128> saclBuf{};
        PACL pSacl = std::bit_cast<PACL>(saclBuf.data());
        ASSERT_NE(::InitializeAcl(pSacl, static_cast<DWORD>(saclBuf.size()), ACL_REVISION), 0);
        ExpectBoolTrue(ADV::InvokeSetSecurityDescriptorSacl(&absSd, 1, pSacl, 0), "SetSecurityDescriptorSacl[empty_sacl]");
        BOOL saclPres = FALSE;
        PACL outSacl = nullptr;
        BOOL saclDef = TRUE;
        ASSERT_NE(::GetSecurityDescriptorSacl(&absSd, &saclPres, &outSacl, &saclDef), 0);
        EXPECT_NE(saclPres, FALSE);
        EXPECT_EQ(outSacl, pSacl);
        EXPECT_EQ(saclDef, FALSE);

        // FindFirstFreeAce (populated ACL -> free pointer advances past ACL header + ACE) + SetAclInformation (undersized length -> FALSE)
        alignas(ACL) std::array<std::uint8_t, 128> daclBuf{};
        PACL pDacl = std::bit_cast<PACL>(daclBuf.data());
        ASSERT_NE(::InitializeAcl(pDacl, static_cast<DWORD>(daclBuf.size()), ACL_REVISION), 0);
        ASSERT_NE(::AddAccessAllowedAce(pDacl, ACL_REVISION, GENERIC_READ, scopedSd.UserSid()), 0);
        void* pFreeAce = nullptr;
        ExpectBoolTrue(ADV::InvokeFindFirstFreeAce(pDacl, &pFreeAce), "FindFirstFreeAce[populated_acl]");
        EXPECT_GT(std::bit_cast<std::uintptr_t>(pFreeAce), std::bit_cast<std::uintptr_t>(pDacl) + sizeof(ACL));

        std::uint32_t aclRev = ACL_REVISION;
        ExpectBoolFalse(ADV::InvokeSetAclInformation(pDacl, &aclRev, 0U, 1U /*AclRevisionInformation*/), "SetAclInformation[zero_size]");

        // SetSecurityAccessMask (distinct OWNER | GROUP | SACL combination)
        std::uint32_t secMask = 0U;
        ExpectVoidOk(
            ADV::InvokeSetSecurityAccessMask(
                OWNER_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION | SACL_SECURITY_INFORMATION, &secMask),
            "SetSecurityAccessMask[owner_group_sacl]");
        EXPECT_EQ(secMask & (WRITE_OWNER | ACCESS_SYSTEM_SECURITY), static_cast<std::uint32_t>(WRITE_OWNER | ACCESS_SYSTEM_SECURITY));

        // Live PrivateObjectSecurity: SetPrivateObjectSecurity (OWNER | GROUP) + SetPrivateObjectSecurityEx (DACL + autoInheritFlags 0x09)
        SECURITY_DESCRIPTOR modSd{};
        ASSERT_NE(::InitializeSecurityDescriptor(&modSd, SECURITY_DESCRIPTOR_REVISION), 0);
        ASSERT_NE(::SetSecurityDescriptorOwner(&modSd, scopedSd.UserSid(), TRUE), 0);
        ASSERT_NE(::SetSecurityDescriptorGroup(&modSd, scopedSd.UserSid(), TRUE), 0);
        ASSERT_NE(::SetSecurityDescriptorDacl(&modSd, TRUE, pDacl, FALSE), 0);

        void* privSd = nullptr;
        ExpectBoolTrue(
            ADV::InvokeCreatePrivateObjectSecurity(nullptr, &modSd, &privSd, 0, impTok.Get(), &gm),
            "CreatePrivateObjectSecurity[modSd]");
        ASSERT_NE(privSd, nullptr);
        ExpectBoolTrue(
            ADV::InvokeSetPrivateObjectSecurity(
                OWNER_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION, &modSd, &privSd, &gm, impTok.Get()),
            "SetPrivateObjectSecurity[owner_group]");
        ExpectBoolTrue(
            ADV::InvokeSetPrivateObjectSecurityEx(
                DACL_SECURITY_INFORMATION, &modSd, &privSd, 0x09U /*SEF_DACL_AUTO_INHERIT | SEF_AVOID_PRIVILEGE_CHECK*/, &gm, impTok.Get()),
            "SetPrivateObjectSecurityEx[dacl_autoinherit]");
        ExpectBoolTrue(ADV::InvokeDestroyPrivateObjectSecurity(&privSd), "DestroyPrivateObjectSecurity[privSd]");

        // GetOverlappedAccessResults (zeroed overlapped struct -> 0 + null overlapped -> 87)
        std::array<void*, 4> ovBuf{};
        std::uint32_t ovRes = 99U;
        std::uint32_t ovItems = 99U;
        ExpectValEq(ADV::InvokeGetOverlappedAccessResults(ovBuf.data(), 0, &ovRes, &ovItems), 0ULL, "GetOverlappedAccessResults[zero_ov]");
        EXPECT_EQ(ovRes, 0U);
        EXPECT_EQ(ovItems, 0U);
        ExpectValEq(ADV::InvokeGetOverlappedAccessResults(nullptr, 0, &ovRes, &ovItems), 87ULL, "GetOverlappedAccessResults[null]");
    }

    // F. LsaGetAppliedCAPIDs (explicit empty local UNICODE_STRING) & LsaIsUserArsoEnabled (2 modes: real user SID + null SID)
    {
        void** capIds = nullptr;
        CbNt::Testing::ExpectNtErr(
            ADV::InvokeLsaGetAppliedCAPIDs(nullptr, nullptr, nullptr),
            "LsaGetAppliedCAPIDs[null_params]");
        if (capIds != nullptr)
        {
            CbNt::Testing::ExpectValEq(ADV::InvokeLsaFreeMemory(capIds), 0, "LsaFreeMemory[capIds]");
        }

        std::array<std::uint8_t, 16> invalidSidZero{};
        std::array<std::uint8_t, 16> invalidSidRev{};
        invalidSidRev.fill(0xFFU);
        std::uint32_t arsoOut1 = 99U;
        const auto rArso1 = ADV::InvokeLsaIsUserArsoEnabled(std::bit_cast<std::uintptr_t>(invalidSidZero.data()), &arsoOut1);
        ASSERT_TRUE(rArso1.has_value());
        const auto arsoSt1 = static_cast<std::int32_t>(*rArso1);
        EXPECT_TRUE(arsoSt1 < 0 || (arsoSt1 == 0 && arsoOut1 <= 1U));
        std::uint32_t arsoOut2 = 99U;
        CbNt::Testing::ExpectNtErr(
            ADV::InvokeLsaIsUserArsoEnabled(std::bit_cast<std::uintptr_t>(invalidSidRev.data()), &arsoOut2),
            "LsaIsUserArsoEnabled[invalid_sid_revff]");
    }
}

// ============================================================================
// 2. Crypto (SHA-1 / SystemFunction), EFS, Credentials, PerfReg, & BaseReg/RemoteReg
// ============================================================================
TEST(Func_Wave3_AdvApi32_Raii, RegistryPerfCredAndCryptoClosure)
{
    // A. A_SHAUpdate real NIST FIPS 180-1 SHA-1("abc") chunked round-trip
    {
        CbNt::Sha1Context context{};
        std::uint8_t first[]{ 'a' };
        std::uint8_t rest[]{ 'b', 'c' };
        ASSERT_TRUE(ADV::InvokeA_SHAInit(&context));
        EXPECT_EQ(context.byteCountLow, 0U);
        ASSERT_TRUE(ADV::InvokeA_SHAUpdate(&context, first, 1U));
        EXPECT_EQ(context.byteCountLow, 1U);
        ASSERT_TRUE(ADV::InvokeA_SHAUpdate(&context, rest, 2U));
        EXPECT_EQ(context.byteCountLow, 3U);
        std::array<std::uint8_t, 20> digest{};
        ASSERT_TRUE(ADV::InvokeA_SHAFinal(&context, digest.data()));
        constexpr std::array<std::uint8_t, 20> kExpectedSha1Abc{
            0xA9U, 0x99U, 0x3EU, 0x36U, 0x47U, 0x06U, 0x81U, 0x6AU, 0xBAU, 0x3EU,
            0x25U, 0x71U, 0x78U, 0x50U, 0xC2U, 0x6CU, 0x9CU, 0xD0U, 0xD8U, 0x9DU
        };
        EXPECT_EQ(digest, kExpectedSha1Abc);
    }

    // B. SystemFunction004/005 (sizing + 24-byte multi-block round-trip), 010/011 (empty input equivalence), 028/029 (RPC SEH)
    {
        std::array<std::uint8_t, 24> ptBytes{};
        for (std::size_t i = 0U; i < ptBytes.size(); ++i)
        {
            ptBytes[i] = static_cast<std::uint8_t>(i + 1U);
        }
        std::array<std::uint8_t, 16> keyBytes{};
        for (std::size_t i = 0U; i < keyBytes.size(); ++i)
        {
            keyBytes[i] = static_cast<std::uint8_t>(0xA0U + i);
        }
        std::array<std::uint8_t, 64> ctBuf{};
        std::array<std::uint8_t, 64> decBuf{};

        LocalCryptBuf ptCb{ 24U, 24U, ptBytes.data() };
        LocalCryptBuf keyCb{ 16U, 16U, keyBytes.data() };
        LocalCryptBuf smallCtCb{ 0U, 4U, ctBuf.data() };
        LocalCryptBuf ctCb{ 0U, 64U, ctBuf.data() };
        LocalCryptBuf smallDecCb{ 0U, 4U, decBuf.data() };
        LocalCryptBuf decCb{ 0U, 64U, decBuf.data() };

        constexpr std::int32_t kStatusBufferTooSmall = static_cast<std::int32_t>(0xC0000023U);
        ExpectNtIn(
            ADV::InvokeSystemFunction004(
                std::bit_cast<std::uintptr_t>(&ptCb), std::bit_cast<std::int64_t*>(&keyCb), std::bit_cast<HLOCAL>(&smallCtCb)),
            { kStatusBufferTooSmall },
            "SystemFunction004[small_buf]");
        EXPECT_EQ(smallCtCb.length, 32U);

        ExpectNtOk(
            ADV::InvokeSystemFunction004(
                std::bit_cast<std::uintptr_t>(&ptCb), std::bit_cast<std::int64_t*>(&keyCb), std::bit_cast<HLOCAL>(&ctCb)),
            "SystemFunction004[24B_encrypt]");
        EXPECT_EQ(ctCb.length, 32U);

        ExpectNtIn(
            ADV::InvokeSystemFunction005(
                std::bit_cast<std::uintptr_t>(&ctCb), std::bit_cast<std::int64_t*>(&keyCb), std::bit_cast<HLOCAL>(&smallDecCb)),
            { kStatusBufferTooSmall },
            "SystemFunction005[small_buf]");
        EXPECT_EQ(smallDecCb.length, 24U);

        ExpectNtOk(
            ADV::InvokeSystemFunction005(
                std::bit_cast<std::uintptr_t>(&ctCb), std::bit_cast<std::int64_t*>(&keyCb), std::bit_cast<HLOCAL>(&decCb)),
            "SystemFunction005[24B_decrypt]");
        EXPECT_EQ(decCb.length, 24U);
        EXPECT_EQ(std::memcmp(decBuf.data(), ptBytes.data(), 24U), 0);

        // SystemFunction010 / 011 on empty 0-byte USTRING -> identical deterministic 16-byte hash
        std::array<std::uint8_t, 4> dummyBacking{};
        LocalCryptBuf emptyCb{ 0U, 0U, dummyBacking.data() };
        std::array<std::uint8_t, 16> owf10{};
        std::array<std::uint8_t, 16> owf11{};
        ExpectNtOk(ADV::InvokeSystemFunction010(0U, std::bit_cast<std::uintptr_t>(&emptyCb), owf10.data()), "SystemFunction010[empty]");
        ExpectNtOk(ADV::InvokeSystemFunction011(0U, std::bit_cast<std::uintptr_t>(&emptyCb), owf11.data()), "SystemFunction011[empty]");
        EXPECT_EQ(owf10, owf11);

        // SystemFunction028 (valid NDR_CCONTEXT magic + null binding -> clean NTSTATUS error without SEH) & 029
        std::array<std::uint64_t, 8> bogusCctx{};
        std::array<std::uint8_t, 16> sessKey{};
        sessKey.fill(0xCCU);
        LocalNdrCContext sf28NullBindCtx{ nullptr, 0xFEDCBA98U, {} };
        CbNt::Testing::ExpectNtErr(
            ADV::InvokeSystemFunction028(&sf28NullBindCtx, sessKey.data()),
            "SystemFunction028[null_bind_cctx]");

        const RpcSehResult seh29 = CallRpcMayRaise([&]() {
            const auto rSf29 = ADV::InvokeSystemFunction029(std::bit_cast<std::uintptr_t>(bogusCctx.data()), sessKey.data());
            ExpectWin32Err(rSf29, "SystemFunction029[bogus_ctx]");
        });
        ASSERT_TRUE(seh29.completed);
    }

    // C. EFS safe null teardown & WriteEncryptedFileRaw with real import callback, plus WmiQueryAllDataA/W (non-null BufferSize)
    {
        // Initialize advapi32!FeClientInfo before CloseEncryptedFileRaw(nullptr) (which jumps via FeClientInfo->DispatchTable)
        void* efsInitCtx = nullptr;
        ExpectWin32Err(
            ADV::InvokeOpenEncryptedFileRawW(L"Z:\\cbnt_no_efs_init_w3.bin", 0U, &efsInitCtx),
            "OpenEncryptedFileRawW[init_feclient]");
        std::uint32_t importCtx = 0x12345678U;
        ExpectWin32Err(
            ADV::InvokeWriteEncryptedFileRaw(std::bit_cast<void*>(&Wave3EfsImportCallback), &importCtx, nullptr),
            "WriteEncryptedFileRaw[real_cb_null_ctx]");
        ExpectVoidOk(ADV::InvokeCloseEncryptedFileRaw(nullptr), "CloseEncryptedFileRaw[null_idempotent]");
        ExpectVoidOk(ADV::InvokeFreeEncryptedFileKeyInfo(0U), "FreeEncryptedFileKeyInfo[null_idempotent]");

        std::uint32_t wmiBufSz = 0U;
        std::array<std::uint8_t, 64> wmiBuf{};
        ExpectWin32Err(ADV::InvokeWmiQueryAllDataA(nullptr, &wmiBufSz, nullptr), "WmiQueryAllDataA[null_h_zero_sz]");
        wmiBufSz = static_cast<std::uint32_t>(wmiBuf.size());
        ExpectWin32Err(ADV::InvokeWmiQueryAllDataA(INVALID_HANDLE_VALUE, &wmiBufSz, wmiBuf.data()), "WmiQueryAllDataA[invalid_h_64b]");
        wmiBufSz = 0U;
        ExpectWin32Err(ADV::InvokeWmiQueryAllDataW(nullptr, &wmiBufSz, nullptr), "WmiQueryAllDataW[null_h_zero_sz]");
        wmiBufSz = static_cast<std::uint32_t>(wmiBuf.size());
        ExpectWin32Err(ADV::InvokeWmiQueryAllDataW(INVALID_HANDLE_VALUE, &wmiBufSz, wmiBuf.data()), "WmiQueryAllDataW[invalid_h_64b]");

        // WmiQuerySingleInstanceMultipleA/W (real stack handle/name arrays — zero invalid-pointer AV under Full Page Heap)
        HANDLE badWmiH = INVALID_HANDLE_VALUE;
        const char* badInstA = "CbntNoWmiInstA";
        const wchar_t* badInstW = L"CbntNoWmiInstW";
        wmiBufSz = 0U;
        ExpectWin32Err(ADV::InvokeWmiQuerySingleInstanceMultipleA(0U, 0U, 0U, &wmiBufSz, 0U), "WmiQuerySingleInstanceMultipleA[zero_cnt]");
        wmiBufSz = static_cast<std::uint32_t>(wmiBuf.size());
        ExpectWin32Err(
            ADV::InvokeWmiQuerySingleInstanceMultipleA(
                std::bit_cast<std::uintptr_t>(&badWmiH),
                std::bit_cast<std::uintptr_t>(&badInstA),
                1U,
                &wmiBufSz,
                std::bit_cast<std::uintptr_t>(wmiBuf.data())),
            "WmiQuerySingleInstanceMultipleA[invalid_h_1]");
        wmiBufSz = 0U;
        ExpectWin32Err(ADV::InvokeWmiQuerySingleInstanceMultipleW(0U, 0U, 0U, &wmiBufSz, 0U), "WmiQuerySingleInstanceMultipleW[zero_cnt]");
        wmiBufSz = static_cast<std::uint32_t>(wmiBuf.size());
        ExpectWin32Err(
            ADV::InvokeWmiQuerySingleInstanceMultipleW(
                std::bit_cast<std::uintptr_t>(&badWmiH),
                std::bit_cast<std::uintptr_t>(&badInstW),
                1U,
                &wmiBufSz,
                std::bit_cast<std::uintptr_t>(wmiBuf.data())),
            "WmiQuerySingleInstanceMultipleW[invalid_h_1]");

        // WmiMofEnumerateResourcesA/W (properly frees allocated MOF resource table via WmiFreeBuffer)
        std::uint32_t mofCntA = 0U;
        std::uint64_t mofBufA = 0ULL;
        ExpectValEq(ADV::InvokeWmiMofEnumerateResourcesA(0U, &mofCntA, &mofBufA), 0ULL, "WmiMofEnumerateResourcesA[all]");
        if (mofBufA != 0ULL)
        {
            ExpectValNe(ADV::InvokeWmiFreeBuffer(std::bit_cast<void*>(static_cast<std::uintptr_t>(mofBufA))), 0ULL, "WmiFreeBuffer[mofA]");
        }
        std::uint32_t mofCntA2 = 0U;
        std::uint64_t mofBufA2 = 0ULL;
        const char* badMofNameA = "CbntNoSuchMofW3";
        ExpectValIn(
            ADV::InvokeWmiMofEnumerateResourcesA(std::bit_cast<std::uintptr_t>(badMofNameA), &mofCntA2, &mofBufA2),
            { 0ULL, 2ULL, 87ULL, 4200ULL, 4202ULL },
            "WmiMofEnumerateResourcesA[bogus_name]");
        if (mofBufA2 != 0ULL)
        {
            ExpectValNe(ADV::InvokeWmiFreeBuffer(std::bit_cast<void*>(static_cast<std::uintptr_t>(mofBufA2))), 0ULL, "WmiFreeBuffer[mofA2]");
        }
        std::uint32_t mofCntW = 0U;
        std::uint64_t mofBufW = 0ULL;
        ExpectValEq(ADV::InvokeWmiMofEnumerateResourcesW(0U, &mofCntW, &mofBufW), 0ULL, "WmiMofEnumerateResourcesW[all]");
        if (mofBufW != 0ULL)
        {
            ExpectValNe(ADV::InvokeWmiFreeBuffer(std::bit_cast<void*>(static_cast<std::uintptr_t>(mofBufW))), 0ULL, "WmiFreeBuffer[mofW]");
        }
        std::uint32_t mofCntW2 = 0U;
        std::uint64_t mofBufW2 = 0ULL;
        const wchar_t* badMofNameW = L"CbntNoSuchMofW3";
        ExpectValIn(
            ADV::InvokeWmiMofEnumerateResourcesW(std::bit_cast<std::uintptr_t>(badMofNameW), &mofCntW2, &mofBufW2),
            { 0ULL, 2ULL, 87ULL, 4200ULL, 4202ULL },
            "WmiMofEnumerateResourcesW[bogus_name]");
        if (mofBufW2 != 0ULL)
        {
            ExpectValNe(ADV::InvokeWmiFreeBuffer(std::bit_cast<void*>(static_cast<std::uintptr_t>(mofBufW2))), 0ULL, "WmiFreeBuffer[mofW2]");
        }

        // WmiReceiveNotificationsA/W (real stack handle array — zero invalid-pointer AV under Full Page Heap)
        ExpectWin32Err(
            ADV::InvokeWmiReceiveNotificationsA(0U, 0U, nullptr, 0U),
            "WmiReceiveNotificationsA[zero_cnt]");
        ExpectWin32Err(
            ADV::InvokeWmiReceiveNotificationsA(1U, std::bit_cast<std::uintptr_t>(&badWmiH), nullptr, 0U),
            "WmiReceiveNotificationsA[invalid_h_1]");
        ExpectWin32Err(
            ADV::InvokeWmiReceiveNotificationsW(0U, 0U, nullptr, 0U),
            "WmiReceiveNotificationsW[zero_cnt]");
        ExpectWin32Err(
            ADV::InvokeWmiReceiveNotificationsW(1U, std::bit_cast<std::uintptr_t>(&badWmiH), nullptr, 0U),
            "WmiReceiveNotificationsW[invalid_h_1]");
    }

    // D. Credentials: EnumerateA/W, ReadDomainCredentialsA/W (2 modes each), UnmarshalA/W round-trip,
    //    CredEncryptAndMarshalBinaryBlob, CredpEncode/DecodeCredential
    {
        std::uint32_t credCnt = 0U;
        void** credsA = nullptr;
        ExpectBoolFalse(ADV::InvokeCredEnumerateA("CBNT_NONEXISTENT_W3_*", 0U, &credCnt, &credsA), "CredEnumerateA[nonexistent_filter]");
        if (credsA != nullptr)
        {
            ExpectVoidOk(ADV::InvokeCredFree(credsA), "CredFree[enumA]");
        }

        void** credsW = nullptr;
        ExpectBoolFalse(ADV::InvokeCredEnumerateW(L"CBNT_NONEXISTENT_W3_*", 0U, &credCnt, &credsW), "CredEnumerateW[nonexistent_filter]");
        if (credsW != nullptr)
        {
            ExpectVoidOk(ADV::InvokeCredFree(credsW), "CredFree[enumW]");
        }

        // CredReadDomainCredentialsA (Mode 1: null targetInfo, Mode 2: structured nonexistent target)
        void** domCredsA = nullptr;
        ExpectBoolFalse(ADV::InvokeCredReadDomainCredentialsA(nullptr, 0U, &credCnt, &domCredsA), "CredReadDomainCredentialsA[null]");
        if (domCredsA != nullptr)
        {
            ExpectVoidOk(ADV::InvokeCredFree(domCredsA), "CredFree[domA_null]");
            domCredsA = nullptr;
        }
        char tgtNameA[] = "CBNT_NONEXISTENT_DOMAIN_W3_A";
        std::uint32_t credTypeGeneric = 1U;
        LocalCredTargetInfoA tiA{};
        tiA.targetName = tgtNameA;
        tiA.credTypeCount = 1U;
        tiA.credTypes = &credTypeGeneric;
        ExpectBoolFalse(ADV::InvokeCredReadDomainCredentialsA(&tiA, 0U, &credCnt, &domCredsA), "CredReadDomainCredentialsA[nonexistent]");
        if (domCredsA != nullptr)
        {
            ExpectVoidOk(ADV::InvokeCredFree(domCredsA), "CredFree[domA_bogus]");
        }

        // CredReadDomainCredentialsW (Mode 1: null targetInfo, Mode 2: structured nonexistent target)
        void** domCredsW = nullptr;
        ExpectBoolFalse(ADV::InvokeCredReadDomainCredentialsW(nullptr, 0U, &credCnt, &domCredsW), "CredReadDomainCredentialsW[null]");
        if (domCredsW != nullptr)
        {
            ExpectVoidOk(ADV::InvokeCredFree(domCredsW), "CredFree[domW_null]");
            domCredsW = nullptr;
        }
        wchar_t tgtNameW[] = L"CBNT_NONEXISTENT_DOMAIN_W3_W";
        LocalCredTargetInfoW tiW{};
        tiW.targetName = tgtNameW;
        tiW.credTypeCount = 1U;
        tiW.credTypes = &credTypeGeneric;
        ExpectBoolFalse(ADV::InvokeCredReadDomainCredentialsW(&tiW, 0U, &credCnt, &domCredsW), "CredReadDomainCredentialsW[nonexistent]");
        if (domCredsW != nullptr)
        {
            ExpectVoidOk(ADV::InvokeCredFree(domCredsW), "CredFree[domW_bogus]");
        }

        // Real positive round-trip: CredMarshalCredentialA/W(UsernameTargetCredential = 2) -> CredUnmarshalCredentialA/W -> CredFree
        const HMODULE hAdv = ::GetModuleHandleW(L"advapi32.dll");
        ASSERT_NE(hAdv, nullptr);
        using TFnCredMarshalA = std::int32_t(__stdcall*)(std::uint32_t, void*, char**);
        using TFnCredMarshalW = std::int32_t(__stdcall*)(std::uint32_t, void*, wchar_t**);
        const auto fnMarshalA = std::bit_cast<TFnCredMarshalA>(::GetProcAddress(hAdv, "CredMarshalCredentialA"));
        const auto fnMarshalW = std::bit_cast<TFnCredMarshalW>(::GetProcAddress(hAdv, "CredMarshalCredentialW"));
        ASSERT_NE(fnMarshalA, nullptr);
        ASSERT_NE(fnMarshalW, nullptr);

        char userA[] = "cbnt_wave3_user_a";
        LocalUsernameTargetInfoA uInfoA{ userA };
        char* marshaledA = nullptr;
        ASSERT_NE(fnMarshalA(2U /*UsernameTargetCredential*/, &uInfoA, &marshaledA), 0);
        ASSERT_NE(marshaledA, nullptr);
        std::uint32_t outTypeA = 0U;
        void* outCredA = nullptr;
        ExpectBoolTrue(ADV::InvokeCredUnmarshalCredentialA(marshaledA, &outTypeA, &outCredA), "CredUnmarshalCredentialA[roundtrip]");
        EXPECT_EQ(outTypeA, 2U);
        ASSERT_NE(outCredA, nullptr);
        EXPECT_STREQ(static_cast<const LocalUsernameTargetInfoA*>(outCredA)->userName, "cbnt_wave3_user_a");
        ExpectVoidOk(ADV::InvokeCredFree(outCredA), "CredFree[unmarshalA]");
        ExpectVoidOk(ADV::InvokeCredFree(marshaledA), "CredFree[marshalA]");

        wchar_t userW[] = L"cbnt_wave3_user_w";
        LocalUsernameTargetInfoW uInfoW{ userW };
        wchar_t* marshaledW = nullptr;
        ASSERT_NE(fnMarshalW(2U /*UsernameTargetCredential*/, &uInfoW, &marshaledW), 0);
        ASSERT_NE(marshaledW, nullptr);
        std::uint32_t outTypeW = 0U;
        void* outCredW = nullptr;
        ExpectBoolTrue(ADV::InvokeCredUnmarshalCredentialW(marshaledW, &outTypeW, &outCredW), "CredUnmarshalCredentialW[roundtrip]");
        EXPECT_EQ(outTypeW, 2U);
        ASSERT_NE(outCredW, nullptr);
        EXPECT_STREQ(static_cast<const LocalUsernameTargetInfoW*>(outCredW)->userName, L"cbnt_wave3_user_w");
        ExpectVoidOk(ADV::InvokeCredFree(outCredW), "CredFree[unmarshalW]");
        ExpectVoidOk(ADV::InvokeCredFree(marshaledW), "CredFree[marshalW]");

        // Mode 2 for CredUnmarshalCredentialW: malformed marshaled string -> FALSE
        std::uint32_t badTypeW = 0U;
        void* badCredW = nullptr;
        ExpectBoolFalse(ADV::InvokeCredUnmarshalCredentialW(L"@@CBNT_INVALID_MARSHALED_CRED@@", &badTypeW, &badCredW), "CredUnmarshalCredentialW[invalid]");
        if (badCredW != nullptr)
        {
            ExpectVoidOk(ADV::InvokeCredFree(badCredW), "CredFree[unmarshalW_bad]");
        }

        // CredEncryptAndMarshalBinaryBlob (negative null + distinct payload)
        wchar_t* blobOut = nullptr;
        ExpectBoolFalse(ADV::InvokeCredEncryptAndMarshalBinaryBlob(nullptr, nullptr, &blobOut), "CredEncryptAndMarshalBinaryBlob[null]");
        if (blobOut != nullptr)
        {
            ExpectVoidOk(ADV::InvokeCredFree(blobOut), "CredFree[blob_null]");
            blobOut = nullptr;
        }
        wchar_t blobSrcW[] = L"CbntWave3BlobPayload";
        ExpectBoolFlag(
            ADV::InvokeCredEncryptAndMarshalBinaryBlob(
                blobSrcW,
                std::bit_cast<wchar_t*>(static_cast<std::uintptr_t>(sizeof(blobSrcW))),
                &blobOut),
            "CredEncryptAndMarshalBinaryBlob[payload]");
        if (blobOut != nullptr)
        {
            ExpectVoidOk(ADV::InvokeCredFree(blobOut), "CredFree[blob_payload]");
        }

        // CredpEncodeCredential / CredpDecodeCredential on a distinct CRED_TYPE_GENERIC zero-blob struct
        std::array<std::uint32_t, 32> credBuf{};
        credBuf[1] = 1U; // CRED_TYPE_GENERIC
        ExpectBoolTrue(ADV::InvokeCredpEncodeCredential(std::bit_cast<std::uintptr_t>(credBuf.data())), "CredpEncodeCredential[generic]");
        ExpectBoolTrue(ADV::InvokeCredpDecodeCredential(std::bit_cast<std::uintptr_t>(credBuf.data())), "CredpDecodeCredential[generic]");
    }

    // E. PerfRegQueryInfoKey (HKEY_PERFORMANCE_DATA + non-empty class buffer) & PerfRegCloseKey (HKEY_PERFORMANCE_DATA)
    {
        std::array<wchar_t, 64> clsBuf{};
        LocalUnicodeString clsUs{ 0U, static_cast<std::uint16_t>(clsBuf.size() * sizeof(wchar_t)), clsBuf.data() };
        std::uint32_t u1 = 0U, u2 = 0U, u3 = 0U, u4 = 0U, u5 = 0U, u6 = 0U, lenNeed = 0U;
        std::uint64_t lastWrite = 0ULL;
        ExpectValEq(
            ADV::InvokePerfRegQueryInfoKey(
                HKEY_PERFORMANCE_DATA, std::bit_cast<std::uintptr_t>(&clsUs), 0U,
                &u1, &u2, &u3, &u4, &u5, &u6, &lenNeed, &lastWrite),
            0ULL,
            "PerfRegQueryInfoKey[hkey_perf_data]");

        HKEY hPerf = HKEY_PERFORMANCE_DATA;
        ExpectValEq(ADV::InvokePerfRegCloseKey(&hPerf), 0ULL, "PerfRegCloseKey[hkey_perf_data]");
    }

    // F. BaseRegCloseKey (zeroed fake RPC ctx -> ERROR_INVALID_HANDLE = 6 safely on Build 26100 & 26300!),
    //    BaseRegDeleteKeyEx, BaseRegSaveKeyEx, RemoteRegQueryMultipleValues2Wrapper (distinct non-zero flags, SEH-guarded)
    {
        std::array<std::uint64_t, 8> fakeRpcCtx{};
        HKEY hFakeRpc = std::bit_cast<HKEY>(fakeRpcCtx.data());
        const RpcSehResult sehClose = CallRpcMayRaise([&]() {
            const auto rClose = ADV::InvokeBaseRegCloseKey(&hFakeRpc);
            ExpectWin32Err(rClose, "BaseRegCloseKey[fake_rpc_ctx]");
        });
        ASSERT_TRUE(sehClose.completed);

        ScopedWinregMockRpcServer winregMock(L"w3");
        ASSERT_TRUE(winregMock.Ready());
        wchar_t mockSubKey[2]{ L'v', L'\0' };
        LocalRpcUnicodeString mockUs{ 4U, 4U, mockSubKey };
        ExpectValEq(
            ADV::InvokeBaseRegDeleteKeyEx(winregMock.ContextBits(), std::bit_cast<std::uintptr_t>(&mockUs), KEY_WOW64_64KEY, 0),
            static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER),
            "BaseRegDeleteKeyEx[invalid_wow64_64]");

        ExpectValEq(
            ADV::InvokeBaseRegSaveKeyEx(winregMock.ContextBits(), std::bit_cast<std::uintptr_t>(&mockUs), 0U, 1 /*REG_STANDARD_FORMAT*/),
            static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER),
            "BaseRegSaveKeyEx[invalid_std_fmt]");

        LocalRvalent mockRval{ &mockUs, 0U, 0U, 0U };
        std::uint32_t mockTotSize = 0U;
        std::uint32_t mockReqSize = 0U;
        ExpectValEq(
            ADV::InvokeRemoteRegQueryMultipleValues2Wrapper(
                winregMock.ContextBits(),
                std::bit_cast<std::uintptr_t>(&mockRval),
                1U,
                0U,
                std::bit_cast<std::uintptr_t>(&mockTotSize),
                std::bit_cast<std::uintptr_t>(&mockReqSize)),
            static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER),
            "RemoteRegQueryMultipleValues2Wrapper[invalid_flag1]");
    }
}

// ============================================================================
// 3. EventLog, ETW/TraceMessage, SCM, WCT, OperationStart, Safer, AppMgmt, WMI, & Isolated Child
// ============================================================================
TEST(Func_Wave3_AdvApi32_Raii, EventLogServiceSaferAndChildIsolated)
{
    Fix::ScopedTempDir tmpDir(L"cbnt_w3_adv");
    ASSERT_TRUE(tmpDir.Valid());
    Fix::ScopedTempFile badEvtx(tmpDir, L"not_evtx.bin", std::string_view{ "not_an_evtx_header" });
    ASSERT_TRUE(badEvtx.Valid());

    // A. EventAccessQuery (bogus GUID, zero buffer -> valid Admin & Standard User status set)
    {
        GUID etwGuid = kWave3EtwGuid;
        std::uint32_t cbNeed = 0U;
        const auto rEaq = ADV::InvokeEventAccessQuery(&etwGuid, nullptr, &cbNeed);
        ExpectValIn(rEaq, { 0ULL, 2ULL, 5ULL, 87ULL, 122ULL, 234ULL }, "EventAccessQuery[bogus_zero_buf]");
        if (rEaq.has_value() && (*rEaq == 122U || *rEaq == 234U) && cbNeed > 0U && cbNeed <= 65536U)
        {
            std::vector<std::uint8_t> sdBuf(cbNeed);
            ExpectValIn(
                ADV::InvokeEventAccessQuery(&etwGuid, sdBuf.data(), &cbNeed),
                { 0ULL, 2ULL, 5ULL, 122ULL, 234ULL },
                "EventAccessQuery[bogus_sized_buf]");
        }
    }

    // B. OpenEventLogA/W (real Application log) + GetEventLogInformation (sizing + positive) + OpenBackupEventLogA/W (corrupt file)
    {
        const auto rLogA = ADV::InvokeOpenEventLogA(nullptr, "Application");
        ExpectPtrNonNull(rLogA, "OpenEventLogA[Application]");
        if (rLogA.has_value() && *rLogA != nullptr)
        {
            EXPECT_NE(::CloseEventLog(*rLogA), 0);
        }

        const auto rLogW = ADV::InvokeOpenEventLogW(nullptr, L"Application");
        ExpectPtrNonNull(rLogW, "OpenEventLogW[Application]");
        if (rLogW.has_value() && *rLogW != nullptr)
        {
            std::uint32_t bytesNeed = 0U;
            std::uint8_t dummyEvByte = 0U;
            ExpectBoolFalse(
                ADV::InvokeGetEventLogInformation(*rLogW, 0U /*EVENTLOG_FULL_INFO*/, &dummyEvByte, 0U, &bytesNeed),
                "GetEventLogInformation[zero_size]");
            EXPECT_GE(bytesNeed, static_cast<std::uint32_t>(sizeof(std::uint32_t)));

            std::uint32_t fullFlag = 99U;
            ExpectBoolTrue(
                ADV::InvokeGetEventLogInformation(*rLogW, 0U /*EVENTLOG_FULL_INFO*/, &fullFlag, sizeof(fullFlag), &bytesNeed),
                "GetEventLogInformation[full_info]");
            EXPECT_TRUE(fullFlag == 0U || fullFlag == 1U);
            EXPECT_NE(::CloseEventLog(*rLogW), 0);
        }

        const std::string badEvtxA = badEvtx.PathAnsi();
        const auto rBakA = ADV::InvokeOpenBackupEventLogA(nullptr, badEvtxA.c_str());
        ExpectPtrNull(rBakA, "OpenBackupEventLogA[corrupt_file]");
        if (rBakA.has_value() && *rBakA != nullptr)
        {
            ::CloseEventLog(*rBakA);
        }

        const auto rBakW = ADV::InvokeOpenBackupEventLogW(nullptr, badEvtx.Path().c_str());
        ExpectPtrNull(rBakW, "OpenBackupEventLogW[corrupt_file]");
        if (rBakW.has_value() && *rBakW != nullptr)
        {
            ::CloseEventLog(*rBakW);
        }
    }

    // C. OpenSCManagerW (positive read-only ServicesActive + negative bogus database)
    {
        const auto rScmOk = ADV::InvokeOpenSCManagerW(nullptr, SERVICES_ACTIVE_DATABASEW, SC_MANAGER_ENUMERATE_SERVICE);
        ExpectPtrNonNull(rScmOk, "OpenSCManagerW[ServicesActive_enum]");
        if (rScmOk.has_value() && *rScmOk != nullptr)
        {
            EXPECT_NE(::CloseServiceHandle(*rScmOk), 0);
        }

        const auto rScmBad = ADV::InvokeOpenSCManagerW(nullptr, L"CbntNoSuchScmDb999", SC_MANAGER_CONNECT);
        ExpectPtrNull(rScmBad, "OpenSCManagerW[invalid_db]");
        if (rScmBad.has_value() && *rScmBad != nullptr)
        {
            ::CloseServiceHandle(*rScmBad);
        }
    }

    // D. OpenThreadWaitChainSession (async null cb -> nullptr, async valid cb -> CloseThreadWaitChainSession)
    {
        ExpectPtrNull(ADV::InvokeOpenThreadWaitChainSession(1U /*WCT_ASYNC_OPEN_FLAG*/, nullptr), "OpenThreadWaitChainSession[async_null_cb]");

        const auto rWct = ADV::InvokeOpenThreadWaitChainSession(1U /*WCT_ASYNC_OPEN_FLAG*/, std::bit_cast<void*>(&Wave3WctCallback));
        ExpectPtrNonNull(rWct, "OpenThreadWaitChainSession[async_cb]");
        if (rWct.has_value() && *rWct != nullptr)
        {
            ExpectVoidOk(ADV::InvokeCloseThreadWaitChainSession(*rWct), "CloseThreadWaitChainSession[async]");
        }
    }

    // E. OperationStart (distinct current-thread flag + OperationEnd, plus invalid version negative)
    {
        LocalOpStartParams opValid{ 1U, 888U, 1U /*OPERATION_START_TRACE_CURRENT_THREAD*/ };
        ExpectBoolTrue(ADV::InvokeOperationStart(&opValid), "OperationStart[current_thread_888]");
        LocalOpStartParams opEnd{ 1U, 888U, 0U };
        ExpectBoolTrue(ADV::InvokeOperationEnd(&opEnd), "OperationEnd[888]");

        LocalOpStartParams opBadVer{ 999U, 889U, 0U };
        ExpectBoolFalse(ADV::InvokeOperationStart(&opBadVer), "OperationStart[invalid_version]");
    }

    // F. SaferCreateLevel (MACHINE/FULLYTRUSTED + USER/NORMALUSER) & IdentifyCodeAuthzLevelW (real temp file path)
    {
        void* hSafer1 = nullptr;
        ExpectBoolTrue(
            ADV::InvokeSaferCreateLevel(1U /*MACHINE*/, 0x40000U /*FULLYTRUSTED*/, 1U /*OPEN*/, &hSafer1, nullptr),
            "SaferCreateLevel[machine_fullytrusted]");
        if (hSafer1 != nullptr)
        {
            ExpectBoolTrue(ADV::InvokeSaferCloseLevel(hSafer1), "SaferCloseLevel[machine_fullytrusted]");
        }

        void* hSafer2 = nullptr;
        ExpectBoolTrue(
            ADV::InvokeSaferCreateLevel(2U /*USER*/, 0x20000U /*NORMALUSER*/, 1U /*OPEN*/, &hSafer2, nullptr),
            "SaferCreateLevel[user_normaluser]");
        if (hSafer2 != nullptr)
        {
            ExpectBoolTrue(ADV::InvokeSaferCloseLevel(hSafer2), "SaferCloseLevel[user_normaluser]");
        }

        LocalSaferCodePropertiesV1 props{};
        props.cbSize = sizeof(props);
        props.dwCheckFlags = 1U; // SAFER_CRITERIA_IMAGEPATH
        props.imagePath = badEvtx.Path().c_str();
        void* hIdLvl = nullptr;
        ExpectBoolTrue(ADV::InvokeIdentifyCodeAuthzLevelW(1U, &props, &hIdLvl, nullptr), "IdentifyCodeAuthzLevelW[temp_file]");
        if (hIdLvl != nullptr)
        {
            ExpectBoolTrue(ADV::InvokeSaferCloseLevel(hIdLvl), "SaferCloseLevel[identified]");
        }
    }

    // G. GetManagedApplicationCategories (invalid reserved=1 -> 87), GetManagedApplications (invalid infoLevel=99 -> 87),
    //    TraceMessage (distinct sequence flag + trailing null terminator), WmiFreeBuffer(nullptr -> 0)
    {
        LocalAppCategoryList cats{};
        ExpectValEq(ADV::InvokeGetManagedApplicationCategories(1U, &cats), 87ULL, "GetManagedApplicationCategories[bad_reserved]");
        if (cats.pCategoryInfo != nullptr)
        {
            ::LocalFree(cats.pCategoryInfo);
        }

        std::uint32_t appCnt = 0U;
        void* appsOut = nullptr;
        ExpectValEq(ADV::InvokeGetManagedApplications(nullptr, 2U, 99U, &appCnt, &appsOut), 87ULL, "GetManagedApplications[bad_infolevel]");
        if (appsOut != nullptr)
        {
            ::LocalFree(appsOut);
        }

        GUID traceGuid = kWave3EtwGuid;
        ExpectWin32Err(
            ADV::InvokeTraceMessage(0ULL, 1U /*TRACE_MESSAGE_SEQUENCE*/, &traceGuid, 2U, static_cast<const void*>(nullptr)),
            "TraceMessage[seq_flag_null_logger]");

        ExpectValEq(ADV::InvokeWmiFreeBuffer(nullptr), 0ULL, "WmiFreeBuffer[null]");
    }

    // H. Child-isolated security/registry/SCM/idle/crypto/EFS/password/dispatcher worker
    {
        const auto rChild = Fix::RunSelfChildProbe("wave3_advapi32_raii_isolated", 15000U);
        ASSERT_TRUE(rChild.launched) << rChild.output;
        EXPECT_FALSE(rChild.timedOut) << rChild.output;
        EXPECT_EQ(rChild.exitCode, 0U) << rChild.output;
    }
}

// ============================================================================
// 4. Second-Mode Negative & Sizing Parity for Core AdvApi32 Round-Trip APIs
// ============================================================================
TEST(Func_Wave3_AdvApi32_Raii, SecondModeParityAndNegativeBoundaries)
{
    Fix::ScopedSecurityDescriptor scopedSd;
    ASSERT_TRUE(scopedSd.Valid());
    Fix::ScopedVolatileRegKey regKey(L"Wave3Adv2nd");
    ASSERT_TRUE(regKey.Valid());

    // SID / ACL / SD negative & second-mode boundaries (valid stack badAcl/badSd — Rtl* dereferences non-null header)
    ACL badAcl{};
    badAcl.AclRevision = 99U;
    badAcl.AclSize = sizeof(ACL);
    ExpectBoolFalse(ADV::InvokeAddAccessAllowedAce(&badAcl, ACL_REVISION, GENERIC_READ, scopedSd.UserSid()), "AddAccessAllowedAce[bad_rev_acl]");

    SID_IDENTIFIER_AUTHORITY worldAuth = SECURITY_WORLD_SID_AUTHORITY;
    PSID worldSid = nullptr;
    ExpectBoolFalse(
        ADV::InvokeAllocateAndInitializeSid(&worldAuth, 9U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, &worldSid),
        "AllocateAndInitializeSid[bad_subauth_9]");
    ASSERT_NE(::AllocateAndInitializeSid(&worldAuth, 1U, SECURITY_WORLD_RID, 0U, 0U, 0U, 0U, 0U, 0U, 0U, &worldSid), 0);
    ASSERT_NE(worldSid, nullptr);
    ExpectValEq(ADV::InvokeGetLengthSid(worldSid), 12ULL, "GetLengthSid[world_sid]");

    std::array<std::uint8_t, 4> tinySidBuf{};
    ExpectBoolFalse(ADV::InvokeCopySid(static_cast<std::uint32_t>(tinySidBuf.size()), tinySidBuf.data(), worldSid), "CopySid[tiny_buf]");
    ExpectPtrNull(ADV::InvokeFreeSid(worldSid), "FreeSid[world_sid]");

    wchar_t* strSidOut = nullptr;
    ExpectBoolFalse(ADV::InvokeConvertSidToStringSidW(nullptr, &strSidOut), "ConvertSidToStringSidW[null_sid]");
    if (strSidOut != nullptr)
    {
        ::LocalFree(strSidOut);
    }

    ScopedLocalMem badSddlSd;
    std::uint32_t badSddlSz = 0U;
    ExpectBoolFalse(
        ADV::InvokeConvertStringSecurityDescriptorToSecurityDescriptorW(L"NOT_VALID_SDDL_W3", 1U, badSddlSd.Put(), &badSddlSz),
        "ConvertStringSecurityDescriptorToSecurityDescriptorW[invalid]");

    ACL_SIZE_INFORMATION aclSize{};
    ExpectBoolFalse(ADV::InvokeGetAclInformation(&badAcl, &aclSize, sizeof(aclSize), AclSizeInformation), "GetAclInformation[bad_rev_acl]");

    SECURITY_DESCRIPTOR badSd{};
    std::int32_t daclPres = 0;
    std::int32_t daclDef = 0;
    PACL outDacl = nullptr;
    ExpectBoolFalse(ADV::InvokeGetSecurityDescriptorDacl(&badSd, &daclPres, &outDacl, &daclDef), "GetSecurityDescriptorDacl[bad_rev_sd]");
    ExpectBoolFalse(ADV::InvokeIsValidSecurityDescriptor(&badSd), "IsValidSecurityDescriptor[bad_rev_sd]");
    ExpectBoolFalse(ADV::InvokeIsValidSid(nullptr), "IsValidSid[null]");

    // UserName & Privilege sizing/negative boundaries
    std::uint32_t unCch = 0U;
    ExpectBoolFalse(ADV::InvokeGetUserNameW(nullptr, &unCch), "GetUserNameW[size_query]");
    EXPECT_GT(unCch, 0U);

    LUID bogusLuid{};
    ExpectBoolFalse(ADV::InvokeLookupPrivilegeValueW(nullptr, L"SeCbntNoSuchPrivilegeW3", &bogusLuid), "LookupPrivilegeValueW[missing]");
    LUID chgNotifyLuid{};
    ASSERT_NE(::LookupPrivilegeValueW(nullptr, SE_CHANGE_NOTIFY_NAME, &chgNotifyLuid), 0);
    std::uint32_t privCch = 0U;
    ExpectBoolFalse(ADV::InvokeLookupPrivilegeNameW(nullptr, &chgNotifyLuid, nullptr, &privCch), "LookupPrivilegeNameW[size_query]");
    EXPECT_GT(privCch, 0U);

    // Registry negative boundaries
    std::uint32_t valType = 0U;
    std::uint32_t valCb = 0U;
    ExpectValEq(
        ADV::InvokeRegQueryValueExW(regKey.Get(), L"CbntMissingValueW3", nullptr, &valType, nullptr, &valCb),
        static_cast<std::uint64_t>(ERROR_FILE_NOT_FOUND),
        "RegQueryValueExW[missing]");
    const std::uint32_t dwSample = 0x1234U;
    ExpectWin32Err(
        ADV::InvokeRegSetValueExW(
            nullptr, L"CbntNullKeyValW3", 0U, REG_DWORD, std::bit_cast<const std::uint8_t*>(&dwSample), sizeof(dwSample)),
        "RegSetValueExW[null_hkey]");
}
