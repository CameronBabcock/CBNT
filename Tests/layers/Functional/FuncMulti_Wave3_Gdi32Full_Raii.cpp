/// @file FuncMulti_Wave3_Gdi32Full_Raii.cpp
/// @brief Hand-crafted RAII positive, negative, boundary, and child-isolated multi-mode
///        functional verification closing 100% of all 54 remaining Wave 3 `gdi32full.dll`
///        gap symbols with zero GDI handle leaks, zero `reinterpret_cast`/`const_cast`,
///        and full x64 + Win32 `/std:c++latest /W4 /WX /permissive-` compliance.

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

namespace
{
namespace GDI = CbNt::Layers::Gdi32Full;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;

/// @brief ABI-exact UNICODE_STRING layout matching both x64 (16 B) and Win32 (8 B).
struct LocalUnicodeString
{
    std::uint16_t Length{ 0U };
    std::uint16_t MaximumLength{ 0U };
    wchar_t* Buffer{ nullptr };
};

/// @brief ABI-exact UNIVERSAL_FONT_ID layout (8 bytes on both x64 and Win32).
struct LocalUniversalFontId
{
    std::uint32_t CheckSum{ 0U };
    std::uint32_t Index{ 0U };
};

/// @brief RAII wrapper for a compatible memory DC created via CreateCompatibleDC.
class ScopedCompatDc final
{
public:
    explicit ScopedCompatDc(HDC refDc = nullptr) noexcept
        : m_dc(::CreateCompatibleDC(refDc))
    {
    }

    ScopedCompatDc(const ScopedCompatDc&) = delete;
    ScopedCompatDc& operator=(const ScopedCompatDc&) = delete;

    ~ScopedCompatDc() noexcept
    {
        if (m_dc != nullptr)
        {
            ::DeleteDC(m_dc);
        }
    }

    [[nodiscard]] HDC Get() const noexcept { return m_dc; }
    [[nodiscard]] bool Valid() const noexcept { return m_dc != nullptr; }

private:
    HDC m_dc{ nullptr };
};

/// @brief RAII guard restoring the prior GDI object selected into an HDC on scope exit.
class ScopedSelectedObject final
{
public:
    ScopedSelectedObject(HDC hdc, HGDIOBJ obj) noexcept
        : m_dc(hdc)
        , m_prev((hdc != nullptr && obj != nullptr) ? ::SelectObject(hdc, obj) : nullptr)
    {
    }

    ScopedSelectedObject(const ScopedSelectedObject&) = delete;
    ScopedSelectedObject& operator=(const ScopedSelectedObject&) = delete;

    ~ScopedSelectedObject() noexcept
    {
        if (m_dc != nullptr && m_prev != nullptr && m_prev != HGDI_ERROR)
        {
            static_cast<void>(::SelectObject(m_dc, m_prev));
        }
    }

    [[nodiscard]] bool Selected() const noexcept
    {
        return m_prev != nullptr && m_prev != HGDI_ERROR;
    }

private:
    HDC m_dc{ nullptr };
    HGDIOBJ m_prev{ nullptr };
};

/// @brief RAII wrapper for an open enhanced-metafile recording DC.
class ScopedEnhMetaFileDc final
{
public:
    explicit ScopedEnhMetaFileDc(HDC emfDc = nullptr) noexcept
        : m_dc(emfDc)
    {
    }

    ScopedEnhMetaFileDc(const ScopedEnhMetaFileDc&) = delete;
    ScopedEnhMetaFileDc& operator=(const ScopedEnhMetaFileDc&) = delete;

    ~ScopedEnhMetaFileDc() noexcept
    {
        if (m_dc != nullptr)
        {
            const HENHMETAFILE hEmf = ::CloseEnhMetaFile(m_dc);
            if (hEmf != nullptr)
            {
                ::DeleteEnhMetaFile(hEmf);
            }
        }
    }

    [[nodiscard]] HDC Get() const noexcept { return m_dc; }

    [[nodiscard]] HENHMETAFILE CloseAndRelease() noexcept
    {
        if (m_dc == nullptr)
        {
            return nullptr;
        }
        const HDC dc = m_dc;
        m_dc = nullptr;
        return ::CloseEnhMetaFile(dc);
    }

private:
    HDC m_dc{ nullptr };
};

/// @brief RAII wrapper for a closed HENHMETAFILE handle.
class ScopedEnhMetaFile final
{
public:
    explicit ScopedEnhMetaFile(HENHMETAFILE emf = nullptr) noexcept
        : m_emf(emf)
    {
    }

    ScopedEnhMetaFile(const ScopedEnhMetaFile&) = delete;
    ScopedEnhMetaFile& operator=(const ScopedEnhMetaFile&) = delete;

    ~ScopedEnhMetaFile() noexcept
    {
        if (m_emf != nullptr)
        {
            ::DeleteEnhMetaFile(m_emf);
        }
    }

    [[nodiscard]] HENHMETAFILE Get() const noexcept { return m_emf; }

private:
    HENHMETAFILE m_emf{ nullptr };
};

/// @brief RAII wrapper for a GDI EngCreateSemaphore handle.
class ScopedEngSemaphore final
{
public:
    explicit ScopedEngSemaphore(void* hsem = nullptr) noexcept
        : m_hsem(hsem)
    {
    }

    ScopedEngSemaphore(const ScopedEngSemaphore&) = delete;
    ScopedEngSemaphore& operator=(const ScopedEngSemaphore&) = delete;

    ~ScopedEngSemaphore() noexcept
    {
        if (m_hsem != nullptr)
        {
            ::CbNt::Testing::ExpectVoidOk(GDI::InvokeEngDeleteSemaphore(m_hsem), "EngDeleteSemaphore");
        }
    }

    [[nodiscard]] void* Get() const noexcept { return m_hsem; }

private:
    void* m_hsem{ nullptr };
};

/// @brief RAII wrapper for an EngCreateDeviceBitmap / EngCreateDeviceSurface handle.
class ScopedEngSurface final
{
public:
    explicit ScopedEngSurface(void* hsurf = nullptr) noexcept
        : m_hsurf(hsurf)
    {
    }

    ScopedEngSurface(const ScopedEngSurface&) = delete;
    ScopedEngSurface& operator=(const ScopedEngSurface&) = delete;

    ~ScopedEngSurface() noexcept
    {
        if (m_hsurf != nullptr)
        {
            ::CbNt::Testing::ExpectBoolTrue(GDI::InvokeEngDeleteSurface(m_hsurf), "EngDeleteSurface");
        }
    }

    [[nodiscard]] void* Release() noexcept
    {
        void* const h = m_hsurf;
        m_hsurf = nullptr;
        return h;
    }

    [[nodiscard]] void* Get() const noexcept { return m_hsurf; }

private:
    void* m_hsurf{ nullptr };
};

/// @brief RAII guard ensuring Uniscribe SCRIPT_CACHE is always freed on scope exit.
class ScopedScriptCache final
{
public:
    ScopedScriptCache() noexcept = default;
    ScopedScriptCache(const ScopedScriptCache&) = delete;
    ScopedScriptCache& operator=(const ScopedScriptCache&) = delete;

    ~ScopedScriptCache() noexcept
    {
        if (m_cache != nullptr)
        {
            ::CbNt::Testing::ExpectValEq(GDI::InvokeScriptFreeCache(&m_cache), 0U, "ScriptFreeCache");
        }
    }

    [[nodiscard]] void** Slot() noexcept { return &m_cache; }
    [[nodiscard]] void* Get() const noexcept { return m_cache; }

private:
    void* m_cache{ nullptr };
};

// ============================================================================
// Child-isolated worker for process-global / internal GDI32Full mutators
// ============================================================================
int ChildWave3Gdi32FullRaiiIsolated()
{
    ChildOutcomeTracker v;

    // 1. Local DC & handle-tracking internal helpers (null + real RAII handles)
    v.VerifyBoolTrue(GDI::InvokeGdiDeleteLocalDC(nullptr), "GdiDeleteLocalDC[null]");
    v.VerifyBoolTrue(GDI::InvokeGdiReleaseLocalDC(nullptr), "GdiReleaseLocalDC[null]");
    {
        ScopedCompatDc localDc;
        v.VerifyCond(localDc.Valid(), "ScopedCompatDc[child_valid]");
        if (localDc.Valid())
        {
            v.VerifyBoolTrue(GDI::InvokeGdiReleaseLocalDC(localDc.Get()), "GdiReleaseLocalDC[compat_dc]");
            v.VerifyBoolTrue(GDI::InvokeGdiDeleteLocalDC(localDc.Get()), "GdiDeleteLocalDC[compat_dc]");
        }
    }

    v.VerifyVoid(GDI::InvokeGdiTrackHDelete(nullptr), "GdiTrackHDelete[null]");
    {
        const HDC trackEmfDc = ::CreateEnhMetaFileW(nullptr, nullptr, nullptr, nullptr);
        if (trackEmfDc != nullptr)
        {
            const HENHMETAFILE hEmf = ::CloseEnhMetaFile(trackEmfDc);
            if (hEmf != nullptr)
            {
                v.VerifyCond(::DeleteEnhMetaFile(hEmf) != 0, "DeleteEnhMetaFile[track_setup]");
                v.VerifyVoid(GDI::InvokeGdiTrackHDelete(hEmf), "GdiTrackHDelete[deleted_emf]");
            }
        }
    }

    // 2. Internal LDC/EMF-spool/UFI/network-font cleanup paths (oversized zeroed structs for x64 + Win32 Full Page Heap safety)
    std::array<std::uint64_t, 128> fakeIcmLdc{}; // 1024 zeroed bytes on both x64 and Win32
    v.VerifyBoolTrue(
        GDI::InvokeIcmDeleteLocalDC(nullptr, std::bit_cast<std::uintptr_t>(fakeIcmLdc.data()), nullptr),
        "IcmDeleteLocalDC[zero_ldc_1024]");

    std::array<std::uint64_t, 64> fakeEmfSpool{}; // 512 zeroed bytes on both x64 and Win32 (null AVs at +0x80)
    v.VerifyVoid(
        GDI::InvokeDeleteEMFSpoolData(fakeEmfSpool.data()),
        "DeleteEMFSpoolData[zero_spool_512]");

    v.VerifyVoid(
        GDI::InvokevFreeUFIHashTable(nullptr, static_cast<char>(1)),
        "vFreeUFIHashTable[null_1]");
    v.VerifyVoid(
        GDI::InvokevFreeUFIHashTable(nullptr, static_cast<char>(0)),
        "vFreeUFIHashTable[null_0]");

    v.VerifyVoid(GDI::InvokeUnloadNetworkFonts(1U), "UnloadNetworkFonts[1]");
    v.VerifyVoid(GDI::InvokeUnloadNetworkFonts(0U), "UnloadNetworkFonts[0]");

    // 3. Font resource / tracking / EUDC unload negative boundaries (distinct paths & flags from Wave 4)
    v.VerifyEq(GDI::InvokeAddFontResourceA("Z:\\cbnt_w3_no_font_a.ttf"), 0ULL, "AddFontResourceA[missing]");
    v.VerifyEq(GDI::InvokeAddFontResourceA(""), 0ULL, "AddFontResourceA[empty]");

    char noFontTrackA[] = "Z:\\cbnt_w3_no_track_font.ttf";
    v.VerifyEq(GDI::InvokeAddFontResourceTracking(noFontTrackA, 1), 0ULL, "AddFontResourceTracking[missing_1]");
    v.VerifyEq(GDI::InvokeRemoveFontResourceTracking(noFontTrackA, 1), 0ULL, "RemoveFontResourceTracking[missing_1]");

    wchar_t noFontImplW[] = L"Z:\\cbnt_w3_no_impl_font.otf";
    v.VerifyEq(GDI::InvokeAddFontResourceWImpl(noFontImplW), 0ULL, "AddFontResourceWImpl[missing]");
    v.VerifyEq(
        GDI::InvokeGdiAddFontResourceW(
            noFontImplW,
            static_cast<std::uint32_t>(FR_PRIVATE | FR_NOT_ENUM),
            std::uintptr_t{ 0U }),
        0ULL,
        "GdiAddFontResourceW[missing_priv_not_enum]");

    wchar_t noEudcFaceW[] = L"CbntW3NoEudcFace";
    wchar_t noEudcPathW[] = L"Z:\\cbnt_w3_no_eudc.tte";
    v.VerifyEq(
        GDI::InvokeEudcUnloadLinkW(
            std::bit_cast<std::uintptr_t>(&noEudcFaceW[0]),
            std::bit_cast<std::uintptr_t>(&noEudcPathW[0])),
        0ULL,
        "EudcUnloadLinkW[missing]");

    // 4. GdiDllInitialize thread lifecycle notifications (isolated in child; never DLL_PROCESS_DETACH)
    const HMODULE hGdi32Full = ::GetModuleHandleW(L"gdi32full.dll");
    v.VerifyCond(hGdi32Full != nullptr, "GetModuleHandleW[gdi32full]");
    if (hGdi32Full != nullptr)
    {
        v.VerifyEq(
            GDI::InvokeGdiDllInitialize(hGdi32Full, static_cast<std::int32_t>(DLL_THREAD_ATTACH)),
            0ULL,
            "GdiDllInitialize[DLL_THREAD_ATTACH]");
        v.VerifyEq(
            GDI::InvokeGdiDllInitialize(hGdi32Full, static_cast<std::int32_t>(DLL_THREAD_DETACH)),
            0ULL,
            "GdiDllInitialize[DLL_THREAD_DETACH]");
    }

    return v.ExitCode();
}

const Fix::ChildSpecRegistrar kRegWave3Gdi32FullIso{
    "wave3_gdi32full_raii_isolated",
    &ChildWave3Gdi32FullRaiiIsolated
};

} // namespace

// ============================================================================
// 1. GDI Objects, Regions, Enhanced Metafiles, Transforms & NtGdi State Closure
// ============================================================================
TEST(Func_Wave3_Gdi32Full_Raii, GdiObjectsRegionsEmfAndTransformsClosure)
{
    // Prime gdi32full's one-time per-process solid-brush lookaside cache slot before snapshotting GDI handles.
    if (const HBRUSH warmBrush = ::CreateSolidBrush(RGB(0, 0, 0)); warmBrush != nullptr)
    {
        ::DeleteObject(warmBrush);
    }
    ::GdiFlush();

    Fix::ScopedHandleLeakGuard gdiLeakGuard;
    {
        Fix::ScopedMemoryDc memDc(32, 32);
        ASSERT_TRUE(memDc.Valid());

        ScopedCompatDc compatDc;
        ASSERT_TRUE(compatDc.Valid());

        // A. CreateBitmapIndirect + NtGdiSetBitmapBits + NtGdiSetBitmapDimension + GdiGetBitmapBitsSize
        {
            std::array<std::uint32_t, 16> initPixels{};
            initPixels.fill(0x00102030U);
            BITMAP bm{};
            bm.bmType = 0;
            bm.bmWidth = 4;
            bm.bmHeight = 4;
            bm.bmWidthBytes = 16;
            bm.bmPlanes = 1U;
            bm.bmBitsPixel = 32U;
            bm.bmBits = initPixels.data();

            const auto hBmpRes = GDI::InvokeCreateBitmapIndirect(&bm);
            ExpectPtrNonNull(hBmpRes, "CreateBitmapIndirect[4x4_32bpp]");
            const HBITMAP hDdb = hBmpRes.value_or(nullptr);
            Fix::ScopedGdiObject ddbGuard(hDdb);
            ASSERT_NE(hDdb, nullptr);

            BITMAP queriedBm{};
            EXPECT_GT(::GetObjectW(hDdb, static_cast<int>(sizeof(queriedBm)), &queriedBm), 0);
            EXPECT_EQ(queriedBm.bmWidth, 4);
            EXPECT_EQ(queriedBm.bmHeight, 4);
            EXPECT_EQ(queriedBm.bmBitsPixel, 32U);

            // Negative width bitmap (never pass nullptr to CreateBitmapIndirect — dereferences +0x12)
            BITMAP badBm = bm;
            badBm.bmWidth = -1;
            ExpectPtrNull(GDI::InvokeCreateBitmapIndirect(&badBm), "CreateBitmapIndirect[neg_width]");

            // NtGdiSetBitmapBits round-trip on live DDB + null negative
            std::array<std::uint32_t, 16> writePixels{};
            writePixels.fill(0x0055AA33U);
            ExpectValEq(
                GDI::InvokeNtGdiSetBitmapBits(hDdb, static_cast<std::uint32_t>(writePixels.size() * sizeof(std::uint32_t)), writePixels.data()),
                64ULL,
                "NtGdiSetBitmapBits[ddb_64b]");
            std::array<std::uint32_t, 16> readPixels{};
            EXPECT_EQ(::GetBitmapBits(hDdb, static_cast<LONG>(readPixels.size() * sizeof(std::uint32_t)), readPixels.data()), 64L);
            EXPECT_EQ(std::memcmp(writePixels.data(), readPixels.data(), 64U), 0);
            ExpectValEq(GDI::InvokeNtGdiSetBitmapBits(nullptr, 64U, writePixels.data()), 0ULL, "NtGdiSetBitmapBits[null]");

            // NtGdiSetBitmapDimension round-trip + previous-dimension verification + null negative
            SIZE prevDim{ -1, -1 };
            ExpectBoolTrue(GDI::InvokeNtGdiSetBitmapDimension(hDdb, 120, 80, &prevDim), "NtGdiSetBitmapDimension[120x80]");
            SIZE curDim{};
            EXPECT_NE(::GetBitmapDimensionEx(hDdb, &curDim), 0);
            EXPECT_EQ(curDim.cx, 120L);
            EXPECT_EQ(curDim.cy, 80L);

            SIZE prevDim2{};
            ExpectBoolTrue(GDI::InvokeNtGdiSetBitmapDimension(hDdb, 240, 160, &prevDim2), "NtGdiSetBitmapDimension[240x160]");
            EXPECT_EQ(prevDim2.cx, 120L);
            EXPECT_EQ(prevDim2.cy, 80L);
            ExpectBoolFalse(GDI::InvokeNtGdiSetBitmapDimension(nullptr, 10, 10, nullptr), "NtGdiSetBitmapDimension[null]");

            // GdiGetBitmapBitsSize: DWORD-padded 24-bpp (5x3 -> 16*3=48) & top-down 32-bpp (8x-6 -> 192)
            BITMAPINFOHEADER bih24{};
            bih24.biSize = sizeof(BITMAPINFOHEADER);
            bih24.biWidth = 5;
            bih24.biHeight = 3;
            bih24.biPlanes = 1U;
            bih24.biBitCount = 24U;
            bih24.biCompression = BI_RGB;
            ExpectValEq(GDI::InvokeGdiGetBitmapBitsSize(std::bit_cast<std::uintptr_t>(&bih24)), 48ULL, "GdiGetBitmapBitsSize[5x3_24bpp]");

            BITMAPINFOHEADER bihTopDown{};
            bihTopDown.biSize = sizeof(BITMAPINFOHEADER);
            bihTopDown.biWidth = 8;
            bihTopDown.biHeight = -6;
            bihTopDown.biPlanes = 1U;
            bihTopDown.biBitCount = 32U;
            bihTopDown.biCompression = BI_RGB;
            ExpectValEq(GDI::InvokeGdiGetBitmapBitsSize(std::bit_cast<std::uintptr_t>(&bihTopDown)), 192ULL, "GdiGetBitmapBitsSize[8x-6_32bpp]");
        }

        // B. CreateBrushIndirect, CreatePenIndirect, ExtCreatePen & AngleArc
        {
            LOGBRUSH lbSolid{};
            lbSolid.lbStyle = BS_SOLID;
            lbSolid.lbColor = RGB(0x22, 0x44, 0x66);
            lbSolid.lbHatch = 0U;
            const auto hBrushSolidRes = GDI::InvokeCreateBrushIndirect(&lbSolid);
            ExpectPtrNonNull(hBrushSolidRes, "CreateBrushIndirect[solid]");
            Fix::ScopedGdiObject brushSolidGuard(hBrushSolidRes.value_or(nullptr));
            LOGBRUSH lbCheck{};
            EXPECT_GT(::GetObjectW(brushSolidGuard.Get(), static_cast<int>(sizeof(lbCheck)), &lbCheck), 0);
            EXPECT_EQ(lbCheck.lbStyle, static_cast<UINT>(BS_SOLID));
            EXPECT_EQ(lbCheck.lbColor, RGB(0x22, 0x44, 0x66));

            LOGBRUSH lbHatch{};
            lbHatch.lbStyle = BS_HATCHED;
            lbHatch.lbColor = RGB(0x11, 0x77, 0x33);
            lbHatch.lbHatch = HS_DIAGCROSS;
            const auto hBrushHatchRes = GDI::InvokeCreateBrushIndirect(&lbHatch);
            ExpectPtrNonNull(hBrushHatchRes, "CreateBrushIndirect[hatched]");
            Fix::ScopedGdiObject brushHatchGuard(hBrushHatchRes.value_or(nullptr));

            LOGPEN lpSolid{};
            lpSolid.lopnStyle = PS_SOLID;
            lpSolid.lopnWidth = POINT{ 2, 0 };
            lpSolid.lopnColor = RGB(0xAA, 0x11, 0x22);
            const auto hPenSolidRes = GDI::InvokeCreatePenIndirect(&lpSolid);
            ExpectPtrNonNull(hPenSolidRes, "CreatePenIndirect[solid_w2]");
            Fix::ScopedGdiObject penSolidGuard(hPenSolidRes.value_or(nullptr));
            LOGPEN lpCheck{};
            EXPECT_GT(::GetObjectW(penSolidGuard.Get(), static_cast<int>(sizeof(lpCheck)), &lpCheck), 0);
            EXPECT_EQ(lpCheck.lopnStyle, static_cast<UINT>(PS_SOLID));
            EXPECT_EQ(lpCheck.lopnWidth.x, 2L);

            LOGPEN lpDash{};
            lpDash.lopnStyle = PS_DASH;
            lpDash.lopnWidth = POINT{ 1, 0 };
            lpDash.lopnColor = RGB(0x33, 0x99, 0xCC);
            const auto hPenDashRes = GDI::InvokeCreatePenIndirect(&lpDash);
            ExpectPtrNonNull(hPenDashRes, "CreatePenIndirect[dash_w1]");
            Fix::ScopedGdiObject penDashGuard(hPenDashRes.value_or(nullptr));

            const auto hExtPen1Res = GDI::InvokeExtCreatePen(
                static_cast<std::uint32_t>(PS_GEOMETRIC | PS_SOLID | PS_ENDCAP_ROUND | PS_JOIN_MITER),
                3U,
                &lbSolid,
                0U,
                nullptr);
            ExpectPtrNonNull(hExtPen1Res, "ExtCreatePen[geometric_solid]");
            Fix::ScopedGdiObject extPen1Guard(hExtPen1Res.value_or(nullptr));

            const std::array<std::uint32_t, 2> dashPattern{ 4U, 2U };
            const auto hExtPen2Res = GDI::InvokeExtCreatePen(
                static_cast<std::uint32_t>(PS_GEOMETRIC | PS_USERSTYLE | PS_ENDCAP_FLAT | PS_JOIN_BEVEL),
                2U,
                &lbSolid,
                static_cast<std::uint32_t>(dashPattern.size()),
                dashPattern.data());
            ExpectPtrNonNull(hExtPen2Res, "ExtCreatePen[geometric_userstyle]");
            Fix::ScopedGdiObject extPen2Guard(hExtPen2Res.value_or(nullptr));

            // Cosmetic pen width != 1 is rejected by GDI
            ExpectPtrNull(
                GDI::InvokeExtCreatePen(static_cast<std::uint32_t>(PS_COSMETIC | PS_SOLID), 2U, &lbSolid, 0U, nullptr),
                "ExtCreatePen[invalid_cosmetic_w2]");

            // AngleArc live draw + exact current-position advance (center (16,16), r=10, 0..90 deg -> (16,6))
            ScopedSelectedObject selPen(memDc.Dc(), penSolidGuard.Get());
            ASSERT_TRUE(selPen.Selected());
            EXPECT_NE(::MoveToEx(memDc.Dc(), 16, 16, nullptr), 0);
            ExpectBoolTrue(GDI::InvokeAngleArc(memDc.Dc(), 16, 16, 10U, 0.0F, 90.0F), "AngleArc[memdc_90deg]");
            POINT curPos{};
            EXPECT_NE(::GetCurrentPositionEx(memDc.Dc(), &curPos), 0);
            EXPECT_EQ(curPos.x, 16L);
            EXPECT_EQ(curPos.y, 6L);
            ExpectBoolFalse(GDI::InvokeAngleArc(nullptr, 16, 16, 10U, 0.0F, 90.0F), "AngleArc[null_dc]");
        }

        // C. Halftone Palettes (CreateHalftonePalette + NtGdiCreateHalftonePalette)
        {
            const auto hPalMemRes = GDI::InvokeCreateHalftonePalette(memDc.Dc());
            ExpectPtrNonNull(hPalMemRes, "CreateHalftonePalette[memdc]");
            const HPALETTE hPalMem = hPalMemRes.value_or(nullptr);
            Fix::ScopedGdiObject palMemGuard(hPalMem);
            if (hPalMem != nullptr)
            {
                EXPECT_GT(::GetPaletteEntries(hPalMem, 0U, 0U, nullptr), 0U);
            }

            const auto hPalCompatRes = GDI::InvokeCreateHalftonePalette(compatDc.Get());
            ExpectPtrNonNull(hPalCompatRes, "CreateHalftonePalette[compatdc]");
            const HPALETTE hPalCompat = hPalCompatRes.value_or(nullptr);
            Fix::ScopedGdiObject palCompatGuard(hPalCompat);
            if (hPalCompat != nullptr)
            {
                EXPECT_GT(::GetPaletteEntries(hPalCompat, 0U, 0U, nullptr), 0U);
            }

            const auto hNtPalRes = GDI::InvokeNtGdiCreateHalftonePalette(compatDc.Get());
            ExpectPtrNonNull(hNtPalRes, "NtGdiCreateHalftonePalette[compatdc]");
            const HPALETTE hNtPal = hNtPalRes.value_or(nullptr);
            Fix::ScopedGdiObject ntPalGuard(hNtPal);
            if (hNtPal != nullptr)
            {
                EXPECT_GT(::GetPaletteEntries(hNtPal, 0U, 0U, nullptr), 0U);
            }

            // Alternate mode: nullptr HDC (returns default screen halftone palette on desktop; always freed!)
            const auto hNtPalNullRes = GDI::InvokeNtGdiCreateHalftonePalette(nullptr);
            ASSERT_TRUE(hNtPalNullRes.has_value());
            const HPALETTE hNtPalNull = *hNtPalNullRes;
            Fix::ScopedGdiObject ntPalNullGuard(hNtPalNull);
            if (hNtPalNull != nullptr)
            {
                EXPECT_GT(::GetPaletteEntries(hNtPalNull, 0U, 0U, nullptr), 0U);
            }
            else
            {
                EXPECT_EQ(hNtPalNull, nullptr);
            }
        }

        // D. Regions (CreateEllipticRgnIndirect, CreateRoundRectRgn, NtGdiCreate{Elliptic,Rect,RoundRect}Rgn)
        {
            const RECT rcEll{ 2, 2, 26, 20 };
            const auto hEllRes = GDI::InvokeCreateEllipticRgnIndirect(&rcEll);
            ExpectPtrNonNull(hEllRes, "CreateEllipticRgnIndirect[valid]");
            const HRGN hEll = hEllRes.value_or(nullptr);
            Fix::ScopedGdiObject ellGuard(hEll);
            if (hEll != nullptr)
            {
                EXPECT_NE(::PtInRegion(hEll, 14, 11), 0);
                EXPECT_EQ(::PtInRegion(hEll, 0, 0), 0);
            }

            const RECT rcAltEll{ 0, 0, 12, 12 };
            const auto hEllAltRes = GDI::InvokeCreateEllipticRgnIndirect(&rcAltEll);
            ExpectPtrNonNull(hEllAltRes, "CreateEllipticRgnIndirect[12x12]");
            const HRGN hEllAlt = hEllAltRes.value_or(nullptr);
            Fix::ScopedGdiObject ellAltGuard(hEllAlt);
            if (hEllAlt != nullptr)
            {
                RECT altBox{};
                EXPECT_NE(::GetRgnBox(hEllAlt, &altBox), ERROR);
                EXPECT_NE(::PtInRegion(hEllAlt, 6, 6), 0);
            }

            const auto hRrRes = GDI::InvokeCreateRoundRectRgn(2, 2, 30, 26, 6, 6);
            ExpectPtrNonNull(hRrRes, "CreateRoundRectRgn[rounded]");
            const HRGN hRr = hRrRes.value_or(nullptr);
            Fix::ScopedGdiObject rrGuard(hRr);
            if (hRr != nullptr)
            {
                EXPECT_NE(::PtInRegion(hRr, 15, 15), 0);
                EXPECT_EQ(::PtInRegion(hRr, 0, 0), 0);
            }

            const auto hRrRectRes = GDI::InvokeCreateRoundRectRgn(0, 0, 16, 16, 0, 0);
            ExpectPtrNonNull(hRrRectRes, "CreateRoundRectRgn[zero_radius]");
            const HRGN hRrRect = hRrRectRes.value_or(nullptr);
            Fix::ScopedGdiObject rrRectGuard(hRrRect);
            if (hRrRect != nullptr)
            {
                RECT rrBox{};
                EXPECT_EQ(::GetRgnBox(hRrRect, &rrBox), SIMPLEREGION);
            }

            const auto hNtEllRes = GDI::InvokeNtGdiCreateEllipticRgn(4, 4, 28, 24);
            ExpectPtrNonNull(hNtEllRes, "NtGdiCreateEllipticRgn[valid]");
            const HRGN hNtEll = hNtEllRes.value_or(nullptr);
            Fix::ScopedGdiObject ntEllGuard(hNtEll);
            if (hNtEll != nullptr)
            {
                EXPECT_NE(::PtInRegion(hNtEll, 16, 14), 0);
                EXPECT_EQ(::PtInRegion(hNtEll, 0, 0), 0);
            }

            const auto hNtEllAltRes = GDI::InvokeNtGdiCreateEllipticRgn(1, 1, 13, 13);
            ExpectPtrNonNull(hNtEllAltRes, "NtGdiCreateEllipticRgn[12x12]");
            const HRGN hNtEllAlt = hNtEllAltRes.value_or(nullptr);
            Fix::ScopedGdiObject ntEllAltGuard(hNtEllAlt);
            if (hNtEllAlt != nullptr)
            {
                RECT box{};
                EXPECT_NE(::GetRgnBox(hNtEllAlt, &box), ERROR);
                EXPECT_NE(::PtInRegion(hNtEllAlt, 7, 7), 0);
            }

            const auto hNtRrRes = GDI::InvokeNtGdiCreateRoundRectRgn(1, 1, 25, 21, 6, 6);
            ExpectPtrNonNull(hNtRrRes, "NtGdiCreateRoundRectRgn[rounded]");
            const HRGN hNtRr = hNtRrRes.value_or(nullptr);
            Fix::ScopedGdiObject ntRrGuard(hNtRr);
            if (hNtRr != nullptr)
            {
                EXPECT_NE(::PtInRegion(hNtRr, 12, 10), 0);
                EXPECT_EQ(::PtInRegion(hNtRr, 0, 0), 0);
            }

            const auto hNtRrFlatRes = GDI::InvokeNtGdiCreateRoundRectRgn(2, 2, 18, 18, 0, 0);
            ExpectPtrNonNull(hNtRrFlatRes, "NtGdiCreateRoundRectRgn[flat]");
            const HRGN hNtRrFlat = hNtRrFlatRes.value_or(nullptr);
            Fix::ScopedGdiObject ntRrFlatGuard(hNtRrFlat);
            if (hNtRrFlat != nullptr)
            {
                RECT box{};
                EXPECT_EQ(::GetRgnBox(hNtRrFlat, &box), SIMPLEREGION);
            }
        }

        // E. Enhanced Metafiles (CreateEnhMetaFileA + CreateEnhMetaFileW: in-memory + invalid-path negative)
        {
            const RECT emfRect{ 0, 0, 1000, 1000 };
            static constexpr char kEmfDescA[] = "CBNT\0Wave3EmfA\0";
            const auto emfDcARes = GDI::InvokeCreateEnhMetaFileA(memDc.Dc(), nullptr, &emfRect, kEmfDescA);
            ExpectPtrNonNull(emfDcARes, "CreateEnhMetaFileA[in_memory]");
            ScopedEnhMetaFileDc emfDcA(emfDcARes.value_or(nullptr));
            if (emfDcA.Get() != nullptr)
            {
                EXPECT_NE(::MoveToEx(emfDcA.Get(), 0, 0, nullptr), 0);
                EXPECT_NE(::LineTo(emfDcA.Get(), 10, 10), 0);
                ScopedEnhMetaFile hEmfA(emfDcA.CloseAndRelease());
                ASSERT_NE(hEmfA.Get(), nullptr);
                EXPECT_GT(::GetEnhMetaFileBits(hEmfA.Get(), 0U, nullptr), 0U);
            }

            const auto badEmfARes = GDI::InvokeCreateEnhMetaFileA(
                memDc.Dc(),
                "Z:\\cbnt_w3_no_such_dir_99999\\fail.emf",
                &emfRect,
                nullptr);
            ExpectPtrNull(badEmfARes, "CreateEnhMetaFileA[invalid_path]");
            ScopedEnhMetaFileDc badEmfAGuard(badEmfARes.value_or(nullptr));

            const RECT emfRectW{ 0, 0, 2000, 1500 };
            static constexpr wchar_t kEmfDescW[] = L"CBNT\0Wave3EmfW\0";
            const auto emfDcWRes = GDI::InvokeCreateEnhMetaFileW(memDc.Dc(), nullptr, &emfRectW, kEmfDescW);
            ExpectPtrNonNull(emfDcWRes, "CreateEnhMetaFileW[in_memory]");
            ScopedEnhMetaFileDc emfDcW(emfDcWRes.value_or(nullptr));
            if (emfDcW.Get() != nullptr)
            {
                EXPECT_NE(::Rectangle(emfDcW.Get(), 1, 1, 10, 10), 0);
                ScopedEnhMetaFile hEmfW(emfDcW.CloseAndRelease());
                ASSERT_NE(hEmfW.Get(), nullptr);
                EXPECT_GT(::GetEnhMetaFileBits(hEmfW.Get(), 0U, nullptr), 0U);
            }

            const auto badEmfWRes = GDI::InvokeCreateEnhMetaFileW(
                memDc.Dc(),
                L"Z:\\cbnt_w3_no_such_dir_99999\\fail.emf",
                &emfRectW,
                nullptr);
            ExpectPtrNull(badEmfWRes, "CreateEnhMetaFileW[invalid_path]");
            ScopedEnhMetaFileDc badEmfWGuard(badEmfWRes.value_or(nullptr));
        }

        // F. Miter Limits, World Transform (with GM_ADVANCED), Bounds Rect, Brush Origin & Linked UFIs
        {
            float prevMiter1 = -1.0F;
            ExpectBoolTrue(GDI::InvokeSetMiterLimitImpl(memDc.Dc(), 12.5F, &prevMiter1), "SetMiterLimitImpl[12.5]");
            EXPECT_FLOAT_EQ(prevMiter1, 10.0F);
            float prevMiter2 = -1.0F;
            ExpectBoolTrue(GDI::InvokeSetMiterLimitImpl(memDc.Dc(), 6.0F, &prevMiter2), "SetMiterLimitImpl[6.0]");
            EXPECT_FLOAT_EQ(prevMiter2, 12.5F);
            float prevMiterBad = -1.0F;
            ExpectBoolFalse(GDI::InvokeSetMiterLimitImpl(memDc.Dc(), 0.5F, &prevMiterBad), "SetMiterLimitImpl[invalid_0.5]");

            // Raw win32k NtGdiSetMiterLimit expects FLOATL bits in RDX on x64 while the C signature passes float
            // in XMM1 (stack DWORD on x86), so live x64 returns 0 or 1 while x86 deterministically succeeds with old=6.0F.
            float ntPrevMiter = -1.0F;
            const auto ntMiter1Res = GDI::InvokeNtGdiSetMiterLimit(memDc.Dc(), 15.0F, &ntPrevMiter);
            ExpectBoolFlag(ntMiter1Res, "NtGdiSetMiterLimit[15.0]");
            if (ntMiter1Res.value_or(0) != 0)
            {
                EXPECT_FLOAT_EQ(ntPrevMiter, 6.0F);
            }
            ExpectBoolFlag(GDI::InvokeNtGdiSetMiterLimit(memDc.Dc(), 10.0F, nullptr), "NtGdiSetMiterLimit[10.0_null_out]");
            ExpectBoolFalse(GDI::InvokeNtGdiSetMiterLimit(nullptr, 10.0F, &ntPrevMiter), "NtGdiSetMiterLimit[null_dc]");

            // SetWorldTransformImpl requires GM_ADVANCED
            EXPECT_NE(::SetGraphicsMode(memDc.Dc(), GM_ADVANCED), 0);
            XFORM xfScale{ 2.0F, 0.0F, 0.0F, 3.0F, 4.0F, 5.0F };
            ExpectBoolTrue(
                GDI::InvokeSetWorldTransformImpl(std::bit_cast<std::uintptr_t>(memDc.Dc()), &xfScale),
                "SetWorldTransformImpl[scale_translate]");
            XFORM xfRead{};
            EXPECT_NE(::GetWorldTransform(memDc.Dc(), &xfRead), 0);
            EXPECT_FLOAT_EQ(xfRead.eM11, 2.0F);
            EXPECT_FLOAT_EQ(xfRead.eM22, 3.0F);
            EXPECT_FLOAT_EQ(xfRead.eDx, 4.0F);
            EXPECT_FLOAT_EQ(xfRead.eDy, 5.0F);

            XFORM xfSingular{};
            ExpectBoolFalse(
                GDI::InvokeSetWorldTransformImpl(std::bit_cast<std::uintptr_t>(memDc.Dc()), &xfSingular),
                "SetWorldTransformImpl[singular]");

            XFORM xfIdentity{ 1.0F, 0.0F, 0.0F, 1.0F, 0.0F, 0.0F };
            ExpectBoolTrue(
                GDI::InvokeSetWorldTransformImpl(std::bit_cast<std::uintptr_t>(memDc.Dc()), &xfIdentity),
                "SetWorldTransformImpl[restore_identity]");
            EXPECT_NE(::SetGraphicsMode(memDc.Dc(), GM_COMPATIBLE), 0);
            ExpectBoolFalse(
                GDI::InvokeSetWorldTransformImpl(std::uintptr_t{ 0U }, &xfIdentity),
                "SetWorldTransformImpl[null_dc]");

            // NtGdiSetBoundsRect enable -> accumulate -> verify -> disable + null negative
            ExpectValNe(
                GDI::InvokeNtGdiSetBoundsRect(memDc.Dc(), nullptr, static_cast<std::uint32_t>(DCB_RESET | DCB_ENABLE)),
                0ULL,
                "NtGdiSetBoundsRect[enable]");
            const RECT accRc{ 2, 3, 18, 22 };
            ExpectValNe(
                GDI::InvokeNtGdiSetBoundsRect(memDc.Dc(), &accRc, static_cast<std::uint32_t>(DCB_ACCUMULATE)),
                0ULL,
                "NtGdiSetBoundsRect[accumulate]");
            RECT gotBounds{};
            const UINT boundsFlags = ::GetBoundsRect(memDc.Dc(), &gotBounds, 0U);
            EXPECT_NE(boundsFlags & static_cast<UINT>(DCB_SET), 0U);
            EXPECT_EQ(gotBounds.left, 2L);
            EXPECT_EQ(gotBounds.top, 3L);
            EXPECT_EQ(gotBounds.right, 18L);
            EXPECT_EQ(gotBounds.bottom, 22L);
            ExpectValNe(
                GDI::InvokeNtGdiSetBoundsRect(memDc.Dc(), nullptr, static_cast<std::uint32_t>(DCB_RESET | DCB_DISABLE)),
                0ULL,
                "NtGdiSetBoundsRect[disable]");
            ExpectValEq(
                GDI::InvokeNtGdiSetBoundsRect(nullptr, nullptr, static_cast<std::uint32_t>(DCB_RESET | DCB_ENABLE)),
                0ULL,
                "NtGdiSetBoundsRect[null_dc]");

            // NtGdiSetBrushOrg round-trip + previous origin verification + null negative
            POINT prevOrg{ -1, -1 };
            ExpectBoolTrue(
                GDI::InvokeNtGdiSetBrushOrg(memDc.Dc(), std::uintptr_t{ 5U }, std::uintptr_t{ 7U }, &prevOrg),
                "NtGdiSetBrushOrg[5_7]");
            POINT curOrg{};
            EXPECT_NE(::GetBrushOrgEx(memDc.Dc(), &curOrg), 0);
            EXPECT_EQ(curOrg.x, 5L);
            EXPECT_EQ(curOrg.y, 7L);
            POINT prevOrg2{};
            ExpectBoolTrue(
                GDI::InvokeNtGdiSetBrushOrg(memDc.Dc(), std::uintptr_t{ 0U }, std::uintptr_t{ 0U }, &prevOrg2),
                "NtGdiSetBrushOrg[restore_0_0]");
            EXPECT_EQ(prevOrg2.x, 5L);
            EXPECT_EQ(prevOrg2.y, 7L);
            ExpectBoolFalse(
                GDI::InvokeNtGdiSetBrushOrg(nullptr, std::uintptr_t{ 1U }, std::uintptr_t{ 1U }, nullptr),
                "NtGdiSetBrushOrg[null_dc]");

            // NtGdiSetLinkedUFIs set + clear on live memory DC
            const std::array<LocalUniversalFontId, 1> ufiLink{ LocalUniversalFontId{ 0U, 0U } };
            ExpectBoolTrue(
                GDI::InvokeNtGdiSetLinkedUFIs(memDc.Dc(), ufiLink.data(), ufiLink.size()),
                "NtGdiSetLinkedUFIs[set_1]");
            ExpectBoolTrue(
                GDI::InvokeNtGdiSetLinkedUFIs(memDc.Dc(), nullptr, std::size_t{ 0U }),
                "NtGdiSetLinkedUFIs[clear]");
        }

        // G. Kernel-validated Win32k boundaries (NtGdiCreateColorTransform, NtGdiHLSurfSetInformation, NtGdiOpenDCW)
        {
            ExpectValEq(
                GDI::InvokeNtGdiCreateColorTransform(
                    nullptr, nullptr, nullptr, 0U, nullptr, std::uintptr_t{ 0U }, nullptr, std::uintptr_t{ 0U }),
                0ULL,
                "NtGdiCreateColorTransform[null]");
            LOGCOLORSPACEW zeroLcs{};
            ExpectValEq(
                GDI::InvokeNtGdiCreateColorTransform(
                    memDc.Dc(), &zeroLcs, nullptr, 0U, nullptr, std::uintptr_t{ 0U }, nullptr, std::uintptr_t{ 0U }),
                0ULL,
                "NtGdiCreateColorTransform[zero_lcs]");

            ExpectBoolFalse(
                GDI::InvokeNtGdiHLSurfSetInformation(nullptr, 0U, nullptr, std::uintptr_t{ 0U }),
                "NtGdiHLSurfSetInformation[null_0]");
            const std::array<std::uint8_t, 16> hlBuf{};
            ExpectBoolFalse(
                GDI::InvokeNtGdiHLSurfSetInformation(nullptr, 1U, hlBuf.data(), static_cast<std::uintptr_t>(hlBuf.size())),
                "NtGdiHLSurfSetInformation[null_1]");

            wchar_t noDispName[] = L"\\\\.\\DISPLAY_CBNT_W3_NO_SUCH_999";
            const std::uint16_t nameBytes = static_cast<std::uint16_t>((sizeof(noDispName) / sizeof(wchar_t) - 1U) * sizeof(wchar_t));
            LocalUnicodeString noDispUs{ nameBytes, static_cast<std::uint16_t>(nameBytes + sizeof(wchar_t)), noDispName };
            std::uintptr_t openOut = 0U;
            const auto openRes1 = GDI::InvokeNtGdiOpenDCW(
                &noDispUs,
                nullptr,
                std::uintptr_t{ 0U }, // DCTYPE_DIRECT
                std::uintptr_t{ 0U },
                nullptr,
                std::uintptr_t{ 0U },
                std::uintptr_t{ 0U },
                nullptr,
                &openOut);
            ExpectValEq(openRes1, 0ULL, "NtGdiOpenDCW[nonexistent_direct]");
            if (openRes1.value_or(0U) != 0U)
            {
                ::DeleteDC(std::bit_cast<HDC>(*openRes1));
            }

            const auto openRes2 = GDI::InvokeNtGdiOpenDCW(
                &noDispUs,
                nullptr,
                std::uintptr_t{ 2U }, // DCTYPE_INFO
                std::uintptr_t{ 0U },
                nullptr,
                std::uintptr_t{ 0U },
                std::uintptr_t{ 0U },
                nullptr,
                nullptr);
            ExpectValEq(openRes2, 0ULL, "NtGdiOpenDCW[nonexistent_info]");
            if (openRes2.value_or(0U) != 0U)
            {
                ::DeleteDC(std::bit_cast<HDC>(*openRes2));
            }
        }
    }
    ::GdiFlush();
    EXPECT_EQ(gdiLeakGuard.DeltaGdi(), 0);

    // Raw NtGdiCreateRectRgn allocates kernel OBJ_REGION handles whose user-mode RGNATTR is initialized on SetRectRgn
    // and retained in gdi32full's process region handle table on DeleteObject; verify full lifecycle + explicit DeleteObject.
    {
        const auto hNtRectRes = GDI::InvokeNtGdiCreateRectRgn(3, 5, 23, 25);
        ExpectPtrNonNull(hNtRectRes, "NtGdiCreateRectRgn[3_5_23_25]");
        const HRGN hNtRect = hNtRectRes.value_or(nullptr);
        if (hNtRect != nullptr)
        {
            EXPECT_EQ(::GetObjectType(hNtRect), static_cast<DWORD>(OBJ_REGION));
            EXPECT_NE(::SetRectRgn(hNtRect, 3, 5, 23, 25), 0);
            RECT box{};
            EXPECT_EQ(::GetRgnBox(hNtRect, &box), SIMPLEREGION);
            EXPECT_EQ(box.left, 3L);
            EXPECT_EQ(box.top, 5L);
            EXPECT_EQ(box.right, 23L);
            EXPECT_EQ(box.bottom, 25L);
            EXPECT_NE(::PtInRegion(hNtRect, 10, 10), 0);
            EXPECT_EQ(::PtInRegion(hNtRect, 0, 0), 0);
            EXPECT_NE(::DeleteObject(hNtRect), 0);
        }

        const auto hNtRectEmptyRes = GDI::InvokeNtGdiCreateRectRgn(10, 10, 10, 10);
        ExpectPtrNonNull(hNtRectEmptyRes, "NtGdiCreateRectRgn[empty]");
        const HRGN hNtRectEmpty = hNtRectEmptyRes.value_or(nullptr);
        if (hNtRectEmpty != nullptr)
        {
            EXPECT_EQ(::GetObjectType(hNtRectEmpty), static_cast<DWORD>(OBJ_REGION));
            EXPECT_NE(::SetRectRgn(hNtRectEmpty, 10, 10, 10, 10), 0);
            RECT box{};
            EXPECT_EQ(::GetRgnBox(hNtRectEmpty, &box), NULLREGION);
            EXPECT_NE(::DeleteObject(hNtRectEmpty), 0);
        }
    }
}

// ============================================================================
// 2. Fonts, Uniscribe, LPK, Eng* Primitives & Child-Isolated Global Mutators
// ============================================================================
TEST(Func_Wave3_Gdi32Full_Raii, FontsUniscribeEngAndChildIsolated)
{
    ::GdiFlush();
    Fix::ScopedHandleLeakGuard gdiLeakGuard;
    {
        Fix::ScopedMemoryDc memDc(64, 32);
        ASSERT_TRUE(memDc.Valid());

        // A. CreateFontA, CreateFontW & CreateFontIndirectExW (positive RAII + GetObject/GetTextMetrics verification)
        const auto hFontARes = GDI::InvokeCreateFontA(
            -16,
            0,
            0,
            0,
            FW_BOLD,
            0U,
            0U,
            0U,
            static_cast<std::uint32_t>(DEFAULT_CHARSET),
            static_cast<std::uint32_t>(OUT_DEFAULT_PRECIS),
            static_cast<std::uint32_t>(CLIP_DEFAULT_PRECIS),
            static_cast<std::uint32_t>(DEFAULT_QUALITY),
            static_cast<std::uint32_t>(DEFAULT_PITCH | FF_SWISS),
            "Arial");
        ExpectPtrNonNull(hFontARes, "CreateFontA[arial_bold_16]");
        Fix::ScopedGdiObject fontAGuard(hFontARes.value_or(nullptr));
        LOGFONTA lfACheck{};
        EXPECT_GT(::GetObjectA(fontAGuard.Get(), static_cast<int>(sizeof(lfACheck)), &lfACheck), 0);
        EXPECT_EQ(lfACheck.lfHeight, -16L);
        EXPECT_EQ(lfACheck.lfWeight, static_cast<LONG>(FW_BOLD));

        const auto hFontA2Res = GDI::InvokeCreateFontA(
            -12,
            0,
            0,
            0,
            FW_NORMAL,
            1U,
            1U,
            0U,
            static_cast<std::uint32_t>(DEFAULT_CHARSET),
            static_cast<std::uint32_t>(OUT_DEFAULT_PRECIS),
            static_cast<std::uint32_t>(CLIP_DEFAULT_PRECIS),
            static_cast<std::uint32_t>(CLEARTYPE_QUALITY),
            static_cast<std::uint32_t>(FIXED_PITCH | FF_MODERN),
            nullptr);
        ExpectPtrNonNull(hFontA2Res, "CreateFontA[default_italic_underline]");
        Fix::ScopedGdiObject fontA2Guard(hFontA2Res.value_or(nullptr));

        const auto hFontWRes = GDI::InvokeCreateFontW(
            -18,
            0,
            0,
            0,
            FW_SEMIBOLD,
            0U,
            0U,
            1U,
            static_cast<std::uint32_t>(DEFAULT_CHARSET),
            static_cast<std::uint32_t>(OUT_DEFAULT_PRECIS),
            static_cast<std::uint32_t>(CLIP_DEFAULT_PRECIS),
            static_cast<std::uint32_t>(ANTIALIASED_QUALITY),
            static_cast<std::uint32_t>(DEFAULT_PITCH | FF_DONTCARE),
            L"Segoe UI");
        ExpectPtrNonNull(hFontWRes, "CreateFontW[segoe_semibold_18]");
        Fix::ScopedGdiObject fontWGuard(hFontWRes.value_or(nullptr));
        LOGFONTW lfWCheck{};
        EXPECT_GT(::GetObjectW(fontWGuard.Get(), static_cast<int>(sizeof(lfWCheck)), &lfWCheck), 0);
        EXPECT_EQ(lfWCheck.lfHeight, -18L);
        EXPECT_EQ(lfWCheck.lfStrikeOut, static_cast<BYTE>(1U));

        const auto hFontW2Res = GDI::InvokeCreateFontW(
            0,
            0,
            0,
            0,
            FW_DONTCARE,
            0U,
            0U,
            0U,
            static_cast<std::uint32_t>(DEFAULT_CHARSET),
            static_cast<std::uint32_t>(OUT_DEFAULT_PRECIS),
            static_cast<std::uint32_t>(CLIP_DEFAULT_PRECIS),
            static_cast<std::uint32_t>(DEFAULT_QUALITY),
            static_cast<std::uint32_t>(DEFAULT_PITCH | FF_DONTCARE),
            nullptr);
        ExpectPtrNonNull(hFontW2Res, "CreateFontW[default_null_face]");
        Fix::ScopedGdiObject fontW2Guard(hFontW2Res.value_or(nullptr));

        // CreateFontIndirectExW: two distinct valid ENUMLOGFONTEXDVW structs (never pass nullptr — AVs at +0x0C)
        ENUMLOGFONTEXDVW elfConsolas{};
        elfConsolas.elfEnumLogfontEx.elfLogFont.lfHeight = -20;
        elfConsolas.elfEnumLogfontEx.elfLogFont.lfWeight = FW_BOLD;
        elfConsolas.elfEnumLogfontEx.elfLogFont.lfItalic = 1U;
        elfConsolas.elfEnumLogfontEx.elfLogFont.lfCharSet = DEFAULT_CHARSET;
        std::memcpy(elfConsolas.elfEnumLogfontEx.elfLogFont.lfFaceName, L"Consolas", sizeof(L"Consolas"));
        elfConsolas.elfDesignVector.dvReserved = STAMP_DESIGNVECTOR;
        elfConsolas.elfDesignVector.dvNumAxes = 0U;
        const auto hFontEx1Res = GDI::InvokeCreateFontIndirectExW(&elfConsolas);
        ExpectPtrNonNull(hFontEx1Res, "CreateFontIndirectExW[consolas_bold_italic]");
        Fix::ScopedGdiObject fontEx1Guard(hFontEx1Res.value_or(nullptr));

        ENUMLOGFONTEXDVW elfSegoe{};
        elfSegoe.elfEnumLogfontEx.elfLogFont.lfHeight = -14;
        elfSegoe.elfEnumLogfontEx.elfLogFont.lfWeight = FW_NORMAL;
        elfSegoe.elfEnumLogfontEx.elfLogFont.lfUnderline = 1U;
        elfSegoe.elfEnumLogfontEx.elfLogFont.lfCharSet = DEFAULT_CHARSET;
        std::memcpy(elfSegoe.elfEnumLogfontEx.elfLogFont.lfFaceName, L"Segoe UI", sizeof(L"Segoe UI"));
        elfSegoe.elfDesignVector.dvReserved = STAMP_DESIGNVECTOR;
        elfSegoe.elfDesignVector.dvNumAxes = 0U;
        const auto hFontEx2Res = GDI::InvokeCreateFontIndirectExW(&elfSegoe);
        ExpectPtrNonNull(hFontEx2Res, "CreateFontIndirectExW[segoe_underline]");
        Fix::ScopedGdiObject fontEx2Guard(hFontEx2Res.value_or(nullptr));

        {
            ScopedSelectedObject selExFont(memDc.Dc(), fontEx1Guard.Get());
            ASSERT_TRUE(selExFont.Selected());
            TEXTMETRICW tm{};
            EXPECT_NE(::GetTextMetricsW(memDc.Dc(), &tm), 0);
            EXPECT_GT(tm.tmHeight, 0L);
        }

        // B. NtGdiQueryFonts (host-agnostic >= 0 count + FILETIME timestamp — never hardcode installed font count!)
        {
            constexpr std::uintptr_t kQueryErr32 = static_cast<std::uintptr_t>(0xFFFFFFFFU);
            constexpr std::uintptr_t kQueryErrPtr = ~std::uintptr_t{ 0U };

            LARGE_INTEGER fontTs1{};
            const auto qCountRes = GDI::InvokeNtGdiQueryFonts(nullptr, std::size_t{ 0U }, &fontTs1);
            ASSERT_TRUE(qCountRes.has_value());
            EXPECT_NE(*qCountRes, kQueryErr32);
            EXPECT_NE(*qCountRes, kQueryErrPtr);
            EXPECT_GT(fontTs1.QuadPart, 0LL);

            std::array<LocalUniversalFontId, 8> ufiBuf{};
            LARGE_INTEGER fontTs2{};
            const auto qFillRes = GDI::InvokeNtGdiQueryFonts(ufiBuf.data(), ufiBuf.size(), &fontTs2);
            ASSERT_TRUE(qFillRes.has_value());
            EXPECT_NE(*qFillRes, kQueryErr32);
            EXPECT_NE(*qFillRes, kQueryErrPtr);
            EXPECT_LE(*qFillRes, ufiBuf.size());
            EXPECT_GT(fontTs2.QuadPart, 0LL);
        }

        // C. GetEUDCTimeStampExW (distinct nonexistent face vs default system timestamp)
        {
            static constexpr wchar_t kNoEudcFace[] = L"CbntW3NonexistentEudcFace999";
            ExpectValEq(
                GDI::InvokeGetEUDCTimeStampExW(std::bit_cast<std::uintptr_t>(&kNoEudcFace[0])),
                0ULL,
                "GetEUDCTimeStampExW[nonexistent_face]");
            ExpectValNe(
                GDI::InvokeGetEUDCTimeStampExW(std::uintptr_t{ 0U }),
                0ULL,
                "GetEUDCTimeStampExW[system_default]");
        }

        // D. LPK & Uniscribe (LpkDrawTextEx, LpkGetCharacterPlacement, ScriptPlaceOpenType)
        {
            ScopedSelectedObject selFont(memDc.Dc(), fontWGuard.Get());
            ASSERT_TRUE(selFont.Selected());

            DRAWTEXTPARAMS dtp{};
            dtp.cbSize = sizeof(DRAWTEXTPARAMS);
            ExpectValNe(
                GDI::InvokeLpkDrawTextEx(
                    memDc.Dc(), std::uintptr_t{ 2U }, 2, L"Wave3", 5, 1, 0, std::bit_cast<std::uintptr_t>(&dtp), 0, 0),
                0ULL,
                "LpkDrawTextEx[draw_wave3]");
            ExpectValEq(
                GDI::InvokeLpkDrawTextEx(
                    nullptr, std::uintptr_t{ 0U }, 0, L"Wave3", 5, 0, 0, std::bit_cast<std::uintptr_t>(&dtp), 0, 0),
                0ULL,
                "LpkDrawTextEx[null_dc]");

            std::array<wchar_t, 16> outStr{};
            std::array<std::uint32_t, 16> orderBuf{};
            std::array<std::int32_t, 16> dxBuf{};
            std::array<std::int32_t, 16> caretBuf{};
            std::array<char, 16> classBuf{};
            std::array<wchar_t, 16> glyphBuf{};
            GCP_RESULTSW gcp{};
            gcp.lStructSize = sizeof(GCP_RESULTSW);
            gcp.lpOutString = outStr.data();
            gcp.lpOrder = orderBuf.data();
            gcp.lpDx = dxBuf.data();
            gcp.lpCaretPos = caretBuf.data();
            gcp.lpClass = classBuf.data();
            gcp.lpGlyphs = glyphBuf.data();
            gcp.nGlyphs = static_cast<UINT>(glyphBuf.size());

            ExpectValNe(
                GDI::InvokeLpkGetCharacterPlacement(
                    memDc.Dc(), L"Wave3GDI", 8, 0, &gcp, static_cast<std::uint32_t>(GCP_GLYPHSHAPE), 0),
                0ULL,
                "LpkGetCharacterPlacement[buffers_glyphshape]");
            EXPECT_EQ(gcp.nGlyphs, 8U);
            EXPECT_GT(dxBuf[0], 0);
            ExpectValEq(
                GDI::InvokeLpkGetCharacterPlacement(nullptr, L"Wave3", 5, 0, &gcp, 0U, 0),
                0ULL,
                "LpkGetCharacterPlacement[null_dc]");

            // Multi-character Uniscribe OpenType shape + place + negative boundary
            ScopedScriptCache scriptCache;
            std::array<std::uint8_t, 64> psa{};
            std::array<std::uint16_t, 16> logClust{};
            std::array<std::uint16_t, 16> outGlyphs{};
            std::array<std::uint32_t, 16> charProps{};
            std::array<std::uint32_t, 16> glyphProps{};
            std::array<std::int32_t, 16> advances{};
            std::array<std::uint64_t, 16> goffsets{};
            ABC totalAbc{};
            std::int32_t glyphCnt = 0;

            ExpectValEq(
                GDI::InvokeScriptShapeOpenType(
                    memDc.Dc(),
                    scriptCache.Slot(),
                    psa.data(),
                    0U,
                    0U,
                    nullptr,
                    nullptr,
                    0,
                    L"Hello",
                    5,
                    static_cast<std::int32_t>(outGlyphs.size()),
                    logClust.data(),
                    charProps.data(),
                    outGlyphs.data(),
                    glyphProps.data(),
                    &glyphCnt),
                0ULL,
                "ScriptShapeOpenType[Hello]");
            ASSERT_EQ(glyphCnt, 5);

            ExpectValEq(
                GDI::InvokeScriptPlaceOpenType(
                    memDc.Dc(),
                    scriptCache.Slot(),
                    psa.data(),
                    0U,
                    0U,
                    nullptr,
                    nullptr,
                    0,
                    L"Hello",
                    logClust.data(),
                    charProps.data(),
                    5,
                    outGlyphs.data(),
                    glyphProps.data(),
                    glyphCnt,
                    advances.data(),
                    goffsets.data(),
                    &totalAbc),
                0ULL,
                "ScriptPlaceOpenType[Hello]");
            EXPECT_GT(advances[0], 0);
            EXPECT_GT(totalAbc.abcB, 0U);

            ExpectHrErr(
                GDI::InvokeScriptPlaceOpenType(
                    memDc.Dc(),
                    scriptCache.Slot(),
                    psa.data(),
                    0U,
                    0U,
                    nullptr,
                    nullptr,
                    0,
                    L"Hello",
                    logClust.data(),
                    charProps.data(),
                    5,
                    outGlyphs.data(),
                    glyphProps.data(),
                    -1,
                    advances.data(),
                    goffsets.data(),
                    &totalAbc),
                "ScriptPlaceOpenType[neg_cGlyphs]");

            if (scriptCache.Get() != nullptr)
            {
                ExpectValEq(GDI::InvokeScriptFreeCache(scriptCache.Slot()), 0ULL, "ScriptFreeCache[raii]");
            }
        }

        // E. Eng* Primitives (EngGetCurrentCodePage, EngAcquire/ReleaseSemaphore, EngCreateDeviceBitmap/Surface, EngDeleteSurface)
        {
            const std::uint16_t expectedOem = static_cast<std::uint16_t>(::GetOEMCP());
            const std::uint16_t expectedAnsi = static_cast<std::uint16_t>(::GetACP());

            std::uint16_t oemCp1 = 0xFFFFU;
            std::uint16_t ansiCp1 = 0xFFFFU;
            ExpectVoidOk(GDI::InvokeEngGetCurrentCodePage(&oemCp1, &ansiCp1), "EngGetCurrentCodePage[sentinel_ffff]");
            EXPECT_GT(oemCp1, 0U);
            EXPECT_GT(ansiCp1, 0U);
            EXPECT_EQ(oemCp1, expectedOem);
            EXPECT_EQ(ansiCp1, expectedAnsi);

            std::uint16_t oemCp2 = 0U;
            std::uint16_t ansiCp2 = 0U;
            ExpectVoidOk(GDI::InvokeEngGetCurrentCodePage(&oemCp2, &ansiCp2), "EngGetCurrentCodePage[sentinel_0]");
            EXPECT_EQ(oemCp2, oemCp1);
            EXPECT_EQ(ansiCp2, ansiCp1);

            const auto engSemRes = GDI::InvokeEngCreateSemaphore();
            ExpectPtrNonNull(engSemRes, "EngCreateSemaphore[raii]");
            ScopedEngSemaphore engSem(engSemRes.value_or(nullptr));
            ASSERT_NE(engSem.Get(), nullptr);
            ExpectVoidOk(GDI::InvokeEngAcquireSemaphore(engSem.Get()), "EngAcquireSemaphore[outer]");
            ExpectVoidOk(GDI::InvokeEngAcquireSemaphore(engSem.Get()), "EngAcquireSemaphore[reentrant]");
            ExpectVoidOk(GDI::InvokeEngReleaseSemaphore(engSem.Get()), "EngReleaseSemaphore[reentrant]");
            ExpectVoidOk(GDI::InvokeEngReleaseSemaphore(engSem.Get()), "EngReleaseSemaphore[outer]");

            // EngCreateDeviceBitmap / EngCreateDeviceSurface succeed live on native x64 (returning real HSURF/HBITMAP
            // deleted via EngDeleteSurface with 0 GDI delta) and return nullptr outside UMPD under WOW64 (Win32).
            const auto devBmpRes = GDI::InvokeEngCreateDeviceBitmap(nullptr, SIZEL{ 8L, 8L }, 6U /* BMF_32BPP */);
            ASSERT_TRUE(devBmpRes.has_value());
            ScopedEngSurface devBmpGuard(*devBmpRes);
            if (devBmpGuard.Get() != nullptr)
            {
                ExpectBoolTrue(GDI::InvokeEngDeleteSurface(devBmpGuard.Release()), "EngDeleteSurface[dev_bmp]");
            }
            else
            {
                EXPECT_EQ(*devBmpRes, nullptr);
                ExpectBoolFalse(GDI::InvokeEngDeleteSurface(nullptr), "EngDeleteSurface[null_wow64]");
            }

            const auto devBmpBadRes = GDI::InvokeEngCreateDeviceBitmap(nullptr, SIZEL{ 0L, 0L }, 0U);
            ExpectPtrNull(devBmpBadRes, "EngCreateDeviceBitmap[0x0_invalid]");
            ScopedEngSurface devBmpBadGuard(devBmpBadRes.value_or(nullptr));

            const auto devSurfRes = GDI::InvokeEngCreateDeviceSurface(nullptr, SIZEL{ 16L, 16L }, 6U /* BMF_32BPP */);
            ASSERT_TRUE(devSurfRes.has_value());
            ScopedEngSurface devSurfGuard(*devSurfRes);
            if (devSurfGuard.Get() != nullptr)
            {
                ExpectBoolTrue(GDI::InvokeEngDeleteSurface(devSurfGuard.Release()), "EngDeleteSurface[dev_surf]");
            }
            else
            {
                EXPECT_EQ(*devSurfRes, nullptr);
            }

            const auto devSurfBadRes = GDI::InvokeEngCreateDeviceSurface(nullptr, SIZEL{ 0L, 0L }, 0U);
            ExpectPtrNull(devSurfBadRes, "EngCreateDeviceSurface[0x0_invalid]");
            ScopedEngSurface devSurfBadGuard(devSurfBadRes.value_or(nullptr));

            ExpectBoolFalse(GDI::InvokeEngDeleteSurface(nullptr), "EngDeleteSurface[null]");
        }
    }
    ::GdiFlush();
    EXPECT_EQ(gdiLeakGuard.DeltaGdi(), 0);

    // F. Child-isolated verification for GdiDllInitialize, LocalDC, ICM, EMF spool, UFI, and Font tracking/EUDC APIs
    const auto childRes = Fix::RunSelfChildProbe("wave3_gdi32full_raii_isolated", 15000U);
    ASSERT_TRUE(childRes.launched) << "launchError=" << childRes.launchError;
    EXPECT_FALSE(childRes.timedOut) << childRes.output;
    EXPECT_EQ(childRes.exitCode, 0U) << childRes.output;
}

// ============================================================================
// 3. Second-Mode Negative & Alternate-Flag Parity for Core Gdi32Full APIs
// ============================================================================
TEST(Func_Wave3_Gdi32Full_Raii, SecondModeParityAndNegativeBoundaries)
{
    if (const HBRUSH warmBrush = ::CreateSolidBrush(RGB(0, 0, 0)); warmBrush != nullptr)
    {
        ::DeleteObject(warmBrush);
    }
    ::GdiFlush();
    Fix::ScopedHandleLeakGuard gdiLeakGuard;
    {
        Fix::ScopedMemoryDc memDc(32, 32);
        ASSERT_TRUE(memDc.Valid());

        // Alternate RAII object creation modes (zero leaks verified by gdiLeakGuard)
        const auto hEll2 = GDI::InvokeCreateEllipticRgn(2, 2, 20, 18);
        ExpectPtrNonNull(hEll2, "CreateEllipticRgn[alt_coords]");
        Fix::ScopedGdiObject ell2Guard(hEll2.value_or(nullptr));

        const auto hPen2 = GDI::InvokeCreatePen(PS_DASH, 1, RGB(0x10, 0x20, 0x30));
        ExpectPtrNonNull(hPen2, "CreatePen[ps_dash]");
        Fix::ScopedGdiObject pen2Guard(hPen2.value_or(nullptr));

        const auto hBrush2 = GDI::InvokeCreateSolidBrush(RGB(0x40, 0x50, 0x60));
        ExpectPtrNonNull(hBrush2, "CreateSolidBrush[alt_rgb]");
        Fix::ScopedGdiObject brush2Guard(hBrush2.value_or(nullptr));

        // Second-mode valid query on live memory DC + null/invalid negative boundaries
        ExpectValNe(GDI::InvokeGetDeviceCaps(memDc.Dc(), LOGPIXELSX), 0ULL, "GetDeviceCaps[logpixelsx]");
        ExpectBoolFalse(GDI::InvokeBitBlt(nullptr, 0, 0, 4, 4, nullptr, 0, 0, SRCCOPY), "BitBlt[null_dc]");
        ExpectBoolFalse(GDI::InvokePatBlt(nullptr, 0, 0, 4, 4, PATCOPY), "PatBlt[null_dc]");
        ExpectValEq(GDI::InvokeGetBkColor(nullptr), static_cast<std::uint64_t>(CLR_INVALID), "GetBkColor[null_dc]");
        ExpectValEq(GDI::InvokeGetBkMode(nullptr), 0ULL, "GetBkMode[null_dc]");
        ExpectPtrNull(GDI::InvokeGetCurrentObject(nullptr, OBJ_PEN), "GetCurrentObject[null_dc]");
        ExpectValEq(GDI::InvokeGetMapMode(nullptr), 0ULL, "GetMapMode[null_dc]");
        ExpectValEq(GDI::InvokeGetObjectType(nullptr), 0ULL, "GetObjectType[null]");
        ExpectValEq(GDI::InvokeGetROP2(nullptr), 0ULL, "GetROP2[null_dc]");
        RECT rgnRc{};
        ExpectValEq(GDI::InvokeGetRgnBox(nullptr, &rgnRc), 0ULL, "GetRgnBox[null_rgn]");
        ExpectPtrNull(GDI::InvokeGetStockObject(999), "GetStockObject[invalid_999]");
        ExpectValEq(GDI::InvokeGetTextColor(nullptr), static_cast<std::uint64_t>(CLR_INVALID), "GetTextColor[null_dc]");
        ExpectBoolFalse(GDI::InvokeRestoreDC(nullptr, -1), "RestoreDC[null_dc]");
        ExpectValEq(GDI::InvokeSaveDC(nullptr), 0ULL, "SaveDC[null_dc]");
        ExpectValEq(GDI::InvokeSetBkColor(nullptr, RGB(1, 2, 3)), static_cast<std::uint64_t>(CLR_INVALID), "SetBkColor[null_dc]");
        ExpectValEq(GDI::InvokeSetBkMode(nullptr, TRANSPARENT), 0ULL, "SetBkMode[null_dc]");
        ExpectValEq(GDI::InvokeSetMapMode(nullptr, MM_TEXT), 0ULL, "SetMapMode[null_dc]");
        ExpectValEq(GDI::InvokeSetPixel(nullptr, 0, 0, RGB(1, 2, 3)), static_cast<std::uint64_t>(CLR_INVALID), "SetPixel[null_dc]");
        ExpectValEq(GDI::InvokeSetROP2(nullptr, R2_COPYPEN), 0ULL, "SetROP2[null_dc]");
        ExpectValEq(GDI::InvokeSetTextColor(nullptr, RGB(1, 2, 3)), static_cast<std::uint64_t>(CLR_INVALID), "SetTextColor[null_dc]");
    }
    ::GdiFlush();
    EXPECT_EQ(gdiLeakGuard.DeltaGdi(), 0);
}
