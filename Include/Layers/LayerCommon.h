#pragma once

/// @file LayerCommon.h
/// @brief Shared C++23 export-catalog descriptors, ABI-exact value structs, and lock-free cached
///        dynamic resolvers for Windows user-mode intermediate DLL layers above ntdll.dll and win32u.dll.

#if defined(__has_include)
    #if __has_include("../CBNT/Common.h")
        #include "../CBNT/Common.h"
    #else
        #include "CBNT/Common.h"
    #endif
#else
    #include "CBNT/Common.h"
#endif

#include <ddeml.h>
#include <winsvc.h>

#include <atomic>
#include <bit>
#include <cfenv>
#include <cinttypes>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <expected>
#include <span>
#include <string_view>

namespace CbNt::Layers
{
/// @brief Classification of a PE export table entry.
enum class ExportKind : std::uint8_t
{
    Function = 0U,
    Forwarded = 1U,
    Data = 2U,
    OrdinalOnly = 3U,
    RetiredForwarder = 4U,
};

/// @brief Documentation coverage status tracked by CBNT canonical records.
enum class DocStatus : std::uint8_t
{
    Documented = 0U,
    PartiallyDocumented = 1U,
    Undocumented = 2U,
};

/// @brief Provenance and verification tier for a typed export wrapper.
enum class AbiSource : std::uint8_t
{
    Untyped = 0U,
    PeDataExport = 1U,
    ManualOracleVerified = 2U,
    SdkOracleVerified = 3U,
    NtdllForwarderVerified = 4U,
    PdbCppOracleVerified = 5U,
    CrossDllOracleVerified = 6U,
    DecompOracleVerified = 7U,
    OraclePaddedStdcall = 8U,
    SysWow64RetSlotVerified = 9U,
    UcrtSdkHeader = 10U,
    UcrtOAlias = 11U,
    UcrtIdaCdecl = 12U,
    SdkVariadic = 13U,
    SdkHeaderNoWow = 14U,
    X64Ida26340New = 15U,
    IdaCdeclVerified = 16U,
    PdbIpiVerified = 17U,
    Pub32LibSlotVerified = 18U,
    UcrtOPdbIpi = 19U,
    SiblingAwVerified = 20U,
    RetiredForwarder = 21U,
    RetiredStubOracleVerified = 22U,
};

/// @brief MSVC ABI-identical complex float (`_Fcomplex` in `<complex.h>`).
struct FComplex
{
    float val[2]{};
};
static_assert(sizeof(FComplex) == 8U, "FComplex must match UCRT _Fcomplex size");

/// @brief MSVC ABI-identical complex double (`_Dcomplex` in `<complex.h>`).
struct DComplex
{
    double val[2]{};
};
static_assert(sizeof(DComplex) == 16U, "DComplex must match UCRT _Dcomplex size");

/// @brief MSVC ABI-identical by-value `VARIANT`/`VARIANTARG` layout (16 B on Win32, 24 B on x64).
struct VariantValue
{
    std::uint16_t vt{ 0U };
    std::uint16_t reserved1{ 0U };
    std::uint16_t reserved2{ 0U };
    std::uint16_t reserved3{ 0U };
    union
    {
        std::uint64_t qwordValue{ 0ULL };
        std::uintptr_t pointerPair[2];
    } payload;
};
static_assert(sizeof(VariantValue) == (sizeof(void*) == 8U ? 24U : 16U), "VariantValue must match MSVC VARIANT size");
static_assert(alignof(VariantValue) == 8U, "VariantValue must retain natural 8-byte alignment without over-aligned x86 parameter passing");

/// @brief 20-byte by-value DNS host address entry (`REGISTER_HOST_ENTRY`: 16 B address + 4 B options).
struct alignas(4) HostAddrEntry20
{
    std::uint8_t bytes[20]{};
};
static_assert(sizeof(HostAddrEntry20) == 20U, "HostAddrEntry20 must be 20 bytes");

/// @brief Binary-exact by-value ABI mirror of Win11 SDK `CRYPT_PKCS8_IMPORT_PARAMS` (`um/wincrypt.h`).
/// @note Passed by value on x86 (24 bytes) and by hidden pointer in `RCX` on x64 (48 bytes).
struct CryptPkcs8ImportParams
{
    std::uint32_t privateKeySize{};
    std::uint8_t* privateKeyData{};
    void* resolveHProvFunc{};
    void* voidResolveFunc{};
    void* decryptPrivateKeyFunc{};
    void* voidDecryptFunc{};
};
static_assert(
    sizeof(CryptPkcs8ImportParams) == (sizeof(void*) == 8U ? 48U : 24U),
    "CryptPkcs8ImportParams must match MSVC CRYPT_PKCS8_IMPORT_PARAMS size");

/// @brief MSVC ABI-identical complex long double (`_Lcomplex` in `<complex.h>`).
struct LComplex
{
    long double val[2]{};
};
static_assert(sizeof(LComplex) == sizeof(long double) * 2U, "LComplex must match UCRT _Lcomplex size");

/// @brief MSVC ABI-identical legacy complex struct (`struct _complex` in `<math.h>` for `_cabs`).
struct CrtComplex
{
    double x{};
    double y{};
};
static_assert(sizeof(CrtComplex) == 16U, "CrtComplex must match UCRT struct _complex size");

/// @brief MSVC ABI-identical `IORING_REGISTERED_BUFFER` (`<ioringapi.h>`).
struct IoRingRegisteredBuffer
{
    std::uint32_t bufferIndex{ 0U };
    std::uint32_t offset{ 0U };
};
static_assert(sizeof(IoRingRegisteredBuffer) == 8U, "IoRingRegisteredBuffer must be 8 bytes");

/// @brief MSVC ABI-identical `IORING_HANDLE_REF` (`<ioringapi.h>`: 8B on x86, 16B on x64/ARM64).
struct IoRingHandleRef
{
    std::uint32_t kind{ 0U };
    union
    {
        HANDLE handle;
        std::uint32_t index;
    } value{ nullptr };
};
#if CBNT_TARGET_64BIT
static_assert(sizeof(IoRingHandleRef) == 16U, "IoRingHandleRef must be 16 bytes on 64-bit Windows");
#else
static_assert(sizeof(IoRingHandleRef) == 8U, "IoRingHandleRef must be 8 bytes on 32-bit Windows");
#endif

/// @brief MSVC ABI-identical `IORING_BUFFER_REF` (`<ioringapi.h>`: 12B on x86, 16B on x64/ARM64).
struct IoRingBufferRef
{
    std::uint32_t kind{ 0U };
    union
    {
        void* address;
        IoRingRegisteredBuffer indexAndOffset;
    } value{ nullptr };
};
#if CBNT_TARGET_64BIT
static_assert(sizeof(IoRingBufferRef) == 16U, "IoRingBufferRef must be 16 bytes on 64-bit Windows");
#else
static_assert(sizeof(IoRingBufferRef) == 12U, "IoRingBufferRef must be 12 bytes on 32-bit Windows");
#endif

/// @brief Build-versioned descriptor for a single exported symbol in a Windows DLL.
struct ExportDescriptor
{
    std::string_view name{};
    std::uint16_t ordinal{ 0U };
    ExportKind kind{ ExportKind::Function };
    DocStatus docStatus{ DocStatus::Undocumented };
    std::uint32_t minBuild{ 26100U };
    std::int8_t verifiedArgCount{ -1 };
    bool hasTypedWrapper{ false };
    std::string_view forwardingTarget{};
    std::string_view family{};
    AbiSource abiSource{ AbiSource::Untyped };
    std::int16_t sysWow64RetBytes{ -1 };
    bool isVariadic{ false };
};

/// @brief Summary metadata describing one onboarded intermediate DLL layer.
struct LayerModuleDescriptor
{
    std::string_view id{};
    const wchar_t* fileName{ nullptr };
    std::string_view description{};
    std::span<const ExportDescriptor> exports{};
    std::size_t typedWrapperCount{ 0U };
    std::size_t forwardedCount{ 0U };
    std::size_t undocumentedCount{ 0U };
    std::size_t oracleVerifiedCount{ 0U };
    std::size_t dataExportCount{ 0U };
    std::size_t semanticTypedCount{ 0U };
    std::size_t oracleSlotCount{ 0U };
};

/// @brief Returns true if `source` carries semantic parameter types (official SDK/UCRT/PDB/verified IDA),
///        excluding raw x86 `ret N` `std::uintptr_t` slot-count wrappers.
[[nodiscard]] constexpr bool IsSemanticTypedSource(const AbiSource source) noexcept
{
    switch (source)
    {
    case AbiSource::ManualOracleVerified:
    case AbiSource::SdkOracleVerified:
    case AbiSource::NtdllForwarderVerified:
    case AbiSource::PdbCppOracleVerified:
    case AbiSource::CrossDllOracleVerified:
    case AbiSource::DecompOracleVerified:
    case AbiSource::UcrtSdkHeader:
    case AbiSource::UcrtOAlias:
    case AbiSource::SdkVariadic:
    case AbiSource::SdkHeaderNoWow:
    case AbiSource::PdbIpiVerified:
    case AbiSource::UcrtOPdbIpi:
        return true;
    default:
        return false;
    }
}

/// @brief Returns true if `source` was strictly validated against the 32-bit SysWOW64 binary oracle.
[[nodiscard]] constexpr bool IsOracleVerifiedSource(const AbiSource source) noexcept
{
    switch (source)
    {
    case AbiSource::ManualOracleVerified:
    case AbiSource::SdkOracleVerified:
    case AbiSource::NtdllForwarderVerified:
    case AbiSource::PdbCppOracleVerified:
    case AbiSource::CrossDllOracleVerified:
    case AbiSource::DecompOracleVerified:
    case AbiSource::OraclePaddedStdcall:
    case AbiSource::SysWow64RetSlotVerified:
    case AbiSource::PdbIpiVerified:
    case AbiSource::Pub32LibSlotVerified:
        return true;
    default:
        return false;
    }
}

/// @brief RAII helper that preserves the calling thread's Win32 `LastError` across lazy export resolution.
class ScopedLastErrorPreserve
{
public:
    ScopedLastErrorPreserve() noexcept
        : m_saved{ ::GetLastError() }
    {
    }

    ~ScopedLastErrorPreserve() noexcept
    {
        ::SetLastError(m_saved);
    }

    ScopedLastErrorPreserve(const ScopedLastErrorPreserve&) = delete;
    ScopedLastErrorPreserve& operator=(const ScopedLastErrorPreserve&) = delete;
    ScopedLastErrorPreserve(ScopedLastErrorPreserve&&) = delete;
    ScopedLastErrorPreserve& operator=(ScopedLastErrorPreserve&&) = delete;

private:
    DWORD m_saved;
};

/// @brief Returns the loaded module handle for a System32 DLL, loading safely on demand and pinning
///        it in the process so cached `FARPROC` pointers can never dangle after external `FreeLibrary`.
[[nodiscard]] inline std::expected<HMODULE, LoadError> AcquireSystemModule(const wchar_t* moduleName) noexcept
{
    HMODULE mod = nullptr;
    if (::GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_PIN, moduleName, &mod) != 0 && mod != nullptr)
    {
        return mod;
    }
    mod = ::LoadLibraryExW(moduleName, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (mod == nullptr)
    {
        return std::unexpected{ LoadError{ LoadErrorCode::ModuleNotFound, ::GetLastError(), {} } };
    }
    HMODULE pinned = nullptr;
    static_cast<void>(::GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_PIN | GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
        std::bit_cast<const wchar_t*>(mod),
        &pinned));
    return mod;
}

/// @brief Lock-free cached dynamic resolution by symbol name (preserves caller's `GetLastError()`).
template <typename TFn>
[[nodiscard]] inline std::expected<TFn, LoadError> ResolveLayerExportCached(
    std::atomic<void*>& cache,
    const wchar_t* moduleName,
    const char* procName) noexcept
{
    constexpr std::uintptr_t kMissingSentinel = 1U;
    void* const cached = cache.load(std::memory_order_acquire);
    if (cached != nullptr)
    {
        if (std::bit_cast<std::uintptr_t>(cached) == kMissingSentinel)
        {
            return std::unexpected{ LoadError{ LoadErrorCode::ExportNotFound, ERROR_PROC_NOT_FOUND, {} } };
        }
        return std::bit_cast<TFn>(cached);
    }

    const ScopedLastErrorPreserve preserveError{};
    const auto mod = AcquireSystemModule(moduleName);
    if (!mod)
    {
        return std::unexpected{ mod.error() };
    }

    const FARPROC proc = ::GetProcAddress(*mod, procName);
    if (proc == nullptr)
    {
        const DWORD err = ::GetLastError();
        void* expected = nullptr;
        static_cast<void>(cache.compare_exchange_strong(
            expected,
            std::bit_cast<void*>(kMissingSentinel),
            std::memory_order_release,
            std::memory_order_acquire));
        return std::unexpected{ LoadError{ LoadErrorCode::ExportNotFound, err, {} } };
    }

    void* const raw = std::bit_cast<void*>(proc);
    void* expected = nullptr;
    static_cast<void>(cache.compare_exchange_strong(
        expected,
        raw,
        std::memory_order_release,
        std::memory_order_acquire));
    return std::bit_cast<TFn>(raw);
}

/// @brief Lock-free cached dynamic resolution by PE export ordinal (preserves caller's `GetLastError()`).
template <typename TFn = void*>
[[nodiscard]] inline std::expected<TFn, LoadError> ResolveLayerOrdinalCached(
    std::atomic<void*>& cache,
    const wchar_t* moduleName,
    const std::uint16_t ordinal) noexcept
{
    constexpr std::uintptr_t kMissingSentinel = 1U;
    void* const cached = cache.load(std::memory_order_acquire);
    if (cached != nullptr)
    {
        if (std::bit_cast<std::uintptr_t>(cached) == kMissingSentinel)
        {
            return std::unexpected{ LoadError{ LoadErrorCode::ExportNotFound, ERROR_PROC_NOT_FOUND, {} } };
        }
        return std::bit_cast<TFn>(cached);
    }

    const ScopedLastErrorPreserve preserveError{};
    const auto mod = AcquireSystemModule(moduleName);
    if (!mod)
    {
        return std::unexpected{ mod.error() };
    }

    const auto* const ordName = std::bit_cast<const char*>(static_cast<std::uintptr_t>(ordinal));
    const FARPROC proc = ::GetProcAddress(*mod, ordName);
    if (proc == nullptr)
    {
        const DWORD err = ::GetLastError();
        void* expected = nullptr;
        static_cast<void>(cache.compare_exchange_strong(
            expected,
            std::bit_cast<void*>(kMissingSentinel),
            std::memory_order_release,
            std::memory_order_acquire));
        return std::unexpected{ LoadError{ LoadErrorCode::ExportNotFound, err, {} } };
    }

    void* const raw = std::bit_cast<void*>(proc);
    void* expected = nullptr;
    static_cast<void>(cache.compare_exchange_strong(
        expected,
        raw,
        std::memory_order_release,
        std::memory_order_acquire));
    return std::bit_cast<TFn>(raw);
}

/// @brief Looks up an export descriptor by exact symbol name using O(log N) binary search
///        over the lexicographically sorted `kExports` catalog.
[[nodiscard]] constexpr const ExportDescriptor* FindExportByName(
    const std::span<const ExportDescriptor> catalog,
    const std::string_view name) noexcept
{
    if (name.empty())
    {
        return nullptr;
    }
    std::size_t lo = 0U;
    std::size_t hi = catalog.size();
    while (lo < hi)
    {
        const std::size_t mid = lo + ((hi - lo) / 2U);
        const std::string_view cur = catalog[mid].name;
        if (cur < name)
        {
            lo = mid + 1U;
        }
        else if (name < cur)
        {
            hi = mid;
        }
        else
        {
            return &catalog[mid];
        }
    }
    return nullptr;
}

/// @brief Looks up an export descriptor by PE ordinal.
[[nodiscard]] constexpr const ExportDescriptor* FindExportByOrdinal(
    const std::span<const ExportDescriptor> catalog,
    const std::uint16_t ordinal) noexcept
{
    for (const ExportDescriptor& entry : catalog)
    {
        if (entry.ordinal == ordinal)
        {
            return &entry;
        }
    }
    return nullptr;
}

/// @brief Returns true when `entry` is a retired Windows shell ordinal forwarder
///        targeting an intentionally absent sentinel (`SHUNIMPL.*` or retired `shcore.Win32CreateDirectory`).
[[nodiscard]] inline constexpr bool IsRetiredForwarder(const ExportDescriptor& entry) noexcept
{
    return entry.kind == ExportKind::RetiredForwarder ||
           entry.forwardingTarget.starts_with("SHUNIMPL.") ||
           entry.forwardingTarget.starts_with("shunimpl.") ||
           entry.forwardingTarget == "shcore.Win32CreateDirectory";
}
} // namespace CbNt::Layers
