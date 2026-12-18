/// @file FuncRaii_Gdi32Full_MetafilesIcmAndEng.cpp
/// @brief Hand-crafted C++23 RAII positive, negative-boundary, two-phase buffer-sizing,
///        and live `NtGdi*` syscall functional verification for `gdi32full.dll` WMF/EMF
///        metafiles, ICM/ColorSpace, escapes/pixel-formats, spool/tracking helpers, and
///        live `NtGdi*` object/drawing/path/region/font/transform syscalls.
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
#include <vector>

namespace
{
namespace GDI = CbNt::Layers::Gdi32Full;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectNtIn;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;

class ScopedMetaFile final
{
public:
    explicit ScopedMetaFile(HMETAFILE h = nullptr) noexcept : m_h(h) {}
    ScopedMetaFile(const ScopedMetaFile&) = delete;
    ScopedMetaFile& operator=(const ScopedMetaFile&) = delete;
    ~ScopedMetaFile() noexcept
    {
        if (m_h != nullptr)
        {
            ::DeleteMetaFile(m_h);
        }
    }
    [[nodiscard]] HMETAFILE Get() const noexcept { return m_h; }
    [[nodiscard]] bool Valid() const noexcept { return m_h != nullptr; }

private:
    HMETAFILE m_h{ nullptr };
};

class ScopedEnhMetaFile final
{
public:
    explicit ScopedEnhMetaFile(HENHMETAFILE h = nullptr) noexcept : m_h(h) {}
    ScopedEnhMetaFile(const ScopedEnhMetaFile&) = delete;
    ScopedEnhMetaFile& operator=(const ScopedEnhMetaFile&) = delete;
    ~ScopedEnhMetaFile() noexcept
    {
        if (m_h != nullptr)
        {
            ::DeleteEnhMetaFile(m_h);
        }
    }
    [[nodiscard]] HENHMETAFILE Get() const noexcept { return m_h; }
    [[nodiscard]] bool Valid() const noexcept { return m_h != nullptr; }

private:
    HENHMETAFILE m_h{ nullptr };
};

class ScopedColorSpace final
{
public:
    explicit ScopedColorSpace(HCOLORSPACE h = nullptr) noexcept : m_h(h) {}
    ScopedColorSpace(const ScopedColorSpace&) = delete;
    ScopedColorSpace& operator=(const ScopedColorSpace&) = delete;
    ~ScopedColorSpace() noexcept
    {
        if (m_h != nullptr)
        {
            ::DeleteColorSpace(m_h);
        }
    }
    [[nodiscard]] HCOLORSPACE Get() const noexcept { return m_h; }
    [[nodiscard]] bool Valid() const noexcept { return m_h != nullptr; }
    void Release() noexcept { m_h = nullptr; }

private:
    HCOLORSPACE m_h{ nullptr };
};

class ScopedGdiObj final
{
public:
    explicit ScopedGdiObj(HGDIOBJ h = nullptr) noexcept : m_h(h) {}
    ScopedGdiObj(const ScopedGdiObj&) = delete;
    ScopedGdiObj& operator=(const ScopedGdiObj&) = delete;
    ~ScopedGdiObj() noexcept
    {
        if (m_h != nullptr)
        {
            ::DeleteObject(m_h);
        }
    }
    [[nodiscard]] HGDIOBJ Get() const noexcept { return m_h; }
    [[nodiscard]] HBITMAP AsBitmap() const noexcept { return static_cast<HBITMAP>(m_h); }
    [[nodiscard]] HRGN AsRgn() const noexcept { return static_cast<HRGN>(m_h); }
    [[nodiscard]] bool Valid() const noexcept { return m_h != nullptr; }
    void Release() noexcept { m_h = nullptr; }

private:
    HGDIOBJ m_h{ nullptr };
};

class ScopedSelect final
{
public:
    ScopedSelect(HDC dc, HGDIOBJ obj) noexcept
        : m_dc(dc), m_prev((dc != nullptr && obj != nullptr) ? ::SelectObject(dc, obj) : nullptr)
    {
    }
    ScopedSelect(const ScopedSelect&) = delete;
    ScopedSelect& operator=(const ScopedSelect&) = delete;
    ~ScopedSelect() noexcept
    {
        if (m_dc != nullptr && m_prev != nullptr && m_prev != HGDI_ERROR)
        {
            static_cast<void>(::SelectObject(m_dc, m_prev));
        }
    }
    [[nodiscard]] bool Valid() const noexcept { return m_prev != nullptr && m_prev != HGDI_ERROR; }

private:
    HDC m_dc{ nullptr };
    HGDIOBJ m_prev{ nullptr };
};

struct LocalPolyPatBltRec
{
    std::int32_t x;
    std::int32_t y;
    std::int32_t cx;
    std::int32_t cy;
    HBRUSH hBrush;
};

[[nodiscard]] HDC InvalidMetaDc() noexcept
{
    return std::bit_cast<HDC>(static_cast<std::uintptr_t>(0x12345678U));
}

[[nodiscard]] HANDLE InvalidMetaHandle() noexcept
{
    return std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x12345678U));
}

} // namespace

// ============================================================================
// 1. Live WMF & EMF Metafile Lifecycles + Two-Phase Bits/Palette/Record Checks
// ============================================================================
TEST(Func_Raii_Gdi32Full_MetafilesIcmAndEng, MetafilesWmfAndEmfTwoPhaseRaii)
{
    Fix::ScopedMemoryDc dc(64, 64);
    ASSERT_TRUE(dc.Valid());

    // Live WMF creation -> CopyMetaFileA/W -> two-phase GetMetaFileBitsEx -> SetMetaFileBitsEx
    {
        HDC hMfDc = ::CreateMetaFileW(nullptr);
        ASSERT_NE(hMfDc, nullptr);
        ASSERT_NE(::Rectangle(hMfDc, 2, 2, 30, 30), FALSE);
        ScopedMetaFile wmf(::CloseMetaFile(hMfDc));
        ASSERT_TRUE(wmf.Valid());

        const auto rCopyA = GDI::InvokeCopyMetaFileA(wmf.Get(), nullptr);
        ExpectPtrNonNull(rCopyA, "CopyMetaFileA[live_mem]");
        ScopedMetaFile wmfCopyA(rCopyA.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeCopyMetaFileA(nullptr, nullptr), "CopyMetaFileA[null]");

        const auto rCopyW = GDI::InvokeCopyMetaFileW(wmf.Get(), nullptr);
        ExpectPtrNonNull(rCopyW, "CopyMetaFileW[live_mem]");
        ScopedMetaFile wmfCopyW(rCopyW.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeCopyMetaFileW(nullptr, nullptr), "CopyMetaFileW[null]");

        // Two-phase GetMetaFileBitsEx -> SetMetaFileBitsEx round-trip
        const auto rBitsSz = GDI::InvokeGetMetaFileBitsEx(wmf.Get(), 0U, nullptr);
        ASSERT_TRUE(rBitsSz.has_value());
        EXPECT_GT(*rBitsSz, 0U);
        std::vector<std::uint8_t> wmfBytes(static_cast<std::size_t>(*rBitsSz), 0U);
        const auto rBitsFill = GDI::InvokeGetMetaFileBitsEx(
            wmf.Get(), static_cast<std::uint32_t>(wmfBytes.size()), wmfBytes.data());
        ASSERT_TRUE(rBitsFill.has_value());
        EXPECT_EQ(*rBitsFill, *rBitsSz);
        ExpectValEq(GDI::InvokeGetMetaFileBitsEx(nullptr, 0U, nullptr), 0ULL, "GetMetaFileBitsEx[null]");

        const auto rRestored = GDI::InvokeSetMetaFileBitsEx(static_cast<std::uint32_t>(wmfBytes.size()), wmfBytes.data());
        ExpectPtrNonNull(rRestored, "SetMetaFileBitsEx[roundtrip]");
        ScopedMetaFile wmfRestored(rRestored.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeSetMetaFileBitsEx(0U, nullptr), "SetMetaFileBitsEx[null]");

        // GetMetaFileA / W nonexistent & empty paths -> nullptr (nullptr AVs inside gdi32full)
        ExpectPtrNull(GDI::InvokeGetMetaFileA("Z:\\__cbnt_missing__\\m.wmf"), "GetMetaFileA[missing]");
        ExpectPtrNull(GDI::InvokeGetMetaFileA(""), "GetMetaFileA[empty]");
        ExpectPtrNull(GDI::InvokeGetMetaFileW(L"Z:\\__cbnt_missing__\\m.wmf"), "GetMetaFileW[missing]");
        ExpectPtrNull(GDI::InvokeGetMetaFileW(L""), "GetMetaFileW[empty]");
    }

    // Live EMF creation -> GdiComment -> CloseEnhMetaFile -> CopyEnhMetaFileA/W ->
    // two-phase GetWinMetaFileBits -> SetWinMetaFileBits -> PaletteEntries/PixelFormat/RecordValidation
    {
        const RECT rcMm{ 0, 0, 2000, 2000 };
        HDC hEmfDc = ::CreateEnhMetaFileW(dc.Dc(), nullptr, &rcMm, L"CBNT\0EmfRaii\0");
        ASSERT_NE(hEmfDc, nullptr);
        ASSERT_NE(::Rectangle(hEmfDc, 4, 4, 40, 40), FALSE);

        const std::array<std::uint8_t, 8> commentData{ 'C', 'B', 'N', 'T', '4', 'B', 0U, 0U };
        ExpectBoolTrue(
            GDI::InvokeGdiComment(hEmfDc, static_cast<std::uint32_t>(commentData.size()), commentData.data()),
            "GdiComment[live_emf_dc]");
        // gdi32full!GdiComment returns TRUE (no-op) for non-ALTDC handles (incl. nullptr) and
        // FALSE (ERROR_INVALID_HANDLE) for an unbacked LO_ALTDC_TYPE handle ((hdc & 0x7F0000) == 0x210000).
        ExpectBoolTrue(GDI::InvokeGdiComment(nullptr, 4U, commentData.data()), "GdiComment[null_dc_noop]");
        const HDC kInvalidAltDc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(0x7F210000U));
        ExpectBoolFalse(GDI::InvokeGdiComment(kInvalidAltDc, 4U, commentData.data()), "GdiComment[invalid_altdc]");

        const auto rClosed = GDI::InvokeCloseEnhMetaFile(hEmfDc);
        ExpectPtrNonNull(rClosed, "CloseEnhMetaFile[live]");
        ScopedEnhMetaFile emf(rClosed.value_or(nullptr));
        ASSERT_TRUE(emf.Valid());
        ExpectPtrNull(GDI::InvokeCloseEnhMetaFile(nullptr), "CloseEnhMetaFile[null]");

        const auto rEmfCopyA = GDI::InvokeCopyEnhMetaFileA(emf.Get(), nullptr);
        ExpectPtrNonNull(rEmfCopyA, "CopyEnhMetaFileA[live_mem]");
        ScopedEnhMetaFile emfCopyA(rEmfCopyA.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeCopyEnhMetaFileA(nullptr, nullptr), "CopyEnhMetaFileA[null]");

        const auto rEmfCopyW = GDI::InvokeCopyEnhMetaFileW(emf.Get(), nullptr);
        ExpectPtrNonNull(rEmfCopyW, "CopyEnhMetaFileW[live_mem]");
        ScopedEnhMetaFile emfCopyW(rEmfCopyW.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeCopyEnhMetaFileW(nullptr, nullptr), "CopyEnhMetaFileW[null]");

        // Two-phase GetWinMetaFileBits -> SetWinMetaFileBits round-trip
        const auto rWinSz = GDI::InvokeGetWinMetaFileBits(emf.Get(), 0U, nullptr, MM_ANISOTROPIC, dc.Dc());
        ASSERT_TRUE(rWinSz.has_value());
        EXPECT_GT(*rWinSz, 0U);
        std::vector<std::uint8_t> winBits(static_cast<std::size_t>(*rWinSz), 0U);
        const auto rWinFill = GDI::InvokeGetWinMetaFileBits(
            emf.Get(), static_cast<std::uint32_t>(winBits.size()), winBits.data(), MM_ANISOTROPIC, dc.Dc());
        ASSERT_TRUE(rWinFill.has_value());
        EXPECT_EQ(*rWinFill, *rWinSz);
        ExpectValEq(GDI::InvokeGetWinMetaFileBits(nullptr, 0U, nullptr, MM_TEXT, dc.Dc()), 0ULL, "GetWinMetaFileBits[null]");

        const auto rFromWin = GDI::InvokeSetWinMetaFileBits(
            static_cast<std::uint32_t>(winBits.size()), winBits.data(), dc.Dc(), nullptr);
        ExpectPtrNonNull(rFromWin, "SetWinMetaFileBits[roundtrip]");
        ScopedEnhMetaFile emfFromWin(rFromWin.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeSetWinMetaFileBits(0U, nullptr, nullptr, nullptr), "SetWinMetaFileBits[null]");

        // GetEnhMetaFilePaletteEntries / GetEnhMetaFilePixelFormat (live valid EMF + null GDI_ERROR)
        ExpectValEq(GDI::InvokeGetEnhMetaFilePaletteEntries(emf.Get(), 0U, nullptr), 0ULL, "GetEnhMetaFilePaletteEntries[live_empty]");
        ExpectValEq(GDI::InvokeGetEnhMetaFilePaletteEntries(nullptr, 0U, nullptr), 0xFFFFFFFFULL, "GetEnhMetaFilePaletteEntries[null]");

        PIXELFORMATDESCRIPTOR pfd{};
        ExpectValEq(
            GDI::InvokeGetEnhMetaFilePixelFormat(emf.Get(), static_cast<std::uint32_t>(sizeof(pfd)), &pfd),
            0ULL,
            "GetEnhMetaFilePixelFormat[live_none]");
        ExpectValEq(
            GDI::InvokeGetEnhMetaFilePixelFormat(nullptr, static_cast<std::uint32_t>(sizeof(pfd)), &pfd),
            0xFFFFFFFFULL,
            "GetEnhMetaFilePixelFormat[null]");

        ExpectPtrNull(GDI::InvokeGetEnhMetaFileA("Z:\\__cbnt_missing__\\m.emf"), "GetEnhMetaFileA[missing]");
        ExpectPtrNull(GDI::InvokeGetEnhMetaFileA(""), "GetEnhMetaFileA[empty]");
        ExpectPtrNull(GDI::InvokeGetEnhMetaFileW(L"Z:\\__cbnt_missing__\\m.emf"), "GetEnhMetaFileW[missing]");
        ExpectPtrNull(GDI::InvokeGetEnhMetaFileW(L""), "GetEnhMetaFileW[empty]");

        // Metafile record validation & server/local conversion boundaries
        std::array<std::uint32_t, 8> badRec{};
        std::array<std::uint32_t, 8> badRecOob{ 0xFFFFU, 8U };
        ExpectBoolFalse(GDI::InvokeIsValidEnhMetaRecord(0U, badRecOob.data()), "IsValidEnhMetaRecord[oob_type]");
        ExpectBoolFalse(GDI::InvokeIsValidEnhMetaRecord(0U, badRec.data()), "IsValidEnhMetaRecord[zero_hdr]");
        ExpectBoolFalse(GDI::InvokeIsValidEnhMetaRecordOffExt(nullptr, badRecOob.data(), 0U, 0U), "IsValidEnhMetaRecordOffExt[oob_type]");
        ExpectBoolFalse(GDI::InvokeIsValidEnhMetaRecordOffExt(badRec.data(), badRec.data(), 0U, 0U), "IsValidEnhMetaRecordOffExt[zero]");

        ExpectValEq(GDI::InvokeGdiConvertEnhMetaFile(nullptr), 0ULL, "GdiConvertEnhMetaFile[null]");
        ExpectValEq(GDI::InvokeGdiConvertEnhMetaFile(std::bit_cast<HENHMETAFILE>(InvalidMetaHandle())), 0ULL, "GdiConvertEnhMetaFile[invalid]");
        struct ScopedGlobalMem final
        {
            HGLOBAL h{ nullptr };
            explicit ScopedGlobalMem(HGLOBAL handle) noexcept : h(handle) {}
            ScopedGlobalMem(const ScopedGlobalMem&) = delete;
            ScopedGlobalMem& operator=(const ScopedGlobalMem&) = delete;
            ~ScopedGlobalMem() noexcept
            {
                if (h != nullptr)
                {
                    ::GlobalFree(h);
                }
            }
        };
        ScopedGlobalMem emptyPict(::GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, sizeof(METAFILEPICT)));
        ASSERT_NE(emptyPict.h, nullptr);
        ExpectBoolFalse(GDI::InvokeGdiConvertMetaFilePict(nullptr), "GdiConvertMetaFilePict[null]");
        ExpectBoolFalse(GDI::InvokeGdiConvertMetaFilePict(emptyPict.h), "GdiConvertMetaFilePict[empty_hmf]");
        ExpectValEq(GDI::InvokeGdiCreateLocalEnhMetaFile(nullptr), 0ULL, "GdiCreateLocalEnhMetaFile[null]");
        ExpectValEq(GDI::InvokeGdiCreateLocalEnhMetaFile(std::bit_cast<HBITMAP>(InvalidMetaHandle())), 0ULL, "GdiCreateLocalEnhMetaFile[invalid]");
        ExpectValEq(GDI::InvokeGdiCreateLocalMetaFilePict(nullptr), 0ULL, "GdiCreateLocalMetaFilePict[null]");
        ExpectValEq(GDI::InvokeGdiCreateLocalMetaFilePict(std::bit_cast<HBITMAP>(InvalidMetaHandle())), 0ULL, "GdiCreateLocalMetaFilePict[invalid]");
    }
}

// ============================================================================
// 2. ICM ColorSpace RAII, Gamma/Profiles, Escapes, PixelFormats & Spool/Tracking
// ============================================================================
TEST(Func_Raii_Gdi32Full_MetafilesIcmAndEng, ColorSpaceIcmEscapesPixelFormatAndTrackingRaii)
{
    Fix::ScopedMemoryDc dc(64, 64);
    ASSERT_TRUE(dc.Valid());
    const HDC kInvalidDc = InvalidMetaDc();

    // Live CreateColorSpaceW / A -> SetColorSpace -> GetLogColorSpaceW / A -> DeleteColorSpace
    {
        LOGCOLORSPACEW lcsW{};
        lcsW.lcsSignature = LCS_SIGNATURE;
        lcsW.lcsVersion = 0x400U;
        lcsW.lcsSize = sizeof(lcsW);
        lcsW.lcsCSType = LCS_sRGB;
        lcsW.lcsIntent = LCS_GM_IMAGES;

        const auto rCsW = GDI::InvokeCreateColorSpaceW(&lcsW);
        ExpectPtrNonNull(rCsW, "CreateColorSpaceW[srgb]");
        ScopedColorSpace csW(rCsW.value_or(nullptr));
        ASSERT_TRUE(csW.Valid());
        ExpectPtrNull(GDI::InvokeCreateColorSpaceW(nullptr), "CreateColorSpaceW[null]");

        LOGCOLORSPACEA lcsA{};
        lcsA.lcsSignature = LCS_SIGNATURE;
        lcsA.lcsVersion = 0x400U;
        lcsA.lcsSize = sizeof(lcsA);
        lcsA.lcsCSType = LCS_sRGB;
        lcsA.lcsIntent = LCS_GM_IMAGES;
        const auto rCsA = GDI::InvokeCreateColorSpaceA(&lcsA);
        ExpectPtrNonNull(rCsA, "CreateColorSpaceA[srgb]");
        ScopedColorSpace csA(rCsA.value_or(nullptr));
        ASSERT_TRUE(csA.Valid());
        ExpectPtrNull(GDI::InvokeCreateColorSpaceA(nullptr), "CreateColorSpaceA[null]");

        // SetColorSpace -> restore previous color space cleanly
        const auto rPrevCs = GDI::InvokeSetColorSpace(dc.Dc(), csW.Get());
        ExpectPtrNonNull(rPrevCs, "SetColorSpace[live_srgb]");
        if (rPrevCs.has_value() && *rPrevCs != nullptr)
        {
            ExpectPtrNonNull(GDI::InvokeSetColorSpace(dc.Dc(), *rPrevCs), "SetColorSpace[restore]");
        }
        ExpectPtrNull(GDI::InvokeSetColorSpace(nullptr, csW.Get()), "SetColorSpace[null_dc]");

        LOGCOLORSPACEW outLcsW{};
        ExpectBoolTrue(
            GDI::InvokeGetLogColorSpaceW(csW.Get(), &outLcsW, static_cast<std::uint32_t>(sizeof(outLcsW))),
            "GetLogColorSpaceW[live]");
        EXPECT_EQ(outLcsW.lcsCSType, static_cast<LCSCSTYPE>(LCS_sRGB));
        ExpectBoolFalse(
            GDI::InvokeGetLogColorSpaceW(nullptr, &outLcsW, static_cast<std::uint32_t>(sizeof(outLcsW))),
            "GetLogColorSpaceW[null]");

        LOGCOLORSPACEA outLcsA{};
        ExpectBoolTrue(
            GDI::InvokeGetLogColorSpaceA(csA.Get(), &outLcsA, static_cast<std::uint32_t>(sizeof(outLcsA))),
            "GetLogColorSpaceA[live]");
        EXPECT_EQ(outLcsA.lcsCSType, static_cast<LCSCSTYPE>(LCS_sRGB));
        ExpectBoolFalse(
            GDI::InvokeGetLogColorSpaceA(nullptr, &outLcsA, static_cast<std::uint32_t>(sizeof(outLcsA))),
            "GetLogColorSpaceA[null]");

        // Explicit DeleteColorSpace on csA + negative null
        ExpectBoolTrue(GDI::InvokeDeleteColorSpace(csA.Get()), "DeleteColorSpace[live]");
        csA.Release();
        ExpectBoolFalse(GDI::InvokeDeleteColorSpace(nullptr), "DeleteColorSpace[null]");
    }

    // ICM Profiles, Gamma Ramp, Gamut, Palette Color Correction, RegKey boundaries
    {
        std::uint32_t icmCbA = 0U;
        ExpectBoolFalse(GDI::InvokeGetICMProfileA(nullptr, &icmCbA, nullptr), "GetICMProfileA[null_dc]");
        ExpectBoolFalse(GDI::InvokeGetICMProfileA(kInvalidDc, &icmCbA, nullptr), "GetICMProfileA[invalid_dc]");

        std::uint32_t icmCbW = 0U;
        ExpectBoolFalse(GDI::InvokeGetICMProfileW(nullptr, &icmCbW, nullptr), "GetICMProfileW[null_dc]");
        ExpectBoolFalse(GDI::InvokeGetICMProfileW(kInvalidDc, &icmCbW, nullptr), "GetICMProfileW[invalid_dc]");

        char badProfA[] = "Z:\\__cbnt_missing__\\p.icm";
        wchar_t badProfW[] = L"Z:\\__cbnt_missing__\\p.icm";
        ExpectBoolFalse(GDI::InvokeSetICMProfileA(dc.Dc(), badProfA), "SetICMProfileA[missing]");
        ExpectBoolFalse(GDI::InvokeSetICMProfileA(nullptr, nullptr), "SetICMProfileA[null]");
        ExpectBoolFalse(GDI::InvokeSetICMProfileW(dc.Dc(), badProfW), "SetICMProfileW[missing]");
        ExpectBoolFalse(GDI::InvokeSetICMProfileW(nullptr, nullptr), "SetICMProfileW[null]");

        std::array<std::uint16_t, 768> gammaRamp{};
        ExpectBoolFalse(GDI::InvokeGetDeviceGammaRamp(nullptr, gammaRamp.data()), "GetDeviceGammaRamp[null]");
        ExpectBoolFalse(GDI::InvokeGetDeviceGammaRamp(kInvalidDc, gammaRamp.data()), "GetDeviceGammaRamp[invalid]");
        ExpectBoolFalse(GDI::InvokeSetDeviceGammaRamp(nullptr, gammaRamp.data()), "SetDeviceGammaRamp[null]");
        ExpectBoolFalse(GDI::InvokeSetDeviceGammaRamp(kInvalidDc, gammaRamp.data()), "SetDeviceGammaRamp[invalid]");

        std::array<RGBTRIPLE, 2> triples{};
        std::array<std::uint8_t, 2> gamutOut{};
        ExpectBoolFalse(GDI::InvokeCheckColorsInGamut(nullptr, triples.data(), gamutOut.data(), 2U), "CheckColorsInGamut[null]");
        ExpectBoolFalse(GDI::InvokeCheckColorsInGamut(kInvalidDc, triples.data(), gamutOut.data(), 2U), "CheckColorsInGamut[invalid]");

        ExpectBoolFalse(GDI::InvokeColorCorrectPalette(nullptr, nullptr, 0U, 0U), "ColorCorrectPalette[null]");
        ExpectBoolFalse(GDI::InvokeColorCorrectPalette(kInvalidDc, nullptr, 0U, 1U), "ColorCorrectPalette[invalid]");

        ExpectBoolFalse(GDI::InvokeColorMatchToTarget(nullptr, nullptr, CS_ENABLE), "ColorMatchToTarget[null_enable]");
        ExpectBoolFalse(GDI::InvokeColorMatchToTarget(kInvalidDc, kInvalidDc, CS_DISABLE), "ColorMatchToTarget[invalid_disable]");

        ExpectBoolFalse(GDI::InvokeUpdateICMRegKeyA(0U, badProfA, badProfA, ICM_QUERY), "UpdateICMRegKeyA[missing]");
        ExpectBoolFalse(GDI::InvokeUpdateICMRegKeyA(0U, nullptr, nullptr, ICM_QUERYMATCH), "UpdateICMRegKeyA[null]");
        ExpectBoolFalse(GDI::InvokeUpdateICMRegKeyW(0U, badProfW, badProfW, ICM_QUERY), "UpdateICMRegKeyW[missing]");
        ExpectBoolFalse(GDI::InvokeUpdateICMRegKeyW(0U, nullptr, nullptr, ICM_QUERYMATCH), "UpdateICMRegKeyW[null]");
    }

    // Printer/Driver Escapes, Spooling, PixelFormats & GDI Tracking Helpers
    {
        ExpectValEq(GDI::InvokeDeviceCapabilitiesExA(nullptr, nullptr, nullptr, 0, nullptr, nullptr), -1, "DeviceCapabilitiesExA[null]");
        ExpectValEq(GDI::InvokeDeviceCapabilitiesExA("", "", "", 1, nullptr, nullptr), -1, "DeviceCapabilitiesExA[empty]");

        ExpectValEq(GDI::InvokeDrawEscape(nullptr, 0, 0, nullptr), 0ULL, "DrawEscape[null]");
        ExpectValEq(GDI::InvokeDrawEscape(dc.Dc(), QUERYESCSUPPORT, 0, nullptr), 0ULL, "DrawEscape[memdc_zero]");

        std::array<std::uint8_t, 32> escBuf{};
        ExpectNtIn(GDI::InvokeNamedEscape(0U, L"", 0U, 0U, escBuf.data(), 0, 0U), { static_cast<std::int32_t>(0xC0000002U) }, "NamedEscape[null_dc]");
        ExpectNtIn(GDI::InvokeNamedEscape(0U, L"CbntNoDrv", 1U, 0U, nullptr, 0, 0U), { static_cast<std::int32_t>(0xC0000002U) }, "NamedEscape[missing_drv]");

        ExpectPtrNull(GDI::InvokeResetDCA(nullptr, nullptr), "ResetDCA[null]");
        ExpectPtrNull(GDI::InvokeResetDCA(kInvalidDc, nullptr), "ResetDCA[invalid]");

        ExpectValEq(GDI::InvokeStartFormPage(nullptr), -1, "StartFormPage[null]");
        ExpectValEq(GDI::InvokeStartFormPage(kInvalidDc), -1, "StartFormPage[invalid]");
        ExpectValEq(GDI::InvokeEndFormPage(nullptr), -1, "EndFormPage[null]");
        ExpectValEq(GDI::InvokeEndFormPage(kInvalidDc), -1, "EndFormPage[invalid]");
        ExpectValEq(GDI::InvokeAbortDocImpl(nullptr), -1, "AbortDocImpl[null]");
        ExpectValEq(GDI::InvokeEndDoc(nullptr), -1, "EndDoc[null]");
        ExpectValEq(GDI::InvokeEndDocImpl(nullptr), -1, "EndDocImpl[null]");
        ExpectValEq(GDI::InvokeEndPage(nullptr), -1, "EndPage[null]");
        ExpectValEq(GDI::InvokeEndPageImpl(nullptr), -1, "EndPageImpl[null]");

        PIXELFORMATDESCRIPTOR pfd{};
        pfd.nSize = sizeof(pfd);
        pfd.nVersion = 1U;
        pfd.dwFlags = PFD_DRAW_TO_BITMAP | PFD_SUPPORT_GDI;
        pfd.iPixelType = PFD_TYPE_RGBA;
        pfd.cColorBits = 32U;
        const auto rCpf = GDI::InvokeChoosePixelFormat(dc.Dc(), &pfd);
        ASSERT_TRUE(rCpf.has_value());
        EXPECT_GT(*rCpf, 0);
        ExpectValEq(GDI::InvokeChoosePixelFormat(nullptr, &pfd), 0ULL, "ChoosePixelFormat[null]");

        PIXELFORMATDESCRIPTOR pfdOut{};
        const auto rDpf = GDI::InvokeDescribePixelFormat(dc.Dc(), 1, static_cast<std::uint32_t>(sizeof(pfdOut)), &pfdOut);
        ASSERT_TRUE(rDpf.has_value());
        EXPECT_GT(*rDpf, 0);
        ExpectValEq(
            GDI::InvokeDescribePixelFormat(nullptr, 1, static_cast<std::uint32_t>(sizeof(pfdOut)), &pfdOut),
            0ULL,
            "DescribePixelFormat[null]");

        ExpectBoolFalse(GDI::InvokeGdiSetPixelFormat(nullptr, 0U), "GdiSetPixelFormat[null]");
        ExpectBoolFalse(GDI::InvokeGdiSetPixelFormat(kInvalidDc, 1U), "GdiSetPixelFormat[invalid]");
        ExpectBoolFalse(GDI::InvokeGdiSwapBuffers(nullptr), "GdiSwapBuffers[null]");
        ExpectBoolFalse(GDI::InvokeGdiSwapBuffers(kInvalidDc), "GdiSwapBuffers[invalid]");

        // GDI Tracking & SplWow64 helpers
        std::uint64_t dummyRetAddr = 0ULL;
        ExpectBoolTrue(GDI::InvokeGditPushCallerInfo(nullptr), "GditPushCallerInfo[null]");
        ExpectBoolTrue(GDI::InvokeGditPushCallerInfo(&dummyRetAddr), "GditPushCallerInfo[ptr]");
        ExpectValEq(GDI::InvokeGditPopCallerInfo(), 1ULL, "GditPopCallerInfo[depth2_to_1]");
        ExpectValEq(GDI::InvokeGditPopCallerInfo(), 0ULL, "GditPopCallerInfo[depth1_to_0]");

        ExpectValEq(GDI::InvokeGditGetCallerTLStorage(), 0ULL, "GditGetCallerTLStorage[call1]");
        ExpectValEq(GDI::InvokeGditGetCallerTLStorage(), 0ULL, "GditGetCallerTLStorage[call2]");

        ExpectBoolFalse(GDI::InvokeGdiHandleBeingTracked(nullptr), "GdiHandleBeingTracked[null]");
        ExpectBoolFalse(GDI::InvokeGdiHandleBeingTracked(kInvalidDc), "GdiHandleBeingTracked[invalid]");

        ExpectPtrNull(GDI::InvokeGdiTrackHCreate(0U), "GdiTrackHCreate[null]");
        ExpectValIn(
            GDI::InvokeGdiTrackHCreate(static_cast<std::uintptr_t>(-1)),
            { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "GdiTrackHCreate[neg1]");

        ExpectVoidOk(GDI::InvokeGdiCurrentProcessSplWow64(), "GdiCurrentProcessSplWow64[call1]");
        ExpectVoidOk(GDI::InvokeGdiCurrentProcessSplWow64(), "GdiCurrentProcessSplWow64[call2]");

        // EngDeleteSurface null-safe negative boundary (closes extra_drop_to_1_w32_only on both x64 and Win32)
        ExpectBoolFalse(GDI::InvokeEngDeleteSurface(nullptr), "EngDeleteSurface[null_safe]");
    }
}

// ============================================================================
// 3. Live `NtGdi*` Object, Drawing, Path, Region, Font & Transform Syscall RAII
// ============================================================================
TEST(Func_Raii_Gdi32Full_MetafilesIcmAndEng, NtGdiLiveSyscallRaii)
{
    Fix::ScopedMemoryDc dc(64, 64);
    ASSERT_TRUE(dc.Valid());
    const HDC kInvalidDc = InvalidMetaDc();

    // Create live TrueType font + bitmap + region + palette + colorspace for NtGdi syscalls
    LOGFONTW lf{};
    lf.lfHeight = -14;
    lf.lfCharSet = DEFAULT_CHARSET;
    lf.lfOutPrecision = OUT_TT_ONLY_PRECIS;
    std::memcpy(lf.lfFaceName, L"Arial", sizeof(L"Arial"));
    ScopedGdiObj ttFont(::CreateFontIndirectW(&lf));
    ASSERT_TRUE(ttFont.Valid());

    ScopedGdiObj tmpBmp(::CreateCompatibleBitmap(dc.Dc(), 16, 16));
    ASSERT_TRUE(tmpBmp.Valid());

    ScopedGdiObj rgn(::CreateRectRgn(0, 0, 24, 24));
    ASSERT_TRUE(rgn.Valid());

    // NtGdiSelectBrush / NtGdiSelectPen / NtGdiSelectFont / NtGdiSelectBitmap (select + restore cleanly!)
    {
        const auto stockBr = static_cast<HBRUSH>(::GetStockObject(WHITE_BRUSH));
        const auto rPrevBr = GDI::InvokeNtGdiSelectBrush(dc.Dc(), stockBr);
        ExpectPtrNonNull(rPrevBr, "NtGdiSelectBrush[stock]");
        if (rPrevBr.has_value() && *rPrevBr != 0U)
        {
            ExpectPtrNonNull(GDI::InvokeNtGdiSelectBrush(dc.Dc(), std::bit_cast<HBRUSH>(*rPrevBr)), "NtGdiSelectBrush[restore]");
        }
        ExpectValEq(GDI::InvokeNtGdiSelectBrush(nullptr, nullptr), 0ULL, "NtGdiSelectBrush[null]");

        const auto stockPen = static_cast<HPEN>(::GetStockObject(BLACK_PEN));
        const auto rPrevPen = GDI::InvokeNtGdiSelectPen(dc.Dc(), stockPen);
        ExpectPtrNonNull(rPrevPen, "NtGdiSelectPen[stock]");
        if (rPrevPen.has_value() && *rPrevPen != 0U)
        {
            ExpectPtrNonNull(GDI::InvokeNtGdiSelectPen(dc.Dc(), std::bit_cast<HPEN>(*rPrevPen)), "NtGdiSelectPen[restore]");
        }
        ExpectValEq(GDI::InvokeNtGdiSelectPen(nullptr, nullptr), 0ULL, "NtGdiSelectPen[null]");

        const auto rPrevFont = GDI::InvokeNtGdiSelectFont(dc.Dc(), ttFont.Get());
        ExpectPtrNonNull(rPrevFont, "NtGdiSelectFont[tt_arial]");
        if (rPrevFont.has_value() && *rPrevFont != 0U)
        {
            ExpectPtrNonNull(GDI::InvokeNtGdiSelectFont(dc.Dc(), std::bit_cast<void*>(*rPrevFont)), "NtGdiSelectFont[restore]");
        }
        ExpectValEq(GDI::InvokeNtGdiSelectFont(nullptr, nullptr), 0ULL, "NtGdiSelectFont[null]");

        const auto rPrevBmp = GDI::InvokeNtGdiSelectBitmap(dc.Dc(), tmpBmp.Get());
        ExpectPtrNonNull(rPrevBmp, "NtGdiSelectBitmap[live_bmp]");
        if (rPrevBmp.has_value() && *rPrevBmp != 0U)
        {
            ExpectPtrNonNull(GDI::InvokeNtGdiSelectBitmap(dc.Dc(), std::bit_cast<void*>(*rPrevBmp)), "NtGdiSelectBitmap[restore]");
        }
        ExpectValEq(GDI::InvokeNtGdiSelectBitmap(nullptr, nullptr), 0ULL, "NtGdiSelectBitmap[null]");
    }

    // NtGdiCreatePatternBrushInternal + NtGdiDeleteObjectApp + NtGdiDeleteColorSpace + NtGdiSetColorSpace
    {
        const auto rPatBr = GDI::InvokeNtGdiCreatePatternBrushInternal(tmpBmp.AsBitmap(), 0U, 0U);
        ExpectValNe(rPatBr, 0ULL, "NtGdiCreatePatternBrushInternal[live_bmp]");
        ScopedGdiObj patBrGuard(std::bit_cast<HGDIOBJ>(rPatBr.value_or(0U)));
        ExpectValEq(GDI::InvokeNtGdiCreatePatternBrushInternal(nullptr, 0U, 0U), 0ULL, "NtGdiCreatePatternBrushInternal[null]");

        ScopedGdiObj delRgn(::CreateRectRgn(0, 0, 8, 8));
        ASSERT_TRUE(delRgn.Valid());
        ExpectBoolTrue(GDI::InvokeNtGdiDeleteObjectApp(delRgn.Get()), "NtGdiDeleteObjectApp[live_rgn]");
        delRgn.Release();
        ExpectBoolFalse(GDI::InvokeNtGdiDeleteObjectApp(nullptr), "NtGdiDeleteObjectApp[null]");

        LOGCOLORSPACEW lcs{};
        lcs.lcsSignature = LCS_SIGNATURE;
        lcs.lcsVersion = 0x400U;
        lcs.lcsSize = sizeof(lcs);
        lcs.lcsCSType = LCS_sRGB;
        lcs.lcsIntent = LCS_GM_IMAGES;
        ScopedColorSpace cs(::CreateColorSpaceW(&lcs));
        ASSERT_TRUE(cs.Valid());
        const HCOLORSPACE origCs = ::GetColorSpace(dc.Dc());
        ASSERT_NE(origCs, nullptr);
        ExpectBoolTrue(GDI::InvokeNtGdiSetColorSpace(dc.Dc(), cs.Get()), "NtGdiSetColorSpace[live]");
        ExpectBoolTrue(GDI::InvokeNtGdiSetColorSpace(dc.Dc(), origCs), "NtGdiSetColorSpace[restore]");
        ExpectBoolFalse(GDI::InvokeNtGdiSetColorSpace(nullptr, nullptr), "NtGdiSetColorSpace[null]");

        ExpectBoolTrue(GDI::InvokeNtGdiDeleteColorSpace(cs.Get()), "NtGdiDeleteColorSpace[live]");
        cs.Release();
        ExpectBoolFalse(GDI::InvokeNtGdiDeleteColorSpace(nullptr), "NtGdiDeleteColorSpace[null]");
    }

    // Regions, Clipping, Paths, Transforms & Vector Drawing via NtGdi*
    {
        ExpectBoolTrue(GDI::InvokeNtGdiSetRectRgn(rgn.AsRgn(), 4, 4, 32, 32), "NtGdiSetRectRgn[live]");
        ExpectBoolFalse(GDI::InvokeNtGdiSetRectRgn(nullptr, 0, 0, 8, 8), "NtGdiSetRectRgn[null]");

        ExpectValNe(GDI::InvokeNtGdiSetMetaRgn(dc.Dc()), 0ULL, "NtGdiSetMetaRgn[live]");
        ExpectValEq(GDI::InvokeNtGdiSetMetaRgn(nullptr), 0ULL, "NtGdiSetMetaRgn[null]");

        ExpectValNe(GDI::InvokeNtGdiOffsetClipRgn(dc.Dc(), 2, 2), 0ULL, "NtGdiOffsetClipRgn[live]");
        ExpectValEq(GDI::InvokeNtGdiOffsetClipRgn(nullptr, 2, 2), 0ULL, "NtGdiOffsetClipRgn[null]");

        // MM_ANISOTROPIC for NtGdiScaleViewportExtEx / NtGdiScaleWindowExtEx
        const int prevMap = ::SetMapMode(dc.Dc(), MM_ANISOTROPIC);
        SIZE prevSz{};
        ExpectBoolTrue(GDI::InvokeNtGdiScaleViewportExtEx(dc.Dc(), 2, 1, 2, 1, &prevSz), "NtGdiScaleViewportExtEx[live]");
        ExpectBoolFalse(GDI::InvokeNtGdiScaleViewportExtEx(nullptr, 2, 1, 2, 1, nullptr), "NtGdiScaleViewportExtEx[null]");
        ExpectBoolTrue(GDI::InvokeNtGdiScaleWindowExtEx(dc.Dc(), 2, 1, 2, 1, &prevSz), "NtGdiScaleWindowExtEx[live]");
        ExpectBoolFalse(GDI::InvokeNtGdiScaleWindowExtEx(nullptr, 2, 1, 2, 1, nullptr), "NtGdiScaleWindowExtEx[null]");
        if (prevMap != 0)
        {
            ::SetMapMode(dc.Dc(), prevMap);
        }

        ExpectBoolTrue(GDI::InvokeNtGdiMirrorWindowOrg(dc.Dc()), "NtGdiMirrorWindowOrg[live]");
        ExpectBoolFalse(GDI::InvokeNtGdiMirrorWindowOrg(nullptr), "NtGdiMirrorWindowOrg[null]");

        ExpectBoolTrue(GDI::InvokeNtGdiUpdateTransform(dc.Dc()), "NtGdiUpdateTransform[live]");
        ExpectBoolFalse(GDI::InvokeNtGdiUpdateTransform(nullptr), "NtGdiUpdateTransform[null]");

        ExpectBoolTrue(GDI::InvokeNtGdiComputeXformCoefficients(dc.Dc()), "NtGdiComputeXformCoefficients[live]");
        ExpectBoolFalse(GDI::InvokeNtGdiComputeXformCoefficients(nullptr), "NtGdiComputeXformCoefficients[null]");

        // NtGdiPolyDraw + NtGdiStrokePath + NtGdiSelectClipPath + NtGdiPolyPatBlt + NtGdiGradientFill
        const std::array<POINT, 3> pts{ POINT{ 2, 2 }, POINT{ 20, 2 }, POINT{ 20, 20 } };
        const std::array<std::uint8_t, 3> types{ PT_MOVETO, PT_LINETO, PT_LINETO | PT_CLOSEFIGURE };
        ASSERT_NE(::BeginPath(dc.Dc()), FALSE);
        ExpectBoolTrue(GDI::InvokeNtGdiPolyDraw(dc.Dc(), pts.data(), types.data(), 3), "NtGdiPolyDraw[live_path]");
        ASSERT_NE(::EndPath(dc.Dc()), FALSE);
        ExpectBoolTrue(GDI::InvokeNtGdiStrokePath(dc.Dc()), "NtGdiStrokePath[live]");

        ASSERT_NE(::BeginPath(dc.Dc()), FALSE);
        ASSERT_NE(::Rectangle(dc.Dc(), 0, 0, 32, 32), FALSE);
        ASSERT_NE(::EndPath(dc.Dc()), FALSE);
        ExpectBoolTrue(GDI::InvokeNtGdiSelectClipPath(dc.Dc(), RGN_COPY), "NtGdiSelectClipPath[live]");
        ::SelectClipRgn(dc.Dc(), nullptr);

        ExpectBoolFalse(GDI::InvokeNtGdiPolyDraw(nullptr, pts.data(), types.data(), 3), "NtGdiPolyDraw[null]");
        ExpectBoolFalse(GDI::InvokeNtGdiStrokePath(nullptr), "NtGdiStrokePath[null]");
        ExpectBoolFalse(GDI::InvokeNtGdiSelectClipPath(nullptr, RGN_COPY), "NtGdiSelectClipPath[null]");

        LocalPolyPatBltRec ppRec{ 0, 0, 16, 16, static_cast<HBRUSH>(::GetStockObject(WHITE_BRUSH)) };
        ExpectBoolTrue(GDI::InvokeNtGdiPolyPatBlt(dc.Dc(), PATCOPY, &ppRec, 1U, 0), "NtGdiPolyPatBlt[live]");
        ExpectBoolFalse(GDI::InvokeNtGdiPolyPatBlt(nullptr, PATCOPY, &ppRec, 1U, 0), "NtGdiPolyPatBlt[null]");

        std::array<TRIVERTEX, 2> verts{};
        verts[0].x = 0;
        verts[0].y = 0;
        verts[0].Red = 0xFF00U;
        verts[1].x = 32;
        verts[1].y = 32;
        verts[1].Blue = 0xFF00U;
        GRADIENT_RECT gRect{ 0U, 1U };
        ExpectBoolTrue(
            GDI::InvokeNtGdiGradientFill(dc.Dc(), verts.data(), 2U, &gRect, 1U, GRADIENT_FILL_RECT_H),
            "NtGdiGradientFill[rect_h]");
        ExpectBoolFalse(
            GDI::InvokeNtGdiGradientFill(nullptr, verts.data(), 2U, &gRect, 1U, GRADIENT_FILL_RECT_H),
            "NtGdiGradientFill[null]");

        ExpectBoolTrue(GDI::InvokeNtGdiSetTextJustification(dc.Dc(), 4, 2), "NtGdiSetTextJustification[live]");
        ExpectBoolFalse(GDI::InvokeNtGdiSetTextJustification(nullptr, 0, 0), "NtGdiSetTextJustification[null]");
        ExpectBoolTrue(GDI::InvokeNtGdiSetVirtualResolution(dc.Dc(), 0U, 0U, 0U, 0U), "NtGdiSetVirtualResolution[live]");
        ExpectBoolFalse(GDI::InvokeNtGdiSetVirtualResolution(nullptr, 0U, 0U, 0U, 0U), "NtGdiSetVirtualResolution[null]");
    }

    // Bitmap, DC, Font & Object Queries via NtGdi* (including two-phase sizing!)
    {
        ScopedSelect selFont(dc.Dc(), ttFont.Get());
        ASSERT_TRUE(selFont.Valid());

        // Two-phase NtGdiGetBitmapBits
        const auto rBbSz = GDI::InvokeNtGdiGetBitmapBits(tmpBmp.AsBitmap(), 0, nullptr);
        ASSERT_TRUE(rBbSz.has_value());
        EXPECT_GT(*rBbSz, 0);
        std::vector<std::uint8_t> bmpBytes(static_cast<std::size_t>(*rBbSz), 0U);
        const auto rBbFill = GDI::InvokeNtGdiGetBitmapBits(
            tmpBmp.AsBitmap(), static_cast<std::int32_t>(bmpBytes.size()), bmpBytes.data());
        ASSERT_TRUE(rBbFill.has_value());
        EXPECT_EQ(*rBbFill, *rBbSz);
        ExpectValEq(GDI::InvokeNtGdiGetBitmapBits(nullptr, 0, nullptr), 0ULL, "NtGdiGetBitmapBits[null]");

        SIZE bmpDim{};
        ExpectBoolTrue(GDI::InvokeNtGdiGetBitmapDimension(tmpBmp.AsBitmap(), &bmpDim), "NtGdiGetBitmapDimension[live]");
        ExpectBoolFalse(GDI::InvokeNtGdiGetBitmapDimension(nullptr, &bmpDim), "NtGdiGetBitmapDimension[null]");

        const auto rBmpDpi = GDI::InvokeNtGdiGetBitmapDpiScaleValue(tmpBmp.Get());
        ASSERT_TRUE(rBmpDpi.has_value());
        EXPECT_GE(*rBmpDpi, 1U);
        ExpectValEq(GDI::InvokeNtGdiGetBitmapDpiScaleValue(nullptr), 1ULL, "NtGdiGetBitmapDpiScaleValue[null]");

        const auto rDcDpi = GDI::InvokeNtGdiGetDCDpiScaleValue(dc.Dc());
        ASSERT_TRUE(rDcDpi.has_value());
        EXPECT_GE(*rDcDpi, 1U);
        ExpectValEq(GDI::InvokeNtGdiGetDCDpiScaleValue(nullptr), 1ULL, "NtGdiGetDCDpiScaleValue[null]");

        COLORADJUSTMENT ca{};
        ExpectBoolTrue(GDI::InvokeNtGdiGetColorAdjustment(dc.Dc(), &ca), "NtGdiGetColorAdjustment[live]");
        ExpectBoolFalse(GDI::InvokeNtGdiGetColorAdjustment(nullptr, &ca), "NtGdiGetColorAdjustment[null]");

        BITMAP bmpInfo{};
        const auto rObjSz = GDI::InvokeNtGdiExtGetObjectW(tmpBmp.Get(), sizeof(bmpInfo), &bmpInfo);
        ASSERT_TRUE(rObjSz.has_value());
        EXPECT_EQ(*rObjSz, sizeof(bmpInfo));
        EXPECT_EQ(bmpInfo.bmWidth, 16);
        ExpectValEq(GDI::InvokeNtGdiExtGetObjectW(nullptr, 0U, nullptr), 0ULL, "NtGdiExtGetObjectW[null]");

        // Two-phase NtGdiGetFontData ('head' table)
        constexpr std::uint32_t kHeadTag = 0x64616568U;
        const auto rFdSz = GDI::InvokeNtGdiGetFontData(dc.Dc(), kHeadTag, 0U, nullptr, 0U);
        ASSERT_TRUE(rFdSz.has_value());
        EXPECT_NE(*rFdSz, GDI_ERROR);
        EXPECT_GE(*rFdSz, 54U);
        std::vector<std::uint8_t> headBytes(static_cast<std::size_t>(*rFdSz), 0U);
        const auto rFdFill = GDI::InvokeNtGdiGetFontData(
            dc.Dc(), kHeadTag, 0U, headBytes.data(), static_cast<std::uint32_t>(headBytes.size()));
        ASSERT_TRUE(rFdFill.has_value());
        EXPECT_EQ(*rFdFill, *rFdSz);
        ExpectValEq(GDI::InvokeNtGdiGetFontData(nullptr, kHeadTag, 0U, nullptr, 0U), 0xFFFFFFFFULL, "NtGdiGetFontData[null]");

        SIZE txtSz{};
        ExpectBoolTrue(GDI::InvokeNtGdiGetTextExtent(dc.Dc(), L"CBNT", 4U, &txtSz, 0U), "NtGdiGetTextExtent[live]");
        EXPECT_GT(txtSz.cx, 0);
        ExpectBoolFalse(GDI::InvokeNtGdiGetTextExtent(nullptr, L"CBNT", 4U, &txtSz, 0U), "NtGdiGetTextExtent[null]");

        // NtGdiUnrealizeObject on live palette + null
        struct LocalPal2 { std::uint16_t ver; std::uint16_t num; PALETTEENTRY e[2]; } lp2{
            0x0300U, 2U, { PALETTEENTRY{ 0U, 0U, 0U, 0U }, PALETTEENTRY{ 255U, 255U, 255U, 0U } }
        };
        ScopedGdiObj pal(::CreatePalette(std::bit_cast<const LOGPALETTE*>(&lp2)));
        ASSERT_TRUE(pal.Valid());
        ExpectBoolTrue(GDI::InvokeNtGdiUnrealizeObject(pal.Get()), "NtGdiUnrealizeObject[live_pal]");
        ExpectBoolFalse(GDI::InvokeNtGdiUnrealizeObject(nullptr), "NtGdiUnrealizeObject[null]");

        // NtGdiDescribePixelFormat (memory DC has 0 ICD pixel formats + invalid DC -> 0)
        PIXELFORMATDESCRIPTOR ntPfd{};
        ExpectValEq(
            GDI::InvokeNtGdiDescribePixelFormat(nullptr, 1, static_cast<std::uint32_t>(sizeof(ntPfd)), &ntPfd),
            0ULL,
            "NtGdiDescribePixelFormat[null]");
        ExpectValEq(
            GDI::InvokeNtGdiDescribePixelFormat(kInvalidDc, 1, static_cast<std::uint32_t>(sizeof(ntPfd)), &ntPfd),
            0ULL,
            "NtGdiDescribePixelFormat[invalid]");
    }
}
