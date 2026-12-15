/// @file FuncMulti_CrossHost_PortableRaii.cpp
/// @brief Production-grade C++23 RAII and child-isolated cross-OS-portable functional
///        verification covering all 125 cross-host gap exports across 17 Windows layer DLLs
///        (AdvApi32, CfgMgr32, ComBase, DnsApi, Gdi32Full, Kernel32, KernelBase, NCrypt,
///        Ole32, RpcRt4, SecHost, Shell32, ShlwApi, UcrtBase, User32, WinHttp, Ws2_32) on
///        Windows Server 2022 (20348), Windows Server 2025 (26100), and Windows 11 (26340),
///        both x64 and Win32, Admin and Low-IL, Session-0 and Session-1, Full Page Heap,
///        CBNT_HEAP_AUDIT=1, and --gtest_shuffle clean.

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <winhttp.h>

#include <Layers/AdvApi32Exports.h>
#include <Layers/CfgMgr32Exports.h>
#include <Layers/ComBaseExports.h>
#include <Layers/Crypt32Exports.h>
#include <Layers/DbgHelpExports.h>
#include <Layers/DnsApiExports.h>
#include <Layers/Gdi32FullExports.h>
#include <Layers/Kernel32Exports.h>
#include <Layers/KernelBaseExports.h>
#include <Layers/NCryptExports.h>
#include <Layers/Ole32Exports.h>
#include <Layers/RpcRt4Exports.h>
#include <Layers/SecHostExports.h>
#include <Layers/Shell32Exports.h>
#include <Layers/ShlwApiExports.h>
#include <Layers/UcrtBaseExports.h>
#include <Layers/User32Exports.h>
#include <Layers/WinHttpExports.h>
#include <Layers/Ws2_32Exports.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#include <array>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <expected>
#include <fcntl.h>
#include <share.h>
#include <string>
#include <string_view>
#include <sys/stat.h>
#include <type_traits>
#include <vector>

namespace
{

namespace AdvApi32 = CbNt::Layers::AdvApi32;
namespace CfgMgr32 = CbNt::Layers::CfgMgr32;
namespace ComBase = CbNt::Layers::ComBase;
namespace Crypt32 = CbNt::Layers::Crypt32;
namespace DbgHelp = CbNt::Layers::DbgHelp;
namespace DnsApi = CbNt::Layers::DnsApi;
namespace Gdi32Full = CbNt::Layers::Gdi32Full;
namespace Kernel32 = CbNt::Layers::Kernel32;
namespace KernelBase = CbNt::Layers::KernelBase;
namespace NCrypt = CbNt::Layers::NCrypt;
namespace Ole32 = CbNt::Layers::Ole32;
namespace RpcRt4 = CbNt::Layers::RpcRt4;
namespace SecHost = CbNt::Layers::SecHost;
namespace Shell32 = CbNt::Layers::Shell32;
namespace ShlwApi = CbNt::Layers::ShlwApi;
namespace UcrtBase = CbNt::Layers::UcrtBase;
namespace User32 = CbNt::Layers::User32;
namespace WinHttp = CbNt::Layers::WinHttp;
namespace Ws2_32 = CbNt::Layers::Ws2_32;
namespace Fix = CbNt::Testing;

using CbNt::LoadError;
using CbNt::LoadErrorCode;
using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectHrOk;
using CbNt::Testing::ExpectNtErr;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectStatusZeroOrNeg;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectWin32Err;

// ============================================================================
// Pure C++23 Utility Helpers (Zero Unsafe Casts)
// ============================================================================

[[nodiscard]] inline std::uintptr_t PtrBits(const void* const p) noexcept
{
    return std::bit_cast<std::uintptr_t>(p);
}

[[nodiscard]] inline HANDLE BogusKernelHandle() noexcept
{
    // Distinct from nullptr and INVALID_HANDLE_VALUE ((HANDLE)-1 == GetCurrentProcess()).
    return std::bit_cast<HANDLE>(std::uintptr_t{ 0x0000DEADU });
}

[[nodiscard]] inline HWND BogusHwnd() noexcept
{
    return std::bit_cast<HWND>(std::uintptr_t{ 0x0000CAFEU });
}

[[nodiscard]] inline std::string WideToAnsi(const std::wstring_view wide)
{
    if (wide.empty())
    {
        return {};
    }
    const int needed = ::WideCharToMultiByte(
        CP_ACP, 0U, wide.data(), static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0)
    {
        return {};
    }
    std::string out(static_cast<std::size_t>(needed), '\0');
    const int written = ::WideCharToMultiByte(
        CP_ACP, 0U, wide.data(), static_cast<int>(wide.size()), out.data(), needed, nullptr, nullptr);
    if (written != needed)
    {
        return {};
    }
    return out;
}

[[nodiscard]] inline std::wstring System32FilePathW(const wchar_t* const fileName)
{
    std::array<wchar_t, MAX_PATH> sysDir{};
    const UINT n = ::GetSystemDirectoryW(sysDir.data(), static_cast<UINT>(sysDir.size()));
    if (n == 0U || n >= sysDir.size())
    {
        return {};
    }
    std::wstring path(sysDir.data(), n);
    if (!path.empty() && path.back() != L'\\')
    {
        path.push_back(L'\\');
    }
    path.append(fileName);
    return path;
}

// ============================================================================
// ABI-Exact Local POD Structs & RAII Resource Guards
// ============================================================================

struct LocalDnsCacheEntry
{
    LocalDnsCacheEntry* next{ nullptr };
    wchar_t* name{ nullptr };
    std::uint16_t type{ 0U };
    std::uint16_t dataLength{ 0U };
    std::uint32_t flags{ 0U };
};
static_assert(sizeof(LocalDnsCacheEntry) == (sizeof(void*) == 8U ? 24U : 16U));

class ScopedMetaFileDc final
{
public:
    explicit ScopedMetaFileDc(HDC hdc) noexcept
        : m_hdc(hdc)
    {
    }
    ScopedMetaFileDc(const ScopedMetaFileDc&) = delete;
    ScopedMetaFileDc& operator=(const ScopedMetaFileDc&) = delete;
    ~ScopedMetaFileDc() noexcept
    {
        static_cast<void>(CloseAndDelete());
    }

    [[nodiscard]] bool CloseAndDelete() noexcept
    {
        if (m_hdc == nullptr)
        {
            return true;
        }
        const HDC dc = m_hdc;
        m_hdc = nullptr;
        const auto rClose = Gdi32Full::InvokeCloseMetaFile(dc);
        if (!rClose.has_value() || *rClose == nullptr)
        {
            return false;
        }
        const auto rDel = Gdi32Full::InvokeDeleteMetaFile(*rClose);
        return rDel.has_value() && *rDel != 0;
    }

    [[nodiscard]] HDC Get() const noexcept { return m_hdc; }

private:
    HDC m_hdc{ nullptr };
};

class ScopedIconHandle final
{
public:
    ScopedIconHandle() noexcept = default;
    explicit ScopedIconHandle(HICON icon) noexcept
        : m_icon(icon)
    {
    }
    ScopedIconHandle(const ScopedIconHandle&) = delete;
    ScopedIconHandle& operator=(const ScopedIconHandle&) = delete;
    ~ScopedIconHandle() noexcept
    {
        Reset();
    }

    void Reset(HICON icon = nullptr) noexcept
    {
        if (m_icon != nullptr)
        {
            ::CbNt::Testing::ExpectBoolTrue(User32::InvokeDestroyIcon(m_icon), "DestroyIcon");
        }
        m_icon = icon;
    }

    [[nodiscard]] HICON* Put() noexcept
    {
        Reset();
        return &m_icon;
    }

    [[nodiscard]] void* PutVoid() noexcept
    {
        return Put();
    }

    [[nodiscard]] HICON Get() const noexcept { return m_icon; }

private:
    HICON m_icon{ nullptr };
};

class ScopedCoTaskMemWstr final
{
public:
    ScopedCoTaskMemWstr() noexcept = default;
    ScopedCoTaskMemWstr(const ScopedCoTaskMemWstr&) = delete;
    ScopedCoTaskMemWstr& operator=(const ScopedCoTaskMemWstr&) = delete;
    ~ScopedCoTaskMemWstr() noexcept
    {
        Reset();
    }

    void Reset() noexcept
    {
        if (m_ptr != nullptr)
        {
            static_cast<void>(ComBase::InvokeCoTaskMemFree(m_ptr));
            m_ptr = nullptr;
        }
    }

    [[nodiscard]] void* PutVoid() noexcept
    {
        Reset();
        return &m_ptr;
    }

    [[nodiscard]] wchar_t** Put() noexcept
    {
        Reset();
        return &m_ptr;
    }

    [[nodiscard]] const wchar_t* Get() const noexcept { return m_ptr; }

private:
    wchar_t* m_ptr{ nullptr };
};

class ScopedLocalAllocPtr final
{
public:
    ScopedLocalAllocPtr() noexcept = default;
    ScopedLocalAllocPtr(const ScopedLocalAllocPtr&) = delete;
    ScopedLocalAllocPtr& operator=(const ScopedLocalAllocPtr&) = delete;
    ~ScopedLocalAllocPtr() noexcept
    {
        Reset();
    }

    void Reset() noexcept
    {
        if (m_ptr != nullptr)
        {
            static_cast<void>(::LocalFree(m_ptr));
            m_ptr = nullptr;
        }
    }

    [[nodiscard]] void* PutVoid() noexcept
    {
        Reset();
        return &m_ptr;
    }

    [[nodiscard]] void* Get() const noexcept { return m_ptr; }

private:
    void* m_ptr{ nullptr };
};

class ScopedDnsContextHandle final
{
public:
    ScopedDnsContextHandle() noexcept = default;
    ScopedDnsContextHandle(const ScopedDnsContextHandle&) = delete;
    ScopedDnsContextHandle& operator=(const ScopedDnsContextHandle&) = delete;
    ~ScopedDnsContextHandle() noexcept
    {
        Reset();
    }

    void Reset() noexcept
    {
        if (m_handle != nullptr)
        {
            static_cast<void>(DnsApi::InvokeDnsReleaseContextHandle(m_handle));
            m_handle = nullptr;
        }
    }

    [[nodiscard]] HANDLE* Put() noexcept
    {
        Reset();
        return &m_handle;
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_handle; }

private:
    HANDLE m_handle{ nullptr };
};

class ScopedUcrtFd final
{
public:
    explicit ScopedUcrtFd(std::int32_t fd = -1) noexcept
        : m_fd(fd)
    {
    }
    ScopedUcrtFd(const ScopedUcrtFd&) = delete;
    ScopedUcrtFd& operator=(const ScopedUcrtFd&) = delete;
    ~ScopedUcrtFd() noexcept
    {
        Close();
    }

    void Close() noexcept
    {
        if (m_fd >= 0)
        {
            ::CbNt::Testing::ExpectValEq(UcrtBase::Invoke_close(m_fd), 0U, "_close");
            m_fd = -1;
        }
    }

    [[nodiscard]] std::int32_t Get() const noexcept { return m_fd; }
    [[nodiscard]] bool Valid() const noexcept { return m_fd >= 0; }

private:
    std::int32_t m_fd{ -1 };
};

std::atomic<std::uint32_t> g_crossHostIphCount{ 0U };

void __cdecl CrossHostInvalidParamNoop(
    const wchar_t*,
    const wchar_t*,
    const wchar_t*,
    unsigned int,
    std::uintptr_t) noexcept
{
    g_crossHostIphCount.fetch_add(1U, std::memory_order_relaxed);
}

class ScopedUcrtInvalidParamGuard final
{
public:
    ScopedUcrtInvalidParamGuard() noexcept
    {
        const auto prev = UcrtBase::Invoke_set_thread_local_invalid_parameter_handler(
            &CrossHostInvalidParamNoop);
        if (prev.has_value())
        {
            m_prev = *prev;
            m_installed = true;
        }
    }

    ScopedUcrtInvalidParamGuard(const ScopedUcrtInvalidParamGuard&) = delete;
    ScopedUcrtInvalidParamGuard& operator=(const ScopedUcrtInvalidParamGuard&) = delete;

    ~ScopedUcrtInvalidParamGuard() noexcept
    {
        if (m_installed)
        {
            ::CbNt::Testing::ExpectValEq(UcrtBase::Invoke_set_thread_local_invalid_parameter_handler(m_prev), &CrossHostInvalidParamNoop, "_set_thread_local_invalid_parameter_handler");
        }
    }

private:
    _invalid_parameter_handler m_prev{ nullptr };
    bool m_installed{ false };
};

inline void FreeDnsCacheTablePtr(void* const head) noexcept
{
    constexpr std::uint32_t kDnsFreeFlat = 0U;
    LocalDnsCacheEntry* cur = std::bit_cast<LocalDnsCacheEntry*>(head);
    while (cur != nullptr)
    {
        LocalDnsCacheEntry* const next = cur->next;
        if (cur->name != nullptr)
        {
            static_cast<void>(DnsApi::InvokeDnsFree(cur->name, kDnsFreeFlat));
        }
        static_cast<void>(DnsApi::InvokeDnsFree(cur, kDnsFreeFlat));
        cur = next;
    }
}

inline void FreeDnsCacheTableSlot(std::uint64_t& slot) noexcept
{
    if (slot == 0ULL)
    {
        return;
    }
    void* head = nullptr;
    std::memcpy(&head, &slot, sizeof(head));
    slot = 0ULL;
    FreeDnsCacheTablePtr(head);
}

// ============================================================================
// Cross-OS Portable Outcome Verifiers (Strictly Falsifiable, Zero Bare Checks)
// ============================================================================

template <typename T>
[[nodiscard]] constexpr bool IsPortableWin32OrDnsStatus(const T val) noexcept
{
    if constexpr (std::is_signed_v<T>)
    {
        const std::uint32_t u = static_cast<std::uint32_t>(val);
        const std::uint32_t hi = u & 0xFFFF0000U;
        return (val >= 0 && val <= 16000) ||
               (val == static_cast<T>(-1)) ||
               (hi == 0x80070000U) ||
               (hi == 0x80320000U);
    }
    else
    {
        const std::uint32_t u = static_cast<std::uint32_t>(val);
        const std::uint32_t hi = u & 0xFFFF0000U;
        const bool isHigh32Zero = (static_cast<std::uint64_t>(val) >> 32U) == 0ULL;
        return (val <= static_cast<T>(16000U)) ||
               (val == static_cast<T>(0xFFFFFFFFU)) ||
               (val == static_cast<T>(~std::uint64_t{ 0U })) ||
               (isHigh32Zero && (hi == 0x80070000U || hi == 0x80320000U));
    }
}

template <typename T>
inline void ExpectBoolFlagOrNotFound(const std::expected<T, LoadError>& res, const char* const label)
{
    if (res.has_value())
    {
        const std::uint64_t v = CbNt::Testing::Detail::ToUnsigned64(*res);
        EXPECT_TRUE(v == 0ULL || v == 1ULL) << label << " val=0x" << std::hex << v;
    }
    else
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectWin32ErrOrNotFound(const std::expected<T, LoadError>& res, const char* const label)
{
    if (res.has_value())
    {
        const std::uint64_t v = CbNt::Testing::Detail::ToUnsigned64(*res);
        EXPECT_NE(v, 0ULL) << label;
        EXPECT_TRUE(IsPortableWin32OrDnsStatus(*res)) << label << " val=0x" << std::hex << v;
    }
    else
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectDnsStatusOrNotFound(const std::expected<T, LoadError>& res, const char* const label)
{
    if (res.has_value())
    {
        EXPECT_TRUE(IsPortableWin32OrDnsStatus(*res))
            << label << " val=0x" << std::hex << CbNt::Testing::Detail::ToUnsigned64(*res);
    }
    else
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

inline void ExpectHrErrOrNotFound(const std::expected<std::int32_t, LoadError>& res, const char* const label)
{
    if (res.has_value())
    {
        EXPECT_LT(*res, 0) << label << " hr=0x" << std::hex << static_cast<std::uint32_t>(*res);
    }
    else
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

inline void ExpectStatusZeroOrNegOrNotFound(const std::expected<std::int32_t, LoadError>& res, const char* const label)
{
    if (res.has_value())
    {
        EXPECT_TRUE(*res == 0 || *res < 0)
            << label << " status=0x" << std::hex << static_cast<std::uint32_t>(*res);
    }
    else
    {
        EXPECT_EQ(res.error().code, LoadErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void VerifyBoolFlagOrNotFound(
    ChildOutcomeTracker& v,
    const std::expected<T, LoadError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        v.VerifyBoolFlag(res, label);
    }
    else
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void VerifyWin32ErrOrNotFound(
    ChildOutcomeTracker& v,
    const std::expected<T, LoadError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        v.VerifyCond(*res != static_cast<T>(0) && IsPortableWin32OrDnsStatus(*res), label);
    }
    else
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void VerifyDnsStatusOrNotFound(
    ChildOutcomeTracker& v,
    const std::expected<T, LoadError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        v.VerifyCond(IsPortableWin32OrDnsStatus(*res), label);
    }
    else
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
    }
}

inline void VerifyWsaInstallErrOrNotFound(
    ChildOutcomeTracker& v,
    const std::expected<std::int32_t, LoadError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        v.VerifyCond(*res == -1 || (*res > 0 && *res <= 16000), label);
    }
    else
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
    }
}

inline void VerifyWscEnableOutcomeOrNotFound(
    ChildOutcomeTracker& v,
    const std::expected<std::int32_t, LoadError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        v.VerifyCond(*res == -1 || *res == 0 || (*res > 0 && *res <= 16000), label);
    }
    else
    {
        v.VerifyCond(res.error().code == LoadErrorCode::ExportNotFound, label);
    }
}

// ============================================================================
// Isolated --child-exec Subprocess Workers (Low-IL / Non-Mutating)
// ============================================================================

int ChildCrossHostPrivMutators()
{
    ChildOutcomeTracker v;
    Fix::ScopedWinsock wsa;
    v.VerifyCond(wsa.Valid(), "ScopedWinsock[child_priv]");
    static_cast<void>(Ole32::ResolveStdTypesRegisterServer());

    Fix::ScopedRestrictedThreadToken restricted;
    static_cast<void>(restricted.Active());

    // 1. Kernel32::SetTermsrvAppInstallMode (under Low-IL restricted token; always restore 0)
    {
        VerifyBoolFlagOrNotFound(v, Kernel32::InvokeSetTermsrvAppInstallMode(0), "SetTermsrvAppInstallMode[0]");
        VerifyBoolFlagOrNotFound(v, Kernel32::InvokeSetTermsrvAppInstallMode(1), "SetTermsrvAppInstallMode[1]");
        VerifyBoolFlagOrNotFound(v, Kernel32::InvokeSetTermsrvAppInstallMode(0), "SetTermsrvAppInstallMode[restore]");
    }

    // 2. AdvApi32::SetUserFileEncryptionKey (invalid malformed ENCRYPTION_CERTIFICATE structs only; never nullptr)
    {
        std::array<std::uint32_t, 64U> badCert1{};
        VerifyWin32ErrOrNotFound(
            v,
            AdvApi32::InvokeSetUserFileEncryptionKey(badCert1.data()),
            "SetUserFileEncryptionKey[zero_struct]");

        std::array<std::uint32_t, 16U> badCert2{};
        badCert2[0] = 4U;
        VerifyWin32ErrOrNotFound(
            v,
            AdvApi32::InvokeSetUserFileEncryptionKey(badCert2.data()),
            "SetUserFileEncryptionKey[bad_len_struct]");
    }

    // 3. CfgMgr32::CM_Install_DevNodeW & CM_Install_DevNode_ExW
    {
        VerifyWin32ErrOrNotFound(
            v,
            CfgMgr32::InvokeCM_Install_DevNodeW(0U, nullptr, nullptr, nullptr, 0ULL, nullptr, 0U),
            "CM_Install_DevNodeW[null_zero]");

        std::uint32_t needReboot1 = 0U;
        VerifyWin32ErrOrNotFound(
            v,
            CfgMgr32::InvokeCM_Install_DevNodeW(
                0xFFFF0001U,
                L"Z:\\__cbnt_no_such_dir__\\bogus.inf",
                L"CBNT\\BOGUS_DEVNODE_HWID",
                nullptr,
                0ULL,
                &needReboot1,
                0xFFFFFFFFU),
            "CM_Install_DevNodeW[bogus_devinst]");

        VerifyWin32ErrOrNotFound(
            v,
            CfgMgr32::InvokeCM_Install_DevNode_ExW(0U, nullptr, nullptr, nullptr, 0ULL, nullptr, 0U, nullptr),
            "CM_Install_DevNode_ExW[null_zero]");

        std::uint32_t needReboot2 = 0U;
        VerifyWin32ErrOrNotFound(
            v,
            CfgMgr32::InvokeCM_Install_DevNode_ExW(
                0xFFFF0001U,
                L"Z:\\__cbnt_no_such_dir__\\bogus.inf",
                L"CBNT\\BOGUS_DEVNODE_HWID",
                nullptr,
                0ULL,
                &needReboot2,
                0xFFFFFFFFU,
                nullptr),
            "CM_Install_DevNode_ExW[bogus_devinst]");
    }

    // 4. WinHttp::WinHttpConnectionSetPolicyEntries
    //    Win11 26340 may return 0 (no-op) vs Server 2025 ERROR_INVALID_HANDLE (6).
    {
        std::array<std::uint32_t, 16U> policyBuf1{};
        policyBuf1[0] = 64U;
        VerifyDnsStatusOrNotFound(
            v,
            WinHttp::InvokeWinHttpConnectionSetPolicyEntries(nullptr, 0U, policyBuf1.data()),
            "WinHttpConnectionSetPolicyEntries[null_session]");

        std::array<std::uint32_t, 8U> policyBuf2{};
        policyBuf2[0] = 32U;
        VerifyDnsStatusOrNotFound(
            v,
            WinHttp::InvokeWinHttpConnectionSetPolicyEntries(BogusKernelHandle(), 1U, policyBuf2.data()),
            "WinHttpConnectionSetPolicyEntries[bogus_session]");
    }

    // 5. Ws2_32::WSCEnableNSProvider[32] & WSCInstallNameSpace[32]
    {
        GUID bogusGuid{ 0xDEAD1234U, 0x5678U, 0x9ABCU, { 0xDEU, 0xADU, 0xBEU, 0xEFU, 0x01U, 0x02U, 0x03U, 0x04U } };
        std::array<wchar_t, 4U> emptyIdent{};
        std::array<wchar_t, 4U> emptyPath{};

        VerifyWsaInstallErrOrNotFound(
            v,
            Ws2_32::InvokeWSCEnableNSProvider(nullptr, 0),
            "WSCEnableNSProvider[null_guid]");
        VerifyWscEnableOutcomeOrNotFound(
            v,
            Ws2_32::InvokeWSCEnableNSProvider(&bogusGuid, 0),
            "WSCEnableNSProvider[bogus_guid]");

        VerifyWsaInstallErrOrNotFound(
            v,
            Ws2_32::InvokeWSCEnableNSProvider32(nullptr, 0),
            "WSCEnableNSProvider32[null_guid]");
        VerifyWscEnableOutcomeOrNotFound(
            v,
            Ws2_32::InvokeWSCEnableNSProvider32(&bogusGuid, 0),
            "WSCEnableNSProvider32[bogus_guid]");

        VerifyWsaInstallErrOrNotFound(
            v,
            Ws2_32::InvokeWSCInstallNameSpace(nullptr, nullptr, 0U, 0U, &bogusGuid),
            "WSCInstallNameSpace[null_strings]");
        VerifyWsaInstallErrOrNotFound(
            v,
            Ws2_32::InvokeWSCInstallNameSpace(emptyIdent.data(), emptyPath.data(), 0U, 0U, &bogusGuid),
            "WSCInstallNameSpace[empty_strings]");

        VerifyWsaInstallErrOrNotFound(
            v,
            Ws2_32::InvokeWSCInstallNameSpace32(nullptr, nullptr, 0U, 0U, &bogusGuid),
            "WSCInstallNameSpace32[null_strings]");
        VerifyWsaInstallErrOrNotFound(
            v,
            Ws2_32::InvokeWSCInstallNameSpace32(emptyIdent.data(), emptyPath.data(), 0U, 0U, &bogusGuid),
            "WSCInstallNameSpace32[empty_strings]");

        VerifyWsaInstallErrOrNotFound(
            v,
            Ws2_32::InvokeWSCInstallNameSpaceEx(nullptr, nullptr, 0U, 0U, nullptr, nullptr),
            "WSCInstallNameSpaceEx[null_all]");
        VerifyWsaInstallErrOrNotFound(
            v,
            Ws2_32::InvokeWSCInstallNameSpaceEx(emptyIdent.data(), emptyPath.data(), 0U, 0U, &bogusGuid, nullptr),
            "WSCInstallNameSpaceEx[empty_strings]");

        VerifyWsaInstallErrOrNotFound(
            v,
            Ws2_32::InvokeWSCInstallNameSpaceEx2(nullptr, nullptr, 0U, 0U, nullptr, nullptr, 0U),
            "WSCInstallNameSpaceEx2[null_all]");
        VerifyWsaInstallErrOrNotFound(
            v,
            Ws2_32::InvokeWSCInstallNameSpaceEx2(emptyIdent.data(), emptyPath.data(), 0U, 0U, &bogusGuid, nullptr, 0U),
            "WSCInstallNameSpaceEx2[empty_strings]");

        VerifyWsaInstallErrOrNotFound(
            v,
            Ws2_32::InvokeWSCInstallNameSpaceEx32(nullptr, nullptr, 0U, 0U, nullptr, nullptr),
            "WSCInstallNameSpaceEx32[null_all]");
        VerifyWsaInstallErrOrNotFound(
            v,
            Ws2_32::InvokeWSCInstallNameSpaceEx32(emptyIdent.data(), emptyPath.data(), 0U, 0U, &bogusGuid, nullptr),
            "WSCInstallNameSpaceEx32[empty_strings]");

        // Additional WSC* catalog mutators isolated under Low-IL so elevated CI never writes HKLM\WinSock2
        std::int32_t wsaErr = 0;
        std::uint32_t prevCat = 0U;
        std::array<std::uint8_t, 512U> bogusProtoInfo{};
        VerifyWscEnableOutcomeOrNotFound(
            v,
            Ws2_32::InvokeWSCInstallProvider(nullptr, nullptr, nullptr, 0U, &wsaErr),
            "WSCInstallProvider[null_all]");
        VerifyWscEnableOutcomeOrNotFound(
            v,
            Ws2_32::InvokeWSCInstallProvider(&bogusGuid, emptyPath.data(), bogusProtoInfo.data(), 1U, &wsaErr),
            "WSCInstallProvider[bogus_entry]");

        VerifyWscEnableOutcomeOrNotFound(
            v,
            Ws2_32::InvokeWSCInstallProvider64_32(nullptr, nullptr, nullptr, 0U, &wsaErr),
            "WSCInstallProvider64_32[null_all]");
        VerifyWscEnableOutcomeOrNotFound(
            v,
            Ws2_32::InvokeWSCInstallProvider64_32(&bogusGuid, emptyPath.data(), bogusProtoInfo.data(), 1U, &wsaErr),
            "WSCInstallProvider64_32[bogus_entry]");

        VerifyWsaInstallErrOrNotFound(
            v,
            Ws2_32::InvokeWSCSetApplicationCategory(nullptr, 0U, nullptr, 0U, 0U, &prevCat, &wsaErr),
            "WSCSetApplicationCategory[null_all]");
        VerifyWsaInstallErrOrNotFound(
            v,
            Ws2_32::InvokeWSCSetApplicationCategory(L"Z:\\__cbnt_bogus__.exe", 21U, nullptr, 0U, 1U, &prevCat, &wsaErr),
            "WSCSetApplicationCategory[bogus_path]");

        VerifyWscEnableOutcomeOrNotFound(
            v,
            Ws2_32::InvokeWSCUpdateProvider(nullptr, nullptr, nullptr, 0U, &wsaErr),
            "WSCUpdateProvider[null_all]");
        VerifyWscEnableOutcomeOrNotFound(
            v,
            Ws2_32::InvokeWSCUpdateProvider(&bogusGuid, emptyPath.data(), bogusProtoInfo.data(), 1U, &wsaErr),
            "WSCUpdateProvider[bogus_entry]");

        VerifyWscEnableOutcomeOrNotFound(
            v,
            Ws2_32::InvokeWSCUpdateProvider32(nullptr, nullptr, nullptr, 0U, &wsaErr),
            "WSCUpdateProvider32[null_all]");
        VerifyWscEnableOutcomeOrNotFound(
            v,
            Ws2_32::InvokeWSCUpdateProvider32(&bogusGuid, emptyPath.data(), bogusProtoInfo.data(), 1U, &wsaErr),
            "WSCUpdateProvider32[bogus_entry]");

        VerifyWscEnableOutcomeOrNotFound(
            v,
            Ws2_32::InvokeWSCWriteNameSpaceOrder(nullptr, 0U),
            "WSCWriteNameSpaceOrder[null_zero]");
        VerifyWscEnableOutcomeOrNotFound(
            v,
            Ws2_32::InvokeWSCWriteNameSpaceOrder(&bogusGuid, 1U),
            "WSCWriteNameSpaceOrder[bogus_one]");

        VerifyWscEnableOutcomeOrNotFound(
            v,
            Ws2_32::InvokeWSCWriteNameSpaceOrder32(nullptr, 0U),
            "WSCWriteNameSpaceOrder32[null_zero]");
        VerifyWscEnableOutcomeOrNotFound(
            v,
            Ws2_32::InvokeWSCWriteNameSpaceOrder32(&bogusGuid, 1U),
            "WSCWriteNameSpaceOrder32[bogus_one]");
    }

    // 6. Ole32::StdTypesRegisterServer (must fail with E_ACCESSDENIED / < 0 under Low-IL restricted token)
    {
        const auto rReg1 = Ole32::InvokeStdTypesRegisterServer();
        const auto rReg2 = Ole32::InvokeStdTypesRegisterServer();
        if (rReg1.has_value())
        {
            v.VerifyHrErr(rReg1, "StdTypesRegisterServer[1]");
            v.VerifyHrErr(rReg2, "StdTypesRegisterServer[2]");
            if (rReg2.has_value())
            {
                v.VerifyCond(*rReg1 == *rReg2, "StdTypesRegisterServer[idempotent]");
            }
        }
        else
        {
            v.VerifyCond(rReg1.error().code == LoadErrorCode::ExportNotFound, "StdTypesRegisterServer[1_nf]");
            v.VerifyCond(
                !rReg2.has_value() && rReg2.error().code == LoadErrorCode::ExportNotFound,
                "StdTypesRegisterServer[2_nf]");
        }
    }

    return v.ExitCode();
}

int ChildCrossHostUser32ThreadState()
{
    ChildOutcomeTracker v;

    // Isolated thread state toggle for RegisterTouchpadCapableThread
    VerifyBoolFlagOrNotFound(
        v,
        User32::InvokeRegisterTouchpadCapableThread(0),
        "RegisterTouchpadCapableThread[disable]");
    VerifyBoolFlagOrNotFound(
        v,
        User32::InvokeRegisterTouchpadCapableThread(1),
        "RegisterTouchpadCapableThread[enable]");
    VerifyBoolFlagOrNotFound(v, User32::InvokeRegisterTouchpadCapableThread(0), "RegisterTouchpadCapableThread[restore]");

    return v.ExitCode();
}

int ChildCrossHostDnsStatefulAndMutators()
{
    ChildOutcomeTracker v;
    Fix::ScopedRestrictedThreadToken restricted;
    static_cast<void>(restricted.Active());

    // 1. DnsApiOnNetworkChange
    VerifyDnsStatusOrNotFound(v, DnsApi::InvokeDnsApiOnNetworkChange(0ULL), "DnsApiOnNetworkChange[0]");
    VerifyDnsStatusOrNotFound(v, DnsApi::InvokeDnsApiOnNetworkChange(1ULL), "DnsApiOnNetworkChange[1]");

    // 2. DnsAsyncRegisterTerm (0-arg idempotent)
    {
        const auto r1 = DnsApi::InvokeDnsAsyncRegisterTerm();
        const auto r2 = DnsApi::InvokeDnsAsyncRegisterTerm();
        VerifyDnsStatusOrNotFound(v, r1, "DnsAsyncRegisterTerm[1]");
        VerifyDnsStatusOrNotFound(v, r2, "DnsAsyncRegisterTerm[2]");
        if (r1.has_value() && r2.has_value())
        {
            v.VerifyCond(*r1 == *r2, "DnsAsyncRegisterTerm[idempotent]");
        }
    }

    // 3. DnsConnectionDeletePolicyEntriesPrivate (bogus policy tags under Low-IL)
    VerifyDnsStatusOrNotFound(
        v,
        DnsApi::InvokeDnsConnectionDeletePolicyEntriesPrivate(0x7FFF0001U, 0U),
        "DnsConnectionDeletePolicyEntriesPrivate[bogus1]");
    VerifyDnsStatusOrNotFound(
        v,
        DnsApi::InvokeDnsConnectionDeletePolicyEntriesPrivate(0x7FFF0002U, 0xFFFFFFFFU),
        "DnsConnectionDeletePolicyEntriesPrivate[bogus2]");

    // 4. DnsConnectionSetPolicyEntriesPrivate (bogus tags + empty/null entry list under Low-IL)
    {
        std::array<std::uint8_t, 256U> emptyEntries{};
        VerifyDnsStatusOrNotFound(
            v,
            DnsApi::InvokeDnsConnectionSetPolicyEntriesPrivate(0x7FFF0001U, emptyEntries.data(), 0U),
            "DnsConnectionSetPolicyEntriesPrivate[empty_list]");
        VerifyDnsStatusOrNotFound(
            v,
            DnsApi::InvokeDnsConnectionSetPolicyEntriesPrivate(0x7FFF0002U, nullptr, 0U),
            "DnsConnectionSetPolicyEntriesPrivate[null_list]");
    }

    // 5. DnsRemoveRegistrations (0-arg idempotent)
    {
        const auto r1 = DnsApi::InvokeDnsRemoveRegistrations();
        const auto r2 = DnsApi::InvokeDnsRemoveRegistrations();
        VerifyDnsStatusOrNotFound(v, r1, "DnsRemoveRegistrations[1]");
        VerifyDnsStatusOrNotFound(v, r2, "DnsRemoveRegistrations[2]");
        if (r1.has_value() && r2.has_value())
        {
            v.VerifyCond(*r1 == *r2, "DnsRemoveRegistrations[idempotent]");
        }
    }

    // 6. DnsSetZtSettings (null + invalid version struct under Low-IL)
    {
        VerifyWin32ErrOrNotFound(v, DnsApi::InvokeDnsSetZtSettings(0ULL, nullptr), "DnsSetZtSettings[null]");
        std::array<std::uint32_t, 64U> badZtSettings{};
        badZtSettings[0] = 0x7FFF0001U;
        VerifyWin32ErrOrNotFound(
            v,
            DnsApi::InvokeDnsSetZtSettings(0ULL, badZtSettings.data()),
            "DnsSetZtSettings[bad_version]");
    }

    // 7. DnsUpdateMachinePresence (0-arg)
    VerifyDnsStatusOrNotFound(v, DnsApi::InvokeDnsUpdateMachinePresence(), "DnsUpdateMachinePresence[1]");
    VerifyDnsStatusOrNotFound(v, DnsApi::InvokeDnsUpdateMachinePresence(), "DnsUpdateMachinePresence[2]");

    // 8. DnsUpdateTest_A / DnsUpdateTest_UTF8 / DnsUpdateTest_W
    //    Always pass nullptr context handle (never bogus pointer) and syntactically invalid/empty
    //    domain names so validation fails locally without network waits or Build 26340 AVs.
    {
        std::array<std::uint32_t, 8U> emptyServers{};

        VerifyWin32ErrOrNotFound(
            v,
            DnsApi::InvokeDnsUpdateTest_A(nullptr, "invalid..cbnt.invalid", 0, nullptr),
            "DnsUpdateTest_A[invalid_name_null_extra]");
        VerifyWin32ErrOrNotFound(
            v,
            DnsApi::InvokeDnsUpdateTest_A(nullptr, "", 0, emptyServers.data()),
            "DnsUpdateTest_A[empty_name_zero_servers]");

        VerifyWin32ErrOrNotFound(
            v,
            DnsApi::InvokeDnsUpdateTest_UTF8(nullptr, "invalid..cbnt.invalid", 0, nullptr),
            "DnsUpdateTest_UTF8[invalid_name_null_extra]");
        VerifyWin32ErrOrNotFound(
            v,
            DnsApi::InvokeDnsUpdateTest_UTF8(nullptr, "", 0, emptyServers.data()),
            "DnsUpdateTest_UTF8[empty_name_zero_servers]");

        VerifyWin32ErrOrNotFound(
            v,
            DnsApi::InvokeDnsUpdateTest_W(nullptr, L"invalid..cbnt.invalid", 0, nullptr),
            "DnsUpdateTest_W[invalid_name_null_extra]");
        VerifyWin32ErrOrNotFound(
            v,
            DnsApi::InvokeDnsUpdateTest_W(nullptr, L"", 0, emptyServers.data()),
            "DnsUpdateTest_W[empty_name_zero_servers]");
    }

    // 9. DnsZtHelperProcessClientCerts (never pass -1 as pointer)
    {
        std::array<std::uint8_t, 256U> zeroCertCtx{};
        VerifyDnsStatusOrNotFound(
            v,
            DnsApi::InvokeDnsZtHelperProcessClientCerts(0U, 0U),
            "DnsZtHelperProcessClientCerts[zero]");
        VerifyDnsStatusOrNotFound(
            v,
            DnsApi::InvokeDnsZtHelperProcessClientCerts(0x7FFF0001U, PtrBits(zeroCertCtx.data())),
            "DnsZtHelperProcessClientCerts[zero_buf]");
    }

    // 10. DnsZtNotifyDnscache
    VerifyDnsStatusOrNotFound(
        v,
        DnsApi::InvokeDnsZtNotifyDnscache(0U, nullptr, 0U),
        "DnsZtNotifyDnscache[null]");
    VerifyDnsStatusOrNotFound(
        v,
        DnsApi::InvokeDnsZtNotifyDnscache(0U, L"", 0U),
        "DnsZtNotifyDnscache[empty]");

    // 11. Dns_CacheServiceInit / Dns_CacheServiceInitEx / Dns_CacheServiceCleanup
    {
        const auto rInit1 = DnsApi::InvokeDns_CacheServiceInit();
        const auto rInit2 = DnsApi::InvokeDns_CacheServiceInit();
        VerifyDnsStatusOrNotFound(v, rInit1, "Dns_CacheServiceInit[1]");
        VerifyDnsStatusOrNotFound(v, rInit2, "Dns_CacheServiceInit[2]");

        std::array<std::uint8_t, 256U> recBuf{};
        VerifyWin32ErrOrNotFound(
            v,
            DnsApi::InvokeDns_CacheServiceInitEx(0, nullptr, 0U),
            "Dns_CacheServiceInitEx[null]");
        VerifyWin32ErrOrNotFound(
            v,
            DnsApi::InvokeDns_CacheServiceInitEx(0, recBuf.data(), 0U),
            "Dns_CacheServiceInitEx[zero_len]");

        const auto rClean1 = DnsApi::InvokeDns_CacheServiceCleanup();
        const auto rClean2 = DnsApi::InvokeDns_CacheServiceCleanup();
        VerifyDnsStatusOrNotFound(v, rClean1, "Dns_CacheServiceCleanup[1]");
        VerifyDnsStatusOrNotFound(v, rClean2, "Dns_CacheServiceCleanup[2]");
    }

    // 12. Reg_ReadGlobalsEx (isolated inside child process)
    {
        std::array<HKEY, 64U> regGlobals{};
        VerifyDnsStatusOrNotFound(
            v,
            DnsApi::InvokeReg_ReadGlobalsEx(0U, regGlobals.data()),
            "Reg_ReadGlobalsEx[0]");
        VerifyDnsStatusOrNotFound(
            v,
            DnsApi::InvokeReg_ReadGlobalsEx(1U, regGlobals.data()),
            "Reg_ReadGlobalsEx[1]");
    }

    // 13. Update_ReplaceAddressRecordsW (never pass bogus non-null context pointers)
    {
        std::array<std::uint64_t, 32U> emptyRecSet{};
        std::array<std::uint32_t, 64U> emptyExtra{};
        VerifyWin32ErrOrNotFound(
            v,
            DnsApi::InvokeUpdate_ReplaceAddressRecordsW(emptyRecSet.data(), 0, 0U, emptyExtra.data(), 0U),
            "Update_ReplaceAddressRecordsW[zero_rec_extra]");
        VerifyWin32ErrOrNotFound(
            v,
            DnsApi::InvokeUpdate_ReplaceAddressRecordsW(emptyRecSet.data(), 1, 0U, nullptr, 0U),
            "Update_ReplaceAddressRecordsW[zero_rec_null_extra]");
    }

    return v.ExitCode();
}

int ChildCrossHostWs2Uninit()
{
    Fix::ChildOutcomeTracker v;
    GUID bogusClassId{ 0xDEADBEEFU, 0xCAFEU, 0xBABEU, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };

    std::array<char, 64U> nameA{};
    std::uint32_t lenA0 = 0U;
    v.VerifyEq(
        Ws2_32::InvokeWSAGetServiceClassNameByClassIdA(&bogusClassId, nameA.data(), &lenA0),
        -1,
        "WSAGetServiceClassNameByClassIdA[uninit_zero]");
    v.VerifyEq(Ws2_32::InvokeWSAGetLastError(), 10093, "WSAGetLastError[uninit_a0]");

    std::uint32_t lenA64 = static_cast<std::uint32_t>(nameA.size());
    v.VerifyEq(
        Ws2_32::InvokeWSAGetServiceClassNameByClassIdA(&bogusClassId, nameA.data(), &lenA64),
        -1,
        "WSAGetServiceClassNameByClassIdA[uninit_64]");
    v.VerifyEq(Ws2_32::InvokeWSAGetLastError(), 10093, "WSAGetLastError[uninit_a64]");

    std::array<wchar_t, 64U> nameW{};
    std::uint32_t lenW0 = 0U;
    v.VerifyEq(
        Ws2_32::InvokeWSAGetServiceClassNameByClassIdW(&bogusClassId, nameW.data(), &lenW0),
        -1,
        "WSAGetServiceClassNameByClassIdW[uninit_zero]");
    v.VerifyEq(Ws2_32::InvokeWSAGetLastError(), 10093, "WSAGetLastError[uninit_w0]");

    std::uint32_t lenW64 = static_cast<std::uint32_t>(nameW.size() * sizeof(wchar_t));
    v.VerifyEq(
        Ws2_32::InvokeWSAGetServiceClassNameByClassIdW(&bogusClassId, nameW.data(), &lenW64),
        -1,
        "WSAGetServiceClassNameByClassIdW[uninit_64]");
    v.VerifyEq(Ws2_32::InvokeWSAGetLastError(), 10093, "WSAGetLastError[uninit_w64]");
    return v.ExitCode();
}

int ChildCrossHostWinHttpInternal()
{
    ChildOutcomeTracker v;
    // Pristine uninitialized winhttp.dll state: Private1, SvchostPushServiceGlobals, WinHttpAutoProxySvcMain
    // Private1 is WinHttpIsHostInProxyBypassList on the reference build.
    // A fixed proxy and exact host list are evaluated locally. No request is sent.
    static_assert(std::is_same_v<WinHttp::TFnPrivate1, DWORD(WINAPI*)(
        const WINHTTP_PROXY_INFO*, PCWSTR, INTERNET_SCHEME, INTERNET_PORT, BOOL*)>);
    wchar_t server[] = L"127.0.0.1:8080";
    wchar_t bypass[] = L"direct.example.invalid";
    const WINHTTP_PROXY_INFO cfg{ WINHTTP_ACCESS_TYPE_NAMED_PROXY, server, bypass };
    BOOL hit = TRUE;
    v.VerifyEq(WinHttp::InvokePrivate1(nullptr, nullptr, INTERNET_SCHEME_HTTP, 80U, &hit),
               ERROR_INVALID_PARAMETER, "Private1[missing_config]");
    v.VerifyCond(hit == FALSE, "Private1[clears_output_on_invalid_config]");
    hit = TRUE;
    v.VerifyEq(WinHttp::InvokePrivate1(&cfg, nullptr, INTERNET_SCHEME_HTTPS, 443U, &hit),
               ERROR_INVALID_PARAMETER, "Private1[missing_host]");
    v.VerifyCond(hit == FALSE, "Private1[clears_output_on_invalid_host]");
    v.VerifyEq(WinHttp::InvokePrivate1(&cfg, bypass, INTERNET_SCHEME_HTTP, 80U, nullptr),
               ERROR_INVALID_PARAMETER, "Private1[missing_result]");
    v.VerifyEq(WinHttp::InvokePrivate1(&cfg, bypass, INTERNET_SCHEME_HTTP, 80U, &hit),
               ERROR_SUCCESS, "Private1[direct_http]");
    v.VerifyCond(hit == TRUE, "Private1[matched_rule]");
    v.VerifyEq(WinHttp::InvokePrivate1(&cfg, L"proxied.example.invalid", INTERNET_SCHEME_HTTPS, 443U, &hit),
               ERROR_SUCCESS, "Private1[proxy_https]");
    v.VerifyCond(hit == FALSE, "Private1[unmatched_rule]");

    std::array<std::uint64_t, 32U> svchostGlobals{};
    v.VerifyCond(WinHttp::InvokeSvchostPushServiceGlobals(svchostGlobals.data()).has_value(), "SvchostPushServiceGlobals[zero_buf]");
    v.VerifyCond(WinHttp::InvokeSvchostPushServiceGlobals(nullptr).has_value(), "SvchostPushServiceGlobals[null_restore]");

    wchar_t svcArgBuf[32]{ L"WinHttpAutoProxy" };
    wchar_t* svcArgv[2]{ svcArgBuf, nullptr };
    v.VerifyCond(WinHttp::InvokeWinHttpAutoProxySvcMain(0U, nullptr).has_value(), "WinHttpAutoProxySvcMain[zero_null]");
    v.VerifyCond(WinHttp::InvokeWinHttpAutoProxySvcMain(1U, svcArgv).has_value(), "WinHttpAutoProxySvcMain[one_argv]");
    return v.ExitCode();
}

static void WINAPI DummyEtwEventCallback(void*) noexcept
{
}

static std::int32_t WINAPI DummyCertEnumSystemStoreLocationCb(
    const wchar_t*,
    std::uint32_t,
    void*,
    void* pvArg) noexcept
{
    if (pvArg != nullptr)
    {
        auto* const count = static_cast<std::uint32_t*>(pvArg);
        ++(*count);
    }
    return 0; // Stop after first item
}

static std::int32_t WINAPI DummyCertEnumSystemStoreCb(
    const void*,
    std::uint32_t,
    void*,
    void*,
    void* pvArg) noexcept
{
    if (pvArg != nullptr)
    {
        auto* const count = static_cast<std::uint32_t*>(pvArg);
        ++(*count);
    }
    return 0;
}

static std::int32_t WINAPI DummyCertEnumPhysicalStoreCb(
    const void*,
    std::uint32_t,
    const wchar_t*,
    void*,
    void*,
    void* pvArg) noexcept
{
    if (pvArg != nullptr)
    {
        auto* const count = static_cast<std::uint32_t*>(pvArg);
        ++(*count);
    }
    return 0;
}

static void WINAPI DummySvchostNotifyCb(void*) noexcept
{
}

static int WINAPI DummyEnumFontFamProcW(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM lParam) noexcept
{
    if (lParam != 0)
    {
        auto* const count = std::bit_cast<std::uint32_t*>(static_cast<std::uintptr_t>(lParam));
        ++(*count);
    }
    return 0; // Stop after first enumerated font
}

static BOOL WINAPI DummyEnumResNameProcW(HMODULE, LPCWSTR, LPWSTR, LONG_PTR lParam) noexcept
{
    if (lParam != 0)
    {
        auto* const count = std::bit_cast<std::uint32_t*>(static_cast<std::uintptr_t>(lParam));
        ++(*count);
    }
    return FALSE;
}

static BOOL WINAPI DummyAddPropSheetPageProc(void*, LPARAM) noexcept
{
    return FALSE;
}

static INT_PTR WINAPI DummyImmediateEndDlgProc(HWND hDlg, UINT msg, WPARAM, LPARAM) noexcept
{
    if (msg == WM_INITDIALOG)
    {
        static_cast<void>(::EndDialog(hDlg, 42));
        return FALSE;
    }
    return FALSE;
}

struct PortableIUnknownVtbl
{
    std::int32_t(__stdcall* QueryInterface)(void*, const GUID*, void**);
    std::uint32_t(__stdcall* AddRef)(void*);
    std::uint32_t(__stdcall* Release)(void*);
};

struct PortableDummyDataObject;
struct PortableDummyDataObjectVtbl
{
    std::int32_t(__stdcall* QueryInterface)(PortableDummyDataObject*, const GUID*, void**);
    std::uint32_t(__stdcall* AddRef)(PortableDummyDataObject*);
    std::uint32_t(__stdcall* Release)(PortableDummyDataObject*);
    std::int32_t(__stdcall* GetData)(PortableDummyDataObject*, void*, void*);
    std::int32_t(__stdcall* GetDataHere)(PortableDummyDataObject*, void*, void*);
    std::int32_t(__stdcall* QueryGetData)(PortableDummyDataObject*, void*);
    std::int32_t(__stdcall* GetCanonicalFormatEtc)(PortableDummyDataObject*, void*, void*);
    std::int32_t(__stdcall* SetData)(PortableDummyDataObject*, void*, void*, std::int32_t);
    std::int32_t(__stdcall* EnumFormatEtc)(PortableDummyDataObject*, std::uint32_t, void**);
    std::int32_t(__stdcall* DAdvise)(PortableDummyDataObject*, void*, std::uint32_t, void*, std::uint32_t*);
    std::int32_t(__stdcall* DUnadvise)(PortableDummyDataObject*, std::uint32_t);
    std::int32_t(__stdcall* EnumDAdvise)(PortableDummyDataObject*, void**);
};

struct PortableDummyDataObject
{
    const PortableDummyDataObjectVtbl* vtbl;
    std::uint32_t refCount{ 1U };

    static std::int32_t __stdcall QiImpl(PortableDummyDataObject* self, const GUID* riid, void** ppv) noexcept
    {
        if (ppv == nullptr)
        {
            return E_POINTER;
        }
        *ppv = nullptr;
        if (riid == nullptr)
        {
            return E_INVALIDARG;
        }
        static constexpr GUID kIidUnk{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
        static constexpr GUID kIidDataObj{ 0x0000010EU, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
        if (std::memcmp(riid, &kIidUnk, sizeof(GUID)) == 0 || std::memcmp(riid, &kIidDataObj, sizeof(GUID)) == 0)
        {
            ++self->refCount;
            *ppv = self;
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    static std::uint32_t __stdcall AddRefImpl(PortableDummyDataObject* self) noexcept { return ++self->refCount; }
    static std::uint32_t __stdcall ReleaseImpl(PortableDummyDataObject* self) noexcept
    {
        return self->refCount > 1U ? --self->refCount : 1U;
    }
    static std::int32_t __stdcall NotImpl2(PortableDummyDataObject*, void*, void*) noexcept { return E_NOTIMPL; }
    static std::int32_t __stdcall NotImpl1(PortableDummyDataObject*, void*) noexcept { return E_NOTIMPL; }
    static std::int32_t __stdcall NotImpl3(PortableDummyDataObject*, void*, void*, std::int32_t) noexcept { return E_NOTIMPL; }
    static std::int32_t __stdcall NotImplEnum(PortableDummyDataObject*, std::uint32_t, void**) noexcept { return E_NOTIMPL; }
    static std::int32_t __stdcall NotImplAdv(PortableDummyDataObject*, void*, std::uint32_t, void*, std::uint32_t*) noexcept { return E_NOTIMPL; }
    static std::int32_t __stdcall NotImplUnadv(PortableDummyDataObject*, std::uint32_t) noexcept { return E_NOTIMPL; }
    static std::int32_t __stdcall NotImplEnumAdv(PortableDummyDataObject*, void**) noexcept { return E_NOTIMPL; }

    PortableDummyDataObject() noexcept
    {
        static const PortableDummyDataObjectVtbl kVtbl{
            &QiImpl, &AddRefImpl, &ReleaseImpl,
            &NotImpl2, &NotImpl2, &NotImpl1, &NotImpl2, &NotImpl3,
            &NotImplEnum, &NotImplAdv, &NotImplUnadv, &NotImplEnumAdv
        };
        vtbl = &kVtbl;
    }
};

struct PortableAppBarData
{
    std::uint32_t cbSize;
    HWND hWnd;
    std::uint32_t uCallbackMessage;
    std::uint32_t uEdge;
    RECT rc;
    std::intptr_t lParam;
};

static void ReleaseComPtr(void* p) noexcept
{
    if (p == nullptr)
    {
        return;
    }
    const auto* const vtbl = *static_cast<const PortableIUnknownVtbl* const*>(p);
    if (vtbl != nullptr && vtbl->Release != nullptr)
    {
        static_cast<void>(vtbl->Release(p));
    }
}

struct PortableOcpfiParams
{
    std::uint32_t cbStructSize;
    HWND hWndOwner;
    std::int32_t x;
    std::int32_t y;
    const wchar_t* lpszCaption;
    std::uint32_t cObjects;
    void** lplpUnk;
    std::uint32_t cPages;
    const GUID* lpPages;
    std::uint32_t lcid;
    std::int32_t dispidInitialProperty;
};

struct ScopedLocalOleSta
{
    bool initialized{ false };
    ScopedLocalOleSta() noexcept
    {
        const auto r = Ole32::InvokeOleInitialize(nullptr);
        initialized = r.has_value() && (*r == S_OK || *r == S_FALSE);
    }
    ~ScopedLocalOleSta() noexcept
    {
        if (initialized)
        {
            static_cast<void>(Ole32::InvokeOleUninitialize());
        }
    }
};

int ChildCrossHostSession1DesktopAndShell()
{
    ChildOutcomeTracker v;
    ScopedLocalOleSta comGuard;
    Fix::ScopedMessageWindow msgWnd(L"CbNtChildSess1");
    v.VerifyCond(msgWnd.Valid(), "ChildSess1::ScopedMessageWindow");

    static constexpr GUID kIidUnknown{
        0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U }
    };
    static constexpr GUID kBogusGuid{
        0xA1B2C3D4U, 0xE5F6U, 0x4789U, { 0x9AU, 0xBCU, 0xDEU, 0xF0U, 0x11U, 0x22U, 0x33U, 0x44U }
    };

    // 1. User32 interactive desktop & process-global mutators (safe in child; restored where applicable)
    {
        // RegisterHotKey / UnregisterHotKey (balanced on private HWND_MESSAGE + invalid negative)
        const auto rRegHk = User32::InvokeRegisterHotKey(msgWnd.Get(), 0x4321, MOD_ALT | MOD_CONTROL | MOD_NOREPEAT, 0x7FU /*VK_F16*/);
        v.VerifyCond(rRegHk.has_value() && (*rRegHk == 0 || *rRegHk == 1), "User32::RegisterHotKey[valid_wnd]");
        const auto rUnregHk = User32::InvokeUnregisterHotKey(msgWnd.Get(), 0x4321);
        v.VerifyCond(rUnregHk.has_value() && (*rUnregHk == 0 || *rUnregHk == 1), "User32::UnregisterHotKey[valid_wnd]");
        v.VerifyEq(User32::InvokeRegisterHotKey(BogusHwnd(), 0x4322, 0U, 0U), 0, "User32::RegisterHotKey[bogus_hwnd]");
        v.VerifyEq(User32::InvokeUnregisterHotKey(BogusHwnd(), 0x4322), 0, "User32::UnregisterHotKey[bogus_hwnd]");

        // SetCaretBlinkTime (query -> restore same value -> invalid; never alters host setting!)
        const std::uint32_t origBlink = User32::InvokeGetCaretBlinkTime().value_or(500U);
        const std::uint32_t safeBlink = (origBlink >= 200U && origBlink <= 1200U) ? origBlink : 500U;
        VerifyBoolFlagOrNotFound(v, User32::InvokeSetCaretBlinkTime(safeBlink), "User32::SetCaretBlinkTime[restore_1]");
        VerifyBoolFlagOrNotFound(v, User32::InvokeSetCaretBlinkTime(safeBlink), "User32::SetCaretBlinkTime[restore_2]");

        // SetDoubleClickTime (query -> restore same value -> never alters host setting!)
        const std::uint32_t origDbl = User32::InvokeGetDoubleClickTime().value_or(500U);
        const std::uint32_t safeDbl = (origDbl >= 200U && origDbl <= 1000U) ? origDbl : 500U;
        VerifyBoolFlagOrNotFound(v, User32::InvokeSetDoubleClickTime(safeDbl), "User32::SetDoubleClickTime[restore_1]");
        VerifyBoolFlagOrNotFound(v, User32::InvokeSetDoubleClickTime(safeDbl), "User32::SetDoubleClickTime[restore_2]");

        // SetPhysicalCursorPos (query current pos -> set same pos twice so cursor does not move)
        POINT curPt{};
        const bool hasPt = (User32::InvokeGetPhysicalCursorPos(&curPt).value_or(0) != 0);
        VerifyBoolFlagOrNotFound(
            v,
            User32::InvokeSetPhysicalCursorPos(hasPt ? curPt.x : 0, hasPt ? curPt.y : 0),
            "User32::SetPhysicalCursorPos[same_1]");
        VerifyBoolFlagOrNotFound(
            v,
            User32::InvokeSetPhysicalCursorPos(hasPt ? curPt.x : 0, hasPt ? curPt.y : 0),
            "User32::SetPhysicalCursorPos[same_2]");

        // SetFullscreenMagnifierOffsetsDWMUpdated
        VerifyBoolFlagOrNotFound(
            v,
            User32::InvokeSetFullscreenMagnifierOffsetsDWMUpdated(0U, 0U, 0U),
            "User32::SetFullscreenMagnifierOffsetsDWMUpdated[0]");
        VerifyBoolFlagOrNotFound(
            v,
            User32::InvokeSetFullscreenMagnifierOffsetsDWMUpdated(0xFFFFFFFFU, 0U, 0U),
            "User32::SetFullscreenMagnifierOffsetsDWMUpdated[inv]");

        // SetProcessDpiAwarenessInternal (child-only so parent DPI awareness never drifts!)
        VerifyBoolFlagOrNotFound(
            v,
            User32::InvokeSetProcessDpiAwarenessInternal(0U),
            "User32::SetProcessDpiAwarenessInternal[unaware]");
        VerifyBoolFlagOrNotFound(
            v,
            User32::InvokeSetProcessDpiAwarenessInternal(0xFFFFFFFFU),
            "User32::SetProcessDpiAwarenessInternal[invalid]");

        // SetProcessRestrictionExemption (child-only!)
        VerifyBoolFlagOrNotFound(
            v,
            User32::InvokeSetProcessRestrictionExemption(0),
            "User32::SetProcessRestrictionExemption[0]");
        VerifyBoolFlagOrNotFound(
            v,
            User32::InvokeSetProcessRestrictionExemption(0),
            "User32::SetProcessRestrictionExemption[0_repeat]");

        // SetShellChangeNotifyWindow (child-only; pass BogusHwnd and nullptr, never live desktop)
        const auto rScnw1 = User32::InvokeSetShellChangeNotifyWindow(BogusHwnd());
        const auto rScnw2 = User32::InvokeSetShellChangeNotifyWindow(nullptr);
        v.VerifyCond(rScnw1.has_value() && (*rScnw1 == 0U || *rScnw1 == 1U), "User32::SetShellChangeNotifyWindow[bogus]");
        v.VerifyCond(rScnw2.has_value() && (*rScnw2 == 0U || *rScnw2 == 1U), "User32::SetShellChangeNotifyWindow[null]");

        // ShowSystemCursor (always show=1 so system cursor is never hidden)
        VerifyBoolFlagOrNotFound(v, User32::InvokeShowSystemCursor(1U), "User32::ShowSystemCursor[show_1]");
        VerifyBoolFlagOrNotFound(v, User32::InvokeShowSystemCursor(1U), "User32::ShowSystemCursor[show_2]");

        // CreateWindowStationA/W + CloseWindowStation (RAII close if created; null/invalid negative)
        const auto rWs1 = User32::InvokeCreateWindowStationA(nullptr, 0U, WINSTA_READATTRIBUTES, nullptr);
        v.VerifyCond(
            rWs1.has_value() && (*rWs1 == nullptr || *rWs1 != std::bit_cast<HWINSTA>(INVALID_HANDLE_VALUE)),
            "User32::CreateWindowStationA[anon]");
        if (rWs1.has_value() && *rWs1 != nullptr)
        {
            v.VerifyCond(
                User32::InvokeCloseWindowStation(*rWs1).value_or(0) != 0,
                "User32::CloseWindowStation[created_a]");
        }
        const auto rWs2 = User32::InvokeCreateWindowStationA("CbNt\\Bad\\Name", 0xFFFFFFFFU, 0U, nullptr);
        v.VerifyCond(rWs2.has_value() && *rWs2 == nullptr, "User32::CreateWindowStationA[bad_flags]");

        const auto rWsW1 = User32::InvokeCreateWindowStationW(nullptr, 0U, WINSTA_READATTRIBUTES, nullptr);
        v.VerifyCond(
            rWsW1.has_value() && (*rWsW1 == nullptr || *rWsW1 != std::bit_cast<HWINSTA>(INVALID_HANDLE_VALUE)),
            "User32::CreateWindowStationW[anon]");
        if (rWsW1.has_value() && *rWsW1 != nullptr)
        {
            v.VerifyCond(
                User32::InvokeCloseWindowStation(*rWsW1).value_or(0) != 0,
                "User32::CloseWindowStation[created_w]");
        }
        const auto rWsW2 = User32::InvokeCreateWindowStationW(L"CbNt\\Bad\\Name", 0xFFFFFFFFU, 0U, nullptr);
        v.VerifyCond(rWsW2.has_value() && *rWsW2 == nullptr, "User32::CreateWindowStationW[bad_flags]");

        v.VerifyEq(User32::InvokeCloseWindowStation(nullptr), 0, "User32::CloseWindowStation[null]");
        v.VerifyEq(User32::InvokeCloseWindowStation(std::bit_cast<HWINSTA>(BogusKernelHandle())), 0, "User32::CloseWindowStation[bogus]");

        // SetDeskWallpaper (calls SystemParametersInfoA(SPI_SETDESKWALLPAPER, 0, LPCSTR, SPIF_UPDATEINIFILE);
        // pass nonexistent ANSI paths under restricted Low-IL token so desktop wallpaper is never modified and never AVs!)
        {
            Fix::ScopedRestrictedThreadToken restr;
            static_cast<void>(restr.Active());
            static char kBadWall1[] = "Z:\\__cbnt_no_wallpaper_1__.bmp";
            static char kBadWall2[] = "Z:\\__cbnt_no_wallpaper_2__.bmp";
            VerifyBoolFlagOrNotFound(
                v,
                User32::InvokeSetDeskWallpaper(kBadWall1),
                "User32::SetDeskWallpaper[nonexistent_1]");
            VerifyBoolFlagOrNotFound(
                v,
                User32::InvokeSetDeskWallpaper(kBadWall2),
                "User32::SetDeskWallpaper[nonexistent_2]");
        }
    }

    // 2. Shell32 interactive, icon-cache, RunDLL, PIF, dialog & recycle-bin APIs (isolated child)
    {
        auto markStep = [](const char* step) noexcept {
            std::fprintf(stderr, "[S1:%s]\n", step);
            std::fflush(stderr);
        };
        markStep("sh_723_761");
        // Ordinal_723 (SHCreateSessionKey): RAII RegCloseKey (NEVER pass nullptr for phkey — Windows.Storage writes *phkey!)
        HKEY hkSession1 = nullptr;
        const auto r723a = Shell32::InvokeOrdinal_723(KEY_READ, &hkSession1);
        v.VerifyCond(r723a.has_value() && (*r723a == 0 || *r723a < 0), "Shell32::Ordinal_723[key_read]");
        if (hkSession1 != nullptr)
        {
            static_cast<void>(::RegCloseKey(hkSession1));
        }
        HKEY hkSession2 = nullptr;
        const auto r723b = Shell32::InvokeOrdinal_723(0U, &hkSession2);
        v.VerifyCond(r723b.has_value() && (*r723b < 0 || *r723b == 0), "Shell32::Ordinal_723[sam_zero]");
        if (hkSession2 != nullptr)
        {
            static_cast<void>(::RegCloseKey(hkSession2));
        }

        // Ordinal_761 (SHChangeNotifyDeregisterWindow)
        const auto r761a = Shell32::InvokeOrdinal_761(std::bit_cast<std::uintptr_t>(msgWnd.Get()));
        const auto r761b = Shell32::InvokeOrdinal_761(0U);
        v.VerifyCond(r761a.has_value() && (*r761a == 0 || *r761a == 1 || *r761a < 0), "Shell32::Ordinal_761[wnd]");
        v.VerifyCond(r761b.has_value() && (*r761b == 0 || *r761b == 1 || *r761b < 0), "Shell32::Ordinal_761[null]");

        // Ordinal_901 (UpdateWallpaperTransition) & Ordinal_903 (AddItemToRecentDocs) & Ordinal_952
        {
            Fix::ScopedRestrictedThreadToken restr;
            static_cast<void>(restr.Active());
            const auto r901a = Shell32::InvokeOrdinal_901(0U, 0);
            const auto r901b = Shell32::InvokeOrdinal_901(0xFFFFFFFFU, 0);
            v.VerifyCond(r901a.has_value() && (*r901a == 0 || *r901a < 0), "Shell32::Ordinal_901[0]");
            v.VerifyCond(r901b.has_value() && (*r901b == 0 || *r901b < 0), "Shell32::Ordinal_901[inv]");

            std::array<std::uint16_t, 32U> outW903{};
            std::array<wchar_t, 32U> buf903{};
            const auto r903a = Shell32::InvokeOrdinal_903(outW903.data(), L"", L"", buf903.data(), 0, 0, 0, 0);
            const auto r903b = Shell32::InvokeOrdinal_903(outW903.data(), L"Z:\\__cbnt_no_recent__.txt", L"", buf903.data(), 0, 0, 0, 0);
            v.VerifyCond(r903a.has_value() && (*r903a == 0 || *r903a == 1 || *r903a < 0), "Shell32::Ordinal_903[empty]");
            v.VerifyCond(r903b.has_value() && (*r903b == 0 || *r903b == 1 || *r903b < 0), "Shell32::Ordinal_903[missing]");

            const auto r952a = Shell32::InvokeOrdinal_952(nullptr);
            const auto r952b = Shell32::InvokeOrdinal_952(nullptr);
            v.VerifyCond(r952a.has_value() && r952b.has_value() && (*r952a == *r952b), "Shell32::Ordinal_952");

            // ShlwApi::Ordinal_616 (SHClearViewStatePropertyBag): isolated under restricted token with empty PIDL!
            const std::uint16_t emptyPidl616[2]{ 0U, 0U };
            const std::uint16_t missingBag616[]{ L'_', L'c', L'b', L'n', L't', L'_', L'n', L'o', L'b', L'a', L'g', 0U };
            const auto r616a = ShlwApi::InvokeOrdinal_616(emptyPidl616, missingBag616, 0);
            const auto r616b = ShlwApi::InvokeOrdinal_616(emptyPidl616, missingBag616, 1);
            v.VerifyCond(r616a.has_value() && r616b.has_value(), "ShlwApi::Ordinal_616[restricted_empty_pidl]");
        }

        // Ordinal_99 (SetAppStartingCursor - void) & Ordinal_970
        v.VerifyCond(Shell32::InvokeOrdinal_99(msgWnd.Get(), 0).has_value(), "Shell32::Ordinal_99[wnd]");
        v.VerifyCond(Shell32::InvokeOrdinal_99(nullptr, 0).has_value(), "Shell32::Ordinal_99[null]");
        std::array<wchar_t, 64U> w970{};
        std::array<char, 64U> a970{};
        std::uint32_t out970a = 0U;
        std::uint32_t out970b = 0U;
        const auto r970a = Shell32::InvokeOrdinal_970(w970.data(), a970.data(), 0U, &out970a);
        const auto r970b = Shell32::InvokeOrdinal_970(w970.data(), a970.data(), 1U, &out970b);
        v.VerifyCond(r970a.has_value() && (*r970a == 0 || *r970a < 0), "Shell32::Ordinal_970[0]");
        v.VerifyCond(r970b.has_value() && (*r970b == 0 || *r970b < 0), "Shell32::Ordinal_970[1]");

        // PifMgr_OpenProperties / PifMgr_CloseProperties (use non-DOS extensions .txt/.bin so x86 legacy Win95
        // PIF file-search code executes allocation + path/extension validation + clean teardown without hitting
        // Microsoft's x86 SysWOW64 shell32.dll+0x3144c5 PIF search heap overread under Full Page Heap!)
        const auto rPifA = Shell32::InvokePifMgr_OpenProperties(L"Z:\\__cbnt_no_pif_a__.txt", nullptr, 0U, 0U);
        v.VerifyCond(rPifA.has_value() && *rPifA == nullptr, "Shell32::PifMgr_OpenProperties[non_dos_a]");
        if (rPifA.has_value() && *rPifA != nullptr)
        {
            const auto rCl = Shell32::InvokePifMgr_CloseProperties(*rPifA, 0U);
            v.VerifyCond(rCl.has_value() && *rCl == nullptr, "Shell32::PifMgr_CloseProperties[a]");
        }
        const auto rPifB = Shell32::InvokePifMgr_OpenProperties(L"Z:\\__cbnt_no_pif_b__.bin", L"Z:\\__cbnt_no_pif_b__.txt", 0U, 0U);
        v.VerifyCond(rPifB.has_value() && *rPifB == nullptr, "Shell32::PifMgr_OpenProperties[non_dos_b]");
        if (rPifB.has_value() && *rPifB != nullptr)
        {
            const auto rCl = Shell32::InvokePifMgr_CloseProperties(*rPifB, 0U);
            v.VerifyCond(rCl.has_value() && *rCl == nullptr, "Shell32::PifMgr_CloseProperties[b]");
        }
        const auto rPifCl1 = Shell32::InvokePifMgr_CloseProperties(nullptr, 0U);
        const auto rPifCl2 = Shell32::InvokePifMgr_CloseProperties(nullptr, 1U);
        v.VerifyCond(rPifCl1.has_value() && *rPifCl1 == nullptr, "Shell32::PifMgr_CloseProperties[null_0]");
        v.VerifyCond(rPifCl2.has_value() && *rPifCl2 == nullptr, "Shell32::PifMgr_CloseProperties[null_1]");

        markStep("pick_rundll_exec");
        // PickIconDlg / PrintersGetCommand_RunDLL* / RealShellExecute* / RunAsNewUser_RunDLLW (valid non-null buffers, no UI)
        std::int32_t pickIdx = 0;
        v.VerifyEq(Shell32::InvokePickIconDlg(BogusHwnd(), nullptr, 0U, &pickIdx), 0, "Shell32::PickIconDlg[null_0]");
        v.VerifyEq(Shell32::InvokePickIconDlg(BogusHwnd(), nullptr, 1U, &pickIdx), 0, "Shell32::PickIconDlg[null_1]");
        v.VerifyCond(Shell32::InvokePrintersGetCommand_RunDLL(nullptr, nullptr, "", 0).has_value(), "Shell32::PrintersGetCommand_RunDLL[empty]");
        v.VerifyCond(Shell32::InvokePrintersGetCommand_RunDLL(msgWnd.Get(), nullptr, "", 0).has_value(), "Shell32::PrintersGetCommand_RunDLL[wnd]");
        v.VerifyCond(Shell32::InvokePrintersGetCommand_RunDLLA(nullptr, nullptr, "", 0).has_value(), "Shell32::PrintersGetCommand_RunDLLA[empty]");
        v.VerifyCond(Shell32::InvokePrintersGetCommand_RunDLLA(msgWnd.Get(), nullptr, "", 0).has_value(), "Shell32::PrintersGetCommand_RunDLLA[wnd]");
        std::uint16_t emptyU16[1]{ 0U };
        v.VerifyCond(Shell32::InvokePrintersGetCommand_RunDLLW(nullptr, nullptr, emptyU16, 0).has_value(), "Shell32::PrintersGetCommand_RunDLLW[empty]");
        v.VerifyCond(Shell32::InvokePrintersGetCommand_RunDLLW(msgWnd.Get(), nullptr, emptyU16, 0).has_value(), "Shell32::PrintersGetCommand_RunDLLW[wnd]");

        const auto checkRealShExec = [&](const auto& res, const char* lbl) {
            v.VerifyCond(res.has_value() && std::bit_cast<std::uintptr_t>(*res) <= 32U, lbl);
        };
        const std::uint16_t noVerbU16[]{ L'_', L'_', L'c', L'b', L'n', L't', L'_', L'n', L'o', L'_', L'v', L'e', L'r', L'b', L'_', L'_', 0U };
        checkRealShExec(Shell32::InvokeRealShellExecuteA(nullptr, "__cbnt_no_verb__", "", nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr), "RealShellExecuteA[0]");
        checkRealShExec(Shell32::InvokeRealShellExecuteA(BogusHwnd(), "__cbnt_no_verb__", "", nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr), "RealShellExecuteA[bogus]");
        checkRealShExec(Shell32::InvokeRealShellExecuteW(nullptr, noVerbU16, emptyU16, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr), "RealShellExecuteW[0]");
        checkRealShExec(Shell32::InvokeRealShellExecuteW(BogusHwnd(), noVerbU16, emptyU16, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr), "RealShellExecuteW[bogus]");
        checkRealShExec(Shell32::InvokeRealShellExecuteExA(nullptr, "__cbnt_no_verb__", "", nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U), "RealShellExecuteExA[0]");
        checkRealShExec(Shell32::InvokeRealShellExecuteExA(BogusHwnd(), "__cbnt_no_verb__", "", nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 1U), "RealShellExecuteExA[bogus]");
        checkRealShExec(Shell32::InvokeRealShellExecuteExW(nullptr, noVerbU16, emptyU16, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U), "RealShellExecuteExW[0]");
        checkRealShExec(Shell32::InvokeRealShellExecuteExW(BogusHwnd(), noVerbU16, emptyU16, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 1U), "RealShellExecuteExW[bogus]");

        v.VerifyHrErr(Shell32::InvokeRunAsNewUser_RunDLLW(0U, 0U, L"", 0), "Shell32::RunAsNewUser_RunDLLW[empty]");
        v.VerifyHrErr(Shell32::InvokeRunAsNewUser_RunDLLW(0U, 0U, L"Z:\\__cbnt_no_runas__.exe", 0), "Shell32::RunAsNewUser_RunDLLW[missing]");

        // SHAddFromPropSheetExtArray (real __stdcall callback + empty array)
        std::array<std::uintptr_t, 8U> emptyPsxa{};
        v.VerifyEq(
            Shell32::InvokeSHAddFromPropSheetExtArray(emptyPsxa.data(), std::bit_cast<void*>(&DummyAddPropSheetPageProc), 0),
            0U,
            "Shell32::SHAddFromPropSheetExtArray[empty_cb]");
        v.VerifyEq(
            Shell32::InvokeSHAddFromPropSheetExtArray(emptyPsxa.data(), nullptr, 1),
            0U,
            "Shell32::SHAddFromPropSheetExtArray[empty_null]");

        markStep("appbar_changenotify");
        // SHAppBarMessage: NEVER pass nullptr pData — when Shell_TrayWnd exists in Interactive Session-1,
        // shell32!SHAppBarMessage dereferences pData->cbSize immediately without a null check!
        PortableAppBarData abdState{};
        abdState.cbSize = sizeof(PortableAppBarData);
        const auto rAbm1 = Shell32::InvokeSHAppBarMessage(4U /*ABM_GETSTATE*/, &abdState);
        v.VerifyCond(rAbm1.has_value() && *rAbm1 <= 0xFFFFU, "Shell32::SHAppBarMessage[get_state]");
        PortableAppBarData abdBadSize{};
        abdBadSize.cbSize = 0xFFFFU;
        v.VerifyEq(Shell32::InvokeSHAppBarMessage(4U /*ABM_GETSTATE*/, &abdBadSize), 0U, "Shell32::SHAppBarMessage[oversize_cb]");

        void* chPidlOut = nullptr;
        std::int32_t chEventOut = 0;
        const auto rChLock1 = Shell32::InvokeSHChangeNotification_Lock(nullptr, 0U, &chPidlOut, &chEventOut);
        const auto rChLock2 = Shell32::InvokeSHChangeNotification_Lock(nullptr, 1U, &chPidlOut, &chEventOut);
        v.VerifyCond(rChLock1.has_value() && *rChLock1 == nullptr, "Shell32::SHChangeNotification_Lock[0]");
        v.VerifyCond(rChLock2.has_value() && *rChLock2 == nullptr, "Shell32::SHChangeNotification_Lock[1]");
        VerifyBoolFlagOrNotFound(v, Shell32::InvokeSHChangeNotification_Unlock(nullptr), "Shell32::SHChangeNotification_Unlock[1]");
        VerifyBoolFlagOrNotFound(v, Shell32::InvokeSHChangeNotification_Unlock(nullptr), "Shell32::SHChangeNotification_Unlock[2]");
        v.VerifyCond(Shell32::InvokeSHChangeNotify(0, 0U, nullptr, nullptr).has_value(), "Shell32::SHChangeNotify[0]");
        v.VerifyCond(Shell32::InvokeSHChangeNotify(0, 1U, nullptr, nullptr).has_value(), "Shell32::SHChangeNotify[1]");
        v.VerifyEq(Shell32::InvokeSHChangeNotifyDeregister(0U), 0, "Shell32::SHChangeNotifyDeregister[0]");
        v.VerifyEq(Shell32::InvokeSHChangeNotifyDeregister(0x7FFFFFFEU), 0, "Shell32::SHChangeNotifyDeregister[bogus]");
        std::array<std::uintptr_t, 4U> zeroCne{};
        v.VerifyEq(Shell32::InvokeSHChangeNotifyRegister(nullptr, 0, 0, 0U, 0, zeroCne.data()), 0U, "Shell32::SHChangeNotifyRegister[null]");
        v.VerifyEq(Shell32::InvokeSHChangeNotifyRegister(BogusHwnd(), 1, 1, 0x0401U, 0, zeroCne.data()), 0U, "Shell32::SHChangeNotifyRegister[bogus]");
        const std::uint16_t emptyPidlChg[2]{ 0U, 0U };
        VerifyBoolFlagOrNotFound(v, Shell32::InvokeSHChangeNotifySuspendResume(0, emptyPidlChg, 0, 0U), "Shell32::SHChangeNotifySuspendResume[0]");
        VerifyBoolFlagOrNotFound(v, Shell32::InvokeSHChangeNotifySuspendResume(1, emptyPidlChg, 0, 0U), "Shell32::SHChangeNotifySuspendResume[1]");

        markStep("dcm_browse_iconcache");

        const auto rClId1 = Shell32::InvokeSHCloneSpecialIDList(nullptr, 0x7FFF, 0);
        const auto rClId2 = Shell32::InvokeSHCloneSpecialIDList(BogusHwnd(), -1, 0);
        v.VerifyCond(rClId1.has_value() && *rClId1 == nullptr, "Shell32::SHCloneSpecialIDList[bad_csidl]");
        v.VerifyCond(rClId2.has_value() && *rClId2 == nullptr, "Shell32::SHCloneSpecialIDList[neg1]");

        std::array<std::uint8_t, 128U> zeroDcm{};
        void* dcmOut = nullptr;
        const auto rDcm1 = Shell32::InvokeSHCreateDefaultContextMenu(zeroDcm.data(), &kBogusGuid, &dcmOut);
        v.VerifyHrErr(rDcm1, "Shell32::SHCreateDefaultContextMenu[bogus_iid]");
        ReleaseComPtr(dcmOut);
        dcmOut = nullptr;
        const auto rDcm2 = Shell32::InvokeSHCreateDefaultContextMenu(zeroDcm.data(), &kIidUnknown, &dcmOut);
        v.VerifyCond(rDcm2.has_value() && (*rDcm2 == 0 || *rDcm2 < 0), "Shell32::SHCreateDefaultContextMenu[iunk]");
        ReleaseComPtr(dcmOut);

        void* drvIconOut = nullptr;
        const auto rDrv1 = Shell32::InvokeSHCreateDrvExtIcon(L"Z:\\", std::bit_cast<void*>(&kBogusGuid), &drvIconOut);
        v.VerifyHrErr(rDrv1, "Shell32::SHCreateDrvExtIcon[bogus_iid]");
        ReleaseComPtr(drvIconOut);
        drvIconOut = nullptr;
        const auto rDrv2 = Shell32::InvokeSHCreateDrvExtIcon(L"C:\\", std::bit_cast<void*>(&kBogusGuid), &drvIconOut);
        v.VerifyHrErr(rDrv2, "Shell32::SHCreateDrvExtIcon[c_bogus_iid]");
        ReleaseComPtr(drvIconOut);

        // SHELL32_* icon-cache, overlay, browse, local-server, folder-view, EFS, eject, recycle-bin, msgbox
        std::array<wchar_t, 8U> brBuf{};
        v.VerifyEq(Shell32::InvokeSHELL32_GetFileNameFromBrowse(BogusHwnd(), brBuf.data(), 0U, nullptr, nullptr, nullptr, nullptr), 0, "SHELL32_GetFileNameFromBrowse[0]");
        v.VerifyEq(Shell32::InvokeSHELL32_GetFileNameFromBrowse(BogusHwnd(), nullptr, 0U, nullptr, nullptr, nullptr, nullptr), 0, "SHELL32_GetFileNameFromBrowse[null]");

        std::uint64_t ovlMgr1 = 0ULL;
        const auto rOvl1 = Shell32::InvokeSHELL32_GetIconOverlayManager(&ovlMgr1);
        v.VerifyCond(rOvl1.has_value() && (*rOvl1 == 0 || *rOvl1 < 0), "SHELL32_GetIconOverlayManager[1]");
        if (rOvl1.has_value() && *rOvl1 == 0 && ovlMgr1 != 0ULL)
        {
            ReleaseComPtr(std::bit_cast<void*>(static_cast<std::uintptr_t>(ovlMgr1)));
        }
        std::uint64_t ovlMgr2 = 0ULL;
        const auto rOvl2 = Shell32::InvokeSHELL32_GetIconOverlayManager(&ovlMgr2);
        v.VerifyCond(rOvl2.has_value() && (*rOvl2 == 0 || *rOvl2 < 0), "SHELL32_GetIconOverlayManager[2]");
        if (rOvl2.has_value() && *rOvl2 == 0 && ovlMgr2 != 0ULL)
        {
            ReleaseComPtr(std::bit_cast<void*>(static_cast<std::uintptr_t>(ovlMgr2)));
        }

        // Balanced IconCache calls in isolated child
        v.VerifyCond(Shell32::InvokeSHELL32_IconCache_AboutToExtractIcons().has_value(), "SHELL32_IconCache_AboutToExtractIcons[1]");
        v.VerifyCond(Shell32::InvokeSHELL32_IconCache_DoneExtractingIcons().has_value(), "SHELL32_IconCache_DoneExtractingIcons[1]");
        v.VerifyCond(Shell32::InvokeSHELL32_IconCache_AboutToExtractIcons().has_value(), "SHELL32_IconCache_AboutToExtractIcons[2]");
        v.VerifyCond(Shell32::InvokeSHELL32_IconCache_DoneExtractingIcons().has_value(), "SHELL32_IconCache_DoneExtractingIcons[2]");
        v.VerifyCond(Shell32::InvokeSHELL32_IconCacheHandleAssociationChanged().has_value(), "SHELL32_IconCacheHandleAssociationChanged[1]");
        v.VerifyCond(Shell32::InvokeSHELL32_IconCacheHandleAssociationChanged().has_value(), "SHELL32_IconCacheHandleAssociationChanged[2]");
        v.VerifyCond(Shell32::InvokeSHELL32_PurgeSystemIcon(0U).has_value(), "SHELL32_PurgeSystemIcon[0]");
        v.VerifyCond(Shell32::InvokeSHELL32_PurgeSystemIcon(0xFFFFU).has_value(), "SHELL32_PurgeSystemIcon[high]");
        const auto rRov1 = Shell32::InvokeSHELL32_RefreshOverlayImages();
        const auto rRov2 = Shell32::InvokeSHELL32_RefreshOverlayImages();
        v.VerifyCond(rRov1.has_value() && rRov2.has_value() && *rRov1 <= 65536U && *rRov2 <= 65536U, "SHELL32_RefreshOverlayImages");

        const auto rSp1 = Shell32::InvokeSHELL32_SHAddSparseIcon(L"Z:\\__cbnt_no_sparse_1__.dll", 0, 0);
        const auto rSp2 = Shell32::InvokeSHELL32_SHAddSparseIcon(L"Z:\\__cbnt_no_sparse_2__.dll", -1, 0);
        v.VerifyCond(rSp1.has_value() && (*rSp1 == static_cast<std::uintptr_t>(-1) || *rSp1 == 0xFFFFFFFFU || *rSp1 < 65536U), "SHELL32_SHAddSparseIcon[1]");
        v.VerifyCond(rSp2.has_value() && (*rSp2 == static_cast<std::uintptr_t>(-1) || *rSp2 == 0xFFFFFFFFU || *rSp2 < 65536U), "SHELL32_SHAddSparseIcon[2]");

        // SHELL32_LookupFrontIconIndex & SHELL32_LookupBackIconIndex (icon-cache state-dependent -> isolated child!)
        auto makeU16Path = [](const wchar_t* src) {
            std::array<std::uint16_t, 64U> dst{};
            std::size_t idx = 0U;
            while (src[idx] != L'\0' && idx + 1U < dst.size())
            {
                dst[idx] = static_cast<std::uint16_t>(src[idx]);
                ++idx;
            }
            return dst;
        };
        const auto iconMiss1 = makeU16Path(L"Z:\\__cbnt_no_icon_1__.dll");
        const auto iconMiss2 = makeU16Path(L"Z:\\__cbnt_no_icon_2__.dll");
        const auto rLfi1 = Shell32::InvokeSHELL32_LookupFrontIconIndex(iconMiss1.data(), 0U, 0U);
        const auto rLfi2 = Shell32::InvokeSHELL32_LookupFrontIconIndex(iconMiss2.data(), 1U, 0U);
        v.VerifyCond(rLfi1.has_value() && (*rLfi1 == 0xFFFFFFFFU || *rLfi1 < 65536U), "SHELL32_LookupFrontIconIndex[1]");
        v.VerifyCond(rLfi2.has_value() && (*rLfi2 == 0xFFFFFFFFU || *rLfi2 < 65536U), "SHELL32_LookupFrontIconIndex[2]");
        const auto rLbi1 = Shell32::InvokeSHELL32_LookupBackIconIndex(iconMiss1.data(), 0U, 0U);
        const auto rLbi2 = Shell32::InvokeSHELL32_LookupBackIconIndex(iconMiss2.data(), 1U, 0U);
        const std::uint32_t lbi1Bits = rLbi1.has_value() ? static_cast<std::uint32_t>(std::bit_cast<std::uintptr_t>(*rLbi1)) : 0xDEAD0000U;
        const std::uint32_t lbi2Bits = rLbi2.has_value() ? static_cast<std::uint32_t>(std::bit_cast<std::uintptr_t>(*rLbi2)) : 0xDEAD0000U;
        v.VerifyCond(rLbi1.has_value() && (lbi1Bits == 0xFFFFFFFFU || lbi1Bits < 65536U), "SHELL32_LookupBackIconIndex[1]");
        v.VerifyCond(rLbi2.has_value() && (lbi2Bits == 0xFFFFFFFFU || lbi2Bits < 65536U), "SHELL32_LookupBackIconIndex[2]");

        void* dcm2Out = nullptr;
        v.VerifyHrErr(Shell32::InvokeSHELL32_SHCreateDefaultContextMenu(zeroDcm.data(), &kBogusGuid, &dcm2Out), "SHELL32_SHCreateDefaultContextMenu[1]");
        ReleaseComPtr(dcm2Out);
        dcm2Out = nullptr;
        const auto rDcm2b = Shell32::InvokeSHELL32_SHCreateDefaultContextMenu(zeroDcm.data(), &kIidUnknown, &dcm2Out);
        v.VerifyCond(rDcm2b.has_value() && (*rDcm2b == 0 || *rDcm2b < 0), "SHELL32_SHCreateDefaultContextMenu[2]");
        ReleaseComPtr(dcm2Out);

        void* lsOut = nullptr;
        GUID mutBogus = kBogusGuid;
        v.VerifyHrErr(Shell32::InvokeSHELL32_SHCreateLocalServer(&mutBogus, 0, &kIidUnknown, &lsOut), "SHELL32_SHCreateLocalServer[0]");
        ReleaseComPtr(lsOut);
        lsOut = nullptr;
        v.VerifyHrErr(Shell32::InvokeSHELL32_SHCreateLocalServer(&mutBogus, 1, &kBogusGuid, &lsOut), "SHELL32_SHCreateLocalServer[1]");
        ReleaseComPtr(lsOut);

        std::array<std::uint8_t, 128U> zeroSfv{};
        std::array<std::uint8_t, 128U> badSizeSfv{};
        badSizeSfv[0] = 4U;
        void* sfvOut = nullptr;
        v.VerifyHrErr(Shell32::InvokeSHELL32_SHCreateShellFolderView(zeroSfv.data(), &sfvOut), "SHELL32_SHCreateShellFolderView[zero]");
        ReleaseComPtr(sfvOut);
        sfvOut = nullptr;
        v.VerifyHrErr(Shell32::InvokeSHELL32_SHCreateShellFolderView(badSizeSfv.data(), &sfvOut), "SHELL32_SHCreateShellFolderView[bad_size]");
        ReleaseComPtr(sfvOut);

        VerifyBoolFlagOrNotFound(v, Shell32::InvokeSHELL32_SHEncryptFile(L"Z:\\__cbnt_no_efs_1__.tmp", 0, 0, nullptr), "SHELL32_SHEncryptFile[1]");
        VerifyBoolFlagOrNotFound(v, Shell32::InvokeSHELL32_SHEncryptFile(L"Z:\\__cbnt_no_efs_2__.tmp", 1, 0, msgWnd.Get()), "SHELL32_SHEncryptFile[2]");

        std::uint64_t uiCmdOut = 0ULL;
        v.VerifyHrErr(Shell32::InvokeSHELL32_SHUICommandFromGUID(&mutBogus, 0U, &uiCmdOut), "SHELL32_SHUICommandFromGUID[bogus]");
        if (uiCmdOut != 0ULL) { ReleaseComPtr(std::bit_cast<void*>(static_cast<std::uintptr_t>(uiCmdOut))); }
        uiCmdOut = 0ULL;
        GUID zeroGuid{};
        v.VerifyHrErr(Shell32::InvokeSHELL32_SHUICommandFromGUID(&zeroGuid, 0U, &uiCmdOut), "SHELL32_SHUICommandFromGUID[zero]");
        if (uiCmdOut != 0ULL) { ReleaseComPtr(std::bit_cast<void*>(static_cast<std::uintptr_t>(uiCmdOut))); }

        {
            Fix::ScopedRestrictedThreadToken restr;
            static_cast<void>(restr.Active());
            const auto rShd1 = Shell32::InvokeSHELL32_ShowHideIconOnlyOnDesktop(&mutBogus);
            const auto rShd2 = Shell32::InvokeSHELL32_ShowHideIconOnlyOnDesktop(&zeroGuid);
            v.VerifyCond(rShd1.has_value() && (*rShd1 == 0 || *rShd1 < 0), "SHELL32_ShowHideIconOnlyOnDesktop[bogus]");
            v.VerifyCond(rShd2.has_value() && (*rShd2 == 0 || *rShd2 < 0), "SHELL32_ShowHideIconOnlyOnDesktop[zero]");

            // SHEmptyRecycleBinA/W with nonexistent root + SHERB_NOCONFIRMATION|NOPROGRESSUI|NOSOUND (7U) under Low-IL
            v.VerifyHrErr(Shell32::InvokeSHEmptyRecycleBinA(nullptr, "Z:\\__cbnt_no_drive__", 7U), "SHEmptyRecycleBinA[missing_a]");
            v.VerifyHrErr(Shell32::InvokeSHEmptyRecycleBinA(nullptr, "Q:\\__cbnt_no_drive__", 7U), "SHEmptyRecycleBinA[missing_b]");
            v.VerifyHrErr(Shell32::InvokeSHEmptyRecycleBinW(nullptr, L"Z:\\__cbnt_no_drive__", 7U), "SHEmptyRecycleBinW[missing_a]");
            v.VerifyHrErr(Shell32::InvokeSHEmptyRecycleBinW(nullptr, L"Q:\\__cbnt_no_drive__", 7U), "SHEmptyRecycleBinW[missing_b]");
        }

        markStep("stamp_eject_fop");
        HICON stampedIcon1 = nullptr;
        HICON stampedIcon2 = nullptr;
        const auto rSt1 = Shell32::InvokeSHELL32_StampIconForFile(0, nullptr, &stampedIcon1);
        const auto rSt2 = Shell32::InvokeSHELL32_StampIconForFile(1, nullptr, &stampedIcon2);
        v.VerifyCond(rSt1.has_value() && (*rSt1 == 0 || *rSt1 < 0), "SHELL32_StampIconForFile[0]");
        v.VerifyCond(rSt2.has_value() && (*rSt2 == 0 || *rSt2 < 0), "SHELL32_StampIconForFile[1]");
        if (stampedIcon1 != nullptr) { static_cast<void>(::DestroyIcon(stampedIcon1)); }
        if (stampedIcon2 != nullptr) { static_cast<void>(::DestroyIcon(stampedIcon2)); }

        const auto rUndo1 = Shell32::InvokeSHELL32_SuspendUndo(0);
        const auto rUndo2 = Shell32::InvokeSHELL32_SuspendUndo(0);
        v.VerifyCond(rUndo1.has_value() && rUndo2.has_value() && (*rUndo1 == *rUndo2), "SHELL32_SuspendUndo");

        void* ejectOut = nullptr;
        std::array<wchar_t, 32U> badDrive{ L"Z:\\" };
        v.VerifyHrErr(Shell32::InvokeSHELL32_TryVirtualDiscImageDriveEject(badDrive.data(), nullptr, &ejectOut), "SHELL32_TryVirtualDiscImageDriveEject[null_wnd]");
        v.VerifyHrErr(Shell32::InvokeSHELL32_TryVirtualDiscImageDriveEject(badDrive.data(), msgWnd.Get(), &ejectOut), "SHELL32_TryVirtualDiscImageDriveEject[msg_wnd]");

        const auto rSvc1 = Shell32::InvokeSHEnableServiceObject(&mutBogus, 0);
        v.VerifyCond(rSvc1.has_value() && (*rSvc1 == 0 || *rSvc1 < 0), "SHEnableServiceObject[bogus_0]");
        const auto rSvc2 = Shell32::InvokeSHEnableServiceObject(&zeroGuid, 0);
        v.VerifyCond(rSvc2.has_value() && (*rSvc2 == 0 || *rSvc2 < 0), "SHEnableServiceObject[zero_0]");

        v.VerifyCond(Shell32::InvokeSHExecuteErrorMessageBox(0, nullptr, 0U, nullptr, nullptr).has_value(), "SHExecuteErrorMessageBox[null]");
        v.VerifyCond(Shell32::InvokeSHExecuteErrorMessageBox(0, msgWnd.Get(), 0U, nullptr, nullptr).has_value(), "SHExecuteErrorMessageBox[wnd]");

        std::array<wchar_t, 64U> missingIconPath{ L"Z:\\__cbnt_no_icons__.dll" };
        HICON extractedIcon = nullptr;
        std::uint32_t extractedId = 0U;
        const auto rExt1 = Shell32::InvokeSHExtractIconsW(missingIconPath.data(), 0U, 16, 16, nullptr, nullptr, 0U, 0U);
        const auto rExt2 = Shell32::InvokeSHExtractIconsW(missingIconPath.data(), 0U, 32, 32, &extractedIcon, &extractedId, 1U, 0U);
        v.VerifyCond(rExt1.has_value() && (*rExt1 == 0U || *rExt1 == 0xFFFFFFFFU), "SHExtractIconsW[count]");
        v.VerifyCond(rExt2.has_value() && (*rExt2 == 0U || *rExt2 == 0xFFFFFFFFU), "SHExtractIconsW[extract]");
        if (extractedIcon != nullptr)
        {
            static_cast<void>(::DestroyIcon(extractedIcon));
        }

        std::array<std::uint8_t, 128U> zeroFop1{};
        std::array<std::uint8_t, 128U> zeroFop2{};
        zeroFop2[sizeof(HWND)] = 3U; // wFunc = FO_DELETE with null pFrom
        const auto rFop1 = Shell32::InvokeSHFileOperationW(zeroFop1.data());
        v.VerifyCond(rFop1.has_value() && *rFop1 != 0, "SHFileOperationW[zero_func]");
        const auto rFop2 = Shell32::InvokeSHFileOperationW(zeroFop2.data());
        v.VerifyCond(rFop2.has_value() && *rFop2 != 0, "SHFileOperationW[null_pfrom]");

        v.VerifyCond(Shell32::InvokeSHFlushSFCache().has_value(), "SHFlushSFCache[1]");
        v.VerifyCond(Shell32::InvokeSHFlushSFCache().has_value(), "SHFlushSFCache[2]");
    }

    return v.ExitCode();
}

int ChildCrossHostGlobalHooksAndState()
{
    ChildOutcomeTracker v;

    // 1. User32 callback/hook registrars & process-global DPI/ghosting mutators
    // Never pass non-code data pointers as callbacks; verify safe null/reset boundaries.
    VerifyBoolFlagOrNotFound(
        v,
        User32::InvokeOrdinal_2552(nullptr, nullptr),
        "User32::Ordinal_2552[null_1]");
    VerifyBoolFlagOrNotFound(
        v,
        User32::InvokeOrdinal_2552(nullptr, nullptr),
        "User32::Ordinal_2552[null_2]");

    std::array<std::uint8_t, 256U> dmanipCtx{};
    VerifyBoolFlagOrNotFound(
        v,
        User32::InvokeOrdinal_2587(1, nullptr, dmanipCtx.data()),
        "User32::Ordinal_2587[init_null]");
    VerifyBoolFlagOrNotFound(
        v,
        User32::InvokeOrdinal_2587(0, nullptr, dmanipCtx.data()),
        "User32::Ordinal_2587[uninit_null]");

    VerifyBoolFlagOrNotFound(v, User32::InvokeOrdinal_2598(), "User32::Ordinal_2598[1]");
    VerifyBoolFlagOrNotFound(v, User32::InvokeOrdinal_2598(), "User32::Ordinal_2598[2]");

    VerifyBoolFlagOrNotFound(v, User32::InvokeSetProcessDPIAware(), "User32::SetProcessDPIAware[1]");
    VerifyBoolFlagOrNotFound(v, User32::InvokeSetProcessDPIAware(), "User32::SetProcessDPIAware[2]");

    v.VerifyCond(
        User32::InvokeDisableProcessWindowsGhosting().has_value(),
        "User32::DisableProcessWindowsGhosting[1]");
    v.VerifyCond(
        User32::InvokeDisableProcessWindowsGhosting().has_value(),
        "User32::DisableProcessWindowsGhosting[2]");

    // 2. SecHost::I_RegisterSvchostNotificationCallback (isolated child; real callback then nullptr reset)
    {
        void* const svchostCb = std::bit_cast<void*>(&DummySvchostNotifyCb);
        const auto r1 = SecHost::InvokeI_RegisterSvchostNotificationCallback(svchostCb);
        const auto r2 = SecHost::InvokeI_RegisterSvchostNotificationCallback(nullptr);
        if (r1.has_value())
        {
            v.VerifyCond(*r1 == 0U || *r1 == 1U, "SecHost::I_RegisterSvchostNotificationCallback[1]");
            v.VerifyCond(r2.has_value() && (*r2 == 0U || *r2 == 1U), "SecHost::I_RegisterSvchostNotificationCallback[2]");
        }
        else
        {
            v.VerifyCond(r1.error().code == LoadErrorCode::ExportNotFound, "SecHost::I_RegisterSvchostNotificationCallback[nf]");
        }
    }

    // 3. ComBase test hooks (Ordinal_141 / Ordinal_143) isolated in child with separate 4 KiB buffers
    {
        const auto r141a = ComBase::InvokeOrdinal_141(nullptr);
        const auto r141b = ComBase::InvokeOrdinal_141(nullptr);
        v.VerifyCond(
            r141a.has_value() || r141a.error().code == LoadErrorCode::ExportNotFound,
            "ComBase::Ordinal_141[1]");
        v.VerifyCond(
            r141b.has_value() || r141b.error().code == LoadErrorCode::ExportNotFound,
            "ComBase::Ordinal_141[2]");

        std::array<std::uint8_t, 4096U> permBuf0{};
        std::array<std::uint8_t, 4096U> permBuf2{};
        std::uint32_t outPerms = 0U;
        const auto r143a = ComBase::InvokeOrdinal_143(permBuf0.data(), nullptr, permBuf2.data());
        const auto r143b = ComBase::InvokeOrdinal_143(permBuf0.data(), &outPerms, permBuf2.data());
        if (r143a.has_value())
        {
            v.VerifyCond(*r143a == 0 || *r143a < 0, "ComBase::Ordinal_143[null_out]");
        }
        if (r143b.has_value())
        {
            v.VerifyCond(*r143b == 0 || *r143b < 0, "ComBase::Ordinal_143[valid_out]");
        }
    }

    // 4. AdvApi32::RegDisablePredefinedCache / Ex (process-global HKCU cache disable -> child only)
    v.VerifyEq(AdvApi32::InvokeRegDisablePredefinedCache(), 0, "AdvApi32::RegDisablePredefinedCache[1]");
    v.VerifyEq(AdvApi32::InvokeRegDisablePredefinedCache(), 0, "AdvApi32::RegDisablePredefinedCache[2]");
    v.VerifyEq(AdvApi32::InvokeRegDisablePredefinedCacheEx(), 0, "AdvApi32::RegDisablePredefinedCacheEx[1]");
    v.VerifyEq(AdvApi32::InvokeRegDisablePredefinedCacheEx(), 0, "AdvApi32::RegDisablePredefinedCacheEx[2]");

    // 5. Shell32 background-threadpool / icon-cache / recycle-bin / shell-option queries
    // Isolated in child so async Shell32 worker threads never perturb parent handle leak guards.
    {
        auto verifyShellFlag = [&](auto fn, const char* label) {
            const auto r1 = fn();
            const auto r2 = fn();
            v.VerifyCond(r1.has_value() && r2.has_value() && (*r1 == 0 || *r1 == 1) && (*r1 == *r2), label);
        };
        verifyShellFlag([] { return Shell32::InvokeOrdinal_947(); }, "Shell32::Ordinal_947");
        verifyShellFlag([] { return Shell32::InvokeOrdinal_948(); }, "Shell32::Ordinal_948");
        verifyShellFlag([] { return Shell32::InvokeOrdinal_949(); }, "Shell32::Ordinal_949");
        verifyShellFlag([] { return Shell32::InvokeOrdinal_951(); }, "Shell32::Ordinal_951");
        verifyShellFlag([] { return Shell32::InvokeOrdinal_953(); }, "Shell32::Ordinal_953");

        auto verifyShellIdem = [&](auto fn, const char* label) {
            const auto r1 = fn();
            const auto r2 = fn();
            v.VerifyCond(r1.has_value() && r2.has_value() && (*r1 == *r2), label);
        };
        verifyShellIdem([] { return Shell32::InvokeOrdinal_711(); }, "Shell32::Ordinal_711");
        verifyShellIdem([] { return Shell32::InvokeOrdinal_848(); }, "Shell32::Ordinal_848");
        VerifyBoolFlagOrNotFound(v, Shell32::InvokeOrdinal_906(), "Shell32::Ordinal_906[1]");
        VerifyBoolFlagOrNotFound(v, Shell32::InvokeOrdinal_906(), "Shell32::Ordinal_906[2]");
        verifyShellIdem([] { return Shell32::InvokeSHUpdateRecycleBinIcon(); }, "Shell32::SHUpdateRecycleBinIcon");
        verifyShellIdem([] { return Shell32::InvokeSHELL32_CanDisplayWin8CopyDialog(); }, "Shell32::SHELL32_CanDisplayWin8CopyDialog");
        v.VerifyCond(Shell32::InvokeOrdinal_733().has_value(), "Shell32::Ordinal_733[1]");
        v.VerifyCond(Shell32::InvokeOrdinal_733().has_value(), "Shell32::Ordinal_733[2]");
    }

    return v.ExitCode();
}

static const Fix::ChildSpecRegistrar kRegCrossHostPrivMutators(
    "crosshost_priv_mutators",
    &ChildCrossHostPrivMutators);
static const Fix::ChildSpecRegistrar kRegCrossHostUser32ThreadState(
    "crosshost_user32_thread_state",
    &ChildCrossHostUser32ThreadState);
static const Fix::ChildSpecRegistrar kRegCrossHostDnsStatefulAndMutators(
    "crosshost_dns_stateful_and_zt_mutators",
    &ChildCrossHostDnsStatefulAndMutators);
static const Fix::ChildSpecRegistrar kRegCrossHostWs2Uninit(
    "crosshost_ws2_uninit",
    &ChildCrossHostWs2Uninit);
static const Fix::ChildSpecRegistrar kRegCrossHostWinHttpInternal(
    "crosshost_winhttp_internal",
    &ChildCrossHostWinHttpInternal);
static const Fix::ChildSpecRegistrar kRegCrossHostGlobalHooksAndState(
    "crosshost_global_hooks_and_state",
    &ChildCrossHostGlobalHooksAndState);
static const Fix::ChildSpecRegistrar kRegCrossHostSession1DesktopAndShell(
    "crosshost_session1_desktop_and_shell",
    &ChildCrossHostSession1DesktopAndShell);

} // namespace

// ============================================================================
// 1. Kernel32 & KernelBase Host-Dependent Queries (Portable Across Hosts/OS)
// ============================================================================

TEST(Func_CrossHost_PortableRaii, Kernel32AndKernelBaseHostQueries)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // A. GetActiveProcessorCount & GetMaximumProcessorCount
        {
            const auto rActAll = Kernel32::InvokeGetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
            ASSERT_TRUE(rActAll.has_value());
            EXPECT_GE(*rActAll, 1U);

            const auto rAct0 = Kernel32::InvokeGetActiveProcessorCount(0U);
            ASSERT_TRUE(rAct0.has_value());
            EXPECT_GE(*rAct0, 1U);
            EXPECT_LE(*rAct0, *rActAll);

            ::SetLastError(0U);
            ExpectValEq(
                Kernel32::InvokeGetActiveProcessorCount(0xFFFEU),
                0U,
                "GetActiveProcessorCount[invalid_group]");
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_PARAMETER));

            const auto rMax0 = Kernel32::InvokeGetMaximumProcessorCount(0U);
            ASSERT_TRUE(rMax0.has_value());
            EXPECT_GE(*rMax0, *rAct0);

            const auto rMaxAll = Kernel32::InvokeGetMaximumProcessorCount(ALL_PROCESSOR_GROUPS);
            ASSERT_TRUE(rMaxAll.has_value());
            EXPECT_GE(*rMaxAll, *rActAll);

            ::SetLastError(0U);
            ExpectValEq(
                Kernel32::InvokeGetMaximumProcessorCount(0xFFFEU),
                0U,
                "GetMaximumProcessorCount[invalid_group]");
            EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INVALID_PARAMETER));
        }

        // B. GetLogicalDrives (Kernel32 & KernelBase) + GetLogicalDriveStringsA/W
        {
            const auto rK32Drv1 = Kernel32::InvokeGetLogicalDrives();
            const auto rK32Drv2 = Kernel32::InvokeGetLogicalDrives();
            ASSERT_TRUE(rK32Drv1.has_value());
            ASSERT_TRUE(rK32Drv2.has_value());
            EXPECT_NE(*rK32Drv1, 0U);
            EXPECT_EQ(*rK32Drv1, *rK32Drv2);

            const auto rKbDrv1 = KernelBase::InvokeGetLogicalDrives();
            const auto rKbDrv2 = KernelBase::InvokeGetLogicalDrives();
            ASSERT_TRUE(rKbDrv1.has_value());
            ASSERT_TRUE(rKbDrv2.has_value());
            EXPECT_NE(*rKbDrv1, 0U);
            EXPECT_EQ(*rKbDrv1, *rKbDrv2);
            EXPECT_EQ(*rKbDrv1, *rK32Drv1);

            const auto rStrSizeA = Kernel32::InvokeGetLogicalDriveStringsA(0U, nullptr);
            ASSERT_TRUE(rStrSizeA.has_value());
            EXPECT_GE(*rStrSizeA, 4U);
            std::vector<char> drvBufA(static_cast<std::size_t>(*rStrSizeA) + 4U, '\0');
            const auto rStrFillA = Kernel32::InvokeGetLogicalDriveStringsA(
                static_cast<std::uint32_t>(drvBufA.size()),
                drvBufA.data());
            ASSERT_TRUE(rStrFillA.has_value());
            EXPECT_GT(*rStrFillA, 0U);
            EXPECT_LT(*rStrFillA, drvBufA.size());
            EXPECT_NE(std::string_view(drvBufA.data(), *rStrFillA).find(":\\"), std::string_view::npos);

            const auto rStrSizeW = Kernel32::InvokeGetLogicalDriveStringsW(0U, nullptr);
            ASSERT_TRUE(rStrSizeW.has_value());
            EXPECT_GE(*rStrSizeW, 4U);
            std::vector<wchar_t> drvBufW(static_cast<std::size_t>(*rStrSizeW) + 4U, L'\0');
            const auto rStrFillW = Kernel32::InvokeGetLogicalDriveStringsW(
                static_cast<std::uint32_t>(drvBufW.size()),
                drvBufW.data());
            ASSERT_TRUE(rStrFillW.has_value());
            EXPECT_GT(*rStrFillW, 0U);
            EXPECT_LT(*rStrFillW, drvBufW.size());
            EXPECT_NE(std::wstring_view(drvBufW.data(), *rStrFillW).find(L":\\"), std::wstring_view::npos);
        }

        // C. GetTempPathA (KernelBase) + GetTempPath2A/W (Kernel32 & KernelBase; ExportNotFound ok on 20348)
        {
            const auto rTmpSizeA = KernelBase::InvokeGetTempPathA(0U, nullptr);
            ASSERT_TRUE(rTmpSizeA.has_value());
            EXPECT_GT(*rTmpSizeA, 0U);
            std::vector<char> tmpBufA(static_cast<std::size_t>(*rTmpSizeA) + 8U, '\0');
            const auto rTmpFillA = KernelBase::InvokeGetTempPathA(
                static_cast<std::uint32_t>(tmpBufA.size()),
                tmpBufA.data());
            ASSERT_TRUE(rTmpFillA.has_value());
            EXPECT_GT(*rTmpFillA, 0U);
            EXPECT_LT(*rTmpFillA, tmpBufA.size());
            EXPECT_EQ(tmpBufA[*rTmpFillA - 1U], '\\');
            EXPECT_EQ(tmpBufA[*rTmpFillA], '\0');

            // Kernel32::GetTempPath2A
            {
                const auto rSz = Kernel32::InvokeGetTempPath2A(0U, nullptr);
                std::size_t allocSz = 512U;
                if (rSz.has_value())
                {
                    EXPECT_GT(*rSz, 0U);
                    allocSz = static_cast<std::size_t>(*rSz) + 8U;
                }
                else
                {
                    EXPECT_EQ(rSz.error().code, LoadErrorCode::ExportNotFound);
                }
                std::vector<char> buf(allocSz, '\0');
                const auto rFill = Kernel32::InvokeGetTempPath2A(
                    static_cast<std::uint32_t>(buf.size()),
                    buf.data());
                if (rFill.has_value())
                {
                    EXPECT_GT(*rFill, 0U);
                    EXPECT_LT(*rFill, buf.size());
                    EXPECT_EQ(buf[*rFill - 1U], '\\');
                    EXPECT_EQ(buf[*rFill], '\0');
                }
                else
                {
                    EXPECT_EQ(rFill.error().code, LoadErrorCode::ExportNotFound);
                }
            }

            // Kernel32::GetTempPath2W
            {
                const auto rSz = Kernel32::InvokeGetTempPath2W(0U, nullptr);
                std::size_t allocSz = 512U;
                if (rSz.has_value())
                {
                    EXPECT_GT(*rSz, 0U);
                    allocSz = static_cast<std::size_t>(*rSz) + 8U;
                }
                else
                {
                    EXPECT_EQ(rSz.error().code, LoadErrorCode::ExportNotFound);
                }
                std::vector<wchar_t> buf(allocSz, L'\0');
                const auto rFill = Kernel32::InvokeGetTempPath2W(
                    static_cast<std::uint32_t>(buf.size()),
                    buf.data());
                if (rFill.has_value())
                {
                    EXPECT_GT(*rFill, 0U);
                    EXPECT_LT(*rFill, buf.size());
                    EXPECT_EQ(buf[*rFill - 1U], L'\\');
                    EXPECT_EQ(buf[*rFill], L'\0');
                }
                else
                {
                    EXPECT_EQ(rFill.error().code, LoadErrorCode::ExportNotFound);
                }
            }

            // KernelBase::GetTempPath2A
            {
                const auto rSz = KernelBase::InvokeGetTempPath2A(0U, nullptr);
                std::size_t allocSz = 512U;
                if (rSz.has_value())
                {
                    EXPECT_GT(*rSz, 0U);
                    allocSz = static_cast<std::size_t>(*rSz) + 8U;
                }
                else
                {
                    EXPECT_EQ(rSz.error().code, LoadErrorCode::ExportNotFound);
                }
                std::vector<char> buf(allocSz, '\0');
                const auto rFill = KernelBase::InvokeGetTempPath2A(
                    static_cast<std::uint32_t>(buf.size()),
                    buf.data());
                if (rFill.has_value())
                {
                    EXPECT_GT(*rFill, 0U);
                    EXPECT_LT(*rFill, buf.size());
                    EXPECT_EQ(buf[*rFill - 1U], '\\');
                    EXPECT_EQ(buf[*rFill], '\0');
                }
                else
                {
                    EXPECT_EQ(rFill.error().code, LoadErrorCode::ExportNotFound);
                }
            }

            // KernelBase::GetTempPath2W
            {
                const auto rSz = KernelBase::InvokeGetTempPath2W(0U, nullptr);
                std::size_t allocSz = 512U;
                if (rSz.has_value())
                {
                    EXPECT_GT(*rSz, 0U);
                    allocSz = static_cast<std::size_t>(*rSz) + 8U;
                }
                else
                {
                    EXPECT_EQ(rSz.error().code, LoadErrorCode::ExportNotFound);
                }
                std::vector<wchar_t> buf(allocSz, L'\0');
                const auto rFill = KernelBase::InvokeGetTempPath2W(
                    static_cast<std::uint32_t>(buf.size()),
                    buf.data());
                if (rFill.has_value())
                {
                    EXPECT_GT(*rFill, 0U);
                    EXPECT_LT(*rFill, buf.size());
                    EXPECT_EQ(buf[*rFill - 1U], L'\\');
                    EXPECT_EQ(buf[*rFill], L'\0');
                }
                else
                {
                    EXPECT_EQ(rFill.error().code, LoadErrorCode::ExportNotFound);
                }
            }
            // Kernel32::GetPrivateProfileIntA (explicit temp INI — never global win.ini!)
            {
                Fix::ScopedTempDir iniDir(L"cbnt_ch_ini");
                ASSERT_TRUE(iniDir.Valid());
                Fix::ScopedTempFile iniFile(iniDir, L"test.ini", "[Sec]\r\nVal=42\r\n");
                ASSERT_TRUE(iniFile.Valid());
                std::string iniPathA;
                for (wchar_t ch : iniFile.Path())
                {
                    iniPathA.push_back(static_cast<char>(ch & 0x7FU));
                }
                ExpectValEq(
                    Kernel32::InvokeGetPrivateProfileIntA("Sec", "Val", 7, iniPathA.c_str()),
                    42U,
                    "GetPrivateProfileIntA[present_key]");
                ExpectValEq(
                    Kernel32::InvokeGetPrivateProfileIntA("Sec", "MissingKey", 99, iniPathA.c_str()),
                    99U,
                    "GetPrivateProfileIntA[default_key]");
            }
            // KernelBase::LocalFlags / LocalLock / LocalUnlock / LocalReAlloc (real RAII LMEM_MOVEABLE round-trip + nullptr boundary)
            {
                HLOCAL hMem = ::LocalAlloc(LMEM_MOVEABLE | LMEM_ZEROINIT, 64U);
                ASSERT_NE(hMem, nullptr);
                const auto rFl1 = KernelBase::InvokeLocalFlags(hMem);
                ASSERT_TRUE(rFl1.has_value());
                EXPECT_NE(*rFl1, LMEM_INVALID_HANDLE);
                ExpectValEq(KernelBase::InvokeLocalFlags(nullptr), LMEM_INVALID_HANDLE, "LocalFlags[null]");

                const auto rLk1 = KernelBase::InvokeLocalLock(hMem);
                ASSERT_TRUE(rLk1.has_value());
                ASSERT_NE(*rLk1, nullptr);
                std::memcpy(*rLk1, "CBNT_LMEM_OK", 12U);
                if (const auto rLkNull = KernelBase::InvokeLocalLock(nullptr); true)
                {
                    ASSERT_TRUE(rLkNull.has_value());
                    EXPECT_EQ(*rLkNull, nullptr) << "LocalLock[null]";
                }

                ExpectValEq(KernelBase::InvokeLocalUnlock(hMem), 0, "LocalUnlock[unlocked_to_zero]");
                ExpectValEq(KernelBase::InvokeLocalUnlock(nullptr), 0, "LocalUnlock[null]");

                const auto rRe1 = KernelBase::InvokeLocalReAlloc(hMem, 128U, LMEM_MOVEABLE | LMEM_ZEROINIT);
                ASSERT_TRUE(rRe1.has_value());
                ASSERT_NE(*rRe1, nullptr);
                hMem = *rRe1;
                const auto rLk2 = KernelBase::InvokeLocalLock(hMem);
                ASSERT_TRUE(rLk2.has_value() && *rLk2 != nullptr);
                EXPECT_EQ(std::memcmp(*rLk2, "CBNT_LMEM_OK", 12U), 0);
                ExpectValEq(KernelBase::InvokeLocalUnlock(hMem), 0, "LocalUnlock[after_realloc]");
                if (const auto rReNull = KernelBase::InvokeLocalReAlloc(nullptr, 64U, 0U); true)
                {
                    ASSERT_TRUE(rReNull.has_value());
                    EXPECT_EQ(*rReNull, nullptr) << "LocalReAlloc[null]";
                }
                // Kernel32::LocalFlags on the live RAII HLOCAL + nullptr boundary
                const auto rK32Lf = Kernel32::InvokeLocalFlags(hMem);
                ASSERT_TRUE(rK32Lf.has_value());
                EXPECT_NE(*rK32Lf, LMEM_INVALID_HANDLE);
                ExpectValEq(Kernel32::InvokeLocalFlags(nullptr), LMEM_INVALID_HANDLE, "K32::LocalFlags[null]");
                static_cast<void>(::LocalFree(hMem));
            }
            // KernelBase::GlobalFlags / GlobalSize / GlobalUnlock / GlobalReAlloc (real RAII GMEM_MOVEABLE round-trip + nullptr boundary)
            {
                HGLOBAL hGlob = ::GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 64U);
                ASSERT_NE(hGlob, nullptr);
                const auto rGf1 = KernelBase::InvokeGlobalFlags(hGlob);
                ASSERT_TRUE(rGf1.has_value());
                EXPECT_NE(*rGf1, GMEM_INVALID_HANDLE);
                ExpectValEq(KernelBase::InvokeGlobalFlags(nullptr), GMEM_INVALID_HANDLE, "GlobalFlags[null]");

                const auto rGs1 = KernelBase::InvokeGlobalSize(hGlob);
                ASSERT_TRUE(rGs1.has_value());
                EXPECT_GE(*rGs1, 64U);
                ExpectValEq(KernelBase::InvokeGlobalSize(nullptr), 0U, "GlobalSize[null]");

                void* pLocked = ::GlobalLock(hGlob);
                ASSERT_NE(pLocked, nullptr);
                std::memcpy(pLocked, "CBNT_GMEM_OK", 12U);
                ExpectValEq(KernelBase::InvokeGlobalUnlock(hGlob), 0, "GlobalUnlock[unlocked_to_zero]");
                ExpectValIn(KernelBase::InvokeGlobalUnlock(nullptr), { 0ULL, 1ULL }, "GlobalUnlock[null]");

                const auto rGr1 = KernelBase::InvokeGlobalReAlloc(hGlob, 128U, GMEM_MOVEABLE | GMEM_ZEROINIT);
                ASSERT_TRUE(rGr1.has_value());
                ASSERT_NE(*rGr1, nullptr);
                hGlob = *rGr1;
                const auto rGs2 = KernelBase::InvokeGlobalSize(hGlob);
                ASSERT_TRUE(rGs2.has_value());
                EXPECT_GE(*rGs2, 128U);
                void* pLocked2 = ::GlobalLock(hGlob);
                ASSERT_NE(pLocked2, nullptr);
                EXPECT_EQ(std::memcmp(pLocked2, "CBNT_GMEM_OK", 12U), 0);
                ExpectValEq(KernelBase::InvokeGlobalUnlock(hGlob), 0, "GlobalUnlock[after_realloc]");
                if (const auto rGrNull = KernelBase::InvokeGlobalReAlloc(nullptr, 64U, 0U); true)
                {
                    ASSERT_TRUE(rGrNull.has_value());
                    EXPECT_EQ(*rGrNull, nullptr) << "GlobalReAlloc[null]";
                }
                static_cast<void>(::GlobalFree(hGlob));
            }
        }

        // D. GetConsoleTitleA/W (Kernel32 & KernelBase; headless Session-0 may return 0)
        {
            ExpectValEq(Kernel32::InvokeGetConsoleTitleA(nullptr, 0U), 0U, "K32::GetConsoleTitleA[zero]");
            std::array<char, 256U> titleK32A{};
            titleK32A.fill('Z');
            const auto rK32A = Kernel32::InvokeGetConsoleTitleA(
                titleK32A.data(),
                static_cast<std::uint32_t>(titleK32A.size()));
            ASSERT_TRUE(rK32A.has_value());
            EXPECT_LT(*rK32A, titleK32A.size());
            if (*rK32A > 0U)
            {
                EXPECT_EQ(titleK32A[*rK32A], '\0');
            }

            ExpectValEq(Kernel32::InvokeGetConsoleTitleW(nullptr, 0U), 0U, "K32::GetConsoleTitleW[zero]");
            std::array<wchar_t, 256U> titleK32W{};
            titleK32W.fill(L'Z');
            const auto rK32W = Kernel32::InvokeGetConsoleTitleW(
                titleK32W.data(),
                static_cast<std::uint32_t>(titleK32W.size()));
            ASSERT_TRUE(rK32W.has_value());
            EXPECT_LT(*rK32W, titleK32W.size());
            if (*rK32W > 0U)
            {
                EXPECT_EQ(titleK32W[*rK32W], L'\0');
            }

            ExpectValEq(KernelBase::InvokeGetConsoleTitleA(nullptr, 0U), 0U, "KBase::GetConsoleTitleA[zero]");
            std::array<char, 256U> titleKbA{};
            titleKbA.fill('Z');
            const auto rKbA = KernelBase::InvokeGetConsoleTitleA(
                titleKbA.data(),
                static_cast<std::uint32_t>(titleKbA.size()));
            ASSERT_TRUE(rKbA.has_value());
            EXPECT_LT(*rKbA, titleKbA.size());
            if (*rKbA > 0U)
            {
                EXPECT_EQ(titleKbA[*rKbA], '\0');
            }

            ExpectValEq(KernelBase::InvokeGetConsoleTitleW(nullptr, 0U), 0U, "KBase::GetConsoleTitleW[zero]");
            std::array<wchar_t, 256U> titleKbW{};
            titleKbW.fill(L'Z');
            const auto rKbW = KernelBase::InvokeGetConsoleTitleW(
                titleKbW.data(),
                static_cast<std::uint32_t>(titleKbW.size()));
            ASSERT_TRUE(rKbW.has_value());
            EXPECT_LT(*rKbW, titleKbW.size());
            if (*rKbW > 0U)
            {
                EXPECT_EQ(titleKbW[*rKbW], L'\0');
            }
        }

        // E. ASLR Function-Pointer Routine Queries (Non-null & Idempotent across 2 calls)
        {
            const auto rAdj1 = KernelBase::InvokeGetAdjustObjectAttributesForPrivateNamespaceRoutine();
            const auto rAdj2 = KernelBase::InvokeGetAdjustObjectAttributesForPrivateNamespaceRoutine();
            ASSERT_TRUE(rAdj1.has_value());
            ASSERT_TRUE(rAdj2.has_value());
            EXPECT_NE(*rAdj1, 0U);
            EXPECT_EQ(*rAdj1, *rAdj2);

            const auto r8Sz1 = KernelBase::InvokeGetEightBitStringToUnicodeSizeRoutine();
            const auto r8Sz2 = KernelBase::InvokeGetEightBitStringToUnicodeSizeRoutine();
            ASSERT_TRUE(r8Sz1.has_value());
            ASSERT_TRUE(r8Sz2.has_value());
            EXPECT_NE(*r8Sz1, 0U);
            EXPECT_EQ(*r8Sz1, *r8Sz2);

            const auto r8Str1 = KernelBase::InvokeGetEightBitStringToUnicodeStringRoutine();
            const auto r8Str2 = KernelBase::InvokeGetEightBitStringToUnicodeStringRoutine();
            ASSERT_TRUE(r8Str1.has_value());
            ASSERT_TRUE(r8Str2.has_value());
            EXPECT_NE(*r8Str1, 0U);
            EXPECT_EQ(*r8Str1, *r8Str2);

            const auto rUSz1 = KernelBase::InvokeGetUnicodeStringToEightBitSizeRoutine();
            const auto rUSz2 = KernelBase::InvokeGetUnicodeStringToEightBitSizeRoutine();
            ASSERT_TRUE(rUSz1.has_value());
            ASSERT_TRUE(rUSz2.has_value());
            EXPECT_NE(*rUSz1, 0U);
            EXPECT_EQ(*rUSz1, *rUSz2);

            const auto rUStr1 = KernelBase::InvokeGetUnicodeStringToEightBitStringRoutine();
            const auto rUStr2 = KernelBase::InvokeGetUnicodeStringToEightBitStringRoutine();
            ASSERT_TRUE(rUStr1.has_value());
            ASSERT_TRUE(rUStr2.has_value());
            EXPECT_NE(*rUStr1, 0U);
            EXPECT_EQ(*rUStr1, *rUStr2);
        }

        // F. IsApiSetImplemented (NEVER pass nullptr — AVs on Build 26340!)
        {
            ExpectBoolTrue(
                KernelBase::InvokeIsApiSetImplemented("api-ms-win-core-synch-l1-2-0"),
                "IsApiSetImplemented[known_present]");
            ExpectBoolFalse(
                KernelBase::InvokeIsApiSetImplemented("api-ms-win-cbnt-nonexistent-l1-1-0"),
                "IsApiSetImplemented[nonexistent]");
            ExpectBoolFalse(
                KernelBase::InvokeIsApiSetImplemented(""),
                "IsApiSetImplemented[empty]");
        }

        // G. ExitVDM (invalid args -> negative NTSTATUS across Server/Client/x64/Win32)
        {
            ExpectNtErr(Kernel32::InvokeExitVDM(0, 0), "ExitVDM[0_0]");
            ExpectNtErr(Kernel32::InvokeExitVDM(1, 0), "ExitVDM[1_0]");
        }

        // H. GetRegistryExtensionFlags (deterministic idempotence per arg value)
        {
            const auto rFlag0A = KernelBase::InvokeGetRegistryExtensionFlags(0);
            const auto rFlag0B = KernelBase::InvokeGetRegistryExtensionFlags(0);
            ASSERT_TRUE(rFlag0A.has_value());
            ASSERT_TRUE(rFlag0B.has_value());
            EXPECT_EQ(*rFlag0A, *rFlag0B);

            const auto rFlag1A = KernelBase::InvokeGetRegistryExtensionFlags(-42);
            const auto rFlag1B = KernelBase::InvokeGetRegistryExtensionFlags(-42);
            ASSERT_TRUE(rFlag1A.has_value());
            ASSERT_TRUE(rFlag1B.has_value());
            EXPECT_EQ(*rFlag1A, *rFlag1B);
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

// ============================================================================
// 2. Kernel32/KernelBase Beep, Werp, Display, AppModel, Directory Services & GPO
// ============================================================================

TEST(Func_CrossHost_PortableRaii, KernelSubsystemWerpDisplayAppModelDsAndGpo)
{
    // A. Beep (0ms silent no-op; placed outside handle-delta snapshot since AudioSrv may cache lazy handles)
    {
        ExpectBoolFlag(Kernel32::InvokeBeep(750U, 0U), "K32::Beep[750_0ms]");
        ExpectBoolFlag(Kernel32::InvokeBeep(0U, 0U), "K32::Beep[0_0ms]");
        ExpectBoolFlag(KernelBase::InvokeBeep(750U, 0U), "KBase::Beep[750_0ms]");
        ExpectBoolFlag(KernelBase::InvokeBeep(0U, 0U), "KBase::Beep[0_0ms]");
    }

    // B. WerpGetDebugger (always pass valid 256-byte out buffer; never nullptr)
    {
        std::array<std::int32_t, 1024U> dbgInfo1{};
        const auto rDbg1 = Kernel32::InvokeWerpGetDebugger(::GetCurrentProcess(), dbgInfo1.data());
        ASSERT_TRUE(rDbg1.has_value());
        EXPECT_TRUE(*rDbg1 == 0 || *rDbg1 == 1 || *rDbg1 < 0)
            << "WerpGetDebugger[cur_proc] hr=0x" << std::hex << static_cast<std::uint32_t>(*rDbg1);

        std::array<std::int32_t, 1024U> dbgInfo2{};
        const auto rDbg2 = Kernel32::InvokeWerpGetDebugger(BogusKernelHandle(), dbgInfo2.data());
        ASSERT_TRUE(rDbg2.has_value());
        EXPECT_TRUE(*rDbg2 == 0 || *rDbg2 == 1 || *rDbg2 < 0)
            << "WerpGetDebugger[bogus_proc] hr=0x" << std::hex << static_cast<std::uint32_t>(*rDbg2);
    }

    // C. GetIntegratedDisplaySize
    {
        ExpectHrErr(
            KernelBase::InvokeGetIntegratedDisplaySize(nullptr),
            "GetIntegratedDisplaySize[null]");

        double inches = -1.0;
        const auto rDisp = KernelBase::InvokeGetIntegratedDisplaySize(&inches);
        ExpectStatusZeroOrNeg(rDisp, "GetIntegratedDisplaySize[valid]");
        if (rDisp.has_value() && *rDisp == 0)
        {
            EXPECT_TRUE(std::isfinite(inches));
            EXPECT_GE(inches, 0.0);
        }
    }

    // D. AddPackageDependency & AddPackageDependency2 (ExportNotFound ok on Server 2022)
    //    NEVER pass nullptr for packageDependencyContext (triggers WIL __fastfail on Win11 26340!).
    {
        alignas(wchar_t) static constexpr std::array<char, 54U> kWideBogusId{
            'c', '\0', 'b', '\0', 'n', '\0', 't', '\0', '_', '\0',
            'n', '\0', 'o', '\0', 'n', '\0', 'e', '\0', 'x', '\0',
            'i', '\0', 's', '\0', 't', '\0', 'e', '\0', 'n', '\0',
            't', '\0', '_', '\0', 'p', '\0', 'k', '\0', 'g', '\0',
            '_', '\0', 'd', '\0', 'e', '\0', 'p', '\0', '_', '\0',
            'i', '\0', '\0', '\0'
        };
        alignas(wchar_t) static constexpr std::array<char, 4U> kWideEmpty{ '\0', '\0', '\0', '\0' };

        auto cleanupDep = [](std::uint64_t& depCtx, wchar_t*& fullName) {
            if (depCtx != 0ULL)
            {
                void* ctxPtr = nullptr;
                std::memcpy(&ctxPtr, &depCtx, sizeof(ctxPtr));
                depCtx = 0ULL;
                if (ctxPtr != nullptr)
                {
                    CbNt::Testing::ExpectStatusZeroOrNeg(KernelBase::InvokeRemovePackageDependency(ctxPtr), "RemovePackageDependency");
                }
            }
            if (fullName != nullptr)
            {
                static_cast<void>(::HeapFree(::GetProcessHeap(), 0U, fullName));
                fullName = nullptr;
            }
        };

        std::uint64_t depCtx1A = 0ULL;
        wchar_t* fullName1A = nullptr;
        const auto rDep1A = KernelBase::InvokeAddPackageDependency(
            kWideBogusId.data(), 0, '\0', &depCtx1A, &fullName1A);
        ExpectHrErrOrNotFound(rDep1A, "AddPackageDependency[bogus_id]");
        cleanupDep(depCtx1A, fullName1A);

        std::uint64_t depCtx1B = 0ULL;
        wchar_t* fullName1B = nullptr;
        const auto rDep1B = KernelBase::InvokeAddPackageDependency(
            kWideEmpty.data(), 1, static_cast<char>(1), &depCtx1B, nullptr);
        ExpectHrErrOrNotFound(rDep1B, "AddPackageDependency[empty_id_rank1]");
        cleanupDep(depCtx1B, fullName1B);

        std::uint64_t depCtx2A = 0ULL;
        wchar_t* fullName2A = nullptr;
        const auto rDep2A = KernelBase::InvokeAddPackageDependency2(
            kWideBogusId.data(), 0, 0U, &depCtx2A, &fullName2A);
        ExpectHrErrOrNotFound(rDep2A, "AddPackageDependency2[bogus_id]");
        cleanupDep(depCtx2A, fullName2A);

        std::uint64_t depCtx2B = 0ULL;
        wchar_t* fullName2B = nullptr;
        const auto rDep2B = KernelBase::InvokeAddPackageDependency2(
            kWideEmpty.data(), 1, 1U, &depCtx2B, nullptr);
        ExpectHrErrOrNotFound(rDep2B, "AddPackageDependency2[empty_id_rank1]");
        cleanupDep(depCtx2B, fullName2B);
    }

    // E. DsBindWithSpnExW (strictly local invalid-argument calls; zero network timeouts)
    {
        ExpectWin32ErrOrNotFound(
            KernelBase::InvokeDsBindWithSpnExW(L"", L"", nullptr, L"", 0U, nullptr),
            "DsBindWithSpnExW[null_phds]");

        std::array<std::uint8_t, 256U> badAuth{};
        HANDLE hDs = nullptr;
        ExpectWin32ErrOrNotFound(
            KernelBase::InvokeDsBindWithSpnExW(L"", L"", badAuth.data(), L"", 0xFFFFFFFFU, &hDs),
            "DsBindWithSpnExW[invalid_flags]");
    }

    // E. GetGPOListInternalA (free any returned GPO list via FreeGPOListInternalA)
    {
        ExpectBoolFalse(
            KernelBase::InvokeGetGPOListInternalA(0U, "", "", "", 0U, nullptr),
            "GetGPOListInternalA[null_out]");

        void* pGpoList = nullptr;
        const auto rGpo = KernelBase::InvokeGetGPOListInternalA(0U, "", "", "", 0U, &pGpoList);
        ExpectBoolFlag(rGpo, "GetGPOListInternalA[valid_out]");
        if (pGpoList != nullptr)
        {
            CbNt::Testing::ExpectBoolFlag(KernelBase::InvokeFreeGPOListInternalA(pGpoList), "FreeGPOListInternalA");
        }
    }
}

// ============================================================================
// 3. UcrtBase Low-I/O & Drives (Real ScopedTempFile + RAII fd + Invalid fd)
// ============================================================================

TEST(Func_CrossHost_PortableRaii, UcrtBaseLowIoAndDrives)
{
    const auto rWarmDrv = UcrtBase::Invoke_o_getdrives();
    ASSERT_TRUE(rWarmDrv.has_value());
    EXPECT_NE(*rWarmDrv, 0U);

    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // A. _o_getdrives (idempotent + parity with Kernel32::GetLogicalDrives)
        const auto rDrv1 = UcrtBase::Invoke_o_getdrives();
        const auto rDrv2 = UcrtBase::Invoke_o_getdrives();
        const auto rK32 = Kernel32::InvokeGetLogicalDrives();
        ASSERT_TRUE(rDrv1.has_value());
        ASSERT_TRUE(rDrv2.has_value());
        ASSERT_TRUE(rK32.has_value());
        EXPECT_NE(*rDrv1, 0U);
        EXPECT_EQ(*rDrv1, *rDrv2);
        EXPECT_EQ(*rDrv1, *rK32);

        // B. Low-I/O on deterministic 13-byte temporary file + negative fd=-1
        ScopedUcrtInvalidParamGuard iphGuard;
        Fix::ScopedTempDir dir(L"cbnt_ucrt_io");
        ASSERT_TRUE(dir.Valid());
        Fix::ScopedTempFile tempFile(dir, L"payload_13b.bin", "CBNT_IO_12345");
        ASSERT_TRUE(tempFile.Valid());

        std::int32_t rawFd = -1;
        const auto rOpen = UcrtBase::Invoke_wsopen_s(
            &rawFd,
            tempFile.Path().c_str(),
            _O_RDONLY | _O_BINARY,
            _SH_DENYNO,
            _S_IREAD);
        ASSERT_TRUE(rOpen.has_value());
        ASSERT_EQ(*rOpen, 0);
        ASSERT_GE(rawFd, 0);

        ScopedUcrtFd fd(rawFd);

        // Offset 0 checks
        ExpectValEq(UcrtBase::Invoke_filelength(fd.Get()), 13, "_filelength[13b]");
        ExpectValEq(UcrtBase::Invoke_filelengthi64(fd.Get()), 13LL, "_filelengthi64[13b]");
        ExpectValEq(UcrtBase::Invoke_o_filelength(fd.Get()), 13, "_o_filelength[13b]");
        ExpectValEq(UcrtBase::Invoke_o_filelengthi64(fd.Get()), 13LL, "_o_filelengthi64[13b]");
        ExpectValEq(UcrtBase::Invoke_tell(fd.Get()), 0, "_tell[start]");
        ExpectValEq(UcrtBase::Invoke_telli64(fd.Get()), 0LL, "_telli64[start]");
        ExpectValEq(UcrtBase::Invoke_eof(fd.Get()), 0, "_eof[start]");
        ExpectValEq(UcrtBase::Invoke_o_eof(fd.Get()), 0, "_o_eof[start]");

        // Seek to end and re-verify position + EOF
        ExpectValEq(UcrtBase::Invoke_lseek(fd.Get(), 0, SEEK_END), 13, "_lseek[end]");
        ExpectValEq(UcrtBase::Invoke_lseek(fd.Get(), 4, SEEK_SET), 4, "_lseek[pos4]");
        ExpectValEq(UcrtBase::Invoke_o_tell(fd.Get()), 4, "_o_tell[pos4]");
        ExpectValEq(UcrtBase::Invoke_o_telli64(fd.Get()), 4LL, "_o_telli64[pos4]");
        ExpectValEq(UcrtBase::Invoke_lseeki64(fd.Get(), 0LL, SEEK_END), 13LL, "_lseeki64[end]");
        ExpectValEq(UcrtBase::Invoke_tell(fd.Get()), 13, "_tell[end]");
        ExpectValEq(UcrtBase::Invoke_telli64(fd.Get()), 13LL, "_telli64[end]");
        ExpectValEq(UcrtBase::Invoke_o_tell(fd.Get()), 13, "_o_tell[end]");
        ExpectValEq(UcrtBase::Invoke_o_telli64(fd.Get()), 13LL, "_o_telli64[end]");
        ExpectValEq(UcrtBase::Invoke_eof(fd.Get()), 1, "_eof[end]");
        ExpectValEq(UcrtBase::Invoke_o_eof(fd.Get()), 1, "_o_eof[end]");

        // Negative boundary: invalid fd = -1 (safe under ScopedUcrtInvalidParamGuard)
        ExpectValEq(UcrtBase::Invoke_lseek(-1, 0, SEEK_SET), -1, "_lseek[invalid_fd]");
        ExpectValEq(UcrtBase::Invoke_lseeki64(-1, 0LL, SEEK_SET), -1LL, "_lseeki64[invalid_fd]");
        ExpectValEq(UcrtBase::Invoke_o_tell(-1), -1, "_o_tell[invalid_fd]");
        ExpectValEq(UcrtBase::Invoke_o_telli64(-1), -1LL, "_o_telli64[invalid_fd]");
        ExpectValEq(UcrtBase::Invoke_eof(-1), -1, "_eof[invalid_fd]");
        ExpectValEq(UcrtBase::Invoke_filelength(-1), -1, "_filelength[invalid_fd]");
        ExpectValEq(UcrtBase::Invoke_filelengthi64(-1), -1LL, "_filelengthi64[invalid_fd]");
        ExpectValEq(UcrtBase::Invoke_o_eof(-1), -1, "_o_eof[invalid_fd]");
        ExpectValEq(UcrtBase::Invoke_o_filelength(-1), -1, "_o_filelength[invalid_fd]");
        ExpectValEq(UcrtBase::Invoke_o_filelengthi64(-1), -1LL, "_o_filelengthi64[invalid_fd]");
        ExpectValEq(UcrtBase::Invoke_tell(-1), -1, "_tell[invalid_fd]");
        ExpectValEq(UcrtBase::Invoke_telli64(-1), -1LL, "_telli64[invalid_fd]");

        // C. FILE* _o__ftell_nolock / _o__ftelli64_nolock on real dynamic-ucrtbase RAII stream
        {
            FILE* fp = nullptr;
            const auto rFopen = UcrtBase::Invoke_wfopen_s(&fp, tempFile.Path().c_str(), L"rb");
            ASSERT_TRUE(rFopen.has_value());
            ASSERT_EQ(*rFopen, 0);
            ASSERT_NE(fp, nullptr);
            struct ScopedUcrtFile
            {
                FILE* p{ nullptr };
                ~ScopedUcrtFile() noexcept { if (p != nullptr) { ::CbNt::Testing::ExpectValEq(UcrtBase::Invokefclose(p), 0U, "fclose"); } }
            } cFile{ fp };

            ExpectValEq(UcrtBase::Invoke_o_ftell_nolock(fp), 0, "_o_ftell_nolock[start]");
            ExpectValEq(UcrtBase::Invoke_o_ftelli64_nolock(fp), 0LL, "_o_ftelli64_nolock[start]");
            ExpectValEq(UcrtBase::Invokefseek(fp, 5, SEEK_SET), 0, "fseek[pos5]");
            ExpectValEq(UcrtBase::Invoke_o_ftell_nolock(fp), 5, "_o_ftell_nolock[pos5]");
            ExpectValEq(UcrtBase::Invoke_o_ftelli64_nolock(fp), 5LL, "_o_ftelli64_nolock[pos5]");
            ExpectValEq(UcrtBase::Invoke_o_ftell_nolock(nullptr), -1, "_o_ftell_nolock[null]");
            ExpectValEq(UcrtBase::Invoke_o_ftelli64_nolock(nullptr), -1LL, "_o_ftelli64_nolock[null]");
        }

        // D. _o__getdrive & _o__getcwd (portable across C:, D:, or any drive letter)
        {
            const auto rCurDrv1 = UcrtBase::Invoke_o_getdrive();
            const auto rCurDrv2 = UcrtBase::Invoke_o_getdrive();
            ASSERT_TRUE(rCurDrv1.has_value());
            ASSERT_TRUE(rCurDrv2.has_value());
            EXPECT_GE(*rCurDrv1, 1);
            EXPECT_LE(*rCurDrv1, 26);
            EXPECT_EQ(*rCurDrv1, *rCurDrv2);

            std::array<char, 512U> cwdBuf{};
            const auto rCwdBuf = UcrtBase::Invoke_o_getcwd(cwdBuf.data(), static_cast<std::int32_t>(cwdBuf.size()));
            ASSERT_TRUE(rCwdBuf.has_value());
            ASSERT_EQ(*rCwdBuf, cwdBuf.data());
            EXPECT_EQ(cwdBuf[1], ':');

            const auto rCwdAlloc = UcrtBase::Invoke_o_getcwd(nullptr, 0);
            ASSERT_TRUE(rCwdAlloc.has_value());
            ASSERT_NE(*rCwdAlloc, nullptr);
            EXPECT_STREQ(*rCwdAlloc, cwdBuf.data());
            static_cast<void>(UcrtBase::Invoke_o_free(*rCwdAlloc));
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

// ============================================================================
// 4. Gdi32Full & User32 Portable RAII (Metafile, VariationStore, Icons, MSG)
// ============================================================================

TEST(Func_CrossHost_PortableRaii, Gdi32FullAndUser32PortableRaii)
{
    const std::wstring user32Path = System32FilePathW(L"user32.dll");
    ASSERT_FALSE(user32Path.empty());

    // Warm up GDI32Full and User32 subsystem caches (including first-time icon creation
    // which lazily caches process-global GDI objects on cold start) prior to leak snapshot.
    {
        const auto rWarmMetaA = Gdi32Full::InvokeCreateMetaFileA(nullptr);
        if (rWarmMetaA.has_value() && *rWarmMetaA != nullptr)
        {
            ScopedMetaFileDc warmGuardA(*rWarmMetaA);
            static_cast<void>(warmGuardA.CloseAndDelete());
        }
        const auto rWarmMetaW = Gdi32Full::InvokeCreateMetaFileW(nullptr);
        if (rWarmMetaW.has_value() && *rWarmMetaW != nullptr)
        {
            ScopedMetaFileDc warmGuardW(*rWarmMetaW);
            static_cast<void>(warmGuardW.CloseAndDelete());
        }
        Fix::ScopedMessageWindow warmWnd(L"CbNtWarmUser32");
        static_cast<void>(warmWnd.Valid());
        EXPECT_GT(User32::InvokePrivateExtractIconExW(user32Path.c_str(), 0, nullptr, nullptr, 0U).value(), 0U);
        {
            ScopedIconHandle warmLarge;
            ScopedIconHandle warmSmall;
            ::CbNt::Testing::ExpectValEq(User32::InvokePrivateExtractIconExW(
                user32Path.c_str(), 0, warmLarge.PutVoid(), warmSmall.PutVoid(), 1U), 2U, "PrivateExtractIconExW");
            ScopedIconHandle warmOne;
            std::uint32_t warmIcoId = 0U;
            ::CbNt::Testing::ExpectValEq(User32::InvokePrivateExtractIconsW(
                user32Path.c_str(), 0, 32, 32, warmOne.Put(), &warmIcoId, 1U, 0U), 1U, "PrivateExtractIconsW");
        }
    }

    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // A. Gdi32Full::CreateMetaFileA & CreateMetaFileW (in-memory + invalid path; zero GDI leaks)
        {
            const auto rMemDcA = Gdi32Full::InvokeCreateMetaFileA(nullptr);
            ASSERT_TRUE(rMemDcA.has_value());
            ASSERT_NE(*rMemDcA, nullptr);
            ScopedMetaFileDc metaDcA(*rMemDcA);
            EXPECT_TRUE(metaDcA.CloseAndDelete());

            const auto rBadDcA = Gdi32Full::InvokeCreateMetaFileA("Z:\\__cbnt_no_such_dir_999__\\bad.wmf");
            ASSERT_TRUE(rBadDcA.has_value());
            if (*rBadDcA != nullptr)
            {
                ScopedMetaFileDc cleanupBadA(*rBadDcA);
                EXPECT_TRUE(cleanupBadA.CloseAndDelete());
            }
            EXPECT_EQ(*rBadDcA, nullptr);

            const auto rMemDcW = Gdi32Full::InvokeCreateMetaFileW(nullptr);
            ASSERT_TRUE(rMemDcW.has_value());
            ASSERT_NE(*rMemDcW, nullptr);
            ScopedMetaFileDc metaDcW(*rMemDcW);
            EXPECT_TRUE(metaDcW.CloseAndDelete());

            const auto rBadDcW = Gdi32Full::InvokeCreateMetaFileW(L"Z:\\__cbnt_no_such_dir_999__\\bad_cmfw.wmf");
            ASSERT_TRUE(rBadDcW.has_value());
            if (*rBadDcW != nullptr)
            {
                ScopedMetaFileDc cleanupBadW(*rBadDcW);
                EXPECT_TRUE(cleanupBadW.CloseAndDelete());
            }
            EXPECT_EQ(*rBadDcW, nullptr);
        }

        // B. Gdi32Full::GdiGetVariationStoreDelta
        //    Returns a 16-bit delta in AX; on Win32 upper 16 bits of EAX may carry ASLR residue,
        //    so always verify the low 16 bits.
        {
            const auto rDelta1 = Gdi32Full::InvokeGdiGetVariationStoreDelta(0U, 0U, 0U, 0U, 0U, 0U);
            if (rDelta1.has_value())
            {
                EXPECT_EQ(static_cast<std::uint16_t>(*rDelta1 & 0xFFFFU), 0U);
            }
            else
            {
                EXPECT_EQ(rDelta1.error().code, LoadErrorCode::ExportNotFound);
            }

            std::array<std::uint8_t, 64U> zeroStore{};
            std::array<std::int16_t, 4U> zeroCoords{};
            const auto rDelta2 = Gdi32Full::InvokeGdiGetVariationStoreDelta(
                PtrBits(zeroStore.data()),
                0U,
                PtrBits(zeroCoords.data()),
                0U,
                0U,
                0U);
            if (rDelta2.has_value())
            {
                EXPECT_EQ(static_cast<std::uint16_t>(*rDelta2 & 0xFFFFU), 0U);
            }
            else
            {
                EXPECT_EQ(rDelta2.error().code, LoadErrorCode::ExportNotFound);
            }
        }

        // C. User32::QuerySendMessage (NEVER pass nullptr — AVs on Win32!)
        {
            MSG msg1{};
            ExpectBoolFlag(User32::InvokeQuerySendMessage(PtrBits(&msg1)), "QuerySendMessage[zero_msg]");

            MSG msg2{};
            msg2.message = WM_NULL;
            msg2.time = 1U;
            ExpectBoolFlag(User32::InvokeQuerySendMessage(PtrBits(&msg2)), "QuerySendMessage[prefilled_msg]");
        }

        // D. User32::PrivateExtractIconExW & PrivateExtractIconsW (RAII DestroyIcon cleanup)
        {
            const auto rExCount = User32::InvokePrivateExtractIconExW(user32Path.c_str(), -1, nullptr, nullptr, 0U);
            ASSERT_TRUE(rExCount.has_value());
            EXPECT_NE(*rExCount, 0xFFFFFFFFU);

            ScopedIconHandle hLarge;
            ScopedIconHandle hSmall;
            const auto rExOne = User32::InvokePrivateExtractIconExW(
                user32Path.c_str(),
                0,
                hLarge.PutVoid(),
                hSmall.PutVoid(),
                1U);
            ASSERT_TRUE(rExOne.has_value());
            EXPECT_TRUE(*rExOne <= 2U || *rExOne == 0xFFFFFFFFU);
            hLarge.Reset();
            hSmall.Reset();

            const auto rExBad = User32::InvokePrivateExtractIconExW(
                L"Z:\\__cbnt_no_such_dir_999__\\missing.ico",
                0,
                nullptr,
                nullptr,
                0U);
            ASSERT_TRUE(rExBad.has_value());
            EXPECT_TRUE(*rExBad == 0U || *rExBad == 0xFFFFFFFFU);

            const auto rIcoCount = User32::InvokePrivateExtractIconsW(
                user32Path.c_str(), 0, 32, 32, nullptr, nullptr, 0U, 0U);
            ASSERT_TRUE(rIcoCount.has_value());
            EXPECT_NE(*rIcoCount, 0xFFFFFFFFU);

            ScopedIconHandle hOne;
            std::uint32_t icoId = 0U;
            const auto rIcoOne = User32::InvokePrivateExtractIconsW(
                user32Path.c_str(), 0, 32, 32, hOne.Put(), &icoId, 1U, 0U);
            ASSERT_TRUE(rIcoOne.has_value());
            EXPECT_TRUE(*rIcoOne <= 1U || *rIcoOne == 0xFFFFFFFFU);
            hOne.Reset();

            const auto rIcoBad = User32::InvokePrivateExtractIconsW(
                L"Z:\\__cbnt_no_such_dir_999__\\missing.ico", 0, 32, 32, nullptr, nullptr, 0U, 0U);
            ASSERT_TRUE(rIcoBad.has_value());
            EXPECT_TRUE(*rIcoBad == 0U || *rIcoBad == 0xFFFFFFFFU);
        }

        // E. User32::Ordinal_2548, Ordinal_2549, Ordinal_2622, RemoveVisualIdentifier
        {
            std::array<std::uint32_t, 64U> zeroObj{};
            std::array<std::uint32_t, 64U> sizedObj{};
            sizedObj[0] = 32U;

            ExpectBoolFlagOrNotFound(User32::InvokeOrdinal_2548(zeroObj.data()), "User32::Ordinal_2548[zero]");
            ExpectBoolFlagOrNotFound(User32::InvokeOrdinal_2548(sizedObj.data()), "User32::Ordinal_2548[sized32]");

            ExpectBoolFlagOrNotFound(User32::InvokeOrdinal_2549(zeroObj.data()), "User32::Ordinal_2549[zero]");
            ExpectBoolFlagOrNotFound(User32::InvokeOrdinal_2549(sizedObj.data()), "User32::Ordinal_2549[sized32]");

            Fix::ScopedMessageWindow msgWnd(L"CbNtOrd2622");
            ASSERT_TRUE(msgWnd.Valid());
            ExpectBoolFlagOrNotFound(
                User32::InvokeOrdinal_2622(msgWnd.Get(), 0U),
                "User32::Ordinal_2622[msg_wnd]");
            ExpectBoolFlagOrNotFound(
                User32::InvokeOrdinal_2622(BogusHwnd(), ::GetCurrentProcessId()),
                "User32::Ordinal_2622[bogus_hwnd]");

            const auto rRem1 = User32::InvokeRemoveVisualIdentifier(nullptr);
            if (rRem1.has_value())
            {
                EXPECT_TRUE(*rRem1 == 0U || *rRem1 == 1U || static_cast<std::int32_t>(*rRem1) < 0);
            }
            else
            {
                EXPECT_EQ(rRem1.error().code, LoadErrorCode::ExportNotFound);
            }

            const auto rRem2 = User32::InvokeRemoveVisualIdentifier(BogusKernelHandle());
            if (rRem2.has_value())
            {
                EXPECT_TRUE(*rRem2 == 0U || *rRem2 == 1U || static_cast<std::int32_t>(*rRem2) < 0);
            }
            else
            {
                EXPECT_EQ(rRem2.error().code, LoadErrorCode::ExportNotFound);
            }
        }
    }
    // Gdi32Full & User32 test only GDI/USER resources (zero direct kernel handle allocations);
    // allow up to +4 transient OS threadpool handles from asynchronous prior suites under --gtest_shuffle.
    EXPECT_LE(handleGuard.DeltaHandles(), 4);
    EXPECT_LE(handleGuard.DeltaGdi(), 0);
    EXPECT_LE(handleGuard.DeltaUser(), 0);
}

// ============================================================================
// 5. Shell32 & ShlwApi Portable RAII (Executables, Cabinet, Commands, Ordinals)
// ============================================================================

TEST(Func_CrossHost_PortableRaii, Shell32AndShlwApiPortableRaii)
{
    const std::wstring cmdPathW = System32FilePathW(L"cmd.exe");
    const std::string cmdPathA = WideToAnsi(cmdPathW);
    const std::wstring user32PathW = System32FilePathW(L"user32.dll");
    ASSERT_FALSE(cmdPathW.empty());
    ASSERT_FALSE(cmdPathA.empty());
    ASSERT_FALSE(user32PathW.empty());

    // A. Shell32::FindExecutableA & FindExecutableW
    {
        std::array<char, MAX_PATH> outA1{};
        const auto rBadA = Shell32::InvokeFindExecutableA(
            "Z:\\__cbnt_no_such_dir_999__\\missing.cbntxyz",
            nullptr,
            outA1.data());
        ASSERT_TRUE(rBadA.has_value());
        EXPECT_LE(PtrBits(*rBadA), 32U);

        std::array<char, MAX_PATH> outA2{};
        const auto rCmdA = Shell32::InvokeFindExecutableA(cmdPathA.c_str(), nullptr, outA2.data());
        ASSERT_TRUE(rCmdA.has_value());
        const std::uintptr_t hCmdA = PtrBits(*rCmdA);
        if (hCmdA > 32U)
        {
            EXPECT_NE(outA2[0], '\0');
        }
        else
        {
            EXPECT_GE(hCmdA, 2U);
            EXPECT_LE(hCmdA, 32U);
        }

        std::array<wchar_t, MAX_PATH> outW1{};
        const auto rBadW = Shell32::InvokeFindExecutableW(
            L"Z:\\__cbnt_no_such_dir_999__\\missing.cbntxyz",
            nullptr,
            outW1.data());
        ASSERT_TRUE(rBadW.has_value());
        EXPECT_LE(PtrBits(*rBadW), 32U);

        std::array<wchar_t, MAX_PATH> outW2{};
        const auto rCmdW = Shell32::InvokeFindExecutableW(cmdPathW.c_str(), nullptr, outW2.data());
        ASSERT_TRUE(rCmdW.has_value());
        const std::uintptr_t hCmdW = PtrBits(*rCmdW);
        if (hCmdW > 32U)
        {
            EXPECT_NE(outW2[0], L'\0');
        }
        else
        {
            EXPECT_GE(hCmdW, 2U);
            EXPECT_LE(hCmdW, 32U);
        }
    }

    // B. Shell32::Ordinal_651 & ReadCabinetState
    {
        ExpectBoolFalse(Shell32::InvokeOrdinal_651(nullptr, 0), "Shell32::Ordinal_651[null_zero]");
        std::array<std::uint8_t, 64U> cab1{};
        const auto rOrd651 = Shell32::InvokeOrdinal_651(cab1.data(), static_cast<std::int32_t>(cab1.size()));
        ExpectBoolFlag(rOrd651, "Shell32::Ordinal_651[valid_buf]");
        if (rOrd651.has_value() && *rOrd651 != 0)
        {
            std::uint16_t cbStruct = 0U;
            std::memcpy(&cbStruct, cab1.data(), sizeof(cbStruct));
            EXPECT_GE(cbStruct, 12U);
        }

        std::array<std::uint8_t, 64U> cab2{};
        ExpectBoolFalse(Shell32::InvokeReadCabinetState(cab2.data(), 0), "ReadCabinetState[zero_len]");
        const auto rCab = Shell32::InvokeReadCabinetState(cab2.data(), static_cast<std::int32_t>(cab2.size()));
        ExpectBoolFlag(rCab, "ReadCabinetState[valid_buf]");
        if (rCab.has_value() && *rCab != 0)
        {
            std::uint16_t cbStruct = 0U;
            std::memcpy(&cbStruct, cab2.data(), sizeof(cbStruct));
            EXPECT_GE(cbStruct, 12U);
        }
    }

    // C. Shell32::Ordinal_812 & Ordinal_943
    {
        ExpectHrErrOrNotFound(Shell32::InvokeOrdinal_812(nullptr, nullptr), "Shell32::Ordinal_812[null]");
        std::array<std::uint16_t, 128U> words{};
        std::array<std::uint8_t, 256U> ctx{};
        ExpectStatusZeroOrNegOrNotFound(
            Shell32::InvokeOrdinal_812(words.data(), ctx.data()),
            "Shell32::Ordinal_812[zero_buf]");

        const auto r943A = Shell32::InvokeOrdinal_943();
        const auto r943B = Shell32::InvokeOrdinal_943();
        if (r943A.has_value())
        {
            ASSERT_TRUE(r943B.has_value());
            EXPECT_EQ(*r943A, *r943B);
        }
        else
        {
            EXPECT_EQ(r943A.error().code, LoadErrorCode::ExportNotFound);
            EXPECT_FALSE(r943B.has_value());
        }
    }

    // D. Shell32::SHEvaluateSystemCommandTemplate (RAII CoTaskMemFree for all outputs)
    {
        const std::wstring cmdTemplate = L"\"" + cmdPathW + L"\" /c echo ok";
        ScopedCoTaskMemWstr app1;
        ScopedCoTaskMemWstr cmd1;
        ScopedCoTaskMemWstr params1;
        const auto rEval1 = Shell32::InvokeSHEvaluateSystemCommandTemplate(
            cmdTemplate.c_str(),
            app1.Put(),
            cmd1.Put(),
            params1.Put());
        ExpectHrOk(rEval1, "SHEvaluateSystemCommandTemplate[cmd_exe]");
        EXPECT_NE(app1.Get(), nullptr);
        if (app1.Get() != nullptr)
        {
            EXPECT_NE(app1.Get()[0], L'\0');
        }

        ScopedCoTaskMemWstr app2;
        ScopedCoTaskMemWstr cmd2;
        ScopedCoTaskMemWstr params2;
        const auto rEval2 = Shell32::InvokeSHEvaluateSystemCommandTemplate(
            L"",
            app2.Put(),
            cmd2.Put(),
            params2.Put());
        ExpectStatusZeroOrNeg(rEval2, "SHEvaluateSystemCommandTemplate[empty]");
    }

    // E. ShlwApi::Ordinal_73 (KERNEL32.GetCurrentDirectoryW), Ordinal_304 (GDI32.CreateMetaFileW),
    //    Ordinal_337 (SHELL32.ExtractIconExW), Ordinal_338 (KERNEL32.SetFileAttributesW),
    //    Ordinal_358 (SHELL32.SHDefExtractIconW), Ordinal_619 (SHCORE.#192)
    {
        // Warm up ShlwApi GDI/icon forwarders before strict handle/GDI/USER leak check.
        {
            const auto rWarm304 = ShlwApi::InvokeOrdinal_304(nullptr);
            if (rWarm304.has_value() && *rWarm304 != nullptr)
            {
                ScopedMetaFileDc warmMeta304(*rWarm304);
                static_cast<void>(warmMeta304.CloseAndDelete());
            }
            EXPECT_GT(ShlwApi::InvokeOrdinal_337(user32PathW.c_str(), -1, nullptr, nullptr, 0U).value(), 0U);
            ScopedIconHandle warmL;
            ScopedIconHandle warmS;
            ::CbNt::Testing::ExpectValEq(ShlwApi::InvokeOrdinal_358(
                user32PathW.c_str(), 0, 0U, warmL.PutVoid(), warmS.PutVoid(), MAKELONG(32, 16)), 0U, "Ordinal_358");
        }

        Fix::ScopedHandleLeakGuard shlwGuard;
        {
            // Ordinal_73 -> GetCurrentDirectoryW
            const auto rDirLen = ShlwApi::InvokeOrdinal_73(0U, nullptr);
            ASSERT_TRUE(rDirLen.has_value());
            EXPECT_GE(*rDirLen, 4U);
            std::vector<wchar_t> curDir(static_cast<std::size_t>(*rDirLen) + 4U, L'\0');
            const auto rDirFill = ShlwApi::InvokeOrdinal_73(
                static_cast<std::uint32_t>(curDir.size()),
                curDir.data());
            ASSERT_TRUE(rDirFill.has_value());
            EXPECT_GT(*rDirFill, 0U);
            EXPECT_LT(*rDirFill, curDir.size());
            EXPECT_EQ(curDir[*rDirFill], L'\0');

            // Ordinal_304 -> GDI32.CreateMetaFileW (in-memory RAII + invalid directory path)
            {
                const auto rMeta304 = ShlwApi::InvokeOrdinal_304(nullptr);
                ASSERT_TRUE(rMeta304.has_value());
                ASSERT_NE(*rMeta304, nullptr);
                ScopedMetaFileDc meta304(*rMeta304);
                EXPECT_TRUE(meta304.CloseAndDelete());

                const auto rBad304 = ShlwApi::InvokeOrdinal_304(L"Z:\\__cbnt_no_such_dir_999__\\bad_304.wmf");
                ASSERT_TRUE(rBad304.has_value());
                if (*rBad304 != nullptr)
                {
                    ScopedMetaFileDc cleanup304(*rBad304);
                    EXPECT_TRUE(cleanup304.CloseAndDelete());
                }
                EXPECT_EQ(*rBad304, nullptr);
            }

            // Ordinal_337 -> SHELL32.ExtractIconExW (count query + nonexistent path)
            {
                const auto rCnt337 = ShlwApi::InvokeOrdinal_337(user32PathW.c_str(), -1, nullptr, nullptr, 0U);
                ASSERT_TRUE(rCnt337.has_value());
                EXPECT_NE(*rCnt337, 0xFFFFFFFFU);

                const auto rBad337 = ShlwApi::InvokeOrdinal_337(
                    L"Z:\\__cbnt_no_such_dir_999__\\cbnt_no_such_file_337.ico",
                    0,
                    nullptr,
                    nullptr,
                    0U);
                ASSERT_TRUE(rBad337.has_value());
                EXPECT_TRUE(*rBad337 == 0U || *rBad337 == 0xFFFFFFFFU);
            }

            // Ordinal_338 -> SetFileAttributesW on an isolated ScopedTempFile (restored before teardown)
            Fix::ScopedTempDir dir(L"cbnt_shlw_attr");
            ASSERT_TRUE(dir.Valid());
            Fix::ScopedTempFile tempFile(dir, L"attr_target.txt", "CBNT_ATTR");
            ASSERT_TRUE(tempFile.Valid());

            ExpectBoolTrue(
                ShlwApi::InvokeOrdinal_338(tempFile.Path().c_str(), FILE_ATTRIBUTE_READONLY),
                "ShlwApi::Ordinal_338[set_readonly]");
            const DWORD attrsRo = ::GetFileAttributesW(tempFile.Path().c_str());
            EXPECT_NE(attrsRo, INVALID_FILE_ATTRIBUTES);
            EXPECT_NE(attrsRo & FILE_ATTRIBUTE_READONLY, 0U);

            ExpectBoolTrue(
                ShlwApi::InvokeOrdinal_338(tempFile.Path().c_str(), FILE_ATTRIBUTE_NORMAL),
                "ShlwApi::Ordinal_338[restore_normal]");
            const DWORD attrsNorm = ::GetFileAttributesW(tempFile.Path().c_str());
            EXPECT_NE(attrsNorm, INVALID_FILE_ATTRIBUTES);
            EXPECT_EQ(attrsNorm & FILE_ATTRIBUTE_READONLY, 0U);

            ExpectBoolFalse(
                ShlwApi::InvokeOrdinal_338(L"Z:\\__cbnt_no_such_dir_999__\\missing.txt", FILE_ATTRIBUTE_NORMAL),
                "ShlwApi::Ordinal_338[nonexistent]");

            // Ordinal_358 -> SHDefExtractIconW (RAII DestroyIcon cleanup)
            ScopedIconHandle badL;
            ScopedIconHandle badS;
            const auto rIcoBad = ShlwApi::InvokeOrdinal_358(
                L"Z:\\__cbnt_no_such_dir_999__\\missing.ico",
                0,
                0U,
                badL.PutVoid(),
                badS.PutVoid(),
                MAKELONG(32, 16));
            ASSERT_TRUE(rIcoBad.has_value());
            EXPECT_TRUE(*rIcoBad == 0 || *rIcoBad == 1 || *rIcoBad < 0);
            badL.Reset();
            badS.Reset();

            ScopedIconHandle okL;
            ScopedIconHandle okS;
            const auto rIcoOk = ShlwApi::InvokeOrdinal_358(
                user32PathW.c_str(),
                0,
                0U,
                okL.PutVoid(),
                okS.PutVoid(),
                MAKELONG(32, 16));
            ASSERT_TRUE(rIcoOk.has_value());
            EXPECT_TRUE(*rIcoOk == 0 || *rIcoOk == 1 || *rIcoOk < 0);
            okL.Reset();
            okS.Reset();

            // Ordinal_619 -> SHCORE.#192 (idempotent per scalar input)
            const auto r619A = ShlwApi::InvokeOrdinal_619(0);
            const auto r619B = ShlwApi::InvokeOrdinal_619(0);
            if (r619A.has_value())
            {
                ASSERT_TRUE(r619B.has_value());
                EXPECT_EQ(*r619A, *r619B);
            }
            else
            {
                EXPECT_EQ(r619A.error().code, LoadErrorCode::ExportNotFound);
                EXPECT_FALSE(r619B.has_value());
            }

            const auto r619C = ShlwApi::InvokeOrdinal_619(static_cast<std::int32_t>('7'));
            const auto r619D = ShlwApi::InvokeOrdinal_619(static_cast<std::int32_t>('7'));
            if (r619C.has_value())
            {
                ASSERT_TRUE(r619D.has_value());
                EXPECT_EQ(*r619C, *r619D);
            }
            else
            {
                EXPECT_EQ(r619C.error().code, LoadErrorCode::ExportNotFound);
                EXPECT_FALSE(r619D.has_value());
            }
        }
        EXPECT_LE(shlwGuard.DeltaHandles(), 0);
        EXPECT_LE(shlwGuard.DeltaGdi(), 0);
        EXPECT_LE(shlwGuard.DeltaUser(), 0);
    }

    // D. Shell32::ExtractIconExW & SHGetIconOverlayIndexA/W (portable across Server & Client)
    {
        const auto rEx1 = Shell32::InvokeExtractIconExW(
            L"C:\\Windows\\System32\\user32.dll", -1, nullptr, nullptr, 0U);
        ASSERT_TRUE(rEx1.has_value());
        EXPECT_NE(*rEx1, 0xFFFFFFFFU);

        const auto rEx2 = Shell32::InvokeExtractIconExW(
            L"C:\\cbnt_no_such_icon_999.ico", 0, nullptr, nullptr, 0U);
        ASSERT_TRUE(rEx2.has_value());
        EXPECT_TRUE(*rEx2 == 0U || *rEx2 == 0xFFFFFFFFU);

        const auto rOvA1 = Shell32::InvokeSHGetIconOverlayIndexA("C:\\Windows\\System32\\shell32.dll", 0);
        ASSERT_TRUE(rOvA1.has_value());
        EXPECT_TRUE(*rOvA1 == -1 || (*rOvA1 >= 0 && *rOvA1 <= 15));
        const auto rOvA2 = Shell32::InvokeSHGetIconOverlayIndexA("Z:\\cbnt_no_such_overlay_999.dll", 0);
        ASSERT_TRUE(rOvA2.has_value());
        EXPECT_TRUE(*rOvA2 == -1 || (*rOvA2 >= 0 && *rOvA2 <= 15));

        const auto rOvW1 = Shell32::InvokeSHGetIconOverlayIndexW(L"C:\\Windows\\System32\\shell32.dll", 0);
        ASSERT_TRUE(rOvW1.has_value());
        EXPECT_TRUE(*rOvW1 == -1 || (*rOvW1 >= 0 && *rOvW1 <= 15));
        const auto rOvW2 = Shell32::InvokeSHGetIconOverlayIndexW(L"Z:\\cbnt_no_such_overlay_999.dll", 0);
        ASSERT_TRUE(rOvW2.has_value());
        EXPECT_TRUE(*rOvW2 == -1 || (*rOvW2 >= 0 && *rOvW2 <= 15));

        // ShlwApi::Ordinal_357 (SHGetNewLinkInfoW) on real temp file & empty-path boundary
        {
            Fix::ScopedTempDir lnkDir(L"cbnt_ch_357");
            ASSERT_TRUE(lnkDir.Valid());
            Fix::ScopedTempFile lnkTarget(lnkDir, L"target.txt", "cbnt_357");
            ASSERT_TRUE(lnkTarget.Valid());
            std::array<wchar_t, MAX_PATH> lnkOut{};
            std::int32_t mustCopy = -1;
            const auto r357A = ShlwApi::InvokeOrdinal_357(
                lnkTarget.Path().c_str(), lnkDir.Path().c_str(), lnkOut.data(), &mustCopy, 0U);
            ASSERT_TRUE(r357A.has_value());
            EXPECT_TRUE(*r357A == 0 || *r357A == 1);
            if (*r357A != 0)
            {
                EXPECT_NE(lnkOut[0], L'\0');
            }
            std::array<wchar_t, MAX_PATH> lnkBad{};
            std::int32_t mustCopy2 = -1;
            const auto r357B = ShlwApi::InvokeOrdinal_357(
                L"", L"", lnkBad.data(), &mustCopy2, 0U);
            ASSERT_TRUE(r357B.has_value());
            EXPECT_TRUE(*r357B == 0 || *r357B == 1);
        }
    }
}

// ============================================================================
// 6. AdvApi32, CfgMgr32, ComBase, NCrypt, RpcRt4, SecHost & Ws2_32 Read-Only Flows
// ============================================================================

TEST(Func_CrossHost_PortableRaii, AdvApi32CfgMgr32ComBaseNCryptRpcAndWs2ReadOnly)
{
    // A. AdvApi32::GetLocalManagedApplications (RAII LocalFree)
    {
        std::uint32_t userAppsCount = 0U;
        ScopedLocalAllocPtr userApps;
        const auto rUser = AdvApi32::InvokeGetLocalManagedApplications(1, &userAppsCount, userApps.PutVoid());
        ExpectDnsStatusOrNotFound(rUser, "GetLocalManagedApplications[user]");
        if (rUser.has_value() && *rUser == ERROR_SUCCESS && userAppsCount > 0U)
        {
            EXPECT_NE(userApps.Get(), nullptr);
        }

        std::uint32_t machAppsCount = 0U;
        ScopedLocalAllocPtr machApps;
        const auto rMach = AdvApi32::InvokeGetLocalManagedApplications(0, &machAppsCount, machApps.PutVoid());
        ExpectDnsStatusOrNotFound(rMach, "GetLocalManagedApplications[machine]");
        if (rMach.has_value() && *rMach == ERROR_SUCCESS && machAppsCount > 0U)
        {
            EXPECT_NE(machApps.Get(), nullptr);
        }
    }

    // B. AdvApi32::LsaICLookupNamesWithCreds (256-byte zeroed buffers matching safe ABI shapes)
    {
        ExpectNtErr(
            AdvApi32::InvokeLsaICLookupNamesWithCreds(
                nullptr, nullptr, 0U, 0U, nullptr, 0U, 0, 0U, nullptr, nullptr, 0, nullptr),
            "LsaICLookupNamesWithCreds[null_zero]");

        std::array<std::uint16_t, 128U> words{};
        std::array<std::uint8_t, 256U> ctx{};
        std::array<std::uint64_t, 32U> q1{};
        std::array<std::uint64_t, 32U> q2{};
        std::array<std::uint32_t, 64U> outVal{};
        ExpectNtErr(
            AdvApi32::InvokeLsaICLookupNamesWithCreds(
                L"", words.data(), 0U, 0U, ctx.data(), 0U, 0, 0U, q1.data(), q2.data(), 0, outVal.data()),
            "LsaICLookupNamesWithCreds[empty_zeroed]");
    }

    // C. AdvApi32::SaferiIsDllAllowed (256-byte zeroed readable buffers for both args; never nullptr)
    {
        std::array<std::uint8_t, 256U> buf0{};
        std::array<void*, 32U> buf1{};
        const auto rSaf1 = AdvApi32::InvokeSaferiIsDllAllowed(buf0.data(), buf1.data());
        ExpectStatusZeroOrNeg(rSaf1, "SaferiIsDllAllowed[zero_bufs_1]");

        std::array<std::uint8_t, 256U> buf2{};
        std::array<void*, 32U> buf3{};
        const auto rSaf2 = AdvApi32::InvokeSaferiIsDllAllowed(buf2.data(), buf3.data());
        ExpectStatusZeroOrNeg(rSaf2, "SaferiIsDllAllowed[zero_bufs_2]");
        if (rSaf1.has_value() && rSaf2.has_value())
        {
            EXPECT_EQ(*rSaf1, *rSaf2);
        }
    }

    // D. CfgMgr32::CM_Get_First_Log_Conf (free via CM_Free_Log_Conf_Handle if ever 0)
    {
        LOG_CONF lc1 = 0U;
        const auto rLc1 = CfgMgr32::InvokeCM_Get_First_Log_Conf(&lc1, 0U, 0U);
        ExpectWin32Err(rLc1, "CM_Get_First_Log_Conf[zero_devinst]");
        if (rLc1.has_value() && *rLc1 == 0U && lc1 != 0U)
        {
            ::CbNt::Testing::ExpectValEq(CfgMgr32::InvokeCM_Free_Log_Conf_Handle(lc1), 0U, "CM_Free_Log_Conf_Handle");
        }

        LOG_CONF lc2 = 0U;
        const auto rLc2 = CfgMgr32::InvokeCM_Get_First_Log_Conf(&lc2, 0xFFFF0001U, 0xFFFFFFFFU);
        ExpectWin32Err(rLc2, "CM_Get_First_Log_Conf[bogus_devinst]");
        if (rLc2.has_value() && *rLc2 == 0U && lc2 != 0U)
        {
            ::CbNt::Testing::ExpectValEq(CfgMgr32::InvokeCM_Free_Log_Conf_Handle(lc2), 0U, "CM_Free_Log_Conf_Handle");
        }
    }

    // E. ComBase::InternalCStdIdentityGetInternalUnk (pure pointer-offset arithmetic invariant)
    {
        alignas(16) std::array<std::uint8_t, 1024U> dummyObj{};
        const std::uintptr_t base1 = PtrBits(dummyObj.data());
        const std::uintptr_t base2 = PtrBits(dummyObj.data() + 64U);

        const auto rUnk1 = ComBase::InvokeInternalCStdIdentityGetInternalUnk(base1);
        const auto rUnk2 = ComBase::InvokeInternalCStdIdentityGetInternalUnk(base2);
        ASSERT_TRUE(rUnk1.has_value());
        ASSERT_TRUE(rUnk2.has_value());
        EXPECT_GT(*rUnk1, base1);
        EXPECT_LT(*rUnk1 - base1, 0x400U);
        EXPECT_EQ(*rUnk2 - *rUnk1, 64U);
    }

    // F. NCrypt::NCryptQueryProtectionDescriptorName
    {
        std::array<wchar_t, 128U> descBuf1{};
        std::size_t cch1 = descBuf1.size();
        ExpectHrErr(
            NCrypt::InvokeNCryptQueryProtectionDescriptorName(L"", descBuf1.data(), &cch1, 0x80000000U),
            "NCryptQueryProtectionDescriptorName[bad_flags]");

        std::array<wchar_t, 128U> descBuf2{};
        std::size_t cch2 = descBuf2.size();
        ExpectHrErr(
            NCrypt::InvokeNCryptQueryProtectionDescriptorName(
                L"CBNT_Nonexistent_Descriptor_999",
                descBuf2.data(),
                &cch2,
                0U),
            "NCryptQueryProtectionDescriptorName[nonexistent]");
    }

    // G. RpcRt4::I_RpcServerCheckClientRestriction
    //    Takes RPC_BINDING_HANDLE (NOT a Win32 kernel HANDLE!); nullptr checks current thread RPC call.
    {
        const auto rRpc1 = RpcRt4::InvokeI_RpcServerCheckClientRestriction(nullptr);
        const auto rRpc2 = RpcRt4::InvokeI_RpcServerCheckClientRestriction(nullptr);
        ExpectDnsStatusOrNotFound(rRpc1, "I_RpcServerCheckClientRestriction[null_1]");
        ExpectDnsStatusOrNotFound(rRpc2, "I_RpcServerCheckClientRestriction[null_2]");
        if (rRpc1.has_value() && rRpc2.has_value())
        {
            EXPECT_EQ(*rRpc1, *rRpc2);
        }
    }

    // H. Ws2_32::WSAGetServiceClassNameByClassIdA/W
    //    On x64, run full post-WSAStartup catalog lookup; on Win32, Build 26340 SysWOW64 ws2_32.dll
    //    invokes an unverified 32-bit NSP vtable entry after WSAStartup, so Win32 verifies the live
    //    WSANOTINITIALISED contract inside child worker `crosshost_ws2_uninit`.
#if defined(_M_X64)
    {
        Fix::ScopedWinsock wsa;
        ASSERT_TRUE(wsa.Valid());

        GUID bogusClassId{ 0xDEADBEEFU, 0xCAFEU, 0xBABEU, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };

        std::array<char, 64U> nameA{};
        std::uint32_t lenA0 = 0U;
        ExpectValEq(
            Ws2_32::InvokeWSAGetServiceClassNameByClassIdA(&bogusClassId, nameA.data(), &lenA0),
            -1,
            "WSAGetServiceClassNameByClassIdA[zero_len]");
        ExpectValNe(Ws2_32::InvokeWSAGetLastError(), 0, "WSAGetLastError[class_a_zero]");

        std::uint32_t lenA64 = static_cast<std::uint32_t>(nameA.size());
        ExpectValEq(
            Ws2_32::InvokeWSAGetServiceClassNameByClassIdA(&bogusClassId, nameA.data(), &lenA64),
            -1,
            "WSAGetServiceClassNameByClassIdA[buf_64]");
        ExpectValNe(Ws2_32::InvokeWSAGetLastError(), 0, "WSAGetLastError[class_a_buf]");

        std::array<wchar_t, 64U> nameW{};
        std::uint32_t lenW0 = 0U;
        ExpectValEq(
            Ws2_32::InvokeWSAGetServiceClassNameByClassIdW(&bogusClassId, nameW.data(), &lenW0),
            -1,
            "WSAGetServiceClassNameByClassIdW[zero_len]");
        ExpectValNe(Ws2_32::InvokeWSAGetLastError(), 0, "WSAGetLastError[class_w_zero]");

        std::uint32_t lenW64 = static_cast<std::uint32_t>(nameW.size() * sizeof(wchar_t));
        ExpectValEq(
            Ws2_32::InvokeWSAGetServiceClassNameByClassIdW(&bogusClassId, nameW.data(), &lenW64),
            -1,
            "WSAGetServiceClassNameByClassIdW[buf_64]");
        ExpectValNe(Ws2_32::InvokeWSAGetLastError(), 0, "WSAGetLastError[class_w_buf]");
    }
#endif

    // I. SecHost::ProcessTraceBufferIncrementReference (ExportNotFound ok on Server 2022)
    {
        const auto rTr1 = SecHost::InvokeProcessTraceBufferIncrementReference(0ULL, nullptr);
        if (rTr1.has_value())
        {
            ExpectValIn(rTr1, { 0ULL, 6ULL, 87ULL }, "ProcessTraceBufferIncrementReference[0_null]");
        }
        else
        {
            EXPECT_EQ(rTr1.error().code, LoadErrorCode::ExportNotFound);
        }

        const auto rTr2 = SecHost::InvokeProcessTraceBufferIncrementReference(1ULL, nullptr);
        if (rTr2.has_value())
        {
            ExpectValIn(rTr2, { 6ULL, 87ULL }, "ProcessTraceBufferIncrementReference[1_null]");
        }
        else
        {
            EXPECT_EQ(rTr2.error().code, LoadErrorCode::ExportNotFound);
        }
    }
}

// ============================================================================
// 7. DnsApi Read-Only Cache, Legacy NetInfo & Zero-Trust DNS Queries
// ============================================================================

TEST(Func_CrossHost_PortableRaii, DnsApiReadOnlyCacheAndZeroTrustQueries)
{
    // A. DnsAcquireContextHandle_A & DnsAcquireContextHandle_W (RAII DnsReleaseContextHandle)
    {
        ExpectWin32Err(
            DnsApi::InvokeDnsAcquireContextHandle_A(0U, nullptr, nullptr),
            "DnsAcquireContextHandle_A[null_out]");
        ScopedDnsContextHandle ctxA;
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeDnsAcquireContextHandle_A(0U, nullptr, ctxA.Put()),
            "DnsAcquireContextHandle_A[default_creds]");
        ctxA.Reset();

        ExpectWin32Err(
            DnsApi::InvokeDnsAcquireContextHandle_W(0U, nullptr, nullptr),
            "DnsAcquireContextHandle_W[null_out]");
        ScopedDnsContextHandle ctxW;
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeDnsAcquireContextHandle_W(0U, nullptr, ctxW.Put()),
            "DnsAcquireContextHandle_W[default_creds]");
        ctxW.Reset();
    }

    // B. DnsGetCacheDataTable & DnsGetCacheDataTableEx
    //    NEVER pass nullptr to DnsGetCacheDataTable (AVs on Build 26340!).
    //    Always walk and free returned DNS_CACHE_ENTRY linked list via DnsFree(..., DnsFreeFlat).
    {
        std::uint64_t slot1 = 0ULL;
        const auto rTab1 = DnsApi::InvokeDnsGetCacheDataTable(&slot1);
        FreeDnsCacheTableSlot(slot1);
        ExpectDnsStatusOrNotFound(rTab1, "DnsGetCacheDataTable[1]");

        std::uint64_t slot2 = 0ULL;
        const auto rTab2 = DnsApi::InvokeDnsGetCacheDataTable(&slot2);
        FreeDnsCacheTableSlot(slot2);
        ExpectDnsStatusOrNotFound(rTab2, "DnsGetCacheDataTable[2]");

        const auto rTabExNull = DnsApi::InvokeDnsGetCacheDataTableEx(0ULL, nullptr);
        if (rTabExNull.has_value())
        {
            ExpectValIn(rTabExNull, { 0ULL, 87ULL, 120ULL }, "DnsGetCacheDataTableEx[null_out]");
        }
        else
        {
            EXPECT_EQ(rTabExNull.error().code, LoadErrorCode::ExportNotFound);
        }

        void* exTable = nullptr;
        const auto rTabEx = DnsApi::InvokeDnsGetCacheDataTableEx(0ULL, &exTable);
        FreeDnsCacheTablePtr(exTable);
        ExpectDnsStatusOrNotFound(rTabEx, "DnsGetCacheDataTableEx[valid_out]");
    }

    // C. DnsConnectionGetHandleForHostUrlPrivate
    {
        ExpectWin32ErrOrNotFound(
            DnsApi::InvokeDnsConnectionGetHandleForHostUrlPrivate(nullptr, nullptr, nullptr, 0U, nullptr, nullptr),
            "DnsConnectionGetHandleForHostUrlPrivate[null]");

        std::array<std::uint8_t, 256U> ctxBuf{};
        std::uint32_t outVal = 0U;
        void* outHandle = nullptr;
        const auto rConn = DnsApi::InvokeDnsConnectionGetHandleForHostUrlPrivate(
            L"https://nonexistent.cbnt.invalid/",
            L"nonexistent.cbnt.invalid",
            ctxBuf.data(),
            0U,
            &outVal,
            &outHandle);
        ExpectDnsStatusOrNotFound(rConn, "DnsConnectionGetHandleForHostUrlPrivate[nonexistent]");
        if (rConn.has_value() && *rConn == 0U && outHandle != nullptr)
        {
            static_cast<void>(::CloseHandle(outHandle));
        }
    }

    // D. DnsGetDdrInfoInternal, DnsGetPolicyTableInfoPrivate, DnsGetProxyInfoPrivate
    {
        ExpectWin32ErrOrNotFound(
            DnsApi::InvokeDnsGetDdrInfoInternal(nullptr, 0, nullptr),
            "DnsGetDdrInfoInternal[null]");
        std::array<std::int16_t, 128U> ddrItem{};
        void* ddrOut = nullptr;
        const auto rDdr = DnsApi::InvokeDnsGetDdrInfoInternal(ddrItem.data(), 0, &ddrOut);
        ExpectDnsStatusOrNotFound(rDdr, "DnsGetDdrInfoInternal[zero_buf]");
        if (rDdr.has_value() && *rDdr == 0U && ddrOut != nullptr)
        {
            static_cast<void>(DnsApi::InvokeDnsFree(ddrOut, 0U));
        }

        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeDnsGetPolicyTableInfoPrivate(nullptr, '\0', nullptr, nullptr),
            "DnsGetPolicyTableInfoPrivate[null]");
        std::array<wchar_t, 64U> polName{};
        void* polOut = nullptr;
        std::int32_t polInt = 0;
        const auto rPol = DnsApi::InvokeDnsGetPolicyTableInfoPrivate(polName.data(), '\0', &polOut, &polInt);
        ExpectDnsStatusOrNotFound(rPol, "DnsGetPolicyTableInfoPrivate[empty_name]");
        if (rPol.has_value() && *rPol == 0U && polOut != nullptr)
        {
            static_cast<void>(DnsApi::InvokeDnsFreePolicyConfig(PtrBits(polOut)));
        }

        ExpectWin32ErrOrNotFound(
            DnsApi::InvokeDnsGetProxyInfoPrivate(nullptr, 0U, 0U, nullptr),
            "DnsGetProxyInfoPrivate[null]");
        std::array<wchar_t, 64U> proxyAddr{};
        std::uint32_t proxyOutVal = 0U;
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeDnsGetProxyInfoPrivate(proxyAddr.data(), 0U, 0U, &proxyOutVal),
            "DnsGetProxyInfoPrivate[empty_addr]");
    }

    // E. Zero-Trust DNS Read-Only Queries (Build 26340 active, Server 2025 ERROR_NOT_SUPPORTED, 20348 ExportNotFound)
    //    NEVER pass 0xFFFFFFFFFFFFFFFF as pointers; always use invalid version / null out so
    //    no ambiguous allocations occur, and free via DnsFreeZt* defensively if any returns 0.
    {
        // DnsGetZtClientCertConfig
        ExpectWin32ErrOrNotFound(
            DnsApi::InvokeDnsGetZtClientCertConfig(0, 0U, 0U, nullptr),
            "DnsGetZtClientCertConfig[null_out]");
        std::array<std::uint64_t, 32U> ztCertBuf{};
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeDnsGetZtClientCertConfig(0x7FFF0001, 0U, 0U, ztCertBuf.data()),
            "DnsGetZtClientCertConfig[invalid_ver]");

        // DnsGetZtConfig
        ExpectWin32ErrOrNotFound(
            DnsApi::InvokeDnsGetZtConfig(0, 0, nullptr),
            "DnsGetZtConfig[null_out]");
        std::array<std::uint64_t, 32U> ztCfgBuf{};
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeDnsGetZtConfig(0x7FFF0001, 0, ztCfgBuf.data()),
            "DnsGetZtConfig[invalid_ver]");

        // DnsGetZtFilterIds (NEVER pass -1!)
        ExpectWin32ErrOrNotFound(
            DnsApi::InvokeDnsGetZtFilterIds(0U, 0U),
            "DnsGetZtFilterIds[null_null]");
        std::uint64_t filterCountSlot = 0ULL;
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeDnsGetZtFilterIds(PtrBits(&filterCountSlot), 0U),
            "DnsGetZtFilterIds[count_only_null_arr]");

        // DnsGetZtRules
        ExpectWin32ErrOrNotFound(
            DnsApi::InvokeDnsGetZtRules(0U, 0ULL, 0U, nullptr, nullptr),
            "DnsGetZtRules[null_out]");
        std::uint32_t rulesCount = 0U;
        void* rulesOut = nullptr;
        const auto rZtRules = DnsApi::InvokeDnsGetZtRules(0x7FFF0001U, 0ULL, 0U, &rulesCount, &rulesOut);
        ExpectDnsStatusOrNotFound(rZtRules, "DnsGetZtRules[invalid_ver]");
        if (rZtRules.has_value() && *rZtRules == 0U && rulesOut != nullptr)
        {
            static_cast<void>(DnsApi::InvokeDnsFreeZtRules(rulesCount, std::bit_cast<char*>(rulesOut)));
        }

        // DnsGetZtTrustedCa
        ExpectWin32ErrOrNotFound(
            DnsApi::InvokeDnsGetZtTrustedCa(0U, 0ULL, 0U, nullptr),
            "DnsGetZtTrustedCa[null_out]");
        void* trustedCaOut = nullptr;
        const auto rZtCa = DnsApi::InvokeDnsGetZtTrustedCa(0x7FFF0001U, 0ULL, 0U, &trustedCaOut);
        ExpectDnsStatusOrNotFound(rZtCa, "DnsGetZtTrustedCa[invalid_ver]");
        if (rZtCa.has_value() && *rZtCa == 0U && trustedCaOut != nullptr)
        {
            static_cast<void>(DnsApi::InvokeDnsFreeZtTrustedCa(trustedCaOut));
        }

        // DnsGetZtTrustedServers
        ExpectWin32ErrOrNotFound(
            DnsApi::InvokeDnsGetZtTrustedServers(0U, 0ULL, 0U, nullptr, nullptr),
            "DnsGetZtTrustedServers[null_out]");
        std::uint32_t srvCount = 0U;
        void* srvOut = nullptr;
        const auto rZtSrv = DnsApi::InvokeDnsGetZtTrustedServers(0x7FFF0001U, 0ULL, 0U, &srvCount, &srvOut);
        ExpectDnsStatusOrNotFound(rZtSrv, "DnsGetZtTrustedServers[invalid_ver]");
        if (rZtSrv.has_value() && *rZtSrv == 0U && srvOut != nullptr)
        {
            static_cast<void>(DnsApi::InvokeDnsFreeZtTrustedServers(srvCount, std::bit_cast<char*>(srvOut)));
        }

        // DnsZtHelperGetSettings
        ExpectWin32ErrOrNotFound(
            DnsApi::InvokeDnsZtHelperGetSettings(0U, 0ULL, 0U, nullptr, nullptr),
            "DnsZtHelperGetSettings[null_out]");
        std::array<std::uint32_t, 64U> ztHelperIn{};
        std::array<std::uint32_t, 64U> ztHelperOut{};
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeDnsZtHelperGetSettings(0x7FFF0001U, 0ULL, 0U, ztHelperIn.data(), ztHelperOut.data()),
            "DnsZtHelperGetSettings[invalid_ver]");
    }

    // F. Retired / Internal DnsApi Queries (Server 2022/2025 active vs Win11 26340 ERROR_CALL_NOT_IMPLEMENTED=120)
    {
        // Dns_RecvTcp (valid 256-byte buffers; never nullptr)
        std::array<std::uint32_t, 64U> tcpMsg1{};
        std::array<std::uint32_t, 64U> tcpMsg2{};
        tcpMsg2[0] = 32U;
        ExpectWin32ErrOrNotFound(DnsApi::InvokeDns_RecvTcp(tcpMsg1.data()), "Dns_RecvTcp[zero_buf]");
        ExpectWin32ErrOrNotFound(DnsApi::InvokeDns_RecvTcp(tcpMsg2.data()), "Dns_RecvTcp[sized32]");

        // Local_GetRecordsForLocalNameEx (never pass -1 for contextValue!)
        std::array<std::int32_t, 64U> localRec1{};
        std::array<std::int32_t, 64U> localRec2{};
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeLocal_GetRecordsForLocalNameEx(localRec1.data(), L'\0', L"nonexistent.cbnt.invalid", 0U, 0),
            "Local_GetRecordsForLocalNameEx[nonexistent]");
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeLocal_GetRecordsForLocalNameEx(localRec2.data(), L'\0', L"", 0U, 1),
            "Local_GetRecordsForLocalNameEx[empty]");

        // NetInfo_BuildEx
        std::array<std::uint32_t, 64U> netBuildOut{};
        std::array<std::uint8_t, 256U> netBuildCtx{};
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeNetInfo_BuildEx(0U, netBuildOut.data(), netBuildCtx.data()),
            "NetInfo_BuildEx[flags_0]");
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeNetInfo_BuildEx(1U, netBuildOut.data(), netBuildCtx.data()),
            "NetInfo_BuildEx[flags_1]");

        // NetInfo_CreatePerNetworkNetinfo (512-byte zeroed DNS_NETINFO backing)
        std::array<void*, 64U> netInfoBuf0{};
        std::array<void*, 64U> netInfoBuf1{};
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeNetInfo_CreatePerNetworkNetinfo(nullptr, netInfoBuf1.data()),
            "NetInfo_CreatePerNetworkNetinfo[null_netinfo]");
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeNetInfo_CreatePerNetworkNetinfo(netInfoBuf0.data(), netInfoBuf1.data()),
            "NetInfo_CreatePerNetworkNetinfo[zero_netinfo]");

        // NetInfo_GetAdapterByInterfaceIndex
        std::array<std::uint8_t, 512U> netIfBuf{};
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeNetInfo_GetAdapterByInterfaceIndex(netIfBuf.data(), 0U, 0),
            "NetInfo_GetAdapterByInterfaceIndex[idx_0]");
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeNetInfo_GetAdapterByInterfaceIndex(netIfBuf.data(), 1U, 1),
            "NetInfo_GetAdapterByInterfaceIndex[idx_1]");

        // NetInfo_GetAdapterByName
        std::array<void*, 64U> netNameBuf{};
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeNetInfo_GetAdapterByName(nullptr, L"cbnt_nonexistent_adapter"),
            "NetInfo_GetAdapterByName[null_netinfo]");
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeNetInfo_GetAdapterByName(netNameBuf.data(), L""),
            "NetInfo_GetAdapterByName[empty_name]");

        // NetInfo_IsAddrConfig
        std::array<void*, 64U> netAddrBuf{};
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeNetInfo_IsAddrConfig(netAddrBuf.data(), 0),
            "NetInfo_IsAddrConfig[type_0]");
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeNetInfo_IsAddrConfig(netAddrBuf.data(), 1),
            "NetInfo_IsAddrConfig[type_1]");

        // Reg_ReadUpdateInfo
        std::array<std::uint8_t, 512U> regUpdBuf1{};
        std::array<std::uint8_t, 512U> regUpdBuf2{};
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeReg_ReadUpdateInfo(L"CBNT_Nonexistent_Adapter_1", regUpdBuf1.data()),
            "Reg_ReadUpdateInfo[nonexistent]");
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeReg_ReadUpdateInfo(L"", regUpdBuf2.data()),
            "Reg_ReadUpdateInfo[empty]");

        // Socket_RecvFrom
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeSocket_RecvFrom(0U, 0, 0U, 0, nullptr, L"", nullptr, nullptr, 0U, nullptr),
            "Socket_RecvFrom[null_outs]");
        std::array<std::int32_t, 64U> sockOut1{};
        std::array<std::int32_t, 64U> sockOut2{};
        std::array<char, 256U> sockDst{};
        std::array<std::uint32_t, 64U> sockOut3{};
        ExpectDnsStatusOrNotFound(
            DnsApi::InvokeSocket_RecvFrom(
                0U, 0, 0U, 0, sockOut1.data(), L"", sockOut2.data(), sockDst.data(), 0U, sockOut3.data()),
            "Socket_RecvFrom[scratch_outs]");
    }
}

// ============================================================================
// 8. Child-Isolated Privileged, Thread-State & Stateful DnsApi Probes
// ============================================================================

TEST(Func_CrossHost_PortableRaii, ChildIsolatedPrivilegedAndStatefulApis)
{
    auto runOkChild = [](const char* const spec) {
        const auto r = Fix::RunSelfChildProbe(spec, 20000U);
        ASSERT_TRUE(r.launched) << spec << " err=" << r.launchError << " out=" << r.output;
        EXPECT_FALSE(r.timedOut) << spec << " out=" << r.output;
        EXPECT_EQ(r.exitCode, 0U) << spec << " out=" << r.output;
    };

    runOkChild("crosshost_priv_mutators");
    runOkChild("crosshost_user32_thread_state");
    runOkChild("crosshost_dns_stateful_and_zt_mutators");
    runOkChild("crosshost_ws2_uninit");
    runOkChild("crosshost_winhttp_internal");
    runOkChild("crosshost_global_hooks_and_state");
    runOkChild("crosshost_session1_desktop_and_shell");
}

// ============================================================================
// 9. Server 2025 / Session-1 / Azure VM Portable RAII & Callback-Safe Suite
// ============================================================================

TEST(Func_CrossHost_PortableRaii, CiServer2025PortableAndCallbackSafeRaii)
{
    // Compare cold-start results with the subsequent calls inside the leak checks.
    std::int32_t firstEsc{};
    std::int32_t firstFontStatus{};
    std::uintptr_t firstConnect{};
    std::uintptr_t firstDisconnect{};
    {
        Fix::ScopedMessageWindow warmWnd(L"CbNtWarmCiPort");
        static_cast<void>(warmWnd.Valid());
        std::uint32_t warmFound = 0U;
        ::CbNt::Testing::ExpectValIn(KernelBase::InvokeGetCommPorts(nullptr, 0U, &warmFound), { ERROR_SUCCESS, ERROR_FILE_NOT_FOUND, ERROR_MORE_DATA }, "GetCommPorts");
        constexpr std::uint32_t kWarmCertCu = 0x00010000U;
        std::uint32_t warmCnt = 0U;
        ::CbNt::Testing::ExpectBoolFalse(Crypt32::InvokeCertEnumSystemStoreLocation(
            0U, &warmCnt, std::bit_cast<void*>(&DummyCertEnumSystemStoreLocationCb)), "CertEnumSystemStoreLocation");
        ::CbNt::Testing::ExpectBoolFalse(Crypt32::InvokeCertEnumSystemStore(
            kWarmCertCu, nullptr, &warmCnt, std::bit_cast<void*>(&DummyCertEnumSystemStoreCb)), "CertEnumSystemStore");
        ::CbNt::Testing::ExpectBoolFalse(Crypt32::InvokeCertEnumPhysicalStore(
            L"MY", kWarmCertCu, &warmCnt, std::bit_cast<void*>(&DummyCertEnumPhysicalStoreCb)), "CertEnumPhysicalStore");
        static constexpr GUID kWarmGuid{
            0x6D4F8A11U, 0x3C22U, 0x4E91U, { 0x9AU, 0x10U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U }
        };
        ::CbNt::Testing::ExpectValEq(AdvApi32::InvokeSetTraceCallback(&kWarmGuid, std::bit_cast<void*>(&DummyEtwEventCallback)), 0U, "SetTraceCallback");
        ::CbNt::Testing::ExpectValEq(AdvApi32::InvokeRemoveTraceCallback(&kWarmGuid), 0U, "RemoveTraceCallback");
        const auto profile = AdvApi32::InvokeCredProfileLoaded().value();
        EXPECT_TRUE(profile == FALSE || profile == TRUE);
        EXPECT_EQ(User32::InvokeOrdinal_2518().value(), 1U);
        if (const auto rWarmDesk = User32::InvokeOpenInputDesktop(0U, 0, DESKTOP_READOBJECTS);
            rWarmDesk.has_value() && *rWarmDesk != nullptr)
        {
            EXPECT_NE(::CloseDesktop(*rWarmDesk), FALSE);
        }
        firstEsc = ShlwApi::InvokeIsInternetESCEnabled().value();
        firstConnect = User32::InvokeDoSoundConnect().value();
        firstDisconnect = User32::InvokeDoSoundDisconnect().value();
        EXPECT_EQ(SecHost::InvokeCredProfileLoaded().value(), profile);
        firstFontStatus = Gdi32Full::InvokeGdiLoadType1Fonts().value();
        {
            Fix::ScopedMemoryDc warmDc;
            if (warmDc.Valid())
            {
                RECT warmRc{ 0, 0, 100, 32 };
                const auto drawnHeight = ShlwApi::InvokeOrdinal_61(warmDc.Dc(), L"W", 1, &warmRc, DT_CALCRECT);
                EXPECT_GT(drawnHeight.value(), 0);
                EXPECT_EQ(*drawnHeight, warmRc.bottom - warmRc.top);
            }
        }
        EXPECT_EQ(DbgHelp::InvokeSymGetOptions().value(), DbgHelp::InvokeSymGetOptions().value());
        const std::wstring warmU32 = System32FilePathW(L"user32.dll");
        ScopedIconHandle warmIcon;
        ::CbNt::Testing::ExpectValEq(Shell32::InvokeSHDefExtractIconW(warmU32.c_str(), 0, 0U, warmIcon.Put(), nullptr, 32U), 0U, "SHDefExtractIconW");
        warmIcon.Reset();
    }

    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // A. KernelBase & Kernel32 CPU XState, COM Ports, Console & WTS Session Queries
        {
            const auto rKbXs1 = KernelBase::InvokeGetEnabledXStateFeatures();
            const auto rKbXs2 = KernelBase::InvokeGetEnabledXStateFeatures();
            const auto rK32Xs1 = Kernel32::InvokeGetEnabledXStateFeatures();
            const auto rK32Xs2 = Kernel32::InvokeGetEnabledXStateFeatures();
            const auto rThXs1 = KernelBase::InvokeGetThreadEnabledXStateFeatures();
            const auto rThXs2 = KernelBase::InvokeGetThreadEnabledXStateFeatures();
            ASSERT_TRUE(rKbXs1.has_value() && rKbXs2.has_value());
            ASSERT_TRUE(rK32Xs1.has_value() && rK32Xs2.has_value());
            ASSERT_TRUE(rThXs1.has_value() && rThXs2.has_value());
            EXPECT_EQ(*rKbXs1, *rKbXs2);
            EXPECT_EQ(*rK32Xs1, *rK32Xs2);
            EXPECT_EQ(*rKbXs1, *rK32Xs1);
            EXPECT_EQ(*rThXs1, *rThXs2);
            EXPECT_EQ((*rKbXs1 & 3ULL), 3ULL);
            EXPECT_EQ((*rThXs1 & 3ULL), 3ULL);

            // GetCommPorts: size query + live buffer query (works with 0 or N COM ports)
            std::uint32_t found0 = 0xFFFFFFFFU;
            ExpectValIn(
                KernelBase::InvokeGetCommPorts(nullptr, 0U, &found0),
                { 0ULL, static_cast<std::uint64_t>(ERROR_FILE_NOT_FOUND), static_cast<std::uint64_t>(ERROR_MORE_DATA) },
                "KernelBase::GetCommPorts[size_query]");
            std::array<std::uint32_t, 64U> commPorts{};
            std::uint32_t foundBuf = 0U;
            ExpectValIn(
                KernelBase::InvokeGetCommPorts(commPorts.data(), static_cast<std::uint32_t>(commPorts.size()), &foundBuf),
                { 0ULL, static_cast<std::uint64_t>(ERROR_FILE_NOT_FOUND), static_cast<std::uint64_t>(ERROR_MORE_DATA) },
                "KernelBase::GetCommPorts[valid_buf]");

            // Console CP / OutputCP / Window (CP437, CP65001, or detached 0; HWND or nullptr)
            const auto rKbCp1 = KernelBase::InvokeGetConsoleCP();
            const auto rKbCp2 = KernelBase::InvokeGetConsoleCP();
            const auto rK32Cp1 = Kernel32::InvokeGetConsoleCP();
            const auto rK32Cp2 = Kernel32::InvokeGetConsoleCP();
            ASSERT_TRUE(rKbCp1.has_value() && rKbCp2.has_value() && rK32Cp1.has_value() && rK32Cp2.has_value());
            EXPECT_EQ(*rKbCp1, *rKbCp2);
            EXPECT_EQ(*rK32Cp1, *rK32Cp2);
            EXPECT_EQ(*rKbCp1, *rK32Cp1);
            EXPECT_LE(*rKbCp1, 65535U);

            const auto rKbOcp1 = KernelBase::InvokeGetConsoleOutputCP();
            const auto rKbOcp2 = KernelBase::InvokeGetConsoleOutputCP();
            const auto rK32Ocp1 = Kernel32::InvokeGetConsoleOutputCP();
            const auto rK32Ocp2 = Kernel32::InvokeGetConsoleOutputCP();
            ASSERT_TRUE(rKbOcp1.has_value() && rKbOcp2.has_value() && rK32Ocp1.has_value() && rK32Ocp2.has_value());
            EXPECT_EQ(*rKbOcp1, *rKbOcp2);
            EXPECT_EQ(*rK32Ocp1, *rK32Ocp2);
            EXPECT_EQ(*rKbOcp1, *rK32Ocp1);
            EXPECT_LE(*rKbOcp1, 65535U);

            const auto rKbCw1 = KernelBase::InvokeGetConsoleWindow();
            const auto rKbCw2 = KernelBase::InvokeGetConsoleWindow();
            const auto rK32Cw1 = Kernel32::InvokeGetConsoleWindow();
            const auto rK32Cw2 = Kernel32::InvokeGetConsoleWindow();
            ASSERT_TRUE(rKbCw1.has_value() && rKbCw2.has_value() && rK32Cw1.has_value() && rK32Cw2.has_value());
            EXPECT_EQ(*rKbCw1, *rKbCw2);
            EXPECT_EQ(*rK32Cw1, *rK32Cw2);
            EXPECT_EQ(*rKbCw1, *rK32Cw1);

            // ConsoleOriginalTitle A/W parity + zero-size boundary
            std::array<char, 512U> kbTitleA{};
            std::array<char, 512U> k32TitleA{};
            std::array<wchar_t, 512U> kbTitleW{};
            std::array<wchar_t, 512U> k32TitleW{};
            const auto rKbTa = KernelBase::InvokeGetConsoleOriginalTitleA(kbTitleA.data(), static_cast<std::uint32_t>(kbTitleA.size()));
            const auto rK32Ta = Kernel32::InvokeGetConsoleOriginalTitleA(k32TitleA.data(), static_cast<std::uint32_t>(k32TitleA.size()));
            const auto rKbTw = KernelBase::InvokeGetConsoleOriginalTitleW(kbTitleW.data(), static_cast<std::uint32_t>(kbTitleW.size()));
            const auto rK32Tw = Kernel32::InvokeGetConsoleOriginalTitleW(k32TitleW.data(), static_cast<std::uint32_t>(k32TitleW.size()));
            ASSERT_TRUE(rKbTa.has_value() && rK32Ta.has_value() && rKbTw.has_value() && rK32Tw.has_value());
            EXPECT_EQ(*rKbTa, *rK32Ta);
            EXPECT_EQ(*rKbTw, *rK32Tw);
            EXPECT_LT(*rKbTa, 512U);
            EXPECT_LT(*rKbTw, 512U);
            ExpectValEq(KernelBase::InvokeGetConsoleOriginalTitleA(kbTitleA.data(), 0U), 0U, "KernelBase::GetConsoleOriginalTitleA[zero]");
            ExpectValEq(KernelBase::InvokeGetConsoleOriginalTitleW(kbTitleW.data(), 0U), 0U, "KernelBase::GetConsoleOriginalTitleW[zero]");
            ExpectValEq(Kernel32::InvokeGetConsoleOriginalTitleA(k32TitleA.data(), 0U), 0U, "Kernel32::GetConsoleOriginalTitleA[zero]");
            ExpectValEq(Kernel32::InvokeGetConsoleOriginalTitleW(k32TitleW.data(), 0U), 0U, "Kernel32::GetConsoleOriginalTitleW[zero]");

            // WTSGetActiveConsoleSessionId (idempotent across Session 0/1/2/0xFFFFFFFF)
            const auto rWts1 = Kernel32::InvokeWTSGetActiveConsoleSessionId();
            const auto rWts2 = Kernel32::InvokeWTSGetActiveConsoleSessionId();
            ASSERT_TRUE(rWts1.has_value() && rWts2.has_value());
            EXPECT_EQ(*rWts1, *rWts2);
        }

        // B. User32 Callback-Safe Ordinals, OpenInputDesktop RAII & Session-1/Server-2025 Queries
        {
            Fix::ScopedMessageWindow msgWnd(L"CbNtCiUser32");
            ASSERT_TRUE(msgWnd.Valid());

            // Ordinal_2536 (SetWindowServicesDestroyCallback): pass nullptr (NEVER a data buffer!)
            ExpectBoolFlagOrNotFound(
                User32::InvokeOrdinal_2536(msgWnd.Get(), nullptr),
                "User32::Ordinal_2536[valid_hwnd_null_cb]");
            ExpectBoolFalse(
                User32::InvokeOrdinal_2536(nullptr, nullptr),
                "User32::Ordinal_2536[null_hwnd]");

            // Ordinal_2564 (RegisterWindowArrangementCallout)
            ExpectBoolFlagOrNotFound(
                User32::InvokeOrdinal_2564(msgWnd.Get(), 0),
                "User32::Ordinal_2564[valid_hwnd_0]");
            ExpectBoolFalse(
                User32::InvokeOrdinal_2564(BogusHwnd(), 0),
                "User32::Ordinal_2564[bogus_hwnd]");

            // Ordinal_2597 (SetCITInfo): Server 2025 returns 0xC0000003, Win11 26340 returns 0xC00000B7
            const auto checkOrd2597 = [](const auto& res, const char* label) {
                ASSERT_TRUE(res.has_value()) << label;
                const std::uint32_t st = static_cast<std::uint32_t>(*res);
                EXPECT_TRUE(st == 0U || (st & 0x80000000U) != 0U) << label << " st=0x" << std::hex << st;
            };
            checkOrd2597(User32::InvokeOrdinal_2597(0U, 0U), "User32::Ordinal_2597[zero]");
            checkOrd2597(User32::InvokeOrdinal_2597(static_cast<std::uintptr_t>('a'), 1U), "User32::Ordinal_2597[small]");

            // OpenInputDesktop: succeeds in interactive Session-1 CI -> MUST CloseDesktop to avoid leak!
            const auto rDesk = User32::InvokeOpenInputDesktop(0U, 0, DESKTOP_READOBJECTS);
            ASSERT_TRUE(rDesk.has_value());
            if (*rDesk != nullptr)
            {
                EXPECT_NE(::CloseDesktop(*rDesk), 0);
            }
            const auto rDeskBad = User32::InvokeOpenInputDesktop(0U, 0, ACCESS_SYSTEM_SECURITY);
            ASSERT_TRUE(rDeskBad.has_value());
            if (*rDeskBad != nullptr)
            {
                EXPECT_NE(::CloseDesktop(*rDeskBad), 0);
            }
            else
            {
                EXPECT_EQ(*rDeskBad, nullptr);
            }

            // Portable zero-arg User32 ordinals (Server 2025 vs Win11 26340)
            auto checkBoolOrdPair = [](auto fn, const char* label) {
                const auto r1 = fn();
                const auto r2 = fn();
                if (r1.has_value())
                {
                    ASSERT_TRUE(r2.has_value()) << label;
                    EXPECT_LE(*r1, 1U) << label;
                    EXPECT_EQ(*r1, *r2) << label;
                }
                else
                {
                    EXPECT_EQ(r1.error().code, LoadErrorCode::ExportNotFound) << label;
                }
            };
            checkBoolOrdPair([] { return User32::InvokeOrdinal_2518(); }, "User32::Ordinal_2518");
            checkBoolOrdPair([] { return User32::InvokeOrdinal_2520(); }, "User32::Ordinal_2520");
            checkBoolOrdPair([] { return User32::InvokeOrdinal_2533(); }, "User32::Ordinal_2533");
            checkBoolOrdPair([] { return User32::InvokeOrdinal_2561(); }, "User32::Ordinal_2561");
            checkBoolOrdPair([] { return User32::InvokeOrdinal_2563(); }, "User32::Ordinal_2563");
            checkBoolOrdPair([] { return User32::InvokeOrdinal_2565(); }, "User32::Ordinal_2565");
            checkBoolOrdPair([] { return User32::InvokeOrdinal_2599(); }, "User32::Ordinal_2599");

            {
                const auto r2711a = User32::InvokeOrdinal_2711();
                const auto r2711b = User32::InvokeOrdinal_2711();
                if (r2711a.has_value())
                {
                    ASSERT_TRUE(r2711b.has_value());
                    EXPECT_LE(*r2711a, 1U);
                    EXPECT_EQ(*r2711a, *r2711b);
                }
                const auto r2713a = User32::InvokeOrdinal_2713();
                const auto r2713b = User32::InvokeOrdinal_2713();
                if (r2713a.has_value())
                {
                    ASSERT_TRUE(r2713b.has_value());
                    EXPECT_GE(*r2713a, 48U);
                    EXPECT_LE(*r2713a, 960U);
                    EXPECT_EQ(*r2713a, *r2713b);
                }
                const auto r2714a = User32::InvokeOrdinal_2714();
                const auto r2714b = User32::InvokeOrdinal_2714();
                if (r2714a.has_value())
                {
                    ASSERT_TRUE(r2714b.has_value());
                    EXPECT_NE(*r2714a, 0U);
                    EXPECT_EQ(*r2714a, *r2714b);
                }
                const auto r2810a = User32::InvokeOrdinal_2810();
                const auto r2810b = User32::InvokeOrdinal_2810();
                if (r2810a.has_value())
                {
                    ASSERT_TRUE(r2810b.has_value());
                    EXPECT_EQ(*r2810a, *r2810b);
                }
            }

            // Session-1 / Interactive Desktop portable User32 queries
            {
                ExpectBoolFlag(User32::InvokeAnyPopup(), "User32::AnyPopup[1]");
                ExpectBoolFlag(User32::InvokeAnyPopup(), "User32::AnyPopup[2]");

                const auto rCcf1 = User32::InvokeCountClipboardFormats();
                const auto rCcf2 = User32::InvokeCountClipboardFormats();
                ASSERT_TRUE(rCcf1.has_value() && rCcf2.has_value());
                EXPECT_GE(*rCcf1, 0);
                EXPECT_GE(*rCcf2, 0);

                const auto rFg1 = User32::InvokeGetForegroundWindow();
                const auto rFg2 = User32::InvokeGetForegroundWindow();
                ASSERT_TRUE(rFg1.has_value() && rFg2.has_value());
                EXPECT_TRUE(*rFg1 == nullptr || ::IsWindow(*rFg1) != 0);
                EXPECT_TRUE(*rFg2 == nullptr || ::IsWindow(*rFg2) != 0);

                const auto rSh1 = User32::InvokeGetShellWindow();
                const auto rSh2 = User32::InvokeGetShellWindow();
                ASSERT_TRUE(rSh1.has_value() && rSh2.has_value());
                EXPECT_EQ(*rSh1, *rSh2);

                const auto rPr1 = User32::InvokeGetProgmanWindow();
                const auto rPr2 = User32::InvokeGetProgmanWindow();
                ASSERT_TRUE(rPr1.has_value() && rPr2.has_value());
                EXPECT_EQ(*rPr1, *rPr2);

                const auto rTk1 = User32::InvokeGetTaskmanWindow();
                const auto rTk2 = User32::InvokeGetTaskmanWindow();
                ASSERT_TRUE(rTk1.has_value() && rTk2.has_value());
                EXPECT_EQ(*rTk1, *rTk2);

                const auto rId1 = User32::InvokeGetInputDesktop();
                const auto rId2 = User32::InvokeGetInputDesktop();
                ASSERT_TRUE(rId1.has_value() && rId2.has_value());
                EXPECT_EQ(*rId1, *rId2);

                const auto rCur1 = User32::InvokeGetCursor();
                const auto rCur2 = User32::InvokeGetCursor();
                ASSERT_TRUE(rCur1.has_value() && rCur2.has_value());
                EXPECT_EQ(*rCur1, *rCur2);

                const auto rDt1 = User32::InvokeGetDesktopWindow();
                const auto rDt2 = User32::InvokeGetDesktopWindow();
                ASSERT_TRUE(rDt1.has_value() && rDt2.has_value());
                EXPECT_NE(*rDt1, nullptr);
                EXPECT_EQ(*rDt1, *rDt2);

                ExpectBoolFlag(User32::InvokeIsThreadDesktopComposited(), "User32::IsThreadDesktopComposited[1]");
                ExpectBoolFlag(User32::InvokeIsThreadDesktopComposited(), "User32::IsThreadDesktopComposited[2]");

                const auto rTopId1 = User32::InvokeGetCurrentMonitorTopologyId();
                const auto rTopId2 = User32::InvokeGetCurrentMonitorTopologyId();
                ASSERT_TRUE(rTopId1.has_value() && rTopId2.has_value());
                EXPECT_EQ(*rTopId1, *rTopId2);

                const auto rDpi1 = User32::InvokeGetDpiForSystem();
                const auto rDpi2 = User32::InvokeGetDpiForSystem();
                ASSERT_TRUE(rDpi1.has_value() && rDpi2.has_value());
                EXPECT_GE(*rDpi1, 48U);
                EXPECT_LE(*rDpi1, 960U);
                EXPECT_EQ(*rDpi1, *rDpi2);

                const auto rKb1 = User32::InvokeGetKBCodePage();
                const auto rKb2 = User32::InvokeGetKBCodePage();
                ASSERT_TRUE(rKb1.has_value() && rKb2.has_value());
                EXPECT_GT(*rKb1, 0U);
                EXPECT_EQ(*rKb1, *rKb2);

                const auto rDbu1 = User32::InvokeGetDialogBaseUnits();
                const auto rDbu2 = User32::InvokeGetDialogBaseUnits();
                ASSERT_TRUE(rDbu1.has_value() && rDbu2.has_value());
                EXPECT_GT(*rDbu1, 0);
                EXPECT_EQ(*rDbu1, *rDbu2);

                const auto rMcm1 = User32::InvokeGetMenuCheckMarkDimensions();
                const auto rMcm2 = User32::InvokeGetMenuCheckMarkDimensions();
                ASSERT_TRUE(rMcm1.has_value() && rMcm2.has_value());
                EXPECT_GT(*rMcm1, 0);
                EXPECT_EQ(*rMcm1, *rMcm2);

                const auto rCtx1 = User32::InvokeGetThreadDpiAwarenessContext();
                const auto rCtx2 = User32::InvokeGetThreadDpiAwarenessContext();
                ASSERT_TRUE(rCtx1.has_value() && rCtx2.has_value());
                EXPECT_NE(*rCtx1, nullptr);
                EXPECT_EQ(*rCtx1, *rCtx2);

                ExpectBoolFlag(User32::InvokeIsProcessDPIAware(), "User32::IsProcessDPIAware[1]");
                ExpectBoolFlag(User32::InvokeIsProcessDPIAware(), "User32::IsProcessDPIAware[2]");

                ExpectBoolFlag(User32::InvokeSoundSentry(), "User32::SoundSentry[1]");
                ExpectBoolFlag(User32::InvokeSoundSentry(), "User32::SoundSentry[2]");

                ExpectBoolFlag(User32::InvokeIsWinEventHookInstalled(0U), "User32::IsWinEventHookInstalled[0]");
                ExpectBoolFlag(User32::InvokeIsWinEventHookInstalled(1U), "User32::IsWinEventHookInstalled[1]");

                const auto rSc1 = User32::InvokeDoSoundConnect();
                const auto rSc2 = User32::InvokeDoSoundConnect();
                ASSERT_TRUE(rSc1.has_value() && rSc2.has_value());
                EXPECT_EQ(*rSc1, *rSc2);
                EXPECT_EQ(*rSc1, firstConnect);

                const auto rSd1 = User32::InvokeDoSoundDisconnect();
                const auto rSd2 = User32::InvokeDoSoundDisconnect();
                ASSERT_TRUE(rSd1.has_value() && rSd2.has_value());
                EXPECT_EQ(*rSd1, *rSd2);
                EXPECT_EQ(*rSd1, firstDisconnect);

                // FindWindowExA/W & GetTopWindow (live RAII message window + nonexistent negative)
                const auto rFwA1 = User32::InvokeFindWindowExA(HWND_MESSAGE, nullptr, nullptr, "__cbnt_nonexistent_win_a__");
                ASSERT_TRUE(rFwA1.has_value());
                EXPECT_EQ(*rFwA1, nullptr);
                const auto rFwA2 = User32::InvokeFindWindowExA(nullptr, nullptr, "__cbnt_no_such_cls_a__", nullptr);
                ASSERT_TRUE(rFwA2.has_value());
                EXPECT_EQ(*rFwA2, nullptr);

                const auto rFwW1 = User32::InvokeFindWindowExW(HWND_MESSAGE, nullptr, nullptr, L"__cbnt_nonexistent_win_w__");
                ASSERT_TRUE(rFwW1.has_value());
                EXPECT_EQ(*rFwW1, nullptr);
                const auto rFwW2 = User32::InvokeFindWindowExW(nullptr, nullptr, L"__cbnt_no_such_cls_w__", nullptr);
                ASSERT_TRUE(rFwW2.has_value());
                EXPECT_EQ(*rFwW2, nullptr);

                const auto rTop1 = User32::InvokeGetTopWindow(msgWnd.Get());
                ASSERT_TRUE(rTop1.has_value());
                EXPECT_EQ(*rTop1, nullptr);
                const auto rTop2 = User32::InvokeGetTopWindow(BogusHwnd());
                ASSERT_TRUE(rTop2.has_value());
                EXPECT_EQ(*rTop2, nullptr);
            }
        }

        // C. ShlwApi & Shell32 Server 2025 vs Win11 Portable Queries (IE ESC, ColorRes, Shell Options)
        // Snapshot kernel handles before Shell32/AdvApi32/Crypt32 lazy RPC/cache subsystem init;
        // GDI & USER leak guards remain strictly == 0 across the entire test.
        EXPECT_LE(handleGuard.DeltaHandles(), 4);
        EXPECT_LE(handleGuard.DeltaGdi(), 0);
        EXPECT_LE(handleGuard.DeltaUser(), 0);
        {
            const auto rEsc1 = ShlwApi::InvokeIsInternetESCEnabled();
            const auto rEsc2 = ShlwApi::InvokeIsInternetESCEnabled();
            ASSERT_TRUE(rEsc1.has_value() && rEsc2.has_value());
            EXPECT_TRUE(*rEsc1 == 0 || *rEsc1 == 1);
            EXPECT_EQ(*rEsc1, *rEsc2);
            EXPECT_EQ(*rEsc1, firstEsc);

            const auto r562a = ShlwApi::InvokeOrdinal_562();
            const auto r562b = ShlwApi::InvokeOrdinal_562();
            ASSERT_TRUE(r562a.has_value() && r562b.has_value());
            EXPECT_TRUE(*r562a == 0U || *r562a == 1U);
            EXPECT_EQ(*r562a, *r562b);

            const auto r193a = ShlwApi::InvokeOrdinal_193();
            const auto r193b = ShlwApi::InvokeOrdinal_193();
            ASSERT_TRUE(r193a.has_value() && r193b.has_value());
            EXPECT_GE(*r193a, 1U);
            EXPECT_LE(*r193a, 64U);
            EXPECT_EQ(*r193a, *r193b);

            const auto r376a = ShlwApi::InvokeOrdinal_376();
            const auto r376b = ShlwApi::InvokeOrdinal_376();
            ASSERT_TRUE(r376a.has_value() && r376b.has_value());
            EXPECT_NE(*r376a, 0U);
            EXPECT_EQ(*r376a, *r376b);

            const auto r542a = ShlwApi::InvokeOrdinal_542();
            const auto r542b = ShlwApi::InvokeOrdinal_542();
            ASSERT_TRUE(r542a.has_value() && r542b.has_value());
            EXPECT_GE(*r542a, 5U);
            EXPECT_EQ(*r542a, *r542b);

            // SHDefExtractIconA/W: real user32.dll icon extraction + nonexistent path negative
            const std::wstring u32PathW = System32FilePathW(L"user32.dll");
            std::string u32PathA;
            u32PathA.reserve(u32PathW.size());
            for (const wchar_t wc : u32PathW)
            {
                u32PathA.push_back(static_cast<char>(wc & 0x7FU));
            }
            ScopedIconHandle defIconA;
            const auto rDefA1 = Shell32::InvokeSHDefExtractIconA(u32PathA.c_str(), 0, 0U, defIconA.Put(), nullptr, 32U);
            ASSERT_TRUE(rDefA1.has_value());
            EXPECT_TRUE(*rDefA1 == 0 || *rDefA1 == 1 || *rDefA1 < 0);
            defIconA.Reset();
            const auto rDefA2 = Shell32::InvokeSHDefExtractIconA("Z:\\__cbnt_missing_icon__.dll", 0, 0U, defIconA.Put(), nullptr, 32U);
            ASSERT_TRUE(rDefA2.has_value());
            EXPECT_TRUE(*rDefA2 == 1 || *rDefA2 < 0);
            defIconA.Reset();

            ScopedIconHandle defIconW;
            const auto rDefW1 = Shell32::InvokeSHDefExtractIconW(u32PathW.c_str(), 0, 0U, defIconW.Put(), nullptr, 32U);
            ASSERT_TRUE(rDefW1.has_value());
            EXPECT_TRUE(*rDefW1 == 0 || *rDefW1 == 1 || *rDefW1 < 0);
            defIconW.Reset();
            const auto rDefW2 = Shell32::InvokeSHDefExtractIconW(L"Z:\\__cbnt_missing_icon__.dll", 0, 0U, defIconW.Put(), nullptr, 32U);
            ASSERT_TRUE(rDefW2.has_value());
            EXPECT_TRUE(*rDefW2 == 1 || *rDefW2 < 0);
            defIconW.Reset();
        }

        // D. AdvApi32 / SecHost / ComBase / Crypt32 / Gdi32Full / DbgHelp Callback-Safe & Portable RAII
        {
            // SetTraceCallback with real __stdcall callback + RemoveTraceCallback cleanup + null negative
            static constexpr GUID kTestTraceGuid{
                0x6D4F8A11U, 0x3C22U, 0x4E91U, { 0x9AU, 0x10U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U }
            };
            void* const cbPtr = std::bit_cast<void*>(&DummyEtwEventCallback);
            ExpectValEq(AdvApi32::InvokeSetTraceCallback(&kTestTraceGuid, cbPtr), 0U, "AdvApi32::SetTraceCallback[valid]");
            ::CbNt::Testing::ExpectValEq(AdvApi32::InvokeRemoveTraceCallback(&kTestTraceGuid), 0U, "RemoveTraceCallback");
            ExpectValEq(AdvApi32::InvokeSetTraceCallback(&kTestTraceGuid, nullptr), static_cast<std::uint32_t>(ERROR_INVALID_PARAMETER), "AdvApi32::SetTraceCallback[null_cb]");

            ExpectValEq(SecHost::InvokeSetTraceCallback(&kTestTraceGuid, cbPtr), 0U, "SecHost::SetTraceCallback[valid]");
            ::CbNt::Testing::ExpectValEq(SecHost::InvokeRemoveTraceCallback(&kTestTraceGuid), 0U, "RemoveTraceCallback");
            ExpectValEq(SecHost::InvokeSetTraceCallback(&kTestTraceGuid, nullptr), static_cast<std::uint32_t>(ERROR_INVALID_PARAMETER), "SecHost::SetTraceCallback[null_cb]");

            ExpectBoolFlag(AdvApi32::InvokeCredProfileLoaded(), "AdvApi32::CredProfileLoaded[1]");
            ExpectBoolFlag(AdvApi32::InvokeCredProfileLoaded(), "AdvApi32::CredProfileLoaded[2]");
            ExpectBoolFlag(AdvApi32::InvokeCredProfileUnloaded(), "AdvApi32::CredProfileUnloaded[1]");
            ExpectBoolFlag(AdvApi32::InvokeCredProfileUnloaded(), "AdvApi32::CredProfileUnloaded[2]");
            ExpectBoolFlag(SecHost::InvokeCredProfileLoaded(), "SecHost::CredProfileLoaded[1]");
            ExpectBoolFlag(SecHost::InvokeCredProfileLoaded(), "SecHost::CredProfileLoaded[2]");
            ExpectBoolFlag(SecHost::InvokeCredProfileUnloaded(), "SecHost::CredProfileUnloaded[1]");
            ExpectBoolFlag(SecHost::InvokeCredProfileUnloaded(), "SecHost::CredProfileUnloaded[2]");

            // ComBase apartment/process init queries (idempotent; value depends on prior COM state)
            ExpectBoolFlag(ComBase::InvokeInternalIsApartmentInitialized(), "ComBase::InternalIsApartmentInitialized[1]");
            ExpectBoolFlag(ComBase::InvokeInternalIsApartmentInitialized(), "ComBase::InternalIsApartmentInitialized[2]");
            ExpectBoolFlag(ComBase::InvokeInternalIsProcessInitialized(), "ComBase::InternalIsProcessInitialized[1]");
            ExpectBoolFlag(ComBase::InvokeInternalIsProcessInitialized(), "ComBase::InternalIsProcessInitialized[2]");

            // Crypt32 CertEnum* with real __stdcall callbacks (zero data-pointer callbacks!)
            constexpr std::uint32_t kCertSystemStoreCurrentUser = 0x00010000U;
            std::uint32_t locCount = 0U;
            ExpectBoolFlag(
                Crypt32::InvokeCertEnumSystemStoreLocation(
                    0U, &locCount, std::bit_cast<void*>(&DummyCertEnumSystemStoreLocationCb)),
                "Crypt32::CertEnumSystemStoreLocation[valid_cb]");
            EXPECT_GE(locCount, 1U);
            ExpectBoolFalse(
                Crypt32::InvokeCertEnumSystemStoreLocation(0xFFFFFFFFU, nullptr, nullptr),
                "Crypt32::CertEnumSystemStoreLocation[invalid_flags]");

            std::uint32_t storeCount = 0U;
            ExpectBoolFlag(
                Crypt32::InvokeCertEnumSystemStore(
                    kCertSystemStoreCurrentUser, nullptr, &storeCount,
                    std::bit_cast<void*>(&DummyCertEnumSystemStoreCb)),
                "Crypt32::CertEnumSystemStore[valid_cb]");
            EXPECT_GE(storeCount, 1U);
            ExpectBoolFalse(
                Crypt32::InvokeCertEnumSystemStore(0U, nullptr, nullptr, nullptr),
                "Crypt32::CertEnumSystemStore[zero_flags]");

            std::uint32_t physCount = 0U;
            ExpectBoolFlag(
                Crypt32::InvokeCertEnumPhysicalStore(
                    L"MY", kCertSystemStoreCurrentUser, &physCount,
                    std::bit_cast<void*>(&DummyCertEnumPhysicalStoreCb)),
                "Crypt32::CertEnumPhysicalStore[valid_cb]");
            EXPECT_GE(physCount, 1U);
            ExpectBoolFalse(
                Crypt32::InvokeCertEnumPhysicalStore(nullptr, 0U, nullptr, nullptr),
                "Crypt32::CertEnumPhysicalStore[null_store]");

            // Gdi32Full portable zero-arg queries
            auto checkGdiBoolPair = [](auto fn, const char* label) {
                const auto r1 = fn();
                const auto r2 = fn();
                ASSERT_TRUE(r1.has_value() && r2.has_value()) << label;
                EXPECT_LE(*r1, 1U) << label;
                EXPECT_EQ(*r1, *r2) << label;
            };
            checkGdiBoolPair([] { return Gdi32Full::InvokeAnyLinkedFonts(); }, "Gdi32Full::AnyLinkedFonts");
            checkGdiBoolPair([] { return Gdi32Full::InvokeNtGdiAnyLinkedFonts(); }, "Gdi32Full::NtGdiAnyLinkedFonts");
            checkGdiBoolPair([] { return Gdi32Full::InvokeDwmCreatedBitmapRemotingOutput(); }, "Gdi32Full::DwmCreatedBitmapRemotingOutput");
            checkGdiBoolPair([] { return Gdi32Full::InvokeNtGdiDwmCreatedBitmapRemotingOutput(); }, "Gdi32Full::NtGdiDwmCreatedBitmapRemotingOutput");
            checkGdiBoolPair([] { return Gdi32Full::InvokeGdiSupportsFontChangeEvent(); }, "Gdi32Full::GdiSupportsFontChangeEvent");
            checkGdiBoolPair([] { return Gdi32Full::InvokeGdiWaitForTextReady(); }, "Gdi32Full::GdiWaitForTextReady");

            const auto rT1a = Gdi32Full::InvokeGdiLoadType1Fonts();
            const auto rT1b = Gdi32Full::InvokeGdiLoadType1Fonts();
            ASSERT_TRUE(rT1a.has_value() && rT1b.has_value());
            EXPECT_EQ(*rT1a, *rT1b);
            EXPECT_EQ(*rT1a, firstFontStatus);

            const auto rAif1 = Gdi32Full::InvokeGdiAddInitialFonts();
            const auto rAif2 = Gdi32Full::InvokeGdiAddInitialFonts();
            ASSERT_TRUE(rAif1.has_value() && rAif2.has_value());
            EXPECT_EQ(*rAif1, *rAif2);

            const auto rGqt1 = Gdi32Full::InvokeGdiQueryTable();
            const auto rGqt2 = Gdi32Full::InvokeGdiQueryTable();
            ASSERT_TRUE(rGqt1.has_value() && rGqt2.has_value());
            EXPECT_EQ(*rGqt1, *rGqt2);

            // DbgHelp::SymGetOptions & GetSymLoadError (idempotent under --gtest_shuffle)
            const auto rSymOpt1 = DbgHelp::InvokeSymGetOptions();
            const auto rSymOpt2 = DbgHelp::InvokeSymGetOptions();
            ASSERT_TRUE(rSymOpt1.has_value() && rSymOpt2.has_value());
            EXPECT_EQ(*rSymOpt1, *rSymOpt2);

            const auto rSymErr1 = DbgHelp::InvokeGetSymLoadError();
            const auto rSymErr2 = DbgHelp::InvokeGetSymLoadError();
            ASSERT_TRUE(rSymErr1.has_value() && rSymErr2.has_value());
            EXPECT_EQ(*rSymErr1, *rSymErr2);
        }

        // E. Session-1 Portable User32 / Gdi32Full / AdvApi32 / SecHost / WinHttp / ShlwApi / Ole32 RAII
        {
            Fix::ScopedMessageWindow msgWndE(L"CbNtCiPortE");
            ASSERT_TRUE(msgWndE.Valid());
            Fix::ScopedMemoryDc memDcE;
            ASSERT_TRUE(memDcE.Valid());

            static constexpr GUID kIidUnknownE{
                0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U }
            };
            static constexpr GUID kBogusGuidE{
                0x51A2B3C4U, 0xD5E6U, 0x4789U, { 0x8AU, 0xBCU, 0xDEU, 0xF0U, 0x11U, 0x22U, 0x33U, 0x44U }
            };

            // User32 portable queries & MDI-safe DefFrameProcA/W (never pass non-MDI HWND as hWndMDIClient!)
            {
                const auto rCb1 = User32::InvokeGetCaretBlinkTime();
                const auto rCb2 = User32::InvokeGetCaretBlinkTime();
                ASSERT_TRUE(rCb1.has_value() && rCb2.has_value());
                EXPECT_GT(*rCb1, 0U);
                EXPECT_EQ(*rCb1, *rCb2);

                const auto rDc1 = User32::InvokeGetDoubleClickTime();
                const auto rDc2 = User32::InvokeGetDoubleClickTime();
                ASSERT_TRUE(rDc1.has_value() && rDc2.has_value());
                EXPECT_GT(*rDc1, 0U);
                EXPECT_EQ(*rDc1, *rDc2);

                const auto rDpiP1 = User32::InvokeGetDpiAwarenessContextForProcess(nullptr);
                ASSERT_TRUE(rDpiP1.has_value());
                EXPECT_NE(*rDpiP1, nullptr);
                const auto rDpiP2 = User32::InvokeGetDpiAwarenessContextForProcess(BogusKernelHandle());
                ASSERT_TRUE(rDpiP2.has_value());
                EXPECT_EQ(*rDpiP2, nullptr);

                const auto rCas1 = User32::InvokeCascadeChildWindows(msgWndE.Get(), 0);
                const auto rCas2 = User32::InvokeCascadeChildWindows(BogusHwnd(), 0);
                ASSERT_TRUE(rCas1.has_value() && rCas2.has_value());
                EXPECT_EQ(*rCas1, 0U);
                EXPECT_EQ(*rCas2, 0U);

                const auto rCw1 = User32::InvokeCascadeWindows(msgWndE.Get(), 0U, nullptr, 0U, nullptr);
                const auto rCw2 = User32::InvokeCascadeWindows(BogusHwnd(), 0U, nullptr, 0U, nullptr);
                ASSERT_TRUE(rCw1.has_value() && rCw2.has_value());
                EXPECT_EQ(*rCw1, 0U);
                EXPECT_EQ(*rCw2, 0U);

                const auto rAks1 = User32::InvokeGetAsyncKeyState(0);
                const auto rAks2 = User32::InvokeGetAsyncKeyState(-1);
                ASSERT_TRUE(rAks1.has_value() && rAks2.has_value());
                EXPECT_GE(static_cast<std::int32_t>(*rAks1), -32768);
                EXPECT_LE(static_cast<std::int32_t>(*rAks1), 32767);
                EXPECT_EQ(*rAks2, 0);

                POINT pt1{};
                ExpectBoolFlag(User32::InvokeGetCursorPos(&pt1), "User32::GetCursorPos[valid]");
                ExpectBoolFalse(User32::InvokeGetCursorPos(nullptr), "User32::GetCursorPos[null]");
                POINT pt2{};
                ExpectBoolFlag(User32::InvokeGetPhysicalCursorPos(&pt2), "User32::GetPhysicalCursorPos[valid]");
                ExpectBoolFalse(User32::InvokeGetPhysicalCursorPos(nullptr), "User32::GetPhysicalCursorPos[null]");

                std::uint32_t numPaths = 0U;
                std::uint32_t numModes = 0U;
                const auto rDisp1 = User32::InvokeGetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &numPaths, &numModes);
                ASSERT_TRUE(rDisp1.has_value());
                EXPECT_TRUE(*rDisp1 == 0 || *rDisp1 == ERROR_INVALID_PARAMETER || *rDisp1 == ERROR_NOT_SUPPORTED || *rDisp1 == ERROR_GEN_FAILURE || *rDisp1 == ERROR_ACCESS_DENIED);
                ExpectValEq(
                    User32::InvokeGetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, nullptr, nullptr),
                    static_cast<std::int32_t>(ERROR_INVALID_PARAMETER),
                    "User32::GetDisplayConfigBufferSizes[null_outs]");

                const auto rKbl1 = User32::InvokeGetKeyboardLayoutList(0, nullptr);
                ASSERT_TRUE(rKbl1.has_value());
                EXPECT_GE(*rKbl1, 0);
                std::array<HKL, 16U> hklBuf{};
                const auto rKbl2 = User32::InvokeGetKeyboardLayoutList(static_cast<std::int32_t>(hklBuf.size()), hklBuf.data());
                ASSERT_TRUE(rKbl2.has_value());
                EXPECT_GE(*rKbl2, 0);
                EXPECT_LE(*rKbl2, static_cast<std::int32_t>(hklBuf.size()));
                if (*rKbl1 > 0)
                {
                    EXPECT_GE(*rKbl2, 1);
                    EXPECT_NE(hklBuf[0], nullptr);
                }

                const auto rSet1 = User32::InvokeIsSETEnabled();
                const auto rSet2 = User32::InvokeIsSETEnabled();
                ASSERT_TRUE(rSet1.has_value() && rSet2.has_value());
                EXPECT_TRUE(*rSet1 == 0 || *rSet1 == 1);
                EXPECT_EQ(*rSet1, *rSet2);

                const auto rWow1 = User32::InvokeIsWow64Message();
                const auto rWow2 = User32::InvokeIsWow64Message();
                ASSERT_TRUE(rWow1.has_value() && rWow2.has_value());
                EXPECT_TRUE(*rWow1 == 0 || *rWow1 == 1);
                EXPECT_EQ(*rWow1, *rWow2);

                ExpectValEq(User32::InvokeDefFrameProcA(msgWndE.Get(), nullptr, WM_NULL, 0U, 0), 0, "User32::DefFrameProcA[null_mdi]");
                ExpectValEq(User32::InvokeDefFrameProcA(BogusHwnd(), nullptr, WM_NULL, 0U, 0), 0, "User32::DefFrameProcA[bogus]");
                ExpectValEq(User32::InvokeDefFrameProcW(msgWndE.Get(), nullptr, WM_NULL, 0U, 0), 0, "User32::DefFrameProcW[null_mdi]");
                ExpectValEq(User32::InvokeDefFrameProcW(BogusHwnd(), nullptr, WM_NULL, 0U, 0), 0, "User32::DefFrameProcW[bogus]");
            }

            // Gdi32Full: NtGdiGetCurrentDpiInfo, Ordinal_1005 (DwmQueryCompositionId), GetProcessSessionFonts
            {
                std::array<std::uint8_t, 256U> dpiBuf{};
                const auto rDpiInfo1 = Gdi32Full::InvokeNtGdiGetCurrentDpiInfo(1U, dpiBuf.data());
                ASSERT_TRUE(rDpiInfo1.has_value());
                const std::uint32_t dpiSt1 = static_cast<std::uint32_t>(*rDpiInfo1);
                EXPECT_TRUE(dpiSt1 == 0U || (dpiSt1 & 0x80000000U) != 0U);
                const auto rDpiInfo2 = Gdi32Full::InvokeNtGdiGetCurrentDpiInfo(0U, nullptr);
                ASSERT_TRUE(rDpiInfo2.has_value());
                EXPECT_NE(static_cast<std::uint32_t>(*rDpiInfo2), 0U);

                const auto r1005a = Gdi32Full::InvokeOrdinal_1005();
                const auto r1005b = Gdi32Full::InvokeOrdinal_1005();
                ASSERT_TRUE(r1005a.has_value() && r1005b.has_value());
                const std::uint64_t idA = static_cast<std::uint64_t>(*r1005a);
                const std::uint64_t idB = static_cast<std::uint64_t>(*r1005b);
                EXPECT_EQ(idA >> 32U, 0ULL);
                EXPECT_EQ(idB >> 32U, 0ULL);
                EXPECT_GE(idB, idA);

                std::uint32_t fontCount = 0U;
                std::uint32_t reqBytes = 0U;
                ExpectBoolFlag(
                    Gdi32Full::InvokeGetProcessSessionFonts(::GetCurrentProcess(), 0U, &fontCount, nullptr, &reqBytes),
                    "Gdi32Full::GetProcessSessionFonts[size_query]");
                ExpectBoolFlag(
                    Gdi32Full::InvokeGetProcessSessionFonts(BogusKernelHandle(), 0U, &fontCount, nullptr, &reqBytes),
                    "Gdi32Full::GetProcessSessionFonts[bogus_proc]");
            }

            // AdvApi32 & SecHost CredGetSessionTypes + WinHttpSaveProxyCredentials
            {
                std::array<std::uint32_t, 8U> maxPersist{};
                ExpectBoolFlag(
                    AdvApi32::InvokeCredGetSessionTypes(static_cast<std::uint32_t>(maxPersist.size()), maxPersist.data()),
                    "AdvApi32::CredGetSessionTypes[valid]");
                ExpectBoolFalse(
                    AdvApi32::InvokeCredGetSessionTypes(0U, nullptr),
                    "AdvApi32::CredGetSessionTypes[null]");

                HW_PROFILE_INFOA hwProfA{};
                ExpectBoolTrue(AdvApi32::InvokeGetCurrentHwProfileA(&hwProfA), "AdvApi32::GetCurrentHwProfileA[valid]");
                EXPECT_NE(hwProfA.szHwProfileGuid[0], '\0');
                ExpectBoolFalse(AdvApi32::InvokeGetCurrentHwProfileA(nullptr), "AdvApi32::GetCurrentHwProfileA[null]");

                HW_PROFILE_INFOW hwProfW{};
                ExpectBoolTrue(AdvApi32::InvokeGetCurrentHwProfileW(&hwProfW), "AdvApi32::GetCurrentHwProfileW[valid]");
                EXPECT_NE(hwProfW.szHwProfileGuid[0], L'\0');
                ExpectBoolFalse(AdvApi32::InvokeGetCurrentHwProfileW(nullptr), "AdvApi32::GetCurrentHwProfileW[null]");

                ExpectBoolFlag(
                    SecHost::InvokeCredGetSessionTypes(static_cast<std::uint32_t>(maxPersist.size()), maxPersist.data()),
                    "SecHost::CredGetSessionTypes[valid]");
                ExpectBoolFalse(
                    SecHost::InvokeCredGetSessionTypes(0U, nullptr),
                    "SecHost::CredGetSessionTypes[null]");

                std::array<wchar_t, 32U> emptyW{};
                std::array<std::uint8_t, 32U> emptyPw{};
                const auto rWh1 = WinHttp::InvokeWinHttpSaveProxyCredentials(0U, nullptr, nullptr, nullptr);
                ASSERT_TRUE(rWh1.has_value());
                EXPECT_NE(*rWh1, 0U);
                const auto rWh2 = WinHttp::InvokeWinHttpSaveProxyCredentials(1U, emptyW.data(), emptyW.data(), emptyPw.data());
                ASSERT_TRUE(rWh2.has_value());
                EXPECT_NE(*rWh2, 0U);
            }

            // ShlwApi callback-safe & valid-pointer RAII (closing Win32 CI SEH in ShlwApi_Part1.Group_07)
            {
                const HMODULE selfMod = ::GetModuleHandleW(nullptr);
                const auto r55a = ShlwApi::InvokeOrdinal_55(
                    0U, L"__cbnt_no_such_cls__", L"", 0U, 0, 0, 0, 0, msgWndE.Get(), nullptr, selfMod, nullptr);
                ASSERT_TRUE(r55a.has_value());
                EXPECT_EQ(*r55a, nullptr);
                const auto r55b = ShlwApi::InvokeOrdinal_55(
                    0U, nullptr, nullptr, 0U, 0, 0, 0, 0, BogusHwnd(), nullptr, nullptr, nullptr);
                ASSERT_TRUE(r55b.has_value());
                EXPECT_EQ(*r55b, nullptr);

                // Ordinal_58 (DialogBoxIndirectParamW): valid hidden DLGTEMPLATE + immediate EndDialog callback (NEVER pass nullptr template!)
                struct alignas(4) MinimalDlgTemplate
                {
                    DLGTEMPLATE hdr{};
                    WORD menu{ 0U };
                    WORD cls{ 0U };
                    WORD title{ 0U };
                };
                MinimalDlgTemplate emptyDlg{};
                emptyDlg.hdr.style = DS_MODALFRAME; // Intentionally NOT WS_VISIBLE
                const auto r58a = ShlwApi::InvokeOrdinal_58(
                    selfMod, &emptyDlg, msgWndE.Get(), std::bit_cast<void*>(&DummyImmediateEndDlgProc), 0);
                const auto r58b = ShlwApi::InvokeOrdinal_58(
                    nullptr, &emptyDlg, BogusHwnd(), std::bit_cast<void*>(&DummyImmediateEndDlgProc), 0);
                ASSERT_TRUE(r58a.has_value() && r58b.has_value());
                EXPECT_TRUE(*r58a == 42 || *r58a == -1 || *r58a == 0);
                EXPECT_LE(*r58b, 0);

                const auto r59a = ShlwApi::InvokeOrdinal_59(selfMod, L"__CBNT_NO_SUCH_DLG__", msgWndE.Get(), nullptr, 0);
                const auto r59b = ShlwApi::InvokeOrdinal_59(nullptr, nullptr, BogusHwnd(), nullptr, 0);
                ASSERT_TRUE(r59a.has_value() && r59b.has_value());
                EXPECT_LE(*r59a, 0);
                EXPECT_LE(*r59b, 0);

                // Real __stdcall FONTENUMPROCW & ENUMRESNAMEPROCW callbacks (NEVER nullptr with live HDC/HMODULE!)
                std::uint32_t fontHits = 0U;
                const auto r62a = ShlwApi::InvokeOrdinal_62(
                    memDcE.Dc(), nullptr, std::bit_cast<void*>(&DummyEnumFontFamProcW),
                    static_cast<std::intptr_t>(std::bit_cast<std::uintptr_t>(&fontHits)));
                ASSERT_TRUE(r62a.has_value());
                EXPECT_TRUE(*r62a == 0 || *r62a == 1);
                const auto r62b = ShlwApi::InvokeOrdinal_62(
                    std::bit_cast<HDC>(BogusKernelHandle()), L"Segoe UI",
                    std::bit_cast<void*>(&DummyEnumFontFamProcW), 0);
                ASSERT_TRUE(r62b.has_value());
                EXPECT_TRUE(*r62b == 0 || *r62b == 1);

                LOGFONTW lfE{};
                lfE.lfCharSet = DEFAULT_CHARSET;
                const auto r63a = ShlwApi::InvokeOrdinal_63(
                    memDcE.Dc(), &lfE, std::bit_cast<void*>(&DummyEnumFontFamProcW),
                    static_cast<std::intptr_t>(std::bit_cast<std::uintptr_t>(&fontHits)), 0U);
                ASSERT_TRUE(r63a.has_value());
                EXPECT_TRUE(*r63a == 0 || *r63a == 1);
                const auto r63b = ShlwApi::InvokeOrdinal_63(
                    std::bit_cast<HDC>(BogusKernelHandle()), &lfE,
                    std::bit_cast<void*>(&DummyEnumFontFamProcW), 0, 0U);
                ASSERT_TRUE(r63b.has_value());
                EXPECT_TRUE(*r63b == 0 || *r63b == 1);

                std::uint32_t resHits = 0U;
                ExpectBoolFalse(
                    ShlwApi::InvokeOrdinal_64(
                        selfMod, L"__CBNT_NO_SUCH_RES__", std::bit_cast<void*>(&DummyEnumResNameProcW),
                        static_cast<std::intptr_t>(std::bit_cast<std::uintptr_t>(&resHits))),
                    "ShlwApi::Ordinal_64[missing_type]");
                ExpectBoolFalse(
                    ShlwApi::InvokeOrdinal_64(
                        std::bit_cast<HMODULE>(BogusKernelHandle()), L"__CBNT_NO_SUCH_RES__",
                        std::bit_cast<void*>(&DummyEnumResNameProcW), 0),
                    "ShlwApi::Ordinal_64[bogus_mod]");

                ExpectValEq(ShlwApi::InvokeOrdinal_548(nullptr, nullptr), 0U, "ShlwApi::Ordinal_548[null]");
                ExpectValEq(ShlwApi::InvokeOrdinal_548(std::bit_cast<HICON>(BogusKernelHandle()), nullptr), 0U, "ShlwApi::Ordinal_548[bogus]");

                GUID clsidZero{};
                void* acOut = nullptr;
                ExpectHrErr(ShlwApi::InvokeOrdinal_549(&clsidZero, nullptr, 1U, std::bit_cast<void*>(&kIidUnknownE), &acOut), "ShlwApi::Ordinal_549[clsctx1]");
                ReleaseComPtr(acOut);
                acOut = nullptr;
                ExpectHrErr(ShlwApi::InvokeOrdinal_549(&clsidZero, nullptr, 0U, std::bit_cast<void*>(&kIidUnknownE), &acOut), "ShlwApi::Ordinal_549[clsctx0]");
                ReleaseComPtr(acOut);

                alignas(8) std::array<std::uint8_t, 128U> dibBuf{};
                alignas(8) std::array<std::uint8_t, 128U> dibOutBuf{};
                HBITMAP thumbBmp = nullptr;
                SIZE thumbSz{ 16, 16 };
                std::int32_t st580 = 0;
                const auto r580a = ShlwApi::InvokeOrdinal_580(dibBuf.data(), dibBuf.data(), &thumbBmp, &st580, 0U, nullptr, 0U, 0);
                ASSERT_TRUE(r580a.has_value());
                EXPECT_EQ(*r580a, 0U);
                if (thumbBmp != nullptr) { static_cast<void>(::DeleteObject(thumbBmp)); }
                const auto r580b = ShlwApi::InvokeOrdinal_580(dibBuf.data(), dibBuf.data(), &thumbSz, &st580, 32U, nullptr, 0U, 1);
                ASSERT_TRUE(r580b.has_value());
                EXPECT_EQ(*r580b, 0U);

                std::int32_t st583 = 0;
                const auto r583a = ShlwApi::InvokeOrdinal_583(&st583, 0U, nullptr, dibBuf.data(), dibOutBuf.data(), dibBuf.data(), dibOutBuf.data());
                const auto r583b = ShlwApi::InvokeOrdinal_583(&st583, 1U, nullptr, dibBuf.data(), dibOutBuf.data(), dibBuf.data(), dibOutBuf.data());
                ASSERT_TRUE(r583a.has_value() && r583b.has_value());
                EXPECT_EQ(*r583a, 0U);
                EXPECT_EQ(*r583b, 0U);

                void* pbUnkOut = nullptr;
                ExpectHrErr(ShlwApi::InvokeOrdinal_636(nullptr, L"Prop", &kIidUnknownE, &pbUnkOut), "ShlwApi::Ordinal_636[null_bag]");
                ExpectHrErr(ShlwApi::InvokeOrdinal_636(nullptr, nullptr, &kIidUnknownE, nullptr), "ShlwApi::Ordinal_636[null_all]");

                // Additional ShlwApi Group_07 portable RAII (eliminating Win32 CI SEH & LocalAlloc leak!)
                {
                    // Ordinal_60 (DispatchMessageW): safe WM_NULL on nullptr HWND + BogusHwnd
                    MSG msgNull{};
                    msgNull.hwnd = nullptr;
                    msgNull.message = WM_NULL;
                    ExpectValEq(ShlwApi::InvokeOrdinal_60(&msgNull), 0, "ShlwApi::Ordinal_60[null_hwnd]");
                    MSG msgBogus{};
                    msgBogus.hwnd = BogusHwnd();
                    msgBogus.message = WM_NULL;
                    ExpectValEq(ShlwApi::InvokeOrdinal_60(&msgBogus), 0, "ShlwApi::Ordinal_60[bogus_hwnd]");

                    // Ordinal_61 (DrawTextW): real DT_CALCRECT on memory DC + null text negative
                    RECT dtRc{ 0, 0, 200, 50 };
                    const auto r61a = ShlwApi::InvokeOrdinal_61(memDcE.Dc(), L"CBNT", 4, &dtRc, DT_CALCRECT);
                    ASSERT_TRUE(r61a.has_value());
                    EXPECT_GE(*r61a, 0);
                    ExpectValEq(ShlwApi::InvokeOrdinal_61(memDcE.Dc(), nullptr, 0, &dtRc, 0U), 0, "ShlwApi::Ordinal_61[null_text]");

                    // Ordinal_67 (FindWindowW): nonexistent class/title
                    ExpectPtrNull(ShlwApi::InvokeOrdinal_67(L"__cbnt_no_such_cls_67__", nullptr), "ShlwApi::Ordinal_67[no_cls]");
                    ExpectPtrNull(ShlwApi::InvokeOrdinal_67(nullptr, L"__cbnt_no_such_title_67__"), "ShlwApi::Ordinal_67[no_title]");

                    // Ordinal_68 (FormatMessageW): FORMAT_MESSAGE_FROM_STRING + invalid flags negative
                    std::array<wchar_t, 64U> fmtBuf68{};
                    const auto r68a = ShlwApi::InvokeOrdinal_68(
                        FORMAT_MESSAGE_FROM_STRING | FORMAT_MESSAGE_IGNORE_INSERTS,
                        L"CBNT_FMT_OK", 0U, 0U, fmtBuf68.data(), static_cast<std::uint32_t>(fmtBuf68.size()), nullptr);
                    ASSERT_TRUE(r68a.has_value());
                    EXPECT_EQ(*r68a, 11U);
                    EXPECT_EQ(std::wstring_view(fmtBuf68.data(), *r68a), L"CBNT_FMT_OK");
                    ExpectValEq(ShlwApi::InvokeOrdinal_68(0U, nullptr, 0U, 0U, fmtBuf68.data(), 0U, nullptr), 0U, "ShlwApi::Ordinal_68[zero_flags]");

                    // Ordinal_69 (GetClassInfoW), Ordinal_70 (GetClassLongW), Ordinal_71 (GetClassNameW)
                    WNDCLASSW wc69{};
                    ExpectBoolFalse(ShlwApi::InvokeOrdinal_69(selfMod, L"__cbnt_no_such_cls_69__", &wc69), "ShlwApi::Ordinal_69[missing]");
                    ExpectBoolFalse(ShlwApi::InvokeOrdinal_69(nullptr, nullptr, &wc69), "ShlwApi::Ordinal_69[null]");

                    const auto r70a = ShlwApi::InvokeOrdinal_70(msgWndE.Get(), GCL_STYLE);
                    ASSERT_TRUE(r70a.has_value());
                    EXPECT_EQ(*r70a, ::GetClassLongW(msgWndE.Get(), GCL_STYLE));
                    ExpectValEq(ShlwApi::InvokeOrdinal_70(BogusHwnd(), GCL_STYLE), 0U, "ShlwApi::Ordinal_70[bogus]");

                    std::array<wchar_t, 64U> clsName71{};
                    const auto r71a = ShlwApi::InvokeOrdinal_71(msgWndE.Get(), clsName71.data(), static_cast<std::int32_t>(clsName71.size()));
                    ASSERT_TRUE(r71a.has_value());
                    EXPECT_GT(*r71a, 0);
                    ExpectValEq(ShlwApi::InvokeOrdinal_71(BogusHwnd(), clsName71.data(), static_cast<std::int32_t>(clsName71.size())), 0, "ShlwApi::Ordinal_71[bogus]");

                    // Ordinal_572 (SHExpandEnvironmentStringsAlloc): real %SystemRoot% expansion + RAII LocalFree!
                    wchar_t envSrc1[] = L"%SystemRoot%";
                    wchar_t* envDst1 = nullptr;
                    ExpectHrOk(ShlwApi::InvokeOrdinal_572(envSrc1, &envDst1), "ShlwApi::Ordinal_572[sysroot]");
                    ASSERT_NE(envDst1, nullptr);
                    EXPECT_NE(envDst1[0], L'\0');
                    static_cast<void>(::LocalFree(envDst1));

                    wchar_t envSrc2[] = L"CBNT_LITERAL_ENV";
                    wchar_t* envDst2 = nullptr;
                    ExpectHrOk(ShlwApi::InvokeOrdinal_572(envSrc2, &envDst2), "ShlwApi::Ordinal_572[literal]");
                    ASSERT_NE(envDst2, nullptr);
                    EXPECT_EQ(std::wstring_view(envDst2), L"CBNT_LITERAL_ENV");
                    static_cast<void>(::LocalFree(envDst2));

                    // Ordinal_631 (SHRegSetValue / SHCORE.#121): real volatile HKCU temp key + bogus HKEY negative
                    Fix::ScopedVolatileRegKey tmpKey631(L"CbNtShlw631");
                    ASSERT_TRUE(tmpKey631.Valid());
                    const wchar_t val631[] = L"OK";
                    ExpectValEq(
                        ShlwApi::InvokeOrdinal_631(tmpKey631.Get(), nullptr, L"TestVal", 0x00000002U /*SRRF_RT_REG_SZ*/, REG_SZ, val631, sizeof(val631)),
                        0,
                        "ShlwApi::Ordinal_631[volatile_hkcu]");
                    ExpectValNe(
                        ShlwApi::InvokeOrdinal_631(std::bit_cast<HKEY>(BogusKernelHandle()), nullptr, L"TestVal", 0U, REG_SZ, val631, sizeof(val631)),
                        0,
                        "ShlwApi::Ordinal_631[bogus_key]");

                    // Ordinal_560 (SHCORE.#191) & Ordinal_618 (SHCORE.#190): non-null aligned local storage (SHCORE derefs arg0!)
                    alignas(8) std::array<std::uint8_t, 64U> ctx560a{};
                    alignas(8) std::array<std::uint8_t, 64U> ctx560b{};
                    ctx560b[0] = 1U;
                    std::uint32_t out560a = 0U;
                    std::uint32_t out560b = 0U;
                    ExpectHrErr(ShlwApi::InvokeOrdinal_560(ctx560a.data(), &out560a, &out560b), "ShlwApi::Ordinal_560[ctx_a]");
                    ExpectHrErr(ShlwApi::InvokeOrdinal_560(ctx560b.data(), &out560a, &out560b), "ShlwApi::Ordinal_560[ctx_b]");

                    alignas(8) std::array<std::uint8_t, 64U> ctx618a{};
                    alignas(8) std::array<std::uint8_t, 64U> ctx618b{};
                    ctx618b[0] = 1U;
                    ExpectValEq(ShlwApi::InvokeOrdinal_618(ctx618a.data()), 0U, "ShlwApi::Ordinal_618[ctx_a]");
                    ExpectValEq(ShlwApi::InvokeOrdinal_618(ctx618b.data()), 0U, "ShlwApi::Ordinal_618[ctx_b]");
                }
            }

            // Ole32 FPH-safe & Session-1 portable RAII (closing Ole32.Group_05 & Group_06 CI failures!)
            {
                ScopedLocalOleSta oleComGuard;
                // OleDuplicateData: real GlobalAlloc HGLOBAL + byte-for-byte verify + nullptr negative (NEVER pass bogus HGLOBAL!)
                HGLOBAL hSrc = ::GlobalAlloc(GMEM_MOVEABLE, 32U);
                ASSERT_NE(hSrc, nullptr);
                if (auto* pSrc = static_cast<char*>(::GlobalLock(hSrc)); pSrc != nullptr)
                {
                    std::memcpy(pSrc, "CBNT_DUP_TEST_OK", 17U);
                    ::GlobalUnlock(hSrc);
                }
                const auto rDupPos = Ole32::InvokeOleDuplicateData(hSrc, CF_TEXT, GMEM_MOVEABLE);
                ASSERT_TRUE(rDupPos.has_value());
                ASSERT_NE(*rDupPos, nullptr);
                EXPECT_NE(*rDupPos, hSrc);
                if (const auto* pDst = static_cast<const char*>(::GlobalLock(*rDupPos)); pDst != nullptr)
                {
                    EXPECT_EQ(std::memcmp(pDst, "CBNT_DUP_TEST_OK", 17U), 0);
                    ::GlobalUnlock(*rDupPos);
                }
                static_cast<void>(::GlobalFree(*rDupPos));
                static_cast<void>(::GlobalFree(hSrc));
                ExpectPtrNull(Ole32::InvokeOleDuplicateData(nullptr, 0U, 0U), "Ole32::OleDuplicateData[null]");

                // OleIsCurrentClipboard: nullptr + real COM IDataObject vtable (NEVER pass zeroed scratch buffer on Session-1!)
                PortableDummyDataObject dummyDataObj{};
                ExpectValEq(Ole32::InvokeOleIsCurrentClipboard(nullptr), S_FALSE, "Ole32::OleIsCurrentClipboard[null]");
                const auto rIcc = Ole32::InvokeOleIsCurrentClipboard(&dummyDataObj);
                ASSERT_TRUE(rIcc.has_value());
                EXPECT_TRUE(*rIcc == S_FALSE || *rIcc < 0);

                // OleFlushClipboard: S_OK on Interactive Session-1 or < 0 in Session-0
                const auto rFl1 = Ole32::InvokeOleFlushClipboard();
                const auto rFl2 = Ole32::InvokeOleFlushClipboard();
                ASSERT_TRUE(rFl1.has_value() && rFl2.has_value());
                EXPECT_TRUE(*rFl1 == S_OK || *rFl1 < 0);
                EXPECT_TRUE(*rFl2 == S_OK || *rFl2 < 0);

                // Ordinal_804 (OleGetSessionClipboardBroker): S_OK on Interactive Session-1 -> MUST Release!
                void* pClipBroker = nullptr;
                const auto r804a = Ole32::InvokeOrdinal_804(&pClipBroker);
                ASSERT_TRUE(r804a.has_value());
                EXPECT_TRUE(*r804a == S_OK || *r804a < 0);
                ReleaseComPtr(pClipBroker);
                pClipBroker = nullptr;
                const auto r804b = Ole32::InvokeOrdinal_804(&pClipBroker);
                ASSERT_TRUE(r804b.has_value());
                EXPECT_TRUE(*r804b == S_OK || *r804b < 0);
                ReleaseComPtr(pClipBroker);

                // HWND_UserMarshalExt: valid aligned wire buffers for both nullptr HWND and live HWND_MESSAGE
                std::uint32_t mFlags = 3U; // MSHCTX_INPROC
                alignas(8) std::array<std::uint8_t, 64U> mWire1{};
                alignas(8) std::array<std::uint8_t, 64U> mWire2{};
                HWND hNull = nullptr;
                HWND hLive = msgWndE.Get();
                const auto rHm1 = Ole32::InvokeHWND_UserMarshalExt(&mFlags, mWire1.data(), &hNull);
                ASSERT_TRUE(rHm1.has_value());
                EXPECT_GT(*rHm1, mWire1.data());
                const auto rHm2 = Ole32::InvokeHWND_UserMarshalExt(&mFlags, mWire2.data(), &hLive);
                ASSERT_TRUE(rHm2.has_value());
                EXPECT_GT(*rHm2, mWire2.data());
                EXPECT_NE(std::memcmp(mWire1.data(), mWire2.data(), static_cast<std::size_t>(*rHm1 - mWire1.data())), 0);

                // OleGetAutoConvert: real GUID buffers (NEVER pass (const GUID*)1!)
                GUID outClsid{};
                ExpectHrErr(Ole32::InvokeOleGetAutoConvert(&kBogusGuidE, &outClsid), "Ole32::OleGetAutoConvert[missing]");
                ExpectHrErr(Ole32::InvokeOleGetAutoConvert(&kBogusGuidE, nullptr), "Ole32::OleGetAutoConvert[null_out]");

                // OleCreateFontIndirectExt: nullptr lpFontDesc creates default IFont -> Release; null out -> E_POINTER
                std::uint64_t fontObj = 0ULL;
                const auto rFnt1 = Ole32::InvokeOleCreateFontIndirectExt(
                    nullptr, std::bit_cast<std::uintptr_t>(&kIidUnknownE), &fontObj);
                ASSERT_TRUE(rFnt1.has_value());
                EXPECT_TRUE(*rFnt1 == S_OK || *rFnt1 < 0);
                if (*rFnt1 == S_OK && fontObj != 0ULL)
                {
                    ReleaseComPtr(std::bit_cast<void*>(static_cast<std::uintptr_t>(fontObj)));
                }
                ExpectHrErr(
                    Ole32::InvokeOleCreateFontIndirectExt(nullptr, std::bit_cast<std::uintptr_t>(&kIidUnknownE), nullptr),
                    "Ole32::OleCreateFontIndirectExt[null_out]");

                // OleCreatePictureIndirectExt: default empty IPicture -> Release + bogus IID -> E_NOINTERFACE
                void* picObj = nullptr;
                const auto rPic1 = Ole32::InvokeOleCreatePictureIndirectExt(0U, std::bit_cast<void*>(&kIidUnknownE), 0, &picObj);
                ASSERT_TRUE(rPic1.has_value());
                EXPECT_TRUE(*rPic1 == S_OK || *rPic1 < 0);
                ReleaseComPtr(picObj);
                picObj = nullptr;
                ExpectHrErr(
                    Ole32::InvokeOleCreatePictureIndirectExt(0U, std::bit_cast<void*>(&kBogusGuidE), 0, &picObj),
                    "Ole32::OleCreatePictureIndirectExt[bogus_iid]");
                ReleaseComPtr(picObj);

                // OleCreatePropertyFrameIndirectExt: cObjects=1 + lplpUnk=nullptr returns E_INVALIDARG before DoModal()!
                PortableOcpfiParams badOcpfi{};
                badOcpfi.cbStructSize = sizeof(PortableOcpfiParams);
                badOcpfi.cObjects = 1U;
                badOcpfi.lplpUnk = nullptr;
                ExpectHrErr(Ole32::InvokeOleCreatePropertyFrameIndirectExt(&badOcpfi), "Ole32::OleCreatePropertyFrameIndirectExt[bad_objs]");
                ExpectHrErr(Ole32::InvokeOleCreatePropertyFrameIndirectExt(nullptr), "Ole32::OleCreatePropertyFrameIndirectExt[null]");
            }
        }
    }
    EXPECT_LE(handleGuard.DeltaGdi(), 0);
    EXPECT_LE(handleGuard.DeltaUser(), 0);
}
