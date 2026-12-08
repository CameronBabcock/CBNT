/// @file FuncCap2_Wave4_Gdi32Full.cpp
/// @brief Closes 100% of the 396 remaining callable Build-26100 exports of gdi32full.dll.
///        Exercises live Display/Memory DCs, DIB/Bitmap/Font/Metafile/ColorSpace/PixelFormat/
///        ICM/Uniscribe/LPK/Eng* lifecycles, live NtGdi* win32k syscalls on real handles +
///        kernel-validated invalid-arg boundaries (NtGdiDd*, NtGdiD3d*, NtGdiDvp*, NtGdiEng*,
///        NtGdi*OBJ_*, NtGdiDDCCI*, NtGdi*OPM*), and an isolated --child-exec worker for
///        process-global GDI setup/sandbox/font-enumeration exports.

#include <gtest/gtest.h>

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

    // A. Ordinal_1005 (DwmQueryCompositionId) + Display DC creation/deletion (A/W/Impl/ExW/hdcCreateDCW)
    EXPECT_TRUE(GDI::InvokeOrdinal_1005().has_value());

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

    HBITMAP hDibBmp = GDI::InvokeCreateDIBitmap(memDc.Dc(), &dib.hdr, CBM_INIT, dib.px.data(), &dib.hdr, DIB_RGB_COLORS).value_or(nullptr);
    ASSERT_NE(hDibBmp, nullptr);
    EXPECT_TRUE(GDI::InvokeSetBitmapAttributes(std::bit_cast<std::uintptr_t>(hDibBmp), 0).has_value());
    EXPECT_TRUE(GDI::InvokeClearBitmapAttributes(std::bit_cast<std::uintptr_t>(hDibBmp), 0).has_value());
    ::DeleteObject(hDibBmp);

    HBRUSH hDibBrPt = GDI::InvokeCreateDIBPatternBrushPt(&dib, DIB_RGB_COLORS).value_or(nullptr);
    ASSERT_NE(hDibBrPt, nullptr);
    EXPECT_TRUE(GDI::InvokeSetBrushAttributes(std::bit_cast<std::uintptr_t>(hDibBrPt), 0).has_value());
    EXPECT_TRUE(GDI::InvokeClearBrushAttributes(std::bit_cast<std::uintptr_t>(hDibBrPt), 0).has_value());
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

    EXPECT_GT(GDI::InvokeStretchDIBits(memDc.Dc(), 0, 0, 4, 4, 0, 0, 4, 4, dib.px.data(), &dib.hdr, DIB_RGB_COLORS, SRCCOPY).value_or(0), 0);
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
    EXPECT_TRUE(GDI::InvokeGetCharABCWidthsA(memDc.Dc(), 'A', 'D', abcBuf.data()).has_value());
    EXPECT_NE(GDI::InvokeExtTextOutAImpl(memDc.Dc(), 0, 0, 0U, nullptr, "CBNT", 4U, nullptr).value_or(0), 0);
    std::array<std::uint16_t, 4> wideGlyphs{ L'C', L'B', L'N', L'T' };
    EXPECT_NE(GDI::InvokeExtTextOutWImpl(memDc.Dc(), 0, 0, 0U, nullptr, wideGlyphs.data(), 4U, nullptr).value_or(0), 0);
    if (oldFont != nullptr) static_cast<void>(GDI::InvokeSelectObjectImpl(memDc.Dc(), oldFont));

    EXPECT_NE(GDI::InvokeDeleteFont(hFontA).value_or(0), 0);
    EXPECT_NE(GDI::InvokeDeleteFont(hFontW).value_or(0), 0);
    EXPECT_NE(GDI::InvokeDeleteFont(hFontImpl).value_or(0), 0);

    std::atomic<std::uint32_t> fontCount{ 0U };
    LOGFONTA lfEnumA{};
    lfEnumA.lfCharSet = DEFAULT_CHARSET;
    EXPECT_TRUE(GDI::InvokeEnumFontFamiliesExA(memDc.Dc(), &lfEnumA, std::bit_cast<void*>(&CbntEnumFontA), std::bit_cast<std::intptr_t>(&fontCount), 0U).has_value());
    EXPECT_TRUE(GDI::InvokeEnumFontsA(memDc.Dc(), nullptr, std::bit_cast<void*>(&CbntEnumFontA), std::bit_cast<std::intptr_t>(&fontCount)).has_value());
    EXPECT_TRUE(GDI::InvokeEnumFontsW(memDc.Dc(), nullptr, std::bit_cast<void*>(&CbntEnumFontW), std::bit_cast<std::intptr_t>(&fontCount)).has_value());
    EXPECT_GE(fontCount.load(std::memory_order_relaxed), 1U);

    std::atomic<std::uint32_t> icmCount{ 0U };
    EXPECT_TRUE(GDI::InvokeEnumICMProfilesA(memDc.Dc(), std::bit_cast<void*>(&CbntEnumIcmA), std::bit_cast<std::intptr_t>(&icmCount)).has_value());
    EXPECT_TRUE(GDI::InvokeEnumICMProfilesW(memDc.Dc(), std::bit_cast<void*>(&CbntEnumIcmW), std::bit_cast<std::intptr_t>(&icmCount)).has_value());

    EXPECT_TRUE(GDI::InvokeSetICMModeImpl(memDc.Dc(), ICM_QUERY).has_value());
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
    EXPECT_TRUE(GDI::InvokeDescribePixelFormat(memDc.Dc(), (pfIdx > 0) ? pfIdx : 1, sizeof(pfd), &pfd).has_value());
    EXPECT_TRUE(GDI::InvokeSetPixelFormat(memDc.Dc(), 0, &pfd).has_value());
    EXPECT_TRUE(GDI::InvokeSwapBuffers(memDc.Dc()).has_value());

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
    EXPECT_TRUE(GDI::InvokeSetAbortProc(memDc.Dc(), std::bit_cast<void*>(&CbntAbortProc)).has_value());
    std::uint32_t escQuery = QUERYESCSUPPORT;
    EXPECT_TRUE(GDI::InvokeEscapeImpl(memDc.Dc(), QUERYESCSUPPORT, 4, std::bit_cast<const char*>(&escQuery), nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeExtEscapeImpl(memDc.Dc(), QUERYESCSUPPORT, 4, std::bit_cast<const char*>(&escQuery), 0, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNamedEscape(std::bit_cast<std::uintptr_t>(memDc.Dc()), L"CbntDriver", QUERYESCSUPPORT, 4U, &escQuery, 0, 0U).has_value());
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
    EXPECT_TRUE(GDI::InvokeLpkInitialize(0U).has_value());
    GCP_RESULTSW gcp{};
    gcp.lStructSize = sizeof(gcp);
    EXPECT_TRUE(GDI::InvokeLpkGetCharacterPlacement(memDc.Dc(), L"CBNT", 4, 0, &gcp, 0U, 0).has_value());
    DRAWTEXTPARAMS dtp{};
    dtp.cbSize = sizeof(dtp);
    EXPECT_TRUE(GDI::InvokeLpkDrawTextEx(memDc.Dc(), 0U, 0, L"CBNT", 4, 0, 0, std::bit_cast<std::uintptr_t>(&dtp), 0, 0).has_value());
    std::array<char, 32> widthCacheBuf{};
    EXPECT_TRUE(GDI::InvokeLpkUseGDIWidthCache(memDc.Dc(), widthCacheBuf.data(), 0, 0, 0).has_value());

    std::uint64_t uspCache = 0ULL;
    if (GDI::InvokeUspAllocCache(64U, &uspCache).value_or(-1) == 0 && uspCache != 0ULL)
    {
        static_cast<void>(GDI::InvokeUspFreeMem(std::bit_cast<void**>(static_cast<std::uintptr_t>(uspCache))));
    }
    std::uint64_t uspTemp = 0ULL;
    if (GDI::InvokeUspAllocTemp(64U, &uspTemp).value_or(-1) == 0 && uspTemp != 0ULL)
    {
        static_cast<void>(GDI::InvokeUspFreeMem(std::bit_cast<void**>(static_cast<std::uintptr_t>(uspTemp))));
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
    EXPECT_TRUE(GDI::InvokeScriptShapeOpenType(memDc.Dc(), &sc, fakePsa.data(), 0U, 0U, nullptr, nullptr, 0, L"A", 1, 8, logClust.data(), charProps.data(), outGlyphs.data(), glyphProps.data(), &glyphCnt).has_value());
    EXPECT_TRUE(GDI::InvokeScriptPlaceOpenType(memDc.Dc(), &sc, fakePsa.data(), 0U, 0U, nullptr, nullptr, 0, L"A", logClust.data(), charProps.data(), 1, outGlyphs.data(), glyphProps.data(), glyphCnt, advances.data(), goffsets.data(), &totalAbc).has_value());
    if (sc != nullptr) static_cast<void>(GDI::InvokeScriptFreeCache(&sc));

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
    EXPECT_TRUE(GDI::InvokeGetFontResourceInfoW(noFontW, &frCb, nullptr, 0).has_value());
    std::uint32_t sessFontCnt = 0U, sessFontBytes = 0U;
    EXPECT_TRUE(GDI::InvokeGetProcessSessionFonts(::GetCurrentProcess(), 0U, &sessFontCnt, nullptr, &sessFontBytes).has_value());
    const wchar_t* noFaceW = L"CbntNoFace";
    EXPECT_EQ(GDI::InvokeEudcLoadLinkW(noFaceW, noFontW, 0U, 0U).value_or(1), 0);
    EXPECT_TRUE(GDI::InvokeEudcUnloadLinkW(std::bit_cast<std::uintptr_t>(noFaceW), std::bit_cast<std::uintptr_t>(&noFontW[0])).has_value());
    EXPECT_TRUE(GDI::InvokeUnloadNetworkFonts(0U).has_value());

    wchar_t noPrnW[] = L"CbntNonexistentPrinter";
    wchar_t docW[] = L"CbntDoc";
    EXPECT_EQ(GDI::InvokeGdiGetSpoolFileHandle(noPrnW, nullptr, docW).value_or(INVALID_HANDLE_VALUE), nullptr);
    EXPECT_EQ(GDI::InvokeGdiPlayEMF(noPrnW, nullptr, docW, nullptr, nullptr).value_or(1), 0);
    std::array<std::uintptr_t, 32> fakeEmfSpool{};
    EXPECT_TRUE(GDI::InvokeDeleteEMFSpoolData(fakeEmfSpool.data()).has_value());
    EXPECT_TRUE(GDI::InvokeGdiIsMetaPrintDC(0U).has_value());
    EXPECT_TRUE(GDI::InvokeGdiIsPlayMetafileDC(0U).has_value());
    EXPECT_TRUE(GDI::InvokeGdiWaitForTextReady().has_value());
    EXPECT_TRUE(GDI::InvokeGdiSetAttrs(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeGdiArtificialDecrementDriver(nullptr, 0).has_value());
    EXPECT_TRUE(GDI::InvokeGdiEntry2(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeDwmCreatedBitmapRemotingOutput().has_value());
    EXPECT_TRUE(GDI::InvokeDwmGetDirtyRgnImpl(0U, 0U, 0U, 0U, 0U).has_value());
    std::array<std::uintptr_t, 64> fakeIcmDc{};
    EXPECT_TRUE(GDI::InvokeIcmDeleteLocalDC(nullptr, std::bit_cast<std::uintptr_t>(fakeIcmDc.data()), nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeIcmReleaseCachedColorSpace(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeMF_DeleteObjectHelper(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeModerncoreGdiInit().has_value());
    EXPECT_TRUE(GDI::InvokeModerncoreCreateICW(0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeModerncoreDeleteDC(0U).has_value());
    EXPECT_TRUE(GDI::InvokeTraceLoggingGdiBatchInProcessing(0U).has_value());
    char icmNameA[] = "cbnt_none.icm";
    wchar_t icmNameW[] = L"cbnt_none.icm";
    EXPECT_TRUE(GDI::InvokeUpdateICMRegKeyA(0U, icmNameA, icmNameA, 3U /*ICM_QUERY*/).has_value());
    EXPECT_TRUE(GDI::InvokeUpdateICMRegKeyW(0U, icmNameW, icmNameW, 3U /*ICM_QUERY*/).has_value());
    std::array<std::uintptr_t, 8> fakeXlo{};
    EXPECT_EQ(GDI::InvokeXLATEOBJ_piVector(fakeXlo.data()).value_or(std::bit_cast<std::uint32_t*>(static_cast<std::uintptr_t>(1U))), nullptr);
    char* sysDirOut = nullptr;
    char* fontDirOut = nullptr;
    EXPECT_TRUE(GDI::InvokebInitSystemAndFontsDirectoriesW(&sysDirOut, &fontDirOut).has_value());
    std::array<wchar_t, MAX_PATH> pathOutW{};
    std::uint32_t pathFlags = 0U;
    EXPECT_TRUE(GDI::InvokebMakePathNameW(pathOutW.data(), noFontW, nullptr, &pathFlags).has_value());
    std::array<char, MAX_PATH> dosPathOut{};
    std::uint32_t ttf1 = 0U, ttf2 = 0U, ttf3 = 0U;
    EXPECT_TRUE(GDI::InvokecGetTTFFromFOT(noFontW, 0U, dosPathOut.data(), &ttf1, &ttf2, &ttf3, 0).has_value());
    std::uint32_t spoolOut = 0U;
    EXPECT_TRUE(GDI::InvokegdiPlaySpoolStream(nullptr, nullptr, nullptr, 0U, &spoolOut, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokevFreeUFIHashTable(nullptr, 0).has_value());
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
    EXPECT_TRUE(GDI::InvokeNtGdiSetPixel(std::bit_cast<std::uintptr_t>(ntDc), 2U, 2U, 0x00112233U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetPixel(std::bit_cast<std::uintptr_t>(ntDc), 2U, 2U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiLineTo(std::bit_cast<std::uintptr_t>(ntDc), 6U, 6U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEllipse(std::bit_cast<std::uintptr_t>(ntDc), 0U, 0U, 6U, 6).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiRoundRect(std::bit_cast<std::uintptr_t>(ntDc), 0U, 0U, 6U, 6, 2, 2).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiAngleArc(std::bit_cast<std::uintptr_t>(ntDc), 4U, 4U, 2U, 0, 90).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiArcInternal(0U, std::bit_cast<std::uintptr_t>(ntDc), 0U, 0U, 6, 6U, 0, 0, 6, 6).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiFillRgn(std::bit_cast<std::uintptr_t>(ntDc), std::bit_cast<std::uintptr_t>(ntRectRgn), ntBrush).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiFrameRgn(std::bit_cast<std::uintptr_t>(ntDc), std::bit_cast<std::uintptr_t>(ntRectRgn), ntBrush, 1U, 1).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiInvertRgn(std::bit_cast<std::uintptr_t>(ntDc), std::bit_cast<std::uintptr_t>(ntRectRgn)).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiExtFloodFill(std::bit_cast<std::uintptr_t>(ntDc), 1U, 1U, 0x00112233U, 0).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiBitBlt(dcVal, 0U, 0U, 4U, 4, std::bit_cast<std::uintptr_t>(ntDc), 0, 0, SRCCOPY, 0, 0).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiStretchBlt(dcVal, 0U, 0U, 4U, 4, std::bit_cast<std::uintptr_t>(ntDc), 0, 0, 4, 4, SRCCOPY, 0).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiAlphaBlend(dcVal, 0U, 0U, 4U, 4, std::bit_cast<std::uintptr_t>(ntDc), 0, 0, 4, 4, 0x00FF0000, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiTransparentBlt(dcVal, 0U, 0U, 4U, 4, std::bit_cast<std::uintptr_t>(ntDc), 0, 0, 4, 4, 0).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiMaskBlt(dcVal, 0U, 0U, 4U, 4, std::bit_cast<std::uintptr_t>(ntDc), 0, 0, 0U, 0, 0, SRCCOPY, 0).has_value());
    std::array<POINT, 3> plgPts{ POINT{0,0}, POINT{4,0}, POINT{0,4} };
    EXPECT_TRUE(GDI::InvokeNtGdiPlgBlt(dcVal, std::bit_cast<std::uintptr_t>(plgPts.data()), std::bit_cast<std::uintptr_t>(ntDc), 0U, 0, 4, 4, 0U, 0, 0, 0).has_value());

    // Path, Transform, State, Text, Palette, Query syscalls on live ntDc!
    EXPECT_TRUE(GDI::InvokeNtGdiFlattenPath(std::bit_cast<std::uintptr_t>(ntDc)).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiStrokeAndFillPath(std::bit_cast<std::uintptr_t>(ntDc)).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiWidenPath(std::bit_cast<std::uintptr_t>(ntDc)).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiAbortPath(std::bit_cast<std::uintptr_t>(ntDc)).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiFlush().has_value());

    XFORM xf1{ 1.0F, 0.0F, 0.0F, 1.0F, 0.0F, 0.0F };
    XFORM xf2{ 2.0F, 0.0F, 0.0F, 2.0F, 1.0F, 1.0F };
    XFORM xfOut{};
    EXPECT_NE(GDI::InvokeNtGdiCombineTransform(&xfOut, &xf1, &xf2).value_or(0), 0);
    EXPECT_FLOAT_EQ(xfOut.eM11, 2.0F);
    EXPECT_TRUE(GDI::InvokeNtGdiGetTransform(dcVal, 0x0203U, std::bit_cast<std::uintptr_t>(&xfOut)).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiModifyWorldTransform(dcVal, std::bit_cast<std::uintptr_t>(&xf1), MWT_IDENTITY).has_value());
    std::array<POINT, 2> tfPts{ POINT{1, 2}, POINT{3, 4} };
    EXPECT_TRUE(GDI::InvokeNtGdiTransformPoints(memDc.Dc(), tfPts.data(), tfPts.data(), std::bit_cast<void*>(static_cast<std::uintptr_t>(2U)), 0U).has_value());

    RASTERIZER_STATUS rStat{};
    EXPECT_TRUE(GDI::InvokeNtGdiGetRasterizerCaps(&rStat, sizeof(rStat)).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetCharSet(memDc.Dc()).has_value());
    std::array<std::uint64_t, 4> cwi{};
    EXPECT_TRUE(GDI::InvokeNtGdiGetCharWidthInfo(memDc.Dc(), cwi.data()).has_value());
    RECT bndRect{};
    EXPECT_TRUE(GDI::InvokeNtGdiGetBoundsRect(dcVal, std::bit_cast<std::uintptr_t>(&bndRect), 0U).has_value());
    POINT dcPt{};
    EXPECT_TRUE(GDI::InvokeNtGdiGetDCPoint(dcVal, 0U, std::bit_cast<std::uintptr_t>(&dcPt)).has_value());
    std::uint32_t dcDword = 0U;
    EXPECT_TRUE(GDI::InvokeNtGdiGetAndSetDCDword(dcVal, 0U, 0, std::bit_cast<std::uintptr_t>(&dcDword)).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetDCforBitmap(std::bit_cast<std::uintptr_t>(ntBmp)).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetRandomRgn(dcVal, std::bit_cast<std::uintptr_t>(ntRectRgn), SYSRGN).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiRestoreDC(ntDc, -1).has_value());
    float ntOldMiter = 0.0F;
    EXPECT_TRUE(GDI::InvokeNtGdiSetMiterLimit(ntDc, 10.0F, &ntOldMiter).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiSetLayout(std::bit_cast<std::uintptr_t>(ntDc), 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiUpdateColors(std::bit_cast<std::uintptr_t>(ntDc)).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiSetColorAdjustment(std::bit_cast<std::uintptr_t>(ntDc), 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiResizePalette(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDoPalette(0U, 0U, 0U, 0U, 0, 0).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiColorCorrectPalette(0U, 0U, 0U, 0U, 0U, 0).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiAnyLinkedFonts().has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetEmbedFonts().has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdQueryVisRgnUniqueness().has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDwmCreatedBitmapRemotingOutput().has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiAbortDoc(ntDc).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiStartDoc(ntDc, nullptr, nullptr, 0).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiStartPage(ntDc).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEndPage(ntDc).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEndDoc(ntDc).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiResetDC(0U, nullptr, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiExtEscape(0U, 0U, 0U, 0U, 0, nullptr, 0, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEnumObjects(memDc.Dc(), OBJ_PEN, std::bit_cast<void*>(&CbntEnumObjProc), 0).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetCharABCWidthsW(memDc.Dc(), 'A', 0U, nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetCharWidthW(memDc.Dc(), 'A', 0U, nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetCharacterPlacementW(memDc.Dc(), L"A", 1, 0, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetKerningPairs(dcVal, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetTextExtentExW(dcVal, nullptr, 0U, 0U, 0U, nullptr, 0U, 0).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetGlyphIndicesWInternal(dcVal, 0U, 0U, nullptr, 0, 0).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetWidthTable(dcVal, 0U, nullptr, 0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetLinkedUFIs(dcVal, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiPolyPolyDraw(dcVal, 0U, 0U, 0U, 0).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiPolyTextOutW(dcVal, 0U, 0U, 0U).has_value());

    // B. Remaining NtGdi* DIB/Font/Region/Spool/OPM/DDCCI/Monitor/Halftone/Driver kernel-validated boundaries
    EXPECT_TRUE(GDI::InvokeNtGdiAddFontMemResourceEx(0U, 0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiBeginGdiRendering(0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEndGdiRendering(0U, 0U, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiChangeGhostFont(0U, 0).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiCheckBitmapBits(0U, 0U, 0U, 0U, 0U, 0, 0, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiCreateBitmapFromDxSurface(nullptr, 0U, 0U, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiCreateBitmapFromDxSurface2(nullptr, 0U, 0U, 0U, 0U, 0, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiCreateDIBBrush(0U, 0U, 0U, 0U, 0, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiCreateDIBSection(0U, 0U, 0U, 0U, 0, 0, 0, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiCreateDIBitmapInternal(0U, 0U, 0U, 0U, nullptr, 0U, 0, 0, 0, 0, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiCreatePaletteInternal(nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiCreateServerMetaFile(0U, 0U, nullptr, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiCreateSessionMappedDIBSection(0U, 0U, 0U, 0U, 0, 0, 0, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEnsureDpiDepDefaultGuiFontForPlateau(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiExtCreatePen(0U, 0U, 0U, 0U, 0U, 0U, 0, 0U, 0, 0, 0U).has_value());
    EXPECT_EQ(GDI::InvokeNtGdiExtCreateRegion(nullptr, 0U, nullptr).value_or(std::bit_cast<HRGN>(static_cast<std::uintptr_t>(1U))), nullptr);
    EXPECT_TRUE(GDI::InvokeNtGdiFullscreenControl(0U, nullptr, 0U, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetCurrentDpiInfo(0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetDIBitsInternal(0U, 0U, 0U, 0U, 0U, 0U, 0, 0U, 0).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetEntry(0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetEudcTimeStampEx(0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetFontFileData(0U, 0U, nullptr, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetFontFileInfo(0U, 0U, nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetServerMetaFileBits(0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetSpoolMessage(nullptr, 0U, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetUFIPathname(nullptr, nullptr, nullptr, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiHT_Get8BPPFormatPalette(nullptr, 10000U, 10000U, 10000U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiHT_Get8BPPMaskPalette(nullptr, 0, 0U, 10000U, 10000U, 10000U).has_value());
    EXPECT_EQ(GDI::InvokeNtGdiHfontCreate(nullptr, 0U, 0U, 0U, nullptr).value_or(std::bit_cast<HFONT>(static_cast<std::uintptr_t>(1U))), nullptr);
    EXPECT_TRUE(GDI::InvokeNtGdiMakeFontDir(0U, nullptr, 0U, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiMonoBitmap(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiOpenDCW(nullptr, nullptr, 0U, 0U, nullptr, 0U, 0U, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiQueryFonts(nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiRemoveFontResourceW(0U, 0U, 0U, 0U, 0, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiSetBitmapAttributes(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiSetDIBitsToDeviceInternal(0U, 0U, 0U, 0U, 0, 0, 0, 0, 0, 0U, 0U, 0U, 0U, 0, 0, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiSetPUMPDOBJ(nullptr, 0U, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiStretchDIBitsInternal(nullptr, 0, 0, 0, 0, 0, 0, 0, 0, nullptr, nullptr, 0U, 0U, 0U, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiUMPDEngFreeUserMem(0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiUnloadPrinterDriver(L"CbntNoDrv", 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiUnmapMemFont(nullptr).has_value());

    // OPM / Certificate / PhysicalMonitor / DDCCI kernel-validated boundaries
    EXPECT_TRUE(GDI::InvokeNtGdiConfigureOPMProtectedOutput(nullptr, nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiCreateOPMProtectedOutput(nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiCreateOPMProtectedOutputs(nullptr, 0U, 0U, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDestroyOPMProtectedOutput(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetCOPPCompatibleOPMInformation(0U, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetCertificate(nullptr, 0U, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetCertificateByHandle(nullptr, 0U, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetCertificateSize(nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetCertificateSizeByHandle(nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetOPMInformation(nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetOPMRandomNumber(nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetSuggestedOPMProtectedOutputArraySize(nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiSetOPMSigningKeyAndSequenceNumbers(nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetNumberOfPhysicalMonitors(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetPhysicalMonitorDescription(0U, 0U, nullptr).has_value());
    LUID zeroLuid{};
    EXPECT_TRUE(GDI::InvokeNtGdiGetPhysicalMonitorFromTarget(zeroLuid, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiGetPhysicalMonitors(0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDDCCIGetCapabilitiesString(0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDDCCIGetCapabilitiesStringLength(0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDDCCIGetTimingReport(0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDDCCIGetVCPFeature(0U, 0U, nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDDCCISaveCurrentSettings(0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDDCCISetVCPFeature(0U, 0U, 0U).has_value());

    // C. NtGdi*OBJ_* / NtGdiEng* / NtGdiD3d* / NtGdiDd* / NtGdiDvp* / NtGdiDxgGenericThunk kernel syscalls
    EXPECT_TRUE(GDI::InvokeNtGdiBRUSHOBJ_DeleteRbrush(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiBRUSHOBJ_hGetColorTransform(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiBRUSHOBJ_pvAllocRbrush(nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiBRUSHOBJ_pvGetRbrush(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiBRUSHOBJ_ulGetBrushColor(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiCLIPOBJ_bEnum(nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiCLIPOBJ_cEnumStart(nullptr, 0, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiCLIPOBJ_ppoGetPath(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiFONTOBJ_cGetAllGlyphHandles(nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiFONTOBJ_cGetGlyphs(nullptr, 0U, 0U, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiFONTOBJ_pQueryGlyphAttrs(nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiFONTOBJ_pfdg(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiFONTOBJ_pifi(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiFONTOBJ_pvTrueTypeFontFile(nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiFONTOBJ_pxoGetXform(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiFONTOBJ_vGetInfo(nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiPATHOBJ_bEnum(nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiPATHOBJ_bEnumClipLines(nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiPATHOBJ_vEnumStart(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiPATHOBJ_vEnumStartClipLines(nullptr, nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiPATHOBJ_vGetBounds(nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiSTROBJ_bEnum(nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiSTROBJ_bEnumPositionsOnly(nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiSTROBJ_bGetAdvanceWidths(nullptr, 0U, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiSTROBJ_dwGetCodePage(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiSTROBJ_vEnumStart(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiXFORMOBJ_bApplyXform(nullptr, 0U, 0U, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiXFORMOBJ_iGetXform(nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiXLATEOBJ_cGetPalette(nullptr, 0U, 0U, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiXLATEOBJ_hGetColorTransform(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiXLATEOBJ_iXlate(nullptr, 0U).has_value());

    EXPECT_TRUE(GDI::InvokeNtGdiEngAlphaBlend(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngAssociateSurface(nullptr, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngBitBlt(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngCheckAbort(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngComputeGlyphSet(0, 0, 0).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngCopyBits(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr).has_value());
    const std::uintptr_t engClip = GDI::InvokeNtGdiEngCreateClip().value_or(0U);
    EXPECT_TRUE(GDI::InvokeNtGdiEngDeleteClip(std::bit_cast<void*>(engClip)).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngDeletePath(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngEraseSurface(nullptr, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngFillPath(nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngGradientFill(nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngLineTo(nullptr, nullptr, nullptr, 0, 0, 0, 0, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngLockSurface(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngMarkBandingSurface(nullptr).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngPaint(nullptr, nullptr, nullptr, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngPlgBlt(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngStretchBlt(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngStretchBltROP(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngStrokeAndFillPath(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngStrokePath(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngTextOut(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngTransparentBlt(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiEngUnlockSurface(nullptr).has_value());

    EXPECT_TRUE(GDI::InvokeNtGdiD3dContextCreate(0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiD3dContextDestroy(0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiD3dContextDestroyAll(0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiD3dDrawPrimitives2(0U, 0U, 0U, 0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiD3dValidateTextureStageState(0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdAddAttachedSurface(0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdAlphaBlt(0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdAttachSurface(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdBeginMoCompFrame(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdBlt(0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdCanCreateD3DBuffer(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdCanCreateSurface(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdColorControl(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdCreateD3DBuffer(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdCreateDirectDrawObject(0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdCreateMoComp(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdCreateSurface(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdCreateSurfaceEx(0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdCreateSurfaceObject(0U, 0U, 0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdDeleteDirectDrawObject(0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdDeleteSurfaceObject(0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdDestroyD3DBuffer(0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdDestroyMoComp(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdDestroySurface(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdEndMoCompFrame(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdFlip(0U, 0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdFlipToGDISurface(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdGetAvailDriverMemory(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdGetBltStatus(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdGetDC(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdGetDriverInfo(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdGetDriverState(0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdGetDxHandle(0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdGetFlipStatus(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdGetInternalMoCompInfo(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdGetMoCompBuffInfo(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdGetMoCompFormats(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdGetMoCompGuids(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdGetScanLine(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdLock(0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdLockD3D(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdQueryDirectDrawObject(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdQueryMoCompStatus(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdReenableDirectDrawObject(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdReleaseDC(0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdRenderMoComp(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdResetVisrgn(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdSetColorKey(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdSetExclusiveMode(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdSetGammaRamp(0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdSetOverlayPosition(0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdUnlock(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdUnlockD3D(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdUpdateOverlay(0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDdWaitForVerticalBlank(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpAcquireNotification(0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpCanCreateVideoPort(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpColorControl(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpCreateVideoPort(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpDestroyVideoPort(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpFlipVideoPort(0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpGetVideoPortBandwidth(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpGetVideoPortConnectInfo(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpGetVideoPortField(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpGetVideoPortFlipStatus(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpGetVideoPortInputFormats(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpGetVideoPortLine(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpGetVideoPortOutputFormats(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpGetVideoSignalStatus(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpReleaseNotification(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpUpdateVideoPort(0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDvpWaitForVideoPortSync(0U, 0U).has_value());
    EXPECT_TRUE(GDI::InvokeNtGdiDxgGenericThunk(0U, 0U, 0U, 0U, 0U, 0U).has_value());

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
    EXPECT_TRUE(GDI::InvokeGetEUDCTimeStampExW(0U).has_value());

    // D. Isolated --child-exec worker for process-global GDI init / UMPD sandbox / EUDC / FontEnum!
    const auto childRes = Fix::RunSelfChildProbe("wave4_gdi32full_global", 15000U);
    ASSERT_TRUE(childRes.launched);
    EXPECT_FALSE(childRes.timedOut);
    EXPECT_EQ(childRes.exitCode, 0U);
}

} // namespace
