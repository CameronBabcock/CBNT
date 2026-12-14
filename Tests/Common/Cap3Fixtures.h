#pragma once

/// @file Cap3Fixtures.h
/// @brief Clean C++23 RAII fixture bank and exact outcome assertion helpers for
///        explicitly typed functional suites (`Func_Cap3_*`) across all 22 core DLLs.
///        Zero `reinterpret_cast`, zero `const_cast`, dual-arch x64 + Win32 clean.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <expected>
#include <initializer_list>
#include <ios>
#include <type_traits>

namespace CbNt::Testing::Cap3
{
constexpr std::size_t kMaxArity = 16U;
constexpr std::size_t kScratchBytes = 256U;
constexpr std::size_t kBackingBytes = 4096U;
constexpr std::uint32_t kSentinelLastError = 0x0BADF00DU;
constexpr std::uint64_t kInvalidHandleBits = 0x12345678ULL;
constexpr std::uint64_t kInvalidHwndBits = 0x00000000CAFEBABEULL;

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
inline constexpr GUID kInvalidGuid{
    0xFFFFFFFFU, 0xFFFFU, 0xFFFFU,
    { 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU }
};
inline constexpr GUID kIUnknownIid{
    0x00000000U, 0x0000U, 0x0000U,
    { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U }
};

struct NtUnicodeStr
{
    std::uint16_t length{ 0U };
    std::uint16_t maximumLength{ 0U };
    wchar_t* buffer{ nullptr };
};

struct NtAnsiStr
{
    std::uint16_t length{ 0U };
    std::uint16_t maximumLength{ 0U };
    char* buffer{ nullptr };
};

struct NtObjectAttr
{
    std::uint32_t length{ sizeof(NtObjectAttr) };
    HANDLE rootDirectory{ nullptr };
    NtUnicodeStr* objectName{ nullptr };
    std::uint32_t attributes{ 0U };
    void* securityDescriptor{ nullptr };
    void* securityQualityOfService{ nullptr };
};

struct NtIosb
{
    std::uintptr_t status{ 0U };
    std::uintptr_t information{ 0U };
};

struct NtClientId
{
    HANDLE uniqueProcess{ nullptr };
    HANDLE uniqueThread{ nullptr };
};

template <typename T>
[[nodiscard]] inline T FromBits(const std::uint64_t raw) noexcept
{
    if constexpr (std::is_same_v<T, bool>) { return raw != 0ULL; }
    else if constexpr (std::is_integral_v<T>) { return static_cast<T>(raw); }
    else if constexpr (std::is_enum_v<T>) { return static_cast<T>(static_cast<std::underlying_type_t<T>>(raw)); }
    else if constexpr (std::is_pointer_v<T>) { return std::bit_cast<T>(static_cast<std::uintptr_t>(raw)); }
    else if constexpr (std::is_floating_point_v<T>) { return static_cast<T>(raw); }
    else if constexpr (std::is_trivially_copyable_v<T> && sizeof(T) <= sizeof(std::uint64_t))
    {
        T out{};
        std::memcpy(&out, &raw, sizeof(T));
        return out;
    }
    else { return T{}; }
}

template <typename T>
[[nodiscard]] inline T FromPtr(const void* const p) noexcept
{
    return FromBits<T>(static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(p)));
}

template <typename T>
[[nodiscard]] inline T InvalidHandle() noexcept { return FromBits<T>(kInvalidHandleBits); }

template <typename T>
[[nodiscard]] inline T InvalidHwnd() noexcept { return FromBits<T>(kInvalidHwndBits); }

template <typename T>
[[nodiscard]] inline T InvalidGuidPtr() noexcept { return FromPtr<T>(&kInvalidGuid); }

class ScopedComInit final
{
public:
    ScopedComInit() noexcept
    {
        HMODULE ole32 = ::GetModuleHandleW(L"ole32.dll");
        if (ole32 == nullptr) { ole32 = ::LoadLibraryW(L"ole32.dll"); }
        if (ole32 != nullptr)
        {
            using TFnCoInit = std::int32_t(__stdcall*)(void*, std::uint32_t);
            const auto initFn = std::bit_cast<TFnCoInit>(::GetProcAddress(ole32, "CoInitializeEx"));
            m_uninit = std::bit_cast<TFnCoUninit>(::GetProcAddress(ole32, "CoUninitialize"));
            if (initFn != nullptr)
            {
                const std::int32_t hr = initFn(nullptr, 0x2U); // COINIT_APARTMENTTHREADED
                if (hr == 0 || hr == 1) { m_initialized = true; }
            }
        }
    }

    ScopedComInit(const ScopedComInit&) = delete;
    ScopedComInit& operator=(const ScopedComInit&) = delete;

    ~ScopedComInit() noexcept
    {
        if (m_initialized && m_uninit != nullptr) { m_uninit(); }
    }

private:
    using TFnCoUninit = void(__stdcall*)();
    TFnCoUninit m_uninit{ nullptr };
    bool m_initialized{ false };
};

class ScopedWsaInit final
{
public:
    ScopedWsaInit() noexcept
    {
        HMODULE ws2 = ::GetModuleHandleW(L"ws2_32.dll");
        if (ws2 == nullptr) { ws2 = ::LoadLibraryW(L"ws2_32.dll"); }
        if (ws2 != nullptr)
        {
            using TFnStartup = int(__stdcall*)(std::uint16_t, void*);
            const auto startFn = std::bit_cast<TFnStartup>(::GetProcAddress(ws2, "WSAStartup"));
            m_cleanup = std::bit_cast<TFnCleanup>(::GetProcAddress(ws2, "WSACleanup"));
            if (startFn != nullptr)
            {
                std::array<std::uint8_t, 512U> wsaData{};
                if (startFn(0x0202U, wsaData.data()) == 0) { m_initialized = true; }
            }
        }
    }

    ScopedWsaInit(const ScopedWsaInit&) = delete;
    ScopedWsaInit& operator=(const ScopedWsaInit&) = delete;

    [[nodiscard]] bool Valid() const noexcept { return m_initialized; }

    ~ScopedWsaInit() noexcept
    {
        if (m_initialized && m_cleanup != nullptr) { static_cast<void>(m_cleanup()); }
    }

private:
    using TFnCleanup = int(__stdcall*)();
    TFnCleanup m_cleanup{ nullptr };
    bool m_initialized{ false };
};

class RaiiBank final
{
public:
    RaiiBank() noexcept
    {
        m_uEmpty = { 0U, sizeof(m_emptyWBuf), m_emptyWBuf.data() };
        m_uSample = { 6U, sizeof(m_sampleWBuf), m_sampleWBuf.data() };
        m_uNonexist = {
            static_cast<std::uint16_t>((sizeof(m_nonexistWBuf) / sizeof(wchar_t) - 1U) * sizeof(wchar_t)),
            static_cast<std::uint16_t>(sizeof(m_nonexistWBuf)),
            m_nonexistWBuf.data()
        };
        m_aEmpty = { 0U, sizeof(m_emptyABuf), m_emptyABuf.data() };
        m_aSample = { 3U, sizeof(m_sampleABuf), m_sampleABuf.data() };
        m_oa.length = sizeof(NtObjectAttr);
        m_oa.objectName = &m_uNonexist;
        m_oa.attributes = 0x00000040U;
        m_cid.uniqueProcess = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(::GetCurrentProcessId()));
        m_cid.uniqueThread = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(::GetCurrentThreadId()));
    }

    ~RaiiBank() noexcept
    {
        if (m_event != nullptr) { ::CloseHandle(m_event); }
        if (m_regKey != nullptr) { ::RegCloseKey(m_regKey); }
        if (m_menu != nullptr) { ::DestroyMenu(m_menu); }
        if (m_hwnd != nullptr) { ::DestroyWindow(m_hwnd); }
        if (m_rgn != nullptr) { ::DeleteObject(m_rgn); }
        if (m_bmp != nullptr) { ::DeleteObject(m_bmp); }
        if (m_dc != nullptr) { ::DeleteDC(m_dc); }
        if (m_file != nullptr && m_file != INVALID_HANDLE_VALUE) { ::CloseHandle(m_file); }
    }

    RaiiBank(const RaiiBank&) = delete;
    RaiiBank& operator=(const RaiiBank&) = delete;

    void ResetError() noexcept { ::SetLastError(kSentinelLastError); }

    template <typename T>
    [[nodiscard]] T Scratch(const std::size_t idx) noexcept
    {
        auto& buf = m_bufs[idx % kMaxArity];
        std::memset(buf.data(), 0, buf.size());
        return FromPtr<T>(buf.data());
    }

    template <typename T>
    [[nodiscard]] T SizedStruct(const std::size_t idx, const std::uint32_t cbSize) noexcept
    {
        auto& buf = m_bufs[idx % kMaxArity];
        std::memset(buf.data(), 0, buf.size());
        std::memcpy(buf.data(), &cbSize, sizeof(cbSize));
        return FromPtr<T>(buf.data());
    }

    template <typename T>
    [[nodiscard]] T OutLen(const std::size_t idx, const std::uint64_t initial) noexcept
    {
        auto& slot = m_lens[idx % kMaxArity];
        slot = initial;
        return FromPtr<T>(&slot);
    }

    template <typename T> [[nodiscard]] T EmptyAnsiBuf() noexcept { return FromPtr<T>(m_emptyABuf.data()); }
    template <typename T> [[nodiscard]] T EmptyWideBuf() noexcept { return FromPtr<T>(m_emptyWBuf.data()); }
    template <typename T> [[nodiscard]] T SampleAnsiBuf() noexcept { return FromPtr<T>(m_sampleABuf.data()); }
    template <typename T> [[nodiscard]] T SampleWideBuf() noexcept { return FromPtr<T>(m_sampleWBuf.data()); }
    template <typename T> [[nodiscard]] T EmptyUstr() noexcept { return FromPtr<T>(&m_uEmpty); }
    template <typename T> [[nodiscard]] T SampleUstr() noexcept { return FromPtr<T>(&m_uSample); }
    template <typename T> [[nodiscard]] T NonexistUstr() noexcept { return FromPtr<T>(&m_uNonexist); }
    template <typename T> [[nodiscard]] T EmptyAstr() noexcept { return FromPtr<T>(&m_aEmpty); }
    template <typename T> [[nodiscard]] T SampleAstr() noexcept { return FromPtr<T>(&m_aSample); }
    template <typename T> [[nodiscard]] T NonexistObjAttr() noexcept { return FromPtr<T>(&m_oa); }
    template <typename T> [[nodiscard]] T Iosb() noexcept { m_iosb = {}; return FromPtr<T>(&m_iosb); }
    template <typename T> [[nodiscard]] T SelfClientId() noexcept { return FromPtr<T>(&m_cid); }

    template <typename T> [[nodiscard]] T LiveFile() noexcept { return FromPtr<T>(RawFile()); }
    template <typename T> [[nodiscard]] T LiveDc() noexcept { return FromPtr<T>(RawDc()); }
    template <typename T> [[nodiscard]] T LiveBitmap() noexcept { return FromPtr<T>(RawBitmap()); }
    template <typename T> [[nodiscard]] T LiveRegion() noexcept { return FromPtr<T>(RawRegion()); }
    template <typename T> [[nodiscard]] T LiveWindow() noexcept { return FromPtr<T>(RawWindow()); }
    template <typename T> [[nodiscard]] T LiveMenu() noexcept { return FromPtr<T>(RawMenu()); }
    template <typename T> [[nodiscard]] T LiveRegKey() noexcept { return FromPtr<T>(RawRegKey()); }
    template <typename T> [[nodiscard]] T LiveModule() noexcept { return FromPtr<T>(RawModule()); }
    template <typename T> [[nodiscard]] T LiveEvent() noexcept { return FromPtr<T>(RawEvent()); }

private:
    [[nodiscard]] HANDLE RawFile() noexcept
    {
        if (m_file == nullptr)
        {
            wchar_t path[MAX_PATH]{};
            if (::GetModuleFileNameW(nullptr, path, MAX_PATH) > 0U)
            {
                m_file = ::CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                       nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
                if (m_file == INVALID_HANDLE_VALUE) { m_file = nullptr; }
            }
        }
        return m_file;
    }

    [[nodiscard]] HDC RawDc() noexcept
    {
        if (m_dc == nullptr) { m_dc = ::CreateCompatibleDC(nullptr); }
        return m_dc;
    }

    [[nodiscard]] HBITMAP RawBitmap() noexcept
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
            m_bmp = ::CreateDIBSection(RawDc(), &bmi, DIB_RGB_COLORS, &bits, nullptr, 0U);
        }
        return m_bmp;
    }

    [[nodiscard]] HRGN RawRegion() noexcept
    {
        if (m_rgn == nullptr) { m_rgn = ::CreateRectRgn(0, 0, 16, 16); }
        return m_rgn;
    }

    [[nodiscard]] HWND RawWindow() noexcept
    {
        if (m_hwnd == nullptr)
        {
            m_hwnd = ::CreateWindowExW(0U, L"STATIC", L"CbntCap3Msg", 0U, 0, 0, 0, 0,
                                       HWND_MESSAGE, nullptr, ::GetModuleHandleW(nullptr), nullptr);
        }
        return m_hwnd;
    }

    [[nodiscard]] HMENU RawMenu() noexcept
    {
        if (m_menu == nullptr) { m_menu = ::CreatePopupMenu(); }
        return m_menu;
    }

    [[nodiscard]] HKEY RawRegKey() noexcept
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

    [[nodiscard]] HMODULE RawModule() noexcept
    {
        if (m_ntdll == nullptr) { m_ntdll = ::GetModuleHandleW(L"ntdll.dll"); }
        return m_ntdll;
    }

    [[nodiscard]] HANDLE RawEvent() noexcept
    {
        if (m_event == nullptr) { m_event = ::CreateEventW(nullptr, TRUE, FALSE, nullptr); }
        return m_event;
    }

    alignas(16) std::array<std::array<std::uint8_t, kBackingBytes>, kMaxArity> m_bufs{};
    alignas(8) std::array<std::uint64_t, kMaxArity> m_lens{};
    std::array<char, 4U> m_emptyABuf{ '\0' };
    std::array<wchar_t, 4U> m_emptyWBuf{ L'\0' };
    std::array<char, 8U> m_sampleABuf{ '1', '2', '3', '\0' };
    std::array<wchar_t, 8U> m_sampleWBuf{ L'1', L'2', L'3', L'\0' };
    std::array<wchar_t, 36U> m_nonexistWBuf{
        L'\\', L'?', L'?', L'\\', L'Z', L':', L'\\', L'_', L'_', L'n', L'o', L'n',
        L'e', L'x', L'i', L's', L't', L'_', L'_', L'\0'
    };
    NtUnicodeStr m_uEmpty{};
    NtUnicodeStr m_uSample{};
    NtUnicodeStr m_uNonexist{};
    NtAnsiStr m_aEmpty{};
    NtAnsiStr m_aSample{};
    NtObjectAttr m_oa{};
    NtIosb m_iosb{};
    NtClientId m_cid{};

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

template <typename T, typename ErrT>
inline __declspec(noinline) void ExpectExactOutcome(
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
            if (std::isnan(expVal)) { EXPECT_TRUE(std::isnan(got)) << label; }
            else { EXPECT_EQ(std::bit_cast<std::uint64_t>(got), expectedBits) << label; }
        }
        else
        {
            const float expVal = std::bit_cast<float>(static_cast<std::uint32_t>(expectedBits));
            if (std::isnan(expVal)) { EXPECT_TRUE(std::isnan(got)) << label; }
            else { EXPECT_EQ(std::bit_cast<std::uint32_t>(got), static_cast<std::uint32_t>(expectedBits)) << label; }
        }
    }
    else if constexpr (std::is_pointer_v<T>)
    {
        const std::uintptr_t got = std::bit_cast<std::uintptr_t>(*res);
        if (expectedBits == 0ULL) { EXPECT_EQ(got, static_cast<std::uintptr_t>(0U)) << label; }
        else if (expectedBits == 0xFFFFFFFFFFFFFFFFULL || expectedBits == 0xFFFFFFFFULL)
        {
            EXPECT_EQ(got, static_cast<std::uintptr_t>(-1)) << label;
        }
        else if (expectedBits < 0x10000ULL) { EXPECT_EQ(got, static_cast<std::uintptr_t>(expectedBits)) << label; }
        else { EXPECT_NE(got, static_cast<std::uintptr_t>(0U)) << label; }
    }
    else if constexpr (std::is_same_v<T, bool>)
    {
        EXPECT_EQ(*res, (expectedBits & 0xFFULL) != 0ULL) << label;
    }
    else if constexpr (std::is_integral_v<T>)
    {
        std::uint64_t got = CbNt::Testing::Detail::ToUnsigned64(*res);
        std::uint64_t expMasked = expectedBits;
        if constexpr (sizeof(T) == 1U) { got &= 0xFFULL; expMasked &= 0xFFULL; }
        else if constexpr (sizeof(T) == 2U) { got &= 0xFFFFULL; expMasked &= 0xFFFFULL; }
        else if constexpr (sizeof(T) == 4U) { got &= 0xFFFFFFFFULL; expMasked &= 0xFFFFFFFFULL; }
        EXPECT_EQ(got, expMasked) << label;
    }
    else if constexpr (std::is_enum_v<T>)
    {
        using UT = std::underlying_type_t<T>;
        EXPECT_EQ(static_cast<UT>(*res), static_cast<UT>(expectedBits)) << label;
    }
    else
    {
        EXPECT_EQ(CbNt::Testing::Detail::ToAuditBits(*res), expectedBits) << label;
    }

    if (checkGle)
    {
        EXPECT_EQ(actualGle, expectedGle) << label << " (GetLastError)";
    }
}

template <typename T, typename ErrT>
inline __declspec(noinline) void ExpectOutcomeOneOf(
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
        std::uint64_t got = CbNt::Testing::Detail::ToAuditBits(*res);
        if constexpr (sizeof(T) == 1U) { got &= 0xFFULL; }
        else if constexpr (sizeof(T) == 2U) { got &= 0xFFFFULL; }
        else if constexpr (sizeof(T) == 4U) { got &= 0xFFFFFFFFULL; }
        bool matched = false;
        for (const std::uint64_t cand : allowedBits)
        {
            std::uint64_t expMasked = cand;
            if constexpr (sizeof(T) == 1U) { expMasked &= 0xFFULL; }
            else if constexpr (sizeof(T) == 2U) { expMasked &= 0xFFFFULL; }
            else if constexpr (sizeof(T) == 4U) { expMasked &= 0xFFFFFFFFULL; }
            if (got == expMasked)
            {
                matched = true;
                break;
            }
        }
        EXPECT_TRUE(matched) << label << " got=0x" << std::hex << got;
    }
}
} // namespace CbNt::Testing::Cap3
