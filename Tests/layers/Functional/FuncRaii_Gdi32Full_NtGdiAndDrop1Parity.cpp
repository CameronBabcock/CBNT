/// @file FuncRaii_Gdi32Full_NtGdiAndDrop1Parity.cpp
/// @brief Clean C++23 RAII boundary and secondary-flow verification for `gdi32full.dll` remaining `drop_to_0` (`NtGdi*`, `Eng*`, `GdiEntry*`, `Gdi*EMF*`, `Ordinal_*`) and `drop_to_1` parity exports.
///        Zero `legacy slot-arena`, zero `legacy calibrated macros`, zero `Cap3Fixtures.h`,
///        zero `reinterpret_cast`/`const_cast`, zero GDI handle leaks, dual-arch x64 + Win32 safe.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/Gdi32FullExports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include <vector>

namespace
{
namespace GDI = CbNt::Layers::Gdi32Full;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectNtIn;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectVoidOk;

constexpr std::uint64_t kInvalidHwndBits = 0x00000000CAFEBABEULL;
constexpr std::uint64_t kInvalidHandleBits = 0x0000000012345678ULL;
constexpr std::uint32_t kInvalidFlags = 0xFFFFFFFFU;
constexpr char kEmptyAnsi[] = "";
constexpr char kSampleAnsi[] = "123";
constexpr wchar_t kEmptyWide[] = L"";
constexpr wchar_t kSampleWide[] = L"123";
constexpr wchar_t kAlphaWide[] = L"CBNT_Test_Alpha_123";
constexpr wchar_t kNonexistentWide[] = L"Z:\\__winapi_probe_nonexistent__\\x";

template <typename T>
[[nodiscard]] T BitsAs(const std::uint64_t raw) noexcept
{
    if constexpr (std::is_pointer_v<T>)
    {
        return std::bit_cast<T>(static_cast<std::uintptr_t>(raw));
    }
    else if constexpr (std::is_enum_v<T>)
    {
        return static_cast<T>(static_cast<std::underlying_type_t<T>>(raw));
    }
    else if constexpr (std::is_same_v<T, bool>)
    {
        return raw != 0ULL;
    }
    else
    {
        return static_cast<T>(raw);
    }
}

template <typename T>
[[nodiscard]] T MakeInvalid(const std::uint64_t invalidBits) noexcept
{
    return BitsAs<T>(invalidBits);
}

template <typename T>
[[nodiscard]] T PtrAs(const void* const ptr) noexcept
{
    return BitsAs<T>(static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(ptr)));
}

class ScopedLocalEvent final
{
public:
    ScopedLocalEvent() noexcept : m_h(::CreateEventW(nullptr, TRUE, FALSE, nullptr)) {}
    ScopedLocalEvent(const ScopedLocalEvent&) = delete;
    ScopedLocalEvent& operator=(const ScopedLocalEvent&) = delete;
    ~ScopedLocalEvent() noexcept
    {
        if (m_h != nullptr)
        {
            ::CloseHandle(m_h);
        }
    }
    [[nodiscard]] HANDLE Get() const noexcept { return m_h; }
    [[nodiscard]] bool Valid() const noexcept { return m_h != nullptr; }

private:
    HANDLE m_h{ nullptr };
};

class ScopedModuleReadFile final
{
public:
    ScopedModuleReadFile() noexcept
    {
        wchar_t path[MAX_PATH]{};
        if (::GetModuleFileNameW(nullptr, path, MAX_PATH) > 0U)
        {
            m_h = ::CreateFileW(
                path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (m_h == INVALID_HANDLE_VALUE)
            {
                m_h = nullptr;
            }
        }
    }
    ScopedModuleReadFile(const ScopedModuleReadFile&) = delete;
    ScopedModuleReadFile& operator=(const ScopedModuleReadFile&) = delete;
    ~ScopedModuleReadFile() noexcept
    {
        if (m_h != nullptr)
        {
            ::CloseHandle(m_h);
        }
    }
    [[nodiscard]] HANDLE Get() const noexcept { return m_h; }
    [[nodiscard]] bool Valid() const noexcept { return m_h != nullptr; }

private:
    HANDLE m_h{ nullptr };
};

struct alignas(16) AlignedSlot
{
    std::array<std::uint8_t, 4096U> data{};
};

class ScopedIoBuffers final
{
public:
    ScopedIoBuffers() : m_bufs(16U) {}
    ScopedIoBuffers(const ScopedIoBuffers&) = delete;
    ScopedIoBuffers& operator=(const ScopedIoBuffers&) = delete;

    template <typename T>
    [[nodiscard]] T ZeroBuf(const std::size_t slot) noexcept
    {
        auto& b = m_bufs[slot % m_bufs.size()].data;
        b.fill(0U);
        return PtrAs<T>(b.data());
    }

    template <typename T>
    [[nodiscard]] T SizedBuf(const std::size_t slot, const std::uint32_t cbSize) noexcept
    {
        auto& b = m_bufs[slot % m_bufs.size()].data;
        b.fill(0U);
        std::memcpy(b.data(), &cbSize, sizeof(cbSize));
        return PtrAs<T>(b.data());
    }

    template <typename T>
    [[nodiscard]] T OutSlot(const std::size_t slot, const std::uint64_t initial) noexcept
    {
        auto& v = m_counts[slot % m_counts.size()];
        v = initial;
        return PtrAs<T>(&v);
    }

private:
    std::vector<AlignedSlot> m_bufs;
    std::array<std::uint64_t, 16U> m_counts{};
};
} // namespace

// Group 1: EngComputeGlyphSet .. NtGdiAddFontResourceW
TEST(Func_Raii_Gdi32Full_NtGdiAndDrop1Parity, Group01_EngComputeGlyphSet)
{
    ScopedIoBuffers io;
    const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(kInvalidHwndBits));
    const HANDLE kInvalidHandle = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    const HDC kInvalidDc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    ScopedModuleReadFile liveFile;
    ASSERT_TRUE(liveFile.Valid());
    ExpectPtrNull(GDI::InvokeEngComputeGlyphSet(static_cast<std::int32_t>('A'), 1, 1), "EngComputeGlyphSet[calib_scalar_ch_a]");
    ExpectPtrNull(GDI::InvokeEngComputeGlyphSet(static_cast<std::int32_t>('A'), static_cast<std::int32_t>('A'), 256), "EngComputeGlyphSet[calib_typed_alpha_cap256]");
    ExpectValEq(GDI::InvokeEngDeletePalette(nullptr), 0ULL, "EngDeletePalette[null_zero]");
    ExpectValEq(GDI::InvokeEngDeletePalette(MakeInvalid<HPALETTE>(kInvalidHwndBits)), 0ULL, "EngDeletePalette[calib_invalid_handle_zero]");
    ExpectPtrNull(GDI::InvokeEngFindResource(kInvalidHandle, 1, 1, io.OutSlot<std::uint32_t*>(3U, 0ULL)), "EngFindResource[alt_flags_1]");
    ExpectPtrNull(GDI::InvokeEngFindResource(kInvalidHandle, 0, 0, io.OutSlot<std::uint32_t*>(3U, 256ULL)), "EngFindResource[calib_inv_h_scratch]");
    ExpectVoidOk(GDI::InvokeEngFreeModule(nullptr), "EngFreeModule[null_zero]");
    ExpectVoidOk(GDI::InvokeEngFreeModule(kInvalidHandle), "EngFreeModule[calib_invalid_handle_zero]");
    ExpectPtrNull(GDI::InvokeEngGetDriverName(io.ZeroBuf<void*>(0U)), "EngGetDriverName[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeEngGetDriverName(MakeInvalid<void*>(kInvalidHandleBits)), "EngGetDriverName[calib_inv_h_zero]");
    ExpectPtrNull(GDI::InvokeEngGetPrinterDataFileName(io.ZeroBuf<void*>(0U)), "EngGetPrinterDataFileName[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeEngGetPrinterDataFileName(MakeInvalid<void*>(kInvalidHandleBits)), "EngGetPrinterDataFileName[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeEngQueryEMFInfo(MakeInvalid<void*>(kInvalidHandleBits), io.SizedBuf<void*>(1U, 64U)), 0ULL, "EngQueryEMFInfo[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeEngQueryEMFInfo(MakeInvalid<void*>(kInvalidHandleBits), nullptr), 0ULL, "EngQueryEMFInfo[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGdiAddGlsBounds(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "GdiAddGlsBounds[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeGdiAddGlsBounds(0U, 0U), 0ULL, "GdiAddGlsBounds[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiAddGlsRecord(0U, 256U, io.SizedBuf<const void*>(2U, 256U), io.ZeroBuf<void*>(3U)), 0ULL, "GdiAddGlsRecord[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeGdiAddGlsRecord(0U, 0U, nullptr, nullptr), 0ULL, "GdiAddGlsRecord[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiConsoleTextOut(static_cast<void*>(kInvalidDc), io.ZeroBuf<void*>(1U), 1U, io.ZeroBuf<void*>(3U)), 0ULL, "GdiConsoleTextOut[alt_flags_1]");
    ExpectValEq(GDI::InvokeGdiConsoleTextOut(static_cast<void*>(kInvalidDc), io.ZeroBuf<void*>(1U), 0U, io.ZeroBuf<void*>(3U)), 0ULL, "GdiConsoleTextOut[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeGdiConvertBitmapV5(nullptr, 0U, 0U, 0), "GdiConvertBitmapV5[calib_null_zero]");
    ExpectPtrNull(GDI::InvokeGdiConvertBitmapV5(io.ZeroBuf<void*>(0U), 0U, 0U, 0), "GdiConvertBitmapV5[calib_typed_scratch]");
    ExpectPtrNull(GDI::InvokeGdiConvertToDevmodeW(io.ZeroBuf<const void*>(0U)), "GdiConvertToDevmodeW[calib_typed_scratch]");
    ExpectPtrNull(GDI::InvokeGdiConvertToDevmodeW(io.SizedBuf<const void*>(0U, 32U)), "GdiConvertToDevmodeW[calib_typed_sized32]");
    ExpectValEq(GDI::InvokeGdiDeleteSpoolFileHandle(nullptr), 0ULL, "GdiDeleteSpoolFileHandle[null_zero]");
    ExpectValEq(GDI::InvokeGdiDeleteSpoolFileHandle(kInvalidHandle), 0ULL, "GdiDeleteSpoolFileHandle[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGdiDrawStream(nullptr, 0U, nullptr), 0ULL, "GdiDrawStream[null_zero]");
    ExpectValEq(GDI::InvokeGdiDrawStream(kInvalidDc, 0U, io.ZeroBuf<std::uint32_t*>(2U)), 0ULL, "GdiDrawStream[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGdiEndDocEMF(nullptr), 0ULL, "GdiEndDocEMF[null_zero]");
    ExpectValEq(GDI::InvokeGdiEndDocEMF(kInvalidHandle), 0ULL, "GdiEndDocEMF[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGdiEndPageEMF(nullptr, 0U), 0ULL, "GdiEndPageEMF[null_zero]");
    ExpectValEq(GDI::InvokeGdiEndPageEMF(kInvalidHandle, 0U), 0ULL, "GdiEndPageEMF[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGdiEntry1(nullptr, nullptr), 0ULL, "GdiEntry1[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiEntry1(io.SizedBuf<void*>(0U, 256U), kInvalidDc), 0ULL, "GdiEntry1[calib_typed_scratch]");
    ExpectValEq(GDI::InvokeGdiEntry10(nullptr, nullptr), 0ULL, "GdiEntry10[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiEntry10(io.SizedBuf<void*>(0U, 256U), io.ZeroBuf<std::int32_t*>(1U)), 0ULL, "GdiEntry10[calib_typed_scratch]");
    ExpectValEq(GDI::InvokeGdiEntry11(nullptr, nullptr), 0ULL, "GdiEntry11[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiEntry11(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U)), 0ULL, "GdiEntry11[calib_typed_scratch]");
    ExpectVoidOk(GDI::InvokeGdiEntry12(nullptr, nullptr), "GdiEntry12[null_zero]");
    ExpectVoidOk(GDI::InvokeGdiEntry12(kInvalidDc, io.ZeroBuf<void*>(1U)), "GdiEntry12[calib_invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeGdiEntry14(nullptr, nullptr, 0), "GdiEntry14[calib_null_zero]");
    ExpectPtrNull(GDI::InvokeGdiEntry14(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), 0), "GdiEntry14[calib_typed_scratch]");
    ExpectValEq(GDI::InvokeGdiEntry15(nullptr, nullptr, nullptr), 0ULL, "GdiEntry15[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiEntry15(io.ZeroBuf<void*>(0U), kInvalidDc, io.ZeroBuf<void*>(2U)), 0ULL, "GdiEntry15[calib_typed_scratch]");
    ExpectValEq(GDI::InvokeGdiEntry16(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 1ULL, "GdiEntry16[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeGdiEntry16(0U, 0U, 0U), 1ULL, "GdiEntry16[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiEntry3(nullptr), 0ULL, "GdiEntry3[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiEntry3(io.SizedBuf<void*>(0U, 256U)), 0ULL, "GdiEntry3[calib_typed_scratch]");
    ExpectValEq(GDI::InvokeGdiEntry4(nullptr, 0), 0ULL, "GdiEntry4[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiEntry4(io.ZeroBuf<void*>(0U), static_cast<std::int32_t>('A')), 0ULL, "GdiEntry4[calib_typed_scratch]");
    ExpectValEq(GDI::InvokeGdiEntry5(nullptr), 0ULL, "GdiEntry5[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiEntry5(io.ZeroBuf<void*>(0U)), 0ULL, "GdiEntry5[calib_typed_scratch]");
    ExpectValEq(GDI::InvokeGdiEntry6(nullptr, nullptr), 0ULL, "GdiEntry6[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiEntry6(io.ZeroBuf<void*>(0U), kInvalidHwnd), 0ULL, "GdiEntry6[calib_typed_scratch]");
    ExpectPtrNull(GDI::InvokeGdiEntry7(nullptr, nullptr), "GdiEntry7[calib_null_zero]");
    ExpectPtrNull(GDI::InvokeGdiEntry7(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U)), "GdiEntry7[calib_typed_scratch]");
    ExpectValEq(GDI::InvokeGdiEntry8(nullptr), 0ULL, "GdiEntry8[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiEntry8(io.ZeroBuf<void*>(0U)), 0ULL, "GdiEntry8[calib_typed_scratch]");
    ExpectPtrNull(GDI::InvokeGdiEntry9(kInvalidDc, nullptr, 0U, nullptr, kInvalidHandle, 0U), "GdiEntry9[calib_inv_h_zero]");
    ExpectPtrNull(GDI::InvokeGdiEntry9(kInvalidDc, nullptr, 0U, nullptr, nullptr, 0U), "GdiEntry9[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGdiGetDevmodeForPage(kInvalidHandle, 0U, io.ZeroBuf<void**>(2U), io.ZeroBuf<void**>(3U)), 0ULL, "GdiGetDevmodeForPage[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGdiGetDevmodeForPage(kInvalidHandle, 0U, nullptr, nullptr), 0ULL, "GdiGetDevmodeForPage[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGdiGetPageCount(liveFile.Get()), 0ULL, "GdiGetPageCount[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeGdiGetPageCount(kInvalidHandle), 0ULL, "GdiGetPageCount[calib_invalid_handle_zero]");
    ExpectPtrNull(GDI::InvokeGdiGetPageHandle(kInvalidHandle, 0U, io.ZeroBuf<std::uint32_t*>(2U)), "GdiGetPageHandle[calib_invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeGdiGetPageHandle(kInvalidHandle, 0U, nullptr), "GdiGetPageHandle[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGdiInitializeLanguagePack(static_cast<std::uint32_t>('7')), static_cast<std::int32_t>(0xFU), "GdiInitializeLanguagePack[calib_scalar_ch_7]");
    ExpectValEq(GDI::InvokeGdiInitializeLanguagePack(static_cast<std::uint32_t>('A')), static_cast<std::int32_t>(0xFU), "GdiInitializeLanguagePack[calib_scalar_ch_a]");
    ExpectValEq(GDI::InvokeGdiPlayDCScript(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "GdiPlayDCScript[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeGdiPlayDCScript(0U, 0U, 0U, 0U, 0U, 0U), 0ULL, "GdiPlayDCScript[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiPlayJournal(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "GdiPlayJournal[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeGdiPlayJournal(0U, 0U, 0U, 0U, 0U), 0ULL, "GdiPlayJournal[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiPlayPageEMF(kInvalidHandle, kInvalidHandle, nullptr, nullptr, nullptr), 0ULL, "GdiPlayPageEMF[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGdiPlayPageEMF(kInvalidHandle, kInvalidHandle, io.ZeroBuf<RECT*>(2U), io.ZeroBuf<RECT*>(3U), io.ZeroBuf<RECT*>(4U)), 0ULL, "GdiPlayPageEMF[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGdiPlayPrivatePageEMF(nullptr, 0U, nullptr), 0ULL, "GdiPlayPrivatePageEMF[null_zero]");
    ExpectValEq(GDI::InvokeGdiPlayPrivatePageEMF(kInvalidHandle, 0U, io.ZeroBuf<void*>(2U)), 0ULL, "GdiPlayPrivatePageEMF[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGdiPlayScript(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "GdiPlayScript[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeGdiPlayScript(0U, 0U, 0U, 0U, 0U, 0U, 0U), 0ULL, "GdiPlayScript[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiResetDCEMF(nullptr, nullptr), 0ULL, "GdiResetDCEMF[null_zero]");
    ExpectValEq(GDI::InvokeGdiResetDCEMF(kInvalidHandle, io.ZeroBuf<void*>(1U)), 0ULL, "GdiResetDCEMF[calib_invalid_handle_scratch]");
    ExpectVoidOk(GDI::InvokeGdiSetServerAttr(nullptr, nullptr), "GdiSetServerAttr[null_zero]");
    ExpectVoidOk(GDI::InvokeGdiSetServerAttr(kInvalidDc, nullptr), "GdiSetServerAttr[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGdiStartDocEMF(nullptr, nullptr), 0ULL, "GdiStartDocEMF[null_zero]");
    ExpectValEq(GDI::InvokeGdiStartDocEMF(kInvalidHandle, io.ZeroBuf<void*>(1U)), 0ULL, "GdiStartDocEMF[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGdiStartPageEMF(nullptr), 0ULL, "GdiStartPageEMF[null_zero]");
    ExpectValEq(GDI::InvokeGdiStartPageEMF(kInvalidHandle), 0ULL, "GdiStartPageEMF[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeNtGdiAddEmbFontToDC(kInvalidDc, 0U), 0ULL, "NtGdiAddEmbFontToDC[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiAddEmbFontToDC(nullptr, 0U), 0ULL, "NtGdiAddEmbFontToDC[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiAddFontResourceW(kNonexistentWide, 0U, 0U, 0U, 0U, io.ZeroBuf<void*>(5U)), 0ULL, "NtGdiAddFontResourceW[calib_nonexistent_path]");
    ExpectValEq(GDI::InvokeNtGdiAddFontResourceW(nullptr, 0U, 0U, 0U, 0U, nullptr), 0ULL, "NtGdiAddFontResourceW[calib_null_zero]");
}

// Group 2: NtGdiAddRemoteFontToDC .. NtGdiHLSurfGetInformation
TEST(Func_Raii_Gdi32Full_NtGdiAndDrop1Parity, Group02_NtGdiAddRemoteFontToDC)
{
    ScopedIoBuffers io;
    const HANDLE kInvalidHandle = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    const HDC kInvalidDc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    ExpectValEq(GDI::InvokeNtGdiAddRemoteFontToDC(kInvalidDc, 0U, 0U, io.SizedBuf<void*>(3U, 256U)), 0ULL, "NtGdiAddRemoteFontToDC[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiAddRemoteFontToDC(kInvalidDc, 0U, 0U, io.ZeroBuf<void*>(3U)), 0ULL, "NtGdiAddRemoteFontToDC[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiAddRemoteMMInstanceToDC(kInvalidDc, io.SizedBuf<const void*>(1U, 256U), 256U), 0ULL, "NtGdiAddRemoteMMInstanceToDC[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiAddRemoteMMInstanceToDC(kInvalidDc, io.ZeroBuf<const void*>(1U), 0U), 0ULL, "NtGdiAddRemoteMMInstanceToDC[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiClearBitmapAttributes(MakeInvalid<HBITMAP>(kInvalidHandleBits), 0U), 0ULL, "NtGdiClearBitmapAttributes[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiClearBitmapAttributes(nullptr, 0U), 0ULL, "NtGdiClearBitmapAttributes[null_zero]");
    ExpectPtrNull(GDI::InvokeNtGdiClearBrushAttributes(BitsAs<HBRUSH>(1ULL), 1U), "NtGdiClearBrushAttributes[alt_flags_1]");
    ExpectPtrNull(GDI::InvokeNtGdiClearBrushAttributes(nullptr, 0U), "NtGdiClearBrushAttributes[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiConvertMetafileRect(kInvalidDc, 0U), 0ULL, "NtGdiConvertMetafileRect[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiConvertMetafileRect(nullptr, 0U), 0ULL, "NtGdiConvertMetafileRect[null_zero]");
    ExpectNtIn(GDI::InvokeNtGdiDdCreateFullscreenSprite(kInvalidDc, 0U, io.SizedBuf<void*>(2U, 256U), io.SizedBuf<HDC*>(3U, 256U)), { static_cast<std::int32_t>(0xC000000DU) }, "NtGdiDdCreateFullscreenSprite[calib_invalid_handle_cap256]");
    ExpectNtIn(GDI::InvokeNtGdiDdCreateFullscreenSprite(kInvalidDc, 0U, io.ZeroBuf<void*>(2U), io.ZeroBuf<HDC*>(3U)), { static_cast<std::int32_t>(0xC000000DU) }, "NtGdiDdCreateFullscreenSprite[calib_invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiDdDestroyFullscreenSprite(kInvalidDc, io.SizedBuf<void*>(1U, 64U)), { static_cast<std::int32_t>(0xC000000DU) }, "NtGdiDdDestroyFullscreenSprite[calib_inv_h_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiDdDestroyFullscreenSprite(kInvalidDc, io.SizedBuf<void*>(1U, 32U)), { static_cast<std::int32_t>(0xC000000DU) }, "NtGdiDdDestroyFullscreenSprite[calib_inv_h_sized32]");
    ExpectNtIn(GDI::InvokeNtGdiDdNotifyFullscreenSpriteUpdate(kInvalidDc, io.SizedBuf<void*>(1U, 256U)), { static_cast<std::int32_t>(0xC000000DU) }, "NtGdiDdNotifyFullscreenSpriteUpdate[calib_invalid_handle_cap256]");
    ExpectNtIn(GDI::InvokeNtGdiDdNotifyFullscreenSpriteUpdate(kInvalidDc, io.ZeroBuf<void*>(1U)), { static_cast<std::int32_t>(0xC000000DU) }, "NtGdiDdNotifyFullscreenSpriteUpdate[calib_invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiDdUnattachSurface(nullptr, nullptr), { static_cast<std::int32_t>(0xC0000001U) }, "NtGdiDdUnattachSurface[null_zero]");
    ExpectNtIn(GDI::InvokeNtGdiDdUnattachSurface(BitsAs<HANDLE>(1ULL), nullptr), { static_cast<std::int32_t>(0xC0000001U) }, "NtGdiDdUnattachSurface[arg0_one]");
    ExpectValEq(GDI::InvokeNtGdiDeleteClientObj(nullptr), 0ULL, "NtGdiDeleteClientObj[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDeleteClientObj(kInvalidHandle), 0ULL, "NtGdiDeleteClientObj[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeNtGdiDeleteColorTransform(kInvalidDc, io.SizedBuf<void*>(1U, 256U)), 0ULL, "NtGdiDeleteColorTransform[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiDeleteColorTransform(kInvalidDc, io.ZeroBuf<void*>(1U)), 0ULL, "NtGdiDeleteColorTransform[calib_invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiDestroyPhysicalMonitor(nullptr), { static_cast<std::int32_t>(0xC01E058CU) }, "NtGdiDestroyPhysicalMonitor[null_zero]");
    ExpectNtIn(GDI::InvokeNtGdiDestroyPhysicalMonitor(kInvalidHandle), { static_cast<std::int32_t>(0xC01E058CU) }, "NtGdiDestroyPhysicalMonitor[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeNtGdiDoBanding(kInvalidDc, 0, io.SizedBuf<void*>(2U, 256U), io.SizedBuf<void*>(3U, 256U)), 0ULL, "NtGdiDoBanding[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiDoBanding(kInvalidDc, 0, io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U)), 0ULL, "NtGdiDoBanding[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiDrawEscape(kInvalidDc, 256, 0, kSampleAnsi), 0ULL, "NtGdiDrawEscape[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiDrawEscape(kInvalidDc, 0, 0, kEmptyAnsi), 0ULL, "NtGdiDrawEscape[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiDrawStream(kInvalidDc, 256U, io.SizedBuf<const void*>(2U, 256U)), 0ULL, "NtGdiDrawStream[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiDrawStream(kInvalidDc, 0U, io.ZeroBuf<const void*>(2U)), 0ULL, "NtGdiDrawStream[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEnumFonts(kInvalidDc, 0U, 0U, kSampleWide, io.SizedBuf<const void*>(4U, 64U), io.SizedBuf<void*>(5U, 64U), io.SizedBuf<void*>(6U, 64U), io.SizedBuf<void*>(7U, 64U)), 0ULL, "NtGdiEnumFonts[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEnumFonts(kInvalidDc, 0U, 0U, kSampleWide, io.SizedBuf<const void*>(4U, 32U), io.SizedBuf<void*>(5U, 32U), io.SizedBuf<void*>(6U, 32U), io.SizedBuf<void*>(7U, 32U)), 0ULL, "NtGdiEnumFonts[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeNtGdiEudcLoadUnloadLink(nullptr, 0U, nullptr, 0U, 0U, 0U, 0U), 0ULL, "NtGdiEudcLoadUnloadLink[calib_null_zero]");
    ExpectValEq(GDI::InvokeNtGdiEudcLoadUnloadLink(nullptr, 1U, nullptr, 1U, 1U, 1U, 1U), 0ULL, "NtGdiEudcLoadUnloadLink[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiExtTextOutW(kInvalidDc, 0U, 0U, 0U, io.SizedBuf<void*>(4U, 256U), 0U, 0, 0U, 0U), 1ULL, "NtGdiExtTextOutW[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiExtTextOutW(kInvalidDc, 0U, 0U, 0U, io.ZeroBuf<void*>(4U), 0U, 0, 0U, 0U), 1ULL, "NtGdiExtTextOutW[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiFontIsLinked(kInvalidDc), 0ULL, "NtGdiFontIsLinked[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiFontIsLinked(nullptr), 0ULL, "NtGdiFontIsLinked[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiForceUFIMapping(kInvalidDc, io.SizedBuf<const void*>(1U, 256U)), 0ULL, "NtGdiForceUFIMapping[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiForceUFIMapping(kInvalidDc, io.ZeroBuf<const void*>(1U)), 0ULL, "NtGdiForceUFIMapping[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetColorSpaceforBitmap(nullptr), 0ULL, "NtGdiGetColorSpaceforBitmap[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiGetColorSpaceforBitmap(BitsAs<HANDLE>(1ULL)), 0ULL, "NtGdiGetColorSpaceforBitmap[arg0_one]");
    ExpectValEq(GDI::InvokeNtGdiGetDCDword(kInvalidDc, 0U, io.SizedBuf<void*>(2U, 64U)), 0ULL, "NtGdiGetDCDword[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetDCDword(kInvalidDc, 0U, io.SizedBuf<void*>(2U, 32U)), 0ULL, "NtGdiGetDCDword[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeNtGdiGetDeviceCapsAll(kInvalidDc, io.SizedBuf<void*>(1U, 256U)), 0ULL, "NtGdiGetDeviceCapsAll[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetDeviceCapsAll(kInvalidDc, io.ZeroBuf<void*>(1U)), 0ULL, "NtGdiGetDeviceCapsAll[calib_invalid_handle_scratch]");
    ExpectValIn(GDI::InvokeNtGdiGetDeviceWidth(kInvalidDc), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiGetDeviceWidth[invalid_handle_scratch]");
    ExpectValIn(GDI::InvokeNtGdiGetDeviceWidth(nullptr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiGetDeviceWidth[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiGetDhpdev(nullptr), 0ULL, "NtGdiGetDhpdev[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiGetDhpdev(BitsAs<HANDLE>(1ULL)), 0ULL, "NtGdiGetDhpdev[arg0_one]");
    ExpectValEq(GDI::InvokeNtGdiGetETM(kInvalidDc, io.SizedBuf<void*>(1U, 256U)), 0ULL, "NtGdiGetETM[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetETM(kInvalidDc, io.ZeroBuf<void*>(1U)), 0ULL, "NtGdiGetETM[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetEmbUFI(kInvalidDc, io.SizedBuf<void*>(1U, 256U), io.SizedBuf<void*>(2U, 256U), 0U, io.SizedBuf<void*>(4U, 256U), io.SizedBuf<void*>(5U, 256U), io.SizedBuf<void*>(6U, 256U)), 0ULL, "NtGdiGetEmbUFI[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetEmbUFI(kInvalidDc, io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), 0U, io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U)), 0ULL, "NtGdiGetEmbUFI[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetFontResourceInfoInternalW(kEmptyWide, 0U, 0U, 0U, io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), 0U), 0ULL, "NtGdiGetFontResourceInfoInternalW[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetFontResourceInfoInternalW(kNonexistentWide, 0U, 0U, 0U, io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), 0U), 0ULL, "NtGdiGetFontResourceInfoInternalW[calib_nonexistent_path]");
    ExpectValEq(GDI::InvokeNtGdiGetFontUnicodeRanges(kInvalidDc, io.SizedBuf<void*>(1U, 256U)), 0ULL, "NtGdiGetFontUnicodeRanges[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetFontUnicodeRanges(kInvalidDc, io.ZeroBuf<void*>(1U)), 0ULL, "NtGdiGetFontUnicodeRanges[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetGlyphIndicesW(kInvalidDc, kSampleWide, 0, io.SizedBuf<std::uint16_t*>(3U, 256U), 0U), 0xFFFFFFFFULL, "NtGdiGetGlyphIndicesW[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetGlyphIndicesW(kInvalidDc, kEmptyWide, 0, io.ZeroBuf<std::uint16_t*>(3U), 0U), 0xFFFFFFFFULL, "NtGdiGetGlyphIndicesW[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetGlyphOutline(kInvalidDc, 0U, 0U, io.SizedBuf<void*>(3U, 256U), 256U, io.SizedBuf<void*>(5U, 256U), io.SizedBuf<const void*>(6U, 256U), 0U), 0xFFFFFFFFULL, "NtGdiGetGlyphOutline[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetGlyphOutline(kInvalidDc, 0U, 0U, io.ZeroBuf<void*>(3U), 0U, io.ZeroBuf<void*>(5U), io.ZeroBuf<const void*>(6U), 0U), 0xFFFFFFFFULL, "NtGdiGetGlyphOutline[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetMonitorID(kInvalidDc, 256U, io.SizedBuf<void*>(2U, 256U)), 0ULL, "NtGdiGetMonitorID[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetMonitorID(kInvalidDc, 0U, io.ZeroBuf<void*>(2U)), 0ULL, "NtGdiGetMonitorID[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetNearestPaletteIndex(BitsAs<HPALETTE>(1ULL), 1U), 0xFFFFFFFFULL, "NtGdiGetNearestPaletteIndex[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiGetNearestPaletteIndex(nullptr, 0U), 0xFFFFFFFFULL, "NtGdiGetNearestPaletteIndex[null_zero]");
    ExpectNtIn(GDI::InvokeNtGdiGetObjectBitmapHandle(MakeInvalid<HBRUSH>(kInvalidHwndBits), io.SizedBuf<void*>(1U, 256U)), { static_cast<std::int32_t>(0xCAFEBABEU) }, "NtGdiGetObjectBitmapHandle[calib_invalid_handle_cap256]");
    ExpectNtIn(GDI::InvokeNtGdiGetObjectBitmapHandle(MakeInvalid<HBRUSH>(kInvalidHwndBits), io.ZeroBuf<void*>(1U)), { static_cast<std::int32_t>(0xCAFEBABEU) }, "NtGdiGetObjectBitmapHandle[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetOutlineTextMetricsInternalW(kInvalidDc, 256U, io.SizedBuf<void*>(2U, 256U), io.SizedBuf<std::uint64_t*>(3U, 256U)), 0ULL, "NtGdiGetOutlineTextMetricsInternalW[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetOutlineTextMetricsInternalW(kInvalidDc, 0U, io.ZeroBuf<void*>(2U), io.ZeroBuf<std::uint64_t*>(3U)), 0ULL, "NtGdiGetOutlineTextMetricsInternalW[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetPath(kInvalidDc, io.SizedBuf<void*>(1U, 256U), io.SizedBuf<std::uint8_t*>(2U, 256U), 0), -1, "NtGdiGetPath[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetPath(kInvalidDc, io.ZeroBuf<void*>(1U), io.ZeroBuf<std::uint8_t*>(2U), 0), -1, "NtGdiGetPath[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetPerBandInfo(kInvalidDc, io.SizedBuf<void*>(1U, 256U)), 0ULL, "NtGdiGetPerBandInfo[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetPerBandInfo(kInvalidDc, io.ZeroBuf<void*>(1U)), 0ULL, "NtGdiGetPerBandInfo[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetRealizationInfo(kInvalidDc, io.SizedBuf<void*>(1U, 256U)), 0ULL, "NtGdiGetRealizationInfo[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetRealizationInfo(kInvalidDc, io.ZeroBuf<void*>(1U)), 0ULL, "NtGdiGetRealizationInfo[calib_invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiGetStats(kInvalidHandle, 0, 0, io.SizedBuf<void*>(3U, 256U), 256U), { static_cast<std::int32_t>(0xC0000022U) }, "NtGdiGetStats[calib_invalid_handle_cap256]");
    ExpectNtIn(GDI::InvokeNtGdiGetStats(kInvalidHandle, 0, 0, io.ZeroBuf<void*>(3U), 0U), { static_cast<std::int32_t>(0xC0000023U) }, "NtGdiGetStats[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetStringBitmapW(kInvalidDc, io.SizedBuf<const void*>(1U, 256U), 256U, 256U, io.SizedBuf<void*>(4U, 256U)), 0ULL, "NtGdiGetStringBitmapW[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetStringBitmapW(kInvalidDc, io.ZeroBuf<const void*>(1U), 0U, 0U, io.ZeroBuf<void*>(4U)), 0ULL, "NtGdiGetStringBitmapW[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetSystemPaletteUse(kInvalidDc), 0ULL, "NtGdiGetSystemPaletteUse[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetSystemPaletteUse(nullptr), 0ULL, "NtGdiGetSystemPaletteUse[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiGetTextFaceW(kInvalidDc, io.SizedBuf<const void*>(1U, 256U), io.SizedBuf<wchar_t*>(2U, 256U), io.SizedBuf<const void*>(3U, 256U)), 0ULL, "NtGdiGetTextFaceW[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetTextFaceW(kInvalidDc, io.ZeroBuf<const void*>(1U), io.ZeroBuf<wchar_t*>(2U), io.ZeroBuf<const void*>(3U)), 0ULL, "NtGdiGetTextFaceW[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetTextMetricsW(kInvalidDc, io.SizedBuf<void*>(1U, 256U), 256U), 0ULL, "NtGdiGetTextMetricsW[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetTextMetricsW(kInvalidDc, io.ZeroBuf<void*>(1U), 0U), 0ULL, "NtGdiGetTextMetricsW[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetUFI(kInvalidDc, io.SizedBuf<void*>(1U, 256U), io.SizedBuf<void*>(2U, 256U), io.SizedBuf<void*>(3U, 256U), io.SizedBuf<void*>(4U, 256U), io.SizedBuf<void*>(5U, 256U)), 0ULL, "NtGdiGetUFI[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiGetUFI(kInvalidDc, io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U)), 0ULL, "NtGdiGetUFI[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiHLSurfGetInformation(kInvalidHandle, 0U, io.SizedBuf<const void*>(2U, 256U), io.SizedBuf<void*>(3U, 256U)), 0ULL, "NtGdiHLSurfGetInformation[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiHLSurfGetInformation(kInvalidHandle, 0U, io.ZeroBuf<const void*>(2U), io.ZeroBuf<void*>(3U)), 0ULL, "NtGdiHLSurfGetInformation[calib_invalid_handle_scratch]");
}

// Group 3: NtGdiIcmBrushInfo .. EnumFontFamiliesA
TEST(Func_Raii_Gdi32Full_NtGdiAndDrop1Parity, Group03_NtGdiIcmBrushInfo)
{
    ScopedIoBuffers io;
    const HANDLE kInvalidHandle = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    const HDC kInvalidDc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMemoryDc memDc(32, 32);
    ASSERT_TRUE(memDc.Valid());
    ScopedLocalEvent liveEvent;
    ASSERT_TRUE(liveEvent.Valid());
    ExpectValEq(GDI::InvokeNtGdiIcmBrushInfo(kInvalidDc, MakeInvalid<HBRUSH>(kInvalidHwndBits), io.SizedBuf<void*>(2U, 256U), io.SizedBuf<void*>(3U, 256U), io.SizedBuf<void*>(4U, 256U), io.SizedBuf<void*>(5U, 256U), io.SizedBuf<void*>(6U, 256U), 0U), 0ULL, "NtGdiIcmBrushInfo[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiIcmBrushInfo(kInvalidDc, MakeInvalid<HBRUSH>(kInvalidHwndBits), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), 0U), 0ULL, "NtGdiIcmBrushInfo[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiMakeInfoDC(kInvalidDc, 0), 0ULL, "NtGdiMakeInfoDC[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiMakeInfoDC(nullptr, 0), 0ULL, "NtGdiMakeInfoDC[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiMakeObjectUnXferable(kInvalidDc), 0ULL, "NtGdiMakeObjectUnXferable[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiMakeObjectUnXferable(nullptr), 0ULL, "NtGdiMakeObjectUnXferable[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiMakeObjectXferable(kInvalidDc, 0U), 0ULL, "NtGdiMakeObjectXferable[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiMakeObjectXferable(nullptr, 0U), 0ULL, "NtGdiMakeObjectXferable[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiQueryFontAssocInfo(kInvalidDc), 0ULL, "NtGdiQueryFontAssocInfo[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiQueryFontAssocInfo(nullptr), 0ULL, "NtGdiQueryFontAssocInfo[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiRemoveFontMemResourceEx(nullptr), 0ULL, "NtGdiRemoveFontMemResourceEx[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiRemoveFontMemResourceEx(kInvalidHandle), 0ULL, "NtGdiRemoveFontMemResourceEx[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeNtGdiRemoveMergeFont(nullptr, 0U), 0ULL, "NtGdiRemoveMergeFont[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiRemoveMergeFont(kInvalidDc, 0U), 0ULL, "NtGdiRemoveMergeFont[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeNtGdiScaleRgn(kInvalidDc, MakeInvalid<HRGN>(kInvalidHandleBits)), 0ULL, "NtGdiScaleRgn[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiScaleRgn(nullptr, nullptr), 0ULL, "NtGdiScaleRgn[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiScaleValues(kInvalidDc, io.SizedBuf<void*>(1U, 256U), io.SizedBuf<void*>(2U, 256U)), 0ULL, "NtGdiScaleValues[calib_invalid_handle_cap256]");
    ExpectValEq(GDI::InvokeNtGdiScaleValues(kInvalidDc, io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U)), 0ULL, "NtGdiScaleValues[calib_invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeNtGdiSetBrushAttributes(BitsAs<HBRUSH>(1ULL), 1U), "NtGdiSetBrushAttributes[alt_flags_1]");
    ExpectPtrNull(GDI::InvokeNtGdiSetBrushAttributes(nullptr, 0U), "NtGdiSetBrushAttributes[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiSetFontXform(kInvalidDc, 0U, 0U), 0ULL, "NtGdiSetFontXform[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiSetFontXform(nullptr, 0U, 0U), 0ULL, "NtGdiSetFontXform[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiSetIcmMode(nullptr, 0U, 0U), 0ULL, "NtGdiSetIcmMode[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiSetIcmMode(kInvalidDc, 0U, static_cast<std::uint32_t>('A')), 0ULL, "NtGdiSetIcmMode[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeNtGdiSetMagicColors(kInvalidDc, 0U, 0U), 0ULL, "NtGdiSetMagicColors[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiSetMagicColors(nullptr, 0U, 0U), 0ULL, "NtGdiSetMagicColors[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiSetPixelFormat(kInvalidDc, 0U), 0ULL, "NtGdiSetPixelFormat[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiSetPixelFormat(nullptr, 0U), 0ULL, "NtGdiSetPixelFormat[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiSetSizeDevice(kInvalidDc, 0U, 0U), 0ULL, "NtGdiSetSizeDevice[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiSetSizeDevice(nullptr, 0U, 0U), 0ULL, "NtGdiSetSizeDevice[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiSetSystemPaletteUse(nullptr, 0U), 0ULL, "NtGdiSetSystemPaletteUse[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiSetSystemPaletteUse(kInvalidDc, 0U), 0ULL, "NtGdiSetSystemPaletteUse[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeNtGdiSwapBuffers(kInvalidDc), 0ULL, "NtGdiSwapBuffers[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiSwapBuffers(nullptr), 0ULL, "NtGdiSwapBuffers[null_zero]");
    ExpectValEq(GDI::InvokeOrdinal_1000(kInvalidHandle, liveEvent.Get(), 0ULL, 0U), 0ULL, "Ordinal_1000[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeOrdinal_1000(nullptr, nullptr, 0ULL, 0U), 0ULL, "Ordinal_1000[null_zero]");
    ExpectValEq(GDI::InvokeOrdinal_1001(static_cast<std::uintptr_t>('7'), 2), 0ULL, "Ordinal_1001[calib_scalar_ch_7]");
    ExpectValEq(GDI::InvokeOrdinal_1001(static_cast<std::uintptr_t>('A'), 1), 0ULL, "Ordinal_1001[calib_scalar_ch_a]");
    ExpectValEq(GDI::InvokeOrdinal_1002(static_cast<std::uintptr_t>('7'), 2U), 0ULL, "Ordinal_1002[calib_scalar_ch_7]");
    ExpectValEq(GDI::InvokeOrdinal_1002(static_cast<std::uintptr_t>('A'), 1U), 0ULL, "Ordinal_1002[calib_scalar_ch_a]");
    ExpectValEq(GDI::InvokeOrdinal_1003(static_cast<std::uintptr_t>('7'), 2U), 0ULL, "Ordinal_1003[calib_scalar_ch_7]");
    ExpectValEq(GDI::InvokeOrdinal_1003(static_cast<std::uintptr_t>('A'), 1U), 0ULL, "Ordinal_1003[calib_scalar_ch_a]");
    ExpectValEq(GDI::InvokeOrdinal_1006(static_cast<std::uintptr_t>('7'), 2U), 0ULL, "Ordinal_1006[calib_scalar_ch_7]");
    ExpectValEq(GDI::InvokeOrdinal_1006(static_cast<std::uintptr_t>('A'), 1U), 0ULL, "Ordinal_1006[calib_scalar_ch_a]");
    ExpectValEq(GDI::InvokeOrdinal_1007(kInvalidHandle, 0ULL, io.SizedBuf<HRGN*>(2U, 64U), io.SizedBuf<HRGN*>(3U, 64U), io.SizedBuf<HRGN*>(4U, 64U), io.SizedBuf<std::uint64_t*>(5U, 64U), io.SizedBuf<std::uint32_t*>(6U, 64U), io.SizedBuf<std::uint32_t*>(7U, 64U), io.OutSlot<std::uint32_t*>(8U, 256ULL)), 0ULL, "Ordinal_1007[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeOrdinal_1007(kInvalidHandle, 0ULL, io.SizedBuf<HRGN*>(2U, 32U), io.SizedBuf<HRGN*>(3U, 32U), io.SizedBuf<HRGN*>(4U, 32U), io.SizedBuf<std::uint64_t*>(5U, 32U), io.SizedBuf<std::uint32_t*>(6U, 32U), io.SizedBuf<std::uint32_t*>(7U, 32U), io.OutSlot<std::uint32_t*>(8U, 0ULL)), 0ULL, "Ordinal_1007[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeOrdinal_1009(static_cast<std::uintptr_t>('7')), 0ULL, "Ordinal_1009[calib_scalar_ch_7]");
    ExpectValEq(GDI::InvokeOrdinal_1009(static_cast<std::uintptr_t>('A')), 0ULL, "Ordinal_1009[calib_scalar_ch_a]");
    ExpectValEq(GDI::InvokeOrdinal_1010(static_cast<std::uintptr_t>('7')), 0ULL, "Ordinal_1010[calib_scalar_ch_7]");
    ExpectValEq(GDI::InvokeOrdinal_1010(static_cast<std::uintptr_t>('A')), 0ULL, "Ordinal_1010[calib_scalar_ch_a]");
    ExpectValEq(GDI::InvokeOrdinal_1013(static_cast<std::int32_t>('7')), 0ULL, "Ordinal_1013[calib_scalar_ch_7]");
    ExpectValEq(GDI::InvokeOrdinal_1013(static_cast<std::int32_t>('A')), 0ULL, "Ordinal_1013[calib_scalar_ch_a]");
    ExpectValEq(GDI::InvokeCloseFigure(nullptr), 0ULL, "CloseFigure[null_zero]");
    ExpectValEq(GDI::InvokeCloseFigure(kInvalidDc), 0ULL, "CloseFigure[calib_inv_h_zero]");
    ExpectPtrNull(GDI::InvokeCreateDCA(kSampleAnsi, kSampleAnsi, kSampleAnsi, nullptr), "CreateDCA[size_query_zero_buf]");
    ExpectPtrNull(GDI::InvokeCreateDCA(nullptr, nullptr, nullptr, nullptr), "CreateDCA[null_zero]");
    ExpectPtrNull(GDI::InvokeCreateDCAImpl(kSampleAnsi, kSampleAnsi, kSampleAnsi, nullptr), "CreateDCAImpl[size_query_zero_buf]");
    ExpectPtrNull(GDI::InvokeCreateDCAImpl(nullptr, nullptr, nullptr, nullptr), "CreateDCAImpl[null_zero]");
    ExpectPtrNull(GDI::InvokeCreateDCExW(nullptr, nullptr, kSampleWide, nullptr, static_cast<char>(0)), "CreateDCExW[size_query_zero_buf]");
    ExpectPtrNull(GDI::InvokeCreateDCExW(nullptr, nullptr, nullptr, nullptr, static_cast<char>(0)), "CreateDCExW[null_zero]");
    ExpectPtrNull(GDI::InvokeCreateDCW(kSampleWide, kSampleWide, kSampleWide, nullptr), "CreateDCW[size_query_zero_buf]");
    ExpectPtrNull(GDI::InvokeCreateDCW(nullptr, nullptr, nullptr, nullptr), "CreateDCW[null_zero]");
    ExpectPtrNull(GDI::InvokeCreateDIBPatternBrush(nullptr, 0U), "CreateDIBPatternBrush[null_zero]");
    { BITMAPINFO bmi{}; bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER); bmi.bmiHeader.biWidth = 4; bmi.bmiHeader.biHeight = -4; bmi.bmiHeader.biPlanes = 1; bmi.bmiHeader.biBitCount = 32; bmi.bmiHeader.biCompression = BI_RGB; std::array<std::uint32_t, 16> px{}; const auto rBmp = GDI::InvokeCreateDIBitmap(memDc.Dc(), &bmi.bmiHeader, CBM_INIT, px.data(), &bmi, DIB_RGB_COLORS); ExpectPtrNonNull(rBmp, "CreateDIBitmap[live_4x4]"); if (rBmp.has_value() && *rBmp != nullptr) { ::DeleteObject(*rBmp); } }
    ExpectPtrNull(GDI::InvokeCreateDIBitmap(nullptr, nullptr, 0U, nullptr, nullptr, 0U), "CreateDIBitmap[null]");
    ExpectPtrNull(GDI::InvokeCreateICA(kSampleAnsi, kSampleAnsi, kSampleAnsi, nullptr), "CreateICA[size_query_zero_buf]");
    ExpectPtrNull(GDI::InvokeCreateICA(nullptr, nullptr, nullptr, nullptr), "CreateICA[null_zero]");
    ExpectPtrNull(GDI::InvokeCreateICW(kSampleWide, kSampleWide, kSampleWide, nullptr), "CreateICW[size_query_zero_buf]");
    ExpectPtrNull(GDI::InvokeCreateICW(nullptr, nullptr, nullptr, nullptr), "CreateICW[null_zero]");
    ExpectValEq(GDI::InvokeCreateScalableFontResourceA(0U, kSampleAnsi, kSampleAnsi, kSampleAnsi), 0ULL, "CreateScalableFontResourceA[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeCreateScalableFontResourceA(0U, kEmptyAnsi, kEmptyAnsi, kEmptyAnsi), 0ULL, "CreateScalableFontResourceA[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeCreateScalableFontResourceWImpl(0U, kSampleWide, nullptr, nullptr), 0ULL, "CreateScalableFontResourceWImpl[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeCreateScalableFontResourceWImpl(0U, nullptr, nullptr, nullptr), 0ULL, "CreateScalableFontResourceWImpl[null_zero]");
    ExpectValEq(GDI::InvokeDeleteDC(nullptr), 0ULL, "DeleteDC[null_zero]");
    ExpectValEq(GDI::InvokeDeleteDC(kInvalidDc), 0ULL, "DeleteDC[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeDwmGetDirtyRgnImpl(1U, 1U, 1U, 1U, 1U), 0ULL, "DwmGetDirtyRgnImpl[alt_flags_1]");
    ExpectValEq(GDI::InvokeDwmGetDirtyRgnImpl(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "DwmGetDirtyRgnImpl[alt_flags_invalid]");
    ExpectPtrNull(GDI::InvokeEngCreateBitmap(static_cast<SIZEL>(0), 0, 0U, 0U, nullptr), "EngCreateBitmap[null_zero]");
    ExpectPtrNull(GDI::InvokeEngCreatePalette(0U, 0U, nullptr, 0U, 0U, 0U), "EngCreatePalette[null_zero]");
    ExpectPtrNull(GDI::InvokeEngLoadModule(io.ZeroBuf<wchar_t*>(0U)), "EngLoadModule[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeEngLoadModule(nullptr), "EngLoadModule[null_zero]");
    ExpectVoidOk(GDI::InvokeEngQueryLocalTime(io.ZeroBuf<void*>(0U)), "EngQueryLocalTime[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeEnumEnhMetaFile(memDc.Dc(), nullptr, nullptr, nullptr, nullptr), 0ULL, "EnumEnhMetaFile[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeEnumEnhMetaFile(kInvalidDc, nullptr, nullptr, io.ZeroBuf<void*>(3U), io.ZeroBuf<const RECT*>(4U)), 0ULL, "EnumEnhMetaFile[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeEnumFontFamiliesA(memDc.Dc(), kSampleAnsi, nullptr, 0), 1ULL, "EnumFontFamiliesA[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeEnumFontFamiliesA(kInvalidDc, kEmptyAnsi, nullptr, 0), 0ULL, "EnumFontFamiliesA[invalid_handle_scratch]");
}

// Group 4: EnumFontFamiliesExA .. GetBitmapBits
TEST(Func_Raii_Gdi32Full_NtGdiAndDrop1Parity, Group04_EnumFontFamiliesExA)
{
    ScopedIoBuffers io;
    const HDC kInvalidDc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMemoryDc memDc(32, 32);
    ASSERT_TRUE(memDc.Valid());
    ExpectValEq(GDI::InvokeEnumFontFamiliesExA(kInvalidDc, io.ZeroBuf<LOGFONTA*>(1U), nullptr, 1, 1U), 0ULL, "EnumFontFamiliesExA[alt_flags_1]");
    ExpectValEq(GDI::InvokeEnumFontFamiliesExA(kInvalidDc, io.ZeroBuf<LOGFONTA*>(1U), nullptr, 0, 0U), 0ULL, "EnumFontFamiliesExA[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeEnumFontFamiliesExW(kInvalidDc, io.ZeroBuf<LOGFONTW*>(1U), nullptr, 1, 1U), 0ULL, "EnumFontFamiliesExW[alt_flags_1]");
    ExpectValEq(GDI::InvokeEnumFontFamiliesExW(kInvalidDc, io.ZeroBuf<LOGFONTW*>(1U), nullptr, 0, 0U), 0ULL, "EnumFontFamiliesExW[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeEnumFontFamiliesW(memDc.Dc(), kSampleWide, nullptr, 0), 1ULL, "EnumFontFamiliesW[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeEnumFontFamiliesW(kInvalidDc, kEmptyWide, nullptr, 0), 0ULL, "EnumFontFamiliesW[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeEnumFontsA(memDc.Dc(), kSampleAnsi, nullptr, 0), 1ULL, "EnumFontsA[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeEnumFontsA(kInvalidDc, kEmptyAnsi, nullptr, 0), 0ULL, "EnumFontsA[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeEnumFontsW(memDc.Dc(), kSampleWide, nullptr, 0), 1ULL, "EnumFontsW[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeEnumFontsW(kInvalidDc, kEmptyWide, nullptr, 0), 0ULL, "EnumFontsW[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeEnumICMProfilesA(memDc.Dc(), nullptr, 0), -1, "EnumICMProfilesA[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeEnumICMProfilesA(kInvalidDc, nullptr, 0), -1, "EnumICMProfilesA[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeEnumICMProfilesW(memDc.Dc(), nullptr, 0), -1, "EnumICMProfilesW[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeEnumICMProfilesW(kInvalidDc, nullptr, 0), -1, "EnumICMProfilesW[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeEnumMetaFile(memDc.Dc(), nullptr, nullptr, 0), 0ULL, "EnumMetaFile[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeEnumMetaFile(kInvalidDc, nullptr, nullptr, 0), 0ULL, "EnumMetaFile[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeEnumObjects(memDc.Dc(), 0, nullptr, 0), 0ULL, "EnumObjects[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeEnumObjects(kInvalidDc, 0, nullptr, 0), 0ULL, "EnumObjects[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeEscapeImpl(nullptr, 0, 0, kSampleAnsi, nullptr), 0ULL, "EscapeImpl[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeEscapeImpl(static_cast<void*>(kInvalidDc), 0, 0, kEmptyAnsi, io.ZeroBuf<void*>(4U)), 0ULL, "EscapeImpl[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeEudcLoadLinkW(kSampleWide, kSampleWide, 0U, 0U), 0ULL, "EudcLoadLinkW[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeEudcLoadLinkW(kAlphaWide, kAlphaWide, 0U, 0U), 0ULL, "EudcLoadLinkW[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeExcludeClipRect(kInvalidDc, 0, 0, 0, 0), 0ULL, "ExcludeClipRect[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeExcludeClipRect(nullptr, 0, 0, 0, 0), 0ULL, "ExcludeClipRect[null_zero]");
    ExpectValEq(GDI::InvokeExtEscapeImpl(nullptr, 0, 0, kSampleAnsi, 0, nullptr), 0ULL, "ExtEscapeImpl[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeExtEscapeImpl(static_cast<void*>(kInvalidDc), 0, 0, kEmptyAnsi, 0, io.ZeroBuf<char*>(5U)), 0ULL, "ExtEscapeImpl[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeExtFloodFill(nullptr, 0, 0, 0U, 0U), 0ULL, "ExtFloodFill[null_zero]");
    ExpectValEq(GDI::InvokeExtFloodFill(kInvalidDc, 0, 0, static_cast<std::uint32_t>('A'), 0U), 0ULL, "ExtFloodFill[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeExtTextOutA(kInvalidDc, 0, 0, 0U, io.SizedBuf<const RECT*>(4U, 64U), kSampleAnsi, static_cast<std::uint32_t>('A'), io.SizedBuf<const std::int32_t*>(7U, 64U)), 0ULL, "ExtTextOutA[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeExtTextOutA(kInvalidDc, 0, 0, 0U, io.SizedBuf<const RECT*>(4U, 32U), kSampleAnsi, static_cast<std::uint32_t>('A'), io.SizedBuf<const std::int32_t*>(7U, 32U)), 0ULL, "ExtTextOutA[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeExtTextOutAImpl(nullptr, 0, 0, 0U, nullptr, kSampleAnsi, 0U, nullptr), 0ULL, "ExtTextOutAImpl[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeExtTextOutAImpl(static_cast<void*>(kInvalidDc), 0, 0, 0U, io.ZeroBuf<const void*>(4U), kEmptyAnsi, 0U, io.ZeroBuf<const std::int32_t*>(7U)), 0ULL, "ExtTextOutAImpl[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeExtTextOutW(kInvalidDc, 0, 0, 0U, io.SizedBuf<const RECT*>(4U, 64U), kSampleWide, static_cast<std::uint32_t>('A'), io.SizedBuf<const std::int32_t*>(7U, 64U)), 0ULL, "ExtTextOutW[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeExtTextOutW(kInvalidDc, 0, 0, 0U, io.SizedBuf<const RECT*>(4U, 32U), kSampleWide, static_cast<std::uint32_t>('A'), io.SizedBuf<const std::int32_t*>(7U, 32U)), 0ULL, "ExtTextOutW[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeExtTextOutWImpl(static_cast<void*>(kInvalidDc), 0, 0, 0U, io.SizedBuf<const void*>(4U, 256U), io.SizedBuf<const std::uint16_t*>(5U, 256U), 0U, io.SizedBuf<const std::int32_t*>(7U, 256U)), 0ULL, "ExtTextOutWImpl[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeExtTextOutWImpl(static_cast<void*>(kInvalidDc), 0, 0, 0U, io.ZeroBuf<const void*>(4U), io.ZeroBuf<const std::uint16_t*>(5U), 0U, io.ZeroBuf<const std::int32_t*>(7U)), 0ULL, "ExtTextOutWImpl[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeFillPath(kInvalidDc), 0ULL, "FillPath[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeFillPath(nullptr), 0ULL, "FillPath[null_zero]");
    ExpectValEq(GDI::InvokeFillPathImpl(kInvalidDc), 0ULL, "FillPathImpl[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeFillPathImpl(nullptr), 0ULL, "FillPathImpl[null_zero]");
    ExpectValEq(GDI::InvokeFillRgn(nullptr, nullptr, nullptr), 0ULL, "FillRgn[null_zero]");
    ExpectValEq(GDI::InvokeFillRgn(kInvalidDc, MakeInvalid<HRGN>(kInvalidHwndBits), MakeInvalid<HBRUSH>(kInvalidHwndBits)), 0ULL, "FillRgn[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeFlattenPath(kInvalidDc), 0ULL, "FlattenPath[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeFlattenPath(nullptr), 0ULL, "FlattenPath[null_zero]");
    ExpectValEq(GDI::InvokeFloodFill(nullptr, 0, 0, 0U), 0ULL, "FloodFill[null_zero]");
    ExpectValEq(GDI::InvokeFloodFill(kInvalidDc, 0, 0, static_cast<std::uint32_t>('A')), 0ULL, "FloodFill[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeFontIsLinked(kInvalidDc), 0ULL, "FontIsLinked[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeFontIsLinked(nullptr), 0ULL, "FontIsLinked[null_zero]");
    ExpectValEq(GDI::InvokeFrameRgn(nullptr, nullptr, nullptr, 0, 0), 0ULL, "FrameRgn[null_zero]");
    ExpectValEq(GDI::InvokeFrameRgn(kInvalidDc, MakeInvalid<HRGN>(kInvalidHwndBits), MakeInvalid<HBRUSH>(kInvalidHwndBits), 0, 0), 0ULL, "FrameRgn[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGdiAlphaBlend(kInvalidDc, 0, 0, 0, 0, kInvalidDc, static_cast<std::int32_t>('A'), static_cast<std::int32_t>('A'), static_cast<std::int32_t>('A'), static_cast<std::int32_t>('A'), 0U), 0ULL, "GdiAlphaBlend[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeGdiAlphaBlend(kInvalidDc, 0, 0, 0, 0, kInvalidDc, 0, 0, 0, 0, 0U), 0ULL, "GdiAlphaBlend[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGdiArtificialDecrementDriver(nullptr, static_cast<char>(1)), 0ULL, "GdiArtificialDecrementDriver[alt_flags_1]");
    ExpectValEq(GDI::InvokeGdiArtificialDecrementDriver(nullptr, static_cast<char>(-1)), 0ULL, "GdiArtificialDecrementDriver[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeGdiEntry2(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.SizedBuf<void*>(0U, 32U), io.SizedBuf<void*>(1U, 32U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(8U), nullptr, io.ZeroBuf<void*>(10U)), 0ULL, "GdiEntry2[opt_null_out]");
    ExpectValEq(GDI::InvokeGdiEntry2(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), nullptr, nullptr, nullptr, nullptr, io.ZeroBuf<void*>(6U), nullptr, io.ZeroBuf<void*>(8U), io.ZeroBuf<std::uint32_t*>(9U), io.ZeroBuf<void*>(10U)), 0ULL, "GdiEntry2[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGdiFlush(), 1ULL, "GdiFlush[calib_zero_arg_v2]");
    ExpectValEq(GDI::InvokeGdiGetBatchLimit(), 0x14ULL, "GdiGetBatchLimit[calib_zero_arg]");
    ExpectValEq(GDI::InvokeGdiGetCharDimensions(memDc.Dc(), nullptr, nullptr), static_cast<std::int32_t>(0x8U), "GdiGetCharDimensions[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeGdiGetCharDimensions(kInvalidDc, io.ZeroBuf<void*>(1U), io.ZeroBuf<std::int32_t*>(2U)), 0ULL, "GdiGetCharDimensions[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeGdiGetSpoolFileHandle(io.ZeroBuf<wchar_t*>(0U), io.ZeroBuf<DEVMODEW*>(1U), io.ZeroBuf<wchar_t*>(2U)), "GdiGetSpoolFileHandle[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeGdiGetSpoolFileHandle(nullptr, nullptr, nullptr), "GdiGetSpoolFileHandle[null_zero]");
    ExpectValEq(GDI::InvokeGdiGradientFill(memDc.Dc(), nullptr, 0U, nullptr, 0U, 0U), 0ULL, "GdiGradientFill[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeGdiGradientFill(kInvalidDc, io.ZeroBuf<void*>(1U), 0U, io.ZeroBuf<void*>(3U), 0U, 0U), 0ULL, "GdiGradientFill[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGdiIsMetaFileDC(memDc.Dc()), 0ULL, "GdiIsMetaFileDC[live_mem_dc]");
    ExpectValEq(GDI::InvokeGdiIsMetaFileDC(nullptr), 0ULL, "GdiIsMetaFileDC[null_zero]");
    ExpectValEq(GDI::InvokeGdiIsMetaPrintDC(1U), 0ULL, "GdiIsMetaPrintDC[alt_flags_1]");
    ExpectValEq(GDI::InvokeGdiIsMetaPrintDC(kInvalidFlags), 0ULL, "GdiIsMetaPrintDC[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeGdiIsPlayMetafileDC(MakeInvalid<std::uint32_t>(kInvalidHandleBits)), 0ULL, "GdiIsPlayMetafileDC[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGdiIsPlayMetafileDC(0U), 0ULL, "GdiIsPlayMetafileDC[null_zero]");
    ExpectValEq(GDI::InvokeGdiIsScreenDC(memDc.Dc()), 0ULL, "GdiIsScreenDC[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeGdiIsScreenDC(kInvalidDc), 0ULL, "GdiIsScreenDC[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGdiPlayEMF(io.ZeroBuf<wchar_t*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<wchar_t*>(2U), nullptr, io.ZeroBuf<void*>(4U)), 0ULL, "GdiPlayEMF[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGdiSetAttrs(nullptr), 1ULL, "GdiSetAttrs[null_zero]");
    ExpectValEq(GDI::InvokeGdiSetAttrs(io.ZeroBuf<void*>(0U)), 1ULL, "GdiSetAttrs[arg0_one]");
    ExpectValEq(GDI::InvokeGdiSetBatchLimit(kInvalidFlags), 0ULL, "GdiSetBatchLimit[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeGdiSetBatchLimit(0U), 0x14ULL, "GdiSetBatchLimit[calib_null_zero]");
    ExpectValEq(GDI::InvokeGdiTransparentBlt(nullptr, 0, 0, 0, 0, nullptr, 0, 0, 0, 0, 0U), 0ULL, "GdiTransparentBlt[null_zero]");
    ExpectValEq(GDI::InvokeGdiTransparentBlt(kInvalidDc, 0, 0, 0, 0, kInvalidDc, 0, 0, 0, 0, 0U), 0ULL, "GdiTransparentBlt[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGdiValidateHandle(0U), 1ULL, "GdiValidateHandle[null_zero]");
    ExpectValEq(GDI::InvokeGdiValidateHandle(MakeInvalid<std::uintptr_t>(kInvalidHwndBits)), 0ULL, "GdiValidateHandle[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGetArcDirection(kInvalidDc), 0ULL, "GetArcDirection[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetArcDirection(kInvalidDc), 0ULL, "GetArcDirection[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetAspectRatioFilterEx(kInvalidDc, io.OutSlot<SIZE*>(1U, 0ULL)), 0ULL, "GetAspectRatioFilterEx[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetAspectRatioFilterEx(kInvalidDc, nullptr), 0ULL, "GetAspectRatioFilterEx[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetBitmapBits(MakeInvalid<HBITMAP>(kInvalidHwndBits), 0, io.ZeroBuf<void*>(2U)), 0ULL, "GetBitmapBits[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetBitmapBits(MakeInvalid<HBITMAP>(kInvalidHwndBits), 0, nullptr), 0ULL, "GetBitmapBits[calib_invalid_handle_zero]");
}

// Group 5: GetBitmapDimensionEx .. GetTextExtentPoint32W
TEST(Func_Raii_Gdi32Full_NtGdiAndDrop1Parity, Group05_GetBitmapDimensionEx)
{
    ScopedIoBuffers io;
    const HANDLE kInvalidHandle = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    const HDC kInvalidDc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMemoryDc memDc(32, 32);
    ASSERT_TRUE(memDc.Valid());
    ExpectValEq(GDI::InvokeGetBitmapDimensionEx(MakeInvalid<HBITMAP>(kInvalidHwndBits), io.OutSlot<SIZE*>(1U, 0ULL)), 0ULL, "GetBitmapDimensionEx[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetBitmapDimensionEx(MakeInvalid<HBITMAP>(kInvalidHwndBits), nullptr), 0ULL, "GetBitmapDimensionEx[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetBoundsRect(kInvalidDc, io.ZeroBuf<RECT*>(1U), 0U), 0ULL, "GetBoundsRect[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetBoundsRect(kInvalidDc, nullptr, 0U), 0ULL, "GetBoundsRect[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetBrushOrgEx(kInvalidDc, io.SizedBuf<POINT*>(1U, 64U)), 0ULL, "GetBrushOrgEx[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeGetBrushOrgEx(kInvalidDc, io.SizedBuf<POINT*>(1U, 32U)), 0ULL, "GetBrushOrgEx[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeGetCharABCWidthsA(memDc.Dc(), 0U, 0U, nullptr), 0ULL, "GetCharABCWidthsA[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeGetCharABCWidthsA(kInvalidDc, 0U, 0U, io.ZeroBuf<ABC*>(3U)), 0ULL, "GetCharABCWidthsA[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetCharABCWidthsFloatA(memDc.Dc(), 0U, 0U, nullptr), 0ULL, "GetCharABCWidthsFloatA[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeGetCharABCWidthsFloatA(kInvalidDc, 0U, 0U, io.ZeroBuf<void*>(3U)), 0ULL, "GetCharABCWidthsFloatA[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetCharABCWidthsFloatW(kInvalidDc, 0U, 0U, io.ZeroBuf<void*>(3U)), 0ULL, "GetCharABCWidthsFloatW[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetCharABCWidthsFloatW(kInvalidDc, 0U, 0U, nullptr), 0ULL, "GetCharABCWidthsFloatW[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetCharABCWidthsW(kInvalidDc, 0U, 0U, io.ZeroBuf<ABC*>(3U)), 0ULL, "GetCharABCWidthsW[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetCharABCWidthsW(kInvalidDc, 0U, 0U, nullptr), 0ULL, "GetCharABCWidthsW[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetCharWidth32A(memDc.Dc(), 0U, 0U, nullptr), 0ULL, "GetCharWidth32A[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeGetCharWidth32A(kInvalidDc, 0U, 0U, io.ZeroBuf<std::int32_t*>(3U)), 0ULL, "GetCharWidth32A[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetCharWidth32W(kInvalidDc, 0U, 0U, io.ZeroBuf<std::int32_t*>(3U)), 0ULL, "GetCharWidth32W[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetCharWidth32W(kInvalidDc, 0U, 0U, nullptr), 0ULL, "GetCharWidth32W[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetCharWidthA(memDc.Dc(), 0U, 0U, nullptr), 0ULL, "GetCharWidthA[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeGetCharWidthA(kInvalidDc, 0U, 0U, io.ZeroBuf<std::int32_t*>(3U)), 0ULL, "GetCharWidthA[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetCharWidthFloatA(memDc.Dc(), 0U, 0U, nullptr), 0ULL, "GetCharWidthFloatA[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeGetCharWidthFloatA(kInvalidDc, 0U, 0U, io.ZeroBuf<float*>(3U)), 0ULL, "GetCharWidthFloatA[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetCharWidthFloatW(kInvalidDc, 0U, 0U, io.ZeroBuf<float*>(3U)), 0ULL, "GetCharWidthFloatW[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetCharWidthFloatW(kInvalidDc, 0U, 0U, nullptr), 0ULL, "GetCharWidthFloatW[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetCharWidthW(kInvalidDc, 0U, 0U, io.ZeroBuf<std::int32_t*>(3U)), 0ULL, "GetCharWidthW[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetCharWidthW(kInvalidDc, 0U, 0U, nullptr), 0ULL, "GetCharWidthW[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetClipBox(kInvalidDc, io.ZeroBuf<RECT*>(1U)), 0ULL, "GetClipBox[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetClipBox(kInvalidDc, nullptr), 0ULL, "GetClipBox[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetClipBoxImpl(kInvalidDc, io.ZeroBuf<void*>(1U)), 0ULL, "GetClipBoxImpl[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetClipBoxImpl(kInvalidDc, nullptr), 0ULL, "GetClipBoxImpl[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetClipRgn(kInvalidDc, MakeInvalid<HRGN>(kInvalidHwndBits)), -1, "GetClipRgn[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGetClipRgn(kInvalidDc, nullptr), -1, "GetClipRgn[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetCodePage(nullptr), 0x4E4ULL, "GetCodePage[null_zero]");
    ExpectValEq(GDI::InvokeGetCodePage(kInvalidDc), 0x4E4ULL, "GetCodePage[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGetColorAdjustment(kInvalidDc, io.ZeroBuf<const void*>(1U)), 0ULL, "GetColorAdjustment[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetColorAdjustment(kInvalidDc, nullptr), 0ULL, "GetColorAdjustment[calib_invalid_handle_zero]");
    ExpectPtrNull(GDI::InvokeGetColorSpace(nullptr), "GetColorSpace[null_zero]");
    ExpectPtrNull(GDI::InvokeGetColorSpace(kInvalidDc), "GetColorSpace[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGetCurrentPositionEx(kInvalidDc, io.SizedBuf<POINT*>(1U, 64U)), 0ULL, "GetCurrentPositionEx[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeGetCurrentPositionEx(kInvalidDc, io.SizedBuf<POINT*>(1U, 32U)), 0ULL, "GetCurrentPositionEx[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeGetDCBrushColor(nullptr), 0xFFFFFFFFULL, "GetDCBrushColor[null_zero]");
    ExpectValEq(GDI::InvokeGetDCBrushColor(kInvalidDc), 0xFFFFFFFFULL, "GetDCBrushColor[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGetDCDpiScaleValue(kInvalidDc), 1ULL, "GetDCDpiScaleValue[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGetDCDpiScaleValue(nullptr), 1ULL, "GetDCDpiScaleValue[calib_null_zero]");
    ExpectValEq(GDI::InvokeGetDCOrgEx(kInvalidDc, io.ZeroBuf<POINT*>(1U)), 0ULL, "GetDCOrgEx[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetDCOrgEx(kInvalidDc, nullptr), 0ULL, "GetDCOrgEx[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetDCPenColor(nullptr), 0xFFFFFFFFULL, "GetDCPenColor[null_zero]");
    ExpectValEq(GDI::InvokeGetDCPenColor(kInvalidDc), 0xFFFFFFFFULL, "GetDCPenColor[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGetDIBits(kInvalidDc, MakeInvalid<HBITMAP>(kInvalidHwndBits), 0U, static_cast<std::uint32_t>('A'), io.SizedBuf<void*>(4U, 64U), io.SizedBuf<void*>(5U, 64U), 0U), 0ULL, "GetDIBits[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeGetDIBits(kInvalidDc, MakeInvalid<HBITMAP>(kInvalidHwndBits), 0U, static_cast<std::uint32_t>('A'), io.SizedBuf<void*>(4U, 32U), io.SizedBuf<void*>(5U, 32U), 0U), 0ULL, "GetDIBits[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeGetEnhMetaFileDescriptionA(MakeInvalid<HENHMETAFILE>(kInvalidHandleBits), 0U, io.ZeroBuf<char*>(2U)), 0xFFFFFFFFULL, "GetEnhMetaFileDescriptionA[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetEnhMetaFileDescriptionA(MakeInvalid<HENHMETAFILE>(kInvalidHandleBits), 0U, nullptr), 0xFFFFFFFFULL, "GetEnhMetaFileDescriptionA[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetEnhMetaFileDescriptionW(MakeInvalid<HENHMETAFILE>(kInvalidHandleBits), 0U, io.ZeroBuf<wchar_t*>(2U)), 0xFFFFFFFFULL, "GetEnhMetaFileDescriptionW[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetEnhMetaFileDescriptionW(MakeInvalid<HENHMETAFILE>(kInvalidHandleBits), 0U, nullptr), 0xFFFFFFFFULL, "GetEnhMetaFileDescriptionW[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetEnhMetaFileHeader(MakeInvalid<HENHMETAFILE>(kInvalidHandleBits), 0U, io.ZeroBuf<ENHMETAHEADER*>(2U)), 0ULL, "GetEnhMetaFileHeader[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetEnhMetaFileHeader(MakeInvalid<HENHMETAFILE>(kInvalidHandleBits), 0U, nullptr), 0ULL, "GetEnhMetaFileHeader[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetFontData(kInvalidDc, 0U, 0U, io.ZeroBuf<void*>(3U), 0U), 0xFFFFFFFFULL, "GetFontData[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetFontData(kInvalidDc, 0U, 0U, nullptr, 0U), 0xFFFFFFFFULL, "GetFontData[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetGraphicsMode(nullptr), 0ULL, "GetGraphicsMode[null_zero]");
    ExpectValEq(GDI::InvokeGetGraphicsMode(kInvalidDc), 0ULL, "GetGraphicsMode[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGetLayout(nullptr), 0xFFFFFFFFULL, "GetLayout[null_zero]");
    ExpectValEq(GDI::InvokeGetLayout(kInvalidDc), 0xFFFFFFFFULL, "GetLayout[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGetNearestColor(kInvalidDc, 0U), 0xFFFFFFFFULL, "GetNearestColor[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetNearestColor(kInvalidDc, 0U), 0xFFFFFFFFULL, "GetNearestColor[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetNearestPaletteIndex(BitsAs<HPALETTE>(1ULL), 1U), 0xFFFFFFFFULL, "GetNearestPaletteIndex[alt_flags_1]");
    ExpectValEq(GDI::InvokeGetNearestPaletteIndex(MakeInvalid<HPALETTE>(kInvalidHwndBits), 0U), 0xFFFFFFFFULL, "GetNearestPaletteIndex[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetObjectA(nullptr, 0, nullptr), 0ULL, "GetObjectA[null_zero]");
    ExpectValEq(GDI::InvokeGetObjectA(kInvalidHandle, 0, io.ZeroBuf<void*>(2U)), 0ULL, "GetObjectA[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetObjectW(nullptr, 0, nullptr), 0ULL, "GetObjectW[null_zero]");
    ExpectValEq(GDI::InvokeGetObjectW(kInvalidHandle, 0, io.ZeroBuf<void*>(2U)), 0ULL, "GetObjectW[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetOutlineTextMetricsW(kInvalidDc, 0U, io.ZeroBuf<void*>(2U)), 0ULL, "GetOutlineTextMetricsW[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetOutlineTextMetricsW(kInvalidDc, 0U, nullptr), 0ULL, "GetOutlineTextMetricsW[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetPaletteEntries(MakeInvalid<HPALETTE>(kInvalidHwndBits), 0U, 0U, io.OutSlot<PALETTEENTRY*>(3U, 0ULL)), 0ULL, "GetPaletteEntries[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetPaletteEntries(MakeInvalid<HPALETTE>(kInvalidHwndBits), 0U, 0U, nullptr), 0ULL, "GetPaletteEntries[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetPath(kInvalidDc, io.ZeroBuf<POINT*>(1U), io.ZeroBuf<std::uint8_t*>(2U), 0), -1, "GetPath[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetPath(kInvalidDc, nullptr, nullptr, 0), -1, "GetPath[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetPolyFillMode(nullptr), 0ULL, "GetPolyFillMode[null_zero]");
    ExpectValEq(GDI::InvokeGetPolyFillMode(kInvalidDc), 0ULL, "GetPolyFillMode[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGetRandomRgn(kInvalidDc, MakeInvalid<HRGN>(kInvalidHwndBits), 0), -1, "GetRandomRgn[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetRandomRgn(kInvalidDc, nullptr, 0), -1, "GetRandomRgn[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetStretchBltMode(nullptr), 0ULL, "GetStretchBltMode[null_zero]");
    ExpectValEq(GDI::InvokeGetStretchBltMode(kInvalidDc), 0ULL, "GetStretchBltMode[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGetTextAlign(nullptr), 0xFFFFFFFFULL, "GetTextAlign[null_zero]");
    ExpectValEq(GDI::InvokeGetTextAlign(kInvalidDc), 0xFFFFFFFFULL, "GetTextAlign[calib_inv_h_zero]");
    ExpectNtIn(GDI::InvokeGetTextCharacterExtra(nullptr), { static_cast<std::int32_t>(0x80000000U) }, "GetTextCharacterExtra[null_zero]");
    ExpectNtIn(GDI::InvokeGetTextCharacterExtra(kInvalidDc), { static_cast<std::int32_t>(0x80000000U) }, "GetTextCharacterExtra[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeGetTextExtentPoint32A(kInvalidDc, kSampleAnsi, static_cast<std::int32_t>('A'), io.SizedBuf<SIZE*>(3U, 64U)), 0ULL, "GetTextExtentPoint32A[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeGetTextExtentPoint32A(kInvalidDc, kSampleAnsi, static_cast<std::int32_t>('A'), io.SizedBuf<SIZE*>(3U, 32U)), 0ULL, "GetTextExtentPoint32A[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeGetTextExtentPoint32W(kInvalidDc, kSampleWide, static_cast<std::int32_t>('A'), io.SizedBuf<SIZE*>(3U, 64U)), 0ULL, "GetTextExtentPoint32W[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeGetTextExtentPoint32W(kInvalidDc, kSampleWide, static_cast<std::int32_t>('A'), io.SizedBuf<SIZE*>(3U, 32U)), 0ULL, "GetTextExtentPoint32W[calib_inv_h_sized32]");
}

// Group 6: GetTextExtentPointA .. NtGdiColorCorrectPalette
TEST(Func_Raii_Gdi32Full_NtGdiAndDrop1Parity, Group06_GetTextExtentPointA)
{
    ScopedIoBuffers io;
    const HDC kInvalidDc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    ExpectValEq(GDI::InvokeGetTextExtentPointA(kInvalidDc, kSampleAnsi, static_cast<std::int32_t>('A'), io.SizedBuf<SIZE*>(3U, 64U)), 0ULL, "GetTextExtentPointA[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeGetTextExtentPointA(kInvalidDc, kSampleAnsi, static_cast<std::int32_t>('A'), io.SizedBuf<SIZE*>(3U, 32U)), 0ULL, "GetTextExtentPointA[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeGetTextExtentPointW(kInvalidDc, kSampleWide, static_cast<std::int32_t>('A'), io.SizedBuf<SIZE*>(3U, 64U)), 0ULL, "GetTextExtentPointW[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeGetTextExtentPointW(kInvalidDc, kSampleWide, static_cast<std::int32_t>('A'), io.SizedBuf<SIZE*>(3U, 32U)), 0ULL, "GetTextExtentPointW[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeGetTextFaceA(kInvalidDc, 0, io.ZeroBuf<char*>(2U)), 0ULL, "GetTextFaceA[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetTextFaceA(kInvalidDc, 0, nullptr), 0ULL, "GetTextFaceA[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetTextFaceW(kInvalidDc, 0, io.ZeroBuf<wchar_t*>(2U)), 0ULL, "GetTextFaceW[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetTextFaceW(kInvalidDc, 0, nullptr), 0ULL, "GetTextFaceW[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeGetTextMetricsA(kInvalidDc, io.SizedBuf<TEXTMETRICA*>(1U, 64U)), 0ULL, "GetTextMetricsA[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeGetTextMetricsA(kInvalidDc, io.SizedBuf<TEXTMETRICA*>(1U, 32U)), 0ULL, "GetTextMetricsA[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeGetTextMetricsW(kInvalidDc, io.SizedBuf<TEXTMETRICW*>(1U, 64U)), 0ULL, "GetTextMetricsW[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeGetTextMetricsW(kInvalidDc, io.SizedBuf<TEXTMETRICW*>(1U, 32U)), 0ULL, "GetTextMetricsW[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeGetViewportExtEx(kInvalidDc, io.OutSlot<SIZE*>(1U, 256ULL)), 0ULL, "GetViewportExtEx[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeGetViewportExtEx(kInvalidDc, io.OutSlot<SIZE*>(1U, 0ULL)), 0ULL, "GetViewportExtEx[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeGetViewportOrgEx(kInvalidDc, io.SizedBuf<POINT*>(1U, 64U)), 0ULL, "GetViewportOrgEx[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeGetViewportOrgEx(kInvalidDc, io.SizedBuf<POINT*>(1U, 32U)), 0ULL, "GetViewportOrgEx[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeGetWindowExtEx(kInvalidDc, io.OutSlot<SIZE*>(1U, 256ULL)), 0ULL, "GetWindowExtEx[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeGetWindowExtEx(kInvalidDc, io.OutSlot<SIZE*>(1U, 0ULL)), 0ULL, "GetWindowExtEx[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeGetWindowOrgEx(kInvalidDc, io.SizedBuf<POINT*>(1U, 64U)), 0ULL, "GetWindowOrgEx[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeGetWindowOrgEx(kInvalidDc, io.SizedBuf<POINT*>(1U, 32U)), 0ULL, "GetWindowOrgEx[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeGetWorldTransform(kInvalidDc, io.ZeroBuf<XFORM*>(1U)), 0ULL, "GetWorldTransform[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeGetWorldTransform(kInvalidDc, nullptr), 0ULL, "GetWorldTransform[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeIcmReleaseCachedColorSpace(nullptr), 1ULL, "IcmReleaseCachedColorSpace[null_zero]");
    ExpectValEq(GDI::InvokeIntersectClipRect(kInvalidDc, 0, 0, 0, 0), 0ULL, "IntersectClipRect[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeIntersectClipRect(nullptr, 0, 0, 0, 0), 0ULL, "IntersectClipRect[null_zero]");
    ExpectValEq(GDI::InvokeInvertRgn(nullptr, nullptr), 0ULL, "InvertRgn[null_zero]");
    ExpectValEq(GDI::InvokeInvertRgn(kInvalidDc, MakeInvalid<HRGN>(kInvalidHwndBits)), 0ULL, "InvertRgn[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeLPtoDP(nullptr, nullptr, 0), 1ULL, "LPtoDP[null_zero]");
    ExpectValEq(GDI::InvokeLPtoDP(kInvalidDc, io.ZeroBuf<POINT*>(1U), 0), 1ULL, "LPtoDP[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeLineDDA(1, 1, 1, 1, nullptr, 1), 0ULL, "LineDDA[alt_flags_1]");
    ExpectValEq(GDI::InvokeLineDDA(-1, -1, -1, -1, nullptr, static_cast<std::intptr_t>(-1)), 0ULL, "LineDDA[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeLineToImpl(static_cast<void*>(kInvalidDc), 1, 1), 0ULL, "LineToImpl[alt_flags_1]");
    ExpectValEq(GDI::InvokeLineToImpl(static_cast<void*>(kInvalidDc), 0, 0), 0ULL, "LineToImpl[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeLpkInitialize(1U), 1ULL, "LpkInitialize[alt_flags_1]");
    ExpectValEq(GDI::InvokeLpkInitialize(kInvalidFlags), 1ULL, "LpkInitialize[alt_flags_invalid]");
    ExpectVoidOk(GDI::InvokeLpkPresent(), "LpkPresent[zero_arg_idempotent]");
    ExpectValEq(GDI::InvokeMF_DeleteObjectHelper(nullptr), 1ULL, "MF_DeleteObjectHelper[null_zero]");
    ExpectValEq(GDI::InvokeMaskBlt(kInvalidDc, 0, 0, 0, 0, kInvalidDc, static_cast<std::int32_t>('A'), static_cast<std::int32_t>('A'), MakeInvalid<HBITMAP>(kInvalidHwndBits), 0, 0, 0U), 0ULL, "MaskBlt[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeMaskBlt(kInvalidDc, 0, 0, 0, 0, kInvalidDc, 0, 0, MakeInvalid<HBITMAP>(kInvalidHwndBits), 0, 0, 0U), 0ULL, "MaskBlt[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeModerncoreCreateICW(1U, 1U, 1U, 1U), 0ULL, "ModerncoreCreateICW[alt_flags_1]");
    ExpectValEq(GDI::InvokeModerncoreCreateICW(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "ModerncoreCreateICW[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeModerncoreDeleteDC(0U), 0ULL, "ModerncoreDeleteDC[null_zero]");
    ExpectValEq(GDI::InvokeModerncoreDeleteDC(1U), 0ULL, "ModerncoreDeleteDC[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeModerncoreGdiInit(), 0ULL, "ModerncoreGdiInit[zero_arg_idempotent]");
    ExpectValEq(GDI::InvokeModifyWorldTransform(kInvalidDc, io.SizedBuf<const XFORM*>(1U, 64U), 0U), 0ULL, "ModifyWorldTransform[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeModifyWorldTransform(kInvalidDc, io.SizedBuf<const XFORM*>(1U, 32U), 0U), 0ULL, "ModifyWorldTransform[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeMoveToExImpl(kInvalidDc, 0, 0U, io.SizedBuf<void*>(3U, 64U)), 0ULL, "MoveToExImpl[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeMoveToExImpl(kInvalidDc, 0, 0U, io.SizedBuf<void*>(3U, 32U)), 0ULL, "MoveToExImpl[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeNtGdiAbortDoc(nullptr), 0ULL, "NtGdiAbortDoc[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiAbortPath(0U), 0ULL, "NtGdiAbortPath[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiAbortPath(1U), 0ULL, "NtGdiAbortPath[null_ptr_flag1]");
    ExpectPtrNull(GDI::InvokeNtGdiAddFontMemResourceEx(0U, 0U, 0U, 0U, 0U), "NtGdiAddFontMemResourceEx[null_zero]");
    ExpectPtrNull(GDI::InvokeNtGdiAddFontMemResourceEx(1U, 1U, 1U, 1U, 1U), "NtGdiAddFontMemResourceEx[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiAlphaBlend(1U, 1U, 1U, 1U, 1, 1U, 1, 1, 1, 1, 1, 1U), 0ULL, "NtGdiAlphaBlend[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiAlphaBlend(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1, static_cast<std::uintptr_t>(-1), -1, -1, -1, -1, -1, static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiAlphaBlend[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiAngleArc(1U, 1U, 1U, 1U, 1, 1), 0ULL, "NtGdiAngleArc[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiAngleArc(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags, -1, -1), 0ULL, "NtGdiAngleArc[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiArcInternal(1U, 1U, 1U, 1U, 1, 1, 1, 1, 1, 1), 0ULL, "NtGdiArcInternal[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiArcInternal(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1, -1, -1, -1, -1, -1), 0ULL, "NtGdiArcInternal[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiBRUSHOBJ_DeleteRbrush(0U, 0U), 0ULL, "NtGdiBRUSHOBJ_DeleteRbrush[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiBRUSHOBJ_DeleteRbrush(1U, 1U), 0ULL, "NtGdiBRUSHOBJ_DeleteRbrush[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiBRUSHOBJ_hGetColorTransform(io.ZeroBuf<void*>(0U)), 0ULL, "NtGdiBRUSHOBJ_hGetColorTransform[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiBRUSHOBJ_hGetColorTransform(nullptr), 0ULL, "NtGdiBRUSHOBJ_hGetColorTransform[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiBRUSHOBJ_pvAllocRbrush(nullptr, 0U), 0ULL, "NtGdiBRUSHOBJ_pvAllocRbrush[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiBRUSHOBJ_pvGetRbrush(io.ZeroBuf<void*>(0U)), 0ULL, "NtGdiBRUSHOBJ_pvGetRbrush[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiBRUSHOBJ_pvGetRbrush(nullptr), 0ULL, "NtGdiBRUSHOBJ_pvGetRbrush[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiBRUSHOBJ_ulGetBrushColor(io.ZeroBuf<void*>(0U)), 0ULL, "NtGdiBRUSHOBJ_ulGetBrushColor[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiBRUSHOBJ_ulGetBrushColor(nullptr), 0ULL, "NtGdiBRUSHOBJ_ulGetBrushColor[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiBeginGdiRendering(1U, 1U, 1U), 0ULL, "NtGdiBeginGdiRendering[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiBeginGdiRendering(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiBeginGdiRendering[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiBitBlt(1U, 1U, 1U, 1U, 1, 1U, 1, 1, 1, 1, 1), 0ULL, "NtGdiBitBlt[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiBitBlt(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1, static_cast<std::uintptr_t>(-1), -1, -1, -1, -1, -1), 0ULL, "NtGdiBitBlt[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiCLIPOBJ_bEnum(io.ZeroBuf<void*>(0U), 1U, io.ZeroBuf<std::uint32_t*>(2U)), 0ULL, "NtGdiCLIPOBJ_bEnum[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiCLIPOBJ_bEnum(io.ZeroBuf<void*>(0U), 0U, io.ZeroBuf<std::uint32_t*>(2U)), 0ULL, "NtGdiCLIPOBJ_bEnum[invalid_handle_scratch]");
    ExpectValIn(GDI::InvokeNtGdiCLIPOBJ_cEnumStart(nullptr, 0, 0U, 0U, 0U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiCLIPOBJ_cEnumStart[null_zero]");
    ExpectValIn(GDI::InvokeNtGdiCLIPOBJ_cEnumStart(nullptr, 1, 1U, 1U, 1U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiCLIPOBJ_cEnumStart[null_ptr_flag1]");
    ExpectPtrNull(GDI::InvokeNtGdiCLIPOBJ_ppoGetPath(io.ZeroBuf<void*>(0U)), "NtGdiCLIPOBJ_ppoGetPath[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeNtGdiCLIPOBJ_ppoGetPath(nullptr), "NtGdiCLIPOBJ_ppoGetPath[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiChangeGhostFont(0U, 256), 0ULL, "NtGdiChangeGhostFont[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeNtGdiChangeGhostFont(1U, 0), 0ULL, "NtGdiChangeGhostFont[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiCheckBitmapBits(1U, 1U, 1U, 1U, 1U, 1, 1, 1U), 0ULL, "NtGdiCheckBitmapBits[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiCheckBitmapBits(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags, -1, -1, static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiCheckBitmapBits[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiColorCorrectPalette(1U, 1U, 1U, 1U, 1U, 1), 0ULL, "NtGdiColorCorrectPalette[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiColorCorrectPalette(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags, kInvalidFlags, static_cast<std::uintptr_t>(-1), -1), 0ULL, "NtGdiColorCorrectPalette[alt_flags_invalid]");
}

// Group 7: NtGdiCombineTransform .. NtGdiDdCreateSurfaceEx
TEST(Func_Raii_Gdi32Full_NtGdiAndDrop1Parity, Group07_NtGdiCombineTransform)
{
    ScopedIoBuffers io;
    const HDC kInvalidDc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMemoryDc memDc(32, 32);
    ASSERT_TRUE(memDc.Valid());
    ExpectValEq(GDI::InvokeNtGdiCombineTransform(io.ZeroBuf<void*>(0U), io.SizedBuf<const void*>(1U, 256U), io.SizedBuf<const void*>(2U, 256U)), 1ULL, "NtGdiCombineTransform[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeNtGdiCombineTransform(io.ZeroBuf<void*>(0U), io.ZeroBuf<const void*>(1U), io.ZeroBuf<const void*>(2U)), 1ULL, "NtGdiCombineTransform[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiConfigureOPMProtectedOutput(io.ZeroBuf<void*>(0U), io.SizedBuf<const void*>(1U, 256U), 256U, io.SizedBuf<const void*>(3U, 256U)), { static_cast<std::int32_t>(0xC01E050CU) }, "NtGdiConfigureOPMProtectedOutput[sized_scratch_buf]");
    ExpectNtIn(GDI::InvokeNtGdiConfigureOPMProtectedOutput(io.ZeroBuf<void*>(0U), io.ZeroBuf<const void*>(1U), 0U, io.ZeroBuf<const void*>(3U)), { static_cast<std::int32_t>(0xC01E050CU) }, "NtGdiConfigureOPMProtectedOutput[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiCreateBitmap(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags, kInvalidFlags, static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiCreateBitmap[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiCreateBitmap(0U, 0U, 0U, 0U, 0U), 0ULL, "NtGdiCreateBitmap[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiCreateBitmapFromDxSurface(memDc.Dc(), 0U, 0U, 0U, nullptr), 0ULL, "NtGdiCreateBitmapFromDxSurface[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeNtGdiCreateBitmapFromDxSurface(nullptr, 0U, 0U, 0U, nullptr), 0ULL, "NtGdiCreateBitmapFromDxSurface[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiCreateBitmapFromDxSurface2(memDc.Dc(), 0U, 0U, 0U, 0U, 0, nullptr), 0ULL, "NtGdiCreateBitmapFromDxSurface2[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeNtGdiCreateBitmapFromDxSurface2(nullptr, 0U, 0U, 0U, 0U, 0, nullptr), 0ULL, "NtGdiCreateBitmapFromDxSurface2[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiCreateClientObj(1U), 0ULL, "NtGdiCreateClientObj[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiCreateClientObj(kInvalidFlags), 0ULL, "NtGdiCreateClientObj[alt_flags_invalid]");
    ExpectPtrNull(GDI::InvokeNtGdiCreateColorSpace(nullptr), "NtGdiCreateColorSpace[null_zero]");
    ExpectPtrNull(GDI::InvokeNtGdiCreateCompatibleBitmap(memDc.Dc(), 0, 0), "NtGdiCreateCompatibleBitmap[size_query_zero_buf]");
    ExpectPtrNull(GDI::InvokeNtGdiCreateCompatibleBitmap(kInvalidDc, 0, 0), "NtGdiCreateCompatibleBitmap[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeNtGdiCreateCompatibleDC(kInvalidDc), "NtGdiCreateCompatibleDC[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeNtGdiCreateCompatibleDC(BitsAs<HDC>(1ULL)), "NtGdiCreateCompatibleDC[arg0_one]");
    ExpectValEq(GDI::InvokeNtGdiCreateDIBBrush(1U, 1U, 1U, 1U, 1, 1U), 0ULL, "NtGdiCreateDIBBrush[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiCreateDIBBrush(static_cast<std::uintptr_t>(-1), kInvalidFlags, static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1, static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiCreateDIBBrush[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiCreateDIBSection(0U, 0U, 0U, 0U, 0, 0, 0, nullptr, 0U), 0ULL, "NtGdiCreateDIBSection[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiCreateDIBitmapInternal(0U, 0U, 0U, 0U, nullptr, 0U, 0, 0, 0, 0, 0U), 0ULL, "NtGdiCreateDIBitmapInternal[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiCreateHatchBrushInternal(static_cast<std::uintptr_t>(-1), kInvalidFlags, static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiCreateHatchBrushInternal[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiCreateHatchBrushInternal(static_cast<std::uintptr_t>(-42), 0U, 0U), 0ULL, "NtGdiCreateHatchBrushInternal[arg0_neg42]");
    ExpectPtrNull(GDI::InvokeNtGdiCreateMetafileDC(kInvalidDc), "NtGdiCreateMetafileDC[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeNtGdiCreateMetafileDC(BitsAs<HDC>(1ULL)), "NtGdiCreateMetafileDC[arg0_one]");
    ExpectNtIn(GDI::InvokeNtGdiCreateOPMProtectedOutput(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U)), { static_cast<std::int32_t>(0xC000000DU) }, "NtGdiCreateOPMProtectedOutput[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiCreateOPMProtectedOutput(nullptr, nullptr), { static_cast<std::int32_t>(0xC01E05E4U) }, "NtGdiCreateOPMProtectedOutput[null_zero]");
    ExpectNtIn(GDI::InvokeNtGdiCreateOPMProtectedOutputs(nullptr, 0U, 0U, io.OutSlot<std::uint32_t*>(3U, 0ULL), nullptr), { static_cast<std::int32_t>(0xC01E05E1U) }, "NtGdiCreateOPMProtectedOutputs[size_query_zero_buf]");
    ExpectNtIn(GDI::InvokeNtGdiCreateOPMProtectedOutputs(io.ZeroBuf<const void*>(0U), 0U, 0U, io.OutSlot<std::uint32_t*>(3U, 0ULL), io.ZeroBuf<void*>(4U)), { static_cast<std::int32_t>(0xC01E05E1U) }, "NtGdiCreateOPMProtectedOutputs[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiCreatePaletteInternal(nullptr, 0U), 0ULL, "NtGdiCreatePaletteInternal[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiCreatePen(1U, 1U, 1U, 1U), 0ULL, "NtGdiCreatePen[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiCreatePen(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags, static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiCreatePen[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiCreateServerMetaFile(0U, 0U, nullptr, 0U, 0U, 0U), 0ULL, "NtGdiCreateServerMetaFile[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiCreateSessionMappedDIBSection(0U, 0U, 0U, 0U, 0, 0, 0, nullptr), 0ULL, "NtGdiCreateSessionMappedDIBSection[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiCreateSolidBrush(1U, 1U), 0ULL, "NtGdiCreateSolidBrush[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiCreateSolidBrush(kInvalidFlags, static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiCreateSolidBrush[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiD3dContextCreate(1U, 1U, 1U, 1U), 0ULL, "NtGdiD3dContextCreate[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiD3dContextCreate(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiD3dContextCreate[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiD3dContextDestroy(0U), 0ULL, "NtGdiD3dContextDestroy[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiD3dContextDestroy(1U), 0ULL, "NtGdiD3dContextDestroy[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiD3dContextDestroyAll(0U), 0ULL, "NtGdiD3dContextDestroyAll[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiD3dContextDestroyAll(1U), 0ULL, "NtGdiD3dContextDestroyAll[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiD3dDrawPrimitives2(1U, 1U, 1U, 1U, 1U, 1U, 1U), 0ULL, "NtGdiD3dDrawPrimitives2[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiD3dDrawPrimitives2(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiD3dDrawPrimitives2[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiD3dValidateTextureStageState(1U), 0ULL, "NtGdiD3dValidateTextureStageState[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiD3dValidateTextureStageState(static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiD3dValidateTextureStageState[alt_flags_invalid]");
    ExpectNtIn(GDI::InvokeNtGdiDDCCIGetCapabilitiesString(1U, 1U, 1U), { static_cast<std::int32_t>(0xC01E058CU) }, "NtGdiDDCCIGetCapabilitiesString[alt_flags_1]");
    ExpectNtIn(GDI::InvokeNtGdiDDCCIGetCapabilitiesString(kInvalidFlags, kInvalidFlags, kInvalidFlags), { static_cast<std::int32_t>(0xC01E058CU) }, "NtGdiDDCCIGetCapabilitiesString[alt_flags_invalid]");
    ExpectNtIn(GDI::InvokeNtGdiDDCCIGetCapabilitiesStringLength(1U, io.ZeroBuf<void*>(1U)), { static_cast<std::int32_t>(0xC01E058CU) }, "NtGdiDDCCIGetCapabilitiesStringLength[alt_flags_1]");
    ExpectNtIn(GDI::InvokeNtGdiDDCCIGetCapabilitiesStringLength(0U, io.ZeroBuf<void*>(1U)), { static_cast<std::int32_t>(0xC01E058CU) }, "NtGdiDDCCIGetCapabilitiesStringLength[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiDDCCIGetTimingReport(1U, io.ZeroBuf<void*>(1U)), { static_cast<std::int32_t>(0xC01E058CU) }, "NtGdiDDCCIGetTimingReport[alt_flags_1]");
    ExpectNtIn(GDI::InvokeNtGdiDDCCIGetTimingReport(0U, io.ZeroBuf<void*>(1U)), { static_cast<std::int32_t>(0xC01E058CU) }, "NtGdiDDCCIGetTimingReport[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiDDCCIGetVCPFeature(1U, 1U, io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U)), { static_cast<std::int32_t>(0xC01E058CU) }, "NtGdiDDCCIGetVCPFeature[alt_flags_1]");
    ExpectNtIn(GDI::InvokeNtGdiDDCCIGetVCPFeature(0U, 0U, io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U)), { static_cast<std::int32_t>(0xC01E058CU) }, "NtGdiDDCCIGetVCPFeature[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiDDCCISaveCurrentSettings(1U), { static_cast<std::int32_t>(0xC01E058CU) }, "NtGdiDDCCISaveCurrentSettings[alt_flags_1]");
    ExpectNtIn(GDI::InvokeNtGdiDDCCISaveCurrentSettings(kInvalidFlags), { static_cast<std::int32_t>(0xC01E058CU) }, "NtGdiDDCCISaveCurrentSettings[alt_flags_invalid]");
    ExpectNtIn(GDI::InvokeNtGdiDDCCISetVCPFeature(1U, 1U, 1U), { static_cast<std::int32_t>(0xC01E058CU) }, "NtGdiDDCCISetVCPFeature[alt_flags_1]");
    ExpectNtIn(GDI::InvokeNtGdiDDCCISetVCPFeature(kInvalidFlags, kInvalidFlags, kInvalidFlags), { static_cast<std::int32_t>(0xC01E058CU) }, "NtGdiDDCCISetVCPFeature[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdAddAttachedSurface(1U, 1U, 1U), 0ULL, "NtGdiDdAddAttachedSurface[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdAddAttachedSurface(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdAddAttachedSurface[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdAlphaBlt(1U, 1U, 1U), 0ULL, "NtGdiDdAlphaBlt[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdAlphaBlt(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdAlphaBlt[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdAttachSurface(1U, 1U), 0ULL, "NtGdiDdAttachSurface[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdAttachSurface(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdAttachSurface[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdBeginMoCompFrame(1U, 1U), 0ULL, "NtGdiDdBeginMoCompFrame[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdBeginMoCompFrame(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdBeginMoCompFrame[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdBlt(1U, 1U, 1U), 0ULL, "NtGdiDdBlt[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdBlt(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdBlt[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdCanCreateD3DBuffer(1U, 1U), 0ULL, "NtGdiDdCanCreateD3DBuffer[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdCanCreateD3DBuffer(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdCanCreateD3DBuffer[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdCanCreateSurface(1U, 1U), 0ULL, "NtGdiDdCanCreateSurface[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdCanCreateSurface(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdCanCreateSurface[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdColorControl(1U, 1U), 0ULL, "NtGdiDdColorControl[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdColorControl(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdColorControl[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdCreateD3DBuffer(1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U), 0ULL, "NtGdiDdCreateD3DBuffer[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdCreateD3DBuffer(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdCreateD3DBuffer[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdCreateDirectDrawObject(1U), 0ULL, "NtGdiDdCreateDirectDrawObject[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdCreateDirectDrawObject(static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdCreateDirectDrawObject[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdCreateMoComp(1U, 1U), 0ULL, "NtGdiDdCreateMoComp[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdCreateMoComp(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdCreateMoComp[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdCreateSurface(1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U), 0ULL, "NtGdiDdCreateSurface[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdCreateSurface(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdCreateSurface[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdCreateSurfaceEx(1U, 1U, 1U), 0ULL, "NtGdiDdCreateSurfaceEx[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdCreateSurfaceEx(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdCreateSurfaceEx[alt_flags_invalid]");
}

// Group 8: NtGdiDdCreateSurfaceObject .. NtGdiDvpFlipVideoPort
TEST(Func_Raii_Gdi32Full_NtGdiAndDrop1Parity, Group08_NtGdiDdCreateSurfaceObject)
{
    ExpectValEq(GDI::InvokeNtGdiDdCreateSurfaceObject(1U, 1U, 1U, 1U, 1U, 1U), 0ULL, "NtGdiDdCreateSurfaceObject[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdCreateSurfaceObject(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdCreateSurfaceObject[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdDeleteDirectDrawObject(0U), 0ULL, "NtGdiDdDeleteDirectDrawObject[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDdDeleteDirectDrawObject(1U), 0ULL, "NtGdiDdDeleteDirectDrawObject[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiDdDeleteSurfaceObject(0U), 0ULL, "NtGdiDdDeleteSurfaceObject[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDdDeleteSurfaceObject(1U), 0ULL, "NtGdiDdDeleteSurfaceObject[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiDdDestroyD3DBuffer(0U), 0ULL, "NtGdiDdDestroyD3DBuffer[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDdDestroyD3DBuffer(1U), 0ULL, "NtGdiDdDestroyD3DBuffer[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiDdDestroyMoComp(0U, 0U), 0ULL, "NtGdiDdDestroyMoComp[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDdDestroyMoComp(1U, 1U), 0ULL, "NtGdiDdDestroyMoComp[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiDdDestroySurface(0U, 0U), 0ULL, "NtGdiDdDestroySurface[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDdDestroySurface(1U, 1U), 0ULL, "NtGdiDdDestroySurface[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiDdEndMoCompFrame(1U, 1U), 0ULL, "NtGdiDdEndMoCompFrame[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdEndMoCompFrame(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdEndMoCompFrame[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdFlip(1U, 1U, 1U, 1U, 1U), 0ULL, "NtGdiDdFlip[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdFlip(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdFlip[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdFlipToGDISurface(1U, 1U), 0ULL, "NtGdiDdFlipToGDISurface[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdFlipToGDISurface(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdFlipToGDISurface[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdGetAvailDriverMemory(1U, 1U), 0ULL, "NtGdiDdGetAvailDriverMemory[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdGetAvailDriverMemory(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdGetAvailDriverMemory[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdGetBltStatus(1U, 1U), 0ULL, "NtGdiDdGetBltStatus[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdGetBltStatus(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdGetBltStatus[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdGetDC(1U, 1U), 0ULL, "NtGdiDdGetDC[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdGetDC(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdGetDC[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdGetDriverInfo(1U, 1U), 0ULL, "NtGdiDdGetDriverInfo[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdGetDriverInfo(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdGetDriverInfo[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdGetDriverState(1U), 0ULL, "NtGdiDdGetDriverState[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdGetDriverState(static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdGetDriverState[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdGetDxHandle(1U, 1U, 1U), 0ULL, "NtGdiDdGetDxHandle[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdGetDxHandle(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdGetDxHandle[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdGetFlipStatus(1U, 1U), 0ULL, "NtGdiDdGetFlipStatus[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdGetFlipStatus(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdGetFlipStatus[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdGetInternalMoCompInfo(1U, 1U), 0ULL, "NtGdiDdGetInternalMoCompInfo[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdGetInternalMoCompInfo(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdGetInternalMoCompInfo[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdGetMoCompBuffInfo(1U, 1U), 0ULL, "NtGdiDdGetMoCompBuffInfo[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdGetMoCompBuffInfo(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdGetMoCompBuffInfo[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdGetMoCompFormats(1U, 1U), 0ULL, "NtGdiDdGetMoCompFormats[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdGetMoCompFormats(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdGetMoCompFormats[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdGetMoCompGuids(1U, 1U), 0ULL, "NtGdiDdGetMoCompGuids[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdGetMoCompGuids(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdGetMoCompGuids[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdGetScanLine(1U, 1U), 0ULL, "NtGdiDdGetScanLine[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdGetScanLine(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdGetScanLine[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdLock(0U, 0U, 0U), 0ULL, "NtGdiDdLock[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDdLock(1U, 1U, 1U), 0ULL, "NtGdiDdLock[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiDdLockD3D(0U, 0U), 0ULL, "NtGdiDdLockD3D[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDdLockD3D(1U, 1U), 0ULL, "NtGdiDdLockD3D[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiDdQueryDirectDrawObject(1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U, 1U), 0ULL, "NtGdiDdQueryDirectDrawObject[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdQueryDirectDrawObject(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdQueryDirectDrawObject[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdQueryMoCompStatus(1U, 1U), 0ULL, "NtGdiDdQueryMoCompStatus[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdQueryMoCompStatus(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdQueryMoCompStatus[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdReenableDirectDrawObject(1U, 1U), 0ULL, "NtGdiDdReenableDirectDrawObject[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdReenableDirectDrawObject(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdReenableDirectDrawObject[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdReleaseDC(0U), 0ULL, "NtGdiDdReleaseDC[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDdReleaseDC(1U), 0ULL, "NtGdiDdReleaseDC[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiDdRenderMoComp(1U, 1U), 0ULL, "NtGdiDdRenderMoComp[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdRenderMoComp(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdRenderMoComp[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdResetVisrgn(0U, 0U), 0ULL, "NtGdiDdResetVisrgn[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDdResetVisrgn(1U, 1U), 0ULL, "NtGdiDdResetVisrgn[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiDdSetColorKey(1U, 1U), 0ULL, "NtGdiDdSetColorKey[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdSetColorKey(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdSetColorKey[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdSetExclusiveMode(1U, 1U), 0ULL, "NtGdiDdSetExclusiveMode[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdSetExclusiveMode(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdSetExclusiveMode[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdSetGammaRamp(1U, 1U, 1U), 0ULL, "NtGdiDdSetGammaRamp[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdSetGammaRamp(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdSetGammaRamp[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdSetOverlayPosition(1U, 1U, 1U), 0ULL, "NtGdiDdSetOverlayPosition[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdSetOverlayPosition(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdSetOverlayPosition[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdUnlock(1U, 1U), 0ULL, "NtGdiDdUnlock[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdUnlock(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdUnlock[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdUnlockD3D(1U, 1U), 0ULL, "NtGdiDdUnlockD3D[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdUnlockD3D(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdUnlockD3D[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdUpdateOverlay(1U, 1U, 1U), 0ULL, "NtGdiDdUpdateOverlay[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDdUpdateOverlay(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDdUpdateOverlay[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDdWaitForVerticalBlank(0U, 0U), 0ULL, "NtGdiDdWaitForVerticalBlank[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDdWaitForVerticalBlank(1U, 1U), 0ULL, "NtGdiDdWaitForVerticalBlank[null_ptr_flag1]");
    ExpectNtIn(GDI::InvokeNtGdiDestroyOPMProtectedOutput(nullptr), { static_cast<std::int32_t>(0xC01E050CU) }, "NtGdiDestroyOPMProtectedOutput[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDoPalette(1U, 1U, 1U, 1U, 1, 1), 0ULL, "NtGdiDoPalette[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDoPalette(static_cast<std::uintptr_t>(-1), kInvalidFlags, kInvalidFlags, static_cast<std::uintptr_t>(-1), -1, -1), 0ULL, "NtGdiDoPalette[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDvpAcquireNotification(1U, 1U, 1U), 0ULL, "NtGdiDvpAcquireNotification[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDvpAcquireNotification(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDvpAcquireNotification[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDvpCanCreateVideoPort(1U, 1U), 0ULL, "NtGdiDvpCanCreateVideoPort[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDvpCanCreateVideoPort(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDvpCanCreateVideoPort[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDvpColorControl(1U, 1U), 0ULL, "NtGdiDvpColorControl[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDvpColorControl(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDvpColorControl[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDvpCreateVideoPort(1U, 1U), 0ULL, "NtGdiDvpCreateVideoPort[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDvpCreateVideoPort(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDvpCreateVideoPort[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDvpDestroyVideoPort(0U, 0U), 0ULL, "NtGdiDvpDestroyVideoPort[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDvpDestroyVideoPort(1U, 1U), 0ULL, "NtGdiDvpDestroyVideoPort[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiDvpFlipVideoPort(1U, 1U, 1U, 1U), 0ULL, "NtGdiDvpFlipVideoPort[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDvpFlipVideoPort(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDvpFlipVideoPort[alt_flags_invalid]");
}

// Group 9: NtGdiDvpGetVideoPortBandwidth .. NtGdiExtEscape
TEST(Func_Raii_Gdi32Full_NtGdiAndDrop1Parity, Group09_NtGdiDvpGetVideoPortBandwidth)
{
    ScopedIoBuffers io;
    const HDC kInvalidDc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMemoryDc memDc(32, 32);
    ASSERT_TRUE(memDc.Valid());
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoPortBandwidth(1U, 1U), 0ULL, "NtGdiDvpGetVideoPortBandwidth[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoPortBandwidth(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDvpGetVideoPortBandwidth[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoPortConnectInfo(1U, 1U), 0ULL, "NtGdiDvpGetVideoPortConnectInfo[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoPortConnectInfo(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDvpGetVideoPortConnectInfo[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoPortField(1U, 1U), 0ULL, "NtGdiDvpGetVideoPortField[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoPortField(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDvpGetVideoPortField[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoPortFlipStatus(1U, 1U), 0ULL, "NtGdiDvpGetVideoPortFlipStatus[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoPortFlipStatus(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDvpGetVideoPortFlipStatus[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoPortInputFormats(1U, 1U), 0ULL, "NtGdiDvpGetVideoPortInputFormats[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoPortInputFormats(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDvpGetVideoPortInputFormats[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoPortLine(1U, 1U), 0ULL, "NtGdiDvpGetVideoPortLine[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoPortLine(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDvpGetVideoPortLine[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoPortOutputFormats(1U, 1U), 0ULL, "NtGdiDvpGetVideoPortOutputFormats[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoPortOutputFormats(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDvpGetVideoPortOutputFormats[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoSignalStatus(1U, 1U), 0ULL, "NtGdiDvpGetVideoSignalStatus[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDvpGetVideoSignalStatus(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDvpGetVideoSignalStatus[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDvpReleaseNotification(0U, 0U), 0ULL, "NtGdiDvpReleaseNotification[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDvpReleaseNotification(1U, 1U), 0ULL, "NtGdiDvpReleaseNotification[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiDvpUpdateVideoPort(1U, 1U, 1U, 1U), 0ULL, "NtGdiDvpUpdateVideoPort[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDvpUpdateVideoPort(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDvpUpdateVideoPort[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiDvpWaitForVideoPortSync(0U, 0U), 0ULL, "NtGdiDvpWaitForVideoPortSync[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiDvpWaitForVideoPortSync(1U, 1U), 0ULL, "NtGdiDvpWaitForVideoPortSync[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiDxgGenericThunk(1U, 1U, 1U, 1U, 1U, 1U), 0ULL, "NtGdiDxgGenericThunk[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiDxgGenericThunk(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiDxgGenericThunk[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiEllipse(1U, 1U, 1U, 1U, 1), 0ULL, "NtGdiEllipse[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEllipse(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1), 0ULL, "NtGdiEllipse[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiEndDoc(nullptr), 0ULL, "NtGdiEndDoc[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiEndGdiRendering(1U, 1U, io.ZeroBuf<void*>(2U), 1U), 0ULL, "NtGdiEndGdiRendering[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEndGdiRendering(0U, 0U, io.ZeroBuf<void*>(2U), 0U), 0ULL, "NtGdiEndGdiRendering[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEndPage(nullptr), 0ULL, "NtGdiEndPage[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiEngAlphaBlend(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U)), 0ULL, "NtGdiEngAlphaBlend[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEngAlphaBlend(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), 0ULL, "NtGdiEngAlphaBlend[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiEngAssociateSurface(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), 1U), 0ULL, "NtGdiEngAssociateSurface[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngAssociateSurface(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), 0U), 0ULL, "NtGdiEngAssociateSurface[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEngBitBlt(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(7U), io.ZeroBuf<void*>(8U), io.ZeroBuf<void*>(9U), 1U), 0ULL, "NtGdiEngBitBlt[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngBitBlt(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(7U), io.ZeroBuf<void*>(8U), io.ZeroBuf<void*>(9U), 0U), 0ULL, "NtGdiEngBitBlt[invalid_handle_scratch]");
    { void* const kInvalidSurf = nullptr; const auto r = GDI::InvokeNtGdiEngCheckAbort(kInvalidSurf); ASSERT_TRUE(r.has_value()); EXPECT_TRUE(*r == 0U || *r == 1U); }
    ExpectValEq(GDI::InvokeNtGdiEngComputeGlyphSet(1, 1, 1), 0ULL, "NtGdiEngComputeGlyphSet[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngComputeGlyphSet(-1, -1, -1), 0ULL, "NtGdiEngComputeGlyphSet[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiEngCopyBits(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U)), 0ULL, "NtGdiEngCopyBits[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEngCopyBits(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), 0ULL, "NtGdiEngCopyBits[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiEngCreateClip(), 0ULL, "NtGdiEngCreateClip[zero_arg_idempotent]");
    ExpectNtIn(GDI::InvokeNtGdiEngDeleteClip(nullptr), { static_cast<std::int32_t>(0xC000000DU), static_cast<std::int32_t>(0xC0000002U) }, "NtGdiEngDeleteClip[null_zero]");
    ExpectNtIn(GDI::InvokeNtGdiEngDeletePath(nullptr), { static_cast<std::int32_t>(0xC000000DU), static_cast<std::int32_t>(0xC0000002U) }, "NtGdiEngDeletePath[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiEngEraseSurface(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), 1U), 0ULL, "NtGdiEngEraseSurface[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngEraseSurface(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), 0U), 0ULL, "NtGdiEngEraseSurface[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEngFillPath(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), 1U, 1U), 0ULL, "NtGdiEngFillPath[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngFillPath(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), 0U, 0U), 0ULL, "NtGdiEngFillPath[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEngGradientFill(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), 1U, io.ZeroBuf<void*>(5U), 1U, io.ZeroBuf<void*>(7U), io.ZeroBuf<void*>(8U), 1U), 0ULL, "NtGdiEngGradientFill[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngGradientFill(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), 0U, io.ZeroBuf<void*>(5U), 0U, io.ZeroBuf<void*>(7U), io.ZeroBuf<void*>(8U), 0U), 0ULL, "NtGdiEngGradientFill[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEngLineTo(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), 1, 1, 1, 1, io.ZeroBuf<void*>(7U), 1U), 0ULL, "NtGdiEngLineTo[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngLineTo(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), 0, 0, 0, 0, io.ZeroBuf<void*>(7U), 0U), 0ULL, "NtGdiEngLineTo[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeNtGdiEngLockSurface(nullptr), "NtGdiEngLockSurface[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiEngMarkBandingSurface(io.ZeroBuf<void*>(0U)), 0ULL, "NtGdiEngMarkBandingSurface[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEngMarkBandingSurface(nullptr), 0ULL, "NtGdiEngMarkBandingSurface[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiEngPaint(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), 1U), 0ULL, "NtGdiEngPaint[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngPaint(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), 0U), 0ULL, "NtGdiEngPaint[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEngPlgBlt(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(7U), io.ZeroBuf<void*>(8U), io.ZeroBuf<void*>(9U), 1U), 0ULL, "NtGdiEngPlgBlt[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngPlgBlt(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(7U), io.ZeroBuf<void*>(8U), io.ZeroBuf<void*>(9U), 0U), 0ULL, "NtGdiEngPlgBlt[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEngStretchBlt(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(7U), io.ZeroBuf<void*>(8U), io.ZeroBuf<void*>(9U), 1U), 0ULL, "NtGdiEngStretchBlt[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngStretchBlt(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(7U), io.ZeroBuf<void*>(8U), io.ZeroBuf<void*>(9U), 0U), 0ULL, "NtGdiEngStretchBlt[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEngStretchBltROP(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(7U), io.ZeroBuf<void*>(8U), io.ZeroBuf<void*>(9U), 1U, io.ZeroBuf<void*>(11U), 1U), 0ULL, "NtGdiEngStretchBltROP[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngStretchBltROP(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(7U), io.ZeroBuf<void*>(8U), io.ZeroBuf<void*>(9U), 0U, io.ZeroBuf<void*>(11U), 0U), 0ULL, "NtGdiEngStretchBltROP[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEngStrokeAndFillPath(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(7U), 1U, 1U), 0ULL, "NtGdiEngStrokeAndFillPath[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngStrokeAndFillPath(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(7U), 0U, 0U), 0ULL, "NtGdiEngStrokeAndFillPath[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEngStrokePath(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), 1U), 0ULL, "NtGdiEngStrokePath[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngStrokePath(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), 0U), 0ULL, "NtGdiEngStrokePath[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEngTextOut(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(7U), io.ZeroBuf<void*>(8U), 1U), 0ULL, "NtGdiEngTextOut[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngTextOut(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(7U), io.ZeroBuf<void*>(8U), 0U), 0ULL, "NtGdiEngTextOut[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEngTransparentBlt(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), 1U, 1U), 0ULL, "NtGdiEngTransparentBlt[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiEngTransparentBlt(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), 0U, 0U), 0ULL, "NtGdiEngTransparentBlt[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiEngUnlockSurface(io.ZeroBuf<void*>(0U)), { static_cast<std::int32_t>(0xC000000DU), static_cast<std::int32_t>(0xC0000002U) }, "NtGdiEngUnlockSurface[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiEngUnlockSurface(nullptr), { static_cast<std::int32_t>(0xC000000DU), static_cast<std::int32_t>(0xC0000002U) }, "NtGdiEngUnlockSurface[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiEnsureDpiDepDefaultGuiFontForPlateau(io.SizedBuf<const void*>(0U, 256U)), 0ULL, "NtGdiEnsureDpiDepDefaultGuiFontForPlateau[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeNtGdiEnsureDpiDepDefaultGuiFontForPlateau(io.ZeroBuf<const void*>(0U)), 0ULL, "NtGdiEnsureDpiDepDefaultGuiFontForPlateau[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiEnumObjects(memDc.Dc(), 0, nullptr, 0), 0ULL, "NtGdiEnumObjects[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeNtGdiEnumObjects(kInvalidDc, 0, nullptr, 0), 0ULL, "NtGdiEnumObjects[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiExtCreatePen(1U, 1U, 1U, 1U, 1U, 1U, 1, 1U, 1, 1, 1U), 0ULL, "NtGdiExtCreatePen[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiExtCreatePen(kInvalidFlags, kInvalidFlags, static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1, static_cast<std::uintptr_t>(-1), -1, -1, static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiExtCreatePen[alt_flags_invalid]");
    ExpectPtrNull(GDI::InvokeNtGdiExtCreateRegion(nullptr, 0U, nullptr), "NtGdiExtCreateRegion[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiExtEscape(0U, 0U, 0U, 0U, 0, kSampleAnsi, 0, nullptr), 0ULL, "NtGdiExtEscape[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeNtGdiExtEscape(0U, 0U, 0U, 0U, 0, kEmptyAnsi, 0, io.ZeroBuf<void*>(7U)), 0ULL, "NtGdiExtEscape[invalid_handle_scratch]");
}

// Group 10: NtGdiExtFloodFill .. NtGdiGetRandomRgn
TEST(Func_Raii_Gdi32Full_NtGdiAndDrop1Parity, Group10_NtGdiExtFloodFill)
{
    ScopedIoBuffers io;
    const HDC kInvalidDc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMemoryDc memDc(32, 32);
    ASSERT_TRUE(memDc.Valid());
    ExpectValEq(GDI::InvokeNtGdiExtFloodFill(1U, 1U, 1U, 1U, 1), 0ULL, "NtGdiExtFloodFill[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiExtFloodFill(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags, -1), 0ULL, "NtGdiExtFloodFill[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiFONTOBJ_cGetAllGlyphHandles(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U)), 0ULL, "NtGdiFONTOBJ_cGetAllGlyphHandles[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiFONTOBJ_cGetAllGlyphHandles(nullptr, nullptr), 0ULL, "NtGdiFONTOBJ_cGetAllGlyphHandles[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiFONTOBJ_cGetGlyphs(io.ZeroBuf<void*>(0U), 1U, 1U, io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U)), 0ULL, "NtGdiFONTOBJ_cGetGlyphs[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiFONTOBJ_cGetGlyphs(io.ZeroBuf<void*>(0U), 0U, 0U, io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U)), 0ULL, "NtGdiFONTOBJ_cGetGlyphs[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeNtGdiFONTOBJ_pQueryGlyphAttrs(io.ZeroBuf<void*>(0U), 1U), "NtGdiFONTOBJ_pQueryGlyphAttrs[alt_flags_1]");
    ExpectPtrNull(GDI::InvokeNtGdiFONTOBJ_pQueryGlyphAttrs(io.ZeroBuf<void*>(0U), 0U), "NtGdiFONTOBJ_pQueryGlyphAttrs[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeNtGdiFONTOBJ_pfdg(io.ZeroBuf<void*>(0U)), "NtGdiFONTOBJ_pfdg[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeNtGdiFONTOBJ_pfdg(nullptr), "NtGdiFONTOBJ_pfdg[null_zero]");
    ExpectPtrNull(GDI::InvokeNtGdiFONTOBJ_pifi(io.ZeroBuf<void*>(0U)), "NtGdiFONTOBJ_pifi[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeNtGdiFONTOBJ_pifi(nullptr), "NtGdiFONTOBJ_pifi[null_zero]");
    ExpectPtrNull(GDI::InvokeNtGdiFONTOBJ_pvTrueTypeFontFile(io.ZeroBuf<void*>(0U), nullptr), "NtGdiFONTOBJ_pvTrueTypeFontFile[opt_null_out]");
    ExpectPtrNull(GDI::InvokeNtGdiFONTOBJ_pvTrueTypeFontFile(io.ZeroBuf<void*>(0U), io.ZeroBuf<std::uint32_t*>(1U)), "NtGdiFONTOBJ_pvTrueTypeFontFile[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeNtGdiFONTOBJ_pxoGetXform(io.ZeroBuf<void*>(0U)), "NtGdiFONTOBJ_pxoGetXform[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeNtGdiFONTOBJ_pxoGetXform(nullptr), "NtGdiFONTOBJ_pxoGetXform[null_zero]");
    ExpectVoidOk(GDI::InvokeNtGdiFONTOBJ_vGetInfo(io.ZeroBuf<void*>(0U), 256U, io.ZeroBuf<void*>(2U)), "NtGdiFONTOBJ_vGetInfo[sized_scratch_buf]");
    ExpectVoidOk(GDI::InvokeNtGdiFONTOBJ_vGetInfo(io.ZeroBuf<void*>(0U), 0U, io.ZeroBuf<void*>(2U)), "NtGdiFONTOBJ_vGetInfo[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiFillRgn(1U, 1U, 1U), 0ULL, "NtGdiFillRgn[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiFillRgn(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiFillRgn[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiFlattenPath(1U), 0ULL, "NtGdiFlattenPath[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiFlattenPath(static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiFlattenPath[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiFlush(), 0ULL, "NtGdiFlush[zero_arg_idempotent]");
    ExpectValEq(GDI::InvokeNtGdiFrameRgn(1U, 1U, 1U, 1U, 1), 0ULL, "NtGdiFrameRgn[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiFrameRgn(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1), 0ULL, "NtGdiFrameRgn[alt_flags_invalid]");
    ExpectNtIn(GDI::InvokeNtGdiFullscreenControl(0U, nullptr, 0U, nullptr, io.OutSlot<std::uint32_t*>(4U, 0ULL)), { static_cast<std::int32_t>(0xC0000001U), static_cast<std::int32_t>(0xC0000002U) }, "NtGdiFullscreenControl[size_query_zero_buf]");
    ExpectNtIn(GDI::InvokeNtGdiFullscreenControl(0U, io.ZeroBuf<void*>(1U), 0U, io.ZeroBuf<void*>(3U), io.OutSlot<std::uint32_t*>(4U, 0ULL)), { static_cast<std::int32_t>(0xC0000001U), static_cast<std::int32_t>(0xC0000002U) }, "NtGdiFullscreenControl[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetAndSetDCDword(1U, 1U, 1, 1U), 0ULL, "NtGdiGetAndSetDCDword[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiGetAndSetDCDword(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1, static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiGetAndSetDCDword[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiGetBoundsRect(1U, 1U, 1U), 0ULL, "NtGdiGetBoundsRect[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiGetBoundsRect(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiGetBoundsRect[alt_flags_invalid]");
    ExpectNtIn(GDI::InvokeNtGdiGetCOPPCompatibleOPMInformation(0U, io.SizedBuf<const void*>(1U, 256U), io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC01E050CU) }, "NtGdiGetCOPPCompatibleOPMInformation[sized_scratch_buf]");
    ExpectNtIn(GDI::InvokeNtGdiGetCOPPCompatibleOPMInformation(0U, io.ZeroBuf<const void*>(1U), io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC01E050CU) }, "NtGdiGetCOPPCompatibleOPMInformation[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiGetCertificate(io.SizedBuf<const void*>(0U, 256U), 0U, io.ZeroBuf<void*>(2U), 256U), { static_cast<std::int32_t>(0xC01E05E1U) }, "NtGdiGetCertificate[sized_scratch_buf]");
    ExpectNtIn(GDI::InvokeNtGdiGetCertificate(io.ZeroBuf<const void*>(0U), 0U, io.ZeroBuf<void*>(2U), 0U), { static_cast<std::int32_t>(0xC01E05E1U) }, "NtGdiGetCertificate[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiGetCertificateByHandle(io.SizedBuf<const void*>(0U, 256U), 0U, io.ZeroBuf<void*>(2U), 256U), { static_cast<std::int32_t>(0xC01E050CU) }, "NtGdiGetCertificateByHandle[sized_scratch_buf]");
    ExpectNtIn(GDI::InvokeNtGdiGetCertificateByHandle(io.ZeroBuf<const void*>(0U), 0U, io.ZeroBuf<void*>(2U), 0U), { static_cast<std::int32_t>(0xC01E050CU) }, "NtGdiGetCertificateByHandle[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiGetCertificateSize(io.SizedBuf<const void*>(0U, 256U), 0U, io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC01E05E1U) }, "NtGdiGetCertificateSize[sized_scratch_buf]");
    ExpectNtIn(GDI::InvokeNtGdiGetCertificateSize(io.ZeroBuf<const void*>(0U), 0U, io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC01E05E1U) }, "NtGdiGetCertificateSize[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiGetCertificateSizeByHandle(io.SizedBuf<const void*>(0U, 256U), 0U, io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC01E050CU) }, "NtGdiGetCertificateSizeByHandle[sized_scratch_buf]");
    ExpectNtIn(GDI::InvokeNtGdiGetCertificateSizeByHandle(io.ZeroBuf<const void*>(0U), 0U, io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC01E050CU) }, "NtGdiGetCertificateSizeByHandle[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetCharABCWidthsW(memDc.Dc(), 0U, 0U, nullptr, 0U, nullptr), 0ULL, "NtGdiGetCharABCWidthsW[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeNtGdiGetCharABCWidthsW(kInvalidDc, 0U, 0U, io.ZeroBuf<const std::uint16_t*>(3U), 0U, io.ZeroBuf<void*>(5U)), 0ULL, "NtGdiGetCharABCWidthsW[invalid_handle_scratch]");
    { const auto rCs = GDI::InvokeNtGdiGetCharSet(memDc.Dc()); ASSERT_TRUE(rCs.has_value()); EXPECT_NE(*rCs, 0U); }
    ExpectValEq(GDI::InvokeNtGdiGetCharSet(kInvalidDc), 0x10000ULL, "NtGdiGetCharSet[invalid_dc]");
    ExpectValEq(GDI::InvokeNtGdiGetCharWidthInfo(memDc.Dc(), nullptr), 0ULL, "NtGdiGetCharWidthInfo[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeNtGdiGetCharWidthInfo(kInvalidDc, io.ZeroBuf<std::uint64_t*>(1U)), 0ULL, "NtGdiGetCharWidthInfo[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetCharWidthW(memDc.Dc(), 0U, 0U, nullptr, 0U, nullptr), 0ULL, "NtGdiGetCharWidthW[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeNtGdiGetCharWidthW(kInvalidDc, 0U, 0U, io.ZeroBuf<const std::uint16_t*>(3U), 0U, io.ZeroBuf<void*>(5U)), 0ULL, "NtGdiGetCharWidthW[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetCharacterPlacementW(memDc.Dc(), kSampleWide, 0, 0, nullptr, 0U), 0ULL, "NtGdiGetCharacterPlacementW[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeNtGdiGetCharacterPlacementW(kInvalidDc, kEmptyWide, 0, 0, io.ZeroBuf<void*>(4U), 0U), 0ULL, "NtGdiGetCharacterPlacementW[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetDCPoint(1U, 1U, 1U), 0ULL, "NtGdiGetDCPoint[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiGetDCPoint(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiGetDCPoint[alt_flags_invalid]");
    ExpectPtrNull(GDI::InvokeNtGdiGetDCforBitmap(1U), "NtGdiGetDCforBitmap[alt_flags_1]");
    ExpectPtrNull(GDI::InvokeNtGdiGetDCforBitmap(static_cast<std::uintptr_t>(-1)), "NtGdiGetDCforBitmap[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiGetDIBitsInternal(0U, 0U, 0U, 0U, 0U, 0U, 0, 256U, 0), 0ULL, "NtGdiGetDIBitsInternal[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeNtGdiGetDIBitsInternal(1U, 1U, 1U, 1U, 1U, 1U, 1, 0U, 1), 0ULL, "NtGdiGetDIBitsInternal[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiGetEmbedFonts(), 0ULL, "NtGdiGetEmbedFonts[zero_arg_idempotent]");
    ExpectNtIn(GDI::InvokeNtGdiGetEntry(1U, io.ZeroBuf<void*>(1U)), { static_cast<std::int32_t>(0xC0000001U) }, "NtGdiGetEntry[alt_flags_1]");
    ExpectNtIn(GDI::InvokeNtGdiGetEntry(0U, io.ZeroBuf<void*>(1U)), { static_cast<std::int32_t>(0xC0000001U) }, "NtGdiGetEntry[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetEudcTimeStampEx(1U, 1U, 1U), 0ULL, "NtGdiGetEudcTimeStampEx[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiGetEudcTimeStampEx(kInvalidFlags, kInvalidFlags, static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiGetEudcTimeStampEx[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiGetFontFileData(0U, 0U, io.SizedBuf<const void*>(2U, 256U), io.ZeroBuf<void*>(3U), 256U), 0x57ULL, "NtGdiGetFontFileData[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeNtGdiGetFontFileData(0U, 0U, io.ZeroBuf<const void*>(2U), io.ZeroBuf<void*>(3U), 0U), 0x57ULL, "NtGdiGetFontFileData[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetFontFileInfo(0U, 0U, io.ZeroBuf<void*>(2U), 256U, io.ZeroBuf<void*>(4U)), 0x57ULL, "NtGdiGetFontFileInfo[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeNtGdiGetFontFileInfo(0U, 0U, io.ZeroBuf<void*>(2U), 0U, io.ZeroBuf<void*>(4U)), 0x57ULL, "NtGdiGetFontFileInfo[invalid_handle_scratch]");
    ExpectValIn(GDI::InvokeNtGdiGetGlyphIndicesWInternal(1U, 1U, 1U, MakeInvalid<HLOCAL>(kInvalidHandleBits), 1, 1), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiGetGlyphIndicesWInternal[alt_flags_1]");
    ExpectValIn(GDI::InvokeNtGdiGetGlyphIndicesWInternal(0U, 0U, 0U, MakeInvalid<HLOCAL>(kInvalidHandleBits), 0, 0), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiGetGlyphIndicesWInternal[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetKerningPairs(1U, 1U, 1U), 0ULL, "NtGdiGetKerningPairs[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiGetKerningPairs(static_cast<std::uintptr_t>(-1), kInvalidFlags, static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiGetKerningPairs[alt_flags_invalid]");
    ExpectValIn(GDI::InvokeNtGdiGetLinkedUFIs(1U, MakeInvalid<HLOCAL>(kInvalidHandleBits), 1U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiGetLinkedUFIs[alt_flags_1]");
    ExpectValIn(GDI::InvokeNtGdiGetLinkedUFIs(0U, MakeInvalid<HLOCAL>(kInvalidHandleBits), 0U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiGetLinkedUFIs[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiGetNumberOfPhysicalMonitors(1U, 1U), { static_cast<std::int32_t>(0xC01E05E1U) }, "NtGdiGetNumberOfPhysicalMonitors[alt_flags_1]");
    ExpectNtIn(GDI::InvokeNtGdiGetNumberOfPhysicalMonitors(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), { static_cast<std::int32_t>(0xC01E05E1U), static_cast<std::int32_t>(0xC0000005U) }, "NtGdiGetNumberOfPhysicalMonitors[alt_flags_invalid]");
    ExpectNtIn(GDI::InvokeNtGdiGetOPMInformation(io.ZeroBuf<void*>(0U), io.SizedBuf<const void*>(1U, 256U), io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC01E050CU) }, "NtGdiGetOPMInformation[sized_scratch_buf]");
    ExpectNtIn(GDI::InvokeNtGdiGetOPMInformation(io.ZeroBuf<void*>(0U), io.ZeroBuf<const void*>(1U), io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC01E050CU) }, "NtGdiGetOPMInformation[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiGetOPMRandomNumber(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U)), { static_cast<std::int32_t>(0xC01E050CU) }, "NtGdiGetOPMRandomNumber[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiGetOPMRandomNumber(nullptr, nullptr), { static_cast<std::int32_t>(0xC01E050CU) }, "NtGdiGetOPMRandomNumber[null_zero]");
    ExpectNtIn(GDI::InvokeNtGdiGetPhysicalMonitorDescription(1U, 1U, io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC000000DU) }, "NtGdiGetPhysicalMonitorDescription[alt_flags_1]");
    ExpectNtIn(GDI::InvokeNtGdiGetPhysicalMonitorDescription(0U, 0U, io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC000000DU) }, "NtGdiGetPhysicalMonitorDescription[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiGetPhysicalMonitorFromTarget(static_cast<LUID>(1), 1U, io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC000000DU), static_cast<std::int32_t>(0xC0000005U) }, "NtGdiGetPhysicalMonitorFromTarget[alt_flags_1]");
    ExpectNtIn(GDI::InvokeNtGdiGetPhysicalMonitorFromTarget(static_cast<LUID>(0), 0U, io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0xC000000DU), static_cast<std::int32_t>(0xC0000005U) }, "NtGdiGetPhysicalMonitorFromTarget[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiGetPhysicalMonitors(1U, 1U, 1U, 1U), { static_cast<std::int32_t>(0xC01E05E1U), static_cast<std::int32_t>(0xC0000005U) }, "NtGdiGetPhysicalMonitors[alt_flags_1]");
    ExpectNtIn(GDI::InvokeNtGdiGetPhysicalMonitors(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), { static_cast<std::int32_t>(0xC01E05E1U), static_cast<std::int32_t>(0xC0000005U) }, "NtGdiGetPhysicalMonitors[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiGetPixel(1U, 1U, 1U), 0xFFFFFFFFULL, "NtGdiGetPixel[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiGetPixel(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0xFFFFFFFFULL, "NtGdiGetPixel[alt_flags_invalid]");
    ExpectValIn(GDI::InvokeNtGdiGetRandomRgn(1U, 1U, 1), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiGetRandomRgn[alt_flags_1]");
    ExpectValIn(GDI::InvokeNtGdiGetRandomRgn(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiGetRandomRgn[alt_flags_invalid]");
}

// Group 11: NtGdiGetRasterizerCaps .. NtGdiStretchBlt
TEST(Func_Raii_Gdi32Full_NtGdiAndDrop1Parity, Group11_NtGdiGetRasterizerCaps)
{
    ScopedIoBuffers io;
    const HDC kInvalidDc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMemoryDc memDc(32, 32);
    ASSERT_TRUE(memDc.Valid());
    ExpectValEq(GDI::InvokeNtGdiGetRasterizerCaps(io.ZeroBuf<void*>(0U), 1U), 1ULL, "NtGdiGetRasterizerCaps[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiGetRasterizerCaps(io.ZeroBuf<void*>(0U), 0U), 0ULL, "NtGdiGetRasterizerCaps[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetServerMetaFileBits(1U, 1U, io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U)), 0ULL, "NtGdiGetServerMetaFileBits[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiGetServerMetaFileBits(0U, 0U, io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U)), 0ULL, "NtGdiGetServerMetaFileBits[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetSpoolMessage(io.ZeroBuf<void*>(0U), 0U, io.ZeroBuf<std::uint32_t*>(2U), 256U), 0ULL, "NtGdiGetSpoolMessage[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeNtGdiGetSpoolMessage(io.ZeroBuf<void*>(0U), 0U, io.ZeroBuf<std::uint32_t*>(2U), 0U), 0ULL, "NtGdiGetSpoolMessage[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiGetSuggestedOPMProtectedOutputArraySize(nullptr, io.OutSlot<std::uint32_t*>(1U, 0ULL)), { static_cast<std::int32_t>(0xC01E05E1U) }, "NtGdiGetSuggestedOPMProtectedOutputArraySize[size_query_zero_buf]");
    ExpectNtIn(GDI::InvokeNtGdiGetSuggestedOPMProtectedOutputArraySize(io.ZeroBuf<const void*>(0U), io.OutSlot<std::uint32_t*>(1U, 0ULL)), { static_cast<std::int32_t>(0xC01E05E1U) }, "NtGdiGetSuggestedOPMProtectedOutputArraySize[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetTextExtentExW(0U, io.SizedBuf<const std::uint16_t*>(1U, 256U), 0U, 0U, 0U, io.ZeroBuf<std::int32_t*>(5U), 0U, 0), 0ULL, "NtGdiGetTextExtentExW[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeNtGdiGetTextExtentExW(0U, io.ZeroBuf<const std::uint16_t*>(1U), 0U, 0U, 0U, io.ZeroBuf<std::int32_t*>(5U), 0U, 0), 0ULL, "NtGdiGetTextExtentExW[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiGetTransform(1U, 1U, 1U), 0ULL, "NtGdiGetTransform[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiGetTransform(static_cast<std::uintptr_t>(-1), kInvalidFlags, static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiGetTransform[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiGetUFIPathname(io.SizedBuf<const void*>(0U, 256U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), 256U, io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(7U), io.ZeroBuf<void*>(8U), io.ZeroBuf<void*>(9U)), 0ULL, "NtGdiGetUFIPathname[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeNtGdiGetUFIPathname(io.ZeroBuf<const void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U), 0U, io.ZeroBuf<void*>(5U), io.ZeroBuf<void*>(6U), io.ZeroBuf<void*>(7U), io.ZeroBuf<void*>(8U), io.ZeroBuf<void*>(9U)), 0ULL, "NtGdiGetUFIPathname[invalid_handle_scratch]");
    ExpectValIn(GDI::InvokeNtGdiGetWidthTable(1U, 1U, MakeInvalid<HLOCAL>(kInvalidHandleBits), 1U, 1U, 1U, 1U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiGetWidthTable[alt_flags_1]");
    ExpectValIn(GDI::InvokeNtGdiGetWidthTable(0U, 0U, MakeInvalid<HLOCAL>(kInvalidHandleBits), 0U, 0U, 0U, 0U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiGetWidthTable[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiHT_Get8BPPFormatPalette(io.ZeroBuf<void*>(0U), static_cast<std::uint16_t>(1), static_cast<std::uint16_t>(1), static_cast<std::uint16_t>(1)), static_cast<std::int32_t>(0xD8U), "NtGdiHT_Get8BPPFormatPalette[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiHT_Get8BPPFormatPalette(io.ZeroBuf<void*>(0U), static_cast<std::uint16_t>(0), static_cast<std::uint16_t>(0), static_cast<std::uint16_t>(0)), static_cast<std::int32_t>(0xD8U), "NtGdiHT_Get8BPPFormatPalette[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiHT_Get8BPPMaskPalette(io.ZeroBuf<void*>(0U), 1, static_cast<std::uint8_t>(1), static_cast<std::uint16_t>(1), static_cast<std::uint16_t>(1), static_cast<std::uint16_t>(1)), static_cast<std::int32_t>(0x100U), "NtGdiHT_Get8BPPMaskPalette[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiHT_Get8BPPMaskPalette(io.ZeroBuf<void*>(0U), 0, static_cast<std::uint8_t>(0), static_cast<std::uint16_t>(0), static_cast<std::uint16_t>(0), static_cast<std::uint16_t>(0)), static_cast<std::int32_t>(0xD8U), "NtGdiHT_Get8BPPMaskPalette[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeNtGdiHfontCreate(nullptr, 0U, 0U, 0U, nullptr), "NtGdiHfontCreate[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiInvertRgn(1U, 1U), 0ULL, "NtGdiInvertRgn[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiInvertRgn(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiInvertRgn[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiLineTo(1U, 1U, 1U), 0ULL, "NtGdiLineTo[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiLineTo(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags), 0ULL, "NtGdiLineTo[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiMakeFontDir(0U, io.ZeroBuf<void*>(1U), 256U, io.SizedBuf<const void*>(3U, 256U), 256U), 0ULL, "NtGdiMakeFontDir[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeNtGdiMakeFontDir(0U, io.ZeroBuf<void*>(1U), 0U, io.ZeroBuf<const void*>(3U), 0U), 0ULL, "NtGdiMakeFontDir[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiMaskBlt(1U, 1U, 1U, 1U, 1, 1U, 1, 1, 1U, 1, 1, 1, 1), 0ULL, "NtGdiMaskBlt[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiMaskBlt(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1, static_cast<std::uintptr_t>(-1), -1, -1, static_cast<std::uintptr_t>(-1), -1, -1, -1, -1), 0ULL, "NtGdiMaskBlt[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiModifyWorldTransform(1U, 1U, 1U), 0ULL, "NtGdiModifyWorldTransform[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiModifyWorldTransform(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags), 0ULL, "NtGdiModifyWorldTransform[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiMonoBitmap(io.ZeroBuf<void*>(0U)), 0ULL, "NtGdiMonoBitmap[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiMonoBitmap(nullptr), 0ULL, "NtGdiMonoBitmap[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiPATHOBJ_bEnum(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U)), 0ULL, "NtGdiPATHOBJ_bEnum[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiPATHOBJ_bEnum(nullptr, nullptr), 0ULL, "NtGdiPATHOBJ_bEnum[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiPATHOBJ_bEnumClipLines(io.ZeroBuf<void*>(0U), 256U, io.ZeroBuf<void*>(2U)), 0ULL, "NtGdiPATHOBJ_bEnumClipLines[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeNtGdiPATHOBJ_bEnumClipLines(io.ZeroBuf<void*>(0U), 0U, io.ZeroBuf<void*>(2U)), 0ULL, "NtGdiPATHOBJ_bEnumClipLines[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiPATHOBJ_vEnumStart(nullptr), { static_cast<std::int32_t>(0xC000000DU), static_cast<std::int32_t>(0xC0000002U) }, "NtGdiPATHOBJ_vEnumStart[null_zero]");
    ExpectNtIn(GDI::InvokeNtGdiPATHOBJ_vEnumStartClipLines(nullptr, nullptr, nullptr, nullptr), { static_cast<std::int32_t>(0xC000000DU), static_cast<std::int32_t>(0xC0000002U) }, "NtGdiPATHOBJ_vEnumStartClipLines[null_zero]");
    ExpectNtIn(GDI::InvokeNtGdiPATHOBJ_vEnumStartClipLines(nullptr, io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<void*>(3U)), { static_cast<std::int32_t>(0xC000000DU), static_cast<std::int32_t>(0xC0000002U) }, "NtGdiPATHOBJ_vEnumStartClipLines[null_first_out_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiPATHOBJ_vGetBounds(io.ZeroBuf<void*>(0U), io.ZeroBuf<void*>(1U)), { static_cast<std::int32_t>(0xC000000DU), static_cast<std::int32_t>(0xC0000002U) }, "NtGdiPATHOBJ_vGetBounds[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeNtGdiPATHOBJ_vGetBounds(nullptr, nullptr), { static_cast<std::int32_t>(0xC000000DU), static_cast<std::int32_t>(0xC0000002U) }, "NtGdiPATHOBJ_vGetBounds[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiPlgBlt(1U, 1U, 1U, 1U, 1, 1, 1, 1U, 1, 1, 1), 0ULL, "NtGdiPlgBlt[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiPlgBlt(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1, -1, -1, static_cast<std::uintptr_t>(-1), -1, -1, -1), 0ULL, "NtGdiPlgBlt[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiPolyPolyDraw(1U, 1U, 1U, 1U, 1), 0ULL, "NtGdiPolyPolyDraw[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiPolyPolyDraw(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags, -1), 0ULL, "NtGdiPolyPolyDraw[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiPolyTextOutW(1U, 1U, 1U, 1U), 0ULL, "NtGdiPolyTextOutW[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiPolyTextOutW(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags), 0ULL, "NtGdiPolyTextOutW[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiRemoveFontResourceW(0U, 0U, 0U, 0U, 0, 0U), 0ULL, "NtGdiRemoveFontResourceW[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiRemoveFontResourceW(1U, 1U, 1U, 1U, 1, 1U), 0ULL, "NtGdiRemoveFontResourceW[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiResetDC(0U, nullptr, 0U, 0U, 0U), 0ULL, "NtGdiResetDC[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiResetDC(1U, nullptr, 1U, 1U, 1U), 0ULL, "NtGdiResetDC[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiResizePalette(1U, 1U), 0ULL, "NtGdiResizePalette[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiResizePalette(static_cast<std::uintptr_t>(-1), kInvalidFlags), 0ULL, "NtGdiResizePalette[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiRestoreDC(memDc.Dc(), 0), 0ULL, "NtGdiRestoreDC[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeNtGdiRestoreDC(kInvalidDc, 0), 0ULL, "NtGdiRestoreDC[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiRoundRect(1U, 1U, 1U, 1U, 1, 1, 1), 0ULL, "NtGdiRoundRect[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiRoundRect(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1, -1, -1), 0ULL, "NtGdiRoundRect[alt_flags_invalid]");
    { void* const kInvalidStrobj = nullptr; const auto r = GDI::InvokeNtGdiSTROBJ_bEnum(kInvalidStrobj, nullptr, nullptr); ASSERT_TRUE(r.has_value()); EXPECT_TRUE(*r == 0U || *r == 0xFFFFFFFFU); }
    { void* const kInvalidStrobj = nullptr; const auto r = GDI::InvokeNtGdiSTROBJ_bEnumPositionsOnly(kInvalidStrobj, nullptr, nullptr); ASSERT_TRUE(r.has_value()); EXPECT_TRUE(*r == 0U || *r == 0xFFFFFFFFU); }
    ExpectValEq(GDI::InvokeNtGdiSTROBJ_bGetAdvanceWidths(io.ZeroBuf<void*>(0U), 1U, 1U, io.ZeroBuf<void*>(3U)), 0ULL, "NtGdiSTROBJ_bGetAdvanceWidths[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiSTROBJ_bGetAdvanceWidths(io.ZeroBuf<void*>(0U), 0U, 0U, io.ZeroBuf<void*>(3U)), 0ULL, "NtGdiSTROBJ_bGetAdvanceWidths[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiSTROBJ_dwGetCodePage(io.ZeroBuf<void*>(0U)), 0ULL, "NtGdiSTROBJ_dwGetCodePage[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiSTROBJ_dwGetCodePage(nullptr), 0ULL, "NtGdiSTROBJ_dwGetCodePage[null_zero]");
    ExpectNtIn(GDI::InvokeNtGdiSTROBJ_vEnumStart(nullptr), { static_cast<std::int32_t>(0xC000000DU), static_cast<std::int32_t>(0xC0000002U) }, "NtGdiSTROBJ_vEnumStart[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiSetBitmapAttributes(1U, 1U), 0ULL, "NtGdiSetBitmapAttributes[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiSetBitmapAttributes(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiSetBitmapAttributes[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiSetColorAdjustment(1U, 1U), 0ULL, "NtGdiSetColorAdjustment[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiSetColorAdjustment(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiSetColorAdjustment[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiSetDIBitsToDeviceInternal(1U, 1U, 1U, 1U, 1, 1, 1, 1, 1, 1U, 1U, 1U, 1U, 1, 1, 1U), 0ULL, "NtGdiSetDIBitsToDeviceInternal[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiSetDIBitsToDeviceInternal(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags, -1, -1, -1, -1, -1, static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1, -1, static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiSetDIBitsToDeviceInternal[alt_flags_invalid]");
    ExpectValIn(GDI::InvokeNtGdiSetLayout(1U, 1U, 1U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiSetLayout[alt_flags_1]");
    ExpectValIn(GDI::InvokeNtGdiSetLayout(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiSetLayout[alt_flags_invalid]");
    ExpectNtIn(GDI::InvokeNtGdiSetOPMSigningKeyAndSequenceNumbers(io.ZeroBuf<void*>(0U), 256U), { static_cast<std::int32_t>(0xC01E05E4U) }, "NtGdiSetOPMSigningKeyAndSequenceNumbers[sized_scratch_buf]");
    ExpectNtIn(GDI::InvokeNtGdiSetOPMSigningKeyAndSequenceNumbers(io.ZeroBuf<void*>(0U), 0U), { static_cast<std::int32_t>(0xC01E05E4U) }, "NtGdiSetOPMSigningKeyAndSequenceNumbers[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiSetPUMPDOBJ(nullptr, 0U, nullptr, nullptr), 0ULL, "NtGdiSetPUMPDOBJ[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiSetPixel(1U, 1U, 1U, 1U), 0xFFFFFFFFULL, "NtGdiSetPixel[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiSetPixel(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), kInvalidFlags), 0xFFFFFFFFULL, "NtGdiSetPixel[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiStartDoc(nullptr, nullptr, nullptr, 0), 0ULL, "NtGdiStartDoc[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiStartDoc(nullptr, nullptr, nullptr, 1), 0ULL, "NtGdiStartDoc[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiStartPage(nullptr), 0ULL, "NtGdiStartPage[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiStretchBlt(1U, 1U, 1U, 1U, 1, 1U, 1, 1, 1, 1, 1, 1), 0ULL, "NtGdiStretchBlt[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiStretchBlt(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1, static_cast<std::uintptr_t>(-1), -1, -1, -1, -1, -1, -1), 0ULL, "NtGdiStretchBlt[alt_flags_invalid]");
}

// Group 12: NtGdiStretchDIBitsInternal .. ScriptBreak
TEST(Func_Raii_Gdi32Full_NtGdiAndDrop1Parity, Group12_NtGdiStretchDIBitsInternal)
{
    ScopedIoBuffers io;
    const HDC kInvalidDc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMemoryDc memDc(32, 32);
    ASSERT_TRUE(memDc.Valid());
    ExpectValEq(GDI::InvokeNtGdiStretchDIBitsInternal(memDc.Dc(), 0, 0, 0, 0, 0, 0, 0, 0, nullptr, nullptr, 0U, 0U, 0U, 0U, nullptr), 1ULL, "NtGdiStretchDIBitsInternal[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeNtGdiStretchDIBitsInternal(kInvalidDc, 0, 0, 0, 0, 0, 0, 0, 0, io.ZeroBuf<const void*>(9U), io.ZeroBuf<void*>(10U), 0U, 0U, 0U, 0U, io.ZeroBuf<void*>(15U)), 0ULL, "NtGdiStretchDIBitsInternal[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiStrokeAndFillPath(1U), 0ULL, "NtGdiStrokeAndFillPath[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiStrokeAndFillPath(static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiStrokeAndFillPath[alt_flags_invalid]");
    { POINT srcPt{ 8, 12 }; POINT dstPt{}; ExpectBoolTrue(GDI::InvokeNtGdiTransformPoints(memDc.Dc(), &srcPt, &dstPt, std::bit_cast<void*>(static_cast<std::uintptr_t>(1U)), 0U), "NtGdiTransformPoints[live_dptolp]"); }
    { POINT srcPt{ 8, 12 }; POINT dstPt{}; const auto rTp = GDI::InvokeNtGdiTransformPoints(kInvalidDc, &srcPt, &dstPt, std::bit_cast<void*>(static_cast<std::uintptr_t>(1U)), 0U); ASSERT_TRUE(rTp.has_value()); EXPECT_TRUE(*rTp == 0U || *rTp == 1U); }
    ExpectValEq(GDI::InvokeNtGdiTransparentBlt(1U, 1U, 1U, 1U, 1, 1U, 1, 1, 1, 1, 1), 0ULL, "NtGdiTransparentBlt[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiTransparentBlt(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), -1, static_cast<std::uintptr_t>(-1), -1, -1, -1, -1, -1), 0ULL, "NtGdiTransparentBlt[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiUMPDEngFreeUserMem(0U), 1ULL, "NtGdiUMPDEngFreeUserMem[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiUMPDEngFreeUserMem(1U), 0ULL, "NtGdiUMPDEngFreeUserMem[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeNtGdiUnloadPrinterDriver(nullptr, 0U), 0ULL, "NtGdiUnloadPrinterDriver[null_zero]");
    ExpectValEq(GDI::InvokeNtGdiUnloadPrinterDriver(nullptr, 1U), 0ULL, "NtGdiUnloadPrinterDriver[null_ptr_flag1]");
    { void* const kInvalidFont = nullptr; const auto r = GDI::InvokeNtGdiUnmapMemFont(kInvalidFont); ASSERT_TRUE(r.has_value()); EXPECT_TRUE(*r == 0 || *r == 1); }
    ExpectValEq(GDI::InvokeNtGdiUpdateColors(1U), 0ULL, "NtGdiUpdateColors[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiUpdateColors(static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiUpdateColors[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiWidenPath(1U), 0ULL, "NtGdiWidenPath[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiWidenPath(static_cast<std::uintptr_t>(-1)), 0ULL, "NtGdiWidenPath[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeNtGdiXFORMOBJ_bApplyXform(io.ZeroBuf<void*>(0U), 1U, 1U, io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U)), 0ULL, "NtGdiXFORMOBJ_bApplyXform[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiXFORMOBJ_bApplyXform(io.ZeroBuf<void*>(0U), 0U, 0U, io.ZeroBuf<void*>(3U), io.ZeroBuf<void*>(4U)), 0ULL, "NtGdiXFORMOBJ_bApplyXform[invalid_handle_scratch]");
    { void* const kInvalidXform = nullptr; const auto r = GDI::InvokeNtGdiXFORMOBJ_iGetXform(kInvalidXform, nullptr); ASSERT_TRUE(r.has_value()); EXPECT_TRUE(*r == 0U || *r == 0xFFFFFFFFU); }
    ExpectValEq(GDI::InvokeNtGdiXLATEOBJ_cGetPalette(io.ZeroBuf<void*>(0U), 1U, 1U, io.ZeroBuf<std::uint32_t*>(3U)), 0ULL, "NtGdiXLATEOBJ_cGetPalette[alt_flags_1]");
    ExpectValEq(GDI::InvokeNtGdiXLATEOBJ_cGetPalette(io.ZeroBuf<void*>(0U), 0U, 0U, io.ZeroBuf<std::uint32_t*>(3U)), 0ULL, "NtGdiXLATEOBJ_cGetPalette[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiXLATEOBJ_hGetColorTransform(io.ZeroBuf<void*>(0U)), 0ULL, "NtGdiXLATEOBJ_hGetColorTransform[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeNtGdiXLATEOBJ_hGetColorTransform(nullptr), 0ULL, "NtGdiXLATEOBJ_hGetColorTransform[null_zero]");
    ExpectValIn(GDI::InvokeNtGdiXLATEOBJ_iXlate(io.ZeroBuf<void*>(0U), 1U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiXLATEOBJ_iXlate[alt_flags_1]");
    ExpectValIn(GDI::InvokeNtGdiXLATEOBJ_iXlate(io.ZeroBuf<void*>(0U), 0U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "NtGdiXLATEOBJ_iXlate[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeOffsetClipRgn(kInvalidDc, 0, 0), 0ULL, "OffsetClipRgn[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeOffsetClipRgn(nullptr, 0, 0), 0ULL, "OffsetClipRgn[null_zero]");
    ExpectValEq(GDI::InvokeOffsetViewportOrgEx(kInvalidDc, 0, 0, io.SizedBuf<POINT*>(3U, 64U)), 0ULL, "OffsetViewportOrgEx[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeOffsetViewportOrgEx(kInvalidDc, 0, 0, io.SizedBuf<POINT*>(3U, 32U)), 0ULL, "OffsetViewportOrgEx[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeOffsetWindowOrgEx(kInvalidDc, 0, 0, io.SizedBuf<POINT*>(3U, 64U)), 0ULL, "OffsetWindowOrgEx[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeOffsetWindowOrgEx(kInvalidDc, 0, 0, io.SizedBuf<POINT*>(3U, 32U)), 0ULL, "OffsetWindowOrgEx[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokePaintRgn(kInvalidDc, MakeInvalid<HRGN>(kInvalidHandleBits)), 0ULL, "PaintRgn[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokePaintRgn(nullptr, nullptr), 0ULL, "PaintRgn[null_zero]");
    ExpectPtrNull(GDI::InvokePathToRegion(kInvalidDc), "PathToRegion[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokePathToRegion(nullptr), "PathToRegion[null_zero]");
    ExpectValEq(GDI::InvokePie(kInvalidDc, 0, 0, 0, 0, 0, 0, 0, 0), 0ULL, "Pie[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokePie(nullptr, 0, 0, 0, 0, 0, 0, 0, 0), 0ULL, "Pie[null_zero]");
    ExpectValEq(GDI::InvokePlayEnhMetaFile(kInvalidDc, MakeInvalid<HENHMETAFILE>(kInvalidHandleBits), io.SizedBuf<const RECT*>(2U, 64U)), 0ULL, "PlayEnhMetaFile[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokePlayEnhMetaFile(kInvalidDc, MakeInvalid<HENHMETAFILE>(kInvalidHandleBits), io.SizedBuf<const RECT*>(2U, 32U)), 0ULL, "PlayEnhMetaFile[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokePlayMetaFile(nullptr, nullptr), 0ULL, "PlayMetaFile[null_zero]");
    ExpectValEq(GDI::InvokePlayMetaFile(kInvalidDc, MakeInvalid<HMETAFILE>(kInvalidHandleBits)), 0ULL, "PlayMetaFile[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokePlgBlt(kInvalidDc, io.SizedBuf<const POINT*>(1U, 64U), kInvalidDc, static_cast<std::int32_t>('A'), static_cast<std::int32_t>('A'), 0, 0, MakeInvalid<HBITMAP>(kInvalidHwndBits), 0, 0), 0ULL, "PlgBlt[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokePlgBlt(kInvalidDc, nullptr, kInvalidDc, 0, 0, 0, 0, MakeInvalid<HBITMAP>(kInvalidHwndBits), 0, 0), 0ULL, "PlgBlt[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokePolyBezier(kInvalidDc, io.SizedBuf<const POINT*>(1U, 64U), static_cast<std::uint32_t>('A')), 0ULL, "PolyBezier[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokePolyBezier(kInvalidDc, io.SizedBuf<const POINT*>(1U, 32U), static_cast<std::uint32_t>('A')), 0ULL, "PolyBezier[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokePolyBezierTo(kInvalidDc, io.SizedBuf<const POINT*>(1U, 64U), static_cast<std::uint32_t>('A')), 0ULL, "PolyBezierTo[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokePolyBezierTo(kInvalidDc, io.SizedBuf<const POINT*>(1U, 32U), static_cast<std::uint32_t>('A')), 0ULL, "PolyBezierTo[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokePolyPolygon(kInvalidDc, io.SizedBuf<const POINT*>(1U, 64U), io.SizedBuf<const std::int32_t*>(2U, 64U), static_cast<std::int32_t>('A')), 0ULL, "PolyPolygon[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokePolyPolygon(kInvalidDc, io.SizedBuf<const POINT*>(1U, 32U), io.SizedBuf<const std::int32_t*>(2U, 32U), static_cast<std::int32_t>('A')), 0ULL, "PolyPolygon[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokePolyPolyline(kInvalidDc, io.SizedBuf<const POINT*>(1U, 64U), io.SizedBuf<const std::uint32_t*>(2U, 64U), static_cast<std::uint32_t>('A')), 0ULL, "PolyPolyline[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokePolyPolyline(kInvalidDc, io.SizedBuf<const POINT*>(1U, 32U), io.SizedBuf<const std::uint32_t*>(2U, 32U), static_cast<std::uint32_t>('A')), 0ULL, "PolyPolyline[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokePolygon(kInvalidDc, io.SizedBuf<const POINT*>(1U, 64U), static_cast<std::int32_t>('A')), 0ULL, "Polygon[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokePolygon(kInvalidDc, io.SizedBuf<const POINT*>(1U, 32U), static_cast<std::int32_t>('A')), 0ULL, "Polygon[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokePolyline(kInvalidDc, io.SizedBuf<const POINT*>(1U, 64U), static_cast<std::int32_t>('A')), 0ULL, "Polyline[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokePolyline(kInvalidDc, io.SizedBuf<const POINT*>(1U, 32U), static_cast<std::int32_t>('A')), 0ULL, "Polyline[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokePtVisible(kInvalidDc, 0, 0), -1, "PtVisible[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokePtVisible(nullptr, 0, 0), -1, "PtVisible[null_zero]");
    ExpectValEq(GDI::InvokeRealizePalette(kInvalidDc), 0xFFFFFFFFULL, "RealizePalette[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeRealizePalette(nullptr), 0xFFFFFFFFULL, "RealizePalette[null_zero]");
    ExpectValEq(GDI::InvokeRectVisible(nullptr, nullptr), 0ULL, "RectVisible[null_zero]");
    ExpectValEq(GDI::InvokeRectVisible(kInvalidDc, io.ZeroBuf<const RECT*>(1U)), -1, "RectVisible[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeRemoveFontResourceExA(nullptr, 0U, nullptr), 0ULL, "RemoveFontResourceExA[null_zero]");
    ExpectValEq(GDI::InvokeRemoveFontResourceExA(nullptr, 1U, nullptr), 0ULL, "RemoveFontResourceExA[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeRemoveFontResourceExW(nullptr, 0U, nullptr), 0ULL, "RemoveFontResourceExW[null_zero]");
    ExpectValEq(GDI::InvokeRemoveFontResourceExW(nullptr, 1U, nullptr), 0ULL, "RemoveFontResourceExW[null_ptr_flag1]");
    ExpectValEq(GDI::InvokeRemoveFontResourceWImpl(nullptr), 0ULL, "RemoveFontResourceWImpl[null_zero]");
    ExpectPtrNull(GDI::InvokeResetDCWImpl(nullptr, nullptr), "ResetDCWImpl[null_zero]");
    ExpectValEq(GDI::InvokeResizePalette(BitsAs<HPALETTE>(1ULL), 1U), 0ULL, "ResizePalette[alt_flags_1]");
    ExpectValEq(GDI::InvokeResizePalette(nullptr, 0U), 0ULL, "ResizePalette[null_zero]");
    ExpectValEq(GDI::InvokeRestoreDCImpl(static_cast<void*>(kInvalidDc), 1), 0ULL, "RestoreDCImpl[alt_flags_1]");
    ExpectValEq(GDI::InvokeRestoreDCImpl(static_cast<void*>(kInvalidDc), 0), 0ULL, "RestoreDCImpl[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeRoundRect(kInvalidDc, 0, 0, 0, 0, 0, 0), 0ULL, "RoundRect[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeRoundRect(nullptr, 0, 0, 0, 0, 0, 0), 0ULL, "RoundRect[null_zero]");
    ExpectValEq(GDI::InvokeSaveDCImpl(static_cast<void*>(kInvalidDc)), 0ULL, "SaveDCImpl[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeSaveDCImpl(nullptr), 0ULL, "SaveDCImpl[null_zero]");
    ExpectValEq(GDI::InvokeScaleViewportExtEx(kInvalidDc, 0, 0, 0, 0, io.SizedBuf<SIZE*>(5U, 64U)), 0ULL, "ScaleViewportExtEx[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeScaleViewportExtEx(kInvalidDc, 0, 0, 0, 0, io.SizedBuf<SIZE*>(5U, 32U)), 0ULL, "ScaleViewportExtEx[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeScaleWindowExtEx(kInvalidDc, 0, 0, 0, 0, io.SizedBuf<SIZE*>(5U, 64U)), 0ULL, "ScaleWindowExtEx[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeScaleWindowExtEx(kInvalidDc, 0, 0, 0, 0, io.SizedBuf<SIZE*>(5U, 32U)), 0ULL, "ScaleWindowExtEx[calib_inv_h_sized32]");
    ExpectValEq(GDI::InvokeScriptApplyDigitSubstitution(io.SizedBuf<const void*>(0U, 256U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U)), 0ULL, "ScriptApplyDigitSubstitution[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeScriptApplyDigitSubstitution(io.ZeroBuf<const void*>(0U), io.ZeroBuf<void*>(1U), io.ZeroBuf<void*>(2U)), 0ULL, "ScriptApplyDigitSubstitution[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptApplyLogicalWidth(io.SizedBuf<const std::int32_t*>(0U, 256U), 256, 0, io.SizedBuf<const std::uint16_t*>(3U, 256U), io.SizedBuf<const void*>(4U, 256U), io.SizedBuf<const std::int32_t*>(5U, 256U), io.SizedBuf<const void*>(6U, 256U), io.ZeroBuf<ABC*>(7U), io.ZeroBuf<std::int32_t*>(8U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptApplyLogicalWidth[sized_scratch_buf]");
    ExpectNtIn(GDI::InvokeScriptApplyLogicalWidth(io.ZeroBuf<const std::int32_t*>(0U), 0, 0, io.ZeroBuf<const std::uint16_t*>(3U), io.ZeroBuf<const void*>(4U), io.ZeroBuf<const std::int32_t*>(5U), io.ZeroBuf<const void*>(6U), io.ZeroBuf<ABC*>(7U), io.ZeroBuf<std::int32_t*>(8U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptApplyLogicalWidth[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptBreak(kSampleWide, 0, nullptr, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptBreak[size_query_zero_buf]");
    ExpectNtIn(GDI::InvokeScriptBreak(kEmptyWide, 0, io.ZeroBuf<const void*>(2U), io.ZeroBuf<void*>(3U)), { static_cast<std::int32_t>(0x80004005U) }, "ScriptBreak[invalid_handle_scratch]");
}

// Group 13: ScriptCPtoX .. SetPaletteEntries
TEST(Func_Raii_Gdi32Full_NtGdiAndDrop1Parity, Group13_ScriptCPtoX)
{
    ScopedIoBuffers io;
    const HDC kInvalidDc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMemoryDc memDc(32, 32);
    ASSERT_TRUE(memDc.Valid());
    ExpectNtIn(GDI::InvokeScriptCPtoX(0, 0, 256, 0, io.SizedBuf<const std::uint16_t*>(4U, 256U), io.SizedBuf<const void*>(5U, 256U), io.SizedBuf<const std::int32_t*>(6U, 256U), io.SizedBuf<const void*>(7U, 256U), io.ZeroBuf<std::int32_t*>(8U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptCPtoX[sized_scratch_buf]");
    ExpectNtIn(GDI::InvokeScriptCPtoX(0, 0, 0, 0, io.ZeroBuf<const std::uint16_t*>(4U), io.ZeroBuf<const void*>(5U), io.ZeroBuf<const std::int32_t*>(6U), io.ZeroBuf<const void*>(7U), io.ZeroBuf<std::int32_t*>(8U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptCPtoX[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptCacheGetHeight(kInvalidDc, io.ZeroBuf<void**>(1U), io.ZeroBuf<std::int32_t*>(2U)), { static_cast<std::int32_t>(0x80004005U) }, "ScriptCacheGetHeight[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptCacheGetHeight(nullptr, nullptr, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptCacheGetHeight[null_zero]");
    ExpectNtIn(GDI::InvokeScriptGetFontFeatureTags(nullptr, nullptr, nullptr, 0U, 0U, 0, nullptr, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptGetFontFeatureTags[null_zero]");
    ExpectNtIn(GDI::InvokeScriptGetFontFeatureTags(kInvalidDc, io.ZeroBuf<void**>(1U), io.ZeroBuf<void*>(2U), 0U, 0U, 0, io.ZeroBuf<std::uint32_t*>(6U), io.ZeroBuf<std::int32_t*>(7U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptGetFontFeatureTags[calib_invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptGetFontLanguageTags(nullptr, nullptr, nullptr, 0U, 0, nullptr, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptGetFontLanguageTags[null_zero]");
    ExpectNtIn(GDI::InvokeScriptGetFontLanguageTags(kInvalidDc, io.ZeroBuf<void**>(1U), io.ZeroBuf<void*>(2U), 0U, 0, io.ZeroBuf<std::uint32_t*>(5U), io.ZeroBuf<std::int32_t*>(6U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptGetFontLanguageTags[calib_invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptGetFontProperties(kInvalidDc, io.ZeroBuf<void**>(1U), io.ZeroBuf<void*>(2U)), { static_cast<std::int32_t>(0x80004005U) }, "ScriptGetFontProperties[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptGetFontProperties(nullptr, nullptr, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptGetFontProperties[null_zero]");
    ExpectNtIn(GDI::InvokeScriptGetFontScriptTags(nullptr, nullptr, nullptr, 0, nullptr, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptGetFontScriptTags[null_zero]");
    ExpectNtIn(GDI::InvokeScriptGetFontScriptTags(kInvalidDc, io.ZeroBuf<void**>(1U), io.ZeroBuf<void*>(2U), 0, io.ZeroBuf<std::uint32_t*>(4U), io.ZeroBuf<std::int32_t*>(5U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptGetFontScriptTags[calib_invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptGetGlyphABCWidth(kInvalidDc, io.ZeroBuf<void**>(1U), static_cast<std::uint16_t>(0), io.ZeroBuf<ABC*>(3U)), { static_cast<std::int32_t>(0x80004005U) }, "ScriptGetGlyphABCWidth[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptGetGlyphABCWidth(nullptr, nullptr, static_cast<std::uint16_t>(0), nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptGetGlyphABCWidth[null_zero]");
    ExpectValEq(GDI::InvokeScriptGetLogicalWidths(io.SizedBuf<const void*>(0U, 256U), 256, 0, io.SizedBuf<const std::int32_t*>(3U, 256U), io.SizedBuf<const std::uint16_t*>(4U, 256U), io.SizedBuf<const void*>(5U, 256U), io.ZeroBuf<std::int32_t*>(6U)), 0ULL, "ScriptGetLogicalWidths[sized_scratch_buf]");
    ExpectValEq(GDI::InvokeScriptGetLogicalWidths(io.ZeroBuf<const void*>(0U), 0, 0, io.ZeroBuf<const std::int32_t*>(3U), io.ZeroBuf<const std::uint16_t*>(4U), io.ZeroBuf<const void*>(5U), io.ZeroBuf<std::int32_t*>(6U)), 0ULL, "ScriptGetLogicalWidths[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeScriptGetProperties(io.ZeroBuf<const void***>(0U), nullptr), 0ULL, "ScriptGetProperties[opt_null_out]");
    ExpectValEq(GDI::InvokeScriptGetProperties(io.ZeroBuf<const void***>(0U), io.ZeroBuf<std::int32_t*>(1U)), 0ULL, "ScriptGetProperties[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeScriptIsComplex(kSampleWide, 0, 0U), 1ULL, "ScriptIsComplex[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeScriptIsComplex(kEmptyWide, 0, 0U), 1ULL, "ScriptIsComplex[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptItemize(kSampleWide, 0, 0, nullptr, nullptr, nullptr, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptItemize[size_query_zero_buf]");
    ExpectNtIn(GDI::InvokeScriptItemize(kEmptyWide, 0, 0, io.ZeroBuf<const void*>(3U), io.ZeroBuf<const void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<std::int32_t*>(6U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptItemize[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptItemizeOpenType(kSampleWide, 0, 0, nullptr, nullptr, nullptr, nullptr, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptItemizeOpenType[size_query_zero_buf]");
    ExpectNtIn(GDI::InvokeScriptItemizeOpenType(kEmptyWide, 0, 0, io.ZeroBuf<const void*>(3U), io.ZeroBuf<const void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<std::uint32_t*>(6U), io.ZeroBuf<std::int32_t*>(7U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptItemizeOpenType[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptJustify(io.SizedBuf<const void*>(0U, 256U), io.SizedBuf<const std::int32_t*>(1U, 256U), 0, 0, 0, io.ZeroBuf<std::int32_t*>(5U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptJustify[sized_scratch_buf]");
    ExpectNtIn(GDI::InvokeScriptJustify(io.ZeroBuf<const void*>(0U), io.ZeroBuf<const std::int32_t*>(1U), 0, 0, 0, io.ZeroBuf<std::int32_t*>(5U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptJustify[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptLayout(0, io.SizedBuf<const std::uint8_t*>(1U, 256U), io.ZeroBuf<std::int32_t*>(2U), io.ZeroBuf<std::int32_t*>(3U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptLayout[sized_scratch_buf]");
    ExpectNtIn(GDI::InvokeScriptLayout(0, io.ZeroBuf<const std::uint8_t*>(1U), io.ZeroBuf<std::int32_t*>(2U), io.ZeroBuf<std::int32_t*>(3U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptLayout[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptPlace(nullptr, nullptr, nullptr, 0, nullptr, nullptr, nullptr, nullptr, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptPlace[null_zero]");
    ExpectValEq(GDI::InvokeScriptPlace(kInvalidDc, io.ZeroBuf<void**>(1U), PtrAs<const std::uint16_t*>(kEmptyWide), 0, io.ZeroBuf<const void*>(4U), io.ZeroBuf<void*>(5U), io.ZeroBuf<std::int32_t*>(6U), io.ZeroBuf<std::uint64_t*>(7U), io.ZeroBuf<ABC*>(8U)), 0ULL, "ScriptPlace[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeScriptRecordDigitSubstitution(1U, io.ZeroBuf<void*>(1U)), 0ULL, "ScriptRecordDigitSubstitution[alt_flags_1]");
    ExpectValEq(GDI::InvokeScriptRecordDigitSubstitution(0U, io.ZeroBuf<void*>(1U)), 0ULL, "ScriptRecordDigitSubstitution[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptStringCPtoX(io.ZeroBuf<void*>(0U), 1, 1, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptStringCPtoX[opt_null_out]");
    ExpectNtIn(GDI::InvokeScriptStringCPtoX(nullptr, 0, 0, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptStringCPtoX[calib_null_zero]");
    ExpectNtIn(GDI::InvokeScriptStringFree(nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptStringFree[null_zero]");
    ExpectNtIn(GDI::InvokeScriptStringGetLogicalWidths(io.ZeroBuf<void*>(0U), nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptStringGetLogicalWidths[opt_null_out]");
    ExpectValEq(GDI::InvokeScriptStringGetLogicalWidths(io.ZeroBuf<void*>(0U), io.ZeroBuf<std::int32_t*>(1U)), 0ULL, "ScriptStringGetLogicalWidths[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptStringGetOrder(io.ZeroBuf<void*>(0U), nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptStringGetOrder[opt_null_out]");
    ExpectNtIn(GDI::InvokeScriptStringGetOrder(io.ZeroBuf<void*>(0U), io.ZeroBuf<std::uint32_t*>(1U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptStringGetOrder[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptStringOut(io.ZeroBuf<void*>(0U), 0, 0, 0U, io.SizedBuf<const RECT*>(4U, 256U), 0, 256, 0), { static_cast<std::int32_t>(0x80070057U) }, "ScriptStringOut[sized_scratch_buf]");
    ExpectNtIn(GDI::InvokeScriptStringOut(io.ZeroBuf<void*>(0U), 0, 0, 0U, io.ZeroBuf<const RECT*>(4U), 0, 0, 0), { static_cast<std::int32_t>(0x80070057U) }, "ScriptStringOut[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeScriptStringValidate(io.ZeroBuf<void*>(0U)), 0ULL, "ScriptStringValidate[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptStringValidate(nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptStringValidate[calib_null_zero]");
    ExpectNtIn(GDI::InvokeScriptStringXtoCP(nullptr, 0, nullptr, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptStringXtoCP[calib_null_zero]");
    ExpectPtrNull(GDI::InvokeScriptString_pLogAttr(io.ZeroBuf<void*>(0U)), "ScriptString_pLogAttr[invalid_handle_scratch]");
    ExpectPtrNull(GDI::InvokeScriptString_pLogAttr(nullptr), "ScriptString_pLogAttr[calib_null_zero]");
    ExpectNtIn(GDI::InvokeScriptTextOut(memDc.Dc(), nullptr, 0, 0, 0U, nullptr, nullptr, kSampleWide, 0, nullptr, 0, nullptr, nullptr, nullptr), { static_cast<std::int32_t>(0x80070057U) }, "ScriptTextOut[size_query_zero_buf]");
    ExpectNtIn(GDI::InvokeScriptTextOut(kInvalidDc, io.ZeroBuf<void**>(1U), 0, 0, 0U, io.ZeroBuf<const RECT*>(5U), io.ZeroBuf<const void*>(6U), kEmptyWide, 0, io.ZeroBuf<const std::uint16_t*>(9U), 0, io.ZeroBuf<const std::int32_t*>(11U), io.ZeroBuf<const std::int32_t*>(12U), io.ZeroBuf<const std::uint64_t*>(13U)), { static_cast<std::int32_t>(0x80004005U) }, "ScriptTextOut[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeScriptXtoCP(0, 256, 0, io.SizedBuf<const std::uint16_t*>(3U, 256U), io.SizedBuf<const void*>(4U, 256U), io.SizedBuf<const std::int32_t*>(5U, 256U), io.SizedBuf<const void*>(6U, 256U), io.ZeroBuf<std::int32_t*>(7U), io.ZeroBuf<std::int32_t*>(8U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptXtoCP[sized_scratch_buf]");
    ExpectNtIn(GDI::InvokeScriptXtoCP(0, 0, 0, io.ZeroBuf<const std::uint16_t*>(3U), io.ZeroBuf<const void*>(4U), io.ZeroBuf<const std::int32_t*>(5U), io.ZeroBuf<const void*>(6U), io.ZeroBuf<std::int32_t*>(7U), io.ZeroBuf<std::int32_t*>(8U)), { static_cast<std::int32_t>(0x80070057U) }, "ScriptXtoCP[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeSelectClipPath(kInvalidDc, 0), 0ULL, "SelectClipPath[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeSelectClipPath(nullptr, 0), 0ULL, "SelectClipPath[null_zero]");
    ExpectValEq(GDI::InvokeSetAbortProc(nullptr, nullptr), -1, "SetAbortProc[null_zero]");
    ExpectValEq(GDI::InvokeSetAbortProc(nullptr, io.ZeroBuf<void*>(1U)), -1, "SetAbortProc[null_first_out_scratch]");
    ExpectValEq(GDI::InvokeSetArcDirection(kInvalidDc, 0), 0ULL, "SetArcDirection[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeSetArcDirection(nullptr, 0), 0ULL, "SetArcDirection[null_zero]");
    ExpectValEq(GDI::InvokeSetBitmapAttributes(1U, 1), 0ULL, "SetBitmapAttributes[alt_flags_1]");
    ExpectValEq(GDI::InvokeSetBitmapAttributes(static_cast<std::uintptr_t>(-1), -1), 0ULL, "SetBitmapAttributes[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeSetBitmapBits(nullptr, 0U, nullptr), 0ULL, "SetBitmapBits[null_zero]");
    ExpectValEq(GDI::InvokeSetBitmapBits(MakeInvalid<HBITMAP>(kInvalidHwndBits), 0U, nullptr), 0ULL, "SetBitmapBits[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeSetBitmapDimensionEx(nullptr, 0, 0, nullptr), 0ULL, "SetBitmapDimensionEx[null_zero]");
    ExpectValEq(GDI::InvokeSetBitmapDimensionEx(MakeInvalid<HBITMAP>(kInvalidHwndBits), 0, 0, nullptr), 0ULL, "SetBitmapDimensionEx[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeSetBkModeImpl(kInvalidDc, 0), 0ULL, "SetBkModeImpl[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeSetBkModeImpl(nullptr, 0), 0ULL, "SetBkModeImpl[null_zero]");
    ExpectValEq(GDI::InvokeSetBoundsRect(nullptr, nullptr, 0U), 0ULL, "SetBoundsRect[null_zero]");
    ExpectValEq(GDI::InvokeSetBoundsRect(kInvalidDc, nullptr, 0U), 0ULL, "SetBoundsRect[calib_invalid_handle_zero]");
    ExpectValEq(GDI::InvokeSetBrushAttributes(1U, 1), 0ULL, "SetBrushAttributes[alt_flags_1]");
    ExpectValEq(GDI::InvokeSetBrushAttributes(static_cast<std::uintptr_t>(-1), -1), 0ULL, "SetBrushAttributes[alt_flags_invalid]");
    ExpectValEq(GDI::InvokeSetBrushOrgEx(kInvalidDc, 0, 0, nullptr), 0ULL, "SetBrushOrgEx[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeSetColorAdjustment(kInvalidDc, nullptr), 0ULL, "SetColorAdjustment[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeSetDCBrushColor(nullptr, 0U), 0xFFFFFFFFULL, "SetDCBrushColor[null_zero]");
    ExpectValEq(GDI::InvokeSetDCBrushColor(kInvalidDc, static_cast<std::uint32_t>('A')), 0xFFFFFFFFULL, "SetDCBrushColor[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeSetDCPenColor(nullptr, 0U), 0xFFFFFFFFULL, "SetDCPenColor[null_zero]");
    ExpectValEq(GDI::InvokeSetDCPenColor(kInvalidDc, static_cast<std::uint32_t>('A')), 0xFFFFFFFFULL, "SetDCPenColor[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeSetDIBits(kInvalidDc, MakeInvalid<HBITMAP>(kInvalidHwndBits), 0U, 0U, nullptr, nullptr, 0U), 0ULL, "SetDIBits[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeSetDIBits(kInvalidDc, nullptr, 0U, 0U, nullptr, nullptr, 0U), 0ULL, "SetDIBits[calib_invalid_handle_zero]");
    ExpectPtrNull(GDI::InvokeSetEnhMetaFileBits(0U, nullptr), "SetEnhMetaFileBits[null_zero]");
    ExpectValEq(GDI::InvokeSetGraphicsMode(kInvalidDc, 0), 0ULL, "SetGraphicsMode[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeSetGraphicsMode(nullptr, 0), 0ULL, "SetGraphicsMode[null_zero]");
    ExpectValEq(GDI::InvokeSetICMModeImpl(nullptr, 0), 0ULL, "SetICMModeImpl[null_zero]");
    ExpectValEq(GDI::InvokeSetLayout(kInvalidDc, 0U), 0xFFFFFFFFULL, "SetLayout[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeSetLayout(nullptr, 0U), 0xFFFFFFFFULL, "SetLayout[null_zero]");
    ExpectValEq(GDI::InvokeSetPaletteEntries(nullptr, 0U, 0U, nullptr), 0ULL, "SetPaletteEntries[null_zero]");
    ExpectValEq(GDI::InvokeSetPaletteEntries(MakeInvalid<HPALETTE>(kInvalidHwndBits), 0U, 0U, io.OutSlot<const PALETTEENTRY*>(3U, 0ULL)), 0ULL, "SetPaletteEntries[calib_invalid_handle_scratch]");
}

// Group 14: SetPixelFormat .. hdcCreateDCW
TEST(Func_Raii_Gdi32Full_NtGdiAndDrop1Parity, Group14_SetPixelFormat)
{
    ScopedIoBuffers io;
    const HDC kInvalidDc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(kInvalidHandleBits));
    Fix::ScopedMemoryDc memDc(32, 32);
    ASSERT_TRUE(memDc.Valid());
    ExpectValEq(GDI::InvokeSetPixelFormat(memDc.Dc(), 0, nullptr), 0ULL, "SetPixelFormat[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeSetPixelFormat(nullptr, 0, nullptr), 0ULL, "SetPixelFormat[null_zero]");
    ExpectValEq(GDI::InvokeSetPixelV(nullptr, 0, 0, 0U), 0ULL, "SetPixelV[null_zero]");
    ExpectValEq(GDI::InvokeSetPixelV(kInvalidDc, 0, 0, static_cast<std::uint32_t>('A')), 0ULL, "SetPixelV[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeSetPolyFillMode(kInvalidDc, 0), 0ULL, "SetPolyFillMode[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeSetPolyFillMode(nullptr, 0), 0ULL, "SetPolyFillMode[null_zero]");
    ExpectValEq(GDI::InvokeSetStretchBltMode(kInvalidDc, 0), 0ULL, "SetStretchBltMode[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeSetStretchBltMode(nullptr, 0), 0ULL, "SetStretchBltMode[null_zero]");
    ExpectValEq(GDI::InvokeSetTextAlign(kInvalidDc, 0U), 0xFFFFFFFFULL, "SetTextAlign[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeSetTextAlign(nullptr, 0U), 0xFFFFFFFFULL, "SetTextAlign[null_zero]");
    ExpectNtIn(GDI::InvokeSetTextCharacterExtra(kInvalidDc, 0), { static_cast<std::int32_t>(0x80000000U) }, "SetTextCharacterExtra[invalid_handle_scratch]");
    ExpectNtIn(GDI::InvokeSetTextCharacterExtra(nullptr, 0), { static_cast<std::int32_t>(0x80000000U) }, "SetTextCharacterExtra[null_zero]");
    ExpectValEq(GDI::InvokeSetViewportExtEx(kInvalidDc, 0, 0, nullptr), 0ULL, "SetViewportExtEx[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeSetViewportOrgEx(kInvalidDc, 0, 0, nullptr), 0ULL, "SetViewportOrgEx[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeSetWindowExtEx(kInvalidDc, 0, 0, nullptr), 0ULL, "SetWindowExtEx[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeSetWindowOrgEx(kInvalidDc, 0, 0, nullptr), 0ULL, "SetWindowOrgEx[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeSetWorldTransform(kInvalidDc, nullptr), 0ULL, "SetWorldTransform[calib_inv_h_zero]");
    ExpectValEq(GDI::InvokeStartDocA(nullptr, nullptr), -1, "StartDocA[null_zero]");
    ExpectValEq(GDI::InvokeStartDocW(nullptr, nullptr), -1, "StartDocW[null_zero]");
    ExpectValEq(GDI::InvokeStartDocWImpl(nullptr, nullptr), -1, "StartDocWImpl[null_zero]");
    ExpectValEq(GDI::InvokeStartPage(nullptr), -1, "StartPage[null_zero]");
    ExpectValEq(GDI::InvokeStartPageImpl(nullptr), -1, "StartPageImpl[null_zero]");
    ExpectValEq(GDI::InvokeStretchBlt(nullptr, 0, 0, 0, 0, nullptr, 0, 0, 0, 0, 0U), 0ULL, "StretchBlt[null_zero]");
    ExpectValEq(GDI::InvokeStretchBlt(kInvalidDc, 0, 0, 0, 0, kInvalidDc, static_cast<std::int32_t>('A'), static_cast<std::int32_t>('A'), static_cast<std::int32_t>('A'), static_cast<std::int32_t>('A'), 0U), 0ULL, "StretchBlt[calib_inv_h_scratch]");
    ExpectValEq(GDI::InvokeStretchDIBits(memDc.Dc(), 0, 0, 0, 0, 0, 0, 0, 0, nullptr, nullptr, 0U, 0U), 1ULL, "StretchDIBits[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeStretchDIBits(kInvalidDc, 0, 0, 0, 0, 0, 0, 0, 0, io.ZeroBuf<const void*>(9U), io.ZeroBuf<const BITMAPINFO*>(10U), 0U, 0U), 0ULL, "StretchDIBits[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeStretchDIBitsImpl(memDc.Dc(), 0U, 0U, 0U, 0, 0, 0, 0U, 0U, nullptr, nullptr, 0U, 0U), 1ULL, "StretchDIBitsImpl[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeStretchDIBitsImpl(kInvalidDc, 0U, 0U, 0U, 0, 0, 0, 0U, 0U, io.ZeroBuf<void*>(9U), io.ZeroBuf<void*>(10U), 0U, 0U), 0ULL, "StretchDIBitsImpl[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeStrokeAndFillPath(kInvalidDc), 0ULL, "StrokeAndFillPath[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeStrokeAndFillPath(nullptr), 0ULL, "StrokeAndFillPath[null_zero]");
    ExpectValEq(GDI::InvokeSwapBuffers(memDc.Dc()), 1ULL, "SwapBuffers[size_query_zero_buf]");
    ExpectValEq(GDI::InvokeSwapBuffers(kInvalidDc), 0ULL, "SwapBuffers[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeTextOutA(nullptr, 0, 0, nullptr, 0), 1ULL, "TextOutA[null_zero]");
    ExpectValEq(GDI::InvokeTextOutA(kInvalidDc, 0, 0, kEmptyAnsi, 0), 1ULL, "TextOutA[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeTextOutW(nullptr, 0, 0, nullptr, 0), 1ULL, "TextOutW[null_zero]");
    ExpectValEq(GDI::InvokeTextOutW(kInvalidDc, 0, 0, kEmptyWide, 0), 1ULL, "TextOutW[calib_invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeWidenPath(kInvalidDc), 0ULL, "WidenPath[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokeWidenPath(nullptr), 0ULL, "WidenPath[null_zero]");
    ExpectPtrNull(GDI::InvokeXLATEOBJ_piVector(io.ZeroBuf<void*>(0U)), "XLATEOBJ_piVector[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokebInitSystemAndFontsDirectoriesW(io.ZeroBuf<char**>(0U), io.ZeroBuf<char**>(1U)), 1ULL, "bInitSystemAndFontsDirectoriesW[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokebMakePathNameW(io.ZeroBuf<wchar_t*>(0U), io.ZeroBuf<wchar_t*>(1U), io.ZeroBuf<void*>(2U), nullptr), 0ULL, "bMakePathNameW[opt_null_out]");
    ExpectValEq(GDI::InvokebMakePathNameW(io.ZeroBuf<wchar_t*>(0U), io.ZeroBuf<wchar_t*>(1U), io.ZeroBuf<void*>(2U), io.ZeroBuf<std::uint32_t*>(3U)), 0ULL, "bMakePathNameW[invalid_handle_scratch]");
    ExpectValEq(GDI::InvokecGetTTFFromFOT(io.ZeroBuf<wchar_t*>(0U), 1U, io.ZeroBuf<char*>(2U), io.ZeroBuf<std::uint32_t*>(3U), io.ZeroBuf<std::uint32_t*>(4U), io.ZeroBuf<std::uint32_t*>(5U), 1), 0ULL, "cGetTTFFromFOT[alt_flags_1]");
    ExpectValEq(GDI::InvokecGetTTFFromFOT(io.ZeroBuf<wchar_t*>(0U), kInvalidFlags, io.ZeroBuf<char*>(2U), io.ZeroBuf<std::uint32_t*>(3U), io.ZeroBuf<std::uint32_t*>(4U), io.ZeroBuf<std::uint32_t*>(5U), -1), 0ULL, "cGetTTFFromFOT[alt_flags_invalid]");
    ExpectPtrNull(GDI::InvokegdiPlaySpoolStream(nullptr, nullptr, nullptr, 0U, nullptr, nullptr), "gdiPlaySpoolStream[null_zero]");
    ExpectPtrNull(GDI::InvokehdcCreateDCW(nullptr, nullptr, nullptr, 0, 0, 0), "hdcCreateDCW[null_zero]");
}
