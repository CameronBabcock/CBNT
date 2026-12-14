#pragma once

/// @file NtCommon.h
/// @brief Core C++23 primitives, fixed-width NT ABI aliases, zero-allocation std::expected
///        dynamic export resolution, RAII handle wrappers, OS build detection, and strictly
///        read-only x64 syscall stub inspection for Windows 11 Build 10.0.26340.10032.
/// @note Build-adaptive design: runtime calls ALWAYS resolve system DLL exports dynamically
///       and never hardcode build-dependent System Service Numbers (SSNs).

#if !defined(_KERNEL_MODE)
    #if defined(__has_include)
        #if __has_include("../CBNT/Common.h")
            #include "../CBNT/Common.h"
        #else
            #include "CBNT/Common.h"
        #endif
    #else
        #include "CBNT/Common.h"
    #endif

    #include <Windows.h>
    #include <intrin.h>
    #define CBNT_KERNEL_MODE 0
#else
    #define CBNT_KERNEL_MODE 1
    #if defined(_M_AMD64) || defined(__x86_64__)
        #define CBNT_TARGET_X64 1
        #define CBNT_TARGET_64BIT 1
    #elif defined(_M_ARM64) || defined(__aarch64__)
        #define CBNT_TARGET_ARM64 1
        #define CBNT_TARGET_64BIT 1
    #elif defined(_M_IX86) || defined(__i386__)
        #define CBNT_TARGET_X86 1
        #define CBNT_TARGET_64BIT 0
    #else
        #error "Unsupported processor architecture for CBNT kernel-mode headers."
    #endif
    #if !defined(CBNT_NTAPI)
        #define CBNT_NTAPI __stdcall
    #endif
    #if !defined(CBNT_FASTCALL)
        #define CBNT_FASTCALL __fastcall
    #endif
    #if !defined(CBNT_WINAPI)
        #define CBNT_WINAPI __stdcall
    #endif
    #if defined(__has_include)
        #if __has_include(<ntddk.h>)
            #include <ntddk.h>
        #elif __has_include(<wdm.h>)
            #include <wdm.h>
        #endif
    #endif
    #include <cstdint>
    #if !defined(_NTDEF_) && !defined(_WINNT_)
        union LARGE_INTEGER
        {
            struct
            {
                std::uint32_t LowPart;
                std::int32_t HighPart;
            } u;
            std::int64_t QuadPart{ 0 };
        };
        union ULARGE_INTEGER
        {
            struct
            {
                std::uint32_t LowPart;
                std::uint32_t HighPart;
            } u;
            std::uint64_t QuadPart{ 0ULL };
        };
        struct LUID
        {
            std::uint32_t LowPart{ 0U };
            std::int32_t HighPart{ 0 };
        };
        struct GENERIC_MAPPING
        {
            std::uint32_t GenericRead{ 0U };
            std::uint32_t GenericWrite{ 0U };
            std::uint32_t GenericExecute{ 0U };
            std::uint32_t GenericAll{ 0U };
        };
        struct SECURITY_QUALITY_OF_SERVICE
        {
            std::uint32_t Length{ 12U };
            std::uint32_t ImpersonationLevel{ 0U };
            std::uint8_t ContextTrackingMode{ 0U };
            std::uint8_t EffectiveOnly{ 0U };
        };
        struct SID_IDENTIFIER_AUTHORITY
        {
            std::uint8_t Value[6]{};
        };
        struct PROCESSOR_NUMBER
        {
            std::uint16_t Group{ 0U };
            std::uint8_t Number{ 0U };
            std::uint8_t Reserved{ 0U };
        };
        struct GROUP_AFFINITY
        {
            std::uintptr_t Mask{ 0U };
            std::uint16_t Group{ 0U };
            std::uint16_t Reserved[3]{};
        };
        struct SINGLE_LIST_ENTRY
        {
            SINGLE_LIST_ENTRY* Next{ nullptr };
        };
        struct LIST_ENTRY
        {
            LIST_ENTRY* Flink{ nullptr };
            LIST_ENTRY* Blink{ nullptr };
        };
        struct alignas(16) M128A
        {
            std::uint64_t Low{ 0ULL };
            std::int64_t High{ 0 };
        };
        #if !defined(GUID_DEFINED)
            #define GUID_DEFINED
            struct GUID
            {
                std::uint32_t Data1{ 0U };
                std::uint16_t Data2{ 0U };
                std::uint16_t Data3{ 0U };
                std::uint8_t Data4[8]{};
            };
        #endif
    #endif
#endif

#if !defined(CBNT_TARGET_X64)
    #define CBNT_TARGET_X64 0
#endif
#if !defined(CBNT_TARGET_ARM64)
    #define CBNT_TARGET_ARM64 0
#endif
#if !defined(CBNT_TARGET_X86)
    #define CBNT_TARGET_X86 0
#endif

#include <atomic>
#include <bit>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <expected>
#include <string_view>
#include <type_traits>
#include <utility>

#if !defined(CBNT_SINCE_WIN11_25H2)
    #define CBNT_SINCE_WIN11_25H2
#endif

#if !defined(CBNT_SINCE_WIN11_26H2)
    #define CBNT_SINCE_WIN11_26H2
#endif

namespace CbNt::Native
{
// ---------------------------------------------------------------------------
// Fixed-width ABI-exact aliases (zero legacy Win16 LP/lp prefixes)
// ---------------------------------------------------------------------------
using NtStatus = std::int32_t;
using NtHandle = void*;
using AccessMask = std::uint32_t;
using NtBoolean = std::uint8_t;
using NtLogical = std::uint32_t;
using WinBool = std::int32_t;
using SecurityInformation = std::uint32_t;
using SeSigningLevel = std::uint8_t;
using KAffinity = std::uintptr_t;
using RtlAtom = std::uint16_t;
using LocaleId = std::uint32_t;
using LangId = std::uint16_t;
using WnfChangeStamp = std::uint32_t;
using WnfStateName = std::uint64_t;
using ExecutionState = std::uint32_t;
using SizeT = std::size_t;
using ULongPtr = std::uintptr_t;
using LongPtr = std::intptr_t;
using D3dKmtHandle = std::uint32_t;
using D3dGpuVirtualAddress = std::uint64_t;
using D3dSizeT = std::uint64_t;

/// @brief Canonical system DLL filenames hosting native APIs.
struct ModuleNames
{
    constexpr static const wchar_t* NtDll = L"ntdll.dll";
    constexpr static const wchar_t* Win32u = L"win32u.dll";
};

/// @brief Standard Windows kernel pseudo-handles (no CloseHandle/NtClose required).
struct PseudoHandles
{
    constexpr static std::intptr_t CurrentProcessValue = -1;
    constexpr static std::intptr_t CurrentThreadValue = -2;
    constexpr static std::intptr_t CurrentSessionValue = -3;
    constexpr static std::intptr_t CurrentProcessTokenValue = -4;
    constexpr static std::intptr_t CurrentThreadTokenValue = -5;
    constexpr static std::intptr_t CurrentThreadEffectiveTokenValue = -6;

    /// @brief Returns the CurrentProcess pseudo-handle ((NtHandle)-1).
    [[nodiscard]] static NtHandle CurrentProcess() noexcept
    {
        return std::bit_cast<NtHandle>(CurrentProcessValue);
    }

    /// @brief Returns the CurrentThread pseudo-handle ((NtHandle)-2).
    [[nodiscard]] static NtHandle CurrentThread() noexcept
    {
        return std::bit_cast<NtHandle>(CurrentThreadValue);
    }

    /// @brief Returns the CurrentProcessToken pseudo-handle ((NtHandle)-4).
    [[nodiscard]] static NtHandle CurrentProcessToken() noexcept
    {
        return std::bit_cast<NtHandle>(CurrentProcessTokenValue);
    }

    /// @brief Returns the CurrentThreadToken pseudo-handle ((NtHandle)-5).
    [[nodiscard]] static NtHandle CurrentThreadToken() noexcept
    {
        return std::bit_cast<NtHandle>(CurrentThreadTokenValue);
    }

    /// @brief Returns the CurrentThreadEffectiveToken pseudo-handle ((NtHandle)-6).
    [[nodiscard]] static NtHandle CurrentThreadEffectiveToken() noexcept
    {
        return std::bit_cast<NtHandle>(CurrentThreadEffectiveTokenValue);
    }
};

/// @brief Flags for ObjectAttributes::attributes (OBJ_* constants).
struct ObjectAttributeFlags
{
    constexpr static std::uint32_t None = 0x00000000U;
    constexpr static std::uint32_t ProtectClose = 0x00000001U;
    constexpr static std::uint32_t Inherit = 0x00000002U;
    constexpr static std::uint32_t AuditObjectClose = 0x00000004U;
    constexpr static std::uint32_t Permanent = 0x00000010U;
    constexpr static std::uint32_t Exclusive = 0x00000020U;
    constexpr static std::uint32_t CaseInsensitive = 0x00000040U;
    constexpr static std::uint32_t OpenIf = 0x00000080U;
    constexpr static std::uint32_t OpenLink = 0x00000100U;
    constexpr static std::uint32_t KernelHandle = 0x00000200U;
    constexpr static std::uint32_t ForceAccessCheck = 0x00000400U;
    constexpr static std::uint32_t IgnoreImpersonatedDevicemap = 0x00000800U;
    constexpr static std::uint32_t DontReparse = 0x00001000U;
};

/// @brief Read-only KUSER_SHARED_DATA architectural offsets (fixed on Windows x64/ARM64/x86).
struct KuserSharedOffsets
{
    constexpr static std::uintptr_t BaseAddress = 0x7FFE0000ULL;
    constexpr static std::uint32_t SystemTime = 0x0014U;
    constexpr static std::uint32_t NtBuildNumber = 0x0260U;
    constexpr static std::uint32_t NtProductType = 0x0264U;
    constexpr static std::uint32_t NtMajorVersion = 0x026CU;
    constexpr static std::uint32_t NtMinorVersion = 0x0270U;
    constexpr static std::uint32_t SystemCall = 0x0308U;
    constexpr static std::uint32_t TickCountQuad = 0x0320U;
    constexpr static std::uint32_t BuildNumberMask = 0x0FFFFFFFU;
    constexpr static std::uint32_t CheckedBuildShift = 28U;
    constexpr static std::uint32_t CheckedBuildTag = 0xCU;
};

/// @brief Severity helpers matching standard NTSTATUS encoding (bits 31..30).
[[nodiscard]] constexpr bool IsSuccess(const NtStatus status) noexcept
{
    return status >= 0;
}

[[nodiscard]] constexpr bool IsInformation(const NtStatus status) noexcept
{
    return (static_cast<std::uint32_t>(status) >> 30U) == 1U;
}

[[nodiscard]] constexpr bool IsWarning(const NtStatus status) noexcept
{
    return (static_cast<std::uint32_t>(status) >> 30U) == 2U;
}

[[nodiscard]] constexpr bool IsError(const NtStatus status) noexcept
{
    return (static_cast<std::uint32_t>(status) >> 30U) == 3U;
}

// ---------------------------------------------------------------------------
// Zero-allocation structured errors for noexcept std::expected returns
// ---------------------------------------------------------------------------
enum class NativeErrorCode : std::uint32_t
{
    ModuleNotFound = 1U,
    ExportNotFound = 2U,
    NtStatusFailure = 3U,
    InvalidAddress = 4U,
    NonSyscallStub = 5U,
    JumpThunkStub = 6U,
    FailFastTombstone = 7U,
    BuildMismatch = 8U,
};

/// @brief Lightweight, trivially copyable error descriptor (no heap allocation).
struct NativeError
{
    NativeErrorCode code{ NativeErrorCode::ExportNotFound };
    NtStatus status{ 0 };
    std::uint32_t win32Error{ 0U };
    std::string_view symbolName{};
};

// ---------------------------------------------------------------------------
// Compile-time x64 ABI function traits (for static_assert vs Ki/W32pArgumentTable)
// ---------------------------------------------------------------------------
template <typename TFn>
struct FunctionTraits;

template <typename TRet, typename... TArgs>
struct FunctionTraits<TRet(CBNT_NTAPI*)(TArgs...)>
{
    using ReturnType = TRet;
    constexpr static std::size_t RegisterArgSlots = 4U;
    constexpr static std::size_t ArgCount = sizeof...(TArgs);
    constexpr static std::size_t X64StackArgCount = (ArgCount > RegisterArgSlots) ? (ArgCount - RegisterArgSlots) : 0U;
    constexpr static bool IsVariadic = false;
};

template <typename TRet, typename... TArgs>
struct FunctionTraits<TRet(__cdecl*)(TArgs..., ...)>
{
    using ReturnType = TRet;
    constexpr static std::size_t RegisterArgSlots = 4U;
    constexpr static std::size_t ArgCount = sizeof...(TArgs);
    constexpr static std::size_t X64StackArgCount = (ArgCount > RegisterArgSlots) ? (ArgCount - RegisterArgSlots) : 0U;
    constexpr static bool IsVariadic = true;
};

#if !CBNT_TARGET_64BIT
template <typename TRet, typename... TArgs>
struct FunctionTraits<TRet(__cdecl*)(TArgs...)>
{
    using ReturnType = TRet;
    constexpr static std::size_t RegisterArgSlots = 0U;
    constexpr static std::size_t ArgCount = sizeof...(TArgs);
    constexpr static std::size_t X64StackArgCount = ArgCount;
    constexpr static bool IsVariadic = false;
};

template <typename TRet, typename... TArgs>
struct FunctionTraits<TRet(CBNT_FASTCALL*)(TArgs...)>
{
    using ReturnType = TRet;
    constexpr static std::size_t RegisterArgSlots = 2U;
    constexpr static std::size_t ArgCount = sizeof...(TArgs);
    constexpr static std::size_t X64StackArgCount = (ArgCount > 2U) ? (ArgCount - 2U) : 0U;
    constexpr static bool IsVariadic = false;
};
#endif

#if !defined(_KERNEL_MODE)
// ---------------------------------------------------------------------------
// Zero-allocation dynamic export resolution (never hardcodes SSNs)
// ---------------------------------------------------------------------------
[[nodiscard]] inline std::expected<HMODULE, NativeError> EnsureSystemModule(
    const wchar_t* moduleName,
    const std::string_view symbolName = {}) noexcept
{
    HMODULE mod = ::GetModuleHandleW(moduleName);
    if (mod == nullptr)
    {
        mod = ::LoadLibraryExW(moduleName, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (mod == nullptr)
    {
        return std::unexpected{ NativeError{
            .code = NativeErrorCode::ModuleNotFound,
            .status = 0,
            .win32Error = ::GetLastError(),
            .symbolName = symbolName,
        } };
    }
    return mod;
}

/// @brief Resolves a named function export from a system DLL without heap allocation.
template <typename TFn>
    requires std::is_pointer_v<TFn> && std::is_function_v<std::remove_pointer_t<TFn>>
[[nodiscard]] inline std::expected<TFn, NativeError> ResolveExportNoThrow(
    const wchar_t* moduleName,
    const char* exportName) noexcept
{
    if (exportName == nullptr)
    {
        return std::unexpected{ NativeError{
            .code = NativeErrorCode::ExportNotFound,
            .status = 0,
            .win32Error = ERROR_INVALID_PARAMETER,
            .symbolName = {},
        } };
    }

    const std::string_view symView{ exportName };
    const auto modResult = EnsureSystemModule(moduleName, symView);
    if (!modResult)
    {
        return std::unexpected{ modResult.error() };
    }

    const FARPROC rawProc = ::GetProcAddress(*modResult, exportName);
    if (rawProc == nullptr)
    {
        return std::unexpected{ NativeError{
            .code = NativeErrorCode::ExportNotFound,
            .status = 0,
            .win32Error = ::GetLastError(),
            .symbolName = symView,
        } };
    }

    // Required Win32 GetProcAddress ABI boundary conversion.
    return reinterpret_cast<TFn>(rawProc);
}

/// @brief Resolves a named function export with lock-free atomic pointer caching.
template <typename TFn>
    requires std::is_pointer_v<TFn> && std::is_function_v<std::remove_pointer_t<TFn>>
[[nodiscard]] inline std::expected<TFn, NativeError> ResolveExportCached(
    std::atomic<void*>& cacheSlot,
    const wchar_t* moduleName,
    const char* exportName) noexcept
{
    void* cached = cacheSlot.load(std::memory_order_acquire);
    if (cached != nullptr)
    {
        return reinterpret_cast<TFn>(cached);
    }

    const auto resolved = ResolveExportNoThrow<TFn>(moduleName, exportName);
    if (!resolved)
    {
        return std::unexpected{ resolved.error() };
    }

    cacheSlot.store(reinterpret_cast<void*>(*resolved), std::memory_order_release);
    return *resolved;
}

/// @brief Resolves an ordinal-only function export from a system DLL without heap allocation.
template <typename TFn>
    requires std::is_pointer_v<TFn> && std::is_function_v<std::remove_pointer_t<TFn>>
[[nodiscard]] inline std::expected<TFn, NativeError> ResolveOrdinalNoThrow(
    const wchar_t* moduleName,
    const std::uint16_t ordinal,
    const std::string_view label = {}) noexcept
{
    const auto modResult = EnsureSystemModule(moduleName, label);
    if (!modResult)
    {
        return std::unexpected{ modResult.error() };
    }

    const auto ordinalAtom = std::bit_cast<const char*>(static_cast<std::uintptr_t>(ordinal));
    const FARPROC rawProc = ::GetProcAddress(*modResult, ordinalAtom);
    if (rawProc == nullptr)
    {
        return std::unexpected{ NativeError{
            .code = NativeErrorCode::ExportNotFound,
            .status = 0,
            .win32Error = ::GetLastError(),
            .symbolName = label,
        } };
    }

    return reinterpret_cast<TFn>(rawProc);
}

/// @brief Resolves a read-only or mutable data symbol exported from a system DLL.
template <typename TDataPtr>
    requires std::is_pointer_v<TDataPtr> && (!std::is_function_v<std::remove_pointer_t<TDataPtr>>)
[[nodiscard]] inline std::expected<TDataPtr, NativeError> ResolveDataExport(
    const wchar_t* moduleName,
    const char* exportName) noexcept
{
    if (exportName == nullptr)
    {
        return std::unexpected{ NativeError{
            .code = NativeErrorCode::ExportNotFound,
            .status = 0,
            .win32Error = ERROR_INVALID_PARAMETER,
            .symbolName = {},
        } };
    }

    const std::string_view symView{ exportName };
    const auto modResult = EnsureSystemModule(moduleName, symView);
    if (!modResult)
    {
        return std::unexpected{ modResult.error() };
    }

    const FARPROC rawSym = ::GetProcAddress(*modResult, exportName);
    if (rawSym == nullptr)
    {
        return std::unexpected{ NativeError{
            .code = NativeErrorCode::ExportNotFound,
            .status = 0,
            .win32Error = ::GetLastError(),
            .symbolName = symView,
        } };
    }

    return reinterpret_cast<TDataPtr>(rawSym);
}

// ---------------------------------------------------------------------------
// Strict RAII zero-overhead handle wrappers (Rule of Five)
// ---------------------------------------------------------------------------
/// @brief Owning RAII wrapper for NT kernel handles, closed dynamically via ntdll!NtClose.
class UniqueNtHandle final
{
public:
    UniqueNtHandle() noexcept = default;

    explicit UniqueNtHandle(const NtHandle handle) noexcept
        : m_handle{ handle }
    {
    }

    UniqueNtHandle(const UniqueNtHandle&) = delete;
    UniqueNtHandle& operator=(const UniqueNtHandle&) = delete;

    UniqueNtHandle(UniqueNtHandle&& other) noexcept
        : m_handle{ std::exchange(other.m_handle, nullptr) }
    {
    }

    UniqueNtHandle& operator=(UniqueNtHandle&& other) noexcept
    {
        if (this != &other)
        {
            Reset(std::exchange(other.m_handle, nullptr));
        }
        return *this;
    }

    ~UniqueNtHandle() noexcept
    {
        Reset();
    }

    /// @brief Closes any currently owned handle and adopts `newHandle` (defaults to nullptr).
    void Reset(const NtHandle newHandle = nullptr) noexcept
    {
        if (m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE)
        {
            using TFnClose = NtStatus(CBNT_NTAPI*)(NtHandle);
            static std::atomic<void*> s_fnNtClose{ nullptr };
            const auto fn = ResolveExportCached<TFnClose>(s_fnNtClose, ModuleNames::NtDll, "NtClose");
            if (fn)
            {
                static_cast<void>((*fn)(m_handle));
            }
        }
        m_handle = newHandle;
    }

    /// @brief Releases ownership without closing the handle.
    [[nodiscard]] NtHandle Release() noexcept
    {
        return std::exchange(m_handle, nullptr);
    }

    /// @brief Resets the current handle and returns an out-parameter pointer for NT creation calls.
    [[nodiscard]] NtHandle* Put() noexcept
    {
        Reset();
        return &m_handle;
    }

    [[nodiscard]] NtHandle Get() const noexcept
    {
        return m_handle;
    }

    [[nodiscard]] bool IsValid() const noexcept
    {
        return m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE;
    }

    [[nodiscard]] explicit operator bool() const noexcept
    {
        return IsValid();
    }

    void Swap(UniqueNtHandle& other) noexcept
    {
        std::swap(m_handle, other.m_handle);
    }

private:
    NtHandle m_handle{ nullptr };
};

/// @brief Owning RAII wrapper for Win32k GDI object handles, deleted via win32u!NtGdiDeleteObjectApp.
class UniqueGdiObject final
{
public:
    UniqueGdiObject() noexcept = default;

    explicit UniqueGdiObject(const NtHandle handle) noexcept
        : m_handle{ handle }
    {
    }

    UniqueGdiObject(const UniqueGdiObject&) = delete;
    UniqueGdiObject& operator=(const UniqueGdiObject&) = delete;

    UniqueGdiObject(UniqueGdiObject&& other) noexcept
        : m_handle{ std::exchange(other.m_handle, nullptr) }
    {
    }

    UniqueGdiObject& operator=(UniqueGdiObject&& other) noexcept
    {
        if (this != &other)
        {
            Reset(std::exchange(other.m_handle, nullptr));
        }
        return *this;
    }

    ~UniqueGdiObject() noexcept
    {
        Reset();
    }

    void Reset(const NtHandle newHandle = nullptr) noexcept
    {
        if (m_handle != nullptr)
        {
            using TFnDelete = WinBool(CBNT_NTAPI*)(NtHandle);
            static std::atomic<void*> s_fnDelete{ nullptr };
            const auto fn = ResolveExportCached<TFnDelete>(s_fnDelete, ModuleNames::Win32u, "NtGdiDeleteObjectApp");
            if (fn)
            {
                static_cast<void>((*fn)(m_handle));
            }
        }
        m_handle = newHandle;
    }

    [[nodiscard]] NtHandle Get() const noexcept
    {
        return m_handle;
    }

    template <typename THandle>
        requires std::is_pointer_v<THandle>
    [[nodiscard]] THandle As() const noexcept
    {
        return static_cast<THandle>(m_handle);
    }

    [[nodiscard]] explicit operator bool() const noexcept
    {
        return m_handle != nullptr;
    }

private:
    NtHandle m_handle{ nullptr };
};

/// @brief Owning RAII wrapper for Win32k USER display DCs, released via win32u!NtUserReleaseDC.
class UniqueUserDc final
{
public:
    UniqueUserDc() noexcept = default;

    explicit UniqueUserDc(const HDC hdc) noexcept
        : m_hdc{ hdc }
    {
    }

    UniqueUserDc(const UniqueUserDc&) = delete;
    UniqueUserDc& operator=(const UniqueUserDc&) = delete;

    UniqueUserDc(UniqueUserDc&& other) noexcept
        : m_hdc{ std::exchange(other.m_hdc, nullptr) }
    {
    }

    UniqueUserDc& operator=(UniqueUserDc&& other) noexcept
    {
        if (this != &other)
        {
            Reset(std::exchange(other.m_hdc, nullptr));
        }
        return *this;
    }

    ~UniqueUserDc() noexcept
    {
        Reset();
    }

    void Reset(const HDC newHdc = nullptr) noexcept
    {
        if (m_hdc != nullptr)
        {
            using TFnRelease = std::int32_t(CBNT_NTAPI*)(HDC);
            static std::atomic<void*> s_fnRelease{ nullptr };
            const auto fn = ResolveExportCached<TFnRelease>(s_fnRelease, ModuleNames::Win32u, "NtUserReleaseDC");
            if (fn)
            {
                static_cast<void>((*fn)(m_hdc));
            }
        }
        m_hdc = newHdc;
    }

    [[nodiscard]] HDC Get() const noexcept
    {
        return m_hdc;
    }

    [[nodiscard]] explicit operator bool() const noexcept
    {
        return m_hdc != nullptr;
    }

private:
    HDC m_hdc{ nullptr };
};

// ---------------------------------------------------------------------------
// Live OS build detection & strictly read-only syscall stub inspection
// ---------------------------------------------------------------------------
/// @brief Live OS version tuple unaffected by application manifest shims.
struct OsBuildInfo
{
    std::uint32_t majorVersion{ 0U };
    std::uint32_t minorVersion{ 0U };
    std::uint32_t buildNumber{ 0U };
    std::uint32_t productType{ 0U };
    bool isCheckedBuild{ false };
};

/// @brief Queries true runtime Windows build numbers via RtlGetNtVersionNumbers (with KUSER_SHARED_DATA fallback).
[[nodiscard]] inline OsBuildInfo QueryLiveOsBuildInfo() noexcept
{
    OsBuildInfo info{};
    using TFnGetVer = void(CBNT_NTAPI*)(std::uint32_t*, std::uint32_t*, std::uint32_t*);
    static std::atomic<void*> s_fnGetVer{ nullptr };
    const auto fn = ResolveExportCached<TFnGetVer>(s_fnGetVer, ModuleNames::NtDll, "RtlGetNtVersionNumbers");
    if (fn)
    {
        std::uint32_t rawBuild = 0U;
        (*fn)(&info.majorVersion, &info.minorVersion, &rawBuild);
        info.buildNumber = rawBuild & KuserSharedOffsets::BuildNumberMask;
        info.isCheckedBuild = (rawBuild >> KuserSharedOffsets::CheckedBuildShift) == KuserSharedOffsets::CheckedBuildTag;
    }

    const auto* sharedBase = std::bit_cast<const std::byte*>(KuserSharedOffsets::BaseAddress);
    if (info.buildNumber == 0U)
    {
        std::memcpy(&info.majorVersion, sharedBase + KuserSharedOffsets::NtMajorVersion, sizeof(std::uint32_t));
        std::memcpy(&info.minorVersion, sharedBase + KuserSharedOffsets::NtMinorVersion, sizeof(std::uint32_t));
        std::memcpy(&info.buildNumber, sharedBase + KuserSharedOffsets::NtBuildNumber, sizeof(std::uint32_t));
    }
    std::memcpy(&info.productType, sharedBase + KuserSharedOffsets::NtProductType, sizeof(std::uint32_t));
    return info;
}

/// @brief Classification of an exported ntdll.dll or win32u.dll entry-point stub (read-only).
enum class SyscallStubKind : std::uint32_t
{
    DirectSyscall = 0U,
    JumpThunk = 1U,
    FailFastTombstone = 2U,
    Other = 3U,
};

/// @brief Result of strictly read-only inspection of a live syscall stub in memory.
struct SyscallStubInfo
{
    SyscallStubKind kind{ SyscallStubKind::Other };
    std::uint32_t ssn{ 0U };
    bool hasInt2eFallback{ false };
    const void* address{ nullptr };
};

/// @brief Named x64 opcode constants for read-only syscall stub verification.
struct X64StubOpcodes
{
    constexpr static std::size_t InspectBytes = 24U;
    constexpr static std::size_t SsnImmediateOffset = 4U;
    constexpr static std::size_t SyscallInstructionOffset = 18U;
    constexpr static std::size_t Int2eInstructionOffset = 21U;
    constexpr static std::uint8_t MovR10Rcx0 = 0x4CU;
    constexpr static std::uint8_t MovR10Rcx1 = 0x8BU;
    constexpr static std::uint8_t MovR10Rcx2 = 0xD1U;
    constexpr static std::uint8_t MovEaxImm32 = 0xB8U;
    constexpr static std::uint8_t JmpRel32 = 0xE9U;
    constexpr static std::uint8_t Syscall0 = 0x0FU;
    constexpr static std::uint8_t Syscall1 = 0x05U;
    constexpr static std::uint8_t IntImm = 0xCDU;
    constexpr static std::uint8_t Int2eVector = 0x2EU;
    constexpr static std::uint8_t SubRsp0 = 0x48U;
    constexpr static std::uint8_t SubRsp1 = 0x83U;
    constexpr static std::uint8_t SubRsp2 = 0xECU;
    constexpr static std::uint8_t SubRsp28 = 0x28U;
    constexpr static std::uint8_t XorR8d0 = 0x45U;
    constexpr static std::uint8_t XorR8d1 = 0x33U;
    constexpr static std::uint8_t XorR8d2 = 0xC0U;
    constexpr static std::uint8_t XorReg = 0x33U;
    constexpr static std::uint8_t ModRmEdxEdx = 0xD2U;
    constexpr static std::uint8_t ModRmEcxEcx = 0xC9U;
    constexpr static std::uint8_t Group5Op = 0xFFU;
    constexpr static std::uint8_t CallRipRel = 0x15U;
    constexpr static std::uint8_t JmpRipRel = 0x25U;
};

/// @brief Performs strictly read-only inspection of a resolved ntdll/win32u export stub.
/// @param procAddress Address returned by GetProcAddress for a loaded system module export.
/// @return Decoded SyscallStubInfo (never writes to memory or bypasses hooks).
[[nodiscard]] inline std::expected<SyscallStubInfo, NativeError> InspectSyscallStub(
    const void* procAddress) noexcept
{
    if (procAddress == nullptr)
    {
        return std::unexpected{ NativeError{
            .code = NativeErrorCode::InvalidAddress,
            .status = 0,
            .win32Error = 0U,
            .symbolName = {},
        } };
    }

    SyscallStubInfo info{ .kind = SyscallStubKind::Other, .ssn = 0U, .hasInt2eFallback = false, .address = procAddress };
#if CBNT_TARGET_X64
    std::uint8_t bytes[X64StubOpcodes::InspectBytes]{};
    std::memcpy(bytes, procAddress, sizeof(bytes));

    if (bytes[0] == X64StubOpcodes::MovR10Rcx0
        && bytes[1] == X64StubOpcodes::MovR10Rcx1
        && bytes[2] == X64StubOpcodes::MovR10Rcx2
        && bytes[3] == X64StubOpcodes::MovEaxImm32)
    {
        std::uint32_t ssnValue = 0U;
        std::memcpy(&ssnValue, bytes + X64StubOpcodes::SsnImmediateOffset, sizeof(ssnValue));
        info.kind = SyscallStubKind::DirectSyscall;
        info.ssn = ssnValue;
        info.hasInt2eFallback =
            (bytes[X64StubOpcodes::Int2eInstructionOffset] == X64StubOpcodes::IntImm
             && bytes[X64StubOpcodes::Int2eInstructionOffset + 1U] == X64StubOpcodes::Int2eVector);
        return info;
    }

    if (bytes[0] == X64StubOpcodes::JmpRel32)
    {
        info.kind = SyscallStubKind::JumpThunk;
        return info;
    }

    // Detect retired win32u RaiseFailFastException(nullptr, nullptr, 0) tombstones (with optional 0x48 REX.W prefix).
    const bool hasCallTail =
        (bytes[11] == X64StubOpcodes::Group5Op && bytes[12] == X64StubOpcodes::CallRipRel)
        || (bytes[11] == X64StubOpcodes::SubRsp0 && bytes[12] == X64StubOpcodes::Group5Op && bytes[13] == X64StubOpcodes::CallRipRel);
    const bool isCallTombstone =
        (bytes[0] == X64StubOpcodes::SubRsp0 && bytes[1] == X64StubOpcodes::SubRsp1
         && bytes[2] == X64StubOpcodes::SubRsp2 && bytes[3] == X64StubOpcodes::SubRsp28
         && bytes[4] == X64StubOpcodes::XorR8d0 && bytes[5] == X64StubOpcodes::XorR8d1
         && bytes[6] == X64StubOpcodes::XorR8d2 && bytes[7] == X64StubOpcodes::XorReg
         && bytes[8] == X64StubOpcodes::ModRmEdxEdx && bytes[9] == X64StubOpcodes::XorReg
         && bytes[10] == X64StubOpcodes::ModRmEcxEcx && hasCallTail);
    const bool hasJmpTail =
        (bytes[7] == X64StubOpcodes::Group5Op && bytes[8] == X64StubOpcodes::JmpRipRel)
        || (bytes[7] == X64StubOpcodes::SubRsp0 && bytes[8] == X64StubOpcodes::Group5Op && bytes[9] == X64StubOpcodes::JmpRipRel);
    const bool isJmpTombstone =
        (bytes[0] == X64StubOpcodes::XorR8d0 && bytes[1] == X64StubOpcodes::XorR8d1
         && bytes[2] == X64StubOpcodes::XorR8d2 && bytes[3] == X64StubOpcodes::XorReg
         && bytes[4] == X64StubOpcodes::ModRmEdxEdx && bytes[5] == X64StubOpcodes::XorReg
         && bytes[6] == X64StubOpcodes::ModRmEcxEcx && hasJmpTail);
    if (isCallTombstone || isJmpTombstone)
    {
        info.kind = SyscallStubKind::FailFastTombstone;
        return info;
    }
#endif
    return info;
}

/// @brief Dynamically discovers the live build's SSN for a named syscall export (read-only).
/// @param moduleName System module name (e.g., ModuleNames::NtDll or ModuleNames::Win32u).
/// @param exportName Exact exported syscall name (e.g., "NtQuerySystemInformation").
/// @return Live SSN on the current Windows build, or NativeError if absent or non-syscall stub.
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> DiscoverLiveSyscallNumber(
    const wchar_t* moduleName,
    const char* exportName) noexcept
{
    if (exportName == nullptr)
    {
        return std::unexpected{ NativeError{
            .code = NativeErrorCode::ExportNotFound,
            .status = 0,
            .win32Error = ERROR_INVALID_PARAMETER,
            .symbolName = {},
        } };
    }

    const std::string_view symView{ exportName };
    const auto modResult = EnsureSystemModule(moduleName, symView);
    if (!modResult)
    {
        return std::unexpected{ modResult.error() };
    }

    const FARPROC rawProc = ::GetProcAddress(*modResult, exportName);
    if (rawProc == nullptr)
    {
        return std::unexpected{ NativeError{
            .code = NativeErrorCode::ExportNotFound,
            .status = 0,
            .win32Error = ::GetLastError(),
            .symbolName = symView,
        } };
    }

    const auto stub = InspectSyscallStub(reinterpret_cast<const void*>(rawProc));
    if (!stub)
    {
        return std::unexpected{ stub.error() };
    }

    if (stub->kind == SyscallStubKind::DirectSyscall)
    {
        return stub->ssn;
    }

    const NativeErrorCode errCode =
        (stub->kind == SyscallStubKind::JumpThunk) ? NativeErrorCode::JumpThunkStub :
        (stub->kind == SyscallStubKind::FailFastTombstone) ? NativeErrorCode::FailFastTombstone :
        NativeErrorCode::NonSyscallStub;
    return std::unexpected{ NativeError{
        .code = errCode,
        .status = 0,
        .win32Error = 0U,
        .symbolName = symView,
    } };
}
#endif // !defined(_KERNEL_MODE)
} // namespace CbNt::Native
