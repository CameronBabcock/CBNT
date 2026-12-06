#pragma once

/// @file Common.h
/// @brief Core C++23 primitives, architecture/version annotations, NTSTATUS helpers,
///        and RAII dynamic export resolution shared across all CBNT headers.

#include <Windows.h>

#include <cstddef>
#include <cstdint>
#include <expected>
#include <string>
#include <string_view>
#include <type_traits>

// Architecture detection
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
    #error "Unsupported processor architecture for CBNT headers."
#endif

// Calling convention macros matching Windows ABI
#if !defined(CBNT_NTAPI)
    #define CBNT_NTAPI __stdcall
#endif
#if !defined(CBNT_FASTCALL)
    #define CBNT_FASTCALL __fastcall
#endif

#if !defined(CBNT_WINAPI)
    #define CBNT_WINAPI __stdcall
#endif

// Windows version availability documentation annotations
#define CBNT_SINCE_WIN2000
#define CBNT_SINCE_WINXP
#define CBNT_SINCE_WS03
#define CBNT_SINCE_VISTA
#define CBNT_SINCE_WIN7
#define CBNT_SINCE_WIN8
#define CBNT_SINCE_WIN8_1
#define CBNT_SINCE_WIN10_1507
#define CBNT_SINCE_WIN10_1607
#define CBNT_SINCE_WIN10_1709
#define CBNT_SINCE_WIN10_1809
#define CBNT_SINCE_WIN10_1903
#define CBNT_SINCE_WIN10_2004
#define CBNT_SINCE_WIN11_21H2
#define CBNT_SINCE_WIN11_22H2
#define CBNT_SINCE_WIN11_24H2
#define CBNT_SINCE_WIN11_25H2
#define CBNT_SINCE_WIN11_26H2

namespace CbNt
{
    using NtStatus = std::int32_t;

    /// @brief Standard NTSTATUS constants verified across Windows builds.
    struct StatusCode
    {
        static constexpr NtStatus Success = static_cast<NtStatus>(0x00000000L);
        static constexpr NtStatus Wait0 = static_cast<NtStatus>(0x00000000L);
        static constexpr NtStatus AbandonedWait0 = static_cast<NtStatus>(0x00000080L);
        static constexpr NtStatus Alerted = static_cast<NtStatus>(0x00000101L);
        static constexpr NtStatus Timeout = static_cast<NtStatus>(0x00000102L);
        static constexpr NtStatus Pending = static_cast<NtStatus>(0x00000103L);
        static constexpr NtStatus ObjectNameExists = static_cast<NtStatus>(0x40000000L);
        static constexpr NtStatus BufferOverflow = static_cast<NtStatus>(0x80000005L);
        static constexpr NtStatus NoMoreEntries = static_cast<NtStatus>(0x8000001AL);
        static constexpr NtStatus Unsuccessful = static_cast<NtStatus>(0xC0000001L);
        static constexpr NtStatus NotImplemented = static_cast<NtStatus>(0xC0000002L);
        static constexpr NtStatus InvalidInfoClass = static_cast<NtStatus>(0xC0000003L);
        static constexpr NtStatus InfoLengthMismatch = static_cast<NtStatus>(0xC0000004L);
        static constexpr NtStatus AccessViolation = static_cast<NtStatus>(0xC0000005L);
        static constexpr NtStatus InvalidHandle = static_cast<NtStatus>(0xC0000008L);
        static constexpr NtStatus InvalidParameter = static_cast<NtStatus>(0xC000000DL);
        static constexpr NtStatus NoSuchFile = static_cast<NtStatus>(0xC000000FL);
        static constexpr NtStatus EndOfFile = static_cast<NtStatus>(0xC0000011L);
        static constexpr NtStatus AccessDenied = static_cast<NtStatus>(0xC0000022L);
        static constexpr NtStatus BufferTooSmall = static_cast<NtStatus>(0xC0000023L);
        static constexpr NtStatus ObjectTypeMismatch = static_cast<NtStatus>(0xC0000024L);
        static constexpr NtStatus ObjectNameInvalid = static_cast<NtStatus>(0xC0000033L);
        static constexpr NtStatus ObjectNameNotFound = static_cast<NtStatus>(0xC0000034L);
        static constexpr NtStatus ObjectNameCollision = static_cast<NtStatus>(0xC0000035L);
        static constexpr NtStatus ObjectPathNotFound = static_cast<NtStatus>(0xC000003AL);
        static constexpr NtStatus InvalidPageProtection = static_cast<NtStatus>(0xC0000045L);
        static constexpr NtStatus MutantNotOwned = static_cast<NtStatus>(0xC0000046L);
        static constexpr NtStatus SemaphoreLimitExceeded = static_cast<NtStatus>(0xC0000047L);
        static constexpr NtStatus PrivilegeNotHeld = static_cast<NtStatus>(0xC0000061L);
        static constexpr NtStatus ConflictingAddresses = static_cast<NtStatus>(0xC0000018L);
        static constexpr NtStatus NotSupported = static_cast<NtStatus>(0xC00000BBL);
        static constexpr NtStatus InvalidParameter1 = static_cast<NtStatus>(0xC00000EFL);
        static constexpr NtStatus InvalidParameter2 = static_cast<NtStatus>(0xC00000F0L);
        static constexpr NtStatus InvalidParameter3 = static_cast<NtStatus>(0xC00000F1L);
        static constexpr NtStatus InvalidParameter4 = static_cast<NtStatus>(0xC00000F2L);
        static constexpr NtStatus InvalidParameter5 = static_cast<NtStatus>(0xC00000F3L);
        static constexpr NtStatus InvalidParameter6 = static_cast<NtStatus>(0xC00000F4L);
    };

    /// @brief Returns true when an NTSTATUS indicates success or informational severity (>= 0).
    [[nodiscard]] constexpr bool IsNtSuccess(const NtStatus status) noexcept
    {
        return status >= 0;
    }

    /// @brief Returns true when an NTSTATUS has error severity (bits 31..30 == 0b11).
    [[nodiscard]] constexpr bool IsNtError(const NtStatus status) noexcept
    {
        return (static_cast<std::uint32_t>(status) >> 30U) == 3U;
    }

    /// @brief Structured error codes for dynamic DLL and export resolution.
    enum class LoadErrorCode
    {
        ModuleNotFound,
        ExportNotFound,
    };

    /// @brief Structured error returned when resolving a module or exported procedure fails.
    struct LoadError
    {
        LoadErrorCode code;
        std::uint32_t win32Error{ 0 };
        std::string symbolName;
    };

    /// @brief RAII wrapper for dynamically loaded DLL handles (LoadLibraryW / FreeLibrary).
    class ScopedModule final
    {
    public:
        ScopedModule() noexcept = default;

        explicit ScopedModule(HMODULE handle, const bool ownsHandle) noexcept
            : m_handle{ handle }
            , m_ownsHandle{ ownsHandle }
        {
        }

        ScopedModule(const ScopedModule&) = delete;
        ScopedModule& operator=(const ScopedModule&) = delete;

        ScopedModule(ScopedModule&& other) noexcept
            : m_handle{ other.m_handle }
            , m_ownsHandle{ other.m_ownsHandle }
        {
            other.m_handle = nullptr;
            other.m_ownsHandle = false;
        }

        ScopedModule& operator=(ScopedModule&& other) noexcept
        {
            if (this != &other)
            {
                Reset();
                m_handle = other.m_handle;
                m_ownsHandle = other.m_ownsHandle;
                other.m_handle = nullptr;
                other.m_ownsHandle = false;
            }
            return *this;
        }

        ~ScopedModule() noexcept
        {
            Reset();
        }

        [[nodiscard]] static std::expected<ScopedModule, LoadError> Load(const wchar_t* moduleName)
        {
            HMODULE existing = ::GetModuleHandleW(moduleName);
            if (existing != nullptr)
            {
                return ScopedModule{ existing, false };
            }

            HMODULE loaded = ::LoadLibraryExW(moduleName, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
            if (loaded == nullptr)
            {
                return std::unexpected{ LoadError{
                    .code = LoadErrorCode::ModuleNotFound,
                    .win32Error = ::GetLastError(),
                    .symbolName = {},
                } };
            }

            return ScopedModule{ loaded, true };
        }

        void Reset() noexcept
        {
            if (m_ownsHandle && m_handle != nullptr)
            {
                ::FreeLibrary(m_handle);
            }
            m_handle = nullptr;
            m_ownsHandle = false;
        }

        [[nodiscard]] HMODULE Get() const noexcept
        {
            return m_handle;
        }

        [[nodiscard]] explicit operator bool() const noexcept
        {
            return m_handle != nullptr;
        }

    private:
        HMODULE m_handle{ nullptr };
        bool m_ownsHandle{ false };
    };

    /// @brief Resolves a typed function pointer export from a system DLL using std::expected.
    /// @tparam TFn Exact function pointer alias (e.g., TFnNtQuerySystemInformation).
    /// @param moduleName System DLL filename (e.g., L"ntdll.dll").
    /// @param exportName Exact ASCII exported symbol name.
    /// @return Typed function pointer on success, or LoadError describing the Win32 failure.
    template <typename TFn>
        requires std::is_pointer_v<TFn> && std::is_function_v<std::remove_pointer_t<TFn>>
    [[nodiscard]] std::expected<TFn, LoadError> ResolveExport(
        const wchar_t* moduleName,
        const char* exportName)
    {
        HMODULE module = ::GetModuleHandleW(moduleName);
        if (module == nullptr)
        {
            module = ::LoadLibraryExW(moduleName, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        }
        if (module == nullptr)
        {
            return std::unexpected{ LoadError{
                .code = LoadErrorCode::ModuleNotFound,
                .win32Error = ::GetLastError(),
                .symbolName = exportName != nullptr ? std::string{ exportName } : std::string{},
            } };
        }

        const FARPROC rawProc = ::GetProcAddress(module, exportName);
        if (rawProc == nullptr)
        {
            return std::unexpected{ LoadError{
                .code = LoadErrorCode::ExportNotFound,
                .win32Error = ::GetLastError(),
                .symbolName = exportName != nullptr ? std::string{ exportName } : std::string{},
            } };
        }

        // Function pointer cast required by Win32 GetProcAddress ABI boundary.
        return reinterpret_cast<TFn>(rawProc);
    }

    /// @brief Resolves an ordinal-only export from a system DLL.
    template <typename TFn>
        requires std::is_pointer_v<TFn> && std::is_function_v<std::remove_pointer_t<TFn>>
    [[nodiscard]] std::expected<TFn, LoadError> ResolveOrdinalExport(
        const wchar_t* moduleName,
        const std::uint16_t ordinal)
    {
        HMODULE module = ::GetModuleHandleW(moduleName);
        if (module == nullptr)
        {
            module = ::LoadLibraryExW(moduleName, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        }
        if (module == nullptr)
        {
            return std::unexpected{ LoadError{
                .code = LoadErrorCode::ModuleNotFound,
                .win32Error = ::GetLastError(),
                .symbolName = "Ordinal_" + std::to_string(ordinal),
            } };
        }

        const FARPROC rawProc = ::GetProcAddress(module, MAKEINTRESOURCEA(ordinal));
        if (rawProc == nullptr)
        {
            return std::unexpected{ LoadError{
                .code = LoadErrorCode::ExportNotFound,
                .win32Error = ::GetLastError(),
                .symbolName = "Ordinal_" + std::to_string(ordinal),
            } };
        }

        return reinterpret_cast<TFn>(rawProc);
    }
} // namespace CbNt
