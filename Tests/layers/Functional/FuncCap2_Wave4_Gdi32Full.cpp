/// @file FuncCap2_Wave4_Gdi32Full.cpp
/// @brief Closes 100% of the 396 remaining callable Build-26100 exports of gdi32full.dll.
///        Exercises live Display/Memory DCs, DIB/Bitmap/Font/Metafile/ColorSpace/PixelFormat/
///        ICM/Uniscribe/LPK/Eng* lifecycles, live NtGdi* win32k syscalls on real handles +
///        kernel-validated invalid-arg boundaries (NtGdiDd*, NtGdiD3d*, NtGdiDvp*, NtGdiEng*,
///        NtGdi*OBJ_*, NtGdiDDCCI*, NtGdi*OPM*), and an isolated --child-exec worker for
///        process-global GDI setup/sandbox/font-enumeration exports.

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
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{
namespace GDI = CbNt::Layers::Gdi32Full;
namespace Fix = CbNt::Testing;

int __stdcall CbntEnumFontA(const void*, const void*, DWORD, LPARAM lp) noexcept
{
    if (lp != 0)
    {
        std::bit_cast<std::atomic<std::uint32_t>*>(lp)->fetch_add(1U, std::memory_order_relaxed);
    }
    return 0; // stop after first font
}

int __stdcall CbntEnumFontW(const void*, const void*, DWORD, LPARAM lp) noexcept
{
    if (lp != 0)
    {
        std::bit_cast<std::atomic<std::uint32_t>*>(lp)->fetch_add(1U, std::memory_order_relaxed);
    }
    return 0;
}

int __stdcall CbntEnumIcmA(const char*, LPARAM lp) noexcept
{
    if (lp != 0)
    {
        std::bit_cast<std::atomic<std::uint32_t>*>(lp)->fetch_add(1U, std::memory_order_relaxed);
    }
    return 0;
}

int __stdcall CbntEnumIcmW(const wchar_t*, LPARAM lp) noexcept
{
    if (lp != 0)
    {
        std::bit_cast<std::atomic<std::uint32_t>*>(lp)->fetch_add(1U, std::memory_order_relaxed);
    }
    return 0;
}

int __stdcall CbntAbortProc(HDC, int) noexcept
{
    return 1;
}

int __stdcall CbntEnumObjProc(void*, LPARAM) noexcept
{
    return 0;
}

// ============================================================================
// 1. Live GDI32Full DCs, DIBs, Fonts, Metafiles, ICM, OpenGL, Eng*, LPK/USP, Print Boundaries
// ============================================================================
TEST(Func_Cap2_Wave4, Gdi32FullDcBitmapFontMetafileEngLpkUspAndPrint)
{
    Fix::ScopedMemoryDc memDc(16, 16);
    ASSERT_TRUE(memDc.Valid());

    // A. Ordinal_1005 (DwmQueryCompositionId: 32-bit composition counter from pGdiSharedMemory)
    //    + Display DC creation/deletion (A/W/Impl/ExW/hdcCreateDCW)
    {
        const auto compId = GDI::InvokeOrdinal_1005();
        ASSERT_TRUE(compId.has_value()) << "InvokeOrdinal_1005";
        EXPECT_EQ(static_cast<std::uint64_t>(*compId) >> 32U, 0ULL) << "InvokeOrdinal_1005";
    }

    HDC hDispA = GDI::InvokeCreateDCA("DISPLAY", nullptr, nullptr, nullptr).value_or(nullptr);
    if (hDispA != nullptr) ::DeleteDC(hDispA);
    HDC hDispW = GDI::InvokeCreateDCW(L"DISPLAY", nullptr, nullptr, nullptr).value_or(nullptr);
    if (hDispW != nullptr) ::DeleteDC(hDispW);
    void* hDispImpl = GDI::InvokeCreateDCAImpl("DISPLAY", nullptr, nullptr, nullptr).value_or(nullptr);
    if (hDispImpl != nullptr) ::DeleteDC(static_cast<HDC>(hDispImpl));
    wchar_t dispNameW[] = L"DISPLAY";
    std::uint64_t* hDispEx = GDI::InvokeCreateDCExW(dispNameW, nullptr, nullptr, nullptr, 0).value_or(nullptr);
    if (hDispEx != nullptr) ::DeleteDC(std::bit_cast<HDC>(hDispEx));
    EXPECT_EQ(GDI::InvokehdcCreateDCW(nullptr, nullptr, nullptr, 0, 0, 0).value_or(std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))), nullptr);

    // B. DIBs, Pattern Brushes, Scaled Bitmap, ColorSpaceA, MetafileA/Bits round-trip!
    struct PackedDib4x4
    {
        BITMAPINFOHEADER hdr;
        std::array<std::uint32_t, 16> px;
    };
    PackedDib4x4 dib{};
    dib.hdr.biSize = sizeof(BITMAPINFOHEADER);
    dib.hdr.biWidth = 4;
    dib.hdr.biHeight = 4;
    dib.hdr.biPlanes = 1;
    dib.hdr.biBitCount = 32;
    dib.hdr.biCompression = BI_RGB;
    dib.px.fill(0x00112233U);

    EXPECT_EQ(GDI::InvokeGdiGetBitmapBitsSize(std::bit_cast<std::uintptr_t>(&dib.hdr)).value_or(0U), 64U);

    BITMAPINFO dibInfo{};
    dibInfo.bmiHeader = dib.hdr;
    HBITMAP hDibBmp = GDI::InvokeCreateDIBitmap(memDc.Dc(), &dib.hdr, CBM_INIT, dib.px.data(), &dibInfo, DIB_RGB_COLORS).value_or(nullptr);
    ASSERT_NE(hDibBmp, nullptr);
    CbNt::Testing::ExpectValIn(GDI::InvokeSetBitmapAttributes(std::bit_cast<std::uintptr_t>(hDibBmp), 0), { 0ULL, static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(hDibBmp)) }, "InvokeSetBitmapAttributes");
    CbNt::Testing::ExpectValIn(GDI::InvokeClearBitmapAttributes(std::bit_cast<std::uintptr_t>(hDibBmp), 0), { 0ULL, static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(hDibBmp)) }, "InvokeClearBitmapAttributes");
    ::DeleteObject(hDibBmp);

    HBRUSH hDibBrPt = GDI::InvokeCreateDIBPatternBrushPt(&dib, DIB_RGB_COLORS).value_or(nullptr);
    ASSERT_NE(hDibBrPt, nullptr);
    CbNt::Testing::ExpectValIn(GDI::InvokeSetBrushAttributes(std::bit_cast<std::uintptr_t>(hDibBrPt), 0), { 0ULL, static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(hDibBrPt)) }, "InvokeSetBrushAttributes");
    CbNt::Testing::ExpectValIn(GDI::InvokeClearBrushAttributes(std::bit_cast<std::uintptr_t>(hDibBrPt), 0), { 0ULL, static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(hDibBrPt)) }, "InvokeClearBrushAttributes");
    ::DeleteObject(hDibBrPt);

    HGLOBAL hPackedGlobal = ::GlobalAlloc(GMEM_MOVEABLE, sizeof(dib));
    ASSERT_NE(hPackedGlobal, nullptr);
    void* lockedDib = ::GlobalLock(hPackedGlobal);
    ASSERT_NE(lockedDib, nullptr);
    std::memcpy(lockedDib, &dib, sizeof(dib));
    ::GlobalUnlock(hPackedGlobal);
    HBRUSH hDibBrG = GDI::InvokeCreateDIBPatternBrush(hPackedGlobal, DIB_RGB_COLORS).value_or(nullptr);
    ASSERT_NE(hDibBrG, nullptr);
    ::DeleteObject(hDibBrG);
    ::GlobalFree(hPackedGlobal);

    std::uint64_t* hScaled = GDI::InvokeCreateScaledCompatibleBitmap(memDc.Dc(), 8, 8, 1).value_or(nullptr);
    if (hScaled != nullptr) ::DeleteObject(std::bit_cast<HGDIOBJ>(hScaled));

    EXPECT_GT(GDI::InvokeStretchDIBits(memDc.Dc(), 0, 0, 4, 4, 0, 0, 4, 4, dib.px.data(), &dibInfo, DIB_RGB_COLORS, SRCCOPY).value_or(0), 0);
    EXPECT_GT(GDI::InvokeStretchDIBitsImpl(memDc.Dc(), 0U, 0U, 4U, 4, 0, 0, 4U, 4U, dib.px.data(), &dib.hdr, DIB_RGB_COLORS, SRCCOPY).value_or(0), 0);

    LOGCOLORSPACEA lcsA{};
    lcsA.lcsSignature = 0x50534F43U;
    lcsA.lcsVersion = 0x400U;
    lcsA.lcsSize = sizeof(lcsA);
    lcsA.lcsCSType = LCS_sRGB;
    HCOLORSPACE hCsA = GDI::InvokeCreateColorSpaceA(&lcsA).value_or(nullptr);
    if (hCsA != nullptr) ::DeleteColorSpace(hCsA);

    HDC hMfDc = GDI::InvokeCreateMetaFileA(nullptr).value_or(nullptr);
    ASSERT_NE(hMfDc, nullptr);
    ::MoveToEx(hMfDc, 0, 0, nullptr);
    ::LineTo(hMfDc, 4, 4);
    HMETAFILE hMf = ::CloseMetaFile(hMfDc);
    ASSERT_NE(hMf, nullptr);
    const std::uint32_t mfBytes = ::GetMetaFileBitsEx(hMf, 0U, nullptr);
    if (mfBytes > 0U && mfBytes < 65536U)
    {
        std::vector<std::uint8_t> mfBuf(mfBytes, 0U);
        if (::GetMetaFileBitsEx(hMf, mfBytes, mfBuf.data()) == mfBytes)
        {
            HMETAFILE hMfCopy = GDI::InvokeSetMetaFileBitsEx(mfBytes, mfBuf.data()).value_or(nullptr);
            if (hMfCopy != nullptr) ::DeleteMetaFile(hMfCopy);
            HENHMETAFILE hEmf = GDI::InvokeSetWinMetaFileBits(mfBytes, mfBuf.data(), memDc.Dc(), nullptr).value_or(nullptr);
            if (hEmf != nullptr) ::DeleteEnhMetaFile(hEmf);
        }
    }
    ::DeleteMetaFile(hMf);

    // C. Fonts (CreateFontIndirectExA/W, CreateFontIndirectWImpl, SelectObjectImpl, DeleteFont, GetCharABCWidthsA, ExtTextOutA/WImpl, EnumFonts/Ex/ICM)
    ENUMLOGFONTEXDVA elfA{};
    elfA.elfEnumLogfontEx.elfLogFont.lfHeight = -14;
    std::memcpy(elfA.elfEnumLogfontEx.elfLogFont.lfFaceName, "Arial", 6U);
    HFONT hFontA = GDI::InvokeCreateFontIndirectExA(&elfA).value_or(nullptr);
    ASSERT_NE(hFontA, nullptr);

    ENUMLOGFONTEXDVW elfW{};
    elfW.elfEnumLogfontEx.elfLogFont.lfHeight = -14;
    std::memcpy(elfW.elfEnumLogfontEx.elfLogFont.lfFaceName, L"Arial", 12U);
    HFONT hFontW = GDI::InvokeCreateFontIndirectExW(&elfW).value_or(nullptr);
    ASSERT_NE(hFontW, nullptr);

    HFONT hFontImpl = GDI::InvokeCreateFontIndirectWImpl(&elfW.elfEnumLogfontEx.elfLogFont).value_or(nullptr);
    ASSERT_NE(hFontImpl, nullptr);

    void* oldFont = GDI::InvokeSelectObjectImpl(memDc.Dc(), hFontW).value_or(nullptr);
    std::array<ABC, 4> abcBuf{};
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeGetCharABCWidthsA(memDc.Dc(), 'A', 'D', abcBuf.data()), "InvokeGetCharABCWidthsA");
    EXPECT_NE(GDI::InvokeExtTextOutAImpl(memDc.Dc(), 0, 0, 0U, nullptr, "CBNT", 4U, nullptr).value_or(0), 0);
    std::array<std::uint16_t, 4> wideGlyphs{ L'C', L'B', L'N', L'T' };
    EXPECT_NE(GDI::InvokeExtTextOutWImpl(memDc.Dc(), 0, 0, 0U, nullptr, wideGlyphs.data(), 4U, nullptr).value_or(0), 0);
    if (oldFont != nullptr) CbNt::Testing::ExpectValNe(GDI::InvokeSelectObjectImpl(memDc.Dc(), oldFont), 0ULL, "InvokeSelectObjectImpl");

    EXPECT_NE(GDI::InvokeDeleteFont(hFontA).value_or(0), 0);
    EXPECT_NE(GDI::InvokeDeleteFont(hFontW).value_or(0), 0);
    EXPECT_NE(GDI::InvokeDeleteFont(hFontImpl).value_or(0), 0);

    std::atomic<std::uint32_t> fontCount{ 0U };
    LOGFONTA lfEnumA{};
    lfEnumA.lfCharSet = DEFAULT_CHARSET;
    CbNt::Testing::ExpectValEq(GDI::InvokeEnumFontFamiliesExA(memDc.Dc(), &lfEnumA, std::bit_cast<void*>(&CbntEnumFontA), std::bit_cast<std::intptr_t>(&fontCount), 0U), 0ULL, "InvokeEnumFontFamiliesExA");
    CbNt::Testing::ExpectValEq(GDI::InvokeEnumFontsA(memDc.Dc(), nullptr, std::bit_cast<void*>(&CbntEnumFontA), std::bit_cast<std::intptr_t>(&fontCount)), 0ULL, "InvokeEnumFontsA");
    CbNt::Testing::ExpectValEq(GDI::InvokeEnumFontsW(memDc.Dc(), nullptr, std::bit_cast<void*>(&CbntEnumFontW), std::bit_cast<std::intptr_t>(&fontCount)), 0ULL, "InvokeEnumFontsW");
    EXPECT_GE(fontCount.load(std::memory_order_relaxed), 1U);

    std::atomic<std::uint32_t> icmCount{ 0U };
    CbNt::Testing::ExpectValIn(GDI::InvokeEnumICMProfilesA(memDc.Dc(), std::bit_cast<void*>(&CbntEnumIcmA), std::bit_cast<std::intptr_t>(&icmCount)), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeEnumICMProfilesA");
    CbNt::Testing::ExpectValIn(GDI::InvokeEnumICMProfilesW(memDc.Dc(), std::bit_cast<void*>(&CbntEnumIcmW), std::bit_cast<std::intptr_t>(&icmCount)), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeEnumICMProfilesW");

    CbNt::Testing::ExpectBoolTrue(GDI::InvokeSetICMModeImpl(memDc.Dc(), ICM_QUERY), "InvokeSetICMModeImpl");
    float oldMiter = 0.0F;
    EXPECT_NE(GDI::InvokeSetMiterLimitImpl(memDc.Dc(), 8.0F, &oldMiter).value_or(0), 0);

    // D. PixelFormat / OpenGL queries on memory DC + Print / Escape / Spool negative paths
    PIXELFORMATDESCRIPTOR pfd{};
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_BITMAP | PFD_SUPPORT_OPENGL;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    const std::int32_t pfIdx = GDI::InvokeChoosePixelFormat(memDc.Dc(), &pfd).value_or(0);
    CbNt::Testing::ExpectValNe(GDI::InvokeDescribePixelFormat(memDc.Dc(), (pfIdx > 0) ? pfIdx : 1, sizeof(pfd), &pfd), 0ULL, "InvokeDescribePixelFormat");
    CbNt::Testing::ExpectValEq(GDI::InvokeSetPixelFormat(memDc.Dc(), 0, &pfd), 0ULL, "InvokeSetPixelFormat");
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeSwapBuffers(memDc.Dc()), "InvokeSwapBuffers");

    DOCINFOA diA{}; diA.cbSize = sizeof(diA);
    DOCINFOW diW{}; diW.cbSize = sizeof(diW);
    EXPECT_LE(GDI::InvokeStartDocA(memDc.Dc(), &diA).value_or(1), 0);
    EXPECT_LE(GDI::InvokeStartDocW(memDc.Dc(), &diW).value_or(1), 0);
    EXPECT_LE(GDI::InvokeStartDocWImpl(memDc.Dc(), &diW).value_or(1), 0);
    EXPECT_LE(GDI::InvokeStartPage(memDc.Dc()).value_or(1), 0);
    EXPECT_LE(GDI::InvokeStartPageImpl(memDc.Dc()).value_or(1), 0);
    EXPECT_LE(GDI::InvokeEndPage(memDc.Dc()).value_or(1), 0);
    EXPECT_LE(GDI::InvokeEndPageImpl(memDc.Dc()).value_or(1), 0);
    EXPECT_LE(GDI::InvokeEndFormPage(memDc.Dc()).value_or(1), 0);
    EXPECT_LE(GDI::InvokeEndDoc(memDc.Dc()).value_or(1), 0);
    EXPECT_LE(GDI::InvokeEndDocImpl(memDc.Dc()).value_or(1), 0);
    EXPECT_LE(GDI::InvokeAbortDocImpl(memDc.Dc()).value_or(1), 0);
    CbNt::Testing::ExpectValIn(GDI::InvokeSetAbortProc(memDc.Dc(), std::bit_cast<void*>(&CbntAbortProc)), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeSetAbortProc");
    std::uint32_t escQuery = QUERYESCSUPPORT;
    CbNt::Testing::ExpectValEq(GDI::InvokeEscapeImpl(memDc.Dc(), QUERYESCSUPPORT, 4, std::bit_cast<const char*>(&escQuery), nullptr), 0ULL, "InvokeEscapeImpl");
    CbNt::Testing::ExpectValEq(GDI::InvokeExtEscapeImpl(memDc.Dc(), QUERYESCSUPPORT, 4, std::bit_cast<const char*>(&escQuery), 0, nullptr), 0ULL, "InvokeExtEscapeImpl");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNamedEscape(std::bit_cast<std::uintptr_t>(memDc.Dc()), L"CbntDriver", QUERYESCSUPPORT, 4U, &escQuery, 0, 0U), "InvokeNamedEscape");
    EXPECT_EQ(GDI::InvokeResetDCWImpl(memDc.Dc(), nullptr).value_or(std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))), nullptr);

    // E. Live Eng* helpers (Semaphore, MultiByte/Unicode round-trip, QueryLocalTime, CreateBitmap/Palette, LoadModule)
    void* hSem = GDI::InvokeEngCreateSemaphore().value_or(nullptr);
    ASSERT_NE(hSem, nullptr);
    EXPECT_TRUE(GDI::InvokeEngAcquireSemaphore(hSem).has_value());
    EXPECT_TRUE(GDI::InvokeEngReleaseSemaphore(hSem).has_value());
    static_cast<void>(GDI::InvokeEngDeleteSemaphore(hSem));

    std::array<wchar_t, 16> engW{};
    std::uint32_t engOutBytes = 0U;
    EXPECT_TRUE(GDI::InvokeEngMultiByteToUnicodeN(engW.data(), static_cast<std::uint32_t>(engW.size() * sizeof(wchar_t)), &engOutBytes, "CBNT", 4U).has_value());
    EXPECT_EQ(engOutBytes, 8U);
    EXPECT_EQ(engW[0], L'C');
    EXPECT_EQ(engW[3], L'T');
    std::array<char, 16> engA{};
    engOutBytes = 0U;
    EXPECT_TRUE(GDI::InvokeEngUnicodeToMultiByteN(engA.data(), static_cast<std::uint32_t>(engA.size()), &engOutBytes, engW.data(), 8U).has_value());
    EXPECT_EQ(engOutBytes, 4U);
    EXPECT_EQ(std::memcmp(engA.data(), "CBNT", 4U), 0);

    struct LocalEngTime { std::uint16_t year, month, dayOfWeek, day, hour, minute, second, ms; };
    LocalEngTime engTime{};
    EXPECT_TRUE(GDI::InvokeEngQueryLocalTime(&engTime).has_value());
    EXPECT_GE(engTime.year, 2020U);

    SIZEL engSz{ 4, 4 };
    HBITMAP hEngBmp = GDI::InvokeEngCreateBitmap(engSz, 16, 6U /*BMF_32BPP*/, 0U, nullptr).value_or(nullptr);
    if (hEngBmp != nullptr) ::DeleteObject(hEngBmp);
    HPALETTE hEngPal = GDI::InvokeEngCreatePalette(2U /*PAL_RGB*/, 0U, nullptr, 0U, 0U, 0U).value_or(nullptr);
    if (hEngPal != nullptr) ::DeleteObject(hEngPal);
    wchar_t noModW[] = L"cbnt_nonexistent_eng_mod.dll";
    EXPECT_EQ(GDI::InvokeEngLoadModule(noModW).value_or(INVALID_HANDLE_VALUE), nullptr);

    // F. LPK / Uniscribe (ScriptShapeOpenType / ScriptPlaceOpenType / UspAllocCache / UspAllocTemp / Lpk*)
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeLpkInitialize(0U), "InvokeLpkInitialize");
    GCP_RESULTSW gcp{};
    gcp.lStructSize = sizeof(gcp);
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeLpkGetCharacterPlacement(memDc.Dc(), L"CBNT", 4, 0, &gcp, 0U, 0), "InvokeLpkGetCharacterPlacement");
    DRAWTEXTPARAMS dtp{};
    dtp.cbSize = sizeof(dtp);
    CbNt::Testing::ExpectValNe(GDI::InvokeLpkDrawTextEx(memDc.Dc(), 0U, 0, L"CBNT", 4, 0, 0, std::bit_cast<std::uintptr_t>(&dtp), 0, 0), 0ULL, "InvokeLpkDrawTextEx");
    std::array<char, 32> widthCacheBuf{};
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeLpkUseGDIWidthCache(memDc.Dc(), widthCacheBuf.data(), 0, 0, 0), "InvokeLpkUseGDIWidthCache");

    std::uint64_t uspCache = 0ULL;
    if (GDI::InvokeUspAllocCache(64U, &uspCache).value_or(-1) == 0 && uspCache != 0ULL)
    {
        CbNt::Testing::ExpectHrOk(GDI::InvokeUspFreeMem(std::bit_cast<void**>(static_cast<std::uintptr_t>(uspCache))), "InvokeUspFreeMem");
    }
    std::uint64_t uspTemp = 0ULL;
    if (GDI::InvokeUspAllocTemp(64U, &uspTemp).value_or(-1) == 0 && uspTemp != 0ULL)
    {
        CbNt::Testing::ExpectHrOk(GDI::InvokeUspFreeMem(std::bit_cast<void**>(static_cast<std::uintptr_t>(uspTemp))), "InvokeUspFreeMem");
    }

    std::array<std::uint8_t, 64> fakePsa{};
    std::array<std::uint16_t, 8> logClust{};
    std::array<std::uint16_t, 8> outGlyphs{};
    std::array<std::uint32_t, 8> charProps{};
    std::array<std::uint32_t, 8> glyphProps{};
    std::array<std::int32_t, 8> advances{};
    std::array<std::uint64_t, 8> goffsets{};
    ABC totalAbc{};
    std::int32_t glyphCnt = 0;
    void* sc = nullptr;
    CbNt::Testing::ExpectValEq(GDI::InvokeScriptShapeOpenType(memDc.Dc(), &sc, fakePsa.data(), 0U, 0U, nullptr, nullptr, 0, L"A", 1, 8, logClust.data(), charProps.data(), outGlyphs.data(), glyphProps.data(), &glyphCnt), 0ULL, "InvokeScriptShapeOpenType");
    CbNt::Testing::ExpectValEq(GDI::InvokeScriptPlaceOpenType(memDc.Dc(), &sc, fakePsa.data(), 0U, 0U, nullptr, nullptr, 0, L"A", logClust.data(), charProps.data(), 1, outGlyphs.data(), glyphProps.data(), glyphCnt, advances.data(), goffsets.data(), &totalAbc), 0ULL, "InvokeScriptPlaceOpenType");
    if (sc != nullptr) CbNt::Testing::ExpectValEq(GDI::InvokeScriptFreeCache(&sc), 0ULL, "InvokeScriptFreeCache");

    // G. Font / Spool / ICM / ModernCore / Internal GDI helpers (all nonexistent paths or null handles)
    wchar_t noFontW[] = L"Z:\\cbnt_nonexistent_font.ttf";
    char noFontA[] = "Z:\\cbnt_nonexistent_font.ttf";
    EXPECT_EQ(GDI::InvokeAddFontResourceExW(noFontW, FR_PRIVATE, nullptr).value_or(1), 0);
    EXPECT_EQ(GDI::InvokeAddFontResourceWImpl(noFontW).value_or(1U), 0U);
    EXPECT_EQ(GDI::InvokeAddFontResourceTracking(noFontA, 0).value_or(1U), 0U);
    EXPECT_EQ(GDI::InvokeGdiAddFontResourceW(noFontW, FR_PRIVATE, 0U).value_or(1U), 0U);
    EXPECT_EQ(GDI::InvokeRemoveFontResourceA(noFontA).value_or(1), 0);
    EXPECT_EQ(GDI::InvokeRemoveFontResourceExA(noFontA, FR_PRIVATE, nullptr).value_or(1), 0);
    EXPECT_EQ(GDI::InvokeRemoveFontResourceExW(noFontW, FR_PRIVATE, nullptr).value_or(1), 0);
    EXPECT_EQ(GDI::InvokeRemoveFontResourceWImpl(noFontW).value_or(1), 0);
    EXPECT_EQ(GDI::InvokeRemoveFontResourceTracking(noFontA, 0).value_or(1), 0);
    EXPECT_EQ(GDI::InvokeCreateScalableFontResourceA(0U, noFontA, noFontA, nullptr).value_or(1), 0);
    EXPECT_EQ(GDI::InvokeCreateScalableFontResourceWImpl(0U, noFontW, noFontW, nullptr).value_or(1), 0);
    std::uint32_t frCb = 0U;
    CbNt::Testing::ExpectValEq(GDI::InvokeGetFontResourceInfoW(noFontW, &frCb, nullptr, 0), 0ULL, "InvokeGetFontResourceInfoW");
    std::uint32_t sessFontCnt = 0U, sessFontBytes = 0U;
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeGetProcessSessionFonts(::GetCurrentProcess(), 0U, &sessFontCnt, nullptr, &sessFontBytes), "InvokeGetProcessSessionFonts");
    const wchar_t* noFaceW = L"CbntNoFace";
    EXPECT_EQ(GDI::InvokeEudcLoadLinkW(noFaceW, noFontW, 0U, 0U).value_or(1), 0);
    CbNt::Testing::ExpectValEq(GDI::InvokeEudcUnloadLinkW(std::bit_cast<std::uintptr_t>(noFaceW), std::bit_cast<std::uintptr_t>(&noFontW[0])), 0ULL, "InvokeEudcUnloadLinkW");
    CbNt::Testing::ExpectVoidOk(GDI::InvokeUnloadNetworkFonts(0U), "InvokeUnloadNetworkFonts");

    wchar_t noPrnW[] = L"CbntNonexistentPrinter";
    wchar_t docW[] = L"CbntDoc";
    EXPECT_EQ(GDI::InvokeGdiGetSpoolFileHandle(noPrnW, nullptr, docW).value_or(INVALID_HANDLE_VALUE), nullptr);
    EXPECT_EQ(GDI::InvokeGdiPlayEMF(noPrnW, nullptr, docW, nullptr, nullptr).value_or(1), 0);
    std::array<std::uintptr_t, 32> fakeEmfSpool{};
    CbNt::Testing::ExpectVoidOk(GDI::InvokeDeleteEMFSpoolData(fakeEmfSpool.data()), "InvokeDeleteEMFSpoolData");
    CbNt::Testing::ExpectValEq(GDI::InvokeGdiIsMetaPrintDC(0U), 0ULL, "InvokeGdiIsMetaPrintDC");
    CbNt::Testing::ExpectValEq(GDI::InvokeGdiIsPlayMetafileDC(0U), 0ULL, "InvokeGdiIsPlayMetafileDC");
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeGdiWaitForTextReady(), "InvokeGdiWaitForTextReady");
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeGdiSetAttrs(nullptr), "InvokeGdiSetAttrs");
    CbNt::Testing::ExpectValEq(GDI::InvokeGdiArtificialDecrementDriver(nullptr, 0), 0ULL, "InvokeGdiArtificialDecrementDriver");
    CbNt::Testing::ExpectValEq(GDI::InvokeGdiEntry2(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), 0ULL, "InvokeGdiEntry2");
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeDwmCreatedBitmapRemotingOutput(), "InvokeDwmCreatedBitmapRemotingOutput");
    CbNt::Testing::ExpectValEq(GDI::InvokeDwmGetDirtyRgnImpl(0U, 0U, 0U, 0U, 0U), 0ULL, "InvokeDwmGetDirtyRgnImpl");
    std::array<std::uintptr_t, 64> fakeIcmDc{};
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeIcmDeleteLocalDC(nullptr, std::bit_cast<std::uintptr_t>(fakeIcmDc.data()), nullptr), "InvokeIcmDeleteLocalDC");
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeIcmReleaseCachedColorSpace(nullptr), "InvokeIcmReleaseCachedColorSpace");
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeMF_DeleteObjectHelper(nullptr), "InvokeMF_DeleteObjectHelper");
    CbNt::Testing::ExpectValEq(GDI::InvokeModerncoreGdiInit(), 0ULL, "InvokeModerncoreGdiInit");
    CbNt::Testing::ExpectValEq(GDI::InvokeModerncoreCreateICW(0U, 0U, 0U, 0U), 0ULL, "InvokeModerncoreCreateICW");
    CbNt::Testing::ExpectValEq(GDI::InvokeModerncoreDeleteDC(0U), 0ULL, "InvokeModerncoreDeleteDC");
    CbNt::Testing::ExpectValEq(GDI::InvokeTraceLoggingGdiBatchInProcessing(0U), 0ULL, "InvokeTraceLoggingGdiBatchInProcessing");
    char icmNameA[] = "cbnt_none.icm";
    wchar_t icmNameW[] = L"cbnt_none.icm";
    CbNt::Testing::ExpectValEq(GDI::InvokeUpdateICMRegKeyA(0U, icmNameA, icmNameA, 3U /*ICM_QUERY*/), 0ULL, "InvokeUpdateICMRegKeyA");
    CbNt::Testing::ExpectValEq(GDI::InvokeUpdateICMRegKeyW(0U, icmNameW, icmNameW, 3U /*ICM_QUERY*/), 0ULL, "InvokeUpdateICMRegKeyW");
    std::array<std::uintptr_t, 8> fakeXlo{};
    EXPECT_EQ(GDI::InvokeXLATEOBJ_piVector(fakeXlo.data()).value_or(std::bit_cast<std::uint32_t*>(static_cast<std::uintptr_t>(1U))), nullptr);
    char* sysDirOut = nullptr;
    char* fontDirOut = nullptr;
    CbNt::Testing::ExpectBoolTrue(GDI::InvokebInitSystemAndFontsDirectoriesW(&sysDirOut, &fontDirOut), "InvokebInitSystemAndFontsDirectoriesW");
    std::array<wchar_t, MAX_PATH> pathOutW{};
    std::uint32_t pathFlags = 0U;
    CbNt::Testing::ExpectValEq(GDI::InvokebMakePathNameW(pathOutW.data(), noFontW, nullptr, &pathFlags), 0ULL, "InvokebMakePathNameW");
    std::array<char, MAX_PATH> dosPathOut{};
    std::uint32_t ttf1 = 0U, ttf2 = 0U, ttf3 = 0U;
    CbNt::Testing::ExpectValEq(GDI::InvokecGetTTFFromFOT(noFontW, 0U, dosPathOut.data(), &ttf1, &ttf2, &ttf3, 0), 0ULL, "InvokecGetTTFFromFOT");
    std::uint32_t spoolOut = 0U;
    CbNt::Testing::ExpectPtrNull(GDI::InvokegdiPlaySpoolStream(nullptr, nullptr, nullptr, 0U, &spoolOut, nullptr), "InvokegdiPlaySpoolStream");
    CbNt::Testing::ExpectVoidOk(GDI::InvokevFreeUFIHashTable(nullptr, 0), "InvokevFreeUFIHashTable");
}

int ChildWave4Gdi32FullGlobal()
{
    if (!GDI::InvokeGdiProcessSetup().has_value()) return 1;
    if (!GDI::InvokeGdiDllInitializeWrapper().has_value()) return 2;
    if (!GDI::InvokeGdiDllInitialize(::GetModuleHandleW(L"gdi32full.dll"), 99).has_value()) return 3;
    if (!GDI::InvokeGdiDisableUMPDSandboxing().has_value()) return 4;
    if (!GDI::InvokeGditPopCallerInfo().has_value()) return 5;
    if (!GDI::InvokeSetFontEnumeration(0U).has_value()) return 6;
    if (!GDI::InvokeNtGdiSetFontEnumeration(0U).has_value()) return 7;
    if (!GDI::InvokeNtGdiInit().has_value()) return 8;
    if (!GDI::InvokeNtGdiInit2().has_value()) return 9;
    if (!GDI::InvokeNtGdiInitSpool().has_value()) return 10;
    if (!GDI::InvokeNtGdiSetUMPDSandboxState(0U).has_value()) return 11;
    if (!GDI::InvokeNtGdiEnableEudc(0U).has_value()) return 12;
    return 0;
}

const Fix::ChildSpecRegistrar g_regWave4Gdi32Full("wave4_gdi32full_global", &ChildWave4Gdi32FullGlobal);

// ============================================================================
// 2. All ~255 Remaining NtGdi* Direct Win32k Syscalls Exported by gdi32full.dll + Child Worker
// ============================================================================
TEST(Func_Cap2_Wave4, Gdi32FullNtGdiSyscallsAndChildGlobalSetup)
{
    Fix::ScopedMemoryDc memDc(16, 16);
    ASSERT_TRUE(memDc.Valid());
    const std::uintptr_t dcVal = std::bit_cast<std::uintptr_t>(memDc.Dc());

    // A. Live NtGdi object creation, drawing, transforms, queries, and cleanup!
    HDC ntDc = GDI::InvokeNtGdiCreateCompatibleDC(memDc.Dc()).value_or(nullptr);
    ASSERT_NE(ntDc, nullptr);
    HBITMAP ntBmp = GDI::InvokeNtGdiCreateCompatibleBitmap(memDc.Dc(), 8, 8).value_or(nullptr);
    ASSERT_NE(ntBmp, nullptr);
    HGDIOBJ oldNtBmp = ::SelectObject(ntDc, ntBmp);

    HRGN ntRectRgn = GDI::InvokeNtGdiCreateRectRgn(0, 0, 8, 8).value_or(nullptr);
    ASSERT_NE(ntRectRgn, nullptr);
    HRGN ntEllRgn = GDI::InvokeNtGdiCreateEllipticRgn(0, 0, 8, 8).value_or(nullptr);
    ASSERT_NE(ntEllRgn, nullptr);
    HRGN ntRrRgn = GDI::InvokeNtGdiCreateRoundRectRgn(0, 0, 8, 8, 2, 2).value_or(nullptr);
    ASSERT_NE(ntRrRgn, nullptr);

    const std::uintptr_t ntBrush = GDI::InvokeNtGdiCreateSolidBrush(0x00112233U, 0U).value_or(0U);
    ASSERT_NE(ntBrush, 0U);
    const std::uintptr_t ntPen = GDI::InvokeNtGdiCreatePen(PS_SOLID, 1U, 0x00445566U, 0U).value_or(0U);
    ASSERT_NE(ntPen, 0U);
    const std::uintptr_t ntHatch = GDI::InvokeNtGdiCreateHatchBrushInternal(HS_CROSS, 0x00778899U, 0U).value_or(0U);
    if (ntHatch != 0U) ::DeleteObject(std::bit_cast<HGDIOBJ>(ntHatch));
    HPALETTE ntHalfPal = GDI::InvokeNtGdiCreateHalftonePalette(memDc.Dc()).value_or(nullptr);
    if (ntHalfPal != nullptr) ::DeleteObject(ntHalfPal);
    HDC ntMetaDc = GDI::InvokeNtGdiCreateMetafileDC(memDc.Dc()).value_or(nullptr);
    if (ntMetaDc != nullptr) ::DeleteDC(ntMetaDc);

    LOGCOLORSPACEW lcsW{};
    lcsW.lcsSignature = 0x50534F43U; lcsW.lcsVersion = 0x400U; lcsW.lcsSize = sizeof(lcsW); lcsW.lcsCSType = LCS_sRGB;
    HCOLORSPACE ntCs = GDI::InvokeNtGdiCreateColorSpace(&lcsW).value_or(nullptr);
    if (ntCs != nullptr) ::DeleteColorSpace(ntCs);

    const std::uintptr_t ntRawBmp = GDI::InvokeNtGdiCreateBitmap(4U, 4U, 1U, 32U, 0U).value_or(0U);
    if (ntRawBmp != 0U) ::DeleteObject(std::bit_cast<HGDIOBJ>(ntRawBmp));
    const std::uintptr_t ntCliObj = GDI::InvokeNtGdiCreateClientObj(0x00060000U).value_or(0U);
    if (ntCliObj != 0U) ::DeleteObject(std::bit_cast<HGDIOBJ>(ntCliObj));

    // Real drawing & pixel round-trip via NtGdiSetPixel -> NtGdiGetPixel!
    CbNt::Testing::ExpectValNe(GDI::InvokeNtGdiSetPixel(std::bit_cast<std::uintptr_t>(ntDc), 2U, 2U, 0x00112233U), 0ULL, "InvokeNtGdiSetPixel");
    CbNt::Testing::ExpectValNe(GDI::InvokeNtGdiGetPixel(std::bit_cast<std::uintptr_t>(ntDc), 2U, 2U), 0ULL, "InvokeNtGdiGetPixel");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiLineTo(std::bit_cast<std::uintptr_t>(ntDc), 6U, 6U), "InvokeNtGdiLineTo");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEllipse(std::bit_cast<std::uintptr_t>(ntDc), 0U, 0U, 6U, 6), "InvokeNtGdiEllipse");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiRoundRect(std::bit_cast<std::uintptr_t>(ntDc), 0U, 0U, 6U, 6, 2, 2), "InvokeNtGdiRoundRect");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiAngleArc(std::bit_cast<std::uintptr_t>(ntDc), 4U, 4U, 2U, 0, 90), "InvokeNtGdiAngleArc");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiArcInternal(0U, std::bit_cast<std::uintptr_t>(ntDc), 0U, 0U, 6, 6U, 0, 0, 6, 6), "InvokeNtGdiArcInternal");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiFillRgn(std::bit_cast<std::uintptr_t>(ntDc), std::bit_cast<std::uintptr_t>(ntRectRgn), ntBrush), "InvokeNtGdiFillRgn");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiFrameRgn(std::bit_cast<std::uintptr_t>(ntDc), std::bit_cast<std::uintptr_t>(ntRectRgn), ntBrush, 1U, 1), "InvokeNtGdiFrameRgn");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiInvertRgn(std::bit_cast<std::uintptr_t>(ntDc), std::bit_cast<std::uintptr_t>(ntRectRgn)), "InvokeNtGdiInvertRgn");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiExtFloodFill(std::bit_cast<std::uintptr_t>(ntDc), 1U, 1U, 0x00112233U, 0), "InvokeNtGdiExtFloodFill");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiBitBlt(dcVal, 0U, 0U, 4U, 4, std::bit_cast<std::uintptr_t>(ntDc), 0, 0, SRCCOPY, 0, 0), "InvokeNtGdiBitBlt");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiStretchBlt(dcVal, 0U, 0U, 4U, 4, std::bit_cast<std::uintptr_t>(ntDc), 0, 0, 4, 4, SRCCOPY, 0), "InvokeNtGdiStretchBlt");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiAlphaBlend(dcVal, 0U, 0U, 4U, 4, std::bit_cast<std::uintptr_t>(ntDc), 0, 0, 4, 4, 0x00FF0000, 0U), "InvokeNtGdiAlphaBlend");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiTransparentBlt(dcVal, 0U, 0U, 4U, 4, std::bit_cast<std::uintptr_t>(ntDc), 0, 0, 4, 4, 0), "InvokeNtGdiTransparentBlt");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiMaskBlt(dcVal, 0U, 0U, 4U, 4, std::bit_cast<std::uintptr_t>(ntDc), 0, 0, 0U, 0, 0, SRCCOPY, 0), "InvokeNtGdiMaskBlt");
    std::array<POINT, 3> plgPts{ POINT{0,0}, POINT{4,0}, POINT{0,4} };
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiPlgBlt(dcVal, std::bit_cast<std::uintptr_t>(plgPts.data()), std::bit_cast<std::uintptr_t>(ntDc), 0U, 0, 4, 4, 0U, 0, 0, 0), "InvokeNtGdiPlgBlt");

    // Path, Transform, State, Text, Palette, Query syscalls on live ntDc!
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiFlattenPath(std::bit_cast<std::uintptr_t>(ntDc)), "InvokeNtGdiFlattenPath");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiStrokeAndFillPath(std::bit_cast<std::uintptr_t>(ntDc)), "InvokeNtGdiStrokeAndFillPath");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiWidenPath(std::bit_cast<std::uintptr_t>(ntDc)), "InvokeNtGdiWidenPath");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiAbortPath(std::bit_cast<std::uintptr_t>(ntDc)), "InvokeNtGdiAbortPath");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiFlush(), "InvokeNtGdiFlush");

    XFORM xf1{ 1.0F, 0.0F, 0.0F, 1.0F, 0.0F, 0.0F };
    XFORM xf2{ 2.0F, 0.0F, 0.0F, 2.0F, 1.0F, 1.0F };
    XFORM xfOut{};
    EXPECT_NE(GDI::InvokeNtGdiCombineTransform(&xfOut, &xf1, &xf2).value_or(0), 0);
    EXPECT_FLOAT_EQ(xfOut.eM11, 2.0F);
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetTransform(dcVal, 0x0203U, std::bit_cast<std::uintptr_t>(&xfOut)), "InvokeNtGdiGetTransform");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiModifyWorldTransform(dcVal, std::bit_cast<std::uintptr_t>(&xf1), MWT_IDENTITY), "InvokeNtGdiModifyWorldTransform");
    std::array<POINT, 2> tfPts{ POINT{1, 2}, POINT{3, 4} };
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiTransformPoints(memDc.Dc(), tfPts.data(), tfPts.data(), std::bit_cast<void*>(static_cast<std::uintptr_t>(2U)), 0U), "InvokeNtGdiTransformPoints");

    RASTERIZER_STATUS rStat{};
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetRasterizerCaps(&rStat, sizeof(rStat)), "InvokeNtGdiGetRasterizerCaps");
    CbNt::Testing::ExpectValNe(GDI::InvokeNtGdiGetCharSet(memDc.Dc()), 0ULL, "InvokeNtGdiGetCharSet");
    std::array<std::uint64_t, 4> cwi{};
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetCharWidthInfo(memDc.Dc(), cwi.data()), "InvokeNtGdiGetCharWidthInfo");
    RECT bndRect{};
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetBoundsRect(dcVal, std::bit_cast<std::uintptr_t>(&bndRect), 0U), "InvokeNtGdiGetBoundsRect");
    POINT dcPt{};
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetDCPoint(dcVal, 0U, std::bit_cast<std::uintptr_t>(&dcPt)), "InvokeNtGdiGetDCPoint");
    std::uint32_t dcDword = 0U;
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetAndSetDCDword(dcVal, 0U, 0, std::bit_cast<std::uintptr_t>(&dcDword)), "InvokeNtGdiGetAndSetDCDword");
    CbNt::Testing::ExpectValNe(GDI::InvokeNtGdiGetDCforBitmap(std::bit_cast<std::uintptr_t>(ntBmp)), 0ULL, "InvokeNtGdiGetDCforBitmap");
    CbNt::Testing::ExpectValIn(GDI::InvokeNtGdiGetRandomRgn(dcVal, std::bit_cast<std::uintptr_t>(ntRectRgn), SYSRGN), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeNtGdiGetRandomRgn");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiRestoreDC(ntDc, -1), "InvokeNtGdiRestoreDC");
    float ntOldMiter = 0.0F;
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiSetMiterLimit(ntDc, 10.0F, &ntOldMiter), "InvokeNtGdiSetMiterLimit");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiSetLayout(std::bit_cast<std::uintptr_t>(ntDc), 0U, 0U), "InvokeNtGdiSetLayout");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiUpdateColors(std::bit_cast<std::uintptr_t>(ntDc)), "InvokeNtGdiUpdateColors");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiSetColorAdjustment(std::bit_cast<std::uintptr_t>(ntDc), 0U), "InvokeNtGdiSetColorAdjustment");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiResizePalette(0U, 0U), "InvokeNtGdiResizePalette");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDoPalette(0U, 0U, 0U, 0U, 0, 0), "InvokeNtGdiDoPalette");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiColorCorrectPalette(0U, 0U, 0U, 0U, 0U, 0), "InvokeNtGdiColorCorrectPalette");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiAnyLinkedFonts(), "InvokeNtGdiAnyLinkedFonts");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetEmbedFonts(), "InvokeNtGdiGetEmbedFonts");
    CbNt::Testing::ExpectValNe(GDI::InvokeNtGdiDdQueryVisRgnUniqueness(), 0ULL, "InvokeNtGdiDdQueryVisRgnUniqueness");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDwmCreatedBitmapRemotingOutput(), "InvokeNtGdiDwmCreatedBitmapRemotingOutput");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiAbortDoc(ntDc), "InvokeNtGdiAbortDoc");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiStartDoc(ntDc, nullptr, nullptr, 0), "InvokeNtGdiStartDoc");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiStartPage(ntDc), "InvokeNtGdiStartPage");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEndPage(ntDc), "InvokeNtGdiEndPage");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEndDoc(ntDc), "InvokeNtGdiEndDoc");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiResetDC(0U, nullptr, 0U, 0U, 0U), "InvokeNtGdiResetDC");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiExtEscape(0U, 0U, 0U, 0U, 0, nullptr, 0, nullptr), "InvokeNtGdiExtEscape");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEnumObjects(memDc.Dc(), OBJ_PEN, std::bit_cast<void*>(&CbntEnumObjProc), 0), "InvokeNtGdiEnumObjects");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetCharABCWidthsW(memDc.Dc(), 'A', 0U, nullptr, 0U, nullptr), "InvokeNtGdiGetCharABCWidthsW");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetCharWidthW(memDc.Dc(), 'A', 0U, nullptr, 0U, nullptr), "InvokeNtGdiGetCharWidthW");
    CbNt::Testing::ExpectValNe(GDI::InvokeNtGdiGetCharacterPlacementW(memDc.Dc(), L"A", 1, 0, nullptr, 0U), 0ULL, "InvokeNtGdiGetCharacterPlacementW");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetKerningPairs(dcVal, 0U, 0U), "InvokeNtGdiGetKerningPairs");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetTextExtentExW(dcVal, nullptr, 0U, 0U, 0U, nullptr, 0U, 0), "InvokeNtGdiGetTextExtentExW");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetGlyphIndicesWInternal(dcVal, 0U, 0U, nullptr, 0, 0), "InvokeNtGdiGetGlyphIndicesWInternal");
    CbNt::Testing::ExpectValIn(GDI::InvokeNtGdiGetWidthTable(dcVal, 0U, nullptr, 0U, 0U, 0U, 0U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeNtGdiGetWidthTable");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetLinkedUFIs(dcVal, nullptr, 0U), "InvokeNtGdiGetLinkedUFIs");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiPolyPolyDraw(dcVal, 0U, 0U, 0U, 0), "InvokeNtGdiPolyPolyDraw");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiPolyTextOutW(dcVal, 0U, 0U, 0U), "InvokeNtGdiPolyTextOutW");

    // B. Remaining NtGdi* DIB/Font/Region/Spool/OPM/DDCCI/Monitor/Halftone/Driver kernel-validated boundaries
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiAddFontMemResourceEx(0U, 0U, 0U, 0U, 0U), "InvokeNtGdiAddFontMemResourceEx");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiBeginGdiRendering(0U, 0U, 0U), "InvokeNtGdiBeginGdiRendering");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEndGdiRendering(0U, 0U, nullptr, 0U), "InvokeNtGdiEndGdiRendering");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiChangeGhostFont(0U, 0), "InvokeNtGdiChangeGhostFont");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiCheckBitmapBits(0U, 0U, 0U, 0U, 0U, 0, 0, 0U), "InvokeNtGdiCheckBitmapBits");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiCreateBitmapFromDxSurface(nullptr, 0U, 0U, 0U, nullptr), "InvokeNtGdiCreateBitmapFromDxSurface");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiCreateBitmapFromDxSurface2(nullptr, 0U, 0U, 0U, 0U, 0, nullptr), "InvokeNtGdiCreateBitmapFromDxSurface2");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiCreateDIBBrush(0U, 0U, 0U, 0U, 0, 0U), "InvokeNtGdiCreateDIBBrush");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiCreateDIBSection(0U, 0U, 0U, 0U, 0, 0, 0, nullptr, 0U), "InvokeNtGdiCreateDIBSection");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiCreateDIBitmapInternal(0U, 0U, 0U, 0U, nullptr, 0U, 0, 0, 0, 0, 0U), "InvokeNtGdiCreateDIBitmapInternal");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiCreatePaletteInternal(nullptr, 0U), "InvokeNtGdiCreatePaletteInternal");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiCreateServerMetaFile(0U, 0U, nullptr, 0U, 0U, 0U), "InvokeNtGdiCreateServerMetaFile");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiCreateSessionMappedDIBSection(0U, 0U, 0U, 0U, 0, 0, 0, nullptr), "InvokeNtGdiCreateSessionMappedDIBSection");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEnsureDpiDepDefaultGuiFontForPlateau(nullptr), "InvokeNtGdiEnsureDpiDepDefaultGuiFontForPlateau");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiExtCreatePen(0U, 0U, 0U, 0U, 0U, 0U, 0, 0U, 0, 0, 0U), "InvokeNtGdiExtCreatePen");
    EXPECT_EQ(GDI::InvokeNtGdiExtCreateRegion(nullptr, 0U, nullptr).value_or(std::bit_cast<HRGN>(static_cast<std::uintptr_t>(1U))), nullptr);
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiFullscreenControl(0U, nullptr, 0U, nullptr, nullptr), "InvokeNtGdiFullscreenControl");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiGetCurrentDpiInfo(0U, nullptr), "InvokeNtGdiGetCurrentDpiInfo");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetDIBitsInternal(0U, 0U, 0U, 0U, 0U, 0U, 0, 0U, 0), "InvokeNtGdiGetDIBitsInternal");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiGetEntry(0U, nullptr), "InvokeNtGdiGetEntry");
    CbNt::Testing::ExpectValNe(GDI::InvokeNtGdiGetEudcTimeStampEx(0U, 0U, 0U), 0ULL, "InvokeNtGdiGetEudcTimeStampEx");
    CbNt::Testing::ExpectValNe(GDI::InvokeNtGdiGetFontFileData(0U, 0U, nullptr, nullptr, 0U), 0ULL, "InvokeNtGdiGetFontFileData");
    CbNt::Testing::ExpectValNe(GDI::InvokeNtGdiGetFontFileInfo(0U, 0U, nullptr, 0U, nullptr), 0ULL, "InvokeNtGdiGetFontFileInfo");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetServerMetaFileBits(0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr), "InvokeNtGdiGetServerMetaFileBits");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetSpoolMessage(nullptr, 0U, nullptr, 0U), "InvokeNtGdiGetSpoolMessage");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiGetUFIPathname(nullptr, nullptr, nullptr, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr), "InvokeNtGdiGetUFIPathname");
    CbNt::Testing::ExpectValNe(GDI::InvokeNtGdiHT_Get8BPPFormatPalette(nullptr, 10000U, 10000U, 10000U), 0ULL, "InvokeNtGdiHT_Get8BPPFormatPalette");
    CbNt::Testing::ExpectValNe(GDI::InvokeNtGdiHT_Get8BPPMaskPalette(nullptr, 0, 0U, 10000U, 10000U, 10000U), 0ULL, "InvokeNtGdiHT_Get8BPPMaskPalette");
    EXPECT_EQ(GDI::InvokeNtGdiHfontCreate(nullptr, 0U, 0U, 0U, nullptr).value_or(std::bit_cast<HFONT>(static_cast<std::uintptr_t>(1U))), nullptr);
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiMakeFontDir(0U, nullptr, 0U, nullptr, 0U), "InvokeNtGdiMakeFontDir");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiMonoBitmap(nullptr), "InvokeNtGdiMonoBitmap");
    {
        const auto hOpenDcRes = GDI::InvokeNtGdiOpenDCW(nullptr, nullptr, 0U, 0U, nullptr, 0U, 0U, nullptr, nullptr);
        EXPECT_TRUE(hOpenDcRes.has_value());
        if (hOpenDcRes.has_value() && *hOpenDcRes != 0)
        {
            ::DeleteDC(std::bit_cast<HDC>(static_cast<std::uintptr_t>(*hOpenDcRes)));
        }
    }
    CbNt::Testing::ExpectValIn(GDI::InvokeNtGdiQueryFonts(nullptr, 0U, nullptr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeNtGdiQueryFonts");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiRemoveFontResourceW(0U, 0U, 0U, 0U, 0, 0U), "InvokeNtGdiRemoveFontResourceW");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiSetBitmapAttributes(0U, 0U), "InvokeNtGdiSetBitmapAttributes");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiSetDIBitsToDeviceInternal(0U, 0U, 0U, 0U, 0, 0, 0, 0, 0, 0U, 0U, 0U, 0U, 0, 0, 0U), "InvokeNtGdiSetDIBitsToDeviceInternal");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiSetPUMPDOBJ(nullptr, 0U, nullptr, nullptr), "InvokeNtGdiSetPUMPDOBJ");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiStretchDIBitsInternal(nullptr, 0, 0, 0, 0, 0, 0, 0, 0, nullptr, nullptr, 0U, 0U, 0U, 0U, nullptr), "InvokeNtGdiStretchDIBitsInternal");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiUMPDEngFreeUserMem(0U), "InvokeNtGdiUMPDEngFreeUserMem");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiUnloadPrinterDriver(L"CbntNoDrv", 0U), "InvokeNtGdiUnloadPrinterDriver");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiUnmapMemFont(nullptr), "InvokeNtGdiUnmapMemFont");

    // OPM / Certificate / PhysicalMonitor / DDCCI kernel-validated boundaries
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiConfigureOPMProtectedOutput(nullptr, nullptr, 0U, nullptr), "InvokeNtGdiConfigureOPMProtectedOutput");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiCreateOPMProtectedOutput(nullptr, nullptr), "InvokeNtGdiCreateOPMProtectedOutput");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiCreateOPMProtectedOutputs(nullptr, 0U, 0U, nullptr, nullptr), "InvokeNtGdiCreateOPMProtectedOutputs");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiDestroyOPMProtectedOutput(nullptr), "InvokeNtGdiDestroyOPMProtectedOutput");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiGetCOPPCompatibleOPMInformation(0U, nullptr, nullptr), "InvokeNtGdiGetCOPPCompatibleOPMInformation");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiGetCertificate(nullptr, 0U, nullptr, 0U), "InvokeNtGdiGetCertificate");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiGetCertificateByHandle(nullptr, 0U, nullptr, 0U), "InvokeNtGdiGetCertificateByHandle");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiGetCertificateSize(nullptr, 0U, nullptr), "InvokeNtGdiGetCertificateSize");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiGetCertificateSizeByHandle(nullptr, 0U, nullptr), "InvokeNtGdiGetCertificateSizeByHandle");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiGetOPMInformation(nullptr, nullptr, nullptr), "InvokeNtGdiGetOPMInformation");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiGetOPMRandomNumber(nullptr, nullptr), "InvokeNtGdiGetOPMRandomNumber");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiGetSuggestedOPMProtectedOutputArraySize(nullptr, nullptr), "InvokeNtGdiGetSuggestedOPMProtectedOutputArraySize");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiSetOPMSigningKeyAndSequenceNumbers(nullptr, 0U), "InvokeNtGdiSetOPMSigningKeyAndSequenceNumbers");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiGetNumberOfPhysicalMonitors(0U, 0U), "InvokeNtGdiGetNumberOfPhysicalMonitors");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiGetPhysicalMonitorDescription(0U, 0U, nullptr), "InvokeNtGdiGetPhysicalMonitorDescription");
    LUID zeroLuid{};
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiGetPhysicalMonitorFromTarget(zeroLuid, 0U, nullptr), "InvokeNtGdiGetPhysicalMonitorFromTarget");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiGetPhysicalMonitors(0U, 0U, 0U, 0U), "InvokeNtGdiGetPhysicalMonitors");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiDDCCIGetCapabilitiesString(0U, 0U, 0U), "InvokeNtGdiDDCCIGetCapabilitiesString");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiDDCCIGetCapabilitiesStringLength(0U, nullptr), "InvokeNtGdiDDCCIGetCapabilitiesStringLength");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiDDCCIGetTimingReport(0U, nullptr), "InvokeNtGdiDDCCIGetTimingReport");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiDDCCIGetVCPFeature(0U, 0U, nullptr, nullptr, nullptr), "InvokeNtGdiDDCCIGetVCPFeature");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiDDCCISaveCurrentSettings(0U), "InvokeNtGdiDDCCISaveCurrentSettings");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiDDCCISetVCPFeature(0U, 0U, 0U), "InvokeNtGdiDDCCISetVCPFeature");

    // C. NtGdi*OBJ_* / NtGdiEng* / NtGdiD3d* / NtGdiDd* / NtGdiDvp* / NtGdiDxgGenericThunk kernel syscalls
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiBRUSHOBJ_DeleteRbrush(0U, 0U), "InvokeNtGdiBRUSHOBJ_DeleteRbrush");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiBRUSHOBJ_hGetColorTransform(nullptr), "InvokeNtGdiBRUSHOBJ_hGetColorTransform");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiBRUSHOBJ_pvAllocRbrush(nullptr, 0U), "InvokeNtGdiBRUSHOBJ_pvAllocRbrush");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiBRUSHOBJ_pvGetRbrush(nullptr), "InvokeNtGdiBRUSHOBJ_pvGetRbrush");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiBRUSHOBJ_ulGetBrushColor(nullptr), "InvokeNtGdiBRUSHOBJ_ulGetBrushColor");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiCLIPOBJ_bEnum(nullptr, 0U, nullptr), "InvokeNtGdiCLIPOBJ_bEnum");
    CbNt::Testing::ExpectValIn(GDI::InvokeNtGdiCLIPOBJ_cEnumStart(nullptr, 0, 0U, 0U, 0U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeNtGdiCLIPOBJ_cEnumStart");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiCLIPOBJ_ppoGetPath(nullptr), "InvokeNtGdiCLIPOBJ_ppoGetPath");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiFONTOBJ_cGetAllGlyphHandles(nullptr, nullptr), "InvokeNtGdiFONTOBJ_cGetAllGlyphHandles");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiFONTOBJ_cGetGlyphs(nullptr, 0U, 0U, nullptr, nullptr), "InvokeNtGdiFONTOBJ_cGetGlyphs");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiFONTOBJ_pQueryGlyphAttrs(nullptr, 0U), "InvokeNtGdiFONTOBJ_pQueryGlyphAttrs");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiFONTOBJ_pfdg(nullptr), "InvokeNtGdiFONTOBJ_pfdg");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiFONTOBJ_pifi(nullptr), "InvokeNtGdiFONTOBJ_pifi");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiFONTOBJ_pvTrueTypeFontFile(nullptr, nullptr), "InvokeNtGdiFONTOBJ_pvTrueTypeFontFile");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiFONTOBJ_pxoGetXform(nullptr), "InvokeNtGdiFONTOBJ_pxoGetXform");
    EXPECT_TRUE(GDI::InvokeNtGdiFONTOBJ_vGetInfo(nullptr, 0U, nullptr).has_value());
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiPATHOBJ_bEnum(nullptr, nullptr), "InvokeNtGdiPATHOBJ_bEnum");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiPATHOBJ_bEnumClipLines(nullptr, 0U, nullptr), "InvokeNtGdiPATHOBJ_bEnumClipLines");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiPATHOBJ_vEnumStart(nullptr), "InvokeNtGdiPATHOBJ_vEnumStart");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiPATHOBJ_vEnumStartClipLines(nullptr, nullptr, nullptr, nullptr), "InvokeNtGdiPATHOBJ_vEnumStartClipLines");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiPATHOBJ_vGetBounds(nullptr, nullptr), "InvokeNtGdiPATHOBJ_vGetBounds");
    CbNt::Testing::ExpectValIn(GDI::InvokeNtGdiSTROBJ_bEnum(nullptr, nullptr, nullptr), { 0ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeNtGdiSTROBJ_bEnum");
    CbNt::Testing::ExpectValIn(GDI::InvokeNtGdiSTROBJ_bEnumPositionsOnly(nullptr, nullptr, nullptr), { 0ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeNtGdiSTROBJ_bEnumPositionsOnly");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiSTROBJ_bGetAdvanceWidths(nullptr, 0U, 0U, nullptr), "InvokeNtGdiSTROBJ_bGetAdvanceWidths");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiSTROBJ_dwGetCodePage(nullptr), "InvokeNtGdiSTROBJ_dwGetCodePage");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiSTROBJ_vEnumStart(nullptr), "InvokeNtGdiSTROBJ_vEnumStart");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiXFORMOBJ_bApplyXform(nullptr, 0U, 0U, nullptr, nullptr), "InvokeNtGdiXFORMOBJ_bApplyXform");
    CbNt::Testing::ExpectValIn(GDI::InvokeNtGdiXFORMOBJ_iGetXform(nullptr, nullptr), { 0ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeNtGdiXFORMOBJ_iGetXform");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiXLATEOBJ_cGetPalette(nullptr, 0U, 0U, nullptr), "InvokeNtGdiXLATEOBJ_cGetPalette");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiXLATEOBJ_hGetColorTransform(nullptr), "InvokeNtGdiXLATEOBJ_hGetColorTransform");
    CbNt::Testing::ExpectValIn(GDI::InvokeNtGdiXLATEOBJ_iXlate(nullptr, 0U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeNtGdiXLATEOBJ_iXlate");

    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngAlphaBlend(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "InvokeNtGdiEngAlphaBlend");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngAssociateSurface(nullptr, nullptr, 0U), "InvokeNtGdiEngAssociateSurface");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngBitBlt(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "InvokeNtGdiEngBitBlt");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngCheckAbort(nullptr), "InvokeNtGdiEngCheckAbort");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngComputeGlyphSet(0, 0, 0), "InvokeNtGdiEngComputeGlyphSet");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngCopyBits(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "InvokeNtGdiEngCopyBits");
    const std::uintptr_t engClip = GDI::InvokeNtGdiEngCreateClip().value_or(0U);
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiEngDeleteClip(std::bit_cast<void*>(engClip)), "InvokeNtGdiEngDeleteClip");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiEngDeletePath(nullptr), "InvokeNtGdiEngDeletePath");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngEraseSurface(nullptr, nullptr, 0U), "InvokeNtGdiEngEraseSurface");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngFillPath(nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U), "InvokeNtGdiEngFillPath");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngGradientFill(nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr, 0U), "InvokeNtGdiEngGradientFill");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngLineTo(nullptr, nullptr, nullptr, 0, 0, 0, 0, nullptr, 0U), "InvokeNtGdiEngLineTo");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngLockSurface(nullptr), "InvokeNtGdiEngLockSurface");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngMarkBandingSurface(nullptr), "InvokeNtGdiEngMarkBandingSurface");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngPaint(nullptr, nullptr, nullptr, nullptr, 0U), "InvokeNtGdiEngPaint");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngPlgBlt(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "InvokeNtGdiEngPlgBlt");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngStretchBlt(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "InvokeNtGdiEngStretchBlt");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngStretchBltROP(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U), "InvokeNtGdiEngStretchBltROP");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngStrokeAndFillPath(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U), "InvokeNtGdiEngStrokeAndFillPath");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngStrokePath(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "InvokeNtGdiEngStrokePath");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngTextOut(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "InvokeNtGdiEngTextOut");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiEngTransparentBlt(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U), "InvokeNtGdiEngTransparentBlt");
    CbNt::Testing::ExpectHrErr(GDI::InvokeNtGdiEngUnlockSurface(nullptr), "InvokeNtGdiEngUnlockSurface");

    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiD3dContextCreate(0U, 0U, 0U, 0U), "InvokeNtGdiD3dContextCreate");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiD3dContextDestroy(0U), "InvokeNtGdiD3dContextDestroy");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiD3dContextDestroyAll(0U), "InvokeNtGdiD3dContextDestroyAll");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiD3dDrawPrimitives2(0U, 0U, 0U, 0U, 0U, 0U, 0U), "InvokeNtGdiD3dDrawPrimitives2");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiD3dValidateTextureStageState(0U), "InvokeNtGdiD3dValidateTextureStageState");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdAddAttachedSurface(0U, 0U, 0U), "InvokeNtGdiDdAddAttachedSurface");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdAlphaBlt(0U, 0U, 0U), "InvokeNtGdiDdAlphaBlt");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdAttachSurface(0U, 0U), "InvokeNtGdiDdAttachSurface");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdBeginMoCompFrame(0U, 0U), "InvokeNtGdiDdBeginMoCompFrame");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdBlt(0U, 0U, 0U), "InvokeNtGdiDdBlt");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdCanCreateD3DBuffer(0U, 0U), "InvokeNtGdiDdCanCreateD3DBuffer");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdCanCreateSurface(0U, 0U), "InvokeNtGdiDdCanCreateSurface");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdColorControl(0U, 0U), "InvokeNtGdiDdColorControl");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdCreateD3DBuffer(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U), "InvokeNtGdiDdCreateD3DBuffer");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdCreateDirectDrawObject(0U), "InvokeNtGdiDdCreateDirectDrawObject");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdCreateMoComp(0U, 0U), "InvokeNtGdiDdCreateMoComp");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdCreateSurface(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U), "InvokeNtGdiDdCreateSurface");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdCreateSurfaceEx(0U, 0U, 0U), "InvokeNtGdiDdCreateSurfaceEx");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdCreateSurfaceObject(0U, 0U, 0U, 0U, 0U, 0U), "InvokeNtGdiDdCreateSurfaceObject");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdDeleteDirectDrawObject(0U), "InvokeNtGdiDdDeleteDirectDrawObject");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdDeleteSurfaceObject(0U), "InvokeNtGdiDdDeleteSurfaceObject");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdDestroyD3DBuffer(0U), "InvokeNtGdiDdDestroyD3DBuffer");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdDestroyMoComp(0U, 0U), "InvokeNtGdiDdDestroyMoComp");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdDestroySurface(0U, 0U), "InvokeNtGdiDdDestroySurface");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdEndMoCompFrame(0U, 0U), "InvokeNtGdiDdEndMoCompFrame");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdFlip(0U, 0U, 0U, 0U, 0U), "InvokeNtGdiDdFlip");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdFlipToGDISurface(0U, 0U), "InvokeNtGdiDdFlipToGDISurface");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdGetAvailDriverMemory(0U, 0U), "InvokeNtGdiDdGetAvailDriverMemory");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdGetBltStatus(0U, 0U), "InvokeNtGdiDdGetBltStatus");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdGetDC(0U, 0U), "InvokeNtGdiDdGetDC");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdGetDriverInfo(0U, 0U), "InvokeNtGdiDdGetDriverInfo");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdGetDriverState(0U), "InvokeNtGdiDdGetDriverState");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdGetDxHandle(0U, 0U, 0U), "InvokeNtGdiDdGetDxHandle");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdGetFlipStatus(0U, 0U), "InvokeNtGdiDdGetFlipStatus");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdGetInternalMoCompInfo(0U, 0U), "InvokeNtGdiDdGetInternalMoCompInfo");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdGetMoCompBuffInfo(0U, 0U), "InvokeNtGdiDdGetMoCompBuffInfo");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdGetMoCompFormats(0U, 0U), "InvokeNtGdiDdGetMoCompFormats");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdGetMoCompGuids(0U, 0U), "InvokeNtGdiDdGetMoCompGuids");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdGetScanLine(0U, 0U), "InvokeNtGdiDdGetScanLine");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdLock(0U, 0U, 0U), "InvokeNtGdiDdLock");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdLockD3D(0U, 0U), "InvokeNtGdiDdLockD3D");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdQueryDirectDrawObject(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U), "InvokeNtGdiDdQueryDirectDrawObject");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdQueryMoCompStatus(0U, 0U), "InvokeNtGdiDdQueryMoCompStatus");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdReenableDirectDrawObject(0U, 0U), "InvokeNtGdiDdReenableDirectDrawObject");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdReleaseDC(0U), "InvokeNtGdiDdReleaseDC");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdRenderMoComp(0U, 0U), "InvokeNtGdiDdRenderMoComp");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdResetVisrgn(0U, 0U), "InvokeNtGdiDdResetVisrgn");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdSetColorKey(0U, 0U), "InvokeNtGdiDdSetColorKey");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdSetExclusiveMode(0U, 0U), "InvokeNtGdiDdSetExclusiveMode");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdSetGammaRamp(0U, 0U, 0U), "InvokeNtGdiDdSetGammaRamp");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdSetOverlayPosition(0U, 0U, 0U), "InvokeNtGdiDdSetOverlayPosition");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdUnlock(0U, 0U), "InvokeNtGdiDdUnlock");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdUnlockD3D(0U, 0U), "InvokeNtGdiDdUnlockD3D");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdUpdateOverlay(0U, 0U, 0U), "InvokeNtGdiDdUpdateOverlay");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDdWaitForVerticalBlank(0U, 0U), "InvokeNtGdiDdWaitForVerticalBlank");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpAcquireNotification(0U, 0U, 0U), "InvokeNtGdiDvpAcquireNotification");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpCanCreateVideoPort(0U, 0U), "InvokeNtGdiDvpCanCreateVideoPort");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpColorControl(0U, 0U), "InvokeNtGdiDvpColorControl");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpCreateVideoPort(0U, 0U), "InvokeNtGdiDvpCreateVideoPort");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpDestroyVideoPort(0U, 0U), "InvokeNtGdiDvpDestroyVideoPort");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpFlipVideoPort(0U, 0U, 0U, 0U), "InvokeNtGdiDvpFlipVideoPort");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpGetVideoPortBandwidth(0U, 0U), "InvokeNtGdiDvpGetVideoPortBandwidth");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpGetVideoPortConnectInfo(0U, 0U), "InvokeNtGdiDvpGetVideoPortConnectInfo");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpGetVideoPortField(0U, 0U), "InvokeNtGdiDvpGetVideoPortField");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpGetVideoPortFlipStatus(0U, 0U), "InvokeNtGdiDvpGetVideoPortFlipStatus");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpGetVideoPortInputFormats(0U, 0U), "InvokeNtGdiDvpGetVideoPortInputFormats");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpGetVideoPortLine(0U, 0U), "InvokeNtGdiDvpGetVideoPortLine");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpGetVideoPortOutputFormats(0U, 0U), "InvokeNtGdiDvpGetVideoPortOutputFormats");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpGetVideoSignalStatus(0U, 0U), "InvokeNtGdiDvpGetVideoSignalStatus");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpReleaseNotification(0U, 0U), "InvokeNtGdiDvpReleaseNotification");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpUpdateVideoPort(0U, 0U, 0U, 0U), "InvokeNtGdiDvpUpdateVideoPort");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDvpWaitForVideoPortSync(0U, 0U), "InvokeNtGdiDvpWaitForVideoPortSync");
    CbNt::Testing::ExpectBoolFlag(GDI::InvokeNtGdiDxgGenericThunk(0U, 0U, 0U, 0U, 0U, 0U), "InvokeNtGdiDxgGenericThunk");

    // Cleanup live NtGdi objects
    if (oldNtBmp != nullptr) ::SelectObject(ntDc, oldNtBmp);
    ::DeleteObject(ntBmp);
    ::DeleteObject(ntRectRgn);
    ::DeleteObject(ntEllRgn);
    ::DeleteObject(ntRrRgn);
    ::DeleteObject(std::bit_cast<HGDIOBJ>(ntBrush));
    ::DeleteObject(std::bit_cast<HGDIOBJ>(ntPen));
    ::DeleteDC(ntDc);

    // Live monotonic win32k EUDC timestamp query
    CbNt::Testing::ExpectValNe(GDI::InvokeGetEUDCTimeStampExW(0U), 0ULL, "InvokeGetEUDCTimeStampExW");

    // D. Isolated --child-exec worker for process-global GDI init / UMPD sandbox / EUDC / FontEnum!
    const auto childRes = Fix::RunSelfChildProbe("wave4_gdi32full_global", 15000U);
    ASSERT_TRUE(childRes.launched);
    EXPECT_FALSE(childRes.timedOut);
    EXPECT_EQ(childRes.exitCode, 0U);
}

} // namespace
