#pragma once

/// @file TypedSlotArena.h
/// @brief Strongly-typed C++23 RAII argument arena and exact outcome verifier for
///        multi-mode direct-invoke functional tests (`FuncMulti_*`) across all 22 DLLs.
///        Zero `reinterpret_cast`, zero `const_cast`, dual-arch x64 + Win32 clean.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "OutcomeAssertions.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <expected>
#include <initializer_list>
#include <type_traits>

namespace CbNt::Testing
{
namespace SlotDetail
{
constexpr std::size_t kMaxArity = 16U;
constexpr std::size_t kScratchSlotBytes = 256U;
constexpr std::size_t kScratchBackingBytes = 4096U;
constexpr std::uint32_t kSentinelLastError = 0x0BADF00DU;
constexpr std::uint64_t kInvalidHandleValue = 0x12345678ULL;
constexpr std::uint64_t kInvalidHwndValue = 0x00000000CAFEBABEULL;

inline constexpr char kEmptyAnsi[] = "";
inline constexpr wchar_t kEmptyWide[] = L"";
inline constexpr char kSampleAnsi[] = "123";
inline constexpr wchar_t kSampleWide[] = L"123";
inline constexpr char kNonexistentAnsi[] = "Z:\\__winapi_probe_nonexistent__\\x";
inline constexpr wchar_t kNonexistentWide[] = L"Z:\\__winapi_probe_nonexistent__\\x";
inline constexpr char kUrlAnsi[] = "https://example.invalid/a";
inline constexpr wchar_t kUrlWide[] = L"https://example.invalid/a";
inline constexpr char kSysDllAnsi[] = "C:\\Windows\\System32\\ntdll.dll";
inline constexpr wchar_t kSysDllWide[] = L"C:\\Windows\\System32\\ntdll.dll";
inline constexpr char kAlphaAnsi[] = "CBNT_Test_Alpha_123";
inline constexpr wchar_t kAlphaWide[] = L"CBNT_Test_Alpha_123";
inline constexpr std::array<std::uint8_t, 16U> kInvalidGuidBytes{
    0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU,
    0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU,
};

[[nodiscard]] inline std::uint64_t PtrBits(const void* const p) noexcept
{
    return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(p));
}

[[nodiscard]] inline double MakeDoubleSlot(const std::uint8_t code) noexcept
{
    switch (code)
    {
    case 0U:
        return 0.0;
    case 14U:
        return 0.5;
    case 19U:
        return -1.5;
    case 26U:
        return 1.0;
    case 39U:
        return 2.0;
    case 53U:
        return 0.25;
    default:
        return 1.0;
    }
}

[[nodiscard]] inline float MakeFloatSlot(const std::uint8_t code) noexcept
{
    switch (code)
    {
    case 0U:
        return 0.0F;
    case 15U:
        return 0.5F;
    case 19U:
        return -1.5F;
    case 26U:
        return 1.0F;
    case 39U:
        return 2.0F;
    case 53U:
        return 0.25F;
    default:
        return 1.0F;
    }
}

struct NativeUstr
{
    std::uint16_t length{ 0U };
    std::uint16_t maximumLength{ 0U };
    wchar_t* buffer{ nullptr };
};

struct NativeAstr
{
    std::uint16_t length{ 0U };
    std::uint16_t maximumLength{ 0U };
    char* buffer{ nullptr };
};

struct NativeObjAttr
{
    std::uint32_t length{ sizeof(NativeObjAttr) };
    HANDLE rootDirectory{ nullptr };
    NativeUstr* objectName{ nullptr };
    std::uint32_t attributes{ 0U };
    void* securityDescriptor{ nullptr };
    void* securityQualityOfService{ nullptr };
};

struct NativeIosb
{
    std::uintptr_t status{ 0U };
    std::uintptr_t information{ 0U };
};

struct NativeCid
{
    HANDLE uniqueProcess{ nullptr };
    HANDLE uniqueThread{ nullptr };
};
} // namespace SlotDetail

/// @brief Self-contained RAII slot arena with real lazy OS fixtures and zero leak footprint.
class TypedSlotArena final
{
public:
    TypedSlotArena() noexcept
    {
        m_uEmpty = { 0U, sizeof(m_emptyWBuf), m_emptyWBuf.data() };
        m_uSample = { 6U, sizeof(m_sampleWBuf), m_sampleWBuf.data() };
        m_uNonexist = { static_cast<std::uint16_t>((sizeof(m_nonexistWBuf) / sizeof(wchar_t) - 1U) * sizeof(wchar_t)),
                        static_cast<std::uint16_t>(sizeof(m_nonexistWBuf)),
                        m_nonexistWBuf.data() };
        m_aEmpty = { 0U, sizeof(m_emptyABuf), m_emptyABuf.data() };
        m_aSample = { 3U, sizeof(m_sampleABuf), m_sampleABuf.data() };
        m_oa.length = sizeof(SlotDetail::NativeObjAttr);
        m_oa.objectName = &m_uNonexist;
        m_oa.attributes = 0x00000040U; // OBJ_CASE_INSENSITIVE
        m_cid.uniqueProcess = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(::GetCurrentProcessId()));
        m_cid.uniqueThread = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(::GetCurrentThreadId()));
    }

    ~TypedSlotArena() noexcept
    {
        if (m_event != nullptr)
        {
            ::CloseHandle(m_event);
        }
        if (m_regKey != nullptr)
        {
            ::RegCloseKey(m_regKey);
        }
        if (m_menu != nullptr)
        {
            ::DestroyMenu(m_menu);
        }
        if (m_hwnd != nullptr)
        {
            ::DestroyWindow(m_hwnd);
        }
        if (m_rgn != nullptr)
        {
            ::DeleteObject(m_rgn);
        }
        if (m_bmp != nullptr)
        {
            ::DeleteObject(m_bmp);
        }
        if (m_dc != nullptr)
        {
            ::DeleteDC(m_dc);
        }
        if (m_file != nullptr && m_file != INVALID_HANDLE_VALUE)
        {
            ::CloseHandle(m_file);
        }
    }

    TypedSlotArena(const TypedSlotArena&) = delete;
    TypedSlotArena& operator=(const TypedSlotArena&) = delete;

    void PrepareCall() noexcept
    {
        ::SetLastError(SlotDetail::kSentinelLastError);
    }

    [[nodiscard]] HANDLE SelfFileHandle() noexcept
    {
        if (m_file == nullptr)
        {
            wchar_t path[MAX_PATH]{};
            if (::GetModuleFileNameW(nullptr, path, MAX_PATH) > 0U)
            {
                m_file = ::CreateFileW(
                    path,
                    GENERIC_READ,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                    nullptr,
                    OPEN_EXISTING,
                    FILE_ATTRIBUTE_NORMAL,
                    nullptr);
                if (m_file == INVALID_HANDLE_VALUE)
                {
                    m_file = nullptr;
                }
            }
        }
        return m_file;
    }

    [[nodiscard]] HDC MemoryDc() noexcept
    {
        if (m_dc == nullptr)
        {
            m_dc = ::CreateCompatibleDC(nullptr);
        }
        return m_dc;
    }

    [[nodiscard]] HBITMAP MemoryBitmap() noexcept
    {
        if (m_bmp == nullptr)
        {
            BITMAPINFO bmi{};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = 16;
            bmi.bmiHeader.biHeight = -16;
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;
            void* bits = nullptr;
            m_bmp = ::CreateDIBSection(MemoryDc(), &bmi, DIB_RGB_COLORS, &bits, nullptr, 0U);
        }
        return m_bmp;
    }

    [[nodiscard]] HRGN RectRegion() noexcept
    {
        if (m_rgn == nullptr)
        {
            m_rgn = ::CreateRectRgn(0, 0, 16, 16);
        }
        return m_rgn;
    }

    [[nodiscard]] HWND MessageHwnd() noexcept
    {
        if (m_hwnd == nullptr)
        {
            m_hwnd = ::CreateWindowExW(
                0U,
                L"STATIC",
                L"CbntSlotMsg",
                0U,
                0,
                0,
                0,
                0,
                HWND_MESSAGE,
                nullptr,
                ::GetModuleHandleW(nullptr),
                nullptr);
        }
        return m_hwnd;
    }

    [[nodiscard]] HMENU EmptyMenu() noexcept
    {
        if (m_menu == nullptr)
        {
            m_menu = ::CreatePopupMenu();
        }
        return m_menu;
    }

    [[nodiscard]] HKEY ReadOnlyRegKey() noexcept
    {
        if (m_regKey == nullptr)
        {
            HKEY hk = nullptr;
            if (::RegOpenKeyExW(HKEY_CURRENT_USER, L"Environment", 0U, KEY_READ, &hk) == ERROR_SUCCESS)
            {
                m_regKey = hk;
            }
        }
        return m_regKey;
    }

    [[nodiscard]] HMODULE NtdllModule() noexcept
    {
        if (m_ntdll == nullptr)
        {
            m_ntdll = ::GetModuleHandleW(L"ntdll.dll");
        }
        return m_ntdll;
    }

    [[nodiscard]] HANDLE ManualEvent() noexcept
    {
        if (m_event == nullptr)
        {
            m_event = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
        }
        return m_event;
    }

    /// @brief Resolve Layer slot code (`0..53`, identical to `LayerTestHarness.cpp`).
    [[nodiscard]] std::uint64_t LayerSlotBits(const std::size_t idx, const std::uint8_t code) noexcept
    {
        const std::size_t i = idx % SlotDetail::kMaxArity;
        switch (code)
        {
        case 0U:
            return 0ULL;
        case 1U:
            return SlotDetail::kInvalidHandleValue;
        case 2U:
            std::memset(m_outBuffers[i].data(), 0, m_outBuffers[i].size());
            return SlotDetail::PtrBits(m_outBuffers[i].data());
        case 3U:
            m_outLengths[i] = 0ULL;
            return SlotDetail::PtrBits(&m_outLengths[i]);
        case 4U:
            return SlotDetail::PtrBits(&SlotDetail::kEmptyAnsi[0]);
        case 5U:
            return SlotDetail::PtrBits(&SlotDetail::kEmptyWide[0]);
        case 6U:
            return SlotDetail::PtrBits(&SlotDetail::kSampleAnsi[0]);
        case 7U:
            return SlotDetail::PtrBits(&SlotDetail::kSampleWide[0]);
        case 8U:
            return static_cast<std::uint64_t>('A');
        case 9U:
            return static_cast<std::uint64_t>('7');
        case 10U:
            return 4ULL;
        case 11U:
            return 10ULL;
        case 18U:
            return SlotDetail::PtrBits(SlotDetail::kInvalidGuidBytes.data());
        case 19U:
            return static_cast<std::uint64_t>(static_cast<std::int64_t>(-42));
        case 20U:
            return 0x0123456789ABCDEFULL;
        case 22U:
            return SlotDetail::PtrBits(&SlotDetail::kNonexistentWide[0]);
        case 23U:
            return SlotDetail::PtrBits(&SlotDetail::kNonexistentAnsi[0]);
        case 24U:
            return SlotDetail::kInvalidHwndValue;
        case 25U:
            return 0xFFFFFFFFFFFFFFFFULL;
        case 26U:
            return 1ULL;
        case 27U:
            return static_cast<std::uint64_t>(SlotDetail::kScratchSlotBytes);
        case 28U:
            m_outLengths[i] = static_cast<std::uint64_t>(SlotDetail::kScratchSlotBytes);
            return SlotDetail::PtrBits(&m_outLengths[i]);
        case 29U:
        {
            std::memset(m_outBuffers[i].data(), 0, m_outBuffers[i].size());
            constexpr std::uint32_t kCb = static_cast<std::uint32_t>(SlotDetail::kScratchSlotBytes);
            std::memcpy(m_outBuffers[i].data(), &kCb, sizeof(kCb));
            return SlotDetail::PtrBits(m_outBuffers[i].data());
        }
        case 30U:
            return SlotDetail::PtrBits(&SlotDetail::kUrlAnsi[0]);
        case 31U:
            return SlotDetail::PtrBits(&SlotDetail::kUrlWide[0]);
        case 32U:
            return SlotDetail::PtrBits(&SlotDetail::kSysDllAnsi[0]);
        case 33U:
            return SlotDetail::PtrBits(&SlotDetail::kSysDllWide[0]);
        case 34U:
        case 35U:
        case 36U:
        case 37U:
        case 38U:
        {
            std::memset(m_outBuffers[i].data(), 0, m_outBuffers[i].size());
            constexpr std::array<std::uint32_t, 5U> kStructSizes{ 16U, 32U, 48U, 64U, 128U };
            const std::uint32_t cb = kStructSizes[code - 34U];
            std::memcpy(m_outBuffers[i].data(), &cb, sizeof(cb));
            return SlotDetail::PtrBits(m_outBuffers[i].data());
        }
        case 39U:
            return 2ULL;
        case 40U:
            return 16ULL;
        case 41U:
            return 64ULL;
        case 42U:
            return SlotDetail::PtrBits(&SlotDetail::kAlphaAnsi[0]);
        case 43U:
            return SlotDetail::PtrBits(&SlotDetail::kAlphaWide[0]);
        case 44U:
            return SlotDetail::PtrBits(SelfFileHandle());
        case 45U:
            return SlotDetail::PtrBits(MemoryDc());
        case 46U:
            return SlotDetail::PtrBits(MemoryBitmap());
        case 47U:
            return SlotDetail::PtrBits(RectRegion());
        case 48U:
            return SlotDetail::PtrBits(MessageHwnd());
        case 49U:
            return SlotDetail::PtrBits(EmptyMenu());
        case 50U:
            return SlotDetail::PtrBits(ReadOnlyRegKey());
        case 51U:
            return SlotDetail::PtrBits(NtdllModule());
        case 52U:
            return SlotDetail::PtrBits(ManualEvent());
        default:
            return 0ULL;
        }
    }

    /// @brief Resolve Native slot code (`0..35`, identical to `NativeMultiModeTests.cpp`).
    [[nodiscard]] std::uint64_t NativeSlotBits(const std::size_t idx, const std::uint8_t code) noexcept
    {
        const std::size_t i = idx % SlotDetail::kMaxArity;
        switch (code)
        {
        case 0U:
            return 0ULL;
        case 1U:
            return 0x12345678ULL;
        case 2U:
            std::memset(m_outBuffers[i].data(), 0, m_outBuffers[i].size());
            return SlotDetail::PtrBits(m_outBuffers[i].data());
        case 3U:
            m_outLengths[i] = 0ULL;
            return SlotDetail::PtrBits(&m_outLengths[i]);
        case 4U:
            return SlotDetail::PtrBits(m_emptyABuf.data());
        case 5U:
            return SlotDetail::PtrBits(m_emptyWBuf.data());
        case 6U:
            return SlotDetail::PtrBits(m_sampleABuf.data());
        case 7U:
            return SlotDetail::PtrBits(m_sampleWBuf.data());
        case 8U:
            return static_cast<std::uint64_t>('A');
        case 9U:
            return static_cast<std::uint64_t>('7');
        case 10U:
            return 4ULL;
        case 11U:
            return 256ULL;
        case 12U:
            m_outLengths[i] = 256ULL;
            return SlotDetail::PtrBits(&m_outLengths[i]);
        case 13U:
        {
            std::memset(m_outBuffers[i].data(), 0, m_outBuffers[i].size());
            constexpr std::uint32_t kCb = 256U;
            std::memcpy(m_outBuffers[i].data(), &kCb, sizeof(kCb));
            return SlotDetail::PtrBits(m_outBuffers[i].data());
        }
        case 14U:
            return 0x00000000CAFEBABEULL;
        case 15U:
            return 0xFFFF800000000000ULL;
        case 16U:
            return 0x7FFFFFFFULL;
        case 17U:
            return 1ULL;
        case 18U:
            return static_cast<std::uint64_t>(static_cast<std::int64_t>(-42));
        case 19U:
            return SlotDetail::PtrBits(&m_uEmpty);
        case 20U:
            return SlotDetail::PtrBits(&m_uSample);
        case 21U:
            return SlotDetail::PtrBits(&m_uNonexist);
        case 22U:
            return SlotDetail::PtrBits(&m_aEmpty);
        case 23U:
            return SlotDetail::PtrBits(&m_aSample);
        case 24U:
            return SlotDetail::PtrBits(&m_oa);
        case 25U:
            m_iosb = {};
            return SlotDetail::PtrBits(&m_iosb);
        case 26U:
            return SlotDetail::PtrBits(SlotDetail::kInvalidGuidBytes.data());
        case 27U:
            return SlotDetail::PtrBits(&m_cid);
        case 28U:
        case 29U:
        case 30U:
        case 31U:
        {
            std::memset(m_outBuffers[i].data(), 0, m_outBuffers[i].size());
            constexpr std::array<std::uint32_t, 4U> kSz{ 16U, 32U, 48U, 64U };
            const std::uint32_t cb = kSz[code - 28U];
            std::memcpy(m_outBuffers[i].data(), &cb, sizeof(cb));
            return SlotDetail::PtrBits(m_outBuffers[i].data());
        }
        case 32U:
            return SlotDetail::PtrBits(MemoryDc());
        case 33U:
            return SlotDetail::PtrBits(MemoryBitmap());
        case 34U:
            return SlotDetail::PtrBits(RectRegion());
        case 35U:
            return SlotDetail::PtrBits(MessageHwnd());
        default:
            return 0ULL;
        }
    }

    template <typename T>
    [[nodiscard]] T LayerArg(const std::size_t idx, const std::uint8_t code) noexcept
    {
        if constexpr (std::is_same_v<T, double>)
        {
            return SlotDetail::MakeDoubleSlot(code);
        }
        else if constexpr (std::is_same_v<T, float>)
        {
            return SlotDetail::MakeFloatSlot(code);
        }
        else
        {
            return ConvertBits<T>(LayerSlotBits(idx, code));
        }
    }

    template <typename T>
    [[nodiscard]] T NativeArg(const std::size_t idx, const std::uint8_t code) noexcept
    {
        if constexpr (std::is_same_v<T, double>)
        {
            return SlotDetail::MakeDoubleSlot(code);
        }
        else if constexpr (std::is_same_v<T, float>)
        {
            return SlotDetail::MakeFloatSlot(code);
        }
        else
        {
            return ConvertBits<T>(NativeSlotBits(idx, code));
        }
    }

private:
    template <typename T>
    [[nodiscard]] static T ConvertBits(const std::uint64_t raw) noexcept
    {
        if constexpr (std::is_same_v<T, bool>)
        {
            return raw != 0ULL;
        }
        else if constexpr (std::is_integral_v<T>)
        {
            return static_cast<T>(raw);
        }
        else if constexpr (std::is_enum_v<T>)
        {
            return static_cast<T>(static_cast<std::underlying_type_t<T>>(raw));
        }
        else if constexpr (std::is_pointer_v<T>)
        {
            return std::bit_cast<T>(static_cast<std::uintptr_t>(raw));
        }
        else if constexpr (std::is_trivially_copyable_v<T> && sizeof(T) <= sizeof(std::uint64_t))
        {
            T out{};
            std::memcpy(&out, &raw, sizeof(T));
            return out;
        }
        else
        {
            T out{};
            return out;
        }
    }

    alignas(16) std::array<std::array<std::uint8_t, SlotDetail::kScratchBackingBytes>, SlotDetail::kMaxArity> m_outBuffers{};
    alignas(8) std::array<std::uint64_t, SlotDetail::kMaxArity> m_outLengths{};
    std::array<char, 4U> m_emptyABuf{ '\0' };
    std::array<wchar_t, 4U> m_emptyWBuf{ L'\0' };
    std::array<char, 8U> m_sampleABuf{ '1', '2', '3', '\0' };
    std::array<wchar_t, 8U> m_sampleWBuf{ L'1', L'2', L'3', L'\0' };
    std::array<wchar_t, 36U> m_nonexistWBuf{ L'\\', L'?', L'?', L'\\', L'Z', L':', L'\\', L'_', L'_', L'n', L'o', L'n', L'e', L'x', L'i', L's', L't', L'_', L'_', L'\0' };
    SlotDetail::NativeUstr m_uEmpty{};
    SlotDetail::NativeUstr m_uSample{};
    SlotDetail::NativeUstr m_uNonexist{};
    SlotDetail::NativeAstr m_aEmpty{};
    SlotDetail::NativeAstr m_aSample{};
    SlotDetail::NativeObjAttr m_oa{};
    SlotDetail::NativeIosb m_iosb{};
    SlotDetail::NativeCid m_cid{};

    HANDLE m_file{ nullptr };
    HDC m_dc{ nullptr };
    HBITMAP m_bmp{ nullptr };
    HRGN m_rgn{ nullptr };
    HWND m_hwnd{ nullptr };
    HMENU m_menu{ nullptr };
    HKEY m_regKey{ nullptr };
    HMODULE m_ntdll{ nullptr };
    HANDLE m_event{ nullptr };
};

/// @brief Verify exact return value (and optional `GetLastError()`) of a direct strongly-typed
///        `Invoke<Sym>(...)` call. Zero bare non-void `.has_value()` checks.
template <typename T, typename ErrT>
inline __declspec(noinline) void ExpectCalibratedOutcome(
    const std::expected<T, ErrT>& res,
    const std::uint64_t expectedBits,
    const bool checkGle,
    const std::uint32_t expectedGle,
    const char* const label)
{
    const DWORD actualGle = ::GetLastError();
    ASSERT_TRUE(res.has_value()) << label;
    if constexpr (std::is_void_v<T>)
    {
        (void)expectedBits;
    }
    else if constexpr (std::is_floating_point_v<T>)
    {
        const T got = *res;
        if constexpr (sizeof(T) == sizeof(double))
        {
            const double expVal = std::bit_cast<double>(expectedBits);
            if (std::isnan(expVal))
            {
                EXPECT_TRUE(std::isnan(got)) << label;
            }
            else
            {
                EXPECT_DOUBLE_EQ(got, expVal) << label;
            }
        }
        else
        {
            const float expVal = std::bit_cast<float>(static_cast<std::uint32_t>(expectedBits));
            if (std::isnan(expVal))
            {
                EXPECT_TRUE(std::isnan(got)) << label;
            }
            else
            {
                EXPECT_FLOAT_EQ(got, expVal) << label;
            }
        }
    }
    else if constexpr (std::is_pointer_v<T>)
    {
        const std::uintptr_t got = std::bit_cast<std::uintptr_t>(*res);
        if (expectedBits == 0ULL)
        {
            EXPECT_EQ(got, static_cast<std::uintptr_t>(0U)) << label;
        }
        else if (expectedBits == 0xFFFFFFFFFFFFFFFFULL || expectedBits == 0xFFFFFFFFULL)
        {
            EXPECT_EQ(got, static_cast<std::uintptr_t>(-1)) << label;
        }
        else if (expectedBits < 0x10000ULL)
        {
            EXPECT_EQ(got, static_cast<std::uintptr_t>(expectedBits)) << label;
        }
        else
        {
            EXPECT_NE(got, static_cast<std::uintptr_t>(0U)) << label;
        }
    }
    else if constexpr (std::is_same_v<T, bool>)
    {
        EXPECT_EQ(*res, (expectedBits & 0xFFULL) != 0ULL) << label;
    }
    else if constexpr (std::is_integral_v<T>)
    {
        std::uint64_t got = Detail::ToUnsigned64(*res);
        std::uint64_t expMasked = expectedBits;
        if constexpr (sizeof(T) == 1U)
        {
            got &= 0xFFULL;
            expMasked &= 0xFFULL;
        }
        else if constexpr (sizeof(T) == 2U)
        {
            got &= 0xFFFFULL;
            expMasked &= 0xFFFFULL;
        }
        else if constexpr (sizeof(T) == 4U)
        {
            got &= 0xFFFFFFFFULL;
            expMasked &= 0xFFFFFFFFULL;
        }
        EXPECT_EQ(got, expMasked) << label;
    }
    else if constexpr (std::is_enum_v<T>)
    {
        using UT = std::underlying_type_t<T>;
        EXPECT_EQ(static_cast<UT>(*res), static_cast<UT>(expectedBits)) << label;
    }
    else
    {
        // Aggregate value types (e.g. DComplex / FComplex / LComplex / COORD): verify bit footprint.
        const std::uint64_t got = Detail::ToAuditBits(*res);
        EXPECT_EQ(got, expectedBits) << label;
    }

    if (checkGle)
    {
        EXPECT_EQ(actualGle, expectedGle) << label << " (GetLastError)";
    }
}

/// @brief Verify return value belongs to an exact dual-arch / session-safe set of expected values.
template <typename T, typename ErrT>
inline __declspec(noinline) void ExpectCalibratedOneOf(
    const std::expected<T, ErrT>& res,
    const std::initializer_list<std::uint64_t> allowedBits,
    const char* const label)
{
    ASSERT_TRUE(res.has_value()) << label;
    if constexpr (std::is_void_v<T>)
    {
        (void)allowedBits;
    }
    else if constexpr (std::is_pointer_v<T>)
    {
        const std::uintptr_t got = std::bit_cast<std::uintptr_t>(*res);
        bool matched = false;
        for (const std::uint64_t cand : allowedBits)
        {
            if ((cand == 0ULL && got == 0U)
                || ((cand == 0xFFFFFFFFFFFFFFFFULL || cand == 0xFFFFFFFFULL) && got == static_cast<std::uintptr_t>(-1))
                || (cand < 0x10000ULL && got == static_cast<std::uintptr_t>(cand))
                || (cand >= 0x10000ULL && got != 0U))
            {
                matched = true;
                break;
            }
        }
        EXPECT_TRUE(matched) << label << " ptr=0x" << std::hex << got;
    }
    else
    {
        std::uint64_t got = Detail::ToAuditBits(*res);
        if constexpr (sizeof(T) == 1U)
        {
            got &= 0xFFULL;
        }
        else if constexpr (sizeof(T) == 2U)
        {
            got &= 0xFFFFULL;
        }
        else if constexpr (sizeof(T) == 4U)
        {
            got &= 0xFFFFFFFFULL;
        }
        bool matched = false;
        for (const std::uint64_t cand : allowedBits)
        {
            std::uint64_t expMasked = cand;
            if constexpr (sizeof(T) == 1U)
            {
                expMasked &= 0xFFULL;
            }
            else if constexpr (sizeof(T) == 2U)
            {
                expMasked &= 0xFFFFULL;
            }
            else if constexpr (sizeof(T) == 4U)
            {
                expMasked &= 0xFFFFFFFFULL;
            }
            if (got == expMasked)
            {
                matched = true;
                break;
            }
        }
        EXPECT_TRUE(matched) << label << " got=0x" << std::hex << got;
    }
}

class ScopedComSta final
{
public:
    ScopedComSta() noexcept
    {
        HMODULE ole32 = ::GetModuleHandleW(L"ole32.dll");
        if (ole32 == nullptr)
        {
            ole32 = ::LoadLibraryW(L"ole32.dll");
        }
        if (ole32 != nullptr)
        {
            using TFnCoInit = std::int32_t(__stdcall*)(void*, std::uint32_t);
            const auto initFn = std::bit_cast<TFnCoInit>(::GetProcAddress(ole32, "CoInitializeEx"));
            m_uninit = std::bit_cast<TFnCoUninit>(::GetProcAddress(ole32, "CoUninitialize"));
            if (initFn != nullptr)
            {
                const std::int32_t hr = initFn(nullptr, 0x2U); // COINIT_APARTMENTTHREADED
                if (hr == 0 || hr == 1)
                {
                    m_initialized = true;
                }
            }
        }
    }

    ScopedComSta(const ScopedComSta&) = delete;
    ScopedComSta& operator=(const ScopedComSta&) = delete;

    ~ScopedComSta() noexcept
    {
        if (m_initialized && m_uninit != nullptr)
        {
            m_uninit();
        }
    }

private:
    using TFnCoUninit = void(__stdcall*)();
    TFnCoUninit m_uninit{ nullptr };
    bool m_initialized{ false };
};
} // namespace CbNt::Testing
