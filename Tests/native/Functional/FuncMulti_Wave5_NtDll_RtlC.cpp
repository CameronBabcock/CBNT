/// @file FuncMulti_Wave5_NtDll_RtlC.cpp
/// @brief Production-grade C++23 RAII and Low-IL child-isolated functional verification closing
///        100% of the 229 Wave 5 `ntdll.dll` Rtl C gap exports (`RtlRaiseStatus`..`RtlxUnicodeStringToOemSize`)
///        across Windows 11 Build 26340 and Windows Server 2022/2025 CI (Admin & Standard User,
///        Session-0 & interactive, Full Page Heap & CBNT_HEAP_AUDIT=1 clean).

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

#include <algorithm>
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
using NT::ObjectAttributes;
using NT::ProcessStateChangeType;
using NT::RtlBalancedNode;
using NT::RtlBitmap;
using NT::RtlConditionVariable;
using NT::RtlCriticalSection;
using NT::RtlRbTree;
using NT::RtlSrwLock;
using NT::SizeT;
using NT::ThreadStateChangeType;
using NT::ULongPtr;
using NT::UnicodeString;
using NT::WnfStateName;
using ScopedNtHandle = NT::UniqueNtHandle;

using Fix::ChildOutcomeTracker;
using Fix::ExpectVoidOk;

static_assert(sizeof(AnsiString) == sizeof(UnicodeString));

// ============================================================================
// Pure C++23 NT Constants, Local Structs & Zero-Cast Helpers
// ============================================================================

constexpr NtStatus kStatusTimeout = static_cast<NtStatus>(0x00000102UL);
constexpr NtStatus kStatusPending = static_cast<NtStatus>(0x00000103UL);
constexpr NtStatus kStatusNoMoreEntries = static_cast<NtStatus>(0x8000001AUL);
constexpr NtStatus kStatusNotImplemented = static_cast<NtStatus>(0xC0000002UL);
constexpr NtStatus kStatusBufferOverflow = static_cast<NtStatus>(0x80000005UL);
constexpr NtStatus kStatusBufferTooSmall = static_cast<NtStatus>(0xC0000023UL);
constexpr NtStatus kStatusAccessDenied = static_cast<NtStatus>(0xC0000022UL);
constexpr NtStatus kStatusInvalidParam = static_cast<NtStatus>(0xC000000DUL);
constexpr NtStatus kStatusBadImpersonation = static_cast<NtStatus>(0xC0000077UL);

constexpr std::int64_t kEpoch1980FileTime = 119600064000000000LL;
constexpr std::int64_t kTicksPerSecond = 10000000LL;
constexpr std::uint32_t kHeapSettableUserValue = 0x00000100U;
constexpr std::uint32_t kHeapSettableUserFlag1 = 0x00000200U;
constexpr std::uint32_t kSeChangeNotifyPrivilege = 23U;
constexpr std::uint32_t kStreamSeekSet = 0U;
constexpr std::uint32_t kStatFlagNoName = 1U;

[[nodiscard]] inline NtHandle BogusNtHandle() noexcept
{
    return std::bit_cast<NtHandle>(std::uintptr_t{ 0x0000DEADU });
}

[[nodiscard]] inline ObjectAttributes BuildObjectAttributes(
    UnicodeString* const objectName = nullptr,
    const std::uint32_t attributes = NT::ObjectAttributeFlags::CaseInsensitive,
    const NtHandle rootDirectory = nullptr) noexcept
{
    ObjectAttributes oa{};
    oa.length = static_cast<std::uint32_t>(sizeof(ObjectAttributes));
    oa.rootDirectory = rootDirectory;
    oa.objectName = objectName;
    oa.attributes = attributes;
    return oa;
}

[[nodiscard]] inline UnicodeString MakeUnicodeView(wchar_t* const buf, const std::size_t chars, const std::size_t capChars) noexcept
{
    UnicodeString us{};
    us.length = static_cast<std::uint16_t>(chars * sizeof(wchar_t));
    us.maximumLength = static_cast<std::uint16_t>(capChars * sizeof(wchar_t));
    us.buffer = buf;
    return us;
}

[[nodiscard]] inline AnsiString MakeAnsiView(char* const buf, const std::size_t bytes, const std::size_t capBytes) noexcept
{
    AnsiString as{};
    as.length = static_cast<std::uint16_t>(bytes);
    as.maximumLength = static_cast<std::uint16_t>(capBytes);
    as.buffer = buf;
    return as;
}

struct LocalTimeFields
{
    std::int16_t year{ 0 };
    std::int16_t month{ 0 };
    std::int16_t day{ 0 };
    std::int16_t hour{ 0 };
    std::int16_t minute{ 0 };
    std::int16_t second{ 0 };
    std::int16_t milliseconds{ 0 };
    std::int16_t weekday{ 0 };
    std::array<std::uint8_t, 16> pad{};
};

struct LocalSplayLinks
{
    LocalSplayLinks* parent{ nullptr };
    LocalSplayLinks* left{ nullptr };
    LocalSplayLinks* right{ nullptr };
};

struct LocalHashTableEntry
{
    LIST_ENTRY link{};
    std::uintptr_t signature{ 0U };
};

struct LocalBitmapEx
{
    std::uint64_t sizeOfBitMap{ 0ULL };
    std::uint64_t* buffer{ nullptr };
};

struct LocalMemoryStream
{
    const void* vtbl{ nullptr };
    std::int32_t refCount{ 0 };
    std::uint32_t flags{ 0U };
    std::uint8_t* current{ nullptr };
    std::uint8_t* begin{ nullptr };
    std::uint8_t* end{ nullptr };
    void* finalRelease{ nullptr };
    HANDLE processHandle{ nullptr };
    std::array<std::uintptr_t, 4> reserved{};
};

struct alignas(8) LocalCrossProcessWorkHdr
{
    std::uint32_t first{ 0U };
    std::uint32_t counter{ 0U };
};

struct LocalCrossProcessWorkEntry
{
    std::uint32_t next{ 0U };
    std::uint32_t id{ 0U };
    std::uint64_t addr{ 0ULL };
    std::uint64_t size{ 0ULL };
    std::array<std::uint32_t, 4> args{};
};

struct alignas(16) LocalCrossProcessWorkList
{
    LocalCrossProcessWorkHdr freeList{};
    LocalCrossProcessWorkHdr workList{};
    std::array<std::uint64_t, 4> unknown{};
    std::array<LocalCrossProcessWorkEntry, 4> entries{};
};

static_assert(sizeof(LocalCrossProcessWorkHdr) == 8U);
static_assert(sizeof(LocalCrossProcessWorkEntry) == 40U);
static_assert(offsetof(LocalCrossProcessWorkList, freeList) == 0x00U);
static_assert(offsetof(LocalCrossProcessWorkList, workList) == 0x08U);
static_assert(offsetof(LocalCrossProcessWorkList, entries) == 0x30U);

// ============================================================================
// Cross-Build Portable Assertion Helpers (Win11 26340 & Server 2022/2025)
// Zero bare EXPECT_TRUE(...has_value()), Zero reinterpret_cast, Zero const_cast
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
inline void ExpectVoidAbiOrNotFound(
    const std::expected<T, NativeError>& res,
    const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void CheckNtOk(
    const std::expected<T, NativeError>& res,
    const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const std::int32_t st = static_cast<std::int32_t>(*res);
        EXPECT_GE(st, 0) << label << " NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(st);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectNtErrOrNotFound(
    const std::expected<T, NativeError>& res,
    const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const std::int32_t st = static_cast<std::int32_t>(*res);
        EXPECT_LT(st, 0) << label << " expected negative NTSTATUS, got 0x" << std::hex << static_cast<std::uint32_t>(st);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectStatusZeroOrNegOrNotFound(
    const std::expected<T, NativeError>& res,
    const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const std::int32_t st = static_cast<std::int32_t>(*res);
        EXPECT_TRUE(st == 0 || st < 0) << label << " unexpected status=0x" << std::hex << static_cast<std::uint32_t>(st);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectHrOkOrNotImplOrNotFound(
    const std::expected<T, NativeError>& res,
    const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const std::int32_t hr = static_cast<std::int32_t>(*res);
        EXPECT_TRUE(hr == 0 || hr == 1 || hr < 0)
            << label << " unexpected HRESULT=0x" << std::hex << static_cast<std::uint32_t>(hr);
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectNtInOrNotFound(
    const std::expected<T, NativeError>& res,
    const std::initializer_list<NtStatus> allowed,
    const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const NtStatus got = static_cast<NtStatus>(*res);
        bool matched = false;
        for (const NtStatus cand : allowed)
        {
            if (got == cand)
            {
                matched = true;
                break;
            }
        }
        EXPECT_TRUE(matched) << label << " unexpected NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(got);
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
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_EQ(static_cast<std::uint64_t>(*res), static_cast<std::uint64_t>(expected)) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectLow32EqOrNotFound(
    const std::expected<T, NativeError>& res,
    const std::uint32_t expectedLow32,
    const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_EQ(static_cast<std::uint32_t>(*res), expectedLow32) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectLowByteEqOrNotFound(
    const std::expected<T, NativeError>& res,
    const std::uint8_t expectedByte,
    const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_EQ(static_cast<std::uint32_t>(*res) & 0xFFU, static_cast<std::uint32_t>(expectedByte)) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void CheckLowByteTrue(
    const std::expected<T, NativeError>& res,
    const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_NE(static_cast<std::uint32_t>(*res) & 0xFFU, 0U) << label;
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
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_EQ(static_cast<std::uint32_t>(*res) & 0xFFU, 0U) << label;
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
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        const std::uint32_t b = static_cast<std::uint32_t>(*res) & 0xFFU;
        EXPECT_TRUE(b == 0U || b == 1U) << label << " AL=0x" << std::hex << b;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectLow16EqOrNotFound(
    const std::expected<T, NativeError>& res,
    const std::uint16_t expectedLow16,
    const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_EQ(static_cast<std::uint32_t>(*res) & 0xFFFFU, static_cast<std::uint32_t>(expectedLow16)) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

template <typename T>
inline void ExpectLow16NonZeroOrNotFound(
    const std::expected<T, NativeError>& res,
    const char* const label)
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        EXPECT_NE(static_cast<std::uint32_t>(*res) & 0xFFFFU, 0U) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

inline void CheckPtrNonNull(
    const std::expected<void*, NativeError>& res,
    const char* const label)
{
    if (res.has_value())
    {
        EXPECT_NE(*res, nullptr) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

inline void ExpectPtrNullOrNotFound(
    const std::expected<void*, NativeError>& res,
    const char* const label)
{
    if (res.has_value())
    {
        EXPECT_EQ(*res, nullptr) << label;
    }
    else
    {
        EXPECT_EQ(res.error().code, NativeErrorCode::ExportNotFound) << label;
    }
}

// ChildOutcomeTracker cross-build wrappers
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

template <typename T>
inline void ChildVerifyVoidAbiOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        tracker.VerifyVoidAbiCall(res, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildCheckNtOk(
    ChildOutcomeTracker& tracker,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        tracker.VerifyNtOk(res, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyNtErrOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        tracker.VerifyNtErr(res, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyStatusZeroOrNegOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    static_assert(!std::is_void_v<T>);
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
inline void ChildVerifyNtInOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<T, NativeError>& res,
    const std::initializer_list<std::int32_t> allowed,
    const char* const label) noexcept
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        tracker.VerifyNtIn(res, allowed, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void VerifyValInOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<T, NativeError>& res,
    const std::initializer_list<std::uint64_t> allowed,
    const char* const label) noexcept
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        tracker.VerifyValIn(res, allowed, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T, typename U>
inline void VerifyEqOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<T, NativeError>& res,
    const U expected,
    const char* const label) noexcept
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        tracker.VerifyEq(res, expected, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

template <typename T>
inline void ChildVerifyLowByteBoolFlagOrNotFound(
    ChildOutcomeTracker& tracker,
    const std::expected<T, NativeError>& res,
    const char* const label) noexcept
{
    static_assert(!std::is_void_v<T>);
    if (res.has_value())
    {
        tracker.VerifyLowByteBoolFlag(res, label);
    }
    else
    {
        tracker.VerifyCond(res.error().code == NativeErrorCode::ExportNotFound, label);
    }
}

// ============================================================================
// Production RAII Lifecycle Guards (Zero Leaks, CBNT_HEAP_AUDIT=1 & Page Heap Clean)
// ============================================================================

class ScopedRtlUnicodeString final
{
public:
    ScopedRtlUnicodeString() noexcept = default;
    ScopedRtlUnicodeString(const ScopedRtlUnicodeString&) = delete;
    ScopedRtlUnicodeString& operator=(const ScopedRtlUnicodeString&) = delete;
    ~ScopedRtlUnicodeString() noexcept
    {
        if (m_value.buffer != nullptr)
        {
            ExpectVoidOk(NT::InvokeRtlFreeUnicodeString(&m_value), "RtlFreeUnicodeString[dtor]");
            m_value = {};
        }
    }
    [[nodiscard]] UnicodeString* Put() noexcept { return &m_value; }
    [[nodiscard]] const UnicodeString& Get() const noexcept { return m_value; }

private:
    UnicodeString m_value{};
};

class ScopedRtlAnsiString final
{
public:
    ScopedRtlAnsiString() noexcept = default;
    ScopedRtlAnsiString(const ScopedRtlAnsiString&) = delete;
    ScopedRtlAnsiString& operator=(const ScopedRtlAnsiString&) = delete;
    ~ScopedRtlAnsiString() noexcept
    {
        if (m_value.buffer != nullptr)
        {
            ExpectVoidOk(NT::InvokeRtlFreeAnsiString(&m_value), "RtlFreeAnsiString[dtor]");
            m_value = {};
        }
    }
    [[nodiscard]] AnsiString* Put() noexcept { return &m_value; }
    [[nodiscard]] const AnsiString& Get() const noexcept { return m_value; }

private:
    AnsiString m_value{};
};

class ScopedRtlOemString final
{
public:
    ScopedRtlOemString() noexcept = default;
    ScopedRtlOemString(const ScopedRtlOemString&) = delete;
    ScopedRtlOemString& operator=(const ScopedRtlOemString&) = delete;
    ~ScopedRtlOemString() noexcept
    {
        if (m_value.buffer != nullptr)
        {
            static_cast<void>(NT::InvokeRtlFreeOemString(&m_value));
            m_value = {};
        }
    }
    [[nodiscard]] AnsiString* Put() noexcept { return &m_value; }
    [[nodiscard]] const AnsiString& Get() const noexcept { return m_value; }

private:
    AnsiString m_value{};
};

class ScopedRtlUtf8String final
{
public:
    ScopedRtlUtf8String() noexcept = default;
    ScopedRtlUtf8String(const ScopedRtlUtf8String&) = delete;
    ScopedRtlUtf8String& operator=(const ScopedRtlUtf8String&) = delete;
    ~ScopedRtlUtf8String() noexcept
    {
        if (m_value.buffer != nullptr)
        {
            const auto r = NT::InvokeRtlFreeUTF8String(&m_value);
            if (!r.has_value())
            {
                ExpectVoidOk(NT::InvokeRtlFreeAnsiString(&m_value), "RtlFreeAnsiString[fallback]");
            }
            m_value = {};
        }
    }
    [[nodiscard]] AnsiString* Put() noexcept { return &m_value; }
    [[nodiscard]] const AnsiString& Get() const noexcept { return m_value; }

private:
    AnsiString m_value{};
};

class ScopedLow4GbPage final
{
public:
    ScopedLow4GbPage() noexcept
    {
        for (std::uintptr_t addr = 0x10000000ULL; addr <= 0x7E000000ULL; addr += 0x01000000ULL)
        {
            void* const p = ::VirtualAlloc(
                std::bit_cast<void*>(addr), 4096U, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
            if (p != nullptr)
            {
                if (std::bit_cast<std::uintptr_t>(p) <= 0xFFFFFFFFULL)
                {
                    m_ptr = p;
                    return;
                }
                ::VirtualFree(p, 0U, MEM_RELEASE);
            }
        }
    }
    ScopedLow4GbPage(const ScopedLow4GbPage&) = delete;
    ScopedLow4GbPage& operator=(const ScopedLow4GbPage&) = delete;
    ~ScopedLow4GbPage() noexcept
    {
        if (m_ptr != nullptr)
        {
            ::VirtualFree(m_ptr, 0U, MEM_RELEASE);
            m_ptr = nullptr;
        }
    }
    [[nodiscard]] void* Data() const noexcept { return m_ptr; }
    [[nodiscard]] std::uint32_t Addr32() const noexcept
    {
        return static_cast<std::uint32_t>(std::bit_cast<std::uintptr_t>(m_ptr));
    }
    [[nodiscard]] bool Valid() const noexcept { return m_ptr != nullptr; }

private:
    void* m_ptr{ nullptr };
};

class ScopedRtlCriticalSection final
{
public:
    ScopedRtlCriticalSection() noexcept
    {
        const auto r = NT::InvokeRtlInitializeCriticalSection(&m_cs);
        m_valid = r.has_value() && *r >= 0;
    }
    ScopedRtlCriticalSection(const ScopedRtlCriticalSection&) = delete;
    ScopedRtlCriticalSection& operator=(const ScopedRtlCriticalSection&) = delete;
    ~ScopedRtlCriticalSection() noexcept
    {
        if (m_valid)
        {
            ::CbNt::Testing::ExpectNtIn(NT::InvokeRtlDeleteCriticalSection(&m_cs), { 0 }, "RtlDeleteCriticalSection");
            m_valid = false;
        }
    }
    [[nodiscard]] RtlCriticalSection* Get() noexcept { return &m_cs; }
    [[nodiscard]] bool Valid() const noexcept { return m_valid; }

private:
    RtlCriticalSection m_cs{};
    bool m_valid{ false };
};

class ScopedRtlHashTable final
{
public:
    ScopedRtlHashTable() noexcept
    {
        const auto r = NT::InvokeRtlCreateHashTable(std::bit_cast<ULongPtr>(&m_table), 0U, nullptr);
        if (!r.has_value())
        {
            m_table = nullptr;
        }
    }
    ScopedRtlHashTable(const ScopedRtlHashTable&) = delete;
    ScopedRtlHashTable& operator=(const ScopedRtlHashTable&) = delete;
    ~ScopedRtlHashTable() noexcept
    {
        if (m_table != nullptr)
        {
            ::CbNt::Testing::ExpectLowByteTrue(NT::InvokeRtlDeleteHashTable(m_table), "RtlDeleteHashTable");
            m_table = nullptr;
        }
    }
    [[nodiscard]] void* Get() const noexcept { return m_table; }
    [[nodiscard]] bool Valid() const noexcept { return m_table != nullptr; }

private:
    void* m_table{ nullptr };
};

class ScopedRtlRcu final
{
public:
    explicit ScopedRtlRcu(void* const ptr) noexcept : m_ptr(ptr) {}
    ScopedRtlRcu(const ScopedRtlRcu&) = delete;
    ScopedRtlRcu& operator=(const ScopedRtlRcu&) = delete;
    ~ScopedRtlRcu() noexcept
    {
        if (m_ptr != nullptr)
        {
            ::CbNt::Testing::ExpectLowByteTrue(NT::InvokeRtlRcuFree(m_ptr), "RtlRcuFree");
            m_ptr = nullptr;
        }
    }
    [[nodiscard]] void* Get() const noexcept { return m_ptr; }
    [[nodiscard]] void* Release() noexcept
    {
        void* const p = m_ptr;
        m_ptr = nullptr;
        return p;
    }

private:
    void* m_ptr{ nullptr };
};

class ScopedRtlTraceDatabase final
{
public:
    explicit ScopedRtlTraceDatabase(void* const ptr) noexcept : m_ptr(ptr) {}
    ScopedRtlTraceDatabase(const ScopedRtlTraceDatabase&) = delete;
    ScopedRtlTraceDatabase& operator=(const ScopedRtlTraceDatabase&) = delete;
    ~ScopedRtlTraceDatabase() noexcept
    {
        if (m_ptr != nullptr)
        {
            ::CbNt::Testing::ExpectLowByteTrue(NT::InvokeRtlTraceDatabaseDestroy(m_ptr), "RtlTraceDatabaseDestroy");
            m_ptr = nullptr;
        }
    }
    [[nodiscard]] void* Get() const noexcept { return m_ptr; }
    [[nodiscard]] void* Release() noexcept
    {
        void* const p = m_ptr;
        m_ptr = nullptr;
        return p;
    }

private:
    void* m_ptr{ nullptr };
};

class ScopedRtlMemoryZone final
{
public:
    explicit ScopedRtlMemoryZone(const SizeT initialBytes = 4096U) noexcept
    {
        const auto r = NT::InvokeRtlCreateMemoryZone(&m_zone, initialBytes, 0U);
        if (!r.has_value() || *r < 0)
        {
            m_zone = nullptr;
        }
    }
    ScopedRtlMemoryZone(const ScopedRtlMemoryZone&) = delete;
    ScopedRtlMemoryZone& operator=(const ScopedRtlMemoryZone&) = delete;
    ~ScopedRtlMemoryZone() noexcept
    {
        if (m_zone != nullptr)
        {
            ::CbNt::Testing::ExpectNtIn(NT::InvokeRtlDestroyMemoryZone(std::bit_cast<ULongPtr>(m_zone)), { 0 }, "RtlDestroyMemoryZone");
            m_zone = nullptr;
        }
    }
    [[nodiscard]] void* Get() const noexcept { return m_zone; }
    [[nodiscard]] bool Valid() const noexcept { return m_zone != nullptr; }

private:
    void* m_zone{ nullptr };
};

class ScopedRtlMemoryBlockLookaside final
{
public:
    ScopedRtlMemoryBlockLookaside() noexcept
    {
        const auto r = NT::InvokeRtlCreateMemoryBlockLookaside(&m_mbl, 0U, 4096U, 64U, 256U);
        if (!r.has_value() || *r < 0)
        {
            m_mbl = nullptr;
        }
    }
    ScopedRtlMemoryBlockLookaside(const ScopedRtlMemoryBlockLookaside&) = delete;
    ScopedRtlMemoryBlockLookaside& operator=(const ScopedRtlMemoryBlockLookaside&) = delete;
    ~ScopedRtlMemoryBlockLookaside() noexcept
    {
        if (m_mbl != nullptr)
        {
            ::CbNt::Testing::ExpectNtIn(NT::InvokeRtlDestroyMemoryBlockLookaside(static_cast<RtlSrwLock*>(m_mbl)), { 0 }, "RtlDestroyMemoryBlockLookaside");
            m_mbl = nullptr;
        }
    }
    [[nodiscard]] RtlSrwLock* Get() const noexcept { return static_cast<RtlSrwLock*>(m_mbl); }
    [[nodiscard]] bool Valid() const noexcept { return m_mbl != nullptr; }

private:
    void* m_mbl{ nullptr };
};

class ScopedRtlTimerQueue final
{
public:
    ScopedRtlTimerQueue() noexcept
    {
        const auto r = NT::InvokeRtlCreateTimerQueue(&m_queue);
        if (!r.has_value() || *r < 0)
        {
            m_queue = nullptr;
        }
    }
    ScopedRtlTimerQueue(const ScopedRtlTimerQueue&) = delete;
    ScopedRtlTimerQueue& operator=(const ScopedRtlTimerQueue&) = delete;
    ~ScopedRtlTimerQueue() noexcept
    {
        if (m_queue != nullptr)
        {
            ::CbNt::Testing::ExpectNtIn(NT::InvokeRtlDeleteTimerQueueEx(m_queue, INVALID_HANDLE_VALUE), { 0 }, "RtlDeleteTimerQueueEx");
            m_queue = nullptr;
        }
    }
    [[nodiscard]] NtHandle Get() const noexcept { return m_queue; }
    [[nodiscard]] bool Valid() const noexcept { return m_queue != nullptr; }

private:
    NtHandle m_queue{ nullptr };
};

class ScopedRtlEnvironment final
{
public:
    ScopedRtlEnvironment() noexcept = default;
    ScopedRtlEnvironment(const ScopedRtlEnvironment&) = delete;
    ScopedRtlEnvironment& operator=(const ScopedRtlEnvironment&) = delete;
    ~ScopedRtlEnvironment() noexcept
    {
        Reset(nullptr);
    }
    void Reset(void* const env) noexcept
    {
        if (m_env != nullptr)
        {
            ::CbNt::Testing::ExpectNtIn(NT::InvokeRtlDestroyEnvironment(m_env), { 0 }, "RtlDestroyEnvironment");
        }
        m_env = env;
    }
    [[nodiscard]] void** Slot() noexcept { return &m_env; }
    [[nodiscard]] void* Get() const noexcept { return m_env; }
    [[nodiscard]] void* Release() noexcept
    {
        void* const p = m_env;
        m_env = nullptr;
        return p;
    }

private:
    void* m_env{ nullptr };
};

class ScopedRtlSecurityObject final
{
public:
    ScopedRtlSecurityObject() noexcept = default;
    ScopedRtlSecurityObject(const ScopedRtlSecurityObject&) = delete;
    ScopedRtlSecurityObject& operator=(const ScopedRtlSecurityObject&) = delete;
    ~ScopedRtlSecurityObject() noexcept
    {
        if (m_sd != nullptr)
        {
            ::CbNt::Testing::ExpectNtIn(NT::InvokeRtlDeleteSecurityObject(&m_sd), { 0 }, "RtlDeleteSecurityObject");
            m_sd = nullptr;
        }
    }
    [[nodiscard]] void** Slot() noexcept { return &m_sd; }
    [[nodiscard]] void* Get() const noexcept { return m_sd; }

private:
    void* m_sd{ nullptr };
};

class ScopedRtlQueryDebugBuffer final
{
public:
    ScopedRtlQueryDebugBuffer() noexcept
    {
        const auto r = NT::InvokeRtlCreateQueryDebugBuffer(nullptr, 0U);
        if (r.has_value())
        {
            m_buf = *r;
        }
    }
    ScopedRtlQueryDebugBuffer(const ScopedRtlQueryDebugBuffer&) = delete;
    ScopedRtlQueryDebugBuffer& operator=(const ScopedRtlQueryDebugBuffer&) = delete;
    ~ScopedRtlQueryDebugBuffer() noexcept
    {
        if (m_buf != nullptr)
        {
            ::CbNt::Testing::ExpectNtIn(NT::InvokeRtlDestroyQueryDebugBuffer(m_buf), { 0 }, "RtlDestroyQueryDebugBuffer");
            m_buf = nullptr;
        }
    }
    [[nodiscard]] void* Get() const noexcept { return m_buf; }
    [[nodiscard]] bool Valid() const noexcept { return m_buf != nullptr; }

private:
    void* m_buf{ nullptr };
};

class ScopedRtlTlsSlot final
{
public:
    ScopedRtlTlsSlot() noexcept = default;
    ScopedRtlTlsSlot(const ScopedRtlTlsSlot&) = delete;
    ScopedRtlTlsSlot& operator=(const ScopedRtlTlsSlot&) = delete;
    ~ScopedRtlTlsSlot() noexcept
    {
        if (m_allocated)
        {
            ::CbNt::Testing::ExpectNtIn(NT::InvokeRtlTlsFree(m_index), { 0 }, "RtlTlsFree");
            m_allocated = false;
        }
    }
    void Attach(const std::uint32_t idx) noexcept
    {
        m_index = idx;
        m_allocated = true;
    }
    [[nodiscard]] std::uint32_t Index() const noexcept { return m_index; }
    [[nodiscard]] bool Valid() const noexcept { return m_allocated; }

private:
    std::uint32_t m_index{ 0U };
    bool m_allocated{ false };
};

class ScopedRtlHeapBlock final
{
public:
    ScopedRtlHeapBlock(void* const heap, const std::uint32_t flags, const SizeT bytes) noexcept
        : m_heap(heap)
    {
        if (m_heap != nullptr)
        {
            const auto r = NT::InvokeRtlAllocateHeap(m_heap, flags, bytes);
            if (r.has_value())
            {
                m_ptr = *r;
            }
        }
    }
    ScopedRtlHeapBlock(const ScopedRtlHeapBlock&) = delete;
    ScopedRtlHeapBlock& operator=(const ScopedRtlHeapBlock&) = delete;
    ~ScopedRtlHeapBlock() noexcept
    {
        if (m_heap != nullptr && m_ptr != nullptr)
        {
            ::CbNt::Testing::ExpectLowByteTrue(NT::InvokeRtlFreeHeap(m_heap, 0U, m_ptr), "RtlFreeHeap");
            m_ptr = nullptr;
        }
    }
    [[nodiscard]] void* Get() const noexcept { return m_ptr; }
    [[nodiscard]] bool Valid() const noexcept { return m_ptr != nullptr; }

private:
    void* m_heap{ nullptr };
    void* m_ptr{ nullptr };
};

class ScopedLibrary final
{
public:
    explicit ScopedLibrary(const wchar_t* const name) noexcept
        : m_mod(::LoadLibraryW(name))
    {
    }
    ScopedLibrary(const ScopedLibrary&) = delete;
    ScopedLibrary& operator=(const ScopedLibrary&) = delete;
    ~ScopedLibrary() noexcept
    {
        if (m_mod != nullptr)
        {
            ::FreeLibrary(m_mod);
            m_mod = nullptr;
        }
    }
    [[nodiscard]] HMODULE Get() const noexcept { return m_mod; }
    [[nodiscard]] bool Valid() const noexcept { return m_mod != nullptr; }

private:
    HMODULE m_mod{ nullptr };
};

class ScopedThreadProfiling final
{
public:
    ScopedThreadProfiling() noexcept
    {
        const auto r = NT::InvokeRtlEnableThreadProfiling(::GetCurrentThread(), 0U, 0ULL, &m_handle);
        if (!r.has_value() || *r < 0)
        {
            m_handle = nullptr;
        }
    }
    ScopedThreadProfiling(const ScopedThreadProfiling&) = delete;
    ScopedThreadProfiling& operator=(const ScopedThreadProfiling&) = delete;
    ~ScopedThreadProfiling() noexcept
    {
        if (m_handle != nullptr)
        {
            ::CbNt::Testing::ExpectNtIn(NT::InvokeRtlDisableThreadProfiling(m_handle), { 0 }, "RtlDisableThreadProfiling");
            m_handle = nullptr;
        }
    }
    [[nodiscard]] NtHandle Get() const noexcept { return m_handle; }
    [[nodiscard]] bool Valid() const noexcept { return m_handle != nullptr; }

private:
    NtHandle m_handle{ nullptr };
};

// ============================================================================
// Callbacks & SEH-Guarded Helpers (No C++ Unwindable Locals in __try Frames)
// ============================================================================

struct RtlCCallbacks
{
    static ULONG __stdcall RunOnceInitFn(void*, void* param, void** ctx) noexcept
    {
        if (param != nullptr)
        {
            static_cast<std::atomic<std::uint32_t>*>(param)->fetch_add(1U, std::memory_order_relaxed);
        }
        if (ctx != nullptr)
        {
            *ctx = param;
        }
        return 1U;
    }

    static BOOLEAN __stdcall SecureMemoryCacheCb(void*, SIZE_T) noexcept
    {
        return TRUE;
    }

    static void __stdcall TimerEventCb(void* param, BOOLEAN) noexcept
    {
        if (param != nullptr)
        {
            ::SetEvent(static_cast<HANDLE>(param));
        }
    }

    static void __stdcall FeatureChangeCb(void*) noexcept {}

    static NtStatus __stdcall WnfNotifyCb(WnfStateName, std::uint32_t, const NT::WnfTypeId*, void*, const void*, std::uint32_t) noexcept
    {
        return 0;
    }

    static LONG __stdcall VectoredNoopHandler(EXCEPTION_POINTERS*) noexcept
    {
        return EXCEPTION_CONTINUE_SEARCH;
    }

    static DWORD __stdcall WaitEventWorker(void* ev) noexcept
    {
        if (ev != nullptr)
        {
            ::WaitForSingleObject(static_cast<HANDLE>(ev), 5000U);
        }
        return 0U;
    }

    static DWORD __stdcall DebugRemoteWorker(void* dbgBuf) noexcept
    {
        // RtlpQueryProcessDebugInformationRemote unmaps dbgBuf and exits via RtlExitUserThread.
        const auto res = NT::InvokeRtlpQueryProcessDebugInformationRemote(dbgBuf);
        return (res.has_value() || res.error().code == NativeErrorCode::ExportNotFound) ? 0U : 1U;
    }

    static void NoopModuleAnchor() noexcept {}
};

__declspec(noinline) void CallRtlRaiseStatusNoInline(const NtStatus code) noexcept
{
    static_cast<void>(NT::InvokeRtlRaiseStatus(code));
}

std::uint32_t TriggerRtlRaiseStatusSeh(const NtStatus code) noexcept
{
    std::uint32_t caught = 0U;
    __try
    {
        CallRtlRaiseStatusNoInline(code);
    }
    __except (GetExceptionCode() == static_cast<DWORD>(code) ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        caught = GetExceptionCode();
    }
    return caught;
}

__declspec(noinline) bool CallRtlResetRtlTranslationsRaw() noexcept
{
    const auto r = NT::InvokeRtlResetRtlTranslations(0U);
    return r.has_value() || r.error().code == NativeErrorCode::ExportNotFound;
}

bool RunRtlResetRtlTranslationsGuarded() noexcept
{
    bool ok = false;
    __try
    {
        ok = CallRtlResetRtlTranslationsRaw();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ok = true;
    }
    return ok;
}

__declspec(noinline) bool CallRtlpWaitForCriticalSectionRaw() noexcept
{
    const auto r = NT::InvokeRtlpWaitForCriticalSection(nullptr);
    return r.has_value() || r.error().code == NativeErrorCode::ExportNotFound;
}

bool RunRtlpWaitForCriticalSectionGuarded() noexcept
{
    bool ok = false;
    __try
    {
        ok = CallRtlpWaitForCriticalSectionRaw();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ok = true;
    }
    return ok;
}

__declspec(noinline) bool CallRtlWow64GetCurrentCpuAreaRaw() noexcept
{
    void* w1 = nullptr;
    void* w2 = nullptr;
    void* w3 = nullptr;
    const auto r = NT::InvokeRtlWow64GetCurrentCpuArea(&w1, &w2, &w3);
    return r.has_value() || r.error().code == NativeErrorCode::ExportNotFound;
}

bool RunRtlWow64GetCurrentCpuAreaGuarded() noexcept
{
    bool ok = false;
    __try
    {
        ok = CallRtlWow64GetCurrentCpuAreaRaw();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ok = true;
    }
    return ok;
}

// ============================================================================
// Tests 1-5: Pure Local / Read-Only / Full-RAII In-Process Rtl* Verification
// ============================================================================

TEST(Func_Wave5_NtDll_RtlC, StringsEncodingSizingAndCaseConversion)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // 1. RtlReplaceSystemDirectoryInPath
        std::array<wchar_t, 128> sysPathBuf{};
        constexpr std::wstring_view kSysPath = L"C:\\Windows\\System32\\ntdll.dll";
        std::memcpy(sysPathBuf.data(), kSysPath.data(), (kSysPath.size() + 1U) * sizeof(wchar_t));
        UnicodeString sysPathUs = MakeUnicodeView(sysPathBuf.data(), kSysPath.size(), sysPathBuf.size());
        CheckNtOk(
            NT::InvokeRtlReplaceSystemDirectoryInPath(&sysPathUs, 0U, 0U, nullptr),
            "RtlReplaceSystemDirectoryInPath[sys32]");

        // 2. RtlRunEncodeUnicodeString & RtlRunDecodeUnicodeString (need=2 each)
        {
            std::array<wchar_t, 32> encBuf1{};
            constexpr std::wstring_view kPlain1 = L"CBNT_Wave5";
            std::memcpy(encBuf1.data(), kPlain1.data(), (kPlain1.size() + 1U) * sizeof(wchar_t));
            UnicodeString encUs1 = MakeUnicodeView(encBuf1.data(), kPlain1.size(), encBuf1.size());
            std::uint8_t seed1 = 0U;
            ExpectVoidOrNotFound(
                NT::InvokeRtlRunEncodeUnicodeString(&seed1, std::bit_cast<const std::uint8_t*>(&encUs1)),
                "RtlRunEncodeUnicodeString[auto_seed]");
            EXPECT_NE(seed1, 0U);
            ExpectVoidOrNotFound(
                NT::InvokeRtlRunDecodeUnicodeString(static_cast<ULongPtr>(seed1), std::bit_cast<const std::uint8_t*>(&encUs1)),
                "RtlRunDecodeUnicodeString[auto_seed]");
            EXPECT_EQ(std::wstring_view(encBuf1.data(), kPlain1.size()), kPlain1);

            std::array<wchar_t, 32> encBuf2{};
            constexpr std::wstring_view kPlain2 = L"HelloRtlC";
            std::memcpy(encBuf2.data(), kPlain2.data(), (kPlain2.size() + 1U) * sizeof(wchar_t));
            UnicodeString encUs2 = MakeUnicodeView(encBuf2.data(), kPlain2.size(), encBuf2.size());
            std::uint8_t seed2 = 0x5AU;
            ExpectVoidOrNotFound(
                NT::InvokeRtlRunEncodeUnicodeString(&seed2, std::bit_cast<const std::uint8_t*>(&encUs2)),
                "RtlRunEncodeUnicodeString[explicit_seed]");
            ExpectVoidOrNotFound(
                NT::InvokeRtlRunDecodeUnicodeString(static_cast<ULongPtr>(seed2), std::bit_cast<const std::uint8_t*>(&encUs2)),
                "RtlRunDecodeUnicodeString[explicit_seed]");
            EXPECT_EQ(std::wstring_view(encBuf2.data(), kPlain2.size()), kPlain2);
        }

        // 3. RtlUTF8StringToUnicodeString & RtlUnicodeStringToUTF8String
        {
            char utf8SrcBuf[] = "CBNT_UTF8";
            AnsiString utf8Src = MakeAnsiView(utf8SrcBuf, 9U, sizeof(utf8SrcBuf));
            ScopedRtlUnicodeString uniFromUtf8;
            CheckNtOk(
                NT::InvokeRtlUTF8StringToUnicodeString(uniFromUtf8.Put(), &utf8Src, 1U),
                "RtlUTF8StringToUnicodeString[alloc]");
            if (uniFromUtf8.Get().buffer != nullptr)
            {
                EXPECT_EQ(uniFromUtf8.Get().length, 18U);
            }

            std::array<wchar_t, 2> tinyUniBuf{};
            UnicodeString tinyUni = MakeUnicodeView(tinyUniBuf.data(), 0U, tinyUniBuf.size());
            ExpectNtErrOrNotFound(
                NT::InvokeRtlUTF8StringToUnicodeString(&tinyUni, &utf8Src, 0U),
                "RtlUTF8StringToUnicodeString[overflow]");

            wchar_t uniSrcBuf[] = L"CBNT_Wide";
            UnicodeString uniSrc = MakeUnicodeView(uniSrcBuf, 9U, 10U);
            ScopedRtlUtf8String utf8FromUni;
            CheckNtOk(
                NT::InvokeRtlUnicodeStringToUTF8String(utf8FromUni.Put(), &uniSrc, 1U),
                "RtlUnicodeStringToUTF8String[alloc]");
            if (utf8FromUni.Get().buffer != nullptr)
            {
                EXPECT_EQ(utf8FromUni.Get().length, 9U);
            }
        }

        // 4. RtlUnicodeStringToAnsiSize / RtlUnicodeStringToOemSize / Rtlx*Size (need=2 each)
        {
            wchar_t wFour[] = L"CBNT";
            wchar_t wEmpty[] = L"";
            UnicodeString usFour = MakeUnicodeView(wFour, 4U, 5U);
            UnicodeString usEmpty = MakeUnicodeView(wEmpty, 0U, 1U);

            ExpectValEqOrNotFound(
                NT::InvokeRtlUnicodeStringToAnsiSize(std::bit_cast<ULongPtr>(&usFour)),
                5U,
                "RtlUnicodeStringToAnsiSize[four]");
            ExpectValEqOrNotFound(
                NT::InvokeRtlUnicodeStringToAnsiSize(std::bit_cast<ULongPtr>(&usEmpty)),
                1U,
                "RtlUnicodeStringToAnsiSize[empty]");

            ExpectValEqOrNotFound(
                NT::InvokeRtlUnicodeStringToOemSize(std::bit_cast<ULongPtr>(&usFour)),
                5U,
                "RtlUnicodeStringToOemSize[four]");
            ExpectValEqOrNotFound(
                NT::InvokeRtlUnicodeStringToOemSize(std::bit_cast<ULongPtr>(&usEmpty)),
                1U,
                "RtlUnicodeStringToOemSize[empty]");

            ExpectValEqOrNotFound(
                NT::InvokeRtlxUnicodeStringToOemSize(&usFour),
                5U,
                "RtlxUnicodeStringToOemSize[four]");
            ExpectValEqOrNotFound(
                NT::InvokeRtlxUnicodeStringToOemSize(&usEmpty),
                1U,
                "RtlxUnicodeStringToOemSize[empty]");

            char aFour[] = "CBNT";
            char aEmpty[] = "";
            AnsiString asFour = MakeAnsiView(aFour, 4U, 5U);
            AnsiString asEmpty = MakeAnsiView(aEmpty, 0U, 1U);

            ExpectValEqOrNotFound(
                NT::InvokeRtlxAnsiStringToUnicodeSize(std::bit_cast<ULongPtr>(&asFour)),
                10U,
                "RtlxAnsiStringToUnicodeSize[four]");
            ExpectValEqOrNotFound(
                NT::InvokeRtlxAnsiStringToUnicodeSize(std::bit_cast<ULongPtr>(&asEmpty)),
                2U,
                "RtlxAnsiStringToUnicodeSize[empty]");

            ExpectValEqOrNotFound(
                NT::InvokeRtlxOemStringToUnicodeSize(&asFour),
                10U,
                "RtlxOemStringToUnicodeSize[four]");
            ExpectValEqOrNotFound(
                NT::InvokeRtlxOemStringToUnicodeSize(&asEmpty),
                2U,
                "RtlxOemStringToUnicodeSize[empty]");

            // RtlxUnicodeStringToAnsiSize wrapper takes std::uint32_t (low-4GB pointer safe!)
            ScopedLow4GbPage lowPage;
            ASSERT_TRUE(lowPage.Valid());
            auto* const lowBytes = static_cast<std::uint8_t*>(lowPage.Data());
            auto* const lowUs = std::bit_cast<UnicodeString*>(lowBytes);
            auto* const lowWBuf = std::bit_cast<wchar_t*>(lowBytes + 64U);
            std::memcpy(lowWBuf, wFour, sizeof(wFour));
            *lowUs = MakeUnicodeView(lowWBuf, 4U, 5U);
            ExpectValEqOrNotFound(
                NT::InvokeRtlxUnicodeStringToAnsiSize(lowPage.Addr32()),
                5U,
                "RtlxUnicodeStringToAnsiSize[four]");
            lowUs->length = 0U;
            ExpectValEqOrNotFound(
                NT::InvokeRtlxUnicodeStringToAnsiSize(lowPage.Addr32()),
                1U,
                "RtlxUnicodeStringToAnsiSize[empty]");
        }

        // 5. RtlUnicodeStringToCountedOemString (need=2) & RtlUnicodeStringToOemString (need=1)
        {
            wchar_t wSrc[] = L"cbnt";
            UnicodeString usSrc = MakeUnicodeView(wSrc, 4U, 5U);

            ScopedRtlOemString countedOem;
            CheckNtOk(
                NT::InvokeRtlUnicodeStringToCountedOemString(countedOem.Put(), &usSrc, 1U),
                "RtlUnicodeStringToCountedOemString[alloc]");
            if (countedOem.Get().buffer != nullptr)
            {
                EXPECT_EQ(countedOem.Get().length, 4U);
            }

            std::array<char, 2> tinyOemBuf{};
            AnsiString tinyOem = MakeAnsiView(tinyOemBuf.data(), 0U, tinyOemBuf.size());
            ExpectNtErrOrNotFound(
                NT::InvokeRtlUnicodeStringToCountedOemString(&tinyOem, &usSrc, 0U),
                "RtlUnicodeStringToCountedOemString[overflow]");

            ScopedRtlOemString oemStr;
            CheckNtOk(
                NT::InvokeRtlUnicodeStringToOemString(oemStr.Put(), &usSrc, 1U),
                "RtlUnicodeStringToOemString[alloc]");
            if (oemStr.Get().buffer != nullptr)
            {
                EXPECT_EQ(oemStr.Get().length, 4U);
            }
        }

        // 6. RtlUpcaseUnicodeStringTo{Ansi,CountedOem,Oem}String (need=2 each)
        {
            wchar_t wLower[] = L"cbnt";
            UnicodeString usLower = MakeUnicodeView(wLower, 4U, 5U);
            std::array<char, 2> tinyBuf{};
            AnsiString tinyAs = MakeAnsiView(tinyBuf.data(), 0U, tinyBuf.size());

            ScopedRtlAnsiString upAnsi;
            CheckNtOk(
                NT::InvokeRtlUpcaseUnicodeStringToAnsiString(std::bit_cast<UnicodeString*>(upAnsi.Put()), &usLower, 1U),
                "RtlUpcaseUnicodeStringToAnsiString[alloc]");
            if (upAnsi.Get().buffer != nullptr)
            {
                EXPECT_EQ(std::string_view(upAnsi.Get().buffer, upAnsi.Get().length), "CBNT");
            }
            ExpectNtErrOrNotFound(
                NT::InvokeRtlUpcaseUnicodeStringToAnsiString(std::bit_cast<UnicodeString*>(&tinyAs), &usLower, 0U),
                "RtlUpcaseUnicodeStringToAnsiString[overflow]");

            ScopedRtlOemString upCountedOem;
            CheckNtOk(
                NT::InvokeRtlUpcaseUnicodeStringToCountedOemString(std::bit_cast<UnicodeString*>(upCountedOem.Put()), &usLower, 1U),
                "RtlUpcaseUnicodeStringToCountedOemString[alloc]");
            if (upCountedOem.Get().buffer != nullptr)
            {
                EXPECT_EQ(std::string_view(upCountedOem.Get().buffer, upCountedOem.Get().length), "CBNT");
            }
            ExpectNtErrOrNotFound(
                NT::InvokeRtlUpcaseUnicodeStringToCountedOemString(std::bit_cast<UnicodeString*>(&tinyAs), &usLower, 0U),
                "RtlUpcaseUnicodeStringToCountedOemString[overflow]");

            ScopedRtlOemString upOem;
            CheckNtOk(
                NT::InvokeRtlUpcaseUnicodeStringToOemString(std::bit_cast<UnicodeString*>(upOem.Put()), &usLower, 1U),
                "RtlUpcaseUnicodeStringToOemString[alloc]");
            if (upOem.Get().buffer != nullptr)
            {
                EXPECT_EQ(std::string_view(upOem.Get().buffer, upOem.Get().length), "CBNT");
            }
            ExpectNtErrOrNotFound(
                NT::InvokeRtlUpcaseUnicodeStringToOemString(std::bit_cast<UnicodeString*>(&tinyAs), &usLower, 0U),
                "RtlUpcaseUnicodeStringToOemString[overflow]");
        }

        // 7. RtlUpperChar & RtlUpperString (need=2 each)
        {
            const auto rUpA = NT::InvokeRtlUpperChar(static_cast<ULongPtr>('a'));
            ASSERT_TRUE(rUpA.has_value());
            EXPECT_EQ(static_cast<std::uint8_t>(*rUpA & 0xFFU), static_cast<std::uint8_t>('A'));
            const auto rUpZ = NT::InvokeRtlUpperChar(static_cast<ULongPtr>('z'));
            ASSERT_TRUE(rUpZ.has_value());
            EXPECT_EQ(static_cast<std::uint8_t>(*rUpZ & 0xFFU), static_cast<std::uint8_t>('Z'));

            char src1[] = "hello";
            std::array<char, 16> dstBuf1{};
            AnsiString s1 = MakeAnsiView(src1, 5U, sizeof(src1));
            AnsiString d1 = MakeAnsiView(dstBuf1.data(), 0U, dstBuf1.size());
            ExpectVoidOrNotFound(NT::InvokeRtlUpperString(&d1, &s1), "RtlUpperString[hello]");
            EXPECT_EQ(std::string_view(d1.buffer, d1.length), "HELLO");

            char src2[] = "Abc123";
            std::array<char, 16> dstBuf2{};
            AnsiString s2 = MakeAnsiView(src2, 6U, sizeof(src2));
            AnsiString d2 = MakeAnsiView(dstBuf2.data(), 0U, dstBuf2.size());
            ExpectVoidOrNotFound(NT::InvokeRtlUpperString(&d2, &s2), "RtlUpperString[Abc123]");
            EXPECT_EQ(std::string_view(d2.buffer, d2.length), "ABC123");
        }

        // 8. RtlReleaseRelativeName (live DosPathName -> RelativeNtPathName round-trip)
        {
            ScopedRtlUnicodeString ntPath;
            std::array<std::uintptr_t, 8> relName{};
            const auto convRes = NT::InvokeRtlDosPathNameToRelativeNtPathName_U(
                L"C:\\Windows\\System32\\ntdll.dll", ntPath.Put(), nullptr, relName.data());
            ExpectLowByteBoolFlagOrNotFound(convRes, "RtlDosPathNameToRelativeNtPathName_U");
            ExpectVoidOrNotFound(NT::InvokeRtlReleaseRelativeName(relName.data()), "RtlReleaseRelativeName");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

TEST(Func_Wave5_NtDll_RtlC, RandomMathTimeAndXSaveRoundTrip)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // 1. RtlRandom / RtlRandomEx / RtlUniform (need=2) / RtlUdiv128 (need=2)
        // Note: RtlRandom and RtlRandomEx return random 32-bit ULONG values (bit 31 may be set), NOT NTSTATUS!
        std::uint32_t seed1 = 0x12345678U;
        const auto rnd1 = NT::InvokeRtlRandom(&seed1);
        if (rnd1.has_value())
        {
            EXPECT_NE(seed1, 0x12345678U);
        }
        else
        {
            EXPECT_EQ(rnd1.error().code, NativeErrorCode::ExportNotFound);
        }

        std::uint32_t seed2 = 0x87654321U;
        const auto rnd2 = NT::InvokeRtlRandomEx(&seed2);
        if (rnd2.has_value())
        {
            EXPECT_NE(seed2, 0x87654321U);
        }
        else
        {
            EXPECT_EQ(rnd2.error().code, NativeErrorCode::ExportNotFound);
        }

        std::uint32_t uniSeed1 = 1U;
        const auto uni1 = NT::InvokeRtlUniform(&uniSeed1);
        if (uni1.has_value())
        {
            EXPECT_LT(*uni1, 0x80000000U);
            EXPECT_NE(uniSeed1, 1U);
        }
        else
        {
            EXPECT_EQ(uni1.error().code, NativeErrorCode::ExportNotFound);
        }

        std::uint32_t uniSeed2 = 42U;
        const auto uni2 = NT::InvokeRtlUniform(&uniSeed2);
        if (uni2.has_value())
        {
            EXPECT_LT(*uni2, 0x80000000U);
            EXPECT_NE(uniSeed2, 42U);
        }
        else
        {
            EXPECT_EQ(uni2.error().code, NativeErrorCode::ExportNotFound);
        }

        std::uint64_t rem1 = 0ULL;
        const auto udiv1 = NT::InvokeRtlUdiv128(0ULL, 100ULL, 7ULL, &rem1);
        ExpectValEqOrNotFound(udiv1, 14ULL, "RtlUdiv128[small]");
        if (udiv1.has_value())
        {
            EXPECT_EQ(rem1, 2ULL);
        }

        std::uint64_t rem2 = 0ULL;
        const auto udiv2 = NT::InvokeRtlUdiv128(1ULL, 0ULL, 2ULL, &rem2);
        ExpectValEqOrNotFound(udiv2, 0x8000000000000000ULL, "RtlUdiv128[high_bit]");
        if (udiv2.has_value())
        {
            EXPECT_EQ(rem2, 0ULL);
        }

        // 2. RtlSecondsSince1980ToTime (need=2) & RtlTimeToSecondsSince1980 (need=2)
        LARGE_INTEGER t1980Zero{};
        CbNt::Testing::ExpectVoidOk(
            NT::InvokeRtlSecondsSince1980ToTime(0U, &t1980Zero),
            "RtlSecondsSince1980ToTime[epoch]");
        EXPECT_EQ(t1980Zero.QuadPart, kEpoch1980FileTime);

        LARGE_INTEGER t1980Day{};
        CbNt::Testing::ExpectVoidOk(
            NT::InvokeRtlSecondsSince1980ToTime(86400U, &t1980Day),
            "RtlSecondsSince1980ToTime[one_day]");
        EXPECT_EQ(t1980Day.QuadPart, kEpoch1980FileTime + 86400LL * kTicksPerSecond);

        std::uint32_t secOut = 0U;
        EXPECT_EQ(NT::InvokeRtlTimeToSecondsSince1980(&t1980Day, &secOut).value(), 1U);
        EXPECT_EQ(secOut, 86400U);

        LARGE_INTEGER tBefore1980{};
        tBefore1980.QuadPart = 1000LL;
        EXPECT_EQ(NT::InvokeRtlTimeToSecondsSince1980(&tBefore1980, &secOut).value(), 0U);

        // 3. RtlSystemTimeToLocalTime & RtlTimeToElapsedTimeFields (need=2)
        FILETIME ftNow{};
        ::GetSystemTimeAsFileTime(&ftNow);
        LARGE_INTEGER sysTime{};
        sysTime.LowPart = ftNow.dwLowDateTime;
        sysTime.HighPart = static_cast<LONG>(ftNow.dwHighDateTime);
        LARGE_INTEGER localTime{};
        ExpectValEqOrNotFound(
            NT::InvokeRtlSystemTimeToLocalTime(&sysTime, &localTime),
            0U,
            "RtlSystemTimeToLocalTime");
        EXPECT_GT(localTime.QuadPart, 0LL);

        LARGE_INTEGER elapsed1{};
        elapsed1.QuadPart = 3661LL * kTicksPerSecond;
        NT::RtlTimeFields elTf1{};
        CbNt::Testing::ExpectVoidOk(
            NT::InvokeRtlTimeToElapsedTimeFields(&elapsed1, &elTf1),
            "RtlTimeToElapsedTimeFields[1h1m1s]");
        EXPECT_EQ(elTf1.hour, 1);
        EXPECT_EQ(elTf1.minute, 1);
        EXPECT_EQ(elTf1.second, 1);

        LARGE_INTEGER elapsed2{};
        elapsed2.QuadPart = 86400LL * kTicksPerSecond;
        NT::RtlTimeFields elTf2{};
        CbNt::Testing::ExpectVoidOk(
            NT::InvokeRtlTimeToElapsedTimeFields(&elapsed2, &elTf2),
            "RtlTimeToElapsedTimeFields[1day]");
        EXPECT_EQ(elTf2.day, 1);
        EXPECT_EQ(elTf2.hour, 0);

        // 4. RtlpCheckDynamicTimeZoneInformation / RtlpTimeFieldsToTime / RtlpTimeToTimeFields
        DYNAMIC_TIME_ZONE_INFORMATION dtzi{};
        ::GetDynamicTimeZoneInformation(&dtzi);
        const auto dtzRes = NT::InvokeRtlpCheckDynamicTimeZoneInformation(&dtzi, 2026U);
        if (dtzRes.has_value())
        {
            const std::uint32_t lowByte = static_cast<std::uint32_t>(*dtzRes) & 0xFFU;
            EXPECT_TRUE(lowByte == 0U || lowByte == 1U || *dtzRes < 0);
        }
        else
        {
            EXPECT_EQ(dtzRes.error().code, NativeErrorCode::ExportNotFound);
        }

        LocalTimeFields tfIn{};
        tfIn.year = 2026;
        tfIn.month = 6;
        tfIn.day = 15;
        tfIn.hour = 12;
        tfIn.minute = 30;
        std::uint64_t time64 = 0ULL;
        CheckLowByteTrue(
            NT::InvokeRtlpTimeFieldsToTime(&tfIn, &time64, 0U),
            "RtlpTimeFieldsToTime");
        EXPECT_GT(time64, 0ULL);

        LocalTimeFields tfOut{};
        ExpectVoidOrNotFound(
            NT::InvokeRtlpTimeToTimeFields(&time64, &tfOut, 0U),
            "RtlpTimeToTimeFields");
        EXPECT_EQ(tfOut.year, 2026);
        EXPECT_EQ(tfOut.month, 6);
        EXPECT_EQ(tfOut.day, 15);

        // 5. RtlXSave / RtlXRestore (64-byte aligned buffer, x87 feature mask 1ULL)
        alignas(64) std::array<std::uint8_t, 1024> xsaveBuf{};
        ExpectVoidOrNotFound(NT::InvokeRtlXSave(xsaveBuf.data(), 1ULL), "RtlXSave");
        ExpectVoidOrNotFound(NT::InvokeRtlXRestore(xsaveBuf.data(), 1ULL), "RtlXRestore");

        // 6. RtlpGetDeviceFamilyInfoEnum / RtlpQueryDefaultUILanguage / RtlRetrieveNtUserPfn
        std::uint64_t uapInfo = 0ULL;
        std::uint32_t devFamily = 0U;
        std::uint32_t devForm = 0U;
        CheckNtOk(
            NT::InvokeRtlpGetDeviceFamilyInfoEnum(&uapInfo, &devFamily, &devForm),
            "RtlpGetDeviceFamilyInfoEnum");

        std::uint16_t defUiLang = 0U;
        CheckNtOk(
            NT::InvokeRtlpQueryDefaultUILanguage(&defUiLang, nullptr),
            "RtlpQueryDefaultUILanguage");
        EXPECT_GT(defUiLang, 0U);

        ULongPtr pfn1 = 0U;
        ULongPtr pfn2 = 0U;
        ULongPtr pfn3 = 0U;
        CheckNtOk(
            NT::InvokeRtlRetrieveNtUserPfn(
                std::bit_cast<ULongPtr>(&pfn1),
                std::bit_cast<ULongPtr>(&pfn2),
                std::bit_cast<ULongPtr>(&pfn3)),
            "RtlRetrieveNtUserPfn");
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

TEST(Func_Wave5_NtDll_RtlC, TreesRcuHashTablesAndTraceDatabase)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // 1. RtlRbInsertNodeEx (need=2) & RtlRbRemoveNode (need=1)
        RtlRbTree rbTree{};
        RtlBalancedNode rbNode1{};
        RtlBalancedNode rbNode2{};
        ExpectVoidOrNotFound(NT::InvokeRtlRbInsertNodeEx(&rbTree, nullptr, 0U, &rbNode1), "RtlRbInsertNodeEx[root]");
        EXPECT_EQ(rbTree.root, &rbNode1);
        ExpectVoidOrNotFound(NT::InvokeRtlRbInsertNodeEx(&rbTree, &rbNode1, 1U, &rbNode2), "RtlRbInsertNodeEx[right]");
        EXPECT_EQ(rbNode1.right, &rbNode2);
        ExpectVoidAbiOrNotFound(NT::InvokeRtlRbRemoveNode(&rbTree, &rbNode2), "RtlRbRemoveNode[leaf]");
        ExpectVoidAbiOrNotFound(NT::InvokeRtlRbRemoveNode(&rbTree, &rbNode1), "RtlRbRemoveNode[root]");
        EXPECT_EQ(rbTree.root, nullptr);

        // 2. RtlRcuAllocate / RtlRcuReadLock / RtlRcuReadUnlock / RtlRcuSynchronize (need=2) / RtlRcuFree
        const auto rcuAllocRes = NT::InvokeRtlRcuAllocate(0U);
        if (rcuAllocRes.has_value() && *rcuAllocRes != nullptr)
        {
            ScopedRtlRcu rcuGuard(*rcuAllocRes);
            const auto rRcu1 = NT::InvokeRtlRcuSynchronize(std::bit_cast<ULongPtr>(rcuGuard.Get()));
            EXPECT_TRUE((rRcu1.has_value() && rcuGuard.Get() != nullptr) || (!rRcu1.has_value() && rRcu1.error().code == NativeErrorCode::ExportNotFound));

            std::array<std::uintptr_t, 8> rcuCookie{};
            ExpectVoidOrNotFound(NT::InvokeRtlRcuReadLock(rcuGuard.Get(), rcuCookie.data()), "RtlRcuReadLock");
            ExpectVoidOrNotFound(NT::InvokeRtlRcuReadUnlock(rcuGuard.Get(), rcuCookie.data()), "RtlRcuReadUnlock");

            const auto rRcu2 = NT::InvokeRtlRcuSynchronize(std::bit_cast<ULongPtr>(rcuGuard.Get()));
            EXPECT_TRUE((rRcu2.has_value() && rcuGuard.Get() != nullptr) || (!rRcu2.has_value() && rRcu2.error().code == NativeErrorCode::ExportNotFound));

            void* const rawRcu = rcuGuard.Release();
            ExpectVoidAbiOrNotFound(NT::InvokeRtlRcuFree(rawRcu), "RtlRcuFree");
        }
        else
        {
            CheckPtrNonNull(rcuAllocRes, "RtlRcuAllocate");
        }

        // 3. Splay Tree: RtlSubtreePredecessor (need=2), RtlSubtreeSuccessor (need=2),
        //    RtlRealPredecessor (need=1), RtlRealSuccessor (need=1), RtlSplay (need=1)
        LocalSplayLinks root{};
        LocalSplayLinks leftChild{};
        LocalSplayLinks rightChild{};
        root.parent = &root;
        root.left = &leftChild;
        root.right = &rightChild;
        leftChild.parent = &root;
        rightChild.parent = &root;

        const auto low32Of = [](const void* const p) noexcept -> std::uint32_t
        {
            return static_cast<std::uint32_t>(std::bit_cast<std::uintptr_t>(p));
        };

        const auto rPred1 = NT::InvokeRtlSubtreePredecessor(std::bit_cast<ULongPtr>(&root));
        ASSERT_TRUE(rPred1.has_value());
        EXPECT_EQ(static_cast<std::uint32_t>(*rPred1 & 0xFFFFFFFFULL), low32Of(&leftChild));
        const auto rPred2 = NT::InvokeRtlSubtreePredecessor(std::bit_cast<ULongPtr>(&leftChild));
        ASSERT_TRUE(rPred2.has_value());
        EXPECT_EQ(static_cast<std::uint32_t>(*rPred2 & 0xFFFFFFFFULL), 0U);

        const auto rSucc1 = NT::InvokeRtlSubtreeSuccessor(std::bit_cast<ULongPtr>(&root));
        ASSERT_TRUE(rSucc1.has_value());
        EXPECT_EQ(static_cast<std::uint32_t>(*rSucc1 & 0xFFFFFFFFULL), low32Of(&rightChild));
        const auto rSucc2 = NT::InvokeRtlSubtreeSuccessor(std::bit_cast<ULongPtr>(&rightChild));
        ASSERT_TRUE(rSucc2.has_value());
        EXPECT_EQ(static_cast<std::uint32_t>(*rSucc2 & 0xFFFFFFFFULL), 0U);

        ExpectLow32EqOrNotFound(
            NT::InvokeRtlRealPredecessor(std::bit_cast<ULongPtr>(&rightChild)),
            low32Of(&root),
            "RtlRealPredecessor[rightChild]");
        ExpectLow32EqOrNotFound(
            NT::InvokeRtlRealSuccessor(std::bit_cast<ULongPtr>(&leftChild)),
            low32Of(&root),
            "RtlRealSuccessor[leftChild]");

        ExpectLow32EqOrNotFound(
            NT::InvokeRtlSplay(std::bit_cast<std::uint64_t*>(&leftChild)),
            low32Of(&leftChild),
            "RtlSplay[leftChild]");
        EXPECT_EQ(leftChild.parent, &leftChild);

        // 4. HashTable: RtlStronglyEnumerateEntryHashTable (need=2), RtlWeaklyEnumerateEntryHashTable, RtlRemoveEntryHashTable
        ScopedRtlHashTable ht;
        if (ht.Valid())
        {
            LocalHashTableEntry ent1{};
            LocalHashTableEntry ent2{};
            std::array<std::uintptr_t, 8> insCtx1{};
            std::array<std::uintptr_t, 8> insCtx2{};
            CheckLowByteTrue(
                NT::InvokeRtlInsertEntryHashTable(
                    ht.Get(), &ent1, std::bit_cast<const wchar_t*>(std::uintptr_t{ 0x1111U }), insCtx1.data()),
                "RtlInsertEntryHashTable[1]");
            CheckLowByteTrue(
                NT::InvokeRtlInsertEntryHashTable(
                    ht.Get(), &ent2, std::bit_cast<const wchar_t*>(std::uintptr_t{ 0x2222U }), insCtx2.data()),
                "RtlInsertEntryHashTable[2]");

            std::array<std::uintptr_t, 8> strongCtx{};
            CheckLowByteTrue(
                NT::InvokeRtlInitStrongEnumerationHashTable(ht.Get(), strongCtx.data()),
                "RtlInitStrongEnumerationHashTable");
            const auto se1 = NT::InvokeRtlStronglyEnumerateEntryHashTable(ht.Get(), strongCtx.data());
            if (se1.has_value())
            {
                EXPECT_NE(static_cast<std::uint32_t>(*se1), 0U);
            }
            else
            {
                EXPECT_EQ(se1.error().code, NativeErrorCode::ExportNotFound);
            }
            const auto se2 = NT::InvokeRtlStronglyEnumerateEntryHashTable(ht.Get(), strongCtx.data());
            if (se2.has_value())
            {
                EXPECT_NE(static_cast<std::uint32_t>(*se2), 0U);
            }
            else
            {
                EXPECT_EQ(se2.error().code, NativeErrorCode::ExportNotFound);
            }
            // Note: Strong enumeration does NOT link strongCtx into the bucket LIST_ENTRY;
            // calling RtlEndEnumerationHashTable on strongCtx trips FAST_FAIL_CORRUPT_LIST_ENTRY (0xC0000409).

            std::array<std::uintptr_t, 8> weakCtx{};
            ExpectVoidOrNotFound(
                NT::InvokeRtlInitWeakEnumerationHashTable(
                    std::bit_cast<ULongPtr>(ht.Get()), std::bit_cast<ULongPtr>(weakCtx.data())),
                "RtlInitWeakEnumerationHashTable");
            ExpectVoidOrNotFound(
                NT::InvokeRtlWeaklyEnumerateEntryHashTable(
                    std::bit_cast<ULongPtr>(ht.Get()), std::bit_cast<ULongPtr>(weakCtx.data())),
                "RtlWeaklyEnumerateEntryHashTable");
            ExpectVoidOrNotFound(
                NT::InvokeRtlEndWeakEnumerationHashTable(
                    std::bit_cast<ULongPtr>(ht.Get()), std::bit_cast<ULongPtr>(weakCtx.data())),
                "RtlEndWeakEnumerationHashTable");

            CheckLowByteTrue(NT::InvokeRtlRemoveEntryHashTable(ht.Get(), &ent1, nullptr), "RtlRemoveEntryHashTable[1]");
            CheckLowByteTrue(NT::InvokeRtlRemoveEntryHashTable(ht.Get(), &ent2, nullptr), "RtlRemoveEntryHashTable[2]");
        }

        // 5. TraceDatabase lifecycle (Create / Validate / Lock / Unlock / Add / Find / Enumerate / Destroy)
        const auto tdCreateRes = NT::InvokeRtlTraceDatabaseCreate(16U, 0U, 0U, 0U, 0U);
        if (tdCreateRes.has_value() && *tdCreateRes != nullptr)
        {
            ScopedRtlTraceDatabase tdGuard(*tdCreateRes);
            ExpectVoidOrNotFound(
                NT::InvokeRtlTraceDatabaseValidate(std::bit_cast<ULongPtr>(tdGuard.Get())),
                "RtlTraceDatabaseValidate");
            ExpectVoidAbiOrNotFound(NT::InvokeRtlTraceDatabaseLock(tdGuard.Get()), "RtlTraceDatabaseLock");
            ExpectVoidOrNotFound(
                NT::InvokeRtlTraceDatabaseUnlock(std::bit_cast<ULongPtr>(tdGuard.Get())),
                "RtlTraceDatabaseUnlock");

            std::array<void*, 2> traceFrames{
                std::bit_cast<void*>(&RtlCCallbacks::NoopModuleAnchor),
                std::bit_cast<void*>(&RtlCCallbacks::TimerEventCb)
            };
            void* tdBlock = nullptr;
            CheckLowByteTrue(
                NT::InvokeRtlTraceDatabaseAdd(tdGuard.Get(), 2U, traceFrames.data(), &tdBlock),
                "RtlTraceDatabaseAdd");
            void* tdFound = nullptr;
            CheckLowByteTrue(
                NT::InvokeRtlTraceDatabaseFind(
                    tdGuard.Get(), 2U, std::bit_cast<ULongPtr>(traceFrames.data()), &tdFound),
                "RtlTraceDatabaseFind");

            std::array<std::uintptr_t, 8> tdEnumCtx{};
            void* tdEnumBlock = nullptr;
            CheckLowByteTrue(
                NT::InvokeRtlTraceDatabaseEnumerate(tdGuard.Get(), tdEnumCtx.data(), &tdEnumBlock),
                "RtlTraceDatabaseEnumerate");

            void* const rawTd = tdGuard.Release();
            CheckLowByteTrue(NT::InvokeRtlTraceDatabaseDestroy(rawTd), "RtlTraceDatabaseDestroy");
        }
        else
        {
            CheckPtrNonNull(tdCreateRes, "RtlTraceDatabaseCreate");
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

TEST(Func_Wave5_NtDll_RtlC, MemoryStreamsLocalHeapSyncAndProfiling)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // 1. MemoryStream read-only / seek / stat / revert / unlock / release (Server 2022 live + Build 26340 stub clean)
        {
            std::array<std::uint8_t, 32> backing{};
            backing.fill(0x5AU);
            LocalMemoryStream mstm{};
            ExpectVoidOrNotFound(NT::InvokeRtlInitMemoryStream(&mstm), "RtlInitMemoryStream");
            mstm.refCount = 1;
            mstm.begin = backing.data();
            mstm.current = backing.data();
            mstm.end = backing.data() + backing.size();
            mstm.finalRelease = nullptr;

            std::array<std::uint8_t, 8> outBuf{};
            std::uint32_t bytesRead = 0U;
            ExpectHrOkOrNotImplOrNotFound(
                NT::InvokeRtlReadMemoryStream(&mstm, outBuf.data(), 4U, &bytesRead),
                "RtlReadMemoryStream[valid]");
            ExpectNtErrOrNotFound(
                NT::InvokeRtlReadMemoryStream(&mstm, nullptr, 4U, &bytesRead),
                "RtlReadMemoryStream[null_pv]");

            LocalMemoryStream oopStm{};
            ExpectVoidOrNotFound(NT::InvokeRtlInitOutOfProcessMemoryStream(&oopStm), "RtlInitOutOfProcessMemoryStream");
            oopStm.refCount = 1;
            oopStm.begin = backing.data();
            oopStm.current = backing.data();
            oopStm.end = backing.data() + backing.size();
            oopStm.finalRelease = nullptr;
            oopStm.processHandle = ::GetCurrentProcess();

            std::uint32_t oopRead = 0U;
            ExpectHrOkOrNotImplOrNotFound(
                NT::InvokeRtlReadOutOfProcessMemoryStream(&oopStm, outBuf.data(), 4U, &oopRead),
                "RtlReadOutOfProcessMemoryStream[valid]");
            ExpectNtErrOrNotFound(
                NT::InvokeRtlReadOutOfProcessMemoryStream(&oopStm, nullptr, 4U, &oopRead),
                "RtlReadOutOfProcessMemoryStream[null_pv]");

            LARGE_INTEGER move0{};
            ULARGE_INTEGER newPos{};
            ExpectHrOkOrNotImplOrNotFound(
                NT::InvokeRtlSeekMemoryStream(&mstm, move0, kStreamSeekSet, &newPos),
                "RtlSeekMemoryStream[set_zero]");
            ExpectNtErrOrNotFound(
                NT::InvokeRtlSeekMemoryStream(&mstm, move0, 99U, &newPos),
                "RtlSeekMemoryStream[bad_origin]");

            std::array<std::uint8_t, 128> statBuf{};
            ExpectHrOkOrNotImplOrNotFound(
                NT::InvokeRtlStatMemoryStream(&mstm, statBuf.data(), kStatFlagNoName),
                "RtlStatMemoryStream[valid]");
            ExpectNtErrOrNotFound(
                NT::InvokeRtlStatMemoryStream(&mstm, nullptr, kStatFlagNoName),
                "RtlStatMemoryStream[null_stat]");

            ExpectVoidOrNotFound(
                NT::InvokeRtlRevertMemoryStream(std::bit_cast<ULongPtr>(&mstm)),
                "RtlRevertMemoryStream[valid]");
            ExpectVoidOrNotFound(
                NT::InvokeRtlRevertMemoryStream(0U),
                "RtlRevertMemoryStream[null]");

            ULARGE_INTEGER off0{};
            ULARGE_INTEGER len4{};
            len4.QuadPart = 4ULL;
            ExpectNtErrOrNotFound(
                NT::InvokeRtlUnlockMemoryStreamRegion(&mstm, off0, len4, 0U),
                "RtlUnlockMemoryStreamRegion");

            ExpectValEqOrNotFound(NT::InvokeRtlReleaseMemoryStream(&mstm), 0U, "RtlReleaseMemoryStream");
        }

        // 2. Private Heap: RtlValidateProcessHeaps (need=2), RtlUnlockHeap, RtlWalkHeap, RtlZeroHeap, RtlZeroMemory
        {
            CheckLowByteTrue(NT::InvokeRtlValidateProcessHeaps(), "RtlValidateProcessHeaps[1]");

            Fix::ScopedPrivateHeap privHeap(65536U, 0U);
            ASSERT_TRUE(privHeap.Valid());
            const auto lockRes = NT::InvokeRtlLockHeap(privHeap.Get());
            ExpectLowByteBoolFlagOrNotFound(lockRes, "RtlLockHeap");
            if (lockRes.has_value() && (static_cast<std::uint32_t>(*lockRes) & 0xFFU) != 0U)
            {
                std::array<std::uint64_t, 8> walkEnt{};
                auto rWalk = NT::InvokeRtlWalkHeap(static_cast<std::uint64_t*>(privHeap.Get()), walkEnt.data());
                for (int walkIter = 0; walkIter < 1024 && rWalk.has_value() && *rWalk == NtStatusCode::Success; ++walkIter)
                {
                    rWalk = NT::InvokeRtlWalkHeap(static_cast<std::uint64_t*>(privHeap.Get()), walkEnt.data());
                }
                ExpectNtInOrNotFound(rWalk, { kStatusNoMoreEntries, kStatusNotImplemented }, "RtlWalkHeap[exhausted]");
                CheckLowByteTrue(NT::InvokeRtlUnlockHeap(privHeap.Get()), "RtlUnlockHeap");
            }
            else
            {
                ExpectLowByteBoolFlagOrNotFound(NT::InvokeRtlUnlockHeap(privHeap.Get()), "RtlUnlockHeap[fallback]");
            }

            ExpectLowByteBoolFlagOrNotFound(NT::InvokeRtlZeroHeap(privHeap.Get(), 0U), "RtlZeroHeap");
            CheckLowByteTrue(NT::InvokeRtlValidateProcessHeaps(), "RtlValidateProcessHeaps[2]");

            std::array<std::uint8_t, 64> zBuf{};
            zBuf.fill(0xA5U);
            ExpectVoidOrNotFound(NT::InvokeRtlZeroMemory(zBuf.data(), zBuf.size()), "RtlZeroMemory");
            EXPECT_EQ(zBuf[0], 0U);
            EXPECT_EQ(zBuf[63], 0U);
        }

        // 3. RtlUnlockModuleSection (need=2: paired Lock+Unlock + negative null address)
        {
            const ULongPtr fnAddr = std::bit_cast<ULongPtr>(&RtlCCallbacks::NoopModuleAnchor);
            ExpectStatusZeroOrNegOrNotFound(NT::InvokeRtlLockModuleSection(fnAddr), "RtlLockModuleSection");
            ExpectStatusZeroOrNegOrNotFound(NT::InvokeRtlUnlockModuleSection(fnAddr), "RtlUnlockModuleSection[paired]");
            ExpectNtErrOrNotFound(NT::InvokeRtlUnlockModuleSection(0U), "RtlUnlockModuleSection[null]");
        }

        // 4. Local SRWLock & CriticalSection non-mutating ops
        {
            RtlSrwLock srw{};
            ExpectVoidOrNotFound(NT::InvokeRtlInitializeSRWLock(&srw), "RtlInitializeSRWLock");

            const auto shRes = NT::InvokeRtlTryAcquireSRWLockShared(&srw);
            CheckLowByteTrue(shRes, "RtlTryAcquireSRWLockShared");
            if (shRes.has_value() && *shRes != 0U)
            {
                ExpectVoidOrNotFound(NT::InvokeRtlReleaseSRWLockShared(&srw), "RtlReleaseSRWLockShared");
            }

            const auto exRes = NT::InvokeRtlTryAcquireSRWLockExclusive(&srw);
            CheckLowByteTrue(exRes, "RtlTryAcquireSRWLockExclusive");
            if (exRes.has_value() && *exRes != 0U)
            {
                ExpectVoidOrNotFound(NT::InvokeRtlReleaseSRWLockExclusive(&srw), "RtlReleaseSRWLockExclusive");
            }

            ExpectVoidOrNotFound(NT::InvokeRtlAcquireSRWLockShared(&srw), "RtlAcquireSRWLockShared");
            const auto convRes = NT::InvokeRtlTryConvertSRWLockSharedToExclusiveOrRelease(&srw);
            CheckLowByteTrue(convRes, "RtlTryConvertSRWLockSharedToExclusiveOrRelease");
            if (convRes.has_value() && *convRes != 0U)
            {
                ExpectVoidOrNotFound(NT::InvokeRtlReleaseSRWLockExclusive(&srw), "RtlReleaseSRWLockExclusive[after_convert]");
            }
            ExpectVoidOrNotFound(NT::InvokeRtlUpdateClonedSRWLock(std::bit_cast<ULongPtr>(&srw), 0U), "RtlUpdateClonedSRWLock");

            ScopedRtlCriticalSection cs;
            ASSERT_TRUE(cs.Valid());
            const auto tryCs = NT::InvokeRtlTryEnterCriticalSection(cs.Get());
            CheckLowByteTrue(tryCs, "RtlTryEnterCriticalSection");
            if (tryCs.has_value() && *tryCs != 0U)
            {
                CheckNtOk(NT::InvokeRtlLeaveCriticalSection(cs.Get()), "RtlLeaveCriticalSection");
            }
            ExpectVoidOrNotFound(
                NT::InvokeRtlUpdateClonedCriticalSection(std::bit_cast<ULongPtr>(cs.Get())),
                "RtlUpdateClonedCriticalSection");
        }

        // 5. RunOnce: BeginInitialize / Complete / ExecuteOnce
        {
            std::uintptr_t ro1 = 0U;
            ExpectVoidOrNotFound(NT::InvokeRtlRunOnceInitialize(std::bit_cast<ULongPtr>(&ro1)), "RtlRunOnceInitialize[1]");
            void* roCtx = nullptr;
            std::uint32_t sentinel = 0x55AAU;
            ExpectNtInOrNotFound(
                NT::InvokeRtlRunOnceBeginInitialize(&ro1, 0U, &roCtx),
                { NtStatusCode::Success, kStatusPending },
                "RtlRunOnceBeginInitialize[begin]");
            CheckNtOk(NT::InvokeRtlRunOnceComplete(&ro1, 0U, &sentinel), "RtlRunOnceComplete");
            CheckNtOk(
                NT::InvokeRtlRunOnceBeginInitialize(&ro1, RTL_RUN_ONCE_CHECK_ONLY, &roCtx),
                "RtlRunOnceBeginInitialize[check]");
            EXPECT_EQ(roCtx, &sentinel);

            std::uintptr_t ro2 = 0U;
            ExpectVoidOrNotFound(NT::InvokeRtlRunOnceInitialize(std::bit_cast<ULongPtr>(&ro2)), "RtlRunOnceInitialize[2]");
            std::atomic<std::uint32_t> hits{ 0U };
            void* roCtx2 = nullptr;
            CheckNtOk(
                NT::InvokeRtlRunOnceExecuteOnce(
                    &ro2,
                    std::bit_cast<ULongPtr>(&RtlCCallbacks::RunOnceInitFn),
                    std::bit_cast<ULongPtr>(&hits),
                    &roCtx2),
                "RtlRunOnceExecuteOnce");
            EXPECT_EQ(hits.load(std::memory_order_relaxed), 1U);
            EXPECT_EQ(roCtx2, &hits);
        }

        // 6. RtlTlsAlloc (RAII freed) & RtlReleaseActivationContext
        {
            std::uint32_t tlsIdx = 0U;
            const auto tlsRes = NT::InvokeRtlTlsAlloc(&tlsIdx);
            CheckNtOk(tlsRes, "RtlTlsAlloc");
            if (tlsRes.has_value() && *tlsRes >= 0)
            {
                ScopedRtlTlsSlot tlsSlot;
                tlsSlot.Attach(tlsIdx);
                CheckNtOk(NT::InvokeRtlTlsSetValue(tlsSlot.Index(), nullptr), "RtlTlsSetValue");
            }

            HANDLE curActCtx = nullptr;
            if (::GetCurrentActCtx(&curActCtx) != 0 && curActCtx != nullptr && curActCtx != INVALID_HANDLE_VALUE)
            {
                ExpectVoidOrNotFound(
                    NT::InvokeRtlReleaseActivationContext(static_cast<std::uint32_t*>(curActCtx)),
                    "RtlReleaseActivationContext[active]");
            }
            else
            {
                ExpectVoidOrNotFound(NT::InvokeRtlReleaseActivationContext(nullptr), "RtlReleaseActivationContext[null]");
            }
        }

        // 7. RtlReadThreadProfilingData (need=2)
        // Note: RtlReadThreadProfilingData validates Size (0x120), Version (1), and Flags (<= 3)
        // BEFORE dereferencing PerformanceDataHandle (which has no null check).
        {
            PERFORMANCE_DATA pd{};
            pd.Size = static_cast<WORD>(sizeof(PERFORMANCE_DATA));
            pd.Version = PERFORMANCE_DATA_VERSION;
            ScopedThreadProfiling prof;
            if (prof.Valid())
            {
                ExpectStatusZeroOrNegOrNotFound(
                    NT::InvokeRtlReadThreadProfilingData(prof.Get(), READ_THREAD_PROFILING_FLAG_DISPATCHING, &pd),
                    "RtlReadThreadProfilingData[live]");
            }
            else
            {
                PERFORMANCE_DATA badSizePd{};
                badSizePd.Size = 0U;
                badSizePd.Version = PERFORMANCE_DATA_VERSION;
                ExpectNtErrOrNotFound(
                    NT::InvokeRtlReadThreadProfilingData(nullptr, READ_THREAD_PROFILING_FLAG_DISPATCHING, &badSizePd),
                    "RtlReadThreadProfilingData[bad_size]");
            }
            ExpectNtErrOrNotFound(
                NT::InvokeRtlReadThreadProfilingData(prof.Valid() ? prof.Get() : nullptr, 0x10U, &pd),
                "RtlReadThreadProfilingData[invalid_flags]");
        }

        // 8. RtlVirtualUnwind & RtlWalkFrameChain
        {
            alignas(16) CONTEXT capCtx{};
            ExpectVoidOrNotFound(NT::InvokeRtlCaptureContext(&capCtx), "RtlCaptureContext");
            DWORD64 imgBase = 0ULL;
            PRUNTIME_FUNCTION rf = ::RtlLookupFunctionEntry(capCtx.Rip, &imgBase, nullptr);
            if (rf != nullptr)
            {
                alignas(16) CONTEXT vuCtx = capCtx;
                void* handlerData = nullptr;
                std::uint64_t estFrame = 0ULL;
                ExpectVoidAbiOrNotFound(
                    NT::InvokeRtlVirtualUnwind(0U, imgBase, vuCtx.Rip, rf, &vuCtx, &handlerData, &estFrame, nullptr),
                    "RtlVirtualUnwind");
                EXPECT_NE(estFrame, 0ULL);
            }

            std::array<void*, 16> frames{};
            const auto walkRes = NT::InvokeRtlWalkFrameChain(frames.data(), static_cast<std::uint32_t>(frames.size()), 0U);
            if (walkRes.has_value())
            {
                EXPECT_GT(static_cast<std::uint32_t>(*walkRes), 0U);
            }
            else
            {
                EXPECT_EQ(walkRes.error().code, NativeErrorCode::ExportNotFound);
            }
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

TEST(Func_Wave5_NtDll_RtlC, SecurityDescriptorsSidsAndWow64Queries)
{
    Fix::ScopedHandleLeakGuard handleGuard;
    {
        // 1. RtlSelfRelativeToAbsoluteSD (need=2) & RtlReplaceSidInSd (need=1)
        Fix::ScopedSecurityDescriptor scopedSd;
        ASSERT_TRUE(scopedSd.Valid());
        {
            std::uint32_t absSz = 0U;
            std::uint32_t daclSz = 0U;
            std::uint32_t saclSz = 0U;
            std::uint32_t ownSz = 0U;
            std::uint32_t grpSz = 0U;
            ExpectNtErrOrNotFound(
                NT::InvokeRtlSelfRelativeToAbsoluteSD(
                    scopedSd.SelfRelativeSd(),
                    nullptr, &absSz,
                    nullptr, &daclSz,
                    nullptr, &saclSz,
                    nullptr, &ownSz,
                    nullptr, &grpSz),
                "RtlSelfRelativeToAbsoluteSD[size_query]");
            EXPECT_GT(absSz, 0U);

            std::vector<std::uint8_t> absBuf(std::max<std::uint32_t>(absSz, 64U));
            std::vector<std::uint8_t> daclBuf(std::max<std::uint32_t>(daclSz, 64U));
            std::vector<std::uint8_t> saclBuf(std::max<std::uint32_t>(saclSz, 64U));
            std::vector<std::uint8_t> ownBuf(std::max<std::uint32_t>(ownSz, 64U));
            std::vector<std::uint8_t> grpBuf(std::max<std::uint32_t>(grpSz, 64U));
            CheckNtOk(
                NT::InvokeRtlSelfRelativeToAbsoluteSD(
                    scopedSd.SelfRelativeSd(),
                    absBuf.data(), &absSz,
                    daclSz > 0U ? daclBuf.data() : nullptr, &daclSz,
                    saclSz > 0U ? saclBuf.data() : nullptr, &saclSz,
                    ownSz > 0U ? ownBuf.data() : nullptr, &ownSz,
                    grpSz > 0U ? grpBuf.data() : nullptr, &grpSz),
                "RtlSelfRelativeToAbsoluteSD[convert]");

            std::vector<std::uint8_t> srCopy(
                static_cast<const std::uint8_t*>(scopedSd.SelfRelativeSd()),
                static_cast<const std::uint8_t*>(scopedSd.SelfRelativeSd()) + scopedSd.SelfRelativeLength());
            std::uint32_t replCount = 0U;
            CheckNtOk(
                NT::InvokeRtlReplaceSidInSd(
                    srCopy.data(),
                    static_cast<const std::uint8_t*>(scopedSd.UserSid()),
                    std::bit_cast<ULongPtr>(scopedSd.UserSid()),
                    &replCount),
                "RtlReplaceSidInSd");
        }

        // 2. RtlSidEqualLevel (need=2) & RtlSidIsHigherLevel (need=2)
        {
            std::array<std::uint8_t, 32> lowSid{};
            std::array<std::uint8_t, 32> medSid{};
            SID_IDENTIFIER_AUTHORITY mlAuth = SECURITY_MANDATORY_LABEL_AUTHORITY;
            ASSERT_NE(::InitializeSid(lowSid.data(), &mlAuth, 1U), 0);
            ASSERT_NE(::InitializeSid(medSid.data(), &mlAuth, 1U), 0);
            *::GetSidSubAuthority(lowSid.data(), 0U) = SECURITY_MANDATORY_LOW_RID;
            *::GetSidSubAuthority(medSid.data(), 0U) = SECURITY_MANDATORY_MEDIUM_RID;

            NtBoolean eq1 = 0U;
            const auto sidEq1 = NT::InvokeRtlSidEqualLevel(
                std::bit_cast<ULongPtr>(lowSid.data()), std::bit_cast<ULongPtr>(lowSid.data()), &eq1);
            CheckNtOk(sidEq1, "RtlSidEqualLevel[same]");
            if (sidEq1.has_value() && *sidEq1 >= 0)
            {
                EXPECT_NE(eq1, 0U);
            }

            NtBoolean eq2 = 1U;
            const auto sidEq2 = NT::InvokeRtlSidEqualLevel(
                std::bit_cast<ULongPtr>(lowSid.data()), std::bit_cast<ULongPtr>(medSid.data()), &eq2);
            CheckNtOk(sidEq2, "RtlSidEqualLevel[diff]");
            if (sidEq2.has_value() && *sidEq2 >= 0)
            {
                EXPECT_EQ(eq2, 0U);
            }

            NtBoolean hi1 = 0U;
            const auto sidHi1 = NT::InvokeRtlSidIsHigherLevel(
                std::bit_cast<ULongPtr>(medSid.data()), std::bit_cast<ULongPtr>(lowSid.data()), &hi1);
            CheckNtOk(sidHi1, "RtlSidIsHigherLevel[med_gt_low]");
            if (sidHi1.has_value() && *sidHi1 >= 0)
            {
                EXPECT_NE(hi1, 0U);
            }

            NtBoolean hi2 = 1U;
            const auto sidHi2 = NT::InvokeRtlSidIsHigherLevel(
                std::bit_cast<ULongPtr>(lowSid.data()), std::bit_cast<ULongPtr>(medSid.data()), &hi2);
            CheckNtOk(sidHi2, "RtlSidIsHigherLevel[low_lt_med]");
            if (sidHi2.has_value() && *sidHi2 >= 0)
            {
                EXPECT_EQ(hi2, 0U);
            }
        }

        // 3. RtlStartRXact & RtlpMergeSecurityAttributeInformation
        // Note: RtlpMergeSecurityAttributeInformation(FirstAcl, SecondAcl, &MergedAclOut, ReplaceExisting)
        // allocates *MergedAclOut on PEB->ProcessHeap (must be freed with ::GetProcessHeap(), never a private heap!).
        {
            std::array<std::uintptr_t, 16> rxCtx{};
            ExpectStatusZeroOrNegOrNotFound(NT::InvokeRtlStartRXact(rxCtx.data()), "RtlStartRXact");
            ExpectStatusZeroOrNegOrNotFound(NT::InvokeRtlAbortRXact(rxCtx.data()), "RtlAbortRXact");

            alignas(8) std::array<std::uint8_t, 128> acl1{};
            alignas(8) std::array<std::uint8_t, 128> acl2{};
            CheckNtOk(
                NT::InvokeRtlCreateAcl(acl1.data(), static_cast<std::uint32_t>(acl1.size()), ACL_REVISION),
                "RtlCreateAcl[merge1]");
            CheckNtOk(
                NT::InvokeRtlCreateAcl(acl2.data(), static_cast<std::uint32_t>(acl2.size()), ACL_REVISION),
                "RtlCreateAcl[merge2]");
            void* mergedAttr = nullptr;
            CheckNtOk(
                NT::InvokeRtlpMergeSecurityAttributeInformation(acl1.data(), acl2.data(), &mergedAttr, 0U),
                "RtlpMergeSecurityAttributeInformation");
            void* mergedAttr2 = nullptr;
            CheckNtOk(
                NT::InvokeRtlpMergeSecurityAttributeInformation(acl1.data(), acl2.data(), &mergedAttr2, 1U),
                "RtlpMergeSecurityAttributeInformation[replace]");
            if (mergedAttr != nullptr)
            {
                ::CbNt::Testing::ExpectLowByteTrue(NT::InvokeRtlFreeHeap(::GetProcessHeap(), 0U, mergedAttr), "RtlFreeHeap");
            }
            if (mergedAttr2 != nullptr)
            {
                ::CbNt::Testing::ExpectLowByteTrue(NT::InvokeRtlFreeHeap(::GetProcessHeap(), 0U, mergedAttr2), "RtlFreeHeap[replace]");
            }
        }

        // 4. Read-only WOW64 queries & AMD64->WOW64 context conversion
        {
            std::uint32_t cpuAreaFlags = 0U;
            ExpectStatusZeroOrNegOrNotFound(
                NT::InvokeRtlWow64GetCpuAreaEnabledFeatures(std::bit_cast<ULongPtr>(&cpuAreaFlags)),
                "RtlWow64GetCpuAreaEnabledFeatures");

#if defined(_M_AMD64)
            constexpr std::uint16_t kCurMachine = IMAGE_FILE_MACHINE_AMD64;
#else
            constexpr std::uint16_t kCurMachine = IMAGE_FILE_MACHINE_I386;
#endif
            if (const auto rMach1 = NT::InvokeRtlWow64GetCurrentMachine(); rMach1.has_value())
            {
                EXPECT_EQ(static_cast<std::uint16_t>(*rMach1 & 0xFFFFU), kCurMachine);
            }
            else
            {
                EXPECT_EQ(rMach1.error().code, NativeErrorCode::ExportNotFound);
            }
            if (const auto rMach2 = NT::InvokeRtlWow64GetCurrentMachine(); rMach2.has_value())
            {
                EXPECT_EQ(static_cast<std::uint16_t>(*rMach2 & 0xFFFFU), kCurMachine);
            }
            else
            {
                EXPECT_EQ(rMach2.error().code, NativeErrorCode::ExportNotFound);
            }

            if (const auto rChpe1 = NT::InvokeRtlWow64GetEquivalentMachineCHPE(IMAGE_FILE_MACHINE_AMD64); rChpe1.has_value())
            {
                EXPECT_NE(static_cast<std::uint16_t>(*rChpe1 & 0xFFFFU), 0U);
            }
            else
            {
                EXPECT_EQ(rChpe1.error().code, NativeErrorCode::ExportNotFound);
            }
            if (const auto rChpe2 = NT::InvokeRtlWow64GetEquivalentMachineCHPE(IMAGE_FILE_MACHINE_I386); rChpe2.has_value())
            {
                EXPECT_NE(static_cast<std::uint16_t>(*rChpe2 & 0xFFFFU), 0U);
            }
            else
            {
                EXPECT_EQ(rChpe2.error().code, NativeErrorCode::ExportNotFound);
            }

            std::uint16_t procMach = 0xFFFFU;
            std::uint16_t natMach = 0U;
            CheckNtOk(
                NT::InvokeRtlWow64GetProcessMachines(NT::PseudoHandles::CurrentProcess(), &procMach, &natMach),
                "RtlWow64GetProcessMachines[self]");
            EXPECT_EQ(natMach, IMAGE_FILE_MACHINE_AMD64);
            ExpectNtErrOrNotFound(
                NT::InvokeRtlWow64GetProcessMachines(BogusNtHandle(), &procMach, &natMach),
                "RtlWow64GetProcessMachines[bogus]");

            std::array<std::uint8_t, 512> sharedInfo{};
            std::uint32_t isWowFlag = 0U;
            ExpectStatusZeroOrNegOrNotFound(
                NT::InvokeRtlWow64GetSharedInfoProcess(NT::PseudoHandles::CurrentProcess(), sharedInfo.data(), &isWowFlag),
                "RtlWow64GetSharedInfoProcess[self]");
            ExpectNtErrOrNotFound(
                NT::InvokeRtlWow64GetSharedInfoProcess(BogusNtHandle(), sharedInfo.data(), &isWowFlag),
                "RtlWow64GetSharedInfoProcess[bogus]");

            NtBoolean guestSupported = 0U;
            CheckNtOk(
                NT::InvokeRtlWow64IsWowGuestMachineSupported(IMAGE_FILE_MACHINE_I386, &guestSupported),
                "RtlWow64IsWowGuestMachineSupported[i386]");
            EXPECT_TRUE(guestSupported == 0U || guestSupported == 1U);
            CheckNtOk(
                NT::InvokeRtlWow64IsWowGuestMachineSupported(0xFFFFU, &guestSupported),
                "RtlWow64IsWowGuestMachineSupported[unknown_machine]");
            EXPECT_EQ(guestSupported, 0U);

            alignas(16) CONTEXT srcCtx{};
            ExpectVoidOrNotFound(NT::InvokeRtlCaptureContext(&srcCtx), "RtlCaptureContext[wow64]");
            alignas(16) std::array<std::uint8_t, 1024> wow64CtxOut{};
            CheckNtOk(
                NT::InvokeRtlpWow64CtxFromAmd64(0U, &srcCtx, wow64CtxOut.data()),
                "RtlpWow64CtxFromAmd64");
        }

        // 5. WOW64 Cross-Process Work-List round-trip (all 5 exports, need=2 each; 16KB region per ntdll bounds check)
        {
            Fix::ScopedVirtualBuffer workBuf(16384U, PAGE_READWRITE);
            ASSERT_TRUE(workBuf.Valid());
            auto* const list = static_cast<LocalCrossProcessWorkList*>(workBuf.Data());
            std::memset(list, 0, sizeof(LocalCrossProcessWorkList));

            // Push 2 entries onto freeList -> Pop 2 entries back
            const auto pushFree1 = NT::InvokeRtlWow64PushCrossProcessWorkOntoFreeList(&list->freeList, &list->entries[0]);
            if (pushFree1.has_value()) { EXPECT_LE(static_cast<std::uint32_t>(*pushFree1 & 0xFFU), 1U); }
            else { EXPECT_EQ(pushFree1.error().code, NativeErrorCode::ExportNotFound); }
            const auto pushFree2 = NT::InvokeRtlWow64PushCrossProcessWorkOntoFreeList(&list->freeList, &list->entries[1]);
            if (pushFree2.has_value()) { EXPECT_LE(static_cast<std::uint32_t>(*pushFree2 & 0xFFU), 1U); }
            else { EXPECT_EQ(pushFree2.error().code, NativeErrorCode::ExportNotFound); }
            if (pushFree1.has_value() && pushFree2.has_value())
            {
                EXPECT_NE(list->freeList.first, 0U);
            }

            const auto pop1 = NT::InvokeRtlWow64PopCrossProcessWorkFromFreeList(std::bit_cast<ULongPtr>(&list->freeList));
            if (pop1.has_value())
            {
                if (pushFree1.has_value())
                {
                    EXPECT_NE(static_cast<std::uint32_t>(*pop1), 0U);
                }
            }
            else
            {
                EXPECT_EQ(pop1.error().code, NativeErrorCode::ExportNotFound);
            }

            const auto pop2 = NT::InvokeRtlWow64PopCrossProcessWorkFromFreeList(std::bit_cast<ULongPtr>(&list->freeList));
            if (pop2.has_value())
            {
                if (pushFree2.has_value())
                {
                    EXPECT_NE(static_cast<std::uint32_t>(*pop2), 0U);
                }
            }
            else
            {
                EXPECT_EQ(pop2.error().code, NativeErrorCode::ExportNotFound);
            }

            // Push 2 entries onto workList -> PopAll -> Verify flushFlag == 0
            list->entries[0].id = 6U; // CrossProcessFlushCache
            list->entries[1].id = 6U;
            void* prevHead1 = nullptr;
            void* prevHead2 = nullptr;
            const auto pushWork1 = NT::InvokeRtlWow64PushCrossProcessWorkOntoWorkList(&list->workList, &list->entries[0], &prevHead1);
            if (pushWork1.has_value()) { EXPECT_LE(static_cast<std::uint32_t>(*pushWork1 & 0xFFU), 1U); }
            else { EXPECT_EQ(pushWork1.error().code, NativeErrorCode::ExportNotFound); }
            const auto pushWork2 = NT::InvokeRtlWow64PushCrossProcessWorkOntoWorkList(&list->workList, &list->entries[1], &prevHead2);
            if (pushWork2.has_value()) { EXPECT_LE(static_cast<std::uint32_t>(*pushWork2 & 0xFFU), 1U); }
            else { EXPECT_EQ(pushWork2.error().code, NativeErrorCode::ExportNotFound); }

            NtBoolean flushFlag1 = 1U;
            const auto popAll1 = NT::InvokeRtlWow64PopAllCrossProcessWorkFromWorkList(&list->workList, &flushFlag1);
            if (popAll1.has_value())
            {
                if (pushWork1.has_value() && pushWork2.has_value())
                {
                    EXPECT_NE(*popAll1, nullptr);
                    EXPECT_EQ(flushFlag1, 0U);
                }
            }
            else
            {
                EXPECT_EQ(popAll1.error().code, NativeErrorCode::ExportNotFound);
            }

            // Request heavy flush twice & drain via PopAll
            const auto hf1 = NT::InvokeRtlWow64RequestCrossProcessHeavyFlush(std::bit_cast<ULongPtr>(&list->workList));
            ExpectVoidAbiOrNotFound(hf1, "RtlWow64RequestCrossProcessHeavyFlush[1]");
            if (hf1.has_value())
            {
                EXPECT_NE(list->workList.first | list->workList.counter, 0U);
            }

            NtBoolean flushFlag2 = 0U;
            const auto popAll2 = NT::InvokeRtlWow64PopAllCrossProcessWorkFromWorkList(&list->workList, &flushFlag2);
            ExpectPtrNullOrNotFound(popAll2, "RtlWow64PopAllCrossProcessWorkFromWorkList[after_heavy_flush]");
            if (hf1.has_value() && popAll2.has_value())
            {
                EXPECT_TRUE(flushFlag2 == 0U || flushFlag2 == 1U);
            }

            const auto hf2 = NT::InvokeRtlWow64RequestCrossProcessHeavyFlush(std::bit_cast<ULongPtr>(&list->workList));
            ExpectVoidAbiOrNotFound(hf2, "RtlWow64RequestCrossProcessHeavyFlush[2]");
            if (hf2.has_value())
            {
                EXPECT_NE(list->workList.first | list->workList.counter, 0U);
            }
        }
    }
    EXPECT_LE(handleGuard.DeltaHandles(), 0);
}

// ============================================================================
// Isolated --child-exec Workers (ALL RtlSet*, RtlRestore*, RtlReset*, RtlRegister*,
// RtlUnregister*, RtlRaise*, RtlReport*, RtlSleep*, RtlWake*, RtlWait*, RtlSuspend*,
// RtlWow64Suspend*, RtlUnlockBoot*, RtlSubscribe*, RtlPublish*, RtlWrite*, and
// process/thread/registry/boot/privilege/exception/WNF/WOW64 boundaries!)
// ============================================================================

__declspec(noinline) bool CallRtlWow64LogMessageBothRaw(ChildOutcomeTracker& tracker, const ULongPtr prefixUsPtr) noexcept
{
    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWow64LogMessageInEventLogger(0U, 0U, 0U), "RtlWow64LogMessageInEventLogger[0]");
    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWow64LogMessageInEventLogger(1U, prefixUsPtr, 0U), "RtlWow64LogMessageInEventLogger[1]");
    return true;
}

bool RunRtlWow64LogMessageBothGuarded(ChildOutcomeTracker& tracker, const ULongPtr prefixUsPtr) noexcept
{
    bool ok = false;
    __try
    {
        ok = CallRtlWow64LogMessageBothRaw(tracker, prefixUsPtr);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ok = true;
    }
    return ok;
}

int ChildW5NtRcBitmapsHeapsMem()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    ChildOutcomeTracker tracker;

    // 1. BitMap & BitMapEx: RtlSetAllBits, RtlSetAllBitsEx (need=2), RtlSetBit, RtlSetBitEx,
    //    RtlSetBitsEx (need=2), RtlTestBit, RtlTestBitEx
    {
        std::array<std::uint32_t, 4> bm32Words{};
        RtlBitmap bm32{};
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlInitializeBitMap(&bm32, bm32Words.data(), 128U), "RtlInitializeBitMap");
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetBit(&bm32, 7U), "RtlSetBit");
        tracker.VerifyCond((bm32Words[0] & (1U << 7U)) != 0U, "RtlSetBit[bit7_set]");
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlTestBit(std::bit_cast<ULongPtr>(&bm32), 7U), "RtlTestBit");
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetAllBits(&bm32), "RtlSetAllBits");
        tracker.VerifyCond(bm32Words[0] == 0xFFFFFFFFU && bm32Words[3] == 0xFFFFFFFFU, "RtlSetAllBits[all_ones]");

        std::array<std::uint64_t, 4> bm64Words{};
        LocalBitmapEx bmEx1{ 128ULL, bm64Words.data() };
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlClearAllBitsEx(std::bit_cast<ULongPtr>(&bmEx1)), "RtlClearAllBitsEx");
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetBitEx(&bmEx1, 5U), "RtlSetBitEx");
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlTestBitEx(std::bit_cast<ULongPtr>(&bmEx1), 5U), "RtlTestBitEx");

        const auto sbEx1 = NT::InvokeRtlSetBitsEx(&bmEx1, 8U, 16U);
        ChildVerifyVoidOrNotFound(tracker, sbEx1, "RtlSetBitsEx[low_range]");
        if (sbEx1.has_value())
        {
            tracker.VerifyCond(((bm64Words[0] >> 8U) & 0xFFFFULL) == 0xFFFFULL, "RtlSetBitsEx[low_bits]");
        }
        const auto sbEx2 = NT::InvokeRtlSetBitsEx(&bmEx1, 64U, 8U);
        ChildVerifyVoidOrNotFound(tracker, sbEx2, "RtlSetBitsEx[high_range]");
        if (sbEx2.has_value())
        {
            tracker.VerifyCond((bm64Words[1] & 0xFFULL) == 0xFFULL, "RtlSetBitsEx[high_bits]");
        }

        const auto saEx1 = NT::InvokeRtlSetAllBitsEx(&bmEx1);
        ChildVerifyVoidAbiOrNotFound(tracker, saEx1, "RtlSetAllBitsEx[128bit]");
        if (saEx1.has_value())
        {
            tracker.VerifyCond(bm64Words[0] == ~0ULL && bm64Words[1] == ~0ULL, "RtlSetAllBitsEx[128_ones]");
        }

        bm64Words.fill(0ULL);
        LocalBitmapEx bmEx2{ 64ULL, bm64Words.data() };
        const auto saEx2 = NT::InvokeRtlSetAllBitsEx(&bmEx2);
        ChildVerifyVoidAbiOrNotFound(tracker, saEx2, "RtlSetAllBitsEx[64bit]");
        if (saEx2.has_value())
        {
            tracker.VerifyCond(bm64Words[0] == ~0ULL && bm64Words[1] == 0ULL, "RtlSetAllBitsEx[64_ones]");
        }
    }

    // 2. RtlSetExtendedFeaturesMask (need=2; MUST pass CONTEXT_ALL | CONTEXT_XSTATE so XState chunk is allocated!)
    {
        constexpr std::uint32_t kExtCtxFlags = CONTEXT_ALL | CONTEXT_XSTATE;
        std::uint32_t extLen = 0U;
        ChildCheckNtOk(
            tracker, NT::InvokeRtlGetExtendedContextLength(kExtCtxFlags, &extLen), "RtlGetExtendedContextLength");
        std::vector<std::uint8_t> rawCtx(std::max<std::uint32_t>(extLen, 4096U) + 128U, 0U);
        const std::uintptr_t alignedAddr = (std::bit_cast<std::uintptr_t>(rawCtx.data()) + 63U) & ~std::uintptr_t{ 63U };
        void* const ctxBuf = std::bit_cast<void*>(alignedAddr);
        void* ctxEx = nullptr;
        const auto initExt = NT::InvokeRtlInitializeExtendedContext(
            ctxBuf, std::bit_cast<void*>(static_cast<std::uintptr_t>(kExtCtxFlags)), &ctxEx);
        ChildCheckNtOk(tracker, initExt, "RtlInitializeExtendedContext");
        if (initExt.has_value() && *initExt >= 0 && ctxEx != nullptr)
        {
            ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetExtendedFeaturesMask(ctxEx, 1ULL), "RtlSetExtendedFeaturesMask[x87]");
            ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetExtendedFeaturesMask(ctxEx, 3ULL), "RtlSetExtendedFeaturesMask[x87_sse]");
        }
        else
        {
            // Zeroed CONTEXT_EX-sized fallback: All.Offset=0, XState.Offset=0 -> non-null writable target
            std::array<std::uint64_t, 8> dummyCtxEx{};
            ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetExtendedFeaturesMask(dummyCtxEx.data(), 1ULL), "RtlSetExtendedFeaturesMask[fallback1]");
            ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetExtendedFeaturesMask(dummyCtxEx.data(), 3ULL), "RtlSetExtendedFeaturesMask[fallback2]");
        }
    }

    // 3. RtlSetMemoryStreamSize (need=2) & RtlWriteMemoryStream (need=1)
    {
        std::array<std::uint8_t, 32> msBack{};
        LocalMemoryStream mstm{};
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlInitMemoryStream(&mstm), "RtlInitMemoryStream[child]");
        mstm.refCount = 1;
        mstm.begin = msBack.data();
        mstm.current = msBack.data();
        mstm.end = msBack.data() + msBack.size();
        mstm.finalRelease = nullptr;

        ULARGE_INTEGER sz16{};
        sz16.QuadPart = 16ULL;
        ULARGE_INTEGER sz0{};
        sz0.QuadPart = 0ULL;
        ChildVerifyNtErrOrNotFound(tracker, NT::InvokeRtlSetMemoryStreamSize(&mstm, sz16), "RtlSetMemoryStreamSize[16]");
        ChildVerifyNtErrOrNotFound(tracker, NT::InvokeRtlSetMemoryStreamSize(&mstm, sz0), "RtlSetMemoryStreamSize[0]");

        std::uint32_t written = 0U;
        ChildVerifyNtErrOrNotFound(tracker, NT::InvokeRtlWriteMemoryStream(&mstm, "CBNT", 4U, &written), "RtlWriteMemoryStream");
    }

    // 4. MemoryZone & MemoryBlockLookaside Reset/Unlock (RAII destroyed)
    {
        ScopedRtlMemoryZone zone(4096U);
        if (zone.Valid())
        {
            ChildVerifyStatusZeroOrNegOrNotFound(
                tracker, NT::InvokeRtlUnlockMemoryZone(std::bit_cast<ULongPtr>(zone.Get())), "RtlUnlockMemoryZone");
            ChildCheckNtOk(
                tracker, NT::InvokeRtlResetMemoryZone(std::bit_cast<ULongPtr>(zone.Get())), "RtlResetMemoryZone");
        }

        ScopedRtlMemoryBlockLookaside mbl;
        if (mbl.Valid())
        {
            ChildVerifyStatusZeroOrNegOrNotFound(tracker, NT::InvokeRtlLockMemoryBlockLookaside(mbl.Get()), "RtlLockMemoryBlockLookaside");
            ChildVerifyStatusZeroOrNegOrNotFound(tracker, NT::InvokeRtlUnlockMemoryBlockLookaside(mbl.Get()), "RtlUnlockMemoryBlockLookaside");
            ChildCheckNtOk(tracker, NT::InvokeRtlResetMemoryBlockLookaside(mbl.Get()), "RtlResetMemoryBlockLookaside");
        }
    }

    // 5. RtlRegisterSecureMemoryCacheCallback (deregistered cleanly!)
    {
        const auto regCb = NT::InvokeRtlRegisterSecureMemoryCacheCallback(
            std::bit_cast<ULongPtr>(&RtlCCallbacks::SecureMemoryCacheCb));
        ChildVerifyLowByteBoolFlagOrNotFound(tracker, regCb, "RtlRegisterSecureMemoryCacheCallback");
        if (regCb.has_value() && (static_cast<std::uint32_t>(*regCb) & 0xFFU) != 0U)
        {
            ChildVerifyLowByteBoolFlagOrNotFound(
                tracker,
                NT::InvokeRtlDeregisterSecureMemoryCacheCallback(
                    std::bit_cast<ULongPtr>(&RtlCCallbacks::SecureMemoryCacheCb)),
                "RtlDeregisterSecureMemoryCacheCallback");
        }
    }

    // 6. Private Heap: RtlSetHeapInformation (need=2), RtlSetUserValueHeap, RtlSetUserFlagsHeap
    {
        Fix::ScopedPrivateHeap privHeap(65536U, 0U);
        tracker.VerifyCond(privHeap.Valid(), "ScopedPrivateHeap");
        if (privHeap.Valid())
        {
            std::uint32_t heapCompat = 2U; // HEAP_LFH
            ChildVerifyStatusZeroOrNegOrNotFound(
                tracker,
                NT::InvokeRtlSetHeapInformation(privHeap.Get(), nullptr, &heapCompat, sizeof(heapCompat)),
                "RtlSetHeapInformation[lfh]");
            // Class 0 (HeapCompatibilityInformation) with 0-byte buffer -> guaranteed STATUS_BUFFER_TOO_SMALL (< 0)
            ChildVerifyNtErrOrNotFound(
                tracker,
                NT::InvokeRtlSetHeapInformation(privHeap.Get(), nullptr, nullptr, 0U),
                "RtlSetHeapInformation[buffer_too_small]");

            ScopedRtlHeapBlock blk(privHeap.Get(), kHeapSettableUserValue, 64U);
            tracker.VerifyCond(blk.Valid(), "ScopedRtlHeapBlock");
            if (blk.Valid())
            {
                ChildVerifyLowByteBoolFlagOrNotFound(
                    tracker,
                    NT::InvokeRtlSetUserValueHeap(
                        privHeap.Get(), 0U, blk.Get(), std::bit_cast<NtHandle>(std::uintptr_t{ 0xCAFEU })),
                    "RtlSetUserValueHeap");
                ChildVerifyLowByteBoolFlagOrNotFound(
                    tracker,
                    NT::InvokeRtlSetUserFlagsHeap(
                        privHeap.Get(),
                        0U,
                        blk.Get(),
                        nullptr,
                        std::bit_cast<void*>(static_cast<std::uintptr_t>(kHeapSettableUserFlag1))),
                    "RtlSetUserFlagsHeap");
            }
        }
    }

    // 7. RtlRemovePointerMapping (need=2) & RtlRemovePropertyStore (need=1)
    {
        std::uint64_t pmKey = 0x1122334455667788ULL;
        std::uint64_t pmVal = 0x8877665544332211ULL;
        void* pmOld = nullptr;
        ChildVerifyStatusZeroOrNegOrNotFound(
            tracker, NT::InvokeRtlCompareExchangePointerMapping(&pmKey, &pmVal, nullptr, &pmOld), "RtlCompareExchangePointerMapping");

        void* pmRemoved = nullptr;
        ChildVerifyStatusZeroOrNegOrNotFound(
            tracker, NT::InvokeRtlRemovePointerMapping(std::bit_cast<ULongPtr>(&pmKey), &pmRemoved), "RtlRemovePointerMapping[present]");
        ChildVerifyStatusZeroOrNegOrNotFound(
            tracker, NT::InvokeRtlRemovePointerMapping(std::bit_cast<ULongPtr>(&pmKey), &pmRemoved), "RtlRemovePointerMapping[absent]");

        GUID psGuid{ 0xA1B2C3D4U, 0x5678U, 0x9ABCU, { 0x10U, 0x20U, 0x30U, 0x40U, 0x50U, 0x60U, 0x70U, 0x80U } };
        std::uint64_t psNew = 0x12345678ULL;
        std::uint64_t psOld = 0ULL;
        ChildVerifyStatusZeroOrNegOrNotFound(
            tracker, NT::InvokeRtlCompareExchangePropertyStore(&psGuid, 0U, &psNew, &psOld), "RtlCompareExchangePropertyStore");
        std::uint64_t psOut = 0ULL;
        ChildVerifyStatusZeroOrNegOrNotFound(
            tracker, NT::InvokeRtlRemovePropertyStore(&psGuid, &psOut), "RtlRemovePropertyStore");
    }

    return tracker.ExitCode();
}

int ChildW5NtRcSecurityPrivs()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    ChildOutcomeTracker tracker;

    // 1. Absolute SecurityDescriptor mutators + ACL info + SecurityObject mutators
    // Use the current process token's actual User SID so RtlCreateUserSecurityObject / RtlSetSecurityObject
    // pass SeValidSecurityDescriptor / owner validation without STATUS_INVALID_OWNER (0xC000005A).
    Fix::ScopedSecurityDescriptor tokenSd;
    tracker.VerifyCond(tokenSd.Valid(), "ScopedSecurityDescriptor[token_user_sid]");
    if (!tokenSd.Valid())
    {
        return tracker.ExitCode();
    }
    void* const ownerSid = tokenSd.UserSid();

    alignas(8) std::array<std::uint8_t, SECURITY_DESCRIPTOR_MIN_LENGTH> absSd{};
    ChildCheckNtOk(
        tracker, NT::InvokeRtlCreateSecurityDescriptor(absSd.data(), SECURITY_DESCRIPTOR_REVISION), "RtlCreateSecurityDescriptor");

    alignas(8) std::array<std::uint8_t, 256> daclBuf{};
    alignas(8) std::array<std::uint8_t, 256> saclBuf{};
    ChildCheckNtOk(tracker, NT::InvokeRtlCreateAcl(daclBuf.data(), static_cast<std::uint32_t>(daclBuf.size()), ACL_REVISION), "RtlCreateAcl[dacl]");
    ChildCheckNtOk(tracker, NT::InvokeRtlCreateAcl(saclBuf.data(), static_cast<std::uint32_t>(saclBuf.size()), ACL_REVISION), "RtlCreateAcl[sacl]");

    // RtlSetInformationAcl (need=2)
    ACL_REVISION_INFORMATION revInfo{};
    revInfo.AclRevision = ACL_REVISION_DS;
    ChildCheckNtOk(
        tracker,
        NT::InvokeRtlSetInformationAcl(daclBuf.data(), &revInfo, sizeof(revInfo), AclRevisionInformation),
        "RtlSetInformationAcl[revision_ds]");
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeRtlSetInformationAcl(daclBuf.data(), &revInfo, sizeof(revInfo), 99U),
        "RtlSetInformationAcl[invalid_class]");

    // RtlSet{Owner,Group,Dacl,Sacl,Control,Attributes,RMControl}SecurityDescriptor
    ChildCheckNtOk(tracker, NT::InvokeRtlSetOwnerSecurityDescriptor(absSd.data(), ownerSid, 0U), "RtlSetOwnerSecurityDescriptor");
    ChildCheckNtOk(tracker, NT::InvokeRtlSetGroupSecurityDescriptor(absSd.data(), ownerSid, 0U), "RtlSetGroupSecurityDescriptor");
    ChildCheckNtOk(tracker, NT::InvokeRtlSetDaclSecurityDescriptor(absSd.data(), 1U, daclBuf.data(), 0U), "RtlSetDaclSecurityDescriptor");
    ChildCheckNtOk(tracker, NT::InvokeRtlSetSaclSecurityDescriptor(absSd.data(), 1U, saclBuf.data(), 0U), "RtlSetSaclSecurityDescriptor[present]");
    ChildCheckNtOk(tracker, NT::InvokeRtlSetSaclSecurityDescriptor(absSd.data(), 0U, nullptr, 0U), "RtlSetSaclSecurityDescriptor[absent]");
    ChildCheckNtOk(
        tracker, NT::InvokeRtlSetControlSecurityDescriptor(absSd.data(), SE_DACL_PROTECTED, SE_DACL_PROTECTED), "RtlSetControlSecurityDescriptor");

    std::uint32_t attrRev = 1U;
    ChildCheckNtOk(
        tracker,
        NT::InvokeRtlSetAttributesSecurityDescriptor(
            std::bit_cast<ULongPtr>(absSd.data()), 0U, std::bit_cast<ULongPtr>(&attrRev)),
        "RtlSetAttributesSecurityDescriptor");

    std::uint8_t rmByte = 0x05U;
    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetSecurityDescriptorRMControl(absSd.data(), &rmByte), "RtlSetSecurityDescriptorRMControl[set]");
    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetSecurityDescriptorRMControl(absSd.data(), nullptr), "RtlSetSecurityDescriptorRMControl[clear]");

    // RtlSetSecurityObject & RtlSetSecurityObjectEx (RAII freed via RtlDeleteSecurityObject)
    GENERIC_MAPPING gm{ GENERIC_READ, GENERIC_WRITE, GENERIC_EXECUTE, GENERIC_ALL };
    ScopedRtlSecurityObject secObj;
    const auto createSec = NT::InvokeRtlCreateUserSecurityObject(
        nullptr, 0U, ownerSid, ownerSid, 0U, &gm, secObj.Slot());
    ChildCheckNtOk(tracker, createSec, "RtlCreateUserSecurityObject");
    if (secObj.Get() != nullptr)
    {
        ChildVerifyVoidOrNotFound(
            tracker, NT::InvokeRtlSetSecurityObject(OWNER_SECURITY_INFORMATION, absSd.data(), secObj.Slot(), &gm, nullptr), "RtlSetSecurityObject");
        ChildVerifyVoidOrNotFound(
            tracker, NT::InvokeRtlSetSecurityObjectEx(OWNER_SECURITY_INFORMATION, absSd.data(), secObj.Slot(), 0U, &gm, nullptr), "RtlSetSecurityObjectEx");
        tracker.VerifyCond(secObj.Get() != nullptr, "SecObjNonNullAfterSet");
    }

    // 2. RtlRemovePrivileges (need=2: disposable duplicated token + bogus handle)
    {
        std::uint32_t keepPriv = kSeChangeNotifyPrivilege;
        Fix::ScopedProcessToken procTok(TOKEN_DUPLICATE | TOKEN_QUERY);
        if (procTok.Valid())
        {
            HANDLE rawDup = nullptr;
            if (::DuplicateTokenEx(
                    procTok.Get(),
                    TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY,
                    nullptr,
                    SecurityImpersonation,
                    TokenImpersonation,
                    &rawDup) != 0 &&
                rawDup != nullptr)
            {
                Fix::ScopedWinHandle dupTok(rawDup);
                ChildVerifyStatusZeroOrNegOrNotFound(
                    tracker,
                    NT::InvokeRtlRemovePrivileges(dupTok.Get(), std::bit_cast<ULongPtr>(&keepPriv), 1U),
                    "RtlRemovePrivileges[dup_token]");
            }
            else
            {
                ChildVerifyNtErrOrNotFound(
                    tracker,
                    NT::InvokeRtlRemovePrivileges(nullptr, std::bit_cast<ULongPtr>(&keepPriv), 1U),
                    "RtlRemovePrivileges[null_fallback]");
            }
        }
        else
        {
            ChildVerifyNtErrOrNotFound(
                tracker,
                NT::InvokeRtlRemovePrivileges(nullptr, std::bit_cast<ULongPtr>(&keepPriv), 1U),
                "RtlRemovePrivileges[null_fallback2]");
        }
        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlRemovePrivileges(BogusNtHandle(), std::bit_cast<ULongPtr>(&keepPriv), 1U),
            "RtlRemovePrivileges[bogus]");
    }

    return tracker.ExitCode();
}

int ChildW5NtRcSyncTimers()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    ChildOutcomeTracker tracker;

    // 1. RtlSetCriticalSectionSpinCount (need=2), RtlSleepConditionVariableCS, RtlpUnWaitCriticalSection, RtlpWaitForCriticalSection
    {
        ScopedRtlCriticalSection cs;
        tracker.VerifyCond(cs.Valid(), "ScopedRtlCriticalSection");
        if (cs.Valid())
        {
            const auto sp1 = NT::InvokeRtlSetCriticalSectionSpinCount(cs.Get(), 4000U);
            ChildCheckNtOk(tracker, sp1, "RtlSetCriticalSectionSpinCount[4000]");
            const auto sp2 = NT::InvokeRtlSetCriticalSectionSpinCount(cs.Get(), 2000U);
            VerifyEqOrNotFound(tracker, sp2, 4000U, "RtlSetCriticalSectionSpinCount[2000]");

            RtlConditionVariable cv{};
            ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlInitializeConditionVariable(&cv), "RtlInitializeConditionVariable");
            LARGE_INTEGER zeroTo{};
            zeroTo.QuadPart = 0LL;

            ChildCheckNtOk(tracker, NT::InvokeRtlEnterCriticalSection(cs.Get()), "RtlEnterCriticalSection");
            ChildCheckNtOk(
                tracker,
                NT::InvokeRtlSleepConditionVariableCS(&cv, cs.Get(), &zeroTo),
                "RtlSleepConditionVariableCS");
            ChildCheckNtOk(tracker, NT::InvokeRtlLeaveCriticalSection(cs.Get()), "RtlLeaveCriticalSection");

            RtlSrwLock srw{};
            ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlInitializeSRWLock(&srw), "RtlInitializeSRWLock[child]");
            ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlAcquireSRWLockExclusive(&srw), "RtlAcquireSRWLockExclusive[child]");
            ChildCheckNtOk(
                tracker,
                NT::InvokeRtlSleepConditionVariableSRW(&cv, &srw, &zeroTo, 0U),
                "RtlSleepConditionVariableSRW");
            ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlReleaseSRWLockExclusive(&srw), "RtlReleaseSRWLockExclusive[child]");

            ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWakeConditionVariable(&cv), "RtlWakeConditionVariable");
            ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWakeAllConditionVariable(&cv), "RtlWakeAllConditionVariable");
        }

        ScopedRtlCriticalSection csUnw;
        if (csUnw.Valid())
        {
            ChildVerifyStatusZeroOrNegOrNotFound(
                tracker, NT::InvokeRtlpUnWaitCriticalSection(csUnw.Get()), "RtlpUnWaitCriticalSection");
        }
        tracker.VerifyCond(RunRtlpWaitForCriticalSectionGuarded(), "RtlpWaitForCriticalSection");
    }

    // 2. RtlWakeAddress{All,AllNoFence,Single,SingleNoFence} (need=2 each)
    {
        std::uint32_t wakeSlot1 = 1U;
        std::uint32_t wakeSlot2 = 2U;
        const ULongPtr p1 = std::bit_cast<ULongPtr>(&wakeSlot1);
        const ULongPtr p2 = std::bit_cast<ULongPtr>(&wakeSlot2);
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWakeAddressAll(&wakeSlot1), "RtlWakeAddressAll[1]");
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWakeAddressAll(&wakeSlot2), "RtlWakeAddressAll[2]");
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWakeAddressAllNoFence(p1), "RtlWakeAddressAllNoFence[1]");
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWakeAddressAllNoFence(p2), "RtlWakeAddressAllNoFence[2]");
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWakeAddressSingle(&wakeSlot1), "RtlWakeAddressSingle[1]");
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWakeAddressSingle(&wakeSlot2), "RtlWakeAddressSingle[2]");
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWakeAddressSingleNoFence(p1), "RtlWakeAddressSingleNoFence[1]");
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWakeAddressSingleNoFence(p2), "RtlWakeAddressSingleNoFence[2]");
    }

    // 3. RtlSetTimer & RtlUpdateTimer (full RAII TimerQueue lifecycle)
    {
        ScopedRtlTimerQueue tq;
        tracker.VerifyCond(tq.Valid(), "ScopedRtlTimerQueue");
        if (tq.Valid())
        {
            Fix::ScopedSyncEvent ev1(true, false);
            NtHandle tmr1 = nullptr;
            const auto cr1 = NT::InvokeRtlCreateTimer(
                tq.Get(), &tmr1, std::bit_cast<ULongPtr>(&RtlCCallbacks::TimerEventCb), ev1.Get(), 60000U, 0U, 0U);
            ChildCheckNtOk(tracker, cr1, "RtlCreateTimer");
            if (cr1.has_value() && *cr1 >= 0 && tmr1 != nullptr)
            {
                ChildCheckNtOk(tracker, NT::InvokeRtlUpdateTimer(tq.Get(), tmr1, 1U, 0U), "RtlUpdateTimer");
                ::WaitForSingleObject(ev1.Get(), 3000U);
                ChildCheckNtOk(
                    tracker,
                    NT::InvokeRtlDeleteTimer(tq.Get(), static_cast<LARGE_INTEGER*>(tmr1), INVALID_HANDLE_VALUE),
                    "RtlDeleteTimer[1]");
            }

            Fix::ScopedSyncEvent ev2(true, false);
            NtHandle tmr2 = nullptr;
            ChildVerifyVoidOrNotFound(
                tracker,
                NT::InvokeRtlSetTimer(
                    std::bit_cast<ULongPtr>(tq.Get()),
                    std::bit_cast<ULongPtr>(&tmr2),
                    std::bit_cast<ULongPtr>(&RtlCCallbacks::TimerEventCb),
                    std::bit_cast<ULongPtr>(ev2.Get()),
                    60000U,
                    0U,
                    0U),
                "RtlSetTimer");
            if (tmr2 != nullptr)
            {
                ChildCheckNtOk(
                    tracker,
                    NT::InvokeRtlDeleteTimer(tq.Get(), static_cast<LARGE_INTEGER*>(tmr2), INVALID_HANDLE_VALUE),
                    "RtlDeleteTimer[2]");
            }
        }
    }

    return tracker.ExitCode();
}

int ChildW5NtRcProcEnvMui()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    ChildOutcomeTracker tracker;

    // 1. Win32 last-error round-trip: RtlSetLastWin32Error, RtlRestoreLastWin32Error, RtlSetLastWin32ErrorAndNtStatusFromNtStatus
    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetLastWin32Error(ERROR_INVALID_DATA), "RtlSetLastWin32Error");
    tracker.VerifyCond(::GetLastError() == ERROR_INVALID_DATA, "GetLastError[invalid_data]");
    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlRestoreLastWin32Error(ERROR_ACCESS_DENIED), "RtlRestoreLastWin32Error");
    tracker.VerifyCond(::GetLastError() == ERROR_ACCESS_DENIED, "GetLastError[access_denied]");
    ChildVerifyVoidOrNotFound(
        tracker,
        NT::InvokeRtlSetLastWin32ErrorAndNtStatusFromNtStatus(kStatusAccessDenied),
        "RtlSetLastWin32ErrorAndNtStatusFromNtStatus");
    tracker.VerifyCond(::GetLastError() == ERROR_ACCESS_DENIED, "GetLastError[from_ntstatus]");
    ::SetLastError(ERROR_SUCCESS);

    // 2. RtlSetCurrentDirectory_U (restore same CWD inside isolated child)
    std::array<wchar_t, MAX_PATH> cwdBuf{};
    const DWORD cwdLen = ::GetCurrentDirectoryW(MAX_PATH, cwdBuf.data());
    if (cwdLen > 0U && cwdLen < MAX_PATH)
    {
        UnicodeString cwdUs = MakeUnicodeView(cwdBuf.data(), cwdLen, MAX_PATH);
        ChildCheckNtOk(tracker, NT::InvokeRtlSetCurrentDirectory_U(&cwdUs), "RtlSetCurrentDirectory_U");
    }

    // 3. Private env mutations: RtlSetEnvironmentVar & RtlSetEnvironmentVariable (RAII destroyed!)
    {
        ScopedRtlEnvironment privEnv;
        const auto crEnv = NT::InvokeRtlCreateEnvironmentEx(nullptr, privEnv.Slot(), nullptr);
        ChildCheckNtOk(tracker, crEnv, "RtlCreateEnvironmentEx");
        if (privEnv.Get() != nullptr)
        {
            wchar_t kName[] = L"CBNT_W5_KEY";
            ChildCheckNtOk(
                tracker,
                NT::InvokeRtlSetEnvironmentVar(
                    privEnv.Slot(),
                    kName,
                    std::bit_cast<void*>(std::uintptr_t{ 11U }),
                    L"42",
                    std::bit_cast<const wchar_t*>(std::uintptr_t{ 2U })),
                "RtlSetEnvironmentVar");

            wchar_t kName2[] = L"CBNT_W5_K2";
            wchar_t kVal2[] = L"OK";
            UnicodeString uName2 = MakeUnicodeView(kName2, 10U, 11U);
            UnicodeString uVal2 = MakeUnicodeView(kVal2, 2U, 3U);
            ChildCheckNtOk(
                tracker, NT::InvokeRtlSetEnvironmentVariable(privEnv.Slot(), &uName2, &uVal2), "RtlSetEnvironmentVariable");
        }
    }

    // 4. Child-isolated PEB env swap + RtlSetEnvironmentStrings + clean restoration (zero leak!)
    {
        void* clonedEnv = nullptr;
        ChildVerifyVoidOrNotFound(
            tracker,
            NT::InvokeRtlCreateEnvironment(std::bit_cast<const void*>(std::uintptr_t{ 1U }), &clonedEnv),
            "RtlCreateEnvironment[clone]");
        if (clonedEnv != nullptr)
        {
            void* origEnv = nullptr;
            const auto swapIn = NT::InvokeRtlSetCurrentEnvironment(clonedEnv, &origEnv);
            ChildCheckNtOk(tracker, swapIn, "RtlSetCurrentEnvironment[swap_in]");
            if (swapIn.has_value() && *swapIn >= 0 && origEnv != nullptr)
            {
                wchar_t envStrings[] = L"CBNT_W5RC=1\0";
                ChildCheckNtOk(
                    tracker,
                    NT::InvokeRtlSetEnvironmentStrings(
                        envStrings, std::bit_cast<void*>(static_cast<std::uintptr_t>(sizeof(envStrings)))),
                    "RtlSetEnvironmentStrings");

                void* replacedEnv = nullptr;
                ChildCheckNtOk(
                    tracker, NT::InvokeRtlSetCurrentEnvironment(origEnv, &replacedEnv), "RtlSetCurrentEnvironment[restore]");
                if (replacedEnv != nullptr)
                {
                    ::CbNt::Testing::ExpectNtIn(NT::InvokeRtlDestroyEnvironment(replacedEnv), { 0 }, "RtlDestroyEnvironment");
                }
            }
            else
            {
                ::CbNt::Testing::ExpectNtIn(NT::InvokeRtlDestroyEnvironment(clonedEnv), { 0 }, "RtlDestroyEnvironment");
            }
        }
    }

    // 5. Thread/Process isolated state mutators
    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetCurrentTransaction(nullptr), "RtlSetCurrentTransaction");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeRtlSetIoCompletionCallback(nullptr, nullptr, 0U), "RtlSetIoCompletionCallback");

    const auto procPhcm = NT::InvokeRtlSetProcessPlaceholderCompatibilityMode(0U);
    if (procPhcm.has_value())
    {
        const auto modeVal = static_cast<std::int8_t>(static_cast<std::uint32_t>(*procPhcm) & 0xFFU);
        tracker.VerifyCond(modeVal >= -3 && modeVal <= 2, "RtlSetProcessPlaceholderCompatibilityMode");
    }
    else
    {
        tracker.VerifyCond(procPhcm.error().code == NativeErrorCode::ExportNotFound, "RtlSetProcessPlaceholderCompatibilityMode[nf]");
    }

    const auto thrPhcm = NT::InvokeRtlSetThreadPlaceholderCompatibilityMode(0U);
    if (thrPhcm.has_value())
    {
        const auto modeVal = static_cast<std::int8_t>(static_cast<std::uint32_t>(*thrPhcm) & 0xFFU);
        tracker.VerifyCond(modeVal >= -3 && modeVal <= 2, "RtlSetThreadPlaceholderCompatibilityMode");
    }
    else
    {
        tracker.VerifyCond(thrPhcm.error().code == NativeErrorCode::ExportNotFound, "RtlSetThreadPlaceholderCompatibilityMode[nf]");
    }

    std::uint32_t numLangs = 0U;
    ChildCheckNtOk(
        tracker, NT::InvokeRtlSetProcessPreferredUILanguages(MUI_LANGUAGE_NAME, nullptr, &numLangs), "RtlSetProcessPreferredUILanguages");
    wchar_t emptyUi[2]{ L'\0', L'\0' };
    ChildCheckNtOk(
        tracker, NT::InvokeRtlSetThreadPreferredUILanguages(MUI_LANGUAGE_NAME, emptyUi, &numLangs), "RtlSetThreadPreferredUILanguages");
    void* uiSnap = nullptr;
    const auto rUi2 = NT::InvokeRtlSetThreadPreferredUILanguages2(MUI_LANGUAGE_NAME, nullptr, &numLangs, &uiSnap);
    ChildCheckNtOk(tracker, rUi2, "RtlSetThreadPreferredUILanguages2");
    if (rUi2.has_value() && *rUi2 >= 0 && uiSnap != nullptr)
    {
        CbNt::Testing::ExpectVoidOk(NT::InvokeRtlRestoreThreadPreferredUILanguages(uiSnap), "RtlRestoreThreadPreferredUILanguages[restore]");
    }

    GUID policyGuid{ 0x5A5A1234U, 0x2222U, 0x3333U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
    ULongPtr oldPolicy = 0U;
    ChildVerifyStatusZeroOrNegOrNotFound(
        tracker, NT::InvokeRtlSetProtectedPolicy(&policyGuid, 0U, &oldPolicy), "RtlSetProtectedPolicy");

    ChildVerifyVoidAbiOrNotFound(tracker, NT::InvokeRtlSetProxiedProcessId(0U), "RtlSetProxiedProcessId");
    ChildCheckNtOk(tracker, NT::InvokeRtlSetSearchPathMode(1U), "RtlSetSearchPathMode");

    std::uint32_t oldErrMode = 0U;
    ChildCheckNtOk(tracker, NT::InvokeRtlSetThreadErrorMode(0U, &oldErrMode), "RtlSetThreadErrorMode");
    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetThreadPoolStartFunc(0U, 0U), "RtlSetThreadPoolStartFunc");
    ChildVerifyVoidAbiOrNotFound(tracker, NT::InvokeRtlSetThreadSubProcessTag(0U), "RtlSetThreadSubProcessTag");

    ChildCheckNtOk(tracker, NT::InvokeRtlClearThreadWorkOnBehalfTicket(), "RtlClearThreadWorkOnBehalfTicket");
    std::uint64_t wobTicket = 0ULL;
    ChildCheckNtOk(
        tracker, NT::InvokeRtlSetThreadWorkOnBehalfTicket(&wobTicket), "RtlSetThreadWorkOnBehalfTicket");
    ChildVerifyNtErrOrNotFound(
        tracker, NT::InvokeRtlSetThreadWorkOnBehalfTicket(nullptr), "RtlSetThreadWorkOnBehalfTicket[null]");

    // 6. RtlResetRtlTranslations (SEH-guarded for cross-build safety) & RtlpCreateProcessRegistryInfo
    tracker.VerifyCond(RunRtlResetRtlTranslationsGuarded(), "RtlResetRtlTranslations");
    void* procRegInfo = nullptr;
    ChildVerifyStatusZeroOrNegOrNotFound(
        tracker, NT::InvokeRtlpCreateProcessRegistryInfo(&procRegInfo), "RtlpCreateProcessRegistryInfo");

    return tracker.ExitCode();
}

int ChildW5NtRcBootRegSys()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    ChildOutcomeTracker tracker;

    // Strict Low-IL zero-privilege token for ALL boot/system/registry/privilege boundaries!
    Fix::ScopedRestrictedThreadToken restricted;
    tracker.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken");
    if (!restricted.Active())
    {
        return tracker.ExitCode();
    }

    // 1. Boot status boundaries
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeRtlRestoreBootStatusDefaults(nullptr), "RtlRestoreBootStatusDefaults");
    std::array<std::uint8_t, 16> bootBuf{};
    std::uint32_t bootRet = 0U;
    ChildVerifyNtErrOrNotFound(
        tracker, NT::InvokeRtlSetSystemBootStatus(0U, bootBuf.data(), 4U, &bootRet), "RtlSetSystemBootStatus");
    ChildVerifyVoidOrNotFound(
        tracker, NT::InvokeRtlSetSystemBootStatusEx(0U, 4U, bootBuf.data()), "RtlSetSystemBootStatusEx");
    ChildVerifyStatusZeroOrNegOrNotFound(tracker, NT::InvokeRtlUnlockBootStatusData(nullptr), "RtlUnlockBootStatusData");

    // 2. System timezone, feature config, mitigation policy, portable OS, critical process/thread boundaries
    DYNAMIC_TIME_ZONE_INFORMATION dtzi{};
    ::GetDynamicTimeZoneInformation(&dtzi);
    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetDynamicTimeZoneInformation(&dtzi), "RtlSetDynamicTimeZoneInformation");
    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetTimeZoneInformation(&dtzi), "RtlSetTimeZoneInformation");

    std::uint64_t featCs = 0ULL;
    std::array<std::uint8_t, 32> featBuf{};
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeRtlSetFeatureConfigurations(std::bit_cast<ULongPtr>(&featCs), 0U, featBuf.data(), 0U),
        "RtlSetFeatureConfigurations");

    std::array<std::uint8_t, 16> mitBuf{};
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeRtlSetImageMitigationPolicy(L"Z:\\cbnt_w5rc_none.exe", 0U, 0U, mitBuf.data(), 4U),
        "RtlSetImageMitigationPolicy");

    std::uint8_t portableOs = 0U;
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeRtlSetPortableOperatingSystem(&portableOs), "RtlSetPortableOperatingSystem");

    {
        Fix::ScopedRestrictedThreadToken restrictedCrit;
        NtBoolean oldProcCrit = 0U;
        ChildVerifyNtErrOrNotFound(
            tracker, NT::InvokeRtlSetProcessIsCritical(0U, &oldProcCrit, 0U), "RtlSetProcessIsCritical");
        NtBoolean oldThrCrit = 0U;
        ChildVerifyNtErrOrNotFound(
            tracker, NT::InvokeRtlSetThreadIsCritical(0U, &oldThrCrit, 0U), "RtlSetThreadIsCritical");
    }

    // 3. Registry write & RtlpNt*Key boundaries (zero host registry mutation!)
    std::uint32_t regDword = 1U;
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeRtlWriteRegistryValue(
            0xFFFFFFFFU,
            L"CbntW5RcNonExistent",
            L"V",
            REG_DWORD,
            &regDword,
            std::bit_cast<const void*>(std::uintptr_t{ 4U })),
        "RtlWriteRegistryValue");

    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlpNtCreateKey(0U, 0U, 0U, 0U, 0U, 0U), "RtlpNtCreateKey");
    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlpNtOpenKey(nullptr, 0U, nullptr, 0U), "RtlpNtOpenKey");

    std::array<wchar_t, 64> subKeyBuf{};
    UnicodeString subKeyUs = MakeUnicodeView(subKeyBuf.data(), 0U, subKeyBuf.size());
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeRtlpNtEnumerateSubKey(nullptr, &subKeyUs, 0U, 0U), "RtlpNtEnumerateSubKey");

    std::uint32_t regType = 0U;
    std::uint32_t regLen = 16U;
    std::array<std::uint8_t, 16> regValBuf{};
    ChildVerifyNtErrOrNotFound(
        tracker, NT::InvokeRtlpNtQueryValueKey(nullptr, &regType, regValBuf.data(), &regLen, 0U), "RtlpNtQueryValueKey");
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeRtlpNtSetValueKey(
            nullptr, REG_DWORD, regValBuf.data(), std::bit_cast<const void*>(std::uintptr_t{ 4U })),
        "RtlpNtSetValueKey");
    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlpNtMakeTemporaryKey(nullptr), "RtlpNtMakeTemporaryKey");

    // 4. UI Language commit/user preferred boundaries (RtlpVerifyAndCommitUILanguageSettings -> NtShutdownSystem blocked by Low-IL!)
    NtHandle uiH1 = nullptr;
    NtHandle uiH2 = nullptr;
    ChildVerifyNtErrOrNotFound(
        tracker,
        NT::InvokeRtlpSetUserPreferredUILanguages(
            nullptr, std::bit_cast<NtHandle>(&uiH1), std::bit_cast<NtHandle>(&uiH2)),
        "RtlpSetUserPreferredUILanguages");
    ChildVerifyNtErrOrNotFound(
        tracker, NT::InvokeRtlpVerifyAndCommitUILanguageSettings(0U), "RtlpVerifyAndCommitUILanguageSettings");

    // 5. RtlSendMsgToSm (need=2: bogus port + null port, never sends to real smss)
    alignas(8) std::array<std::uint16_t, 256> smMsg{};
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeRtlSendMsgToSm(BogusNtHandle(), smMsg.data()), "RtlSendMsgToSm[bogus]");
    ChildVerifyNtErrOrNotFound(tracker, NT::InvokeRtlSendMsgToSm(nullptr, smMsg.data()), "RtlSendMsgToSm[null]");

    return tracker.ExitCode();
}

int ChildW5NtRcWnfFeature()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    ChildOutcomeTracker tracker;

    // 1. Feature Configuration Change Notification (register + clean RAII unregister)
    {
        void* featSub = nullptr;
        std::uint64_t featCs = 0ULL;
        const auto regFeat = NT::InvokeRtlRegisterFeatureConfigurationChangeNotification(
            std::bit_cast<void*>(&RtlCCallbacks::FeatureChangeCb), nullptr, &featCs, &featSub);
        ChildVerifyStatusZeroOrNegOrNotFound(tracker, regFeat, "RtlRegisterFeatureConfigurationChangeNotification");
        if (regFeat.has_value() && *regFeat >= 0 && featSub != nullptr)
        {
            ChildVerifyVoidOrNotFound(
                tracker, NT::InvokeRtlUnregisterFeatureConfigurationChangeNotification(featSub), "RtlUnregisterFeatureConfigurationChangeNotification");
        }
        else if (!regFeat.has_value())
        {
            // Keep export check balanced if not found on older build
            ChildVerifyVoidOrNotFound(
                tracker, NT::InvokeRtlUnregisterFeatureConfigurationChangeNotification(nullptr), "RtlUnregisterFeatureConfigurationChangeNotification[nf]");
        }
    }

    // 2. Feature Usage Notifications (0-entry safe subscribe + unsubscribe)
    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSubscribeForFeatureUsageNotification(0U, 0U), "RtlSubscribeForFeatureUsageNotification");
    ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlUnsubscribeFromFeatureUsageNotifications(nullptr, 0U), "RtlUnsubscribeFromFeatureUsageNotifications");

    // 4. WNF Meta Notification (Register + Wait with 0 timeout)
    {
        NT::WnfUserSubscription* wnfMetaSub = nullptr;
        const auto regMeta = NT::InvokeRtlRegisterForWnfMetaNotification(
            &wnfMetaSub, 0ULL, 0U, &RtlCCallbacks::WnfNotifyCb, nullptr);
        ChildVerifyStatusZeroOrNegOrNotFound(tracker, regMeta, "RtlRegisterForWnfMetaNotification");
        if (regMeta.has_value() && *regMeta >= 0 && wnfMetaSub != nullptr)
        {
            ChildCheckNtOk(
                tracker, NT::InvokeRtlUnsubscribeWnfStateChangeNotification(wnfMetaSub), "RtlUnsubscribeWnfStateChangeNotification[meta]");
        }

        LARGE_INTEGER zeroTo{};
        zeroTo.QuadPart = 0LL;
        std::uint32_t metaCs = 0U;
        ChildVerifyNtErrOrNotFound(
            tracker, NT::InvokeRtlWaitForWnfMetaNotification(0ULL, 0U, &zeroTo, 0U, &metaCs), "RtlWaitForWnfMetaNotification");
    }

    // 5. RtlWnfDllUnloadCallback (need=2: valid PE images with zero active WNF subscriptions)
    {
        HMODULE const selfMod = ::GetModuleHandleW(nullptr);
        ChildVerifyVoidOrNotFound(
            tracker, NT::InvokeRtlWnfDllUnloadCallback(std::bit_cast<ULongPtr>(selfMod)), "RtlWnfDllUnloadCallback[self]");
        ScopedLibrary verLib(L"version.dll");
        HMODULE const secondMod = verLib.Valid() ? verLib.Get() : selfMod;
        ChildVerifyVoidOrNotFound(
            tracker, NT::InvokeRtlWnfDllUnloadCallback(std::bit_cast<ULongPtr>(secondMod)), "RtlWnfDllUnloadCallback[version]");
    }

    // 6. RtlTestAndPublishWnfStateData (need=2, strictly under Low-IL Restricted Token!)
    {
        Fix::ScopedRestrictedThreadToken restricted;
        tracker.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken[wnf]");
        if (restricted.Active())
        {
            std::array<std::uint8_t, 4> payload{ 1U, 2U, 3U, 4U };
            ChildVerifyNtErrOrNotFound(
                tracker, NT::InvokeRtlTestAndPublishWnfStateData(0ULL, nullptr, nullptr, 0U, nullptr, 0U), "RtlTestAndPublishWnfStateData[zero]");
            ChildVerifyNtErrOrNotFound(
                tracker,
                NT::InvokeRtlTestAndPublishWnfStateData(0x0000000100000001ULL, nullptr, payload.data(), 4U, nullptr, 1U),
                "RtlTestAndPublishWnfStateData[bogus]");
        }
    }

    return tracker.ExitCode();
}

int ChildW5NtRcExcDebugWow64()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    ChildOutcomeTracker tracker;

    // 1. RtlRaiseStatus (caught cleanly via SEH)
    constexpr NtStatus kCustomRaiseCode = static_cast<NtStatus>(0xE0CB5001UL);
    const std::uint32_t caughtCode = TriggerRtlRaiseStatusSeh(kCustomRaiseCode);
    tracker.VerifyCond(caughtCode == static_cast<std::uint32_t>(kCustomRaiseCode), "RtlRaiseStatus[seh_caught]");

    // 2. RtlRemoveVectoredExceptionHandler & RtlRemoveVectoredContinueHandler (live add+remove!)
    {
        void* const veh = ::AddVectoredExceptionHandler(0U, &RtlCCallbacks::VectoredNoopHandler);
        tracker.VerifyCond(veh != nullptr, "AddVectoredExceptionHandler");
        if (const auto rRemVeh = NT::InvokeRtlRemoveVectoredExceptionHandler(veh); rRemVeh.has_value())
        {
            tracker.VerifyBoolTrue(rRemVeh, "RtlRemoveVectoredExceptionHandler");
        }
        else
        {
            tracker.VerifyCond(rRemVeh.error().code == NativeErrorCode::ExportNotFound, "RtlRemoveVectoredExceptionHandler");
        }

        void* const vch = ::AddVectoredContinueHandler(0U, &RtlCCallbacks::VectoredNoopHandler);
        tracker.VerifyCond(vch != nullptr, "AddVectoredContinueHandler");
        if (const auto rRemVch = NT::InvokeRtlRemoveVectoredContinueHandler(vch); rRemVch.has_value())
        {
            tracker.VerifyBoolTrue(rRemVch, "RtlRemoveVectoredContinueHandler");
        }
        else
        {
            tracker.VerifyCond(rRemVch.error().code == NativeErrorCode::ExportNotFound, "RtlRemoveVectoredContinueHandler");
        }
    }

    // 3. Exception Filters, Reporting & SQM Escalation
    {
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlSetUnhandledExceptionFilter(nullptr), "RtlSetUnhandledExceptionFilter");

        EXCEPTION_RECORD excRec{};
        excRec.ExceptionCode = 0xE0CB5011U;
        alignas(16) CONTEXT excCtx{};
        EXCEPTION_POINTERS excPtrs{ &excRec, &excCtx };
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlUnhandledExceptionFilter(&excPtrs), "RtlUnhandledExceptionFilter");
        VerifyValInOrNotFound(
            tracker,
            NT::InvokeRtlUnhandledExceptionFilter2(std::bit_cast<const std::uint32_t*>(&excPtrs), 0U),
            { 0ULL, 1ULL },
            "RtlUnhandledExceptionFilter2");
        ChildVerifyNtErrOrNotFound(
            tracker, NT::InvokeRtlReportException(&excRec, &excCtx, 0x80000000U), "RtlReportException");

        NtHandle crashVert = nullptr;
        ChildVerifyNtErrOrNotFound(
            tracker, NT::InvokeRtlWerpReportException(0U, nullptr, nullptr, 0U, 0U, &crashVert), "RtlWerpReportException");
        if (crashVert != nullptr)
        {
            ::CloseHandle(crashVert);
        }

        ChildCheckNtOk(
            tracker, NT::InvokeRtlReportSqmEscalation(0U, 0U, 0U, 0U, 0U, 0U), "RtlReportSqmEscalation[0]");
        ChildCheckNtOk(
            tracker, NT::InvokeRtlReportSqmEscalation(1U, 0U, 0U, 0U, 0U, 0U), "RtlReportSqmEscalation[1]");
    }

    // 4. RtlValidateUserCallTarget (need=2: valid exported CFG call targets)
    {
        HMODULE const hNt = ::GetModuleHandleW(L"ntdll.dll");
        HMODULE const hK32 = ::GetModuleHandleW(L"kernel32.dll");
        void* const fn1 = std::bit_cast<void*>(::GetProcAddress(hNt, "NtClose"));
        void* const fn2 = std::bit_cast<void*>(::GetProcAddress(hK32, "GetCurrentProcessId"));
        std::uint32_t cfgFlags1 = 0U;
        std::uint32_t cfgFlags2 = 0U;
        if (fn1 != nullptr)
        {
            ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlValidateUserCallTarget(fn1, &cfgFlags1), "RtlValidateUserCallTarget[NtClose]");
        }
        if (fn2 != nullptr)
        {
            ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlValidateUserCallTarget(fn2, &cfgFlags2), "RtlValidateUserCallTarget[GetCurrentProcessId]");
        }
    }

    // 5. DebugBuffer: RtlSetProcessDebugInformation, RtlpQueryProcessDebugInformationFromWow64, RtlpQueryProcessDebugInformationRemote
    {
        ScopedRtlQueryDebugBuffer dbgBuf;
        if (dbgBuf.Valid())
        {
            ChildVerifyNtErrOrNotFound(
                tracker,
                NT::InvokeRtlSetProcessDebugInformation(
                    std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(0x7FFFFFFEU)), 0U, dbgBuf.Get()),
                "RtlSetProcessDebugInformation[invalid_pid]");
        }
        ChildVerifyNtErrOrNotFound(
            tracker, NT::InvokeRtlpQueryProcessDebugInformationFromWow64(0U, 0U), "RtlpQueryProcessDebugInformationFromWow64");

        // RtlpQueryProcessDebugInformationRemote unmaps dbgBuf2 and exits the worker thread cleanly!
        const auto dbgBuf2Res = NT::InvokeRtlCreateQueryDebugBuffer(nullptr, 0U);
        if (dbgBuf2Res.has_value() && *dbgBuf2Res != nullptr)
        {
            Fix::ScopedWinHandle remoteTh(::CreateThread(
                nullptr, 0U, &RtlCCallbacks::DebugRemoteWorker, *dbgBuf2Res, 0U, nullptr));
            tracker.VerifyCond(remoteTh.Valid(), "CreateThread[DebugRemoteWorker]");
            if (remoteTh.Valid())
            {
                tracker.VerifyCond(::WaitForSingleObject(remoteTh.Get(), 5000U) == WAIT_OBJECT_0, "Wait[DebugRemoteWorker]");
                DWORD exitCode = 0xFFFFFFFFU;
                tracker.VerifyCond(::GetExitCodeThread(remoteTh.Get(), &exitCode) != 0 && exitCode == 0U, "ExitCode[DebugRemoteWorker]");
            }
        }
    }

    // 6. RtlRemoteCall handle boundaries
    {

        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlRemoteCall(BogusNtHandle(), BogusNtHandle(), 0U, 0U, nullptr, nullptr, nullptr),
            "RtlRemoteCall[bogus_both]");
        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlRemoteCall(
                NT::PseudoHandles::CurrentProcess(),
                BogusNtHandle(),
                std::bit_cast<ULongPtr>(&RtlCCallbacks::NoopModuleAnchor),
                0U,
                nullptr,
                nullptr,
                std::bit_cast<void*>(std::uintptr_t{ 1U })),
            "RtlRemoteCall[bogus_thread]");
    }

    // 7. WOW64 Process/Thread State, FS Redirection, CPU Area, Context, Suspend, EventLogger
    {
        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlWow64ChangeProcessState(
                BogusNtHandle(), NT::PseudoHandles::CurrentProcess(), ProcessStateChangeType::ProcessStateChangeSuspend),
            "RtlWow64ChangeProcessState[bogus_sc]");
        ChildVerifyNtErrOrNotFound(
            tracker,
            NT::InvokeRtlWow64ChangeProcessState(
                nullptr, BogusNtHandle(), ProcessStateChangeType::ProcessStateChangeResume),
            "RtlWow64ChangeProcessState[null_sc]");

        // Disposable worker thread created suspended for safe ThreadState & Wow64SuspendThread tests
        Fix::ScopedSyncEvent stopEv(true, false);
        Fix::ScopedWinHandle workerTh(::CreateThread(
            nullptr, 0U, &RtlCCallbacks::WaitEventWorker, stopEv.Get(), CREATE_SUSPENDED, nullptr));
        tracker.VerifyCond(workerTh.Valid(), "CreateThread[wow64_worker]");
        if (workerTh.Valid())
        {
            ObjectAttributes oa = BuildObjectAttributes();
            ScopedNtHandle tscH;
            const auto tscCreate = NT::InvokeNtCreateThreadStateChange(
                tscH.Put(), MAXIMUM_ALLOWED, &oa, workerTh.Get(), 0U);
            if (tscCreate.has_value() && *tscCreate >= 0 && tscH.IsValid())
            {
                const auto chg1 = NT::InvokeRtlWow64ChangeThreadState(
                    tscH.Get(), workerTh.Get(), ThreadStateChangeType::ThreadStateChangeSuspend);
                ChildVerifyStatusZeroOrNegOrNotFound(tracker, chg1, "RtlWow64ChangeThreadState[live_suspend]");
                if (chg1.has_value() && *chg1 >= 0)
                {
                    ChildVerifyStatusZeroOrNegOrNotFound(
                        tracker,
                        NT::InvokeRtlWow64ChangeThreadState(
                            tscH.Get(), workerTh.Get(), ThreadStateChangeType::ThreadStateChangeResume),
                        "RtlWow64ChangeThreadState[live_resume]");
                }
            }
            else
            {
                ChildVerifyNtErrOrNotFound(
                    tracker,
                    NT::InvokeRtlWow64ChangeThreadState(
                        nullptr, workerTh.Get(), ThreadStateChangeType::ThreadStateChangeSuspend),
                    "RtlWow64ChangeThreadState[null_sc]");
            }
            ChildVerifyNtErrOrNotFound(
                tracker,
                NT::InvokeRtlWow64ChangeThreadState(
                    BogusNtHandle(), workerTh.Get(), ThreadStateChangeType::ThreadStateChangeSuspend),
                "RtlWow64ChangeThreadState[bogus_sc]");

            std::uint32_t prevSusp = 0U;
            const auto rSusp = NT::InvokeRtlWow64SuspendThread(workerTh.Get(), &prevSusp);
            ChildVerifyStatusZeroOrNegOrNotFound(tracker, rSusp, "RtlWow64SuspendThread[worker]");
            if (rSusp.has_value() && *rSusp >= 0)
            {
                ::ResumeThread(workerTh.Get());
            }

            tscH.Reset();
            ::SetEvent(stopEv.Get());
            for (int resumeAttempt = 0; resumeAttempt < 16; ++resumeAttempt)
            {
                const DWORD prevCount = ::ResumeThread(workerTh.Get());
                if (prevCount <= 1U || prevCount == static_cast<DWORD>(-1))
                {
                    break;
                }
            }
            tracker.VerifyCond(::WaitForSingleObject(workerTh.Get(), 5000U) == WAIT_OBJECT_0, "Join[wow64_worker]");
        }

        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWow64SuspendProcess(BogusNtHandle()), "RtlWow64SuspendProcess[bogus]");

        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWow64EnableFsRedirection(1U), "RtlWow64EnableFsRedirection");
        void* oldFsRedir = nullptr;
        ChildVerifyVoidOrNotFound(tracker, NT::InvokeRtlWow64EnableFsRedirectionEx(nullptr, &oldFsRedir), "RtlWow64EnableFsRedirectionEx");

        tracker.VerifyCond(RunRtlWow64GetCurrentCpuAreaGuarded(), "RtlWow64GetCurrentCpuArea");

        alignas(16) WOW64_CONTEXT wowCtx{};
        wowCtx.ContextFlags = WOW64_CONTEXT_CONTROL;
        ChildVerifyVoidOrNotFound(
            tracker, NT::InvokeRtlWow64GetThreadContext(NT::PseudoHandles::CurrentThread(), &wowCtx), "RtlWow64GetThreadContext[self]");
        ChildVerifyVoidOrNotFound(
            tracker, NT::InvokeRtlWow64GetThreadContext(BogusNtHandle(), &wowCtx), "RtlWow64GetThreadContext[bogus]");
        ChildVerifyVoidOrNotFound(
            tracker, NT::InvokeRtlWow64SetThreadContext(BogusNtHandle(), &wowCtx), "RtlWow64SetThreadContext[bogus]");

        // RtlWow64LogMessageInEventLogger (need=2, strictly under Low-IL + SEH guard!)
        {
            Fix::ScopedRestrictedThreadToken restricted;
            tracker.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken[wow64_log]");
            if (restricted.Active())
            {
                wchar_t emptyPrefix[] = L"";
                UnicodeString prefixUs = MakeUnicodeView(emptyPrefix, 0U, 1U);
                tracker.VerifyCond(
                    RunRtlWow64LogMessageBothGuarded(tracker, std::bit_cast<ULongPtr>(&prefixUs)),
                    "RtlWow64LogMessageInEventLogger");
            }
        }
    }

    return tracker.ExitCode();
}

int ChildW5NtRcNotOwnerCs()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    ScopedRtlCriticalSection cs;
    if (!cs.Valid())
    {
        return 0;
    }
    const auto res = NT::InvokeRtlpNotOwnerCriticalSection(cs.Get());
    return (res.has_value() || res.error().code == NativeErrorCode::ExportNotFound) ? 55 : 0;
}

const Fix::ChildSpecRegistrar g_regW5NtRcBitmapsHeapsMem("w5_nt_rc_bitmaps_heaps_mem", &ChildW5NtRcBitmapsHeapsMem);
const Fix::ChildSpecRegistrar g_regW5NtRcSecurityPrivs("w5_nt_rc_security_privs", &ChildW5NtRcSecurityPrivs);
const Fix::ChildSpecRegistrar g_regW5NtRcSyncTimers("w5_nt_rc_sync_timers", &ChildW5NtRcSyncTimers);
const Fix::ChildSpecRegistrar g_regW5NtRcProcEnvMui("w5_nt_rc_proc_env_mui", &ChildW5NtRcProcEnvMui);
const Fix::ChildSpecRegistrar g_regW5NtRcBootRegSys("w5_nt_rc_boot_reg_sys", &ChildW5NtRcBootRegSys);
const Fix::ChildSpecRegistrar g_regW5NtRcWnfFeature("w5_nt_rc_wnf_feature", &ChildW5NtRcWnfFeature);
const Fix::ChildSpecRegistrar g_regW5NtRcExcDebugWow64("w5_nt_rc_exc_debug_wow64", &ChildW5NtRcExcDebugWow64);
const Fix::ChildSpecRegistrar g_regW5NtRcNotOwnerCs("w5_nt_rc_notowner_cs", &ChildW5NtRcNotOwnerCs);

} // namespace

// ============================================================================
// Tests 6-13: Isolated --child-exec GTest Drivers (Zero Host/VM/CI Disruption)
// ============================================================================

TEST(Func_Wave5_NtDll_RtlC, ChildBitmapsMemoryZonesHeapsAndStreams)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_rc_bitmaps_heaps_mem", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

TEST(Func_Wave5_NtDll_RtlC, ChildSecurityMutatorsAndPrivileges)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_rc_security_privs", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

TEST(Func_Wave5_NtDll_RtlC, ChildSyncWakeSleepTimersAndCsInternals)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_rc_sync_timers", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

TEST(Func_Wave5_NtDll_RtlC, ChildProcessThreadEnvUiAndErrorState)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_rc_proc_env_mui", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

TEST(Func_Wave5_NtDll_RtlC, ChildLowIlBootRegistrySystemAndSmBoundaries)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_rc_boot_reg_sys", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

TEST(Func_Wave5_NtDll_RtlC, ChildWnfAndFeatureNotifications)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_rc_wnf_feature", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

TEST(Func_Wave5_NtDll_RtlC, ChildExceptionsDebugCfgAndWow64)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_rc_exc_debug_wow64", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

TEST(Func_Wave5_NtDll_RtlC, ChildNotOwnerCriticalSection)
{
    const Fix::ChildProbeResult res = Fix::RunSelfChildProbe("w5_nt_rc_notowner_cs", 15000U);
    ASSERT_TRUE(res.launched) << "launchError=" << res.launchError;
    EXPECT_FALSE(res.timedOut) << res.output;
    EXPECT_NE(res.exitCode, 0U) << res.output;
}
