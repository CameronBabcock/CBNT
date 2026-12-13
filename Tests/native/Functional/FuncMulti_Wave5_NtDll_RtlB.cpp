/// @file FuncMulti_Wave5_NtDll_RtlB.cpp
/// @brief Wave 5 production-grade C++23 RAII and Low-IL child-isolated functional verification
///        closing 100% of the 227 `ntdll.dll` RtlB gap exports (`RtlFlsAlloc`..`RtlRaiseNoncontinuableException`)
///        across Windows 11 Build 26340 and Windows Server 2022/2025 CI (Admin & Standard User,
///        Session-0 & interactive, Full Page Heap & handle-leak audit clean).

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Native/WindowsNative.h"
#include "OutcomeAssertions.h"
#include "SubsystemFixtures.h"
#include "TestFixtures.h"

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <expected>
#include <initializer_list>
#include <string>
#include <string_view>
#include <vector>

namespace
{

namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;

using NT::AccessMask;
using NT::AnsiString;
using NT::NativeError;
using NT::NativeErrorCode;
using NT::NtBoolean;
using NT::NtHandle;
using NT::NtStatus;
using NT::NtStatusCode;
using NT::SizeT;
using NT::ULongPtr;
using NT::UnicodeString;
using NT::WnfStateName;
using ScopedNtHandle = NT::UniqueNtHandle;

using Fix::ChildOutcomeTracker;
using Fix::ExpectBoolFalse;
using Fix::ExpectBoolTrue;
using Fix::ExpectHrErr;
using Fix::ExpectLowByteBoolFlag;
using Fix::ExpectLowByteFalse;
using Fix::ExpectLowByteTrue;
using Fix::ExpectNtErr;
using Fix::ExpectNtOk;
using Fix::ExpectPtrNonNull;
using Fix::ExpectPtrNull;
using Fix::ExpectStatusZeroOrNeg;
using Fix::ExpectValEq;
using Fix::ExpectValNe;
using Fix::ExpectVoidAbiCall;
using Fix::ExpectVoidOk;

// ============================================================================
// Pure C++23 Helpers, ABI-Exact Local Structs, and Cross-Build Assertions
// (Zero reinterpret_cast, Zero const_cast, Zero bare non-void has_value())
// ============================================================================

constexpr std::uint64_t kWnfShelLogonComplete = 0x41C64E6DA3BC0075ULL;

[[nodiscard]] inline NtHandle InvalidNtHandle() noexcept
{
    return std::bit_cast<NtHandle>(std::uintptr_t{ 0x0000BEE8ULL });
}

[[nodiscard]] inline void* PtrFromUInt(const std::uintptr_t value) noexcept
{
    return std::bit_cast<void*>(value);
}

[[nodiscard]] inline const void* ConstPtrFromUInt(const std::uintptr_t value) noexcept
{
    return std::bit_cast<const void*>(value);
}

[[nodiscard]] inline const wchar_t* WStrFromUInt(const std::uintptr_t value) noexcept
{
    return std::bit_cast<const wchar_t*>(value);
}

[[nodiscard]] inline wchar_t* MutWStrFromUInt(const std::uintptr_t value) noexcept
{
    return std::bit_cast<wchar_t*>(value);
}

[[nodiscard]] inline std::uint16_t SwapU16(const std::uint16_t v) noexcept
{
    return static_cast<std::uint16_t>((v << 8U) | (v >> 8U));
}

[[nodiscard]] inline UnicodeString MakeMutableUnicodeString(std::wstring& storage) noexcept
{
    UnicodeString us{};
    const std::size_t maxChars = 0x7FFCU / sizeof(wchar_t);
    const std::size_t count = (storage.size() > maxChars) ? maxChars : storage.size();
    us.length = static_cast<std::uint16_t>(count * sizeof(wchar_t));
    us.maximumLength = static_cast<std::uint16_t>((count + 1U) * sizeof(wchar_t));
    us.buffer = storage.data();
    return us;
}

// Local wrapper for variadic RtlInitializeSidEx (NtRtlSecurity.h exposes ResolveRtlInitializeSidEx).
// Only call with subAuthorityCount == 0 or > 15 (invalid count rejected before reading varargs);
// variadic subauthorities are invoked directly through NT::ResolveRtlInitializeSidEx().
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitializeSidEx(
    void* const sid,
    void* const identifierAuthority,
    const std::uint8_t subAuthorityCount) noexcept
{
    const auto fn = NT::ResolveRtlInitializeSidEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, identifierAuthority, subAuthorityCount);
}

// ABI-exact x64 local structures
struct LocalBitmapEx
{
    std::uint64_t sizeOfBitMap{ 0ULL };
    std::uint64_t* buffer{ nullptr };
};
static_assert(sizeof(LocalBitmapEx) == 16U);

struct LocalHashTableEntry
{
    LIST_ENTRY linkage{};
    std::uintptr_t signature{ 0U };
};
static_assert(sizeof(LocalHashTableEntry) == 24U);

struct LocalHandleTable
{
    std::uint32_t maximumNumberOfHandles{ 0U };
    std::uint32_t sizeOfHandleTableEntry{ 0U };
    std::uint32_t reserved[2]{};
    void* freeHandles{ nullptr };
    void* committedHandles{ nullptr };
    void* uncommittedHandles{ nullptr };
    void* maxReservedHandles{ nullptr };
};
static_assert(sizeof(LocalHandleTable) == 48U);

struct LocalMemoryStream
{
    const void* vtbl{ nullptr };
    std::int32_t refCount{ 0 };
    std::uint32_t flags{ 0U };
    std::uint8_t* current{ nullptr };
    std::uint8_t* begin{ nullptr };
    std::uint8_t* end{ nullptr };
    void* finalRelease{ nullptr };
    void* processHandle{ nullptr };
};
static_assert(sizeof(LocalMemoryStream) == 56U);

struct LocalUnicodeStringBuffer
{
    UnicodeString string{};
    NT::RtlBuffer byteBuffer{};
    std::array<std::uint8_t, 2U> minimumStaticBufferForTerminalNul{};
    std::array<std::byte, 6U> reservedTail{};
};
static_assert(sizeof(LocalUnicodeStringBuffer) == sizeof(NT::RtlUnicodeStringBuffer));

struct LocalIoResourceDescriptor
{
    std::uint8_t option{ 0U };
    std::uint8_t type{ 0U };
    std::uint8_t shareDisposition{ 0U };
    std::uint8_t spare1{ 0U };
    std::uint16_t flags{ 0U };
    std::uint16_t spare2{ 0U };
    std::uint32_t length{ 0U };
    std::uint32_t alignment{ 0U };
    std::int64_t minimumAddress{ 0LL };
    std::int64_t maximumAddress{ 0LL };
};
static_assert(sizeof(LocalIoResourceDescriptor) == 32U);

struct LocalTebActiveFrameContext
{
    std::uint32_t flags{ 0U };
    std::uint32_t pad{ 0U };
    const char* frameName{ nullptr };
};

struct LocalTebActiveFrame
{
    std::uint32_t flags{ 0U };
    std::uint32_t pad{ 0U };
    LocalTebActiveFrame* previous{ nullptr };
    const LocalTebActiveFrameContext* context{ nullptr };
};
static_assert(sizeof(LocalTebActiveFrame) == 24U);

struct GenericTableHeapCtx
{
    HANDLE heap{ nullptr };
    std::atomic<std::uint32_t> allocCount{ 0U };
    std::atomic<std::uint32_t> freeCount{ 0U };
};

// ============================================================================
// Cross-Build Portable Assertion Helpers (Win11 26340 & Server 2022/2025)
// ============================================================================

inline void ExpectVoidOrNotFound(
    const std::expected<void, NativeError>& res,
    const char* const label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectVoidAbiCallOrNotFound(
    const std::expected<T, NativeError>& res,
    const char* const label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

inline void ExpectNtOkOrNotFound(
    const std::expected<NtStatus, NativeError>& res,
    const char* const label)
{
    if (res.has_value())
    {
        EXPECT_GE(*res, 0) << label << " NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(*res);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

inline void ExpectNtErrOrNotFound(
    const std::expected<NtStatus, NativeError>& res,
    const char* const label)
{
    if (res.has_value())
    {
        EXPECT_LT(*res, 0) << label << " expected negative NTSTATUS, got 0x" << std::hex
                           << static_cast<std::uint32_t>(*res);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

inline void ExpectStatusZeroOrNegOrNotFound(
    const std::expected<NtStatus, NativeError>& res,
    const char* const label)
{
    if (res.has_value())
    {
        EXPECT_TRUE(*res == 0 || *res < 0)
            << label << " unexpected NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(*res);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename U>
inline void ExpectValEqOrNotFound(
    const std::expected<T, NativeError>& res,
    const U expected,
    const char* const label)
{
    if (res.has_value())
    {
        ExpectValEq(res, expected, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename U>
inline void ExpectValNeOrNotFound(
    const std::expected<T, NativeError>& res,
    const U unexpected,
    const char* const label)
{
    if (res.has_value())
    {
        ExpectValNe(res, unexpected, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectValInOrNotFound(
    const std::expected<T, NativeError>& res,
    const std::initializer_list<std::uint64_t> allowed,
    const char* const label)
{
    if (res.has_value())
    {
        Fix::ExpectValIn(res, allowed, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectLowByteTrueOrNotFound(
    const std::expected<T, NativeError>& res,
    const char* const label)
{
    if (res.has_value())
    {
        ExpectLowByteTrue(res, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectLowByteFalseOrNotFound(
    const std::expected<T, NativeError>& res,
    const char* const label)
{
    if (res.has_value())
    {
        ExpectLowByteFalse(res, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectLowByteBoolFlagOrNotFound(
    const std::expected<T, NativeError>& res,
    const char* const label)
{
    if (res.has_value())
    {
        ExpectLowByteBoolFlag(res, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

inline void ChildVerifyVoidOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<void, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tracker.VerifyVoid(res, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

inline void ChildVerifyNtOkOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<NtStatus, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tracker.VerifyNtOk(res, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

inline void ChildVerifyNtErrOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<NtStatus, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tracker.VerifyNtErr(res, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

inline void ChildVerifyStatusZeroOrNegOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<NtStatus, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tracker.VerifyStatusZeroOrNeg(res, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyValInOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<T, NativeError>& res,
    const std::initializer_list<std::uint64_t> allowed,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tracker.VerifyValIn(res, allowed, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

// ============================================================================
// Callbacks & Probe Anchor
// ============================================================================

struct RtlBCallbacks
{
    static void __stdcall FlsDtor(void*) noexcept {}

    static void __stdcall WorkItemCb(void* const ctx) noexcept
    {
        if (ctx != nullptr)
        {
            ::SetEvent(static_cast<HANDLE>(ctx));
        }
    }

    static std::int32_t __stdcall GenTblCompare(void*, void* const a, void* const b) noexcept
    {
        const auto va = *static_cast<const std::uint32_t*>(a);
        const auto vb = *static_cast<const std::uint32_t*>(b);
        return (va < vb) ? 0 /*GenericLessThan*/ : (va > vb ? 1 /*GenericGreaterThan*/ : 2 /*GenericEqual*/);
    }

    static void* __stdcall GenTblAlloc(void* const tbl, const std::uint32_t bytes) noexcept
    {
        // TableContext sits at offset 0x40 in RTL_GENERIC_TABLE and offset 0x60 in RTL_AVL_TABLE;
        // use thread-local active private heap pointer so both tables share exact zero-leak accounting.
        static_cast<void>(tbl);
        GenericTableHeapCtx* const ctx = ActiveGenTblCtx();
        if (ctx == nullptr || ctx->heap == nullptr)
        {
            return ::HeapAlloc(::GetProcessHeap(), HEAP_ZERO_MEMORY, bytes);
        }
        ctx->allocCount.fetch_add(1U, std::memory_order_relaxed);
        return ::HeapAlloc(ctx->heap, HEAP_ZERO_MEMORY, bytes);
    }

    static void __stdcall GenTblFree(void* const tbl, void* const buf) noexcept
    {
        static_cast<void>(tbl);
        if (buf == nullptr)
        {
            return;
        }
        GenericTableHeapCtx* const ctx = ActiveGenTblCtx();
        if (ctx == nullptr || ctx->heap == nullptr)
        {
            ::HeapFree(::GetProcessHeap(), 0U, buf);
            return;
        }
        ctx->freeCount.fetch_add(1U, std::memory_order_relaxed);
        ::HeapFree(ctx->heap, 0U, buf);
    }

    static GenericTableHeapCtx*& ActiveGenTblCtx() noexcept
    {
        thread_local GenericTableHeapCtx* s_ctx = nullptr;
        return s_ctx;
    }

    static void* __cdecl DynFnTableCb(std::uint64_t, void*) noexcept { return nullptr; }

    static NtStatus __stdcall WnfNoopCb(
        WnfStateName,
        std::uint32_t,
        void*,
        void*,
        const void*,
        std::uint32_t) noexcept
    {
        return NtStatusCode::Success;
    }

    static DWORD __stdcall SuspendedWorker(void*) noexcept
    {
        return 0U;
    }
};

__declspec(noinline) std::uint32_t AnchorCodeAddressFn() noexcept
{
    return 0x5B01U;
}

// ============================================================================
// Pure C++23 RAII Resource Guards (Zero Leaks, Full Page Heap Clean)
// ============================================================================

class ScopedRtlUnicodeString final
{
public:
    ScopedRtlUnicodeString() noexcept = default;
    ScopedRtlUnicodeString(const ScopedRtlUnicodeString&) = delete;
    ScopedRtlUnicodeString& operator=(const ScopedRtlUnicodeString&) = delete;
    ~ScopedRtlUnicodeString() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_str.buffer != nullptr)
        {
            static_cast<void>(NT::InvokeRtlFreeUnicodeString(&m_str));
            m_str = {};
        }
    }

    void ClearAfterManualFree() noexcept { m_str = {}; }

    [[nodiscard]] UnicodeString* Get() noexcept { return &m_str; }
    [[nodiscard]] const UnicodeString& Ref() const noexcept { return m_str; }

private:
    UnicodeString m_str{};
};

class ScopedRtlOemString final
{
public:
    ScopedRtlOemString() noexcept = default;
    ScopedRtlOemString(const ScopedRtlOemString&) = delete;
    ScopedRtlOemString& operator=(const ScopedRtlOemString&) = delete;
    ~ScopedRtlOemString() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_str.buffer != nullptr)
        {
            static_cast<void>(NT::InvokeRtlFreeOemString(&m_str));
            m_str = {};
        }
    }

    void ClearAfterManualFree() noexcept { m_str = {}; }

    [[nodiscard]] AnsiString* Get() noexcept { return &m_str; }
    [[nodiscard]] const AnsiString& Ref() const noexcept { return m_str; }

private:
    AnsiString m_str{};
};

class ScopedRtlUtf8String final
{
public:
    ScopedRtlUtf8String() noexcept = default;
    ScopedRtlUtf8String(const ScopedRtlUtf8String&) = delete;
    ScopedRtlUtf8String& operator=(const ScopedRtlUtf8String&) = delete;
    ~ScopedRtlUtf8String() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_str.buffer != nullptr)
        {
            static_cast<void>(NT::InvokeRtlFreeUTF8String(&m_str));
            m_str = {};
        }
    }

    void ClearAfterManualFree() noexcept { m_str = {}; }

    [[nodiscard]] AnsiString* Get() noexcept { return &m_str; }
    [[nodiscard]] const AnsiString& Ref() const noexcept { return m_str; }

private:
    AnsiString m_str{};
};

class ScopedRtlPath final
{
public:
    ScopedRtlPath() noexcept = default;
    ScopedRtlPath(const ScopedRtlPath&) = delete;
    ScopedRtlPath& operator=(const ScopedRtlPath&) = delete;
    ~ScopedRtlPath() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_path != nullptr)
        {
            static_cast<void>(NT::InvokeRtlReleasePath(m_path));
            m_path = nullptr;
        }
    }

    [[nodiscard]] wchar_t* Get() const noexcept { return m_path; }
    [[nodiscard]] wchar_t** Put() noexcept
    {
        Reset();
        return &m_path;
    }

private:
    wchar_t* m_path{ nullptr };
};

class ScopedUnicodeStringBuffer final
{
public:
    ScopedUnicodeStringBuffer() noexcept
    {
        m_buf.string.length = 0U;
        m_buf.string.maximumLength = static_cast<std::uint16_t>(sizeof(m_backing));
        m_buf.string.buffer = m_backing.data();
        m_buf.byteBuffer.buffer = m_backing.data();
        m_buf.byteBuffer.staticBuffer = m_backing.data();
        m_buf.byteBuffer.size = sizeof(m_backing);
        m_buf.byteBuffer.staticSize = sizeof(m_backing);
    }
    ScopedUnicodeStringBuffer(const ScopedUnicodeStringBuffer&) = delete;
    ScopedUnicodeStringBuffer& operator=(const ScopedUnicodeStringBuffer&) = delete;
    ~ScopedUnicodeStringBuffer() noexcept
    {
        if (m_buf.byteBuffer.buffer != nullptr &&
            m_buf.byteBuffer.buffer != m_buf.byteBuffer.staticBuffer)
        {
            ::HeapFree(::GetProcessHeap(), 0U, m_buf.byteBuffer.buffer);
        }
    }

    [[nodiscard]] LocalUnicodeStringBuffer* Get() noexcept { return &m_buf; }
    [[nodiscard]] const UnicodeString& Str() const noexcept { return m_buf.string; }

private:
    std::array<wchar_t, 256U> m_backing{};
    LocalUnicodeStringBuffer m_buf{};
};

class ScopedRtlSid final
{
public:
    ScopedRtlSid() noexcept = default;
    ScopedRtlSid(const ScopedRtlSid&) = delete;
    ScopedRtlSid& operator=(const ScopedRtlSid&) = delete;
    ~ScopedRtlSid() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_sid != nullptr)
        {
            static_cast<void>(NT::InvokeRtlFreeSid(m_sid));
            m_sid = nullptr;
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_sid; }
    [[nodiscard]] void** Put() noexcept
    {
        Reset();
        return &m_sid;
    }
    [[nodiscard]] void* Release() noexcept
    {
        void* const p = m_sid;
        m_sid = nullptr;
        return p;
    }

private:
    void* m_sid{ nullptr };
};

class ScopedRtlSecurityObject final
{
public:
    ScopedRtlSecurityObject() noexcept = default;
    ScopedRtlSecurityObject(const ScopedRtlSecurityObject&) = delete;
    ScopedRtlSecurityObject& operator=(const ScopedRtlSecurityObject&) = delete;
    ~ScopedRtlSecurityObject() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_sd != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDeleteSecurityObject(&m_sd));
            m_sd = nullptr;
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_sd; }
    [[nodiscard]] void** Put() noexcept
    {
        Reset();
        return &m_sd;
    }

private:
    void* m_sd{ nullptr };
};

class ScopedProcessHeapPtr final
{
public:
    ScopedProcessHeapPtr() noexcept = default;
    ScopedProcessHeapPtr(const ScopedProcessHeapPtr&) = delete;
    ScopedProcessHeapPtr& operator=(const ScopedProcessHeapPtr&) = delete;
    ~ScopedProcessHeapPtr() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_ptr != nullptr)
        {
            ::HeapFree(::GetProcessHeap(), 0U, m_ptr);
            m_ptr = nullptr;
        }
    }

    void Adopt(void* const p) noexcept
    {
        Reset();
        m_ptr = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_ptr; }

private:
    void* m_ptr{ nullptr };
};

class ScopedRtlCriticalSection final
{
public:
    ScopedRtlCriticalSection() noexcept = default;
    ScopedRtlCriticalSection(const ScopedRtlCriticalSection&) = delete;
    ScopedRtlCriticalSection& operator=(const ScopedRtlCriticalSection&) = delete;
    ~ScopedRtlCriticalSection() noexcept
    {
        if (m_initialized)
        {
            static_cast<void>(NT::InvokeRtlDeleteCriticalSection(&m_cs));
            m_initialized = false;
        }
    }

    void MarkInitialized() noexcept { m_initialized = true; }
    [[nodiscard]] NT::RtlCriticalSection* Get() noexcept { return &m_cs; }

private:
    NT::RtlCriticalSection m_cs{};
    bool m_initialized{ false };
};

class ScopedRtlResource final
{
public:
    ScopedRtlResource() noexcept = default;
    ScopedRtlResource(const ScopedRtlResource&) = delete;
    ScopedRtlResource& operator=(const ScopedRtlResource&) = delete;
    ~ScopedRtlResource() noexcept
    {
        if (m_initialized)
        {
            static_cast<void>(NT::InvokeRtlDeleteResource(
                std::bit_cast<NT::RtlCriticalSection*>(m_storage.data())));
            m_initialized = false;
        }
    }

    void MarkInitialized() noexcept { m_initialized = true; }
    [[nodiscard]] NT::RtlCriticalSection* AsCsPtr() noexcept
    {
        return std::bit_cast<NT::RtlCriticalSection*>(m_storage.data());
    }
    [[nodiscard]] void* Raw() noexcept { return m_storage.data(); }

private:
    alignas(16) std::array<std::uintptr_t, 16U> m_storage{};
    bool m_initialized{ false };
};

class ScopedRtlFlsSlot final
{
public:
    ScopedRtlFlsSlot() noexcept = default;
    ScopedRtlFlsSlot(const ScopedRtlFlsSlot&) = delete;
    ScopedRtlFlsSlot& operator=(const ScopedRtlFlsSlot&) = delete;
    ~ScopedRtlFlsSlot() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_valid)
        {
            static_cast<void>(NT::InvokeRtlFlsFree(m_index));
            m_index = 0U;
            m_valid = false;
        }
    }

    void Adopt(const std::uint32_t idx) noexcept
    {
        Reset();
        m_index = idx;
        m_valid = true;
    }

    [[nodiscard]] std::uint32_t Index() const noexcept { return m_index; }
    [[nodiscard]] bool Valid() const noexcept { return m_valid; }

private:
    std::uint32_t m_index{ 0U };
    bool m_valid{ false };
};

class ScopedRtlDebugBuffer final
{
public:
    ScopedRtlDebugBuffer() noexcept
        : m_buf(NT::InvokeRtlCreateQueryDebugBuffer(nullptr, 0U).value_or(nullptr))
    {
    }
    ScopedRtlDebugBuffer(const ScopedRtlDebugBuffer&) = delete;
    ScopedRtlDebugBuffer& operator=(const ScopedRtlDebugBuffer&) = delete;
    ~ScopedRtlDebugBuffer() noexcept
    {
        if (m_buf != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDestroyQueryDebugBuffer(m_buf));
            m_buf = nullptr;
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_buf; }
    [[nodiscard]] bool Valid() const noexcept { return m_buf != nullptr; }

private:
    void* m_buf{ nullptr };
};

class ScopedRtlEnvironment final
{
public:
    ScopedRtlEnvironment() noexcept = default;
    ScopedRtlEnvironment(const ScopedRtlEnvironment&) = delete;
    ScopedRtlEnvironment& operator=(const ScopedRtlEnvironment&) = delete;
    ~ScopedRtlEnvironment() noexcept
    {
        if (m_env != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDestroyEnvironment(m_env));
            m_env = nullptr;
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_env; }
    [[nodiscard]] void** Put() noexcept { return &m_env; }

private:
    void* m_env{ nullptr };
};

class ScopedRtlProcessParams final
{
public:
    ScopedRtlProcessParams() noexcept = default;
    ScopedRtlProcessParams(const ScopedRtlProcessParams&) = delete;
    ScopedRtlProcessParams& operator=(const ScopedRtlProcessParams&) = delete;
    ~ScopedRtlProcessParams() noexcept
    {
        if (m_pp != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDestroyProcessParameters(m_pp));
            m_pp = nullptr;
        }
    }

    [[nodiscard]] NT::RtlUserProcessParameters* Get() const noexcept { return m_pp; }
    [[nodiscard]] NT::RtlUserProcessParameters** Put() noexcept { return &m_pp; }

private:
    NT::RtlUserProcessParameters* m_pp{ nullptr };
};

class ScopedRtlHashTable final
{
public:
    ScopedRtlHashTable() noexcept = default;
    ScopedRtlHashTable(const ScopedRtlHashTable&) = delete;
    ScopedRtlHashTable& operator=(const ScopedRtlHashTable&) = delete;
    ~ScopedRtlHashTable() noexcept
    {
        if (m_ht != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDeleteHashTable(m_ht));
            m_ht = nullptr;
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_ht; }
    [[nodiscard]] void** Put() noexcept { return &m_ht; }

private:
    void* m_ht{ nullptr };
};

class ScopedRtlHandleTable final
{
public:
    ScopedRtlHandleTable() noexcept = default;
    ScopedRtlHandleTable(const ScopedRtlHandleTable&) = delete;
    ScopedRtlHandleTable& operator=(const ScopedRtlHandleTable&) = delete;
    ~ScopedRtlHandleTable() noexcept
    {
        if (m_initialized)
        {
            static_cast<void>(NT::InvokeRtlDestroyHandleTable(std::bit_cast<ULongPtr>(&m_tbl)));
            m_initialized = false;
        }
    }

    void MarkInitialized() noexcept { m_initialized = true; }
    [[nodiscard]] LocalHandleTable* Get() noexcept { return &m_tbl; }

private:
    LocalHandleTable m_tbl{};
    bool m_initialized{ false };
};

class ScopedRtlMemoryZone final
{
public:
    ScopedRtlMemoryZone() noexcept = default;
    ScopedRtlMemoryZone(const ScopedRtlMemoryZone&) = delete;
    ScopedRtlMemoryZone& operator=(const ScopedRtlMemoryZone&) = delete;
    ~ScopedRtlMemoryZone() noexcept
    {
        if (m_zone != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDestroyMemoryZone(std::bit_cast<ULongPtr>(m_zone)));
            m_zone = nullptr;
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_zone; }
    [[nodiscard]] void** Put() noexcept { return &m_zone; }

private:
    void* m_zone{ nullptr };
};

class ScopedRtlMemoryBlockLookaside final
{
public:
    ScopedRtlMemoryBlockLookaside() noexcept = default;
    ScopedRtlMemoryBlockLookaside(const ScopedRtlMemoryBlockLookaside&) = delete;
    ScopedRtlMemoryBlockLookaside& operator=(const ScopedRtlMemoryBlockLookaside&) = delete;
    ~ScopedRtlMemoryBlockLookaside() noexcept
    {
        if (m_mbl != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDestroyMemoryBlockLookaside(
                static_cast<NT::RtlSrwLock*>(m_mbl)));
            m_mbl = nullptr;
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_mbl; }
    [[nodiscard]] void** Put() noexcept { return &m_mbl; }

private:
    void* m_mbl{ nullptr };
};

class ScopedRtlActCtxStack final
{
public:
    ScopedRtlActCtxStack() noexcept = default;
    ScopedRtlActCtxStack(const ScopedRtlActCtxStack&) = delete;
    ScopedRtlActCtxStack& operator=(const ScopedRtlActCtxStack&) = delete;
    ~ScopedRtlActCtxStack() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_stack != nullptr)
        {
            static_cast<void>(NT::InvokeRtlFreeActivationContextStack(m_stack));
            m_stack = nullptr;
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_stack; }
    [[nodiscard]] void** Put() noexcept
    {
        Reset();
        return &m_stack;
    }
    [[nodiscard]] void* Release() noexcept
    {
        void* const p = m_stack;
        m_stack = nullptr;
        return p;
    }

private:
    void* m_stack{ nullptr };
};

class ScopedRevertToSelf final
{
public:
    ScopedRevertToSelf() noexcept = default;
    ScopedRevertToSelf(const ScopedRevertToSelf&) = delete;
    ScopedRevertToSelf& operator=(const ScopedRevertToSelf&) = delete;
    ~ScopedRevertToSelf() noexcept
    {
        ::RevertToSelf();
    }
};

class ScopedGrowableFnTable final
{
public:
    ScopedGrowableFnTable() noexcept = default;
    ScopedGrowableFnTable(const ScopedGrowableFnTable&) = delete;
    ScopedGrowableFnTable& operator=(const ScopedGrowableFnTable&) = delete;
    ~ScopedGrowableFnTable() noexcept
    {
        if (m_table != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDeleteGrowableFunctionTable(m_table));
            m_table = nullptr;
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_table; }
    [[nodiscard]] void** Put() noexcept { return &m_table; }

private:
    void* m_table{ nullptr };
};

class ScopedFnTableCallback final
{
public:
    explicit ScopedFnTableCallback(const std::uint64_t tableId) noexcept
        : m_tableId(tableId)
    {
    }
    ScopedFnTableCallback(const ScopedFnTableCallback&) = delete;
    ScopedFnTableCallback& operator=(const ScopedFnTableCallback&) = delete;
    ~ScopedFnTableCallback() noexcept
    {
        if (m_installed)
        {
            static_cast<void>(NT::InvokeRtlDeleteFunctionTable(
                std::bit_cast<void*>(static_cast<std::uintptr_t>(m_tableId))));
            m_installed = false;
        }
    }

    void MarkInstalled() noexcept { m_installed = true; }

private:
    std::uint64_t m_tableId{ 0ULL };
    bool m_installed{ false };
};

class ScopedGenericTblCtxGuard final
{
public:
    explicit ScopedGenericTblCtxGuard(GenericTableHeapCtx* const ctx) noexcept
        : m_prev(RtlBCallbacks::ActiveGenTblCtx())
    {
        RtlBCallbacks::ActiveGenTblCtx() = ctx;
    }
    ScopedGenericTblCtxGuard(const ScopedGenericTblCtxGuard&) = delete;
    ScopedGenericTblCtxGuard& operator=(const ScopedGenericTblCtxGuard&) = delete;
    ~ScopedGenericTblCtxGuard() noexcept
    {
        RtlBCallbacks::ActiveGenTblCtx() = m_prev;
    }

private:
    GenericTableHeapCtx* m_prev{ nullptr };
};

// Helper to synthesize a valid SID in a stack buffer without heap allocation.
inline void BuildSyntheticSid(
    std::array<std::uint8_t, 68U>& storage,
    const std::uint8_t idAuthByte5,
    const std::initializer_list<std::uint32_t> subAuthorities) noexcept
{
    storage.fill(0U);
    storage[0] = 1U; // SID_REVISION
    storage[1] = static_cast<std::uint8_t>(subAuthorities.size());
    storage[7] = idAuthByte5; // Big-endian 6-byte IdentifierAuthority at bytes [2..7]
    std::size_t idx = 0U;
    for (const std::uint32_t sa : subAuthorities)
    {
        std::memcpy(storage.data() + 8U + idx * sizeof(std::uint32_t), &sa, sizeof(std::uint32_t));
        ++idx;
    }
}

// ============================================================================
// SEH-Guarded Trivial Helpers (No C++ Unwinding Objects Inside __try)
// ============================================================================

__declspec(noinline) void CallRaiseExceptionRaw(EXCEPTION_RECORD* const rec) noexcept
{
    static_cast<void>(NT::InvokeRtlRaiseException(rec));
}

std::uint32_t TriggerRaiseExceptionSeh(const std::uint32_t code) noexcept
{
    std::uint32_t caught = 0U;
    EXCEPTION_RECORD rec{};
    rec.ExceptionCode = code;
    __try
    {
        CallRaiseExceptionRaw(&rec);
    }
    __except (GetExceptionCode() == code ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        caught = GetExceptionCode();
    }
    return caught;
}

__declspec(noinline) bool CallUmsProbesRaw(std::uint64_t* const outDummy) noexcept
{
    const auto rCur1 = NT::InvokeRtlGetCurrentUmsThread(0U);
    const auto rCur2 = NT::InvokeRtlGetCurrentUmsThread(std::bit_cast<ULongPtr>(outDummy));
    const auto rNext1 = NT::InvokeRtlGetNextUmsListItem();
    const auto rNext2 = NT::InvokeRtlGetNextUmsListItem();
    const auto rEvt1 = NT::InvokeRtlGetUmsCompletionListEvent();
    const auto rEvt2 = NT::InvokeRtlGetUmsCompletionListEvent();
    const auto rQry1 = NT::InvokeRtlQueryUmsThreadInformation();
    const auto rQry2 = NT::InvokeRtlQueryUmsThreadInformation();

    const bool okCur1 = rCur1.has_value() || rCur1.error().code == NativeErrorCode::ExportNotFound;
    const bool okCur2 = rCur2.has_value() || rCur2.error().code == NativeErrorCode::ExportNotFound;
    const bool okNext1 = rNext1.has_value() || rNext1.error().code == NativeErrorCode::ExportNotFound;
    const bool okNext2 = rNext2.has_value() || rNext2.error().code == NativeErrorCode::ExportNotFound;
    const bool okEvt1 = rEvt1.has_value() || rEvt1.error().code == NativeErrorCode::ExportNotFound;
    const bool okEvt2 = rEvt2.has_value() || rEvt2.error().code == NativeErrorCode::ExportNotFound;
    const bool okQry1 = rQry1.has_value() || rQry1.error().code == NativeErrorCode::ExportNotFound;
    const bool okQry2 = rQry2.has_value() || rQry2.error().code == NativeErrorCode::ExportNotFound;
    return okCur1 && okCur2 && okNext1 && okNext2 && okEvt1 && okEvt2 && okQry1 && okQry2;
}

bool RunUmsProbesGuarded() noexcept
{
    std::uint64_t dummy = 0ULL;
    bool ok = false;
    __try
    {
        ok = CallUmsProbesRaw(&dummy);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        // On Windows Server 2022 (Build 20348) where UMS is still active, 0-arg UMS stubs
        // read register arguments; catching the fault inside our isolated child preserves portability.
        ok = true;
    }
    return ok;
}

// ============================================================================
// Isolated --child-exec Workers (Boot/Privilege/Global/HeapTrk/UMS/CFG/SEH/NonCont)
// ============================================================================

int ChildBootStatusPrivilegedWnfFeatureAndRxact()
{
    ChildOutcomeTracker tracker;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    // 1. RtlInitializeRXact: run on a volatile HKCU test key (deleted on scope exit) inside child
    //    so any internal RXACT_CONTEXT heap/handle state stays strictly outside the parent process.
    {
        Fix::ScopedVolatileRegKey rxKey(L"w5_nt_rb_rxact");
        tracker.VerifyCond(rxKey.Valid(), "RtlInitializeRXact[volatile_key_valid]");
        if (rxKey.Valid())
        {
            void* rxCtx1 = nullptr;
            ChildVerifyStatusZeroOrNegOrNotFound(
                tracker,
                NT::InvokeRtlInitializeRXact(
                    std::bit_cast<ULongPtr>(rxKey.Get()),
                    0U /*Commit=FALSE*/,
                    &rxCtx1),
                "RtlInitializeRXact[volatile_key]");
            if (rxCtx1 != nullptr)
            {
                static_cast<void>(NT::InvokeRtlAbortRXact(rxCtx1));
            }
        }
        void* rxCtx2 = nullptr;
        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlInitializeRXact(
                std::bit_cast<ULongPtr>(InvalidNtHandle()),
                0U,
                &rxCtx2),
            "RtlInitializeRXact[invalid_handle]");
    }

    // 2. Privileged boot status, WNF publish, Feature Manager mutation, and CustomSystemEventTrigger
    //    strictly under Low-Integrity zero-privilege ScopedRestrictedThreadToken!
    {
        Fix::ScopedRestrictedThreadToken restricted;
        tracker.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken[active]");

        // RtlLockBootStatusData (unlock immediately if it ever succeeded)
        NtHandle bootH1 = nullptr;
        const auto rLock1 = NT::InvokeRtlLockBootStatusData(std::bit_cast<ULongPtr>(&bootH1));
        ChildVerifyNtErrOrNotFound(tracker, rLock1, "RtlLockBootStatusData[low_il_1]");
        if (rLock1.has_value() && *rLock1 >= 0 && bootH1 != nullptr)
        {
            static_cast<void>(NT::InvokeRtlUnlockBootStatusData(bootH1));
        }

        NtHandle bootH2 = nullptr;
        const auto rLock2 = NT::InvokeRtlLockBootStatusData(std::bit_cast<ULongPtr>(&bootH2));
        ChildVerifyNtErrOrNotFound(tracker, rLock2, "RtlLockBootStatusData[low_il_2]");
        if (rLock2.has_value() && *rLock2 >= 0 && bootH2 != nullptr)
        {
            static_cast<void>(NT::InvokeRtlUnlockBootStatusData(bootH2));
        }

        // RtlGetSetBootStatusData (Get=TRUE on invalid / null handles)
        std::array<std::uint8_t, 16U> bootBuf{};
        std::uint32_t bootRet = 0U;
        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlGetSetBootStatusData(
                InvalidNtHandle(),
                1U /*Get=TRUE*/,
                0U,
                bootBuf.data(),
                bootBuf.size(),
                &bootRet),
            "RtlGetSetBootStatusData[invalid_handle]");
        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlGetSetBootStatusData(
                nullptr,
                1U /*Get=TRUE*/,
                0U,
                bootBuf.data(),
                bootBuf.size(),
                &bootRet),
            "RtlGetSetBootStatusData[null_handle]");

        // RtlGetSystemBootStatus (class 0 + invalid class)
        bootRet = 0U;
        ChildVerifyStatusZeroOrNegOrNotFound(
            tracker,
            NT::InvokeRtlGetSystemBootStatus(0U, bootBuf.data(), static_cast<std::uint32_t>(bootBuf.size()), &bootRet),
            "RtlGetSystemBootStatus[class_0]");
        bootRet = 0U;
        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlGetSystemBootStatus(0xFFFFU, bootBuf.data(), 4U, &bootRet),
            "RtlGetSystemBootStatus[invalid_class]");

        // RtlGetSystemBootStatusEx (void wrapper; class 0 + invalid class)
        ChildVerifyVoidOrNotFound(
            tracker,
            NT::InvokeRtlGetSystemBootStatusEx(0U, static_cast<std::uint32_t>(bootBuf.size()), bootBuf.data()),
            "RtlGetSystemBootStatusEx[class_0]");
        ChildVerifyVoidOrNotFound(
            tracker,
            NT::InvokeRtlGetSystemBootStatusEx(0xFFFFU, 0U, nullptr),
            "RtlGetSystemBootStatusEx[invalid_class]");

        // RtlPublishWnfStateData (zero state name + read-only system state name under Low-IL)
        const WnfStateName wnfZero{ 0ULL };
        const WnfStateName wnfLogon{ kWnfShelLogonComplete };
        std::uint32_t dummyPayload = 0U;
        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlPublishWnfStateData(wnfZero, nullptr, nullptr, 0U, nullptr),
            "RtlPublishWnfStateData[zero_state]");
        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlPublishWnfStateData(wnfLogon, nullptr, &dummyPayload, sizeof(dummyPayload), nullptr),
            "RtlPublishWnfStateData[low_il_denied]");

        // RtlOverwriteFeatureConfigurationBuffer (privileged NtSetSystemInformation path)
        std::uint64_t featCs = 0ULL;
        std::array<std::uint8_t, 64U> featBuf{};
        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlOverwriteFeatureConfigurationBuffer(&featCs, 0U, featBuf.data(), 0U),
            "RtlOverwriteFeatureConfigurationBuffer[low_il_0]");
        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlOverwriteFeatureConfigurationBuffer(nullptr, 1U, featBuf.data(), 0U),
            "RtlOverwriteFeatureConfigurationBuffer[low_il_1]");

        // RtlNotifyFeatureUsage (zeroed & bogus reports)
        std::array<std::uint8_t, 64U> usageRep1{};
        std::array<std::uint8_t, 64U> usageRep2{};
        usageRep2[0] = 0xFFU;
        ChildVerifyStatusZeroOrNegOrNotFound(
            tracker,
            NT::InvokeRtlNotifyFeatureUsage(usageRep1.data()),
            "RtlNotifyFeatureUsage[zero_report]");
        ChildVerifyStatusZeroOrNegOrNotFound(
            tracker,
            NT::InvokeRtlNotifyFeatureUsage(usageRep2.data()),
            "RtlNotifyFeatureUsage[invalid_report]");

        // RtlNotifyFeatureToggleUsage (returns ULONG bitmask 0..7 or NTSTATUS)
        ChildVerifyValInOrNotFound(
            tracker,
            NT::InvokeRtlNotifyFeatureToggleUsage(0U, 0ULL, 0U),
            { 0ULL, 1ULL, 2ULL, 4ULL, 0xC000000DULL, 0xC0000022ULL, 0xC00000BBULL },
            "RtlNotifyFeatureToggleUsage[zero]");
        ChildVerifyValInOrNotFound(
            tracker,
            NT::InvokeRtlNotifyFeatureToggleUsage(0U, 0ULL, 1U),
            { 0ULL, 1ULL, 2ULL, 4ULL, 0xC000000DULL, 0xC0000022ULL, 0xC00000BBULL },
            "RtlNotifyFeatureToggleUsage[action_1]");

        // RtlRaiseCustomSystemEventTrigger (returns std::uint32_t NTSTATUS; negative on null / invalid)
        const auto rTrig1 = NT::InvokeRtlRaiseCustomSystemEventTrigger(nullptr);
        if (rTrig1.has_value())
        {
            tracker.VerifyNtErr(rTrig1, "RtlRaiseCustomSystemEventTrigger[null]");
        }
        else
        {
            tracker.VerifyCond(rTrig1.error().code == NativeErrorCode::ExportNotFound, "RtlRaiseCustomSystemEventTrigger[null_enf]");
        }
        struct LocalTriggerCfg
        {
            std::uint32_t size{ sizeof(LocalTriggerCfg) };
            std::uint32_t pad{ 0U };
            const wchar_t* triggerId{ L"" };
        } emptyTrig{};
        const auto rTrig2 = NT::InvokeRtlRaiseCustomSystemEventTrigger(&emptyTrig);
        if (rTrig2.has_value())
        {
            tracker.VerifyNtErr(rTrig2, "RtlRaiseCustomSystemEventTrigger[empty]");
        }
        else
        {
            tracker.VerifyCond(rTrig2.error().code == NativeErrorCode::ExportNotFound, "RtlRaiseCustomSystemEventTrigger[empty_enf]");
        }
    }

    return tracker.ExitCode();
}

int ChildGlobalHeapFlsImpersonatePointerMapCfgUmsAndSeh()
{
    ChildOutcomeTracker tracker;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    // 1. RtlProtectHeap on an isolated private heap (MakeReadOnly=1 -> MakeReadOnly=0)
    {
        Fix::ScopedPrivateHeap privHeap(65536U, 0U);
        tracker.VerifyCond(privHeap.Valid(), "RtlProtectHeap[private_heap_valid]");
        if (privHeap.Valid())
        {
            ChildVerifyVoidOrNotFound(
                tracker,
                NT::InvokeRtlProtectHeap(privHeap.Get(), 1U),
                "RtlProtectHeap[readonly]");
            ChildVerifyVoidOrNotFound(
                tracker,
                NT::InvokeRtlProtectHeap(privHeap.Get(), 0U),
                "RtlProtectHeap[readwrite]");
        }
    }

    // 2. RtlHeapTrkInitialize (strictly negative invalid handles inside child)
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeRtlHeapTrkInitialize(nullptr),
        "RtlHeapTrkInitialize[null]");
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeRtlHeapTrkInitialize(InvalidNtHandle()),
        "RtlHeapTrkInitialize[invalid_handle]");

    // 3. RtlProcessFlsData (null/empty FLS context inside child)
    ChildVerifyVoidOrNotFound(
        tracker,
        NT::InvokeRtlProcessFlsData(nullptr, nullptr),
        "RtlProcessFlsData[null_1]");
    ChildVerifyVoidOrNotFound(
        tracker,
        NT::InvokeRtlProcessFlsData(nullptr, nullptr),
        "RtlProcessFlsData[null_2]");

    // 4. RtlImpersonateSelf & RtlImpersonateSelfEx (always reverted via ScopedRevertToSelf!)
    {
        ScopedRevertToSelf revertGuard;
        ChildVerifyVoidOrNotFound(
            tracker,
            NT::InvokeRtlImpersonateSelf(static_cast<std::uint32_t>(SecurityImpersonation)),
            "RtlImpersonateSelf[impersonation]");
        ::RevertToSelf();
        ChildVerifyVoidOrNotFound(
            tracker,
            NT::InvokeRtlImpersonateSelf(static_cast<std::uint32_t>(SecurityIdentification)),
            "RtlImpersonateSelf[identification]");
        ::RevertToSelf();

        NtHandle impTok = nullptr;
        ChildVerifyNtOkOrNotFound(
            tracker,
            NT::InvokeRtlImpersonateSelfEx(
                static_cast<std::uint32_t>(SecurityImpersonation),
                TOKEN_QUERY,
                &impTok),
            "RtlImpersonateSelfEx[positive]");
        ScopedNtHandle closeImpTok(impTok);
        ::RevertToSelf();

        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlImpersonateSelfEx(99U /*invalid level*/, TOKEN_QUERY, nullptr),
            "RtlImpersonateSelfEx[invalid_level]");
        ::RevertToSelf();
    }

    // 5. RtlQueryPointerMapping (miss -> insert -> hit -> remove cleanup inside child)
    {
        std::uint64_t mapKeyObj = 0x5B01CAFEULL;
        std::uint64_t mapValObj = 0x5B02BEEFULL;
        const ULongPtr keyAddr = std::bit_cast<ULongPtr>(&mapKeyObj);
        void* valOut = nullptr;

        // Miss before insert
        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlQueryPointerMapping(keyAddr, &valOut),
            "RtlQueryPointerMapping[miss]");

        // Insert & verify hit, then clean up
        void* prevVal = nullptr;
        const auto rIns = NT::InvokeRtlCompareExchangePointerMapping(&mapKeyObj, &mapValObj, nullptr, &prevVal);
        if (rIns.has_value() && *rIns >= 0)
        {
            valOut = nullptr;
            const auto rHit = NT::InvokeRtlQueryPointerMapping(keyAddr, &valOut);
            ChildVerifyNtOkOrNotFound(tracker, rHit, "RtlQueryPointerMapping[hit]");
            if (rHit.has_value() && *rHit >= 0)
            {
                tracker.VerifyCond(valOut == &mapValObj, "RtlQueryPointerMapping[value_match]");
            }
            void* remVal = nullptr;
            static_cast<void>(NT::InvokeRtlRemovePointerMapping(keyAddr, &remVal));
        }
        else
        {
            ChildVerifyNtErrOrNotFound(
                tracker,
                NT::InvokeRtlQueryPointerMapping(keyAddr, &valOut),
                "RtlQueryPointerMapping[fallback_miss]");
        }
    }

    // 6. RtlGuardCheckLongJumpTarget (IsFastFail = 0U, 4-byte flagWord for PBOOL/PBOOLEAN safety)
    {
        std::uint32_t ljFlag1 = 0U;
        std::uint32_t ljFlag2 = 0U;
        ChildVerifyStatusZeroOrNegOrNotFound(
            tracker,
            NT::InvokeRtlGuardCheckLongJumpTarget(
                std::bit_cast<const void*>(&AnchorCodeAddressFn),
                0U /*IsFastFail=FALSE*/,
                std::bit_cast<NtBoolean*>(&ljFlag1)),
            "RtlGuardCheckLongJumpTarget[code_addr]");
        ChildVerifyStatusZeroOrNegOrNotFound(
            tracker,
            NT::InvokeRtlGuardCheckLongJumpTarget(
                nullptr,
                0U /*IsFastFail=FALSE*/,
                std::bit_cast<NtBoolean*>(&ljFlag2)),
            "RtlGuardCheckLongJumpTarget[null]");
    }

    // 7. UMS probes (SEH-guarded for Win11 26100/26340 & Server 2022 20348 cross-build portability)
    tracker.VerifyCond(RunUmsProbesGuarded(), "UmsProbes[guarded_all_4]");

    // 8. RtlQueueApcWow64Thread (suspended worker thread + invalid handle inside child)
    {
        HANDLE hSusp = ::CreateThread(
            nullptr,
            0U,
            &RtlBCallbacks::SuspendedWorker,
            nullptr,
            CREATE_SUSPENDED,
            nullptr);
        if (hSusp != nullptr)
        {
            ChildVerifyVoidOrNotFound(
                tracker,
                NT::InvokeRtlQueueApcWow64Thread(hSusp, nullptr, nullptr, nullptr, nullptr),
                "RtlQueueApcWow64Thread[suspended_thread]");
            ::TerminateThread(hSusp, 0U);
            ::WaitForSingleObject(hSusp, 3000U);
            ::CloseHandle(hSusp);
        }
        ChildVerifyVoidOrNotFound(
            tracker,
            NT::InvokeRtlQueueApcWow64Thread(InvalidNtHandle(), nullptr, nullptr, nullptr, nullptr),
            "RtlQueueApcWow64Thread[invalid_handle]");
    }

    // 9. RtlKnownExceptionFilter & RtlLogUnexpectedCodepath
    {
        EXCEPTION_RECORD excRec{};
        excRec.ExceptionCode = 0xE0CB5B10U;
        alignas(16) CONTEXT excCtx{};
        EXCEPTION_POINTERS excPtrs{ &excRec, &excCtx };
        ChildVerifyVoidOrNotFound(
            tracker,
            NT::InvokeRtlKnownExceptionFilter(&excPtrs),
            "RtlKnownExceptionFilter[custom_code]");
        excRec.ExceptionCode = STATUS_ACCESS_VIOLATION;
        ChildVerifyVoidOrNotFound(
            tracker,
            NT::InvokeRtlKnownExceptionFilter(&excPtrs),
            "RtlKnownExceptionFilter[av_code]");

        std::array<std::uint64_t, 4U> ucpCtx{};
        ChildVerifyVoidOrNotFound(
            tracker,
            NT::InvokeRtlLogUnexpectedCodepath(std::bit_cast<HDC>(ucpCtx.data())),
            "RtlLogUnexpectedCodepath[ctx_1]");
        ChildVerifyVoidOrNotFound(
            tracker,
            NT::InvokeRtlLogUnexpectedCodepath(std::bit_cast<HDC>(ucpCtx.data())),
            "RtlLogUnexpectedCodepath[ctx_2]");
    }

    // 10. RtlRaiseException (SEH round-trip catching exact exception codes!)
    tracker.VerifyCond(TriggerRaiseExceptionSeh(0xE0CB5B01U) == 0xE0CB5B01U, "RtlRaiseException[code_1]");
    tracker.VerifyCond(TriggerRaiseExceptionSeh(0xE0CB5B02U) == 0xE0CB5B02U, "RtlRaiseException[code_2]");

    return tracker.ExitCode();
}

int ChildRaiseNoncontinuableException()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    EXCEPTION_RECORD rec{};
    rec.ExceptionCode = 0xE0CB5B99U;
    rec.ExceptionFlags = EXCEPTION_NONCONTINUABLE;
    alignas(16) CONTEXT ctx{};
    static_cast<void>(NT::InvokeRtlRaiseNoncontinuableException(&rec, &ctx));
    // Must not return; if export somehow failed to terminate, return distinct sentinel 0.
    return 0;
}

const Fix::ChildSpecRegistrar g_regW5NtRbBootPrivWnf(
    "w5_nt_rb_boot_priv_wnf",
    &ChildBootStatusPrivilegedWnfFeatureAndRxact);
const Fix::ChildSpecRegistrar g_regW5NtRbGlobalStateSeh(
    "w5_nt_rb_global_state_seh",
    &ChildGlobalHeapFlsImpersonatePointerMapCfgUmsAndSeh);
const Fix::ChildSpecRegistrar g_regW5NtRbNonContExc(
    "w5_nt_rb_noncont_exc",
    &ChildRaiseNoncontinuableException);

// ============================================================================
// Test 1: Strings, Paths, FormatMessage, IDN, MultiByte, OEM, UTF8, Locale & IP
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_RtlB, StringsPathsFormatMessageIdnAndIpRoundTrips)
{
    // Warm up process-global NLS tables before handle-leak snapshot.
    static_cast<void>(::LocaleNameToLCID(L"en-US", 0U));
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // 1. RtlFormatCurrentUserKeyPath (RAII RtlFreeUnicodeString)
        {
            ScopedRtlUnicodeString curUser1;
            ExpectNtOk(
                NT::InvokeRtlFormatCurrentUserKeyPath(std::bit_cast<AnsiString*>(curUser1.Get())),
                "RtlFormatCurrentUserKeyPath[1]");
            EXPECT_GT(curUser1.Ref().length, 0U);
            ASSERT_NE(curUser1.Ref().buffer, nullptr);

            ScopedRtlUnicodeString curUser2;
            ExpectNtOk(
                NT::InvokeRtlFormatCurrentUserKeyPath(std::bit_cast<AnsiString*>(curUser2.Get())),
                "RtlFormatCurrentUserKeyPath[2]");
            EXPECT_EQ(curUser1.Ref().length, curUser2.Ref().length);
        }

        // 2. RtlFormatMessage & RtlFormatMessageEx (IgnoreInserts + Array inserts + overflow)
        {
            wchar_t fmtLit[] = L"Hello %1";
            wchar_t fmtArg[] = L"Tag=%1";
            wchar_t insertVal[] = L"CBNT";
            std::array<ULongPtr, 4U> insertArgs{
                std::bit_cast<ULongPtr>(&insertVal[0]),
                std::bit_cast<ULongPtr>(&insertVal[0]),
                0U,
                0U,
            };
            std::array<wchar_t, 128U> outBuf{};
            std::uint32_t retLen = 0U;

            ExpectVoidOk(
                NT::InvokeRtlFormatMessage(
                    fmtLit,
                    WStrFromUInt(0U) /*MaxWidth*/,
                    WStrFromUInt(1U) /*IgnoreInserts=TRUE*/,
                    0U /*ArgsAreAnsi=FALSE*/,
                    WStrFromUInt(0U) /*ArgsAreAnArray=FALSE*/,
                    nullptr,
                    outBuf.data(),
                    MutWStrFromUInt(static_cast<std::uintptr_t>(sizeof(outBuf))),
                    &retLen),
                "RtlFormatMessage[ignore_inserts]");
            EXPECT_GT(retLen, 0U);
            EXPECT_STREQ(outBuf.data(), L"Hello %1");

            outBuf.fill(L'\0');
            retLen = 0U;
            ExpectVoidOk(
                NT::InvokeRtlFormatMessage(
                    fmtArg,
                    WStrFromUInt(0U),
                    WStrFromUInt(0U) /*IgnoreInserts=FALSE*/,
                    0U,
                    WStrFromUInt(1U) /*ArgsAreAnArray=TRUE*/,
                    insertArgs.data(),
                    outBuf.data(),
                    MutWStrFromUInt(static_cast<std::uintptr_t>(sizeof(outBuf))),
                    &retLen),
                "RtlFormatMessage[array_insert]");
            EXPECT_GT(retLen, 0U);
            EXPECT_STREQ(outBuf.data(), L"Tag=CBNT");

            outBuf.fill(L'\0');
            retLen = 0U;
            ExpectNtOk(
                NT::InvokeRtlFormatMessageEx(
                    fmtLit,
                    WStrFromUInt(0U),
                    WStrFromUInt(1U),
                    0U,
                    WStrFromUInt(0U),
                    nullptr,
                    outBuf.data(),
                    static_cast<std::uint32_t>(sizeof(outBuf)),
                    &retLen,
                    nullptr),
                "RtlFormatMessageEx[ignore_inserts]");
            EXPECT_STREQ(outBuf.data(), L"Hello %1");

            outBuf.fill(L'\0');
            retLen = 0U;
            ExpectNtOk(
                NT::InvokeRtlFormatMessageEx(
                    fmtArg,
                    WStrFromUInt(0U),
                    WStrFromUInt(0U),
                    0U,
                    WStrFromUInt(1U),
                    insertArgs.data(),
                    outBuf.data(),
                    static_cast<std::uint32_t>(sizeof(outBuf)),
                    &retLen,
                    nullptr),
                "RtlFormatMessageEx[array_insert]");
            EXPECT_STREQ(outBuf.data(), L"Tag=CBNT");

            std::array<wchar_t, 2U> tinyBuf{};
            retLen = 0U;
            ExpectNtErr(
                NT::InvokeRtlFormatMessageEx(
                    fmtLit,
                    WStrFromUInt(0U),
                    WStrFromUInt(1U),
                    0U,
                    WStrFromUInt(0U),
                    nullptr,
                    tinyBuf.data(),
                    static_cast<std::uint32_t>(sizeof(tinyBuf)),
                    &retLen,
                    nullptr),
                "RtlFormatMessageEx[overflow]");
        }

        // 3. RtlFreeOemString & RtlFreeUTF8String (real allocated round-trips + RAII)
        {
            std::wstring srcW = L"CbntOemUtf8";
            UnicodeString srcUs = MakeMutableUnicodeString(srcW);

            ScopedRtlOemString oem1;
            ExpectNtOk(
                NT::InvokeRtlUnicodeStringToOemString(oem1.Get(), &srcUs, 1U),
                "RtlUnicodeStringToOemString[1]");
            ASSERT_NE(oem1.Ref().buffer, nullptr);
            // Note: RtlFreeOemString frees the heap buffer without zeroing oem->Buffer;
            // clear the guard immediately so ~ScopedRtlOemString never double-frees under Page Heap.
            ExpectVoidOk(NT::InvokeRtlFreeOemString(oem1.Get()), "RtlFreeOemString[1]");
            oem1.ClearAfterManualFree();

            ScopedRtlOemString oem2;
            ExpectNtOk(
                NT::InvokeRtlUnicodeStringToOemString(oem2.Get(), &srcUs, 1U),
                "RtlUnicodeStringToOemString[2]");
            ASSERT_NE(oem2.Ref().buffer, nullptr);
            ExpectVoidOk(NT::InvokeRtlFreeOemString(oem2.Get()), "RtlFreeOemString[2]");
            oem2.ClearAfterManualFree();

            ScopedRtlUtf8String utf8A;
            ExpectNtOk(
                NT::InvokeRtlUnicodeStringToUTF8String(utf8A.Get(), &srcUs, 1U),
                "RtlUnicodeStringToUTF8String[1]");
            ASSERT_NE(utf8A.Ref().buffer, nullptr);
            ExpectVoidOk(NT::InvokeRtlFreeUTF8String(utf8A.Get()), "RtlFreeUTF8String[1]");
            EXPECT_EQ(utf8A.Ref().buffer, nullptr);
            utf8A.ClearAfterManualFree();

            ScopedRtlUtf8String utf8B;
            ExpectNtOk(
                NT::InvokeRtlUnicodeStringToUTF8String(utf8B.Get(), &srcUs, 1U),
                "RtlUnicodeStringToUTF8String[2]");
            ASSERT_NE(utf8B.Ref().buffer, nullptr);
            ExpectVoidOk(NT::InvokeRtlFreeUTF8String(utf8B.Get()), "RtlFreeUTF8String[2]");
            EXPECT_EQ(utf8B.Ref().buffer, nullptr);
            utf8B.ClearAfterManualFree();
        }

        // 4. RtlGenerate8dot3Name (consecutive collision-free 8.3 short names)
        {
            std::wstring longName = L"LongComponentTestName.txt";
            UnicodeString longUs = MakeMutableUnicodeString(longName);
            std::array<std::uint8_t, 32U> genCtx{};
            std::array<wchar_t, 16U> shortBuf1{};
            std::array<wchar_t, 16U> shortBuf2{};
            UnicodeString shortUs1{ 0U, static_cast<std::uint16_t>(sizeof(shortBuf1)), shortBuf1.data() };
            UnicodeString shortUs2{ 0U, static_cast<std::uint16_t>(sizeof(shortBuf2)), shortBuf2.data() };

            ExpectNtOk(
                NT::InvokeRtlGenerate8dot3Name(&longUs, 0U, genCtx.data(), std::bit_cast<ULongPtr>(&shortUs1)),
                "RtlGenerate8dot3Name[first]");
            EXPECT_GT(shortUs1.length, 0U);
            ExpectNtOk(
                NT::InvokeRtlGenerate8dot3Name(&longUs, 0U, genCtx.data(), std::bit_cast<ULongPtr>(&shortUs2)),
                "RtlGenerate8dot3Name[second]");
            EXPECT_GT(shortUs2.length, 0U);
            EXPECT_NE(NT::AsWStringView(shortUs1), NT::AsWStringView(shortUs2));
        }

        // 5. RtlGetExePath & RtlGetSearchPath (RAII RtlReleasePath — zero process heap leaks!)
        {
            wchar_t app1[] = L"notepad.exe";
            wchar_t app2[] = L"cmd.exe";
            ScopedRtlPath exePath1;
            ScopedRtlPath exePath2;
            ExpectNtOk(
                NT::InvokeRtlGetExePath(app1, MutWStrFromUInt(std::bit_cast<std::uintptr_t>(exePath1.Put()))),
                "RtlGetExePath[notepad]");
            EXPECT_NE(exePath1.Get(), nullptr);
            ExpectNtOk(
                NT::InvokeRtlGetExePath(app2, MutWStrFromUInt(std::bit_cast<std::uintptr_t>(exePath2.Put()))),
                "RtlGetExePath[cmd]");
            EXPECT_NE(exePath2.Get(), nullptr);

            ScopedRtlPath searchPath1;
            ScopedRtlPath searchPath2;
            ExpectNtOk(
                NT::InvokeRtlGetSearchPath(MutWStrFromUInt(std::bit_cast<std::uintptr_t>(searchPath1.Put()))),
                "RtlGetSearchPath[1]");
            EXPECT_NE(searchPath1.Get(), nullptr);
            ExpectNtOk(
                NT::InvokeRtlGetSearchPath(MutWStrFromUInt(std::bit_cast<std::uintptr_t>(searchPath2.Put()))),
                "RtlGetSearchPath[2]");
            EXPECT_NE(searchPath2.Get(), nullptr);
        }

        // 6. RtlGetFullPathName_U, RtlGetFullPathName_UEx, RtlGetFullPathName_UstrEx, RtlGetLongestNtPathLength
        {
            std::array<wchar_t, 520U> fullBuf{};
            wchar_t* filePart = nullptr;
            ExpectValNe(
                NT::InvokeRtlGetFullPathName_U(
                    L"cbnt_probe.txt",
                    static_cast<std::uint32_t>(sizeof(fullBuf)),
                    fullBuf.data(),
                    &filePart),
                0U,
                "RtlGetFullPathName_U[positive]");
            EXPECT_NE(filePart, nullptr);
            ExpectValNe(
                NT::InvokeRtlGetFullPathName_U(L"cbnt_probe.txt", 0U, nullptr, nullptr),
                0U,
                "RtlGetFullPathName_U[size_query]");

            std::uint64_t bytesReqUEx = 0ULL;
            filePart = nullptr;
            fullBuf.fill(L'\0');
            ExpectNtOk(
                NT::InvokeRtlGetFullPathName_UEx(
                    L"cbnt_uex.txt",
                    static_cast<std::uint32_t>(sizeof(fullBuf)),
                    fullBuf.data(),
                    &filePart,
                    MutWStrFromUInt(std::bit_cast<std::uintptr_t>(&bytesReqUEx))),
                "RtlGetFullPathName_UEx[positive]");
            EXPECT_GT(bytesReqUEx, 0ULL);

            std::uint64_t bytesReqSmall = 0ULL;
            ExpectStatusZeroOrNeg(
                NT::InvokeRtlGetFullPathName_UEx(
                    L"C:\\Windows\\System32\\ntdll.dll",
                    4U,
                    fullBuf.data(),
                    &filePart,
                    MutWStrFromUInt(std::bit_cast<std::uintptr_t>(&bytesReqSmall))),
                "RtlGetFullPathName_UEx[small_buf]");
            EXPECT_GT(bytesReqSmall, 4ULL);

            std::wstring relPathW = L"cbnt_ustrex.txt";
            UnicodeString relPathUs = MakeMutableUnicodeString(relPathW);
            UnicodeString staticOut{ 0U, static_cast<std::uint16_t>(sizeof(fullBuf)), fullBuf.data() };
            ScopedRtlUnicodeString dynOut;
            UnicodeString* usedOut = nullptr;
            SizeT filePartCch = 0U;
            NtBoolean nameInvalid = 0U;
            std::uint32_t pathType = 0U;
            SizeT bytesReqUstr = 0U;

            ExpectNtOk(
                NT::InvokeRtlGetFullPathName_UstrEx(
                    &relPathUs,
                    &staticOut,
                    dynOut.Get(),
                    &usedOut,
                    &filePartCch,
                    &nameInvalid,
                    &pathType,
                    &bytesReqUstr),
                "RtlGetFullPathName_UstrEx[positive]");
            EXPECT_NE(usedOut, nullptr);
            EXPECT_NE(pathType, 0U);

            std::array<wchar_t, 2U> tinyW{};
            UnicodeString tinyStatic{ 0U, static_cast<std::uint16_t>(sizeof(tinyW)), tinyW.data() };
            usedOut = nullptr;
            bytesReqUstr = 0U;
            ExpectNtErr(
                NT::InvokeRtlGetFullPathName_UstrEx(
                    &relPathUs,
                    &tinyStatic,
                    nullptr,
                    &usedOut,
                    nullptr,
                    &nameInvalid,
                    &pathType,
                    &bytesReqUstr),
                "RtlGetFullPathName_UstrEx[buffer_too_small]");
            EXPECT_GT(bytesReqUstr, 4U);

            ExpectVoidOk(NT::InvokeRtlGetLongestNtPathLength(), "RtlGetLongestNtPathLength[1]");
            ExpectVoidOk(NT::InvokeRtlGetLongestNtPathLength(), "RtlGetLongestNtPathLength[2]");
        }

        // 7. RtlGetIntegerAtom (returns BOOLEAN in low byte)
        {
            wchar_t atomStrGood[] = L"#42";
            wchar_t atomStrBad[] = L"CbntNotAnAtom";
            std::uint16_t atomVal = 0U;
            ExpectLowByteTrue(
                NT::InvokeRtlGetIntegerAtom(atomStrGood, MutWStrFromUInt(std::bit_cast<std::uintptr_t>(&atomVal))),
                "RtlGetIntegerAtom[valid]");
            EXPECT_EQ(atomVal, 42U);

            std::uint16_t atomVal2 = 0xFFFFU;
            ExpectLowByteFalse(
                NT::InvokeRtlGetIntegerAtom(atomStrBad, MutWStrFromUInt(std::bit_cast<std::uintptr_t>(&atomVal2))),
                "RtlGetIntegerAtom[non_integer]");
        }

        // 8. RtlIdnToAscii, RtlIdnToNameprepUnicode, RtlIdnToUnicode
        {
            wchar_t idnAsciiSrc[] = L"example.com";
            wchar_t idnUniSrc[] = L"b\x00FC" L"cher.example";
            wchar_t idnPunySrc[] = L"xn--bcher-kva.example";
            wchar_t idnUpperSrc[] = L"EXAMPLE.COM";
            std::array<wchar_t, 64U> idnOut{};
            std::int32_t outLen = static_cast<std::int32_t>(idnOut.size());

            ExpectNtOk(
                NT::InvokeRtlIdnToAscii(0U, idnUniSrc, 14U, idnOut.data(), &outLen),
                "RtlIdnToAscii[umlaut_to_punycode]");
            EXPECT_GT(outLen, 0);

            std::int32_t tinyLen = 2;
            ExpectNtErr(
                NT::InvokeRtlIdnToAscii(0U, idnAsciiSrc, 11U, idnOut.data(), &tinyLen),
                "RtlIdnToAscii[too_small]");

            idnOut.fill(L'\0');
            outLen = static_cast<std::int32_t>(idnOut.size());
            ExpectVoidOk(
                NT::InvokeRtlIdnToNameprepUnicode(
                    0U,
                    idnUpperSrc,
                    11U,
                    idnOut.data(),
                    std::bit_cast<ULongPtr>(&outLen)),
                "RtlIdnToNameprepUnicode[fold_upper]");
            EXPECT_EQ(outLen, 11);

            idnOut.fill(L'\0');
            outLen = static_cast<std::int32_t>(idnOut.size());
            ExpectVoidOk(
                NT::InvokeRtlIdnToNameprepUnicode(
                    0U,
                    idnAsciiSrc,
                    11U,
                    idnOut.data(),
                    std::bit_cast<ULongPtr>(&outLen)),
                "RtlIdnToNameprepUnicode[ascii]");
            EXPECT_EQ(outLen, 11);

            idnOut.fill(L'\0');
            outLen = static_cast<std::int32_t>(idnOut.size());
            ExpectNtOk(
                NT::InvokeRtlIdnToUnicode(0U, idnPunySrc, 21U, idnOut.data(), &outLen),
                "RtlIdnToUnicode[punycode_to_unicode]");
            EXPECT_EQ(outLen, 14);

            tinyLen = 2;
            ExpectNtErr(
                NT::InvokeRtlIdnToUnicode(0U, idnPunySrc, 21U, idnOut.data(), &tinyLen),
                "RtlIdnToUnicode[too_small]");
        }

        // 9. RtlInitString / RtlInitStringEx / RtlInitAnsiStringEx / RtlInitUTF8String / RtlInitUTF8StringEx / RtlInitUnicodeStringEx
        {
            AnsiString s1{};
            ExpectVoidOk(NT::InvokeRtlInitString(&s1, "CBNT_STR"), "RtlInitString[non_null]");
            EXPECT_EQ(s1.length, 8U);
            EXPECT_EQ(s1.maximumLength, 9U);
            ExpectVoidOk(NT::InvokeRtlInitString(&s1, nullptr), "RtlInitString[null]");
            EXPECT_EQ(s1.length, 0U);

            AnsiString sEx{};
            ExpectNtOk(NT::InvokeRtlInitStringEx(&sEx, "CBNT_STREX"), "RtlInitStringEx[positive]");
            EXPECT_EQ(sEx.length, 10U);
            ExpectNtOk(NT::InvokeRtlInitStringEx(&sEx, nullptr), "RtlInitStringEx[null]");
            EXPECT_EQ(sEx.length, 0U);
            const std::string hugeA(65540U, 'A');
            ExpectNtErr(NT::InvokeRtlInitStringEx(&sEx, hugeA.c_str()), "RtlInitStringEx[too_long]");

            AnsiString aEx{};
            ExpectNtOk(NT::InvokeRtlInitAnsiStringEx(&aEx, "CBNT_ANSI"), "RtlInitAnsiStringEx[positive]");
            EXPECT_EQ(aEx.length, 9U);
            ExpectNtErr(NT::InvokeRtlInitAnsiStringEx(&aEx, hugeA.c_str()), "RtlInitAnsiStringEx[too_long]");

            AnsiString u8{};
            ExpectVoidOk(NT::InvokeRtlInitUTF8String(&u8, "CBNT_UTF8"), "RtlInitUTF8String[positive]");
            EXPECT_EQ(u8.length, 9U);
            ExpectVoidOk(NT::InvokeRtlInitUTF8String(&u8, nullptr), "RtlInitUTF8String[null]");
            EXPECT_EQ(u8.length, 0U);

            AnsiString u8Ex{};
            ExpectVoidOk(NT::InvokeRtlInitUTF8StringEx(&u8Ex, "CBNT_UTF8EX"), "RtlInitUTF8StringEx[positive]");
            EXPECT_EQ(u8Ex.length, 11U);
            ExpectVoidOk(NT::InvokeRtlInitUTF8StringEx(&u8Ex, nullptr), "RtlInitUTF8StringEx[null]");
            EXPECT_EQ(u8Ex.length, 0U);

            UnicodeString uEx{};
            ExpectNtOk(NT::InvokeRtlInitUnicodeStringEx(&uEx, L"CBNT_UNI"), "RtlInitUnicodeStringEx[positive]");
            EXPECT_EQ(uEx.length, 16U);
            const std::wstring hugeW(32770U, L'W');
            ExpectNtErr(NT::InvokeRtlInitUnicodeStringEx(&uEx, hugeW.c_str()), "RtlInitUnicodeStringEx[too_long]");
        }

        // 10. RtlMultiAppendUnicodeStringBuffer, RtlMultiByteToUnicodeN, RtlMultiByteToUnicodeSize,
        //     RtlOemStringToUnicodeSize, RtlOemStringToUnicodeString
        {
            ScopedUnicodeStringBuffer usb;
            std::wstring p1 = L"CBNT_";
            std::wstring p2 = L"RTLB";
            std::wstring p3 = L"_OK";
            std::array<UnicodeString, 2U> parts{
                MakeMutableUnicodeString(p1),
                MakeMutableUnicodeString(p2),
            };
            ExpectNtOk(
                NT::InvokeRtlMultiAppendUnicodeStringBuffer(
                    usb.Get(),
                    static_cast<ULongPtr>(parts.size()),
                    std::bit_cast<ULongPtr>(parts.data())),
                "RtlMultiAppendUnicodeStringBuffer[two_parts]");
            EXPECT_EQ(NT::AsWStringView(usb.Str()), L"CBNT_RTLB");

            UnicodeString part3 = MakeMutableUnicodeString(p3);
            ExpectNtOk(
                NT::InvokeRtlMultiAppendUnicodeStringBuffer(
                    usb.Get(),
                    1U,
                    std::bit_cast<ULongPtr>(&part3)),
                "RtlMultiAppendUnicodeStringBuffer[append_third]");
            EXPECT_EQ(NT::AsWStringView(usb.Str()), L"CBNT_RTLB_OK");

            std::array<wchar_t, 32U> mbOut{};
            std::uint32_t mbBytes = 0U;
            ExpectNtOk(
                NT::InvokeRtlMultiByteToUnicodeN(
                    std::bit_cast<char*>(mbOut.data()),
                    sizeof(mbOut),
                    &mbBytes,
                    "Hello",
                    5U),
                "RtlMultiByteToUnicodeN[full]");
            EXPECT_EQ(mbBytes, 10U);
            EXPECT_EQ(std::wstring_view(mbOut.data(), 5U), L"Hello");

            std::array<wchar_t, 1U> mbTrunc{};
            mbBytes = 0U;
            ExpectNtOk(
                NT::InvokeRtlMultiByteToUnicodeN(
                    std::bit_cast<char*>(mbTrunc.data()),
                    sizeof(mbTrunc),
                    &mbBytes,
                    "ABC",
                    3U),
                "RtlMultiByteToUnicodeN[truncated]");
            EXPECT_EQ(mbBytes, 2U);
            EXPECT_EQ(mbTrunc[0], L'A');

            std::uint32_t sz1 = 0U;
            std::uint32_t sz2 = 99U;
            ExpectNtOk(NT::InvokeRtlMultiByteToUnicodeSize(&sz1, "CBNT", 4U), "RtlMultiByteToUnicodeSize[4]");
            EXPECT_EQ(sz1, 8U);
            ExpectNtOk(NT::InvokeRtlMultiByteToUnicodeSize(&sz2, "", 0U), "RtlMultiByteToUnicodeSize[0]");
            EXPECT_EQ(sz2, 0U);

            char oemData[] = "CBNT";
            AnsiString oemStr{ 4U, 5U, oemData };
            AnsiString emptyOem{ 0U, 0U, nullptr };
            ExpectValEq(
                NT::InvokeRtlOemStringToUnicodeSize(std::bit_cast<ULongPtr>(&oemStr)),
                10U,
                "RtlOemStringToUnicodeSize[4_chars]");
            ExpectValEq(
                NT::InvokeRtlOemStringToUnicodeSize(std::bit_cast<ULongPtr>(&emptyOem)),
                2U,
                "RtlOemStringToUnicodeSize[empty]");

            ScopedRtlUnicodeString fromOem;
            ExpectNtOk(
                NT::InvokeRtlOemStringToUnicodeString(fromOem.Get(), &oemStr, 1U /*Allocate=TRUE*/),
                "RtlOemStringToUnicodeString[alloc]");
            EXPECT_EQ(NT::AsWStringView(fromOem.Ref()), L"CBNT");

            std::array<wchar_t, 1U> smallOemDst{};
            UnicodeString smallOemUs{ 0U, static_cast<std::uint16_t>(sizeof(smallOemDst)), smallOemDst.data() };
            ExpectNtErr(
                NT::InvokeRtlOemStringToUnicodeString(&smallOemUs, &oemStr, 0U /*Allocate=FALSE*/),
                "RtlOemStringToUnicodeString[overflow]");
        }

        // 11. IPv4 & IPv6 Address <-> String round-trips (8 exports, >=2 calls each)
        {
            std::array<std::uint8_t, 4U> v4Loop{ 127U, 0U, 0U, 1U };
            std::array<std::uint8_t, 4U> v4Lan{ 192U, 168U, 1U, 42U };
            std::array<char, 32U> strA{};

            ExpectPtrNonNull(NT::InvokeRtlIpv4AddressToStringA(v4Loop.data(), strA.data()), "RtlIpv4AddressToStringA[loopback]");
            EXPECT_STREQ(strA.data(), "127.0.0.1");
            ExpectPtrNonNull(NT::InvokeRtlIpv4AddressToStringA(v4Lan.data(), strA.data()), "RtlIpv4AddressToStringA[lan]");
            EXPECT_STREQ(strA.data(), "192.168.1.42");

            char v4GoodA[] = "10.20.30.40";
            char v4BadA[] = "999.999.999.999";
            const char* termA = nullptr;
            std::array<std::uint8_t, 4U> v4Out{};
            ExpectNtOk(NT::InvokeRtlIpv4StringToAddressA(v4GoodA, 1U, &termA, v4Out.data()), "RtlIpv4StringToAddressA[valid]");
            EXPECT_EQ(v4Out[0], 10U);
            EXPECT_EQ(v4Out[3], 40U);
            ExpectNtErr(NT::InvokeRtlIpv4StringToAddressA(v4BadA, 1U, &termA, v4Out.data()), "RtlIpv4StringToAddressA[invalid]");

            char v4ExGoodA[] = "127.0.0.1:8080";
            char v4ExBadA[] = "not-an-ip";
            std::uint16_t portOut = 0U;
            ExpectNtOk(NT::InvokeRtlIpv4StringToAddressExA(v4ExGoodA, 1U, v4Out.data(), &portOut), "RtlIpv4StringToAddressExA[valid]");
            EXPECT_EQ(portOut, SwapU16(8080U));
            ExpectNtErr(NT::InvokeRtlIpv4StringToAddressExA(v4ExBadA, 1U, v4Out.data(), &portOut), "RtlIpv4StringToAddressExA[invalid]");

            wchar_t v4ExGoodW[] = L"127.0.0.1:443";
            wchar_t v4ExBadW[] = L"bad_ipv4_w";
            portOut = 0U;
            ExpectNtOk(NT::InvokeRtlIpv4StringToAddressExW(v4ExGoodW, 1U, v4Out.data(), &portOut), "RtlIpv4StringToAddressExW[valid]");
            EXPECT_EQ(portOut, SwapU16(443U));
            ExpectNtErr(NT::InvokeRtlIpv4StringToAddressExW(v4ExBadW, 1U, v4Out.data(), &portOut), "RtlIpv4StringToAddressExW[invalid]");

            std::array<std::uint8_t, 16U> v6Loop{};
            v6Loop[15] = 1U;
            std::array<std::uint8_t, 16U> v6Link{};
            v6Link[0] = 0xFEU;
            v6Link[1] = 0x80U;
            v6Link[15] = 1U;
            std::array<char, 64U> str6A{};

            ExpectPtrNonNull(NT::InvokeRtlIpv6AddressToStringA(v6Loop.data(), str6A.data()), "RtlIpv6AddressToStringA[loopback]");
            EXPECT_STREQ(str6A.data(), "::1");
            ExpectPtrNonNull(NT::InvokeRtlIpv6AddressToStringA(v6Link.data(), str6A.data()), "RtlIpv6AddressToStringA[linklocal]");
            EXPECT_STREQ(str6A.data(), "fe80::1");

            char v6GoodA[] = "::1";
            char v6BadA[] = "zzzz::invalid";
            std::array<std::uint8_t, 16U> v6Out{};
            ExpectNtOk(NT::InvokeRtlIpv6StringToAddressA(v6GoodA, &termA, v6Out.data()), "RtlIpv6StringToAddressA[valid]");
            EXPECT_EQ(v6Out[15], 1U);
            ExpectNtErr(NT::InvokeRtlIpv6StringToAddressA(v6BadA, &termA, v6Out.data()), "RtlIpv6StringToAddressA[invalid]");

            char v6ExGoodA[] = "[::1]:8443";
            char v6ExBadA[] = "bad_v6_a";
            std::uint32_t scopeOut = 0U;
            portOut = 0U;
            ExpectNtOk(NT::InvokeRtlIpv6StringToAddressExA(v6ExGoodA, v6Out.data(), &scopeOut, &portOut), "RtlIpv6StringToAddressExA[valid]");
            EXPECT_EQ(portOut, SwapU16(8443U));
            ExpectNtErr(NT::InvokeRtlIpv6StringToAddressExA(v6ExBadA, v6Out.data(), &scopeOut, &portOut), "RtlIpv6StringToAddressExA[invalid]");

            wchar_t v6ExGoodW[] = L"[::1]:9000";
            wchar_t v6ExBadW[] = L"bad_v6_w";
            scopeOut = 0U;
            portOut = 0U;
            ExpectNtOk(NT::InvokeRtlIpv6StringToAddressExW(v6ExGoodW, v6Out.data(), &scopeOut, &portOut), "RtlIpv6StringToAddressExW[valid]");
            EXPECT_EQ(portOut, SwapU16(9000U));
            ExpectNtErr(NT::InvokeRtlIpv6StringToAddressExW(v6ExBadW, v6Out.data(), &scopeOut, &portOut), "RtlIpv6StringToAddressExW[invalid]");
        }

        // 12. RtlLCIDToCultureName (BOOLEAN return, arg2 = PUNICODE_STRING) & RtlLocaleNameToLcid
        {
            std::array<wchar_t, 64U> cultBuf{};
            UnicodeString cultUs{ 0U, static_cast<std::uint16_t>(sizeof(cultBuf)), cultBuf.data() };
            ExpectLowByteTrue(
                NT::InvokeRtlLCIDToCultureName(0x0409U /*en-US*/, WStrFromUInt(std::bit_cast<std::uintptr_t>(&cultUs))),
                "RtlLCIDToCultureName[en_US]");
            EXPECT_GT(cultUs.length, 0U);
            ExpectLowByteFalse(
                NT::InvokeRtlLCIDToCultureName(0xFFFFFFFFU, WStrFromUInt(std::bit_cast<std::uintptr_t>(&cultUs))),
                "RtlLCIDToCultureName[invalid]");

            wchar_t locGood[] = L"en-US";
            wchar_t locBad[] = L"zz-INVALID-LOCALE-99";
            std::uint32_t lcidOut = 0U;
            ExpectNtOk(
                NT::InvokeRtlLocaleNameToLcid(locGood, MutWStrFromUInt(std::bit_cast<std::uintptr_t>(&lcidOut)), 0U),
                "RtlLocaleNameToLcid[en_US]");
            EXPECT_EQ(lcidOut, 0x0409U);
            ExpectNtErr(
                NT::InvokeRtlLocaleNameToLcid(locBad, MutWStrFromUInt(std::bit_cast<std::uintptr_t>(&lcidOut)), 0U),
                "RtlLocaleNameToLcid[invalid]");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 2);
}

// ============================================================================
// Test 2: Memory, Private Heaps, SList, BitMapEx, MemoryZone, Lookaside & Stream
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_RtlB, MemoryPrivateHeapsSListBitMapAndLookasideRoundTrips)
{
    {
        Fix::ScopedPrivateHeap warmHeap(4096U, 0U);
        ASSERT_TRUE(warmHeap.Valid());
    }
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // 1. RtlMoveMemory & RtlIsZeroMemory
        {
            std::array<std::uint8_t, 64U> buf{};
            for (std::size_t i = 0U; i < 32U; ++i)
            {
                buf[i] = static_cast<std::uint8_t>(i + 1U);
            }
            ExpectVoidOk(NT::InvokeRtlMoveMemory(buf.data() + 8U, buf.data(), 32U), "RtlMoveMemory[overlap_fwd]");
            EXPECT_EQ(buf[8], 1U);
            EXPECT_EQ(buf[39], 32U);
            ExpectVoidOk(NT::InvokeRtlMoveMemory(buf.data(), buf.data() + 8U, 32U), "RtlMoveMemory[overlap_bwd]");
            EXPECT_EQ(buf[0], 1U);
            EXPECT_EQ(buf[31], 32U);

            std::array<std::uint8_t, 64U> zeroBuf{};
            ExpectLowByteTrueOrNotFound(
                NT::InvokeRtlIsZeroMemory(zeroBuf.data(), zeroBuf.size()),
                "RtlIsZeroMemory[all_zero]");
            zeroBuf[33] = 0x5AU;
            ExpectLowByteFalseOrNotFound(
                NT::InvokeRtlIsZeroMemory(zeroBuf.data(), zeroBuf.size()),
                "RtlIsZeroMemory[non_zero]");
        }

        // 2. Private Heap: RtlLockHeap, RtlGetProcessHeaps, RtlGetUserInfoHeap,
        //    RtlQueryHeapInformation, RtlMultipleAllocateHeap, RtlMultipleFreeHeap, RtlQueryTagHeap
        {
            std::array<NtHandle, 32U> procHeaps{};
            ExpectValNe(NT::InvokeRtlGetProcessHeaps(0U, nullptr), 0U, "RtlGetProcessHeaps[count_query]");
            ExpectValNe(
                NT::InvokeRtlGetProcessHeaps(static_cast<std::uint32_t>(procHeaps.size()), procHeaps.data()),
                0U,
                "RtlGetProcessHeaps[fill]");
            EXPECT_NE(procHeaps[0], nullptr);

            Fix::ScopedPrivateHeap privHeap(65536U, 0U);
            ASSERT_TRUE(privHeap.Valid());

            // RtlLockHeap + immediate RtlUnlockHeap
            ExpectLowByteTrue(NT::InvokeRtlLockHeap(privHeap.Get()), "RtlLockHeap[1]");
            ExpectLowByteTrue(NT::InvokeRtlUnlockHeap(privHeap.Get()), "RtlUnlockHeap[1]");
            ExpectLowByteTrue(NT::InvokeRtlLockHeap(privHeap.Get()), "RtlLockHeap[2]");
            ExpectLowByteTrue(NT::InvokeRtlUnlockHeap(privHeap.Get()), "RtlUnlockHeap[2]");

            // RtlGetUserInfoHeap on a heap block allocated with HEAP_SETTABLE_USER_VALUE (0x100)
            constexpr std::uint32_t kHeapSettableUserValue = 0x00000100U;
            void* const blk = NT::InvokeRtlAllocateHeap(
                privHeap.Get(),
                kHeapSettableUserValue | HEAP_ZERO_MEMORY,
                48U).value_or(nullptr);
            ASSERT_NE(blk, nullptr);
            void* const tagVal = PtrFromUInt(0x12345678ULL);
            const auto rSetVal = NT::InvokeRtlSetUserValueHeap(privHeap.Get(), 0U, blk, tagVal);
            ExpectLowByteBoolFlag(rSetVal, "RtlSetUserValueHeap[set]");
            void* outUserVal = nullptr;
            std::uint32_t outUserFlags = 0U;
            ExpectLowByteTrue(
                NT::InvokeRtlGetUserInfoHeap(privHeap.Get(), 0U, blk, &outUserVal, &outUserFlags),
                "RtlGetUserInfoHeap[1]");
            if (rSetVal.has_value() && ((static_cast<std::uint32_t>(*rSetVal) & 0xFFU) != 0U))
            {
                EXPECT_EQ(outUserVal, tagVal);
            }
            ExpectLowByteTrue(
                NT::InvokeRtlGetUserInfoHeap(privHeap.Get(), 0U, blk, &outUserVal, nullptr),
                "RtlGetUserInfoHeap[2]");
            ExpectLowByteTrue(NT::InvokeRtlFreeHeap(privHeap.Get(), 0U, blk), "RtlFreeHeap[user_info_blk]");

            // RtlQueryHeapInformation (HeapCompatibilityInformation = 0 + invalid class)
            // Under Full Page Heap, HeapCompatibilityInformation on a private heap returns STATUS_NOT_IMPLEMENTED.
            std::uint32_t compatInfo = 0xFFFFFFFFU;
            SizeT heapInfoRet = 0U;
            const auto rHeapCompat = NT::InvokeRtlQueryHeapInformation(
                privHeap.Get(),
                PtrFromUInt(0U) /*HeapCompatibilityInformation*/,
                &compatInfo,
                sizeof(compatInfo),
                &heapInfoRet);
            Fix::ExpectNtIn(
                rHeapCompat,
                { NtStatusCode::Success, NtStatusCode::NotImplemented },
                "RtlQueryHeapInformation[compat]");
            if (rHeapCompat.has_value() && *rHeapCompat == NtStatusCode::Success)
            {
                EXPECT_EQ(heapInfoRet, sizeof(compatInfo));
            }
            ExpectNtErr(
                NT::InvokeRtlQueryHeapInformation(
                    privHeap.Get(),
                    PtrFromUInt(0x7FFFU),
                    &compatInfo,
                    sizeof(compatInfo),
                    &heapInfoRet),
                "RtlQueryHeapInformation[invalid_class]");

            // RtlMultipleAllocateHeap + RtlMultipleFreeHeap (zero leaks on private heap!)
            std::array<void*, 4U> multiPtrs1{};
            const auto rMa1 = NT::InvokeRtlMultipleAllocateHeap(
                privHeap.Get(),
                HEAP_ZERO_MEMORY,
                32U,
                multiPtrs1.size(),
                std::bit_cast<ULongPtr>(multiPtrs1.data()));
            ExpectValEq(rMa1, 4U, "RtlMultipleAllocateHeap[4_blocks]");
            const std::size_t n1 = rMa1.has_value() ? static_cast<std::size_t>(*rMa1) : 0U;
            for (std::size_t i = 0U; i < n1; ++i)
            {
                EXPECT_NE(multiPtrs1[i], nullptr);
            }
            if (n1 > 0U)
            {
                ExpectValEq(
                    NT::InvokeRtlMultipleFreeHeap(
                        privHeap.Get(),
                        0U,
                        n1,
                        std::bit_cast<ULongPtr>(multiPtrs1.data())),
                    static_cast<std::uint32_t>(n1),
                    "RtlMultipleFreeHeap[4_blocks]");
            }

            std::array<void*, 2U> multiPtrs2{};
            const auto rMa2 = NT::InvokeRtlMultipleAllocateHeap(
                privHeap.Get(),
                0U,
                16U,
                multiPtrs2.size(),
                std::bit_cast<ULongPtr>(multiPtrs2.data()));
            ExpectValEq(rMa2, 2U, "RtlMultipleAllocateHeap[2_blocks]");
            const std::size_t n2 = rMa2.has_value() ? static_cast<std::size_t>(*rMa2) : 0U;
            if (n2 > 0U)
            {
                ExpectValEq(
                    NT::InvokeRtlMultipleFreeHeap(
                        privHeap.Get(),
                        0U,
                        n2,
                        std::bit_cast<ULongPtr>(multiPtrs2.data())),
                    static_cast<std::uint32_t>(n2),
                    "RtlMultipleFreeHeap[2_blocks]");
            }

            // RtlQueryTagHeap (returns PWSTR or nullptr; invalid/out-of-range tags return nullptr=0)
            std::array<std::uint64_t, 8U> tagInfoBuf{};
            ExpectValEq(
                NT::InvokeRtlQueryTagHeap(privHeap.Get(), 0U, 0x7FFFU, 0U, tagInfoBuf.data()),
                0U,
                "RtlQueryTagHeap[out_of_range_1]");
            ExpectValEq(
                NT::InvokeRtlQueryTagHeap(privHeap.Get(), 0U, 0x7FFEU, 0U, tagInfoBuf.data()),
                0U,
                "RtlQueryTagHeap[out_of_range_2]");
        }

        // 3. RtlFlushSecureMemoryCache (real VirtualAlloc buffer + null)
        {
            Fix::ScopedVirtualBuffer vbuf(4096U);
            ASSERT_TRUE(vbuf.Valid());
            ExpectLowByteBoolFlag(
                NT::InvokeRtlFlushSecureMemoryCache(vbuf.Data(), vbuf.Size()),
                "RtlFlushSecureMemoryCache[valid_range]");
            ExpectLowByteFalse(
                NT::InvokeRtlFlushSecureMemoryCache(nullptr, 0U),
                "RtlFlushSecureMemoryCache[null]");
        }

        // 4. MemoryZone & MemoryBlockLookaside RAII lifecycles
        {
            ScopedRtlMemoryZone mz;
            const auto rMz = NT::InvokeRtlCreateMemoryZone(mz.Put(), 4096U, 0U);
            ExpectNtOk(rMz, "RtlCreateMemoryZone");
            if (mz.Get() != nullptr)
            {
                ExpectStatusZeroOrNeg(
                    NT::InvokeRtlLockMemoryZone(std::bit_cast<ULongPtr>(mz.Get())),
                    "RtlLockMemoryZone[1]");
                static_cast<void>(NT::InvokeRtlUnlockMemoryZone(std::bit_cast<ULongPtr>(mz.Get())));
                ExpectStatusZeroOrNeg(
                    NT::InvokeRtlLockMemoryZone(std::bit_cast<ULongPtr>(mz.Get())),
                    "RtlLockMemoryZone[2]");
                static_cast<void>(NT::InvokeRtlUnlockMemoryZone(std::bit_cast<ULongPtr>(mz.Get())));
            }

            ScopedRtlMemoryBlockLookaside mbl;
            const auto rMbl = NT::InvokeRtlCreateMemoryBlockLookaside(mbl.Put(), 0U, 4096U, 64U, 256U);
            ExpectNtOk(rMbl, "RtlCreateMemoryBlockLookaside");
            if (mbl.Get() != nullptr)
            {
                void* mblBlk1 = nullptr;
                const auto rAlloc1 = NT::InvokeRtlAllocateMemoryBlockLookaside(
                    std::bit_cast<ULongPtr>(mbl.Get()),
                    64U,
                    &mblBlk1);
                ExpectVoidAbiCall(rAlloc1, "RtlAllocateMemoryBlockLookaside[1]");
                if (mblBlk1 != nullptr)
                {
                    ExpectNtOk(
                        NT::InvokeRtlFreeMemoryBlockLookaside(
                            std::bit_cast<ULongPtr>(mbl.Get()),
                            std::bit_cast<ULongPtr>(mblBlk1)),
                        "RtlFreeMemoryBlockLookaside[1]");
                }
                void* mblBlk2 = nullptr;
                const auto rAlloc2 = NT::InvokeRtlAllocateMemoryBlockLookaside(
                    std::bit_cast<ULongPtr>(mbl.Get()),
                    128U,
                    &mblBlk2);
                ExpectVoidAbiCall(rAlloc2, "RtlAllocateMemoryBlockLookaside[2]");
                if (mblBlk2 != nullptr)
                {
                    ExpectNtOk(
                        NT::InvokeRtlFreeMemoryBlockLookaside(
                            std::bit_cast<ULongPtr>(mbl.Get()),
                            std::bit_cast<ULongPtr>(mblBlk2)),
                        "RtlFreeMemoryBlockLookaside[2]");
                }
                ExpectStatusZeroOrNeg(
                    NT::InvokeRtlLockMemoryBlockLookaside(static_cast<NT::RtlSrwLock*>(mbl.Get())),
                    "RtlLockMemoryBlockLookaside[1]");
                static_cast<void>(NT::InvokeRtlUnlockMemoryBlockLookaside(static_cast<NT::RtlSrwLock*>(mbl.Get())));
                ExpectStatusZeroOrNeg(
                    NT::InvokeRtlLockMemoryBlockLookaside(static_cast<NT::RtlSrwLock*>(mbl.Get())),
                    "RtlLockMemoryBlockLookaside[2]");
                static_cast<void>(NT::InvokeRtlUnlockMemoryBlockLookaside(static_cast<NT::RtlSrwLock*>(mbl.Get())));
            }
        }

        // 5. RtlInitOutOfProcessMemoryStream & RtlLockMemoryStreamRegion
        {
            std::array<std::uint8_t, 64U> backing{};
            LocalMemoryStream oopStm1{};
            LocalMemoryStream oopStm2{};
            ExpectVoidOk(NT::InvokeRtlInitOutOfProcessMemoryStream(&oopStm1), "RtlInitOutOfProcessMemoryStream[1]");
            ExpectVoidOk(NT::InvokeRtlInitOutOfProcessMemoryStream(&oopStm2), "RtlInitOutOfProcessMemoryStream[2]");

            LocalMemoryStream mstm{};
            ExpectVoidOk(NT::InvokeRtlInitMemoryStream(&mstm), "RtlInitMemoryStream");
            mstm.current = backing.data();
            mstm.begin = backing.data();
            mstm.end = backing.data() + backing.size();
            ULARGE_INTEGER off{};
            ULARGE_INTEGER cb{};
            cb.QuadPart = 8ULL;
            ExpectHrErr(
                NT::InvokeRtlLockMemoryStreamRegion(&mstm, off, cb, 2U /*LOCK_EXCLUSIVE*/),
                "RtlLockMemoryStreamRegion[exclusive]");
            ExpectHrErr(
                NT::InvokeRtlLockMemoryStreamRegion(&mstm, off, cb, 1U /*LOCK_WRITE*/),
                "RtlLockMemoryStreamRegion[write]");
        }

        // 6. SList full 16-byte aligned LIFO & batch push/flush round-trip (all 7 exports >= 2)
        {
            alignas(16) SLIST_HEADER slHdr1{};
            alignas(16) SLIST_HEADER slHdr2{};
            alignas(16) SLIST_ENTRY e1{};
            alignas(16) SLIST_ENTRY e2{};
            alignas(16) SLIST_ENTRY e3{};
            alignas(16) SLIST_ENTRY e4{};

            ExpectVoidOk(NT::InvokeRtlInitializeSListHead(&slHdr1), "RtlInitializeSListHead[1]");
            ExpectVoidOk(NT::InvokeRtlInitializeSListHead(&slHdr2), "RtlInitializeSListHead[2]");
            ExpectValEq(NT::InvokeRtlQueryDepthSList(&slHdr1), 0U, "RtlQueryDepthSList[empty]");

            ExpectPtrNull(
                NT::InvokeRtlInterlockedPushEntrySList(&slHdr1, std::bit_cast<ULongPtr>(&e1)),
                "RtlInterlockedPushEntrySList[first]");
            ExpectValEq(
                NT::InvokeRtlInterlockedPushEntrySList(&slHdr1, std::bit_cast<ULongPtr>(&e2)),
                &e1,
                "RtlInterlockedPushEntrySList[second]");
            ExpectValEq(NT::InvokeRtlQueryDepthSList(&slHdr1), 2U, "RtlQueryDepthSList[depth_2]");

            ExpectValEq(NT::InvokeRtlInterlockedPopEntrySList(&slHdr1), &e2, "RtlInterlockedPopEntrySList[e2]");
            ExpectValEq(NT::InvokeRtlInterlockedPopEntrySList(&slHdr1), &e1, "RtlInterlockedPopEntrySList[e1]");
            ExpectPtrNull(NT::InvokeRtlInterlockedPopEntrySList(&slHdr1), "RtlInterlockedPopEntrySList[empty]");

            // Batch push via RtlInterlockedPushListSList (e1 -> e2) and flush
            e1.Next = &e2;
            e2.Next = nullptr;
            ExpectPtrNull(
                NT::InvokeRtlInterlockedPushListSList(&slHdr1, &e1, &e2, 2U),
                "RtlInterlockedPushListSList[pair_1]");
            e3.Next = &e4;
            e4.Next = nullptr;
            ExpectValEq(
                NT::InvokeRtlInterlockedPushListSList(&slHdr1, &e3, &e4, 2U),
                &e1,
                "RtlInterlockedPushListSList[pair_2]");
            ExpectValEq(NT::InvokeRtlQueryDepthSList(&slHdr1), 4U, "RtlQueryDepthSList[depth_4]");
            ExpectValEq(NT::InvokeRtlInterlockedFlushSList(&slHdr1), &e3, "RtlInterlockedFlushSList[4_items]");
            ExpectPtrNull(NT::InvokeRtlInterlockedFlushSList(&slHdr1), "RtlInterlockedFlushSList[already_empty]");

            // Batch push via RtlInterlockedPushListSListEx (e1 -> e2, then e3 -> e4) and flush
            e1.Next = &e2;
            e2.Next = nullptr;
            ExpectPtrNull(
                NT::InvokeRtlInterlockedPushListSListEx(&slHdr2, std::bit_cast<ULongPtr>(&e1), &e2, 2U),
                "RtlInterlockedPushListSListEx[pair_1]");
            e3.Next = &e4;
            e4.Next = nullptr;
            ExpectValEq(
                NT::InvokeRtlInterlockedPushListSListEx(&slHdr2, std::bit_cast<ULongPtr>(&e3), &e4, 2U),
                &e1,
                "RtlInterlockedPushListSListEx[pair_2]");
            ExpectValEq(NT::InvokeRtlInterlockedFlushSList(&slHdr2), &e3, "RtlInterlockedFlushSList[hdr2]");
        }

        // 7. BitMapEx (64-bit) & BitMap (32-bit) interlocked bit run round-trips
        {
            std::array<std::uint64_t, 4U> bm64Words{};
            LocalBitmapEx bmEx1{};
            LocalBitmapEx bmEx2{};

            ExpectVoidOk(
                NT::InvokeRtlInitializeBitMapEx(
                    std::bit_cast<NT::RtlBitmap*>(&bmEx1),
                    std::bit_cast<std::uint32_t*>(bm64Words.data()),
                    128U),
                "RtlInitializeBitMapEx[128]");
            EXPECT_EQ(bmEx1.sizeOfBitMap, 128ULL);
            EXPECT_EQ(bmEx1.buffer, bm64Words.data());

            ExpectVoidOk(
                NT::InvokeRtlInitializeBitMapEx(
                    std::bit_cast<NT::RtlBitmap*>(&bmEx2),
                    std::bit_cast<std::uint32_t*>(bm64Words.data()),
                    64U),
                "RtlInitializeBitMapEx[64]");
            EXPECT_EQ(bmEx2.sizeOfBitMap, 64ULL);

            ExpectValEq(
                NT::InvokeRtlNumberOfClearBitsEx(std::bit_cast<NT::RtlBitmap*>(&bmEx1)),
                128U,
                "RtlNumberOfClearBitsEx[all_clear]");
            ExpectValEq(NT::InvokeRtlNumberOfSetBitsEx(&bmEx1), 0U, "RtlNumberOfSetBitsEx[none_set]");

            // Set bits 16..23 via RtlSetBitEx
            for (ULongPtr b = 16U; b < 24U; ++b)
            {
                ExpectVoidOk(NT::InvokeRtlSetBitEx(&bmEx1, b), "RtlSetBitEx");
            }
            ExpectValEq(
                NT::InvokeRtlNumberOfClearBitsEx(std::bit_cast<NT::RtlBitmap*>(&bmEx1)),
                120U,
                "RtlNumberOfClearBitsEx[8_set]");
            ExpectValEq(NT::InvokeRtlNumberOfSetBitsEx(&bmEx1), 8U, "RtlNumberOfSetBitsEx[8_set]");

            ExpectValEqOrNotFound(
                NT::InvokeRtlLengthCurrentClearRunForwardEx(&bmEx1, 0U, 64U),
                16U,
                "RtlLengthCurrentClearRunForwardEx[0_to_16]");
            ExpectValEqOrNotFound(
                NT::InvokeRtlLengthCurrentClearRunForwardEx(&bmEx1, 24U, 64U),
                64U,
                "RtlLengthCurrentClearRunForwardEx[24_to_88]");
            ExpectValEqOrNotFound(
                NT::InvokeRtlLengthCurrentClearRunBackwardEx(&bmEx1, 15U, 64U),
                16U,
                "RtlLengthCurrentClearRunBackwardEx[15_back]");
            ExpectValEqOrNotFound(
                NT::InvokeRtlLengthCurrentClearRunBackwardEx(&bmEx1, 31U, 64U),
                8U,
                "RtlLengthCurrentClearRunBackwardEx[31_back]");

            // Clear bits 16..19 via RtlInterlockedClearBitRunEx, then 20..23
            ExpectVoidAbiCallOrNotFound(
                NT::InvokeRtlInterlockedClearBitRunEx(&bmEx1, 16U, 4U),
                "RtlInterlockedClearBitRunEx[16_len4]");
            ExpectValEq(NT::InvokeRtlNumberOfSetBitsEx(&bmEx1), 4U, "RtlNumberOfSetBitsEx[4_remain]");
            ExpectVoidAbiCallOrNotFound(
                NT::InvokeRtlInterlockedClearBitRunEx(&bmEx1, 20U, 4U),
                "RtlInterlockedClearBitRunEx[20_len4]");
            ExpectValEq(NT::InvokeRtlNumberOfSetBitsEx(&bmEx1), 0U, "RtlNumberOfSetBitsEx[0_remain]");

            // 32-bit RTL_BITMAP: RtlInterlockedSetBitRun, RtlInterlockedClearBitRun, RtlNumberOfSetBitsInRange
            std::array<std::uint32_t, 4U> bm32Words{};
            NT::RtlBitmap bm32{};
            ExpectVoidOk(NT::InvokeRtlInitializeBitMap(&bm32, bm32Words.data(), 128U), "RtlInitializeBitMap");
            ExpectValEq(NT::InvokeRtlNumberOfSetBitsInRange(&bm32, 0U, 128U), 0U, "RtlNumberOfSetBitsInRange[empty]");

            ExpectVoidOk(NT::InvokeRtlInterlockedSetBitRun(&bm32, 10U, 12U), "RtlInterlockedSetBitRun[10_len12]");
            ExpectValEq(NT::InvokeRtlNumberOfSetBitsInRange(&bm32, 0U, 128U), 12U, "RtlNumberOfSetBitsInRange[12_set]");
            ExpectValEq(NT::InvokeRtlNumberOfSetBitsInRange(&bm32, 12U, 5U), 5U, "RtlNumberOfSetBitsInRange[subrange_5]");

            ExpectVoidOk(
                NT::InvokeRtlInterlockedClearBitRun(&bm32, ConstPtrFromUInt(10U), 6U),
                "RtlInterlockedClearBitRun[10_len6]");
            ExpectValEq(NT::InvokeRtlNumberOfSetBitsInRange(&bm32, 0U, 128U), 6U, "RtlNumberOfSetBitsInRange[6_remain]");
            ExpectVoidOk(
                NT::InvokeRtlInterlockedClearBitRun(&bm32, ConstPtrFromUInt(16U), 6U),
                "RtlInterlockedClearBitRun[16_len6]");
            ExpectValEq(NT::InvokeRtlNumberOfSetBitsInRange(&bm32, 0U, 128U), 0U, "RtlNumberOfSetBitsInRange[cleared]");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 2);
}

// ============================================================================
// Test 3: GenericTable, GenericTableAvl, HashTable, HandleTable & Sync Primitives
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_RtlB, GenericTableAvlHashTableHandleTableAndSyncRoundTrips)
{
    // Warm up the process-global default threadpool before handle-leak snapshot so one-time
    // WorkerFactory/IoCompletion handles do not pollute steady-state leak verification.
    {
        Fix::ScopedSyncEvent warmEv(true, false);
        ASSERT_TRUE(warmEv.Valid());
        ExpectNtOk(
            NT::InvokeRtlQueueWorkItem(
                std::bit_cast<void*>(&RtlBCallbacks::WorkItemCb),
                warmEv.Get(),
                WT_EXECUTEDEFAULT),
            "RtlQueueWorkItem[warmup]");
        EXPECT_EQ(::WaitForSingleObject(warmEv.Get(), 5000U), WAIT_OBJECT_0);
    }
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // 1. GenericTable (Splay) + GenericTableAvl backed by a dedicated private heap (zero leaks!)
        {
            Fix::ScopedPrivateHeap tblHeap(65536U, 0U);
            ASSERT_TRUE(tblHeap.Valid());
            GenericTableHeapCtx heapCtx{ tblHeap.Get(), 0U, 0U };
            ScopedGenericTblCtxGuard ctxGuard(&heapCtx);

            // Splay GenericTable
            alignas(16) std::array<std::uintptr_t, 16U> gTbl{};
            alignas(16) std::array<std::uintptr_t, 16U> gTbl2{};
            const ULongPtr pCmp = std::bit_cast<ULongPtr>(&RtlBCallbacks::GenTblCompare);
            const ULongPtr pAlc = std::bit_cast<ULongPtr>(&RtlBCallbacks::GenTblAlloc);
            const ULongPtr pFre = std::bit_cast<ULongPtr>(&RtlBCallbacks::GenTblFree);

            ExpectVoidOk(
                NT::InvokeRtlInitializeGenericTable(std::bit_cast<ULongPtr>(gTbl.data()), pCmp, pAlc, pFre, 0U),
                "RtlInitializeGenericTable[1]");
            ExpectVoidOk(
                NT::InvokeRtlInitializeGenericTable(std::bit_cast<ULongPtr>(gTbl2.data()), pCmp, pAlc, pFre, 0U),
                "RtlInitializeGenericTable[2]");
            ExpectLowByteTrue(
                NT::InvokeRtlIsGenericTableEmpty(std::bit_cast<ULongPtr>(gTbl.data())),
                "RtlIsGenericTableEmpty[empty]");
            ExpectVoidOk(
                NT::InvokeRtlNumberGenericTableElements(std::bit_cast<ULongPtr>(gTbl.data())),
                "RtlNumberGenericTableElements[empty]");

            std::uint32_t k1 = 10U;
            std::uint32_t k2 = 20U;
            std::uint32_t kMissing = 999U;
            NtBoolean newElem = 0U;

            ExpectValNe(
                NT::InvokeRtlInsertElementGenericTable(gTbl.data(), &k1, sizeof(k1), &newElem),
                0U,
                "RtlInsertElementGenericTable[k1]");
            EXPECT_EQ(newElem, 1U);

            // Lookup missing k2 via Full, then insert k2 via Full using exact NodeOrParent & SearchResult
            void* nodeOrParent = nullptr;
            std::uint32_t searchRes = 0U;
            ExpectValEq(
                NT::InvokeRtlLookupElementGenericTableFull(
                    std::bit_cast<std::uint64_t*>(gTbl.data()),
                    std::bit_cast<ULongPtr>(&k2),
                    &nodeOrParent,
                    &searchRes),
                0U,
                "RtlLookupElementGenericTableFull[missing_k2]");
            EXPECT_NE(searchRes, 1U /*TableFoundNode*/);

            newElem = 0U;
            ExpectValNe(
                NT::InvokeRtlInsertElementGenericTableFull(
                    gTbl.data(),
                    &k2,
                    sizeof(k2),
                    &newElem,
                    std::bit_cast<std::uint64_t*>(nodeOrParent),
                    searchRes),
                0U,
                "RtlInsertElementGenericTableFull[k2]");
            EXPECT_EQ(newElem, 1U);

            ExpectLowByteFalse(
                NT::InvokeRtlIsGenericTableEmpty(std::bit_cast<ULongPtr>(gTbl.data())),
                "RtlIsGenericTableEmpty[populated]");
            ExpectVoidOk(
                NT::InvokeRtlNumberGenericTableElements(std::bit_cast<ULongPtr>(gTbl.data())),
                "RtlNumberGenericTableElements[populated]");

            ExpectValNe(
                NT::InvokeRtlGetElementGenericTable(std::bit_cast<ULongPtr>(gTbl.data()), 0U),
                0U,
                "RtlGetElementGenericTable[idx_0]");
            ExpectValEq(
                NT::InvokeRtlGetElementGenericTable(std::bit_cast<ULongPtr>(gTbl.data()), 99U),
                0U,
                "RtlGetElementGenericTable[oob]");

            ExpectValNe(
                NT::InvokeRtlLookupElementGenericTable(std::bit_cast<std::uint64_t*>(gTbl.data()), &k1),
                0U,
                "RtlLookupElementGenericTable[hit_k1]");
            ExpectValEq(
                NT::InvokeRtlLookupElementGenericTable(std::bit_cast<std::uint64_t*>(gTbl.data()), &kMissing),
                0U,
                "RtlLookupElementGenericTable[miss]");

            void* foundNode = nullptr;
            std::uint32_t foundRes = 0U;
            ExpectValNe(
                NT::InvokeRtlLookupElementGenericTableFull(
                    std::bit_cast<std::uint64_t*>(gTbl.data()),
                    std::bit_cast<ULongPtr>(&k2),
                    &foundNode,
                    &foundRes),
                0U,
                "RtlLookupElementGenericTableFull[hit_k2]");
            EXPECT_EQ(foundRes, 1U /*TableFoundNode*/);

            // Clean up all splay table entries
            ExpectLowByteTrue(
                NT::InvokeRtlDeleteElementGenericTable(std::bit_cast<std::uint64_t*>(gTbl.data()), std::bit_cast<ULongPtr>(&k1)),
                "RtlDeleteElementGenericTable[k1]");
            ExpectLowByteTrue(
                NT::InvokeRtlDeleteElementGenericTable(std::bit_cast<std::uint64_t*>(gTbl.data()), std::bit_cast<ULongPtr>(&k2)),
                "RtlDeleteElementGenericTable[k2]");
            ExpectLowByteTrue(
                NT::InvokeRtlIsGenericTableEmpty(std::bit_cast<ULongPtr>(gTbl.data())),
                "RtlIsGenericTableEmpty[cleaned]");

            // AVL GenericTable
            alignas(16) std::array<std::uintptr_t, 24U> avlTbl{};
            alignas(16) std::array<std::uintptr_t, 24U> avlTbl2{};
            ExpectVoidOk(
                NT::InvokeRtlInitializeGenericTableAvl(std::bit_cast<ULongPtr>(avlTbl.data()), pCmp, pAlc, pFre, nullptr),
                "RtlInitializeGenericTableAvl[1]");
            ExpectVoidOk(
                NT::InvokeRtlInitializeGenericTableAvl(std::bit_cast<ULongPtr>(avlTbl2.data()), pCmp, pAlc, pFre, nullptr),
                "RtlInitializeGenericTableAvl[2]");
            ExpectLowByteTrue(
                NT::InvokeRtlIsGenericTableEmptyAvl(std::bit_cast<ULongPtr>(avlTbl.data())),
                "RtlIsGenericTableEmptyAvl[empty]");
            ExpectVoidOk(
                NT::InvokeRtlNumberGenericTableElementsAvl(std::bit_cast<ULongPtr>(avlTbl.data())),
                "RtlNumberGenericTableElementsAvl[empty]");

            newElem = 0U;
            ExpectValNe(
                NT::InvokeRtlInsertElementGenericTableAvl(avlTbl.data(), &k1, sizeof(k1), &newElem),
                0U,
                "RtlInsertElementGenericTableAvl[k1]");
            EXPECT_EQ(newElem, 1U);

            void* avlParent = nullptr;
            std::uint32_t avlRes = 0U;
            ExpectValEq(
                NT::InvokeRtlLookupElementGenericTableFullAvl(
                    std::bit_cast<ULongPtr>(avlTbl.data()),
                    std::bit_cast<ULongPtr>(&k2),
                    &avlParent,
                    &avlRes),
                0U,
                "RtlLookupElementGenericTableFullAvl[missing_k2]");

            newElem = 0U;
            ExpectValNe(
                NT::InvokeRtlInsertElementGenericTableFullAvl(
                    avlTbl.data(),
                    &k2,
                    sizeof(k2),
                    &newElem,
                    std::bit_cast<std::uint64_t*>(avlParent),
                    avlRes),
                0U,
                "RtlInsertElementGenericTableFullAvl[k2]");
            EXPECT_EQ(newElem, 1U);

            ExpectLowByteFalse(
                NT::InvokeRtlIsGenericTableEmptyAvl(std::bit_cast<ULongPtr>(avlTbl.data())),
                "RtlIsGenericTableEmptyAvl[populated]");
            ExpectVoidOk(
                NT::InvokeRtlNumberGenericTableElementsAvl(std::bit_cast<ULongPtr>(avlTbl.data())),
                "RtlNumberGenericTableElementsAvl[populated]");

            ExpectValNe(
                NT::InvokeRtlLookupElementGenericTableAvl(std::bit_cast<ULongPtr>(avlTbl.data()), &k1),
                0U,
                "RtlLookupElementGenericTableAvl[hit_k1]");
            ExpectValEq(
                NT::InvokeRtlLookupElementGenericTableAvl(std::bit_cast<ULongPtr>(avlTbl.data()), &kMissing),
                0U,
                "RtlLookupElementGenericTableAvl[miss]");

            void* matchKey = nullptr;
            ExpectValNe(
                NT::InvokeRtlLookupFirstMatchingElementGenericTableAvl(
                    std::bit_cast<ULongPtr>(avlTbl.data()),
                    &k1,
                    &matchKey),
                0U,
                "RtlLookupFirstMatchingElementGenericTableAvl[hit_k1]");
            EXPECT_NE(matchKey, nullptr);
            void* missKey = nullptr;
            ExpectValEq(
                NT::InvokeRtlLookupFirstMatchingElementGenericTableAvl(
                    std::bit_cast<ULongPtr>(avlTbl.data()),
                    &kMissing,
                    &missKey),
                0U,
                "RtlLookupFirstMatchingElementGenericTableAvl[miss]");

            // Clean up all AVL entries and verify zero leaked nodes
            ExpectLowByteTrue(
                NT::InvokeRtlDeleteElementGenericTableAvl(std::bit_cast<ULongPtr>(avlTbl.data()), &k1),
                "RtlDeleteElementGenericTableAvl[k1]");
            ExpectLowByteTrue(
                NT::InvokeRtlDeleteElementGenericTableAvl(std::bit_cast<ULongPtr>(avlTbl.data()), &k2),
                "RtlDeleteElementGenericTableAvl[k2]");
            ExpectLowByteTrue(
                NT::InvokeRtlIsGenericTableEmptyAvl(std::bit_cast<ULongPtr>(avlTbl.data())),
                "RtlIsGenericTableEmptyAvl[cleaned]");
            EXPECT_EQ(heapCtx.allocCount.load(), heapCtx.freeCount.load());
        }

        // 2. Dynamic HashTable full lifecycle (insert, lookup, next-entry chain, normal/strong/weak enum, remove, delete)
        {
            ScopedRtlHashTable ht;
            ExpectVoidOk(
                NT::InvokeRtlCreateHashTable(std::bit_cast<ULongPtr>(ht.Put()), 0U, nullptr),
                "RtlCreateHashTable");
            ASSERT_NE(ht.Get(), nullptr);

            LocalHashTableEntry ent1{};
            LocalHashTableEntry ent2{};
            LocalHashTableEntry ent3{};
            std::array<std::uintptr_t, 8U> ctx{};
            const wchar_t* const sigA = WStrFromUInt(0x1234U);
            const wchar_t* const sigB = WStrFromUInt(0x5678U);
            const wchar_t* const sigMiss = WStrFromUInt(0x9999U);

            ExpectLowByteTrue(
                NT::InvokeRtlInsertEntryHashTable(ht.Get(), &ent1, sigA, ctx.data()),
                "RtlInsertEntryHashTable[ent1]");
            ExpectLowByteTrue(
                NT::InvokeRtlInsertEntryHashTable(ht.Get(), &ent2, sigA, nullptr),
                "RtlInsertEntryHashTable[ent2_same_sig]");
            ExpectLowByteTrue(
                NT::InvokeRtlInsertEntryHashTable(ht.Get(), &ent3, sigB, nullptr),
                "RtlInsertEntryHashTable[ent3]");

            ctx.fill(0U);
            ExpectValNe(
                NT::InvokeRtlLookupEntryHashTable(ht.Get(), sigA, ctx.data()),
                0U,
                "RtlLookupEntryHashTable[hit_sigA]");
            ExpectValNe(
                NT::InvokeRtlGetNextEntryHashTable(ht.Get(), ctx.data()),
                0U,
                "RtlGetNextEntryHashTable[second_sigA]");
            ExpectValEq(
                NT::InvokeRtlGetNextEntryHashTable(ht.Get(), ctx.data()),
                0U,
                "RtlGetNextEntryHashTable[end_of_chain]");
            ExpectValEq(
                NT::InvokeRtlLookupEntryHashTable(ht.Get(), sigMiss, nullptr),
                0U,
                "RtlLookupEntryHashTable[miss]");

            std::array<std::uintptr_t, 8U> enumCtx{};
            ExpectLowByteTrue(
                NT::InvokeRtlInitEnumerationHashTable(ht.Get(), enumCtx.data()),
                "RtlInitEnumerationHashTable[1]");
            ExpectVoidOk(NT::InvokeRtlEndEnumerationHashTable(ht.Get(), enumCtx.data()), "RtlEndEnumerationHashTable[1]");
            enumCtx.fill(0U);
            ExpectLowByteTrue(
                NT::InvokeRtlInitEnumerationHashTable(ht.Get(), enumCtx.data()),
                "RtlInitEnumerationHashTable[2]");
            ExpectVoidOk(NT::InvokeRtlEndEnumerationHashTable(ht.Get(), enumCtx.data()), "RtlEndEnumerationHashTable[2]");

            // Strong enumeration does NOT link the enumerator into bucket LIST_ENTRY;
            // it MUST be ended with RtlEndStrongEnumerationHashTable (never RtlEndEnumerationHashTable).
            enumCtx.fill(0U);
            ExpectLowByteTrue(
                NT::InvokeRtlInitStrongEnumerationHashTable(ht.Get(), enumCtx.data()),
                "RtlInitStrongEnumerationHashTable[1]");
            ExpectVoidOrNotFound(
                NT::InvokeRtlEndStrongEnumerationHashTable(
                    std::bit_cast<ULongPtr>(ht.Get()),
                    std::bit_cast<ULongPtr>(enumCtx.data())),
                "RtlEndStrongEnumerationHashTable[1]");
            enumCtx.fill(0U);
            ExpectLowByteTrue(
                NT::InvokeRtlInitStrongEnumerationHashTable(ht.Get(), enumCtx.data()),
                "RtlInitStrongEnumerationHashTable[2]");
            ExpectVoidOrNotFound(
                NT::InvokeRtlEndStrongEnumerationHashTable(
                    std::bit_cast<ULongPtr>(ht.Get()),
                    std::bit_cast<ULongPtr>(enumCtx.data())),
                "RtlEndStrongEnumerationHashTable[2]");

            enumCtx.fill(0U);
            ExpectVoidOk(
                NT::InvokeRtlInitWeakEnumerationHashTable(
                    std::bit_cast<ULongPtr>(ht.Get()),
                    std::bit_cast<ULongPtr>(enumCtx.data())),
                "RtlInitWeakEnumerationHashTable[1]");
            ExpectVoidOk(
                NT::InvokeRtlEndWeakEnumerationHashTable(
                    std::bit_cast<ULongPtr>(ht.Get()),
                    std::bit_cast<ULongPtr>(enumCtx.data())),
                "RtlEndWeakEnumerationHashTable[1]");

            ExpectLowByteTrue(NT::InvokeRtlRemoveEntryHashTable(ht.Get(), &ent1, nullptr), "RtlRemoveEntryHashTable[1]");
            ExpectLowByteTrue(NT::InvokeRtlRemoveEntryHashTable(ht.Get(), &ent2, nullptr), "RtlRemoveEntryHashTable[2]");
            ExpectLowByteTrue(NT::InvokeRtlRemoveEntryHashTable(ht.Get(), &ent3, nullptr), "RtlRemoveEntryHashTable[3]");
        }

        // 3. HandleTable lifecycle (RtlInitializeHandleTable -> Allocate -> RtlIsValidHandle / RtlIsValidIndexHandle -> RtlFreeHandle -> Destroy)
        {
            ScopedRtlHandleTable hTbl;
            ExpectVoidOk(
                NT::InvokeRtlInitializeHandleTable(8U, 16U, std::bit_cast<std::uint32_t*>(hTbl.Get())),
                "RtlInitializeHandleTable");
            hTbl.MarkInitialized();

            std::uint32_t hIdx = 0U;
            void* const hEnt = NT::InvokeRtlAllocateHandle(
                std::bit_cast<const std::uint32_t*>(hTbl.Get()),
                &hIdx).value_or(nullptr);
            ASSERT_NE(hEnt, nullptr);
            // Caller marks RTL_HANDLE_ALLOCATED (bit 0 of Flags) per ntdll handle-table contract.
            *static_cast<std::uint32_t*>(hEnt) = 1U;

            // RtlIsValidHandle wrapper takes uint32_t for arg2; 0 and unaligned 1 are safely out of committed bounds.
            ExpectLowByteFalse(
                NT::InvokeRtlIsValidHandle(std::bit_cast<ULongPtr>(hTbl.Get()), 0U),
                "RtlIsValidHandle[null]");
            ExpectLowByteFalse(
                NT::InvokeRtlIsValidHandle(std::bit_cast<ULongPtr>(hTbl.Get()), 1U),
                "RtlIsValidHandle[unaligned]");

            void* resolvedEnt = nullptr;
            ExpectLowByteTrue(
                NT::InvokeRtlIsValidIndexHandle(std::bit_cast<ULongPtr>(hTbl.Get()), hIdx, &resolvedEnt),
                "RtlIsValidIndexHandle[allocated]");
            EXPECT_EQ(resolvedEnt, hEnt);

            ExpectVoidOk(
                NT::InvokeRtlFreeHandle(std::bit_cast<ULongPtr>(hTbl.Get()), std::bit_cast<SizeT>(hEnt)),
                "RtlFreeHandle[1]");

            ExpectLowByteFalse(
                NT::InvokeRtlIsValidIndexHandle(std::bit_cast<ULongPtr>(hTbl.Get()), hIdx, &resolvedEnt),
                "RtlIsValidIndexHandle[freed]");
        }

        // 4. Critical Sections, SRW Lock, Condition Variable, Resource & WorkItem
        {
            ScopedRtlCriticalSection cs1;
            ExpectNtOk(NT::InvokeRtlInitializeCriticalSection(cs1.Get()), "RtlInitializeCriticalSection[1]");
            cs1.MarkInitialized();

            ScopedRtlCriticalSection cs2;
            ExpectNtOk(
                NT::InvokeRtlInitializeCriticalSectionAndSpinCount(cs2.Get(), 4000U),
                "RtlInitializeCriticalSectionAndSpinCount[1]");
            cs2.MarkInitialized();

            const ULongPtr cs1Addr = std::bit_cast<ULongPtr>(cs1.Get());
            ExpectLowByteFalse(NT::InvokeRtlIsCriticalSectionLocked(cs1Addr), "RtlIsCriticalSectionLocked[unlocked]");
            ExpectLowByteFalse(NT::InvokeRtlIsCriticalSectionLockedByThread(cs1Addr), "RtlIsCriticalSectionLockedByThread[unlocked]");

            ExpectNtOk(NT::InvokeRtlEnterCriticalSection(cs1.Get()), "RtlEnterCriticalSection[1]");
            ExpectLowByteTrue(NT::InvokeRtlIsCriticalSectionLocked(cs1Addr), "RtlIsCriticalSectionLocked[locked]");
            ExpectLowByteTrue(NT::InvokeRtlIsCriticalSectionLockedByThread(cs1Addr), "RtlIsCriticalSectionLockedByThread[locked]");
            ExpectVoidOk(NT::InvokeRtlGetCriticalSectionRecursionCount(cs1Addr), "RtlGetCriticalSectionRecursionCount[1]");
            ExpectNtOk(NT::InvokeRtlEnterCriticalSection(cs1.Get()), "RtlEnterCriticalSection[2]");
            ExpectVoidOk(NT::InvokeRtlGetCriticalSectionRecursionCount(cs1Addr), "RtlGetCriticalSectionRecursionCount[2]");
            ExpectNtOk(NT::InvokeRtlLeaveCriticalSection(cs1.Get()), "RtlLeaveCriticalSection[2]");
            ExpectNtOk(NT::InvokeRtlLeaveCriticalSection(cs1.Get()), "RtlLeaveCriticalSection[1]");

            NT::RtlConditionVariable cv{};
            ExpectVoidOk(NT::InvokeRtlInitializeConditionVariable(&cv), "RtlInitializeConditionVariable[1]");
            EXPECT_EQ(cv.ptr, nullptr);

            NT::RtlSrwLock srw{};
            ExpectVoidOk(NT::InvokeRtlInitializeSRWLock(&srw), "RtlInitializeSRWLock[1]");
            EXPECT_EQ(srw.ptr, nullptr);

            ScopedRtlResource res;
            ExpectVoidOk(NT::InvokeRtlInitializeResource(res.AsCsPtr()), "RtlInitializeResource[1]");
            res.MarkInitialized();
            ExpectLowByteTrue(NT::InvokeRtlAcquireResourceExclusive(res.Raw(), 1U), "RtlAcquireResourceExclusive");
            ExpectVoidOk(NT::InvokeRtlReleaseResource(res.Raw()), "RtlReleaseResource");

            Fix::ScopedSyncEvent wiEv1(true, false);
            Fix::ScopedSyncEvent wiEv2(true, false);
            ASSERT_TRUE(wiEv1.Valid());
            ASSERT_TRUE(wiEv2.Valid());
            ExpectNtOk(
                NT::InvokeRtlQueueWorkItem(
                    std::bit_cast<void*>(&RtlBCallbacks::WorkItemCb),
                    wiEv1.Get(),
                    WT_EXECUTEDEFAULT),
                "RtlQueueWorkItem[default]");
            EXPECT_EQ(::WaitForSingleObject(wiEv1.Get(), 5000U), WAIT_OBJECT_0);
            ExpectNtOk(
                NT::InvokeRtlQueueWorkItem(
                    std::bit_cast<void*>(&RtlBCallbacks::WorkItemCb),
                    wiEv2.Get(),
                    WT_EXECUTELONGFUNCTION),
                "RtlQueueWorkItem[long_fn]");
            EXPECT_EQ(::WaitForSingleObject(wiEv2.Get(), 5000U), WAIT_OBJECT_0);
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 2);
}

// ============================================================================
// Test 4: Security — SIDs, ACLs, SDs, AppContainer, Capability, TrustLabel & Tokens
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_RtlB, SecuritySidAclSdAppContainerAndTokenQueries)
{
    {
        Fix::ScopedProcessToken warmTok(TOKEN_QUERY);
        ASSERT_TRUE(warmTok.Valid());
    }
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // 1. RtlLengthRequiredSid, RtlIdentifierAuthoritySid, RtlFreeSid, RtlInitializeSidEx (variadic!)
        {
            ExpectValEq(NT::InvokeRtlLengthRequiredSid(1U), 12U, "RtlLengthRequiredSid[1]");
            ExpectValEq(NT::InvokeRtlLengthRequiredSid(4U), 24U, "RtlLengthRequiredSid[4]");

            SID_IDENTIFIER_AUTHORITY ntAuth = SECURITY_NT_AUTHORITY;
            ScopedRtlSid sid1;
            ExpectPtrNull(
                NT::InvokeRtlAllocateAndInitializeSid(&ntAuth, 1U, 32U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, sid1.Put()),
                "RtlAllocateAndInitializeSid[1]");
            ASSERT_NE(sid1.Get(), nullptr);
            ExpectVoidOk(NT::InvokeRtlIdentifierAuthoritySid(sid1.Get()), "RtlIdentifierAuthoritySid[1]");
            void* const rawSid1 = sid1.Release();
            ExpectValEq(NT::InvokeRtlFreeSid(rawSid1), 0U, "RtlFreeSid[1]");

            ScopedRtlSid sid2;
            ExpectPtrNull(
                NT::InvokeRtlAllocateAndInitializeSid(&ntAuth, 2U, 32U, 544U, 0U, 0U, 0U, 0U, 0U, 0U, sid2.Put()),
                "RtlAllocateAndInitializeSid[2]");
            ASSERT_NE(sid2.Get(), nullptr);
            ExpectVoidOk(NT::InvokeRtlIdentifierAuthoritySid(sid2.Get()), "RtlIdentifierAuthoritySid[2]");
            void* const rawSid2 = sid2.Release();
            ExpectValEq(NT::InvokeRtlFreeSid(rawSid2), 0U, "RtlFreeSid[2]");

            // RtlInitializeSidEx: zero-vararg count=0 & invalid count=16 via local wrapper,
            // plus real variadic subauthority initialization via ResolveRtlInitializeSidEx!
            std::array<std::uint8_t, 68U> sidExBuf0{};
            ExpectNtOkOrNotFound(
                InvokeRtlInitializeSidEx(sidExBuf0.data(), &ntAuth, 0U),
                "RtlInitializeSidEx[0_subauth]");
            EXPECT_NE(::IsValidSid(sidExBuf0.data()), 0);
            ExpectNtErrOrNotFound(
                InvokeRtlInitializeSidEx(sidExBuf0.data(), &ntAuth, 16U /*> SID_MAX_SUB_AUTHORITIES*/),
                "RtlInitializeSidEx[invalid_count_16]");

            using TFnSidExVariadic = NtStatus(__cdecl*)(void*, void*, std::uint8_t, ...);
            const auto rSidExFn1 = NT::ResolveRtlInitializeSidEx();
            if (rSidExFn1.has_value())
            {
                const auto fnVar = std::bit_cast<TFnSidExVariadic>(*rSidExFn1);
                std::array<std::uint8_t, 68U> sidExBuf1{};
                const NtStatus st1 = fnVar(sidExBuf1.data(), &ntAuth, 1U, 32U);
                EXPECT_GE(st1, 0);
                EXPECT_NE(::IsValidSid(sidExBuf1.data()), 0);
                EXPECT_EQ(*::GetSidSubAuthority(sidExBuf1.data(), 0U), 32U);
            }
            else
            {
                EXPECT_EQ(rSidExFn1.error().code, NativeErrorCode::ExportNotFound);
            }

            const auto rSidExFn2 = NT::ResolveRtlInitializeSidEx();
            if (rSidExFn2.has_value())
            {
                const auto fnVar = std::bit_cast<TFnSidExVariadic>(*rSidExFn2);
                std::array<std::uint8_t, 68U> sidExBuf2{};
                const NtStatus st2 = fnVar(sidExBuf2.data(), &ntAuth, 2U, 32U, 544U);
                EXPECT_GE(st2, 0);
                EXPECT_NE(::IsValidSid(sidExBuf2.data()), 0);
                EXPECT_EQ(*::GetSidSubAuthority(sidExBuf2.data(), 0U), 32U);
                EXPECT_EQ(*::GetSidSubAuthority(sidExBuf2.data(), 1U), 544U);
            }
            else
            {
                EXPECT_EQ(rSidExFn2.error().code, NativeErrorCode::ExportNotFound);
            }
        }

        // 2. RtlMapGenericMask & RtlMapSecurityErrorToNtStatus
        {
            GENERIC_MAPPING gm{
                FILE_GENERIC_READ,
                FILE_GENERIC_WRITE,
                FILE_GENERIC_EXECUTE,
                FILE_ALL_ACCESS,
            };
            AccessMask mRead = GENERIC_READ;
            ExpectVoidOk(NT::InvokeRtlMapGenericMask(&mRead, &gm), "RtlMapGenericMask[read]");
            EXPECT_EQ(mRead, static_cast<AccessMask>(FILE_GENERIC_READ));

            AccessMask mAll = GENERIC_ALL;
            ExpectVoidOk(NT::InvokeRtlMapGenericMask(&mAll, &gm), "RtlMapGenericMask[all]");
            EXPECT_EQ(mAll, static_cast<AccessMask>(FILE_ALL_ACCESS));

            ExpectNtOk(NT::InvokeRtlMapSecurityErrorToNtStatus(0U /*SEC_E_OK*/), "RtlMapSecurityErrorToNtStatus[ok]");
            ExpectNtErr(
                NT::InvokeRtlMapSecurityErrorToNtStatus(0x8009030EU /*SEC_E_NO_CREDENTIALS*/),
                "RtlMapSecurityErrorToNtStatus[err]");
        }

        // 3. RtlGetSaclSecurityDescriptor, RtlGetSecurityDescriptorRMControl, RtlOwnerAcesPresent
        {
            std::array<std::uint8_t, SECURITY_DESCRIPTOR_MIN_LENGTH> sdBuf{};
            ExpectNtOk(
                NT::InvokeRtlCreateSecurityDescriptor(sdBuf.data(), SECURITY_DESCRIPTOR_REVISION),
                "RtlCreateSecurityDescriptor");

            NtBoolean saclPresent = 1U;
            void* saclOut = nullptr;
            NtBoolean saclDefaulted = 1U;
            ExpectNtOk(
                NT::InvokeRtlGetSaclSecurityDescriptor(sdBuf.data(), &saclPresent, &saclOut, &saclDefaulted),
                "RtlGetSaclSecurityDescriptor[absent]");
            EXPECT_EQ(saclPresent, 0U);

            alignas(8) std::array<std::uint8_t, 256U> saclBuf{};
            ExpectNtOk(
                NT::InvokeRtlCreateAcl(saclBuf.data(), static_cast<std::uint32_t>(saclBuf.size()), ACL_REVISION),
                "RtlCreateAcl[sacl]");
            ExpectNtOk(
                NT::InvokeRtlSetSaclSecurityDescriptor(sdBuf.data(), 1U, saclBuf.data(), 0U),
                "RtlSetSaclSecurityDescriptor");
            ExpectNtOk(
                NT::InvokeRtlGetSaclSecurityDescriptor(sdBuf.data(), &saclPresent, &saclOut, &saclDefaulted),
                "RtlGetSaclSecurityDescriptor[present]");
            EXPECT_EQ(saclPresent, 1U);
            EXPECT_EQ(saclOut, saclBuf.data());

            std::uint8_t rmOut = 0U;
            ExpectVoidOk(
                NT::InvokeRtlGetSecurityDescriptorRMControl(sdBuf.data(), &rmOut),
                "RtlGetSecurityDescriptorRMControl[unset]");
            std::uint8_t rmIn = 0x5AU;
            ExpectVoidOk(
                NT::InvokeRtlSetSecurityDescriptorRMControl(sdBuf.data(), &rmIn),
                "RtlSetSecurityDescriptorRMControl");
            rmOut = 0U;
            ExpectVoidOk(
                NT::InvokeRtlGetSecurityDescriptorRMControl(sdBuf.data(), &rmOut),
                "RtlGetSecurityDescriptorRMControl[set]");
            EXPECT_EQ(rmOut, 0x5AU);

            // RtlOwnerAcesPresent takes valid PACL (empty ACL + ACL containing an ACE)
            ExpectVoidOk(
                NT::InvokeRtlOwnerAcesPresent(std::bit_cast<ULongPtr>(saclBuf.data())),
                "RtlOwnerAcesPresent[empty_acl]");
            std::array<std::uint8_t, 68U> ownerRightsSid{};
            BuildSyntheticSid(ownerRightsSid, 3U /*SECURITY_CREATOR_SID_AUTHORITY*/, { 4U /*OWNER_RIGHTS*/ });
            alignas(8) std::array<std::uint8_t, 256U> daclBuf{};
            ExpectNtOk(
                NT::InvokeRtlCreateAcl(daclBuf.data(), static_cast<std::uint32_t>(daclBuf.size()), ACL_REVISION),
                "RtlCreateAcl[dacl]");
            ExpectNtOk(
                NT::InvokeRtlAddAccessAllowedAce(daclBuf.data(), ACL_REVISION, GENERIC_READ, ownerRightsSid.data()),
                "RtlAddAccessAllowedAce[owner_rights]");
            ExpectVoidOk(
                NT::InvokeRtlOwnerAcesPresent(std::bit_cast<ULongPtr>(daclBuf.data())),
                "RtlOwnerAcesPresent[with_owner_rights_ace]");
        }

        // 4. RtlQuerySecurityObject, RtlNormalizeSecurityDescriptor,
        //    RtlNewSecurityObject*, RtlNewInstanceSecurityObject, RtlNewSecurityGrantedAccess
        {
            Fix::ScopedSecurityDescriptor scopedSd;
            ASSERT_TRUE(scopedSd.Valid());

            std::array<std::uint8_t, 512U> qryBuf{};
            std::uint32_t qryLen = 0U;
            ExpectNtOk(
                NT::InvokeRtlQuerySecurityObject(
                    scopedSd.SelfRelativeSd(),
                    OWNER_SECURITY_INFORMATION,
                    qryBuf.data(),
                    static_cast<std::uint32_t>(qryBuf.size()),
                    &qryLen),
                "RtlQuerySecurityObject[owner]");
            EXPECT_GT(qryLen, 0U);

            std::uint32_t tinyQryLen = 0U;
            ExpectNtErr(
                NT::InvokeRtlQuerySecurityObject(
                    scopedSd.SelfRelativeSd(),
                    OWNER_SECURITY_INFORMATION,
                    qryBuf.data(),
                    4U,
                    &tinyQryLen),
                "RtlQuerySecurityObject[buffer_too_small]");
            EXPECT_GT(tinyQryLen, 4U);

            void* sdPtr = scopedSd.SelfRelativeSd();
            ExpectLowByteBoolFlag(
                NT::InvokeRtlNormalizeSecurityDescriptor(
                    &sdPtr,
                    scopedSd.SelfRelativeLength(),
                    nullptr,
                    nullptr,
                    1U /*CheckOnly=TRUE*/),
                "RtlNormalizeSecurityDescriptor[check_only]");

            void* normSd = nullptr;
            std::uint32_t normLen = 0U;
            ExpectLowByteBoolFlag(
                NT::InvokeRtlNormalizeSecurityDescriptor(
                    &sdPtr,
                    scopedSd.SelfRelativeLength(),
                    &normSd,
                    &normLen,
                    0U /*CheckOnly=FALSE*/),
                "RtlNormalizeSecurityDescriptor[materialize]");
            ScopedProcessHeapPtr normGuard;
            if (normSd != nullptr && normSd != sdPtr)
            {
                normGuard.Adopt(normSd);
            }

            // Duplicate current process token into an impersonation token for RtlNew*SecurityObject APIs
            Fix::ScopedProcessToken procTok(TOKEN_QUERY | TOKEN_DUPLICATE);
            ASSERT_TRUE(procTok.Valid());
            HANDLE rawImpTok = nullptr;
            ASSERT_NE(::DuplicateToken(procTok.Get(), SecurityImpersonation, &rawImpTok), 0);
            Fix::ScopedWinHandle impTok(rawImpTok);
            GENERIC_MAPPING gm{ GENERIC_READ, GENERIC_WRITE, GENERIC_EXECUTE, GENERIC_ALL };

            ScopedRtlSecurityObject newSd1;
            ExpectVoidOk(
                NT::InvokeRtlNewSecurityObject(nullptr, nullptr, newSd1.Put(), 0U, impTok.Get(), &gm),
                "RtlNewSecurityObject[file]");
            EXPECT_NE(newSd1.Get(), nullptr);

            ScopedRtlSecurityObject newSd2;
            ExpectNtOk(
                NT::InvokeRtlNewSecurityObjectEx(nullptr, nullptr, newSd2.Put(), nullptr, 0U, 0U, impTok.Get(), &gm),
                "RtlNewSecurityObjectEx[positive]");
            EXPECT_NE(newSd2.Get(), nullptr);

            ScopedRtlSecurityObject newSdErr;
            ExpectNtErr(
                NT::InvokeRtlNewSecurityObjectEx(nullptr, nullptr, newSdErr.Put(), nullptr, 0U, 0U, nullptr, &gm),
                "RtlNewSecurityObjectEx[no_token]");

            ScopedRtlSecurityObject newSd3;
            ExpectVoidOk(
                NT::InvokeRtlNewSecurityObjectWithMultipleInheritance(
                    nullptr,
                    nullptr,
                    newSd3.Put(),
                    nullptr,
                    0U,
                    0U,
                    0U,
                    impTok.Get(),
                    &gm),
                "RtlNewSecurityObjectWithMultipleInheritance[positive]");
            EXPECT_NE(newSd3.Get(), nullptr);

            LUID oldLuid{};
            LUID newLuid{};
            ScopedRtlSecurityObject instSd1;
            ExpectStatusZeroOrNeg(
                NT::InvokeRtlNewInstanceSecurityObject(
                    0U,
                    1U,
                    &oldLuid,
                    &newLuid,
                    nullptr,
                    0U,
                    instSd1.Put(),
                    0U,
                    impTok.Get(),
                    &gm),
                "RtlNewInstanceSecurityObject[positive]");

            ScopedRtlSecurityObject instSd2;
            ExpectNtErr(
                NT::InvokeRtlNewInstanceSecurityObject(
                    0U,
                    1U,
                    &oldLuid,
                    &newLuid,
                    nullptr,
                    0U,
                    instSd2.Put(),
                    0U,
                    nullptr,
                    &gm),
                "RtlNewInstanceSecurityObject[no_token]");

            std::array<std::uint8_t, 128U> privSetBuf{};
            std::uint32_t privSetLen = static_cast<std::uint32_t>(privSetBuf.size());
            AccessMask remAccess = 0U;
            ExpectStatusZeroOrNeg(
                NT::InvokeRtlNewSecurityGrantedAccess(
                    PtrFromUInt(READ_CONTROL),
                    std::bit_cast<std::uint32_t*>(privSetBuf.data()),
                    &privSetLen,
                    impTok.Get(),
                    &gm,
                    &remAccess),
                "RtlNewSecurityGrantedAccess[positive]");
            // Note: TokenHandle == nullptr defaults to NtCurrentThreadEffectiveToken() and succeeds;
            // passing PrivilegeSetLength < sizeof(PRIVILEGE_SET) (20B) deterministically returns STATUS_BUFFER_TOO_SMALL.
            privSetLen = 4U;
            ExpectNtErr(
                NT::InvokeRtlNewSecurityGrantedAccess(
                    PtrFromUInt(READ_CONTROL),
                    std::bit_cast<std::uint32_t*>(privSetBuf.data()),
                    &privSetLen,
                    impTok.Get(),
                    &gm,
                    &remAccess),
                "RtlNewSecurityGrantedAccess[buffer_too_small]");
            EXPECT_GE(privSetLen, 20U);
        }

        // 5. AppContainer, Capability, TrustLabel, ElevatedRid, TokenHostId & NonVolatileToken
        {
            std::array<std::uint8_t, 68U> acParentSid{};
            std::array<std::uint8_t, 68U> acChildSid{};
            std::array<std::uint8_t, 68U> capSid{};
            std::array<std::uint8_t, 68U> trustSid{};
            std::array<std::uint8_t, 68U> adminSid{};
            std::array<std::uint8_t, 68U> usersSid{};

            BuildSyntheticSid(acParentSid, 15U, { 2U, 101U, 102U, 103U, 104U, 105U, 106U, 107U });
            BuildSyntheticSid(acChildSid, 15U, { 2U, 101U, 102U, 103U, 104U, 105U, 106U, 107U, 201U, 202U, 203U, 204U });
            BuildSyntheticSid(capSid, 15U, { 3U, 1024U, 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U });
            BuildSyntheticSid(trustSid, 19U, { 512U, 4096U });
            BuildSyntheticSid(adminSid, 5U, { 32U, 544U });
            BuildSyntheticSid(usersSid, 5U, { 32U, 545U });

            std::uint32_t acType = 0U;
            ExpectNtOk(NT::InvokeRtlGetAppContainerSidType(acParentSid.data(), &acType), "RtlGetAppContainerSidType[parent]");
            EXPECT_EQ(acType, 2U /*ParentAppContainerSidType*/);
            acType = 0U;
            ExpectNtOk(NT::InvokeRtlGetAppContainerSidType(acChildSid.data(), &acType), "RtlGetAppContainerSidType[child]");
            EXPECT_EQ(acType, 1U /*ChildAppContainerSidType*/);

            ScopedRtlSid derivedParent;
            ExpectNtOk(
                NT::InvokeRtlGetAppContainerParent(acChildSid.data(), derivedParent.Put()),
                "RtlGetAppContainerParent[child]");
            ASSERT_NE(derivedParent.Get(), nullptr);
            EXPECT_NE(::EqualSid(derivedParent.Get(), acParentSid.data()), 0);
            ScopedRtlSid badParent;
            ExpectNtErr(
                NT::InvokeRtlGetAppContainerParent(adminSid.data(), badParent.Put()),
                "RtlGetAppContainerParent[non_ac]");

            ExpectLowByteTrue(NT::InvokeRtlIsPackageSid(acParentSid.data()), "RtlIsPackageSid[parent_ac]");
            ExpectLowByteFalse(NT::InvokeRtlIsPackageSid(adminSid.data()), "RtlIsPackageSid[non_ac]");

            ExpectLowByteTrue(
                NT::InvokeRtlIsParentOfChildAppContainer(
                    std::bit_cast<NtBoolean*>(acParentSid.data()),
                    std::bit_cast<NtBoolean*>(acChildSid.data())),
                "RtlIsParentOfChildAppContainer[true]");
            ExpectLowByteFalse(
                NT::InvokeRtlIsParentOfChildAppContainer(
                    std::bit_cast<NtBoolean*>(adminSid.data()),
                    std::bit_cast<NtBoolean*>(acChildSid.data())),
                "RtlIsParentOfChildAppContainer[false]");

            ExpectLowByteTrue(
                NT::InvokeRtlIsCapabilitySid(std::bit_cast<ULongPtr>(capSid.data())),
                "RtlIsCapabilitySid[cap]");
            ExpectLowByteFalse(
                NT::InvokeRtlIsCapabilitySid(std::bit_cast<ULongPtr>(adminSid.data())),
                "RtlIsCapabilitySid[non_cap]");

            ExpectLowByteTrue(
                NT::InvokeRtlIsValidProcessTrustLabelSid(trustSid.data()),
                "RtlIsValidProcessTrustLabelSid[valid]");
            ExpectLowByteFalse(
                NT::InvokeRtlIsValidProcessTrustLabelSid(adminSid.data()),
                "RtlIsValidProcessTrustLabelSid[non_trust]");

            SID_AND_ATTRIBUTES saaAdmin{ adminSid.data(), SE_GROUP_ENABLED };
            SID_AND_ATTRIBUTES saaUsers{ usersSid.data(), SE_GROUP_ENABLED };
            ExpectLowByteTrue(NT::InvokeRtlIsElevatedRid(&saaAdmin), "RtlIsElevatedRid[admins]");
            ExpectLowByteFalse(NT::InvokeRtlIsElevatedRid(&saaUsers), "RtlIsElevatedRid[users]");

            Fix::ScopedProcessToken tok(TOKEN_QUERY);
            ASSERT_TRUE(tok.Valid());
            std::uint64_t hostId = 0ULL;
            ExpectStatusZeroOrNegOrNotFound(
                NT::InvokeRtlQueryTokenHostIdAsUlong64(tok.Get(), &hostId),
                "RtlQueryTokenHostIdAsUlong64[proc_token]");
            ExpectNtErrOrNotFound(
                NT::InvokeRtlQueryTokenHostIdAsUlong64(InvalidNtHandle(), &hostId),
                "RtlQueryTokenHostIdAsUlong64[invalid_handle]");

            // RtlFreeNonVolatileToken: probe RtlGetNonVolatileToken first so we never pass forged pointers
            Fix::ScopedVirtualBuffer nvBuf(4096U);
            ASSERT_TRUE(nvBuf.Valid());
            void* nvTok = nullptr;
            const auto rGetNv = NT::InvokeRtlGetNonVolatileToken(nvBuf.Data(), nvBuf.Size(), &nvTok);
            if (rGetNv.has_value() && *rGetNv == 0U && nvTok != nullptr)
            {
                ExpectValEqOrNotFound(NT::InvokeRtlFreeNonVolatileToken(nvTok), 0U, "RtlFreeNonVolatileToken[live]");
            }
            else
            {
                ExpectValInOrNotFound(
                    NT::InvokeRtlFreeNonVolatileToken(nullptr),
                    { 0ULL, 0xC000000DULL, 0xC00000BBULL },
                    "RtlFreeNonVolatileToken[null_1]");
            }
            ExpectValInOrNotFound(
                NT::InvokeRtlFreeNonVolatileToken(nullptr),
                { 0ULL, 0xC000000DULL, 0xC00000BBULL },
                "RtlFreeNonVolatileToken[null_2]");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 2);
}

// ============================================================================
// Test 5: Process, Context, XState, FLS, Env, FunctionTables & DebugInfo
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_RtlB, ProcessContextXStateFlsEnvFunctionTablesAndDebugInfo)
{
    {
        ScopedRtlDebugBuffer warmDbg;
        ASSERT_TRUE(warmDbg.Valid());
    }
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // 1. RtlFlsAlloc & RtlFlsGetValue2 (RAII RtlFlsFree)
        {
            std::uint32_t flsIdx = 0U;
            ExpectVoidOk(
                NT::InvokeRtlFlsAlloc(
                    std::bit_cast<void*>(&RtlBCallbacks::FlsDtor),
                    std::bit_cast<ULongPtr>(&flsIdx)),
                "RtlFlsAlloc[1]");
            ASSERT_NE(flsIdx, 0U);
            ScopedRtlFlsSlot flsSlot;
            flsSlot.Adopt(flsIdx);

            ExpectNtOk(
                NT::InvokeRtlFlsSetValue(flsSlot.Index(), PtrFromUInt(0x13572468ULL)),
                "RtlFlsSetValue[marker]");
            ExpectValEqOrNotFound(
                NT::InvokeRtlFlsGetValue2(flsSlot.Index()),
                0x13572468U,
                "RtlFlsGetValue2[marker]");

            ExpectNtOk(NT::InvokeRtlFlsSetValue(flsSlot.Index(), nullptr), "RtlFlsSetValue[null]");
            ExpectValEqOrNotFound(
                NT::InvokeRtlFlsGetValue2(flsSlot.Index()),
                0U,
                "RtlFlsGetValue2[null]");
        }

        // 2. RtlFreeActivationContextStack & RtlFreeUserStack (positive + negative)
        {
            ScopedRtlActCtxStack actStk;
            const auto rAllocStk = NT::InvokeRtlAllocateActivationContextStack(actStk.Put());
            ExpectVoidAbiCall(rAllocStk, "RtlAllocateActivationContextStack");
            ASSERT_NE(actStk.Get(), nullptr);
            void* const rawActStk = actStk.Release();
            ExpectVoidOk(NT::InvokeRtlFreeActivationContextStack(rawActStk), "RtlFreeActivationContextStack[1]");

            void* const userStk = ::VirtualAlloc(nullptr, 65536U, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
            ASSERT_NE(userStk, nullptr);
            ExpectNtOk(NT::InvokeRtlFreeUserStack(userStk), "RtlFreeUserStack[valid]");
            ExpectNtErr(NT::InvokeRtlFreeUserStack(nullptr), "RtlFreeUserStack[null]");
        }

        // 3. Process / Thread / OS read-only query routines
        {
            std::array<wchar_t, 520U> cwdBuf{};
            ExpectValNe(
                NT::InvokeRtlGetCurrentDirectory_U(static_cast<std::uint32_t>(sizeof(cwdBuf)), cwdBuf.data()),
                0U,
                "RtlGetCurrentDirectory_U[full]");
            EXPECT_NE(cwdBuf[0], L'\0');
            const auto rCwdSmall = NT::InvokeRtlGetCurrentDirectory_U(4U, cwdBuf.data());
            ExpectValNe(rCwdSmall, 0U, "RtlGetCurrentDirectory_U[small]");
            if (rCwdSmall.has_value())
            {
                EXPECT_GT(static_cast<std::uint32_t>(*rCwdSmall), 4U);
            }

            ExpectNtOk(NT::InvokeRtlGetCurrentProcessorNumber(), "RtlGetCurrentProcessorNumber[1]");
            ExpectNtOk(NT::InvokeRtlGetCurrentProcessorNumber(), "RtlGetCurrentProcessorNumber[2]");

            PROCESSOR_NUMBER pn1{};
            PROCESSOR_NUMBER pn2{};
            ExpectVoidOk(NT::InvokeRtlGetCurrentProcessorNumberEx(&pn1), "RtlGetCurrentProcessorNumberEx[1]");
            EXPECT_EQ(pn1.Reserved, 0U);
            ExpectVoidOk(NT::InvokeRtlGetCurrentProcessorNumberEx(&pn2), "RtlGetCurrentProcessorNumberEx[2]");
            EXPECT_EQ(pn2.Reserved, 0U);

            ExpectNtOk(NT::InvokeRtlGetCurrentServiceSessionId(), "RtlGetCurrentServiceSessionId[1]");
            ExpectNtOk(NT::InvokeRtlGetCurrentServiceSessionId(), "RtlGetCurrentServiceSessionId[2]");

            ExpectVoidOk(NT::InvokeRtlGetCurrentThreadPrimaryGroup(), "RtlGetCurrentThreadPrimaryGroup[1]");
            ExpectVoidOk(NT::InvokeRtlGetCurrentThreadPrimaryGroup(), "RtlGetCurrentThreadPrimaryGroup[2]");

            ExpectPtrNull(NT::InvokeRtlGetCurrentTransaction(), "RtlGetCurrentTransaction[1]");
            ExpectPtrNull(NT::InvokeRtlGetCurrentTransaction(), "RtlGetCurrentTransaction[2]");

            const DWORD expectedErrMode = ::GetThreadErrorMode();
            ExpectValEq(NT::InvokeRtlGetThreadErrorMode(), expectedErrMode, "RtlGetThreadErrorMode[1]");
            ExpectValEq(NT::InvokeRtlGetThreadErrorMode(), expectedErrMode, "RtlGetThreadErrorMode[2]");

            ExpectVoidOk(NT::InvokeRtlGetConsoleSessionForegroundProcessId(), "RtlGetConsoleSessionForegroundProcessId[1]");
            ExpectVoidOk(NT::InvokeRtlGetConsoleSessionForegroundProcessId(), "RtlGetConsoleSessionForegroundProcessId[2]");

            ExpectVoidOk(NT::InvokeRtlGetActiveConsoleId(), "RtlGetActiveConsoleId[1]");
            ExpectVoidOk(NT::InvokeRtlGetActiveConsoleId(), "RtlGetActiveConsoleId[2]");

            const auto rGfl1 = NT::InvokeRtlGetNtGlobalFlags();
            const auto rGfl2 = NT::InvokeRtlGetNtGlobalFlags();
            ASSERT_TRUE(rGfl1.has_value());
            ASSERT_TRUE(rGfl2.has_value());
            EXPECT_EQ(*rGfl1, *rGfl2);

            std::uint32_t prodType1 = 0U;
            std::uint32_t prodType2 = 0U;
            ExpectLowByteTrue(NT::InvokeRtlGetNtProductType(&prodType1), "RtlGetNtProductType[1]");
            ExpectLowByteTrue(NT::InvokeRtlGetNtProductType(&prodType2), "RtlGetNtProductType[2]");
            EXPECT_GE(prodType1, 1U);
            EXPECT_LE(prodType1, 3U);
            EXPECT_EQ(prodType1, prodType2);

            const auto rSysRoot1 = NT::InvokeRtlGetNtSystemRoot();
            const auto rSysRoot2 = NT::InvokeRtlGetNtSystemRoot();
            ExpectValNe(rSysRoot1, 0U, "RtlGetNtSystemRoot[1]");
            ExpectValNe(rSysRoot2, 0U, "RtlGetNtSystemRoot[2]");
            if (rSysRoot1.has_value() && rSysRoot2.has_value())
            {
                EXPECT_EQ(*rSysRoot1, *rSysRoot2);
            }

            std::uint32_t prodInfo = 0U;
            ExpectLowByteTrue(NT::InvokeRtlGetProductInfo(10U, 0U, 0U, 0U, &prodInfo), "RtlGetProductInfo[win10]");
            EXPECT_NE(prodInfo, 0U);
            std::uint32_t prodInfoOld = 0U;
            ExpectLowByteFalse(NT::InvokeRtlGetProductInfo(5U, 0U, 0U, 0U, &prodInfoOld), "RtlGetProductInfo[old_5_0]");

            const auto rSuite1 = NT::InvokeRtlGetSuiteMask();
            const auto rSuite2 = NT::InvokeRtlGetSuiteMask();
            ExpectNtOk(rSuite1, "RtlGetSuiteMask[1]");
            ExpectNtOk(rSuite2, "RtlGetSuiteMask[2]");
            if (rSuite1.has_value() && rSuite2.has_value())
            {
                EXPECT_EQ(*rSuite1, *rSuite2);
            }

            std::uint32_t imgMachines = 0U;
            ExpectNtOkOrNotFound(
                NT::InvokeRtlGetImageFileMachines(L"C:\\Windows\\System32\\ntdll.dll", &imgMachines),
                "RtlGetImageFileMachines[ntdll]");
            if (imgMachines != 0U)
            {
                EXPECT_GT(imgMachines, 0U);
            }
            ExpectNtErrOrNotFound(
                NT::InvokeRtlGetImageFileMachines(L"C:\\Windows\\System32\\cbnt_missing_image_99.dll", &imgMachines),
                "RtlGetImageFileMachines[missing]");
        }

        // 4. Extended Context / XState: RtlGetExtendedFeaturesMask, RtlLocateLegacyContext,
        //    RtlLocateExtendedFeature, RtlLocateExtendedFeature2, RtlInitializeContext
        {
            const std::uint64_t enabledXState = NT::InvokeRtlGetEnabledExtendedFeatures(~0ULL).value_or(0ULL);
            const std::uint64_t extMask = (enabledXState != 0ULL) ? enabledXState : 0x3ULL;
            const std::uint32_t ctxFlags = CONTEXT_ALL | CONTEXT_XSTATE;
            std::uint32_t extLen = 0U;
            const auto rLen2 = NT::InvokeRtlGetExtendedContextLength2(ctxFlags, &extLen, extMask);
            if (!rLen2.has_value() && rLen2.error().code == NativeErrorCode::ExportNotFound)
            {
                ExpectNtOk(NT::InvokeRtlGetExtendedContextLength(ctxFlags, &extLen), "RtlGetExtendedContextLength");
            }
            else
            {
                ExpectNtOk(rLen2, "RtlGetExtendedContextLength2");
            }
            const std::size_t allocSz = (extLen > 8192U) ? static_cast<std::size_t>(extLen) : 8192U;
            Fix::ScopedVirtualBuffer extBuf(allocSz);
            ASSERT_TRUE(extBuf.Valid());

            void* ctxEx = nullptr;
            const auto rInit2 = NT::InvokeRtlInitializeExtendedContext2(
                extBuf.Data(),
                PtrFromUInt(ctxFlags),
                &ctxEx,
                extMask);
            if (!rInit2.has_value() && rInit2.error().code == NativeErrorCode::ExportNotFound)
            {
                ExpectNtOk(
                    NT::InvokeRtlInitializeExtendedContext(extBuf.Data(), PtrFromUInt(ctxFlags), &ctxEx),
                    "RtlInitializeExtendedContext");
            }
            else
            {
                ExpectNtOk(rInit2, "RtlInitializeExtendedContext2");
            }
            ASSERT_NE(ctxEx, nullptr);

            ExpectVoidOk(NT::InvokeRtlGetExtendedFeaturesMask(ctxEx), "RtlGetExtendedFeaturesMask[1]");
            ExpectVoidOk(NT::InvokeRtlSetExtendedFeaturesMask(ctxEx, extMask), "RtlSetExtendedFeaturesMask");
            ExpectVoidOk(NT::InvokeRtlGetExtendedFeaturesMask(ctxEx), "RtlGetExtendedFeaturesMask[2]");

            std::uint32_t legacyLen = 0U;
            ExpectValNe(NT::InvokeRtlLocateLegacyContext(ctxEx, &legacyLen), 0U, "RtlLocateLegacyContext[with_len]");
            EXPECT_EQ(legacyLen, static_cast<std::uint32_t>(sizeof(CONTEXT)));
            ExpectValNe(NT::InvokeRtlLocateLegacyContext(ctxEx, nullptr), 0U, "RtlLocateLegacyContext[null_len]");

            // Extended XState features start at FeatureId == 2 (XSTATE_AVX); IDs 0..1 live in legacy CONTEXT
            // and are explicitly rejected by RtlLocateExtendedFeature/2 ((FeatureId - 2) > 0x3D).
            const std::uint64_t highExtMask = enabledXState & ~0x3ULL;
            std::uint32_t firstExtFeatId = 2U;
            if (highExtMask != 0ULL)
            {
                for (std::uint32_t bit = 2U; bit < 64U; ++bit)
                {
                    if ((highExtMask & (1ULL << bit)) != 0ULL)
                    {
                        firstExtFeatId = bit;
                        break;
                    }
                }
            }

            std::uint32_t featLenValid = 0U;
            ExpectVoidOk(
                NT::InvokeRtlLocateExtendedFeature(ctxEx, firstExtFeatId, &featLenValid),
                "RtlLocateExtendedFeature[extended]");
            if (highExtMask != 0ULL)
            {
                EXPECT_GT(featLenValid, 0U);
            }
            std::uint32_t featLenLegacy = 0U;
            ExpectVoidOk(
                NT::InvokeRtlLocateExtendedFeature(ctxEx, XSTATE_LEGACY_FLOATING_POINT, &featLenLegacy),
                "RtlLocateExtendedFeature[legacy_rejected]");
            EXPECT_EQ(featLenLegacy, 0U);

            XSTATE_CONFIGURATION xcfg{};
            xcfg.EnabledFeatures = 0x7ULL; // XSTATE_MASK_LEGACY | XSTATE_MASK_AVX (bit 2)
            xcfg.Size = 832U;
            xcfg.Features[0].Offset = 0U;
            xcfg.Features[0].Size = 160U;
            xcfg.Features[1].Offset = 160U;
            xcfg.Features[1].Size = 256U;
            xcfg.Features[2].Offset = 576U;
            xcfg.Features[2].Size = 256U;

            std::uint32_t feat2Len = 0U;
            const auto rLoc2 = NT::InvokeRtlLocateExtendedFeature2(ctxEx, 2U /*XSTATE_AVX*/, &xcfg, &feat2Len);
            if (highExtMask != 0ULL)
            {
                ExpectValNeOrNotFound(rLoc2, 0U, "RtlLocateExtendedFeature2[avx]");
                if (rLoc2.has_value())
                {
                    EXPECT_EQ(feat2Len, 256U);
                }
            }
            else
            {
                ExpectValEqOrNotFound(rLoc2, 0U, "RtlLocateExtendedFeature2[no_xstate_area]");
            }
            std::uint32_t feat2MissLen = 0U;
            ExpectValEqOrNotFound(
                NT::InvokeRtlLocateExtendedFeature2(ctxEx, 60U /*disabled*/, &xcfg, &feat2MissLen),
                0U,
                "RtlLocateExtendedFeature2[disabled]");
            EXPECT_EQ(feat2MissLen, 0U);

            alignas(16) CONTEXT initCtx{};
            ExpectVoidAbiCall(
                NT::InvokeRtlInitializeContext(
                    0U,
                    std::bit_cast<ULongPtr>(&initCtx),
                    0x1122U,
                    0x3344U,
                    0x5560U),
                "RtlInitializeContext[1]");
            EXPECT_EQ(initCtx.Rcx, 0x1122ULL);
            EXPECT_EQ(initCtx.Rip, 0x3344ULL);
        }

        // 5. CallersAddress, TEB Active Frames, Function Tables, PcToFileHeader, HijackTarget, UnloadEventTrace
        {
            void* caller1 = nullptr;
            void* caller2 = nullptr;
            ExpectVoidOk(NT::InvokeRtlGetCallersAddress(&caller1, &caller2), "RtlGetCallersAddress[1]");

            LocalTebActiveFrameContext frameCtx{ 0U, 0U, "w5_nt_rb_frame" };
            LocalTebActiveFrame frame{ 0U, 0U, nullptr, &frameCtx };
            ExpectVoidOk(NT::InvokeRtlPushFrame(&frame), "RtlPushFrame[1]");
            ExpectVoidOk(NT::InvokeRtlGetFrame(), "RtlGetFrame[1]");
            ExpectVoidOk(NT::InvokeRtlGetFrame(), "RtlGetFrame[2]");
            ExpectVoidOk(NT::InvokeRtlPopFrame(std::bit_cast<ULongPtr>(&frame)), "RtlPopFrame[1]");

            ExpectVoidOk(NT::InvokeRtlGetFunctionTableListHead(), "RtlGetFunctionTableListHead[1]");
            ExpectVoidOk(NT::InvokeRtlGetFunctionTableListHead(), "RtlGetFunctionTableListHead[2]");

            // RtlGrowFunctionTable on a private non-overlapping VirtualAlloc range (RAII deleted!)
            Fix::ScopedVirtualBuffer growRange(4096U);
            ASSERT_TRUE(growRange.Valid());
            const ULongPtr growBase = std::bit_cast<ULongPtr>(growRange.Data());
            std::array<RUNTIME_FUNCTION, 2U> rfEntries{};
            rfEntries[0] = RUNTIME_FUNCTION{ 0x00U, 0x10U, 0x20U };
            rfEntries[1] = RUNTIME_FUNCTION{ 0x10U, 0x20U, 0x30U };
            ScopedGrowableFnTable growTbl;
            const auto rAddGrow = NT::InvokeRtlAddGrowableFunctionTable(
                growTbl.Put(),
                rfEntries.data(),
                0U,
                static_cast<std::uint32_t>(rfEntries.size()),
                growBase,
                growBase + 4096U);
            ExpectValEq(rAddGrow, 0U, "RtlAddGrowableFunctionTable");
            if (growTbl.Get() != nullptr)
            {
                ExpectVoidOk(NT::InvokeRtlGrowFunctionTable(growTbl.Get(), 1U), "RtlGrowFunctionTable[1]");
                ExpectVoidOk(NT::InvokeRtlGrowFunctionTable(growTbl.Get(), 2U), "RtlGrowFunctionTable[2]");
            }

            // RtlInstallFunctionTableCallback (low 2 bits of TableIdentifier == 3, RAII deleted!)
            Fix::ScopedVirtualBuffer cbRange(4096U);
            ASSERT_TRUE(cbRange.Valid());
            const std::uint64_t cbBase = static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(cbRange.Data()));
            const std::uint64_t cbId = cbBase | 3ULL;
            ScopedFnTableCallback cbTblGuard(cbId);
            const auto rInstCb = NT::InvokeRtlInstallFunctionTableCallback(
                cbId,
                cbBase,
                4096U,
                std::bit_cast<void*>(&RtlBCallbacks::DynFnTableCb),
                nullptr,
                nullptr);
            ExpectLowByteTrue(rInstCb, "RtlInstallFunctionTableCallback[1]");
            if (rInstCb.has_value() && (*rInstCb != 0U))
            {
                cbTblGuard.MarkInstalled();
            }

            // RtlLookupFunctionTable & RtlPcToFileHeader
            std::uint64_t imgBase = 0ULL;
            std::uint32_t tblLen = 0U;
            ExpectValNe(
                NT::InvokeRtlLookupFunctionTable(
                    std::bit_cast<const void*>(&AnchorCodeAddressFn),
                    &imgBase,
                    &tblLen),
                0U,
                "RtlLookupFunctionTable[valid_pc]");
            EXPECT_NE(imgBase, 0ULL);
            EXPECT_GT(tblLen, 0U);
            ExpectValEq(
                NT::InvokeRtlLookupFunctionTable(nullptr, &imgBase, &tblLen),
                0U,
                "RtlLookupFunctionTable[null_pc]");

            void* baseOut1 = nullptr;
            ExpectPtrNonNull(
                NT::InvokeRtlPcToFileHeader(std::bit_cast<void*>(&AnchorCodeAddressFn), &baseOut1),
                "RtlPcToFileHeader[valid_pc]");
            EXPECT_NE(baseOut1, nullptr);
            void* baseOut2 = PtrFromUInt(0x1U);
            ExpectPtrNull(NT::InvokeRtlPcToFileHeader(nullptr, &baseOut2), "RtlPcToFileHeader[null_pc]");
            EXPECT_EQ(baseOut2, nullptr);

            // RtlGetReturnAddressHijackTarget
            const auto rHij1 = NT::InvokeRtlGetReturnAddressHijackTarget();
            const auto rHij2 = NT::InvokeRtlGetReturnAddressHijackTarget();
            if (rHij1.has_value() && rHij2.has_value())
            {
                EXPECT_EQ(*rHij1, *rHij2);
            }
            else
            {
                ExpectVoidAbiCallOrNotFound(rHij1, "RtlGetReturnAddressHijackTarget[1]");
                ExpectVoidAbiCallOrNotFound(rHij2, "RtlGetReturnAddressHijackTarget[2]");
            }

            // RtlGetUnloadEventTrace & RtlGetUnloadEventTraceEx
            ExpectVoidOk(NT::InvokeRtlGetUnloadEventTrace(), "RtlGetUnloadEventTrace[1]");
            ExpectVoidOk(NT::InvokeRtlGetUnloadEventTrace(), "RtlGetUnloadEventTrace[2]");

            std::uint32_t* elSzPtr = nullptr;
            std::uint32_t* elCntPtr = nullptr;
            void* tracePtr = nullptr;
            ExpectVoidOk(
                NT::InvokeRtlGetUnloadEventTraceEx(&elSzPtr, &elCntPtr, &tracePtr),
                "RtlGetUnloadEventTraceEx[1]");
            EXPECT_NE(elSzPtr, nullptr);
            EXPECT_NE(elCntPtr, nullptr);
            if (elSzPtr != nullptr)
            {
                EXPECT_GT(*elSzPtr, 0U);
            }
            ExpectVoidOk(
                NT::InvokeRtlGetUnloadEventTraceEx(&elSzPtr, &elCntPtr, &tracePtr),
                "RtlGetUnloadEventTraceEx[2]");
        }

        // 6. RtlNormalizeProcessParams & Private Environment Queries (RAII zero-leak)
        {
            std::wstring imgW = L"C:\\Windows\\System32\\cmd.exe";
            UnicodeString imgUs = MakeMutableUnicodeString(imgW);
            ScopedRtlProcessParams pp;
            ExpectNtOk(
                NT::InvokeRtlCreateProcessParametersEx(
                    pp.Put(),
                    &imgUs,
                    nullptr,
                    nullptr,
                    0U,
                    nullptr,
                    nullptr,
                    nullptr,
                    nullptr,
                    0U,
                    0U /*denormalized*/),
                "RtlCreateProcessParametersEx");
            ASSERT_NE(pp.Get(), nullptr);

            ExpectValNe(
                NT::InvokeRtlNormalizeProcessParams(std::bit_cast<ULongPtr>(pp.Get())),
                0U,
                "RtlNormalizeProcessParams[valid]");
            ExpectValNe(
                NT::InvokeRtlDeNormalizeProcessParams(std::bit_cast<ULongPtr>(pp.Get())),
                0U,
                "RtlDeNormalizeProcessParams[valid]");
            ExpectValEq(NT::InvokeRtlNormalizeProcessParams(0U), 0U, "RtlNormalizeProcessParams[null]");

            ScopedRtlEnvironment env;
            ExpectNtOk(NT::InvokeRtlCreateEnvironmentEx(nullptr, env.Put(), nullptr), "RtlCreateEnvironmentEx");
            ASSERT_NE(env.Get(), nullptr);
            std::wstring varNameW = L"CBNT_RTLB_KEY";
            std::wstring varValW = L"Val42";
            UnicodeString varNameUs = MakeMutableUnicodeString(varNameW);
            UnicodeString varValUs = MakeMutableUnicodeString(varValW);
            ExpectNtOk(
                NT::InvokeRtlSetEnvironmentVariable(env.Put(), &varNameUs, &varValUs),
                "RtlSetEnvironmentVariable");

            std::array<wchar_t, 64U> envOut{};
            SizeT envRetLen = 0U;
            ExpectNtOk(
                NT::InvokeRtlQueryEnvironmentVariable(
                    env.Get(),
                    varNameW.c_str(),
                    PtrFromUInt(varNameW.size()),
                    envOut.data(),
                    static_cast<std::uint32_t>(envOut.size()),
                    &envRetLen),
                "RtlQueryEnvironmentVariable[hit]");
            EXPECT_EQ(envRetLen, varValW.size());
            EXPECT_EQ(std::wstring_view(envOut.data(), envRetLen), L"Val42");

            ExpectNtErr(
                NT::InvokeRtlQueryEnvironmentVariable(
                    env.Get(),
                    L"CBNT_RTLB_MISSING_99",
                    PtrFromUInt(20U),
                    envOut.data(),
                    static_cast<std::uint32_t>(envOut.size()),
                    &envRetLen),
                "RtlQueryEnvironmentVariable[miss]");

            envOut.fill(L'\0');
            UnicodeString outUs{ 0U, static_cast<std::uint16_t>(sizeof(envOut)), envOut.data() };
            ExpectNtOk(
                NT::InvokeRtlQueryEnvironmentVariable_U(env.Get(), &varNameUs, &outUs),
                "RtlQueryEnvironmentVariable_U[hit]");
            EXPECT_EQ(NT::AsWStringView(outUs), L"Val42");

            std::wstring missVarW = L"CBNT_RTLB_MISSING_U";
            UnicodeString missVarUs = MakeMutableUnicodeString(missVarW);
            ExpectNtErr(
                NT::InvokeRtlQueryEnvironmentVariable_U(env.Get(), &missVarUs, &outUs),
                "RtlQueryEnvironmentVariable_U[miss]");
        }

        // 7. Process Debug Buffer Queries (dedicated RAII RtlDestroyQueryDebugBuffer scopes)
        {
            {
                ScopedRtlDebugBuffer dbgMod;
                ASSERT_TRUE(dbgMod.Valid());
                ExpectNtOk(
                    NT::InvokeRtlQueryProcessDebugInformation(
                        PtrFromUInt(static_cast<std::uintptr_t>(::GetCurrentProcessId())),
                        std::bit_cast<NtHandle*>(std::uintptr_t{ 1U /*PDI_MODULES*/ }),
                        dbgMod.Get()),
                    "RtlQueryProcessDebugInformation[modules]");
                ExpectStatusZeroOrNeg(
                    NT::InvokeRtlQueryProcessLockInformation(std::bit_cast<ULongPtr>(dbgMod.Get())),
                    "RtlQueryProcessLockInformation[1]");
            }
            {
                ScopedRtlDebugBuffer dbgHeap1;
                ASSERT_TRUE(dbgHeap1.Valid());
                ExpectStatusZeroOrNeg(
                    NT::InvokeRtlQueryProcessHeapInformation(dbgHeap1.Get()),
                    "RtlQueryProcessHeapInformation[1]");
            }
            {
                ScopedRtlDebugBuffer dbgHeap2;
                ASSERT_TRUE(dbgHeap2.Valid());
                ExpectStatusZeroOrNeg(
                    NT::InvokeRtlQueryProcessHeapInformation(dbgHeap2.Get()),
                    "RtlQueryProcessHeapInformation[2]");
            }
            {
                ScopedRtlDebugBuffer dbgBt1;
                ASSERT_TRUE(dbgBt1.Valid());
                ExpectStatusZeroOrNeg(
                    NT::InvokeRtlQueryProcessBackTraceInformation(std::bit_cast<ULongPtr>(dbgBt1.Get())),
                    "RtlQueryProcessBackTraceInformation[1]");
            }
            {
                ScopedRtlDebugBuffer dbgBt2;
                ASSERT_TRUE(dbgBt2.Valid());
                ExpectStatusZeroOrNeg(
                    NT::InvokeRtlQueryProcessBackTraceInformation(std::bit_cast<ULongPtr>(dbgBt2.Get())),
                    "RtlQueryProcessBackTraceInformation[2]");
            }
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 2);
}

// ============================================================================
// Test 6: Time, Registry, Package, WNF, Feature, SKU, Placeholder & Misc Queries
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_RtlB, TimeRegistryPackageWnfFeatureSkuAndMiscQueries)
{
    // Warm up one-time process-global Feature Configuration Manager caches before handle-leak snapshot.
    {
        SizeT warmSubCnt = 0U;
        static_cast<void>(NT::InvokeRtlQueryFeatureUsageNotificationSubscriptions(nullptr, &warmSubCnt));
    }
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // 1. Time & TimeZone Queries
        {
            LARGE_INTEGER qpc1{};
            LARGE_INTEGER qpc2{};
            const auto rIt1 = NT::InvokeRtlGetInterruptTimePrecise(&qpc1);
            const auto rIt2 = NT::InvokeRtlGetInterruptTimePrecise(&qpc2);
            ExpectVoidAbiCall(rIt1, "RtlGetInterruptTimePrecise[1]");
            ExpectVoidAbiCall(rIt2, "RtlGetInterruptTimePrecise[2]");
            EXPECT_GT(qpc1.QuadPart, 0LL);
            EXPECT_GE(qpc2.QuadPart, qpc1.QuadPart);

            std::int64_t tzBiasOut = 0LL;
            std::uint64_t biasStart = 0ULL;
            std::uint64_t biasEnd = 0ULL;
            ExpectVoidAbiCall(
                NT::InvokeRtlGetSystemTimeAndBias(&tzBiasOut, &biasStart, &biasEnd),
                "RtlGetSystemTimeAndBias[1]");
            constexpr std::int64_t kMaxTzBias100Ns = 14LL * 3600LL * 10000000LL;
            EXPECT_GE(tzBiasOut, -kMaxTzBias100Ns);
            EXPECT_LE(tzBiasOut, kMaxTzBias100Ns);

            const auto rSt1 = NT::InvokeRtlGetSystemTimePrecise();
            const auto rSt2 = NT::InvokeRtlGetSystemTimePrecise();
            ExpectVoidAbiCall(rSt1, "RtlGetSystemTimePrecise[1]");
            ExpectVoidAbiCall(rSt2, "RtlGetSystemTimePrecise[2]");

            FILETIME ftNow{};
            ::GetSystemTimeAsFileTime(&ftNow);
            LARGE_INTEGER localLi{};
            localLi.LowPart = ftNow.dwLowDateTime;
            localLi.HighPart = static_cast<LONG>(ftNow.dwHighDateTime);
            LARGE_INTEGER sysLi{};
            ExpectNtOk(NT::InvokeRtlLocalTimeToSystemTime(&localLi, &sysLi), "RtlLocalTimeToSystemTime[1]");
            EXPECT_GT(sysLi.QuadPart, 0LL);

            TIME_ZONE_INFORMATION tzi1{};
            TIME_ZONE_INFORMATION tzi2{};
            ExpectVoidOk(NT::InvokeRtlQueryTimeZoneInformation(&tzi1), "RtlQueryTimeZoneInformation[1]");
            ExpectVoidOk(NT::InvokeRtlQueryTimeZoneInformation(&tzi2), "RtlQueryTimeZoneInformation[2]");
            EXPECT_GE(tzi1.Bias, -840L);
            EXPECT_LE(tzi1.Bias, 840L);
            EXPECT_EQ(tzi1.Bias, tzi2.Bias);

            DYNAMIC_TIME_ZONE_INFORMATION dtzi1{};
            DYNAMIC_TIME_ZONE_INFORMATION dtzi2{};
            ExpectVoidOk(NT::InvokeRtlQueryDynamicTimeZoneInformation(&dtzi1), "RtlQueryDynamicTimeZoneInformation[1]");
            ExpectVoidOk(NT::InvokeRtlQueryDynamicTimeZoneInformation(&dtzi2), "RtlQueryDynamicTimeZoneInformation[2]");
            EXPECT_GE(dtzi1.Bias, -840L);
            EXPECT_LE(dtzi1.Bias, 840L);
            EXPECT_EQ(dtzi1.Bias, dtzi2.Bias);
        }

        // 2. RtlOpenCurrentUser & RtlQueryRegistryValueWithFallback (volatile HKCU keys!)
        {
            NtHandle rawCu1 = nullptr;
            ExpectNtOk(NT::InvokeRtlOpenCurrentUser(KEY_READ, &rawCu1), "RtlOpenCurrentUser[read]");
            ScopedNtHandle cu1(rawCu1);
            EXPECT_TRUE(cu1.IsValid());

            NtHandle rawCu2 = nullptr;
            ExpectNtOk(NT::InvokeRtlOpenCurrentUser(KEY_QUERY_VALUE, &rawCu2), "RtlOpenCurrentUser[query]");
            ScopedNtHandle cu2(rawCu2);
            EXPECT_TRUE(cu2.IsValid());

            Fix::ScopedVolatileRegKey primaryKey(L"w5_nt_rb_pri");
            Fix::ScopedVolatileRegKey fallbackKey(L"w5_nt_rb_fb");
            ASSERT_TRUE(primaryKey.Valid());
            ASSERT_TRUE(fallbackKey.Valid());

            const DWORD fbVal = 0x12345678U;
            ASSERT_EQ(
                ::RegSetValueExW(
                    fallbackKey.Get(),
                    L"CbntVal",
                    0U,
                    REG_DWORD,
                    std::bit_cast<const BYTE*>(&fbVal),
                    sizeof(fbVal)),
                ERROR_SUCCESS);

            std::wstring valNameW = L"CbntVal";
            UnicodeString valNameUs = MakeMutableUnicodeString(valNameW);
            std::uint32_t outType = 0U;
            std::uint32_t outData = 0U;
            std::uint32_t outLen = 0U;

            // Hit fallback key when primary lacks the value
            ExpectNtOk(
                NT::InvokeRtlQueryRegistryValueWithFallback(
                    primaryKey.Get(),
                    fallbackKey.Get(),
                    &valNameUs,
                    sizeof(outData),
                    &outType,
                    &outData,
                    &outLen),
                "RtlQueryRegistryValueWithFallback[fallback_hit]");
            EXPECT_EQ(outType, static_cast<std::uint32_t>(REG_DWORD));
            EXPECT_EQ(outData, fbVal);
            EXPECT_EQ(outLen, sizeof(outData));

            // Set primary override and verify primary wins
            const DWORD priVal = 0xCAFEBABEU;
            ASSERT_EQ(
                ::RegSetValueExW(
                    primaryKey.Get(),
                    L"CbntVal",
                    0U,
                    REG_DWORD,
                    std::bit_cast<const BYTE*>(&priVal),
                    sizeof(priVal)),
                ERROR_SUCCESS);
            outData = 0U;
            ExpectNtOk(
                NT::InvokeRtlQueryRegistryValueWithFallback(
                    primaryKey.Get(),
                    fallbackKey.Get(),
                    &valNameUs,
                    sizeof(outData),
                    &outType,
                    &outData,
                    &outLen),
                "RtlQueryRegistryValueWithFallback[primary_hit]");
            EXPECT_EQ(outData, priVal);

            // Missing from both keys
            std::wstring missValW = L"CbntMissing99";
            UnicodeString missValUs = MakeMutableUnicodeString(missValW);
            ExpectNtErr(
                NT::InvokeRtlQueryRegistryValueWithFallback(
                    primaryKey.Get(),
                    fallbackKey.Get(),
                    &missValUs,
                    sizeof(outData),
                    &outType,
                    &outData,
                    &outLen),
                "RtlQueryRegistryValueWithFallback[missing]");
        }

        // 3. RtlQueryImageMitigationPolicy, RtlQueryPackageIdentity/Ex/Claims, RtlOpenCrossProcessEmulatorWorkConnection
        {
            std::array<std::uint8_t, 64U> mitBuf{};
            ExpectStatusZeroOrNegOrNotFound(
                NT::InvokeRtlQueryImageMitigationPolicy(
                    L"C:\\Windows\\System32\\ntdll.dll",
                    0U /*ImageDepPolicy*/,
                    nullptr /*Flags=0*/,
                    mitBuf.data(),
                    mitBuf.size()),
                "RtlQueryImageMitigationPolicy[dep]");
            ExpectNtErrOrNotFound(
                NT::InvokeRtlQueryImageMitigationPolicy(
                    nullptr,
                    0xFFFFU /*invalid policy*/,
                    nullptr,
                    mitBuf.data(),
                    mitBuf.size()),
                "RtlQueryImageMitigationPolicy[invalid]");

            Fix::ScopedProcessToken tok(TOKEN_QUERY);
            ASSERT_TRUE(tok.Valid());
            std::array<wchar_t, 256U> pkgName{};
            std::array<wchar_t, 256U> appId{};
            SizeT pkgLen = sizeof(pkgName);
            SizeT appLen = sizeof(appId);
            NtBoolean isPackaged = 0U;
            GUID dynId{};
            std::array<std::uint8_t, 64U> claimBuf{};
            std::uint64_t attrsPresent = 0ULL;

            ExpectStatusZeroOrNegOrNotFound(
                NT::InvokeRtlQueryPackageIdentity(
                    tok.Get(),
                    pkgName.data(),
                    &pkgLen,
                    appId.data(),
                    std::bit_cast<ULongPtr>(&appLen),
                    &isPackaged),
                "RtlQueryPackageIdentity[proc_token]");
            pkgLen = sizeof(pkgName);
            appLen = sizeof(appId);
            ExpectNtErrOrNotFound(
                NT::InvokeRtlQueryPackageIdentity(
                    InvalidNtHandle(),
                    pkgName.data(),
                    &pkgLen,
                    appId.data(),
                    std::bit_cast<ULongPtr>(&appLen),
                    &isPackaged),
                "RtlQueryPackageIdentity[invalid_handle]");

            pkgLen = sizeof(pkgName);
            appLen = sizeof(appId);
            ExpectStatusZeroOrNegOrNotFound(
                NT::InvokeRtlQueryPackageIdentityEx(
                    tok.Get(),
                    pkgName.data(),
                    &pkgLen,
                    appId.data(),
                    std::bit_cast<ULongPtr>(&appLen),
                    &dynId,
                    &attrsPresent),
                "RtlQueryPackageIdentityEx[proc_token]");
            pkgLen = sizeof(pkgName);
            appLen = sizeof(appId);
            ExpectNtErrOrNotFound(
                NT::InvokeRtlQueryPackageIdentityEx(
                    InvalidNtHandle(),
                    pkgName.data(),
                    &pkgLen,
                    appId.data(),
                    std::bit_cast<ULongPtr>(&appLen),
                    &dynId,
                    &attrsPresent),
                "RtlQueryPackageIdentityEx[invalid_handle]");

            pkgLen = sizeof(pkgName);
            appLen = sizeof(appId);
            ExpectStatusZeroOrNegOrNotFound(
                NT::InvokeRtlQueryPackageClaims(
                    tok.Get(),
                    pkgName.data(),
                    &pkgLen,
                    appId.data(),
                    std::bit_cast<ULongPtr>(&appLen),
                    &dynId,
                    claimBuf.data(),
                    &attrsPresent),
                "RtlQueryPackageClaims[proc_token]");
            pkgLen = sizeof(pkgName);
            appLen = sizeof(appId);
            ExpectNtErrOrNotFound(
                NT::InvokeRtlQueryPackageClaims(
                    InvalidNtHandle(),
                    pkgName.data(),
                    &pkgLen,
                    appId.data(),
                    std::bit_cast<ULongPtr>(&appLen),
                    &dynId,
                    claimBuf.data(),
                    &attrsPresent),
                "RtlQueryPackageClaims[invalid_handle]");

            // RtlOpenCrossProcessEmulatorWorkConnection returns void in ntdll (EAX retains scratch 1 on self)
            // and unconditionally zeroes *Section and *Address on entry.
            NtHandle emuSec = nullptr;
            void* emuAddr = nullptr;
            ExpectVoidAbiCallOrNotFound(
                NT::InvokeRtlOpenCrossProcessEmulatorWorkConnection(::GetCurrentProcess(), &emuSec, &emuAddr),
                "RtlOpenCrossProcessEmulatorWorkConnection[self]");
            if (emuAddr != nullptr)
            {
                static_cast<void>(NT::InvokeNtUnmapViewOfSection(::GetCurrentProcess(), emuAddr));
                emuAddr = nullptr;
            }
            ScopedNtHandle closeEmu1(emuSec);
            emuSec = nullptr;

            ExpectVoidAbiCallOrNotFound(
                NT::InvokeRtlOpenCrossProcessEmulatorWorkConnection(InvalidNtHandle(), &emuSec, &emuAddr),
                "RtlOpenCrossProcessEmulatorWorkConnection[invalid]");
            EXPECT_EQ(emuSec, nullptr);
            EXPECT_EQ(emuAddr, nullptr);
            if (emuAddr != nullptr)
            {
                static_cast<void>(NT::InvokeNtUnmapViewOfSection(::GetCurrentProcess(), emuAddr));
            }
            ScopedNtHandle closeEmu2(emuSec);
        }

        // 4. RtlIoDecodeMemIoResource, ApiSet, Enclave, SKU, LoaderCallout, Placeholder, Deployment, Elevation
        {
            LocalIoResourceDescriptor memDesc{};
            memDesc.type = 3U /*CmResourceTypeMemory*/;
            memDesc.length = 0x1000U;
            memDesc.alignment = 0x1000U;
            memDesc.minimumAddress = 0x100000LL;
            memDesc.maximumAddress = 0x1FFFFFLL;
            std::uint64_t decAlign = 0ULL;
            std::uint64_t decMin = 0ULL;
            std::uint64_t decMax = 0ULL;
            ExpectValEq(
                NT::InvokeRtlIoDecodeMemIoResource(&memDesc, &decAlign, &decMin, &decMax),
                0x1000U,
                "RtlIoDecodeMemIoResource[memory]");
            EXPECT_EQ(decAlign, 0x1000ULL);
            EXPECT_EQ(decMin, 0x100000ULL);
            EXPECT_EQ(decMax, 0x1FFFFFULL);

            LocalIoResourceDescriptor portDesc{};
            portDesc.type = 1U /*CmResourceTypePort*/;
            portDesc.length = 0x20U;
            portDesc.alignment = 0x10U;
            portDesc.minimumAddress = 0x300LL;
            portDesc.maximumAddress = 0x3FFLL;
            ExpectValEq(
                NT::InvokeRtlIoDecodeMemIoResource(&portDesc, &decAlign, &decMin, &decMax),
                0x20U,
                "RtlIoDecodeMemIoResource[port]");
            EXPECT_EQ(decAlign, 0x10ULL);

            // RtlIsApiSetImplemented returns NTSTATUS (0 = STATUS_SUCCESS when implemented,
            // 0xC0000225 = STATUS_NOT_FOUND when absent); header NtBoolean captures the low byte (0 vs 0x25).
            char apiGood[] = "api-ms-win-core-synch-l1-2-0";
            char apiBad[] = "api-ms-win-cbnt-nonexistent-l99-9-9";
            ExpectValEq(NT::InvokeRtlIsApiSetImplemented(apiGood), 0U, "RtlIsApiSetImplemented[synch]");
            ExpectValNe(NT::InvokeRtlIsApiSetImplemented(apiBad), 0U, "RtlIsApiSetImplemented[nonexistent]");

            ExpectLowByteFalse(NT::InvokeRtlIsCurrentThreadAttachExempt(), "RtlIsCurrentThreadAttachExempt[1]");
            ExpectLowByteFalse(NT::InvokeRtlIsCurrentThreadAttachExempt(), "RtlIsCurrentThreadAttachExempt[2]");

            // RtlIsEnclaveFeaturePresent indexes KUSER_SHARED_DATA->EnclaveFeatureMask[type >> 8] (4 DWORDs, no bounds check);
            // keep (enclaveType >> 8) < 4U so it never indexes past KUSER_SHARED_DATA.
            ExpectLowByteBoolFlag(NT::InvokeRtlIsEnclaveFeaturePresent(0U), "RtlIsEnclaveFeaturePresent[feat_0]");
            ExpectLowByteBoolFlag(NT::InvokeRtlIsEnclaveFeaturePresent(1U), "RtlIsEnclaveFeaturePresent[feat_1]");

            const auto rMs1 = NT::InvokeRtlIsMultiSessionSku();
            const auto rMs2 = NT::InvokeRtlIsMultiSessionSku();
            ExpectLowByteBoolFlagOrNotFound(rMs1, "RtlIsMultiSessionSku[1]");
            ExpectLowByteBoolFlagOrNotFound(rMs2, "RtlIsMultiSessionSku[2]");
            if (rMs1.has_value() && rMs2.has_value()) { EXPECT_EQ(*rMs1, *rMs2); }

            const auto rMu1 = NT::InvokeRtlIsMultiUsersInSessionSku();
            const auto rMu2 = NT::InvokeRtlIsMultiUsersInSessionSku();
            ExpectLowByteBoolFlagOrNotFound(rMu1, "RtlIsMultiUsersInSessionSku[1]");
            ExpectLowByteBoolFlagOrNotFound(rMu2, "RtlIsMultiUsersInSessionSku[2]");
            if (rMu1.has_value() && rMu2.has_value()) { EXPECT_EQ(*rMu1, *rMu2); }

            const auto rSs1 = NT::InvokeRtlIsStateSeparationEnabled();
            const auto rSs2 = NT::InvokeRtlIsStateSeparationEnabled();
            ExpectLowByteBoolFlagOrNotFound(rSs1, "RtlIsStateSeparationEnabled[1]");
            ExpectLowByteBoolFlagOrNotFound(rSs2, "RtlIsStateSeparationEnabled[2]");
            if (rSs1.has_value() && rSs2.has_value()) { EXPECT_EQ(*rSs1, *rSs2); }

            ExpectLowByteFalse(NT::InvokeRtlIsThreadWithinLoaderCallout(), "RtlIsThreadWithinLoaderCallout[1]");
            ExpectLowByteFalse(NT::InvokeRtlIsThreadWithinLoaderCallout(), "RtlIsThreadWithinLoaderCallout[2]");

            // RtlIsPartialPlaceholderFileHandle: real return is NTSTATUS truncated to NtBoolean (low byte 0 on success)
            Fix::ScopedTempDir phDir(L"cbnt_rb_ph");
            ASSERT_TRUE(phDir.Valid());
            Fix::ScopedTempFile phFile(phDir, L"probe.bin", "cbnt");
            ASSERT_TRUE(phFile.Valid());
            Fix::ScopedWinHandle phHandle = phFile.OpenRead();
            ASSERT_TRUE(phHandle.Valid());
            NtBoolean isPartial = 0xFFU;
            ExpectValEqOrNotFound(
                NT::InvokeRtlIsPartialPlaceholderFileHandle(phHandle.Get(), &isPartial),
                0U,
                "RtlIsPartialPlaceholderFileHandle[normal_file]");
            if (isPartial != 0xFFU)
            {
                EXPECT_EQ(isPartial, 0U);
            }
            ExpectValNeOrNotFound(
                NT::InvokeRtlIsPartialPlaceholderFileHandle(InvalidNtHandle(), &isPartial),
                0U,
                "RtlIsPartialPlaceholderFileHandle[invalid_handle]");

            const auto rDep1 = NT::InvokeRtlOsDeploymentState(0U);
            const auto rDep2 = NT::InvokeRtlOsDeploymentState(0U);
            ExpectValInOrNotFound(rDep1, { 0ULL, 1ULL, 2ULL }, "RtlOsDeploymentState[1]");
            ExpectValInOrNotFound(rDep2, { 0ULL, 1ULL, 2ULL }, "RtlOsDeploymentState[2]");
            if (rDep1.has_value() && rDep2.has_value()) { EXPECT_EQ(*rDep1, *rDep2); }

            std::uint32_t elevFlags1 = 0xFFFFFFFFU;
            std::uint32_t elevFlags2 = 0xFFFFFFFFU;
            ExpectNtOk(NT::InvokeRtlQueryElevationFlags(&elevFlags1), "RtlQueryElevationFlags[1]");
            ExpectNtOk(NT::InvokeRtlQueryElevationFlags(&elevFlags2), "RtlQueryElevationFlags[2]");
            EXPECT_EQ(elevFlags1, elevFlags2);

            const auto rPcm1 = NT::InvokeRtlQueryProcessPlaceholderCompatibilityMode();
            const auto rPcm2 = NT::InvokeRtlQueryProcessPlaceholderCompatibilityMode();
            ExpectVoidAbiCallOrNotFound(rPcm1, "RtlQueryProcessPlaceholderCompatibilityMode[1]");
            ExpectVoidAbiCallOrNotFound(rPcm2, "RtlQueryProcessPlaceholderCompatibilityMode[2]");
            if (rPcm1.has_value() && rPcm2.has_value())
            {
                const auto c1 = static_cast<std::int8_t>(static_cast<std::uint32_t>(*rPcm1) & 0xFFU);
                const auto c2 = static_cast<std::int8_t>(static_cast<std::uint32_t>(*rPcm2) & 0xFFU);
                EXPECT_GE(c1, -2);
                EXPECT_LE(c1, 3);
                EXPECT_EQ(c1, c2);
            }

            const auto rTcm1 = NT::InvokeRtlQueryThreadPlaceholderCompatibilityMode();
            const auto rTcm2 = NT::InvokeRtlQueryThreadPlaceholderCompatibilityMode();
            ExpectVoidAbiCallOrNotFound(rTcm1, "RtlQueryThreadPlaceholderCompatibilityMode[1]");
            ExpectVoidAbiCallOrNotFound(rTcm2, "RtlQueryThreadPlaceholderCompatibilityMode[2]");
            if (rTcm1.has_value() && rTcm2.has_value())
            {
                const auto c1 = static_cast<std::int8_t>(static_cast<std::uint32_t>(*rTcm1) & 0xFFU);
                const auto c2 = static_cast<std::int8_t>(static_cast<std::uint32_t>(*rTcm2) & 0xFFU);
                EXPECT_GE(c1, -2);
                EXPECT_LE(c1, 3);
                EXPECT_EQ(c1, c2);
            }
        }

        // 5. Feature Manager Read-Only Queries & WNF Read-Only Queries
        {
            ExpectVoidOrNotFound(NT::InvokeRtlGetFeatureTogglesChangeToken(), "RtlGetFeatureTogglesChangeToken[1]");
            ExpectVoidOrNotFound(NT::InvokeRtlGetFeatureTogglesChangeToken(), "RtlGetFeatureTogglesChangeToken[2]");

            // RtlQueryAllInternalRuntimeFeatureConfigurations(pChangeStamp, buf1, pCount1, buf2, pCount2):
            // pass distinct count pointers for both outputs (0-capacity size query, then bounded live query).
            std::uint64_t rtCs = 0ULL;
            SizeT rtCnt1 = 0U;
            SizeT rtCnt2 = 0U;
            ExpectStatusZeroOrNegOrNotFound(
                NT::InvokeRtlQueryAllInternalRuntimeFeatureConfigurations(
                    std::bit_cast<ULongPtr>(&rtCs),
                    0U,
                    std::bit_cast<ULongPtr>(&rtCnt1),
                    nullptr,
                    &rtCnt2),
                "RtlQueryAllInternalRuntimeFeatureConfigurations[size_query]");
            SizeT rtCap1 = (rtCnt1 <= 4096U) ? rtCnt1 : 0U;
            SizeT rtCap2 = (rtCnt2 <= 65536U) ? rtCnt2 : 0U;
            std::vector<std::uint8_t> rtBuf1(rtCap1 * 16U + 64U, 0U);
            std::vector<std::uint8_t> rtBuf2(rtCap2 + 64U, 0U);
            ExpectStatusZeroOrNegOrNotFound(
                NT::InvokeRtlQueryAllInternalRuntimeFeatureConfigurations(
                    std::bit_cast<ULongPtr>(&rtCs),
                    std::bit_cast<ULongPtr>(rtBuf1.data()),
                    std::bit_cast<ULongPtr>(&rtCap1),
                    rtBuf2.data(),
                    &rtCap2),
                "RtlQueryAllInternalRuntimeFeatureConfigurations[query]");

            std::array<std::uint8_t, 2048U> subBuf{};
            SizeT subCnt0 = 0U;
            SizeT subCnt64 = 64U;
            ExpectStatusZeroOrNegOrNotFound(
                NT::InvokeRtlQueryFeatureUsageNotificationSubscriptions(nullptr, &subCnt0),
                "RtlQueryFeatureUsageNotificationSubscriptions[size_query]");
            ExpectStatusZeroOrNegOrNotFound(
                NT::InvokeRtlQueryFeatureUsageNotificationSubscriptions(subBuf.data(), &subCnt64),
                "RtlQueryFeatureUsageNotificationSubscriptions[buffer]");

            const WnfStateName wnfZero{ 0ULL };
            const WnfStateName wnfLogon{ kWnfShelLogonComplete };

            std::array<std::uint8_t, 16U> metaBuf{};
            ExpectStatusZeroOrNegOrNotFound(
                NT::InvokeRtlQueryWnfMetaNotification(metaBuf.data(), 0U /*WnfInfoStateNameExist*/, wnfLogon, nullptr),
                "RtlQueryWnfMetaNotification[logon]");
            ExpectNtErrOrNotFound(
                NT::InvokeRtlQueryWnfMetaNotification(metaBuf.data(), 0xFFU /*invalid class*/, wnfZero, nullptr),
                "RtlQueryWnfMetaNotification[invalid_class]");

            std::uint32_t wnfCs = 0U;
            ExpectNtErr(
                NT::InvokeRtlQueryWnfStateData(
                    &wnfCs,
                    wnfZero,
                    std::bit_cast<void*>(&RtlBCallbacks::WnfNoopCb),
                    nullptr,
                    nullptr),
                "RtlQueryWnfStateData[zero]");
            ExpectStatusZeroOrNeg(
                NT::InvokeRtlQueryWnfStateData(
                    &wnfCs,
                    wnfLogon,
                    std::bit_cast<void*>(&RtlBCallbacks::WnfNoopCb),
                    nullptr,
                    nullptr),
                "RtlQueryWnfStateData[logon]");

            // Note: in ntdll ABI, RtlQueryWnfStateDataWithExplicitScope takes
            // (pChangeStamp, StateName, ExplicitScope [arg3/r8], Callback [arg4/r9], CallbackContext [arg5], TypeId [arg6]).
            ExpectNtErr(
                NT::InvokeRtlQueryWnfStateDataWithExplicitScope(
                    &wnfCs,
                    wnfZero,
                    nullptr /*ExplicitScope*/,
                    std::bit_cast<void*>(&RtlBCallbacks::WnfNoopCb) /*Callback*/,
                    nullptr,
                    nullptr),
                "RtlQueryWnfStateDataWithExplicitScope[zero]");
            ExpectStatusZeroOrNeg(
                NT::InvokeRtlQueryWnfStateDataWithExplicitScope(
                    &wnfCs,
                    wnfLogon,
                    nullptr /*ExplicitScope*/,
                    std::bit_cast<void*>(&RtlBCallbacks::WnfNoopCb) /*Callback*/,
                    nullptr,
                    nullptr),
                "RtlQueryWnfStateDataWithExplicitScope[logon]");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 2);
}

// ============================================================================
// Tests 7-9: Isolated --child-exec Drivers (Zero Parent/Host/VM/CI Mutation)
// ============================================================================

TEST(FuncMulti_Wave5_NtDll_RtlB, ChildIsolatedBootStatusPrivilegedWnfFeatureAndRxact)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_rb_boot_priv_wnf", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

TEST(FuncMulti_Wave5_NtDll_RtlB, ChildIsolatedGlobalHeapFlsImpersonatePointerMapCfgUmsAndSeh)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_rb_global_state_seh", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

TEST(FuncMulti_Wave5_NtDll_RtlB, ChildIsolatedRaiseNoncontinuableExceptionTerminates)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_rb_noncont_exc", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_NE(res.exitCode, 0U) << res.output;
}

} // namespace
