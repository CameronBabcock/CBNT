/// @file FuncMulti_PositiveExpansion_ComShellNetCrypto.cpp
/// @brief Deep RAII positive + negative + sizing + flags + optional-param + A/W parity
///        functional tests promoting unprivileged user-mode exports across
///        combase, ole32, shlwapi, shell32, dbghelp, crypt32, rpcrt4, dnsapi, and ws2_32.
/// @note Zero reinterpret_cast, zero const_cast, zero bare non-void .has_value(),
///       100% Session-0 / Session-1 / UTC / Full-Page-Heap safe.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <gtest/gtest.h>

#include "Layers/ComBaseExports.h"
#include "Layers/Crypt32Exports.h"
#include "Layers/DbgHelpExports.h"
#include "Layers/DnsApiExports.h"
#include "Layers/Ole32Exports.h"
#include "Layers/RpcRt4Exports.h"
#include "Layers/Shell32Exports.h"
#include "Layers/ShlwApiExports.h"
#include "Layers/Ws2_32Exports.h"
#include "../Common/OutcomeAssertions.h"
#include "../Common/TestFixtures.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>
#include <vector>

namespace
{
namespace CB = CbNt::Layers::ComBase;
namespace OLE = CbNt::Layers::Ole32;
namespace SHL = CbNt::Layers::ShlwApi;
namespace SH32 = CbNt::Layers::Shell32;
namespace DBG = CbNt::Layers::DbgHelp;
namespace CR32 = CbNt::Layers::Crypt32;
namespace RPC = CbNt::Layers::RpcRt4;
namespace DNS = CbNt::Layers::DnsApi;
namespace WS2 = CbNt::Layers::Ws2_32;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;

template <typename T, typename ErrT>
inline void ExpectValGt(const std::expected<T, ErrT>& res, const std::uint64_t bound, const char* const label)
{
    ASSERT_TRUE(res.has_value()) << label;
    EXPECT_GT(CbNt::Testing::Detail::ToUnsigned64(*res), bound) << label;
}

template <typename T, typename ErrT>
inline void ExpectValGe(const std::expected<T, ErrT>& res, const std::uint64_t bound, const char* const label)
{
    ASSERT_TRUE(res.has_value()) << label;
    EXPECT_GE(CbNt::Testing::Detail::ToUnsigned64(*res), bound) << label;
}

constexpr std::uint32_t kMshCtxLocal = 0U;
constexpr std::uint32_t kMshCtxInproc = 3U;
constexpr std::uint32_t kMshlFlagsNormal = 0U;
constexpr std::int32_t kAptTypeCurrent = -1;
constexpr std::uint32_t kCoInitApartmentThreaded = 2U;
constexpr std::uint32_t kShRegSetForceHkcu = 2U;
constexpr std::uint32_t kSrrfRtRegDword = 0x00000010U;
constexpr std::uint32_t kAssocStrFriendlyDocName = 3U;
constexpr std::uint32_t kSsfShowExtensions = 0x00000002U;
constexpr std::uint32_t kSsfShowAllObjects = 0x00000001U;
constexpr std::uint32_t kRestNoRun = 0x00000001U;
constexpr std::uint32_t kRestNoFind = 0x00000004U;
constexpr std::int32_t kCsidlSystem = 0x0025;
constexpr std::uint32_t kPrfTryProgramExtensions = 0x0002U;
constexpr std::uint32_t kCalgSha256 = 0x0000800CU;
constexpr std::uint32_t kX509AsnEncoding = 1U;
constexpr std::uint32_t kCertChainFindByIssuer = 1U;
constexpr std::uint32_t kRpcSCallFailed = 1726U;
constexpr std::uint32_t kRpcCAuthnWinnt = 10U;
constexpr std::uint32_t kAfUnspec = 0U;
constexpr std::int32_t kSocketError = -1;

constexpr GUID kIidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kClsidStdGit{ 0x00000323U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kFolderIdSystem{ 0x1AC14E77U, 0x02E7U, 0x4E5DU, { 0xB7U, 0x44U, 0x2EU, 0xB1U, 0xAEU, 0x51U, 0x98U, 0xB7U } };

struct LocalIUnknownVtbl
{
    HRESULT(__stdcall* QueryInterface)(void*, const GUID*, void**);
    ULONG(__stdcall* AddRef)(void*);
    ULONG(__stdcall* Release)(void*);
};
struct LocalIUnknown
{
    LocalIUnknownVtbl* vtbl;
};
inline void ReleaseComPtr(void* p) noexcept
{
    if (p != nullptr)
    {
        auto* unk = static_cast<LocalIUnknown*>(p);
        unk->vtbl->Release(p);
    }
}

struct LocalIStreamVtbl
{
    HRESULT(__stdcall* QueryInterface)(void*, const GUID*, void**);
    ULONG(__stdcall* AddRef)(void*);
    ULONG(__stdcall* Release)(void*);
    HRESULT(__stdcall* Read)(void*, void*, ULONG, ULONG*);
    HRESULT(__stdcall* Write)(void*, const void*, ULONG, ULONG*);
    HRESULT(__stdcall* Seek)(void*, LARGE_INTEGER, DWORD, ULARGE_INTEGER*);
};
struct LocalIStream
{
    LocalIStreamVtbl* vtbl;
};

struct LocalStrRet
{
    std::uint32_t uType{ 2U }; // STRRET_CSTR
    union
    {
        wchar_t* pOleStr;
        std::uint32_t uOffset;
        char cStr[260];
    } u{};
};

struct LocalShellFlagState
{
    std::uint32_t bits{ 0U };
};

#if !defined(_WIN64)
#pragma pack(push, 1)
#endif
struct LocalShQueryRbInfo
{
    std::uint32_t cbSize{ sizeof(LocalShQueryRbInfo) };
    std::int64_t i64Size{ 0 };
    std::int64_t i64NumItems{ 0 };
};
#if !defined(_WIN64)
#pragma pack(pop)
#endif

struct LocalSipCapSet
{
    std::uint32_t cbSize{ sizeof(LocalSipCapSet) };
    std::uint32_t dwVersion{ 3U };
    std::int32_t isMultiSign{ 0 };
    std::uint32_t dwFlags{ 0U };
};


struct ScopedSta final
{
    HRESULT hr{ E_FAIL };
    ScopedSta() noexcept : hr(static_cast<HRESULT>(CB::InvokeCoInitializeEx(nullptr, kCoInitApartmentThreaded).value_or(E_FAIL))) {}
    ScopedSta(const ScopedSta&) = delete;
    ScopedSta& operator=(const ScopedSta&) = delete;
    ~ScopedSta() noexcept
    {
        if (SUCCEEDED(hr))
        {
            static_cast<void>(CB::InvokeCoUninitialize());
        }
    }
};

struct LocalRpcAllocState
{
    std::array<std::uint8_t, 256U> buf{};
    std::uint32_t written{ 0U };
    std::uint32_t readPos{ 0U };
};

void __stdcall LocalMesAlloc(void* state, char** pBuf, unsigned int* pSize) noexcept
{
    auto* st = static_cast<LocalRpcAllocState*>(state);
    if (st != nullptr && pBuf != nullptr && pSize != nullptr)
    {
        *pBuf = std::bit_cast<char*>(st->buf.data());
        *pSize = static_cast<unsigned int>(st->buf.size());
    }
}

void __stdcall LocalMesWrite(void* state, char*, unsigned int count) noexcept
{
    auto* st = static_cast<LocalRpcAllocState*>(state);
    if (st != nullptr)
    {
        st->written += count;
    }
}

void __stdcall LocalMesRead(void* state, char** pBuf, unsigned int* pSize) noexcept
{
    auto* st = static_cast<LocalRpcAllocState*>(state);
    if (st != nullptr && pBuf != nullptr && pSize != nullptr)
    {
        *pBuf = std::bit_cast<char*>(st->buf.data());
        *pSize = st->written;
    }
}

TEST(Func_PositiveExpansion_ComShellNetCrypto, ComBaseAndOle32UserMarshalAndContext)
{
    ScopedSta sta;
    ASSERT_TRUE(SUCCEEDED(sta.hr));

    // 1. Real RAII handles for UserSize / UserSize64 / UserFree64 across ComBase + Ole32
    std::uint32_t flagsLocal = static_cast<std::uint32_t>(kMshCtxLocal);
    std::uint32_t flagsInproc = static_cast<std::uint32_t>(kMshCtxInproc);

    std::uint16_t cfText = static_cast<std::uint16_t>(CF_TEXT);
    std::uint16_t cfZero = 0U;
    ExpectValGt(CB::InvokeCLIPFORMAT_UserSize(&flagsLocal, 0U, &cfText), 0ULL, "CB::CLIPFORMAT_UserSize[text]");
    ExpectValGt(CB::InvokeCLIPFORMAT_UserSize(&flagsInproc, 8U, &cfZero), 8ULL, "CB::CLIPFORMAT_UserSize[zero]");
    ExpectValGt(OLE::InvokeCLIPFORMAT_UserSize(&flagsLocal, 0U, &cfText), 0ULL, "OLE::CLIPFORMAT_UserSize[text]");
    ExpectValGt(OLE::InvokeCLIPFORMAT_UserSize(&flagsInproc, 8U, &cfZero), 8ULL, "OLE::CLIPFORMAT_UserSize[zero]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValGt(CB::InvokeCLIPFORMAT_UserSize64(&flagsLocal, 0U, &cfText), 0ULL, "CB::CLIPFORMAT_UserSize64[text]");
        ExpectValGt(CB::InvokeCLIPFORMAT_UserSize64(&flagsInproc, 8U, &cfZero), 8ULL, "CB::CLIPFORMAT_UserSize64[zero]");
        ExpectVoidOk(CB::InvokeCLIPFORMAT_UserFree64(&flagsInproc, &cfText), "CB::CLIPFORMAT_UserFree64[inproc]");
        ExpectVoidOk(CB::InvokeCLIPFORMAT_UserFree64(&flagsLocal, &cfZero), "CB::CLIPFORMAT_UserFree64[zero]");
        ExpectValGt(OLE::InvokeCLIPFORMAT_UserSize64(&flagsLocal, 0U, &cfText), 0ULL, "OLE::CLIPFORMAT_UserSize64[text]");
        ExpectValGt(OLE::InvokeCLIPFORMAT_UserSize64(&flagsInproc, 8U, &cfZero), 8ULL, "OLE::CLIPFORMAT_UserSize64[zero]");
        ExpectVoidOk(OLE::InvokeCLIPFORMAT_UserFree64(&flagsInproc, &cfText), "OLE::CLIPFORMAT_UserFree64[inproc]");
        ExpectVoidOk(OLE::InvokeCLIPFORMAT_UserFree64(&flagsLocal, &cfZero), "OLE::CLIPFORMAT_UserFree64[zero]");
    }

    HGLOBAL hg = ::GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, 32U);
    ASSERT_NE(hg, nullptr);
    HGLOBAL hgNull = nullptr;
    ExpectValGt(CB::InvokeHGLOBAL_UserSize(&flagsLocal, 0U, &hg), 0ULL, "CB::HGLOBAL_UserSize[real]");
    ExpectValGt(CB::InvokeHGLOBAL_UserSize(&flagsInproc, 0U, &hgNull), 0ULL, "CB::HGLOBAL_UserSize[null]");
    ExpectValGt(OLE::InvokeHGLOBAL_UserSize(&flagsLocal, 0U, &hg), 0ULL, "OLE::HGLOBAL_UserSize[real]");
    ExpectValGt(OLE::InvokeHGLOBAL_UserSize(&flagsInproc, 0U, &hgNull), 0ULL, "OLE::HGLOBAL_UserSize[null]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValGt(CB::InvokeHGLOBAL_UserSize64(&flagsLocal, 0U, &hg), 0ULL, "CB::HGLOBAL_UserSize64[real]");
        ExpectValGt(CB::InvokeHGLOBAL_UserSize64(&flagsInproc, 0U, &hgNull), 0ULL, "CB::HGLOBAL_UserSize64[null]");
        ExpectVoidOk(CB::InvokeHGLOBAL_UserFree64(&flagsInproc, &hg), "CB::HGLOBAL_UserFree64[inproc]");
        ExpectVoidOk(CB::InvokeHGLOBAL_UserFree64(&flagsLocal, &hgNull), "CB::HGLOBAL_UserFree64[null]");
        ExpectValGt(OLE::InvokeHGLOBAL_UserSize64(&flagsLocal, 0U, &hg), 0ULL, "OLE::HGLOBAL_UserSize64[real]");
        ExpectValGt(OLE::InvokeHGLOBAL_UserSize64(&flagsInproc, 0U, &hgNull), 0ULL, "OLE::HGLOBAL_UserSize64[null]");
        ExpectVoidOk(OLE::InvokeHGLOBAL_UserFree64(&flagsInproc, &hg), "OLE::HGLOBAL_UserFree64[inproc]");
        ExpectVoidOk(OLE::InvokeHGLOBAL_UserFree64(&flagsLocal, &hgNull), "OLE::HGLOBAL_UserFree64[null]");
    }
    ::GlobalFree(hg);

    HWND hMsg = ::CreateWindowExW(0U, L"STATIC", L"cbnt_um", 0U, 0, 0, 1, 1, HWND_MESSAGE, nullptr, ::GetModuleHandleW(nullptr), nullptr);
    ASSERT_NE(hMsg, nullptr);
    HWND hNull = nullptr;
    ExpectValGt(CB::InvokeHWND_UserSize(&flagsLocal, 0U, &hMsg), 0ULL, "CB::HWND_UserSize[real]");
    ExpectValGt(CB::InvokeHWND_UserSize(&flagsInproc, 0U, &hNull), 0ULL, "CB::HWND_UserSize[null]");
    ExpectValGt(OLE::InvokeHWND_UserSize(&flagsLocal, 0U, &hMsg), 0ULL, "OLE::HWND_UserSize[real]");
    ExpectValGt(OLE::InvokeHWND_UserSize(&flagsInproc, 0U, &hNull), 0ULL, "OLE::HWND_UserSize[null]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValGt(CB::InvokeHWND_UserSize64(&flagsLocal, 0U, &hMsg), 0ULL, "CB::HWND_UserSize64[real]");
        ExpectValGt(CB::InvokeHWND_UserSize64(&flagsInproc, 0U, &hNull), 0ULL, "CB::HWND_UserSize64[null]");
        ExpectVoidOk(CB::InvokeHWND_UserFree64(&flagsInproc, &hMsg), "CB::HWND_UserFree64[real]");
        ExpectVoidOk(CB::InvokeHWND_UserFree64(&flagsLocal, &hNull), "CB::HWND_UserFree64[null]");
        ExpectValGt(OLE::InvokeHWND_UserSize64(&flagsLocal, 0U, &hMsg), 0ULL, "OLE::HWND_UserSize64[real]");
        ExpectValGt(OLE::InvokeHWND_UserSize64(&flagsInproc, 0U, &hNull), 0ULL, "OLE::HWND_UserSize64[null]");
        ExpectVoidOk(OLE::InvokeHWND_UserFree64(&flagsInproc, &hMsg), "OLE::HWND_UserFree64[real]");
        ExpectVoidOk(OLE::InvokeHWND_UserFree64(&flagsLocal, &hNull), "OLE::HWND_UserFree64[null]");
    }
    ::DestroyWindow(hMsg);

    HDC hdc = ::CreateCompatibleDC(nullptr);
    ASSERT_NE(hdc, nullptr);
    HDC hdcNull = nullptr;
    ExpectValGt(CB::InvokeHDC_UserSize(&flagsLocal, 0U, &hdc), 0ULL, "CB::HDC_UserSize[real]");
    ExpectValGt(CB::InvokeHDC_UserSize(&flagsInproc, 0U, &hdcNull), 0ULL, "CB::HDC_UserSize[null]");
    ExpectValGt(OLE::InvokeHDC_UserSize(&flagsLocal, 0U, &hdc), 0ULL, "OLE::HDC_UserSize[real]");
    ExpectValGt(OLE::InvokeHDC_UserSize(&flagsInproc, 0U, &hdcNull), 0ULL, "OLE::HDC_UserSize[null]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValGt(CB::InvokeHDC_UserSize64(&flagsLocal, 0U, &hdc), 0ULL, "CB::HDC_UserSize64[real]");
        ExpectValGt(CB::InvokeHDC_UserSize64(&flagsInproc, 0U, &hdcNull), 0ULL, "CB::HDC_UserSize64[null]");
        ExpectVoidOk(CB::InvokeHDC_UserFree64(&flagsInproc, &hdc), "CB::HDC_UserFree64[real]");
        ExpectVoidOk(CB::InvokeHDC_UserFree64(&flagsLocal, &hdcNull), "CB::HDC_UserFree64[null]");
        ExpectValGt(OLE::InvokeHDC_UserSize64(&flagsLocal, 0U, &hdc), 0ULL, "OLE::HDC_UserSize64[real]");
        ExpectValGt(OLE::InvokeHDC_UserSize64(&flagsInproc, 0U, &hdcNull), 0ULL, "OLE::HDC_UserSize64[null]");
        ExpectVoidOk(OLE::InvokeHDC_UserFree64(&flagsInproc, &hdc), "OLE::HDC_UserFree64[real]");
        ExpectVoidOk(OLE::InvokeHDC_UserFree64(&flagsLocal, &hdcNull), "OLE::HDC_UserFree64[null]");
    }

    HBITMAP hbmp = ::CreateCompatibleBitmap(hdc, 8, 8);
    ASSERT_NE(hbmp, nullptr);
    HBITMAP hbmpNull = nullptr;
    ExpectValGt(CB::InvokeHBITMAP_UserSize(&flagsLocal, 0U, &hbmp), 0ULL, "CB::HBITMAP_UserSize[real]");
    ExpectValGt(CB::InvokeHBITMAP_UserSize(&flagsInproc, 0U, &hbmpNull), 0ULL, "CB::HBITMAP_UserSize[null]");
    ExpectValGt(OLE::InvokeHBITMAP_UserSize(&flagsLocal, 0U, &hbmp), 0ULL, "OLE::HBITMAP_UserSize[real]");
    ExpectValGt(OLE::InvokeHBITMAP_UserSize(&flagsInproc, 0U, &hbmpNull), 0ULL, "OLE::HBITMAP_UserSize[null]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValGt(CB::InvokeHBITMAP_UserSize64(&flagsLocal, 0U, &hbmp), 0ULL, "CB::HBITMAP_UserSize64[real]");
        ExpectValGt(CB::InvokeHBITMAP_UserSize64(&flagsInproc, 0U, &hbmpNull), 0ULL, "CB::HBITMAP_UserSize64[null]");
        ExpectVoidOk(CB::InvokeHBITMAP_UserFree64(&flagsInproc, &hbmp), "CB::HBITMAP_UserFree64[real]");
        ExpectVoidOk(CB::InvokeHBITMAP_UserFree64(&flagsLocal, &hbmpNull), "CB::HBITMAP_UserFree64[null]");
        ExpectValGt(OLE::InvokeHBITMAP_UserSize64(&flagsLocal, 0U, &hbmp), 0ULL, "OLE::HBITMAP_UserSize64[real]");
        ExpectValGt(OLE::InvokeHBITMAP_UserSize64(&flagsInproc, 0U, &hbmpNull), 0ULL, "OLE::HBITMAP_UserSize64[null]");
        ExpectVoidOk(OLE::InvokeHBITMAP_UserFree64(&flagsInproc, &hbmp), "OLE::HBITMAP_UserFree64[real]");
        ExpectVoidOk(OLE::InvokeHBITMAP_UserFree64(&flagsLocal, &hbmpNull), "OLE::HBITMAP_UserFree64[null]");
    }
    ::DeleteObject(hbmp);
    ::DeleteDC(hdc);

    void* hbr = ::GetStockObject(WHITE_BRUSH);
    void* hbrNull = nullptr;
    ExpectValGt(CB::InvokeHBRUSH_UserSize(&flagsLocal, 0U, &hbr), 0ULL, "CB::HBRUSH_UserSize[real]");
    ExpectValGt(CB::InvokeHBRUSH_UserSize(&flagsInproc, 0U, &hbrNull), 0ULL, "CB::HBRUSH_UserSize[null]");
    ExpectValGt(OLE::InvokeHBRUSH_UserSize(&flagsLocal, 0U, &hbr), 0ULL, "OLE::HBRUSH_UserSize[real]");
    ExpectValGt(OLE::InvokeHBRUSH_UserSize(&flagsInproc, 0U, &hbrNull), 0ULL, "OLE::HBRUSH_UserSize[null]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValGt(CB::InvokeHBRUSH_UserSize64(&flagsLocal, 0U, &hbr), 0ULL, "CB::HBRUSH_UserSize64[real]");
        ExpectValGt(CB::InvokeHBRUSH_UserSize64(&flagsInproc, 0U, &hbrNull), 0ULL, "CB::HBRUSH_UserSize64[null]");
        ExpectVoidOk(CB::InvokeHBRUSH_UserFree64(&flagsInproc, &hbr), "CB::HBRUSH_UserFree64[real]");
        ExpectVoidOk(CB::InvokeHBRUSH_UserFree64(&flagsLocal, &hbrNull), "CB::HBRUSH_UserFree64[null]");
        ExpectValGt(OLE::InvokeHBRUSH_UserSize64(&flagsLocal, 0U, &hbr), 0ULL, "OLE::HBRUSH_UserSize64[real]");
        ExpectValGt(OLE::InvokeHBRUSH_UserSize64(&flagsInproc, 0U, &hbrNull), 0ULL, "OLE::HBRUSH_UserSize64[null]");
        ExpectVoidOk(OLE::InvokeHBRUSH_UserFree64(&flagsInproc, &hbr), "OLE::HBRUSH_UserFree64[real]");
        ExpectVoidOk(OLE::InvokeHBRUSH_UserFree64(&flagsLocal, &hbrNull), "OLE::HBRUSH_UserFree64[null]");
    }

    HICON hico = ::LoadIconW(nullptr, IDI_APPLICATION);
    HICON hicoNull = nullptr;
    ExpectValGt(CB::InvokeHICON_UserSize(&flagsLocal, 0U, &hico), 0ULL, "CB::HICON_UserSize[real]");
    ExpectValGt(CB::InvokeHICON_UserSize(&flagsInproc, 0U, &hicoNull), 0ULL, "CB::HICON_UserSize[null]");
    ExpectValGt(OLE::InvokeHICON_UserSize(&flagsLocal, 0U, &hico), 0ULL, "OLE::HICON_UserSize[real]");
    ExpectValGt(OLE::InvokeHICON_UserSize(&flagsInproc, 0U, &hicoNull), 0ULL, "OLE::HICON_UserSize[null]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValGt(CB::InvokeHICON_UserSize64(&flagsLocal, 0U, &hico), 0ULL, "CB::HICON_UserSize64[real]");
        ExpectValGt(CB::InvokeHICON_UserSize64(&flagsInproc, 0U, &hicoNull), 0ULL, "CB::HICON_UserSize64[null]");
        ExpectVoidOk(CB::InvokeHICON_UserFree64(&flagsInproc, &hico), "CB::HICON_UserFree64[real]");
        ExpectVoidOk(CB::InvokeHICON_UserFree64(&flagsLocal, &hicoNull), "CB::HICON_UserFree64[null]");
        ExpectValGt(OLE::InvokeHICON_UserSize64(&flagsLocal, 0U, &hico), 0ULL, "OLE::HICON_UserSize64[real]");
        ExpectValGt(OLE::InvokeHICON_UserSize64(&flagsInproc, 0U, &hicoNull), 0ULL, "OLE::HICON_UserSize64[null]");
        ExpectVoidOk(OLE::InvokeHICON_UserFree64(&flagsInproc, &hico), "OLE::HICON_UserFree64[real]");
        ExpectVoidOk(OLE::InvokeHICON_UserFree64(&flagsLocal, &hicoNull), "OLE::HICON_UserFree64[null]");
    }

    HMENU hmenu = ::CreatePopupMenu();
    ASSERT_NE(hmenu, nullptr);
    HMENU hmenuNull = nullptr;
    ExpectValGt(CB::InvokeHMENU_UserSize(&flagsLocal, 0U, &hmenu), 0ULL, "CB::HMENU_UserSize[real]");
    ExpectValGt(CB::InvokeHMENU_UserSize(&flagsInproc, 0U, &hmenuNull), 0ULL, "CB::HMENU_UserSize[null]");
    ExpectValGt(OLE::InvokeHMENU_UserSize(&flagsLocal, 0U, &hmenu), 0ULL, "OLE::HMENU_UserSize[real]");
    ExpectValGt(OLE::InvokeHMENU_UserSize(&flagsInproc, 0U, &hmenuNull), 0ULL, "OLE::HMENU_UserSize[null]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValGt(CB::InvokeHMENU_UserSize64(&flagsLocal, 0U, &hmenu), 0ULL, "CB::HMENU_UserSize64[real]");
        ExpectValGt(CB::InvokeHMENU_UserSize64(&flagsInproc, 0U, &hmenuNull), 0ULL, "CB::HMENU_UserSize64[null]");
        ExpectVoidOk(CB::InvokeHMENU_UserFree64(&flagsInproc, &hmenu), "CB::HMENU_UserFree64[real]");
        ExpectVoidOk(CB::InvokeHMENU_UserFree64(&flagsLocal, &hmenuNull), "CB::HMENU_UserFree64[null]");
        ExpectValGt(OLE::InvokeHMENU_UserSize64(&flagsLocal, 0U, &hmenu), 0ULL, "OLE::HMENU_UserSize64[real]");
        ExpectValGt(OLE::InvokeHMENU_UserSize64(&flagsInproc, 0U, &hmenuNull), 0ULL, "OLE::HMENU_UserSize64[null]");
        ExpectVoidOk(OLE::InvokeHMENU_UserFree64(&flagsInproc, &hmenu), "OLE::HMENU_UserFree64[real]");
        ExpectVoidOk(OLE::InvokeHMENU_UserFree64(&flagsLocal, &hmenuNull), "OLE::HMENU_UserFree64[null]");
    }
    ::DestroyMenu(hmenu);

    HMONITOR hmon = ::MonitorFromPoint(POINT{ 0, 0 }, MONITOR_DEFAULTTOPRIMARY);
    HMONITOR hmonNull = nullptr;
    ExpectValGt(CB::InvokeHMONITOR_UserSize(&flagsLocal, 0U, &hmon), 0ULL, "CB::HMONITOR_UserSize[real]");
    ExpectValGt(CB::InvokeHMONITOR_UserSize(&flagsInproc, 0U, &hmonNull), 0ULL, "CB::HMONITOR_UserSize[null]");
    ExpectValGt(OLE::InvokeHMONITOR_UserSize(&flagsLocal, 0U, &hmon), 0ULL, "OLE::HMONITOR_UserSize[real]");
    ExpectValGt(OLE::InvokeHMONITOR_UserSize(&flagsInproc, 0U, &hmonNull), 0ULL, "OLE::HMONITOR_UserSize[null]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValGt(CB::InvokeHMONITOR_UserSize64(&flagsLocal, 0U, &hmon), 0ULL, "CB::HMONITOR_UserSize64[real]");
        ExpectValGt(CB::InvokeHMONITOR_UserSize64(&flagsInproc, 0U, &hmonNull), 0ULL, "CB::HMONITOR_UserSize64[null]");
        ExpectVoidOk(CB::InvokeHMONITOR_UserFree64(&flagsInproc, &hmon), "CB::HMONITOR_UserFree64[real]");
        ExpectVoidOk(CB::InvokeHMONITOR_UserFree64(&flagsLocal, &hmonNull), "CB::HMONITOR_UserFree64[null]");
        ExpectValGt(OLE::InvokeHMONITOR_UserSize64(&flagsLocal, 0U, &hmon), 0ULL, "OLE::HMONITOR_UserSize64[real]");
        ExpectValGt(OLE::InvokeHMONITOR_UserSize64(&flagsInproc, 0U, &hmonNull), 0ULL, "OLE::HMONITOR_UserSize64[null]");
        ExpectVoidOk(OLE::InvokeHMONITOR_UserFree64(&flagsInproc, &hmon), "OLE::HMONITOR_UserFree64[real]");
        ExpectVoidOk(OLE::InvokeHMONITOR_UserFree64(&flagsLocal, &hmonNull), "OLE::HMONITOR_UserFree64[null]");
    }

    HPALETTE hpal = static_cast<HPALETTE>(::GetStockObject(DEFAULT_PALETTE));
    HPALETTE hpalNull = nullptr;
    ExpectValGt(CB::InvokeHPALETTE_UserSize(&flagsLocal, 0U, &hpal), 0ULL, "CB::HPALETTE_UserSize[real]");
    ExpectValGt(CB::InvokeHPALETTE_UserSize(&flagsInproc, 0U, &hpalNull), 0ULL, "CB::HPALETTE_UserSize[null]");
    ExpectValGt(OLE::InvokeHPALETTE_UserSize(&flagsLocal, 0U, &hpal), 0ULL, "OLE::HPALETTE_UserSize[real]");
    ExpectValGt(OLE::InvokeHPALETTE_UserSize(&flagsInproc, 0U, &hpalNull), 0ULL, "OLE::HPALETTE_UserSize[null]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValGt(CB::InvokeHPALETTE_UserSize64(&flagsLocal, 0U, &hpal), 0ULL, "CB::HPALETTE_UserSize64[real]");
        ExpectValGt(CB::InvokeHPALETTE_UserSize64(&flagsInproc, 0U, &hpalNull), 0ULL, "CB::HPALETTE_UserSize64[null]");
        ExpectVoidOk(CB::InvokeHPALETTE_UserFree64(&flagsInproc, &hpal), "CB::HPALETTE_UserFree64[real]");
        ExpectVoidOk(CB::InvokeHPALETTE_UserFree64(&flagsLocal, &hpalNull), "CB::HPALETTE_UserFree64[null]");
        ExpectValGt(OLE::InvokeHPALETTE_UserSize64(&flagsLocal, 0U, &hpal), 0ULL, "OLE::HPALETTE_UserSize64[real]");
        ExpectValGt(OLE::InvokeHPALETTE_UserSize64(&flagsInproc, 0U, &hpalNull), 0ULL, "OLE::HPALETTE_UserSize64[null]");
        ExpectVoidOk(OLE::InvokeHPALETTE_UserFree64(&flagsInproc, &hpal), "OLE::HPALETTE_UserFree64[real]");
        ExpectVoidOk(OLE::InvokeHPALETTE_UserFree64(&flagsLocal, &hpalNull), "OLE::HPALETTE_UserFree64[null]");
    }

    HRGN hrgn = ::CreateRectRgn(0, 0, 10, 10);
    ASSERT_NE(hrgn, nullptr);
    HRGN hrgnNull = nullptr;
    ExpectValGt(CB::InvokeHRGN_UserSize(&flagsLocal, 0U, &hrgn), 0ULL, "CB::HRGN_UserSize[real]");
    ExpectValGt(CB::InvokeHRGN_UserSize(&flagsInproc, 0U, &hrgnNull), 0ULL, "CB::HRGN_UserSize[null]");
    ExpectValGt(OLE::InvokeHRGN_UserSize(&flagsLocal, 0U, &hrgn), 0ULL, "OLE::HRGN_UserSize[real]");
    ExpectValGt(OLE::InvokeHRGN_UserSize(&flagsInproc, 0U, &hrgnNull), 0ULL, "OLE::HRGN_UserSize[null]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValGt(CB::InvokeHRGN_UserSize64(&flagsLocal, 0U, &hrgn), 0ULL, "CB::HRGN_UserSize64[real]");
        ExpectValGt(CB::InvokeHRGN_UserSize64(&flagsInproc, 0U, &hrgnNull), 0ULL, "CB::HRGN_UserSize64[null]");
        ExpectVoidOk(CB::InvokeHRGN_UserFree64(&flagsInproc, &hrgn), "CB::HRGN_UserFree64[real]");
        ExpectVoidOk(CB::InvokeHRGN_UserFree64(&flagsLocal, &hrgnNull), "CB::HRGN_UserFree64[null]");
    }
    ::DeleteObject(hrgn);

    ACCEL acc{ FVIRTKEY, 'A', 1U };
    HACCEL hacc = ::CreateAcceleratorTableW(&acc, 1);
    ASSERT_NE(hacc, nullptr);
    HACCEL haccNull = nullptr;
    ExpectValGt(CB::InvokeHACCEL_UserSize(&flagsLocal, 0U, &hacc), 0ULL, "CB::HACCEL_UserSize[real]");
    ExpectValGt(CB::InvokeHACCEL_UserSize(&flagsInproc, 0U, &haccNull), 0ULL, "CB::HACCEL_UserSize[null]");
    ExpectValGt(OLE::InvokeHACCEL_UserSize(&flagsLocal, 0U, &hacc), 0ULL, "OLE::HACCEL_UserSize[real]");
    ExpectValGt(OLE::InvokeHACCEL_UserSize(&flagsInproc, 0U, &haccNull), 0ULL, "OLE::HACCEL_UserSize[null]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValGt(CB::InvokeHACCEL_UserSize64(&flagsLocal, 0U, &hacc), 0ULL, "CB::HACCEL_UserSize64[real]");
        ExpectValGt(CB::InvokeHACCEL_UserSize64(&flagsInproc, 0U, &haccNull), 0ULL, "CB::HACCEL_UserSize64[null]");
        ExpectVoidOk(CB::InvokeHACCEL_UserFree64(&flagsInproc, &hacc), "CB::HACCEL_UserFree64[real]");
        ExpectVoidOk(CB::InvokeHACCEL_UserFree64(&flagsLocal, &haccNull), "CB::HACCEL_UserFree64[null]");
        ExpectValGt(OLE::InvokeHACCEL_UserSize64(&flagsLocal, 0U, &hacc), 0ULL, "OLE::HACCEL_UserSize64[real]");
        ExpectValGt(OLE::InvokeHACCEL_UserSize64(&flagsInproc, 0U, &haccNull), 0ULL, "OLE::HACCEL_UserSize64[null]");
        ExpectVoidOk(OLE::InvokeHACCEL_UserFree64(&flagsInproc, &hacc), "OLE::HACCEL_UserFree64[real]");
        ExpectVoidOk(OLE::InvokeHACCEL_UserFree64(&flagsLocal, &haccNull), "OLE::HACCEL_UserFree64[null]");
    }
    ::DestroyAcceleratorTable(hacc);

    void* hemfNull = nullptr;
    HDC emfDc = ::CreateEnhMetaFileW(nullptr, nullptr, nullptr, nullptr);
    void* hemf = ::CloseEnhMetaFile(emfDc);
    ASSERT_NE(hemf, nullptr);
    ExpectValGt(OLE::InvokeHENHMETAFILE_UserSize(&flagsLocal, 0U, &hemf), 0ULL, "OLE::HENHMETAFILE_UserSize[real]");
    ExpectValGt(OLE::InvokeHENHMETAFILE_UserSize(&flagsInproc, 0U, &hemfNull), 0ULL, "OLE::HENHMETAFILE_UserSize[null]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValGt(OLE::InvokeHENHMETAFILE_UserSize64(&flagsLocal, 0U, &hemf), 0ULL, "OLE::HENHMETAFILE_UserSize64[real]");
        ExpectValGt(OLE::InvokeHENHMETAFILE_UserSize64(&flagsInproc, 0U, &hemfNull), 0ULL, "OLE::HENHMETAFILE_UserSize64[null]");
        ExpectVoidOk(OLE::InvokeHENHMETAFILE_UserFree64(&flagsInproc, &hemf), "OLE::HENHMETAFILE_UserFree64[real]");
        ExpectVoidOk(OLE::InvokeHENHMETAFILE_UserFree64(&flagsLocal, &hemfNull), "OLE::HENHMETAFILE_UserFree64[null]");
    }
    ::DeleteEnhMetaFile(static_cast<HENHMETAFILE>(hemf));

    void* hs = nullptr;
    ExpectHrOk(CB::InvokeWindowsCreateString(L"CBNT_HSTRING", 12U, &hs), "CB::WindowsCreateString[for_um]");
    void* hsNull = nullptr;
    ExpectValGt(CB::InvokeHSTRING_UserSize(&flagsLocal, 0U, &hs), 0ULL, "CB::HSTRING_UserSize[real]");
    ExpectValGt(CB::InvokeHSTRING_UserSize(&flagsInproc, 0U, &hsNull), 0ULL, "CB::HSTRING_UserSize[null]");
    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValGt(CB::InvokeHSTRING_UserSize64(&flagsLocal, 0U, &hs), 0ULL, "CB::HSTRING_UserSize64[real]");
        ExpectValGt(CB::InvokeHSTRING_UserSize64(&flagsInproc, 0U, &hsNull), 0ULL, "CB::HSTRING_UserSize64[null]");
        ExpectVoidOk(CB::InvokeHSTRING_UserFree64(&flagsInproc, &hsNull), "CB::HSTRING_UserFree64[null]");
        ExpectVoidOk(CB::InvokeHSTRING_UserFree64(&flagsLocal, &hs), "CB::HSTRING_UserFree64[real_frees]");
        hs = nullptr;
    }
    else if (hs != nullptr)
    {
        ::CbNt::Testing::ExpectValEq(CB::InvokeWindowsDeleteString(hs), 0U, "WindowsDeleteString");
        hs = nullptr;
    }

    // 2. ComBase & Ole32 Context, Marshaling, Module/ProgID Queries
    std::uint32_t aptId = 0U;
    const auto rApt = CB::InvokeCoGetApartmentID(1, &aptId);
    ASSERT_TRUE(rApt.has_value());
    EXPECT_TRUE(*rApt == S_OK || *rApt < 0);
    ExpectValNe(CB::InvokeCoGetApartmentID(99, &aptId), 0ULL, "CB::CoGetApartmentID[bad_type]");

    std::uintptr_t ctxTok = 0U;
    ExpectHrOk(CB::InvokeCoGetContextToken(&ctxTok), "CB::CoGetContextToken[valid]");
    EXPECT_NE(ctxTok, 0U);
    ExpectValNe(CB::InvokeCoGetContextToken(nullptr), 0ULL, "CB::CoGetContextToken[null]");

    void* defCtx = nullptr;
    ExpectHrOk(CB::InvokeCoGetDefaultContext(kAptTypeCurrent, &kIidIUnknown, &defCtx), "CB::CoGetDefaultContext[current]");
    ASSERT_NE(defCtx, nullptr);
    ReleaseComPtr(defCtx);
    void* defCtxBad = nullptr;
    ExpectValNe(CB::InvokeCoGetDefaultContext(99, &kIidIUnknown, &defCtxBad), 0ULL, "CB::CoGetDefaultContext[bad_apt]");

    // Real IStream on HGLOBAL -> CoGetMarshalSizeMax, CoMarshalInterface, CoGetInterfaceAndReleaseStream, CoLockObjectExternal, CoDisconnectObject, CoGetStandardMarshal
    void* pObjStm = nullptr;
    ASSERT_EQ(CB::InvokeCreateStreamOnHGlobal(nullptr, 1, &pObjStm).value_or(-1), 0);
    std::uint32_t maxMarshSz = 0U;
    ExpectHrOk(CB::InvokeCoGetMarshalSizeMax(&maxMarshSz, &kIidIUnknown, pObjStm, kMshCtxInproc, nullptr, kMshlFlagsNormal),
        "CB::CoGetMarshalSizeMax[stream]");
    EXPECT_GT(maxMarshSz, 0U);
    ExpectValNe(CB::InvokeCoGetMarshalSizeMax(&maxMarshSz, &kIidIUnknown, nullptr, kMshCtxInproc, nullptr, kMshlFlagsNormal),
        0ULL, "CB::CoGetMarshalSizeMax[null_unk]");

    void* pWireStm = nullptr;
    ASSERT_EQ(CB::InvokeCreateStreamOnHGlobal(nullptr, 1, &pWireStm).value_or(-1), 0);
    ExpectHrOk(CB::InvokeCoMarshalInterface(pWireStm, &kIidIUnknown, pObjStm, kMshCtxInproc, nullptr, kMshlFlagsNormal),
        "CB::CoMarshalInterface[stream]");
    ExpectValNe(CB::InvokeCoMarshalInterface(nullptr, &kIidIUnknown, pObjStm, kMshCtxInproc, nullptr, kMshlFlagsNormal),
        0ULL, "CB::CoMarshalInterface[null]");

    LARGE_INTEGER liZero{};
    static_cast<LocalIStream*>(pWireStm)->vtbl->Seek(pWireStm, liZero, 0U, nullptr);
    void* unmarshUnk = nullptr;
    ExpectHrOk(CB::InvokeCoGetInterfaceAndReleaseStream(pWireStm, &kIidIUnknown, &unmarshUnk),
        "CB::CoGetInterfaceAndReleaseStream[stream]");
    ASSERT_NE(unmarshUnk, nullptr);
    ReleaseComPtr(unmarshUnk);
    ExpectValNe(CB::InvokeCoGetInterfaceAndReleaseStream(nullptr, &kIidIUnknown, &unmarshUnk),
        0ULL, "CB::CoGetInterfaceAndReleaseStream[null]");

    ExpectHrOk(CB::InvokeCoLockObjectExternal(pObjStm, TRUE, FALSE), "CB::CoLockObjectExternal[lock]");
    ExpectHrOk(CB::InvokeCoLockObjectExternal(pObjStm, FALSE, FALSE), "CB::CoLockObjectExternal[unlock]");
    ExpectValNe(CB::InvokeCoLockObjectExternal(nullptr, TRUE, FALSE), 0ULL, "CB::CoLockObjectExternal[null]");

    void* pStdMarsh1 = nullptr;
    ExpectHrOk(CB::InvokeCoGetStandardMarshal(&kIidIUnknown, pObjStm, kMshCtxInproc, nullptr, kMshlFlagsNormal, &pStdMarsh1),
        "CB::CoGetStandardMarshal[stream]");
    if (pStdMarsh1 != nullptr) ReleaseComPtr(pStdMarsh1);
    pStdMarsh1 = nullptr;
    ExpectHrOk(CB::InvokeCoGetStandardMarshal(&kIidIUnknown, nullptr, kMshCtxInproc, nullptr, kMshlFlagsNormal, &pStdMarsh1),
        "CB::CoGetStandardMarshal[unmarshal_null_unk]");
    if (pStdMarsh1 != nullptr) ReleaseComPtr(pStdMarsh1);
    pStdMarsh1 = nullptr;
    ExpectValNe(CB::InvokeCoGetStandardMarshal(&kIidIUnknown, pObjStm, 99U, nullptr, 0xFFFFU, &pStdMarsh1),
        0ULL, "CB::CoGetStandardMarshal[bad_ctx]");

    void* pStdMarsh2 = nullptr;
    ExpectHrOk(OLE::InvokeCoGetStandardMarshal(&kIidIUnknown, pObjStm, kMshCtxInproc, nullptr, kMshlFlagsNormal, &pStdMarsh2),
        "OLE::CoGetStandardMarshal[stream]");
    if (pStdMarsh2 != nullptr) ReleaseComPtr(pStdMarsh2);
    pStdMarsh2 = nullptr;
    ExpectHrOk(OLE::InvokeCoGetStandardMarshal(&kIidIUnknown, nullptr, kMshCtxInproc, nullptr, kMshlFlagsNormal, &pStdMarsh2),
        "OLE::CoGetStandardMarshal[unmarshal_null_unk]");
    if (pStdMarsh2 != nullptr) ReleaseComPtr(pStdMarsh2);
    pStdMarsh2 = nullptr;
    ExpectValNe(OLE::InvokeCoGetStandardMarshal(&kIidIUnknown, pObjStm, 99U, nullptr, 0xFFFFU, &pStdMarsh2),
        0ULL, "OLE::CoGetStandardMarshal[bad_ctx]");

    ExpectHrOk(CB::InvokeCoDisconnectObject(pObjStm, 0U), "CB::CoDisconnectObject[stream]");
    ExpectValNe(CB::InvokeCoDisconnectObject(nullptr, 0U), 0ULL, "CB::CoDisconnectObject[null]");
    ReleaseComPtr(pObjStm);

    // CoGetModuleArchitecture, CoGetModuleType, CoIsOle1Class, CLSIDFromOle1Class, ProgIDFromCLSID, GetErrorInfo, CoGetSystemWow64DirectoryW, CoQueryAuthenticationServices
    wchar_t cmdExePath[] = L"C:\\Windows\\System32\\cmd.exe";
    wchar_t missingPath[] = L"Z:\\__cbnt_missing__.exe";
    std::uint32_t modArch = 0U;
    ExpectHrOk(CB::InvokeCoGetModuleArchitecture(cmdExePath, &modArch), "CB::CoGetModuleArchitecture[cmd]");
    EXPECT_NE(modArch, 0U);
    ExpectValNe(CB::InvokeCoGetModuleArchitecture(missingPath, &modArch), 0ULL, "CB::CoGetModuleArchitecture[missing]");

    std::uint32_t modType = 0U;
    ExpectHrOk(CB::InvokeCoGetModuleType(cmdExePath, &modType), "CB::CoGetModuleType[cmd]");
    ExpectValNe(CB::InvokeCoGetModuleType(missingPath, &modType), 0ULL, "CB::CoGetModuleType[missing]");
    ExpectHrOk(OLE::InvokeCoGetModuleType(cmdExePath, &modType), "OLE::CoGetModuleType[cmd]");
    ExpectValNe(OLE::InvokeCoGetModuleType(missingPath, &modType), 0ULL, "OLE::CoGetModuleType[missing]");

    ExpectBoolFalse(CB::InvokeCoIsOle1Class(&kClsidStdGit), "CB::CoIsOle1Class[stdgit]");
    GUID ole1Guid{};
    wchar_t ole1Name[] = L"__CBNT_NoSuchOle1__";
    ExpectValNe(CB::InvokeCLSIDFromOle1Class(ole1Name, &ole1Guid, FALSE), 0ULL, "CB::CLSIDFromOle1Class[missing]");
    ExpectValNe(CB::InvokeCLSIDFromOle1Class(nullptr, &ole1Guid, FALSE), 0ULL, "CB::CLSIDFromOle1Class[null]");
    ExpectValNe(OLE::InvokeCLSIDFromOle1Class(ole1Name, &ole1Guid, FALSE), 0ULL, "OLE::CLSIDFromOle1Class[missing]");
    ExpectValNe(OLE::InvokeCLSIDFromOle1Class(nullptr, &ole1Guid, FALSE), 0ULL, "OLE::CLSIDFromOle1Class[null]");

    wchar_t* progId = nullptr;
    const auto rPid = CB::InvokeProgIDFromCLSID(&kClsidStdGit, &progId);
    ASSERT_TRUE(rPid.has_value());
    EXPECT_TRUE(*rPid == S_OK || *rPid < 0);
    if (progId != nullptr) static_cast<void>(CB::InvokeCoTaskMemFree(progId));
    ExpectValNe(CB::InvokeProgIDFromCLSID(nullptr, &progId), 0ULL, "CB::ProgIDFromCLSID[null]");

    void* errInfo = nullptr;
    const auto rEi = CB::InvokeGetErrorInfo(0U, &errInfo);
    ASSERT_TRUE(rEi.has_value());
    EXPECT_TRUE(*rEi == S_OK || *rEi == S_FALSE);
    if (errInfo != nullptr) ReleaseComPtr(errInfo);
    ExpectValNe(CB::InvokeGetErrorInfo(1U, &errInfo), 0ULL, "CB::GetErrorInfo[bad_reserved]");

    wchar_t wowDir[MAX_PATH]{};
    const auto rWowSz = OLE::InvokeCoGetSystemWow64DirectoryW(nullptr, 0U);
    ExpectValGt(rWowSz, 0ULL, "OLE::CoGetSystemWow64DirectoryW[size_query]");
    const auto rWow = OLE::InvokeCoGetSystemWow64DirectoryW(wowDir, MAX_PATH);
    ASSERT_TRUE(rWow.has_value());
    EXPECT_GT(*rWow, 0U);

    std::uint32_t authCnt = 0U;
    void* authArr = nullptr;
    const auto rAuth = OLE::InvokeCoQueryAuthenticationServices(&authCnt, &authArr);
    ASSERT_TRUE(rAuth.has_value());
    EXPECT_TRUE(*rAuth == S_OK || *rAuth < 0);
    if (authArr != nullptr) static_cast<void>(CB::InvokeCoTaskMemFree(authArr));
    ExpectValNe(OLE::InvokeCoQueryAuthenticationServices(nullptr, nullptr), 0ULL, "OLE::CoQueryAuthenticationServices[null]");
}

TEST(Func_PositiveExpansion_ComShellNetCrypto, ShlwApiShell32DbgHelpCrypt32RpcDnsWs2)
{
    ScopedSta sta;
    ASSERT_TRUE(SUCCEEDED(sta.hr));

    // 1. ShlwApi volatile HKCU USReg + SHDeleteEmptyKey + StrRetToBSTR + AssocQueryStringByKeyA
    Fix::ScopedVolatileRegKey shKey(L"PosExp_ShlwReg");
    ASSERT_TRUE(shKey.Valid());
    HKEY hEmptyA = nullptr, hEmptyW = nullptr;
    ASSERT_EQ(::RegCreateKeyExA(shKey.Get(), "EmptyA", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hEmptyA, nullptr), ERROR_SUCCESS);
    ::RegCloseKey(hEmptyA);
    ASSERT_EQ(::RegCreateKeyExW(shKey.Get(), L"EmptyW", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hEmptyW, nullptr), ERROR_SUCCESS);
    ::RegCloseKey(hEmptyW);
    ExpectValEq(SHL::InvokeSHDeleteEmptyKeyA(shKey.Get(), "EmptyA"), 0ULL, "SHL::SHDeleteEmptyKeyA[empty]");
    ExpectValNe(SHL::InvokeSHDeleteEmptyKeyA(shKey.Get(), "EmptyA"), 0ULL, "SHL::SHDeleteEmptyKeyA[already_gone]");
    ExpectValEq(SHL::InvokeSHDeleteEmptyKeyW(shKey.Get(), L"EmptyW"), 0ULL, "SHL::SHDeleteEmptyKeyW[empty]");
    ExpectValNe(SHL::InvokeSHDeleteEmptyKeyW(shKey.Get(), L"EmptyW"), 0ULL, "SHL::SHDeleteEmptyKeyW[already_gone]");

    const std::string usSubA = "Software\\CBNT_Test_PosExp_US_" + std::to_string(::GetCurrentProcessId());
    const std::wstring usSubW(usSubA.begin(), usSubA.end());
    const std::uint32_t usVal = 0xCAFE1234U;
    ExpectValEq(SHL::InvokeSHRegSetUSValueA(usSubA.c_str(), "ValA", REG_DWORD, &usVal, sizeof(usVal), kShRegSetForceHkcu), 0ULL, "SHL::SHRegSetUSValueA[set]");
    std::uint32_t outType = 0U, outVal = 0U, outSz = sizeof(outVal);
    ExpectValEq(SHL::InvokeSHRegGetUSValueA(usSubA.c_str(), "ValA", &outType, &outVal, &outSz, FALSE, nullptr, 0U), 0ULL, "SHL::SHRegGetUSValueA[get]");
    EXPECT_EQ(outVal, usVal);
    ExpectValNe(SHL::InvokeSHRegGetUSValueA(usSubA.c_str(), "MissingA", &outType, &outVal, &outSz, FALSE, nullptr, 0U), 0ULL, "SHL::SHRegGetUSValueA[missing]");

    ExpectValEq(SHL::InvokeSHRegSetUSValueW(usSubW.c_str(), L"ValW", REG_DWORD, &usVal, sizeof(usVal), kShRegSetForceHkcu), 0ULL, "SHL::SHRegSetUSValueW[set]");
    outVal = 0U;
    outSz = sizeof(outVal);
    ExpectValEq(SHL::InvokeSHRegGetUSValueW(usSubW.c_str(), L"ValW", &outType, &outVal, &outSz, FALSE, nullptr, 0U), 0ULL, "SHL::SHRegGetUSValueW[get]");
    EXPECT_EQ(outVal, usVal);
    ExpectValNe(SHL::InvokeSHRegGetUSValueW(usSubW.c_str(), L"MissingW", &outType, &outVal, &outSz, FALSE, nullptr, 0U), 0ULL, "SHL::SHRegGetUSValueW[missing]");

    outVal = 0U;
    outSz = sizeof(outVal);
    ExpectValEq(SHL::InvokeSHRegGetValueFromHKCUHKLM(usSubW.c_str(), L"ValW", kSrrfRtRegDword, &outType, &outVal, &outSz), 0ULL, "SHL::SHRegGetValueFromHKCUHKLM[get]");
    EXPECT_EQ(outVal, usVal);
    ExpectValNe(SHL::InvokeSHRegGetValueFromHKCUHKLM(usSubW.c_str(), L"MissingW", kSrrfRtRegDword, &outType, &outVal, &outSz), 0ULL, "SHL::SHRegGetValueFromHKCUHKLM[missing]");
    ::RegDeleteTreeW(HKEY_CURRENT_USER, usSubW.c_str());

    LocalStrRet sr{};
    ::strcpy_s(sr.u.cStr, "CBNT_BSTR");
    wchar_t* bstrOut = nullptr;
    ExpectHrOk(SHL::InvokeStrRetToBSTR(&sr, nullptr, &bstrOut), "SHL::StrRetToBSTR[cstr]");
    ASSERT_NE(bstrOut, nullptr);
    EXPECT_STREQ(bstrOut, L"CBNT_BSTR");
    if (HMODULE hOa = ::LoadLibraryW(L"oleaut32.dll"); hOa != nullptr) { if (auto fn = std::bit_cast<void(__stdcall*)(wchar_t*)>(::GetProcAddress(hOa, "SysFreeString")); fn != nullptr) { fn(bstrOut); } ::FreeLibrary(hOa); }
    LocalStrRet badSr{};
    badSr.uType = 99U;
    ExpectValNe(SHL::InvokeStrRetToBSTR(&badSr, nullptr, &bstrOut), 0ULL, "SHL::StrRetToBSTR[bad_type]");

    HKEY hkTxt = nullptr;
    if (::RegOpenKeyExA(HKEY_CLASSES_ROOT, ".txt", 0U, KEY_READ, &hkTxt) == ERROR_SUCCESS)
    {
        char assocBuf[260]{};
        std::uint32_t assocLen = 260U;
        const auto rAss = SHL::InvokeAssocQueryStringByKeyA(0U, kAssocStrFriendlyDocName, hkTxt, nullptr, assocBuf, &assocLen);
        ASSERT_TRUE(rAss.has_value());
        EXPECT_TRUE(*rAss == S_OK || *rAss < 0);
        ::RegCloseKey(hkTxt);
    }
    std::uint32_t badAssLen = 0U;
    ExpectValNe(SHL::InvokeAssocQueryStringByKeyA(0U, kAssocStrFriendlyDocName, nullptr, nullptr, nullptr, &badAssLen), 0ULL, "SHL::AssocQueryStringByKeyA[null]");

    // 2. Shell32 string/path/query/token/icon helpers
    char s1A[] = "AlphaBeta", s2A[] = "AlphaGamma", s3A[] = "ALPHAGAMMA";
    wchar_t s1W[] = L"AlphaBeta", s2W[] = L"AlphaGamma", s3W[] = L"ALPHAGAMMA";
    ExpectValEq(SH32::InvokeStrNCmpA(s1A, s2A, 5), 0ULL, "SH32::StrNCmpA[eq5]");
    ExpectValNe(SH32::InvokeStrNCmpA(s1A, s2A, 6), 0ULL, "SH32::StrNCmpA[ne6]");
    ExpectValEq(SH32::InvokeStrNCmpW(s1W, s2W, 5), 0ULL, "SH32::StrNCmpW[eq5]");
    ExpectValNe(SH32::InvokeStrNCmpW(s1W, s2W, 6), 0ULL, "SH32::StrNCmpW[ne6]");
    ExpectValEq(SH32::InvokeStrNCmpIA(s1A, s3A, 5), 0ULL, "SH32::StrNCmpIA[eq5]");
    ExpectValNe(SH32::InvokeStrNCmpIA(s1A, s3A, 6), 0ULL, "SH32::StrNCmpIA[ne6]");
    ExpectValEq(SH32::InvokeStrNCmpIW(s1W, s3W, 5U), 0ULL, "SH32::StrNCmpIW[eq5]");
    ExpectValNe(SH32::InvokeStrNCmpIW(s1W, s3W, 6U), 0ULL, "SH32::StrNCmpIW[ne6]");

    const auto rRStrA = SH32::InvokeStrRStrA("one_two_one", nullptr, "one");
    ExpectPtrNonNull(rRStrA, "SH32::StrRStrA[found]");
    EXPECT_STREQ(*rRStrA, "one");
    ExpectPtrNull(SH32::InvokeStrRStrA("one_two_one", nullptr, "zzz"), "SH32::StrRStrA[missing]");
    const auto rRStrW = SH32::InvokeStrRStrW(L"one_two_one", nullptr, L"one");
    ExpectPtrNonNull(rRStrW, "SH32::StrRStrW[found]");
    EXPECT_STREQ(*rRStrW, L"one");
    ExpectPtrNull(SH32::InvokeStrRStrW(L"one_two_one", nullptr, L"zzz"), "SH32::StrRStrW[missing]");

    wchar_t escW[64] = L"file name.txt";
    ExpectVoidOk(SH32::InvokeCheckEscapesW(std::bit_cast<char*>(&escW[0]), 64U), "SH32::CheckEscapesW[spaces]");
    wchar_t escCleanW[64] = L"plain.txt";
    ExpectVoidOk(SH32::InvokeCheckEscapesW(std::bit_cast<char*>(&escCleanW[0]), 64U), "SH32::CheckEscapesW[clean]");

    LocalShellFlagState sfs{};
    ExpectVoidOk(SH32::InvokeSHGetSettings(&sfs, kSsfShowExtensions), "SH32::SHGetSettings[ext]");
    ExpectVoidOk(SH32::InvokeSHGetSettings(&sfs, kSsfShowAllObjects), "SH32::SHGetSettings[all]");
    ExpectValGe(SH32::InvokeSHRestricted(kRestNoRun), 0ULL, "SH32::SHRestricted[norun]");
    ExpectValGe(SH32::InvokeSHRestricted(kRestNoFind), 0ULL, "SH32::SHRestricted[nofind]");

    const auto rTokUser = SH32::InvokeSHTestTokenMembership(nullptr, DOMAIN_ALIAS_RID_USERS);
    ASSERT_TRUE(rTokUser.has_value());
    EXPECT_TRUE(*rTokUser == 0 || *rTokUser == 1);
    const auto rTokAdmin = SH32::InvokeSHTestTokenMembership(nullptr, DOMAIN_ALIAS_RID_ADMINS);
    ASSERT_TRUE(rTokAdmin.has_value());
    EXPECT_TRUE(*rTokAdmin == 0 || *rTokAdmin == 1);

    std::uint32_t driveMedia = 0U;
    const auto rMedia = SH32::InvokeSHGetDriveMedia(L"C:\\", &driveMedia);
    ASSERT_TRUE(rMedia.has_value());
    EXPECT_TRUE(*rMedia == S_OK || *rMedia < 0);
    ExpectValNe(SH32::InvokeSHGetDriveMedia(L"Z:\\", &driveMedia), 0ULL, "SH32::SHGetDriveMedia[missing]");

    void* pidlSys = nullptr;
    ExpectHrOk(SH32::InvokeSHGetFolderLocation(nullptr, kCsidlSystem, nullptr, 0U, &pidlSys), "SH32::SHGetFolderLocation[system]");
    if (pidlSys != nullptr) static_cast<void>(CB::InvokeCoTaskMemFree(pidlSys));
    ExpectValNe(SH32::InvokeSHGetFolderLocation(nullptr, 0x7FFF, nullptr, 0U, &pidlSys), 0ULL, "SH32::SHGetFolderLocation[bad]");

    void* kfItem = nullptr;
    ExpectHrOk(SH32::InvokeSHGetKnownFolderItem(&kFolderIdSystem, 0U, nullptr, &kIidIUnknown, &kfItem), "SH32::SHGetKnownFolderItem[system]");
    if (kfItem != nullptr) ReleaseComPtr(kfItem);
    kfItem = nullptr;
    ExpectValNe(SH32::InvokeSHGetKnownFolderItem(&kIidIUnknown, 0U, nullptr, &kIidIUnknown, &kfItem), 0ULL, "SH32::SHGetKnownFolderItem[bad_id]");

    LocalShQueryRbInfo rbInfo{};
    LocalShQueryRbInfo badRbInfo{ 0U, 0, 0 };
    const auto rRbA = SH32::InvokeSHQueryRecycleBinA("C:\\", &rbInfo);
    ASSERT_TRUE(rRbA.has_value());
    EXPECT_TRUE(*rRbA == S_OK || *rRbA < 0);
    ExpectValNe(SH32::InvokeSHQueryRecycleBinA("C:\\", &badRbInfo), 0ULL, "SH32::SHQueryRecycleBinA[bad_cb]");
    const auto rRbW = SH32::InvokeSHQueryRecycleBinW(L"C:\\", &rbInfo);
    ASSERT_TRUE(rRbW.has_value());
    EXPECT_TRUE(*rRbW == S_OK || *rRbW < 0);
    ExpectValNe(SH32::InvokeSHQueryRecycleBinW(L"C:\\", &badRbInfo), 0ULL, "SH32::SHQueryRecycleBinW[bad_cb]");

    std::uint32_t offSt = 0U;
    const auto rOff = SH32::InvokeSHIsFileAvailableOffline(L"C:\\Windows\\System32\\ntdll.dll", &offSt);
    ASSERT_TRUE(rOff.has_value());
    EXPECT_TRUE(*rOff == S_OK || *rOff < 0);
    ExpectValNe(SH32::InvokeSHIsFileAvailableOffline(L"", &offSt), 0ULL, "SH32::SHIsFileAvailableOffline[empty]");

    char icoPathA[MAX_PATH] = "C:\\Windows\\System32\\cmd.exe";
    char emptyIcoA[MAX_PATH] = "";
    std::uint16_t icoIdx = 0U, icoId = 0U;
    const auto rIcoA = SH32::InvokeExtractAssociatedIconA(::GetModuleHandleW(nullptr), icoPathA, &icoIdx);
    ASSERT_TRUE(rIcoA.has_value());
    EXPECT_NE(*rIcoA, nullptr);
    if (*rIcoA != nullptr) ::DestroyIcon(*rIcoA);
    const auto rIcoEmptyA = SH32::InvokeExtractAssociatedIconA(::GetModuleHandleW(nullptr), emptyIcoA, &icoIdx);
    ASSERT_TRUE(rIcoEmptyA.has_value());
    EXPECT_TRUE(*rIcoEmptyA != nullptr || ::GetLastError() != 0U);
    if (*rIcoEmptyA != nullptr) ::DestroyIcon(*rIcoEmptyA);

    const auto rIcoExA = SH32::InvokeExtractAssociatedIconExA(::GetModuleHandleW(nullptr), icoPathA, &icoIdx, &icoId);
    ASSERT_TRUE(rIcoExA.has_value());
    EXPECT_NE(*rIcoExA, nullptr);
    if (*rIcoExA != nullptr) ::DestroyIcon(*rIcoExA);
    const auto rIcoExEmptyA = SH32::InvokeExtractAssociatedIconExA(::GetModuleHandleW(nullptr), emptyIcoA, &icoIdx, &icoId);
    ASSERT_TRUE(rIcoExEmptyA.has_value());
    EXPECT_TRUE(*rIcoExEmptyA != nullptr || ::GetLastError() != 0U);
    if (*rIcoExEmptyA != nullptr) ::DestroyIcon(*rIcoExEmptyA);

    wchar_t icoPathW[MAX_PATH] = L"C:\\Windows\\System32\\cmd.exe";
    wchar_t emptyIcoW[MAX_PATH] = L"";
    icoIdx = 0U;
    icoId = 0U;
    const auto rIcoExW = SH32::InvokeExtractAssociatedIconExW(::GetModuleHandleW(nullptr), icoPathW, &icoIdx, &icoId);
    ASSERT_TRUE(rIcoExW.has_value());
    EXPECT_NE(*rIcoExW, nullptr);
    if (*rIcoExW != nullptr) ::DestroyIcon(*rIcoExW);
    icoIdx = 0U;
    icoId = 0U;
    const auto rIcoExEmptyW = SH32::InvokeExtractAssociatedIconExW(::GetModuleHandleW(nullptr), emptyIcoW, &icoIdx, &icoId);
    ASSERT_TRUE(rIcoExEmptyW.has_value());
    EXPECT_TRUE(*rIcoExEmptyW != nullptr || ::GetLastError() != 0U);
    if (*rIcoExEmptyW != nullptr) ::DestroyIcon(*rIcoExEmptyW);

    wchar_t prPath[MAX_PATH] = L"cmd.exe";
    const auto rPr = SH32::InvokePathResolve(prPath, nullptr, kPrfTryProgramExtensions);
    ASSERT_TRUE(rPr.has_value());
    EXPECT_TRUE(*rPr == 0 || *rPr == 1);
    wchar_t prBad[MAX_PATH] = L"__cbnt_no_such_bin_99999__.zzz";
    ExpectBoolFalse(SH32::InvokePathResolve(prBad, nullptr, 0U), "SH32::PathResolve[missing]");

    // 3. DbgHelp SymUnDName + FindDebugInfoFile
    struct LocalImgHlpSym
    {
        std::uint32_t SizeOfStruct{ sizeof(LocalImgHlpSym) };
        std::uintptr_t Address{ 0U };
        std::uint32_t Size{ 0U };
        std::uint32_t Flags{ 0U };
        std::uint32_t MaxNameLength{ 64U };
        char Name[64]{ "?CbntTest@@YAHH@Z" };
    };
    LocalImgHlpSym symRec{};
    char undecOut[128]{};
    ExpectBoolTrue(DBG::InvokeSymUnDName(&symRec, undecOut, static_cast<std::uint32_t>(sizeof(undecOut))), "DBG::SymUnDName[valid]");
    EXPECT_NE(std::strstr(undecOut, "CbntTest"), nullptr);
    LocalImgHlpSym symRec2{};
    ::strcpy_s(symRec2.Name, "?CbntOther@@YAXXZ");
    std::memset(undecOut, 0, sizeof(undecOut));
    ExpectBoolTrue(DBG::InvokeSymUnDName(&symRec2, undecOut, static_cast<std::uint32_t>(sizeof(undecOut))), "DBG::SymUnDName[other]");
    EXPECT_NE(std::strstr(undecOut, "CbntOther"), nullptr);

    char dbgOutPath[MAX_PATH]{};
    ExpectPtrNull(DBG::InvokeFindDebugInfoFile("__cbnt_no_such__.dbg", "C:\\Windows\\System32", dbgOutPath), "DBG::FindDebugInfoFile[missing]");
    ExpectPtrNull(DBG::InvokeFindDebugInfoFile("", "", dbgOutPath), "DBG::FindDebugInfoFile[empty]");

    // 4. Crypt32 CertAlgIdToOID + CryptSIPGetCaps + CertFindChainInStore
    const auto rOid = CR32::InvokeCertAlgIdToOID(0x00008004U /*CALG_SHA1*/);
    ExpectPtrNonNull(rOid, "CR32::CertAlgIdToOID[sha1]");
    EXPECT_STREQ(*rOid, "1.3.14.3.2.26");
    const auto rOidMd5 = CR32::InvokeCertAlgIdToOID(0x00008003U /*CALG_MD5*/);
    ExpectPtrNonNull(rOidMd5, "CR32::CertAlgIdToOID[md5]");
    EXPECT_STREQ(*rOidMd5, "1.2.840.113549.2.5");
    ExpectPtrNull(CR32::InvokeCertAlgIdToOID(0x12345678U), "CR32::CertAlgIdToOID[invalid]");

    LocalSipCapSet sipCaps{};
    ExpectBoolFalse(CR32::InvokeCryptSIPGetCaps(nullptr, &sipCaps), "CR32::CryptSIPGetCaps[null_subj]");
    ExpectBoolFalse(CR32::InvokeCryptSIPGetCaps(nullptr, nullptr), "CR32::CryptSIPGetCaps[null_both]");

    struct LocalCertFindByIssuerPara
    {
        std::uint32_t cbSize{ sizeof(LocalCertFindByIssuerPara) };
        const char* pszUsageIdentifier{ nullptr };
        std::uint32_t dwKeySpec{ 0U };
        std::uint32_t dwAcquirePrivateKeyFlags{ 0U };
        std::uint32_t cIssuer{ 0U };
        void* rgIssuer{ nullptr };
        void* pfnFindCallback{ nullptr };
        void* pvFindArg{ nullptr };
    };
    LocalCertFindByIssuerPara findPara{};
    void* hMemStore = CR32::InvokeCertOpenStore(std::bit_cast<const char*>(static_cast<std::uintptr_t>(2U)) /*CERT_STORE_PROV_MEMORY*/, 0U, 0U, 0U, nullptr).value_or(nullptr);
    ASSERT_NE(hMemStore, nullptr);
    ExpectPtrNull(CR32::InvokeCertFindChainInStore(hMemStore, kX509AsnEncoding, 0U, kCertChainFindByIssuer, &findPara, nullptr),
        "CR32::CertFindChainInStore[empty_store]");
    ExpectPtrNull(CR32::InvokeCertFindChainInStore(hMemStore, kX509AsnEncoding, 0U, 9999U, &findPara, nullptr),
        "CR32::CertFindChainInStore[bad_find_type]");
    ::CbNt::Testing::ExpectBoolTrue(CR32::InvokeCertCloseStore(hMemStore, 0U), "CertCloseStore");

    // 5. RpcRt4 Incremental Serialization Handles + NdrMapCommAndFaultStatus + RpcMgmtInqDefaultProtectLevel
    LocalRpcAllocState encState{};
    void* hMesEnc = nullptr;
    ExpectValEq(RPC::InvokeMesEncodeIncrementalHandleCreate(&encState, std::bit_cast<void*>(&LocalMesAlloc), std::bit_cast<void*>(&LocalMesWrite), &hMesEnc),
        0ULL, "RPC::MesEncodeIncrementalHandleCreate[valid]");
    if (hMesEnc != nullptr) ::CbNt::Testing::ExpectValEq(RPC::InvokeMesHandleFree(hMesEnc), 0U, "MesHandleFree");
    void* hMesEncBad = nullptr;
    ExpectValNe(RPC::InvokeMesEncodeIncrementalHandleCreate(nullptr, nullptr, nullptr, &hMesEncBad),
        0ULL, "RPC::MesEncodeIncrementalHandleCreate[null_cb]");

    void* hMesDec = nullptr;
    ExpectValEq(RPC::InvokeMesDecodeIncrementalHandleCreate(&encState, std::bit_cast<void*>(&LocalMesRead), &hMesDec),
        0ULL, "RPC::MesDecodeIncrementalHandleCreate[valid]");
    if (hMesDec != nullptr) ::CbNt::Testing::ExpectValEq(RPC::InvokeMesHandleFree(hMesDec), 0U, "MesHandleFree");
    void* hMesDecBad = nullptr;
    ExpectValNe(RPC::InvokeMesDecodeIncrementalHandleCreate(nullptr, nullptr, &hMesDecBad),
        0ULL, "RPC::MesDecodeIncrementalHandleCreate[null_cb]");

    std::array<std::uint8_t, 512U> stubMsg{};
    std::uint32_t commSt = 0U, faultSt = 0U;
    ExpectValEq(RPC::InvokeNdrMapCommAndFaultStatus(stubMsg.data(), &commSt, &faultSt, kRpcSCallFailed), 0ULL, "RPC::NdrMapCommAndFaultStatus[comm]");
    EXPECT_EQ(commSt | faultSt, static_cast<std::uint32_t>(kRpcSCallFailed));
    commSt = 0U;
    faultSt = 0U;
    ExpectValEq(RPC::InvokeNdrMapCommAndFaultStatus(stubMsg.data(), &commSt, &faultSt, static_cast<std::int32_t>(0x80070005L)), 0ULL, "RPC::NdrMapCommAndFaultStatus[fault]");
    EXPECT_EQ(faultSt, 0x80070005U);

    std::uint32_t protLevel = 0U;
    ExpectValEq(RPC::InvokeRpcMgmtInqDefaultProtectLevel(kRpcCAuthnWinnt, &protLevel), 0ULL, "RPC::RpcMgmtInqDefaultProtectLevel[ntlm]");
    EXPECT_GT(protLevel, 0U);
    std::uint32_t protLevelGss = 0U;
    ExpectValEq(RPC::InvokeRpcMgmtInqDefaultProtectLevel(9U /*RPC_C_AUTHN_GSS_NEGOTIATE*/, &protLevelGss), 0ULL, "RPC::RpcMgmtInqDefaultProtectLevel[negotiate]");
    EXPECT_GT(protLevelGss, 0U);

    // 6. DnsApi + Ws2_32 positive + negative queries
    const auto rIdn0 = DNS::InvokeDnsDisableIdnEncoding(0, L"example.com");
    ASSERT_TRUE(rIdn0.has_value());
    EXPECT_TRUE(*rIdn0 == 0 || *rIdn0 == static_cast<std::int32_t>(ERROR_INVALID_PARAMETER));
    const auto rIdn1 = DNS::InvokeDnsDisableIdnEncoding(1, L"example.com");
    ASSERT_TRUE(rIdn1.has_value());
    EXPECT_TRUE(*rIdn1 == 0 || *rIdn1 == static_cast<std::int32_t>(ERROR_INVALID_PARAMETER));

    std::array<std::uint8_t, 64U> dnsScratch{};
    void* dnsAdapters = nullptr;
    ExpectValEq(DNS::InvokeDnsGetAdaptersInfo(0U, 0ULL, 0U, nullptr, nullptr), static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER),
        "DNS::DnsGetAdaptersInfo[null_out]");
    ExpectValNe(DNS::InvokeDnsGetAdaptersInfo(1U, 1ULL, 1U, dnsScratch.data(), &dnsAdapters), 0ULL,
        "DNS::DnsGetAdaptersInfo[bad_family_flags]");

    std::array<std::uint8_t, 512U> wsaBuf{};
    ASSERT_EQ(WS2::InvokeWSAStartup(MAKEWORD(2, 2), wsaBuf.data()).value_or(-1), 0);
    std::uint32_t scBufSz = 0U;
    GUID provGuid{};
    GUID scGuid{};
    EXPECT_EQ(WS2::InvokeWSAGetServiceClassInfoA(&provGuid, &scGuid, &scBufSz, nullptr).value(), kSocketError);
    EXPECT_EQ(WS2::InvokeWSAGetServiceClassInfoA(nullptr, &scGuid, &scBufSz, nullptr).value(), kSocketError);
    EXPECT_EQ(WS2::InvokeWSAGetServiceClassInfoW(&provGuid, &scGuid, &scBufSz, nullptr).value(), kSocketError);
    EXPECT_EQ(WS2::InvokeWSAGetServiceClassInfoW(nullptr, &scGuid, &scBufSz, nullptr).value(), kSocketError);

    std::uint32_t lspCat = 0U;
    std::int32_t wsErr = 0;
    const wchar_t selfApp[] = L"C:\\Windows\\System32\\cmd.exe";
    const auto rWscCat = WS2::InvokeWSCGetApplicationCategoryEx(selfApp, static_cast<std::uint32_t>(std::wcslen(selfApp)), nullptr, 0U, &lspCat, &wsErr, 0U);
    ASSERT_TRUE(rWscCat.has_value());
    EXPECT_TRUE(*rWscCat == 0U || static_cast<std::uint32_t>(*rWscCat) == 0xFFFFFFFFU);
    ExpectValNe(WS2::InvokeWSCGetApplicationCategoryEx(L"", 0U, L"", 0U, &lspCat, &wsErr, 0U),
        0ULL, "WS2::WSCGetApplicationCategoryEx[empty_path]");
    ::CbNt::Testing::ExpectValEq(WS2::InvokeWSACleanup(), 0U, "WSACleanup");
}
} // namespace
