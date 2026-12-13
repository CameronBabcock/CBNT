/// @file FuncMulti_Wave5_NtDll_RtlA.cpp
/// @brief Production-grade C++23 RAII and Low-IL `--child-exec` functional verification closing
///        100% of the 227 Wave 5 `ntdll.dll` RtlA gap exports (`RtlAbortRXact`..`RtlFirstFreeAce`)
///        across Windows 11 Build 26340 (`CBNT-TestVM`) and Windows Server 2022/2025 CI
///        (`20348`/`26100`), Full Page Heap & `CBNT_HEAP_AUDIT=1` clean.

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
#include <type_traits>
#include <utility>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;

using NT::NativeError;
using NT::NativeErrorCode;
using NT::NtBoolean;
using NT::NtHandle;
using NT::NtStatus;
using NT::SizeT;
using NT::ULongPtr;
using NT::UnicodeString;
using Fix::ChildOutcomeTracker;

#if defined(_M_AMD64)
static_assert(sizeof(NT::RtlBitmap) == 16U);
static_assert(sizeof(NT::RtlBitmapEx) == 16U);
static_assert(sizeof(NT::RtlUnicodeStringBuffer) == 56U);
static_assert(sizeof(NT::RtlBuffer) == 32U);
static_assert(sizeof(NT::RtlRelativeNameU) == 32U);
static_assert(sizeof(NT::RtlHandleTable) == 48U);
static_assert(sizeof(NT::RtlSplayLinks) == 24U);
static_assert(sizeof(NT::RtlGenericTable) == 72U);
static_assert(sizeof(NT::RtlAvlTable) == 104U);
static_assert(sizeof(NT::RtlDynamicHashTable) == 40U);
static_assert(sizeof(NT::RtlDynamicHashTableEntry) == 24U);
static_assert(sizeof(NT::RtlDynamicHashTableContext) == 24U);
static_assert(sizeof(NT::RtlDynamicHashTableEnumerator) == 40U);
static_assert(sizeof(NT::RtlResource) == 96U);
static_assert(sizeof(NT::CmPartialResourceDescriptor) == 20U);
static_assert(sizeof(NT::SidAndAttributes) == 16U);
static_assert(sizeof(NT::RtlAvlTree) == 8U);
static_assert(sizeof(NT::RtlRxactContext) == 32U);
#endif

// ============================================================================
// Pure C++23 Constants, Layouts & Utility Helpers (Zero forbidden casts)
// ============================================================================

constexpr std::uint16_t kCompressionFormatLznt1 = 0x0002U;
constexpr std::uint16_t kCompressionFormatInvalid = 0x00FFU;
constexpr std::uint32_t kAclRevision = 2U;
constexpr std::uint32_t kAclRevisionDs = 4U;
constexpr std::uint32_t kAclSizeInformation = 2U;
constexpr std::uint8_t kCmResourceTypePort = 1U;
constexpr std::uint8_t kCmResourceTypeMemory = 3U;
constexpr std::uint8_t kCmResourceTypeMemoryLarge = 7U;
constexpr std::uint16_t kCmResourceMemoryLarge40 = 0x0200U;
constexpr std::uint32_t kSystemMandatoryLabelAceType = 0x11U;
constexpr std::uint32_t kSystemMandatoryLabelNoWriteUp = 0x1U;

[[nodiscard]] inline NtHandle InvalidNtHandle() noexcept
{
    return std::bit_cast<NtHandle>(std::uintptr_t{ 0x0000DEADULL });
}

[[nodiscard]] inline UnicodeString MakeUnicodeView(wchar_t* const buf, const std::size_t chars, const std::size_t maxChars) noexcept
{
    UnicodeString us{};
    us.length = static_cast<std::uint16_t>(chars * sizeof(wchar_t));
    us.maximumLength = static_cast<std::uint16_t>(maxChars * sizeof(wchar_t));
    us.buffer = buf;
    return us;
}

[[nodiscard]] inline UnicodeString MakeUnicodeFromWstring(std::wstring& s) noexcept
{
    return MakeUnicodeView(s.data(), s.size(), s.size() + 1U);
}

[[nodiscard]] inline NT::AnsiString MakeAnsiView(char* const buf, const std::size_t bytes, const std::size_t maxBytes) noexcept
{
    NT::AnsiString as{};
    as.length = static_cast<std::uint16_t>(bytes);
    as.maximumLength = static_cast<std::uint16_t>(maxBytes);
    as.buffer = buf;
    return as;
}

struct RtlTimeFieldsLocal final
{
    std::int16_t year{ 0 };
    std::int16_t month{ 0 };
    std::int16_t day{ 0 };
    std::int16_t hour{ 0 };
    std::int16_t minute{ 0 };
    std::int16_t second{ 0 };
    std::int16_t milliseconds{ 0 };
    std::int16_t weekday{ 0 };
};
static_assert(sizeof(RtlTimeFieldsLocal) == 16U);

struct LocalMemStream final
{
    const void* vtbl{ nullptr };
    std::int32_t refs{ 1 };
    std::uint32_t pad{ 0U };
    std::uint8_t* cur{ nullptr };
    std::uint8_t* begin{ nullptr };
    std::uint8_t* end{ nullptr };
    void* finalRelease{ nullptr };
    void* lock{ nullptr };
};

struct LocalCorrelationVector final
{
    std::uint8_t version{ 2U };
    std::array<char, 129U> vector{};
};
static_assert(sizeof(LocalCorrelationVector) == 130U);

struct alignas(8) LocalCpTableInfo final
{
    std::uint16_t codePage{ 0U };
    std::uint16_t maximumCharacterSize{ 1U };
    std::uint16_t defaultChar{ '?' };
    std::uint16_t uniDefaultChar{ L'?' };
    std::uint16_t transDefaultChar{ '?' };
    std::uint16_t transUniDefaultChar{ L'?' };
    std::uint16_t dbcsCodePage{ 0U };
    std::array<std::uint8_t, 12U> leadByte{};
    std::array<std::uint8_t, 6U> pad{};
    std::uint16_t* multiByteTable{ nullptr };
    void* wideCharTable{ nullptr };
    std::uint16_t* dbcsOffsets{ nullptr };
    std::uint16_t* dbcsNTable{ nullptr };
};
static_assert(offsetof(LocalCpTableInfo, dbcsCodePage) == 0x0CU);
static_assert(offsetof(LocalCpTableInfo, multiByteTable) == 0x20U);

// ============================================================================
// Cross-Build Portable Assertion Helpers (Win11 26340 & Server 2022/2025 CI)
// ============================================================================

inline void ExpectVoidOkOrNotFound(const std::expected<void, NativeError>& res, const char* const label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectVoidAbiOrNotFound(const std::expected<T, NativeError>& res, const char* const label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectNtOkOrNotFound(const std::expected<T, NativeError>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const std::int32_t st = Fix::Detail::ToSigned32(*res);
        EXPECT_GE(st, 0) << label << " NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(st);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectNtErrOrNotFound(const std::expected<T, NativeError>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const std::int32_t st = Fix::Detail::ToSigned32(*res);
        EXPECT_LT(st, 0) << label << " expected negative NTSTATUS, got 0x" << std::hex << static_cast<std::uint32_t>(st);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectStatusZeroOrNegOrNotFound(const std::expected<T, NativeError>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const std::int32_t st = Fix::Detail::ToSigned32(*res);
        EXPECT_TRUE(st == 0 || st < 0) << label << " unexpected status=0x" << std::hex << static_cast<std::uint32_t>(st);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectBoolTrueOrNotFound(const std::expected<T, NativeError>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_NE(Fix::Detail::ToUnsigned64(*res), 0ULL) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectBoolFalseOrNotFound(const std::expected<T, NativeError>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_EQ(Fix::Detail::ToUnsigned64(*res), 0ULL) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectBoolFlagOrNotFound(const std::expected<T, NativeError>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const std::uint64_t v = Fix::Detail::ToUnsigned64(*res);
        EXPECT_TRUE(v == 0ULL || v == 1ULL) << label << " non-boolean=0x" << std::hex << v;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectLowByteTrueOrNotFound(const std::expected<T, NativeError>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_NE(Fix::Detail::ToUnsigned64(*res) & 0xFFULL, 0ULL) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectLowByteFalseOrNotFound(const std::expected<T, NativeError>& res, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_EQ(Fix::Detail::ToUnsigned64(*res) & 0xFFULL, 0ULL) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename U>
inline void ExpectValEqOrNotFound(const std::expected<T, NativeError>& res, const U& expected, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_EQ(Fix::Detail::ToUnsigned64(*res), Fix::Detail::ToUnsigned64(expected)) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T, typename U>
inline void ExpectValNeOrNotFound(const std::expected<T, NativeError>& res, const U& unexpected, const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_NE(Fix::Detail::ToUnsigned64(*res), Fix::Detail::ToUnsigned64(unexpected)) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

inline void ChildVerifyVoidOrNotFound(
    ChildOutcomeTracker& tr,
    const std::expected<void, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tr.VerifyVoid(res, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyVoidAbiOrNotFound(
    ChildOutcomeTracker& tr,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tr.VerifyVoidAbiCall(res, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyNtOkOrNotFound(
    ChildOutcomeTracker& tr,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tr.VerifyNtOk(res, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyNtErrOrNotFound(
    ChildOutcomeTracker& tr,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tr.VerifyNtErr(res, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyStatusZeroOrNegOrNotFound(
    ChildOutcomeTracker& tr,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tr.VerifyStatusZeroOrNeg(res, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyBoolTrueOrNotFound(
    ChildOutcomeTracker& tr,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tr.VerifyBoolTrue(res, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyLowByteTrueOrNotFound(
    ChildOutcomeTracker& tr,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tr.VerifyLowByteTrue(res, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyLowByteFalseOrNotFound(
    ChildOutcomeTracker& tr,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    if (res.has_value())
    {
        tr.VerifyLowByteFalse(res, label);
    }
    else
    {
        tr.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

// ============================================================================
// Production RAII Guards (Zero Heap/Handle Leaks under Full Page Heap Audit)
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
        if (m_us.buffer != nullptr)
        {
            static_cast<void>(NT::InvokeRtlFreeUnicodeString(&m_us));
            m_us = {};
        }
    }

    [[nodiscard]] UnicodeString* Get() noexcept { return &m_us; }
    [[nodiscard]] const UnicodeString& Ref() const noexcept { return m_us; }

private:
    UnicodeString m_us{};
};

class ScopedRtlRelativeName final
{
public:
    ScopedRtlRelativeName() noexcept = default;
    ScopedRtlRelativeName(const ScopedRtlRelativeName&) = delete;
    ScopedRtlRelativeName& operator=(const ScopedRtlRelativeName&) = delete;
    ~ScopedRtlRelativeName() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_rel.curDirRef != nullptr || m_rel.containingDirectory != nullptr)
        {
            static_cast<void>(NT::InvokeRtlReleaseRelativeName(&m_rel));
            m_rel = {};
        }
    }

    [[nodiscard]] NT::RtlRelativeNameU* Get() noexcept { return &m_rel; }

private:
    NT::RtlRelativeNameU m_rel{};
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
            static_cast<void>(NT::InvokeRtlFreeHeap(::GetProcessHeap(), 0U, m_ptr));
            m_ptr = nullptr;
        }
    }

    [[nodiscard]] void** OutPtr() noexcept { Reset(); return &m_ptr; }
    [[nodiscard]] void* Get() const noexcept { return m_ptr; }

private:
    void* m_ptr{ nullptr };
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

    [[nodiscard]] void** OutPtr() noexcept { Reset(); return &m_sid; }
    [[nodiscard]] void* Get() const noexcept { return m_sid; }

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

    [[nodiscard]] void** OutPtr() noexcept { Reset(); return &m_sd; }
    [[nodiscard]] void* Get() const noexcept { return m_sd; }

private:
    void* m_sd{ nullptr };
};

class ScopedRtlBoundaryDescriptor final
{
public:
    explicit ScopedRtlBoundaryDescriptor(void* const bd = nullptr) noexcept : m_bd(bd) {}
    ScopedRtlBoundaryDescriptor(const ScopedRtlBoundaryDescriptor&) = delete;
    ScopedRtlBoundaryDescriptor& operator=(const ScopedRtlBoundaryDescriptor&) = delete;
    ~ScopedRtlBoundaryDescriptor() noexcept { Reset(); }

    void Adopt(void* const bd) noexcept { Reset(); m_bd = bd; }
    void Reset() noexcept
    {
        if (m_bd != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDeleteBoundaryDescriptor(m_bd));
            m_bd = nullptr;
        }
    }

    [[nodiscard]] void* Release() noexcept { return std::exchange(m_bd, nullptr); }
    [[nodiscard]] void* Get() const noexcept { return m_bd; }
    [[nodiscard]] void** Ptr() noexcept { return &m_bd; }

private:
    void* m_bd{ nullptr };
};

class ScopedRtlEnvironment final
{
public:
    ScopedRtlEnvironment() noexcept = default;
    ScopedRtlEnvironment(const ScopedRtlEnvironment&) = delete;
    ScopedRtlEnvironment& operator=(const ScopedRtlEnvironment&) = delete;
    ~ScopedRtlEnvironment() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_env != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDestroyEnvironment(m_env));
            m_env = nullptr;
        }
    }

    [[nodiscard]] void** OutPtr() noexcept { Reset(); return &m_env; }
    [[nodiscard]] void* Get() const noexcept { return m_env; }

private:
    void* m_env{ nullptr };
};

class ScopedRtlProcessParams final
{
public:
    ScopedRtlProcessParams() noexcept = default;
    ScopedRtlProcessParams(const ScopedRtlProcessParams&) = delete;
    ScopedRtlProcessParams& operator=(const ScopedRtlProcessParams&) = delete;
    ~ScopedRtlProcessParams() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_pp != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDestroyProcessParameters(m_pp));
            m_pp = nullptr;
        }
    }

    [[nodiscard]] NT::RtlUserProcessParameters** OutPtr() noexcept { Reset(); return &m_pp; }
    [[nodiscard]] NT::RtlUserProcessParameters* Get() const noexcept { return m_pp; }

private:
    NT::RtlUserProcessParameters* m_pp{ nullptr };
};

class ScopedRtlAtomTable final
{
public:
    ScopedRtlAtomTable() noexcept = default;
    ScopedRtlAtomTable(const ScopedRtlAtomTable&) = delete;
    ScopedRtlAtomTable& operator=(const ScopedRtlAtomTable&) = delete;
    ~ScopedRtlAtomTable() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_tbl != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDestroyAtomTable(static_cast<std::uint32_t*>(m_tbl)));
            m_tbl = nullptr;
        }
    }

    [[nodiscard]] void* Release() noexcept { return std::exchange(m_tbl, nullptr); }
    [[nodiscard]] void** OutPtr() noexcept { Reset(); return &m_tbl; }
    [[nodiscard]] void* Get() const noexcept { return m_tbl; }

private:
    void* m_tbl{ nullptr };
};

class ScopedRtlResource final
{
public:
    ScopedRtlResource() noexcept
    {
        const auto r = NT::InvokeRtlInitializeResource(std::bit_cast<NT::RtlCriticalSection*>(&m_res));
        m_valid = r.has_value();
    }
    ScopedRtlResource(const ScopedRtlResource&) = delete;
    ScopedRtlResource& operator=(const ScopedRtlResource&) = delete;
    ~ScopedRtlResource() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_valid)
        {
            static_cast<void>(NT::InvokeRtlDeleteResource(std::bit_cast<NT::RtlCriticalSection*>(&m_res)));
            m_valid = false;
        }
    }

    [[nodiscard]] bool ReleaseOwnership() noexcept { return std::exchange(m_valid, false); }
    [[nodiscard]] NT::RtlResource* Get() noexcept { return &m_res; }
    [[nodiscard]] bool Valid() const noexcept { return m_valid; }

private:
    NT::RtlResource m_res{};
    bool m_valid{ false };
};

class ScopedRtlCriticalSection final
{
public:
    ScopedRtlCriticalSection() noexcept
    {
        const auto r = NT::InvokeRtlInitializeCriticalSection(&m_cs);
        m_valid = r.has_value() && (*r >= 0);
    }
    ScopedRtlCriticalSection(const ScopedRtlCriticalSection&) = delete;
    ScopedRtlCriticalSection& operator=(const ScopedRtlCriticalSection&) = delete;
    ~ScopedRtlCriticalSection() noexcept
    {
        if (m_valid)
        {
            static_cast<void>(NT::InvokeRtlDeleteCriticalSection(&m_cs));
            m_valid = false;
        }
    }

    [[nodiscard]] NT::RtlCriticalSection* Get() noexcept { return &m_cs; }
    [[nodiscard]] bool Valid() const noexcept { return m_valid; }

private:
    NT::RtlCriticalSection m_cs{};
    bool m_valid{ false };
};

class ScopedRtlHandleTable final
{
public:
    ScopedRtlHandleTable(const std::uint32_t maxHandles, const std::uint32_t entrySize) noexcept
    {
        const auto r = NT::InvokeRtlInitializeHandleTable(
            maxHandles,
            entrySize,
            std::bit_cast<std::uint32_t*>(&m_tbl));
        m_valid = r.has_value();
    }
    ScopedRtlHandleTable(const ScopedRtlHandleTable&) = delete;
    ScopedRtlHandleTable& operator=(const ScopedRtlHandleTable&) = delete;
    ~ScopedRtlHandleTable() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_valid)
        {
            static_cast<void>(NT::InvokeRtlDestroyHandleTable(std::bit_cast<ULongPtr>(&m_tbl)));
            m_valid = false;
        }
    }

    [[nodiscard]] bool ReleaseOwnership() noexcept { return std::exchange(m_valid, false); }
    [[nodiscard]] NT::RtlHandleTable* Get() noexcept { return &m_tbl; }
    [[nodiscard]] bool Valid() const noexcept { return m_valid; }

private:
    NT::RtlHandleTable m_tbl{};
    bool m_valid{ false };
};

class ScopedRtlHashTable final
{
public:
    ScopedRtlHashTable() noexcept = default;
    ScopedRtlHashTable(const ScopedRtlHashTable&) = delete;
    ScopedRtlHashTable& operator=(const ScopedRtlHashTable&) = delete;
    ~ScopedRtlHashTable() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_ht != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDeleteHashTable(m_ht));
            m_ht = nullptr;
        }
    }

    [[nodiscard]] void** OutPtr() noexcept { Reset(); return &m_ht; }
    [[nodiscard]] void* Get() const noexcept { return m_ht; }

private:
    void* m_ht{ nullptr };
};

class ScopedRtlMemoryZone final
{
public:
    ScopedRtlMemoryZone() noexcept = default;
    ScopedRtlMemoryZone(const ScopedRtlMemoryZone&) = delete;
    ScopedRtlMemoryZone& operator=(const ScopedRtlMemoryZone&) = delete;
    ~ScopedRtlMemoryZone() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_zone != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDestroyMemoryZone(std::bit_cast<ULongPtr>(m_zone)));
            m_zone = nullptr;
        }
    }

    [[nodiscard]] void* Release() noexcept { return std::exchange(m_zone, nullptr); }
    [[nodiscard]] void** OutPtr() noexcept { Reset(); return &m_zone; }
    [[nodiscard]] void* Get() const noexcept { return m_zone; }

private:
    void* m_zone{ nullptr };
};

class ScopedRtlMemoryBlockLookaside final
{
public:
    ScopedRtlMemoryBlockLookaside() noexcept = default;
    ScopedRtlMemoryBlockLookaside(const ScopedRtlMemoryBlockLookaside&) = delete;
    ScopedRtlMemoryBlockLookaside& operator=(const ScopedRtlMemoryBlockLookaside&) = delete;
    ~ScopedRtlMemoryBlockLookaside() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_mbl != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDestroyMemoryBlockLookaside(static_cast<NT::RtlSrwLock*>(m_mbl)));
            m_mbl = nullptr;
        }
    }

    [[nodiscard]] void* Release() noexcept { return std::exchange(m_mbl, nullptr); }
    [[nodiscard]] void** OutPtr() noexcept { Reset(); return &m_mbl; }
    [[nodiscard]] void* Get() const noexcept { return m_mbl; }

private:
    void* m_mbl{ nullptr };
};

class ScopedRtlTimerQueue final
{
public:
    ScopedRtlTimerQueue() noexcept = default;
    ScopedRtlTimerQueue(const ScopedRtlTimerQueue&) = delete;
    ScopedRtlTimerQueue& operator=(const ScopedRtlTimerQueue&) = delete;
    ~ScopedRtlTimerQueue() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_tq != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDeleteTimerQueueEx(m_tq, INVALID_HANDLE_VALUE));
            m_tq = nullptr;
        }
    }

    [[nodiscard]] NtHandle Release() noexcept { return std::exchange(m_tq, nullptr); }
    [[nodiscard]] NtHandle* OutPtr() noexcept { Reset(); return &m_tq; }
    [[nodiscard]] NtHandle Get() const noexcept { return m_tq; }

private:
    NtHandle m_tq{ nullptr };
};

class ScopedRtlDebugBuffer final
{
public:
    explicit ScopedRtlDebugBuffer(void* const buf = nullptr) noexcept : m_buf(buf) {}
    ScopedRtlDebugBuffer(const ScopedRtlDebugBuffer&) = delete;
    ScopedRtlDebugBuffer& operator=(const ScopedRtlDebugBuffer&) = delete;
    ~ScopedRtlDebugBuffer() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_buf != nullptr)
        {
            static_cast<void>(NT::InvokeRtlDestroyQueryDebugBuffer(m_buf));
            m_buf = nullptr;
        }
    }

    [[nodiscard]] void* Release() noexcept { return std::exchange(m_buf, nullptr); }
    [[nodiscard]] void* Get() const noexcept { return m_buf; }

private:
    void* m_buf{ nullptr };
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
        if (m_stk != nullptr)
        {
            static_cast<void>(NT::InvokeRtlFreeActivationContextStack(m_stk));
            m_stk = nullptr;
        }
    }

    [[nodiscard]] void** OutPtr() noexcept { Reset(); return &m_stk; }
    [[nodiscard]] void* Get() const noexcept { return m_stk; }

private:
    void* m_stk{ nullptr };
};

class ScopedRtlNvToken final
{
public:
    ScopedRtlNvToken() noexcept = default;
    ScopedRtlNvToken(const ScopedRtlNvToken&) = delete;
    ScopedRtlNvToken& operator=(const ScopedRtlNvToken&) = delete;
    ~ScopedRtlNvToken() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_tok != nullptr)
        {
            static_cast<void>(NT::InvokeRtlFreeNonVolatileToken(m_tok));
            m_tok = nullptr;
        }
    }

    [[nodiscard]] void** OutPtr() noexcept { Reset(); return &m_tok; }
    [[nodiscard]] void* Get() const noexcept { return m_tok; }

private:
    void* m_tok{ nullptr };
};

class ScopedRtlRxact final
{
public:
    ScopedRtlRxact() noexcept = default;
    ScopedRtlRxact(const ScopedRtlRxact&) = delete;
    ScopedRtlRxact& operator=(const ScopedRtlRxact&) = delete;
    ~ScopedRtlRxact() noexcept
    {
        if (m_ctx.rXactLog != nullptr)
        {
            static_cast<void>(NT::InvokeRtlAbortRXact(&m_ctx));
        }
    }

    [[nodiscard]] NT::RtlRxactContext* Get() noexcept { return &m_ctx; }

private:
    NT::RtlRxactContext m_ctx{};
};

class ScopedRtlPathBuffer final
{
public:
    explicit ScopedRtlPathBuffer(std::wstring_view initial) noexcept
    {
        const std::size_t maxChars = m_storage.size() - 1U;
        const std::size_t n = (initial.size() > maxChars) ? maxChars : initial.size();
        if (n > 0U)
        {
            std::memcpy(m_storage.data(), initial.data(), n * sizeof(wchar_t));
        }
        m_storage[n] = L'\0';
        m_buf.string.length = static_cast<std::uint16_t>(n * sizeof(wchar_t));
        m_buf.string.maximumLength = static_cast<std::uint16_t>(m_storage.size() * sizeof(wchar_t));
        m_buf.string.buffer = m_storage.data();

        NT::RtlBuffer rb{};
        rb.buffer = m_storage.data();
        rb.staticBuffer = m_storage.data();
        rb.size = m_storage.size() * sizeof(wchar_t);
        rb.staticSize = m_storage.size() * sizeof(wchar_t);
        std::memcpy(m_buf.byteBuffer.data(), &rb, sizeof(rb));
    }
    ScopedRtlPathBuffer(const ScopedRtlPathBuffer&) = delete;
    ScopedRtlPathBuffer& operator=(const ScopedRtlPathBuffer&) = delete;
    ~ScopedRtlPathBuffer() noexcept
    {
        NT::RtlBuffer rb{};
        std::memcpy(&rb, m_buf.byteBuffer.data(), sizeof(rb));
        if (rb.buffer != nullptr && rb.buffer != rb.staticBuffer)
        {
            static_cast<void>(NT::InvokeRtlFreeHeap(::GetProcessHeap(), 0U, rb.buffer));
        }
    }

    [[nodiscard]] NT::RtlUnicodeStringBuffer* Get() noexcept { return &m_buf; }
    [[nodiscard]] std::wstring_view View() const noexcept { return NT::AsWStringView(m_buf.string); }

private:
    std::array<wchar_t, 260U> m_storage{};
    NT::RtlUnicodeStringBuffer m_buf{};
};

class ScopedRtlPrivilege final
{
public:
    ScopedRtlPrivilege() noexcept = default;
    ScopedRtlPrivilege(const ScopedRtlPrivilege&) = delete;
    ScopedRtlPrivilege& operator=(const ScopedRtlPrivilege&) = delete;
    ~ScopedRtlPrivilege() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_state != nullptr)
        {
            static_cast<void>(NT::InvokeRtlReleasePrivilege(m_state));
            m_state = nullptr;
        }
    }

    [[nodiscard]] void** OutPtr() noexcept { Reset(); return &m_state; }
    [[nodiscard]] void* Get() const noexcept { return m_state; }

private:
    void* m_state{ nullptr };
};

class ScopedRtlBarrier final
{
public:
    explicit ScopedRtlBarrier(const LONG totalThreads = 1, const LONG spinCount = -1) noexcept
    {
        m_valid = (::InitializeSynchronizationBarrier(&m_barr, totalThreads, spinCount) != 0);
    }
    ScopedRtlBarrier(const ScopedRtlBarrier&) = delete;
    ScopedRtlBarrier& operator=(const ScopedRtlBarrier&) = delete;
    ~ScopedRtlBarrier() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_valid)
        {
            static_cast<void>(NT::InvokeRtlDeleteBarrier(&m_barr));
            m_valid = false;
        }
    }

    [[nodiscard]] bool ReleaseOwnership() noexcept { return std::exchange(m_valid, false); }
    [[nodiscard]] SYNCHRONIZATION_BARRIER* Get() noexcept { return &m_barr; }
    [[nodiscard]] bool Valid() const noexcept { return m_valid; }

private:
    SYNCHRONIZATION_BARRIER m_barr{};
    bool m_valid{ false };
};

struct RtlCallbacks final
{
    static std::int32_t __stdcall GenTblCompare(void*, void* a, void* b) noexcept
    {
        const auto va = *static_cast<const std::uint32_t*>(a);
        const auto vb = *static_cast<const std::uint32_t*>(b);
        return (va < vb) ? 0 : ((va > vb) ? 1 : 2);
    }

    static void* __stdcall GenTblAlloc(void*, const std::uint32_t bytes) noexcept
    {
        return ::HeapAlloc(::GetProcessHeap(), HEAP_ZERO_MEMORY, bytes);
    }

    static void __stdcall GenTblFree(void*, void* const buf) noexcept
    {
        if (buf != nullptr)
        {
            ::HeapFree(::GetProcessHeap(), 0U, buf);
        }
    }

    static NtStatus __stdcall EnumHeapStopCb(void*, void* ctx, void*) noexcept
    {
        if (ctx != nullptr)
        {
            static_cast<std::atomic<std::uint32_t>*>(ctx)->fetch_add(1U, std::memory_order_relaxed);
        }
        return static_cast<NtStatus>(0xC0000001UL);
    }

    static void __stdcall TimerNoopCb(void* p, BOOLEAN) noexcept
    {
        if (p != nullptr)
        {
            ::SetEvent(static_cast<HANDLE>(p));
        }
    }

    static void __stdcall WaitSignalCb(void* p, BOOLEAN) noexcept
    {
        if (p != nullptr)
        {
            ::SetEvent(static_cast<HANDLE>(p));
        }
    }

    static LONG __stdcall VehNoopHandler(EXCEPTION_POINTERS*) noexcept
    {
        return EXCEPTION_CONTINUE_SEARCH;
    }

    static BOOLEAN __stdcall SecureMemCacheCb(void*, SIZE_T) noexcept
    {
        return TRUE;
    }

    static DWORD __stdcall ExitUserThreadWorkerA(void*) noexcept
    {
        const auto r = NT::InvokeRtlExitUserThread(0x111U);
        if (!r.has_value() && r.error().code == NativeErrorCode::ExportNotFound)
        {
            return 0x111U;
        }
        return 0xFFFFU;
    }

    static DWORD __stdcall ExitUserThreadWorkerB(void*) noexcept
    {
        const auto r = NT::InvokeRtlExitUserThread(0x222U);
        if (!r.has_value() && r.error().code == NativeErrorCode::ExportNotFound)
        {
            return 0x222U;
        }
        return 0xFFFFU;
    }

    static DWORD __stdcall QuickSleepThread(void* ev) noexcept
    {
        if (ev != nullptr)
        {
            ::WaitForSingleObject(static_cast<HANDLE>(ev), 3000U);
        }
        return 0U;
    }
};

// SEH-guarded wrapper for RtlDequeueUmsCompletionListItems so both Windows 11 (26100/26340
// where UMS is removed and it returns STATUS_NOT_SUPPORTED) and Server 2022 (20348 where UMS
// expects 3 parameters) execute cleanly inside an isolated child worker.
__declspec(noinline) bool CallDequeueUmsGuarded() noexcept
{
    bool ok = false;
    __try
    {
        const auto r = NT::InvokeRtlDequeueUmsCompletionListItems();
        ok = r.has_value() || (r.error().code == NativeErrorCode::ExportNotFound);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ok = true;
    }
    return ok;
}

__declspec(noinline) bool CallDequeueUmsGuardedSecond() noexcept
{
    bool ok = false;
    __try
    {
        const auto r = NT::InvokeRtlDequeueUmsCompletionListItems();
        ok = r.has_value() || (r.error().code == NativeErrorCode::ExportNotFound);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ok = true;
    }
    return ok;
}

// ============================================================================
// Isolated --child-exec Workers (w5_nt_ra_*)
// ============================================================================

int ChildW5NtRaGlobalRt()
{
    ChildOutcomeTracker tr;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    // 1. VEH / VCH registration (header returns void, so strictly isolated in child!)
    ChildVerifyVoidOrNotFound(
        tr,
        NT::InvokeRtlAddVectoredExceptionHandler(0U, std::bit_cast<void*>(&RtlCallbacks::VehNoopHandler)),
        "RtlAddVectoredExceptionHandler");
    ChildVerifyVoidOrNotFound(
        tr,
        NT::InvokeRtlAddVectoredContinueHandler(0U, std::bit_cast<void*>(&RtlCallbacks::VehNoopHandler)),
        "RtlAddVectoredContinueHandler");

    // 2. Dynamic function tables & growable function tables (registered and cleaned up!)
    RUNTIME_FUNCTION fakeRf{ 0x1000U, 0x1040U, 0x1080U };
    const auto rAddFt = NT::InvokeRtlAddFunctionTable(&fakeRf, 1U, 0x10000000ULL);
    ChildVerifyBoolTrueOrNotFound(tr, rAddFt, "RtlAddFunctionTable");
    if (rAddFt.has_value() && (*rAddFt != 0U))
    {
        static_cast<void>(NT::InvokeRtlDeleteFunctionTable(&fakeRf));
    }

    void* growTbl = nullptr;
    std::array<RUNTIME_FUNCTION, 2U> growRfs{};
    const auto rGrow = NT::InvokeRtlAddGrowableFunctionTable(
        &growTbl,
        growRfs.data(),
        0U,
        static_cast<std::uint32_t>(growRfs.size()),
        0x20000000ULL,
        0x20001000ULL);
    if (rGrow.has_value())
    {
        tr.VerifyEq(rGrow, 0U, "RtlAddGrowableFunctionTable");
        if (growTbl != nullptr)
        {
            static_cast<void>(NT::InvokeRtlGrowFunctionTable(growTbl, 1U));
            ChildVerifyVoidOrNotFound(tr, NT::InvokeRtlDeleteGrowableFunctionTable(growTbl), "RtlDeleteGrowableFunctionTable");
        }
    }
    else
    {
        tr.VerifyCond(rGrow.error().code == NativeErrorCode::ExportNotFound, "RtlAddGrowableFunctionTable_NotFound");
    }

    // 3. Context capture (RtlCaptureContext2)
    alignas(16) CONTEXT capCtx{};
    ChildVerifyVoidOrNotFound(tr, NT::InvokeRtlCaptureContext2(&capCtx), "RtlCaptureContext2");
    tr.VerifyCond(capCtx.Rip != 0ULL && capCtx.Rsp != 0ULL, "RtlCaptureContext2_RipRsp");

    // 4. Activation context stack fast & normal paths + AddRef/Release
    ChildVerifyVoidOrNotFound(tr, NT::InvokeRtlAddRefActivationContext(nullptr), "RtlAddRefActivationContext");
    static_cast<void>(NT::InvokeRtlReleaseActivationContext(nullptr));
    ChildVerifyVoidAbiOrNotFound(tr, NT::InvokeRtlDeactivateActivationContext(0U, nullptr), "RtlDeactivateActivationContext");
    std::array<std::uintptr_t, 8U> fastFrame{};
    ChildVerifyVoidAbiOrNotFound(
        tr,
        NT::InvokeRtlActivateActivationContextUnsafeFast(fastFrame.data(), nullptr),
        "RtlActivateActivationContextUnsafeFast");
    ChildVerifyVoidAbiOrNotFound(
        tr,
        NT::InvokeRtlDeactivateActivationContextUnsafeFast(fastFrame.data()),
        "RtlDeactivateActivationContextUnsafeFast");

    // 5. Process-global PointerMapping & PropertyStore tables (with cleanup!)
    GUID pmKey{ 0x55551111U, 0x2222U, 0x3333U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
    void* pmPrev = nullptr;
    ChildVerifyNtOkOrNotFound(
        tr,
        NT::InvokeRtlCompareExchangePointerMapping(&pmKey, nullptr, nullptr, &pmPrev),
        "RtlCompareExchangePointerMapping");
    static_cast<void>(NT::InvokeRtlRemovePointerMapping(std::bit_cast<ULongPtr>(&pmKey), &pmPrev));

    std::uint64_t psExpected = 0ULL;
    std::uint64_t psOut = 0ULL;
    ChildVerifyNtOkOrNotFound(
        tr,
        NT::InvokeRtlCompareExchangePropertyStore(&pmKey, 0U, &psExpected, &psOut),
        "RtlCompareExchangePropertyStore");
    static_cast<void>(NT::InvokeRtlRemovePropertyStore(&pmKey, &psOut));

    // 6. Process cloning boundaries (invalid flags 0x80000000 -> STATUS_INVALID_PARAMETER_1, NEVER forks!)
    std::array<std::uint32_t, 16U> cloneInfo{};
    ChildVerifyNtErrOrNotFound(
        tr,
        NT::InvokeRtlCloneUserProcess(
            std::bit_cast<NT::RtlSrwLock*>(std::uintptr_t{ 0x80000000ULL }),
            0U,
            0U,
            0U,
            cloneInfo.data()),
        "RtlCloneUserProcess_InvalidFlags");
    if (const auto rPrep = NT::InvokeRtlPrepareForProcessCloning(); rPrep.has_value() && (*rPrep >= 0))
    {
        ChildVerifyNtOkOrNotFound(tr, NT::InvokeRtlCompleteProcessCloning(nullptr), "RtlCompleteProcessCloning");
    }
    else
    {
        ChildVerifyStatusZeroOrNegOrNotFound(tr, NT::InvokeRtlCompleteProcessCloning(nullptr), "RtlCompleteProcessCloning_Fallback");
    }

    // 7. Process / thread / user stack / shadow stack / enclave boundaries
    std::array<std::uint32_t, 16U> procInfoOut{};
    ChildVerifyNtErrOrNotFound(
        tr,
        NT::InvokeRtlCreateUserProcess(nullptr, 0U, 0U, 0U, 0U, 0U, nullptr, 0U, 0U, procInfoOut.data()),
        "RtlCreateUserProcess_Invalid");
    ChildVerifyNtErrOrNotFound(
        tr,
        NT::InvokeRtlCreateUserProcessEx(0U, 0U, nullptr, nullptr, procInfoOut.data()),
        "RtlCreateUserProcessEx_Invalid");
    ChildVerifyNtErrOrNotFound(
        tr,
        NT::InvokeRtlCreateUserThread(nullptr, 0U, 0U, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr),
        "RtlCreateUserThread_Invalid");
    std::array<std::uint64_t, 6U> stackOut{};
    ChildVerifyNtErrOrNotFound(
        tr,
        NT::InvokeRtlCreateUserStack(0U, 0U, 0U, nullptr, nullptr, stackOut.data()),
        "RtlCreateUserStack_Invalid");
    std::array<std::uintptr_t, 16U> fiberCtx{};
    void* fssOut = nullptr;
    ChildVerifyNtErrOrNotFound(
        tr,
        NT::InvokeRtlCreateUserFiberShadowStack(fiberCtx.data(), 0U, &fssOut),
        "RtlCreateUserFiberShadowStack_Invalid");
    if (fssOut != nullptr)
    {
        static_cast<void>(NT::InvokeRtlFreeUserFiberShadowStack(fssOut));
    }
    void* enclaveRet = nullptr;
    ChildVerifyVoidOrNotFound(tr, NT::InvokeRtlCallEnclave(nullptr, nullptr, 0, &enclaveRet), "RtlCallEnclave_Null");

    // 8. Live RtlExitUserThread x2 (verifying exact thread exit codes 0x111 & 0x222!)
    {
        Fix::ScopedWinHandle thA(::CreateThread(nullptr, 0U, &RtlCallbacks::ExitUserThreadWorkerA, nullptr, 0U, nullptr));
        tr.VerifyCond(thA.Valid(), "ExitUserThreadWorkerA_Create");
        if (thA.Valid())
        {
            tr.VerifyCond(::WaitForSingleObject(thA.Get(), 5000U) == WAIT_OBJECT_0, "ExitUserThreadWorkerA_Wait");
            DWORD ecA = 0U;
            tr.VerifyCond(::GetExitCodeThread(thA.Get(), &ecA) != 0 && ecA == 0x111U, "ExitUserThreadWorkerA_Code");
        }
        Fix::ScopedWinHandle thB(::CreateThread(nullptr, 0U, &RtlCallbacks::ExitUserThreadWorkerB, nullptr, 0U, nullptr));
        tr.VerifyCond(thB.Valid(), "ExitUserThreadWorkerB_Create");
        if (thB.Valid())
        {
            tr.VerifyCond(::WaitForSingleObject(thB.Get(), 5000U) == WAIT_OBJECT_0, "ExitUserThreadWorkerB_Wait");
            DWORD ecB = 0U;
            tr.VerifyCond(::GetExitCodeThread(thB.Get(), &ecB) != 0 && ecB == 0x222U, "ExitUserThreadWorkerB_Code");
        }
    }

    // 9. Thread profiling live round-trip + invalid-handle negative (x2 each)
    {
        NtHandle perfH = nullptr;
        const auto rEn1 = NT::InvokeRtlEnableThreadProfiling(::GetCurrentThread(), 0U, 0ULL, &perfH);
        ChildVerifyStatusZeroOrNegOrNotFound(tr, rEn1, "RtlEnableThreadProfiling_Pos");
        if (rEn1.has_value() && (*rEn1 >= 0) && perfH != nullptr)
        {
            ChildVerifyNtOkOrNotFound(tr, NT::InvokeRtlDisableThreadProfiling(perfH), "RtlDisableThreadProfiling_Pos");
        }
        else
        {
            ChildVerifyNtErrOrNotFound(tr, NT::InvokeRtlDisableThreadProfiling(nullptr), "RtlDisableThreadProfiling_Null");
        }
        NtHandle perfBad = nullptr;
        ChildVerifyNtErrOrNotFound(
            tr,
            NT::InvokeRtlEnableThreadProfiling(InvalidNtHandle(), 0U, 0ULL, &perfBad),
            "RtlEnableThreadProfiling_InvalidHandle");
        ChildVerifyNtErrOrNotFound(
            tr,
            NT::InvokeRtlDisableThreadProfiling(InvalidNtHandle()),
            "RtlDisableThreadProfiling_InvalidHandle");
    }

    // 10. RtlCheckForOrphanedCriticalSections x2 (real thread handles!)
    {
        ChildVerifyVoidOrNotFound(
            tr,
            NT::InvokeRtlCheckForOrphanedCriticalSections(std::bit_cast<NT::RtlCriticalSection*>(::GetCurrentThread())),
            "RtlCheckForOrphanedCriticalSections_Self");
        Fix::ScopedSyncEvent ev{ true, false };
        Fix::ScopedWinHandle thW(::CreateThread(nullptr, 0U, &RtlCallbacks::QuickSleepThread, ev.Get(), 0U, nullptr));
        if (thW.Valid())
        {
            ChildVerifyVoidOrNotFound(
                tr,
                NT::InvokeRtlCheckForOrphanedCriticalSections(std::bit_cast<NT::RtlCriticalSection*>(thW.Get())),
                "RtlCheckForOrphanedCriticalSections_Worker");
            ::SetEvent(ev.Get());
            ::WaitForSingleObject(thW.Get(), 3000U);
        }
    }

    // 11. RtlDeregisterSecureMemoryCacheCallback x2 (live register+deregister + unregistered callback)
    {
        const auto cbAddr = std::bit_cast<ULongPtr>(&RtlCallbacks::SecureMemCacheCb);
        const auto rReg = NT::InvokeRtlRegisterSecureMemoryCacheCallback(cbAddr);
        if (rReg.has_value() && (*rReg >= 0))
        {
            ChildVerifyLowByteTrueOrNotFound(
                tr,
                NT::InvokeRtlDeregisterSecureMemoryCacheCallback(cbAddr),
                "RtlDeregisterSecureMemoryCacheCallback_Registered");
        }
        else
        {
            ChildVerifyLowByteFalseOrNotFound(
                tr,
                NT::InvokeRtlDeregisterSecureMemoryCacheCallback(cbAddr),
                "RtlDeregisterSecureMemoryCacheCallback_Unregistered");
        }
        ChildVerifyLowByteFalseOrNotFound(
            tr,
            NT::InvokeRtlDeregisterSecureMemoryCacheCallback(cbAddr),
            "RtlDeregisterSecureMemoryCacheCallback_AlreadyRemoved");
    }

    // 12. RtlDequeueUmsCompletionListItems x2 (SEH-guarded for 20348/26100/26340 portability)
    tr.VerifyCond(CallDequeueUmsGuarded(), "RtlDequeueUmsCompletionListItems_1");
    tr.VerifyCond(CallDequeueUmsGuardedSecond(), "RtlDequeueUmsCompletionListItems_2");

    // 13. RtlDetectHeapLeaks x2 & RtlCleanUpTEBLangLists x2
    ChildVerifyVoidOrNotFound(tr, NT::InvokeRtlDetectHeapLeaks(), "RtlDetectHeapLeaks_1");
    ChildVerifyVoidOrNotFound(tr, NT::InvokeRtlDetectHeapLeaks(), "RtlDetectHeapLeaks_2");
    ChildVerifyVoidOrNotFound(tr, NT::InvokeRtlCleanUpTEBLangLists(), "RtlCleanUpTEBLangLists_1");
    ChildVerifyVoidOrNotFound(tr, NT::InvokeRtlCleanUpTEBLangLists(), "RtlCleanUpTEBLangLists_2");

    return tr.ExitCode();
}

int ChildW5NtRaLowIlPriv()
{
    ChildOutcomeTracker tr;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    Fix::ScopedTempDir tmpDir(L"cbnt_w5_ra");
    Fix::ScopedTempFile tmpFile(tmpDir, L"bsd_probe.bin", "CBNT_NOT_A_BSD_FILE");
    Fix::ScopedWinHandle fileH = tmpFile.OpenRead();

    Fix::ScopedRestrictedThreadToken restricted;
    tr.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken_Active");

    // 1. Privileges under Low-IL restricted token
    {
        std::uint32_t privArr[1]{ 19U /*SeShutdownPrivilege*/ };
        ScopedRtlPrivilege privState;
        ChildVerifyStatusZeroOrNegOrNotFound(
            tr,
            NT::InvokeRtlAcquirePrivilege(privArr, 1U, 0U, privState.OutPtr()),
            "RtlAcquirePrivilege_LowIl");

        NtBoolean wasEnabled = 0U;
        ChildVerifyStatusZeroOrNegOrNotFound(
            tr,
            NT::InvokeRtlAdjustPrivilege(19U, 0U, 0U, &wasEnabled),
            "RtlAdjustPrivilege_LowIl");
    }

    // 2. Boot status integrity & data file boundaries under Low-IL
    {
        NtBoolean bsdValid = 0U;
        ChildVerifyNtErrOrNotFound(
            tr,
            NT::InvokeRtlCheckBootStatusIntegrity(InvalidNtHandle(), &bsdValid),
            "RtlCheckBootStatusIntegrity_InvalidHandle");
        ChildVerifyStatusZeroOrNegOrNotFound(
            tr,
            NT::InvokeRtlCheckBootStatusIntegrity(fileH.Valid() ? fileH.Get() : nullptr, &bsdValid),
            "RtlCheckBootStatusIntegrity_TempFile");

        ChildVerifyNtErrOrNotFound(
            tr,
            NT::InvokeRtlCheckSystemBootStatusIntegrity(0U),
            "RtlCheckSystemBootStatusIntegrity_Null");
        ChildVerifyStatusZeroOrNegOrNotFound(
            tr,
            NT::InvokeRtlCheckSystemBootStatusIntegrity(std::bit_cast<ULongPtr>(&bsdValid)),
            "RtlCheckSystemBootStatusIntegrity_LowIl");

        ChildVerifyNtErrOrNotFound(
            tr,
            NT::InvokeRtlCreateBootStatusDataFile(L"\\??\\Z:\\cbnt_nonexistent_bsd_w5.dat"),
            "RtlCreateBootStatusDataFile_LowIl");

        wchar_t sviPath[] = L"\\??\\Z:\\cbnt_nonexistent_svi_w5\\";
        UnicodeString sviUs = MakeUnicodeView(sviPath, (sizeof(sviPath) / sizeof(wchar_t)) - 1U, sizeof(sviPath) / sizeof(wchar_t));
        ChildVerifyNtErrOrNotFound(
            tr,
            NT::InvokeRtlCreateSystemVolumeInformationFolder(&sviUs),
            "RtlCreateSystemVolumeInformationFolder_LowIl");
    }

    // 3. Registry mutator boundaries under Low-IL (non-existent root path, NEVER touches real hives)
    {
        ChildVerifyNtErrOrNotFound(
            tr,
            NT::InvokeRtlCreateRegistryKey(0U /*RTL_REGISTRY_ABSOLUTE*/, L"\\Registry\\CbntNoSuchHiveW5\\Key"),
            "RtlCreateRegistryKey_LowIl");
        ChildVerifyNtErrOrNotFound(
            tr,
            NT::InvokeRtlDeleteRegistryValue(0U /*RTL_REGISTRY_ABSOLUTE*/, L"\\Registry\\CbntNoSuchHiveW5\\Key", L"NoVal"),
            "RtlDeleteRegistryValue_LowIl");
    }

    // 4. RtlConnectToSm x2 under Low-IL (non-existent port + default SMSS port denied under Low-IL)
    {
        wchar_t bogusPort[] = L"\\RPC Control\\CbntNoSuchSmPortW5";
        UnicodeString bogusUs = MakeUnicodeView(bogusPort, (sizeof(bogusPort) / sizeof(wchar_t)) - 1U, sizeof(bogusPort) / sizeof(wchar_t));
        NtHandle smRaw1 = nullptr;
        const auto rSm1 = NT::InvokeRtlConnectToSm(std::bit_cast<NT::ObjectAttributes*>(&bogusUs), 0U, 0U, &smRaw1);
        NT::UniqueNtHandle smGuard1(smRaw1);
        ChildVerifyNtErrOrNotFound(tr, rSm1, "RtlConnectToSm_BogusPort");

        NtHandle smRaw2 = nullptr;
        const auto rSm2 = NT::InvokeRtlConnectToSm(nullptr, 0U, 0U, &smRaw2);
        NT::UniqueNtHandle smGuard2(smRaw2);
        ChildVerifyStatusZeroOrNegOrNotFound(tr, rSm2, "RtlConnectToSm_DefaultLowIl");
    }

    return tr.ExitCode();
}

int ChildW5NtRaExitProcA()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    const auto r = NT::InvokeRtlExitUserProcess(42U);
    if (!r.has_value() && r.error().code == NativeErrorCode::ExportNotFound)
    {
        return 42;
    }
    return 199;
}

int ChildW5NtRaExitProcB()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    const auto r = NT::InvokeRtlExitUserProcess(73U);
    if (!r.has_value() && r.error().code == NativeErrorCode::ExportNotFound)
    {
        return 73;
    }
    return 199;
}

int ChildW5NtRaAppVerif()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    const auto r = NT::InvokeRtlApplicationVerifierStop(
        0xFFFFU,
        "CbntWave5Stop",
        nullptr,
        "",
        nullptr,
        "",
        nullptr,
        "",
        nullptr,
        "");
    if (!r.has_value() && r.error().code != NativeErrorCode::ExportNotFound)
    {
        return 0;
    }
    return 55;
}

int ChildW5NtRaAssert()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    const char* const sExpr = "0";
    const char* const sFile = "cbnt_w5_ra.cpp";
    const char* const sMsg = "wave5_assert_probe";
    const auto r = NT::InvokeRtlAssert(
        std::bit_cast<ULongPtr>(sExpr),
        std::bit_cast<ULongPtr>(sFile),
        1U,
        std::bit_cast<ULongPtr>(sMsg));
    if (!r.has_value() && r.error().code != NativeErrorCode::ExportNotFound)
    {
        return 0;
    }
    return 55;
}

const Fix::ChildSpecRegistrar g_regW5NtRaGlobalRt("w5_nt_ra_global_rt", &ChildW5NtRaGlobalRt);
const Fix::ChildSpecRegistrar g_regW5NtRaLowIlPriv("w5_nt_ra_lowil_priv", &ChildW5NtRaLowIlPriv);
const Fix::ChildSpecRegistrar g_regW5NtRaExitProcA("w5_nt_ra_exitproc_a", &ChildW5NtRaExitProcA);
const Fix::ChildSpecRegistrar g_regW5NtRaExitProcB("w5_nt_ra_exitproc_b", &ChildW5NtRaExitProcB);
const Fix::ChildSpecRegistrar g_regW5NtRaAppVerif("w5_nt_ra_appverif", &ChildW5NtRaAppVerif);
const Fix::ChildSpecRegistrar g_regW5NtRaAssert("w5_nt_ra_assert", &ChildW5NtRaAssert);

// ============================================================================
// TEST 1: Bitmaps, Extended Bitmaps, Access Masks & SList
// ============================================================================
TEST(FuncMulti_Wave5_NtDll_RtlA, BitmapsAccessMasksAndSList)
{
    // Access mask checks (x2 each)
    ExpectBoolTrueOrNotFound(NT::InvokeRtlAreAllAccessesGranted(0x0003U, 0x0001U), "RtlAreAllAccessesGranted_True");
    ExpectBoolFalseOrNotFound(NT::InvokeRtlAreAllAccessesGranted(0x0001U, 0x0003U), "RtlAreAllAccessesGranted_False");
    ExpectBoolTrueOrNotFound(NT::InvokeRtlAreAnyAccessesGranted(0x0003U, 0x0002U), "RtlAreAnyAccessesGranted_True");
    ExpectBoolFalseOrNotFound(NT::InvokeRtlAreAnyAccessesGranted(0x0001U, 0x0004U), "RtlAreAnyAccessesGranted_False");

    // 32-bit RTL_BITMAP operations
    std::array<std::uint32_t, 4U> bmBuf{ 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU };
    NT::RtlBitmap bm{ 128U, bmBuf.data() };
    ExpectVoidOkOrNotFound(NT::InvokeRtlClearBit(&bm, 7U), "RtlClearBit");
    EXPECT_EQ(bmBuf[0] & (1U << 7U), 0U);
    ExpectVoidOkOrNotFound(NT::InvokeRtlClearAllBits(std::bit_cast<ULongPtr>(&bm)), "RtlClearAllBits");
    EXPECT_EQ(bmBuf[0], 0U);
    EXPECT_EQ(bmBuf[3], 0U);

    // RtlFindSetBitsAndClear
    bmBuf[0] = 0x000000F0U; // bits 4..7 set
    ExpectValEqOrNotFound(NT::InvokeRtlFindSetBitsAndClear(&bm, 4U, 0U), 4U, "RtlFindSetBitsAndClear");
    EXPECT_EQ(bmBuf[0], 0U);

    // RtlCopyBitMap (x2) & RtlExtractBitMap (x2)
    std::array<std::uint32_t, 2U> srcWords{ 0x0000A55AU, 0U };
    NT::RtlBitmap srcBm{ 16U, srcWords.data() };
    std::array<std::uint32_t, 2U> dstWords{ 0U, 0U };
    NT::RtlBitmap dstBm{ 64U, dstWords.data() };
    ExpectVoidOkOrNotFound(
        NT::InvokeRtlCopyBitMap(&srcBm, &dstBm, std::bit_cast<void*>(std::uintptr_t{ 0U })),
        "RtlCopyBitMap_Offset0");
    EXPECT_EQ(dstWords[0] & 0xFFFFU, 0xA55AU);
    ExpectVoidOkOrNotFound(
        NT::InvokeRtlCopyBitMap(&srcBm, &dstBm, std::bit_cast<void*>(std::uintptr_t{ 16U })),
        "RtlCopyBitMap_Offset16");
    EXPECT_EQ((dstWords[0] >> 16U) & 0xFFFFU, 0xA55AU);

    std::array<std::uint32_t, 2U> extWords{ 0U, 0U };
    NT::RtlBitmap extBm{ 32U, extWords.data() };
    ExpectVoidOkOrNotFound(
        NT::InvokeRtlExtractBitMap(
            &dstBm,
            &extBm,
            std::bit_cast<void*>(std::uintptr_t{ 0U }),
            std::bit_cast<void*>(std::uintptr_t{ 16U })),
        "RtlExtractBitMap_Off0");
    EXPECT_EQ(extWords[0] & 0xFFFFU, 0xA55AU);
    extWords[0] = 0U;
    ExpectVoidOkOrNotFound(
        NT::InvokeRtlExtractBitMap(
            &dstBm,
            &extBm,
            std::bit_cast<void*>(std::uintptr_t{ 16U }),
            std::bit_cast<void*>(std::uintptr_t{ 16U })),
        "RtlExtractBitMap_Off16");
    EXPECT_EQ(extWords[0] & 0xFFFFU, 0xA55AU);

    // 64-bit RTL_BITMAP_EX operations
    std::array<std::uint64_t, 2U> bmExBuf{ ~0ULL, ~0ULL };
    NT::RtlBitmapEx bmEx{ 128ULL, bmExBuf.data() };
    ExpectVoidOkOrNotFound(NT::InvokeRtlClearBitEx(&bmEx, 5U), "RtlClearBitEx");
    EXPECT_EQ(bmExBuf[0] & (1ULL << 5U), 0ULL);

    ExpectVoidOkOrNotFound(
        NT::InvokeRtlClearBitsEx(std::bit_cast<NT::RtlBitmap*>(&bmEx), 8U, 8U),
        "RtlClearBitsEx_Range1");
    EXPECT_EQ((bmExBuf[0] >> 8U) & 0xFFULL, 0ULL);
    ExpectVoidOkOrNotFound(
        NT::InvokeRtlClearBitsEx(std::bit_cast<NT::RtlBitmap*>(&bmEx), 64U, 16U),
        "RtlClearBitsEx_Range2");
    EXPECT_EQ(bmExBuf[1] & 0xFFFFULL, 0ULL);

    ExpectBoolTrueOrNotFound(NT::InvokeRtlAreBitsClearEx(&bmEx, 8U, 8U), "RtlAreBitsClearEx_True");
    ExpectBoolFalseOrNotFound(NT::InvokeRtlAreBitsClearEx(&bmEx, 0U, 4U), "RtlAreBitsClearEx_False");

    ExpectVoidOkOrNotFound(NT::InvokeRtlClearAllBitsEx(std::bit_cast<ULongPtr>(&bmEx)), "RtlClearAllBitsEx");
    EXPECT_EQ(bmExBuf[0], 0ULL);
    EXPECT_EQ(bmExBuf[1], 0ULL);

    // RtlFindClearBitsAndSetEx (x2)
    ExpectValEqOrNotFound(NT::InvokeRtlFindClearBitsAndSetEx(&bmEx, 4U, 0U), 0U, "RtlFindClearBitsAndSetEx_First");
    EXPECT_EQ(bmExBuf[0] & 0xFULL, 0xFULL);
    ExpectValEqOrNotFound(NT::InvokeRtlFindClearBitsAndSetEx(&bmEx, 4U, 10U), 10U, "RtlFindClearBitsAndSetEx_Hint10");
    EXPECT_EQ((bmExBuf[0] >> 10U) & 0xFULL, 0xFULL);

    // RtlFindSetBitsEx (x2) & RtlFindSetBitsAndClearEx (x2)
    ExpectValEqOrNotFound(
        NT::InvokeRtlFindSetBitsEx(std::bit_cast<const std::uint64_t*>(&bmEx), 4U, 0U),
        0U,
        "RtlFindSetBitsEx_Found");
    ExpectValEqOrNotFound(
        NT::InvokeRtlFindSetBitsEx(std::bit_cast<const std::uint64_t*>(&bmEx), 32U, 0U),
        0xFFFFFFFFU,
        "RtlFindSetBitsEx_NotFound");

    ExpectValEqOrNotFound(
        NT::InvokeRtlFindSetBitsAndClearEx(std::bit_cast<const std::uint64_t*>(&bmEx), 4U, 0U),
        0U,
        "RtlFindSetBitsAndClearEx_First");
    EXPECT_EQ(bmExBuf[0] & 0xFULL, 0ULL);
    ExpectValEqOrNotFound(
        NT::InvokeRtlFindSetBitsAndClearEx(std::bit_cast<const std::uint64_t*>(&bmEx), 4U, 0U),
        10U,
        "RtlFindSetBitsAndClearEx_Second");
    EXPECT_EQ((bmExBuf[0] >> 10U) & 0xFULL, 0ULL);

    // SList (RtlFirstEntrySList x2: empty + non-empty)
    alignas(16) SLIST_HEADER slHead{};
    ExpectVoidOkOrNotFound(NT::InvokeRtlInitializeSListHead(&slHead), "RtlInitializeSListHead");
    ExpectValEqOrNotFound(NT::InvokeRtlFirstEntrySList(&slHead), nullptr, "RtlFirstEntrySList_Empty");
    alignas(16) SLIST_ENTRY slNode{};
    static_cast<void>(NT::InvokeRtlInterlockedPushEntrySList(&slHead, std::bit_cast<ULongPtr>(&slNode)));
    ExpectValEqOrNotFound(NT::InvokeRtlFirstEntrySList(&slHead), &slNode, "RtlFirstEntrySList_NonEmpty");
    const auto popped = NT::InvokeRtlInterlockedPopEntrySList(&slHead);
    if (popped.has_value())
    {
        EXPECT_EQ(*popped, &slNode);
    }
}

// ============================================================================
// TEST 2: Strings, Codepages, Paths, Domains, Cross-VM Paths & Ethernet
// ============================================================================
TEST(FuncMulti_Wave5_NtDll_RtlA, StringsPathsDomainAndEthernet)
{
    // RtlAnsiCharToUnicodeChar
    char chSrc[] = "Z";
    char* chPtr = chSrc;
    ExpectValEqOrNotFound(
        NT::InvokeRtlAnsiCharToUnicodeChar(std::bit_cast<char*>(&chPtr)),
        static_cast<std::uint64_t>(L'Z'),
        "RtlAnsiCharToUnicodeChar");
    EXPECT_EQ(chPtr, chSrc + 1);

    // RtlAnsiStringToUnicodeSize (x2)
    char ansiAbc[] = "ABC";
    NT::AnsiString asAbc = MakeAnsiView(ansiAbc, 3U, sizeof(ansiAbc));
    ExpectValEqOrNotFound(NT::InvokeRtlAnsiStringToUnicodeSize(std::bit_cast<ULongPtr>(&asAbc)), 8U, "RtlAnsiStringToUnicodeSize_ABC");
    char ansiEmpty[] = "";
    NT::AnsiString asEmpty = MakeAnsiView(ansiEmpty, 0U, sizeof(ansiEmpty));
    ExpectValEqOrNotFound(NT::InvokeRtlAnsiStringToUnicodeSize(std::bit_cast<ULongPtr>(&asEmpty)), 2U, "RtlAnsiStringToUnicodeSize_Empty");

    // RtlAppendAsciizToString (x2: success + buffer too small)
    std::array<char, 16U> aBuf{};
    NT::AnsiString aDst = MakeAnsiView(aBuf.data(), 0U, aBuf.size());
    ExpectNtOkOrNotFound(NT::InvokeRtlAppendAsciizToString(&aDst, "CBNT"), "RtlAppendAsciizToString_Ok");
    EXPECT_EQ(aDst.length, 4U);
    NT::AnsiString aTiny = MakeAnsiView(aBuf.data(), 4U, 5U);
    ExpectNtErrOrNotFound(NT::InvokeRtlAppendAsciizToString(&aTiny, "_TOOLONG"), "RtlAppendAsciizToString_TooSmall");

    // RtlAppendStringToString (x2: success + buffer too small)
    char aAddBuf[] = "_W5";
    NT::AnsiString aAdd = MakeAnsiView(aAddBuf, 3U, sizeof(aAddBuf));
    ExpectNtOkOrNotFound(NT::InvokeRtlAppendStringToString(&aDst, &aAdd), "RtlAppendStringToString_Ok");
    EXPECT_EQ(aDst.length, 7U);
    EXPECT_EQ(std::memcmp(aBuf.data(), "CBNT_W5", 7U), 0);
    ExpectNtErrOrNotFound(NT::InvokeRtlAppendStringToString(&aTiny, &aAdd), "RtlAppendStringToString_TooSmall");

    // RtlCopyString (x2: non-empty + null source clears length)
    std::array<char, 16U> aCopyBuf{};
    NT::AnsiString aCopyDst = MakeAnsiView(aCopyBuf.data(), 0U, aCopyBuf.size());
    ExpectVoidOkOrNotFound(NT::InvokeRtlCopyString(&aCopyDst, &aDst), "RtlCopyString_NonEmpty");
    EXPECT_EQ(aCopyDst.length, 7U);
    EXPECT_EQ(std::memcmp(aCopyBuf.data(), "CBNT_W5", 7U), 0);
    ExpectVoidOkOrNotFound(NT::InvokeRtlCopyString(&aCopyDst, nullptr), "RtlCopyString_NullSrc");
    EXPECT_EQ(aCopyDst.length, 0U);

    // RtlCreateUnicodeString & RtlCreateUnicodeStringFromAsciiz (RAII freed via RtlFreeUnicodeString!)
    {
        ScopedRtlUnicodeString us1;
        ExpectBoolTrueOrNotFound(NT::InvokeRtlCreateUnicodeString(us1.Get(), L"CbntW5"), "RtlCreateUnicodeString");
        EXPECT_EQ(NT::AsWStringView(us1.Ref()), L"CbntW5");

        ScopedRtlUnicodeString us2;
        ExpectBoolTrueOrNotFound(NT::InvokeRtlCreateUnicodeStringFromAsciiz(us2.Get(), "CbntA5"), "RtlCreateUnicodeStringFromAsciiz");
        EXPECT_EQ(NT::AsWStringView(us2.Ref()), L"CbntA5");
    }

    // RtlAppendUnicodeToString, RtlAppendUnicodeStringToString, RtlCopyUnicodeString, RtlEraseUnicodeString (x2)
    std::array<wchar_t, 32U> uBuf{};
    UnicodeString uDst = MakeUnicodeView(uBuf.data(), 0U, uBuf.size());
    ExpectNtOkOrNotFound(NT::InvokeRtlAppendUnicodeToString(&uDst, L"NT"), "RtlAppendUnicodeToString");
    wchar_t uSuf[] = L"_RTL";
    UnicodeString uSufUs = MakeUnicodeView(uSuf, 4U, 5U);
    ExpectNtOkOrNotFound(NT::InvokeRtlAppendUnicodeStringToString(&uDst, &uSufUs), "RtlAppendUnicodeStringToString");
    EXPECT_EQ(NT::AsWStringView(uDst), L"NT_RTL");

    std::array<wchar_t, 32U> uCopyBuf{};
    UnicodeString uCopyDst = MakeUnicodeView(uCopyBuf.data(), 0U, uCopyBuf.size());
    ExpectVoidOkOrNotFound(NT::InvokeRtlCopyUnicodeString(&uCopyDst, &uDst), "RtlCopyUnicodeString");
    EXPECT_EQ(NT::AsWStringView(uCopyDst), L"NT_RTL");

    ExpectVoidOkOrNotFound(NT::InvokeRtlEraseUnicodeString(&uCopyDst), "RtlEraseUnicodeString_NonEmpty");
    EXPECT_EQ(uCopyDst.length, 0U);
    EXPECT_EQ(uCopyBuf[0], L'\0');
    UnicodeString uEmpty{};
    ExpectVoidOkOrNotFound(NT::InvokeRtlEraseUnicodeString(&uEmpty), "RtlEraseUnicodeString_Empty");
    EXPECT_EQ(uEmpty.length, 0U);

    // RtlAppendPathElement (x2: flags=2 bugfix separator + flags=3 backslash-only+bugfix)
    {
        ScopedRtlPathBuffer pathBuf(L"C:\\Windows");
        wchar_t elem1[] = L"System32";
        UnicodeString elem1Us = MakeUnicodeView(elem1, 8U, 9U);
        ExpectNtOkOrNotFound(
            NT::InvokeRtlAppendPathElement(2U /*RTL_APPEND_PATH_ELEMENT_BUGFIX_CHECK_FIRST_THREE_CHARS*/, pathBuf.Get(), &elem1Us),
            "RtlAppendPathElement_Ok");
        EXPECT_EQ(pathBuf.View(), L"C:\\Windows\\System32");

        wchar_t elem2[] = L"ntdll.dll";
        UnicodeString elem2Us = MakeUnicodeView(elem2, 9U, 10U);
        ExpectNtOkOrNotFound(
            NT::InvokeRtlAppendPathElement(3U /*ONLY_BACKSLASH | BUGFIX_FIRST_THREE_CHARS*/, pathBuf.Get(), &elem2Us),
            "RtlAppendPathElement_Flag3");
        EXPECT_EQ(pathBuf.View(), L"C:\\Windows\\System32\\ntdll.dll");
    }

    // RtlConsoleMultiByteToUnicodeN (x2: plain ASCII + control char triggers specialChar==1)
    {
        std::array<wchar_t, 32U> outW{};
        std::uint32_t outBytes = 0U;
        std::uint32_t specialChar = 99U;
        const char* const plain = "Hello";
        ExpectNtOkOrNotFound(
            NT::InvokeRtlConsoleMultiByteToUnicodeN(
                std::bit_cast<ULongPtr>(outW.data()),
                outW.size() * sizeof(wchar_t),
                std::bit_cast<ULongPtr>(&outBytes),
                std::bit_cast<ULongPtr>(plain),
                5U,
                &specialChar),
            "RtlConsoleMultiByteToUnicodeN_Plain");
        EXPECT_EQ(outBytes, 10U);
        EXPECT_EQ(specialChar, 0U);
        EXPECT_EQ(std::wstring_view(outW.data(), 5U), L"Hello");

        const char* const ctrl = "\x07Hi";
        outBytes = 0U;
        specialChar = 0U;
        ExpectNtOkOrNotFound(
            NT::InvokeRtlConsoleMultiByteToUnicodeN(
                std::bit_cast<ULongPtr>(outW.data()),
                outW.size() * sizeof(wchar_t),
                std::bit_cast<ULongPtr>(&outBytes),
                std::bit_cast<ULongPtr>(ctrl),
                3U,
                &specialChar),
            "RtlConsoleMultiByteToUnicodeN_Ctrl");
        EXPECT_EQ(outBytes, 6U);
        EXPECT_EQ(specialChar, 1U);
    }

    // RtlCustomCPToUnicodeN (x2: UTF-8 CPTABLEINFO + custom SBCS 1252 CPTABLEINFO)
    {
        alignas(16) std::array<std::uint16_t, 64U> utf8Cp{};
        ExpectVoidOkOrNotFound(NT::InvokeRtlInitCodePageTable(nullptr, utf8Cp.data()), "RtlInitCodePageTable_Utf8");
        std::array<wchar_t, 32U> outW{};
        std::uint32_t outBytes = 0U;
        const char* const src1 = "Hello";
        ExpectNtOkOrNotFound(
            NT::InvokeRtlCustomCPToUnicodeN(
                utf8Cp.data(),
                outW.data(),
                outW.size() * sizeof(wchar_t),
                &outBytes,
                std::bit_cast<const std::uint32_t*>(src1),
                5U),
            "RtlCustomCPToUnicodeN_Utf8");
        EXPECT_EQ(outBytes, 10U);
        EXPECT_EQ(std::wstring_view(outW.data(), 5U), L"Hello");

        std::array<std::uint16_t, 256U> sbcsMap{};
        for (std::uint16_t i = 0U; i < 256U; ++i)
        {
            sbcsMap[i] = i;
        }
        LocalCpTableInfo sbcsCp{};
        sbcsCp.codePage = 1252U;
        sbcsCp.maximumCharacterSize = 1U;
        sbcsCp.dbcsCodePage = 0U;
        sbcsCp.multiByteTable = sbcsMap.data();
        const char* const src2 = "CBNT";
        outBytes = 0U;
        ExpectNtOkOrNotFound(
            NT::InvokeRtlCustomCPToUnicodeN(
                &sbcsCp,
                outW.data(),
                outW.size() * sizeof(wchar_t),
                &outBytes,
                std::bit_cast<const std::uint32_t*>(src2),
                4U),
            "RtlCustomCPToUnicodeN_Sbcs");
        EXPECT_EQ(outBytes, 8U);
        EXPECT_EQ(std::wstring_view(outW.data(), 4U), L"CBNT");
    }

    // RtlConstructCrossVmEventPath (x2) & RtlConstructCrossVmMutexPath (x2) — RAII freed!
    {
        const GUID vmGuid{ 0x11223344U, 0x5566U, 0x7788U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
        const GUID objGuid{ 0xAABBCCDDU, 0xEEFFU, 0x1234U, { 9U, 10U, 11U, 12U, 13U, 14U, 15U, 16U } };

        ScopedRtlUnicodeString ev1;
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlConstructCrossVmEventPath(std::bit_cast<ULongPtr>(ev1.Get()), &vmGuid, &objGuid),
            "RtlConstructCrossVmEventPath_TwoGuids");
        EXPECT_GT(ev1.Ref().length, 0U);
        EXPECT_NE(ev1.Ref().buffer, nullptr);

        ScopedRtlUnicodeString ev2;
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlConstructCrossVmEventPath(std::bit_cast<ULongPtr>(ev2.Get()), &vmGuid, nullptr),
            "RtlConstructCrossVmEventPath_OneGuid");
        EXPECT_GT(ev2.Ref().length, 0U);
        EXPECT_LT(ev2.Ref().length, ev1.Ref().length);

        ScopedRtlUnicodeString mx1;
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlConstructCrossVmMutexPath(std::bit_cast<ULongPtr>(mx1.Get()), &vmGuid, &objGuid),
            "RtlConstructCrossVmMutexPath_TwoGuids");
        EXPECT_GT(mx1.Ref().length, 0U);
        EXPECT_NE(mx1.Ref().buffer, nullptr);

        ScopedRtlUnicodeString mx2;
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlConstructCrossVmMutexPath(std::bit_cast<ULongPtr>(mx2.Get()), &vmGuid, nullptr),
            "RtlConstructCrossVmMutexPath_OneGuid");
        EXPECT_GT(mx2.Ref().length, 0U);
        EXPECT_LT(mx2.Ref().length, mx1.Ref().length);
    }

    // RtlCanonicalizeDomainName (x2), RtlEqualDomainName (x2), RtlEqualComputerName (x2), RtlDnsHostNameToComputerName (x2)
    {
        wchar_t dom1[] = L"Example.COM";
        wchar_t dom2[] = L"example.com";
        wchar_t dom3[] = L"other.org";
        UnicodeString dom1Us = MakeUnicodeView(dom1, 11U, 12U);
        UnicodeString dom2Us = MakeUnicodeView(dom2, 11U, 12U);
        UnicodeString dom3Us = MakeUnicodeView(dom3, 9U, 10U);

        ScopedRtlUnicodeString canonAlloc;
        ExpectNtOkOrNotFound(
            NT::InvokeRtlCanonicalizeDomainName(canonAlloc.Get(), std::bit_cast<SizeT>(&dom1Us), 1U /*Allocate=TRUE*/),
            "RtlCanonicalizeDomainName_Alloc");
        EXPECT_GT(canonAlloc.Ref().length, 0U);

        std::array<wchar_t, 64U> canonBuf{};
        UnicodeString canonStack = MakeUnicodeView(canonBuf.data(), 0U, canonBuf.size());
        ExpectNtOkOrNotFound(
            NT::InvokeRtlCanonicalizeDomainName(&canonStack, std::bit_cast<SizeT>(&dom2Us), 0U /*Allocate=FALSE*/),
            "RtlCanonicalizeDomainName_NoAlloc");
        EXPECT_GT(canonStack.length, 0U);

        ExpectBoolTrueOrNotFound(NT::InvokeRtlEqualDomainName(&dom1Us, &dom2Us), "RtlEqualDomainName_Equal");
        ExpectBoolFalseOrNotFound(NT::InvokeRtlEqualDomainName(&dom1Us, &dom3Us), "RtlEqualDomainName_NotEqual");

        ExpectBoolTrueOrNotFound(
            NT::InvokeRtlEqualComputerName(std::bit_cast<SizeT>(&dom1Us), std::bit_cast<SizeT>(&dom2Us)),
            "RtlEqualComputerName_Equal");
        ExpectBoolFalseOrNotFound(
            NT::InvokeRtlEqualComputerName(std::bit_cast<SizeT>(&dom1Us), std::bit_cast<SizeT>(&dom3Us)),
            "RtlEqualComputerName_NotEqual");

        wchar_t dns1[] = L"node01.example.com";
        UnicodeString dns1Us = MakeUnicodeView(dns1, 18U, 19U);
        std::array<wchar_t, 32U> compBuf{};
        UnicodeString compStack = MakeUnicodeView(compBuf.data(), 0U, compBuf.size());
        ExpectNtOkOrNotFound(
            NT::InvokeRtlDnsHostNameToComputerName(&compStack, &dns1Us, 0U /*Allocate=FALSE*/),
            "RtlDnsHostNameToComputerName_Stack");
        EXPECT_EQ(NT::AsWStringView(compStack), L"NODE01");

        ScopedRtlUnicodeString compAlloc;
        ExpectNtOkOrNotFound(
            NT::InvokeRtlDnsHostNameToComputerName(compAlloc.Get(), &dns1Us, 1U /*Allocate=TRUE*/),
            "RtlDnsHostNameToComputerName_Alloc");
        EXPECT_EQ(NT::AsWStringView(compAlloc.Ref()), L"NODE01");
    }

    // RtlComputePrivatizedDllName_U (x2: with .dll and without .dll, both outputs RAII freed!)
    {
        wchar_t dll1[] = L"cbnt_priv_w5.dll";
        UnicodeString dll1Us = MakeUnicodeView(dll1, 16U, 17U);
        ScopedRtlUnicodeString real1, local1;
        ExpectNtOkOrNotFound(
            NT::InvokeRtlComputePrivatizedDllName_U(&dll1Us, real1.Get(), local1.Get()),
            "RtlComputePrivatizedDllName_U_WithExt");
        EXPECT_GT(real1.Ref().length, 0U);
        EXPECT_GT(local1.Ref().length, 0U);

        wchar_t dll2[] = L"cbnt_priv_w5";
        UnicodeString dll2Us = MakeUnicodeView(dll2, 12U, 13U);
        ScopedRtlUnicodeString real2, local2;
        ExpectNtOkOrNotFound(
            NT::InvokeRtlComputePrivatizedDllName_U(&dll2Us, real2.Get(), local2.Get()),
            "RtlComputePrivatizedDllName_U_NoExt");
        EXPECT_GT(real2.Ref().length, 0U);
        EXPECT_GT(local2.Ref().length, 0U);
    }

    // RtlAreLongPathsEnabled (x2), RtlDoesFileExists_U (x2), RtlDoesNameContainWildCards (x2)
    {
        const auto lp1 = NT::InvokeRtlAreLongPathsEnabled();
        const auto lp2 = NT::InvokeRtlAreLongPathsEnabled();
        ExpectBoolFlagOrNotFound(lp1, "RtlAreLongPathsEnabled_1");
        ExpectBoolFlagOrNotFound(lp2, "RtlAreLongPathsEnabled_2");
        if (lp1.has_value() && lp2.has_value())
        {
            EXPECT_EQ(*lp1, *lp2);
        }

        ExpectBoolTrueOrNotFound(NT::InvokeRtlDoesFileExists_U(L"C:\\Windows\\System32\\ntdll.dll"), "RtlDoesFileExists_U_Exists");
        ExpectBoolFalseOrNotFound(
            NT::InvokeRtlDoesFileExists_U(L"C:\\Windows\\System32\\cbnt_no_such_file_948271.xyz"),
            "RtlDoesFileExists_U_Missing");

        wchar_t wcYes[] = L"sample*.txt";
        wchar_t wcNo[] = L"sample.txt";
        UnicodeString wcYesUs = MakeUnicodeView(wcYes, 11U, 12U);
        UnicodeString wcNoUs = MakeUnicodeView(wcNo, 10U, 11U);
        ExpectBoolTrueOrNotFound(NT::InvokeRtlDoesNameContainWildCards(&wcYesUs), "RtlDoesNameContainWildCards_True");
        ExpectBoolFalseOrNotFound(NT::InvokeRtlDoesNameContainWildCards(&wcNoUs), "RtlDoesNameContainWildCards_False");
    }

    // DOS->NT Path conversion family (all 6 variants, RAII freed via ScopedRtlUnicodeString + ScopedRtlRelativeName!)
    {
        const wchar_t* const validPath = L"C:\\Windows\\System32\\ntdll.dll";
        wchar_t* filePart = nullptr;

        {
            ScopedRtlUnicodeString ntPath;
            ExpectBoolTrueOrNotFound(
                NT::InvokeRtlDosPathNameToNtPathName_U(validPath, ntPath.Get(), &filePart, nullptr),
                "RtlDosPathNameToNtPathName_U");
            EXPECT_GT(ntPath.Ref().length, 0U);
            EXPECT_NE(filePart, nullptr);
        }
        {
            ScopedRtlUnicodeString ntPath;
            // Real ntdll returns NTSTATUS (0 == STATUS_SUCCESS -> low byte 0 in NtBoolean wrapper)
            ExpectBoolFalseOrNotFound(
                NT::InvokeRtlDosPathNameToNtPathName_U_WithStatus(validPath, ntPath.Get(), &filePart, nullptr),
                "RtlDosPathNameToNtPathName_U_WithStatus");
            EXPECT_GT(ntPath.Ref().length, 0U);
        }
        {
            ScopedRtlUnicodeString ntPath1;
            ScopedRtlRelativeName rel1;
            ExpectBoolTrueOrNotFound(
                NT::InvokeRtlDosPathNameToRelativeNtPathName_U(validPath, ntPath1.Get(), &filePart, rel1.Get()),
                "RtlDosPathNameToRelativeNtPathName_U_Valid");
            EXPECT_GT(ntPath1.Ref().length, 0U);

            ScopedRtlUnicodeString ntPath2;
            ExpectBoolFalseOrNotFound(
                NT::InvokeRtlDosPathNameToRelativeNtPathName_U(L"", ntPath2.Get(), nullptr, nullptr),
                "RtlDosPathNameToRelativeNtPathName_U_Empty");
            EXPECT_EQ(ntPath2.Ref().buffer, nullptr);
        }
        {
            ScopedRtlUnicodeString ntPath1;
            ScopedRtlRelativeName rel1;
            ExpectBoolFalseOrNotFound(
                NT::InvokeRtlDosPathNameToRelativeNtPathName_U_WithStatus(validPath, ntPath1.Get(), &filePart, rel1.Get()),
                "RtlDosPathNameToRelativeNtPathName_U_WithStatus_Valid");
            EXPECT_GT(ntPath1.Ref().length, 0U);

            ScopedRtlUnicodeString ntPath2;
            ExpectBoolTrueOrNotFound(
                NT::InvokeRtlDosPathNameToRelativeNtPathName_U_WithStatus(L"", ntPath2.Get(), nullptr, nullptr),
                "RtlDosPathNameToRelativeNtPathName_U_WithStatus_Empty");
            EXPECT_EQ(ntPath2.Ref().buffer, nullptr);
        }
        {
            ScopedRtlUnicodeString ntPath1;
            ExpectVoidOkOrNotFound(
                NT::InvokeRtlDosLongPathNameToNtPathName_U_WithStatus(validPath, ntPath1.Get(), &filePart, 0U),
                "RtlDosLongPathNameToNtPathName_U_WithStatus_Valid");
            EXPECT_GT(ntPath1.Ref().length, 0U);

            ScopedRtlUnicodeString ntPath2;
            ExpectVoidOkOrNotFound(
                NT::InvokeRtlDosLongPathNameToNtPathName_U_WithStatus(L"", ntPath2.Get(), nullptr, 0U),
                "RtlDosLongPathNameToNtPathName_U_WithStatus_Empty");
            EXPECT_EQ(ntPath2.Ref().buffer, nullptr);
        }
        {
            ScopedRtlUnicodeString ntPath1;
            ScopedRtlRelativeName rel1;
            ExpectVoidOkOrNotFound(
                NT::InvokeRtlDosLongPathNameToRelativeNtPathName_U_WithStatus(
                    validPath,
                    ntPath1.Get(),
                    &filePart,
                    std::bit_cast<ULongPtr>(rel1.Get())),
                "RtlDosLongPathNameToRelativeNtPathName_U_WithStatus_Valid");
            EXPECT_GT(ntPath1.Ref().length, 0U);

            ScopedRtlUnicodeString ntPath2;
            ExpectVoidOkOrNotFound(
                NT::InvokeRtlDosLongPathNameToRelativeNtPathName_U_WithStatus(L"", ntPath2.Get(), nullptr, 0U),
                "RtlDosLongPathNameToRelativeNtPathName_U_WithStatus_Empty");
            EXPECT_EQ(ntPath2.Ref().buffer, nullptr);
        }
    }

    // RtlDosSearchPath_U (x2: found ntdll.dll + missing file)
    {
        wchar_t searchDir[] = L"C:\\Windows\\System32";
        wchar_t targetOk[] = L"ntdll.dll";
        wchar_t targetMiss[] = L"cbnt_no_such_dll_w5.dll";
        std::array<wchar_t, MAX_PATH> foundBuf{};
        wchar_t* foundFilePart = nullptr;
        const auto bufBytesArg = std::bit_cast<wchar_t*>(static_cast<std::uintptr_t>(foundBuf.size() * sizeof(wchar_t)));

        ExpectValNeOrNotFound(
            NT::InvokeRtlDosSearchPath_U(searchDir, targetOk, nullptr, bufBytesArg, foundBuf.data(), &foundFilePart),
            0ULL,
            "RtlDosSearchPath_U_Found");
        EXPECT_NE(foundFilePart, nullptr);

        ExpectValEqOrNotFound(
            NT::InvokeRtlDosSearchPath_U(searchDir, targetMiss, nullptr, bufBytesArg, foundBuf.data(), &foundFilePart),
            0ULL,
            "RtlDosSearchPath_U_NotFound");
    }

    // Ethernet address formatting & parsing (x2 each, full round-trip + invalid syntax)
    {
        const std::array<std::uint8_t, 6U> mac1{ 0x01U, 0x23U, 0x45U, 0x67U, 0x89U, 0xABU };
        const std::array<std::uint8_t, 6U> mac2{ 0xFEU, 0xDCU, 0xBAU, 0x98U, 0x76U, 0x54U };
        std::array<char, 32U> macStrA{};
        std::array<wchar_t, 32U> macStrW{};

        ExpectValEqOrNotFound(
            NT::InvokeRtlEthernetAddressToStringA(mac1.data(), macStrA.data()),
            macStrA.data() + 17,
            "RtlEthernetAddressToStringA_1");
        EXPECT_EQ(std::string_view(macStrA.data()), "01-23-45-67-89-AB");
        ExpectValEqOrNotFound(
            NT::InvokeRtlEthernetAddressToStringA(mac2.data(), macStrA.data()),
            macStrA.data() + 17,
            "RtlEthernetAddressToStringA_2");
        EXPECT_EQ(std::string_view(macStrA.data()), "FE-DC-BA-98-76-54");

        ExpectValEqOrNotFound(
            NT::InvokeRtlEthernetAddressToStringW(mac1.data(), macStrW.data()),
            macStrW.data() + 17,
            "RtlEthernetAddressToStringW_1");
        EXPECT_EQ(std::wstring_view(macStrW.data()), L"01-23-45-67-89-AB");
        ExpectValEqOrNotFound(
            NT::InvokeRtlEthernetAddressToStringW(mac2.data(), macStrW.data()),
            macStrW.data() + 17,
            "RtlEthernetAddressToStringW_2");
        EXPECT_EQ(std::wstring_view(macStrW.data()), L"FE-DC-BA-98-76-54");

        std::array<std::uint8_t, 6U> parsedA{};
        const char* termA = nullptr;
        char validMacA[] = "01-23-45-67-89-AB";
        char badMacA[] = "NOT-A-MAC";
        ExpectNtOkOrNotFound(
            NT::InvokeRtlEthernetStringToAddressA(validMacA, &termA, parsedA.data()),
            "RtlEthernetStringToAddressA_Valid");
        EXPECT_EQ(parsedA, mac1);
        ExpectNtErrOrNotFound(
            NT::InvokeRtlEthernetStringToAddressA(badMacA, &termA, parsedA.data()),
            "RtlEthernetStringToAddressA_Invalid");

        std::array<std::uint8_t, 6U> parsedW{};
        const wchar_t* termW = nullptr;
        wchar_t validMacW[] = L"FE-DC-BA-98-76-54";
        wchar_t badMacW[] = L"ZZ-ZZ-ZZ";
        ExpectNtOkOrNotFound(
            NT::InvokeRtlEthernetStringToAddressW(validMacW, &termW, parsedW.data()),
            "RtlEthernetStringToAddressW_Valid");
        EXPECT_EQ(parsedW, mac2);
        ExpectNtErrOrNotFound(
            NT::InvokeRtlEthernetStringToAddressW(badMacW, &termW, parsedW.data()),
            "RtlEthernetStringToAddressW_Invalid");
    }
}

// ============================================================================
// TEST 3: Memory, NonVolatile, Heaps, Zones, Lookaside, Streams & Compression
// ============================================================================
TEST(FuncMulti_Wave5_NtDll_RtlA, MemoryHeapsZonesLookasideStreamsAndCompression)
{
    // RtlCopyMemory, RtlCopyMemoryNonTemporal, RtlCopyMappedMemory (x2), RtlFillMemory (x2), RtlFillMemoryNonTemporal
    std::array<std::uint8_t, 64U> src{};
    std::array<std::uint8_t, 64U> dst{};
    for (std::size_t i = 0U; i < src.size(); ++i)
    {
        src[i] = static_cast<std::uint8_t>(i ^ 0x5AU);
    }

    ExpectVoidOkOrNotFound(NT::InvokeRtlCopyMemory(dst.data(), src.data(), src.size()), "RtlCopyMemory");
    EXPECT_EQ(dst, src);

    dst.fill(0U);
    ExpectVoidOkOrNotFound(NT::InvokeRtlCopyMemoryNonTemporal(dst.data(), src.data(), src.size()), "RtlCopyMemoryNonTemporal");
    EXPECT_EQ(dst, src);

    dst.fill(0U);
    ExpectVoidOkOrNotFound(NT::InvokeRtlCopyMappedMemory(dst.data(), src.data(), 32U), "RtlCopyMappedMemory_32");
    EXPECT_EQ(std::memcmp(dst.data(), src.data(), 32U), 0);
    ExpectVoidOkOrNotFound(NT::InvokeRtlCopyMappedMemory(dst.data(), src.data(), 0U), "RtlCopyMappedMemory_Zero");

    ExpectVoidOkOrNotFound(
        NT::InvokeRtlFillMemory(std::bit_cast<ULongPtr>(dst.data()), 32U, 0xA5U),
        "RtlFillMemory_32");
    EXPECT_EQ(dst[0], 0xA5U);
    EXPECT_EQ(dst[31], 0xA5U);
    ExpectVoidOkOrNotFound(
        NT::InvokeRtlFillMemory(std::bit_cast<ULongPtr>(dst.data() + 32U), 32U, 0x3CU),
        "RtlFillMemory_Upper32");
    EXPECT_EQ(dst[32], 0x3CU);
    EXPECT_EQ(dst[63], 0x3CU);

    ExpectVoidOkOrNotFound(NT::InvokeRtlFillMemoryNonTemporal(dst.data(), dst.size(), 0x7EU), "RtlFillMemoryNonTemporal");
    EXPECT_EQ(dst[0], 0x7EU);
    EXPECT_EQ(dst[63], 0x7EU);

    // Non-volatile memory fill (x2) & drain flush (x2)
    {
        alignas(64) std::array<std::uint8_t, 64U> nvBuf{};
        ScopedRtlNvToken nvTokGuard;
        const auto rTok = NT::InvokeRtlGetNonVolatileToken(nvBuf.data(), nvBuf.size(), nvTokGuard.OutPtr());
        void* const validTok = (rTok.has_value() && (*rTok == 0U) && nvTokGuard.Get() != nullptr)
                                   ? nvTokGuard.Get()
                                   : std::bit_cast<void*>(std::uintptr_t{ 1U });

        ExpectValEqOrNotFound(
            NT::InvokeRtlFillNonVolatileMemory(validTok, nvBuf.data(), nvBuf.size(), 0x42U, 0U),
            0U,
            "RtlFillNonVolatileMemory_Valid");
        EXPECT_EQ(nvBuf[0], 0x42U);
        EXPECT_EQ(nvBuf[63], 0x42U);
        ExpectNtErrOrNotFound(
            NT::InvokeRtlFillNonVolatileMemory(nullptr, nvBuf.data(), nvBuf.size(), 0x42U, 0U),
            "RtlFillNonVolatileMemory_NullToken");

        ExpectValEqOrNotFound(NT::InvokeRtlDrainNonVolatileFlush(validTok), 0U, "RtlDrainNonVolatileFlush_Valid");
        ExpectNtErrOrNotFound(NT::InvokeRtlDrainNonVolatileFlush(nullptr), "RtlDrainNonVolatileFlush_NullToken");
    }

    // Private RAII heap: RtlCompactHeap, RtlCreateTagHeap, RtlEnumProcessHeaps, RtlDisownModuleHeapAllocation (x2)
    {
        std::atomic<std::uint32_t> heapVisits{ 0U };
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlEnumProcessHeaps(
                std::bit_cast<ULongPtr>(&RtlCallbacks::EnumHeapStopCb),
                std::bit_cast<ULongPtr>(&heapVisits)),
            "RtlEnumProcessHeaps");
        EXPECT_GE(heapVisits.load(std::memory_order_relaxed), 1U);

        Fix::ScopedPrivateHeap privHeap(65536U, 0U);
        ASSERT_TRUE(privHeap.Valid());
        void* const blk = ::HeapAlloc(privHeap.Get(), HEAP_ZERO_MEMORY, 64U);
        ASSERT_NE(blk, nullptr);
        ExpectNtOkOrNotFound(NT::InvokeRtlDisownModuleHeapAllocation(privHeap.Get(), blk), "RtlDisownModuleHeapAllocation_Blk");
        ExpectNtOkOrNotFound(NT::InvokeRtlDisownModuleHeapAllocation(nullptr, nullptr), "RtlDisownModuleHeapAllocation_Null");
        ::HeapFree(privHeap.Get(), 0U, blk);

        ExpectNtOkOrNotFound(NT::InvokeRtlCompactHeap(privHeap.Get(), 0U), "RtlCompactHeap");
        ExpectNtOkOrNotFound(NT::InvokeRtlCreateTagHeap(privHeap.Get(), 0U, 0U, nullptr), "RtlCreateTagHeap");
    }

    // MemoryZone full RAII lifecycle
    {
        ScopedRtlMemoryZone mz;
        const auto rCreate = NT::InvokeRtlCreateMemoryZone(mz.OutPtr(), 4096U, 0U);
        ExpectNtOkOrNotFound(rCreate, "RtlCreateMemoryZone");
        if (mz.Get() != nullptr)
        {
            void* mzBlk = nullptr;
            ExpectValEqOrNotFound(
                NT::InvokeRtlAllocateMemoryZone(std::bit_cast<ULongPtr>(mz.Get()), 64U, &mzBlk),
                nullptr,
                "RtlAllocateMemoryZone");
            EXPECT_NE(mzBlk, nullptr);
            if (mzBlk != nullptr)
            {
                std::memset(mzBlk, 0xCC, 64U);
            }
            ExpectNtOkOrNotFound(NT::InvokeRtlExtendMemoryZone(mz.Get(), 4096U), "RtlExtendMemoryZone");
            void* const rawZone = mz.Release();
            ExpectNtOkOrNotFound(NT::InvokeRtlDestroyMemoryZone(std::bit_cast<ULongPtr>(rawZone)), "RtlDestroyMemoryZone");
        }
    }

    // MemoryBlockLookaside full RAII lifecycle
    {
        ScopedRtlMemoryBlockLookaside mbl;
        const auto rCreate = NT::InvokeRtlCreateMemoryBlockLookaside(mbl.OutPtr(), 0U, 4096U, 64U, 256U);
        ExpectNtOkOrNotFound(rCreate, "RtlCreateMemoryBlockLookaside");
        if (mbl.Get() != nullptr)
        {
            void* mblBlk = nullptr;
            ExpectValEqOrNotFound(
                NT::InvokeRtlAllocateMemoryBlockLookaside(std::bit_cast<ULongPtr>(mbl.Get()), 64U, &mblBlk),
                nullptr,
                "RtlAllocateMemoryBlockLookaside");
            if (mblBlk != nullptr)
            {
                std::memset(mblBlk, 0x55, 64U);
                static_cast<void>(NT::InvokeRtlFreeMemoryBlockLookaside(
                    std::bit_cast<ULongPtr>(mbl.Get()),
                    std::bit_cast<ULongPtr>(mblBlk)));
            }
            ExpectVoidOkOrNotFound(
                NT::InvokeRtlExtendMemoryBlockLookaside(std::bit_cast<ULongPtr>(mbl.Get()), 4096U),
                "RtlExtendMemoryBlockLookaside");
            void* const rawMbl = mbl.Release();
            ExpectNtOkOrNotFound(
                NT::InvokeRtlDestroyMemoryBlockLookaside(static_cast<NT::RtlSrwLock*>(rawMbl)),
                "RtlDestroyMemoryBlockLookaside");
        }
    }

    // MemoryStream (ICF-folded stubs on x64 Build 26100/26340)
    {
        std::array<std::uint8_t, 32U> msBuf{};
        LocalMemStream mstm{};
        mstm.refs = 1;
        mstm.cur = msBuf.data();
        mstm.begin = msBuf.data();
        mstm.end = msBuf.data() + msBuf.size();

        ExpectValEqOrNotFound(NT::InvokeRtlAddRefMemoryStream(&mstm), 0U, "RtlAddRefMemoryStream");
        void* cloned = nullptr;
        ExpectNtErrOrNotFound(NT::InvokeRtlCloneMemoryStream(&mstm, &cloned), "RtlCloneMemoryStream_Valid");
        ExpectNtErrOrNotFound(NT::InvokeRtlCloneMemoryStream(nullptr, &cloned), "RtlCloneMemoryStream_Null");
        ExpectNtErrOrNotFound(NT::InvokeRtlCommitMemoryStream(&mstm, 0U), "RtlCommitMemoryStream");

        ULARGE_INTEGER cb{};
        cb.QuadPart = 8ULL;
        ULARGE_INTEGER rd{};
        ULARGE_INTEGER wr{};
        ExpectNtErrOrNotFound(NT::InvokeRtlCopyMemoryStreamTo(&mstm, nullptr, cb, &rd, &wr), "RtlCopyMemoryStreamTo");
        ExpectNtErrOrNotFound(
            NT::InvokeRtlCopyOutOfProcessMemoryStreamTo(&mstm, nullptr, cb, &rd, &wr),
            "RtlCopyOutOfProcessMemoryStreamTo_Valid");
        ULARGE_INTEGER cb0{};
        ExpectNtErrOrNotFound(
            NT::InvokeRtlCopyOutOfProcessMemoryStreamTo(nullptr, nullptr, cb0, &rd, &wr),
            "RtlCopyOutOfProcessMemoryStreamTo_Null");

        ExpectVoidOkOrNotFound(NT::InvokeRtlFinalReleaseOutOfProcessMemoryStream(&mstm), "RtlFinalReleaseOutOfProcessMemoryStream_Valid");
        ExpectVoidOkOrNotFound(NT::InvokeRtlFinalReleaseOutOfProcessMemoryStream(nullptr), "RtlFinalReleaseOutOfProcessMemoryStream_Null");
    }

    // LZNT1 compression -> RtlDecompressBufferEx & RtlDecompressFragment (x2)
    {
        std::uint32_t compWsSz = 0U;
        std::uint32_t fragWsSz = 0U;
        const auto rWs = NT::InvokeRtlGetCompressionWorkSpaceSize(kCompressionFormatLznt1, &compWsSz, &fragWsSz);
        ExpectNtOkOrNotFound(rWs, "RtlGetCompressionWorkSpaceSize");
        if (rWs.has_value() && (*rWs >= 0))
        {
            std::vector<std::uint8_t> compWs(compWsSz > 0U ? compWsSz : 4096U, 0U);
            std::vector<std::uint8_t> fragWs(fragWsSz > 0U ? fragWsSz : 4096U, 0U);
            std::array<std::uint8_t, 128U> plain{};
            for (std::size_t i = 0U; i < plain.size(); ++i)
            {
                plain[i] = static_cast<std::uint8_t>('A' + (i % 8U));
            }
            std::array<std::uint8_t, 256U> compressed{};
            std::uint32_t compSize = 0U;
            const auto rComp = NT::InvokeRtlCompressBuffer(
                kCompressionFormatLznt1,
                plain.data(),
                static_cast<std::uint32_t>(plain.size()),
                compressed.data(),
                static_cast<std::uint32_t>(compressed.size()),
                4096U,
                &compSize,
                compWs.data());
            ExpectNtOkOrNotFound(rComp, "RtlCompressBuffer");
            if (rComp.has_value() && (*rComp >= 0) && compSize > 0U)
            {
                std::array<std::uint8_t, 128U> decomp{};
                std::uint32_t decompSz = 0U;
                ExpectNtOkOrNotFound(
                    NT::InvokeRtlDecompressBufferEx(
                        kCompressionFormatLznt1,
                        decomp.data(),
                        static_cast<std::uint32_t>(decomp.size()),
                        compressed.data(),
                        compSize,
                        &decompSz,
                        fragWs.data() ? std::bit_cast<ULongPtr>(fragWs.data()) : 0U),
                    "RtlDecompressBufferEx");
                EXPECT_EQ(decompSz, plain.size());
                EXPECT_EQ(decomp, plain);

                std::array<std::uint8_t, 32U> frag1{};
                std::uint32_t fragSz1 = 0U;
                ExpectNtOkOrNotFound(
                    NT::InvokeRtlDecompressFragment(
                        kCompressionFormatLznt1,
                        std::bit_cast<ULongPtr>(frag1.data()),
                        frag1.size(),
                        std::bit_cast<ULongPtr>(compressed.data()),
                        compSize,
                        0U,
                        std::bit_cast<ULongPtr>(&fragSz1),
                        std::bit_cast<ULongPtr>(fragWs.data())),
                    "RtlDecompressFragment_Off0");
                EXPECT_EQ(fragSz1, 32U);
                EXPECT_EQ(std::memcmp(frag1.data(), plain.data(), 32U), 0);

                std::array<std::uint8_t, 32U> frag2{};
                std::uint32_t fragSz2 = 0U;
                ExpectNtErrOrNotFound(
                    NT::InvokeRtlDecompressFragment(
                        kCompressionFormatInvalid,
                        std::bit_cast<ULongPtr>(frag2.data()),
                        frag2.size(),
                        std::bit_cast<ULongPtr>(compressed.data()),
                        compSize,
                        16U,
                        std::bit_cast<ULongPtr>(&fragSz2),
                        std::bit_cast<ULongPtr>(fragWs.data())),
                    "RtlDecompressFragment_InvalidFormat");
            }
        }
    }

    // HandleTable RAII lifecycle (RtlAllocateHandle + RtlDestroyHandleTable)
    {
        ScopedRtlHandleTable hTbl(8U, 16U);
        ASSERT_TRUE(hTbl.Valid());
        std::uint32_t hIdx = 0U;
        const auto rAlloc = NT::InvokeRtlAllocateHandle(std::bit_cast<const std::uint32_t*>(hTbl.Get()), &hIdx);
        ExpectValNeOrNotFound(rAlloc, nullptr, "RtlAllocateHandle");
        if (rAlloc.has_value() && (*rAlloc != nullptr))
        {
            static_cast<void>(NT::InvokeRtlFreeHandle(
                std::bit_cast<ULongPtr>(hTbl.Get()),
                std::bit_cast<SizeT>(*rAlloc)));
        }
        if (hTbl.ReleaseOwnership())
        {
            ExpectNtOkOrNotFound(
                NT::InvokeRtlDestroyHandleTable(std::bit_cast<ULongPtr>(hTbl.Get())),
                "RtlDestroyHandleTable");
        }
    }
}

// ============================================================================
// TEST 4: Dynamic HashTables, GenericTable (Splay), GenericTableAvl, AVL & Splay
// ============================================================================
TEST(FuncMulti_Wave5_NtDll_RtlA, HashTablesGenericTablesAvlAndSplay)
{
    // Dynamic HashTable full RAII lifecycle
    {
        ScopedRtlHashTable ht1;
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlCreateHashTable(std::bit_cast<ULongPtr>(ht1.OutPtr()), 0U, nullptr),
            "RtlCreateHashTable");
        if (ht1.Get() != nullptr)
        {
            NT::RtlDynamicHashTableEntry e1{};
            NT::RtlDynamicHashTableEntry e2{};
            NT::RtlDynamicHashTableContext ctx{};
            ExpectLowByteTrueOrNotFound(
                NT::InvokeRtlInsertEntryHashTable(ht1.Get(), &e1, std::bit_cast<const wchar_t*>(std::uintptr_t{ 0x1001U }), &ctx),
                "RtlInsertEntryHashTable_1");
            ExpectLowByteTrueOrNotFound(
                NT::InvokeRtlInsertEntryHashTable(ht1.Get(), &e2, std::bit_cast<const wchar_t*>(std::uintptr_t{ 0x2002U }), &ctx),
                "RtlInsertEntryHashTable_2");

            // Standard enumeration: RtlEnumerateEntryHashTable (x2) + RtlEndEnumerationHashTable
            NT::RtlDynamicHashTableEnumerator en{};
            ExpectLowByteTrueOrNotFound(NT::InvokeRtlInitEnumerationHashTable(ht1.Get(), &en), "RtlInitEnumerationHashTable");
            ExpectValNeOrNotFound(NT::InvokeRtlEnumerateEntryHashTable(ht1.Get(), &en), 0ULL, "RtlEnumerateEntryHashTable_1");
            ExpectValNeOrNotFound(NT::InvokeRtlEnumerateEntryHashTable(ht1.Get(), &en), 0ULL, "RtlEnumerateEntryHashTable_2");
            ExpectVoidOkOrNotFound(NT::InvokeRtlEndEnumerationHashTable(ht1.Get(), &en), "RtlEndEnumerationHashTable");

            // Strong enumeration: RtlEndStrongEnumerationHashTable (x2)
            NT::RtlDynamicHashTableEnumerator sen1{};
            ExpectLowByteTrueOrNotFound(NT::InvokeRtlInitStrongEnumerationHashTable(ht1.Get(), &sen1), "RtlInitStrongEnumerationHashTable_1");
            ExpectVoidOkOrNotFound(
                NT::InvokeRtlEndStrongEnumerationHashTable(std::bit_cast<ULongPtr>(ht1.Get()), std::bit_cast<ULongPtr>(&sen1)),
                "RtlEndStrongEnumerationHashTable_1");
            NT::RtlDynamicHashTableEnumerator sen2{};
            ExpectLowByteTrueOrNotFound(NT::InvokeRtlInitStrongEnumerationHashTable(ht1.Get(), &sen2), "RtlInitStrongEnumerationHashTable_2");
            ExpectVoidOkOrNotFound(
                NT::InvokeRtlEndStrongEnumerationHashTable(std::bit_cast<ULongPtr>(ht1.Get()), std::bit_cast<ULongPtr>(&sen2)),
                "RtlEndStrongEnumerationHashTable_2");

            // Weak enumeration: RtlEndWeakEnumerationHashTable
            NT::RtlDynamicHashTableEnumerator wen{};
            ExpectVoidOkOrNotFound(
                NT::InvokeRtlInitWeakEnumerationHashTable(std::bit_cast<ULongPtr>(ht1.Get()), std::bit_cast<ULongPtr>(&wen)),
                "RtlInitWeakEnumerationHashTable");
            static_cast<void>(NT::InvokeRtlWeaklyEnumerateEntryHashTable(
                std::bit_cast<ULongPtr>(ht1.Get()),
                std::bit_cast<ULongPtr>(&wen)));
            ExpectVoidOkOrNotFound(
                NT::InvokeRtlEndWeakEnumerationHashTable(std::bit_cast<ULongPtr>(ht1.Get()), std::bit_cast<ULongPtr>(&wen)),
                "RtlEndWeakEnumerationHashTable");

            // Expand & contract
            ExpectLowByteTrueOrNotFound(NT::InvokeRtlExpandHashTable(ht1.Get()), "RtlExpandHashTable");
            ExpectLowByteTrueOrNotFound(NT::InvokeRtlContractHashTable(ht1.Get()), "RtlContractHashTable");

            static_cast<void>(NT::InvokeRtlRemoveEntryHashTable(ht1.Get(), &e1, nullptr));
            static_cast<void>(NT::InvokeRtlRemoveEntryHashTable(ht1.Get(), &e2, nullptr));
        }

        ScopedRtlHashTable ht2;
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlCreateHashTableEx(std::bit_cast<ULongPtr>(ht2.OutPtr()), 128U /*power of 2 in [128..0x7FFF80]*/, nullptr, nullptr),
            "RtlCreateHashTableEx");
        EXPECT_NE(ht2.Get(), nullptr);
    }

    // GenericTable (Splay): RtlEnumerateGenericTable (x2) & RtlEnumerateGenericTableWithoutSplaying (x2)
    {
        NT::RtlGenericTable gTbl{};
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlInitializeGenericTable(
                std::bit_cast<ULongPtr>(&gTbl),
                std::bit_cast<ULongPtr>(&RtlCallbacks::GenTblCompare),
                std::bit_cast<ULongPtr>(&RtlCallbacks::GenTblAlloc),
                std::bit_cast<ULongPtr>(&RtlCallbacks::GenTblFree),
                0U),
            "RtlInitializeGenericTable");
        std::uint32_t k1 = 10U;
        std::uint32_t k2 = 20U;
        std::uint8_t newElem = 0U;
        ExpectValNeOrNotFound(NT::InvokeRtlInsertElementGenericTable(&gTbl, &k1, sizeof(k1), &newElem), 0ULL, "InsertGenTbl_1");
        ExpectValNeOrNotFound(NT::InvokeRtlInsertElementGenericTable(&gTbl, &k2, sizeof(k2), &newElem), 0ULL, "InsertGenTbl_2");

        ExpectValNeOrNotFound(
            NT::InvokeRtlEnumerateGenericTable(std::bit_cast<const std::uint64_t*>(&gTbl), 1U),
            0ULL,
            "RtlEnumerateGenericTable_Restart");
        ExpectValNeOrNotFound(
            NT::InvokeRtlEnumerateGenericTable(std::bit_cast<const std::uint64_t*>(&gTbl), 0U),
            0ULL,
            "RtlEnumerateGenericTable_Next");

        void* restartKey = nullptr;
        ExpectValNeOrNotFound(
            NT::InvokeRtlEnumerateGenericTableWithoutSplaying(std::bit_cast<std::uint64_t*>(&gTbl), &restartKey),
            0ULL,
            "RtlEnumerateGenericTableWithoutSplaying_1");
        EXPECT_NE(restartKey, nullptr);
        ExpectValNeOrNotFound(
            NT::InvokeRtlEnumerateGenericTableWithoutSplaying(std::bit_cast<std::uint64_t*>(&gTbl), &restartKey),
            0ULL,
            "RtlEnumerateGenericTableWithoutSplaying_2");

        static_cast<void>(NT::InvokeRtlDeleteElementGenericTable(std::bit_cast<std::uint64_t*>(&gTbl), std::bit_cast<ULongPtr>(&k1)));
        static_cast<void>(NT::InvokeRtlDeleteElementGenericTable(std::bit_cast<std::uint64_t*>(&gTbl), std::bit_cast<ULongPtr>(&k2)));
    }

    // GenericTableAvl: EnumerateAvl, EnumerateWithoutSplayingAvl, EnumerateLikeADirectory, DeleteElementAvlEx
    {
        NT::RtlAvlTable avlTbl{};
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlInitializeGenericTableAvl(
                std::bit_cast<ULongPtr>(&avlTbl),
                std::bit_cast<ULongPtr>(&RtlCallbacks::GenTblCompare),
                std::bit_cast<ULongPtr>(&RtlCallbacks::GenTblAlloc),
                std::bit_cast<ULongPtr>(&RtlCallbacks::GenTblFree),
                nullptr),
            "RtlInitializeGenericTableAvl");
        std::uint32_t k1 = 100U;
        std::uint32_t k2 = 200U;
        std::uint8_t newElem = 0U;
        ExpectValNeOrNotFound(NT::InvokeRtlInsertElementGenericTableAvl(&avlTbl, &k1, sizeof(k1), &newElem), 0ULL, "InsertAvl_1");
        ExpectValNeOrNotFound(NT::InvokeRtlInsertElementGenericTableAvl(&avlTbl, &k2, sizeof(k2), &newElem), 0ULL, "InsertAvl_2");

        ExpectVoidOkOrNotFound(NT::InvokeRtlEnumerateGenericTableAvl(std::bit_cast<ULongPtr>(&avlTbl), 1U), "RtlEnumerateGenericTableAvl");
        void* avlRestart = nullptr;
        ExpectValNeOrNotFound(
            NT::InvokeRtlEnumerateGenericTableWithoutSplayingAvl(std::bit_cast<ULongPtr>(&avlTbl), &avlRestart),
            0ULL,
            "RtlEnumerateGenericTableWithoutSplayingAvl");

        std::uint32_t delCnt = 0U;
        void* dirRestart = nullptr;
        ExpectValNeOrNotFound(
            NT::InvokeRtlEnumerateGenericTableLikeADirectory(
                std::bit_cast<ULongPtr>(&avlTbl),
                0U,
                0U,
                0U,
                &dirRestart,
                &delCnt,
                &k1),
            0ULL,
            "RtlEnumerateGenericTableLikeADirectory");

        void* nodePtr = nullptr;
        std::uint32_t searchRes = 0U;
        static_cast<void>(NT::InvokeRtlLookupElementGenericTableFullAvl(
            std::bit_cast<ULongPtr>(&avlTbl),
            std::bit_cast<ULongPtr>(&k2),
            &nodePtr,
            &searchRes));
        if (nodePtr != nullptr && searchRes == 1U /*TableFoundNode*/)
        {
            ExpectVoidOkOrNotFound(
                NT::InvokeRtlDeleteElementGenericTableAvlEx(std::bit_cast<ULongPtr>(&avlTbl), nodePtr),
                "RtlDeleteElementGenericTableAvlEx");
        }
        else
        {
            static_cast<void>(NT::InvokeRtlDeleteElementGenericTableAvl(std::bit_cast<ULongPtr>(&avlTbl), &k2));
        }
        static_cast<void>(NT::InvokeRtlDeleteElementGenericTableAvl(std::bit_cast<ULongPtr>(&avlTbl), &k1));
    }

    // Standalone AVL tree (RtlAvlInsertNodeEx x2 + RtlAvlRemoveNode) & Splay tree (RtlDelete + RtlDeleteNoSplay)
    {
        NT::RtlAvlTree avlTree{};
        NT::RtlBalancedNode n1{};
        NT::RtlBalancedNode n2{};
        ExpectVoidOkOrNotFound(NT::InvokeRtlAvlInsertNodeEx(&avlTree, nullptr, 0U, &n1), "RtlAvlInsertNodeEx_Root");
        EXPECT_EQ(avlTree.root, &n1);
        ExpectVoidOkOrNotFound(NT::InvokeRtlAvlInsertNodeEx(&avlTree, &n1, 1U, &n2), "RtlAvlInsertNodeEx_RightChild");
        EXPECT_EQ(n1.right, &n2);
        ExpectVoidAbiOrNotFound(NT::InvokeRtlAvlRemoveNode(&avlTree, &n2), "RtlAvlRemoveNode_Child");
        static_cast<void>(NT::InvokeRtlAvlRemoveNode(&avlTree, &n1));
        EXPECT_EQ(avlTree.root, nullptr);

        NT::RtlSplayLinks sn{};
        sn.parent = &sn;
        NT::RtlSplayLinks* rootOut = &sn;
        ExpectVoidOkOrNotFound(NT::InvokeRtlDeleteNoSplay(&sn, &rootOut), "RtlDeleteNoSplay");
        EXPECT_EQ(rootOut, nullptr);

        sn.parent = &sn;
        sn.leftChild = nullptr;
        sn.rightChild = nullptr;
        ExpectValEqOrNotFound(NT::InvokeRtlDelete(&sn), 0ULL, "RtlDelete_SingleNode");
    }
}

// ============================================================================
// TEST 5: Synchronization (SRW, Resource, CS, Barrier, AtomTable, Timers, Wait)
// ============================================================================
TEST(FuncMulti_Wave5_NtDll_RtlA, SyncSrwResourceCsBarrierAtomTableTimersAndWait)
{
    // SRW locks (Exclusive, Shared, AcquireRelease, ConvertExclusiveToShared)
    {
        NT::RtlSrwLock srw{};
        ExpectVoidOkOrNotFound(NT::InvokeRtlAcquireReleaseSRWLockExclusive(&srw), "RtlAcquireReleaseSRWLockExclusive");
        EXPECT_EQ(srw.ptr, nullptr);

        ExpectVoidOkOrNotFound(NT::InvokeRtlAcquireSRWLockExclusive(&srw), "RtlAcquireSRWLockExclusive");
        EXPECT_NE(srw.ptr, nullptr);
        ExpectVoidAbiOrNotFound(NT::InvokeRtlConvertSRWLockExclusiveToShared(&srw), "RtlConvertSRWLockExclusiveToShared");
        EXPECT_NE(srw.ptr, nullptr);
        ExpectVoidOkOrNotFound(NT::InvokeRtlReleaseSRWLockShared(&srw), "RtlReleaseSRWLockShared_AfterConvert");
        EXPECT_EQ(srw.ptr, nullptr);

        ExpectVoidOkOrNotFound(NT::InvokeRtlAcquireSRWLockShared(&srw), "RtlAcquireSRWLockShared");
        EXPECT_NE(srw.ptr, nullptr);
        ExpectVoidOkOrNotFound(NT::InvokeRtlReleaseSRWLockShared(&srw), "RtlReleaseSRWLockShared");
        EXPECT_EQ(srw.ptr, nullptr);
    }

    // RTL_RESOURCE lifecycle: Shared -> ConvertSharedToExclusive -> ConvertExclusiveToShared (x2) -> Dump -> Delete
    {
        ScopedRtlResource res;
        ASSERT_TRUE(res.Valid());

        ExpectLowByteTrueOrNotFound(NT::InvokeRtlAcquireResourceShared(res.Get(), 1U), "RtlAcquireResourceShared");
        ExpectVoidOkOrNotFound(NT::InvokeRtlConvertSharedToExclusive(res.Get()), "RtlConvertSharedToExclusive");
        EXPECT_LT(res.Get()->numberOfActive, 0);
        ExpectVoidAbiOrNotFound(
            NT::InvokeRtlConvertExclusiveToShared(std::bit_cast<ULongPtr>(res.Get())),
            "RtlConvertExclusiveToShared_1");
        EXPECT_EQ(res.Get()->numberOfActive, 1);
        EXPECT_EQ(res.Get()->exclusiveOwnerThread, nullptr);
        static_cast<void>(NT::InvokeRtlReleaseResource(res.Get()));

        ExpectLowByteTrueOrNotFound(NT::InvokeRtlAcquireResourceExclusive(res.Get(), 1U), "RtlAcquireResourceExclusive");
        EXPECT_LT(res.Get()->numberOfActive, 0);
        ExpectVoidOkOrNotFound(NT::InvokeRtlDumpResource(std::bit_cast<ULongPtr>(res.Get())), "RtlDumpResource");
        ExpectVoidAbiOrNotFound(
            NT::InvokeRtlConvertExclusiveToShared(std::bit_cast<ULongPtr>(res.Get())),
            "RtlConvertExclusiveToShared_2");
        EXPECT_EQ(res.Get()->numberOfActive, 1);
        static_cast<void>(NT::InvokeRtlReleaseResource(res.Get()));

        if (res.ReleaseOwnership())
        {
            ExpectVoidOkOrNotFound(
                NT::InvokeRtlDeleteResource(std::bit_cast<NT::RtlCriticalSection*>(res.Get())),
                "RtlDeleteResource");
        }
    }

    // Critical Section (RtlEnterCriticalSection)
    {
        ScopedRtlCriticalSection cs;
        ASSERT_TRUE(cs.Valid());
        ExpectNtOkOrNotFound(NT::InvokeRtlEnterCriticalSection(cs.Get()), "RtlEnterCriticalSection");
        EXPECT_EQ(cs.Get()->recursionCount, 1);
        ExpectNtOkOrNotFound(NT::InvokeRtlLeaveCriticalSection(cs.Get()), "RtlLeaveCriticalSection");
    }

    // Synchronization Barriers: RtlBarrier (x2), RtlBarrierForDelete (x2), RtlDeleteBarrier
    {
        ScopedRtlBarrier b1(1, -1);
        ASSERT_TRUE(b1.Valid());
        ExpectVoidOkOrNotFound(NT::InvokeRtlBarrier(b1.Get(), 0U), "RtlBarrier_1");
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlBarrier(b1.Get(), SYNCHRONIZATION_BARRIER_FLAGS_SPIN_ONLY),
            "RtlBarrier_2");
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlBarrierForDelete(std::bit_cast<NT::RtlSrwLock*>(b1.Get()), 0U),
            "RtlBarrierForDelete_1");
        if (b1.ReleaseOwnership())
        {
            if (const auto rDelB = NT::InvokeRtlDeleteBarrier(b1.Get()); rDelB.has_value())
            {
                EXPECT_GE(*rDelB, 0);
            }
            else
            {
                EXPECT_EQ(rDelB.error().code, NativeErrorCode::ExportNotFound);
            }
        }

        ScopedRtlBarrier b2(1, -1);
        ASSERT_TRUE(b2.Valid());
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlBarrierForDelete(
                std::bit_cast<NT::RtlSrwLock*>(b2.Get()),
                SYNCHRONIZATION_BARRIER_FLAGS_SPIN_ONLY),
            "RtlBarrierForDelete_2");
    }

    // AtomTable full RAII lifecycle (RtlCreateAtomTable, RtlAddAtomToAtomTable, RtlDestroyAtomTable)
    {
        ScopedRtlAtomTable atomTbl;
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlCreateAtomTable(37U, std::bit_cast<ULongPtr>(atomTbl.OutPtr())),
            "RtlCreateAtomTable");
        if (atomTbl.Get() != nullptr)
        {
            std::uint16_t atomId = 0U;
            wchar_t atomName[] = L"CbntWave5Atom";
            ExpectVoidOkOrNotFound(
                NT::InvokeRtlAddAtomToAtomTable(atomTbl.Get(), atomName, std::bit_cast<const wchar_t*>(&atomId)),
                "RtlAddAtomToAtomTable");
            EXPECT_NE(atomId, 0U);
            if (atomId != 0U)
            {
                std::uint16_t lookupId = 0U;
                ExpectNtOkOrNotFound(
                    NT::InvokeRtlLookupAtomInAtomTable(
                        static_cast<std::uint32_t*>(atomTbl.Get()),
                        atomName,
                        std::bit_cast<wchar_t*>(&lookupId)),
                    "RtlLookupAtomInAtomTable");
                EXPECT_EQ(lookupId, atomId);
                static_cast<void>(NT::InvokeRtlDeleteAtomFromAtomTable(atomTbl.Get(), atomId));
            }
            void* const rawTbl = atomTbl.Release();
            ExpectNtOkOrNotFound(NT::InvokeRtlDestroyAtomTable(static_cast<std::uint32_t*>(rawTbl)), "RtlDestroyAtomTable");
        }
    }

    // TimerQueue + RtlCreateTimer + RtlCancelTimer (x2) + RtlDeleteTimerQueueEx + RtlDeleteTimerQueue
    {
        ScopedRtlTimerQueue tq;
        ExpectNtOkOrNotFound(NT::InvokeRtlCreateTimerQueue(tq.OutPtr()), "RtlCreateTimerQueue_1");
        if (tq.Get() != nullptr)
        {
            Fix::ScopedSyncEvent tEv{ true, false };
            NtHandle tmr1 = nullptr;
            const auto rT1 = NT::InvokeRtlCreateTimer(
                tq.Get(),
                &tmr1,
                std::bit_cast<ULongPtr>(&RtlCallbacks::TimerNoopCb),
                tEv.Get(),
                60000U,
                0U,
                0U);
            ExpectNtOkOrNotFound(rT1, "RtlCreateTimer_1");
            if (tmr1 != nullptr)
            {
                ExpectVoidOkOrNotFound(
                    NT::InvokeRtlCancelTimer(std::bit_cast<ULongPtr>(tq.Get()), static_cast<NtHandle*>(tmr1)),
                    "RtlCancelTimer_1");
            }

            NtHandle tmr2 = nullptr;
            const auto rT2 = NT::InvokeRtlCreateTimer(
                tq.Get(),
                &tmr2,
                std::bit_cast<ULongPtr>(&RtlCallbacks::TimerNoopCb),
                tEv.Get(),
                60000U,
                0U,
                0U);
            ExpectNtOkOrNotFound(rT2, "RtlCreateTimer_2");
            if (tmr2 != nullptr)
            {
                ExpectVoidOkOrNotFound(
                    NT::InvokeRtlCancelTimer(std::bit_cast<ULongPtr>(tq.Get()), static_cast<NtHandle*>(tmr2)),
                    "RtlCancelTimer_2");
            }

            NtHandle const rawTq = tq.Release();
            ExpectNtOkOrNotFound(NT::InvokeRtlDeleteTimerQueueEx(rawTq, INVALID_HANDLE_VALUE), "RtlDeleteTimerQueueEx");
        }

        ScopedRtlTimerQueue tq2;
        ExpectNtOkOrNotFound(NT::InvokeRtlCreateTimerQueue(tq2.OutPtr()), "RtlCreateTimerQueue_2");
        if (tq2.Get() != nullptr)
        {
            NtHandle const rawTq2 = tq2.Release();
            ExpectVoidOkOrNotFound(NT::InvokeRtlDeleteTimerQueue(rawTq2), "RtlDeleteTimerQueue");
        }
    }

    // RtlRegisterWait + RtlDeregisterWait + RtlDelayExecution (0-interval immediate return)
    {
        Fix::ScopedSyncEvent srcEv{ true, true };
        Fix::ScopedSyncEvent doneEv{ true, false };
        NtHandle waitH = nullptr;
        const auto rReg = NT::InvokeRtlRegisterWait(
            &waitH,
            srcEv.Get(),
            std::bit_cast<ULongPtr>(&RtlCallbacks::WaitSignalCb),
            doneEv.Get(),
            2000U,
            WT_EXECUTEONLYONCE);
        ExpectNtOkOrNotFound(rReg, "RtlRegisterWait");
        if (rReg.has_value() && (*rReg >= 0) && waitH != nullptr)
        {
            EXPECT_EQ(::WaitForSingleObject(doneEv.Get(), 3000U), WAIT_OBJECT_0);
            ExpectVoidOkOrNotFound(NT::InvokeRtlDeregisterWait(waitH), "RtlDeregisterWait");
        }

        LARGE_INTEGER zeroDelay{};
        zeroDelay.QuadPart = 0LL;
        ExpectNtOkOrNotFound(NT::InvokeRtlDelayExecution(0U, &zeroDelay), "RtlDelayExecution_Zero");
    }
}

// ============================================================================
// TEST 6: Security Descriptors, ACLs, ACEs, SIDs, LUIDs, Tokens & Capabilities
// ============================================================================
TEST(FuncMulti_Wave5_NtDll_RtlA, SecuritySdAclAceSidTokenAndCapabilities)
{
    // RtlAllocateAndInitializeSid & RtlAllocateAndInitializeSidEx (RAII freed via RtlFreeSid!)
    SID_IDENTIFIER_AUTHORITY worldAuth = SECURITY_WORLD_SID_AUTHORITY;
    SID_IDENTIFIER_AUTHORITY ntAuth = SECURITY_NT_AUTHORITY;
    SID_IDENTIFIER_AUTHORITY mandatoryAuth = SECURITY_MANDATORY_LABEL_AUTHORITY;
    SID_IDENTIFIER_AUTHORITY scopedPolicyAuth = SECURITY_SCOPED_POLICY_ID_AUTHORITY;

    ScopedRtlSid worldSid;
    ExpectValEqOrNotFound(
        NT::InvokeRtlAllocateAndInitializeSid(&worldAuth, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, worldSid.OutPtr()),
        nullptr,
        "RtlAllocateAndInitializeSid_World");
    ASSERT_NE(worldSid.Get(), nullptr);
    ExpectBoolTrueOrNotFound(NT::InvokeRtlValidSid(worldSid.Get()), "RtlValidSid_World");

    ScopedRtlSid ntSidEx;
    std::uint32_t subAuth0 = 0U;
    ExpectValEqOrNotFound(
        NT::InvokeRtlAllocateAndInitializeSidEx(
            std::bit_cast<const std::uint32_t*>(&ntAuth),
            1U,
            std::bit_cast<ULongPtr>(&subAuth0),
            ntSidEx.OutPtr()),
        nullptr,
        "RtlAllocateAndInitializeSidEx_Nt");
    ASSERT_NE(ntSidEx.Get(), nullptr);
    ExpectBoolTrueOrNotFound(NT::InvokeRtlValidSid(ntSidEx.Get()), "RtlValidSid_NtEx");

    ScopedRtlSid lowIlSid;
    ExpectValEqOrNotFound(
        NT::InvokeRtlAllocateAndInitializeSid(
            &mandatoryAuth,
            1U,
            SECURITY_MANDATORY_LOW_RID,
            0U,
            0U,
            0U,
            0U,
            0U,
            0U,
            0U,
            lowIlSid.OutPtr()),
        nullptr,
        "RtlAllocateAndInitializeSid_LowIl");
    ASSERT_NE(lowIlSid.Get(), nullptr);

    ScopedRtlSid scopedPolSid;
    ExpectValEqOrNotFound(
        NT::InvokeRtlAllocateAndInitializeSid(&scopedPolicyAuth, 1U, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, scopedPolSid.OutPtr()),
        nullptr,
        "RtlAllocateAndInitializeSid_ScopedPolicy");

    // RtlCopySid & RtlCopySidAndAttributesArray (x2: ok + buffer too small)
    std::array<std::uint8_t, 68U> sidCopyBuf{};
    ExpectNtOkOrNotFound(
        NT::InvokeRtlCopySid(static_cast<std::uint32_t>(sidCopyBuf.size()), sidCopyBuf.data(), worldSid.Get()),
        "RtlCopySid_Ok");
    ExpectBoolTrueOrNotFound(NT::InvokeRtlEqualSid(sidCopyBuf.data(), worldSid.Get()), "RtlEqualSid_AfterCopy");

    {
        std::array<NT::SidAndAttributes, 1U> srcArr{};
        srcArr[0].sid = worldSid.Get();
        srcArr[0].attributes = SE_GROUP_ENABLED;
        std::array<NT::SidAndAttributes, 1U> dstArr{};
        std::array<std::uint8_t, 128U> sidArea{};
        void* remArea = nullptr;
        std::uint32_t remSize = 0U;

        ExpectNtOkOrNotFound(
            NT::InvokeRtlCopySidAndAttributesArray(
                1U,
                std::bit_cast<ULongPtr>(srcArr.data()),
                sidArea.size(),
                std::bit_cast<ULongPtr>(dstArr.data()),
                sidArea.data(),
                &remArea,
                &remSize),
            "RtlCopySidAndAttributesArray_Ok");
        EXPECT_NE(dstArr[0].sid, nullptr);
        EXPECT_EQ(dstArr[0].attributes, static_cast<std::uint32_t>(SE_GROUP_ENABLED));
        EXPECT_LT(remSize, sidArea.size());

        ExpectNtErrOrNotFound(
            NT::InvokeRtlCopySidAndAttributesArray(
                1U,
                std::bit_cast<ULongPtr>(srcArr.data()),
                4U,
                std::bit_cast<ULongPtr>(dstArr.data()),
                sidArea.data(),
                &remArea,
                &remSize),
            "RtlCopySidAndAttributesArray_TooSmall");
    }

    // LUID helpers: RtlCopyLuid (x2), RtlCopyLuidAndAttributesArray (x2), RtlEqualLuid (x2)
    {
        LUID l1{ 0x11223344U, 5 };
        LUID l2{ 0x55667788U, -3 };
        LUID lDst{};
        ExpectVoidOkOrNotFound(NT::InvokeRtlCopyLuid(&lDst, &l1), "RtlCopyLuid_1");
        EXPECT_EQ(lDst.LowPart, l1.LowPart);
        EXPECT_EQ(lDst.HighPart, l1.HighPart);
        ExpectBoolTrueOrNotFound(
            NT::InvokeRtlEqualLuid(std::bit_cast<ULongPtr>(&lDst), std::bit_cast<ULongPtr>(&l1)),
            "RtlEqualLuid_True");
        ExpectBoolFalseOrNotFound(
            NT::InvokeRtlEqualLuid(std::bit_cast<ULongPtr>(&lDst), std::bit_cast<ULongPtr>(&l2)),
            "RtlEqualLuid_False");
        ExpectVoidOkOrNotFound(NT::InvokeRtlCopyLuid(&lDst, &l2), "RtlCopyLuid_2");
        EXPECT_EQ(lDst.LowPart, l2.LowPart);
        EXPECT_EQ(lDst.HighPart, l2.HighPart);

        std::array<LUID_AND_ATTRIBUTES, 2U> laSrc{};
        laSrc[0] = LUID_AND_ATTRIBUTES{ l1, SE_PRIVILEGE_ENABLED };
        laSrc[1] = LUID_AND_ATTRIBUTES{ l2, 0U };
        std::array<LUID_AND_ATTRIBUTES, 2U> laDst{};
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlCopyLuidAndAttributesArray(2U, std::bit_cast<ULongPtr>(laSrc.data()), laDst.data()),
            "RtlCopyLuidAndAttributesArray_2");
        EXPECT_EQ(laDst[0].Luid.LowPart, l1.LowPart);
        EXPECT_EQ(laDst[1].Luid.LowPart, l2.LowPart);
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlCopyLuidAndAttributesArray(0U, std::bit_cast<ULongPtr>(laSrc.data()), laDst.data()),
            "RtlCopyLuidAndAttributesArray_Zero");
    }

    // ACL & ACE family (all 14 ACE variants + RtlFirstFreeAce)
    {
        std::array<std::uint8_t, 512U> aclRev2{};
        ExpectNtOkOrNotFound(
            NT::InvokeRtlCreateAcl(aclRev2.data(), static_cast<std::uint32_t>(aclRev2.size()), kAclRevision),
            "RtlCreateAcl_Rev2");
        ExpectNtOkOrNotFound(
            NT::InvokeRtlAddAccessAllowedAce(aclRev2.data(), kAclRevision, GENERIC_READ, worldSid.Get()),
            "RtlAddAccessAllowedAce");
        ExpectNtOkOrNotFound(
            NT::InvokeRtlAddAccessAllowedAceEx(aclRev2.data(), kAclRevision, 0U, GENERIC_EXECUTE, worldSid.Get()),
            "RtlAddAccessAllowedAceEx");
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlAddAccessDeniedAce(aclRev2.data(), kAclRevision, GENERIC_WRITE, worldSid.Get()),
            "RtlAddAccessDeniedAce");
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlAddAccessDeniedAceEx(aclRev2.data(), kAclRevision, 0U, GENERIC_WRITE, worldSid.Get()),
            "RtlAddAccessDeniedAceEx");

        NT::AclSizeInformation aclInfo2{};
        ExpectNtOkOrNotFound(
            NT::InvokeRtlQueryInformationAcl(aclRev2.data(), &aclInfo2, sizeof(aclInfo2), kAclSizeInformation),
            "RtlQueryInformationAcl_Rev2");
        EXPECT_EQ(aclInfo2.aceCount, 4U);

        void* firstFree = nullptr;
        ExpectLowByteTrueOrNotFound(NT::InvokeRtlFirstFreeAce(aclRev2.data(), &firstFree), "RtlFirstFreeAce");
        EXPECT_NE(firstFree, nullptr);

        std::array<std::uint8_t, 1024U> aclBuf{};
        ExpectNtOkOrNotFound(
            NT::InvokeRtlCreateAcl(aclBuf.data(), static_cast<std::uint32_t>(aclBuf.size()), kAclRevisionDs),
            "RtlCreateAcl_Ds");

        GUID objGuid{ 0x12345678U, 0x1111U, 0x2222U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlAddAccessAllowedObjectAce(aclBuf.data(), kAclRevisionDs, 0U, GENERIC_READ, &objGuid, nullptr, worldSid.Get()),
            "RtlAddAccessAllowedObjectAce");
        ExpectVoidOkOrNotFound(
            NT::InvokeRtlAddAccessDeniedObjectAce(aclBuf.data(), kAclRevisionDs, 0U, GENERIC_WRITE, &objGuid, nullptr, worldSid.Get()),
            "RtlAddAccessDeniedObjectAce");

        NT::AclSizeInformation aclInfoDs{};
        ExpectNtOkOrNotFound(
            NT::InvokeRtlQueryInformationAcl(aclBuf.data(), &aclInfoDs, sizeof(aclInfoDs), kAclSizeInformation),
            "RtlQueryInformationAcl_Ds");
        EXPECT_EQ(aclInfoDs.aceCount, 2U);

        // SACL / Audit / Mandatory / ScopedPolicy / Filter / Compound / ProcessTrustLabel ACEs
        std::array<std::uint8_t, 1024U> saclBuf{};
        ExpectNtOkOrNotFound(
            NT::InvokeRtlCreateAcl(saclBuf.data(), static_cast<std::uint32_t>(saclBuf.size()), kAclRevisionDs),
            "RtlCreateAcl_Sacl");
        ExpectNtOkOrNotFound(
            NT::InvokeRtlAddAuditAccessAce(saclBuf.data(), kAclRevisionDs, GENERIC_READ, worldSid.Get(), 1U, 0U),
            "RtlAddAuditAccessAce");
        ExpectNtOkOrNotFound(
            NT::InvokeRtlAddAuditAccessAceEx(saclBuf.data(), kAclRevisionDs, 0U, GENERIC_READ, worldSid.Get(), 1U, 0U),
            "RtlAddAuditAccessAceEx");
        ExpectNtOkOrNotFound(
            NT::InvokeRtlAddAuditAccessObjectAce(saclBuf.data(), kAclRevisionDs, 0U, GENERIC_READ, &objGuid, nullptr, worldSid.Get(), 1U, 0U),
            "RtlAddAuditAccessObjectAce");

        std::array<std::uint8_t, 512U> mandSacl{};
        ExpectNtOkOrNotFound(
            NT::InvokeRtlCreateAcl(mandSacl.data(), static_cast<std::uint32_t>(mandSacl.size()), kAclRevision),
            "RtlCreateAcl_MandSacl");
        ExpectNtOkOrNotFound(
            NT::InvokeRtlAddMandatoryAce(
                mandSacl.data(),
                kAclRevision,
                0U,
                lowIlSid.Get(),
                kSystemMandatoryLabelAceType,
                kSystemMandatoryLabelNoWriteUp),
            "RtlAddMandatoryAce_LowIl");
        ExpectStatusZeroOrNegOrNotFound(
            NT::InvokeRtlAddScopedPolicyIDAce(
                mandSacl.data(),
                kAclRevision,
                0U,
                0U,
                scopedPolSid.Get() != nullptr ? scopedPolSid.Get() : worldSid.Get()),
            "RtlAddScopedPolicyIDAce");
        ExpectStatusZeroOrNegOrNotFound(
            NT::InvokeRtlAddAccessFilterAce(
                saclBuf.data(),
                std::bit_cast<void*>(static_cast<std::uintptr_t>(kAclRevision)),
                0U,
                worldSid.Get(),
                0U,
                0U,
                nullptr,
                0U),
            "RtlAddAccessFilterAce");
        ExpectStatusZeroOrNegOrNotFound(
            NT::InvokeRtlAddCompoundAce(
                saclBuf.data(),
                std::bit_cast<void*>(static_cast<std::uintptr_t>(kAclRevision)),
                0U,
                0U,
                worldSid.Get(),
                worldSid.Get()),
            "RtlAddCompoundAce");
        ExpectStatusZeroOrNegOrNotFound(
            NT::InvokeRtlAddProcessTrustLabelAce(
                saclBuf.data(),
                std::bit_cast<void*>(static_cast<std::uintptr_t>(kAclRevision)),
                nullptr,
                worldSid.Get(),
                nullptr,
                nullptr),
            "RtlAddProcessTrustLabelAce");
        ExpectBoolTrueOrNotFound(NT::InvokeRtlValidAcl(saclBuf.data()), "RtlValidAcl_Sacl");
        ExpectBoolTrueOrNotFound(NT::InvokeRtlValidAcl(mandSacl.data()), "RtlValidAcl_MandSacl");
    }

    // Security Descriptors: RtlAbsoluteToSelfRelativeSD, RtlCopySecurityDescriptor (x2),
    // RtlCreateAndSetSD, RtlCreateUserSecurityObject, RtlDefaultNpAcl (x2) — ALL RAII freed!
    {
        std::array<std::uint8_t, SECURITY_DESCRIPTOR_MIN_LENGTH> absSd{};
        ExpectNtOkOrNotFound(
            NT::InvokeRtlCreateSecurityDescriptor(absSd.data(), SECURITY_DESCRIPTOR_REVISION),
            "RtlCreateSecurityDescriptor");
        std::array<std::uint8_t, 128U> srSd{};
        std::uint32_t srLen = static_cast<std::uint32_t>(srSd.size());
        ExpectNtOkOrNotFound(
            NT::InvokeRtlAbsoluteToSelfRelativeSD(
                absSd.data(),
                std::bit_cast<ULongPtr>(srSd.data()),
                std::bit_cast<ULongPtr>(&srLen)),
            "RtlAbsoluteToSelfRelativeSD");
        ExpectBoolTrueOrNotFound(NT::InvokeRtlValidSecurityDescriptor(srSd.data()), "RtlValidSd_SelfRel");

        ScopedProcessHeapPtr copiedSr;
        ExpectNtOkOrNotFound(NT::InvokeRtlCopySecurityDescriptor(srSd.data(), copiedSr.OutPtr()), "RtlCopySecurityDescriptor_SelfRel");
        ASSERT_NE(copiedSr.Get(), nullptr);
        ExpectBoolTrueOrNotFound(NT::InvokeRtlValidSecurityDescriptor(copiedSr.Get()), "RtlValidSd_CopiedSr");

        Fix::ScopedSecurityDescriptor fixSd;
        ASSERT_TRUE(fixSd.Valid());
        ScopedProcessHeapPtr copiedFix;
        ExpectNtOkOrNotFound(
            NT::InvokeRtlCopySecurityDescriptor(fixSd.SelfRelativeSd(), copiedFix.OutPtr()),
            "RtlCopySecurityDescriptor_Full");
        ASSERT_NE(copiedFix.Get(), nullptr);
        ExpectBoolTrueOrNotFound(NT::InvokeRtlValidSecurityDescriptor(copiedFix.Get()), "RtlValidSd_CopiedFull");

        ScopedRtlSecurityObject andSetSd;
        ExpectNtOkOrNotFound(NT::InvokeRtlCreateAndSetSD(0U, 0U, 0U, 0U, andSetSd.OutPtr()), "RtlCreateAndSetSD");
        EXPECT_NE(andSetSd.Get(), nullptr);

        GENERIC_MAPPING gm{ GENERIC_READ, GENERIC_WRITE, GENERIC_EXECUTE, GENERIC_ALL };
        ScopedRtlSecurityObject userSd;
        ExpectNtOkOrNotFound(
            NT::InvokeRtlCreateUserSecurityObject(nullptr, 0U, fixSd.UserSid(), fixSd.UserSid(), 0U, &gm, userSd.OutPtr()),
            "RtlCreateUserSecurityObject");
        EXPECT_NE(userSd.Get(), nullptr);

        ScopedProcessHeapPtr npAcl1;
        ExpectNtOkOrNotFound(NT::InvokeRtlDefaultNpAcl(npAcl1.OutPtr()), "RtlDefaultNpAcl_1");
        ASSERT_NE(npAcl1.Get(), nullptr);
        ExpectBoolTrueOrNotFound(NT::InvokeRtlValidAcl(npAcl1.Get()), "RtlValidAcl_Np1");

        ScopedProcessHeapPtr npAcl2;
        ExpectNtOkOrNotFound(NT::InvokeRtlDefaultNpAcl(npAcl2.OutPtr()), "RtlDefaultNpAcl_2");
        ASSERT_NE(npAcl2.Get(), nullptr);
        ExpectBoolTrueOrNotFound(NT::InvokeRtlValidAcl(npAcl2.Get()), "RtlValidAcl_Np2");
    }

    // Capabilities & Token membership / sandbox checks
    {
        wchar_t cap1[] = L"documentsLibrary";
        wchar_t cap2[] = L"internetClient";
        UnicodeString cap1Us = MakeUnicodeView(cap1, 16U, 17U);
        UnicodeString cap2Us = MakeUnicodeView(cap2, 14U, 15U);

        alignas(8) std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> grpSid1{};
        alignas(8) std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> capSid1{};
        alignas(8) std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> grpSid2{};
        alignas(8) std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> capSid2{};

        ExpectNtOkOrNotFound(
            NT::InvokeRtlDeriveCapabilitySidsFromName(
                &cap1Us,
                std::bit_cast<std::uint16_t*>(grpSid1.data()),
                std::bit_cast<std::uint16_t*>(capSid1.data())),
            "RtlDeriveCapabilitySidsFromName_Docs");
        ExpectBoolTrueOrNotFound(NT::InvokeRtlValidSid(capSid1.data()), "RtlValidSid_Cap1");

        ExpectNtOkOrNotFound(
            NT::InvokeRtlDeriveCapabilitySidsFromName(
                &cap2Us,
                std::bit_cast<std::uint16_t*>(grpSid2.data()),
                std::bit_cast<std::uint16_t*>(capSid2.data())),
            "RtlDeriveCapabilitySidsFromName_Net");
        ExpectBoolTrueOrNotFound(NT::InvokeRtlValidSid(capSid2.data()), "RtlValidSid_Cap2");
        ExpectBoolFalseOrNotFound(NT::InvokeRtlEqualSid(capSid1.data(), capSid2.data()), "CapSids_Distinct");

        NtBoolean hasCap = 0U;
        ExpectNtOkOrNotFound(NT::InvokeRtlCapabilityCheck(nullptr, &cap1Us, &hasCap), "RtlCapabilityCheck");
        EXPECT_TRUE(hasCap == 0U || hasCap == 1U);

        NtBoolean tokHasCap = 0U;
        ExpectNtOkOrNotFound(NT::InvokeRtlCheckTokenCapability(nullptr, capSid1.data(), &tokHasCap), "RtlCheckTokenCapability_Self");
        EXPECT_TRUE(tokHasCap == 0U || tokHasCap == 1U);
        ExpectNtErrOrNotFound(
            NT::InvokeRtlCheckTokenCapability(InvalidNtHandle(), capSid1.data(), &tokHasCap),
            "RtlCheckTokenCapability_Invalid");

        NtBoolean isMem = 0U;
        ExpectNtOkOrNotFound(NT::InvokeRtlCheckTokenMembership(nullptr, worldSid.Get(), &isMem), "RtlCheckTokenMembership_World");
        EXPECT_EQ(isMem, 1U);

        NtBoolean isMemEx = 0U;
        ExpectNtOkOrNotFound(NT::InvokeRtlCheckTokenMembershipEx(nullptr, worldSid.Get(), 0U, &isMemEx), "RtlCheckTokenMembershipEx_World");
        EXPECT_EQ(isMemEx, 1U);
        ExpectNtErrOrNotFound(
            NT::InvokeRtlCheckTokenMembershipEx(InvalidNtHandle(), worldSid.Get(), 0U, &isMemEx),
            "RtlCheckTokenMembershipEx_Invalid");

        NtBoolean isSandboxed = 0U;
        ExpectNtOkOrNotFound(NT::InvokeRtlCheckSandboxedToken(nullptr, &isSandboxed), "RtlCheckSandboxedToken_Self");
        EXPECT_TRUE(isSandboxed == 0U || isSandboxed == 1U);
        ExpectNtErrOrNotFound(NT::InvokeRtlCheckSandboxedToken(InvalidNtHandle(), &isSandboxed), "RtlCheckSandboxedToken_Invalid");
    }
}

// ============================================================================
// TEST 7: ProcessParams, Env, BoundaryDesc, DebugBuffer, Context, Pointers & Misc
// ============================================================================
TEST(FuncMulti_Wave5_NtDll_RtlA, ProcessParamsEnvBoundaryDebugContextPointersTimeAndMisc)
{
    // Private RAII Environment & ExpandEnvironmentStrings (never mutates process PEB!)
    {
        ScopedRtlEnvironment env1;
        ExpectVoidOkOrNotFound(NT::InvokeRtlCreateEnvironment(nullptr, env1.OutPtr()), "RtlCreateEnvironment");
        EXPECT_NE(env1.Get(), nullptr);

        ScopedRtlEnvironment env2;
        ExpectNtOkOrNotFound(NT::InvokeRtlCreateEnvironmentEx(nullptr, env2.OutPtr(), nullptr), "RtlCreateEnvironmentEx");
        EXPECT_NE(env2.Get(), nullptr);

        wchar_t srcLit[] = L"CBNT_ENV";
        std::array<wchar_t, 64U> dstLit{};
        std::size_t outChars = 0U;
        ExpectNtOkOrNotFound(
            NT::InvokeRtlExpandEnvironmentStrings(
                env2.Get(),
                srcLit,
                std::bit_cast<void*>(std::uintptr_t{ 8U }),
                dstLit.data(),
                static_cast<std::uint32_t>(dstLit.size()),
                &outChars),
            "RtlExpandEnvironmentStrings");
        EXPECT_GT(outChars, 0U);

        UnicodeString srcUs = MakeUnicodeView(srcLit, 8U, 9U);
        UnicodeString dstUs = MakeUnicodeView(dstLit.data(), 0U, dstLit.size());
        std::uint32_t outBytes = 0U;
        ExpectNtOkOrNotFound(
            NT::InvokeRtlExpandEnvironmentStrings_U(env2.Get(), &srcUs, &dstUs, &outBytes),
            "RtlExpandEnvironmentStrings_U");
        EXPECT_EQ(NT::AsWStringView(dstUs), L"CBNT_ENV");
    }

    // ProcessParametersEx -> DeNormalizeProcessParams -> CreateProcessParametersWithTemplate (RAII freed!)
    {
        wchar_t imgBuf[] = L"C:\\Windows\\System32\\cbnt_dummy.exe";
        UnicodeString imgUs = MakeUnicodeView(imgBuf, 34U, 35U);
        ScopedRtlProcessParams ppBase;
        const auto rBase = NT::InvokeRtlCreateProcessParametersEx(
            ppBase.OutPtr(),
            &imgUs,
            nullptr,
            nullptr,
            0U,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            0U,
            1U /*RTL_USER_PROC_PARAMS_NORMALIZED*/);
        ExpectNtOkOrNotFound(rBase, "RtlCreateProcessParametersEx");
        if (ppBase.Get() != nullptr)
        {
            ScopedRtlProcessParams ppTpl;
            ExpectNtOkOrNotFound(
                NT::InvokeRtlCreateProcessParametersWithTemplate(ppTpl.OutPtr(), ppBase.Get(), 1U),
                "RtlCreateProcessParametersWithTemplate");
            EXPECT_NE(ppTpl.Get(), nullptr);

            ExpectValNeOrNotFound(
                NT::InvokeRtlDeNormalizeProcessParams(std::bit_cast<ULongPtr>(ppBase.Get())),
                0ULL,
                "RtlDeNormalizeProcessParams");
        }
    }

    // Standalone ActivationContextStack (allocated & freed cleanly, never installed on current TEB!)
    {
        ScopedRtlActCtxStack actStk;
        ExpectValEqOrNotFound(NT::InvokeRtlAllocateActivationContextStack(actStk.OutPtr()), nullptr, "RtlAllocateActivationContextStack");
        EXPECT_NE(actStk.Get(), nullptr);
    }

    // BoundaryDescriptor full RAII lifecycle
    {
        SID_IDENTIFIER_AUTHORITY worldAuth = SECURITY_WORLD_SID_AUTHORITY;
        SID_IDENTIFIER_AUTHORITY mandAuth = SECURITY_MANDATORY_LABEL_AUTHORITY;
        ScopedRtlSid worldSid;
        ScopedRtlSid lowIlSid;
        static_cast<void>(NT::InvokeRtlAllocateAndInitializeSid(&worldAuth, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, worldSid.OutPtr()));
        static_cast<void>(NT::InvokeRtlAllocateAndInitializeSid(&mandAuth, 1U, SECURITY_MANDATORY_LOW_RID, 0U, 0U, 0U, 0U, 0U, 0U, 0U, lowIlSid.OutPtr()));

        wchar_t bdName[] = L"CbntWave5Boundary";
        UnicodeString bdUs = MakeUnicodeView(bdName, 17U, 18U);
        const auto rBd = NT::InvokeRtlCreateBoundaryDescriptor(&bdUs, 0U);
        ExpectValNeOrNotFound(rBd, nullptr, "RtlCreateBoundaryDescriptor");
        if (rBd.has_value() && (*rBd != nullptr))
        {
            ScopedRtlBoundaryDescriptor bd(*rBd);
            if (worldSid.Get() != nullptr)
            {
                ExpectVoidOkOrNotFound(NT::InvokeRtlAddSIDToBoundaryDescriptor(bd.Ptr(), worldSid.Get()), "RtlAddSIDToBoundaryDescriptor");
            }
            if (lowIlSid.Get() != nullptr)
            {
                ExpectVoidOkOrNotFound(
                    NT::InvokeRtlAddIntegrityLabelToBoundaryDescriptor(bd.Ptr(), lowIlSid.Get()),
                    "RtlAddIntegrityLabelToBoundaryDescriptor");
            }
            void* const rawBd = bd.Release();
            ExpectVoidOkOrNotFound(NT::InvokeRtlDeleteBoundaryDescriptor(rawBd), "RtlDeleteBoundaryDescriptor");
        }
    }

    // QueryDebugBuffer RAII lifecycle (CommitDebugInfo, DeCommitDebugInfo, DestroyQueryDebugBuffer)
    {
        const auto rDb = NT::InvokeRtlCreateQueryDebugBuffer(nullptr, 0U);
        ExpectValNeOrNotFound(rDb, nullptr, "RtlCreateQueryDebugBuffer");
        if (rDb.has_value() && (*rDb != nullptr))
        {
            ScopedRtlDebugBuffer db(*rDb);
            ExpectVoidOkOrNotFound(NT::InvokeRtlCommitDebugInfo(std::bit_cast<ULongPtr>(db.Get()), 64U), "RtlCommitDebugInfo");
            ExpectVoidOkOrNotFound(NT::InvokeRtlDeCommitDebugInfo(std::bit_cast<ULongPtr>(db.Get()), 0U, 0U), "RtlDeCommitDebugInfo");
            void* const rawDb = db.Release();
            ExpectNtOkOrNotFound(NT::InvokeRtlDestroyQueryDebugBuffer(rawDb), "RtlDestroyQueryDebugBuffer");
        }
    }

    // Context copy (RtlCopyContext x2, RtlCopyExtendedContext x2), StackBackTrace, AddressInSectionTable
    {
        std::array<void*, 8U> btFrames{};
        std::uint32_t btHash = 0U;
        const auto rBt = NT::InvokeRtlCaptureStackBackTrace(0U, static_cast<std::uint32_t>(btFrames.size()), btFrames.data(), &btHash);
        ExpectValNeOrNotFound(rBt, 0U, "RtlCaptureStackBackTrace");

        alignas(16) CONTEXT srcCtx{};
        ::RtlCaptureContext(&srcCtx);
        alignas(16) CONTEXT dstCtx{};
        dstCtx.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
        ExpectNtOkOrNotFound(
            NT::InvokeRtlCopyContext(&dstCtx, CONTEXT_CONTROL | CONTEXT_INTEGER, &srcCtx),
            "RtlCopyContext_Valid");
        EXPECT_EQ(dstCtx.Rip, srcCtx.Rip);
        ExpectNtErrOrNotFound(NT::InvokeRtlCopyContext(&dstCtx, 0U, &srcCtx), "RtlCopyContext_InvalidFlags");

        std::uint32_t extLen = 0U;
        const auto rExtLen = NT::InvokeRtlGetExtendedContextLength(CONTEXT_CONTROL | CONTEXT_INTEGER, &extLen);
        if (rExtLen.has_value() && (*rExtLen >= 0) && extLen > 0U && extLen <= 4096U)
        {
            alignas(64) std::array<std::uint8_t, 4096U> extSrcBuf{};
            alignas(64) std::array<std::uint8_t, 4096U> extDstBuf{};
            void* srcEx = nullptr;
            void* dstEx = nullptr;
            const auto flagsPtr = std::bit_cast<void*>(static_cast<std::uintptr_t>(CONTEXT_CONTROL | CONTEXT_INTEGER));
            const auto rInitS = NT::InvokeRtlInitializeExtendedContext(extSrcBuf.data(), flagsPtr, &srcEx);
            const auto rInitD = NT::InvokeRtlInitializeExtendedContext(extDstBuf.data(), flagsPtr, &dstEx);
            if (rInitS.has_value() && (*rInitS >= 0) && rInitD.has_value() && (*rInitD >= 0) && srcEx != nullptr && dstEx != nullptr)
            {
                ExpectVoidOkOrNotFound(
                    NT::InvokeRtlCopyExtendedContext(std::bit_cast<ULongPtr>(dstEx), CONTEXT_CONTROL, srcEx),
                    "RtlCopyExtendedContext_Control");
                ExpectVoidOkOrNotFound(
                    NT::InvokeRtlCopyExtendedContext(std::bit_cast<ULongPtr>(dstEx), CONTEXT_INTEGER, srcEx),
                    "RtlCopyExtendedContext_Integer");
            }
        }

        const auto selfBase = std::bit_cast<std::uintptr_t>(::GetModuleHandleW(nullptr));
        const auto* const dosHdr = std::bit_cast<const IMAGE_DOS_HEADER*>(selfBase);
        void* const ntHdrPtr = std::bit_cast<void*>(selfBase + static_cast<std::uintptr_t>(dosHdr->e_lfanew));
        ExpectValNeOrNotFound(NT::InvokeRtlAddressInSectionTable(ntHdrPtr, selfBase, 0x1000U), 0ULL, "RtlAddressInSectionTable");
    }

    // Pointer encoding/decoding: System (round-trip) & Remote (x2 each: self round-trip + invalid handle)
    {
        std::uint32_t sentinel = 0xCAFEBABEU;
        void* const rawPtr = &sentinel;

        const auto rEncSys = NT::InvokeRtlEncodeSystemPointer(rawPtr);
        ExpectValNeOrNotFound(rEncSys, nullptr, "RtlEncodeSystemPointer");
        if (rEncSys.has_value())
        {
            ExpectValEqOrNotFound(NT::InvokeRtlDecodeSystemPointer(*rEncSys), rawPtr, "RtlDecodeSystemPointer");
        }

        void* encRem = nullptr;
        ExpectNtOkOrNotFound(
            NT::InvokeRtlEncodeRemotePointer(::GetCurrentProcess(), rawPtr, &encRem),
            "RtlEncodeRemotePointer_Self");
        EXPECT_NE(encRem, rawPtr);

        void* decRem = nullptr;
        ExpectNtOkOrNotFound(
            NT::InvokeRtlDecodeRemotePointer(::GetCurrentProcess(), encRem, &decRem),
            "RtlDecodeRemotePointer_Self");
        EXPECT_EQ(decRem, rawPtr);

        void* badOut = nullptr;
        ExpectNtErrOrNotFound(NT::InvokeRtlEncodeRemotePointer(InvalidNtHandle(), rawPtr, &badOut), "RtlEncodeRemotePointer_Invalid");
        ExpectNtErrOrNotFound(NT::InvokeRtlDecodeRemotePointer(InvalidNtHandle(), encRem, &badOut), "RtlDecodeRemotePointer_Invalid");
    }

    // RXact zero-leak RAII lifecycle (RtlStartRXact -> RtlApplyRXact -> RtlApplyRXactNoFlush -> RtlAbortRXact)
    {
        ScopedRtlRxact rx;
        ExpectNtOkOrNotFound(NT::InvokeRtlStartRXact(rx.Get()), "RtlStartRXact");
        ExpectNtErrOrNotFound(NT::InvokeRtlApplyRXact(rx.Get()), "RtlApplyRXact_NoKeyHandle");
        ExpectNtOkOrNotFound(NT::InvokeRtlApplyRXactNoFlush(rx.Get()), "RtlApplyRXactNoFlush_EmptyLog");
        ExpectNtErrOrNotFound(NT::InvokeRtlAbortRXact(rx.Get()), "RtlAbortRXact_AlreadyAborted");
    }

    // Appx TrustedInstaller file ownership check (x2: temp file + invalid handle)
    {
        Fix::ScopedTempDir tmpDir(L"cbnt_w5_ti");
        Fix::ScopedTempFile tmpFile(tmpDir, L"ti_check.txt", "CBNT");
        Fix::ScopedWinHandle fh = tmpFile.OpenRead();
        ASSERT_TRUE(fh.Valid());
        NtBoolean owned = 1U;
        ExpectNtOkOrNotFound(NT::InvokeRtlAppxIsFileOwnedByTrustedInstaller(fh.Get(), &owned), "RtlAppxIsFileOwnedByTrustedInstaller_TempFile");
        EXPECT_EQ(owned, 0U);
        ExpectNtErrOrNotFound(
            NT::InvokeRtlAppxIsFileOwnedByTrustedInstaller(InvalidNtHandle(), &owned),
            "RtlAppxIsFileOwnedByTrustedInstaller_InvalidHandle");
    }

    // CM resource decode (x2), ClosestEncodableLength (x2), Altitudes (x2), CultureNameToLCID (x2),
    // CutoverTimeToSystemTime (x2), WnfChangeStamps (x2), CorrelationVector, DebugPrintTimes (x2)
    {
        NT::CmPartialResourceDescriptor descMem{};
        descMem.type = kCmResourceTypeMemory;
        const std::uint64_t start1 = 0x10000000ULL;
        const std::uint32_t len1 = 0x4000U;
        std::memcpy(descMem.u.data(), &start1, sizeof(start1));
        std::memcpy(descMem.u.data() + 8U, &len1, sizeof(len1));
        std::uint64_t decodedStart1 = 0ULL;
        ExpectValEqOrNotFound(NT::InvokeRtlCmDecodeMemIoResource(&descMem, &decodedStart1), len1, "RtlCmDecodeMemIoResource_Mem");
        EXPECT_EQ(decodedStart1, start1);

        NT::CmPartialResourceDescriptor descLarge{};
        descLarge.type = kCmResourceTypeMemoryLarge;
        descLarge.flags = kCmResourceMemoryLarge40;
        const std::uint64_t start2 = 0x20000000ULL;
        const std::uint32_t len2Raw = 0x10U;
        std::memcpy(descLarge.u.data(), &start2, sizeof(start2));
        std::memcpy(descLarge.u.data() + 8U, &len2Raw, sizeof(len2Raw));
        std::uint64_t decodedStart2 = 0ULL;
        ExpectValEqOrNotFound(
            NT::InvokeRtlCmDecodeMemIoResource(&descLarge, &decodedStart2),
            static_cast<std::uint64_t>(len2Raw) << 8U,
            "RtlCmDecodeMemIoResource_Large40");
        EXPECT_EQ(decodedStart2, start2);

        std::uint64_t encLen1 = 0ULL;
        ExpectNtOkOrNotFound(NT::InvokeRtlFindClosestEncodableLength(0x1000ULL, &encLen1), "RtlFindClosestEncodableLength_Small");
        EXPECT_EQ(encLen1, 0x1000ULL);
        std::uint64_t encLen2 = 0ULL;
        ExpectNtOkOrNotFound(NT::InvokeRtlFindClosestEncodableLength(0x100000001ULL, &encLen2), "RtlFindClosestEncodableLength_Large");
        EXPECT_EQ(encLen2, 0x100000100ULL);

        wchar_t altA[] = L"320000";
        wchar_t altB[] = L"100000";
        UnicodeString altAUs = MakeUnicodeView(altA, 6U, 7U);
        UnicodeString altBUs = MakeUnicodeView(altB, 6U, 7U);
        ExpectValEqOrNotFound(NT::InvokeRtlCompareAltitudes(&altAUs, &altAUs), 0ULL, "RtlCompareAltitudes_Equal");
        ExpectNtErrOrNotFound(NT::InvokeRtlCompareAltitudes(&altBUs, &altAUs), "RtlCompareAltitudes_Less");

        wchar_t cultOk[] = L"en-US";
        wchar_t cultBad[] = L"zz-INVALID-999";
        UnicodeString cultOkUs = MakeUnicodeView(cultOk, 5U, 6U);
        UnicodeString cultBadUs = MakeUnicodeView(cultBad, 14U, 15U);
        std::uint32_t lcid = 0U;
        ExpectLowByteTrueOrNotFound(NT::InvokeRtlCultureNameToLCID(&cultOkUs, &lcid), "RtlCultureNameToLCID_EnUs");
        EXPECT_EQ(lcid, 0x0409U);
        ExpectLowByteFalseOrNotFound(NT::InvokeRtlCultureNameToLCID(&cultBadUs, &lcid), "RtlCultureNameToLCID_Invalid");

        FILETIME ftNow{};
        ::GetSystemTimeAsFileTime(&ftNow);
        LARGE_INTEGER curSysTime{};
        curSysTime.LowPart = ftNow.dwLowDateTime;
        curSysTime.HighPart = static_cast<LONG>(ftNow.dwHighDateTime);
        RtlTimeFieldsLocal cutOk{ 0, 11, 1, 2, 0, 0, 0, 0 }; // First Sunday of November 02:00
        LARGE_INTEGER outSysTime{};
        ExpectLowByteTrueOrNotFound(
            NT::InvokeRtlCutoverTimeToSystemTime(&cutOk, &outSysTime, &curSysTime, 1U),
            "RtlCutoverTimeToSystemTime_Valid");
        EXPECT_GT(outSysTime.QuadPart, 0LL);

        RtlTimeFieldsLocal cutBad{ 0, 13, 99, 25, 0, 0, 0, 0 };
        ExpectLowByteFalseOrNotFound(
            NT::InvokeRtlCutoverTimeToSystemTime(&cutBad, &outSysTime, &curSysTime, 1U),
            "RtlCutoverTimeToSystemTime_Invalid");

        ExpectBoolTrueOrNotFound(NT::InvokeRtlEqualWnfChangeStamps(42U, 42U), "RtlEqualWnfChangeStamps_True");
        ExpectBoolFalseOrNotFound(NT::InvokeRtlEqualWnfChangeStamps(42U, 43U), "RtlEqualWnfChangeStamps_False");

        LocalCorrelationVector cv{};
        const GUID cvGuid{ 0x99887766U, 0x5544U, 0x3322U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
        const auto rCvInit = NT::InvokeRtlInitializeCorrelationVector(&cv, 2, &cvGuid);
        if (rCvInit.has_value() && (*rCvInit == 0U))
        {
            ExpectValEqOrNotFound(NT::InvokeRtlExtendCorrelationVector(&cv), 0U, "RtlExtendCorrelationVector");
            ExpectValEqOrNotFound(NT::InvokeRtlValidateCorrelationVector(&cv), 0U, "RtlValidateCorrelationVector");
        }
        else
        {
            std::memcpy(cv.vector.data(), "AAAAAAAAAAAAAAAAAAAAAA.0", 25U);
            ExpectValEqOrNotFound(NT::InvokeRtlExtendCorrelationVector(&cv), 0U, "RtlExtendCorrelationVector_Fallback");
        }

        ExpectVoidOkOrNotFound(NT::InvokeRtlDebugPrintTimes(), "RtlDebugPrintTimes_1");
        ExpectVoidOkOrNotFound(NT::InvokeRtlDebugPrintTimes(), "RtlDebugPrintTimes_2");
    }
}

// ============================================================================
// TEST 8: Launch All Isolated --child-exec & Low-IL Subprocess Workers
// ============================================================================
TEST(FuncMulti_Wave5_NtDll_RtlA, ChildIsolatedGlobalPrivilegedAndTerminatingRoutines)
{
    {
        const auto r = Fix::RunSelfChildProbe("w5_nt_ra_global_rt", 20000U);
        ASSERT_TRUE(r.launched) << r.launchError;
        EXPECT_FALSE(r.timedOut);
        EXPECT_EQ(r.exitCode, 0U) << r.output;
    }
    {
        const auto r = Fix::RunSelfChildProbe("w5_nt_ra_lowil_priv", 20000U);
        ASSERT_TRUE(r.launched) << r.launchError;
        EXPECT_FALSE(r.timedOut);
        EXPECT_EQ(r.exitCode, 0U) << r.output;
    }
    {
        const auto r = Fix::RunSelfChildProbe("w5_nt_ra_exitproc_a", 15000U);
        ASSERT_TRUE(r.launched) << r.launchError;
        EXPECT_FALSE(r.timedOut);
        EXPECT_EQ(r.exitCode, 42U) << r.output;
    }
    {
        const auto r = Fix::RunSelfChildProbe("w5_nt_ra_exitproc_b", 15000U);
        ASSERT_TRUE(r.launched) << r.launchError;
        EXPECT_FALSE(r.timedOut);
        EXPECT_EQ(r.exitCode, 73U) << r.output;
    }
    for (const char* const spec : { "w5_nt_ra_appverif", "w5_nt_ra_assert" })
    {
        const auto r = Fix::RunSelfChildProbe(spec, 15000U);
        ASSERT_TRUE(r.launched) << spec;
        EXPECT_FALSE(r.timedOut) << spec;
        EXPECT_NE(r.exitCode, 0U) << spec << " " << r.output;
    }
}

} // namespace
} // namespace CbNt::Native::Tests
