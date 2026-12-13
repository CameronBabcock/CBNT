#pragma once

/// @file Win32uGdi.h
/// @brief Win32k GDI subsystem system calls (NtGdi*, excluding DdDDI).
/// @note Contains 344 verified W32pServiceTable syscalls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches W32pArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"
#include "Win32uTypes.h"

namespace CbNt::Native
{
/// @brief Win32k/DXGK system call `NtGdiAbortDoc` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1188, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiAbortDoc` (0x3472B0), ordinal 137, source `sdk_header:wingdi.h(AbortDoc)`.
using TFnNtGdiAbortDoc = std::int32_t(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiAbortDoc` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiAbortDoc, NativeError> ResolveNtGdiAbortDoc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiAbortDoc>(s_cache, ModuleNames::Win32u, "NtGdiAbortDoc");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiAbortDoc(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiAbortDoc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiAbortPath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1189, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiAbortPath` (0x357140), ordinal 138, source `sdk_header:wingdi.h(AbortPath)`.
using TFnNtGdiAbortPath = WinBool(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiAbortPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiAbortPath, NativeError> ResolveNtGdiAbortPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiAbortPath>(s_cache, ModuleNames::Win32u, "NtGdiAbortPath");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiAbortPath(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiAbortPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiAddEmbFontToDC` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x118A, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param fontId [in] Source type `PULONG64`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiAddEmbFontToDC` (0x347310), ordinal 139, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiAddEmbFontToDC = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, std::uint64_t* fontId);
/// @brief Dynamically resolves `NtGdiAddEmbFontToDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiAddEmbFontToDC, NativeError> ResolveNtGdiAddEmbFontToDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiAddEmbFontToDC>(s_cache, ModuleNames::Win32u, "NtGdiAddEmbFontToDC");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiAddEmbFontToDC(HDC dcHandle, std::uint64_t* fontId) noexcept
{
    const auto fn = ResolveNtGdiAddEmbFontToDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, fontId);
}

/// @brief Win32k/DXGK system call `NtGdiAddFontMemResourceEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10FB, `sa=1`).
/// @param fileView [in,optional] Source type `PVOID`.
/// @param size [in,optional] Source type `ULONG`.
/// @param designVector [in,out] Source type `PVOID`.
/// @param numFonts [in] Source type `PULONG`.
/// @param numFonts2 [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiAddFontMemResourceEx` (0x14CA80), ordinal 140, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiAddFontMemResourceEx = ULongPtr(CBNT_NTAPI*)(
    void* fileView,
    std::uint32_t size,
    void* designVector,
    std::uint32_t* numFonts,
    void* numFonts2);
/// @brief Dynamically resolves `NtGdiAddFontMemResourceEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiAddFontMemResourceEx, NativeError> ResolveNtGdiAddFontMemResourceEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiAddFontMemResourceEx>(s_cache, ModuleNames::Win32u, "NtGdiAddFontMemResourceEx");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiAddFontMemResourceEx(
    void* fileView,
    std::uint32_t size,
    void* designVector,
    std::uint32_t* numFonts,
    void* numFonts2) noexcept
{
    const auto fn = ResolveNtGdiAddFontMemResourceEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileView, size, designVector, numFonts, numFonts2);
}

/// @brief Win32k/DXGK system call `NtGdiAddFontResourceW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x118B, `sa=2`).
/// @param string [in] Source type `PCWSTR`.
/// @param fl [in] Source type `ULONG`.
/// @param fl2 [in] Source type `ULONG`.
/// @param fl3 [in] Source type `ULONG`.
/// @param fl4 [in] Source type `ULONG`.
/// @param designVector [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiAddFontResourceW` (0x115040), ordinal 141, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiAddFontResourceW = ULongPtr(CBNT_NTAPI*)(
    const wchar_t* string,
    std::uint32_t fl,
    std::uint32_t fl2,
    std::uint32_t fl3,
    std::uint32_t fl4,
    void* designVector);
/// @brief Dynamically resolves `NtGdiAddFontResourceW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiAddFontResourceW, NativeError> ResolveNtGdiAddFontResourceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiAddFontResourceW>(s_cache, ModuleNames::Win32u, "NtGdiAddFontResourceW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiAddFontResourceW(
    const wchar_t* string,
    std::uint32_t fl,
    std::uint32_t fl2,
    std::uint32_t fl3,
    std::uint32_t fl4,
    void* designVector) noexcept
{
    const auto fn = ResolveNtGdiAddFontResourceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, fl, fl2, fl3, fl4, designVector);
}

/// @brief Win32k/DXGK system call `NtGdiAddInitialFonts` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x118C, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiAddInitialFonts` (0x15E1F0), ordinal 142, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiAddInitialFonts = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGdiAddInitialFonts` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiAddInitialFonts, NativeError> ResolveNtGdiAddInitialFonts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiAddInitialFonts>(s_cache, ModuleNames::Win32u, "NtGdiAddInitialFonts");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiAddInitialFonts() noexcept
{
    const auto fn = ResolveNtGdiAddInitialFonts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtGdiAddRemoteFontToDC` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x118D, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param pageNumber [in] Source type `ULONG`.
/// @param pageNumber2 [in] Source type `ULONG`.
/// @param universalFontId [in,out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiAddRemoteFontToDC` (0x3202C0), ordinal 143, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiAddRemoteFontToDC = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    std::uint32_t pageNumber,
    std::uint32_t pageNumber2,
    void* universalFontId);
/// @brief Dynamically resolves `NtGdiAddRemoteFontToDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiAddRemoteFontToDC, NativeError> ResolveNtGdiAddRemoteFontToDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiAddRemoteFontToDC>(s_cache, ModuleNames::Win32u, "NtGdiAddRemoteFontToDC");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiAddRemoteFontToDC(
    HDC dcHandle,
    std::uint32_t pageNumber,
    std::uint32_t pageNumber2,
    void* universalFontId) noexcept
{
    const auto fn = ResolveNtGdiAddRemoteFontToDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, pageNumber, pageNumber2, universalFontId);
}

/// @brief Win32k/DXGK system call `NtGdiAddRemoteMMInstanceToDC` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x118E, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param source [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiAddRemoteMMInstanceToDC` (0x347450), ordinal 144, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiAddRemoteMMInstanceToDC = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, const void* source, SizeT length);
/// @brief Dynamically resolves `NtGdiAddRemoteMMInstanceToDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiAddRemoteMMInstanceToDC, NativeError> ResolveNtGdiAddRemoteMMInstanceToDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiAddRemoteMMInstanceToDC>(s_cache, ModuleNames::Win32u, "NtGdiAddRemoteMMInstanceToDC");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiAddRemoteMMInstanceToDC(HDC dcHandle, const void* source, SizeT length) noexcept
{
    const auto fn = ResolveNtGdiAddRemoteMMInstanceToDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, source, length);
}

/// @brief Win32k/DXGK system call `NtGdiAlphaBlend` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1075, `sa=8`).
/// @param hdcDst [in] Source type `HDC`.
/// @param xDst [in] Source type `LONG`.
/// @param yDst [in] Source type `LONG`.
/// @param cxDst [in] Source type `LONG`.
/// @param cyDst [in] Source type `LONG`.
/// @param hdcSrc [in] Source type `HDC`.
/// @param xSrc [in] Source type `LONG`.
/// @param ySrc [in] Source type `LONG`.
/// @param cxSrc [in] Source type `LONG`.
/// @param cySrc [in] Source type `LONG`.
/// @param blendFunction [in] Source type `ULONG`.
/// @param hcmXform [in,optional] Source type `HANDLE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiAlphaBlend` (0x1A0530), ordinal 145, source `manual_kernel_audit`.
using TFnNtGdiAlphaBlend = WinBool(CBNT_NTAPI*)(
    HDC hdcDst,
    std::int32_t xDst,
    std::int32_t yDst,
    std::int32_t cxDst,
    std::int32_t cyDst,
    HDC hdcSrc,
    std::int32_t xSrc,
    std::int32_t ySrc,
    std::int32_t cxSrc,
    std::int32_t cySrc,
    std::uint32_t blendFunction,
    NtHandle hcmXform);
/// @brief Dynamically resolves `NtGdiAlphaBlend` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiAlphaBlend, NativeError> ResolveNtGdiAlphaBlend() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiAlphaBlend>(s_cache, ModuleNames::Win32u, "NtGdiAlphaBlend");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiAlphaBlend(
    HDC hdcDst,
    std::int32_t xDst,
    std::int32_t yDst,
    std::int32_t cxDst,
    std::int32_t cyDst,
    HDC hdcSrc,
    std::int32_t xSrc,
    std::int32_t ySrc,
    std::int32_t cxSrc,
    std::int32_t cySrc,
    std::uint32_t blendFunction,
    NtHandle hcmXform) noexcept
{
    const auto fn = ResolveNtGdiAlphaBlend();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdcDst, xDst, yDst, cxDst, cyDst, hdcSrc, xSrc, ySrc, cxSrc, cySrc, blendFunction, hcmXform);
}

/// @brief Win32k/DXGK system call `NtGdiAngleArc` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x118F, `sa=2`).
/// @param hdc [in] Source type `HDC`.
/// @param x [in] Source type `int`.
/// @param y [in] Source type `int`.
/// @param r [in] Source type `DWORD`.
/// @param startAngle [in] Source type `FLOAT`.
/// @param sweepAngle [in] Source type `FLOAT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiAngleArc` (0x14FEA0), ordinal 146, source `sdk_header:wingdi.h(AngleArc)`.
using TFnNtGdiAngleArc = WinBool(CBNT_NTAPI*)(
    HDC hdc,
    std::int32_t x,
    std::int32_t y,
    std::uint32_t r,
    float startAngle,
    float sweepAngle);
/// @brief Dynamically resolves `NtGdiAngleArc` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiAngleArc, NativeError> ResolveNtGdiAngleArc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiAngleArc>(s_cache, ModuleNames::Win32u, "NtGdiAngleArc");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiAngleArc(
    HDC hdc,
    std::int32_t x,
    std::int32_t y,
    std::uint32_t r,
    float startAngle,
    float sweepAngle) noexcept
{
    const auto fn = ResolveNtGdiAngleArc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, x, y, r, startAngle, sweepAngle);
}

/// @brief Win32k/DXGK system call `NtGdiAnyLinkedFonts` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1190, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiAnyLinkedFonts` (0x2162F0), ordinal 147, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiAnyLinkedFonts = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGdiAnyLinkedFonts` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiAnyLinkedFonts, NativeError> ResolveNtGdiAnyLinkedFonts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiAnyLinkedFonts>(s_cache, ModuleNames::Win32u, "NtGdiAnyLinkedFonts");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiAnyLinkedFonts() noexcept
{
    const auto fn = ResolveNtGdiAnyLinkedFonts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtGdiArcInternal` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1191, `sa=6`).
/// @param operationClass [in] Source type `ULONG`.
/// @param dcHandle [in] Source type `HDC`.
/// @param left [in] Source type `ULONG_PTR`.
/// @param top [in] Source type `ULONG_PTR`.
/// @param right [in] Source type `ULONG_PTR`.
/// @param bottom [in] Source type `ULONG_PTR`.
/// @param xr1 [in] Source type `ULONG_PTR`.
/// @param yr1 [in] Source type `ULONG_PTR`.
/// @param xr2 [in] Source type `ULONG_PTR`.
/// @param yr2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiArcInternal` (0x14F320), ordinal 148, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiArcInternal = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t operationClass,
    HDC dcHandle,
    ULongPtr left,
    ULongPtr top,
    ULongPtr right,
    ULongPtr bottom,
    ULongPtr xr1,
    ULongPtr yr1,
    ULongPtr xr2,
    ULongPtr yr2);
/// @brief Dynamically resolves `NtGdiArcInternal` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiArcInternal, NativeError> ResolveNtGdiArcInternal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiArcInternal>(s_cache, ModuleNames::Win32u, "NtGdiArcInternal");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiArcInternal(
    std::uint32_t operationClass,
    HDC dcHandle,
    ULongPtr left,
    ULongPtr top,
    ULongPtr right,
    ULongPtr bottom,
    ULongPtr xr1,
    ULongPtr yr1,
    ULongPtr xr2,
    ULongPtr yr2) noexcept
{
    const auto fn = ResolveNtGdiArcInternal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(operationClass, dcHandle, left, top, right, bottom, xr1, yr1, xr2, yr2);
}

/// @brief Win32k/DXGK system call `NtGdiBRUSHOBJ_DeleteRbrush` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1192, `sa=0`).
/// @param brushobjDeleteRbrushObject [in,optional] Source type `ULONG_PTR`.
/// @param parameter [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiBRUSHOBJ_DeleteRbrush` (0x1F5390), ordinal 149, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiBRUSHOBJ_DeleteRbrush = ULongPtr(CBNT_NTAPI*)(ULongPtr brushobjDeleteRbrushObject, ULongPtr parameter);
/// @brief Dynamically resolves `NtGdiBRUSHOBJ_DeleteRbrush` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiBRUSHOBJ_DeleteRbrush, NativeError> ResolveNtGdiBRUSHOBJ_DeleteRbrush() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiBRUSHOBJ_DeleteRbrush>(s_cache, ModuleNames::Win32u, "NtGdiBRUSHOBJ_DeleteRbrush");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiBRUSHOBJ_DeleteRbrush(ULongPtr brushobjDeleteRbrushObject, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtGdiBRUSHOBJ_DeleteRbrush();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(brushobjDeleteRbrushObject, parameter);
}

/// @brief Win32k/DXGK system call `NtGdiBRUSHOBJ_hGetColorTransform` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1193, `sa=0`).
/// @param pbo [in] Source type `BRUSHOBJ*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiBRUSHOBJ_hGetColorTransform` (0x1F68F0), ordinal 150, source `sdk_header:wingdi.h(BRUSHOBJ_hGetColorTransform)`.
using TFnNtGdiBRUSHOBJ_hGetColorTransform = ULongPtr(CBNT_NTAPI*)(void* pbo);
/// @brief Dynamically resolves `NtGdiBRUSHOBJ_hGetColorTransform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiBRUSHOBJ_hGetColorTransform, NativeError> ResolveNtGdiBRUSHOBJ_hGetColorTransform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiBRUSHOBJ_hGetColorTransform>(s_cache, ModuleNames::Win32u, "NtGdiBRUSHOBJ_hGetColorTransform");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiBRUSHOBJ_hGetColorTransform(void* pbo) noexcept
{
    const auto fn = ResolveNtGdiBRUSHOBJ_hGetColorTransform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbo);
}

/// @brief Win32k/DXGK system call `NtGdiBRUSHOBJ_pvAllocRbrush` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1194, `sa=0`).
/// @param pbo [in] Source type `BRUSHOBJ*`.
/// @param cj [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiBRUSHOBJ_pvAllocRbrush` (0x35A790), ordinal 151, source `sdk_header:wingdi.h(BRUSHOBJ_pvAllocRbrush)`.
using TFnNtGdiBRUSHOBJ_pvAllocRbrush = ULongPtr(CBNT_NTAPI*)(void* pbo, std::uint32_t cj);
/// @brief Dynamically resolves `NtGdiBRUSHOBJ_pvAllocRbrush` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiBRUSHOBJ_pvAllocRbrush, NativeError> ResolveNtGdiBRUSHOBJ_pvAllocRbrush() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiBRUSHOBJ_pvAllocRbrush>(s_cache, ModuleNames::Win32u, "NtGdiBRUSHOBJ_pvAllocRbrush");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiBRUSHOBJ_pvAllocRbrush(void* pbo, std::uint32_t cj) noexcept
{
    const auto fn = ResolveNtGdiBRUSHOBJ_pvAllocRbrush();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbo, cj);
}

/// @brief Win32k/DXGK system call `NtGdiBRUSHOBJ_pvGetRbrush` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1195, `sa=0`).
/// @param pbo [in] Source type `BRUSHOBJ*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiBRUSHOBJ_pvGetRbrush` (0x2351B0), ordinal 152, source `sdk_header:wingdi.h(BRUSHOBJ_pvGetRbrush)`.
using TFnNtGdiBRUSHOBJ_pvGetRbrush = ULongPtr(CBNT_NTAPI*)(void* pbo);
/// @brief Dynamically resolves `NtGdiBRUSHOBJ_pvGetRbrush` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiBRUSHOBJ_pvGetRbrush, NativeError> ResolveNtGdiBRUSHOBJ_pvGetRbrush() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiBRUSHOBJ_pvGetRbrush>(s_cache, ModuleNames::Win32u, "NtGdiBRUSHOBJ_pvGetRbrush");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiBRUSHOBJ_pvGetRbrush(void* pbo) noexcept
{
    const auto fn = ResolveNtGdiBRUSHOBJ_pvGetRbrush();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbo);
}

/// @brief Win32k/DXGK system call `NtGdiBRUSHOBJ_ulGetBrushColor` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1196, `sa=0`).
/// @param pbo [in] Source type `BRUSHOBJ*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiBRUSHOBJ_ulGetBrushColor` (0x6BD40), ordinal 153, source `sdk_header:wingdi.h(BRUSHOBJ_ulGetBrushColor)`.
using TFnNtGdiBRUSHOBJ_ulGetBrushColor = ULongPtr(CBNT_NTAPI*)(void* pbo);
/// @brief Dynamically resolves `NtGdiBRUSHOBJ_ulGetBrushColor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiBRUSHOBJ_ulGetBrushColor, NativeError> ResolveNtGdiBRUSHOBJ_ulGetBrushColor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiBRUSHOBJ_ulGetBrushColor>(s_cache, ModuleNames::Win32u, "NtGdiBRUSHOBJ_ulGetBrushColor");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiBRUSHOBJ_ulGetBrushColor(void* pbo) noexcept
{
    const auto fn = ResolveNtGdiBRUSHOBJ_ulGetBrushColor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pbo);
}

/// @brief Win32k/DXGK system call `NtGdiBeginGdiRendering` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1197, `sa=0`).
/// @param gdiRenderingContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiBeginGdiRendering` (0xC6C40), ordinal 154, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiBeginGdiRendering = ULongPtr(CBNT_NTAPI*)(ULongPtr gdiRenderingContext, ULongPtr parameter, ULongPtr parameter2);
/// @brief Dynamically resolves `NtGdiBeginGdiRendering` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiBeginGdiRendering, NativeError> ResolveNtGdiBeginGdiRendering() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiBeginGdiRendering>(s_cache, ModuleNames::Win32u, "NtGdiBeginGdiRendering");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiBeginGdiRendering(ULongPtr gdiRenderingContext, ULongPtr parameter, ULongPtr parameter2) noexcept
{
    const auto fn = ResolveNtGdiBeginGdiRendering();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(gdiRenderingContext, parameter, parameter2);
}

/// @brief Win32k/DXGK system call `NtGdiBeginPath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10F5, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiBeginPath` (0x161710), ordinal 155, source `sdk_header:wingdi.h(BeginPath)`.
using TFnNtGdiBeginPath = WinBool(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiBeginPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiBeginPath, NativeError> ResolveNtGdiBeginPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiBeginPath>(s_cache, ModuleNames::Win32u, "NtGdiBeginPath");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiBeginPath(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiBeginPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiBitBlt` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1006, `sa=7`).
/// @param deviceContext [in] Source type `HDC`.
/// @param x [in] Source type `LONG`.
/// @param y [in] Source type `LONG`.
/// @param cx [in] Source type `ULONG_PTR`.
/// @param cy [in] Source type `ULONG_PTR`.
/// @param hdcSrc [in] Source type `HDC`.
/// @param x1 [in] Source type `ULONG_PTR`.
/// @param y1 [in] Source type `ULONG_PTR`.
/// @param rop [in] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiBitBlt` (0x94420), ordinal 156, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiBitBlt = ULongPtr(CBNT_NTAPI*)(
    HDC deviceContext,
    std::int32_t x,
    std::int32_t y,
    ULongPtr cx,
    ULongPtr cy,
    HDC hdcSrc,
    ULongPtr x1,
    ULongPtr y1,
    std::uint32_t rop,
    std::uint32_t value,
    ULongPtr flags);
/// @brief Dynamically resolves `NtGdiBitBlt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiBitBlt, NativeError> ResolveNtGdiBitBlt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiBitBlt>(s_cache, ModuleNames::Win32u, "NtGdiBitBlt");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiBitBlt(
    HDC deviceContext,
    std::int32_t x,
    std::int32_t y,
    ULongPtr cx,
    ULongPtr cy,
    HDC hdcSrc,
    ULongPtr x1,
    ULongPtr y1,
    std::uint32_t rop,
    std::uint32_t value,
    ULongPtr flags) noexcept
{
    const auto fn = ResolveNtGdiBitBlt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(deviceContext, x, y, cx, cy, hdcSrc, x1, y1, rop, value, flags);
}

/// @brief Win32k/DXGK system call `NtGdiCLIPOBJ_bEnum` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1198, `sa=0`).
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param cj [in] Source type `ULONG`.
/// @param pul [in] Source type `ULONG*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCLIPOBJ_bEnum` (0x6D120), ordinal 157, source `sdk_header:wingdi.h(CLIPOBJ_bEnum)`.
using TFnNtGdiCLIPOBJ_bEnum = ULongPtr(CBNT_NTAPI*)(void* pco, std::uint32_t cj, std::uint32_t* pul);
/// @brief Dynamically resolves `NtGdiCLIPOBJ_bEnum` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCLIPOBJ_bEnum, NativeError> ResolveNtGdiCLIPOBJ_bEnum() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCLIPOBJ_bEnum>(s_cache, ModuleNames::Win32u, "NtGdiCLIPOBJ_bEnum");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCLIPOBJ_bEnum(void* pco, std::uint32_t cj, std::uint32_t* pul) noexcept
{
    const auto fn = ResolveNtGdiCLIPOBJ_bEnum();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pco, cj, pul);
}

/// @brief Win32k/DXGK system call `NtGdiCLIPOBJ_cEnumStart` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1199, `sa=1`).
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param all [in] Source type `BOOL`.
/// @param type [in] Source type `ULONG`.
/// @param direction [in] Source type `ULONG`.
/// @param limit [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCLIPOBJ_cEnumStart` (0x233470), ordinal 158, source `sdk_header:wingdi.h(CLIPOBJ_cEnumStart)`.
using TFnNtGdiCLIPOBJ_cEnumStart = ULongPtr(CBNT_NTAPI*)(
    void* pco,
    WinBool all,
    std::uint32_t type,
    std::uint32_t direction,
    std::uint32_t limit);
/// @brief Dynamically resolves `NtGdiCLIPOBJ_cEnumStart` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCLIPOBJ_cEnumStart, NativeError> ResolveNtGdiCLIPOBJ_cEnumStart() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCLIPOBJ_cEnumStart>(s_cache, ModuleNames::Win32u, "NtGdiCLIPOBJ_cEnumStart");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCLIPOBJ_cEnumStart(
    void* pco,
    WinBool all,
    std::uint32_t type,
    std::uint32_t direction,
    std::uint32_t limit) noexcept
{
    const auto fn = ResolveNtGdiCLIPOBJ_cEnumStart();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pco, all, type, direction, limit);
}

/// @brief Win32k/DXGK system call `NtGdiCLIPOBJ_ppoGetPath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x119A, `sa=0`).
/// @param pco [in] Source type `CLIPOBJ*`.
/// @return `void*`
/// @note Kernel stub: `win32kfull.sys!NtGdiCLIPOBJ_ppoGetPath` (0x6BED0), ordinal 159, source `sdk_header:wingdi.h(CLIPOBJ_ppoGetPath)`.
using TFnNtGdiCLIPOBJ_ppoGetPath = void*(CBNT_NTAPI*)(void* pco);
/// @brief Dynamically resolves `NtGdiCLIPOBJ_ppoGetPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCLIPOBJ_ppoGetPath, NativeError> ResolveNtGdiCLIPOBJ_ppoGetPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCLIPOBJ_ppoGetPath>(s_cache, ModuleNames::Win32u, "NtGdiCLIPOBJ_ppoGetPath");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeNtGdiCLIPOBJ_ppoGetPath(void* pco) noexcept
{
    const auto fn = ResolveNtGdiCLIPOBJ_ppoGetPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pco);
}

/// @brief Win32k/DXGK system call `NtGdiCancelDC` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x119B, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiCancelDC` (0x357610), ordinal 160, source `sdk_header:wingdi.h(CancelDC)`.
using TFnNtGdiCancelDC = WinBool(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiCancelDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCancelDC, NativeError> ResolveNtGdiCancelDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCancelDC>(s_cache, ModuleNames::Win32u, "NtGdiCancelDC");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiCancelDC(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiCancelDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiChangeGhostFont` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x119C, `sa=0`).
/// @param changeGhostFontData [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `LONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiChangeGhostFont` (0x357630), ordinal 161, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiChangeGhostFont = ULongPtr(CBNT_NTAPI*)(ULongPtr changeGhostFontData, std::int32_t length);
/// @brief Dynamically resolves `NtGdiChangeGhostFont` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiChangeGhostFont, NativeError> ResolveNtGdiChangeGhostFont() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiChangeGhostFont>(s_cache, ModuleNames::Win32u, "NtGdiChangeGhostFont");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiChangeGhostFont(ULongPtr changeGhostFontData, std::int32_t length) noexcept
{
    const auto fn = ResolveNtGdiChangeGhostFont();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(changeGhostFontData, length);
}

/// @brief Win32k/DXGK system call `NtGdiCheckBitmapBits` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x119D, `sa=4`).
/// @param dcHandle [in] Source type `HDC`.
/// @param rgbTriple [in] Source type `PVOID`.
/// @param rgbTriple2 [in] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param count [in] Source type `ULONG`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param count2 [in] Source type `ULONG`.
/// @param dlpBuffer [in] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCheckBitmapBits` (0x35EAB0), ordinal 162, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiCheckBitmapBits = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    void* rgbTriple,
    void* rgbTriple2,
    ULongPtr parameter,
    std::uint32_t count,
    ULongPtr parameter2,
    std::uint32_t count2,
    void* dlpBuffer);
/// @brief Dynamically resolves `NtGdiCheckBitmapBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCheckBitmapBits, NativeError> ResolveNtGdiCheckBitmapBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCheckBitmapBits>(s_cache, ModuleNames::Win32u, "NtGdiCheckBitmapBits");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCheckBitmapBits(
    HDC dcHandle,
    void* rgbTriple,
    void* rgbTriple2,
    ULongPtr parameter,
    std::uint32_t count,
    ULongPtr parameter2,
    std::uint32_t count2,
    void* dlpBuffer) noexcept
{
    const auto fn = ResolveNtGdiCheckBitmapBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, rgbTriple, rgbTriple2, parameter, count, parameter2, count2, dlpBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiClearBitmapAttributes` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x119E, `sa=0`).
/// @param bitmapAttributesContext [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiClearBitmapAttributes` (0x1E78F0), ordinal 163, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiClearBitmapAttributes = ULongPtr(CBNT_NTAPI*)(ULongPtr bitmapAttributesContext, ULongPtr flags);
/// @brief Dynamically resolves `NtGdiClearBitmapAttributes` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiClearBitmapAttributes, NativeError> ResolveNtGdiClearBitmapAttributes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiClearBitmapAttributes>(s_cache, ModuleNames::Win32u, "NtGdiClearBitmapAttributes");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiClearBitmapAttributes(ULongPtr bitmapAttributesContext, ULongPtr flags) noexcept
{
    const auto fn = ResolveNtGdiClearBitmapAttributes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitmapAttributesContext, flags);
}

/// @brief Win32k/DXGK system call `NtGdiClearBrushAttributes` (manual-audited, Build 10.0.26340.10032 ref SSN 0x119F, `sa=0`).
/// @param hbm [in] Source type `HBRUSH`.
/// @param flags [in] Source type `ULONG`.
/// @return `HBRUSH`
/// @note Kernel stub: `win32kfull.sys!NtGdiClearBrushAttributes` (0x1D1E60), ordinal 164, source `manual_kernel_audit`.
using TFnNtGdiClearBrushAttributes = HBRUSH(CBNT_NTAPI*)(HBRUSH hbm, std::uint32_t flags);
/// @brief Dynamically resolves `NtGdiClearBrushAttributes` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiClearBrushAttributes, NativeError> ResolveNtGdiClearBrushAttributes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiClearBrushAttributes>(s_cache, ModuleNames::Win32u, "NtGdiClearBrushAttributes");
}
[[nodiscard]] inline std::expected<HBRUSH, NativeError> InvokeNtGdiClearBrushAttributes(HBRUSH hbm, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtGdiClearBrushAttributes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hbm, flags);
}

/// @brief Win32k/DXGK system call `NtGdiCloseFigure` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10EC, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiCloseFigure` (0x163EA0), ordinal 165, source `sdk_header:wingdi.h(CloseFigure)`.
using TFnNtGdiCloseFigure = WinBool(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiCloseFigure` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCloseFigure, NativeError> ResolveNtGdiCloseFigure() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCloseFigure>(s_cache, ModuleNames::Win32u, "NtGdiCloseFigure");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiCloseFigure(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiCloseFigure();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiColorCorrectPalette` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11A0, `sa=2`).
/// @param dcHandle [in] Source type `HDC`.
/// @param paletteHandle [in] Source type `HPALETTE`.
/// @param deFirst [in] Source type `ULONG`.
/// @param outputBufferLength [in] Source type `ULONG`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @param outputBufferLength2 [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiColorCorrectPalette` (0x35ECE0), ordinal 166, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiColorCorrectPalette = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    HPALETTE paletteHandle,
    std::uint32_t deFirst,
    std::uint32_t outputBufferLength,
    void* outputBuffer,
    ULongPtr outputBufferLength2);
/// @brief Dynamically resolves `NtGdiColorCorrectPalette` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiColorCorrectPalette, NativeError> ResolveNtGdiColorCorrectPalette() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiColorCorrectPalette>(s_cache, ModuleNames::Win32u, "NtGdiColorCorrectPalette");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiColorCorrectPalette(
    HDC dcHandle,
    HPALETTE paletteHandle,
    std::uint32_t deFirst,
    std::uint32_t outputBufferLength,
    void* outputBuffer,
    ULongPtr outputBufferLength2) noexcept
{
    const auto fn = ResolveNtGdiColorCorrectPalette();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, paletteHandle, deFirst, outputBufferLength, outputBuffer, outputBufferLength2);
}

/// @brief Win32k/DXGK system call `NtGdiCombineRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x102F, `sa=0`).
/// @param hrgnDst [in] Source type `HRGN`.
/// @param hrgnSrc1 [in] Source type `HRGN`.
/// @param hrgnSrc2 [in] Source type `HRGN`.
/// @param mode [in] Source type `int`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kbase.sys!NtGdiCombineRgn` (0x54FC0), ordinal 167, source `sdk_header:wingdi.h(CombineRgn)`.
using TFnNtGdiCombineRgn = std::int32_t(CBNT_NTAPI*)(HRGN hrgnDst, HRGN hrgnSrc1, HRGN hrgnSrc2, std::int32_t mode);
/// @brief Dynamically resolves `NtGdiCombineRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCombineRgn, NativeError> ResolveNtGdiCombineRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCombineRgn>(s_cache, ModuleNames::Win32u, "NtGdiCombineRgn");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiCombineRgn(HRGN hrgnDst, HRGN hrgnSrc1, HRGN hrgnSrc2, std::int32_t mode) noexcept
{
    const auto fn = ResolveNtGdiCombineRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hrgnDst, hrgnSrc1, hrgnSrc2, mode);
}

/// @brief Win32k/DXGK system call `NtGdiCombineTransform` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10DD, `sa=0`).
/// @param xfOut [in] Source type `LPXFORM`.
/// @param xform1 [in] Source type `const XFORM*`.
/// @param xform2 [in] Source type `const XFORM*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiCombineTransform` (0x1C4AD0), ordinal 168, source `sdk_header:wingdi.h(CombineTransform)`.
using TFnNtGdiCombineTransform = WinBool(CBNT_NTAPI*)(void* xfOut, const void* xform1, const void* xform2);
/// @brief Dynamically resolves `NtGdiCombineTransform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCombineTransform, NativeError> ResolveNtGdiCombineTransform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCombineTransform>(s_cache, ModuleNames::Win32u, "NtGdiCombineTransform");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiCombineTransform(void* xfOut, const void* xform1, const void* xform2) noexcept
{
    const auto fn = ResolveNtGdiCombineTransform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(xfOut, xform1, xform2);
}

/// @brief Win32k/DXGK system call `NtGdiComputeXformCoefficients` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1083, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiComputeXformCoefficients` (0x1DB820), ordinal 169, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiComputeXformCoefficients = ULongPtr(CBNT_NTAPI*)(HDC dcHandle);
/// @brief Dynamically resolves `NtGdiComputeXformCoefficients` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiComputeXformCoefficients, NativeError> ResolveNtGdiComputeXformCoefficients() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiComputeXformCoefficients>(s_cache, ModuleNames::Win32u, "NtGdiComputeXformCoefficients");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiComputeXformCoefficients(HDC dcHandle) noexcept
{
    const auto fn = ResolveNtGdiComputeXformCoefficients();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle);
}

/// @brief Win32k/DXGK system call `NtGdiConfigureOPMProtectedOutput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11A1, `sa=0`).
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param source [in] Source type `const void*`.
/// @param numberOfBytes [in] Source type `SIZE_T`.
/// @param source2 [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiConfigureOPMProtectedOutput` (0x76F60), ordinal 170, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiConfigureOPMProtectedOutput = ULongPtr(CBNT_NTAPI*)(
    void* outputBuffer,
    const void* source,
    SizeT numberOfBytes,
    const void* source2);
/// @brief Dynamically resolves `NtGdiConfigureOPMProtectedOutput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiConfigureOPMProtectedOutput, NativeError> ResolveNtGdiConfigureOPMProtectedOutput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiConfigureOPMProtectedOutput>(s_cache, ModuleNames::Win32u, "NtGdiConfigureOPMProtectedOutput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiConfigureOPMProtectedOutput(
    void* outputBuffer,
    const void* source,
    SizeT numberOfBytes,
    const void* source2) noexcept
{
    const auto fn = ResolveNtGdiConfigureOPMProtectedOutput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, source, numberOfBytes, source2);
}

/// @brief Win32k/DXGK system call `NtGdiConvertMetafileRect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11A2, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param left [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiConvertMetafileRect` (0x1FEEF0), ordinal 171, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiConvertMetafileRect = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, ULongPtr left);
/// @brief Dynamically resolves `NtGdiConvertMetafileRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiConvertMetafileRect, NativeError> ResolveNtGdiConvertMetafileRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiConvertMetafileRect>(s_cache, ModuleNames::Win32u, "NtGdiConvertMetafileRect");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiConvertMetafileRect(HDC dcHandle, ULongPtr left) noexcept
{
    const auto fn = ResolveNtGdiConvertMetafileRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, left);
}

/// @brief Win32k/DXGK system call `NtGdiCreateBitmap` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1066, `sa=1`).
/// @param width [in] Source type `int`.
/// @param height [in] Source type `int`.
/// @param planes [in] Source type `UINT`.
/// @param bitCount [in] Source type `UINT`.
/// @param bits [in,optional] Source type `const void*`.
/// @return `HBITMAP`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateBitmap` (0x19DD00), ordinal 172, source `sdk_header:wingdi.h(CreateBitmap)`.
using TFnNtGdiCreateBitmap = HBITMAP(CBNT_NTAPI*)(
    std::int32_t width,
    std::int32_t height,
    std::uint32_t planes,
    std::uint32_t bitCount,
    const void* bits);
/// @brief Dynamically resolves `NtGdiCreateBitmap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateBitmap, NativeError> ResolveNtGdiCreateBitmap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateBitmap>(s_cache, ModuleNames::Win32u, "NtGdiCreateBitmap");
}
[[nodiscard]] inline std::expected<HBITMAP, NativeError> InvokeNtGdiCreateBitmap(
    std::int32_t width,
    std::int32_t height,
    std::uint32_t planes,
    std::uint32_t bitCount,
    const void* bits) noexcept
{
    const auto fn = ResolveNtGdiCreateBitmap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(width, height, planes, bitCount, bits);
}

/// @brief Win32k/DXGK system call `NtGdiCreateBitmapFromDxSurface` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11A3, `sa=1`).
/// @param dcHandle [in] Source type `HDC`.
/// @param value [in] Source type `ULONG`.
/// @param value2 [in] Source type `ULONG`.
/// @param value3 [in] Source type `ULONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateBitmapFromDxSurface` (0x3576A0), ordinal 173, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiCreateBitmapFromDxSurface = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    std::uint32_t value,
    std::uint32_t value2,
    std::uint32_t value3,
    void* outputBuffer);
/// @brief Dynamically resolves `NtGdiCreateBitmapFromDxSurface` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateBitmapFromDxSurface, NativeError> ResolveNtGdiCreateBitmapFromDxSurface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateBitmapFromDxSurface>(s_cache, ModuleNames::Win32u, "NtGdiCreateBitmapFromDxSurface");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreateBitmapFromDxSurface(
    HDC dcHandle,
    std::uint32_t value,
    std::uint32_t value2,
    std::uint32_t value3,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiCreateBitmapFromDxSurface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, value, value2, value3, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiCreateBitmapFromDxSurface2` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11A4, `sa=3`).
/// @param dcHandle [in] Source type `HDC`.
/// @param value [in] Source type `ULONG`.
/// @param value2 [in] Source type `ULONG`.
/// @param value3 [in] Source type `ULONG`.
/// @param value4 [in] Source type `ULONG`.
/// @param value5 [in] Source type `LONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateBitmapFromDxSurface2` (0x1D4960), ordinal 174, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiCreateBitmapFromDxSurface2 = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    std::uint32_t value,
    std::uint32_t value2,
    std::uint32_t value3,
    std::uint32_t value4,
    std::int32_t value5,
    void* outputBuffer);
/// @brief Dynamically resolves `NtGdiCreateBitmapFromDxSurface2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateBitmapFromDxSurface2, NativeError> ResolveNtGdiCreateBitmapFromDxSurface2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateBitmapFromDxSurface2>(s_cache, ModuleNames::Win32u, "NtGdiCreateBitmapFromDxSurface2");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreateBitmapFromDxSurface2(
    HDC dcHandle,
    std::uint32_t value,
    std::uint32_t value2,
    std::uint32_t value3,
    std::uint32_t value4,
    std::int32_t value5,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiCreateBitmapFromDxSurface2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, value, value2, value3, value4, value5, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiCreateClientObj` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10AC, `sa=0`).
/// @param flags [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateClientObj` (0x1EE7A0), ordinal 175, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiCreateClientObj = ULongPtr(CBNT_NTAPI*)(std::uint32_t flags);
/// @brief Dynamically resolves `NtGdiCreateClientObj` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateClientObj, NativeError> ResolveNtGdiCreateClientObj() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateClientObj>(s_cache, ModuleNames::Win32u, "NtGdiCreateClientObj");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreateClientObj(std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtGdiCreateClientObj();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}

/// @brief Win32k/DXGK system call `NtGdiCreateColorSpace` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1107, `sa=0`).
/// @param logColorSpace [in] Source type `const void*`.
/// @return `HCOLORSPACE`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateColorSpace` (0x283FF0), ordinal 176, source `manual_kernel_audit`.
using TFnNtGdiCreateColorSpace = HCOLORSPACE(CBNT_NTAPI*)(const void* logColorSpace);
/// @brief Dynamically resolves `NtGdiCreateColorSpace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateColorSpace, NativeError> ResolveNtGdiCreateColorSpace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateColorSpace>(s_cache, ModuleNames::Win32u, "NtGdiCreateColorSpace");
}
[[nodiscard]] inline std::expected<HCOLORSPACE, NativeError> InvokeNtGdiCreateColorSpace(const void* logColorSpace) noexcept
{
    const auto fn = ResolveNtGdiCreateColorSpace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(logColorSpace);
}

/// @brief Win32k/DXGK system call `NtGdiCreateColorTransform` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11A5, `sa=4`).
/// @param dcHandle [in] Source type `HDC`.
/// @param inputBlock16 [in,optional] Source type `const void*`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param optionValue [in] Source type `ULONG`.
/// @param outputBuffer2 [in,out,optional] Source type `PVOID`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param outputBuffer3 [in,out] Source type `PVOID`.
/// @param enabled2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateColorTransform` (0x35EFE0), ordinal 177, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiCreateColorTransform = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    const void* inputBlock16,
    void* outputBuffer,
    std::uint32_t optionValue,
    void* outputBuffer2,
    ULongPtr enabled,
    void* outputBuffer3,
    ULongPtr enabled2);
/// @brief Dynamically resolves `NtGdiCreateColorTransform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateColorTransform, NativeError> ResolveNtGdiCreateColorTransform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateColorTransform>(s_cache, ModuleNames::Win32u, "NtGdiCreateColorTransform");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreateColorTransform(
    HDC dcHandle,
    const void* inputBlock16,
    void* outputBuffer,
    std::uint32_t optionValue,
    void* outputBuffer2,
    ULongPtr enabled,
    void* outputBuffer3,
    ULongPtr enabled2) noexcept
{
    const auto fn = ResolveNtGdiCreateColorTransform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, inputBlock16, outputBuffer, optionValue, outputBuffer2, enabled, outputBuffer3, enabled2);
}

/// @brief Win32k/DXGK system call `NtGdiCreateCompatibleBitmap` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1046, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param width [in] Source type `INT`.
/// @param height [in] Source type `INT`.
/// @return `HBITMAP`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateCompatibleBitmap` (0x4CA70), ordinal 178, source `manual_kernel_audit`.
using TFnNtGdiCreateCompatibleBitmap = HBITMAP(CBNT_NTAPI*)(HDC hdc, std::int32_t width, std::int32_t height);
/// @brief Dynamically resolves `NtGdiCreateCompatibleBitmap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateCompatibleBitmap, NativeError> ResolveNtGdiCreateCompatibleBitmap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateCompatibleBitmap>(s_cache, ModuleNames::Win32u, "NtGdiCreateCompatibleBitmap");
}
[[nodiscard]] inline std::expected<HBITMAP, NativeError> InvokeNtGdiCreateCompatibleBitmap(HDC hdc, std::int32_t width, std::int32_t height) noexcept
{
    const auto fn = ResolveNtGdiCreateCompatibleBitmap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, width, height);
}

/// @brief Win32k/DXGK system call `NtGdiCreateCompatibleDC` (manual-audited, Build 10.0.26340.10032 ref SSN 0x104F, `sa=0`).
/// @param hdc [in,optional] Source type `HDC`.
/// @return `HDC`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateCompatibleDC` (0x284010), ordinal 179, source `manual_kernel_audit`.
using TFnNtGdiCreateCompatibleDC = HDC(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiCreateCompatibleDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateCompatibleDC, NativeError> ResolveNtGdiCreateCompatibleDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateCompatibleDC>(s_cache, ModuleNames::Win32u, "NtGdiCreateCompatibleDC");
}
[[nodiscard]] inline std::expected<HDC, NativeError> InvokeNtGdiCreateCompatibleDC(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiCreateCompatibleDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiCreateDIBBrush` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x106D, `sa=2`).
/// @param source [in] Source type `const void*`.
/// @param usage [in] Source type `ULONG`.
/// @param length [in] Source type `SIZE_T`.
/// @param value [in] Source type `LONG`.
/// @param value2 [in] Source type `LONG`.
/// @param packedDIB [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateDIBBrush` (0x2123D0), ordinal 180, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiCreateDIBBrush = ULongPtr(CBNT_NTAPI*)(
    const void* source,
    std::uint32_t usage,
    SizeT length,
    std::int32_t value,
    std::int32_t value2,
    const void* packedDIB);
/// @brief Dynamically resolves `NtGdiCreateDIBBrush` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateDIBBrush, NativeError> ResolveNtGdiCreateDIBBrush() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateDIBBrush>(s_cache, ModuleNames::Win32u, "NtGdiCreateDIBBrush");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreateDIBBrush(
    const void* source,
    std::uint32_t usage,
    SizeT length,
    std::int32_t value,
    std::int32_t value2,
    const void* packedDIB) noexcept
{
    const auto fn = ResolveNtGdiCreateDIBBrush();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, usage, length, value, value2, packedDIB);
}

/// @brief Win32k/DXGK system call `NtGdiCreateDIBSection` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1092, `sa=5`).
/// @param dcHandle [in] Source type `HDC`.
/// @param sectionHandle [in,optional] Source type `HANDLE`.
/// @param bits [in] Source type `PVOID`.
/// @param bitmapInfo [in,out,optional] Source type `PVOID`.
/// @param usage [in] Source type `ULONG`.
/// @param usage2 [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @param pbmi [in] Source type `const void*`.
/// @param pbmi2 [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateDIBSection` (0x269200), ordinal 181, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiCreateDIBSection = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    NtHandle sectionHandle,
    void* bits,
    void* bitmapInfo,
    std::uint32_t usage,
    std::uint32_t usage2,
    std::uint32_t flags,
    const void* pbmi,
    const void* pbmi2);
/// @brief Dynamically resolves `NtGdiCreateDIBSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateDIBSection, NativeError> ResolveNtGdiCreateDIBSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateDIBSection>(s_cache, ModuleNames::Win32u, "NtGdiCreateDIBSection");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreateDIBSection(
    HDC dcHandle,
    NtHandle sectionHandle,
    void* bits,
    void* bitmapInfo,
    std::uint32_t usage,
    std::uint32_t usage2,
    std::uint32_t flags,
    const void* pbmi,
    const void* pbmi2) noexcept
{
    const auto fn = ResolveNtGdiCreateDIBSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, sectionHandle, bits, bitmapInfo, usage, usage2, flags, pbmi, pbmi2);
}

/// @brief Win32k/DXGK system call `NtGdiCreateDIBitmapInternal` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1096, `sa=7`).
/// @param dcHandle [in] Source type `HDC`.
/// @param value [in] Source type `LONG`.
/// @param value2 [in] Source type `LONG`.
/// @param init [in] Source type `ULONG`.
/// @param pjBits [in] Source type `const void*`.
/// @param bitmapInfo [in,out] Source type `PVOID`.
/// @param usage [in] Source type `ULONG`.
/// @param pbmi [in] Source type `const void*`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param unusedArg10 [in] Source type `ULONG_PTR`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateDIBitmapInternal` (0x46AF0), ordinal 182, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiCreateDIBitmapInternal = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    std::int32_t value,
    std::int32_t value2,
    std::uint32_t init,
    const void* pjBits,
    void* bitmapInfo,
    std::uint32_t usage,
    const void* pbmi,
    ULongPtr parameter,
    ULongPtr unusedArg10,
    void* outputBuffer);
/// @brief Dynamically resolves `NtGdiCreateDIBitmapInternal` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateDIBitmapInternal, NativeError> ResolveNtGdiCreateDIBitmapInternal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateDIBitmapInternal>(s_cache, ModuleNames::Win32u, "NtGdiCreateDIBitmapInternal");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreateDIBitmapInternal(
    HDC dcHandle,
    std::int32_t value,
    std::int32_t value2,
    std::uint32_t init,
    const void* pjBits,
    void* bitmapInfo,
    std::uint32_t usage,
    const void* pbmi,
    ULongPtr parameter,
    ULongPtr unusedArg10,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiCreateDIBitmapInternal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, value, value2, init, pjBits, bitmapInfo, usage, pbmi, parameter, unusedArg10, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiCreateEllipticRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11A6, `sa=0`).
/// @param x1 [in] Source type `int`.
/// @param y1 [in] Source type `int`.
/// @param x2 [in] Source type `int`.
/// @param y2 [in] Source type `int`.
/// @return `HRGN`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateEllipticRgn` (0x162570), ordinal 183, source `sdk_header:wingdi.h(CreateEllipticRgn)`.
using TFnNtGdiCreateEllipticRgn = HRGN(CBNT_NTAPI*)(std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2);
/// @brief Dynamically resolves `NtGdiCreateEllipticRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateEllipticRgn, NativeError> ResolveNtGdiCreateEllipticRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateEllipticRgn>(s_cache, ModuleNames::Win32u, "NtGdiCreateEllipticRgn");
}
[[nodiscard]] inline std::expected<HRGN, NativeError> InvokeNtGdiCreateEllipticRgn(std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2) noexcept
{
    const auto fn = ResolveNtGdiCreateEllipticRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x1, y1, x2, y2);
}

/// @brief Win32k/DXGK system call `NtGdiCreateHalftonePalette` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10DA, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `HPALETTE`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateHalftonePalette` (0x1EF280), ordinal 184, source `sdk_header:wingdi.h(CreateHalftonePalette)`.
using TFnNtGdiCreateHalftonePalette = HPALETTE(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiCreateHalftonePalette` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateHalftonePalette, NativeError> ResolveNtGdiCreateHalftonePalette() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateHalftonePalette>(s_cache, ModuleNames::Win32u, "NtGdiCreateHalftonePalette");
}
[[nodiscard]] inline std::expected<HPALETTE, NativeError> InvokeNtGdiCreateHalftonePalette(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiCreateHalftonePalette();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiCreateHatchBrushInternal` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11A7, `sa=0`).
/// @param hatch [in] Source type `ULONG_PTR`.
/// @param color [in] Source type `ULONG_PTR`.
/// @param value [in] Source type `LONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateHatchBrushInternal` (0x21A930), ordinal 185, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiCreateHatchBrushInternal = ULongPtr(CBNT_NTAPI*)(ULongPtr hatch, ULongPtr color, std::int32_t value);
/// @brief Dynamically resolves `NtGdiCreateHatchBrushInternal` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateHatchBrushInternal, NativeError> ResolveNtGdiCreateHatchBrushInternal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateHatchBrushInternal>(s_cache, ModuleNames::Win32u, "NtGdiCreateHatchBrushInternal");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreateHatchBrushInternal(ULongPtr hatch, ULongPtr color, std::int32_t value) noexcept
{
    const auto fn = ResolveNtGdiCreateHatchBrushInternal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hatch, color, value);
}

/// @brief Win32k/DXGK system call `NtGdiCreateMetafileDC` (manual-audited, Build 10.0.26340.10032 ref SSN 0x11A8, `sa=0`).
/// @param hdc [in,optional] Source type `HDC`.
/// @return `HDC`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateMetafileDC` (0x284030), ordinal 186, source `manual_kernel_audit`.
using TFnNtGdiCreateMetafileDC = HDC(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiCreateMetafileDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateMetafileDC, NativeError> ResolveNtGdiCreateMetafileDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateMetafileDC>(s_cache, ModuleNames::Win32u, "NtGdiCreateMetafileDC");
}
[[nodiscard]] inline std::expected<HDC, NativeError> InvokeNtGdiCreateMetafileDC(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiCreateMetafileDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiCreateOPMProtectedOutput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11A9, `sa=0`).
/// @param inputBuffer [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiCreateOPMProtectedOutput` (0x74380), ordinal 187, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiCreateOPMProtectedOutput = ULongPtr(CBNT_NTAPI*)(void* inputBuffer, void* outputPointer);
/// @brief Dynamically resolves `NtGdiCreateOPMProtectedOutput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateOPMProtectedOutput, NativeError> ResolveNtGdiCreateOPMProtectedOutput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateOPMProtectedOutput>(s_cache, ModuleNames::Win32u, "NtGdiCreateOPMProtectedOutput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreateOPMProtectedOutput(void* inputBuffer, void* outputPointer) noexcept
{
    const auto fn = ResolveNtGdiCreateOPMProtectedOutput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, outputPointer);
}

/// @brief Win32k/DXGK system call `NtGdiCreateOPMProtectedOutputs` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11AA, `sa=1`).
/// @param string1 [in] Source type `PCUNICODE_STRING`.
/// @param string1Length [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param resultLength [out] Source type `PULONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiCreateOPMProtectedOutputs` (0x74630), ordinal 188, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiCreateOPMProtectedOutputs = ULongPtr(CBNT_NTAPI*)(
    const UnicodeString* string1,
    ULongPtr string1Length,
    ULongPtr length,
    std::uint32_t* resultLength,
    void* outputBuffer);
/// @brief Dynamically resolves `NtGdiCreateOPMProtectedOutputs` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateOPMProtectedOutputs, NativeError> ResolveNtGdiCreateOPMProtectedOutputs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateOPMProtectedOutputs>(s_cache, ModuleNames::Win32u, "NtGdiCreateOPMProtectedOutputs");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreateOPMProtectedOutputs(
    const UnicodeString* string1,
    ULongPtr string1Length,
    ULongPtr length,
    std::uint32_t* resultLength,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiCreateOPMProtectedOutputs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string1Length, length, resultLength, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiCreatePaletteInternal` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x109E, `sa=0`).
/// @param plpal [in] Source type `PVOID`.
/// @param bufferSize [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreatePaletteInternal` (0x1E2BB0), ordinal 189, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiCreatePaletteInternal = ULongPtr(CBNT_NTAPI*)(void* plpal, std::uint32_t bufferSize);
/// @brief Dynamically resolves `NtGdiCreatePaletteInternal` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreatePaletteInternal, NativeError> ResolveNtGdiCreatePaletteInternal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreatePaletteInternal>(s_cache, ModuleNames::Win32u, "NtGdiCreatePaletteInternal");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreatePaletteInternal(void* plpal, std::uint32_t bufferSize) noexcept
{
    const auto fn = ResolveNtGdiCreatePaletteInternal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(plpal, bufferSize);
}

/// @brief Win32k/DXGK system call `NtGdiCreatePatternBrushInternal` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10A3, `sa=0`).
/// @param bitmapHandle [in] Source type `HBITMAP`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreatePatternBrushInternal` (0x1F2410), ordinal 190, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiCreatePatternBrushInternal = ULongPtr(CBNT_NTAPI*)(HBITMAP bitmapHandle, ULongPtr parameter, ULongPtr parameter2);
/// @brief Dynamically resolves `NtGdiCreatePatternBrushInternal` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreatePatternBrushInternal, NativeError> ResolveNtGdiCreatePatternBrushInternal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreatePatternBrushInternal>(s_cache, ModuleNames::Win32u, "NtGdiCreatePatternBrushInternal");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreatePatternBrushInternal(HBITMAP bitmapHandle, ULongPtr parameter, ULongPtr parameter2) noexcept
{
    const auto fn = ResolveNtGdiCreatePatternBrushInternal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitmapHandle, parameter, parameter2);
}

/// @brief Win32k/DXGK system call `NtGdiCreatePen` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1051, `sa=0`).
/// @param style [in] Source type `ULONG_PTR`.
/// @param width [in] Source type `ULONG_PTR`.
/// @param color [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreatePen` (0x19A9B0), ordinal 191, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiCreatePen = ULongPtr(CBNT_NTAPI*)(ULongPtr style, ULongPtr width, ULongPtr color, ULongPtr parameter);
/// @brief Dynamically resolves `NtGdiCreatePen` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreatePen, NativeError> ResolveNtGdiCreatePen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreatePen>(s_cache, ModuleNames::Win32u, "NtGdiCreatePen");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreatePen(ULongPtr style, ULongPtr width, ULongPtr color, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtGdiCreatePen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(style, width, color, parameter);
}

/// @brief Win32k/DXGK system call `NtGdiCreateRectRgn` (manual-audited, Build 10.0.26340.10032 ref SSN 0x107C, `sa=0`).
/// @param left [in] Source type `INT`.
/// @param top [in] Source type `INT`.
/// @param right [in] Source type `INT`.
/// @param bottom [in] Source type `INT`.
/// @return `HRGN`
/// @note Kernel stub: `win32kbase.sys!NtGdiCreateRectRgn` (0xF2D20), ordinal 192, source `manual_kernel_audit`.
using TFnNtGdiCreateRectRgn = HRGN(CBNT_NTAPI*)(
    std::int32_t left,
    std::int32_t top,
    std::int32_t right,
    std::int32_t bottom);
/// @brief Dynamically resolves `NtGdiCreateRectRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateRectRgn, NativeError> ResolveNtGdiCreateRectRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateRectRgn>(s_cache, ModuleNames::Win32u, "NtGdiCreateRectRgn");
}
[[nodiscard]] inline std::expected<HRGN, NativeError> InvokeNtGdiCreateRectRgn(
    std::int32_t left,
    std::int32_t top,
    std::int32_t right,
    std::int32_t bottom) noexcept
{
    const auto fn = ResolveNtGdiCreateRectRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(left, top, right, bottom);
}

/// @brief Win32k/DXGK system call `NtGdiCreateRoundRectRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11AB, `sa=2`).
/// @param x1 [in] Source type `int`.
/// @param y1 [in] Source type `int`.
/// @param x2 [in] Source type `int`.
/// @param y2 [in] Source type `int`.
/// @param w [in] Source type `int`.
/// @param h [in] Source type `int`.
/// @return `HRGN`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateRoundRectRgn` (0x1629C0), ordinal 193, source `sdk_header:wingdi.h(CreateRoundRectRgn)`.
using TFnNtGdiCreateRoundRectRgn = HRGN(CBNT_NTAPI*)(
    std::int32_t x1,
    std::int32_t y1,
    std::int32_t x2,
    std::int32_t y2,
    std::int32_t w,
    std::int32_t h);
/// @brief Dynamically resolves `NtGdiCreateRoundRectRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateRoundRectRgn, NativeError> ResolveNtGdiCreateRoundRectRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateRoundRectRgn>(s_cache, ModuleNames::Win32u, "NtGdiCreateRoundRectRgn");
}
[[nodiscard]] inline std::expected<HRGN, NativeError> InvokeNtGdiCreateRoundRectRgn(
    std::int32_t x1,
    std::int32_t y1,
    std::int32_t x2,
    std::int32_t y2,
    std::int32_t w,
    std::int32_t h) noexcept
{
    const auto fn = ResolveNtGdiCreateRoundRectRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x1, y1, x2, y2, w, h);
}

/// @brief Win32k/DXGK system call `NtGdiCreateServerMetaFile` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11AC, `sa=2`).
/// @param serverMetaFileContext [in] Source type `ULONG_PTR`.
/// @param optionValue [in] Source type `ULONG`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateServerMetaFile` (0x32E330), ordinal 194, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiCreateServerMetaFile = ULongPtr(CBNT_NTAPI*)(
    ULongPtr serverMetaFileContext,
    std::uint32_t optionValue,
    const void* inputBuffer,
    ULongPtr length,
    ULongPtr parameter,
    ULongPtr parameter2);
/// @brief Dynamically resolves `NtGdiCreateServerMetaFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateServerMetaFile, NativeError> ResolveNtGdiCreateServerMetaFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateServerMetaFile>(s_cache, ModuleNames::Win32u, "NtGdiCreateServerMetaFile");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreateServerMetaFile(
    ULongPtr serverMetaFileContext,
    std::uint32_t optionValue,
    const void* inputBuffer,
    ULongPtr length,
    ULongPtr parameter,
    ULongPtr parameter2) noexcept
{
    const auto fn = ResolveNtGdiCreateServerMetaFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverMetaFileContext, optionValue, inputBuffer, length, parameter, parameter2);
}

/// @brief Win32k/DXGK system call `NtGdiCreateSessionMappedDIBSection` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11AD, `sa=4`).
/// @param dcHandle [in] Source type `HDC`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param bits [in] Source type `PVOID`.
/// @param bitmapInfo [in,out] Source type `PVOID`.
/// @param usage [in] Source type `ULONG`.
/// @param usage2 [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @param pbmi [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateSessionMappedDIBSection` (0x44920), ordinal 195, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiCreateSessionMappedDIBSection = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    ULongPtr parameter,
    void* bits,
    void* bitmapInfo,
    std::uint32_t usage,
    std::uint32_t usage2,
    ULongPtr flags,
    const void* pbmi);
/// @brief Dynamically resolves `NtGdiCreateSessionMappedDIBSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateSessionMappedDIBSection, NativeError> ResolveNtGdiCreateSessionMappedDIBSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateSessionMappedDIBSection>(s_cache, ModuleNames::Win32u, "NtGdiCreateSessionMappedDIBSection");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiCreateSessionMappedDIBSection(
    HDC dcHandle,
    ULongPtr parameter,
    void* bits,
    void* bitmapInfo,
    std::uint32_t usage,
    std::uint32_t usage2,
    ULongPtr flags,
    const void* pbmi) noexcept
{
    const auto fn = ResolveNtGdiCreateSessionMappedDIBSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, parameter, bits, bitmapInfo, usage, usage2, flags, pbmi);
}

/// @brief Win32k/DXGK system call `NtGdiCreateSolidBrush` (manual-audited, Build 10.0.26340.10032 ref SSN 0x10AA, `sa=0`).
/// @param color [in] Source type `COLORREF`.
/// @param hbr [in,optional] Source type `HBRUSH`.
/// @return `HBRUSH`
/// @note Kernel stub: `win32kfull.sys!NtGdiCreateSolidBrush` (0x1EBBC0), ordinal 196, source `manual_kernel_audit`.
using TFnNtGdiCreateSolidBrush = HBRUSH(CBNT_NTAPI*)(std::uint32_t color, HBRUSH hbr);
/// @brief Dynamically resolves `NtGdiCreateSolidBrush` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiCreateSolidBrush, NativeError> ResolveNtGdiCreateSolidBrush() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiCreateSolidBrush>(s_cache, ModuleNames::Win32u, "NtGdiCreateSolidBrush");
}
[[nodiscard]] inline std::expected<HBRUSH, NativeError> InvokeNtGdiCreateSolidBrush(std::uint32_t color, HBRUSH hbr) noexcept
{
    const auto fn = ResolveNtGdiCreateSolidBrush();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(color, hbr);
}

/// @brief Win32k/DXGK system call `NtGdiDDCCIGetCapabilitiesString` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11AE, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @param optionValue2 [in] Source type `ULONG`.
/// @param enabled [in,optional] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDDCCIGetCapabilitiesString` (0x283A90), ordinal 197, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDDCCIGetCapabilitiesString = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t optionValue,
    std::uint32_t optionValue2,
    std::uint32_t enabled);
/// @brief Dynamically resolves `NtGdiDDCCIGetCapabilitiesString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDDCCIGetCapabilitiesString, NativeError> ResolveNtGdiDDCCIGetCapabilitiesString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDDCCIGetCapabilitiesString>(s_cache, ModuleNames::Win32u, "NtGdiDDCCIGetCapabilitiesString");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDDCCIGetCapabilitiesString(
    std::uint32_t optionValue,
    std::uint32_t optionValue2,
    std::uint32_t enabled) noexcept
{
    const auto fn = ResolveNtGdiDDCCIGetCapabilitiesString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue, optionValue2, enabled);
}

/// @brief Win32k/DXGK system call `NtGdiDDCCIGetCapabilitiesStringLength` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11AF, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDDCCIGetCapabilitiesStringLength` (0x27C090), ordinal 198, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDDCCIGetCapabilitiesStringLength = ULongPtr(CBNT_NTAPI*)(std::uint32_t optionValue, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiDDCCIGetCapabilitiesStringLength` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDDCCIGetCapabilitiesStringLength, NativeError> ResolveNtGdiDDCCIGetCapabilitiesStringLength() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDDCCIGetCapabilitiesStringLength>(s_cache, ModuleNames::Win32u, "NtGdiDDCCIGetCapabilitiesStringLength");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDDCCIGetCapabilitiesStringLength(std::uint32_t optionValue, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiDDCCIGetCapabilitiesStringLength();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiDDCCIGetTimingReport` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11B0, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDDCCIGetTimingReport` (0x27C510), ordinal 199, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDDCCIGetTimingReport = ULongPtr(CBNT_NTAPI*)(std::uint32_t optionValue, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiDDCCIGetTimingReport` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDDCCIGetTimingReport, NativeError> ResolveNtGdiDDCCIGetTimingReport() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDDCCIGetTimingReport>(s_cache, ModuleNames::Win32u, "NtGdiDDCCIGetTimingReport");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDDCCIGetTimingReport(std::uint32_t optionValue, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiDDCCIGetTimingReport();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiDDCCIGetVCPFeature` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11B1, `sa=1`).
/// @param optionValue [in] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @param outputBuffer2 [out] Source type `PVOID`.
/// @param outputBuffer3 [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDDCCIGetVCPFeature` (0x1FAE90), ordinal 200, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDDCCIGetVCPFeature = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t optionValue,
    std::uint32_t value,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3);
/// @brief Dynamically resolves `NtGdiDDCCIGetVCPFeature` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDDCCIGetVCPFeature, NativeError> ResolveNtGdiDDCCIGetVCPFeature() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDDCCIGetVCPFeature>(s_cache, ModuleNames::Win32u, "NtGdiDDCCIGetVCPFeature");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDDCCIGetVCPFeature(
    std::uint32_t optionValue,
    std::uint32_t value,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3) noexcept
{
    const auto fn = ResolveNtGdiDDCCIGetVCPFeature();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue, value, outputBuffer, outputBuffer2, outputBuffer3);
}

/// @brief Win32k/DXGK system call `NtGdiDDCCISaveCurrentSettings` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11B2, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDDCCISaveCurrentSettings` (0x341E70), ordinal 201, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDDCCISaveCurrentSettings = ULongPtr(CBNT_NTAPI*)(std::uint32_t optionValue);
/// @brief Dynamically resolves `NtGdiDDCCISaveCurrentSettings` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDDCCISaveCurrentSettings, NativeError> ResolveNtGdiDDCCISaveCurrentSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDDCCISaveCurrentSettings>(s_cache, ModuleNames::Win32u, "NtGdiDDCCISaveCurrentSettings");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDDCCISaveCurrentSettings(std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveNtGdiDDCCISaveCurrentSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue);
}

/// @brief Win32k/DXGK system call `NtGdiDDCCISetVCPFeature` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11B3, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDDCCISetVCPFeature` (0x341EB0), ordinal 202, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDDCCISetVCPFeature = ULongPtr(CBNT_NTAPI*)(std::uint32_t optionValue, std::uint32_t value, std::uint32_t flags);
/// @brief Dynamically resolves `NtGdiDDCCISetVCPFeature` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDDCCISetVCPFeature, NativeError> ResolveNtGdiDDCCISetVCPFeature() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDDCCISetVCPFeature>(s_cache, ModuleNames::Win32u, "NtGdiDDCCISetVCPFeature");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDDCCISetVCPFeature(std::uint32_t optionValue, std::uint32_t value, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtGdiDDCCISetVCPFeature();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue, value, flags);
}

/// @brief Win32k/DXGK system call `NtGdiDdCreateFullscreenSprite` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11B4, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param value [in] Source type `ULONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param dcHandle2 [out] Source type `PHDC`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDdCreateFullscreenSprite` (0x344FD0), ordinal 203, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDdCreateFullscreenSprite = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, std::uint32_t value, void* outputBuffer, HDC* dcHandle2);
/// @brief Dynamically resolves `NtGdiDdCreateFullscreenSprite` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdCreateFullscreenSprite, NativeError> ResolveNtGdiDdCreateFullscreenSprite() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdCreateFullscreenSprite>(s_cache, ModuleNames::Win32u, "NtGdiDdCreateFullscreenSprite");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDdCreateFullscreenSprite(HDC dcHandle, std::uint32_t value, void* outputBuffer, HDC* dcHandle2) noexcept
{
    const auto fn = ResolveNtGdiDdCreateFullscreenSprite();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, value, outputBuffer, dcHandle2);
}

/// @brief Win32k/DXGK system call `NtGdiDdDestroyFullscreenSprite` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1274, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDdDestroyFullscreenSprite` (0x345240), ordinal 395, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDdDestroyFullscreenSprite = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiDdDestroyFullscreenSprite` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDestroyFullscreenSprite, NativeError> ResolveNtGdiDdDestroyFullscreenSprite() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDestroyFullscreenSprite>(s_cache, ModuleNames::Win32u, "NtGdiDdDestroyFullscreenSprite");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDdDestroyFullscreenSprite(HDC dcHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiDdDestroyFullscreenSprite();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiDdNotifyFullscreenSpriteUpdate` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1275, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDdNotifyFullscreenSpriteUpdate` (0x3452A0), ordinal 396, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDdNotifyFullscreenSpriteUpdate = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiDdNotifyFullscreenSpriteUpdate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdNotifyFullscreenSpriteUpdate, NativeError> ResolveNtGdiDdNotifyFullscreenSpriteUpdate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdNotifyFullscreenSpriteUpdate>(s_cache, ModuleNames::Win32u, "NtGdiDdNotifyFullscreenSpriteUpdate");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDdNotifyFullscreenSpriteUpdate(HDC dcHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiDdNotifyFullscreenSpriteUpdate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiDdQueryVisRgnUniqueness` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1276, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDdQueryVisRgnUniqueness` (0x3452F0), ordinal 397, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDdQueryVisRgnUniqueness = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGdiDdQueryVisRgnUniqueness` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdQueryVisRgnUniqueness, NativeError> ResolveNtGdiDdQueryVisRgnUniqueness() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdQueryVisRgnUniqueness>(s_cache, ModuleNames::Win32u, "NtGdiDdQueryVisRgnUniqueness");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDdQueryVisRgnUniqueness() noexcept
{
    const auto fn = ResolveNtGdiDdQueryVisRgnUniqueness();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtGdiDeleteClientObj` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x107F, `sa=0`).
/// @param hmf [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDeleteClientObj` (0x208500), ordinal 398, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDeleteClientObj = ULongPtr(CBNT_NTAPI*)(NtHandle hmf);
/// @brief Dynamically resolves `NtGdiDeleteClientObj` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDeleteClientObj, NativeError> ResolveNtGdiDeleteClientObj() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDeleteClientObj>(s_cache, ModuleNames::Win32u, "NtGdiDeleteClientObj");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDeleteClientObj(NtHandle hmf) noexcept
{
    const auto fn = ResolveNtGdiDeleteClientObj();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hmf);
}

/// @brief Win32k/DXGK system call `NtGdiDeleteColorSpace` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1108, `sa=0`).
/// @param hcs [in] Source type `HCOLORSPACE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiDeleteColorSpace` (0x284050), ordinal 399, source `sdk_header:wingdi.h(DeleteColorSpace)`.
using TFnNtGdiDeleteColorSpace = WinBool(CBNT_NTAPI*)(HCOLORSPACE hcs);
/// @brief Dynamically resolves `NtGdiDeleteColorSpace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDeleteColorSpace, NativeError> ResolveNtGdiDeleteColorSpace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDeleteColorSpace>(s_cache, ModuleNames::Win32u, "NtGdiDeleteColorSpace");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiDeleteColorSpace(HCOLORSPACE hcs) noexcept
{
    const auto fn = ResolveNtGdiDeleteColorSpace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hcs);
}

/// @brief Win32k/DXGK system call `NtGdiDeleteColorTransform` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1277, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDeleteColorTransform` (0x35F3A0), ordinal 400, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDeleteColorTransform = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiDeleteColorTransform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDeleteColorTransform, NativeError> ResolveNtGdiDeleteColorTransform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDeleteColorTransform>(s_cache, ModuleNames::Win32u, "NtGdiDeleteColorTransform");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDeleteColorTransform(HDC dcHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiDeleteColorTransform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiDeleteObjectApp` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1020, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtGdiDeleteObjectApp` (0x52850), ordinal 401, source `manual_kernel_audit`.
using TFnNtGdiDeleteObjectApp = WinBool(CBNT_NTAPI*)(NtHandle objectHandle);
/// @brief Dynamically resolves `NtGdiDeleteObjectApp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDeleteObjectApp, NativeError> ResolveNtGdiDeleteObjectApp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDeleteObjectApp>(s_cache, ModuleNames::Win32u, "NtGdiDeleteObjectApp");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiDeleteObjectApp(NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtGdiDeleteObjectApp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}

/// @brief Win32k/DXGK system call `NtGdiDescribePixelFormat` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1278, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param pixelFormat [in] Source type `int`.
/// @param bytes [in] Source type `UINT`.
/// @param ppfd [in] Source type `LPPIXELFORMATDESCRIPTOR`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiDescribePixelFormat` (0x357740), ordinal 402, source `sdk_header:wingdi.h(DescribePixelFormat)`.
using TFnNtGdiDescribePixelFormat = std::int32_t(CBNT_NTAPI*)(HDC hdc, std::int32_t pixelFormat, std::uint32_t bytes, void* ppfd);
/// @brief Dynamically resolves `NtGdiDescribePixelFormat` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDescribePixelFormat, NativeError> ResolveNtGdiDescribePixelFormat() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDescribePixelFormat>(s_cache, ModuleNames::Win32u, "NtGdiDescribePixelFormat");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiDescribePixelFormat(HDC hdc, std::int32_t pixelFormat, std::uint32_t bytes, void* ppfd) noexcept
{
    const auto fn = ResolveNtGdiDescribePixelFormat();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, pixelFormat, bytes, ppfd);
}

/// @brief Win32k/DXGK system call `NtGdiDestroyOPMProtectedOutput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1279, `sa=0`).
/// @param opmProtectedOutput [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiDestroyOPMProtectedOutput` (0x77190), ordinal 403, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiDestroyOPMProtectedOutput = ULongPtr(CBNT_NTAPI*)(void* opmProtectedOutput);
/// @brief Dynamically resolves `NtGdiDestroyOPMProtectedOutput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDestroyOPMProtectedOutput, NativeError> ResolveNtGdiDestroyOPMProtectedOutput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDestroyOPMProtectedOutput>(s_cache, ModuleNames::Win32u, "NtGdiDestroyOPMProtectedOutput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDestroyOPMProtectedOutput(void* opmProtectedOutput) noexcept
{
    const auto fn = ResolveNtGdiDestroyOPMProtectedOutput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(opmProtectedOutput);
}

/// @brief Win32k/DXGK system call `NtGdiDestroyPhysicalMonitor` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x127A, `sa=0`).
/// @param monitor [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDestroyPhysicalMonitor` (0x341F60), ordinal 404, source `sdk_header:wingdi.h(DestroyPhysicalMonitor)`.
using TFnNtGdiDestroyPhysicalMonitor = ULongPtr(CBNT_NTAPI*)(NtHandle monitor);
/// @brief Dynamically resolves `NtGdiDestroyPhysicalMonitor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDestroyPhysicalMonitor, NativeError> ResolveNtGdiDestroyPhysicalMonitor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDestroyPhysicalMonitor>(s_cache, ModuleNames::Win32u, "NtGdiDestroyPhysicalMonitor");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDestroyPhysicalMonitor(NtHandle monitor) noexcept
{
    const auto fn = ResolveNtGdiDestroyPhysicalMonitor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(monitor);
}

/// @brief Win32k/DXGK system call `NtGdiDisableUMPDSandboxing` (manual-audited, Build 10.0.26340.10032 ref SSN 0x127B, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiDisableUMPDSandboxing` (0x2466E0), ordinal 405, source `manual_kernel_audit`.
using TFnNtGdiDisableUMPDSandboxing = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGdiDisableUMPDSandboxing` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDisableUMPDSandboxing, NativeError> ResolveNtGdiDisableUMPDSandboxing() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDisableUMPDSandboxing>(s_cache, ModuleNames::Win32u, "NtGdiDisableUMPDSandboxing");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiDisableUMPDSandboxing() noexcept
{
    const auto fn = ResolveNtGdiDisableUMPDSandboxing();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtGdiDoBanding` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x127C, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param value [in] Source type `LONG`.
/// @param point [in,out] Source type `POINTL*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDoBanding` (0x1325A0), ordinal 406, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDoBanding = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, std::int32_t value, POINT* point, void* outputPointer);
/// @brief Dynamically resolves `NtGdiDoBanding` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDoBanding, NativeError> ResolveNtGdiDoBanding() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDoBanding>(s_cache, ModuleNames::Win32u, "NtGdiDoBanding");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDoBanding(HDC dcHandle, std::int32_t value, POINT* point, void* outputPointer) noexcept
{
    const auto fn = ResolveNtGdiDoBanding();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, value, point, outputPointer);
}

/// @brief Win32k/DXGK system call `NtGdiDoPalette` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1042, `sa=2`).
/// @param hpal [in] Source type `HPALETTE`.
/// @param start [in] Source type `USHORT`.
/// @param entries [in] Source type `USHORT`.
/// @param palEntries [in,out,optional] Source type `PVOID`.
/// @param func [in] Source type `ULONG`.
/// @param inbound [in] Source type `BOOL`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiDoPalette` (0x1BA270), ordinal 407, source `manual_kernel_audit`.
using TFnNtGdiDoPalette = std::uint32_t(CBNT_NTAPI*)(
    HPALETTE hpal,
    std::uint16_t start,
    std::uint16_t entries,
    void* palEntries,
    std::uint32_t func,
    WinBool inbound);
/// @brief Dynamically resolves `NtGdiDoPalette` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDoPalette, NativeError> ResolveNtGdiDoPalette() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDoPalette>(s_cache, ModuleNames::Win32u, "NtGdiDoPalette");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiDoPalette(
    HPALETTE hpal,
    std::uint16_t start,
    std::uint16_t entries,
    void* palEntries,
    std::uint32_t func,
    WinBool inbound) noexcept
{
    const auto fn = ResolveNtGdiDoPalette();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hpal, start, entries, palEntries, func, inbound);
}

/// @brief Win32k/DXGK system call `NtGdiDrawEscape` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x127D, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param escape [in] Source type `int`.
/// @param in [in] Source type `int`.
/// @param inValue [in,optional] Source type `LPCSTR`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiDrawEscape` (0x357850), ordinal 408, source `sdk_header:wingdi.h(DrawEscape)`.
using TFnNtGdiDrawEscape = std::int32_t(CBNT_NTAPI*)(HDC hdc, std::int32_t escape, std::int32_t in, const char* inValue);
/// @brief Dynamically resolves `NtGdiDrawEscape` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDrawEscape, NativeError> ResolveNtGdiDrawEscape() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDrawEscape>(s_cache, ModuleNames::Win32u, "NtGdiDrawEscape");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiDrawEscape(HDC hdc, std::int32_t escape, std::int32_t in, const char* inValue) noexcept
{
    const auto fn = ResolveNtGdiDrawEscape();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, escape, in, inValue);
}

/// @brief Win32k/DXGK system call `NtGdiDrawStream` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x105C, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param length [in] Source type `SIZE_T`.
/// @param source [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDrawStream` (0x149C00), ordinal 409, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDrawStream = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, SizeT length, const void* source);
/// @brief Dynamically resolves `NtGdiDrawStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDrawStream, NativeError> ResolveNtGdiDrawStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDrawStream>(s_cache, ModuleNames::Win32u, "NtGdiDrawStream");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDrawStream(HDC dcHandle, SizeT length, const void* source) noexcept
{
    const auto fn = ResolveNtGdiDrawStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, length, source);
}

/// @brief Win32k/DXGK system call `NtGdiDwmCreatedBitmapRemotingOutput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x127E, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiDwmCreatedBitmapRemotingOutput` (0x357920), ordinal 410, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiDwmCreatedBitmapRemotingOutput = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGdiDwmCreatedBitmapRemotingOutput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDwmCreatedBitmapRemotingOutput, NativeError> ResolveNtGdiDwmCreatedBitmapRemotingOutput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDwmCreatedBitmapRemotingOutput>(s_cache, ModuleNames::Win32u, "NtGdiDwmCreatedBitmapRemotingOutput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiDwmCreatedBitmapRemotingOutput() noexcept
{
    const auto fn = ResolveNtGdiDwmCreatedBitmapRemotingOutput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtGdiEllipse` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x127F, `sa=1`).
/// @param hdc [in] Source type `HDC`.
/// @param left [in] Source type `int`.
/// @param top [in] Source type `int`.
/// @param right [in] Source type `int`.
/// @param bottom [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiEllipse` (0x163810), ordinal 411, source `sdk_header:wingdi.h(Ellipse)`.
using TFnNtGdiEllipse = WinBool(CBNT_NTAPI*)(
    HDC hdc,
    std::int32_t left,
    std::int32_t top,
    std::int32_t right,
    std::int32_t bottom);
/// @brief Dynamically resolves `NtGdiEllipse` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEllipse, NativeError> ResolveNtGdiEllipse() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEllipse>(s_cache, ModuleNames::Win32u, "NtGdiEllipse");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiEllipse(
    HDC hdc,
    std::int32_t left,
    std::int32_t top,
    std::int32_t right,
    std::int32_t bottom) noexcept
{
    const auto fn = ResolveNtGdiEllipse();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, left, top, right, bottom);
}

/// @brief Win32k/DXGK system call `NtGdiEnableEudc` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1280, `sa=0`).
/// @param eudcEnabled [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEnableEudc` (0x32AB00), ordinal 412, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiEnableEudc = ULongPtr(CBNT_NTAPI*)(ULongPtr eudcEnabled);
/// @brief Dynamically resolves `NtGdiEnableEudc` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEnableEudc, NativeError> ResolveNtGdiEnableEudc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEnableEudc>(s_cache, ModuleNames::Win32u, "NtGdiEnableEudc");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEnableEudc(ULongPtr eudcEnabled) noexcept
{
    const auto fn = ResolveNtGdiEnableEudc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eudcEnabled);
}

/// @brief Win32k/DXGK system call `NtGdiEndDoc` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1281, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiEndDoc` (0x3477F0), ordinal 413, source `sdk_header:wingdi.h(EndDoc)`.
using TFnNtGdiEndDoc = std::int32_t(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiEndDoc` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEndDoc, NativeError> ResolveNtGdiEndDoc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEndDoc>(s_cache, ModuleNames::Win32u, "NtGdiEndDoc");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiEndDoc(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiEndDoc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiEndGdiRendering` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1282, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param optionValue2 [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEndGdiRendering` (0xC6BE0), ordinal 414, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiEndGdiRendering = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t optionValue,
    ULongPtr parameter,
    void* outputPointer,
    std::uint32_t optionValue2);
/// @brief Dynamically resolves `NtGdiEndGdiRendering` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEndGdiRendering, NativeError> ResolveNtGdiEndGdiRendering() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEndGdiRendering>(s_cache, ModuleNames::Win32u, "NtGdiEndGdiRendering");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEndGdiRendering(
    std::uint32_t optionValue,
    ULongPtr parameter,
    void* outputPointer,
    std::uint32_t optionValue2) noexcept
{
    const auto fn = ResolveNtGdiEndGdiRendering();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue, parameter, outputPointer, optionValue2);
}

/// @brief Win32k/DXGK system call `NtGdiEndPage` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1283, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiEndPage` (0x347850), ordinal 415, source `sdk_header:wingdi.h(EndPage)`.
using TFnNtGdiEndPage = std::int32_t(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiEndPage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEndPage, NativeError> ResolveNtGdiEndPage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEndPage>(s_cache, ModuleNames::Win32u, "NtGdiEndPage");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiEndPage(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiEndPage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiEndPath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10F6, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiEndPath` (0x1BDE40), ordinal 416, source `sdk_header:wingdi.h(EndPath)`.
using TFnNtGdiEndPath = WinBool(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiEndPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEndPath, NativeError> ResolveNtGdiEndPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEndPath>(s_cache, ModuleNames::Win32u, "NtGdiEndPath");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiEndPath(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiEndPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiEngAlphaBlend` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1284, `sa=3`).
/// @param psoDest [in] Source type `SURFOBJ*`.
/// @param psoSrc [in] Source type `SURFOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param pxlo [in] Source type `XLATEOBJ*`.
/// @param prclDest [in] Source type `RECTL*`.
/// @param prclSrc [in] Source type `RECTL*`.
/// @param blendObj [in] Source type `BLENDOBJ*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngAlphaBlend` (0x35A810), ordinal 417, source `sdk_header:wingdi.h(EngAlphaBlend)`.
using TFnNtGdiEngAlphaBlend = ULongPtr(CBNT_NTAPI*)(
    void* psoDest,
    void* psoSrc,
    void* pco,
    void* pxlo,
    RECT* prclDest,
    RECT* prclSrc,
    void* blendObj);
/// @brief Dynamically resolves `NtGdiEngAlphaBlend` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngAlphaBlend, NativeError> ResolveNtGdiEngAlphaBlend() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngAlphaBlend>(s_cache, ModuleNames::Win32u, "NtGdiEngAlphaBlend");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngAlphaBlend(
    void* psoDest,
    void* psoSrc,
    void* pco,
    void* pxlo,
    RECT* prclDest,
    RECT* prclSrc,
    void* blendObj) noexcept
{
    const auto fn = ResolveNtGdiEngAlphaBlend();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psoDest, psoSrc, pco, pxlo, prclDest, prclSrc, blendObj);
}

/// @brief Win32k/DXGK system call `NtGdiEngAssociateSurface` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1285, `sa=0`).
/// @param hsurf [in] Source type `HSURF`.
/// @param hdev [in] Source type `HDEV`.
/// @param hooks [in] Source type `FLONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngAssociateSurface` (0x223D90), ordinal 418, source `sdk_header:wingdi.h(EngAssociateSurface)`.
using TFnNtGdiEngAssociateSurface = ULongPtr(CBNT_NTAPI*)(NtHandle hsurf, NtHandle hdev, std::uint32_t hooks);
/// @brief Dynamically resolves `NtGdiEngAssociateSurface` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngAssociateSurface, NativeError> ResolveNtGdiEngAssociateSurface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngAssociateSurface>(s_cache, ModuleNames::Win32u, "NtGdiEngAssociateSurface");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngAssociateSurface(NtHandle hsurf, NtHandle hdev, std::uint32_t hooks) noexcept
{
    const auto fn = ResolveNtGdiEngAssociateSurface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hsurf, hdev, hooks);
}

/// @brief Win32k/DXGK system call `NtGdiEngBitBlt` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1286, `sa=7`).
/// @param psoTrg [in] Source type `SURFOBJ*`.
/// @param psoSrc [in] Source type `SURFOBJ*`.
/// @param psoMask [in] Source type `SURFOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param pxlo [in] Source type `XLATEOBJ*`.
/// @param prclTrg [out] Source type `RECTL*`.
/// @param pptlSrc [in] Source type `POINTL*`.
/// @param pptlMask [in] Source type `POINTL*`.
/// @param pbo [in] Source type `BRUSHOBJ*`.
/// @param pptlBrush [in] Source type `POINTL*`.
/// @param rop4 [in] Source type `ROP4`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngBitBlt` (0x269DE0), ordinal 419, source `sdk_header:wingdi.h(EngBitBlt)`.
using TFnNtGdiEngBitBlt = ULongPtr(CBNT_NTAPI*)(
    void* psoTrg,
    void* psoSrc,
    void* psoMask,
    void* pco,
    void* pxlo,
    RECT* prclTrg,
    POINT* pptlSrc,
    POINT* pptlMask,
    void* pbo,
    POINT* pptlBrush,
    std::uint32_t rop4);
/// @brief Dynamically resolves `NtGdiEngBitBlt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngBitBlt, NativeError> ResolveNtGdiEngBitBlt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngBitBlt>(s_cache, ModuleNames::Win32u, "NtGdiEngBitBlt");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngBitBlt(
    void* psoTrg,
    void* psoSrc,
    void* psoMask,
    void* pco,
    void* pxlo,
    RECT* prclTrg,
    POINT* pptlSrc,
    POINT* pptlMask,
    void* pbo,
    POINT* pptlBrush,
    std::uint32_t rop4) noexcept
{
    const auto fn = ResolveNtGdiEngBitBlt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psoTrg, psoSrc, psoMask, pco, pxlo, prclTrg, pptlSrc, pptlMask, pbo, pptlBrush, rop4);
}

/// @brief Win32k/DXGK system call `NtGdiEngCheckAbort` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1287, `sa=0`).
/// @param pso [in] Source type `SURFOBJ*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngCheckAbort` (0x148420), ordinal 420, source `sdk_header:wingdi.h(EngCheckAbort)`.
using TFnNtGdiEngCheckAbort = ULongPtr(CBNT_NTAPI*)(void* pso);
/// @brief Dynamically resolves `NtGdiEngCheckAbort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngCheckAbort, NativeError> ResolveNtGdiEngCheckAbort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngCheckAbort>(s_cache, ModuleNames::Win32u, "NtGdiEngCheckAbort");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngCheckAbort(void* pso) noexcept
{
    const auto fn = ResolveNtGdiEngCheckAbort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pso);
}

/// @brief Win32k/DXGK system call `NtGdiEngComputeGlyphSet` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1288, `sa=0`).
/// @param codePage [in] Source type `INT`.
/// @param firstChar [in] Source type `INT`.
/// @param chars [in] Source type `INT`.
/// @return `void*`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngComputeGlyphSet` (0x198520), ordinal 421, source `sdk_header:wingdi.h(EngComputeGlyphSet)`.
using TFnNtGdiEngComputeGlyphSet = void*(CBNT_NTAPI*)(std::int32_t codePage, std::int32_t firstChar, std::int32_t chars);
/// @brief Dynamically resolves `NtGdiEngComputeGlyphSet` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngComputeGlyphSet, NativeError> ResolveNtGdiEngComputeGlyphSet() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngComputeGlyphSet>(s_cache, ModuleNames::Win32u, "NtGdiEngComputeGlyphSet");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeNtGdiEngComputeGlyphSet(std::int32_t codePage, std::int32_t firstChar, std::int32_t chars) noexcept
{
    const auto fn = ResolveNtGdiEngComputeGlyphSet();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(codePage, firstChar, chars);
}

/// @brief Win32k/DXGK system call `NtGdiEngCopyBits` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1289, `sa=2`).
/// @param psoDest [in] Source type `SURFOBJ*`.
/// @param psoSrc [in] Source type `SURFOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param pxlo [in] Source type `XLATEOBJ*`.
/// @param prclDest [in] Source type `RECTL*`.
/// @param pptlSrc [in] Source type `POINTL*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngCopyBits` (0x35AAF0), ordinal 422, source `sdk_header:wingdi.h(EngCopyBits)`.
using TFnNtGdiEngCopyBits = ULongPtr(CBNT_NTAPI*)(
    void* psoDest,
    void* psoSrc,
    void* pco,
    void* pxlo,
    RECT* prclDest,
    POINT* pptlSrc);
/// @brief Dynamically resolves `NtGdiEngCopyBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngCopyBits, NativeError> ResolveNtGdiEngCopyBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngCopyBits>(s_cache, ModuleNames::Win32u, "NtGdiEngCopyBits");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngCopyBits(
    void* psoDest,
    void* psoSrc,
    void* pco,
    void* pxlo,
    RECT* prclDest,
    POINT* pptlSrc) noexcept
{
    const auto fn = ResolveNtGdiEngCopyBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psoDest, psoSrc, pco, pxlo, prclDest, pptlSrc);
}

/// @brief Win32k/DXGK system call `NtGdiEngCreateBitmap` (manual-audited, Build 10.0.26340.10032 ref SSN 0x128A, `sa=2`).
/// @param sizl [in] Source type `SIZE`.
/// @param widthBytes [in] Source type `LONG`.
/// @param format [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @param bits [in,optional] Source type `PVOID`.
/// @return `HBITMAP`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngCreateBitmap` (0x35ADA0), ordinal 423, source `manual_kernel_audit`.
using TFnNtGdiEngCreateBitmap = HBITMAP(CBNT_NTAPI*)(
    SIZE sizl,
    std::int32_t widthBytes,
    std::uint32_t format,
    std::uint32_t flags,
    void* bits);
/// @brief Dynamically resolves `NtGdiEngCreateBitmap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngCreateBitmap, NativeError> ResolveNtGdiEngCreateBitmap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngCreateBitmap>(s_cache, ModuleNames::Win32u, "NtGdiEngCreateBitmap");
}
[[nodiscard]] inline std::expected<HBITMAP, NativeError> InvokeNtGdiEngCreateBitmap(
    SIZE sizl,
    std::int32_t widthBytes,
    std::uint32_t format,
    std::uint32_t flags,
    void* bits) noexcept
{
    const auto fn = ResolveNtGdiEngCreateBitmap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sizl, widthBytes, format, flags, bits);
}

/// @brief Win32k/DXGK system call `NtGdiEngCreateClip` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x128B, `sa=0`).
/// @return `void*`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngCreateClip` (0x223BE0), ordinal 424, source `sdk_header:wingdi.h(EngCreateClip)`.
using TFnNtGdiEngCreateClip = void*(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGdiEngCreateClip` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngCreateClip, NativeError> ResolveNtGdiEngCreateClip() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngCreateClip>(s_cache, ModuleNames::Win32u, "NtGdiEngCreateClip");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeNtGdiEngCreateClip() noexcept
{
    const auto fn = ResolveNtGdiEngCreateClip();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtGdiEngCreateDeviceBitmap` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x128C, `sa=0`).
/// @param dhsurf [in] Source type `DHSURF`.
/// @param sizl [in] Source type `SIZEL`.
/// @param formatCompat [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngCreateDeviceBitmap` (0x35AFF0), ordinal 425, source `sdk_header:wingdi.h(EngCreateDeviceBitmap)`.
using TFnNtGdiEngCreateDeviceBitmap = ULongPtr(CBNT_NTAPI*)(ULongPtr dhsurf, SIZE sizl, std::uint32_t formatCompat);
/// @brief Dynamically resolves `NtGdiEngCreateDeviceBitmap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngCreateDeviceBitmap, NativeError> ResolveNtGdiEngCreateDeviceBitmap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngCreateDeviceBitmap>(s_cache, ModuleNames::Win32u, "NtGdiEngCreateDeviceBitmap");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngCreateDeviceBitmap(ULongPtr dhsurf, SIZE sizl, std::uint32_t formatCompat) noexcept
{
    const auto fn = ResolveNtGdiEngCreateDeviceBitmap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dhsurf, sizl, formatCompat);
}

/// @brief Win32k/DXGK system call `NtGdiEngCreateDeviceSurface` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x128D, `sa=0`).
/// @param dhsurf [in] Source type `DHSURF`.
/// @param sizl [in] Source type `SIZEL`.
/// @param formatCompat [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngCreateDeviceSurface` (0x35B090), ordinal 426, source `sdk_header:wingdi.h(EngCreateDeviceSurface)`.
using TFnNtGdiEngCreateDeviceSurface = ULongPtr(CBNT_NTAPI*)(ULongPtr dhsurf, SIZE sizl, std::uint32_t formatCompat);
/// @brief Dynamically resolves `NtGdiEngCreateDeviceSurface` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngCreateDeviceSurface, NativeError> ResolveNtGdiEngCreateDeviceSurface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngCreateDeviceSurface>(s_cache, ModuleNames::Win32u, "NtGdiEngCreateDeviceSurface");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngCreateDeviceSurface(ULongPtr dhsurf, SIZE sizl, std::uint32_t formatCompat) noexcept
{
    const auto fn = ResolveNtGdiEngCreateDeviceSurface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dhsurf, sizl, formatCompat);
}

/// @brief Win32k/DXGK system call `NtGdiEngCreatePalette` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x128E, `sa=2`).
/// @param mode [in] Source type `ULONG`.
/// @param colors [in] Source type `ULONG`.
/// @param colors2 [in] Source type `ULONG*`.
/// @param red [in] Source type `FLONG`.
/// @param green [in] Source type `FLONG`.
/// @param blue [in] Source type `FLONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngCreatePalette` (0x35B130), ordinal 427, source `sdk_header:wingdi.h(EngCreatePalette)`.
using TFnNtGdiEngCreatePalette = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t mode,
    std::uint32_t colors,
    std::uint32_t* colors2,
    std::uint32_t red,
    std::uint32_t green,
    std::uint32_t blue);
/// @brief Dynamically resolves `NtGdiEngCreatePalette` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngCreatePalette, NativeError> ResolveNtGdiEngCreatePalette() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngCreatePalette>(s_cache, ModuleNames::Win32u, "NtGdiEngCreatePalette");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngCreatePalette(
    std::uint32_t mode,
    std::uint32_t colors,
    std::uint32_t* colors2,
    std::uint32_t red,
    std::uint32_t green,
    std::uint32_t blue) noexcept
{
    const auto fn = ResolveNtGdiEngCreatePalette();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mode, colors, colors2, red, green, blue);
}

/// @brief Win32k/DXGK system call `NtGdiEngDeleteClip` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x128F, `sa=0`).
/// @param pco [in] Source type `CLIPOBJ*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngDeleteClip` (0x232340), ordinal 428, source `sdk_header:wingdi.h(EngDeleteClip)`.
using TFnNtGdiEngDeleteClip = ULongPtr(CBNT_NTAPI*)(void* pco);
/// @brief Dynamically resolves `NtGdiEngDeleteClip` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngDeleteClip, NativeError> ResolveNtGdiEngDeleteClip() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngDeleteClip>(s_cache, ModuleNames::Win32u, "NtGdiEngDeleteClip");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngDeleteClip(void* pco) noexcept
{
    const auto fn = ResolveNtGdiEngDeleteClip();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pco);
}

/// @brief Win32k/DXGK system call `NtGdiEngDeletePalette` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1290, `sa=0`).
/// @param hpal [in] Source type `HPALETTE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngDeletePalette` (0x35B290), ordinal 429, source `sdk_header:wingdi.h(EngDeletePalette)`.
using TFnNtGdiEngDeletePalette = ULongPtr(CBNT_NTAPI*)(HPALETTE hpal);
/// @brief Dynamically resolves `NtGdiEngDeletePalette` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngDeletePalette, NativeError> ResolveNtGdiEngDeletePalette() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngDeletePalette>(s_cache, ModuleNames::Win32u, "NtGdiEngDeletePalette");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngDeletePalette(HPALETTE hpal) noexcept
{
    const auto fn = ResolveNtGdiEngDeletePalette();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hpal);
}

/// @brief Win32k/DXGK system call `NtGdiEngDeletePath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1291, `sa=0`).
/// @param ppo [in] Source type `PATHOBJ*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngDeletePath` (0x69C60), ordinal 430, source `sdk_header:wingdi.h(EngDeletePath)`.
using TFnNtGdiEngDeletePath = ULongPtr(CBNT_NTAPI*)(void* ppo);
/// @brief Dynamically resolves `NtGdiEngDeletePath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngDeletePath, NativeError> ResolveNtGdiEngDeletePath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngDeletePath>(s_cache, ModuleNames::Win32u, "NtGdiEngDeletePath");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngDeletePath(void* ppo) noexcept
{
    const auto fn = ResolveNtGdiEngDeletePath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppo);
}

/// @brief Win32k/DXGK system call `NtGdiEngDeleteSurface` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1292, `sa=0`).
/// @param hsurf [in] Source type `HSURF`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngDeleteSurface` (0x35B320), ordinal 431, source `sdk_header:wingdi.h(EngDeleteSurface)`.
using TFnNtGdiEngDeleteSurface = ULongPtr(CBNT_NTAPI*)(NtHandle hsurf);
/// @brief Dynamically resolves `NtGdiEngDeleteSurface` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngDeleteSurface, NativeError> ResolveNtGdiEngDeleteSurface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngDeleteSurface>(s_cache, ModuleNames::Win32u, "NtGdiEngDeleteSurface");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngDeleteSurface(NtHandle hsurf) noexcept
{
    const auto fn = ResolveNtGdiEngDeleteSurface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hsurf);
}

/// @brief Win32k/DXGK system call `NtGdiEngEraseSurface` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1293, `sa=0`).
/// @param pso [in] Source type `SURFOBJ*`.
/// @param prcl [in] Source type `RECTL*`.
/// @param color [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngEraseSurface` (0x26A3C0), ordinal 432, source `sdk_header:wingdi.h(EngEraseSurface)`.
using TFnNtGdiEngEraseSurface = ULongPtr(CBNT_NTAPI*)(void* pso, RECT* prcl, std::uint32_t color);
/// @brief Dynamically resolves `NtGdiEngEraseSurface` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngEraseSurface, NativeError> ResolveNtGdiEngEraseSurface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngEraseSurface>(s_cache, ModuleNames::Win32u, "NtGdiEngEraseSurface");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngEraseSurface(void* pso, RECT* prcl, std::uint32_t color) noexcept
{
    const auto fn = ResolveNtGdiEngEraseSurface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pso, prcl, color);
}

/// @brief Win32k/DXGK system call `NtGdiEngFillPath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1294, `sa=3`).
/// @param pso [in] Source type `SURFOBJ*`.
/// @param ppo [in] Source type `PATHOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param pbo [in] Source type `BRUSHOBJ*`.
/// @param pptlBrushOrg [in,optional] Source type `POINTL*`.
/// @param mix [in] Source type `MIX`.
/// @param options [in] Source type `FLONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngFillPath` (0x14AF30), ordinal 433, source `sdk_header:wingdi.h(EngFillPath)`.
using TFnNtGdiEngFillPath = ULongPtr(CBNT_NTAPI*)(
    void* pso,
    void* ppo,
    void* pco,
    void* pbo,
    POINT* pptlBrushOrg,
    std::uint32_t mix,
    std::uint32_t options);
/// @brief Dynamically resolves `NtGdiEngFillPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngFillPath, NativeError> ResolveNtGdiEngFillPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngFillPath>(s_cache, ModuleNames::Win32u, "NtGdiEngFillPath");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngFillPath(
    void* pso,
    void* ppo,
    void* pco,
    void* pbo,
    POINT* pptlBrushOrg,
    std::uint32_t mix,
    std::uint32_t options) noexcept
{
    const auto fn = ResolveNtGdiEngFillPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pso, ppo, pco, pbo, pptlBrushOrg, mix, options);
}

/// @brief Win32k/DXGK system call `NtGdiEngGradientFill` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1295, `sa=6`).
/// @param psoDest [in] Source type `SURFOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param pxlo [in] Source type `XLATEOBJ*`.
/// @param vertex [in] Source type `TRIVERTEX*`.
/// @param vertex2 [in] Source type `ULONG`.
/// @param mesh [in] Source type `PVOID`.
/// @param mesh2 [in] Source type `ULONG`.
/// @param prclExtents [in] Source type `RECTL*`.
/// @param pptlDitherOrg [in] Source type `POINTL*`.
/// @param mode [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngGradientFill` (0x35B390), ordinal 434, source `sdk_header:wingdi.h(EngGradientFill)`.
using TFnNtGdiEngGradientFill = ULongPtr(CBNT_NTAPI*)(
    void* psoDest,
    void* pco,
    void* pxlo,
    void* vertex,
    std::uint32_t vertex2,
    void* mesh,
    std::uint32_t mesh2,
    RECT* prclExtents,
    POINT* pptlDitherOrg,
    std::uint32_t mode);
/// @brief Dynamically resolves `NtGdiEngGradientFill` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngGradientFill, NativeError> ResolveNtGdiEngGradientFill() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngGradientFill>(s_cache, ModuleNames::Win32u, "NtGdiEngGradientFill");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngGradientFill(
    void* psoDest,
    void* pco,
    void* pxlo,
    void* vertex,
    std::uint32_t vertex2,
    void* mesh,
    std::uint32_t mesh2,
    RECT* prclExtents,
    POINT* pptlDitherOrg,
    std::uint32_t mode) noexcept
{
    const auto fn = ResolveNtGdiEngGradientFill();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psoDest, pco, pxlo, vertex, vertex2, mesh, mesh2, prclExtents, pptlDitherOrg, mode);
}

/// @brief Win32k/DXGK system call `NtGdiEngLineTo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1296, `sa=5`).
/// @param pso [in] Source type `SURFOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param pbo [in] Source type `BRUSHOBJ*`.
/// @param x1 [in] Source type `LONG`.
/// @param y1 [in] Source type `LONG`.
/// @param x2 [in] Source type `LONG`.
/// @param y2 [in] Source type `LONG`.
/// @param prclBounds [in] Source type `RECTL*`.
/// @param mix [in] Source type `MIX`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngLineTo` (0x35B860), ordinal 435, source `sdk_header:wingdi.h(EngLineTo)`.
using TFnNtGdiEngLineTo = ULongPtr(CBNT_NTAPI*)(
    void* pso,
    void* pco,
    void* pbo,
    std::int32_t x1,
    std::int32_t y1,
    std::int32_t x2,
    std::int32_t y2,
    RECT* prclBounds,
    std::uint32_t mix);
/// @brief Dynamically resolves `NtGdiEngLineTo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngLineTo, NativeError> ResolveNtGdiEngLineTo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngLineTo>(s_cache, ModuleNames::Win32u, "NtGdiEngLineTo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngLineTo(
    void* pso,
    void* pco,
    void* pbo,
    std::int32_t x1,
    std::int32_t y1,
    std::int32_t x2,
    std::int32_t y2,
    RECT* prclBounds,
    std::uint32_t mix) noexcept
{
    const auto fn = ResolveNtGdiEngLineTo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pso, pco, pbo, x1, y1, x2, y2, prclBounds, mix);
}

/// @brief Win32k/DXGK system call `NtGdiEngLockSurface` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1297, `sa=0`).
/// @param hsurf [in] Source type `HSURF`.
/// @return `void*`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngLockSurface` (0x20E190), ordinal 436, source `sdk_header:wingdi.h(EngLockSurface)`.
using TFnNtGdiEngLockSurface = void*(CBNT_NTAPI*)(NtHandle hsurf);
/// @brief Dynamically resolves `NtGdiEngLockSurface` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngLockSurface, NativeError> ResolveNtGdiEngLockSurface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngLockSurface>(s_cache, ModuleNames::Win32u, "NtGdiEngLockSurface");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeNtGdiEngLockSurface(NtHandle hsurf) noexcept
{
    const auto fn = ResolveNtGdiEngLockSurface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hsurf);
}

/// @brief Win32k/DXGK system call `NtGdiEngMarkBandingSurface` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1298, `sa=0`).
/// @param hsurf [in] Source type `HSURF`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngMarkBandingSurface` (0x2789F0), ordinal 437, source `sdk_header:wingdi.h(EngMarkBandingSurface)`.
using TFnNtGdiEngMarkBandingSurface = ULongPtr(CBNT_NTAPI*)(NtHandle hsurf);
/// @brief Dynamically resolves `NtGdiEngMarkBandingSurface` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngMarkBandingSurface, NativeError> ResolveNtGdiEngMarkBandingSurface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngMarkBandingSurface>(s_cache, ModuleNames::Win32u, "NtGdiEngMarkBandingSurface");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngMarkBandingSurface(NtHandle hsurf) noexcept
{
    const auto fn = ResolveNtGdiEngMarkBandingSurface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hsurf);
}

/// @brief Win32k/DXGK system call `NtGdiEngPaint` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1299, `sa=1`).
/// @param pso [in] Source type `SURFOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param pbo [in] Source type `BRUSHOBJ*`.
/// @param pptlBrushOrg [in] Source type `POINTL*`.
/// @param mix [in] Source type `MIX`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngPaint` (0x35BAD0), ordinal 438, source `sdk_header:wingdi.h(EngPaint)`.
using TFnNtGdiEngPaint = ULongPtr(CBNT_NTAPI*)(void* pso, void* pco, void* pbo, POINT* pptlBrushOrg, std::uint32_t mix);
/// @brief Dynamically resolves `NtGdiEngPaint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngPaint, NativeError> ResolveNtGdiEngPaint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngPaint>(s_cache, ModuleNames::Win32u, "NtGdiEngPaint");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngPaint(void* pso, void* pco, void* pbo, POINT* pptlBrushOrg, std::uint32_t mix) noexcept
{
    const auto fn = ResolveNtGdiEngPaint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pso, pco, pbo, pptlBrushOrg, mix);
}

/// @brief Win32k/DXGK system call `NtGdiEngPlgBlt` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x129A, `sa=7`).
/// @param psoTrg [in] Source type `SURFOBJ*`.
/// @param psoSrc [in] Source type `SURFOBJ*`.
/// @param psoMsk [in] Source type `SURFOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param pxlo [in] Source type `XLATEOBJ*`.
/// @param pca [in] Source type `COLORADJUSTMENT*`.
/// @param pptlBrushOrg [in] Source type `POINTL*`.
/// @param pptfx [in] Source type `POINTFIX*`.
/// @param prcl [out] Source type `RECTL*`.
/// @param pptl [in] Source type `POINTL*`.
/// @param mode [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngPlgBlt` (0x35BDC0), ordinal 439, source `sdk_header:wingdi.h(EngPlgBlt)`.
using TFnNtGdiEngPlgBlt = ULongPtr(CBNT_NTAPI*)(
    void* psoTrg,
    void* psoSrc,
    void* psoMsk,
    void* pco,
    void* pxlo,
    void* pca,
    POINT* pptlBrushOrg,
    void* pptfx,
    RECT* prcl,
    POINT* pptl,
    std::uint32_t mode);
/// @brief Dynamically resolves `NtGdiEngPlgBlt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngPlgBlt, NativeError> ResolveNtGdiEngPlgBlt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngPlgBlt>(s_cache, ModuleNames::Win32u, "NtGdiEngPlgBlt");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngPlgBlt(
    void* psoTrg,
    void* psoSrc,
    void* psoMsk,
    void* pco,
    void* pxlo,
    void* pca,
    POINT* pptlBrushOrg,
    void* pptfx,
    RECT* prcl,
    POINT* pptl,
    std::uint32_t mode) noexcept
{
    const auto fn = ResolveNtGdiEngPlgBlt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psoTrg, psoSrc, psoMsk, pco, pxlo, pca, pptlBrushOrg, pptfx, prcl, pptl, mode);
}

/// @brief Win32k/DXGK system call `NtGdiEngStretchBlt` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x129B, `sa=7`).
/// @param psoDest [in] Source type `SURFOBJ*`.
/// @param psoSrc [in] Source type `SURFOBJ*`.
/// @param psoMask [in] Source type `SURFOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param pxlo [in] Source type `XLATEOBJ*`.
/// @param pca [in] Source type `COLORADJUSTMENT*`.
/// @param pptlHTOrg [in] Source type `POINTL*`.
/// @param prclDest [in] Source type `RECTL*`.
/// @param prclSrc [in] Source type `RECTL*`.
/// @param pptlMask [in] Source type `POINTL*`.
/// @param mode [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngStretchBlt` (0x35C180), ordinal 440, source `sdk_header:wingdi.h(EngStretchBlt)`.
using TFnNtGdiEngStretchBlt = ULongPtr(CBNT_NTAPI*)(
    void* psoDest,
    void* psoSrc,
    void* psoMask,
    void* pco,
    void* pxlo,
    void* pca,
    POINT* pptlHTOrg,
    RECT* prclDest,
    RECT* prclSrc,
    POINT* pptlMask,
    std::uint32_t mode);
/// @brief Dynamically resolves `NtGdiEngStretchBlt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngStretchBlt, NativeError> ResolveNtGdiEngStretchBlt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngStretchBlt>(s_cache, ModuleNames::Win32u, "NtGdiEngStretchBlt");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngStretchBlt(
    void* psoDest,
    void* psoSrc,
    void* psoMask,
    void* pco,
    void* pxlo,
    void* pca,
    POINT* pptlHTOrg,
    RECT* prclDest,
    RECT* prclSrc,
    POINT* pptlMask,
    std::uint32_t mode) noexcept
{
    const auto fn = ResolveNtGdiEngStretchBlt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psoDest, psoSrc, psoMask, pco, pxlo, pca, pptlHTOrg, prclDest, prclSrc, pptlMask, mode);
}

/// @brief Win32k/DXGK system call `NtGdiEngStretchBltROP` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x129C, `sa=9`).
/// @param psoDest [in] Source type `SURFOBJ*`.
/// @param psoSrc [in] Source type `SURFOBJ*`.
/// @param psoMask [in] Source type `SURFOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param pxlo [in] Source type `XLATEOBJ*`.
/// @param pca [in] Source type `COLORADJUSTMENT*`.
/// @param pptlHTOrg [in] Source type `POINTL*`.
/// @param prclDest [in] Source type `RECTL*`.
/// @param prclSrc [in] Source type `RECTL*`.
/// @param pptlMask [in] Source type `POINTL*`.
/// @param mode [in] Source type `ULONG`.
/// @param pbo [in] Source type `BRUSHOBJ*`.
/// @param rop4 [in] Source type `DWORD`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngStretchBltROP` (0x35C630), ordinal 441, source `sdk_header:wingdi.h(EngStretchBltROP)`.
using TFnNtGdiEngStretchBltROP = ULongPtr(CBNT_NTAPI*)(
    void* psoDest,
    void* psoSrc,
    void* psoMask,
    void* pco,
    void* pxlo,
    void* pca,
    POINT* pptlHTOrg,
    RECT* prclDest,
    RECT* prclSrc,
    POINT* pptlMask,
    std::uint32_t mode,
    void* pbo,
    std::uint32_t rop4);
/// @brief Dynamically resolves `NtGdiEngStretchBltROP` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngStretchBltROP, NativeError> ResolveNtGdiEngStretchBltROP() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngStretchBltROP>(s_cache, ModuleNames::Win32u, "NtGdiEngStretchBltROP");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngStretchBltROP(
    void* psoDest,
    void* psoSrc,
    void* psoMask,
    void* pco,
    void* pxlo,
    void* pca,
    POINT* pptlHTOrg,
    RECT* prclDest,
    RECT* prclSrc,
    POINT* pptlMask,
    std::uint32_t mode,
    void* pbo,
    std::uint32_t rop4) noexcept
{
    const auto fn = ResolveNtGdiEngStretchBltROP();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psoDest, psoSrc, psoMask, pco, pxlo, pca, pptlHTOrg, prclDest, prclSrc, pptlMask, mode, pbo, rop4);
}

/// @brief Win32k/DXGK system call `NtGdiEngStrokeAndFillPath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x129D, `sa=6`).
/// @param pso [in] Source type `SURFOBJ*`.
/// @param ppo [in] Source type `PATHOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param pxo [in] Source type `XFORMOBJ*`.
/// @param pboStroke [in] Source type `BRUSHOBJ*`.
/// @param plineattrs [in] Source type `LINEATTRS*`.
/// @param pboFill [in] Source type `BRUSHOBJ*`.
/// @param pptlBrushOrg [in] Source type `POINTL*`.
/// @param mixFill [in] Source type `MIX`.
/// @param options [in] Source type `FLONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngStrokeAndFillPath` (0x35CC20), ordinal 442, source `sdk_header:wingdi.h(EngStrokeAndFillPath)`.
using TFnNtGdiEngStrokeAndFillPath = ULongPtr(CBNT_NTAPI*)(
    void* pso,
    void* ppo,
    void* pco,
    void* pxo,
    void* pboStroke,
    void* plineattrs,
    void* pboFill,
    POINT* pptlBrushOrg,
    std::uint32_t mixFill,
    std::uint32_t options);
/// @brief Dynamically resolves `NtGdiEngStrokeAndFillPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngStrokeAndFillPath, NativeError> ResolveNtGdiEngStrokeAndFillPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngStrokeAndFillPath>(s_cache, ModuleNames::Win32u, "NtGdiEngStrokeAndFillPath");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngStrokeAndFillPath(
    void* pso,
    void* ppo,
    void* pco,
    void* pxo,
    void* pboStroke,
    void* plineattrs,
    void* pboFill,
    POINT* pptlBrushOrg,
    std::uint32_t mixFill,
    std::uint32_t options) noexcept
{
    const auto fn = ResolveNtGdiEngStrokeAndFillPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pso, ppo, pco, pxo, pboStroke, plineattrs, pboFill, pptlBrushOrg, mixFill, options);
}

/// @brief Win32k/DXGK system call `NtGdiEngStrokePath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x129E, `sa=4`).
/// @param pso [in] Source type `SURFOBJ*`.
/// @param ppo [in] Source type `PATHOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param pxo [in] Source type `XFORMOBJ*`.
/// @param pbo [in] Source type `BRUSHOBJ*`.
/// @param pptlBrushOrg [in] Source type `POINTL*`.
/// @param plineattrs [in] Source type `LINEATTRS*`.
/// @param mix [in] Source type `MIX`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngStrokePath` (0x35D000), ordinal 443, source `sdk_header:wingdi.h(EngStrokePath)`.
using TFnNtGdiEngStrokePath = ULongPtr(CBNT_NTAPI*)(
    void* pso,
    void* ppo,
    void* pco,
    void* pxo,
    void* pbo,
    POINT* pptlBrushOrg,
    void* plineattrs,
    std::uint32_t mix);
/// @brief Dynamically resolves `NtGdiEngStrokePath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngStrokePath, NativeError> ResolveNtGdiEngStrokePath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngStrokePath>(s_cache, ModuleNames::Win32u, "NtGdiEngStrokePath");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngStrokePath(
    void* pso,
    void* ppo,
    void* pco,
    void* pxo,
    void* pbo,
    POINT* pptlBrushOrg,
    void* plineattrs,
    std::uint32_t mix) noexcept
{
    const auto fn = ResolveNtGdiEngStrokePath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pso, ppo, pco, pxo, pbo, pptlBrushOrg, plineattrs, mix);
}

/// @brief Win32k/DXGK system call `NtGdiEngTextOut` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x129F, `sa=6`).
/// @param pso [in] Source type `SURFOBJ*`.
/// @param pstro [in] Source type `STROBJ*`.
/// @param pfo [in] Source type `FONTOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param prclExtra [in] Source type `RECTL*`.
/// @param prclOpaque [in] Source type `RECTL*`.
/// @param pboFore [in] Source type `BRUSHOBJ*`.
/// @param pboOpaque [in] Source type `BRUSHOBJ*`.
/// @param pptlOrg [in] Source type `POINTL*`.
/// @param mix [in] Source type `MIX`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngTextOut` (0x35D370), ordinal 444, source `sdk_header:wingdi.h(EngTextOut)`.
using TFnNtGdiEngTextOut = ULongPtr(CBNT_NTAPI*)(
    void* pso,
    void* pstro,
    void* pfo,
    void* pco,
    RECT* prclExtra,
    RECT* prclOpaque,
    void* pboFore,
    void* pboOpaque,
    POINT* pptlOrg,
    std::uint32_t mix);
/// @brief Dynamically resolves `NtGdiEngTextOut` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngTextOut, NativeError> ResolveNtGdiEngTextOut() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngTextOut>(s_cache, ModuleNames::Win32u, "NtGdiEngTextOut");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngTextOut(
    void* pso,
    void* pstro,
    void* pfo,
    void* pco,
    RECT* prclExtra,
    RECT* prclOpaque,
    void* pboFore,
    void* pboOpaque,
    POINT* pptlOrg,
    std::uint32_t mix) noexcept
{
    const auto fn = ResolveNtGdiEngTextOut();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pso, pstro, pfo, pco, prclExtra, prclOpaque, pboFore, pboOpaque, pptlOrg, mix);
}

/// @brief Win32k/DXGK system call `NtGdiEngTransparentBlt` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12A0, `sa=4`).
/// @param psoDst [in] Source type `SURFOBJ*`.
/// @param psoSrc [in] Source type `SURFOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param pxlo [in] Source type `XLATEOBJ*`.
/// @param prclDst [in] Source type `RECTL*`.
/// @param prclSrc [in] Source type `RECTL*`.
/// @param transColor [in] Source type `ULONG`.
/// @param calledFromBitBlt [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngTransparentBlt` (0x35D760), ordinal 445, source `sdk_header:wingdi.h(EngTransparentBlt)`.
using TFnNtGdiEngTransparentBlt = ULongPtr(CBNT_NTAPI*)(
    void* psoDst,
    void* psoSrc,
    void* pco,
    void* pxlo,
    RECT* prclDst,
    RECT* prclSrc,
    std::uint32_t transColor,
    std::uint32_t calledFromBitBlt);
/// @brief Dynamically resolves `NtGdiEngTransparentBlt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngTransparentBlt, NativeError> ResolveNtGdiEngTransparentBlt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngTransparentBlt>(s_cache, ModuleNames::Win32u, "NtGdiEngTransparentBlt");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngTransparentBlt(
    void* psoDst,
    void* psoSrc,
    void* pco,
    void* pxlo,
    RECT* prclDst,
    RECT* prclSrc,
    std::uint32_t transColor,
    std::uint32_t calledFromBitBlt) noexcept
{
    const auto fn = ResolveNtGdiEngTransparentBlt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(psoDst, psoSrc, pco, pxlo, prclDst, prclSrc, transColor, calledFromBitBlt);
}

/// @brief Win32k/DXGK system call `NtGdiEngUnlockSurface` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12A1, `sa=0`).
/// @param pso [in] Source type `SURFOBJ*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEngUnlockSurface` (0x14B460), ordinal 446, source `sdk_header:wingdi.h(EngUnlockSurface)`.
using TFnNtGdiEngUnlockSurface = ULongPtr(CBNT_NTAPI*)(void* pso);
/// @brief Dynamically resolves `NtGdiEngUnlockSurface` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEngUnlockSurface, NativeError> ResolveNtGdiEngUnlockSurface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEngUnlockSurface>(s_cache, ModuleNames::Win32u, "NtGdiEngUnlockSurface");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEngUnlockSurface(void* pso) noexcept
{
    const auto fn = ResolveNtGdiEngUnlockSurface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pso);
}

/// @brief Win32k/DXGK system call `NtGdiEnsureDpiDepDefaultGuiFontForPlateau` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12A2, `sa=0`).
/// @param source [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEnsureDpiDepDefaultGuiFontForPlateau` (0x357940), ordinal 447, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiEnsureDpiDepDefaultGuiFontForPlateau = ULongPtr(CBNT_NTAPI*)(const void* source);
/// @brief Dynamically resolves `NtGdiEnsureDpiDepDefaultGuiFontForPlateau` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEnsureDpiDepDefaultGuiFontForPlateau, NativeError> ResolveNtGdiEnsureDpiDepDefaultGuiFontForPlateau() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEnsureDpiDepDefaultGuiFontForPlateau>(s_cache, ModuleNames::Win32u, "NtGdiEnsureDpiDepDefaultGuiFontForPlateau");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEnsureDpiDepDefaultGuiFontForPlateau(const void* source) noexcept
{
    const auto fn = ResolveNtGdiEnsureDpiDepDefaultGuiFontForPlateau();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source);
}

/// @brief Win32k/DXGK system call `NtGdiEnumFonts` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12A3, `sa=4`).
/// @param dcHandle [in] Source type `HDC`.
/// @param value [in] Source type `ULONG`.
/// @param value2 [in] Source type `ULONG`.
/// @param logfont [in] Source type `PCWSTR`.
/// @param source [in,optional] Source type `const void*`.
/// @param logfont2 [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEnumFonts` (0x73F50), ordinal 448, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiEnumFonts = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    std::uint32_t value,
    std::uint32_t value2,
    const wchar_t* logfont,
    const void* source,
    void* logfont2,
    void* outputPointer,
    void* outputBuffer);
/// @brief Dynamically resolves `NtGdiEnumFonts` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEnumFonts, NativeError> ResolveNtGdiEnumFonts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEnumFonts>(s_cache, ModuleNames::Win32u, "NtGdiEnumFonts");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEnumFonts(
    HDC dcHandle,
    std::uint32_t value,
    std::uint32_t value2,
    const wchar_t* logfont,
    const void* source,
    void* logfont2,
    void* outputPointer,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiEnumFonts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, value, value2, logfont, source, logfont2, outputPointer, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiEnumObjects` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12A4, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param type [in] Source type `int`.
/// @param func [in] Source type `GOBJENUMPROC`.
/// @param lParam [in] Source type `LPARAM`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiEnumObjects` (0x227720), ordinal 449, source `sdk_header:wingdi.h(EnumObjects)`.
using TFnNtGdiEnumObjects = std::int32_t(CBNT_NTAPI*)(HDC hdc, std::int32_t type, void* func, LongPtr lParam);
/// @brief Dynamically resolves `NtGdiEnumObjects` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEnumObjects, NativeError> ResolveNtGdiEnumObjects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEnumObjects>(s_cache, ModuleNames::Win32u, "NtGdiEnumObjects");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiEnumObjects(HDC hdc, std::int32_t type, void* func, LongPtr lParam) noexcept
{
    const auto fn = ResolveNtGdiEnumObjects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, type, func, lParam);
}

/// @brief Win32k/DXGK system call `NtGdiEqualRgn` (manual-audited, Build 10.0.26340.10032 ref SSN 0x10FC, `sa=0`).
/// @param hrgn1 [in] Source type `HRGN`.
/// @param hrgn2 [in] Source type `HRGN`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtGdiEqualRgn` (0x5DDA0), ordinal 450, source `manual_kernel_audit`.
using TFnNtGdiEqualRgn = WinBool(CBNT_NTAPI*)(HRGN hrgn1, HRGN hrgn2);
/// @brief Dynamically resolves `NtGdiEqualRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEqualRgn, NativeError> ResolveNtGdiEqualRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEqualRgn>(s_cache, ModuleNames::Win32u, "NtGdiEqualRgn");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiEqualRgn(HRGN hrgn1, HRGN hrgn2) noexcept
{
    const auto fn = ResolveNtGdiEqualRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hrgn1, hrgn2);
}

/// @brief Win32k/DXGK system call `NtGdiEudcLoadUnloadLink` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12A5, `sa=3`).
/// @param string2 [in,optional] Source type `PCWSTR`.
/// @param string2Length [in] Source type `ULONG_PTR`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param count [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiEudcLoadUnloadLink` (0x32AB20), ordinal 451, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiEudcLoadUnloadLink = ULongPtr(CBNT_NTAPI*)(
    const wchar_t* string2,
    ULongPtr string2Length,
    const void* inputBuffer,
    ULongPtr count,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr enabled);
/// @brief Dynamically resolves `NtGdiEudcLoadUnloadLink` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiEudcLoadUnloadLink, NativeError> ResolveNtGdiEudcLoadUnloadLink() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiEudcLoadUnloadLink>(s_cache, ModuleNames::Win32u, "NtGdiEudcLoadUnloadLink");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiEudcLoadUnloadLink(
    const wchar_t* string2,
    ULongPtr string2Length,
    const void* inputBuffer,
    ULongPtr count,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtGdiEudcLoadUnloadLink();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string2, string2Length, inputBuffer, count, parameter, parameter2, enabled);
}

/// @brief Win32k/DXGK system call `NtGdiExcludeClipRect` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1091, `sa=1`).
/// @param hdc [in] Source type `HDC`.
/// @param left [in] Source type `int`.
/// @param top [in] Source type `int`.
/// @param right [in] Source type `int`.
/// @param bottom [in] Source type `int`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiExcludeClipRect` (0x1AEBF0), ordinal 452, source `sdk_header:wingdi.h(ExcludeClipRect)`.
using TFnNtGdiExcludeClipRect = std::int32_t(CBNT_NTAPI*)(
    HDC hdc,
    std::int32_t left,
    std::int32_t top,
    std::int32_t right,
    std::int32_t bottom);
/// @brief Dynamically resolves `NtGdiExcludeClipRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiExcludeClipRect, NativeError> ResolveNtGdiExcludeClipRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiExcludeClipRect>(s_cache, ModuleNames::Win32u, "NtGdiExcludeClipRect");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiExcludeClipRect(
    HDC hdc,
    std::int32_t left,
    std::int32_t top,
    std::int32_t right,
    std::int32_t bottom) noexcept
{
    const auto fn = ResolveNtGdiExcludeClipRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, left, top, right, bottom);
}

/// @brief Win32k/DXGK system call `NtGdiExtCreatePen` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x109D, `sa=7`).
/// @param penStyle [in] Source type `ULONG`.
/// @param width [in] Source type `ULONG`.
/// @param operationClass [in] Source type `ULONG`.
/// @param destination [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param bitmapHandle [in] Source type `HBITMAP`.
/// @param style [in] Source type `ULONG`.
/// @param pstyle [in,optional] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiExtCreatePen` (0x19A770), ordinal 453, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiExtCreatePen = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t penStyle,
    std::uint32_t width,
    std::uint32_t operationClass,
    void* destination,
    ULongPtr parameter,
    HBITMAP bitmapHandle,
    std::uint32_t style,
    const void* pstyle,
    SizeT length,
    ULongPtr parameter2,
    ULongPtr parameter3);
/// @brief Dynamically resolves `NtGdiExtCreatePen` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiExtCreatePen, NativeError> ResolveNtGdiExtCreatePen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiExtCreatePen>(s_cache, ModuleNames::Win32u, "NtGdiExtCreatePen");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiExtCreatePen(
    std::uint32_t penStyle,
    std::uint32_t width,
    std::uint32_t operationClass,
    void* destination,
    ULongPtr parameter,
    HBITMAP bitmapHandle,
    std::uint32_t style,
    const void* pstyle,
    SizeT length,
    ULongPtr parameter2,
    ULongPtr parameter3) noexcept
{
    const auto fn = ResolveNtGdiExtCreatePen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(penStyle, width, operationClass, destination, parameter, bitmapHandle, style, pstyle, length, parameter2, parameter3);
}

/// @brief Win32k/DXGK system call `NtGdiExtCreateRegion` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1082, `sa=0`).
/// @param xValue [in,optional] Source type `const XFORM*`.
/// @param count [in] Source type `DWORD`.
/// @param data [in] Source type `const RGNDATA*`.
/// @return `HRGN`
/// @note Kernel stub: `win32kbase.sys!NtGdiExtCreateRegion` (0x59BA0), ordinal 454, source `sdk_header:wingdi.h(ExtCreateRegion)`.
using TFnNtGdiExtCreateRegion = HRGN(CBNT_NTAPI*)(const void* xValue, std::uint32_t count, const void* data);
/// @brief Dynamically resolves `NtGdiExtCreateRegion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiExtCreateRegion, NativeError> ResolveNtGdiExtCreateRegion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiExtCreateRegion>(s_cache, ModuleNames::Win32u, "NtGdiExtCreateRegion");
}
[[nodiscard]] inline std::expected<HRGN, NativeError> InvokeNtGdiExtCreateRegion(const void* xValue, std::uint32_t count, const void* data) noexcept
{
    const auto fn = ResolveNtGdiExtCreateRegion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(xValue, count, data);
}

/// @brief Win32k/DXGK system call `NtGdiExtEscape` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1101, `sa=4`).
/// @param dcHandle [in] Source type `HDC`.
/// @param source [in,optional] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @param source2 [in] Source type `const void*`.
/// @param length2 [in] Source type `SIZE_T`.
/// @param umfdWinlogonEscapeArgument [in,out,optional] Source type `PVOID`.
/// @param outputBufferLength [in] Source type `ULONG`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiExtEscape` (0x2696C0), ordinal 455, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiExtEscape = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    const void* source,
    SizeT length,
    const void* source2,
    SizeT length2,
    void* umfdWinlogonEscapeArgument,
    std::uint32_t outputBufferLength,
    void* outputBuffer);
/// @brief Dynamically resolves `NtGdiExtEscape` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiExtEscape, NativeError> ResolveNtGdiExtEscape() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiExtEscape>(s_cache, ModuleNames::Win32u, "NtGdiExtEscape");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiExtEscape(
    HDC dcHandle,
    const void* source,
    SizeT length,
    const void* source2,
    SizeT length2,
    void* umfdWinlogonEscapeArgument,
    std::uint32_t outputBufferLength,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiExtEscape();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, source, length, source2, length2, umfdWinlogonEscapeArgument, outputBufferLength, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiExtFloodFill` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12A6, `sa=1`).
/// @param hdc [in] Source type `HDC`.
/// @param x [in] Source type `int`.
/// @param y [in] Source type `int`.
/// @param color [in] Source type `COLORREF`.
/// @param type [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiExtFloodFill` (0x159760), ordinal 456, source `sdk_header:wingdi.h(ExtFloodFill)`.
using TFnNtGdiExtFloodFill = WinBool(CBNT_NTAPI*)(
    HDC hdc,
    std::int32_t x,
    std::int32_t y,
    std::uint32_t color,
    std::uint32_t type);
/// @brief Dynamically resolves `NtGdiExtFloodFill` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiExtFloodFill, NativeError> ResolveNtGdiExtFloodFill() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiExtFloodFill>(s_cache, ModuleNames::Win32u, "NtGdiExtFloodFill");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiExtFloodFill(
    HDC hdc,
    std::int32_t x,
    std::int32_t y,
    std::uint32_t color,
    std::uint32_t type) noexcept
{
    const auto fn = ResolveNtGdiExtFloodFill();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, x, y, color, type);
}

/// @brief Win32k/DXGK system call `NtGdiExtGetObjectW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x104D, `sa=0`).
/// @param bitmapHandle [in] Source type `HBITMAP`.
/// @param length [in] Source type `SIZE_T`.
/// @param pv [in] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiExtGetObjectW` (0x471A0), ordinal 457, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiExtGetObjectW = ULongPtr(CBNT_NTAPI*)(HBITMAP bitmapHandle, SizeT length, void* pv);
/// @brief Dynamically resolves `NtGdiExtGetObjectW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiExtGetObjectW, NativeError> ResolveNtGdiExtGetObjectW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiExtGetObjectW>(s_cache, ModuleNames::Win32u, "NtGdiExtGetObjectW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiExtGetObjectW(HBITMAP bitmapHandle, SizeT length, void* pv) noexcept
{
    const auto fn = ResolveNtGdiExtGetObjectW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitmapHandle, length, pv);
}

/// @brief Win32k/DXGK system call `NtGdiExtSelectClipRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1029, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param hrgn [in,optional] Source type `HRGN`.
/// @param mode [in] Source type `int`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiExtSelectClipRgn` (0xB2650), ordinal 458, source `sdk_header:wingdi.h(ExtSelectClipRgn)`.
using TFnNtGdiExtSelectClipRgn = std::int32_t(CBNT_NTAPI*)(HDC hdc, HRGN hrgn, std::int32_t mode);
/// @brief Dynamically resolves `NtGdiExtSelectClipRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiExtSelectClipRgn, NativeError> ResolveNtGdiExtSelectClipRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiExtSelectClipRgn>(s_cache, ModuleNames::Win32u, "NtGdiExtSelectClipRgn");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiExtSelectClipRgn(HDC hdc, HRGN hrgn, std::int32_t mode) noexcept
{
    const auto fn = ResolveNtGdiExtSelectClipRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, hrgn, mode);
}

/// @brief Win32k/DXGK system call `NtGdiExtTextOutW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1033, `sa=5`).
/// @param dcHandle [in] Source type `HDC`.
/// @param x [in] Source type `LONG`.
/// @param y [in] Source type `LONG`.
/// @param destination [out] Source type `PVOID`.
/// @param region [in,out,optional] Source type `PVOID`.
/// @param string [in] Source type `PCWSTR`.
/// @param destination2 [out,optional] Source type `PVOID`.
/// @param source [in] Source type `const void*`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiExtTextOutW` (0x184D90), ordinal 459, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiExtTextOutW = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    std::int32_t x,
    std::int32_t y,
    void* destination,
    void* region,
    const wchar_t* string,
    void* destination2,
    const void* source,
    ULongPtr parameter);
/// @brief Dynamically resolves `NtGdiExtTextOutW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiExtTextOutW, NativeError> ResolveNtGdiExtTextOutW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiExtTextOutW>(s_cache, ModuleNames::Win32u, "NtGdiExtTextOutW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiExtTextOutW(
    HDC dcHandle,
    std::int32_t x,
    std::int32_t y,
    void* destination,
    void* region,
    const wchar_t* string,
    void* destination2,
    const void* source,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtGdiExtTextOutW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, x, y, destination, region, string, destination2, source, parameter);
}

/// @brief Win32k/DXGK system call `NtGdiFONTOBJ_cGetAllGlyphHandles` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12A7, `sa=0`).
/// @param pfo [in] Source type `FONTOBJ*`.
/// @param phg [in,optional] Source type `HGLYPH*`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiFONTOBJ_cGetAllGlyphHandles` (0x35D9D0), ordinal 460, source `sdk_header:wingdi.h(FONTOBJ_cGetAllGlyphHandles)`.
using TFnNtGdiFONTOBJ_cGetAllGlyphHandles = std::uint32_t(CBNT_NTAPI*)(void* pfo, void* phg);
/// @brief Dynamically resolves `NtGdiFONTOBJ_cGetAllGlyphHandles` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFONTOBJ_cGetAllGlyphHandles, NativeError> ResolveNtGdiFONTOBJ_cGetAllGlyphHandles() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFONTOBJ_cGetAllGlyphHandles>(s_cache, ModuleNames::Win32u, "NtGdiFONTOBJ_cGetAllGlyphHandles");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiFONTOBJ_cGetAllGlyphHandles(void* pfo, void* phg) noexcept
{
    const auto fn = ResolveNtGdiFONTOBJ_cGetAllGlyphHandles();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfo, phg);
}

/// @brief Win32k/DXGK system call `NtGdiFONTOBJ_cGetGlyphs` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12A8, `sa=1`).
/// @param pfo [in] Source type `FONTOBJ*`.
/// @param mode [in] Source type `ULONG`.
/// @param glyph [in] Source type `ULONG`.
/// @param phg [in,optional] Source type `HGLYPH*`.
/// @param glyph2 [out] Source type `PVOID*`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiFONTOBJ_cGetGlyphs` (0x26A540), ordinal 461, source `sdk_header:wingdi.h(FONTOBJ_cGetGlyphs)`.
using TFnNtGdiFONTOBJ_cGetGlyphs = std::uint32_t(CBNT_NTAPI*)(
    void* pfo,
    std::uint32_t mode,
    std::uint32_t glyph,
    void* phg,
    void** glyph2);
/// @brief Dynamically resolves `NtGdiFONTOBJ_cGetGlyphs` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFONTOBJ_cGetGlyphs, NativeError> ResolveNtGdiFONTOBJ_cGetGlyphs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFONTOBJ_cGetGlyphs>(s_cache, ModuleNames::Win32u, "NtGdiFONTOBJ_cGetGlyphs");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiFONTOBJ_cGetGlyphs(
    void* pfo,
    std::uint32_t mode,
    std::uint32_t glyph,
    void* phg,
    void** glyph2) noexcept
{
    const auto fn = ResolveNtGdiFONTOBJ_cGetGlyphs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfo, mode, glyph, phg, glyph2);
}

/// @brief Win32k/DXGK system call `NtGdiFONTOBJ_pQueryGlyphAttrs` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12A9, `sa=0`).
/// @param pfo [in] Source type `FONTOBJ*`.
/// @param mode [in] Source type `ULONG`.
/// @return `void*`
/// @note Kernel stub: `win32kfull.sys!NtGdiFONTOBJ_pQueryGlyphAttrs` (0x35DAF0), ordinal 462, source `sdk_header:wingdi.h(FONTOBJ_pQueryGlyphAttrs)`.
using TFnNtGdiFONTOBJ_pQueryGlyphAttrs = void*(CBNT_NTAPI*)(void* pfo, std::uint32_t mode);
/// @brief Dynamically resolves `NtGdiFONTOBJ_pQueryGlyphAttrs` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFONTOBJ_pQueryGlyphAttrs, NativeError> ResolveNtGdiFONTOBJ_pQueryGlyphAttrs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFONTOBJ_pQueryGlyphAttrs>(s_cache, ModuleNames::Win32u, "NtGdiFONTOBJ_pQueryGlyphAttrs");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeNtGdiFONTOBJ_pQueryGlyphAttrs(void* pfo, std::uint32_t mode) noexcept
{
    const auto fn = ResolveNtGdiFONTOBJ_pQueryGlyphAttrs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfo, mode);
}

/// @brief Win32k/DXGK system call `NtGdiFONTOBJ_pfdg` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12AA, `sa=0`).
/// @param pfo [in] Source type `FONTOBJ*`.
/// @return `void*`
/// @note Kernel stub: `win32kfull.sys!NtGdiFONTOBJ_pfdg` (0x35DC90), ordinal 463, source `sdk_header:wingdi.h(FONTOBJ_pfdg)`.
using TFnNtGdiFONTOBJ_pfdg = void*(CBNT_NTAPI*)(void* pfo);
/// @brief Dynamically resolves `NtGdiFONTOBJ_pfdg` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFONTOBJ_pfdg, NativeError> ResolveNtGdiFONTOBJ_pfdg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFONTOBJ_pfdg>(s_cache, ModuleNames::Win32u, "NtGdiFONTOBJ_pfdg");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeNtGdiFONTOBJ_pfdg(void* pfo) noexcept
{
    const auto fn = ResolveNtGdiFONTOBJ_pfdg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfo);
}

/// @brief Win32k/DXGK system call `NtGdiFONTOBJ_pifi` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12AB, `sa=0`).
/// @param pfo [in] Source type `FONTOBJ*`.
/// @return `void*`
/// @note Kernel stub: `win32kfull.sys!NtGdiFONTOBJ_pifi` (0x6C880), ordinal 464, source `sdk_header:wingdi.h(FONTOBJ_pifi)`.
using TFnNtGdiFONTOBJ_pifi = void*(CBNT_NTAPI*)(void* pfo);
/// @brief Dynamically resolves `NtGdiFONTOBJ_pifi` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFONTOBJ_pifi, NativeError> ResolveNtGdiFONTOBJ_pifi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFONTOBJ_pifi>(s_cache, ModuleNames::Win32u, "NtGdiFONTOBJ_pifi");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeNtGdiFONTOBJ_pifi(void* pfo) noexcept
{
    const auto fn = ResolveNtGdiFONTOBJ_pifi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfo);
}

/// @brief Win32k/DXGK system call `NtGdiFONTOBJ_pvTrueTypeFontFile` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12AC, `sa=0`).
/// @param pfo [in] Source type `FONTOBJ*`.
/// @param pcjFile [in,optional] Source type `ULONG*`.
/// @return `void*`
/// @note Kernel stub: `win32kfull.sys!NtGdiFONTOBJ_pvTrueTypeFontFile` (0x6C6A0), ordinal 465, source `sdk_header:wingdi.h(FONTOBJ_pvTrueTypeFontFile)`.
using TFnNtGdiFONTOBJ_pvTrueTypeFontFile = void*(CBNT_NTAPI*)(void* pfo, std::uint32_t* pcjFile);
/// @brief Dynamically resolves `NtGdiFONTOBJ_pvTrueTypeFontFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFONTOBJ_pvTrueTypeFontFile, NativeError> ResolveNtGdiFONTOBJ_pvTrueTypeFontFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFONTOBJ_pvTrueTypeFontFile>(s_cache, ModuleNames::Win32u, "NtGdiFONTOBJ_pvTrueTypeFontFile");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeNtGdiFONTOBJ_pvTrueTypeFontFile(void* pfo, std::uint32_t* pcjFile) noexcept
{
    const auto fn = ResolveNtGdiFONTOBJ_pvTrueTypeFontFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfo, pcjFile);
}

/// @brief Win32k/DXGK system call `NtGdiFONTOBJ_pxoGetXform` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12AD, `sa=0`).
/// @param pfo [in] Source type `FONTOBJ*`.
/// @return `void*`
/// @note Kernel stub: `win32kfull.sys!NtGdiFONTOBJ_pxoGetXform` (0x6C640), ordinal 466, source `sdk_header:wingdi.h(FONTOBJ_pxoGetXform)`.
using TFnNtGdiFONTOBJ_pxoGetXform = void*(CBNT_NTAPI*)(void* pfo);
/// @brief Dynamically resolves `NtGdiFONTOBJ_pxoGetXform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFONTOBJ_pxoGetXform, NativeError> ResolveNtGdiFONTOBJ_pxoGetXform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFONTOBJ_pxoGetXform>(s_cache, ModuleNames::Win32u, "NtGdiFONTOBJ_pxoGetXform");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeNtGdiFONTOBJ_pxoGetXform(void* pfo) noexcept
{
    const auto fn = ResolveNtGdiFONTOBJ_pxoGetXform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfo);
}

/// @brief Win32k/DXGK system call `NtGdiFONTOBJ_vGetInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12AE, `sa=0`).
/// @param pfo [in] Source type `FONTOBJ*`.
/// @param size [in] Source type `ULONG`.
/// @param pfi [in] Source type `FONTINFO*`.
/// @return `void`
/// @note Kernel stub: `win32kfull.sys!NtGdiFONTOBJ_vGetInfo` (0x1F4740), ordinal 467, source `sdk_header:wingdi.h(FONTOBJ_vGetInfo)`.
using TFnNtGdiFONTOBJ_vGetInfo = void(CBNT_NTAPI*)(void* pfo, std::uint32_t size, void* pfi);
/// @brief Dynamically resolves `NtGdiFONTOBJ_vGetInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFONTOBJ_vGetInfo, NativeError> ResolveNtGdiFONTOBJ_vGetInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFONTOBJ_vGetInfo>(s_cache, ModuleNames::Win32u, "NtGdiFONTOBJ_vGetInfo");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeNtGdiFONTOBJ_vGetInfo(void* pfo, std::uint32_t size, void* pfi) noexcept
{
    const auto fn = ResolveNtGdiFONTOBJ_vGetInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pfo, size, pfi);
    return {};
}

/// @brief Win32k/DXGK system call `NtGdiFillPath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10F7, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiFillPath` (0x268EF0), ordinal 468, source `sdk_header:wingdi.h(FillPath)`.
using TFnNtGdiFillPath = WinBool(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiFillPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFillPath, NativeError> ResolveNtGdiFillPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFillPath>(s_cache, ModuleNames::Win32u, "NtGdiFillPath");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiFillPath(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiFillPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiFillRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10C1, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param hrgn [in] Source type `HRGN`.
/// @param hbr [in] Source type `HBRUSH`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiFillRgn` (0x1DF1A0), ordinal 469, source `sdk_header:wingdi.h(FillRgn)`.
using TFnNtGdiFillRgn = WinBool(CBNT_NTAPI*)(HDC hdc, HRGN hrgn, HBRUSH hbr);
/// @brief Dynamically resolves `NtGdiFillRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFillRgn, NativeError> ResolveNtGdiFillRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFillRgn>(s_cache, ModuleNames::Win32u, "NtGdiFillRgn");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiFillRgn(HDC hdc, HRGN hrgn, HBRUSH hbr) noexcept
{
    const auto fn = ResolveNtGdiFillRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, hrgn, hbr);
}

/// @brief Win32k/DXGK system call `NtGdiFlattenPath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12AF, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiFlattenPath` (0x1615C0), ordinal 470, source `sdk_header:wingdi.h(FlattenPath)`.
using TFnNtGdiFlattenPath = WinBool(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiFlattenPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFlattenPath, NativeError> ResolveNtGdiFlattenPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFlattenPath>(s_cache, ModuleNames::Win32u, "NtGdiFlattenPath");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiFlattenPath(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiFlattenPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiFlush` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1010, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiFlush` (0x1139D0), ordinal 471, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiFlush = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGdiFlush` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFlush, NativeError> ResolveNtGdiFlush() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFlush>(s_cache, ModuleNames::Win32u, "NtGdiFlush");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiFlush() noexcept
{
    const auto fn = ResolveNtGdiFlush();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtGdiFontIsLinked` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12B0, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiFontIsLinked` (0x188410), ordinal 472, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiFontIsLinked = ULongPtr(CBNT_NTAPI*)(HDC dcHandle);
/// @brief Dynamically resolves `NtGdiFontIsLinked` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFontIsLinked, NativeError> ResolveNtGdiFontIsLinked() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFontIsLinked>(s_cache, ModuleNames::Win32u, "NtGdiFontIsLinked");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiFontIsLinked(HDC dcHandle) noexcept
{
    const auto fn = ResolveNtGdiFontIsLinked();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle);
}

/// @brief Win32k/DXGK system call `NtGdiForceUFIMapping` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12B1, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiForceUFIMapping` (0x20DE20), ordinal 473, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiForceUFIMapping = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, const void* inputBuffer);
/// @brief Dynamically resolves `NtGdiForceUFIMapping` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiForceUFIMapping, NativeError> ResolveNtGdiForceUFIMapping() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiForceUFIMapping>(s_cache, ModuleNames::Win32u, "NtGdiForceUFIMapping");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiForceUFIMapping(HDC dcHandle, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtGdiForceUFIMapping();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiFrameRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12B2, `sa=1`).
/// @param hdc [in] Source type `HDC`.
/// @param hrgn [in] Source type `HRGN`.
/// @param hbr [in] Source type `HBRUSH`.
/// @param w [in] Source type `int`.
/// @param h [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiFrameRgn` (0x1DE780), ordinal 474, source `sdk_header:wingdi.h(FrameRgn)`.
using TFnNtGdiFrameRgn = WinBool(CBNT_NTAPI*)(HDC hdc, HRGN hrgn, HBRUSH hbr, std::int32_t w, std::int32_t h);
/// @brief Dynamically resolves `NtGdiFrameRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFrameRgn, NativeError> ResolveNtGdiFrameRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFrameRgn>(s_cache, ModuleNames::Win32u, "NtGdiFrameRgn");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiFrameRgn(HDC hdc, HRGN hrgn, HBRUSH hbr, std::int32_t w, std::int32_t h) noexcept
{
    const auto fn = ResolveNtGdiFrameRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, hrgn, hbr, w, h);
}

/// @brief Win32k/DXGK system call `NtGdiFullscreenControl` (manual-audited, Build 10.0.26340.10032 ref SSN 0x12B3, `sa=1`).
/// @param controlCode [in] Source type `ULONG`.
/// @param inputBuffer [in,optional] Source type `PVOID`.
/// @param inputBufferLength [in] Source type `ULONG`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @param outputBufferLength [in,out,optional] Source type `PULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kfull.sys!NtGdiFullscreenControl` (0x2A2350), ordinal 475, source `manual_kernel_audit`.
using TFnNtGdiFullscreenControl = NtStatus(CBNT_NTAPI*)(
    std::uint32_t controlCode,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t* outputBufferLength);
/// @brief Dynamically resolves `NtGdiFullscreenControl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiFullscreenControl, NativeError> ResolveNtGdiFullscreenControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiFullscreenControl>(s_cache, ModuleNames::Win32u, "NtGdiFullscreenControl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiFullscreenControl(
    std::uint32_t controlCode,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t* outputBufferLength) noexcept
{
    const auto fn = ResolveNtGdiFullscreenControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(controlCode, inputBuffer, inputBufferLength, outputBuffer, outputBufferLength);
}

/// @brief Win32k/DXGK system call `NtGdiGetAndSetDCDword` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1061, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param operationClass [in] Source type `ULONG`.
/// @param mode [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetAndSetDCDword` (0x1AD640), ordinal 476, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetAndSetDCDword = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    std::uint32_t operationClass,
    ULongPtr mode,
    void* outputPointer);
/// @brief Dynamically resolves `NtGdiGetAndSetDCDword` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetAndSetDCDword, NativeError> ResolveNtGdiGetAndSetDCDword() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetAndSetDCDword>(s_cache, ModuleNames::Win32u, "NtGdiGetAndSetDCDword");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetAndSetDCDword(
    HDC dcHandle,
    std::uint32_t operationClass,
    ULongPtr mode,
    void* outputPointer) noexcept
{
    const auto fn = ResolveNtGdiGetAndSetDCDword();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, operationClass, mode, outputPointer);
}

/// @brief Win32k/DXGK system call `NtGdiGetAppClipBox` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x103E, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param rect [in,out] Source type `RECT*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetAppClipBox` (0x93C90), ordinal 477, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetAppClipBox = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, RECT* rect);
/// @brief Dynamically resolves `NtGdiGetAppClipBox` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetAppClipBox, NativeError> ResolveNtGdiGetAppClipBox() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetAppClipBox>(s_cache, ModuleNames::Win32u, "NtGdiGetAppClipBox");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetAppClipBox(HDC dcHandle, RECT* rect) noexcept
{
    const auto fn = ResolveNtGdiGetAppClipBox();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, rect);
}

/// @brief Win32k/DXGK system call `NtGdiGetBitmapBits` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10CB, `sa=0`).
/// @param hbit [in] Source type `HBITMAP`.
/// @param cb [in] Source type `LONG`.
/// @param bits [in,optional] Source type `LPVOID`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetBitmapBits` (0x45260), ordinal 478, source `sdk_header:wingdi.h(GetBitmapBits)`.
using TFnNtGdiGetBitmapBits = std::int32_t(CBNT_NTAPI*)(HBITMAP hbit, std::int32_t cb, void* bits);
/// @brief Dynamically resolves `NtGdiGetBitmapBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetBitmapBits, NativeError> ResolveNtGdiGetBitmapBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetBitmapBits>(s_cache, ModuleNames::Win32u, "NtGdiGetBitmapBits");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiGetBitmapBits(HBITMAP hbit, std::int32_t cb, void* bits) noexcept
{
    const auto fn = ResolveNtGdiGetBitmapBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hbit, cb, bits);
}

/// @brief Win32k/DXGK system call `NtGdiGetBitmapDimension` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10E8, `sa=0`).
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetBitmapDimension` (0x1DA7C0), ordinal 479, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetBitmapDimension = ULongPtr(CBNT_NTAPI*)(void* outputBuffer, void* outputBuffer2);
/// @brief Dynamically resolves `NtGdiGetBitmapDimension` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetBitmapDimension, NativeError> ResolveNtGdiGetBitmapDimension() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetBitmapDimension>(s_cache, ModuleNames::Win32u, "NtGdiGetBitmapDimension");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetBitmapDimension(void* outputBuffer, void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtGdiGetBitmapDimension();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtGdiGetBitmapDpiScaleValue` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12B4, `sa=0`).
/// @param objHandle [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetBitmapDpiScaleValue` (0x357960), ordinal 480, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetBitmapDpiScaleValue = ULongPtr(CBNT_NTAPI*)(NtHandle objHandle);
/// @brief Dynamically resolves `NtGdiGetBitmapDpiScaleValue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetBitmapDpiScaleValue, NativeError> ResolveNtGdiGetBitmapDpiScaleValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetBitmapDpiScaleValue>(s_cache, ModuleNames::Win32u, "NtGdiGetBitmapDpiScaleValue");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetBitmapDpiScaleValue(NtHandle objHandle) noexcept
{
    const auto fn = ResolveNtGdiGetBitmapDpiScaleValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objHandle);
}

/// @brief Win32k/DXGK system call `NtGdiGetBoundsRect` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12B5, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param rect [in] Source type `LPRECT`.
/// @param flags [in] Source type `UINT`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetBoundsRect` (0x93BD0), ordinal 481, source `sdk_header:wingdi.h(GetBoundsRect)`.
using TFnNtGdiGetBoundsRect = std::uint32_t(CBNT_NTAPI*)(HDC hdc, RECT* rect, std::uint32_t flags);
/// @brief Dynamically resolves `NtGdiGetBoundsRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetBoundsRect, NativeError> ResolveNtGdiGetBoundsRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetBoundsRect>(s_cache, ModuleNames::Win32u, "NtGdiGetBoundsRect");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiGetBoundsRect(HDC hdc, RECT* rect, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtGdiGetBoundsRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, rect, flags);
}

/// @brief Win32k/DXGK system call `NtGdiGetCOPPCompatibleOPMInformation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12B6, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param source [in] Source type `const void*`.
/// @param destination [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiGetCOPPCompatibleOPMInformation` (0x1E3D50), ordinal 482, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiGetCOPPCompatibleOPMInformation = ULongPtr(CBNT_NTAPI*)(ULongPtr parameter, const void* source, void* destination);
/// @brief Dynamically resolves `NtGdiGetCOPPCompatibleOPMInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetCOPPCompatibleOPMInformation, NativeError> ResolveNtGdiGetCOPPCompatibleOPMInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetCOPPCompatibleOPMInformation>(s_cache, ModuleNames::Win32u, "NtGdiGetCOPPCompatibleOPMInformation");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetCOPPCompatibleOPMInformation(ULongPtr parameter, const void* source, void* destination) noexcept
{
    const auto fn = ResolveNtGdiGetCOPPCompatibleOPMInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, source, destination);
}

/// @brief Win32k/DXGK system call `NtGdiGetCertificate` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12B7, `sa=0`).
/// @param string1 [in] Source type `PCUNICODE_STRING`.
/// @param optionValue [in] Source type `ULONG`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @param outputBufferLength [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiGetCertificate` (0x1E3EA0), ordinal 483, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiGetCertificate = ULongPtr(CBNT_NTAPI*)(
    const UnicodeString* string1,
    std::uint32_t optionValue,
    void* outputBuffer,
    ULongPtr outputBufferLength);
/// @brief Dynamically resolves `NtGdiGetCertificate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetCertificate, NativeError> ResolveNtGdiGetCertificate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetCertificate>(s_cache, ModuleNames::Win32u, "NtGdiGetCertificate");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetCertificate(
    const UnicodeString* string1,
    std::uint32_t optionValue,
    void* outputBuffer,
    ULongPtr outputBufferLength) noexcept
{
    const auto fn = ResolveNtGdiGetCertificate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, optionValue, outputBuffer, outputBufferLength);
}

/// @brief Win32k/DXGK system call `NtGdiGetCertificateByHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12B8, `sa=0`).
/// @param string1 [in,out] Source type `PCUNICODE_STRING`.
/// @param dxgkmdtCertificateType [in] Source type `ULONG`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @param outputBufferLength [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiGetCertificateByHandle` (0x744F0), ordinal 484, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiGetCertificateByHandle = ULongPtr(CBNT_NTAPI*)(
    const UnicodeString* string1,
    std::uint32_t dxgkmdtCertificateType,
    void* outputBuffer,
    ULongPtr outputBufferLength);
/// @brief Dynamically resolves `NtGdiGetCertificateByHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetCertificateByHandle, NativeError> ResolveNtGdiGetCertificateByHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetCertificateByHandle>(s_cache, ModuleNames::Win32u, "NtGdiGetCertificateByHandle");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetCertificateByHandle(
    const UnicodeString* string1,
    std::uint32_t dxgkmdtCertificateType,
    void* outputBuffer,
    ULongPtr outputBufferLength) noexcept
{
    const auto fn = ResolveNtGdiGetCertificateByHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, dxgkmdtCertificateType, outputBuffer, outputBufferLength);
}

/// @brief Win32k/DXGK system call `NtGdiGetCertificateSize` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12B9, `sa=0`).
/// @param string1 [in] Source type `PCUNICODE_STRING`.
/// @param optionValue [in] Source type `ULONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiGetCertificateSize` (0x1E3FF0), ordinal 485, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiGetCertificateSize = ULongPtr(CBNT_NTAPI*)(
    const UnicodeString* string1,
    std::uint32_t optionValue,
    void* outputBuffer);
/// @brief Dynamically resolves `NtGdiGetCertificateSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetCertificateSize, NativeError> ResolveNtGdiGetCertificateSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetCertificateSize>(s_cache, ModuleNames::Win32u, "NtGdiGetCertificateSize");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetCertificateSize(
    const UnicodeString* string1,
    std::uint32_t optionValue,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiGetCertificateSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, optionValue, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiGetCertificateSizeByHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12BA, `sa=0`).
/// @param string1 [in,out] Source type `PCUNICODE_STRING`.
/// @param dxgkmdtCertificateType [in] Source type `ULONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiGetCertificateSizeByHandle` (0x758A0), ordinal 486, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiGetCertificateSizeByHandle = ULongPtr(CBNT_NTAPI*)(
    const UnicodeString* string1,
    std::uint32_t dxgkmdtCertificateType,
    void* outputBuffer);
/// @brief Dynamically resolves `NtGdiGetCertificateSizeByHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetCertificateSizeByHandle, NativeError> ResolveNtGdiGetCertificateSizeByHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetCertificateSizeByHandle>(s_cache, ModuleNames::Win32u, "NtGdiGetCertificateSizeByHandle");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetCertificateSizeByHandle(
    const UnicodeString* string1,
    std::uint32_t dxgkmdtCertificateType,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiGetCertificateSizeByHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, dxgkmdtCertificateType, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiGetCharABCWidthsW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12BB, `sa=2`).
/// @param dcHandle [in] Source type `HDC`.
/// @param giFirst [in] Source type `ULONG`.
/// @param length [in] Source type `SIZE_T`.
/// @param source [in,optional] Source type `const void*`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param destination [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetCharABCWidthsW` (0x187EC0), ordinal 487, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetCharABCWidthsW = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    std::uint32_t giFirst,
    SizeT length,
    const void* source,
    ULongPtr parameter,
    void* destination);
/// @brief Dynamically resolves `NtGdiGetCharABCWidthsW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetCharABCWidthsW, NativeError> ResolveNtGdiGetCharABCWidthsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetCharABCWidthsW>(s_cache, ModuleNames::Win32u, "NtGdiGetCharABCWidthsW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetCharABCWidthsW(
    HDC dcHandle,
    std::uint32_t giFirst,
    SizeT length,
    const void* source,
    ULongPtr parameter,
    void* destination) noexcept
{
    const auto fn = ResolveNtGdiGetCharABCWidthsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, giFirst, length, source, parameter, destination);
}

/// @brief Win32k/DXGK system call `NtGdiGetCharSet` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1007, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetCharSet` (0x1153F0), ordinal 488, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetCharSet = ULongPtr(CBNT_NTAPI*)(HDC dcHandle);
/// @brief Dynamically resolves `NtGdiGetCharSet` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetCharSet, NativeError> ResolveNtGdiGetCharSet() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetCharSet>(s_cache, ModuleNames::Win32u, "NtGdiGetCharSet");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetCharSet(HDC dcHandle) noexcept
{
    const auto fn = ResolveNtGdiGetCharSet();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle);
}

/// @brief Win32k/DXGK system call `NtGdiGetCharWidthInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10BA, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param outputValue64 [out] Source type `PULONG64`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetCharWidthInfo` (0x357980), ordinal 489, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetCharWidthInfo = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, std::uint64_t* outputValue64);
/// @brief Dynamically resolves `NtGdiGetCharWidthInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetCharWidthInfo, NativeError> ResolveNtGdiGetCharWidthInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetCharWidthInfo>(s_cache, ModuleNames::Win32u, "NtGdiGetCharWidthInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetCharWidthInfo(HDC dcHandle, std::uint64_t* outputValue64) noexcept
{
    const auto fn = ResolveNtGdiGetCharWidthInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, outputValue64);
}

/// @brief Win32k/DXGK system call `NtGdiGetCharWidthW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10B5, `sa=2`).
/// @param dcHandle [in] Source type `HDC`.
/// @param giFirst [in] Source type `ULONG`.
/// @param length [in] Source type `SIZE_T`.
/// @param source [in,optional] Source type `const void*`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param destination [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetCharWidthW` (0x187C40), ordinal 490, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetCharWidthW = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    std::uint32_t giFirst,
    SizeT length,
    const void* source,
    ULongPtr parameter,
    void* destination);
/// @brief Dynamically resolves `NtGdiGetCharWidthW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetCharWidthW, NativeError> ResolveNtGdiGetCharWidthW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetCharWidthW>(s_cache, ModuleNames::Win32u, "NtGdiGetCharWidthW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetCharWidthW(
    HDC dcHandle,
    std::uint32_t giFirst,
    SizeT length,
    const void* source,
    ULongPtr parameter,
    void* destination) noexcept
{
    const auto fn = ResolveNtGdiGetCharWidthW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, giFirst, length, source, parameter, destination);
}

/// @brief Win32k/DXGK system call `NtGdiGetCharacterPlacementW` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12BC, `sa=2`).
/// @param hdc [in] Source type `HDC`.
/// @param string [in] Source type `LPCWSTR`.
/// @param count [in] Source type `int`.
/// @param mexExtent [in] Source type `int`.
/// @param results [out,optional] Source type `LPGCP_RESULTSW`.
/// @param flags [in] Source type `DWORD`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetCharacterPlacementW` (0x357A70), ordinal 491, source `sdk_header:wingdi.h(GetCharacterPlacementW)`.
using TFnNtGdiGetCharacterPlacementW = std::uint32_t(CBNT_NTAPI*)(
    HDC hdc,
    const wchar_t* string,
    std::int32_t count,
    std::int32_t mexExtent,
    void* results,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtGdiGetCharacterPlacementW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetCharacterPlacementW, NativeError> ResolveNtGdiGetCharacterPlacementW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetCharacterPlacementW>(s_cache, ModuleNames::Win32u, "NtGdiGetCharacterPlacementW");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiGetCharacterPlacementW(
    HDC hdc,
    const wchar_t* string,
    std::int32_t count,
    std::int32_t mexExtent,
    void* results,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtGdiGetCharacterPlacementW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, string, count, mexExtent, results, flags);
}

/// @brief Win32k/DXGK system call `NtGdiGetColorAdjustment` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12BD, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param colorAdjustment [in] Source type `LPCOLORADJUSTMENT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetColorAdjustment` (0x2128C0), ordinal 492, source `sdk_header:wingdi.h(GetColorAdjustment)`.
using TFnNtGdiGetColorAdjustment = WinBool(CBNT_NTAPI*)(HDC hdc, const void* colorAdjustment);
/// @brief Dynamically resolves `NtGdiGetColorAdjustment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetColorAdjustment, NativeError> ResolveNtGdiGetColorAdjustment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetColorAdjustment>(s_cache, ModuleNames::Win32u, "NtGdiGetColorAdjustment");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiGetColorAdjustment(HDC hdc, const void* colorAdjustment) noexcept
{
    const auto fn = ResolveNtGdiGetColorAdjustment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, colorAdjustment);
}

/// @brief Win32k/DXGK system call `NtGdiGetColorSpaceforBitmap` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12BE, `sa=0`).
/// @param objHandle [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetColorSpaceforBitmap` (0x32E6E0), ordinal 493, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetColorSpaceforBitmap = ULongPtr(CBNT_NTAPI*)(NtHandle objHandle);
/// @brief Dynamically resolves `NtGdiGetColorSpaceforBitmap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetColorSpaceforBitmap, NativeError> ResolveNtGdiGetColorSpaceforBitmap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetColorSpaceforBitmap>(s_cache, ModuleNames::Win32u, "NtGdiGetColorSpaceforBitmap");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetColorSpaceforBitmap(NtHandle objHandle) noexcept
{
    const auto fn = ResolveNtGdiGetColorSpaceforBitmap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objHandle);
}

/// @brief Win32k/DXGK system call `NtGdiGetCurrentDpiInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12BF, `sa=0`).
/// @param currentDpiInfoContext [in] Source type `ULONG_PTR`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiGetCurrentDpiInfo` (0xB7EC0), ordinal 494, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiGetCurrentDpiInfo = ULongPtr(CBNT_NTAPI*)(ULongPtr currentDpiInfoContext, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiGetCurrentDpiInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetCurrentDpiInfo, NativeError> ResolveNtGdiGetCurrentDpiInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetCurrentDpiInfo>(s_cache, ModuleNames::Win32u, "NtGdiGetCurrentDpiInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetCurrentDpiInfo(ULongPtr currentDpiInfoContext, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiGetCurrentDpiInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(currentDpiInfoContext, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiGetDCDpiScaleValue` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12C0, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetDCDpiScaleValue` (0x283ED0), ordinal 495, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetDCDpiScaleValue = ULongPtr(CBNT_NTAPI*)(HDC dcHandle);
/// @brief Dynamically resolves `NtGdiGetDCDpiScaleValue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetDCDpiScaleValue, NativeError> ResolveNtGdiGetDCDpiScaleValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetDCDpiScaleValue>(s_cache, ModuleNames::Win32u, "NtGdiGetDCDpiScaleValue");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetDCDpiScaleValue(HDC dcHandle) noexcept
{
    const auto fn = ResolveNtGdiGetDCDpiScaleValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle);
}

/// @brief Win32k/DXGK system call `NtGdiGetDCDword` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x103A, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetDCDword` (0x94020), ordinal 496, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetDCDword = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, ULongPtr enabled, void* outputPointer);
/// @brief Dynamically resolves `NtGdiGetDCDword` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetDCDword, NativeError> ResolveNtGdiGetDCDword() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetDCDword>(s_cache, ModuleNames::Win32u, "NtGdiGetDCDword");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetDCDword(HDC dcHandle, ULongPtr enabled, void* outputPointer) noexcept
{
    const auto fn = ResolveNtGdiGetDCDword();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, enabled, outputPointer);
}

/// @brief Win32k/DXGK system call `NtGdiGetDCObject` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1030, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param type [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetDCObject` (0x1818E0), ordinal 497, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetDCObject = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, std::uint32_t type);
/// @brief Dynamically resolves `NtGdiGetDCObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetDCObject, NativeError> ResolveNtGdiGetDCObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetDCObject>(s_cache, ModuleNames::Win32u, "NtGdiGetDCObject");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetDCObject(HDC dcHandle, std::uint32_t type) noexcept
{
    const auto fn = ResolveNtGdiGetDCObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, type);
}

/// @brief Win32k/DXGK system call `NtGdiGetDCPoint` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x106C, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param x [in] Source type `ULONG`.
/// @param size [in] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetDCPoint` (0x1A7110), ordinal 498, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetDCPoint = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, std::uint32_t x, void* size);
/// @brief Dynamically resolves `NtGdiGetDCPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetDCPoint, NativeError> ResolveNtGdiGetDCPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetDCPoint>(s_cache, ModuleNames::Win32u, "NtGdiGetDCPoint");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetDCPoint(HDC dcHandle, std::uint32_t x, void* size) noexcept
{
    const auto fn = ResolveNtGdiGetDCPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, x, size);
}

/// @brief Win32k/DXGK system call `NtGdiGetDCforBitmap` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1093, `sa=0`).
/// @param bitmapHandle [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetDCforBitmap` (0x1A9F20), ordinal 499, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetDCforBitmap = ULongPtr(CBNT_NTAPI*)(NtHandle bitmapHandle);
/// @brief Dynamically resolves `NtGdiGetDCforBitmap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetDCforBitmap, NativeError> ResolveNtGdiGetDCforBitmap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetDCforBitmap>(s_cache, ModuleNames::Win32u, "NtGdiGetDCforBitmap");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetDCforBitmap(NtHandle bitmapHandle) noexcept
{
    const auto fn = ResolveNtGdiGetDCforBitmap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitmapHandle);
}

/// @brief Win32k/DXGK system call `NtGdiGetDIBitsInternal` (manual-audited, Build 10.0.26340.10032 ref SSN 0x107D, `sa=5`).
/// @param hdc [in] Source type `HDC`.
/// @param hbm [in] Source type `HBITMAP`.
/// @param startScan [in] Source type `ULONG`.
/// @param scans [in] Source type `ULONG`.
/// @param bits [out,optional] Source type `PVOID`.
/// @param bmi [in,out] Source type `PVOID`.
/// @param usage [in] Source type `ULONG`.
/// @param maxBits [in] Source type `ULONG`.
/// @param maxInfo [in] Source type `ULONG`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetDIBitsInternal` (0x48470), ordinal 500, source `manual_kernel_audit`.
using TFnNtGdiGetDIBitsInternal = std::int32_t(CBNT_NTAPI*)(
    HDC hdc,
    HBITMAP hbm,
    std::uint32_t startScan,
    std::uint32_t scans,
    void* bits,
    void* bmi,
    std::uint32_t usage,
    std::uint32_t maxBits,
    std::uint32_t maxInfo);
/// @brief Dynamically resolves `NtGdiGetDIBitsInternal` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetDIBitsInternal, NativeError> ResolveNtGdiGetDIBitsInternal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetDIBitsInternal>(s_cache, ModuleNames::Win32u, "NtGdiGetDIBitsInternal");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiGetDIBitsInternal(
    HDC hdc,
    HBITMAP hbm,
    std::uint32_t startScan,
    std::uint32_t scans,
    void* bits,
    void* bmi,
    std::uint32_t usage,
    std::uint32_t maxBits,
    std::uint32_t maxInfo) noexcept
{
    const auto fn = ResolveNtGdiGetDIBitsInternal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, hbm, startScan, scans, bits, bmi, usage, maxBits, maxInfo);
}

/// @brief Win32k/DXGK system call `NtGdiGetDeviceCaps` (manual-audited, Build 10.0.26340.10032 ref SSN 0x12C1, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param index [in] Source type `INT`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kbase.sys!NtGdiGetDeviceCaps` (0x4DD40), ordinal 501, source `manual_kernel_audit`.
using TFnNtGdiGetDeviceCaps = std::int32_t(CBNT_NTAPI*)(HDC hdc, std::int32_t index);
/// @brief Dynamically resolves `NtGdiGetDeviceCaps` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetDeviceCaps, NativeError> ResolveNtGdiGetDeviceCaps() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetDeviceCaps>(s_cache, ModuleNames::Win32u, "NtGdiGetDeviceCaps");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiGetDeviceCaps(HDC hdc, std::int32_t index) noexcept
{
    const auto fn = ResolveNtGdiGetDeviceCaps();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, index);
}

/// @brief Win32k/DXGK system call `NtGdiGetDeviceCapsAll` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12C2, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param devcaps [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiGetDeviceCapsAll` (0x10F740), ordinal 502, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiGetDeviceCapsAll = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, void* devcaps);
/// @brief Dynamically resolves `NtGdiGetDeviceCapsAll` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetDeviceCapsAll, NativeError> ResolveNtGdiGetDeviceCapsAll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetDeviceCapsAll>(s_cache, ModuleNames::Win32u, "NtGdiGetDeviceCapsAll");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetDeviceCapsAll(HDC dcHandle, void* devcaps) noexcept
{
    const auto fn = ResolveNtGdiGetDeviceCapsAll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, devcaps);
}

/// @brief Win32k/DXGK system call `NtGdiGetDeviceWidth` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12C3, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetDeviceWidth` (0x1C4FA0), ordinal 503, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetDeviceWidth = ULongPtr(CBNT_NTAPI*)(HDC dcHandle);
/// @brief Dynamically resolves `NtGdiGetDeviceWidth` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetDeviceWidth, NativeError> ResolveNtGdiGetDeviceWidth() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetDeviceWidth>(s_cache, ModuleNames::Win32u, "NtGdiGetDeviceWidth");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetDeviceWidth(HDC dcHandle) noexcept
{
    const auto fn = ResolveNtGdiGetDeviceWidth();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle);
}

/// @brief Win32k/DXGK system call `NtGdiGetDhpdev` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12C4, `sa=0`).
/// @param deviceHandle [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetDhpdev` (0x35DDF0), ordinal 504, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetDhpdev = ULongPtr(CBNT_NTAPI*)(NtHandle deviceHandle);
/// @brief Dynamically resolves `NtGdiGetDhpdev` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetDhpdev, NativeError> ResolveNtGdiGetDhpdev() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetDhpdev>(s_cache, ModuleNames::Win32u, "NtGdiGetDhpdev");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetDhpdev(NtHandle deviceHandle) noexcept
{
    const auto fn = ResolveNtGdiGetDhpdev();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(deviceHandle);
}

/// @brief Win32k/DXGK system call `NtGdiGetETM` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12C5, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetETM` (0x32E830), ordinal 505, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetETM = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiGetETM` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetETM, NativeError> ResolveNtGdiGetETM() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetETM>(s_cache, ModuleNames::Win32u, "NtGdiGetETM");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetETM(HDC dcHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiGetETM();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiGetEmbUFI` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12C6, `sa=3`).
/// @param dcHandle [in] Source type `HDC`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @param outputPointer3 [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetEmbUFI` (0x3580E0), ordinal 506, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetEmbUFI = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    void* outputBuffer,
    void* destination,
    ULongPtr parameter,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3);
/// @brief Dynamically resolves `NtGdiGetEmbUFI` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetEmbUFI, NativeError> ResolveNtGdiGetEmbUFI() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetEmbUFI>(s_cache, ModuleNames::Win32u, "NtGdiGetEmbUFI");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetEmbUFI(
    HDC dcHandle,
    void* outputBuffer,
    void* destination,
    ULongPtr parameter,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3) noexcept
{
    const auto fn = ResolveNtGdiGetEmbUFI();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, outputBuffer, destination, parameter, outputPointer, outputPointer2, outputPointer3);
}

/// @brief Win32k/DXGK system call `NtGdiGetEmbedFonts` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12C7, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetEmbedFonts` (0x358310), ordinal 507, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetEmbedFonts = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGdiGetEmbedFonts` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetEmbedFonts, NativeError> ResolveNtGdiGetEmbedFonts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetEmbedFonts>(s_cache, ModuleNames::Win32u, "NtGdiGetEmbedFonts");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetEmbedFonts() noexcept
{
    const auto fn = ResolveNtGdiGetEmbedFonts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtGdiGetEntry` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12C8, `sa=0`).
/// @param entryFromIndex [in] Source type `ULONG`.
/// @param outputStruct [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiGetEntry` (0x29E80), ordinal 508, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiGetEntry = ULongPtr(CBNT_NTAPI*)(std::uint32_t entryFromIndex, void* outputStruct);
/// @brief Dynamically resolves `NtGdiGetEntry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetEntry, NativeError> ResolveNtGdiGetEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetEntry>(s_cache, ModuleNames::Win32u, "NtGdiGetEntry");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetEntry(std::uint32_t entryFromIndex, void* outputStruct) noexcept
{
    const auto fn = ResolveNtGdiGetEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(entryFromIndex, outputStruct);
}

/// @brief Win32k/DXGK system call `NtGdiGetEudcTimeStampEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12C9, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @param optionValue2 [in] Source type `ULONG`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetEudcTimeStampEx` (0x32ACE0), ordinal 509, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetEudcTimeStampEx = ULongPtr(CBNT_NTAPI*)(std::uint32_t optionValue, std::uint32_t optionValue2, ULongPtr enabled);
/// @brief Dynamically resolves `NtGdiGetEudcTimeStampEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetEudcTimeStampEx, NativeError> ResolveNtGdiGetEudcTimeStampEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetEudcTimeStampEx>(s_cache, ModuleNames::Win32u, "NtGdiGetEudcTimeStampEx");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetEudcTimeStampEx(std::uint32_t optionValue, std::uint32_t optionValue2, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtGdiGetEudcTimeStampEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue, optionValue2, enabled);
}

/// @brief Win32k/DXGK system call `NtGdiGetFontData` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10C4, `sa=1`).
/// @param hdc [in] Source type `HDC`.
/// @param table [in] Source type `DWORD`.
/// @param offset [in] Source type `DWORD`.
/// @param buffer [in] Source type `PVOID`.
/// @param buffer2 [in] Source type `DWORD`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetFontData` (0x184B30), ordinal 510, source `sdk_header:wingdi.h(GetFontData)`.
using TFnNtGdiGetFontData = std::uint32_t(CBNT_NTAPI*)(
    HDC hdc,
    std::uint32_t table,
    std::uint32_t offset,
    void* buffer,
    std::uint32_t buffer2);
/// @brief Dynamically resolves `NtGdiGetFontData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetFontData, NativeError> ResolveNtGdiGetFontData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetFontData>(s_cache, ModuleNames::Win32u, "NtGdiGetFontData");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiGetFontData(
    HDC hdc,
    std::uint32_t table,
    std::uint32_t offset,
    void* buffer,
    std::uint32_t buffer2) noexcept
{
    const auto fn = ResolveNtGdiGetFontData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, table, offset, buffer, buffer2);
}

/// @brief Win32k/DXGK system call `NtGdiGetFontFileData` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12CA, `sa=1`).
/// @param value [in] Source type `ULONG`.
/// @param optionValue [in] Source type `ULONG`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetFontFileData` (0x1C3D80), ordinal 511, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetFontFileData = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t value,
    std::uint32_t optionValue,
    const void* inputBuffer,
    void* outputBuffer,
    ULongPtr length);
/// @brief Dynamically resolves `NtGdiGetFontFileData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetFontFileData, NativeError> ResolveNtGdiGetFontFileData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetFontFileData>(s_cache, ModuleNames::Win32u, "NtGdiGetFontFileData");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetFontFileData(
    std::uint32_t value,
    std::uint32_t optionValue,
    const void* inputBuffer,
    void* outputBuffer,
    ULongPtr length) noexcept
{
    const auto fn = ResolveNtGdiGetFontFileData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, optionValue, inputBuffer, outputBuffer, length);
}

/// @brief Win32k/DXGK system call `NtGdiGetFontFileInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12CB, `sa=1`).
/// @param value [in] Source type `ULONG`.
/// @param optionValue [in] Source type `ULONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param outputBuffer2 [in,out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetFontFileInfo` (0x74450), ordinal 512, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetFontFileInfo = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t value,
    std::uint32_t optionValue,
    void* outputBuffer,
    ULongPtr length,
    void* outputBuffer2);
/// @brief Dynamically resolves `NtGdiGetFontFileInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetFontFileInfo, NativeError> ResolveNtGdiGetFontFileInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetFontFileInfo>(s_cache, ModuleNames::Win32u, "NtGdiGetFontFileInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetFontFileInfo(
    std::uint32_t value,
    std::uint32_t optionValue,
    void* outputBuffer,
    ULongPtr length,
    void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtGdiGetFontFileInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, optionValue, outputBuffer, length, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtGdiGetFontResourceInfoInternalW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12CC, `sa=3`).
/// @param string [in] Source type `PCWSTR`.
/// @param length [in] Source type `SIZE_T`.
/// @param value [in] Source type `ULONG`.
/// @param length2 [in,optional] Source type `SIZE_T`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @param value2 [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetFontResourceInfoInternalW` (0x358360), ordinal 513, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetFontResourceInfoInternalW = ULongPtr(CBNT_NTAPI*)(
    const wchar_t* string,
    SizeT length,
    std::uint32_t value,
    SizeT length2,
    void* outputPointer,
    void* destination,
    std::uint32_t value2);
/// @brief Dynamically resolves `NtGdiGetFontResourceInfoInternalW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetFontResourceInfoInternalW, NativeError> ResolveNtGdiGetFontResourceInfoInternalW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetFontResourceInfoInternalW>(s_cache, ModuleNames::Win32u, "NtGdiGetFontResourceInfoInternalW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetFontResourceInfoInternalW(
    const wchar_t* string,
    SizeT length,
    std::uint32_t value,
    SizeT length2,
    void* outputPointer,
    void* destination,
    std::uint32_t value2) noexcept
{
    const auto fn = ResolveNtGdiGetFontResourceInfoInternalW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, length, value, length2, outputPointer, destination, value2);
}

/// @brief Win32k/DXGK system call `NtGdiGetFontUnicodeRanges` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12CD, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param glyphSet [in] Source type `LPGLYPHSET`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetFontUnicodeRanges` (0x3585A0), ordinal 514, source `sdk_header:wingdi.h(GetFontUnicodeRanges)`.
using TFnNtGdiGetFontUnicodeRanges = std::uint32_t(CBNT_NTAPI*)(HDC hdc, void* glyphSet);
/// @brief Dynamically resolves `NtGdiGetFontUnicodeRanges` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetFontUnicodeRanges, NativeError> ResolveNtGdiGetFontUnicodeRanges() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetFontUnicodeRanges>(s_cache, ModuleNames::Win32u, "NtGdiGetFontUnicodeRanges");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiGetFontUnicodeRanges(HDC hdc, void* glyphSet) noexcept
{
    const auto fn = ResolveNtGdiGetFontUnicodeRanges();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, glyphSet);
}

/// @brief Win32k/DXGK system call `NtGdiGetGlyphIndicesW` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12CE, `sa=1`).
/// @param hdc [in] Source type `HDC`.
/// @param str [in] Source type `LPCWSTR`.
/// @param c [in] Source type `int`.
/// @param pgi [in] Source type `LPWORD`.
/// @param fl [in] Source type `DWORD`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetGlyphIndicesW` (0x1A4F30), ordinal 515, source `sdk_header:wingdi.h(GetGlyphIndicesW)`.
using TFnNtGdiGetGlyphIndicesW = std::uint32_t(CBNT_NTAPI*)(
    HDC hdc,
    const wchar_t* str,
    std::int32_t c,
    std::uint16_t* pgi,
    std::uint32_t fl);
/// @brief Dynamically resolves `NtGdiGetGlyphIndicesW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetGlyphIndicesW, NativeError> ResolveNtGdiGetGlyphIndicesW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetGlyphIndicesW>(s_cache, ModuleNames::Win32u, "NtGdiGetGlyphIndicesW");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiGetGlyphIndicesW(
    HDC hdc,
    const wchar_t* str,
    std::int32_t c,
    std::uint16_t* pgi,
    std::uint32_t fl) noexcept
{
    const auto fn = ResolveNtGdiGetGlyphIndicesW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, str, c, pgi, fl);
}

/// @brief Win32k/DXGK system call `NtGdiGetGlyphIndicesWInternal` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12CF, `sa=2`).
/// @param dcHandle [in] Source type `HDC`.
/// @param string [in] Source type `PCWSTR`.
/// @param destination [out] Source type `PVOID`.
/// @param destination2 [out] Source type `PVOID`.
/// @param fl [in] Source type `DWORD`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetGlyphIndicesWInternal` (0x1A4F60), ordinal 516, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetGlyphIndicesWInternal = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    const wchar_t* string,
    void* destination,
    void* destination2,
    std::uint32_t fl,
    ULongPtr parameter);
/// @brief Dynamically resolves `NtGdiGetGlyphIndicesWInternal` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetGlyphIndicesWInternal, NativeError> ResolveNtGdiGetGlyphIndicesWInternal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetGlyphIndicesWInternal>(s_cache, ModuleNames::Win32u, "NtGdiGetGlyphIndicesWInternal");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetGlyphIndicesWInternal(
    HDC dcHandle,
    const wchar_t* string,
    void* destination,
    void* destination2,
    std::uint32_t fl,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtGdiGetGlyphIndicesWInternal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, string, destination, destination2, fl, parameter);
}

/// @brief Win32k/DXGK system call `NtGdiGetGlyphOutline` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12D0, `sa=4`).
/// @param dcHandle [in] Source type `HDC`.
/// @param charValue [in] Source type `ULONG`.
/// @param fuFormat [in] Source type `ULONG`.
/// @param glyphMetrics [in,out] Source type `ULONG_PTR`.
/// @param length [in] Source type `SIZE_T`.
/// @param destination [out] Source type `PVOID`.
/// @param matrix [in] Source type `const void*`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetGlyphOutline` (0x188150), ordinal 517, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetGlyphOutline = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    std::uint32_t charValue,
    std::uint32_t fuFormat,
    ULongPtr glyphMetrics,
    SizeT length,
    void* destination,
    const void* matrix,
    ULongPtr parameter);
/// @brief Dynamically resolves `NtGdiGetGlyphOutline` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetGlyphOutline, NativeError> ResolveNtGdiGetGlyphOutline() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetGlyphOutline>(s_cache, ModuleNames::Win32u, "NtGdiGetGlyphOutline");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetGlyphOutline(
    HDC dcHandle,
    std::uint32_t charValue,
    std::uint32_t fuFormat,
    ULongPtr glyphMetrics,
    SizeT length,
    void* destination,
    const void* matrix,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtGdiGetGlyphOutline();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, charValue, fuFormat, glyphMetrics, length, destination, matrix, parameter);
}

/// @brief Win32k/DXGK system call `NtGdiGetKerningPairs` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12D1, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param pairs [in] Source type `DWORD`.
/// @param kernPair [in,optional] Source type `LPKERNINGPAIR`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetKerningPairs` (0x3586E0), ordinal 518, source `sdk_header:wingdi.h(GetKerningPairsW)`.
using TFnNtGdiGetKerningPairs = std::uint32_t(CBNT_NTAPI*)(HDC hdc, std::uint32_t pairs, void* kernPair);
/// @brief Dynamically resolves `NtGdiGetKerningPairs` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetKerningPairs, NativeError> ResolveNtGdiGetKerningPairs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetKerningPairs>(s_cache, ModuleNames::Win32u, "NtGdiGetKerningPairs");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiGetKerningPairs(HDC hdc, std::uint32_t pairs, void* kernPair) noexcept
{
    const auto fn = ResolveNtGdiGetKerningPairs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, pairs, kernPair);
}

/// @brief Win32k/DXGK system call `NtGdiGetLinkedUFIs` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12D2, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @param outputBufferLength [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetLinkedUFIs` (0x3479B0), ordinal 519, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetLinkedUFIs = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, void* outputBuffer, std::uint32_t outputBufferLength);
/// @brief Dynamically resolves `NtGdiGetLinkedUFIs` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetLinkedUFIs, NativeError> ResolveNtGdiGetLinkedUFIs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetLinkedUFIs>(s_cache, ModuleNames::Win32u, "NtGdiGetLinkedUFIs");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetLinkedUFIs(HDC dcHandle, void* outputBuffer, std::uint32_t outputBufferLength) noexcept
{
    const auto fn = ResolveNtGdiGetLinkedUFIs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, outputBuffer, outputBufferLength);
}

/// @brief Win32k/DXGK system call `NtGdiGetMiterLimit` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12D3, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param plimit [out] Source type `PFLOAT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetMiterLimit` (0x20FD80), ordinal 520, source `sdk_header:wingdi.h(GetMiterLimit)`.
using TFnNtGdiGetMiterLimit = WinBool(CBNT_NTAPI*)(HDC hdc, float* plimit);
/// @brief Dynamically resolves `NtGdiGetMiterLimit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetMiterLimit, NativeError> ResolveNtGdiGetMiterLimit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetMiterLimit>(s_cache, ModuleNames::Win32u, "NtGdiGetMiterLimit");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiGetMiterLimit(HDC hdc, float* plimit) noexcept
{
    const auto fn = ResolveNtGdiGetMiterLimit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, plimit);
}

/// @brief Win32k/DXGK system call `NtGdiGetMonitorID` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12D4, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param outputBufferLength [in] Source type `ULONG`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetMonitorID` (0x1E02C0), ordinal 521, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetMonitorID = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, std::uint32_t outputBufferLength, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiGetMonitorID` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetMonitorID, NativeError> ResolveNtGdiGetMonitorID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetMonitorID>(s_cache, ModuleNames::Win32u, "NtGdiGetMonitorID");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetMonitorID(HDC dcHandle, std::uint32_t outputBufferLength, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiGetMonitorID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, outputBufferLength, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiGetNearestColor` (manual-audited, Build 10.0.26340.10032 ref SSN 0x106A, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param color [in] Source type `COLORREF`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetNearestColor` (0x1C76B0), ordinal 522, source `manual_kernel_audit`.
using TFnNtGdiGetNearestColor = std::uint32_t(CBNT_NTAPI*)(HDC hdc, std::uint32_t color);
/// @brief Dynamically resolves `NtGdiGetNearestColor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetNearestColor, NativeError> ResolveNtGdiGetNearestColor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetNearestColor>(s_cache, ModuleNames::Win32u, "NtGdiGetNearestColor");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiGetNearestColor(HDC hdc, std::uint32_t color) noexcept
{
    const auto fn = ResolveNtGdiGetNearestColor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, color);
}

/// @brief Win32k/DXGK system call `NtGdiGetNearestPaletteIndex` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10B4, `sa=0`).
/// @param h [in] Source type `HPALETTE`.
/// @param color [in] Source type `COLORREF`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetNearestPaletteIndex` (0x1BAB60), ordinal 523, source `sdk_header:wingdi.h(GetNearestPaletteIndex)`.
using TFnNtGdiGetNearestPaletteIndex = std::uint32_t(CBNT_NTAPI*)(HPALETTE h, std::uint32_t color);
/// @brief Dynamically resolves `NtGdiGetNearestPaletteIndex` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetNearestPaletteIndex, NativeError> ResolveNtGdiGetNearestPaletteIndex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetNearestPaletteIndex>(s_cache, ModuleNames::Win32u, "NtGdiGetNearestPaletteIndex");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiGetNearestPaletteIndex(HPALETTE h, std::uint32_t color) noexcept
{
    const auto fn = ResolveNtGdiGetNearestPaletteIndex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(h, color);
}

/// @brief Win32k/DXGK system call `NtGdiGetNumberOfPhysicalMonitors` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12D5, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetNumberOfPhysicalMonitors` (0x219060), ordinal 524, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetNumberOfPhysicalMonitors = ULongPtr(CBNT_NTAPI*)(ULongPtr parameter, ULongPtr parameter2);
/// @brief Dynamically resolves `NtGdiGetNumberOfPhysicalMonitors` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetNumberOfPhysicalMonitors, NativeError> ResolveNtGdiGetNumberOfPhysicalMonitors() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetNumberOfPhysicalMonitors>(s_cache, ModuleNames::Win32u, "NtGdiGetNumberOfPhysicalMonitors");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetNumberOfPhysicalMonitors(ULongPtr parameter, ULongPtr parameter2) noexcept
{
    const auto fn = ResolveNtGdiGetNumberOfPhysicalMonitors();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, parameter2);
}

/// @brief Win32k/DXGK system call `NtGdiGetOPMInformation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12D6, `sa=0`).
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param source [in] Source type `const void*`.
/// @param destination [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiGetOPMInformation` (0x76410), ordinal 525, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiGetOPMInformation = ULongPtr(CBNT_NTAPI*)(void* outputBuffer, const void* source, void* destination);
/// @brief Dynamically resolves `NtGdiGetOPMInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetOPMInformation, NativeError> ResolveNtGdiGetOPMInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetOPMInformation>(s_cache, ModuleNames::Win32u, "NtGdiGetOPMInformation");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetOPMInformation(void* outputBuffer, const void* source, void* destination) noexcept
{
    const auto fn = ResolveNtGdiGetOPMInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, source, destination);
}

/// @brief Win32k/DXGK system call `NtGdiGetOPMRandomNumber` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12D7, `sa=0`).
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiGetOPMRandomNumber` (0x771B0), ordinal 526, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiGetOPMRandomNumber = ULongPtr(CBNT_NTAPI*)(void* outputBuffer, void* outputBuffer2);
/// @brief Dynamically resolves `NtGdiGetOPMRandomNumber` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetOPMRandomNumber, NativeError> ResolveNtGdiGetOPMRandomNumber() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetOPMRandomNumber>(s_cache, ModuleNames::Win32u, "NtGdiGetOPMRandomNumber");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetOPMRandomNumber(void* outputBuffer, void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtGdiGetOPMRandomNumber();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtGdiGetObjectBitmapHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12D8, `sa=0`).
/// @param brushHandle [in] Source type `HBRUSH`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetObjectBitmapHandle` (0x358840), ordinal 527, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetObjectBitmapHandle = ULongPtr(CBNT_NTAPI*)(HBRUSH brushHandle, void* outputPointer);
/// @brief Dynamically resolves `NtGdiGetObjectBitmapHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetObjectBitmapHandle, NativeError> ResolveNtGdiGetObjectBitmapHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetObjectBitmapHandle>(s_cache, ModuleNames::Win32u, "NtGdiGetObjectBitmapHandle");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetObjectBitmapHandle(HBRUSH brushHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveNtGdiGetObjectBitmapHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(brushHandle, outputPointer);
}

/// @brief Win32k/DXGK system call `NtGdiGetOutlineTextMetricsInternalW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10A5, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param length [in] Source type `SIZE_T`.
/// @param destination [out] Source type `PVOID`.
/// @param outputValue64 [out] Source type `PULONG64`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetOutlineTextMetricsInternalW` (0x187A70), ordinal 528, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetOutlineTextMetricsInternalW = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    SizeT length,
    void* destination,
    std::uint64_t* outputValue64);
/// @brief Dynamically resolves `NtGdiGetOutlineTextMetricsInternalW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetOutlineTextMetricsInternalW, NativeError> ResolveNtGdiGetOutlineTextMetricsInternalW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetOutlineTextMetricsInternalW>(s_cache, ModuleNames::Win32u, "NtGdiGetOutlineTextMetricsInternalW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetOutlineTextMetricsInternalW(
    HDC dcHandle,
    SizeT length,
    void* destination,
    std::uint64_t* outputValue64) noexcept
{
    const auto fn = ResolveNtGdiGetOutlineTextMetricsInternalW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, length, destination, outputValue64);
}

/// @brief Win32k/DXGK system call `NtGdiGetPath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12D9, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param apt [out] Source type `LPPOINT`.
/// @param aj [out] Source type `LPBYTE`.
/// @param cpt [in] Source type `int`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetPath` (0x162220), ordinal 529, source `sdk_header:wingdi.h(GetPath)`.
using TFnNtGdiGetPath = std::int32_t(CBNT_NTAPI*)(HDC hdc, POINT* apt, std::uint8_t* aj, std::int32_t cpt);
/// @brief Dynamically resolves `NtGdiGetPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetPath, NativeError> ResolveNtGdiGetPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetPath>(s_cache, ModuleNames::Win32u, "NtGdiGetPath");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiGetPath(HDC hdc, POINT* apt, std::uint8_t* aj, std::int32_t cpt) noexcept
{
    const auto fn = ResolveNtGdiGetPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, apt, aj, cpt);
}

/// @brief Win32k/DXGK system call `NtGdiGetPerBandInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12DA, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetPerBandInfo` (0x132460), ordinal 530, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetPerBandInfo = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, void* outputPointer);
/// @brief Dynamically resolves `NtGdiGetPerBandInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetPerBandInfo, NativeError> ResolveNtGdiGetPerBandInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetPerBandInfo>(s_cache, ModuleNames::Win32u, "NtGdiGetPerBandInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetPerBandInfo(HDC dcHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveNtGdiGetPerBandInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, outputPointer);
}

/// @brief Win32k/DXGK system call `NtGdiGetPhysicalMonitorDescription` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12DB, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetPhysicalMonitorDescription` (0x1FACE0), ordinal 531, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetPhysicalMonitorDescription = ULongPtr(CBNT_NTAPI*)(std::uint32_t optionValue, ULongPtr parameter, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiGetPhysicalMonitorDescription` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetPhysicalMonitorDescription, NativeError> ResolveNtGdiGetPhysicalMonitorDescription() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetPhysicalMonitorDescription>(s_cache, ModuleNames::Win32u, "NtGdiGetPhysicalMonitorDescription");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetPhysicalMonitorDescription(std::uint32_t optionValue, ULongPtr parameter, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiGetPhysicalMonitorDescription();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue, parameter, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiGetPhysicalMonitorFromTarget` (manual-audited, Build 10.0.26340.10032 ref SSN 0x12DC, `sa=0`).
/// @param adapterLuid [in] Source type `LUID`.
/// @param targetId [in] Source type `ULONG`.
/// @param physicalMonitorHandle [out,optional] Source type `PVOID*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetPhysicalMonitorFromTarget` (0x341FA0), ordinal 532, source `manual_kernel_audit`.
using TFnNtGdiGetPhysicalMonitorFromTarget = NtStatus(CBNT_NTAPI*)(LUID adapterLuid, std::uint32_t targetId, void** physicalMonitorHandle);
/// @brief Dynamically resolves `NtGdiGetPhysicalMonitorFromTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetPhysicalMonitorFromTarget, NativeError> ResolveNtGdiGetPhysicalMonitorFromTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetPhysicalMonitorFromTarget>(s_cache, ModuleNames::Win32u, "NtGdiGetPhysicalMonitorFromTarget");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiGetPhysicalMonitorFromTarget(LUID adapterLuid, std::uint32_t targetId, void** physicalMonitorHandle) noexcept
{
    const auto fn = ResolveNtGdiGetPhysicalMonitorFromTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(adapterLuid, targetId, physicalMonitorHandle);
}

/// @brief Win32k/DXGK system call `NtGdiGetPhysicalMonitors` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12DD, `sa=0`).
/// @param physicalMonitorsContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetPhysicalMonitors` (0x21FBD0), ordinal 533, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetPhysicalMonitors = ULongPtr(CBNT_NTAPI*)(
    ULongPtr physicalMonitorsContext,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3);
/// @brief Dynamically resolves `NtGdiGetPhysicalMonitors` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetPhysicalMonitors, NativeError> ResolveNtGdiGetPhysicalMonitors() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetPhysicalMonitors>(s_cache, ModuleNames::Win32u, "NtGdiGetPhysicalMonitors");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetPhysicalMonitors(
    ULongPtr physicalMonitorsContext,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3) noexcept
{
    const auto fn = ResolveNtGdiGetPhysicalMonitors();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(physicalMonitorsContext, parameter, parameter2, parameter3);
}

/// @brief Win32k/DXGK system call `NtGdiGetPixel` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10B1, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param x [in] Source type `int`.
/// @param y [in] Source type `int`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetPixel` (0x96C30), ordinal 534, source `sdk_header:wingdi.h(GetPixel)`.
using TFnNtGdiGetPixel = std::uint32_t(CBNT_NTAPI*)(HDC hdc, std::int32_t x, std::int32_t y);
/// @brief Dynamically resolves `NtGdiGetPixel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetPixel, NativeError> ResolveNtGdiGetPixel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetPixel>(s_cache, ModuleNames::Win32u, "NtGdiGetPixel");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiGetPixel(HDC hdc, std::int32_t x, std::int32_t y) noexcept
{
    const auto fn = ResolveNtGdiGetPixel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, x, y);
}

/// @brief Win32k/DXGK system call `NtGdiGetProcessSessionFonts` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12DE, `sa=1`).
/// @param processHandle [in] Source type `HANDLE`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @param inputBuffer2 [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetProcessSessionFonts` (0x20B390), ordinal 535, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetProcessSessionFonts = ULongPtr(CBNT_NTAPI*)(
    NtHandle processHandle,
    void* outputBuffer,
    const void* inputBuffer,
    void* outputBuffer2,
    const void* inputBuffer2);
/// @brief Dynamically resolves `NtGdiGetProcessSessionFonts` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetProcessSessionFonts, NativeError> ResolveNtGdiGetProcessSessionFonts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetProcessSessionFonts>(s_cache, ModuleNames::Win32u, "NtGdiGetProcessSessionFonts");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetProcessSessionFonts(
    NtHandle processHandle,
    void* outputBuffer,
    const void* inputBuffer,
    void* outputBuffer2,
    const void* inputBuffer2) noexcept
{
    const auto fn = ResolveNtGdiGetProcessSessionFonts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, outputBuffer, inputBuffer, outputBuffer2, inputBuffer2);
}

/// @brief Win32k/DXGK system call `NtGdiGetPublicFontTableChangeCookie` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12DF, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetPublicFontTableChangeCookie` (0x1D1E70), ordinal 536, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetPublicFontTableChangeCookie = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGdiGetPublicFontTableChangeCookie` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetPublicFontTableChangeCookie, NativeError> ResolveNtGdiGetPublicFontTableChangeCookie() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetPublicFontTableChangeCookie>(s_cache, ModuleNames::Win32u, "NtGdiGetPublicFontTableChangeCookie");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetPublicFontTableChangeCookie() noexcept
{
    const auto fn = ResolveNtGdiGetPublicFontTableChangeCookie();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtGdiGetRandomRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1026, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param hrgn [in] Source type `HRGN`.
/// @param i [in] Source type `INT`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetRandomRgn` (0xABFA0), ordinal 537, source `sdk_header:wingdi.h(GetRandomRgn)`.
using TFnNtGdiGetRandomRgn = std::int32_t(CBNT_NTAPI*)(HDC hdc, HRGN hrgn, std::int32_t i);
/// @brief Dynamically resolves `NtGdiGetRandomRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetRandomRgn, NativeError> ResolveNtGdiGetRandomRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetRandomRgn>(s_cache, ModuleNames::Win32u, "NtGdiGetRandomRgn");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiGetRandomRgn(HDC hdc, HRGN hrgn, std::int32_t i) noexcept
{
    const auto fn = ResolveNtGdiGetRandomRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, hrgn, i);
}

/// @brief Win32k/DXGK system call `NtGdiGetRasterizerCaps` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10D4, `sa=0`).
/// @param rasterStatus [in] Source type `LPRASTERIZER_STATUS`.
/// @param bytes [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetRasterizerCaps` (0x3588B0), ordinal 538, source `sdk_header:wingdi.h(GetRasterizerCaps)`.
using TFnNtGdiGetRasterizerCaps = WinBool(CBNT_NTAPI*)(void* rasterStatus, std::uint32_t bytes);
/// @brief Dynamically resolves `NtGdiGetRasterizerCaps` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetRasterizerCaps, NativeError> ResolveNtGdiGetRasterizerCaps() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetRasterizerCaps>(s_cache, ModuleNames::Win32u, "NtGdiGetRasterizerCaps");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiGetRasterizerCaps(void* rasterStatus, std::uint32_t bytes) noexcept
{
    const auto fn = ResolveNtGdiGetRasterizerCaps();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rasterStatus, bytes);
}

/// @brief Win32k/DXGK system call `NtGdiGetRealizationInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12E0, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetRealizationInfo` (0x185680), ordinal 539, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetRealizationInfo = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiGetRealizationInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetRealizationInfo, NativeError> ResolveNtGdiGetRealizationInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetRealizationInfo>(s_cache, ModuleNames::Win32u, "NtGdiGetRealizationInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetRealizationInfo(HDC dcHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiGetRealizationInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiGetRegionData` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x103B, `sa=0`).
/// @param hrgn [in] Source type `HRGN`.
/// @param count [in] Source type `DWORD`.
/// @param rgnData [out,optional] Source type `LPRGNDATA`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kbase.sys!NtGdiGetRegionData` (0x576F0), ordinal 540, source `sdk_header:wingdi.h(GetRegionData)`.
using TFnNtGdiGetRegionData = std::uint32_t(CBNT_NTAPI*)(HRGN hrgn, std::uint32_t count, void* rgnData);
/// @brief Dynamically resolves `NtGdiGetRegionData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetRegionData, NativeError> ResolveNtGdiGetRegionData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetRegionData>(s_cache, ModuleNames::Win32u, "NtGdiGetRegionData");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiGetRegionData(HRGN hrgn, std::uint32_t count, void* rgnData) noexcept
{
    const auto fn = ResolveNtGdiGetRegionData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hrgn, count, rgnData);
}

/// @brief Win32k/DXGK system call `NtGdiGetRgnBox` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1060, `sa=0`).
/// @param hrgn [in] Source type `HRGN`.
/// @param rect [in] Source type `LPRECT`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kbase.sys!NtGdiGetRgnBox` (0x1280D0), ordinal 541, source `sdk_header:wingdi.h(GetRgnBox)`.
using TFnNtGdiGetRgnBox = std::int32_t(CBNT_NTAPI*)(HRGN hrgn, RECT* rect);
/// @brief Dynamically resolves `NtGdiGetRgnBox` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetRgnBox, NativeError> ResolveNtGdiGetRgnBox() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetRgnBox>(s_cache, ModuleNames::Win32u, "NtGdiGetRgnBox");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiGetRgnBox(HRGN hrgn, RECT* rect) noexcept
{
    const auto fn = ResolveNtGdiGetRgnBox();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hrgn, rect);
}

/// @brief Win32k/DXGK system call `NtGdiGetServerMetaFileBits` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12E1, `sa=3`).
/// @param serverMetaFileBitsContext [in] Source type `ULONG_PTR`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @param outputBuffer3 [in,out] Source type `PVOID`.
/// @param outputBuffer4 [in,out] Source type `PVOID`.
/// @param outputBuffer5 [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetServerMetaFileBits` (0x32E450), ordinal 542, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetServerMetaFileBits = ULongPtr(CBNT_NTAPI*)(
    ULongPtr serverMetaFileBitsContext,
    ULongPtr enabled,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3,
    void* outputBuffer4,
    void* outputBuffer5);
/// @brief Dynamically resolves `NtGdiGetServerMetaFileBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetServerMetaFileBits, NativeError> ResolveNtGdiGetServerMetaFileBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetServerMetaFileBits>(s_cache, ModuleNames::Win32u, "NtGdiGetServerMetaFileBits");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetServerMetaFileBits(
    ULongPtr serverMetaFileBitsContext,
    ULongPtr enabled,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3,
    void* outputBuffer4,
    void* outputBuffer5) noexcept
{
    const auto fn = ResolveNtGdiGetServerMetaFileBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverMetaFileBitsContext, enabled, outputBuffer, outputBuffer2, outputBuffer3, outputBuffer4, outputBuffer5);
}

/// @brief Win32k/DXGK system call `NtGdiGetSpoolMessage` (manual-audited, Build 10.0.26340.10032 ref SSN 0x12E2, `sa=0`).
/// @param msg [out,optional] Source type `PVOID`.
/// @param msgType [in] Source type `ULONG`.
/// @param reserved [in,out,optional] Source type `PULONG`.
/// @param size [in] Source type `ULONG`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetSpoolMessage` (0x1D1E60), ordinal 543, source `manual_kernel_audit`.
using TFnNtGdiGetSpoolMessage = std::uint32_t(CBNT_NTAPI*)(
    void* msg,
    std::uint32_t msgType,
    std::uint32_t* reserved,
    std::uint32_t size);
/// @brief Dynamically resolves `NtGdiGetSpoolMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetSpoolMessage, NativeError> ResolveNtGdiGetSpoolMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetSpoolMessage>(s_cache, ModuleNames::Win32u, "NtGdiGetSpoolMessage");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiGetSpoolMessage(
    void* msg,
    std::uint32_t msgType,
    std::uint32_t* reserved,
    std::uint32_t size) noexcept
{
    const auto fn = ResolveNtGdiGetSpoolMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(msg, msgType, reserved, size);
}

/// @brief Win32k/DXGK system call `NtGdiGetStats` (manual-audited, Build 10.0.26340.10032 ref SSN 0x12E3, `sa=1`).
/// @param hSpool [in] Source type `HANDLE`.
/// @param index [in] Source type `INT`.
/// @param pidType [in] Source type `INT`.
/// @param results [out] Source type `PVOID`.
/// @param resultSize [in] Source type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetStats` (0x284070), ordinal 544, source `manual_kernel_audit`.
using TFnNtGdiGetStats = NtStatus(CBNT_NTAPI*)(
    NtHandle hSpool,
    std::int32_t index,
    std::int32_t pidType,
    void* results,
    std::uint32_t resultSize);
/// @brief Dynamically resolves `NtGdiGetStats` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetStats, NativeError> ResolveNtGdiGetStats() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetStats>(s_cache, ModuleNames::Win32u, "NtGdiGetStats");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiGetStats(
    NtHandle hSpool,
    std::int32_t index,
    std::int32_t pidType,
    void* results,
    std::uint32_t resultSize) noexcept
{
    const auto fn = ResolveNtGdiGetStats();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hSpool, index, pidType, results, resultSize);
}

/// @brief Win32k/DXGK system call `NtGdiGetStringBitmapW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12E4, `sa=1`).
/// @param dcHandle [in] Source type `HDC`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param bufferSize [in] Source type `ULONG_PTR`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetStringBitmapW` (0x32AE30), ordinal 545, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetStringBitmapW = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    const void* inputBuffer,
    ULongPtr length,
    ULongPtr bufferSize,
    void* outputBuffer);
/// @brief Dynamically resolves `NtGdiGetStringBitmapW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetStringBitmapW, NativeError> ResolveNtGdiGetStringBitmapW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetStringBitmapW>(s_cache, ModuleNames::Win32u, "NtGdiGetStringBitmapW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetStringBitmapW(
    HDC dcHandle,
    const void* inputBuffer,
    ULongPtr length,
    ULongPtr bufferSize,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiGetStringBitmapW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, inputBuffer, length, bufferSize, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiGetSuggestedOPMProtectedOutputArraySize` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12E5, `sa=0`).
/// @param string1 [in] Source type `PCUNICODE_STRING`.
/// @param resultLength [out] Source type `PULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiGetSuggestedOPMProtectedOutputArraySize` (0x74190), ordinal 546, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiGetSuggestedOPMProtectedOutputArraySize = ULongPtr(CBNT_NTAPI*)(const UnicodeString* string1, std::uint32_t* resultLength);
/// @brief Dynamically resolves `NtGdiGetSuggestedOPMProtectedOutputArraySize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetSuggestedOPMProtectedOutputArraySize, NativeError> ResolveNtGdiGetSuggestedOPMProtectedOutputArraySize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetSuggestedOPMProtectedOutputArraySize>(s_cache, ModuleNames::Win32u, "NtGdiGetSuggestedOPMProtectedOutputArraySize");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetSuggestedOPMProtectedOutputArraySize(const UnicodeString* string1, std::uint32_t* resultLength) noexcept
{
    const auto fn = ResolveNtGdiGetSuggestedOPMProtectedOutputArraySize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, resultLength);
}

/// @brief Win32k/DXGK system call `NtGdiGetSystemPaletteUse` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10FD, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetSystemPaletteUse` (0x358970), ordinal 547, source `sdk_header:wingdi.h(GetSystemPaletteUse)`.
using TFnNtGdiGetSystemPaletteUse = std::uint32_t(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiGetSystemPaletteUse` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetSystemPaletteUse, NativeError> ResolveNtGdiGetSystemPaletteUse() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetSystemPaletteUse>(s_cache, ModuleNames::Win32u, "NtGdiGetSystemPaletteUse");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiGetSystemPaletteUse(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiGetSystemPaletteUse();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiGetTextCharsetInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1048, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param sig [in] Source type `LPFONTSIGNATURE`.
/// @param flags [in] Source type `DWORD`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetTextCharsetInfo` (0x185800), ordinal 548, source `sdk_header:wingdi.h(GetTextCharsetInfo)`.
using TFnNtGdiGetTextCharsetInfo = std::int32_t(CBNT_NTAPI*)(HDC hdc, void* sig, std::uint32_t flags);
/// @brief Dynamically resolves `NtGdiGetTextCharsetInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetTextCharsetInfo, NativeError> ResolveNtGdiGetTextCharsetInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetTextCharsetInfo>(s_cache, ModuleNames::Win32u, "NtGdiGetTextCharsetInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiGetTextCharsetInfo(HDC hdc, void* sig, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtGdiGetTextCharsetInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, sig, flags);
}

/// @brief Win32k/DXGK system call `NtGdiGetTextExtent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x108C, `sa=1`).
/// @param dcHandle [in] Source type `HDC`.
/// @param string [in,optional] Source type `PCWSTR`.
/// @param length [in,optional] Source type `SIZE_T`.
/// @param size [in,out] Source type `SIZE*`.
/// @param fit [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetTextExtent` (0x358990), ordinal 549, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetTextExtent = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    const wchar_t* string,
    SizeT length,
    SIZE* size,
    std::uint32_t fit);
/// @brief Dynamically resolves `NtGdiGetTextExtent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetTextExtent, NativeError> ResolveNtGdiGetTextExtent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetTextExtent>(s_cache, ModuleNames::Win32u, "NtGdiGetTextExtent");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetTextExtent(
    HDC dcHandle,
    const wchar_t* string,
    SizeT length,
    SIZE* size,
    std::uint32_t fit) noexcept
{
    const auto fn = ResolveNtGdiGetTextExtent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, string, length, size, fit);
}

/// @brief Win32k/DXGK system call `NtGdiGetTextExtentExW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12E6, `sa=4`).
/// @param dcHandle [in] Source type `HDC`.
/// @param string [in,optional] Source type `PCWSTR`.
/// @param string2 [in] Source type `ULONG_PTR`.
/// @param maxExtent [in] Source type `ULONG_PTR`.
/// @param fit [out,optional] Source type `PVOID`.
/// @param dx [in] Source type `PVOID`.
/// @param size [in,optional] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetTextExtentExW` (0x187660), ordinal 550, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetTextExtentExW = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    const wchar_t* string,
    ULongPtr string2,
    ULongPtr maxExtent,
    void* fit,
    void* dx,
    void* size,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtGdiGetTextExtentExW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetTextExtentExW, NativeError> ResolveNtGdiGetTextExtentExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetTextExtentExW>(s_cache, ModuleNames::Win32u, "NtGdiGetTextExtentExW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetTextExtentExW(
    HDC dcHandle,
    const wchar_t* string,
    ULongPtr string2,
    ULongPtr maxExtent,
    void* fit,
    void* dx,
    void* size,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtGdiGetTextExtentExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, string, string2, maxExtent, fit, dx, size, flags);
}

/// @brief Win32k/DXGK system call `NtGdiGetTextFaceW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1078, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param source [in] Source type `const void*`.
/// @param name [in] Source type `PWSTR`.
/// @param source2 [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetTextFaceW` (0x591C0), ordinal 551, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetTextFaceW = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, const void* source, wchar_t* name, const void* source2);
/// @brief Dynamically resolves `NtGdiGetTextFaceW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetTextFaceW, NativeError> ResolveNtGdiGetTextFaceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetTextFaceW>(s_cache, ModuleNames::Win32u, "NtGdiGetTextFaceW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetTextFaceW(HDC dcHandle, const void* source, wchar_t* name, const void* source2) noexcept
{
    const auto fn = ResolveNtGdiGetTextFaceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, source, name, source2);
}

/// @brief Win32k/DXGK system call `NtGdiGetTextMetricsW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x106E, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param inputBuffer [in] Source type `PVOID`.
/// @param inputBufferLength [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetTextMetricsW` (0x187530), ordinal 552, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetTextMetricsW = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, void* inputBuffer, ULongPtr inputBufferLength);
/// @brief Dynamically resolves `NtGdiGetTextMetricsW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetTextMetricsW, NativeError> ResolveNtGdiGetTextMetricsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetTextMetricsW>(s_cache, ModuleNames::Win32u, "NtGdiGetTextMetricsW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetTextMetricsW(HDC dcHandle, void* inputBuffer, ULongPtr inputBufferLength) noexcept
{
    const auto fn = ResolveNtGdiGetTextMetricsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, inputBuffer, inputBufferLength);
}

/// @brief Win32k/DXGK system call `NtGdiGetTransform` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10C9, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param xform [in] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetTransform` (0x150C60), ordinal 553, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetTransform = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, ULongPtr parameter, void* xform);
/// @brief Dynamically resolves `NtGdiGetTransform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetTransform, NativeError> ResolveNtGdiGetTransform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetTransform>(s_cache, ModuleNames::Win32u, "NtGdiGetTransform");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetTransform(HDC dcHandle, ULongPtr parameter, void* xform) noexcept
{
    const auto fn = ResolveNtGdiGetTransform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, parameter, xform);
}

/// @brief Win32k/DXGK system call `NtGdiGetUFI` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12E7, `sa=2`).
/// @param dcHandle [in] Source type `HDC`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @param outputPointer3 [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetUFI` (0x358BB0), ordinal 554, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetUFI = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    void* outputBuffer,
    void* destination,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3);
/// @brief Dynamically resolves `NtGdiGetUFI` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetUFI, NativeError> ResolveNtGdiGetUFI() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetUFI>(s_cache, ModuleNames::Win32u, "NtGdiGetUFI");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetUFI(
    HDC dcHandle,
    void* outputBuffer,
    void* destination,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3) noexcept
{
    const auto fn = ResolveNtGdiGetUFI();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, outputBuffer, destination, outputPointer, outputPointer2, outputPointer3);
}

/// @brief Win32k/DXGK system call `NtGdiGetUFIPathname` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12E8, `sa=6`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @param destination [out,optional] Source type `PVOID`.
/// @param outputBuffer2 [in,out,optional] Source type `PVOID`.
/// @param length [in] Source type `ULONG`.
/// @param outputBuffer3 [in,out,optional] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param destination2 [out] Source type `PVOID`.
/// @param outputBuffer4 [in,out,optional] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetUFIPathname` (0x358DA0), ordinal 555, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetUFIPathname = ULongPtr(CBNT_NTAPI*)(
    const void* inputBuffer,
    void* outputBuffer,
    void* destination,
    void* outputBuffer2,
    std::uint32_t length,
    void* outputBuffer3,
    void* outputPointer,
    void* destination2,
    void* outputBuffer4,
    void* outputPointer2);
/// @brief Dynamically resolves `NtGdiGetUFIPathname` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetUFIPathname, NativeError> ResolveNtGdiGetUFIPathname() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetUFIPathname>(s_cache, ModuleNames::Win32u, "NtGdiGetUFIPathname");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetUFIPathname(
    const void* inputBuffer,
    void* outputBuffer,
    void* destination,
    void* outputBuffer2,
    std::uint32_t length,
    void* outputBuffer3,
    void* outputPointer,
    void* destination2,
    void* outputBuffer4,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveNtGdiGetUFIPathname();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, outputBuffer, destination, outputBuffer2, length, outputBuffer3, outputPointer, destination2, outputBuffer4, outputPointer2);
}

/// @brief Win32k/DXGK system call `NtGdiGetWidthTable` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1063, `sa=3`).
/// @param dcHandle [in] Source type `HDC`.
/// @param value [in] Source type `ULONG`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param optionValue [in] Source type `ULONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputBuffer2 [in,out,optional] Source type `PVOID`.
/// @param outputBuffer3 [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiGetWidthTable` (0x185350), ordinal 556, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiGetWidthTable = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    std::uint32_t value,
    const void* inputBuffer,
    std::uint32_t optionValue,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3);
/// @brief Dynamically resolves `NtGdiGetWidthTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGetWidthTable, NativeError> ResolveNtGdiGetWidthTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGetWidthTable>(s_cache, ModuleNames::Win32u, "NtGdiGetWidthTable");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiGetWidthTable(
    HDC dcHandle,
    std::uint32_t value,
    const void* inputBuffer,
    std::uint32_t optionValue,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3) noexcept
{
    const auto fn = ResolveNtGdiGetWidthTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, value, inputBuffer, optionValue, outputBuffer, outputBuffer2, outputBuffer3);
}

/// @brief Win32k/DXGK system call `NtGdiGradientFill` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12E9, `sa=2`).
/// @param hdc [in] Source type `HDC`.
/// @param vertex [in] Source type `PTRIVERTEX`.
/// @param vertex2 [in] Source type `ULONG`.
/// @param mesh [in] Source type `PVOID`.
/// @param mesh2 [in] Source type `ULONG`.
/// @param mode [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiGradientFill` (0x9C420), ordinal 557, source `sdk_header:wingdi.h(GradientFill)`.
using TFnNtGdiGradientFill = WinBool(CBNT_NTAPI*)(
    HDC hdc,
    void* vertex,
    std::uint32_t vertex2,
    void* mesh,
    std::uint32_t mesh2,
    std::uint32_t mode);
/// @brief Dynamically resolves `NtGdiGradientFill` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiGradientFill, NativeError> ResolveNtGdiGradientFill() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiGradientFill>(s_cache, ModuleNames::Win32u, "NtGdiGradientFill");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiGradientFill(
    HDC hdc,
    void* vertex,
    std::uint32_t vertex2,
    void* mesh,
    std::uint32_t mesh2,
    std::uint32_t mode) noexcept
{
    const auto fn = ResolveNtGdiGradientFill();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, vertex, vertex2, mesh, mesh2, mode);
}

/// @brief Win32k/DXGK system call `NtGdiHLSurfGetInformation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12EA, `sa=0`).
/// @param logicalSurfaceHandle [in] Source type `HANDLE`.
/// @param operationClass [in] Source type `ULONG`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiHLSurfGetInformation` (0xC4860), ordinal 558, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiHLSurfGetInformation = ULongPtr(CBNT_NTAPI*)(
    NtHandle logicalSurfaceHandle,
    std::uint32_t operationClass,
    const void* inputBuffer,
    void* outputPointer);
/// @brief Dynamically resolves `NtGdiHLSurfGetInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiHLSurfGetInformation, NativeError> ResolveNtGdiHLSurfGetInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiHLSurfGetInformation>(s_cache, ModuleNames::Win32u, "NtGdiHLSurfGetInformation");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiHLSurfGetInformation(
    NtHandle logicalSurfaceHandle,
    std::uint32_t operationClass,
    const void* inputBuffer,
    void* outputPointer) noexcept
{
    const auto fn = ResolveNtGdiHLSurfGetInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(logicalSurfaceHandle, operationClass, inputBuffer, outputPointer);
}

/// @brief Win32k/DXGK system call `NtGdiHLSurfSetInformation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12EB, `sa=0`).
/// @param logicalSurfaceHandle [in] Source type `HANDLE`.
/// @param operationClass [in] Source type `ULONG`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param informationClass [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiHLSurfSetInformation` (0xC3D80), ordinal 559, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiHLSurfSetInformation = ULongPtr(CBNT_NTAPI*)(
    NtHandle logicalSurfaceHandle,
    std::uint32_t operationClass,
    const void* inputBuffer,
    ULongPtr informationClass);
/// @brief Dynamically resolves `NtGdiHLSurfSetInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiHLSurfSetInformation, NativeError> ResolveNtGdiHLSurfSetInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiHLSurfSetInformation>(s_cache, ModuleNames::Win32u, "NtGdiHLSurfSetInformation");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiHLSurfSetInformation(
    NtHandle logicalSurfaceHandle,
    std::uint32_t operationClass,
    const void* inputBuffer,
    ULongPtr informationClass) noexcept
{
    const auto fn = ResolveNtGdiHLSurfSetInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(logicalSurfaceHandle, operationClass, inputBuffer, informationClass);
}

/// @brief Win32k/DXGK system call `NtGdiHT_Get8BPPFormatPalette` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12EC, `sa=0`).
/// @param paletteEntry [in,optional] Source type `LPPALETTEENTRY`.
/// @param redGamma [in] Source type `USHORT`.
/// @param greenGamma [in] Source type `USHORT`.
/// @param blueGamma [in] Source type `USHORT`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiHT_Get8BPPFormatPalette` (0x35DE30), ordinal 560, source `sdk_header:wingdi.h(HT_Get8BPPFormatPalette)`.
using TFnNtGdiHT_Get8BPPFormatPalette = std::int32_t(CBNT_NTAPI*)(
    void* paletteEntry,
    std::uint16_t redGamma,
    std::uint16_t greenGamma,
    std::uint16_t blueGamma);
/// @brief Dynamically resolves `NtGdiHT_Get8BPPFormatPalette` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiHT_Get8BPPFormatPalette, NativeError> ResolveNtGdiHT_Get8BPPFormatPalette() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiHT_Get8BPPFormatPalette>(s_cache, ModuleNames::Win32u, "NtGdiHT_Get8BPPFormatPalette");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiHT_Get8BPPFormatPalette(
    void* paletteEntry,
    std::uint16_t redGamma,
    std::uint16_t greenGamma,
    std::uint16_t blueGamma) noexcept
{
    const auto fn = ResolveNtGdiHT_Get8BPPFormatPalette();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(paletteEntry, redGamma, greenGamma, blueGamma);
}

/// @brief Win32k/DXGK system call `NtGdiHT_Get8BPPMaskPalette` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12ED, `sa=2`).
/// @param paletteEntry [in,optional] Source type `LPPALETTEENTRY`.
/// @param use8BPPMaskPal [in] Source type `BOOL`.
/// @param cmyMask [in] Source type `BYTE`.
/// @param redGamma [in] Source type `USHORT`.
/// @param greenGamma [in] Source type `USHORT`.
/// @param blueGamma [in] Source type `USHORT`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiHT_Get8BPPMaskPalette` (0x35DEE0), ordinal 561, source `sdk_header:wingdi.h(HT_Get8BPPMaskPalette)`.
using TFnNtGdiHT_Get8BPPMaskPalette = std::int32_t(CBNT_NTAPI*)(
    void* paletteEntry,
    WinBool use8BPPMaskPal,
    std::uint8_t cmyMask,
    std::uint16_t redGamma,
    std::uint16_t greenGamma,
    std::uint16_t blueGamma);
/// @brief Dynamically resolves `NtGdiHT_Get8BPPMaskPalette` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiHT_Get8BPPMaskPalette, NativeError> ResolveNtGdiHT_Get8BPPMaskPalette() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiHT_Get8BPPMaskPalette>(s_cache, ModuleNames::Win32u, "NtGdiHT_Get8BPPMaskPalette");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiHT_Get8BPPMaskPalette(
    void* paletteEntry,
    WinBool use8BPPMaskPal,
    std::uint8_t cmyMask,
    std::uint16_t redGamma,
    std::uint16_t greenGamma,
    std::uint16_t blueGamma) noexcept
{
    const auto fn = ResolveNtGdiHT_Get8BPPMaskPalette();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(paletteEntry, use8BPPMaskPal, cmyMask, redGamma, greenGamma, blueGamma);
}

/// @brief Win32k/DXGK system call `NtGdiHfontCreate` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1057, `sa=1`).
/// @param elfw [in] Source type `const void*`.
/// @param length [in] Source type `ULONG`.
/// @param lft [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @param cliData [in,optional] Source type `PVOID`.
/// @return `HFONT`
/// @note Kernel stub: `win32kfull.sys!NtGdiHfontCreate` (0xAAB40), ordinal 562, source `manual_kernel_audit`.
using TFnNtGdiHfontCreate = HFONT(CBNT_NTAPI*)(
    const void* elfw,
    std::uint32_t length,
    std::uint32_t lft,
    std::uint32_t flags,
    void* cliData);
/// @brief Dynamically resolves `NtGdiHfontCreate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiHfontCreate, NativeError> ResolveNtGdiHfontCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiHfontCreate>(s_cache, ModuleNames::Win32u, "NtGdiHfontCreate");
}
[[nodiscard]] inline std::expected<HFONT, NativeError> InvokeNtGdiHfontCreate(
    const void* elfw,
    std::uint32_t length,
    std::uint32_t lft,
    std::uint32_t flags,
    void* cliData) noexcept
{
    const auto fn = ResolveNtGdiHfontCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(elfw, length, lft, flags, cliData);
}

/// @brief Win32k/DXGK system call `NtGdiIcmBrushInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12EE, `sa=4`).
/// @param dcHandle [in] Source type `HDC`.
/// @param brushHandle [in] Source type `HBRUSH`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @param outputBuffer2 [out,optional] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @param outputPointer3 [out,optional] Source type `PVOID`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiIcmBrushInfo` (0x35F440), ordinal 563, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiIcmBrushInfo = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    HBRUSH brushHandle,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3,
    ULongPtr enabled);
/// @brief Dynamically resolves `NtGdiIcmBrushInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiIcmBrushInfo, NativeError> ResolveNtGdiIcmBrushInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiIcmBrushInfo>(s_cache, ModuleNames::Win32u, "NtGdiIcmBrushInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiIcmBrushInfo(
    HDC dcHandle,
    HBRUSH brushHandle,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3,
    ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtGdiIcmBrushInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, brushHandle, outputBuffer, outputBuffer2, outputPointer, outputPointer2, outputPointer3, enabled);
}

/// @brief Win32k/DXGK system call `NtGdiInit` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12EF, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiInit` (0x1EB1B0), ordinal 564, source `sdk_header:wingdi.h(Init)`.
using TFnNtGdiInit = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGdiInit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiInit, NativeError> ResolveNtGdiInit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiInit>(s_cache, ModuleNames::Win32u, "NtGdiInit");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiInit() noexcept
{
    const auto fn = ResolveNtGdiInit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtGdiInit2` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12F0, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiInit2` (0x711A0), ordinal 565, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiInit2 = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGdiInit2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiInit2, NativeError> ResolveNtGdiInit2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiInit2>(s_cache, ModuleNames::Win32u, "NtGdiInit2");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiInit2() noexcept
{
    const auto fn = ResolveNtGdiInit2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtGdiInitSpool` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12F1, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiInitSpool` (0x3471C0), ordinal 566, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiInitSpool = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGdiInitSpool` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiInitSpool, NativeError> ResolveNtGdiInitSpool() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiInitSpool>(s_cache, ModuleNames::Win32u, "NtGdiInitSpool");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiInitSpool() noexcept
{
    const auto fn = ResolveNtGdiInitSpool();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtGdiIntersectClipRect` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x101E, `sa=1`).
/// @param hdc [in] Source type `HDC`.
/// @param left [in] Source type `int`.
/// @param top [in] Source type `int`.
/// @param right [in] Source type `int`.
/// @param bottom [in] Source type `int`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiIntersectClipRect` (0x1A6990), ordinal 567, source `sdk_header:wingdi.h(IntersectClipRect)`.
using TFnNtGdiIntersectClipRect = std::int32_t(CBNT_NTAPI*)(
    HDC hdc,
    std::int32_t left,
    std::int32_t top,
    std::int32_t right,
    std::int32_t bottom);
/// @brief Dynamically resolves `NtGdiIntersectClipRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiIntersectClipRect, NativeError> ResolveNtGdiIntersectClipRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiIntersectClipRect>(s_cache, ModuleNames::Win32u, "NtGdiIntersectClipRect");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiIntersectClipRect(
    HDC hdc,
    std::int32_t left,
    std::int32_t top,
    std::int32_t right,
    std::int32_t bottom) noexcept
{
    const auto fn = ResolveNtGdiIntersectClipRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, left, top, right, bottom);
}

/// @brief Win32k/DXGK system call `NtGdiInvertRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x105F, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param hrgn [in] Source type `HRGN`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiInvertRgn` (0x2233D0), ordinal 568, source `sdk_header:wingdi.h(InvertRgn)`.
using TFnNtGdiInvertRgn = WinBool(CBNT_NTAPI*)(HDC hdc, HRGN hrgn);
/// @brief Dynamically resolves `NtGdiInvertRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiInvertRgn, NativeError> ResolveNtGdiInvertRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiInvertRgn>(s_cache, ModuleNames::Win32u, "NtGdiInvertRgn");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiInvertRgn(HDC hdc, HRGN hrgn) noexcept
{
    const auto fn = ResolveNtGdiInvertRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, hrgn);
}

/// @brief Win32k/DXGK system call `NtGdiLineTo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x103C, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param x [in] Source type `int`.
/// @param y [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiLineTo` (0x4EC00), ordinal 569, source `sdk_header:wingdi.h(LineTo)`.
using TFnNtGdiLineTo = WinBool(CBNT_NTAPI*)(HDC hdc, std::int32_t x, std::int32_t y);
/// @brief Dynamically resolves `NtGdiLineTo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiLineTo, NativeError> ResolveNtGdiLineTo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiLineTo>(s_cache, ModuleNames::Win32u, "NtGdiLineTo");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiLineTo(HDC hdc, std::int32_t x, std::int32_t y) noexcept
{
    const auto fn = ResolveNtGdiLineTo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, x, y);
}

/// @brief Win32k/DXGK system call `NtGdiMakeFontDir` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12F2, `sa=1`).
/// @param value [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param bufferSize [in] Source type `ULONG_PTR`.
/// @param source [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiMakeFontDir` (0x1C1740), ordinal 570, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiMakeFontDir = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t value,
    void* outputPointer,
    ULongPtr bufferSize,
    const void* source,
    SizeT length);
/// @brief Dynamically resolves `NtGdiMakeFontDir` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiMakeFontDir, NativeError> ResolveNtGdiMakeFontDir() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiMakeFontDir>(s_cache, ModuleNames::Win32u, "NtGdiMakeFontDir");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiMakeFontDir(
    std::uint32_t value,
    void* outputPointer,
    ULongPtr bufferSize,
    const void* source,
    SizeT length) noexcept
{
    const auto fn = ResolveNtGdiMakeFontDir();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, outputPointer, bufferSize, source, length);
}

/// @brief Win32k/DXGK system call `NtGdiMakeInfoDC` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12F3, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param value [in] Source type `LONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiMakeInfoDC` (0x238450), ordinal 571, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiMakeInfoDC = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, std::int32_t value);
/// @brief Dynamically resolves `NtGdiMakeInfoDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiMakeInfoDC, NativeError> ResolveNtGdiMakeInfoDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiMakeInfoDC>(s_cache, ModuleNames::Win32u, "NtGdiMakeInfoDC");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiMakeInfoDC(HDC dcHandle, std::int32_t value) noexcept
{
    const auto fn = ResolveNtGdiMakeInfoDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, value);
}

/// @brief Win32k/DXGK system call `NtGdiMakeObjectUnXferable` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12F4, `sa=0`).
/// @param deviceContext [in] Source type `HDC`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiMakeObjectUnXferable` (0x347BE0), ordinal 572, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiMakeObjectUnXferable = ULongPtr(CBNT_NTAPI*)(HDC deviceContext);
/// @brief Dynamically resolves `NtGdiMakeObjectUnXferable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiMakeObjectUnXferable, NativeError> ResolveNtGdiMakeObjectUnXferable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiMakeObjectUnXferable>(s_cache, ModuleNames::Win32u, "NtGdiMakeObjectUnXferable");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiMakeObjectUnXferable(HDC deviceContext) noexcept
{
    const auto fn = ResolveNtGdiMakeObjectUnXferable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(deviceContext);
}

/// @brief Win32k/DXGK system call `NtGdiMakeObjectXferable` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12F5, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param value [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiMakeObjectXferable` (0x148A40), ordinal 573, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiMakeObjectXferable = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, std::uint32_t value);
/// @brief Dynamically resolves `NtGdiMakeObjectXferable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiMakeObjectXferable, NativeError> ResolveNtGdiMakeObjectXferable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiMakeObjectXferable>(s_cache, ModuleNames::Win32u, "NtGdiMakeObjectXferable");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiMakeObjectXferable(HDC dcHandle, std::uint32_t value) noexcept
{
    const auto fn = ResolveNtGdiMakeObjectXferable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, value);
}

/// @brief Win32k/DXGK system call `NtGdiMaskBlt` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1062, `sa=9`).
/// @param dcHandle [in] Source type `HDC`.
/// @param xDest [in] Source type `ULONG_PTR`.
/// @param yDest [in] Source type `ULONG_PTR`.
/// @param width [in] Source type `ULONG_PTR`.
/// @param height [in] Source type `ULONG_PTR`.
/// @param dcHandle2 [in] Source type `HDC`.
/// @param xSrc [in] Source type `ULONG_PTR`.
/// @param ySrc [in] Source type `ULONG_PTR`.
/// @param bitmapHandle [in] Source type `HBITMAP`.
/// @param xMask [in] Source type `ULONG_PTR`.
/// @param yMask [in] Source type `ULONG_PTR`.
/// @param rop [in] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiMaskBlt` (0x133C80), ordinal 574, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiMaskBlt = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    ULongPtr xDest,
    ULongPtr yDest,
    ULongPtr width,
    ULongPtr height,
    HDC dcHandle2,
    ULongPtr xSrc,
    ULongPtr ySrc,
    HBITMAP bitmapHandle,
    ULongPtr xMask,
    ULongPtr yMask,
    std::uint32_t rop,
    std::uint32_t value);
/// @brief Dynamically resolves `NtGdiMaskBlt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiMaskBlt, NativeError> ResolveNtGdiMaskBlt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiMaskBlt>(s_cache, ModuleNames::Win32u, "NtGdiMaskBlt");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiMaskBlt(
    HDC dcHandle,
    ULongPtr xDest,
    ULongPtr yDest,
    ULongPtr width,
    ULongPtr height,
    HDC dcHandle2,
    ULongPtr xSrc,
    ULongPtr ySrc,
    HBITMAP bitmapHandle,
    ULongPtr xMask,
    ULongPtr yMask,
    std::uint32_t rop,
    std::uint32_t value) noexcept
{
    const auto fn = ResolveNtGdiMaskBlt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, xDest, yDest, width, height, dcHandle2, xSrc, ySrc, bitmapHandle, xMask, yMask, rop, value);
}

/// @brief Win32k/DXGK system call `NtGdiMirrorWindowOrg` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12F6, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiMirrorWindowOrg` (0x1CEE80), ordinal 575, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiMirrorWindowOrg = ULongPtr(CBNT_NTAPI*)(HDC dcHandle);
/// @brief Dynamically resolves `NtGdiMirrorWindowOrg` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiMirrorWindowOrg, NativeError> ResolveNtGdiMirrorWindowOrg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiMirrorWindowOrg>(s_cache, ModuleNames::Win32u, "NtGdiMirrorWindowOrg");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiMirrorWindowOrg(HDC dcHandle) noexcept
{
    const auto fn = ResolveNtGdiMirrorWindowOrg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle);
}

/// @brief Win32k/DXGK system call `NtGdiModifyWorldTransform` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10C3, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param xform [in,optional] Source type `const XFORM*`.
/// @param mode [in] Source type `DWORD`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiModifyWorldTransform` (0x1930C0), ordinal 576, source `sdk_header:wingdi.h(ModifyWorldTransform)`.
using TFnNtGdiModifyWorldTransform = WinBool(CBNT_NTAPI*)(HDC hdc, const void* xform, std::uint32_t mode);
/// @brief Dynamically resolves `NtGdiModifyWorldTransform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiModifyWorldTransform, NativeError> ResolveNtGdiModifyWorldTransform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiModifyWorldTransform>(s_cache, ModuleNames::Win32u, "NtGdiModifyWorldTransform");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiModifyWorldTransform(HDC hdc, const void* xform, std::uint32_t mode) noexcept
{
    const auto fn = ResolveNtGdiModifyWorldTransform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, xform, mode);
}

/// @brief Win32k/DXGK system call `NtGdiMonoBitmap` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12F7, `sa=0`).
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiMonoBitmap` (0x189310), ordinal 577, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiMonoBitmap = ULongPtr(CBNT_NTAPI*)(void* outputBuffer);
/// @brief Dynamically resolves `NtGdiMonoBitmap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiMonoBitmap, NativeError> ResolveNtGdiMonoBitmap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiMonoBitmap>(s_cache, ModuleNames::Win32u, "NtGdiMonoBitmap");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiMonoBitmap(void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiMonoBitmap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiMoveTo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x12F8, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param x [in] Source type `LONG`.
/// @param y [in] Source type `LONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiMoveTo` (0x3591E0), ordinal 578, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiMoveTo = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, std::int32_t x, std::int32_t y, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiMoveTo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiMoveTo, NativeError> ResolveNtGdiMoveTo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiMoveTo>(s_cache, ModuleNames::Win32u, "NtGdiMoveTo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiMoveTo(HDC dcHandle, std::int32_t x, std::int32_t y, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiMoveTo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, x, y, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiOffsetClipRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12F9, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param x [in] Source type `int`.
/// @param y [in] Source type `int`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiOffsetClipRgn` (0x1D6D60), ordinal 579, source `sdk_header:wingdi.h(OffsetClipRgn)`.
using TFnNtGdiOffsetClipRgn = std::int32_t(CBNT_NTAPI*)(HDC hdc, std::int32_t x, std::int32_t y);
/// @brief Dynamically resolves `NtGdiOffsetClipRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiOffsetClipRgn, NativeError> ResolveNtGdiOffsetClipRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiOffsetClipRgn>(s_cache, ModuleNames::Win32u, "NtGdiOffsetClipRgn");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiOffsetClipRgn(HDC hdc, std::int32_t x, std::int32_t y) noexcept
{
    const auto fn = ResolveNtGdiOffsetClipRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, x, y);
}

/// @brief Win32k/DXGK system call `NtGdiOffsetRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1076, `sa=0`).
/// @param hrgn [in] Source type `HRGN`.
/// @param x [in] Source type `int`.
/// @param y [in] Source type `int`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kbase.sys!NtGdiOffsetRgn` (0x144E30), ordinal 580, source `sdk_header:wingdi.h(OffsetRgn)`.
using TFnNtGdiOffsetRgn = std::int32_t(CBNT_NTAPI*)(HRGN hrgn, std::int32_t x, std::int32_t y);
/// @brief Dynamically resolves `NtGdiOffsetRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiOffsetRgn, NativeError> ResolveNtGdiOffsetRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiOffsetRgn>(s_cache, ModuleNames::Win32u, "NtGdiOffsetRgn");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiOffsetRgn(HRGN hrgn, std::int32_t x, std::int32_t y) noexcept
{
    const auto fn = ResolveNtGdiOffsetRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hrgn, x, y);
}

/// @brief Win32k/DXGK system call `NtGdiOpenDCW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10C7, `sa=5`).
/// @param unicodeString [in,out,optional] Source type `UNICODE_STRING*`.
/// @param devicemodeW [in,out] Source type `PVOID`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param device [in] Source type `PCSTR`.
/// @param deviceLength [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param driverInfo2w [in,out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiOpenDCW` (0x588C0), ordinal 581, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiOpenDCW = ULongPtr(CBNT_NTAPI*)(
    UnicodeString* unicodeString,
    void* devicemodeW,
    ULongPtr unusedArg3,
    ULongPtr parameter,
    const char* device,
    ULongPtr deviceLength,
    ULongPtr parameter2,
    void* driverInfo2w,
    void* outputPointer);
/// @brief Dynamically resolves `NtGdiOpenDCW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiOpenDCW, NativeError> ResolveNtGdiOpenDCW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiOpenDCW>(s_cache, ModuleNames::Win32u, "NtGdiOpenDCW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiOpenDCW(
    UnicodeString* unicodeString,
    void* devicemodeW,
    ULongPtr unusedArg3,
    ULongPtr parameter,
    const char* device,
    ULongPtr deviceLength,
    ULongPtr parameter2,
    void* driverInfo2w,
    void* outputPointer) noexcept
{
    const auto fn = ResolveNtGdiOpenDCW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString, devicemodeW, unusedArg3, parameter, device, deviceLength, parameter2, driverInfo2w, outputPointer);
}

/// @brief Win32k/DXGK system call `NtGdiPATHOBJ_bEnum` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12FA, `sa=0`).
/// @param ppo [in] Source type `PATHOBJ*`.
/// @param ppd [in] Source type `PATHDATA*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiPATHOBJ_bEnum` (0x6B400), ordinal 582, source `sdk_header:wingdi.h(PATHOBJ_bEnum)`.
using TFnNtGdiPATHOBJ_bEnum = ULongPtr(CBNT_NTAPI*)(void* ppo, void* ppd);
/// @brief Dynamically resolves `NtGdiPATHOBJ_bEnum` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiPATHOBJ_bEnum, NativeError> ResolveNtGdiPATHOBJ_bEnum() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiPATHOBJ_bEnum>(s_cache, ModuleNames::Win32u, "NtGdiPATHOBJ_bEnum");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiPATHOBJ_bEnum(void* ppo, void* ppd) noexcept
{
    const auto fn = ResolveNtGdiPATHOBJ_bEnum();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppo, ppd);
}

/// @brief Win32k/DXGK system call `NtGdiPATHOBJ_bEnumClipLines` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12FB, `sa=0`).
/// @param ppo [in] Source type `PATHOBJ*`.
/// @param cb [in] Source type `ULONG`.
/// @param pcl [out] Source type `CLIPLINE*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiPATHOBJ_bEnumClipLines` (0x35DFF0), ordinal 583, source `sdk_header:wingdi.h(PATHOBJ_bEnumClipLines)`.
using TFnNtGdiPATHOBJ_bEnumClipLines = ULongPtr(CBNT_NTAPI*)(void* ppo, std::uint32_t cb, void* pcl);
/// @brief Dynamically resolves `NtGdiPATHOBJ_bEnumClipLines` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiPATHOBJ_bEnumClipLines, NativeError> ResolveNtGdiPATHOBJ_bEnumClipLines() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiPATHOBJ_bEnumClipLines>(s_cache, ModuleNames::Win32u, "NtGdiPATHOBJ_bEnumClipLines");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiPATHOBJ_bEnumClipLines(void* ppo, std::uint32_t cb, void* pcl) noexcept
{
    const auto fn = ResolveNtGdiPATHOBJ_bEnumClipLines();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppo, cb, pcl);
}

/// @brief Win32k/DXGK system call `NtGdiPATHOBJ_vEnumStart` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12FC, `sa=0`).
/// @param ppo [in] Source type `PATHOBJ*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiPATHOBJ_vEnumStart` (0x6B840), ordinal 584, source `sdk_header:wingdi.h(PATHOBJ_vEnumStart)`.
using TFnNtGdiPATHOBJ_vEnumStart = ULongPtr(CBNT_NTAPI*)(void* ppo);
/// @brief Dynamically resolves `NtGdiPATHOBJ_vEnumStart` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiPATHOBJ_vEnumStart, NativeError> ResolveNtGdiPATHOBJ_vEnumStart() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiPATHOBJ_vEnumStart>(s_cache, ModuleNames::Win32u, "NtGdiPATHOBJ_vEnumStart");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiPATHOBJ_vEnumStart(void* ppo) noexcept
{
    const auto fn = ResolveNtGdiPATHOBJ_vEnumStart();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppo);
}

/// @brief Win32k/DXGK system call `NtGdiPATHOBJ_vEnumStartClipLines` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12FD, `sa=0`).
/// @param ppo [in] Source type `PATHOBJ*`.
/// @param pco [in] Source type `CLIPOBJ*`.
/// @param pso [in] Source type `SURFOBJ*`.
/// @param pla [in] Source type `LINEATTRS*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiPATHOBJ_vEnumStartClipLines` (0x35E160), ordinal 585, source `sdk_header:wingdi.h(PATHOBJ_vEnumStartClipLines)`.
using TFnNtGdiPATHOBJ_vEnumStartClipLines = ULongPtr(CBNT_NTAPI*)(void* ppo, void* pco, void* pso, void* pla);
/// @brief Dynamically resolves `NtGdiPATHOBJ_vEnumStartClipLines` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiPATHOBJ_vEnumStartClipLines, NativeError> ResolveNtGdiPATHOBJ_vEnumStartClipLines() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiPATHOBJ_vEnumStartClipLines>(s_cache, ModuleNames::Win32u, "NtGdiPATHOBJ_vEnumStartClipLines");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiPATHOBJ_vEnumStartClipLines(void* ppo, void* pco, void* pso, void* pla) noexcept
{
    const auto fn = ResolveNtGdiPATHOBJ_vEnumStartClipLines();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppo, pco, pso, pla);
}

/// @brief Win32k/DXGK system call `NtGdiPATHOBJ_vGetBounds` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12FE, `sa=0`).
/// @param ppo [in] Source type `PATHOBJ*`.
/// @param prectfx [in] Source type `PRECTFX`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiPATHOBJ_vGetBounds` (0x6A150), ordinal 586, source `sdk_header:wingdi.h(PATHOBJ_vGetBounds)`.
using TFnNtGdiPATHOBJ_vGetBounds = ULongPtr(CBNT_NTAPI*)(void* ppo, void* prectfx);
/// @brief Dynamically resolves `NtGdiPATHOBJ_vGetBounds` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiPATHOBJ_vGetBounds, NativeError> ResolveNtGdiPATHOBJ_vGetBounds() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiPATHOBJ_vGetBounds>(s_cache, ModuleNames::Win32u, "NtGdiPATHOBJ_vGetBounds");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiPATHOBJ_vGetBounds(void* ppo, void* prectfx) noexcept
{
    const auto fn = ResolveNtGdiPATHOBJ_vGetBounds();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ppo, prectfx);
}

/// @brief Win32k/DXGK system call `NtGdiPatBlt` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1054, `sa=2`).
/// @param hdc [in] Source type `HDC`.
/// @param x [in] Source type `int`.
/// @param y [in] Source type `int`.
/// @param w [in] Source type `int`.
/// @param h [in] Source type `int`.
/// @param rop [in] Source type `DWORD`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiPatBlt` (0x134800), ordinal 587, source `sdk_header:wingdi.h(PatBlt)`.
using TFnNtGdiPatBlt = WinBool(CBNT_NTAPI*)(
    HDC hdc,
    std::int32_t x,
    std::int32_t y,
    std::int32_t w,
    std::int32_t h,
    std::uint32_t rop);
/// @brief Dynamically resolves `NtGdiPatBlt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiPatBlt, NativeError> ResolveNtGdiPatBlt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiPatBlt>(s_cache, ModuleNames::Win32u, "NtGdiPatBlt");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiPatBlt(
    HDC hdc,
    std::int32_t x,
    std::int32_t y,
    std::int32_t w,
    std::int32_t h,
    std::uint32_t rop) noexcept
{
    const auto fn = ResolveNtGdiPatBlt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, x, y, w, h, rop);
}

/// @brief Win32k/DXGK system call `NtGdiPathToRegion` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x12FF, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `HRGN`
/// @note Kernel stub: `win32kfull.sys!NtGdiPathToRegion` (0x1630D0), ordinal 588, source `sdk_header:wingdi.h(PathToRegion)`.
using TFnNtGdiPathToRegion = HRGN(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiPathToRegion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiPathToRegion, NativeError> ResolveNtGdiPathToRegion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiPathToRegion>(s_cache, ModuleNames::Win32u, "NtGdiPathToRegion");
}
[[nodiscard]] inline std::expected<HRGN, NativeError> InvokeNtGdiPathToRegion(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiPathToRegion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiPlgBlt` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1300, `sa=7`).
/// @param dcHandle [in] Source type `HDC`.
/// @param point [in] Source type `const void*`.
/// @param dcHandle2 [in] Source type `HDC`.
/// @param xSrc [in] Source type `ULONG_PTR`.
/// @param ySrc [in] Source type `ULONG_PTR`.
/// @param width [in] Source type `ULONG_PTR`.
/// @param height [in] Source type `ULONG_PTR`.
/// @param bitmapHandle [in] Source type `HBITMAP`.
/// @param xMask [in] Source type `ULONG_PTR`.
/// @param yMask [in] Source type `ULONG_PTR`.
/// @param value [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiPlgBlt` (0x3225B0), ordinal 589, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiPlgBlt = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    const void* point,
    HDC dcHandle2,
    ULongPtr xSrc,
    ULongPtr ySrc,
    ULongPtr width,
    ULongPtr height,
    HBITMAP bitmapHandle,
    ULongPtr xMask,
    ULongPtr yMask,
    std::uint32_t value);
/// @brief Dynamically resolves `NtGdiPlgBlt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiPlgBlt, NativeError> ResolveNtGdiPlgBlt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiPlgBlt>(s_cache, ModuleNames::Win32u, "NtGdiPlgBlt");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiPlgBlt(
    HDC dcHandle,
    const void* point,
    HDC dcHandle2,
    ULongPtr xSrc,
    ULongPtr ySrc,
    ULongPtr width,
    ULongPtr height,
    HBITMAP bitmapHandle,
    ULongPtr xMask,
    ULongPtr yMask,
    std::uint32_t value) noexcept
{
    const auto fn = ResolveNtGdiPlgBlt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, point, dcHandle2, xSrc, ySrc, width, height, bitmapHandle, xMask, yMask, value);
}

/// @brief Win32k/DXGK system call `NtGdiPolyDraw` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1301, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param apt [in] Source type `const POINT*`.
/// @param aj [in] Source type `const BYTE*`.
/// @param cpt [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiPolyDraw` (0x193610), ordinal 590, source `sdk_header:wingdi.h(PolyDraw)`.
using TFnNtGdiPolyDraw = WinBool(CBNT_NTAPI*)(HDC hdc, const POINT* apt, const std::uint8_t* aj, std::int32_t cpt);
/// @brief Dynamically resolves `NtGdiPolyDraw` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiPolyDraw, NativeError> ResolveNtGdiPolyDraw() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiPolyDraw>(s_cache, ModuleNames::Win32u, "NtGdiPolyDraw");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiPolyDraw(HDC hdc, const POINT* apt, const std::uint8_t* aj, std::int32_t cpt) noexcept
{
    const auto fn = ResolveNtGdiPolyDraw();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, apt, aj, cpt);
}

/// @brief Win32k/DXGK system call `NtGdiPolyPatBlt` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1068, `sa=1`).
/// @param dcHandle [in] Source type `HDC`.
/// @param x [in] Source type `ULONG`.
/// @param polypatblt [in,out,optional] Source type `PVOID`.
/// @param optionValue [in] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiPolyPatBlt` (0x93D70), ordinal 591, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiPolyPatBlt = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    std::uint32_t x,
    void* polypatblt,
    std::uint32_t optionValue,
    std::uint32_t value);
/// @brief Dynamically resolves `NtGdiPolyPatBlt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiPolyPatBlt, NativeError> ResolveNtGdiPolyPatBlt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiPolyPatBlt>(s_cache, ModuleNames::Win32u, "NtGdiPolyPatBlt");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiPolyPatBlt(
    HDC dcHandle,
    std::uint32_t x,
    void* polypatblt,
    std::uint32_t optionValue,
    std::uint32_t value) noexcept
{
    const auto fn = ResolveNtGdiPolyPatBlt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, x, polypatblt, optionValue, value);
}

/// @brief Win32k/DXGK system call `NtGdiPolyPolyDraw` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1043, `sa=1`).
/// @param dcHandle [in] Source type `HDC`.
/// @param apt [in] Source type `const void*`.
/// @param cpt [in] Source type `ULONG_PTR`.
/// @param csz [in] Source type `ULONG_PTR`.
/// @param operationClass [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiPolyPolyDraw` (0x579A0), ordinal 592, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiPolyPolyDraw = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    const void* apt,
    ULongPtr cpt,
    ULongPtr csz,
    std::uint32_t operationClass);
/// @brief Dynamically resolves `NtGdiPolyPolyDraw` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiPolyPolyDraw, NativeError> ResolveNtGdiPolyPolyDraw() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiPolyPolyDraw>(s_cache, ModuleNames::Win32u, "NtGdiPolyPolyDraw");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiPolyPolyDraw(
    HDC dcHandle,
    const void* apt,
    ULongPtr cpt,
    ULongPtr csz,
    std::uint32_t operationClass) noexcept
{
    const auto fn = ResolveNtGdiPolyPolyDraw();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, apt, cpt, csz, operationClass);
}

/// @brief Win32k/DXGK system call `NtGdiPolyTextOutW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1302, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param ppt [in] Source type `const void*`.
/// @param nstrings [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiPolyTextOutW` (0x3592B0), ordinal 593, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiPolyTextOutW = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, const void* ppt, ULongPtr nstrings, ULongPtr parameter);
/// @brief Dynamically resolves `NtGdiPolyTextOutW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiPolyTextOutW, NativeError> ResolveNtGdiPolyTextOutW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiPolyTextOutW>(s_cache, ModuleNames::Win32u, "NtGdiPolyTextOutW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiPolyTextOutW(HDC dcHandle, const void* ppt, ULongPtr nstrings, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtGdiPolyTextOutW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, ppt, nstrings, parameter);
}

/// @brief Win32k/DXGK system call `NtGdiPtInRegion` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1303, `sa=0`).
/// @param hrgn [in] Source type `HRGN`.
/// @param x [in] Source type `INT`.
/// @param y [in] Source type `INT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiPtInRegion` (0x284090), ordinal 594, source `manual_kernel_audit`.
using TFnNtGdiPtInRegion = WinBool(CBNT_NTAPI*)(HRGN hrgn, std::int32_t x, std::int32_t y);
/// @brief Dynamically resolves `NtGdiPtInRegion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiPtInRegion, NativeError> ResolveNtGdiPtInRegion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiPtInRegion>(s_cache, ModuleNames::Win32u, "NtGdiPtInRegion");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiPtInRegion(HRGN hrgn, std::int32_t x, std::int32_t y) noexcept
{
    const auto fn = ResolveNtGdiPtInRegion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hrgn, x, y);
}

/// @brief Win32k/DXGK system call `NtGdiPtVisible` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1304, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param x [in] Source type `int`.
/// @param y [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiPtVisible` (0x1F9E80), ordinal 595, source `sdk_header:wingdi.h(PtVisible)`.
using TFnNtGdiPtVisible = WinBool(CBNT_NTAPI*)(HDC hdc, std::int32_t x, std::int32_t y);
/// @brief Dynamically resolves `NtGdiPtVisible` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiPtVisible, NativeError> ResolveNtGdiPtVisible() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiPtVisible>(s_cache, ModuleNames::Win32u, "NtGdiPtVisible");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiPtVisible(HDC hdc, std::int32_t x, std::int32_t y) noexcept
{
    const auto fn = ResolveNtGdiPtVisible();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, x, y);
}

/// @brief Win32k/DXGK system call `NtGdiQueryFontAssocInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10E1, `sa=0`).
/// @param dcHandle [in,optional] Source type `HDC`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiQueryFontAssocInfo` (0x32F480), ordinal 596, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiQueryFontAssocInfo = ULongPtr(CBNT_NTAPI*)(HDC dcHandle);
/// @brief Dynamically resolves `NtGdiQueryFontAssocInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiQueryFontAssocInfo, NativeError> ResolveNtGdiQueryFontAssocInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiQueryFontAssocInfo>(s_cache, ModuleNames::Win32u, "NtGdiQueryFontAssocInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiQueryFontAssocInfo(HDC dcHandle) noexcept
{
    const auto fn = ResolveNtGdiQueryFontAssocInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle);
}

/// @brief Win32k/DXGK system call `NtGdiQueryFonts` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1305, `sa=0`).
/// @param destination [out,optional] Source type `PVOID`.
/// @param length [in] Source type `SIZE_T`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiQueryFonts` (0x359740), ordinal 597, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiQueryFonts = ULongPtr(CBNT_NTAPI*)(void* destination, SizeT length, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiQueryFonts` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiQueryFonts, NativeError> ResolveNtGdiQueryFonts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiQueryFonts>(s_cache, ModuleNames::Win32u, "NtGdiQueryFonts");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiQueryFonts(void* destination, SizeT length, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiQueryFonts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, length, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiRectInRegion` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10AF, `sa=0`).
/// @param hrgn [in] Source type `HRGN`.
/// @param rect [in,optional] Source type `const RECT*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtGdiRectInRegion` (0x58580), ordinal 598, source `sdk_header:wingdi.h(RectInRegion)`.
using TFnNtGdiRectInRegion = WinBool(CBNT_NTAPI*)(HRGN hrgn, const RECT* rect);
/// @brief Dynamically resolves `NtGdiRectInRegion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiRectInRegion, NativeError> ResolveNtGdiRectInRegion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiRectInRegion>(s_cache, ModuleNames::Win32u, "NtGdiRectInRegion");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiRectInRegion(HRGN hrgn, const RECT* rect) noexcept
{
    const auto fn = ResolveNtGdiRectInRegion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hrgn, rect);
}

/// @brief Win32k/DXGK system call `NtGdiRectVisible` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x102E, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param rect [in] Source type `const RECT*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiRectVisible` (0x134260), ordinal 599, source `sdk_header:wingdi.h(RectVisible)`.
using TFnNtGdiRectVisible = WinBool(CBNT_NTAPI*)(HDC hdc, const RECT* rect);
/// @brief Dynamically resolves `NtGdiRectVisible` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiRectVisible, NativeError> ResolveNtGdiRectVisible() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiRectVisible>(s_cache, ModuleNames::Win32u, "NtGdiRectVisible");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiRectVisible(HDC hdc, const RECT* rect) noexcept
{
    const auto fn = ResolveNtGdiRectVisible();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, rect);
}

/// @brief Win32k/DXGK system call `NtGdiRectangle` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1088, `sa=1`).
/// @param hdc [in] Source type `HDC`.
/// @param left [in] Source type `int`.
/// @param top [in] Source type `int`.
/// @param right [in] Source type `int`.
/// @param bottom [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiRectangle` (0x164210), ordinal 600, source `sdk_header:wingdi.h(Rectangle)`.
using TFnNtGdiRectangle = WinBool(CBNT_NTAPI*)(
    HDC hdc,
    std::int32_t left,
    std::int32_t top,
    std::int32_t right,
    std::int32_t bottom);
/// @brief Dynamically resolves `NtGdiRectangle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiRectangle, NativeError> ResolveNtGdiRectangle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiRectangle>(s_cache, ModuleNames::Win32u, "NtGdiRectangle");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiRectangle(
    HDC hdc,
    std::int32_t left,
    std::int32_t top,
    std::int32_t right,
    std::int32_t bottom) noexcept
{
    const auto fn = ResolveNtGdiRectangle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, left, top, right, bottom);
}

/// @brief Win32k/DXGK system call `NtGdiRemoveFontMemResourceEx` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10FE, `sa=0`).
/// @param h [in] Source type `HANDLE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiRemoveFontMemResourceEx` (0x22B0C0), ordinal 601, source `sdk_header:wingdi.h(RemoveFontMemResourceEx)`.
using TFnNtGdiRemoveFontMemResourceEx = WinBool(CBNT_NTAPI*)(NtHandle h);
/// @brief Dynamically resolves `NtGdiRemoveFontMemResourceEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiRemoveFontMemResourceEx, NativeError> ResolveNtGdiRemoveFontMemResourceEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiRemoveFontMemResourceEx>(s_cache, ModuleNames::Win32u, "NtGdiRemoveFontMemResourceEx");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiRemoveFontMemResourceEx(NtHandle h) noexcept
{
    const auto fn = ResolveNtGdiRemoveFontMemResourceEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(h);
}

/// @brief Win32k/DXGK system call `NtGdiRemoveFontResourceW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1306, `sa=2`).
/// @param string [in] Source type `PCWSTR`.
/// @param length [in] Source type `SIZE_T`.
/// @param value [in] Source type `ULONG`.
/// @param fl [in] Source type `ULONG`.
/// @param value2 [in] Source type `ULONG`.
/// @param designVector [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiRemoveFontResourceW` (0x171830), ordinal 602, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiRemoveFontResourceW = ULongPtr(CBNT_NTAPI*)(
    const wchar_t* string,
    SizeT length,
    std::uint32_t value,
    std::uint32_t fl,
    std::uint32_t value2,
    void* designVector);
/// @brief Dynamically resolves `NtGdiRemoveFontResourceW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiRemoveFontResourceW, NativeError> ResolveNtGdiRemoveFontResourceW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiRemoveFontResourceW>(s_cache, ModuleNames::Win32u, "NtGdiRemoveFontResourceW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiRemoveFontResourceW(
    const wchar_t* string,
    SizeT length,
    std::uint32_t value,
    std::uint32_t fl,
    std::uint32_t value2,
    void* designVector) noexcept
{
    const auto fn = ResolveNtGdiRemoveFontResourceW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, length, value, fl, value2, designVector);
}

/// @brief Win32k/DXGK system call `NtGdiRemoveMergeFont` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1307, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiRemoveMergeFont` (0x347D40), ordinal 603, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiRemoveMergeFont = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, ULongPtr flags);
/// @brief Dynamically resolves `NtGdiRemoveMergeFont` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiRemoveMergeFont, NativeError> ResolveNtGdiRemoveMergeFont() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiRemoveMergeFont>(s_cache, ModuleNames::Win32u, "NtGdiRemoveMergeFont");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiRemoveMergeFont(HDC dcHandle, ULongPtr flags) noexcept
{
    const auto fn = ResolveNtGdiRemoveMergeFont();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, flags);
}

/// @brief Win32k/DXGK system call `NtGdiResetDC` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1308, `sa=1`).
/// @param dcHandle [in] Source type `HDC`.
/// @param devicemodeW [in,out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param driverInfo2w [in,out] Source type `PVOID`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiResetDC` (0x2225B0), ordinal 604, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiResetDC = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    void* devicemodeW,
    void* outputPointer,
    void* driverInfo2w,
    void* outputBuffer);
/// @brief Dynamically resolves `NtGdiResetDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiResetDC, NativeError> ResolveNtGdiResetDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiResetDC>(s_cache, ModuleNames::Win32u, "NtGdiResetDC");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiResetDC(
    HDC dcHandle,
    void* devicemodeW,
    void* outputPointer,
    void* driverInfo2w,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiResetDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, devicemodeW, outputPointer, driverInfo2w, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiResizePalette` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1309, `sa=0`).
/// @param hpal [in] Source type `HPALETTE`.
/// @param n [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiResizePalette` (0x264BE0), ordinal 605, source `sdk_header:wingdi.h(ResizePalette)`.
using TFnNtGdiResizePalette = WinBool(CBNT_NTAPI*)(HPALETTE hpal, std::uint32_t n);
/// @brief Dynamically resolves `NtGdiResizePalette` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiResizePalette, NativeError> ResolveNtGdiResizePalette() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiResizePalette>(s_cache, ModuleNames::Win32u, "NtGdiResizePalette");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiResizePalette(HPALETTE hpal, std::uint32_t n) noexcept
{
    const auto fn = ResolveNtGdiResizePalette();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hpal, n);
}

/// @brief Win32k/DXGK system call `NtGdiRestoreDC` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1035, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param savedDC [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiRestoreDC` (0x199C90), ordinal 606, source `sdk_header:wingdi.h(RestoreDC)`.
using TFnNtGdiRestoreDC = WinBool(CBNT_NTAPI*)(HDC hdc, std::int32_t savedDC);
/// @brief Dynamically resolves `NtGdiRestoreDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiRestoreDC, NativeError> ResolveNtGdiRestoreDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiRestoreDC>(s_cache, ModuleNames::Win32u, "NtGdiRestoreDC");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiRestoreDC(HDC hdc, std::int32_t savedDC) noexcept
{
    const auto fn = ResolveNtGdiRestoreDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, savedDC);
}

/// @brief Win32k/DXGK system call `NtGdiRoundRect` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x130A, `sa=3`).
/// @param hdc [in] Source type `HDC`.
/// @param left [in] Source type `int`.
/// @param top [in] Source type `int`.
/// @param right [in] Source type `int`.
/// @param bottom [in] Source type `int`.
/// @param width [in] Source type `int`.
/// @param height [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiRoundRect` (0x1632A0), ordinal 607, source `sdk_header:wingdi.h(RoundRect)`.
using TFnNtGdiRoundRect = WinBool(CBNT_NTAPI*)(
    HDC hdc,
    std::int32_t left,
    std::int32_t top,
    std::int32_t right,
    std::int32_t bottom,
    std::int32_t width,
    std::int32_t height);
/// @brief Dynamically resolves `NtGdiRoundRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiRoundRect, NativeError> ResolveNtGdiRoundRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiRoundRect>(s_cache, ModuleNames::Win32u, "NtGdiRoundRect");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiRoundRect(
    HDC hdc,
    std::int32_t left,
    std::int32_t top,
    std::int32_t right,
    std::int32_t bottom,
    std::int32_t width,
    std::int32_t height) noexcept
{
    const auto fn = ResolveNtGdiRoundRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, left, top, right, bottom, width, height);
}

/// @brief Win32k/DXGK system call `NtGdiSTROBJ_bEnum` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x130B, `sa=0`).
/// @param pstro [in] Source type `STROBJ*`.
/// @param pc [in] Source type `ULONG*`.
/// @param ppgpos [in] Source type `PGLYPHPOS*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSTROBJ_bEnum` (0x226000), ordinal 608, source `sdk_header:wingdi.h(STROBJ_bEnum)`.
using TFnNtGdiSTROBJ_bEnum = ULongPtr(CBNT_NTAPI*)(void* pstro, std::uint32_t* pc, void* ppgpos);
/// @brief Dynamically resolves `NtGdiSTROBJ_bEnum` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSTROBJ_bEnum, NativeError> ResolveNtGdiSTROBJ_bEnum() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSTROBJ_bEnum>(s_cache, ModuleNames::Win32u, "NtGdiSTROBJ_bEnum");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSTROBJ_bEnum(void* pstro, std::uint32_t* pc, void* ppgpos) noexcept
{
    const auto fn = ResolveNtGdiSTROBJ_bEnum();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstro, pc, ppgpos);
}

/// @brief Win32k/DXGK system call `NtGdiSTROBJ_bEnumPositionsOnly` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x130C, `sa=0`).
/// @param pstro [in] Source type `STROBJ*`.
/// @param pc [in] Source type `ULONG*`.
/// @param ppgpos [in] Source type `PGLYPHPOS*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSTROBJ_bEnumPositionsOnly` (0x225FE0), ordinal 609, source `sdk_header:wingdi.h(STROBJ_bEnumPositionsOnly)`.
using TFnNtGdiSTROBJ_bEnumPositionsOnly = ULongPtr(CBNT_NTAPI*)(void* pstro, std::uint32_t* pc, void* ppgpos);
/// @brief Dynamically resolves `NtGdiSTROBJ_bEnumPositionsOnly` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSTROBJ_bEnumPositionsOnly, NativeError> ResolveNtGdiSTROBJ_bEnumPositionsOnly() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSTROBJ_bEnumPositionsOnly>(s_cache, ModuleNames::Win32u, "NtGdiSTROBJ_bEnumPositionsOnly");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSTROBJ_bEnumPositionsOnly(void* pstro, std::uint32_t* pc, void* ppgpos) noexcept
{
    const auto fn = ResolveNtGdiSTROBJ_bEnumPositionsOnly();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstro, pc, ppgpos);
}

/// @brief Win32k/DXGK system call `NtGdiSTROBJ_bGetAdvanceWidths` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x130D, `sa=0`).
/// @param pso [in] Source type `STROBJ*`.
/// @param first [in] Source type `ULONG`.
/// @param c [in] Source type `ULONG`.
/// @param pptqD [in] Source type `POINTQF*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSTROBJ_bGetAdvanceWidths` (0x1FB820), ordinal 610, source `sdk_header:wingdi.h(STROBJ_bGetAdvanceWidths)`.
using TFnNtGdiSTROBJ_bGetAdvanceWidths = ULongPtr(CBNT_NTAPI*)(void* pso, std::uint32_t first, std::uint32_t c, void* pptqD);
/// @brief Dynamically resolves `NtGdiSTROBJ_bGetAdvanceWidths` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSTROBJ_bGetAdvanceWidths, NativeError> ResolveNtGdiSTROBJ_bGetAdvanceWidths() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSTROBJ_bGetAdvanceWidths>(s_cache, ModuleNames::Win32u, "NtGdiSTROBJ_bGetAdvanceWidths");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSTROBJ_bGetAdvanceWidths(void* pso, std::uint32_t first, std::uint32_t c, void* pptqD) noexcept
{
    const auto fn = ResolveNtGdiSTROBJ_bGetAdvanceWidths();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pso, first, c, pptqD);
}

/// @brief Win32k/DXGK system call `NtGdiSTROBJ_dwGetCodePage` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x130E, `sa=0`).
/// @param pstro [in] Source type `STROBJ*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSTROBJ_dwGetCodePage` (0x35E290), ordinal 611, source `sdk_header:wingdi.h(STROBJ_dwGetCodePage)`.
using TFnNtGdiSTROBJ_dwGetCodePage = ULongPtr(CBNT_NTAPI*)(void* pstro);
/// @brief Dynamically resolves `NtGdiSTROBJ_dwGetCodePage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSTROBJ_dwGetCodePage, NativeError> ResolveNtGdiSTROBJ_dwGetCodePage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSTROBJ_dwGetCodePage>(s_cache, ModuleNames::Win32u, "NtGdiSTROBJ_dwGetCodePage");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSTROBJ_dwGetCodePage(void* pstro) noexcept
{
    const auto fn = ResolveNtGdiSTROBJ_dwGetCodePage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstro);
}

/// @brief Win32k/DXGK system call `NtGdiSTROBJ_vEnumStart` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x130F, `sa=0`).
/// @param pstro [in] Source type `STROBJ*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSTROBJ_vEnumStart` (0x1FB7B0), ordinal 612, source `sdk_header:wingdi.h(STROBJ_vEnumStart)`.
using TFnNtGdiSTROBJ_vEnumStart = ULongPtr(CBNT_NTAPI*)(void* pstro);
/// @brief Dynamically resolves `NtGdiSTROBJ_vEnumStart` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSTROBJ_vEnumStart, NativeError> ResolveNtGdiSTROBJ_vEnumStart() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSTROBJ_vEnumStart>(s_cache, ModuleNames::Win32u, "NtGdiSTROBJ_vEnumStart");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSTROBJ_vEnumStart(void* pstro) noexcept
{
    const auto fn = ResolveNtGdiSTROBJ_vEnumStart();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pstro);
}

/// @brief Win32k/DXGK system call `NtGdiSaveDC` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1036, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiSaveDC` (0xA9A80), ordinal 613, source `sdk_header:wingdi.h(SaveDC)`.
using TFnNtGdiSaveDC = std::int32_t(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiSaveDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSaveDC, NativeError> ResolveNtGdiSaveDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSaveDC>(s_cache, ModuleNames::Win32u, "NtGdiSaveDC");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiSaveDC(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiSaveDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiScaleRgn` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1310, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param regionHandle [in] Source type `HRGN`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiScaleRgn` (0xE0C90), ordinal 614, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiScaleRgn = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, HRGN regionHandle);
/// @brief Dynamically resolves `NtGdiScaleRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiScaleRgn, NativeError> ResolveNtGdiScaleRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiScaleRgn>(s_cache, ModuleNames::Win32u, "NtGdiScaleRgn");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiScaleRgn(HDC dcHandle, HRGN regionHandle) noexcept
{
    const auto fn = ResolveNtGdiScaleRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, regionHandle);
}

/// @brief Win32k/DXGK system call `NtGdiScaleValues` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1311, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiScaleValues` (0x359890), ordinal 615, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiScaleValues = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, void* outputBuffer, void* destination);
/// @brief Dynamically resolves `NtGdiScaleValues` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiScaleValues, NativeError> ResolveNtGdiScaleValues() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiScaleValues>(s_cache, ModuleNames::Win32u, "NtGdiScaleValues");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiScaleValues(HDC dcHandle, void* outputBuffer, void* destination) noexcept
{
    const auto fn = ResolveNtGdiScaleValues();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, outputBuffer, destination);
}

/// @brief Win32k/DXGK system call `NtGdiScaleViewportExtEx` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1312, `sa=2`).
/// @param hdc [in] Source type `HDC`.
/// @param xn [in] Source type `int`.
/// @param dx [in] Source type `int`.
/// @param yn [in] Source type `int`.
/// @param yd [in] Source type `int`.
/// @param str [in,optional] Source type `LPSIZE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiScaleViewportExtEx` (0x1CECF0), ordinal 616, source `sdk_header:wingdi.h(ScaleViewportExtEx)`.
using TFnNtGdiScaleViewportExtEx = WinBool(CBNT_NTAPI*)(
    HDC hdc,
    std::int32_t xn,
    std::int32_t dx,
    std::int32_t yn,
    std::int32_t yd,
    SIZE* str);
/// @brief Dynamically resolves `NtGdiScaleViewportExtEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiScaleViewportExtEx, NativeError> ResolveNtGdiScaleViewportExtEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiScaleViewportExtEx>(s_cache, ModuleNames::Win32u, "NtGdiScaleViewportExtEx");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiScaleViewportExtEx(
    HDC hdc,
    std::int32_t xn,
    std::int32_t dx,
    std::int32_t yn,
    std::int32_t yd,
    SIZE* str) noexcept
{
    const auto fn = ResolveNtGdiScaleViewportExtEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, xn, dx, yn, yd, str);
}

/// @brief Win32k/DXGK system call `NtGdiScaleWindowExtEx` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1313, `sa=2`).
/// @param hdc [in] Source type `HDC`.
/// @param xn [in] Source type `int`.
/// @param xd [in] Source type `int`.
/// @param yn [in] Source type `int`.
/// @param yd [in] Source type `int`.
/// @param str [in,optional] Source type `LPSIZE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiScaleWindowExtEx` (0x1CE940), ordinal 617, source `sdk_header:wingdi.h(ScaleWindowExtEx)`.
using TFnNtGdiScaleWindowExtEx = WinBool(CBNT_NTAPI*)(
    HDC hdc,
    std::int32_t xn,
    std::int32_t xd,
    std::int32_t yn,
    std::int32_t yd,
    SIZE* str);
/// @brief Dynamically resolves `NtGdiScaleWindowExtEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiScaleWindowExtEx, NativeError> ResolveNtGdiScaleWindowExtEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiScaleWindowExtEx>(s_cache, ModuleNames::Win32u, "NtGdiScaleWindowExtEx");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiScaleWindowExtEx(
    HDC hdc,
    std::int32_t xn,
    std::int32_t xd,
    std::int32_t yn,
    std::int32_t yd,
    SIZE* str) noexcept
{
    const auto fn = ResolveNtGdiScaleWindowExtEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, xn, xd, yn, yd, str);
}

/// @brief Win32k/DXGK system call `NtGdiSelectBitmap` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1009, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSelectBitmap` (0x56740), ordinal 618, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSelectBitmap = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiSelectBitmap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSelectBitmap, NativeError> ResolveNtGdiSelectBitmap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSelectBitmap>(s_cache, ModuleNames::Win32u, "NtGdiSelectBitmap");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSelectBitmap(HDC dcHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiSelectBitmap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiSelectBrush` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1314, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param brushHandle [in] Source type `HBRUSH`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSelectBrush` (0x359A00), ordinal 619, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSelectBrush = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, HBRUSH brushHandle);
/// @brief Dynamically resolves `NtGdiSelectBrush` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSelectBrush, NativeError> ResolveNtGdiSelectBrush() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSelectBrush>(s_cache, ModuleNames::Win32u, "NtGdiSelectBrush");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSelectBrush(HDC dcHandle, HBRUSH brushHandle) noexcept
{
    const auto fn = ResolveNtGdiSelectBrush();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, brushHandle);
}

/// @brief Win32k/DXGK system call `NtGdiSelectClipPath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1315, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param mode [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiSelectClipPath` (0x1619A0), ordinal 620, source `sdk_header:wingdi.h(SelectClipPath)`.
using TFnNtGdiSelectClipPath = WinBool(CBNT_NTAPI*)(HDC hdc, std::int32_t mode);
/// @brief Dynamically resolves `NtGdiSelectClipPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSelectClipPath, NativeError> ResolveNtGdiSelectClipPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSelectClipPath>(s_cache, ModuleNames::Win32u, "NtGdiSelectClipPath");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiSelectClipPath(HDC hdc, std::int32_t mode) noexcept
{
    const auto fn = ResolveNtGdiSelectClipPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, mode);
}

/// @brief Win32k/DXGK system call `NtGdiSelectFont` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1034, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSelectFont` (0x184120), ordinal 621, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSelectFont = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiSelectFont` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSelectFont, NativeError> ResolveNtGdiSelectFont() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSelectFont>(s_cache, ModuleNames::Win32u, "NtGdiSelectFont");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSelectFont(HDC dcHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiSelectFont();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiSelectPen` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1316, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param penHandle [in] Source type `HPEN`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSelectPen` (0x359A70), ordinal 622, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSelectPen = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, HPEN penHandle);
/// @brief Dynamically resolves `NtGdiSelectPen` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSelectPen, NativeError> ResolveNtGdiSelectPen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSelectPen>(s_cache, ModuleNames::Win32u, "NtGdiSelectPen");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSelectPen(HDC dcHandle, HPEN penHandle) noexcept
{
    const auto fn = ResolveNtGdiSelectPen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, penHandle);
}

/// @brief Win32k/DXGK system call `NtGdiSetBitmapAttributes` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1317, `sa=0`).
/// @param bitmapAttributesContext [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetBitmapAttributes` (0x1E4B30), ordinal 623, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSetBitmapAttributes = ULongPtr(CBNT_NTAPI*)(ULongPtr bitmapAttributesContext, ULongPtr flags);
/// @brief Dynamically resolves `NtGdiSetBitmapAttributes` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetBitmapAttributes, NativeError> ResolveNtGdiSetBitmapAttributes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetBitmapAttributes>(s_cache, ModuleNames::Win32u, "NtGdiSetBitmapAttributes");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetBitmapAttributes(ULongPtr bitmapAttributesContext, ULongPtr flags) noexcept
{
    const auto fn = ResolveNtGdiSetBitmapAttributes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitmapAttributesContext, flags);
}

/// @brief Win32k/DXGK system call `NtGdiSetBitmapBits` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10A6, `sa=0`).
/// @param hbm [in] Source type `HBITMAP`.
/// @param cb [in] Source type `DWORD`.
/// @param bits [in] Source type `const void*`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetBitmapBits` (0xE3890), ordinal 624, source `sdk_header:wingdi.h(SetBitmapBits)`.
using TFnNtGdiSetBitmapBits = std::int32_t(CBNT_NTAPI*)(HBITMAP hbm, std::uint32_t cb, const void* bits);
/// @brief Dynamically resolves `NtGdiSetBitmapBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetBitmapBits, NativeError> ResolveNtGdiSetBitmapBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetBitmapBits>(s_cache, ModuleNames::Win32u, "NtGdiSetBitmapBits");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiSetBitmapBits(HBITMAP hbm, std::uint32_t cb, const void* bits) noexcept
{
    const auto fn = ResolveNtGdiSetBitmapBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hbm, cb, bits);
}

/// @brief Win32k/DXGK system call `NtGdiSetBitmapDimension` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1102, `sa=0`).
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetBitmapDimension` (0x1F81E0), ordinal 625, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSetBitmapDimension = ULongPtr(CBNT_NTAPI*)(
    void* outputBuffer,
    ULongPtr length,
    ULongPtr parameter,
    void* outputBuffer2);
/// @brief Dynamically resolves `NtGdiSetBitmapDimension` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetBitmapDimension, NativeError> ResolveNtGdiSetBitmapDimension() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetBitmapDimension>(s_cache, ModuleNames::Win32u, "NtGdiSetBitmapDimension");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetBitmapDimension(
    void* outputBuffer,
    ULongPtr length,
    ULongPtr parameter,
    void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtGdiSetBitmapDimension();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, length, parameter, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtGdiSetBoundsRect` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10E7, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param rect [in,optional] Source type `const RECT*`.
/// @param flags [in] Source type `UINT`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetBoundsRect` (0x18BAE0), ordinal 626, source `sdk_header:wingdi.h(SetBoundsRect)`.
using TFnNtGdiSetBoundsRect = std::uint32_t(CBNT_NTAPI*)(HDC hdc, const RECT* rect, std::uint32_t flags);
/// @brief Dynamically resolves `NtGdiSetBoundsRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetBoundsRect, NativeError> ResolveNtGdiSetBoundsRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetBoundsRect>(s_cache, ModuleNames::Win32u, "NtGdiSetBoundsRect");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiSetBoundsRect(HDC hdc, const RECT* rect, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtGdiSetBoundsRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, rect, flags);
}

/// @brief Win32k/DXGK system call `NtGdiSetBrushAttributes` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1318, `sa=0`).
/// @param hbm [in] Source type `HBRUSH`.
/// @param flags [in] Source type `ULONG`.
/// @return `HBRUSH`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetBrushAttributes` (0x1D1E60), ordinal 627, source `manual_kernel_audit`.
using TFnNtGdiSetBrushAttributes = HBRUSH(CBNT_NTAPI*)(HBRUSH hbm, std::uint32_t flags);
/// @brief Dynamically resolves `NtGdiSetBrushAttributes` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetBrushAttributes, NativeError> ResolveNtGdiSetBrushAttributes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetBrushAttributes>(s_cache, ModuleNames::Win32u, "NtGdiSetBrushAttributes");
}
[[nodiscard]] inline std::expected<HBRUSH, NativeError> InvokeNtGdiSetBrushAttributes(HBRUSH hbm, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtGdiSetBrushAttributes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hbm, flags);
}

/// @brief Win32k/DXGK system call `NtGdiSetBrushOrg` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x109F, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param point [in] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetBrushOrg` (0xA9270), ordinal 628, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSetBrushOrg = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, ULongPtr parameter, ULongPtr parameter2, void* point);
/// @brief Dynamically resolves `NtGdiSetBrushOrg` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetBrushOrg, NativeError> ResolveNtGdiSetBrushOrg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetBrushOrg>(s_cache, ModuleNames::Win32u, "NtGdiSetBrushOrg");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetBrushOrg(HDC dcHandle, ULongPtr parameter, ULongPtr parameter2, void* point) noexcept
{
    const auto fn = ResolveNtGdiSetBrushOrg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, parameter, parameter2, point);
}

/// @brief Win32k/DXGK system call `NtGdiSetColorAdjustment` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1319, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param colorAdjustment [in] Source type `const COLORADJUSTMENT*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetColorAdjustment` (0x359AE0), ordinal 629, source `sdk_header:wingdi.h(SetColorAdjustment)`.
using TFnNtGdiSetColorAdjustment = WinBool(CBNT_NTAPI*)(HDC hdc, const void* colorAdjustment);
/// @brief Dynamically resolves `NtGdiSetColorAdjustment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetColorAdjustment, NativeError> ResolveNtGdiSetColorAdjustment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetColorAdjustment>(s_cache, ModuleNames::Win32u, "NtGdiSetColorAdjustment");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiSetColorAdjustment(HDC hdc, const void* colorAdjustment) noexcept
{
    const auto fn = ResolveNtGdiSetColorAdjustment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, colorAdjustment);
}

/// @brief Win32k/DXGK system call `NtGdiSetColorSpace` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x131A, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param hcs [in] Source type `HCOLORSPACE`.
/// @return `HCOLORSPACE`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetColorSpace` (0x35F820), ordinal 630, source `sdk_header:wingdi.h(SetColorSpace)`.
using TFnNtGdiSetColorSpace = HCOLORSPACE(CBNT_NTAPI*)(HDC hdc, HCOLORSPACE hcs);
/// @brief Dynamically resolves `NtGdiSetColorSpace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetColorSpace, NativeError> ResolveNtGdiSetColorSpace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetColorSpace>(s_cache, ModuleNames::Win32u, "NtGdiSetColorSpace");
}
[[nodiscard]] inline std::expected<HCOLORSPACE, NativeError> InvokeNtGdiSetColorSpace(HDC hdc, HCOLORSPACE hcs) noexcept
{
    const auto fn = ResolveNtGdiSetColorSpace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, hcs);
}

/// @brief Win32k/DXGK system call `NtGdiSetDIBitsToDeviceInternal` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1025, `sa=12`).
/// @param dcHandle [in] Source type `HDC`.
/// @param xDest [in] Source type `ULONG_PTR`.
/// @param yDest [in] Source type `ULONG_PTR`.
/// @param w [in] Source type `ULONG`.
/// @param h [in] Source type `ULONG`.
/// @param xSrc [in] Source type `ULONG_PTR`.
/// @param ySrc [in] Source type `ULONG_PTR`.
/// @param startScan [in] Source type `ULONG`.
/// @param lines [in] Source type `ULONG`.
/// @param lines2 [in,optional] Source type `ULONG`.
/// @param bitmapInfo [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param colorUse [in] Source type `ULONG`.
/// @param value [in] Source type `LONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetDIBitsToDeviceInternal` (0xE38F0), ordinal 631, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSetDIBitsToDeviceInternal = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    ULongPtr xDest,
    ULongPtr yDest,
    std::uint32_t w,
    std::uint32_t h,
    ULongPtr xSrc,
    ULongPtr ySrc,
    std::uint32_t startScan,
    std::uint32_t lines,
    std::uint32_t lines2,
    const void* bitmapInfo,
    SizeT length,
    ULongPtr parameter,
    std::uint32_t colorUse,
    std::int32_t value,
    void* outputBuffer);
/// @brief Dynamically resolves `NtGdiSetDIBitsToDeviceInternal` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetDIBitsToDeviceInternal, NativeError> ResolveNtGdiSetDIBitsToDeviceInternal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetDIBitsToDeviceInternal>(s_cache, ModuleNames::Win32u, "NtGdiSetDIBitsToDeviceInternal");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetDIBitsToDeviceInternal(
    HDC dcHandle,
    ULongPtr xDest,
    ULongPtr yDest,
    std::uint32_t w,
    std::uint32_t h,
    ULongPtr xSrc,
    ULongPtr ySrc,
    std::uint32_t startScan,
    std::uint32_t lines,
    std::uint32_t lines2,
    const void* bitmapInfo,
    SizeT length,
    ULongPtr parameter,
    std::uint32_t colorUse,
    std::int32_t value,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiSetDIBitsToDeviceInternal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, xDest, yDest, w, h, xSrc, ySrc, startScan, lines, lines2, bitmapInfo, length, parameter, colorUse, value, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiSetFontEnumeration` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1103, `sa=0`).
/// @param flags [in] Source type `ULONG`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetFontEnumeration` (0x32B2C0), ordinal 632, source `manual_kernel_audit`.
using TFnNtGdiSetFontEnumeration = std::uint32_t(CBNT_NTAPI*)(std::uint32_t flags);
/// @brief Dynamically resolves `NtGdiSetFontEnumeration` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetFontEnumeration, NativeError> ResolveNtGdiSetFontEnumeration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetFontEnumeration>(s_cache, ModuleNames::Win32u, "NtGdiSetFontEnumeration");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiSetFontEnumeration(std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtGdiSetFontEnumeration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}

/// @brief Win32k/DXGK system call `NtGdiSetFontXform` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x131B, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param value [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetFontXform` (0x1C1F50), ordinal 633, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSetFontXform = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, std::uint32_t value, std::uint32_t flags);
/// @brief Dynamically resolves `NtGdiSetFontXform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetFontXform, NativeError> ResolveNtGdiSetFontXform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetFontXform>(s_cache, ModuleNames::Win32u, "NtGdiSetFontXform");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetFontXform(HDC dcHandle, std::uint32_t value, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtGdiSetFontXform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, value, flags);
}

/// @brief Win32k/DXGK system call `NtGdiSetIcmMode` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x131C, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param value [in] Source type `ULONG`.
/// @param action [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetIcmMode` (0x180240), ordinal 634, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSetIcmMode = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, std::uint32_t value, std::uint32_t action);
/// @brief Dynamically resolves `NtGdiSetIcmMode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetIcmMode, NativeError> ResolveNtGdiSetIcmMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetIcmMode>(s_cache, ModuleNames::Win32u, "NtGdiSetIcmMode");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetIcmMode(HDC dcHandle, std::uint32_t value, std::uint32_t action) noexcept
{
    const auto fn = ResolveNtGdiSetIcmMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, value, action);
}

/// @brief Win32k/DXGK system call `NtGdiSetLayout` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x108E, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetLayout` (0x1E6DD0), ordinal 635, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSetLayout = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, ULongPtr parameter, std::uint32_t flags);
/// @brief Dynamically resolves `NtGdiSetLayout` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetLayout, NativeError> ResolveNtGdiSetLayout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetLayout>(s_cache, ModuleNames::Win32u, "NtGdiSetLayout");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetLayout(HDC dcHandle, ULongPtr parameter, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtGdiSetLayout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, parameter, flags);
}

/// @brief Win32k/DXGK system call `NtGdiSetLinkedUFIs` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x131D, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param source [in,optional] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetLinkedUFIs` (0x1F3830), ordinal 636, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSetLinkedUFIs = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, const void* source, SizeT length);
/// @brief Dynamically resolves `NtGdiSetLinkedUFIs` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetLinkedUFIs, NativeError> ResolveNtGdiSetLinkedUFIs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetLinkedUFIs>(s_cache, ModuleNames::Win32u, "NtGdiSetLinkedUFIs");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetLinkedUFIs(HDC dcHandle, const void* source, SizeT length) noexcept
{
    const auto fn = ResolveNtGdiSetLinkedUFIs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, source, length);
}

/// @brief Win32k/DXGK system call `NtGdiSetMagicColors` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x131E, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetMagicColors` (0x2840B0), ordinal 637, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSetMagicColors = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, ULongPtr parameter, ULongPtr parameter2);
/// @brief Dynamically resolves `NtGdiSetMagicColors` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetMagicColors, NativeError> ResolveNtGdiSetMagicColors() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetMagicColors>(s_cache, ModuleNames::Win32u, "NtGdiSetMagicColors");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetMagicColors(HDC dcHandle, ULongPtr parameter, ULongPtr parameter2) noexcept
{
    const auto fn = ResolveNtGdiSetMagicColors();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, parameter, parameter2);
}

/// @brief Win32k/DXGK system call `NtGdiSetMetaRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10D1, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetMetaRgn` (0x1D5E00), ordinal 638, source `sdk_header:wingdi.h(SetMetaRgn)`.
using TFnNtGdiSetMetaRgn = std::int32_t(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiSetMetaRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetMetaRgn, NativeError> ResolveNtGdiSetMetaRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetMetaRgn>(s_cache, ModuleNames::Win32u, "NtGdiSetMetaRgn");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiSetMetaRgn(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiSetMetaRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiSetMiterLimit` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10D2, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param limit [in] Source type `FLOAT`.
/// @param old [out] Source type `PFLOAT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetMiterLimit` (0x1EAAB0), ordinal 639, source `sdk_header:wingdi.h(SetMiterLimit)`.
using TFnNtGdiSetMiterLimit = WinBool(CBNT_NTAPI*)(HDC hdc, float limit, float* old);
/// @brief Dynamically resolves `NtGdiSetMiterLimit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetMiterLimit, NativeError> ResolveNtGdiSetMiterLimit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetMiterLimit>(s_cache, ModuleNames::Win32u, "NtGdiSetMiterLimit");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiSetMiterLimit(HDC hdc, float limit, float* old) noexcept
{
    const auto fn = ResolveNtGdiSetMiterLimit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, limit, old);
}

/// @brief Win32k/DXGK system call `NtGdiSetOPMSigningKeyAndSequenceNumbers` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x131F, `sa=0`).
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtGdiSetOPMSigningKeyAndSequenceNumbers` (0x76C90), ordinal 640, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtGdiSetOPMSigningKeyAndSequenceNumbers = ULongPtr(CBNT_NTAPI*)(void* outputBuffer, ULongPtr length);
/// @brief Dynamically resolves `NtGdiSetOPMSigningKeyAndSequenceNumbers` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetOPMSigningKeyAndSequenceNumbers, NativeError> ResolveNtGdiSetOPMSigningKeyAndSequenceNumbers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetOPMSigningKeyAndSequenceNumbers>(s_cache, ModuleNames::Win32u, "NtGdiSetOPMSigningKeyAndSequenceNumbers");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetOPMSigningKeyAndSequenceNumbers(void* outputBuffer, ULongPtr length) noexcept
{
    const auto fn = ResolveNtGdiSetOPMSigningKeyAndSequenceNumbers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, length);
}

/// @brief Win32k/DXGK system call `NtGdiSetPUMPDOBJ` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1320, `sa=0`).
/// @param outputValue64 [out,optional] Source type `PULONG64`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetPUMPDOBJ` (0x1F8DF0), ordinal 641, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSetPUMPDOBJ = ULongPtr(CBNT_NTAPI*)(
    std::uint64_t* outputValue64,
    ULongPtr enabled,
    void* outputPointer,
    void* outputPointer2);
/// @brief Dynamically resolves `NtGdiSetPUMPDOBJ` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetPUMPDOBJ, NativeError> ResolveNtGdiSetPUMPDOBJ() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetPUMPDOBJ>(s_cache, ModuleNames::Win32u, "NtGdiSetPUMPDOBJ");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetPUMPDOBJ(
    std::uint64_t* outputValue64,
    ULongPtr enabled,
    void* outputPointer,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveNtGdiSetPUMPDOBJ();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputValue64, enabled, outputPointer, outputPointer2);
}

/// @brief Win32k/DXGK system call `NtGdiSetPixel` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10A1, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param x [in] Source type `int`.
/// @param y [in] Source type `int`.
/// @param color [in] Source type `COLORREF`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetPixel` (0x511E0), ordinal 642, source `sdk_header:wingdi.h(SetPixel)`.
using TFnNtGdiSetPixel = std::uint32_t(CBNT_NTAPI*)(HDC hdc, std::int32_t x, std::int32_t y, std::uint32_t color);
/// @brief Dynamically resolves `NtGdiSetPixel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetPixel, NativeError> ResolveNtGdiSetPixel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetPixel>(s_cache, ModuleNames::Win32u, "NtGdiSetPixel");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiSetPixel(HDC hdc, std::int32_t x, std::int32_t y, std::uint32_t color) noexcept
{
    const auto fn = ResolveNtGdiSetPixel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, x, y, color);
}

/// @brief Win32k/DXGK system call `NtGdiSetPixelFormat` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1321, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param optionValue [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetPixelFormat` (0x35FF20), ordinal 643, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSetPixelFormat = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, std::uint32_t optionValue);
/// @brief Dynamically resolves `NtGdiSetPixelFormat` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetPixelFormat, NativeError> ResolveNtGdiSetPixelFormat() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetPixelFormat>(s_cache, ModuleNames::Win32u, "NtGdiSetPixelFormat");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetPixelFormat(HDC dcHandle, std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveNtGdiSetPixelFormat();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, optionValue);
}

/// @brief Win32k/DXGK system call `NtGdiSetRectRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1322, `sa=1`).
/// @param hrgn [in] Source type `HRGN`.
/// @param left [in] Source type `int`.
/// @param top [in] Source type `int`.
/// @param right [in] Source type `int`.
/// @param bottom [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtGdiSetRectRgn` (0x1E2DF0), ordinal 644, source `sdk_header:wingdi.h(SetRectRgn)`.
using TFnNtGdiSetRectRgn = WinBool(CBNT_NTAPI*)(
    HRGN hrgn,
    std::int32_t left,
    std::int32_t top,
    std::int32_t right,
    std::int32_t bottom);
/// @brief Dynamically resolves `NtGdiSetRectRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetRectRgn, NativeError> ResolveNtGdiSetRectRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetRectRgn>(s_cache, ModuleNames::Win32u, "NtGdiSetRectRgn");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiSetRectRgn(
    HRGN hrgn,
    std::int32_t left,
    std::int32_t top,
    std::int32_t right,
    std::int32_t bottom) noexcept
{
    const auto fn = ResolveNtGdiSetRectRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hrgn, left, top, right, bottom);
}

/// @brief Win32k/DXGK system call `NtGdiSetSizeDevice` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1323, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param enabled2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetSizeDevice` (0x1F9610), ordinal 645, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSetSizeDevice = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, ULongPtr enabled, ULongPtr enabled2);
/// @brief Dynamically resolves `NtGdiSetSizeDevice` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetSizeDevice, NativeError> ResolveNtGdiSetSizeDevice() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetSizeDevice>(s_cache, ModuleNames::Win32u, "NtGdiSetSizeDevice");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetSizeDevice(HDC dcHandle, ULongPtr enabled, ULongPtr enabled2) noexcept
{
    const auto fn = ResolveNtGdiSetSizeDevice();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, enabled, enabled2);
}

/// @brief Win32k/DXGK system call `NtGdiSetSystemPaletteUse` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1324, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param use [in] Source type `UINT`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetSystemPaletteUse` (0x359CE0), ordinal 646, source `sdk_header:wingdi.h(SetSystemPaletteUse)`.
using TFnNtGdiSetSystemPaletteUse = std::uint32_t(CBNT_NTAPI*)(HDC hdc, std::uint32_t use);
/// @brief Dynamically resolves `NtGdiSetSystemPaletteUse` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetSystemPaletteUse, NativeError> ResolveNtGdiSetSystemPaletteUse() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetSystemPaletteUse>(s_cache, ModuleNames::Win32u, "NtGdiSetSystemPaletteUse");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGdiSetSystemPaletteUse(HDC hdc, std::uint32_t use) noexcept
{
    const auto fn = ResolveNtGdiSetSystemPaletteUse();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, use);
}

/// @brief Win32k/DXGK system call `NtGdiSetTextJustification` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1325, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param extra [in] Source type `int`.
/// @param count [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetTextJustification` (0x32F2E0), ordinal 647, source `sdk_header:wingdi.h(SetTextJustification)`.
using TFnNtGdiSetTextJustification = WinBool(CBNT_NTAPI*)(HDC hdc, std::int32_t extra, std::int32_t count);
/// @brief Dynamically resolves `NtGdiSetTextJustification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetTextJustification, NativeError> ResolveNtGdiSetTextJustification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetTextJustification>(s_cache, ModuleNames::Win32u, "NtGdiSetTextJustification");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiSetTextJustification(HDC hdc, std::int32_t extra, std::int32_t count) noexcept
{
    const auto fn = ResolveNtGdiSetTextJustification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, extra, count);
}

/// @brief Win32k/DXGK system call `NtGdiSetUMPDSandboxState` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1326, `sa=0`).
/// @param umpdSandboxState [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetUMPDSandboxState` (0x35E300), ordinal 648, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSetUMPDSandboxState = ULongPtr(CBNT_NTAPI*)(ULongPtr umpdSandboxState);
/// @brief Dynamically resolves `NtGdiSetUMPDSandboxState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetUMPDSandboxState, NativeError> ResolveNtGdiSetUMPDSandboxState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetUMPDSandboxState>(s_cache, ModuleNames::Win32u, "NtGdiSetUMPDSandboxState");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetUMPDSandboxState(ULongPtr umpdSandboxState) noexcept
{
    const auto fn = ResolveNtGdiSetUMPDSandboxState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(umpdSandboxState);
}

/// @brief Win32k/DXGK system call `NtGdiSetVirtualResolution` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10D3, `sa=1`).
/// @param dcHandle [in] Source type `HDC`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param enabled2 [in,optional] Source type `ULONG_PTR`.
/// @param enabled3 [in,optional] Source type `ULONG_PTR`.
/// @param enabled4 [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiSetVirtualResolution` (0x1FB290), ordinal 649, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiSetVirtualResolution = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    ULongPtr enabled,
    ULongPtr enabled2,
    ULongPtr enabled3,
    ULongPtr enabled4);
/// @brief Dynamically resolves `NtGdiSetVirtualResolution` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSetVirtualResolution, NativeError> ResolveNtGdiSetVirtualResolution() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSetVirtualResolution>(s_cache, ModuleNames::Win32u, "NtGdiSetVirtualResolution");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiSetVirtualResolution(
    HDC dcHandle,
    ULongPtr enabled,
    ULongPtr enabled2,
    ULongPtr enabled3,
    ULongPtr enabled4) noexcept
{
    const auto fn = ResolveNtGdiSetVirtualResolution();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, enabled, enabled2, enabled3, enabled4);
}

/// @brief Win32k/DXGK system call `NtGdiStartDoc` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1327, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @param docInfo [in,optional] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param value [in] Source type `LONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiStartDoc` (0x347E10), ordinal 650, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiStartDoc = ULongPtr(CBNT_NTAPI*)(HDC dcHandle, void* docInfo, void* outputPointer, std::int32_t value);
/// @brief Dynamically resolves `NtGdiStartDoc` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiStartDoc, NativeError> ResolveNtGdiStartDoc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiStartDoc>(s_cache, ModuleNames::Win32u, "NtGdiStartDoc");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiStartDoc(HDC dcHandle, void* docInfo, void* outputPointer, std::int32_t value) noexcept
{
    const auto fn = ResolveNtGdiStartDoc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, docInfo, outputPointer, value);
}

/// @brief Win32k/DXGK system call `NtGdiStartPage` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1328, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtGdiStartPage` (0x21F690), ordinal 651, source `sdk_header:wingdi.h(StartPage)`.
using TFnNtGdiStartPage = std::int32_t(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiStartPage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiStartPage, NativeError> ResolveNtGdiStartPage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiStartPage>(s_cache, ModuleNames::Win32u, "NtGdiStartPage");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtGdiStartPage(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiStartPage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiStretchBlt` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x102C, `sa=8`).
/// @param deviceContext [in] Source type `HDC`.
/// @param xDest [in] Source type `ULONG_PTR`.
/// @param yDest [in] Source type `ULONG_PTR`.
/// @param dest [in] Source type `ULONG_PTR`.
/// @param dest2 [in] Source type `ULONG_PTR`.
/// @param hdcSrc [in] Source type `HDC`.
/// @param xSrc [in] Source type `ULONG_PTR`.
/// @param ySrc [in] Source type `ULONG_PTR`.
/// @param src [in] Source type `ULONG_PTR`.
/// @param src2 [in] Source type `ULONG_PTR`.
/// @param rop [in] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiStretchBlt` (0x94240), ordinal 652, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiStretchBlt = ULongPtr(CBNT_NTAPI*)(
    HDC deviceContext,
    ULongPtr xDest,
    ULongPtr yDest,
    ULongPtr dest,
    ULongPtr dest2,
    HDC hdcSrc,
    ULongPtr xSrc,
    ULongPtr ySrc,
    ULongPtr src,
    ULongPtr src2,
    std::uint32_t rop,
    std::uint32_t value);
/// @brief Dynamically resolves `NtGdiStretchBlt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiStretchBlt, NativeError> ResolveNtGdiStretchBlt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiStretchBlt>(s_cache, ModuleNames::Win32u, "NtGdiStretchBlt");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiStretchBlt(
    HDC deviceContext,
    ULongPtr xDest,
    ULongPtr yDest,
    ULongPtr dest,
    ULongPtr dest2,
    HDC hdcSrc,
    ULongPtr xSrc,
    ULongPtr ySrc,
    ULongPtr src,
    ULongPtr src2,
    std::uint32_t rop,
    std::uint32_t value) noexcept
{
    const auto fn = ResolveNtGdiStretchBlt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(deviceContext, xDest, yDest, dest, dest2, hdcSrc, xSrc, ySrc, src, src2, rop, value);
}

/// @brief Win32k/DXGK system call `NtGdiStretchDIBitsInternal` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1079, `sa=12`).
/// @param dcHandle [in] Source type `HDC`.
/// @param xDest [in] Source type `LONG`.
/// @param yDest [in] Source type `LONG`.
/// @param destWidth [in] Source type `LONG`.
/// @param destHeight [in] Source type `LONG`.
/// @param xSrc [in] Source type `LONG`.
/// @param ySrc [in] Source type `LONG`.
/// @param srcWidth [in] Source type `LONG`.
/// @param srcHeight [in] Source type `LONG`.
/// @param bits [in] Source type `const void*`.
/// @param bitmapInfo [in,out] Source type `PVOID`.
/// @param length [in] Source type `SIZE_T`.
/// @param rop [in] Source type `ULONG`.
/// @param length2 [in] Source type `SIZE_T`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiStretchDIBitsInternal` (0x45320), ordinal 653, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiStretchDIBitsInternal = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    std::int32_t xDest,
    std::int32_t yDest,
    std::int32_t destWidth,
    std::int32_t destHeight,
    std::int32_t xSrc,
    std::int32_t ySrc,
    std::int32_t srcWidth,
    std::int32_t srcHeight,
    const void* bits,
    void* bitmapInfo,
    SizeT length,
    std::uint32_t rop,
    SizeT length2,
    ULongPtr parameter,
    void* outputBuffer);
/// @brief Dynamically resolves `NtGdiStretchDIBitsInternal` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiStretchDIBitsInternal, NativeError> ResolveNtGdiStretchDIBitsInternal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiStretchDIBitsInternal>(s_cache, ModuleNames::Win32u, "NtGdiStretchDIBitsInternal");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiStretchDIBitsInternal(
    HDC dcHandle,
    std::int32_t xDest,
    std::int32_t yDest,
    std::int32_t destWidth,
    std::int32_t destHeight,
    std::int32_t xSrc,
    std::int32_t ySrc,
    std::int32_t srcWidth,
    std::int32_t srcHeight,
    const void* bits,
    void* bitmapInfo,
    SizeT length,
    std::uint32_t rop,
    SizeT length2,
    ULongPtr parameter,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiStretchDIBitsInternal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, xDest, yDest, destWidth, destHeight, xSrc, ySrc, srcWidth, srcHeight, bits, bitmapInfo, length, rop, length2, parameter, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiStrokeAndFillPath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1329, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiStrokeAndFillPath` (0x269050), ordinal 654, source `sdk_header:wingdi.h(StrokeAndFillPath)`.
using TFnNtGdiStrokeAndFillPath = WinBool(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiStrokeAndFillPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiStrokeAndFillPath, NativeError> ResolveNtGdiStrokeAndFillPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiStrokeAndFillPath>(s_cache, ModuleNames::Win32u, "NtGdiStrokeAndFillPath");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiStrokeAndFillPath(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiStrokeAndFillPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiStrokePath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x132A, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiStrokePath` (0x162760), ordinal 655, source `sdk_header:wingdi.h(StrokePath)`.
using TFnNtGdiStrokePath = WinBool(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiStrokePath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiStrokePath, NativeError> ResolveNtGdiStrokePath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiStrokePath>(s_cache, ModuleNames::Win32u, "NtGdiStrokePath");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiStrokePath(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiStrokePath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiSwapBuffers` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x132B, `sa=0`).
/// @param deviceContext [in] Source type `HDC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiSwapBuffers` (0x3601B0), ordinal 656, source `sdk_header:wingdi.h(SwapBuffers)`.
using TFnNtGdiSwapBuffers = WinBool(CBNT_NTAPI*)(HDC deviceContext);
/// @brief Dynamically resolves `NtGdiSwapBuffers` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiSwapBuffers, NativeError> ResolveNtGdiSwapBuffers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiSwapBuffers>(s_cache, ModuleNames::Win32u, "NtGdiSwapBuffers");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiSwapBuffers(HDC deviceContext) noexcept
{
    const auto fn = ResolveNtGdiSwapBuffers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(deviceContext);
}

/// @brief Win32k/DXGK system call `NtGdiTransformPoints` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x106B, `sa=1`).
/// @param dcHandle [in] Source type `HDC`.
/// @param point [in,out] Source type `POINT*`.
/// @param point2 [in,out] Source type `POINT*`.
/// @param destination [out] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiTransformPoints` (0x1A98B0), ordinal 657, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiTransformPoints = ULongPtr(CBNT_NTAPI*)(
    HDC dcHandle,
    POINT* point,
    POINT* point2,
    void* destination,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtGdiTransformPoints` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiTransformPoints, NativeError> ResolveNtGdiTransformPoints() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiTransformPoints>(s_cache, ModuleNames::Win32u, "NtGdiTransformPoints");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiTransformPoints(
    HDC dcHandle,
    POINT* point,
    POINT* point2,
    void* destination,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtGdiTransformPoints();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle, point, point2, destination, flags);
}

/// @brief Win32k/DXGK system call `NtGdiTransparentBlt` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x132C, `sa=7`).
/// @param hdcDest [in] Source type `HDC`.
/// @param xoriginDest [in] Source type `int`.
/// @param yoriginDest [in] Source type `int`.
/// @param widthDest [in] Source type `int`.
/// @param heightDest [in] Source type `int`.
/// @param hdcSrc [in] Source type `HDC`.
/// @param xoriginSrc [in] Source type `int`.
/// @param yoriginSrc [in] Source type `int`.
/// @param widthSrc [in] Source type `int`.
/// @param heightSrc [in] Source type `int`.
/// @param crTransparent [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiTransparentBlt` (0xE1BA0), ordinal 658, source `sdk_header:wingdi.h(TransparentBlt)`.
using TFnNtGdiTransparentBlt = WinBool(CBNT_NTAPI*)(
    HDC hdcDest,
    std::int32_t xoriginDest,
    std::int32_t yoriginDest,
    std::int32_t widthDest,
    std::int32_t heightDest,
    HDC hdcSrc,
    std::int32_t xoriginSrc,
    std::int32_t yoriginSrc,
    std::int32_t widthSrc,
    std::int32_t heightSrc,
    std::uint32_t crTransparent);
/// @brief Dynamically resolves `NtGdiTransparentBlt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiTransparentBlt, NativeError> ResolveNtGdiTransparentBlt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiTransparentBlt>(s_cache, ModuleNames::Win32u, "NtGdiTransparentBlt");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiTransparentBlt(
    HDC hdcDest,
    std::int32_t xoriginDest,
    std::int32_t yoriginDest,
    std::int32_t widthDest,
    std::int32_t heightDest,
    HDC hdcSrc,
    std::int32_t xoriginSrc,
    std::int32_t yoriginSrc,
    std::int32_t widthSrc,
    std::int32_t heightSrc,
    std::uint32_t crTransparent) noexcept
{
    const auto fn = ResolveNtGdiTransparentBlt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdcDest, xoriginDest, yoriginDest, widthDest, heightDest, hdcSrc, xoriginSrc, yoriginSrc, widthSrc, heightSrc, crTransparent);
}

/// @brief Win32k/DXGK system call `NtGdiUMPDEngFreeUserMem` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x132D, `sa=0`).
/// @param umpdEngFreeUserMemData [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiUMPDEngFreeUserMem` (0x35E340), ordinal 659, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiUMPDEngFreeUserMem = ULongPtr(CBNT_NTAPI*)(ULongPtr umpdEngFreeUserMemData);
/// @brief Dynamically resolves `NtGdiUMPDEngFreeUserMem` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiUMPDEngFreeUserMem, NativeError> ResolveNtGdiUMPDEngFreeUserMem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiUMPDEngFreeUserMem>(s_cache, ModuleNames::Win32u, "NtGdiUMPDEngFreeUserMem");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiUMPDEngFreeUserMem(ULongPtr umpdEngFreeUserMemData) noexcept
{
    const auto fn = ResolveNtGdiUMPDEngFreeUserMem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(umpdEngFreeUserMemData);
}

/// @brief Win32k/DXGK system call `NtGdiUnloadPrinterDriver` (manual-audited, Build 10.0.26340.10032 ref SSN 0x132E, `sa=0`).
/// @param driverName [in] Source type `PCWSTR`.
/// @param bufferLength [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiUnloadPrinterDriver` (0x1D1E60), ordinal 660, source `manual_kernel_audit`.
using TFnNtGdiUnloadPrinterDriver = WinBool(CBNT_NTAPI*)(const wchar_t* driverName, std::uint32_t bufferLength);
/// @brief Dynamically resolves `NtGdiUnloadPrinterDriver` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiUnloadPrinterDriver, NativeError> ResolveNtGdiUnloadPrinterDriver() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiUnloadPrinterDriver>(s_cache, ModuleNames::Win32u, "NtGdiUnloadPrinterDriver");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiUnloadPrinterDriver(const wchar_t* driverName, std::uint32_t bufferLength) noexcept
{
    const auto fn = ResolveNtGdiUnloadPrinterDriver();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(driverName, bufferLength);
}

/// @brief Win32k/DXGK system call `NtGdiUnmapMemFont` (manual-audited, Build 10.0.26340.10032 ref SSN 0x132F, `sa=0`).
/// @param fileView [in] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiUnmapMemFont` (0x2466E0), ordinal 661, source `manual_kernel_audit`.
using TFnNtGdiUnmapMemFont = WinBool(CBNT_NTAPI*)(void* fileView);
/// @brief Dynamically resolves `NtGdiUnmapMemFont` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiUnmapMemFont, NativeError> ResolveNtGdiUnmapMemFont() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiUnmapMemFont>(s_cache, ModuleNames::Win32u, "NtGdiUnmapMemFont");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiUnmapMemFont(void* fileView) noexcept
{
    const auto fn = ResolveNtGdiUnmapMemFont();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileView);
}

/// @brief Win32k/DXGK system call `NtGdiUnrealizeObject` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1086, `sa=0`).
/// @param h [in] Source type `HGDIOBJ`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiUnrealizeObject` (0x359D40), ordinal 662, source `sdk_header:wingdi.h(UnrealizeObject)`.
using TFnNtGdiUnrealizeObject = WinBool(CBNT_NTAPI*)(HGDIOBJ h);
/// @brief Dynamically resolves `NtGdiUnrealizeObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiUnrealizeObject, NativeError> ResolveNtGdiUnrealizeObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiUnrealizeObject>(s_cache, ModuleNames::Win32u, "NtGdiUnrealizeObject");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiUnrealizeObject(HGDIOBJ h) noexcept
{
    const auto fn = ResolveNtGdiUnrealizeObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(h);
}

/// @brief Win32k/DXGK system call `NtGdiUpdateColors` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1330, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiUpdateColors` (0x32DF70), ordinal 663, source `sdk_header:wingdi.h(UpdateColors)`.
using TFnNtGdiUpdateColors = WinBool(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiUpdateColors` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiUpdateColors, NativeError> ResolveNtGdiUpdateColors() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiUpdateColors>(s_cache, ModuleNames::Win32u, "NtGdiUpdateColors");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiUpdateColors(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiUpdateColors();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiUpdateTransform` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1331, `sa=0`).
/// @param dcHandle [in] Source type `HDC`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiUpdateTransform` (0x35F9B0), ordinal 664, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiUpdateTransform = ULongPtr(CBNT_NTAPI*)(HDC dcHandle);
/// @brief Dynamically resolves `NtGdiUpdateTransform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiUpdateTransform, NativeError> ResolveNtGdiUpdateTransform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiUpdateTransform>(s_cache, ModuleNames::Win32u, "NtGdiUpdateTransform");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiUpdateTransform(HDC dcHandle) noexcept
{
    const auto fn = ResolveNtGdiUpdateTransform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dcHandle);
}

/// @brief Win32k/DXGK system call `NtGdiWaitForTextReady` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1332, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiWaitForTextReady` (0x236990), ordinal 665, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtGdiWaitForTextReady = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGdiWaitForTextReady` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiWaitForTextReady, NativeError> ResolveNtGdiWaitForTextReady() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiWaitForTextReady>(s_cache, ModuleNames::Win32u, "NtGdiWaitForTextReady");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiWaitForTextReady() noexcept
{
    const auto fn = ResolveNtGdiWaitForTextReady();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtGdiWidenPath` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1333, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtGdiWidenPath` (0x162000), ordinal 666, source `sdk_header:wingdi.h(WidenPath)`.
using TFnNtGdiWidenPath = WinBool(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtGdiWidenPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiWidenPath, NativeError> ResolveNtGdiWidenPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiWidenPath>(s_cache, ModuleNames::Win32u, "NtGdiWidenPath");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtGdiWidenPath(HDC hdc) noexcept
{
    const auto fn = ResolveNtGdiWidenPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtGdiXFORMOBJ_bApplyXform` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1334, `sa=1`).
/// @param pxo [in] Source type `XFORMOBJ*`.
/// @param mode [in] Source type `ULONG`.
/// @param points [in] Source type `ULONG`.
/// @param inValue [in] Source type `PVOID`.
/// @param outValue [in] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiXFORMOBJ_bApplyXform` (0x6CA20), ordinal 667, source `sdk_header:wingdi.h(XFORMOBJ_bApplyXform)`.
using TFnNtGdiXFORMOBJ_bApplyXform = ULongPtr(CBNT_NTAPI*)(
    void* pxo,
    std::uint32_t mode,
    std::uint32_t points,
    void* inValue,
    void* outValue);
/// @brief Dynamically resolves `NtGdiXFORMOBJ_bApplyXform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiXFORMOBJ_bApplyXform, NativeError> ResolveNtGdiXFORMOBJ_bApplyXform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiXFORMOBJ_bApplyXform>(s_cache, ModuleNames::Win32u, "NtGdiXFORMOBJ_bApplyXform");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiXFORMOBJ_bApplyXform(
    void* pxo,
    std::uint32_t mode,
    std::uint32_t points,
    void* inValue,
    void* outValue) noexcept
{
    const auto fn = ResolveNtGdiXFORMOBJ_bApplyXform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pxo, mode, points, inValue, outValue);
}

/// @brief Win32k/DXGK system call `NtGdiXFORMOBJ_iGetXform` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1335, `sa=0`).
/// @param pxo [in] Source type `XFORMOBJ*`.
/// @param pxform [in] Source type `XFORML*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiXFORMOBJ_iGetXform` (0x6C480), ordinal 668, source `sdk_header:wingdi.h(XFORMOBJ_iGetXform)`.
using TFnNtGdiXFORMOBJ_iGetXform = ULongPtr(CBNT_NTAPI*)(void* pxo, void* pxform);
/// @brief Dynamically resolves `NtGdiXFORMOBJ_iGetXform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiXFORMOBJ_iGetXform, NativeError> ResolveNtGdiXFORMOBJ_iGetXform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiXFORMOBJ_iGetXform>(s_cache, ModuleNames::Win32u, "NtGdiXFORMOBJ_iGetXform");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiXFORMOBJ_iGetXform(void* pxo, void* pxform) noexcept
{
    const auto fn = ResolveNtGdiXFORMOBJ_iGetXform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pxo, pxform);
}

/// @brief Win32k/DXGK system call `NtGdiXLATEOBJ_cGetPalette` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1336, `sa=0`).
/// @param pxlo [in] Source type `XLATEOBJ*`.
/// @param pal [in] Source type `ULONG`.
/// @param pal2 [in] Source type `ULONG`.
/// @param pal3 [in] Source type `ULONG*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiXLATEOBJ_cGetPalette` (0x26A8A0), ordinal 669, source `sdk_header:wingdi.h(XLATEOBJ_cGetPalette)`.
using TFnNtGdiXLATEOBJ_cGetPalette = ULongPtr(CBNT_NTAPI*)(void* pxlo, std::uint32_t pal, std::uint32_t pal2, std::uint32_t* pal3);
/// @brief Dynamically resolves `NtGdiXLATEOBJ_cGetPalette` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiXLATEOBJ_cGetPalette, NativeError> ResolveNtGdiXLATEOBJ_cGetPalette() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiXLATEOBJ_cGetPalette>(s_cache, ModuleNames::Win32u, "NtGdiXLATEOBJ_cGetPalette");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiXLATEOBJ_cGetPalette(void* pxlo, std::uint32_t pal, std::uint32_t pal2, std::uint32_t* pal3) noexcept
{
    const auto fn = ResolveNtGdiXLATEOBJ_cGetPalette();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pxlo, pal, pal2, pal3);
}

/// @brief Win32k/DXGK system call `NtGdiXLATEOBJ_hGetColorTransform` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1338, `sa=0`).
/// @param pxlo [in] Source type `XLATEOBJ*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiXLATEOBJ_hGetColorTransform` (0x35E3F0), ordinal 670, source `sdk_header:wingdi.h(XLATEOBJ_hGetColorTransform)`.
using TFnNtGdiXLATEOBJ_hGetColorTransform = ULongPtr(CBNT_NTAPI*)(void* pxlo);
/// @brief Dynamically resolves `NtGdiXLATEOBJ_hGetColorTransform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiXLATEOBJ_hGetColorTransform, NativeError> ResolveNtGdiXLATEOBJ_hGetColorTransform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiXLATEOBJ_hGetColorTransform>(s_cache, ModuleNames::Win32u, "NtGdiXLATEOBJ_hGetColorTransform");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiXLATEOBJ_hGetColorTransform(void* pxlo) noexcept
{
    const auto fn = ResolveNtGdiXLATEOBJ_hGetColorTransform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pxlo);
}

/// @brief Win32k/DXGK system call `NtGdiXLATEOBJ_iXlate` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1339, `sa=0`).
/// @param pxlo [in] Source type `XLATEOBJ*`.
/// @param color [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtGdiXLATEOBJ_iXlate` (0x6A0D0), ordinal 671, source `sdk_header:wingdi.h(XLATEOBJ_iXlate)`.
using TFnNtGdiXLATEOBJ_iXlate = ULongPtr(CBNT_NTAPI*)(void* pxlo, std::uint32_t color);
/// @brief Dynamically resolves `NtGdiXLATEOBJ_iXlate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiXLATEOBJ_iXlate, NativeError> ResolveNtGdiXLATEOBJ_iXlate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiXLATEOBJ_iXlate>(s_cache, ModuleNames::Win32u, "NtGdiXLATEOBJ_iXlate");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtGdiXLATEOBJ_iXlate(void* pxlo, std::uint32_t color) noexcept
{
    const auto fn = ResolveNtGdiXLATEOBJ_iXlate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pxlo, color);
}

} // namespace CbNt::Native
