#pragma once

/// @file NtCrt.h
/// @brief ntdll embedded CRT, string, math, and legacy hash (A_SHA*/MD4*/MD5*) exports.
/// @note Contains 189 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"
#include "../CBNT/LegacyDigest.h"

namespace CbNt::Native
{
/// @brief Exported ntdll routine `A_SHAFinal` (manual-audited, ordinal 9, RVA 0x10B840).
/// @param context [in,out] Source type `Sha1Context*`.
/// @param digest [out] Source type `unsigned char*`.
/// @return `void`.
/// @note Completes the SHA-1 digest of the bytes already supplied through A_SHAUpdate. Final padding is included internally. Read 20 bytes in the caller's digest buffer. The routine has no status return.
/// @note Win32 callers: `crypt32!CryptHashCertificate`
using TFnA_SHAFinal = void(CBNT_NTAPI*)(Sha1Context* context, std::uint8_t* digest);
/// @brief Dynamically resolves `A_SHAFinal` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnA_SHAFinal, NativeError> ResolveA_SHAFinal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnA_SHAFinal>(s_cache, ModuleNames::NtDll, "A_SHAFinal");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeA_SHAFinal(Sha1Context* context, std::uint8_t* digest) noexcept
{
    const auto fn = ResolveA_SHAFinal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, digest);
    return {};
}

/// @brief Exported ntdll routine `A_SHAInit` (manual-audited, ordinal 10, RVA 0x10B3B0).
/// @param context [in,out] Source type `Sha1Context*`.
/// @return `void`.
/// @note Starts a new SHA-1 stream in the caller's Sha1Context. Resets the count to zero and installs the initial chaining words, discarding any partial message. There is no status result.
/// @note Win32 callers: `crypt32!CryptHashCertificate`
using TFnA_SHAInit = void(CBNT_NTAPI*)(Sha1Context* context);
/// @brief Dynamically resolves `A_SHAInit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnA_SHAInit, NativeError> ResolveA_SHAInit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnA_SHAInit>(s_cache, ModuleNames::NtDll, "A_SHAInit");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeA_SHAInit(Sha1Context* context) noexcept
{
    const auto fn = ResolveA_SHAInit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}

/// @brief Exported ntdll routine `A_SHAUpdate` (manual-audited, ordinal 11, RVA 0x10BB00).
/// @param context [in,out] Source type `Sha1Context*`.
/// @param data [in] Source type `unsigned char*`.
/// @param byteCount [in] Source type `unsigned int`.
/// @return `void`.
/// @note Appends exactly byteCount bytes from data to the SHA-1 stream. It advances the byte count, processes full 64-byte blocks and keeps the remaining bytes in context. A zero-byte update leaves the message unchanged. No status is returned.
/// @note Win32 callers: `crypt32!CryptHashCertificate`
using TFnA_SHAUpdate = void(CBNT_NTAPI*)(Sha1Context* context, std::uint8_t* data, std::uint32_t byteCount);
/// @brief Dynamically resolves `A_SHAUpdate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnA_SHAUpdate, NativeError> ResolveA_SHAUpdate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnA_SHAUpdate>(s_cache, ModuleNames::NtDll, "A_SHAUpdate");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeA_SHAUpdate(Sha1Context* context, std::uint8_t* data, std::uint32_t byteCount) noexcept
{
    const auto fn = ResolveA_SHAUpdate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, data, byteCount);
    return {};
}

/// @brief Exported ntdll routine `MD4Final` (manual-audited, ordinal 193, RVA 0x15F350).
/// @param context [in,out] Source type `Md4Context*`.
/// @return `void`.
/// @note Completes the MD4 digest of the bytes already supplied through MD4Update. Final padding is included internally. Read 16 bytes in context->digest at offset 88. The routine has no status return.
using TFnMD4Final = void(CBNT_NTAPI*)(Md4Context* context);
/// @brief Dynamically resolves `MD4Final` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnMD4Final, NativeError> ResolveMD4Final() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnMD4Final>(s_cache, ModuleNames::NtDll, "MD4Final");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeMD4Final(Md4Context* context) noexcept
{
    const auto fn = ResolveMD4Final();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}

/// @brief Exported ntdll routine `MD4Init` (manual-audited, ordinal 194, RVA 0x15F490).
/// @param context [out] Source type `Md4Context*`.
/// @return `void`.
/// @note Starts a new MD4 stream in the caller's Md4Context. Resets the count to zero and installs the initial chaining words, discarding any partial message. There is no status result.
using TFnMD4Init = void(CBNT_NTAPI*)(Md4Context* context);
/// @brief Dynamically resolves `MD4Init` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnMD4Init, NativeError> ResolveMD4Init() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnMD4Init>(s_cache, ModuleNames::NtDll, "MD4Init");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeMD4Init(Md4Context* context) noexcept
{
    const auto fn = ResolveMD4Init();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}

/// @brief Exported ntdll routine `MD4Update` (manual-audited, ordinal 195, RVA 0x15F520).
/// @param context [in,out] Source type `Md4Context*`.
/// @param data [in] Source type `const unsigned char*`.
/// @param byteCount [in] Source type `unsigned int`.
/// @return `void`.
/// @note Appends exactly byteCount bytes from data to the MD4 stream. It advances the bit count, processes full 64-byte blocks and keeps the remaining bytes in context. A zero-byte update leaves the message unchanged. No status is returned.
using TFnMD4Update = void(CBNT_NTAPI*)(Md4Context* context, const std::uint8_t* data, std::uint32_t byteCount);
/// @brief Dynamically resolves `MD4Update` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnMD4Update, NativeError> ResolveMD4Update() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnMD4Update>(s_cache, ModuleNames::NtDll, "MD4Update");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeMD4Update(Md4Context* context, const std::uint8_t* data, std::uint32_t byteCount) noexcept
{
    const auto fn = ResolveMD4Update();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, data, byteCount);
    return {};
}

/// @brief Exported ntdll routine `MD5Final` (manual-audited, ordinal 196, RVA 0x10C810).
/// @param context [in,out] Source type `Md5Context*`.
/// @return `void`.
/// @note Completes the MD5 digest of the bytes already supplied through MD5Update. Final padding is included internally. Read 16 bytes in context->digest at offset 88. The routine has no status return.
/// @note Win32 callers: `crypt32!CryptHashCertificate`
using TFnMD5Final = void(CBNT_NTAPI*)(Md5Context* context);
/// @brief Dynamically resolves `MD5Final` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnMD5Final, NativeError> ResolveMD5Final() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnMD5Final>(s_cache, ModuleNames::NtDll, "MD5Final");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeMD5Final(Md5Context* context) noexcept
{
    const auto fn = ResolveMD5Final();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}

/// @brief Exported ntdll routine `MD5Init` (manual-audited, ordinal 197, RVA 0x10AE50).
/// @param context [out] Source type `Md5Context*`.
/// @return `void`.
/// @note Starts a new MD5 stream in the caller's Md5Context. Resets the count to zero and installs the initial chaining words, discarding any partial message. There is no status result.
/// @note Win32 callers: `crypt32!CryptHashCertificate`
using TFnMD5Init = void(CBNT_NTAPI*)(Md5Context* context);
/// @brief Dynamically resolves `MD5Init` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnMD5Init, NativeError> ResolveMD5Init() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnMD5Init>(s_cache, ModuleNames::NtDll, "MD5Init");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeMD5Init(Md5Context* context) noexcept
{
    const auto fn = ResolveMD5Init();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context);
    return {};
}

/// @brief Exported ntdll routine `MD5Update` (manual-audited, ordinal 198, RVA 0x10D7D0).
/// @param context [in,out] Source type `Md5Context*`.
/// @param data [in] Source type `const unsigned char*`.
/// @param byteCount [in] Source type `unsigned int`.
/// @return `void`.
/// @note Appends exactly byteCount bytes from data to the MD5 stream. It advances the bit count, processes full 64-byte blocks and keeps the remaining bytes in context. A zero-byte update leaves the message unchanged. No status is returned.
/// @note Win32 callers: `crypt32!CryptHashCertificate`
using TFnMD5Update = void(CBNT_NTAPI*)(Md5Context* context, const std::uint8_t* data, std::uint32_t byteCount);
/// @brief Dynamically resolves `MD5Update` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnMD5Update, NativeError> ResolveMD5Update() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnMD5Update>(s_cache, ModuleNames::NtDll, "MD5Update");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeMD5Update(Md5Context* context, const std::uint8_t* data, std::uint32_t byteCount) noexcept
{
    const auto fn = ResolveMD5Update();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(context, data, byteCount);
    return {};
}

/// @brief Exported ntdll routine `_C_specific_handler` (SDK-verified, ordinal 2346, RVA 0x1276A0).
/// @param exceptionRecord [in] Source type `struct _EXCEPTION_RECORD*`.
/// @param establisherFrame [in] Source type `void*`.
/// @param contextRecord [in] Source type `struct _CONTEXT*`.
/// @param dispatcherContext [in] Source type `struct _DISPATCHER_CONTEXT*`.
/// @return `ExceptionDisposition`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinue`, `NtContinueEx`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtSetInformationThread`
using TFn_C_specific_handler = ExceptionDisposition(__cdecl*)(
    void* exceptionRecord,
    void* establisherFrame,
    void* contextRecord,
    void* dispatcherContext);
/// @brief Dynamically resolves `__C_specific_handler` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_C_specific_handler, NativeError> Resolve_C_specific_handler() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_C_specific_handler>(s_cache, ModuleNames::NtDll, "__C_specific_handler");
}
[[nodiscard]] inline std::expected<ExceptionDisposition, NativeError> Invoke_C_specific_handler(
    void* exceptionRecord,
    void* establisherFrame,
    void* contextRecord,
    void* dispatcherContext) noexcept
{
    const auto fn = Resolve_C_specific_handler();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(exceptionRecord, establisherFrame, contextRecord, dispatcherContext);
}

/// @brief Exported ntdll routine `_chkstk` (clean-room binary inference, ordinal 2347, RVA 0x16AAF0).
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=__cdecl).
using TFn_chkstk = ULongPtr(__cdecl*)();
/// @brief Dynamically resolves `__chkstk` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_chkstk, NativeError> Resolve_chkstk() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_chkstk>(s_cache, ModuleNames::NtDll, "__chkstk");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> Invoke_chkstk() noexcept
{
    const auto fn = Resolve_chkstk();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `_isascii` (SDK-verified, ordinal 2348, RVA 0x127870).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
/// @note Win32 callers: `ntdll!RtlEthernetStringToAddressA`, `ntdll!RtlIpv4StringToAddressA`, `ntdll!RtlIpv4StringToAddressExA`, `ntdll!RtlIpv6StringToAddressA`, `ntdll!RtlIpv6StringToAddressExA`, `ws2_32!inet_addr`
using TFn_isascii = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `__isascii` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_isascii, NativeError> Resolve_isascii() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_isascii>(s_cache, ModuleNames::NtDll, "__isascii");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_isascii(std::int32_t c) noexcept
{
    const auto fn = Resolve_isascii();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `_iscsym` (SDK-verified, ordinal 2349, RVA 0x127890).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
using TFn_iscsym = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `__iscsym` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_iscsym, NativeError> Resolve_iscsym() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_iscsym>(s_cache, ModuleNames::NtDll, "__iscsym");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_iscsym(std::int32_t c) noexcept
{
    const auto fn = Resolve_iscsym();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `_iscsymf` (SDK-verified, ordinal 2350, RVA 0x1278D0).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
using TFn_iscsymf = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `__iscsymf` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_iscsymf, NativeError> Resolve_iscsymf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_iscsymf>(s_cache, ModuleNames::NtDll, "__iscsymf");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_iscsymf(std::int32_t c) noexcept
{
    const auto fn = Resolve_iscsymf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `_misaligned_access` (clean-room binary inference, ordinal 2351, RVA 0xFA5F0).
/// @param misalignedAccessContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFn_misaligned_access = void(__cdecl*)(ULongPtr misalignedAccessContext, ULongPtr parameter);
/// @brief Dynamically resolves `__misaligned_access` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_misaligned_access, NativeError> Resolve_misaligned_access() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_misaligned_access>(s_cache, ModuleNames::NtDll, "__misaligned_access");
}
[[nodiscard]] inline std::expected<void, NativeError> Invoke_misaligned_access(ULongPtr misalignedAccessContext, ULongPtr parameter) noexcept
{
    const auto fn = Resolve_misaligned_access();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(misalignedAccessContext, parameter);
    return {};
}

/// @brief Exported ntdll routine `_toascii` (SDK-verified, ordinal 2352, RVA 0x127910).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
using TFn_toascii = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `__toascii` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_toascii, NativeError> Resolve_toascii() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_toascii>(s_cache, ModuleNames::NtDll, "__toascii");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_toascii(std::int32_t c) noexcept
{
    const auto fn = Resolve_toascii();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `_atoi64` (SDK-verified, ordinal 2353, RVA 0x127B30).
/// @param string [in] Source type `const char*`.
/// @return `std::int64_t`.
using TFn_atoi64 = std::int64_t(__cdecl*)(const char* string);
/// @brief Dynamically resolves `_atoi64` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_atoi64, NativeError> Resolve_atoi64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_atoi64>(s_cache, ModuleNames::NtDll, "_atoi64");
}
[[nodiscard]] inline std::expected<std::int64_t, NativeError> Invoke_atoi64(const char* string) noexcept
{
    const auto fn = Resolve_atoi64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}

/// @brief Exported ntdll routine `_errno` (SDK-verified, ordinal 2354, RVA 0x104A10).
/// @return `std::int32_t*`.
using TFn_errno = std::int32_t*(__cdecl*)();
/// @brief Dynamically resolves `_errno` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_errno, NativeError> Resolve_errno() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_errno>(s_cache, ModuleNames::NtDll, "_errno");
}
[[nodiscard]] inline std::expected<std::int32_t*, NativeError> Invoke_errno() noexcept
{
    const auto fn = Resolve_errno();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `_i64toa` (SDK-verified, ordinal 2356, RVA 0x127BA0).
/// @param value [in] Source type `LONGLONG`.
/// @param buffer [out] Source type `char*`.
/// @param radix [in] Source type `int`.
/// @return `char*`.
using TFn_i64toa = char*(__cdecl*)(std::int64_t value, char* buffer, std::int32_t radix);
/// @brief Dynamically resolves `_i64toa` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_i64toa, NativeError> Resolve_i64toa() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_i64toa>(s_cache, ModuleNames::NtDll, "_i64toa");
}
[[nodiscard]] inline std::expected<char*, NativeError> Invoke_i64toa(std::int64_t value, char* buffer, std::int32_t radix) noexcept
{
    const auto fn = Resolve_i64toa();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, radix);
}

/// @brief Exported ntdll routine `_i64toa_s` (SDK-verified, ordinal 2357, RVA 0x1325D0).
/// @param value [in] Source type `LONGLONG`.
/// @param buffer [out] Source type `char*`.
/// @param bufferCount [in] Source type `size_t`.
/// @param radix [in] Source type `int`.
/// @return `std::int32_t`.
using TFn_i64toa_s = std::int32_t(__cdecl*)(std::int64_t value, char* buffer, SizeT bufferCount, std::int32_t radix);
/// @brief Dynamically resolves `_i64toa_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_i64toa_s, NativeError> Resolve_i64toa_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_i64toa_s>(s_cache, ModuleNames::NtDll, "_i64toa_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_i64toa_s(std::int64_t value, char* buffer, SizeT bufferCount, std::int32_t radix) noexcept
{
    const auto fn = Resolve_i64toa_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, bufferCount, radix);
}

/// @brief Exported ntdll routine `_i64tow` (SDK-verified, ordinal 2358, RVA 0x127D30).
/// @param value [in] Source type `LONGLONG`.
/// @param buffer [out] Source type `wchar_t*`.
/// @param radix [in] Source type `int`.
/// @return `wchar_t*`.
using TFn_i64tow = wchar_t*(__cdecl*)(std::int64_t value, wchar_t* buffer, std::int32_t radix);
/// @brief Dynamically resolves `_i64tow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_i64tow, NativeError> Resolve_i64tow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_i64tow>(s_cache, ModuleNames::NtDll, "_i64tow");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> Invoke_i64tow(std::int64_t value, wchar_t* buffer, std::int32_t radix) noexcept
{
    const auto fn = Resolve_i64tow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, radix);
}

/// @brief Exported ntdll routine `_i64tow_s` (SDK-verified, ordinal 2359, RVA 0x1328D0).
/// @param value [in] Source type `LONGLONG`.
/// @param buffer [out] Source type `wchar_t*`.
/// @param bufferCount [in] Source type `size_t`.
/// @param radix [in] Source type `int`.
/// @return `std::int32_t`.
using TFn_i64tow_s = std::int32_t(__cdecl*)(
    std::int64_t value,
    wchar_t* buffer,
    SizeT bufferCount,
    std::int32_t radix);
/// @brief Dynamically resolves `_i64tow_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_i64tow_s, NativeError> Resolve_i64tow_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_i64tow_s>(s_cache, ModuleNames::NtDll, "_i64tow_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_i64tow_s(
    std::int64_t value,
    wchar_t* buffer,
    SizeT bufferCount,
    std::int32_t radix) noexcept
{
    const auto fn = Resolve_i64tow_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, bufferCount, radix);
}

/// @brief Exported ntdll routine `_itoa` (PDB-IPI-verified, ordinal 2360, RVA 0x127BD0).
/// @param value [in] Source type `int`.
/// @param buffer [out] Source type `char*`.
/// @param radix [in] Source type `int`.
/// @return `char*`.
using TFn_itoa = char*(__cdecl*)(std::int32_t value, char* buffer, std::int32_t radix);
/// @brief Dynamically resolves `_itoa` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_itoa, NativeError> Resolve_itoa() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_itoa>(s_cache, ModuleNames::NtDll, "_itoa");
}
[[nodiscard]] inline std::expected<char*, NativeError> Invoke_itoa(std::int32_t value, char* buffer, std::int32_t radix) noexcept
{
    const auto fn = Resolve_itoa();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, radix);
}

/// @brief Exported ntdll routine `_itoa_s` (SDK-verified, ordinal 2361, RVA 0x132600).
/// @param value [in] Source type `int`.
/// @param buffer [out] Source type `char*`.
/// @param bufferCount [in] Source type `size_t`.
/// @param radix [in] Source type `int`.
/// @return `std::int32_t`.
using TFn_itoa_s = std::int32_t(__cdecl*)(std::int32_t value, char* buffer, SizeT bufferCount, std::int32_t radix);
/// @brief Dynamically resolves `_itoa_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_itoa_s, NativeError> Resolve_itoa_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_itoa_s>(s_cache, ModuleNames::NtDll, "_itoa_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_itoa_s(std::int32_t value, char* buffer, SizeT bufferCount, std::int32_t radix) noexcept
{
    const auto fn = Resolve_itoa_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, bufferCount, radix);
}

/// @brief Exported ntdll routine `_itow` (PDB-IPI-verified, ordinal 2362, RVA 0x127D60).
/// @param value [in] Source type `int`.
/// @param buffer [out] Source type `wchar_t*`.
/// @param radix [in] Source type `int`.
/// @return `wchar_t*`.
using TFn_itow = wchar_t*(__cdecl*)(std::int32_t value, wchar_t* buffer, std::int32_t radix);
/// @brief Dynamically resolves `_itow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_itow, NativeError> Resolve_itow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_itow>(s_cache, ModuleNames::NtDll, "_itow");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> Invoke_itow(std::int32_t value, wchar_t* buffer, std::int32_t radix) noexcept
{
    const auto fn = Resolve_itow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, radix);
}

/// @brief Exported ntdll routine `_itow_s` (SDK-verified, ordinal 2363, RVA 0x132900).
/// @param value [in] Source type `int`.
/// @param buffer [out] Source type `wchar_t*`.
/// @param bufferCount [in] Source type `size_t`.
/// @param radix [in] Source type `int`.
/// @return `std::int32_t`.
/// @note Win32 callers: `kernelbase!Internal_EnumSystemLanguageGroups`, `wintrust!CryptCATCDFEnumCatAttributes`
using TFn_itow_s = std::int32_t(__cdecl*)(
    std::int32_t value,
    wchar_t* buffer,
    SizeT bufferCount,
    std::int32_t radix);
/// @brief Dynamically resolves `_itow_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_itow_s, NativeError> Resolve_itow_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_itow_s>(s_cache, ModuleNames::NtDll, "_itow_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_itow_s(
    std::int32_t value,
    wchar_t* buffer,
    SizeT bufferCount,
    std::int32_t radix) noexcept
{
    const auto fn = Resolve_itow_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, bufferCount, radix);
}

/// @brief Exported ntdll routine `_lfind` (SDK-verified, ordinal 2364, RVA 0x127F00).
/// @param key [in] Source type `const void*`.
/// @param numOfElements [in] Source type `PVOID`.
/// @param numOfElements2 [out] Source type `unsigned int*`.
/// @param sizeOfElements [in] Source type `unsigned int`.
/// @param compareFunction [in] Source type `_CoreCrtNonSecureSearchSortCompareFunction`.
/// @return `void*`.
using TFn_lfind = void*(__cdecl*)(
    const void* key,
    void* numOfElements,
    std::uint32_t* numOfElements2,
    std::uint32_t sizeOfElements,
    ULongPtr compareFunction);
/// @brief Dynamically resolves `_lfind` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_lfind, NativeError> Resolve_lfind() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_lfind>(s_cache, ModuleNames::NtDll, "_lfind");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invoke_lfind(
    const void* key,
    void* numOfElements,
    std::uint32_t* numOfElements2,
    std::uint32_t sizeOfElements,
    ULongPtr compareFunction) noexcept
{
    const auto fn = Resolve_lfind();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, numOfElements, numOfElements2, sizeOfElements, compareFunction);
}

/// @brief Exported ntdll routine `_local_unwind` (PDB-IPI-verified, ordinal 2365, RVA 0x127FB0).
/// @param buffer [in,out] Source type `PVOID`.
/// @param buffer2 [in,out] Source type `PVOID`.
/// @return `void`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinue`, `NtContinueEx`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtSetInformationThread`
/// @note Win32 callers: `combase!CoGetStandardMarshal`, `combase!CoLockObjectExternal`, `kernel32!LoadModule`, `kernelbase!CreateProcessInternalW`
using TFn_local_unwind = void(__cdecl*)(void* buffer, void* buffer2);
/// @brief Dynamically resolves `_local_unwind` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_local_unwind, NativeError> Resolve_local_unwind() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_local_unwind>(s_cache, ModuleNames::NtDll, "_local_unwind");
}
[[nodiscard]] inline std::expected<void, NativeError> Invoke_local_unwind(void* buffer, void* buffer2) noexcept
{
    const auto fn = Resolve_local_unwind();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(buffer, buffer2);
    return {};
}

/// @brief Exported ntdll routine `_ltoa` (PDB-IPI-verified, ordinal 2366, RVA 0x127BD0).
/// @param value [in] Source type `long`.
/// @param buffer [out] Source type `char*`.
/// @param radix [in] Source type `int`.
/// @return `char*`.
using TFn_ltoa = char*(__cdecl*)(std::int32_t value, char* buffer, std::int32_t radix);
/// @brief Dynamically resolves `_ltoa` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_ltoa, NativeError> Resolve_ltoa() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_ltoa>(s_cache, ModuleNames::NtDll, "_ltoa");
}
[[nodiscard]] inline std::expected<char*, NativeError> Invoke_ltoa(std::int32_t value, char* buffer, std::int32_t radix) noexcept
{
    const auto fn = Resolve_ltoa();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, radix);
}

/// @brief Exported ntdll routine `_ltoa_s` (SDK-verified, ordinal 2367, RVA 0x132600).
/// @param value [in] Source type `long`.
/// @param buffer [out] Source type `char*`.
/// @param bufferCount [in] Source type `size_t`.
/// @param radix [in] Source type `int`.
/// @return `std::int32_t`.
using TFn_ltoa_s = std::int32_t(__cdecl*)(std::int32_t value, char* buffer, SizeT bufferCount, std::int32_t radix);
/// @brief Dynamically resolves `_ltoa_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_ltoa_s, NativeError> Resolve_ltoa_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_ltoa_s>(s_cache, ModuleNames::NtDll, "_ltoa_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_ltoa_s(std::int32_t value, char* buffer, SizeT bufferCount, std::int32_t radix) noexcept
{
    const auto fn = Resolve_ltoa_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, bufferCount, radix);
}

/// @brief Exported ntdll routine `_ltow` (PDB-IPI-verified, ordinal 2368, RVA 0x127D60).
/// @param value [in] Source type `long`.
/// @param buffer [out] Source type `wchar_t*`.
/// @param radix [in] Source type `int`.
/// @return `wchar_t*`.
using TFn_ltow = wchar_t*(__cdecl*)(std::int32_t value, wchar_t* buffer, std::int32_t radix);
/// @brief Dynamically resolves `_ltow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_ltow, NativeError> Resolve_ltow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_ltow>(s_cache, ModuleNames::NtDll, "_ltow");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> Invoke_ltow(std::int32_t value, wchar_t* buffer, std::int32_t radix) noexcept
{
    const auto fn = Resolve_ltow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, radix);
}

/// @brief Exported ntdll routine `_ltow_s` (SDK-verified, ordinal 2369, RVA 0x132900).
/// @param value [in] Source type `long`.
/// @param buffer [out] Source type `wchar_t*`.
/// @param bufferCount [in] Source type `size_t`.
/// @param radix [in] Source type `int`.
/// @return `std::int32_t`.
using TFn_ltow_s = std::int32_t(__cdecl*)(
    std::int32_t value,
    wchar_t* buffer,
    SizeT bufferCount,
    std::int32_t radix);
/// @brief Dynamically resolves `_ltow_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_ltow_s, NativeError> Resolve_ltow_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_ltow_s>(s_cache, ModuleNames::NtDll, "_ltow_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_ltow_s(
    std::int32_t value,
    wchar_t* buffer,
    SizeT bufferCount,
    std::int32_t radix) noexcept
{
    const auto fn = Resolve_ltow_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, bufferCount, radix);
}

/// @brief Exported ntdll routine `_makepath_s` (SDK-verified, ordinal 2370, RVA 0x132BF0).
/// @param buffer [out] Source type `char*`.
/// @param bufferCount [in] Source type `size_t`.
/// @param drive [in] Source type `const char*`.
/// @param dir [out] Source type `char*`.
/// @param filename [in] Source type `const char*`.
/// @param ext [out,optional] Source type `char*`.
/// @return `std::int32_t`.
using TFn_makepath_s = std::int32_t(__cdecl*)(
    char* buffer,
    SizeT bufferCount,
    const char* drive,
    char* dir,
    const char* filename,
    char* ext);
/// @brief Dynamically resolves `_makepath_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_makepath_s, NativeError> Resolve_makepath_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_makepath_s>(s_cache, ModuleNames::NtDll, "_makepath_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_makepath_s(
    char* buffer,
    SizeT bufferCount,
    const char* drive,
    char* dir,
    const char* filename,
    char* ext) noexcept
{
    const auto fn = Resolve_makepath_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, bufferCount, drive, dir, filename, ext);
}

/// @brief Exported ntdll routine `_memccpy` (SDK-verified, ordinal 2371, RVA 0x127FE0).
/// @param dst [out] Source type `void*`.
/// @param src [in] Source type `const void*`.
/// @param val [in] Source type `int`.
/// @param maxCount [in] Source type `size_t`.
/// @return `void*`.
using TFn_memccpy = void*(__cdecl*)(void* dst, const void* src, std::int32_t val, SizeT maxCount);
/// @brief Dynamically resolves `_memccpy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_memccpy, NativeError> Resolve_memccpy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_memccpy>(s_cache, ModuleNames::NtDll, "_memccpy");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invoke_memccpy(void* dst, const void* src, std::int32_t val, SizeT maxCount) noexcept
{
    const auto fn = Resolve_memccpy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dst, src, val, maxCount);
}

/// @brief Exported ntdll routine `_memicmp` (SDK-verified, ordinal 2372, RVA 0x128080).
/// @param buf1 [in] Source type `const void*`.
/// @param buf2 [in] Source type `const void*`.
/// @param size [in] Source type `size_t`.
/// @return `std::int32_t`.
using TFn_memicmp = std::int32_t(__cdecl*)(const void* buf1, const void* buf2, SizeT size);
/// @brief Dynamically resolves `_memicmp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_memicmp, NativeError> Resolve_memicmp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_memicmp>(s_cache, ModuleNames::NtDll, "_memicmp");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_memicmp(const void* buf1, const void* buf2, SizeT size) noexcept
{
    const auto fn = Resolve_memicmp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buf1, buf2, size);
}

/// @brief Exported ntdll routine `_setjmp` (clean-room binary inference, ordinal 2373, RVA 0x16B880).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=__cdecl).
using TFn_setjmp = ULongPtr(__cdecl*)(void* objectPointer);
/// @brief Dynamically resolves `_setjmp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_setjmp, NativeError> Resolve_setjmp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_setjmp>(s_cache, ModuleNames::NtDll, "_setjmp");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> Invoke_setjmp(void* objectPointer) noexcept
{
    const auto fn = Resolve_setjmp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `_setjmpex` (clean-room binary inference, ordinal 2374, RVA 0x16B940).
/// @param outputStruct [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=__cdecl).
using TFn_setjmpex = ULongPtr(__cdecl*)(void* outputStruct, ULongPtr parameter);
/// @brief Dynamically resolves `_setjmpex` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_setjmpex, NativeError> Resolve_setjmpex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_setjmpex>(s_cache, ModuleNames::NtDll, "_setjmpex");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> Invoke_setjmpex(void* outputStruct, ULongPtr parameter) noexcept
{
    const auto fn = Resolve_setjmpex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputStruct, parameter);
}

/// @brief Exported ntdll routine `_snprintf` (manual-audited, ordinal 2375, RVA 0x1280A0).
/// @param destination [out,optional] Source type `PSTR`.
/// @param maxCount [in] Source type `SIZE_T`.
/// @param format [in] Source type `PCSTR`.
/// @return `std::int32_t`.
/// @note Writes at most MaxCount bytes. A full buffer need not end in a zero. A null Destination with zero MaxCount measures the result.
using TFn_snprintf = std::int32_t(__cdecl*)(char* destination, SizeT maxCount, const char* format, ...);
/// @brief Dynamically resolves `_snprintf` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_snprintf, NativeError> Resolve_snprintf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_snprintf>(s_cache, ModuleNames::NtDll, "_snprintf");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_snprintf(
    char* destination,
    SizeT maxCount,
    const char* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = Resolve_snprintf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, maxCount, format, arguments...);
}

/// @brief Exported ntdll routine `_snprintf_s` (manual-audited, ordinal 2376, RVA 0x132D50).
/// @param destination [out,optional] Source type `PSTR`.
/// @param capacity [in] Source type `SIZE_T`.
/// @param maxCount [in] Source type `SIZE_T`.
/// @param format [in] Source type `PCSTR`.
/// @return `std::int32_t`.
/// @note Capacity counts the destination in bytes. MaxCount limits text before the terminator. When both limits are zero Destination may be null.
/// @note Win32 callers: `ntdll!RtlIncrementCorrelationVector`
using TFn_snprintf_s = std::int32_t(__cdecl*)(
    char* destination,
    SizeT capacity,
    SizeT maxCount,
    const char* format,
    ...);
/// @brief Dynamically resolves `_snprintf_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_snprintf_s, NativeError> Resolve_snprintf_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_snprintf_s>(s_cache, ModuleNames::NtDll, "_snprintf_s");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_snprintf_s(
    char* destination,
    SizeT capacity,
    SizeT maxCount,
    const char* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = Resolve_snprintf_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, capacity, maxCount, format, arguments...);
}

/// @brief Exported ntdll routine `_snscanf_s` (manual-audited, ordinal 2377, RVA 0x132E20).
/// @param input [in] Source type `PCSTR`.
/// @param maxCount [in] Source type `SIZE_T`.
/// @param format [in] Source type `PCSTR`.
/// @return `std::int32_t`.
/// @note Reads at most MaxCount bytes from the input. String destinations need explicit sizes.
using TFn_snscanf_s = std::int32_t(__cdecl*)(const char* input, SizeT maxCount, const char* format, ...);
/// @brief Dynamically resolves `_snscanf_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_snscanf_s, NativeError> Resolve_snscanf_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_snscanf_s>(s_cache, ModuleNames::NtDll, "_snscanf_s");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_snscanf_s(
    const char* input,
    SizeT maxCount,
    const char* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = Resolve_snscanf_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(input, maxCount, format, arguments...);
}

/// @brief Exported ntdll routine `_snwprintf` (manual-audited, ordinal 2378, RVA 0x128160).
/// @param destination [out,optional] Source type `PWSTR`.
/// @param maxCount [in] Source type `SIZE_T`.
/// @param format [in] Source type `PCWSTR`.
/// @return `std::int32_t`.
/// @note Writes at most MaxCount wide characters. A full buffer need not end in a zero. A null Destination with zero MaxCount measures the result.
using TFn_snwprintf = std::int32_t(__cdecl*)(wchar_t* destination, SizeT maxCount, const wchar_t* format, ...);
/// @brief Dynamically resolves `_snwprintf` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_snwprintf, NativeError> Resolve_snwprintf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_snwprintf>(s_cache, ModuleNames::NtDll, "_snwprintf");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_snwprintf(
    wchar_t* destination,
    SizeT maxCount,
    const wchar_t* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = Resolve_snwprintf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, maxCount, format, arguments...);
}

/// @brief Exported ntdll routine `_snwprintf_s` (manual-audited, ordinal 2379, RVA 0x132E60).
/// @param destination [out,optional] Source type `PWSTR`.
/// @param capacity [in] Source type `SIZE_T`.
/// @param maxCount [in] Source type `SIZE_T`.
/// @param format [in] Source type `PCWSTR`.
/// @return `std::int32_t`.
/// @note Capacity counts the destination in wide characters. MaxCount limits text before the terminator. When both limits are zero Destination may be null.
using TFn_snwprintf_s = std::int32_t(__cdecl*)(
    wchar_t* destination,
    SizeT capacity,
    SizeT maxCount,
    const wchar_t* format,
    ...);
/// @brief Dynamically resolves `_snwprintf_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_snwprintf_s, NativeError> Resolve_snwprintf_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_snwprintf_s>(s_cache, ModuleNames::NtDll, "_snwprintf_s");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_snwprintf_s(
    wchar_t* destination,
    SizeT capacity,
    SizeT maxCount,
    const wchar_t* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = Resolve_snwprintf_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, capacity, maxCount, format, arguments...);
}

/// @brief Exported ntdll routine `_snwscanf_s` (manual-audited, ordinal 2380, RVA 0x132F40).
/// @param input [in] Source type `PCWSTR`.
/// @param maxCount [in] Source type `SIZE_T`.
/// @param format [in] Source type `PCWSTR`.
/// @return `std::int32_t`.
/// @note Reads at most MaxCount wide characters from the input. String destinations need explicit sizes.
using TFn_snwscanf_s = std::int32_t(__cdecl*)(const wchar_t* input, SizeT maxCount, const wchar_t* format, ...);
/// @brief Dynamically resolves `_snwscanf_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_snwscanf_s, NativeError> Resolve_snwscanf_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_snwscanf_s>(s_cache, ModuleNames::NtDll, "_snwscanf_s");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_snwscanf_s(
    const wchar_t* input,
    SizeT maxCount,
    const wchar_t* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = Resolve_snwscanf_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(input, maxCount, format, arguments...);
}

/// @brief Exported ntdll routine `_splitpath` (SDK-verified, ordinal 2381, RVA 0x128250).
/// @param fullPath [in] Source type `const char*`.
/// @param drive [in] Source type `char*`.
/// @param dir [in] Source type `char*`.
/// @param filename [in] Source type `char*`.
/// @param ext [in] Source type `char*`.
/// @return `void`.
using TFn_splitpath = void(__cdecl*)(const char* fullPath, char* drive, char* dir, char* filename, char* ext);
/// @brief Dynamically resolves `_splitpath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_splitpath, NativeError> Resolve_splitpath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_splitpath>(s_cache, ModuleNames::NtDll, "_splitpath");
}
[[nodiscard]] inline std::expected<void, NativeError> Invoke_splitpath(const char* fullPath, char* drive, char* dir, char* filename, char* ext) noexcept
{
    const auto fn = Resolve_splitpath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(fullPath, drive, dir, filename, ext);
    return {};
}

/// @brief Exported ntdll routine `_splitpath_s` (SDK-verified, ordinal 2382, RVA 0x132F80).
/// @param fullPath [out,optional] Source type `char*`.
/// @param drive [out,optional] Source type `char*`.
/// @param driveCount [in] Source type `size_t`.
/// @param dir [out,optional] Source type `char*`.
/// @param dirCount [in] Source type `size_t`.
/// @param filename [out,optional] Source type `char*`.
/// @param filenameCount [in] Source type `size_t`.
/// @param ext [out,optional] Source type `char*`.
/// @param extCount [in] Source type `size_t`.
/// @return `std::int32_t`.
using TFn_splitpath_s = std::int32_t(__cdecl*)(
    char* fullPath,
    char* drive,
    SizeT driveCount,
    char* dir,
    SizeT dirCount,
    char* filename,
    SizeT filenameCount,
    char* ext,
    SizeT extCount);
/// @brief Dynamically resolves `_splitpath_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_splitpath_s, NativeError> Resolve_splitpath_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_splitpath_s>(s_cache, ModuleNames::NtDll, "_splitpath_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_splitpath_s(
    char* fullPath,
    char* drive,
    SizeT driveCount,
    char* dir,
    SizeT dirCount,
    char* filename,
    SizeT filenameCount,
    char* ext,
    SizeT extCount) noexcept
{
    const auto fn = Resolve_splitpath_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fullPath, drive, driveCount, dir, dirCount, filename, filenameCount, ext, extCount);
}

/// @brief Exported ntdll routine `_strcmpi` (SDK-verified, ordinal 2383, RVA 0x1285B0).
/// @param string1 [in] Source type `const char*`.
/// @param string2 [in] Source type `const char*`.
/// @return `std::int32_t`.
using TFn_strcmpi = std::int32_t(__cdecl*)(const char* string1, const char* string2);
/// @brief Dynamically resolves `_strcmpi` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_strcmpi, NativeError> Resolve_strcmpi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_strcmpi>(s_cache, ModuleNames::NtDll, "_strcmpi");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_strcmpi(const char* string1, const char* string2) noexcept
{
    const auto fn = Resolve_strcmpi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2);
}

/// @brief Exported ntdll routine `_stricmp` (SDK-verified, ordinal 2384, RVA 0x1285B0).
/// @param string1 [in] Source type `const char*`.
/// @param string2 [in] Source type `const char*`.
/// @return `std::int32_t`.
/// @note Win32 callers: `kernelbase!ChrCmpIA`, `kernelbase!LoadLibraryA`, `kernelbase!StrChrIA`, `kernelbase!lstrcmpi`, `sechost!ControlTraceA`, `sechost!StartTraceA`
using TFn_stricmp = std::int32_t(__cdecl*)(const char* string1, const char* string2);
/// @brief Dynamically resolves `_stricmp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_stricmp, NativeError> Resolve_stricmp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_stricmp>(s_cache, ModuleNames::NtDll, "_stricmp");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_stricmp(const char* string1, const char* string2) noexcept
{
    const auto fn = Resolve_stricmp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2);
}

/// @brief Exported ntdll routine `_strlwr` (PDB-IPI-verified, ordinal 2385, RVA 0x1285C0).
/// @param string [in,out] Source type `PSTR`.
/// @return `char*`.
using TFn_strlwr = char*(__cdecl*)(char* string);
/// @brief Dynamically resolves `_strlwr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_strlwr, NativeError> Resolve_strlwr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_strlwr>(s_cache, ModuleNames::NtDll, "_strlwr");
}
[[nodiscard]] inline std::expected<char*, NativeError> Invoke_strlwr(char* string) noexcept
{
    const auto fn = Resolve_strlwr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}

/// @brief Exported ntdll routine `_strlwr_s` (SDK-verified, ordinal 2386, RVA 0x1285F0).
/// @param string [out,optional] Source type `char*`.
/// @param size [in] Source type `size_t`.
/// @return `std::int32_t`.
using TFn_strlwr_s = std::int32_t(__cdecl*)(char* string, SizeT size);
/// @brief Dynamically resolves `_strlwr_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_strlwr_s, NativeError> Resolve_strlwr_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_strlwr_s>(s_cache, ModuleNames::NtDll, "_strlwr_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_strlwr_s(char* string, SizeT size) noexcept
{
    const auto fn = Resolve_strlwr_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, size);
}

/// @brief Exported ntdll routine `_strnicmp` (SDK-verified, ordinal 2387, RVA 0x1286C0).
/// @param string1 [in] Source type `const char*`.
/// @param string2 [in] Source type `const char*`.
/// @param maxCount [in] Source type `size_t`.
/// @return `std::int32_t`.
using TFn_strnicmp = std::int32_t(__cdecl*)(const char* string1, const char* string2, SizeT maxCount);
/// @brief Dynamically resolves `_strnicmp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_strnicmp, NativeError> Resolve_strnicmp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_strnicmp>(s_cache, ModuleNames::NtDll, "_strnicmp");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_strnicmp(const char* string1, const char* string2, SizeT maxCount) noexcept
{
    const auto fn = Resolve_strnicmp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2, maxCount);
}

/// @brief Exported ntdll routine `_strnset_s` (SDK-verified, ordinal 2388, RVA 0x133220).
/// @param string [out,optional] Source type `char*`.
/// @param sizeInBytes [in] Source type `size_t`.
/// @param value [in] Source type `int`.
/// @param maxCount [in] Source type `size_t`.
/// @return `std::int32_t`.
using TFn_strnset_s = std::int32_t(__cdecl*)(char* string, SizeT sizeInBytes, std::int32_t value, SizeT maxCount);
/// @brief Dynamically resolves `_strnset_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_strnset_s, NativeError> Resolve_strnset_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_strnset_s>(s_cache, ModuleNames::NtDll, "_strnset_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_strnset_s(char* string, SizeT sizeInBytes, std::int32_t value, SizeT maxCount) noexcept
{
    const auto fn = Resolve_strnset_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, sizeInBytes, value, maxCount);
}

/// @brief Exported ntdll routine `_strset_s` (SDK-verified, ordinal 2389, RVA 0x1332B0).
/// @param destination [out] Source type `char*`.
/// @param destinationSize [in] Source type `size_t`.
/// @param value [in] Source type `int`.
/// @return `std::int32_t`.
using TFn_strset_s = std::int32_t(__cdecl*)(char* destination, SizeT destinationSize, std::int32_t value);
/// @brief Dynamically resolves `_strset_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_strset_s, NativeError> Resolve_strset_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_strset_s>(s_cache, ModuleNames::NtDll, "_strset_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_strset_s(char* destination, SizeT destinationSize, std::int32_t value) noexcept
{
    const auto fn = Resolve_strset_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, destinationSize, value);
}

/// @brief Exported ntdll routine `_strupr` (PDB-IPI-verified, ordinal 2390, RVA 0x1286D0).
/// @param string [in,out,optional] Source type `PSTR`.
/// @return `char*`.
using TFn_strupr = char*(__cdecl*)(char* string);
/// @brief Dynamically resolves `_strupr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_strupr, NativeError> Resolve_strupr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_strupr>(s_cache, ModuleNames::NtDll, "_strupr");
}
[[nodiscard]] inline std::expected<char*, NativeError> Invoke_strupr(char* string) noexcept
{
    const auto fn = Resolve_strupr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}

/// @brief Exported ntdll routine `_strupr_s` (SDK-verified, ordinal 2391, RVA 0x128720).
/// @param string [out,optional] Source type `char*`.
/// @param size [in] Source type `size_t`.
/// @return `std::int32_t`.
using TFn_strupr_s = std::int32_t(__cdecl*)(char* string, SizeT size);
/// @brief Dynamically resolves `_strupr_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_strupr_s, NativeError> Resolve_strupr_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_strupr_s>(s_cache, ModuleNames::NtDll, "_strupr_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_strupr_s(char* string, SizeT size) noexcept
{
    const auto fn = Resolve_strupr_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, size);
}

/// @brief Exported ntdll routine `_swprintf` (manual-audited, ordinal 2392, RVA 0x128790).
/// @param destination [out] Source type `PWSTR`.
/// @param format [in] Source type `PCWSTR`.
/// @return `std::int32_t`.
/// @note Caller supplies sufficient space for the entire result and terminator. The second argument is the format string.
using TFn_swprintf = std::int32_t(__cdecl*)(wchar_t* destination, const wchar_t* format, ...);
/// @brief Dynamically resolves `_swprintf` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_swprintf, NativeError> Resolve_swprintf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_swprintf>(s_cache, ModuleNames::NtDll, "_swprintf");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_swprintf(
    wchar_t* destination,
    const wchar_t* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = Resolve_swprintf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, format, arguments...);
}

/// @brief Exported ntdll routine `_ui64toa` (SDK-verified, ordinal 2393, RVA 0x127C00).
/// @param value [in] Source type `ULONGLONG`.
/// @param buffer [out] Source type `char*`.
/// @param radix [in] Source type `int`.
/// @return `char*`.
using TFn_ui64toa = char*(__cdecl*)(std::uint64_t value, char* buffer, std::int32_t radix);
/// @brief Dynamically resolves `_ui64toa` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_ui64toa, NativeError> Resolve_ui64toa() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_ui64toa>(s_cache, ModuleNames::NtDll, "_ui64toa");
}
[[nodiscard]] inline std::expected<char*, NativeError> Invoke_ui64toa(std::uint64_t value, char* buffer, std::int32_t radix) noexcept
{
    const auto fn = Resolve_ui64toa();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, radix);
}

/// @brief Exported ntdll routine `_ui64toa_s` (SDK-verified, ordinal 2394, RVA 0x132630).
/// @param value [in] Source type `ULONGLONG`.
/// @param buffer [out] Source type `char*`.
/// @param bufferCount [in] Source type `size_t`.
/// @param radix [in] Source type `int`.
/// @return `std::int32_t`.
using TFn_ui64toa_s = std::int32_t(__cdecl*)(std::uint64_t value, char* buffer, SizeT bufferCount, std::int32_t radix);
/// @brief Dynamically resolves `_ui64toa_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_ui64toa_s, NativeError> Resolve_ui64toa_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_ui64toa_s>(s_cache, ModuleNames::NtDll, "_ui64toa_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_ui64toa_s(std::uint64_t value, char* buffer, SizeT bufferCount, std::int32_t radix) noexcept
{
    const auto fn = Resolve_ui64toa_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, bufferCount, radix);
}

/// @brief Exported ntdll routine `_ui64tow` (SDK-verified, ordinal 2395, RVA 0x127D90).
/// @param value [in] Source type `ULONGLONG`.
/// @param buffer [out] Source type `wchar_t*`.
/// @param radix [in] Source type `int`.
/// @return `wchar_t*`.
using TFn_ui64tow = wchar_t*(__cdecl*)(std::uint64_t value, wchar_t* buffer, std::int32_t radix);
/// @brief Dynamically resolves `_ui64tow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_ui64tow, NativeError> Resolve_ui64tow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_ui64tow>(s_cache, ModuleNames::NtDll, "_ui64tow");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> Invoke_ui64tow(std::uint64_t value, wchar_t* buffer, std::int32_t radix) noexcept
{
    const auto fn = Resolve_ui64tow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, radix);
}

/// @brief Exported ntdll routine `_ui64tow_s` (SDK-verified, ordinal 2396, RVA 0x132930).
/// @param value [in] Source type `ULONGLONG`.
/// @param buffer [out] Source type `wchar_t*`.
/// @param bufferCount [in] Source type `size_t`.
/// @param radix [in] Source type `int`.
/// @return `std::int32_t`.
using TFn_ui64tow_s = std::int32_t(__cdecl*)(
    std::uint64_t value,
    wchar_t* buffer,
    SizeT bufferCount,
    std::int32_t radix);
/// @brief Dynamically resolves `_ui64tow_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_ui64tow_s, NativeError> Resolve_ui64tow_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_ui64tow_s>(s_cache, ModuleNames::NtDll, "_ui64tow_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_ui64tow_s(
    std::uint64_t value,
    wchar_t* buffer,
    SizeT bufferCount,
    std::int32_t radix) noexcept
{
    const auto fn = Resolve_ui64tow_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, bufferCount, radix);
}

/// @brief Exported ntdll routine `_ultoa` (PDB-IPI-verified, ordinal 2397, RVA 0x127C20).
/// @param value [in] Source type `unsigned long`.
/// @param buffer [out] Source type `char*`.
/// @param radix [in] Source type `int`.
/// @return `char*`.
using TFn_ultoa = char*(__cdecl*)(std::uint32_t value, char* buffer, std::int32_t radix);
/// @brief Dynamically resolves `_ultoa` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_ultoa, NativeError> Resolve_ultoa() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_ultoa>(s_cache, ModuleNames::NtDll, "_ultoa");
}
[[nodiscard]] inline std::expected<char*, NativeError> Invoke_ultoa(std::uint32_t value, char* buffer, std::int32_t radix) noexcept
{
    const auto fn = Resolve_ultoa();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, radix);
}

/// @brief Exported ntdll routine `_ultoa_s` (SDK-verified, ordinal 2398, RVA 0x132650).
/// @param value [in] Source type `unsigned long`.
/// @param buffer [out] Source type `char*`.
/// @param bufferCount [in] Source type `size_t`.
/// @param radix [in] Source type `int`.
/// @return `std::int32_t`.
using TFn_ultoa_s = std::int32_t(__cdecl*)(std::uint32_t value, char* buffer, SizeT bufferCount, std::int32_t radix);
/// @brief Dynamically resolves `_ultoa_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_ultoa_s, NativeError> Resolve_ultoa_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_ultoa_s>(s_cache, ModuleNames::NtDll, "_ultoa_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_ultoa_s(std::uint32_t value, char* buffer, SizeT bufferCount, std::int32_t radix) noexcept
{
    const auto fn = Resolve_ultoa_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, bufferCount, radix);
}

/// @brief Exported ntdll routine `_ultow` (PDB-IPI-verified, ordinal 2399, RVA 0x127DB0).
/// @param value [in] Source type `unsigned long`.
/// @param buffer [out] Source type `wchar_t*`.
/// @param radix [in] Source type `int`.
/// @return `wchar_t*`.
using TFn_ultow = wchar_t*(__cdecl*)(std::uint32_t value, wchar_t* buffer, std::int32_t radix);
/// @brief Dynamically resolves `_ultow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_ultow, NativeError> Resolve_ultow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_ultow>(s_cache, ModuleNames::NtDll, "_ultow");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> Invoke_ultow(std::uint32_t value, wchar_t* buffer, std::int32_t radix) noexcept
{
    const auto fn = Resolve_ultow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, radix);
}

/// @brief Exported ntdll routine `_ultow_s` (SDK-verified, ordinal 2400, RVA 0x132950).
/// @param value [in] Source type `unsigned long`.
/// @param buffer [out] Source type `wchar_t*`.
/// @param bufferCount [in] Source type `size_t`.
/// @param radix [in] Source type `int`.
/// @return `std::int32_t`.
using TFn_ultow_s = std::int32_t(__cdecl*)(
    std::uint32_t value,
    wchar_t* buffer,
    SizeT bufferCount,
    std::int32_t radix);
/// @brief Dynamically resolves `_ultow_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_ultow_s, NativeError> Resolve_ultow_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_ultow_s>(s_cache, ModuleNames::NtDll, "_ultow_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_ultow_s(
    std::uint32_t value,
    wchar_t* buffer,
    SizeT bufferCount,
    std::int32_t radix) noexcept
{
    const auto fn = Resolve_ultow_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, buffer, bufferCount, radix);
}

/// @brief Exported ntdll routine `_vscprintf` (manual-audited, ordinal 2401, RVA 0x128860).
/// @param format [in] Source type `PCSTR`.
/// @param argumentList [in] Source type `va_list`.
/// @return `std::int32_t`.
/// @note Measures the formatted output without the final zero and without writing to a destination.
using TFn_vscprintf = std::int32_t(__cdecl*)(const char* format, std::va_list argumentList);
/// @brief Dynamically resolves `_vscprintf` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_vscprintf, NativeError> Resolve_vscprintf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_vscprintf>(s_cache, ModuleNames::NtDll, "_vscprintf");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_vscprintf(const char* format, std::va_list argumentList) noexcept
{
    const auto fn = Resolve_vscprintf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(format, argumentList);
}

/// @brief Exported ntdll routine `_vscwprintf` (manual-audited, ordinal 2402, RVA 0x128990).
/// @param format [in] Source type `PCWSTR`.
/// @param argumentList [in] Source type `va_list`.
/// @return `std::int32_t`.
/// @note Measures the formatted output without the final zero and without writing to a destination.
using TFn_vscwprintf = std::int32_t(__cdecl*)(const wchar_t* format, std::va_list argumentList);
/// @brief Dynamically resolves `_vscwprintf` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_vscwprintf, NativeError> Resolve_vscwprintf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_vscwprintf>(s_cache, ModuleNames::NtDll, "_vscwprintf");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_vscwprintf(const wchar_t* format, std::va_list argumentList) noexcept
{
    const auto fn = Resolve_vscwprintf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(format, argumentList);
}

/// @brief Exported ntdll routine `_vsnprintf` (manual-audited, ordinal 2403, RVA 0x128A80).
/// @param destination [out,optional] Source type `PSTR`.
/// @param maxCount [in] Source type `SIZE_T`.
/// @param format [in] Source type `PCSTR`.
/// @param argumentList [in] Source type `va_list`.
/// @return `std::int32_t`.
/// @note Writes at most MaxCount bytes. A full buffer need not end in a zero. A null Destination with zero MaxCount measures the result.
using TFn_vsnprintf = std::int32_t(__cdecl*)(
    char* destination,
    SizeT maxCount,
    const char* format,
    std::va_list argumentList);
/// @brief Dynamically resolves `_vsnprintf` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_vsnprintf, NativeError> Resolve_vsnprintf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_vsnprintf>(s_cache, ModuleNames::NtDll, "_vsnprintf");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_vsnprintf(
    char* destination,
    SizeT maxCount,
    const char* format,
    std::va_list argumentList) noexcept
{
    const auto fn = Resolve_vsnprintf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, maxCount, format, argumentList);
}

/// @brief Exported ntdll routine `_vsnprintf_s` (manual-audited, ordinal 2404, RVA 0x132D80).
/// @param destination [out,optional] Source type `PSTR`.
/// @param capacity [in] Source type `SIZE_T`.
/// @param maxCount [in] Source type `SIZE_T`.
/// @param format [in] Source type `PCSTR`.
/// @param argumentList [in] Source type `va_list`.
/// @return `std::int32_t`.
/// @note Capacity counts the destination in bytes. MaxCount limits text before the terminator. When both limits are zero Destination may be null.
using TFn_vsnprintf_s = std::int32_t(__cdecl*)(
    char* destination,
    SizeT capacity,
    SizeT maxCount,
    const char* format,
    std::va_list argumentList);
/// @brief Dynamically resolves `_vsnprintf_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_vsnprintf_s, NativeError> Resolve_vsnprintf_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_vsnprintf_s>(s_cache, ModuleNames::NtDll, "_vsnprintf_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_vsnprintf_s(
    char* destination,
    SizeT capacity,
    SizeT maxCount,
    const char* format,
    std::va_list argumentList) noexcept
{
    const auto fn = Resolve_vsnprintf_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, capacity, maxCount, format, argumentList);
}

/// @brief Exported ntdll routine `_vsnwprintf` (manual-audited, ordinal 2405, RVA 0x128B60).
/// @param destination [out,optional] Source type `PWSTR`.
/// @param maxCount [in] Source type `SIZE_T`.
/// @param format [in] Source type `PCWSTR`.
/// @param argumentList [in] Source type `va_list`.
/// @return `std::int32_t`.
/// @note Writes at most MaxCount wide characters. A full buffer need not end in a zero. A null Destination with zero MaxCount measures the result.
using TFn_vsnwprintf = std::int32_t(__cdecl*)(
    wchar_t* destination,
    SizeT maxCount,
    const wchar_t* format,
    std::va_list argumentList);
/// @brief Dynamically resolves `_vsnwprintf` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_vsnwprintf, NativeError> Resolve_vsnwprintf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_vsnwprintf>(s_cache, ModuleNames::NtDll, "_vsnwprintf");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_vsnwprintf(
    wchar_t* destination,
    SizeT maxCount,
    const wchar_t* format,
    std::va_list argumentList) noexcept
{
    const auto fn = Resolve_vsnwprintf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, maxCount, format, argumentList);
}

/// @brief Exported ntdll routine `_vsnwprintf_s` (manual-audited, ordinal 2406, RVA 0x132E90).
/// @param destination [out,optional] Source type `PWSTR`.
/// @param capacity [in] Source type `SIZE_T`.
/// @param maxCount [in] Source type `SIZE_T`.
/// @param format [in] Source type `PCWSTR`.
/// @param argumentList [in] Source type `va_list`.
/// @return `std::int32_t`.
/// @note Capacity counts the destination in wide characters. MaxCount limits text before the terminator. When both limits are zero Destination may be null.
using TFn_vsnwprintf_s = std::int32_t(__cdecl*)(
    wchar_t* destination,
    SizeT capacity,
    SizeT maxCount,
    const wchar_t* format,
    std::va_list argumentList);
/// @brief Dynamically resolves `_vsnwprintf_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_vsnwprintf_s, NativeError> Resolve_vsnwprintf_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_vsnwprintf_s>(s_cache, ModuleNames::NtDll, "_vsnwprintf_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_vsnwprintf_s(
    wchar_t* destination,
    SizeT capacity,
    SizeT maxCount,
    const wchar_t* format,
    std::va_list argumentList) noexcept
{
    const auto fn = Resolve_vsnwprintf_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, capacity, maxCount, format, argumentList);
}

/// @brief Exported ntdll routine `_vswprintf` (manual-audited, ordinal 2407, RVA 0x1289B0).
/// @param destination [out] Source type `PWSTR`.
/// @param format [in] Source type `PCWSTR`.
/// @param argumentList [in] Source type `va_list`.
/// @return `std::int32_t`.
/// @note Caller supplies sufficient space for the entire result and terminator. The second argument is the format string.
using TFn_vswprintf = std::int32_t(__cdecl*)(wchar_t* destination, const wchar_t* format, std::va_list argumentList);
/// @brief Dynamically resolves `_vswprintf` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_vswprintf, NativeError> Resolve_vswprintf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_vswprintf>(s_cache, ModuleNames::NtDll, "_vswprintf");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_vswprintf(wchar_t* destination, const wchar_t* format, std::va_list argumentList) noexcept
{
    const auto fn = Resolve_vswprintf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, format, argumentList);
}

/// @brief Exported ntdll routine `_wcsicmp` (SDK-verified, ordinal 2408, RVA 0x128C70).
/// @param string1 [in] Source type `const wchar_t*`.
/// @param string2 [in] Source type `const wchar_t*`.
/// @return `std::int32_t`.
/// @note Win32 callers: `advapi32!IdentifyCodeAuthzLevelW`, `advapi32!RegConnectRegistryExW`, `cfgmgr32!DevFindProperty`, `gdi32!bCreateDCW`, `kernelbase!GetVolumeNameForVolumeMountPointW`, `kernelbase!lstrcmpiW`
using TFn_wcsicmp = std::int32_t(__cdecl*)(const wchar_t* string1, const wchar_t* string2);
/// @brief Dynamically resolves `_wcsicmp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wcsicmp, NativeError> Resolve_wcsicmp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wcsicmp>(s_cache, ModuleNames::NtDll, "_wcsicmp");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_wcsicmp(const wchar_t* string1, const wchar_t* string2) noexcept
{
    const auto fn = Resolve_wcsicmp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2);
}

/// @brief Exported ntdll routine `_wcslwr` (PDB-IPI-verified, ordinal 2409, RVA 0x128CD0).
/// @param string [in,out,optional] Source type `PWSTR`.
/// @return `wchar_t*`.
/// @note Win32 callers: `kernel32!GetGeoInfoW`, `kernelbase!GetGeoInfoW`
using TFn_wcslwr = wchar_t*(__cdecl*)(wchar_t* string);
/// @brief Dynamically resolves `_wcslwr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wcslwr, NativeError> Resolve_wcslwr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wcslwr>(s_cache, ModuleNames::NtDll, "_wcslwr");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> Invoke_wcslwr(wchar_t* string) noexcept
{
    const auto fn = Resolve_wcslwr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}

/// @brief Exported ntdll routine `_wcslwr_s` (SDK-verified, ordinal 2410, RVA 0x128D30).
/// @param string [out,optional] Source type `wchar_t*`.
/// @param sizeInWords [in] Source type `size_t`.
/// @return `std::int32_t`.
using TFn_wcslwr_s = std::int32_t(__cdecl*)(wchar_t* string, SizeT sizeInWords);
/// @brief Dynamically resolves `_wcslwr_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wcslwr_s, NativeError> Resolve_wcslwr_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wcslwr_s>(s_cache, ModuleNames::NtDll, "_wcslwr_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_wcslwr_s(wchar_t* string, SizeT sizeInWords) noexcept
{
    const auto fn = Resolve_wcslwr_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, sizeInWords);
}

/// @brief Exported ntdll routine `_wcsnicmp` (SDK-verified, ordinal 2411, RVA 0x128DB0).
/// @param string1 [in] Source type `const wchar_t*`.
/// @param string2 [in] Source type `const wchar_t*`.
/// @param maxCount [in] Source type `size_t`.
/// @return `std::int32_t`.
/// @note Win32 callers: `gdi32!bCreateDCW`, `kernelbase!CreateProcessInternalW`, `kernelbase!LoadStringByReference`, `kernelbase!WaitNamedPipeW`, `rpcrt4!I_RpcBindingCreateNP`, `rpcrt4!RpcServerUseAllProtseqsEx`
using TFn_wcsnicmp = std::int32_t(__cdecl*)(const wchar_t* string1, const wchar_t* string2, SizeT maxCount);
/// @brief Dynamically resolves `_wcsnicmp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wcsnicmp, NativeError> Resolve_wcsnicmp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wcsnicmp>(s_cache, ModuleNames::NtDll, "_wcsnicmp");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_wcsnicmp(const wchar_t* string1, const wchar_t* string2, SizeT maxCount) noexcept
{
    const auto fn = Resolve_wcsnicmp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2, maxCount);
}

/// @brief Exported ntdll routine `_wcsnset_s` (SDK-verified, ordinal 2412, RVA 0x128E20).
/// @param destination [out,optional] Source type `wchar_t*`.
/// @param sizeInWords [in] Source type `size_t`.
/// @param value [in] Source type `wchar_t`.
/// @param maxCount [in] Source type `size_t`.
/// @return `std::int32_t`.
using TFn_wcsnset_s = std::int32_t(__cdecl*)(wchar_t* destination, SizeT sizeInWords, wchar_t value, SizeT maxCount);
/// @brief Dynamically resolves `_wcsnset_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wcsnset_s, NativeError> Resolve_wcsnset_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wcsnset_s>(s_cache, ModuleNames::NtDll, "_wcsnset_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_wcsnset_s(wchar_t* destination, SizeT sizeInWords, wchar_t value, SizeT maxCount) noexcept
{
    const auto fn = Resolve_wcsnset_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, sizeInWords, value, maxCount);
}

/// @brief Exported ntdll routine `_wcsset_s` (SDK-verified, ordinal 2413, RVA 0x128EB0).
/// @param destination [out] Source type `wchar_t*`.
/// @param sizeInWords [in] Source type `size_t`.
/// @param value [in] Source type `wchar_t`.
/// @return `std::int32_t`.
using TFn_wcsset_s = std::int32_t(__cdecl*)(wchar_t* destination, SizeT sizeInWords, wchar_t value);
/// @brief Dynamically resolves `_wcsset_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wcsset_s, NativeError> Resolve_wcsset_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wcsset_s>(s_cache, ModuleNames::NtDll, "_wcsset_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_wcsset_s(wchar_t* destination, SizeT sizeInWords, wchar_t value) noexcept
{
    const auto fn = Resolve_wcsset_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, sizeInWords, value);
}

/// @brief Exported ntdll routine `_wcstoi64` (SDK-verified, ordinal 2414, RVA 0x128F10).
/// @param string [in] Source type `const wchar_t*`.
/// @param endPtr [in] Source type `wchar_t**`.
/// @param radix [in] Source type `int`.
/// @return `std::int64_t`.
/// @note Win32 callers: `ntdll!_wtoi64`
using TFn_wcstoi64 = std::int64_t(__cdecl*)(const wchar_t* string, wchar_t** endPtr, std::int32_t radix);
/// @brief Dynamically resolves `_wcstoi64` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wcstoi64, NativeError> Resolve_wcstoi64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wcstoi64>(s_cache, ModuleNames::NtDll, "_wcstoi64");
}
[[nodiscard]] inline std::expected<std::int64_t, NativeError> Invoke_wcstoi64(const wchar_t* string, wchar_t** endPtr, std::int32_t radix) noexcept
{
    const auto fn = Resolve_wcstoi64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, endPtr, radix);
}

/// @brief Exported ntdll routine `_wcstoui64` (SDK-verified, ordinal 2415, RVA 0x128F40).
/// @param string [in] Source type `const wchar_t*`.
/// @param endPtr [in] Source type `wchar_t**`.
/// @param radix [in] Source type `int`.
/// @return `std::uint64_t`.
using TFn_wcstoui64 = std::uint64_t(__cdecl*)(const wchar_t* string, wchar_t** endPtr, std::int32_t radix);
/// @brief Dynamically resolves `_wcstoui64` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wcstoui64, NativeError> Resolve_wcstoui64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wcstoui64>(s_cache, ModuleNames::NtDll, "_wcstoui64");
}
[[nodiscard]] inline std::expected<std::uint64_t, NativeError> Invoke_wcstoui64(const wchar_t* string, wchar_t** endPtr, std::int32_t radix) noexcept
{
    const auto fn = Resolve_wcstoui64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, endPtr, radix);
}

/// @brief Exported ntdll routine `_wcsupr` (PDB-IPI-verified, ordinal 2416, RVA 0x1291E0).
/// @param string [in,out] Source type `PWSTR`.
/// @return `wchar_t*`.
/// @note Win32 callers: `wtsapi32!WTSQuerySessionInformationW`
using TFn_wcsupr = wchar_t*(__cdecl*)(wchar_t* string);
/// @brief Dynamically resolves `_wcsupr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wcsupr, NativeError> Resolve_wcsupr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wcsupr>(s_cache, ModuleNames::NtDll, "_wcsupr");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> Invoke_wcsupr(wchar_t* string) noexcept
{
    const auto fn = Resolve_wcsupr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}

/// @brief Exported ntdll routine `_wcsupr_s` (SDK-verified, ordinal 2417, RVA 0x129210).
/// @param string [out,optional] Source type `wchar_t*`.
/// @param size [in] Source type `size_t`.
/// @return `std::int32_t`.
using TFn_wcsupr_s = std::int32_t(__cdecl*)(wchar_t* string, SizeT size);
/// @brief Dynamically resolves `_wcsupr_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wcsupr_s, NativeError> Resolve_wcsupr_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wcsupr_s>(s_cache, ModuleNames::NtDll, "_wcsupr_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_wcsupr_s(wchar_t* string, SizeT size) noexcept
{
    const auto fn = Resolve_wcsupr_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, size);
}

/// @brief Exported ntdll routine `_wmakepath_s` (SDK-verified, ordinal 2418, RVA 0x133310).
/// @param buffer [out] Source type `wchar_t*`.
/// @param bufferCount [in] Source type `size_t`.
/// @param drive [in] Source type `const wchar_t*`.
/// @param dir [out] Source type `wchar_t*`.
/// @param filename [in] Source type `const wchar_t*`.
/// @param ext [out,optional] Source type `wchar_t*`.
/// @return `std::int32_t`.
using TFn_wmakepath_s = std::int32_t(__cdecl*)(
    wchar_t* buffer,
    SizeT bufferCount,
    const wchar_t* drive,
    wchar_t* dir,
    const wchar_t* filename,
    wchar_t* ext);
/// @brief Dynamically resolves `_wmakepath_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wmakepath_s, NativeError> Resolve_wmakepath_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wmakepath_s>(s_cache, ModuleNames::NtDll, "_wmakepath_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_wmakepath_s(
    wchar_t* buffer,
    SizeT bufferCount,
    const wchar_t* drive,
    wchar_t* dir,
    const wchar_t* filename,
    wchar_t* ext) noexcept
{
    const auto fn = Resolve_wmakepath_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, bufferCount, drive, dir, filename, ext);
}

/// @brief Exported ntdll routine `_wsplitpath_s` (SDK-verified, ordinal 2419, RVA 0x1334A0).
/// @param fullPath [out,optional] Source type `wchar_t*`.
/// @param drive [out,optional] Source type `wchar_t*`.
/// @param driveCount [in] Source type `size_t`.
/// @param dir [out,optional] Source type `wchar_t*`.
/// @param dirCount [in] Source type `size_t`.
/// @param filename [out,optional] Source type `wchar_t*`.
/// @param filenameCount [in] Source type `size_t`.
/// @param ext [out,optional] Source type `wchar_t*`.
/// @param extCount [in] Source type `size_t`.
/// @return `std::int32_t`.
using TFn_wsplitpath_s = std::int32_t(__cdecl*)(
    wchar_t* fullPath,
    wchar_t* drive,
    SizeT driveCount,
    wchar_t* dir,
    SizeT dirCount,
    wchar_t* filename,
    SizeT filenameCount,
    wchar_t* ext,
    SizeT extCount);
/// @brief Dynamically resolves `_wsplitpath_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wsplitpath_s, NativeError> Resolve_wsplitpath_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wsplitpath_s>(s_cache, ModuleNames::NtDll, "_wsplitpath_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_wsplitpath_s(
    wchar_t* fullPath,
    wchar_t* drive,
    SizeT driveCount,
    wchar_t* dir,
    SizeT dirCount,
    wchar_t* filename,
    SizeT filenameCount,
    wchar_t* ext,
    SizeT extCount) noexcept
{
    const auto fn = Resolve_wsplitpath_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fullPath, drive, driveCount, dir, dirCount, filename, filenameCount, ext, extCount);
}

/// @brief Exported ntdll routine `_wtoi` (SDK-verified, ordinal 2420, RVA 0x129290).
/// @param string [in,optional] Source type `const wchar_t*`.
/// @return `std::int32_t`.
using TFn_wtoi = std::int32_t(__cdecl*)(const wchar_t* string);
/// @brief Dynamically resolves `_wtoi` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wtoi, NativeError> Resolve_wtoi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wtoi>(s_cache, ModuleNames::NtDll, "_wtoi");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_wtoi(const wchar_t* string) noexcept
{
    const auto fn = Resolve_wtoi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}

/// @brief Exported ntdll routine `_wtoi64` (SDK-verified, ordinal 2421, RVA 0x1292C0).
/// @param string [in] Source type `const wchar_t*`.
/// @return `std::int64_t`.
using TFn_wtoi64 = std::int64_t(__cdecl*)(const wchar_t* string);
/// @brief Dynamically resolves `_wtoi64` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wtoi64, NativeError> Resolve_wtoi64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wtoi64>(s_cache, ModuleNames::NtDll, "_wtoi64");
}
[[nodiscard]] inline std::expected<std::int64_t, NativeError> Invoke_wtoi64(const wchar_t* string) noexcept
{
    const auto fn = Resolve_wtoi64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}

/// @brief Exported ntdll routine `_wtol` (SDK-verified, ordinal 2422, RVA 0x1292E0).
/// @param string [in] Source type `const wchar_t*`.
/// @return `std::int32_t`.
/// @note Win32 callers: `kernel32!GetUserGeoID`, `kernelbase!GetUserGeoID`
using TFn_wtol = std::int32_t(__cdecl*)(const wchar_t* string);
/// @brief Dynamically resolves `_wtol` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFn_wtol, NativeError> Resolve_wtol() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFn_wtol>(s_cache, ModuleNames::NtDll, "_wtol");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoke_wtol(const wchar_t* string) noexcept
{
    const auto fn = Resolve_wtol();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}

/// @brief Exported ntdll routine `abs` (SDK-verified, ordinal 2423, RVA 0x129300).
/// @param x [in] Source type `int`.
/// @return `std::int32_t`.
using TFnabs = std::int32_t(__cdecl*)(std::int32_t x);
/// @brief Dynamically resolves `abs` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnabs, NativeError> Resolveabs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnabs>(s_cache, ModuleNames::NtDll, "abs");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeabs(std::int32_t x) noexcept
{
    const auto fn = Resolveabs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x);
}

/// @brief Exported ntdll routine `atan` (SDK-verified, ordinal 2424, RVA 0x129310).
/// @param x [in] Source type `double`.
/// @return `double`.
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtRaiseException`
using TFnatan = double(__cdecl*)(double x);
/// @brief Dynamically resolves `atan` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnatan, NativeError> Resolveatan() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnatan>(s_cache, ModuleNames::NtDll, "atan");
}
[[nodiscard]] inline std::expected<double, NativeError> Invokeatan(double x) noexcept
{
    const auto fn = Resolveatan();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x);
}

/// @brief Exported ntdll routine `atan2` (SDK-verified, ordinal 2425, RVA 0x129580).
/// @param y [in] Source type `double`.
/// @param x [in] Source type `double`.
/// @return `double`.
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtRaiseException`
using TFnatan2 = double(__cdecl*)(double y, double x);
/// @brief Dynamically resolves `atan2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnatan2, NativeError> Resolveatan2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnatan2>(s_cache, ModuleNames::NtDll, "atan2");
}
[[nodiscard]] inline std::expected<double, NativeError> Invokeatan2(double y, double x) noexcept
{
    const auto fn = Resolveatan2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(y, x);
}

/// @brief Exported ntdll routine `bsearch` (SDK-verified, ordinal 2428, RVA 0x129D40).
/// @param key [in] Source type `const void*`.
/// @param base [in] Source type `const void*`.
/// @param numOfElements [in] Source type `size_t`.
/// @param sizeOfElements [in] Source type `size_t`.
/// @param compareFunction [in] Source type `_CoreCrtNonSecureSearchSortCompareFunction`.
/// @return `void*`.
/// @note Win32 callers: `ntdll!RtlRestoreContext`, `ntdll!RtlUnwindEx`
using TFnbsearch = void*(__cdecl*)(
    const void* key,
    const void* base,
    SizeT numOfElements,
    SizeT sizeOfElements,
    ULongPtr compareFunction);
/// @brief Dynamically resolves `bsearch` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnbsearch, NativeError> Resolvebsearch() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnbsearch>(s_cache, ModuleNames::NtDll, "bsearch");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invokebsearch(
    const void* key,
    const void* base,
    SizeT numOfElements,
    SizeT sizeOfElements,
    ULongPtr compareFunction) noexcept
{
    const auto fn = Resolvebsearch();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, base, numOfElements, sizeOfElements, compareFunction);
}

/// @brief Exported ntdll routine `bsearch_s` (SDK-verified, ordinal 2429, RVA 0x129E40).
/// @param key [in] Source type `const void*`.
/// @param base [in] Source type `const void*`.
/// @param numOfElements [in] Source type `rsize_t`.
/// @param sizeOfElements [in] Source type `rsize_t`.
/// @param compareFunction [in] Source type `_CoreCrtSecureSearchSortCompareFunction`.
/// @param context [in] Source type `void*`.
/// @return `void*`.
/// @note Win32 callers: `ntdll!RtlRestoreContext`, `ntdll!RtlUnwindEx`
using TFnbsearch_s = void*(__cdecl*)(
    const void* key,
    const void* base,
    SizeT numOfElements,
    SizeT sizeOfElements,
    ULongPtr compareFunction,
    void* context);
/// @brief Dynamically resolves `bsearch_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnbsearch_s, NativeError> Resolvebsearch_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnbsearch_s>(s_cache, ModuleNames::NtDll, "bsearch_s");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invokebsearch_s(
    const void* key,
    const void* base,
    SizeT numOfElements,
    SizeT sizeOfElements,
    ULongPtr compareFunction,
    void* context) noexcept
{
    const auto fn = Resolvebsearch_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(key, base, numOfElements, sizeOfElements, compareFunction, context);
}

/// @brief Exported ntdll routine `ceil` (SDK-verified, ordinal 2430, RVA 0x129F50).
/// @param x [in] Source type `double`.
/// @return `double`.
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtRaiseException`
using TFnceil = double(__cdecl*)(double x);
/// @brief Dynamically resolves `ceil` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnceil, NativeError> Resolveceil() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnceil>(s_cache, ModuleNames::NtDll, "ceil");
}
[[nodiscard]] inline std::expected<double, NativeError> Invokeceil(double x) noexcept
{
    const auto fn = Resolveceil();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x);
}

/// @brief Exported ntdll routine `cos` (SDK-verified, ordinal 2431, RVA 0x12A070).
/// @param x [in] Source type `double`.
/// @return `double`.
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtRaiseException`
using TFncos = double(__cdecl*)(double x);
/// @brief Dynamically resolves `cos` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFncos, NativeError> Resolvecos() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFncos>(s_cache, ModuleNames::NtDll, "cos");
}
[[nodiscard]] inline std::expected<double, NativeError> Invokecos(double x) noexcept
{
    const auto fn = Resolvecos();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x);
}

/// @brief Exported ntdll routine `fabs` (SDK-verified, ordinal 2432, RVA 0x12A820).
/// @param x [in] Source type `double`.
/// @return `double`.
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`
using TFnfabs = double(__cdecl*)(double x);
/// @brief Dynamically resolves `fabs` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnfabs, NativeError> Resolvefabs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnfabs>(s_cache, ModuleNames::NtDll, "fabs");
}
[[nodiscard]] inline std::expected<double, NativeError> Invokefabs(double x) noexcept
{
    const auto fn = Resolvefabs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x);
}

/// @brief Exported ntdll routine `floor` (SDK-verified, ordinal 2433, RVA 0x12A920).
/// @param x [in] Source type `double`.
/// @return `double`.
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtRaiseException`
using TFnfloor = double(__cdecl*)(double x);
/// @brief Dynamically resolves `floor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnfloor, NativeError> Resolvefloor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnfloor>(s_cache, ModuleNames::NtDll, "floor");
}
[[nodiscard]] inline std::expected<double, NativeError> Invokefloor(double x) noexcept
{
    const auto fn = Resolvefloor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x);
}

/// @brief Exported ntdll routine `isalnum` (SDK-verified, ordinal 2434, RVA 0x127920).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
using TFnisalnum = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `isalnum` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnisalnum, NativeError> Resolveisalnum() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnisalnum>(s_cache, ModuleNames::NtDll, "isalnum");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeisalnum(std::int32_t c) noexcept
{
    const auto fn = Resolveisalnum();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `isalpha` (SDK-verified, ordinal 2435, RVA 0x127950).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
using TFnisalpha = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `isalpha` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnisalpha, NativeError> Resolveisalpha() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnisalpha>(s_cache, ModuleNames::NtDll, "isalpha");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeisalpha(std::int32_t c) noexcept
{
    const auto fn = Resolveisalpha();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `iscntrl` (SDK-verified, ordinal 2436, RVA 0x127980).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
using TFniscntrl = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `iscntrl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFniscntrl, NativeError> Resolveiscntrl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFniscntrl>(s_cache, ModuleNames::NtDll, "iscntrl");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeiscntrl(std::int32_t c) noexcept
{
    const auto fn = Resolveiscntrl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `isdigit` (SDK-verified, ordinal 2437, RVA 0x1279B0).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
/// @note Win32 callers: `ntdll!RtlEthernetStringToAddressA`, `ntdll!RtlIpv4StringToAddressA`, `ntdll!RtlIpv4StringToAddressExA`, `ntdll!RtlIpv6StringToAddressA`, `ntdll!RtlIpv6StringToAddressExA`
using TFnisdigit = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `isdigit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnisdigit, NativeError> Resolveisdigit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnisdigit>(s_cache, ModuleNames::NtDll, "isdigit");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeisdigit(std::int32_t c) noexcept
{
    const auto fn = Resolveisdigit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `isgraph` (SDK-verified, ordinal 2438, RVA 0x1279E0).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
using TFnisgraph = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `isgraph` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnisgraph, NativeError> Resolveisgraph() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnisgraph>(s_cache, ModuleNames::NtDll, "isgraph");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeisgraph(std::int32_t c) noexcept
{
    const auto fn = Resolveisgraph();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `islower` (SDK-verified, ordinal 2439, RVA 0x127A10).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
/// @note Win32 callers: `ntdll!RtlEthernetStringToAddressA`, `ntdll!RtlIpv4StringToAddressA`, `ntdll!RtlIpv4StringToAddressExA`, `ntdll!RtlIpv6StringToAddressExA`
using TFnislower = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `islower` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnislower, NativeError> Resolveislower() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnislower>(s_cache, ModuleNames::NtDll, "islower");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeislower(std::int32_t c) noexcept
{
    const auto fn = Resolveislower();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `isprint` (SDK-verified, ordinal 2440, RVA 0x127A40).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
using TFnisprint = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `isprint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnisprint, NativeError> Resolveisprint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnisprint>(s_cache, ModuleNames::NtDll, "isprint");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeisprint(std::int32_t c) noexcept
{
    const auto fn = Resolveisprint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `ispunct` (SDK-verified, ordinal 2441, RVA 0x127A70).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
using TFnispunct = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `ispunct` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnispunct, NativeError> Resolveispunct() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnispunct>(s_cache, ModuleNames::NtDll, "ispunct");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeispunct(std::int32_t c) noexcept
{
    const auto fn = Resolveispunct();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `isspace` (SDK-verified, ordinal 2442, RVA 0x127AA0).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
using TFnisspace = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `isspace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnisspace, NativeError> Resolveisspace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnisspace>(s_cache, ModuleNames::NtDll, "isspace");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeisspace(std::int32_t c) noexcept
{
    const auto fn = Resolveisspace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `isupper` (SDK-verified, ordinal 2443, RVA 0x127AD0).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
using TFnisupper = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `isupper` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnisupper, NativeError> Resolveisupper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnisupper>(s_cache, ModuleNames::NtDll, "isupper");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeisupper(std::int32_t c) noexcept
{
    const auto fn = Resolveisupper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `iswalnum` (SDK-verified, ordinal 2444, RVA 0x12AA50).
/// @param c [in] Source type `wint_t`.
/// @return `std::int32_t`.
using TFniswalnum = std::int32_t(__cdecl*)(std::uint16_t c);
/// @brief Dynamically resolves `iswalnum` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFniswalnum, NativeError> Resolveiswalnum() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFniswalnum>(s_cache, ModuleNames::NtDll, "iswalnum");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeiswalnum(std::uint16_t c) noexcept
{
    const auto fn = Resolveiswalnum();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `iswalpha` (SDK-verified, ordinal 2445, RVA 0x12AA60).
/// @param c [in] Source type `wint_t`.
/// @return `std::int32_t`.
/// @note Win32 callers: `kernelbase!PathCchCombineEx`, `kernelbase!PathCchIsRoot`, `kernelbase!PathCchRemoveFileSpec`, `kernelbase!PathCchSkipRoot`, `kernelbase!PathCchStripPrefix`, `kernelbase!PathCchStripToRoot`
using TFniswalpha = std::int32_t(__cdecl*)(std::uint16_t c);
/// @brief Dynamically resolves `iswalpha` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFniswalpha, NativeError> Resolveiswalpha() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFniswalpha>(s_cache, ModuleNames::NtDll, "iswalpha");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeiswalpha(std::uint16_t c) noexcept
{
    const auto fn = Resolveiswalpha();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `iswascii` (SDK-verified, ordinal 2446, RVA 0x12AA70).
/// @param c [in] Source type `wint_t`.
/// @return `std::int32_t`.
using TFniswascii = std::int32_t(__cdecl*)(std::uint16_t c);
/// @brief Dynamically resolves `iswascii` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFniswascii, NativeError> Resolveiswascii() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFniswascii>(s_cache, ModuleNames::NtDll, "iswascii");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeiswascii(std::uint16_t c) noexcept
{
    const auto fn = Resolveiswascii();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `iswctype` (SDK-verified, ordinal 2447, RVA 0x12AB20).
/// @param c [in] Source type `wint_t`.
/// @param type [in] Source type `wctype_t`.
/// @return `std::int32_t`.
/// @note Win32 callers: `ntdll!RtlEthernetStringToAddressW`, `ntdll!RtlIpv4StringToAddressExW`, `ntdll!RtlIpv4StringToAddressW`, `ntdll!RtlIpv6StringToAddressExW`, `ntdll!RtlIpv6StringToAddressW`, `ntdll!iswalnum`
using TFniswctype = std::int32_t(__cdecl*)(std::uint16_t c, std::uint16_t type);
/// @brief Dynamically resolves `iswctype` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFniswctype, NativeError> Resolveiswctype() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFniswctype>(s_cache, ModuleNames::NtDll, "iswctype");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeiswctype(std::uint16_t c, std::uint16_t type) noexcept
{
    const auto fn = Resolveiswctype();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c, type);
}

/// @brief Exported ntdll routine `iswdigit` (SDK-verified, ordinal 2448, RVA 0x12AA90).
/// @param c [in] Source type `wint_t`.
/// @return `std::int32_t`.
using TFniswdigit = std::int32_t(__cdecl*)(std::uint16_t c);
/// @brief Dynamically resolves `iswdigit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFniswdigit, NativeError> Resolveiswdigit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFniswdigit>(s_cache, ModuleNames::NtDll, "iswdigit");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeiswdigit(std::uint16_t c) noexcept
{
    const auto fn = Resolveiswdigit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `iswgraph` (SDK-verified, ordinal 2449, RVA 0x12AAA0).
/// @param c [in] Source type `wint_t`.
/// @return `std::int32_t`.
using TFniswgraph = std::int32_t(__cdecl*)(std::uint16_t c);
/// @brief Dynamically resolves `iswgraph` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFniswgraph, NativeError> Resolveiswgraph() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFniswgraph>(s_cache, ModuleNames::NtDll, "iswgraph");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeiswgraph(std::uint16_t c) noexcept
{
    const auto fn = Resolveiswgraph();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `iswlower` (SDK-verified, ordinal 2450, RVA 0x12AAB0).
/// @param c [in] Source type `wint_t`.
/// @return `std::int32_t`.
using TFniswlower = std::int32_t(__cdecl*)(std::uint16_t c);
/// @brief Dynamically resolves `iswlower` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFniswlower, NativeError> Resolveiswlower() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFniswlower>(s_cache, ModuleNames::NtDll, "iswlower");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeiswlower(std::uint16_t c) noexcept
{
    const auto fn = Resolveiswlower();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `iswprint` (SDK-verified, ordinal 2451, RVA 0x12AAC0).
/// @param c [in] Source type `wint_t`.
/// @return `std::int32_t`.
using TFniswprint = std::int32_t(__cdecl*)(std::uint16_t c);
/// @brief Dynamically resolves `iswprint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFniswprint, NativeError> Resolveiswprint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFniswprint>(s_cache, ModuleNames::NtDll, "iswprint");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeiswprint(std::uint16_t c) noexcept
{
    const auto fn = Resolveiswprint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `iswspace` (SDK-verified, ordinal 2452, RVA 0x12AAD0).
/// @param c [in] Source type `wint_t`.
/// @return `std::int32_t`.
using TFniswspace = std::int32_t(__cdecl*)(std::uint16_t c);
/// @brief Dynamically resolves `iswspace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFniswspace, NativeError> Resolveiswspace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFniswspace>(s_cache, ModuleNames::NtDll, "iswspace");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeiswspace(std::uint16_t c) noexcept
{
    const auto fn = Resolveiswspace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `iswxdigit` (SDK-verified, ordinal 2453, RVA 0x12AAE0).
/// @param c [in] Source type `wint_t`.
/// @return `std::int32_t`.
using TFniswxdigit = std::int32_t(__cdecl*)(std::uint16_t c);
/// @brief Dynamically resolves `iswxdigit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFniswxdigit, NativeError> Resolveiswxdigit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFniswxdigit>(s_cache, ModuleNames::NtDll, "iswxdigit");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeiswxdigit(std::uint16_t c) noexcept
{
    const auto fn = Resolveiswxdigit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `isxdigit` (SDK-verified, ordinal 2454, RVA 0x127B00).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
/// @note Win32 callers: `ntdll!RtlEthernetStringToAddressA`, `ntdll!RtlIpv4StringToAddressA`, `ntdll!RtlIpv4StringToAddressExA`, `ntdll!RtlIpv6StringToAddressA`, `ntdll!RtlIpv6StringToAddressExA`
using TFnisxdigit = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `isxdigit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnisxdigit, NativeError> Resolveisxdigit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnisxdigit>(s_cache, ModuleNames::NtDll, "isxdigit");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeisxdigit(std::int32_t c) noexcept
{
    const auto fn = Resolveisxdigit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `labs` (SDK-verified, ordinal 2455, RVA 0x129300).
/// @param x [in] Source type `long`.
/// @return `std::int32_t`.
using TFnlabs = std::int32_t(__cdecl*)(std::int32_t x);
/// @brief Dynamically resolves `labs` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnlabs, NativeError> Resolvelabs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnlabs>(s_cache, ModuleNames::NtDll, "labs");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokelabs(std::int32_t x) noexcept
{
    const auto fn = Resolvelabs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x);
}

/// @brief Exported ntdll routine `log` (SDK-verified, ordinal 2456, RVA 0x12AB50).
/// @param x [in] Source type `double`.
/// @return `double`.
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtRaiseException`
using TFnlog = double(__cdecl*)(double x);
/// @brief Dynamically resolves `log` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnlog, NativeError> Resolvelog() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnlog>(s_cache, ModuleNames::NtDll, "log");
}
[[nodiscard]] inline std::expected<double, NativeError> Invokelog(double x) noexcept
{
    const auto fn = Resolvelog();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x);
}

/// @brief Exported ntdll routine `longjmp` (PDB-IPI-verified, ordinal 2457, RVA 0x12AE60).
/// @param setjmpFloat128 [in,out] Source type `PVOID`.
/// @param value2 [in] Source type `LONG`.
/// @return `void`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinue`, `NtContinueEx`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtSetInformationThread`
using TFnlongjmp = void(__cdecl*)(void* setjmpFloat128, std::int32_t value2);
/// @brief Dynamically resolves `longjmp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnlongjmp, NativeError> Resolvelongjmp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnlongjmp>(s_cache, ModuleNames::NtDll, "longjmp");
}

/// @brief Exported ntdll routine `mbstowcs` (PDB-IPI-verified, ordinal 2458, RVA 0x12AE90).
/// @param string [in,out,optional] Source type `PWSTR`.
/// @param string2 [in] Source type `PCSTR`.
/// @param unsignedlonglong [in] Source type `ULONG64`.
/// @return `std::uint64_t`.
using TFnmbstowcs = std::uint64_t(__cdecl*)(wchar_t* string, const char* string2, std::uint64_t unsignedlonglong);
/// @brief Dynamically resolves `mbstowcs` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnmbstowcs, NativeError> Resolvembstowcs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnmbstowcs>(s_cache, ModuleNames::NtDll, "mbstowcs");
}
[[nodiscard]] inline std::expected<std::uint64_t, NativeError> Invokembstowcs(wchar_t* string, const char* string2, std::uint64_t unsignedlonglong) noexcept
{
    const auto fn = Resolvembstowcs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, string2, unsignedlonglong);
}

/// @brief Exported ntdll routine `memchr` (SDK-verified, ordinal 2459, RVA 0x12AF80).
/// @param buf [in] Source type `const void*`.
/// @param val [in] Source type `int`.
/// @param maxCount [in] Source type `size_t`.
/// @return `void*`.
using TFnmemchr = void*(__cdecl*)(const void* buf, std::int32_t val, SizeT maxCount);
/// @brief Dynamically resolves `memchr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnmemchr, NativeError> Resolvememchr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnmemchr>(s_cache, ModuleNames::NtDll, "memchr");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invokememchr(const void* buf, std::int32_t val, SizeT maxCount) noexcept
{
    const auto fn = Resolvememchr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buf, val, maxCount);
}

/// @brief Exported ntdll routine `memcmp` (PDB-IPI-verified, ordinal 2460, RVA 0x16BE90).
/// @param hash [in] Source type `PCVOID`.
/// @param catAdmin [in] Source type `PCVOID`.
/// @param flags [in] Source type `ULONG64`.
/// @return `std::int32_t`.
/// @note Win32 callers: `bcrypt!BCryptOpenAlgorithmProvider`, `crypt32!CertCompareCertificate`, `crypt32!CertCompareCertificateName`, `crypt32!CertCompareIntegerBlob`, `crypt32!CertComparePublicKeyInfo`, `crypt32!CertFindSubjectInSortedCTL`
using TFnmemcmp = std::int32_t(__cdecl*)(const void* hash, const void* catAdmin, std::uint64_t flags);
/// @brief Dynamically resolves `memcmp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnmemcmp, NativeError> Resolvememcmp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnmemcmp>(s_cache, ModuleNames::NtDll, "memcmp");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokememcmp(const void* hash, const void* catAdmin, std::uint64_t flags) noexcept
{
    const auto fn = Resolvememcmp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hash, catAdmin, flags);
}

/// @brief Exported ntdll routine `memcpy` (PDB-IPI-verified, ordinal 2461, RVA 0x16BBC0).
/// @param crossPlatformContext [in,out] Source type `PVOID`.
/// @param crossPlatformContext2 [in,out] Source type `PCVOID`.
/// @param flags [in] Source type `ULONG64`.
/// @return `void*`.
/// @note Win32 callers: `advapi32!AddConditionalAce`, `authz!AuthzInitializeObjectAccessAuditEvent2`, `bcrypt!BCryptCreateHash`, `bcrypt!BCryptDeriveKeyCapi`, `bcrypt!BCryptDeriveKeyPBKDF2`, `bcrypt!BCryptEnumAlgorithms`
using TFnmemcpy = void*(__cdecl*)(
    void* crossPlatformContext,
    const void* crossPlatformContext2,
    std::uint64_t flags);
/// @brief Dynamically resolves `memcpy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnmemcpy, NativeError> Resolvememcpy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnmemcpy>(s_cache, ModuleNames::NtDll, "memcpy");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invokememcpy(
    void* crossPlatformContext,
    const void* crossPlatformContext2,
    std::uint64_t flags) noexcept
{
    const auto fn = Resolvememcpy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(crossPlatformContext, crossPlatformContext2, flags);
}

/// @brief Exported ntdll routine `memcpy_s` (PDB-IPI-verified, ordinal 2462, RVA 0x133760).
/// @param destination [in,out,optional] Source type `PVOID`.
/// @param packageDependencyContext [in] Source type `ULONG64`.
/// @param source [in,optional] Source type `PCVOID`.
/// @param length [in] Source type `ULONG64`.
/// @return `std::int32_t`.
/// @note Win32 callers: `kernelbase!Internal_EnumCalendarInfo`
using TFnmemcpy_s = std::int32_t(__cdecl*)(
    void* destination,
    std::uint64_t packageDependencyContext,
    const void* source,
    std::uint64_t length);
/// @brief Dynamically resolves `memcpy_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnmemcpy_s, NativeError> Resolvememcpy_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnmemcpy_s>(s_cache, ModuleNames::NtDll, "memcpy_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokememcpy_s(
    void* destination,
    std::uint64_t packageDependencyContext,
    const void* source,
    std::uint64_t length) noexcept
{
    const auto fn = Resolvememcpy_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, packageDependencyContext, source, length);
}

/// @brief Exported ntdll routine `memmove` (SDK-verified, ordinal 2463, RVA 0x16BBC0).
/// @param dst [out] Source type `void*`.
/// @param src [in] Source type `const void*`.
/// @param size [in] Source type `size_t`.
/// @return `void*`.
/// @note Win32 callers: `imagehlp!ImageAddCertificate`, `imagehlp!ImageRemoveCertificate`, `kernel32!GetLongPathNameA`, `kernel32!GetLongPathNameW`, `kernel32!GetShortPathNameA`, `kernel32!GetShortPathNameW`
using TFnmemmove = void*(__cdecl*)(void* dst, const void* src, SizeT size);
/// @brief Dynamically resolves `memmove` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnmemmove, NativeError> Resolvememmove() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnmemmove>(s_cache, ModuleNames::NtDll, "memmove");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invokememmove(void* dst, const void* src, SizeT size) noexcept
{
    const auto fn = Resolvememmove();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dst, src, size);
}

/// @brief Exported ntdll routine `memmove_s` (PDB-IPI-verified, ordinal 2464, RVA 0x133800).
/// @param destination [in,out] Source type `PVOID`.
/// @param unsignedlonglong [in] Source type `ULONG64`.
/// @param source [in] Source type `PCVOID`.
/// @param length [in] Source type `ULONG64`.
/// @return `std::int32_t`.
using TFnmemmove_s = std::int32_t(__cdecl*)(
    void* destination,
    std::uint64_t unsignedlonglong,
    const void* source,
    std::uint64_t length);
/// @brief Dynamically resolves `memmove_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnmemmove_s, NativeError> Resolvememmove_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnmemmove_s>(s_cache, ModuleNames::NtDll, "memmove_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokememmove_s(
    void* destination,
    std::uint64_t unsignedlonglong,
    const void* source,
    std::uint64_t length) noexcept
{
    const auto fn = Resolvememmove_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, unsignedlonglong, source, length);
}

/// @brief Exported ntdll routine `memset` (manual-audited, ordinal 2465, RVA 0x177030).
/// @param dest [out] Source type `PVOID`.
/// @param val [in] Source type `INT`.
/// @param size [in] Source type `SIZE_T`.
/// @return `void*`.
/// @note CRT __cdecl memory fill (SysWOW64 ret 0).
/// @note Win32 callers: `ntdll!RtlFillNonVolatileMemory`, `ntdll!RtlGetVersion`, `ntdll!RtlInitializeCorrelationVector`, `ntdll!RtlInitializeExtendedContext2`, `ntdll!RtlIpv6StringToAddressA`, `ntdll!RtlIpv6StringToAddressW`
using TFnmemset = void*(__cdecl*)(void* dest, std::int32_t val, SizeT size);
/// @brief Dynamically resolves `memset` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnmemset, NativeError> Resolvememset() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnmemset>(s_cache, ModuleNames::NtDll, "memset");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invokememset(void* dest, std::int32_t val, SizeT size) noexcept
{
    const auto fn = Resolvememset();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dest, val, size);
}

/// @brief Exported ntdll routine `pow` (SDK-verified, ordinal 2466, RVA 0x12B020).
/// @param x [in] Source type `double`.
/// @param y [in] Source type `double`.
/// @return `double`.
using TFnpow = double(__cdecl*)(double x, double y);
/// @brief Dynamically resolves `pow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnpow, NativeError> Resolvepow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnpow>(s_cache, ModuleNames::NtDll, "pow");
}
[[nodiscard]] inline std::expected<double, NativeError> Invokepow(double x, double y) noexcept
{
    const auto fn = Resolvepow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x, y);
}

/// @brief Exported ntdll routine `qsort` (SDK-verified, ordinal 2467, RVA 0x12BBE0).
/// @param base [in] Source type `void*`.
/// @param numOfElements [in] Source type `size_t`.
/// @param sizeOfElements [in] Source type `size_t`.
/// @param compareFunction [in] Source type `_CoreCrtNonSecureSearchSortCompareFunction`.
/// @return `void`.
/// @note Win32 callers: `kernelbase!Internal_EnumUILanguages`
using TFnqsort = void(__cdecl*)(
    void* base,
    SizeT numOfElements,
    SizeT sizeOfElements,
    ULongPtr compareFunction);
/// @brief Dynamically resolves `qsort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnqsort, NativeError> Resolveqsort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnqsort>(s_cache, ModuleNames::NtDll, "qsort");
}
[[nodiscard]] inline std::expected<void, NativeError> Invokeqsort(
    void* base,
    SizeT numOfElements,
    SizeT sizeOfElements,
    ULongPtr compareFunction) noexcept
{
    const auto fn = Resolveqsort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(base, numOfElements, sizeOfElements, compareFunction);
    return {};
}

/// @brief Exported ntdll routine `qsort_s` (SDK-verified, ordinal 2468, RVA 0x12BFA0).
/// @param base [in] Source type `void*`.
/// @param numOfElements [in] Source type `rsize_t`.
/// @param sizeOfElements [in] Source type `rsize_t`.
/// @param compareFunction [in] Source type `_CoreCrtSecureSearchSortCompareFunction`.
/// @param context [in] Source type `void*`.
/// @return `void`.
using TFnqsort_s = void(__cdecl*)(
    void* base,
    SizeT numOfElements,
    SizeT sizeOfElements,
    ULongPtr compareFunction,
    void* context);
/// @brief Dynamically resolves `qsort_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnqsort_s, NativeError> Resolveqsort_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnqsort_s>(s_cache, ModuleNames::NtDll, "qsort_s");
}
[[nodiscard]] inline std::expected<void, NativeError> Invokeqsort_s(
    void* base,
    SizeT numOfElements,
    SizeT sizeOfElements,
    ULongPtr compareFunction,
    void* context) noexcept
{
    const auto fn = Resolveqsort_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(base, numOfElements, sizeOfElements, compareFunction, context);
    return {};
}

/// @brief Exported ntdll routine `sin` (SDK-verified, ordinal 2469, RVA 0x12A400).
/// @param x [in] Source type `double`.
/// @return `double`.
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtRaiseException`
using TFnsin = double(__cdecl*)(double x);
/// @brief Dynamically resolves `sin` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnsin, NativeError> Resolvesin() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnsin>(s_cache, ModuleNames::NtDll, "sin");
}
[[nodiscard]] inline std::expected<double, NativeError> Invokesin(double x) noexcept
{
    const auto fn = Resolvesin();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x);
}

/// @brief Exported ntdll routine `sprintf` (manual-audited, ordinal 2470, RVA 0x12C390).
/// @param destination [out] Source type `PSTR`.
/// @param format [in] Source type `PCSTR`.
/// @return `std::int32_t`.
/// @note Caller supplies sufficient space for the entire result and terminator. The second argument is the format string.
using TFnsprintf = std::int32_t(__cdecl*)(char* destination, const char* format, ...);
/// @brief Dynamically resolves `sprintf` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnsprintf, NativeError> Resolvesprintf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnsprintf>(s_cache, ModuleNames::NtDll, "sprintf");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokesprintf(
    char* destination,
    const char* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = Resolvesprintf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, format, arguments...);
}

/// @brief Exported ntdll routine `sprintf_s` (manual-audited, ordinal 2471, RVA 0x133860).
/// @param destination [out] Source type `PSTR`.
/// @param capacity [in] Source type `SIZE_T`.
/// @param format [in] Source type `PCSTR`.
/// @return `std::int32_t`.
/// @note The destination capacity includes room for the terminator and is measured in bytes.
/// @note Win32 callers: `ntdll!RtlEthernetAddressToStringA`, `ntdll!RtlIpv4AddressToStringA`, `ntdll!RtlIpv6AddressToStringA`
using TFnsprintf_s = std::int32_t(__cdecl*)(char* destination, SizeT capacity, const char* format, ...);
/// @brief Dynamically resolves `sprintf_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnsprintf_s, NativeError> Resolvesprintf_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnsprintf_s>(s_cache, ModuleNames::NtDll, "sprintf_s");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokesprintf_s(
    char* destination,
    SizeT capacity,
    const char* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = Resolvesprintf_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, capacity, format, arguments...);
}

/// @brief Exported ntdll routine `sqrt` (SDK-verified, ordinal 2472, RVA 0x12C430).
/// @param x [in] Source type `double`.
/// @return `double`.
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtRaiseException`
/// @note Win32 callers: `kernelbase!GetIntegratedDisplaySize`
using TFnsqrt = double(__cdecl*)(double x);
/// @brief Dynamically resolves `sqrt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnsqrt, NativeError> Resolvesqrt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnsqrt>(s_cache, ModuleNames::NtDll, "sqrt");
}
[[nodiscard]] inline std::expected<double, NativeError> Invokesqrt(double x) noexcept
{
    const auto fn = Resolvesqrt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x);
}

/// @brief Exported ntdll routine `sscanf` (manual-audited, ordinal 2473, RVA 0x12C560).
/// @param input [in] Source type `PCSTR`.
/// @param format [in] Source type `PCSTR`.
/// @return `std::int32_t`.
/// @note Pass one typed destination pointer for each assignment in the format.
using TFnsscanf = std::int32_t(__cdecl*)(const char* input, const char* format, ...);
/// @brief Dynamically resolves `sscanf` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnsscanf, NativeError> Resolvesscanf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnsscanf>(s_cache, ModuleNames::NtDll, "sscanf");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokesscanf(
    const char* input,
    const char* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = Resolvesscanf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(input, format, arguments...);
}

/// @brief Exported ntdll routine `sscanf_s` (manual-audited, ordinal 2474, RVA 0x1338E0).
/// @param input [in] Source type `PCSTR`.
/// @param format [in] Source type `PCSTR`.
/// @return `std::int32_t`.
/// @note Character and string destinations also need an unsigned size argument.
/// @note Win32 callers: `ntdll!RtlIncrementCorrelationVector`
using TFnsscanf_s = std::int32_t(__cdecl*)(const char* input, const char* format, ...);
/// @brief Dynamically resolves `sscanf_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnsscanf_s, NativeError> Resolvesscanf_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnsscanf_s>(s_cache, ModuleNames::NtDll, "sscanf_s");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokesscanf_s(
    const char* input,
    const char* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = Resolvesscanf_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(input, format, arguments...);
}

/// @brief Exported ntdll routine `strcat` (clean-room binary inference, ordinal 2475, RVA 0x16C230).
/// @param inputBuffer [in] Source type `const ULONG64*`.
/// @param inputBufferLength [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=__cdecl).
using TFnstrcat = ULongPtr(__cdecl*)(const std::uint64_t* inputBuffer, ULongPtr inputBufferLength);
/// @brief Dynamically resolves `strcat` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrcat, NativeError> Resolvestrcat() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrcat>(s_cache, ModuleNames::NtDll, "strcat");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> Invokestrcat(const std::uint64_t* inputBuffer, ULongPtr inputBufferLength) noexcept
{
    const auto fn = Resolvestrcat();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBufferLength);
}

/// @brief Exported ntdll routine `strcat_s` (SDK-verified, ordinal 2476, RVA 0x133940).
/// @param destination [out] Source type `char*`.
/// @param sizeInBytes [in] Source type `rsize_t`.
/// @param source [in,optional] Source type `const char*`.
/// @return `std::int32_t`.
/// @note Win32 callers: `cryptsp!CryptAcquireContextA`, `cryptsp!CryptGetDefaultProviderA`, `cryptsp!CryptSetProviderExA`
using TFnstrcat_s = std::int32_t(__cdecl*)(char* destination, SizeT sizeInBytes, const char* source);
/// @brief Dynamically resolves `strcat_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrcat_s, NativeError> Resolvestrcat_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrcat_s>(s_cache, ModuleNames::NtDll, "strcat_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokestrcat_s(char* destination, SizeT sizeInBytes, const char* source) noexcept
{
    const auto fn = Resolvestrcat_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, sizeInBytes, source);
}

/// @brief Exported ntdll routine `strchr` (SDK-verified, ordinal 2477, RVA 0x12C650).
/// @param str [in] Source type `const char*`.
/// @param val [in] Source type `int`.
/// @return `void*`.
/// @note Win32 callers: `kernel32!SetEnvironmentStringsA`, `kernelbase!NeedCurrentDirectoryForExePathA`, `sechost!StartTraceA`
using TFnstrchr = void*(__cdecl*)(const char* str, std::int32_t val);
/// @brief Dynamically resolves `strchr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrchr, NativeError> Resolvestrchr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrchr>(s_cache, ModuleNames::NtDll, "strchr");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invokestrchr(const char* str, std::int32_t val) noexcept
{
    const auto fn = Resolvestrchr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, val);
}

/// @brief Exported ntdll routine `strcmp` (SDK-verified, ordinal 2478, RVA 0x16C3D0).
/// @param str1 [in] Source type `const char*`.
/// @param str2 [in] Source type `const char*`.
/// @return `std::int32_t`.
/// @note Win32 callers: `crypt32!CertGetEnhancedKeyUsage`, `crypt32!CertGetIntendedKeyUsage`, `crypt32!CertIsValidCRLForCertificate`, `crypt32!CryptMsgControl`, `crypt32!CryptMsgGetParam`, `crypt32!CryptSIPRetrieveSubjectGuid`
using TFnstrcmp = std::int32_t(__cdecl*)(const char* str1, const char* str2);
/// @brief Dynamically resolves `strcmp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrcmp, NativeError> Resolvestrcmp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrcmp>(s_cache, ModuleNames::NtDll, "strcmp");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokestrcmp(const char* str1, const char* str2) noexcept
{
    const auto fn = Resolvestrcmp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str1, str2);
}

/// @brief Exported ntdll routine `strcpy` (clean-room binary inference, ordinal 2479, RVA 0x16C2F0).
/// @param strcpyContext [in] Source type `ULONG_PTR`.
/// @param string2 [in] Source type `PCSTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=__cdecl).
using TFnstrcpy = void(__cdecl*)(ULongPtr strcpyContext, const char* string2);
/// @brief Dynamically resolves `strcpy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrcpy, NativeError> Resolvestrcpy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrcpy>(s_cache, ModuleNames::NtDll, "strcpy");
}
[[nodiscard]] inline std::expected<void, NativeError> Invokestrcpy(ULongPtr strcpyContext, const char* string2) noexcept
{
    const auto fn = Resolvestrcpy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(strcpyContext, string2);
    return {};
}

/// @brief Exported ntdll routine `strcpy_s` (SDK-verified, ordinal 2480, RVA 0x1339D0).
/// @param destination [out] Source type `char*`.
/// @param sizeInBytes [in] Source type `rsize_t`.
/// @param source [in,optional] Source type `const char*`.
/// @return `std::int32_t`.
/// @note Win32 callers: `cryptsp!CryptAcquireContextA`, `cryptsp!CryptGetDefaultProviderA`, `cryptsp!CryptSetProviderExA`, `ntdll!RtlIncrementCorrelationVector`, `user32!WinHelpW`
using TFnstrcpy_s = std::int32_t(__cdecl*)(char* destination, SizeT sizeInBytes, const char* source);
/// @brief Dynamically resolves `strcpy_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrcpy_s, NativeError> Resolvestrcpy_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrcpy_s>(s_cache, ModuleNames::NtDll, "strcpy_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokestrcpy_s(char* destination, SizeT sizeInBytes, const char* source) noexcept
{
    const auto fn = Resolvestrcpy_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, sizeInBytes, source);
}

/// @brief Exported ntdll routine `strcspn` (SDK-verified, ordinal 2481, RVA 0x12C6E0).
/// @param str [in] Source type `const char*`.
/// @param control [in] Source type `const char*`.
/// @return `SizeT`.
using TFnstrcspn = SizeT(__cdecl*)(const char* str, const char* control);
/// @brief Dynamically resolves `strcspn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrcspn, NativeError> Resolvestrcspn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrcspn>(s_cache, ModuleNames::NtDll, "strcspn");
}
[[nodiscard]] inline std::expected<SizeT, NativeError> Invokestrcspn(const char* str, const char* control) noexcept
{
    const auto fn = Resolvestrcspn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, control);
}

/// @brief Exported ntdll routine `strlen` (SDK-verified, ordinal 2482, RVA 0x16C4A0).
/// @param str [in] Source type `const char*`.
/// @return `SizeT`.
/// @note Win32 callers: `kernel32!GetExpandedNameW`, `kernel32!GetPrivateProfileStringA`, `kernel32!SetEnvironmentStringsA`, `kernel32!UpdateResourceA`, `kernelbase!CharLowerA`, `kernelbase!CharUpperA`
using TFnstrlen = SizeT(__cdecl*)(const char* str);
/// @brief Dynamically resolves `strlen` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrlen, NativeError> Resolvestrlen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrlen>(s_cache, ModuleNames::NtDll, "strlen");
}
[[nodiscard]] inline std::expected<SizeT, NativeError> Invokestrlen(const char* str) noexcept
{
    const auto fn = Resolvestrlen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str);
}

/// @brief Exported ntdll routine `strncat` (clean-room binary inference, ordinal 2483, RVA 0x16C570).
/// @param inputBuffer [in] Source type `const ULONG64*`.
/// @param inputBuffer2 [in] Source type `const ULONG64*`.
/// @param inputBuffer2Length [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=__cdecl).
using TFnstrncat = ULongPtr(__cdecl*)(
    const std::uint64_t* inputBuffer,
    const std::uint64_t* inputBuffer2,
    ULongPtr inputBuffer2Length);
/// @brief Dynamically resolves `strncat` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrncat, NativeError> Resolvestrncat() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrncat>(s_cache, ModuleNames::NtDll, "strncat");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> Invokestrncat(
    const std::uint64_t* inputBuffer,
    const std::uint64_t* inputBuffer2,
    ULongPtr inputBuffer2Length) noexcept
{
    const auto fn = Resolvestrncat();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBuffer2, inputBuffer2Length);
}

/// @brief Exported ntdll routine `strncat_s` (SDK-verified, ordinal 2484, RVA 0x133A60).
/// @param destination [out,optional] Source type `char*`.
/// @param sizeInBytes [in] Source type `rsize_t`.
/// @param source [in] Source type `const char*`.
/// @param maxCount [in] Source type `rsize_t`.
/// @return `std::int32_t`.
/// @note Win32 callers: `kernelbase!LoadLibraryA`
using TFnstrncat_s = std::int32_t(__cdecl*)(char* destination, SizeT sizeInBytes, const char* source, SizeT maxCount);
/// @brief Dynamically resolves `strncat_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrncat_s, NativeError> Resolvestrncat_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrncat_s>(s_cache, ModuleNames::NtDll, "strncat_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokestrncat_s(char* destination, SizeT sizeInBytes, const char* source, SizeT maxCount) noexcept
{
    const auto fn = Resolvestrncat_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, sizeInBytes, source, maxCount);
}

/// @brief Exported ntdll routine `strncmp` (SDK-verified, ordinal 2485, RVA 0x16C730).
/// @param str1 [in] Source type `const char*`.
/// @param str2 [in] Source type `const char*`.
/// @param maxCount [in] Source type `size_t`.
/// @return `std::int32_t`.
/// @note Win32 callers: `crypt32!CertSetCertificateContextPropertiesFromCTLEntry`, `imagehlp!ImageGetDigestStream`, `ntdll!RtlValidateCorrelationVector`
using TFnstrncmp = std::int32_t(__cdecl*)(const char* str1, const char* str2, SizeT maxCount);
/// @brief Dynamically resolves `strncmp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrncmp, NativeError> Resolvestrncmp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrncmp>(s_cache, ModuleNames::NtDll, "strncmp");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokestrncmp(const char* str1, const char* str2, SizeT maxCount) noexcept
{
    const auto fn = Resolvestrncmp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str1, str2, maxCount);
}

/// @brief Exported ntdll routine `strncpy` (clean-room binary inference, ordinal 2486, RVA 0x16C810).
/// @param strncpyContext [in] Source type `ULONG_PTR`.
/// @param outputPointer [in,out] Source type `PVOID`.
/// @param mode [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=__cdecl).
/// @note Win32 callers: `gdi32full!PlayMetaFileRecord`
using TFnstrncpy = ULongPtr(__cdecl*)(ULongPtr strncpyContext, void* outputPointer, ULongPtr mode);
/// @brief Dynamically resolves `strncpy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrncpy, NativeError> Resolvestrncpy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrncpy>(s_cache, ModuleNames::NtDll, "strncpy");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> Invokestrncpy(ULongPtr strncpyContext, void* outputPointer, ULongPtr mode) noexcept
{
    const auto fn = Resolvestrncpy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(strncpyContext, outputPointer, mode);
}

/// @brief Exported ntdll routine `strncpy_s` (SDK-verified, ordinal 2487, RVA 0x133B60).
/// @param destination [out,optional] Source type `char*`.
/// @param sizeInBytes [in] Source type `rsize_t`.
/// @param source [in,optional] Source type `const char*`.
/// @param maxCount [in] Source type `rsize_t`.
/// @return `std::int32_t`.
/// @note Win32 callers: `kernel32!GetPrivateProfileStringA`, `ntdll!_splitpath_s`, `sspicli!LsaLookupAuthenticationPackage`
using TFnstrncpy_s = std::int32_t(__cdecl*)(char* destination, SizeT sizeInBytes, const char* source, SizeT maxCount);
/// @brief Dynamically resolves `strncpy_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrncpy_s, NativeError> Resolvestrncpy_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrncpy_s>(s_cache, ModuleNames::NtDll, "strncpy_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokestrncpy_s(char* destination, SizeT sizeInBytes, const char* source, SizeT maxCount) noexcept
{
    const auto fn = Resolvestrncpy_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, sizeInBytes, source, maxCount);
}

/// @brief Exported ntdll routine `strnlen` (SDK-verified, ordinal 2488, RVA 0x12C780).
/// @param string [out] Source type `char*`.
/// @param maxCount [in] Source type `size_t`.
/// @return `SizeT`.
/// @note Win32 callers: `ntdll!_strlwr_s`, `ntdll!_strupr_s`
using TFnstrnlen = SizeT(__cdecl*)(char* string, SizeT maxCount);
/// @brief Dynamically resolves `strnlen` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrnlen, NativeError> Resolvestrnlen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrnlen>(s_cache, ModuleNames::NtDll, "strnlen");
}
[[nodiscard]] inline std::expected<SizeT, NativeError> Invokestrnlen(char* string, SizeT maxCount) noexcept
{
    const auto fn = Resolvestrnlen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, maxCount);
}

/// @brief Exported ntdll routine `strpbrk` (SDK-verified, ordinal 2489, RVA 0x12C8D0).
/// @param str [out] Source type `char*`.
/// @param control [in] Source type `const char*`.
/// @return `void*`.
using TFnstrpbrk = void*(__cdecl*)(char* str, const char* control);
/// @brief Dynamically resolves `strpbrk` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrpbrk, NativeError> Resolvestrpbrk() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrpbrk>(s_cache, ModuleNames::NtDll, "strpbrk");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invokestrpbrk(char* str, const char* control) noexcept
{
    const auto fn = Resolvestrpbrk();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, control);
}

/// @brief Exported ntdll routine `strrchr` (SDK-verified, ordinal 2490, RVA 0x12C950).
/// @param str [in] Source type `const char*`.
/// @param ch [in] Source type `int`.
/// @return `void*`.
/// @note Win32 callers: `imagehlp!SplitSymbols`, `sechost!StartTraceA`
using TFnstrrchr = void*(__cdecl*)(const char* str, std::int32_t ch);
/// @brief Dynamically resolves `strrchr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrrchr, NativeError> Resolvestrrchr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrrchr>(s_cache, ModuleNames::NtDll, "strrchr");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invokestrrchr(const char* str, std::int32_t ch) noexcept
{
    const auto fn = Resolvestrrchr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, ch);
}

/// @brief Exported ntdll routine `strspn` (SDK-verified, ordinal 2491, RVA 0x12CAA0).
/// @param str [in] Source type `const char*`.
/// @param control [in] Source type `const char*`.
/// @return `SizeT`.
using TFnstrspn = SizeT(__cdecl*)(const char* str, const char* control);
/// @brief Dynamically resolves `strspn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrspn, NativeError> Resolvestrspn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrspn>(s_cache, ModuleNames::NtDll, "strspn");
}
[[nodiscard]] inline std::expected<SizeT, NativeError> Invokestrspn(const char* str, const char* control) noexcept
{
    const auto fn = Resolvestrspn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, control);
}

/// @brief Exported ntdll routine `strstr` (SDK-verified, ordinal 2492, RVA 0x12CB30).
/// @param str [in] Source type `const char*`.
/// @param subStr [out] Source type `char*`.
/// @return `void*`.
/// @note Win32 callers: `sechost!StartTraceA`
using TFnstrstr = void*(__cdecl*)(const char* str, char* subStr);
/// @brief Dynamically resolves `strstr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrstr, NativeError> Resolvestrstr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrstr>(s_cache, ModuleNames::NtDll, "strstr");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invokestrstr(const char* str, char* subStr) noexcept
{
    const auto fn = Resolvestrstr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, subStr);
}

/// @brief Exported ntdll routine `strtok_s` (SDK-verified, ordinal 2493, RVA 0x133C60).
/// @param string [in,optional] Source type `char*`.
/// @param delimiter [in] Source type `const char*`.
/// @param context [out] Source type `char**`.
/// @return `char*`.
using TFnstrtok_s = char*(__cdecl*)(char* string, const char* delimiter, char** context);
/// @brief Dynamically resolves `strtok_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrtok_s, NativeError> Resolvestrtok_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrtok_s>(s_cache, ModuleNames::NtDll, "strtok_s");
}
[[nodiscard]] inline std::expected<char*, NativeError> Invokestrtok_s(char* string, const char* delimiter, char** context) noexcept
{
    const auto fn = Resolvestrtok_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, delimiter, context);
}

/// @brief Exported ntdll routine `strtol` (SDK-verified, ordinal 2494, RVA 0x12CF60).
/// @param string [in] Source type `const char*`.
/// @param endPtr [in] Source type `char**`.
/// @param radix [in] Source type `int`.
/// @return `std::int32_t`.
/// @note Win32 callers: `ntdll!RtlIpv6StringToAddressA`
using TFnstrtol = std::int32_t(__cdecl*)(const char* string, char** endPtr, std::int32_t radix);
/// @brief Dynamically resolves `strtol` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrtol, NativeError> Resolvestrtol() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrtol>(s_cache, ModuleNames::NtDll, "strtol");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokestrtol(const char* string, char** endPtr, std::int32_t radix) noexcept
{
    const auto fn = Resolvestrtol();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, endPtr, radix);
}

/// @brief Exported ntdll routine `strtoul` (SDK-verified, ordinal 2495, RVA 0x12CFC0).
/// @param string [in] Source type `const char*`.
/// @param endPtr [in] Source type `char**`.
/// @param radix [in] Source type `int`.
/// @return `std::uint32_t`.
using TFnstrtoul = std::uint32_t(__cdecl*)(const char* string, char** endPtr, std::int32_t radix);
/// @brief Dynamically resolves `strtoul` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnstrtoul, NativeError> Resolvestrtoul() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnstrtoul>(s_cache, ModuleNames::NtDll, "strtoul");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> Invokestrtoul(const char* string, char** endPtr, std::int32_t radix) noexcept
{
    const auto fn = Resolvestrtoul();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, endPtr, radix);
}

/// @brief Exported ntdll routine `swprintf` (manual-audited, ordinal 2496, RVA 0x128790).
/// @param destination [out] Source type `PWSTR`.
/// @param format [in] Source type `PCWSTR`.
/// @return `std::int32_t`.
/// @note Caller supplies sufficient space for the entire result and terminator. The second argument is the format string.
using TFnswprintf = std::int32_t(__cdecl*)(wchar_t* destination, const wchar_t* format, ...);
/// @brief Dynamically resolves `swprintf` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnswprintf, NativeError> Resolveswprintf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnswprintf>(s_cache, ModuleNames::NtDll, "swprintf");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeswprintf(
    wchar_t* destination,
    const wchar_t* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = Resolveswprintf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, format, arguments...);
}

/// @brief Exported ntdll routine `swprintf_s` (manual-audited, ordinal 2497, RVA 0x133DD0).
/// @param destination [out] Source type `PWSTR`.
/// @param capacity [in] Source type `SIZE_T`.
/// @param format [in] Source type `PCWSTR`.
/// @return `std::int32_t`.
/// @note The destination capacity includes room for the terminator and is measured in wide characters.
/// @note Win32 callers: `kernelbase!ReplaceFileExInternal`, `ntdll!RtlEthernetAddressToStringW`, `ntdll!RtlIpv4AddressToStringW`, `ntdll!RtlIpv6AddressToStringW`
using TFnswprintf_s = std::int32_t(__cdecl*)(wchar_t* destination, SizeT capacity, const wchar_t* format, ...);
/// @brief Dynamically resolves `swprintf_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnswprintf_s, NativeError> Resolveswprintf_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnswprintf_s>(s_cache, ModuleNames::NtDll, "swprintf_s");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeswprintf_s(
    wchar_t* destination,
    SizeT capacity,
    const wchar_t* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = Resolveswprintf_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, capacity, format, arguments...);
}

/// @brief Exported ntdll routine `swscanf_s` (manual-audited, ordinal 2498, RVA 0x133E60).
/// @param input [in] Source type `PCWSTR`.
/// @param format [in] Source type `PCWSTR`.
/// @return `std::int32_t`.
/// @note Character and string destinations also need an unsigned size argument.
/// @note Win32 callers: `advapi32!LsaLookupPrivilegeDisplayName`
using TFnswscanf_s = std::int32_t(__cdecl*)(const wchar_t* input, const wchar_t* format, ...);
/// @brief Dynamically resolves `swscanf_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnswscanf_s, NativeError> Resolveswscanf_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnswscanf_s>(s_cache, ModuleNames::NtDll, "swscanf_s");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeswscanf_s(
    const wchar_t* input,
    const wchar_t* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = Resolveswscanf_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(input, format, arguments...);
}

/// @brief Exported ntdll routine `tan` (SDK-verified, ordinal 2499, RVA 0x12D000).
/// @param x [in] Source type `double`.
/// @return `double`.
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtRaiseException`
using TFntan = double(__cdecl*)(double x);
/// @brief Dynamically resolves `tan` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFntan, NativeError> Resolvetan() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFntan>(s_cache, ModuleNames::NtDll, "tan");
}
[[nodiscard]] inline std::expected<double, NativeError> Invoketan(double x) noexcept
{
    const auto fn = Resolvetan();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x);
}

/// @brief Exported ntdll routine `tolower` (SDK-verified, ordinal 2500, RVA 0x12D530).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
using TFntolower = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `tolower` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFntolower, NativeError> Resolvetolower() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFntolower>(s_cache, ModuleNames::NtDll, "tolower");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoketolower(std::int32_t c) noexcept
{
    const auto fn = Resolvetolower();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `toupper` (SDK-verified, ordinal 2501, RVA 0x12D570).
/// @param c [in] Source type `int`.
/// @return `std::int32_t`.
using TFntoupper = std::int32_t(__cdecl*)(std::int32_t c);
/// @brief Dynamically resolves `toupper` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFntoupper, NativeError> Resolvetoupper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFntoupper>(s_cache, ModuleNames::NtDll, "toupper");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invoketoupper(std::int32_t c) noexcept
{
    const auto fn = Resolvetoupper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `towlower` (SDK-verified, ordinal 2502, RVA 0x12D5E0).
/// @param c [in] Source type `wint_t`.
/// @return `std::uint16_t`.
using TFntowlower = std::uint16_t(__cdecl*)(std::uint16_t c);
/// @brief Dynamically resolves `towlower` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFntowlower, NativeError> Resolvetowlower() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFntowlower>(s_cache, ModuleNames::NtDll, "towlower");
}
[[nodiscard]] inline std::expected<std::uint16_t, NativeError> Invoketowlower(std::uint16_t c) noexcept
{
    const auto fn = Resolvetowlower();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `towupper` (SDK-verified, ordinal 2503, RVA 0x12D610).
/// @param c [in] Source type `wint_t`.
/// @return `std::uint16_t`.
using TFntowupper = std::uint16_t(__cdecl*)(std::uint16_t c);
/// @brief Dynamically resolves `towupper` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFntowupper, NativeError> Resolvetowupper() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFntowupper>(s_cache, ModuleNames::NtDll, "towupper");
}
[[nodiscard]] inline std::expected<std::uint16_t, NativeError> Invoketowupper(std::uint16_t c) noexcept
{
    const auto fn = Resolvetowupper();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(c);
}

/// @brief Exported ntdll routine `vsprintf` (manual-audited, ordinal 2506, RVA 0x128970).
/// @param destination [out] Source type `PSTR`.
/// @param format [in] Source type `PCSTR`.
/// @param argumentList [in] Source type `va_list`.
/// @return `std::int32_t`.
/// @note Caller supplies sufficient space for the entire result and terminator. The second argument is the format string.
using TFnvsprintf = std::int32_t(__cdecl*)(char* destination, const char* format, std::va_list argumentList);
/// @brief Dynamically resolves `vsprintf` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnvsprintf, NativeError> Resolvevsprintf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnvsprintf>(s_cache, ModuleNames::NtDll, "vsprintf");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokevsprintf(char* destination, const char* format, std::va_list argumentList) noexcept
{
    const auto fn = Resolvevsprintf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, format, argumentList);
}

/// @brief Exported ntdll routine `vsprintf_s` (manual-audited, ordinal 2507, RVA 0x133890).
/// @param destination [out] Source type `PSTR`.
/// @param capacity [in] Source type `SIZE_T`.
/// @param format [in] Source type `PCSTR`.
/// @param argumentList [in] Source type `va_list`.
/// @return `std::int32_t`.
/// @note The destination capacity includes room for the terminator and is measured in bytes.
/// @note Win32 callers: `ntdll!sprintf_s`
using TFnvsprintf_s = std::int32_t(__cdecl*)(
    char* destination,
    SizeT capacity,
    const char* format,
    std::va_list argumentList);
/// @brief Dynamically resolves `vsprintf_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnvsprintf_s, NativeError> Resolvevsprintf_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnvsprintf_s>(s_cache, ModuleNames::NtDll, "vsprintf_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokevsprintf_s(
    char* destination,
    SizeT capacity,
    const char* format,
    std::va_list argumentList) noexcept
{
    const auto fn = Resolvevsprintf_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, capacity, format, argumentList);
}

/// @brief Exported ntdll routine `vswprintf_s` (manual-audited, ordinal 2508, RVA 0x133E00).
/// @param destination [out] Source type `PWSTR`.
/// @param capacity [in] Source type `SIZE_T`.
/// @param format [in] Source type `PCWSTR`.
/// @param argumentList [in] Source type `va_list`.
/// @return `std::int32_t`.
/// @note The destination capacity includes room for the terminator and is measured in wide characters.
/// @note Win32 callers: `ntdll!swprintf_s`
using TFnvswprintf_s = std::int32_t(__cdecl*)(
    wchar_t* destination,
    SizeT capacity,
    const wchar_t* format,
    std::va_list argumentList);
/// @brief Dynamically resolves `vswprintf_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnvswprintf_s, NativeError> Resolvevswprintf_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnvswprintf_s>(s_cache, ModuleNames::NtDll, "vswprintf_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokevswprintf_s(
    wchar_t* destination,
    SizeT capacity,
    const wchar_t* format,
    std::va_list argumentList) noexcept
{
    const auto fn = Resolvevswprintf_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, capacity, format, argumentList);
}

/// @brief Exported ntdll routine `wcscat` (PDB-IPI-verified, ordinal 2509, RVA 0x12D620).
/// @param string [in,out] Source type `PWSTR`.
/// @param string2 [in] Source type `PCWSTR`.
/// @return `wchar_t*`.
using TFnwcscat = wchar_t*(__cdecl*)(wchar_t* string, const wchar_t* string2);
/// @brief Dynamically resolves `wcscat` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcscat, NativeError> Resolvewcscat() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcscat>(s_cache, ModuleNames::NtDll, "wcscat");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> Invokewcscat(wchar_t* string, const wchar_t* string2) noexcept
{
    const auto fn = Resolvewcscat();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, string2);
}

/// @brief Exported ntdll routine `wcscat_s` (SDK-verified, ordinal 2510, RVA 0x133EC0).
/// @param destination [out] Source type `wchar_t*`.
/// @param sizeInWords [in] Source type `rsize_t`.
/// @param source [in,optional] Source type `const wchar_t*`.
/// @return `std::int32_t`.
/// @note Win32 callers: `kernelbase!ReplaceFileExInternal`, `ntdll!RtlConvertSidToUnicodeString`
using TFnwcscat_s = std::int32_t(__cdecl*)(wchar_t* destination, SizeT sizeInWords, const wchar_t* source);
/// @brief Dynamically resolves `wcscat_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcscat_s, NativeError> Resolvewcscat_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcscat_s>(s_cache, ModuleNames::NtDll, "wcscat_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokewcscat_s(wchar_t* destination, SizeT sizeInWords, const wchar_t* source) noexcept
{
    const auto fn = Resolvewcscat_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, sizeInWords, source);
}

/// @brief Exported ntdll routine `wcschr` (SDK-verified, ordinal 2511, RVA 0x12D6A0).
/// @param str [out] Source type `wchar_t*`.
/// @param ch [in] Source type `wchar_t`.
/// @return `void*`.
/// @note Win32 callers: `clusapi!AddClusterNodeEx`, `dbghelp!SymGetTypeFromNameW`, `iphlpapi!ParseNetworkString`, `kernelbase!EnumPageFilesW`, `kernelbase!GetPackageFamilyNameFromToken`, `kernelbase!NeedCurrentDirectoryForExePathW`
using TFnwcschr = void*(__cdecl*)(wchar_t* str, wchar_t ch);
/// @brief Dynamically resolves `wcschr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcschr, NativeError> Resolvewcschr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcschr>(s_cache, ModuleNames::NtDll, "wcschr");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invokewcschr(wchar_t* str, wchar_t ch) noexcept
{
    const auto fn = Resolvewcschr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, ch);
}

/// @brief Exported ntdll routine `wcscmp` (SDK-verified, ordinal 2512, RVA 0x12D720).
/// @param string1 [in] Source type `const wchar_t*`.
/// @param string2 [in] Source type `const wchar_t*`.
/// @return `std::int32_t`.
/// @note Win32 callers: `bcrypt!BCryptDeriveKeyCapi`, `bcrypt!BCryptExportKey`, `bcrypt!BCryptGetProperty`, `bcrypt!BCryptImportKey`, `bcrypt!BCryptImportKeyPair`, `kernelbase!QueryDosDeviceW`
using TFnwcscmp = std::int32_t(__cdecl*)(const wchar_t* string1, const wchar_t* string2);
/// @brief Dynamically resolves `wcscmp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcscmp, NativeError> Resolvewcscmp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcscmp>(s_cache, ModuleNames::NtDll, "wcscmp");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokewcscmp(const wchar_t* string1, const wchar_t* string2) noexcept
{
    const auto fn = Resolvewcscmp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2);
}

/// @brief Exported ntdll routine `wcscpy` (PDB-IPI-verified, ordinal 2513, RVA 0x12D660).
/// @param string [in,out] Source type `PWSTR`.
/// @param string2 [in] Source type `PCWSTR`.
/// @return `wchar_t*`.
using TFnwcscpy = wchar_t*(__cdecl*)(wchar_t* string, const wchar_t* string2);
/// @brief Dynamically resolves `wcscpy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcscpy, NativeError> Resolvewcscpy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcscpy>(s_cache, ModuleNames::NtDll, "wcscpy");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> Invokewcscpy(wchar_t* string, const wchar_t* string2) noexcept
{
    const auto fn = Resolvewcscpy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, string2);
}

/// @brief Exported ntdll routine `wcscpy_s` (SDK-verified, ordinal 2514, RVA 0x133F60).
/// @param destination [out] Source type `wchar_t*`.
/// @param sizeInWords [in] Source type `rsize_t`.
/// @param source [in,optional] Source type `const wchar_t*`.
/// @return `std::int32_t`.
/// @note Win32 callers: `kernel32!SetFileShortNameW`, `kernelbase!ReplaceFileExInternal`, `ntdll!RtlConvertSidToUnicodeString`
using TFnwcscpy_s = std::int32_t(__cdecl*)(wchar_t* destination, SizeT sizeInWords, const wchar_t* source);
/// @brief Dynamically resolves `wcscpy_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcscpy_s, NativeError> Resolvewcscpy_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcscpy_s>(s_cache, ModuleNames::NtDll, "wcscpy_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokewcscpy_s(wchar_t* destination, SizeT sizeInWords, const wchar_t* source) noexcept
{
    const auto fn = Resolvewcscpy_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, sizeInWords, source);
}

/// @brief Exported ntdll routine `wcscspn` (SDK-verified, ordinal 2515, RVA 0x12D760).
/// @param string [in] Source type `const wchar_t*`.
/// @param control [out] Source type `wchar_t*`.
/// @return `SizeT`.
/// @note Win32 callers: `kernelbase!SetComputerNameEx2W`, `kernelbase!SetComputerNameW`
using TFnwcscspn = SizeT(__cdecl*)(const wchar_t* string, wchar_t* control);
/// @brief Dynamically resolves `wcscspn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcscspn, NativeError> Resolvewcscspn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcscspn>(s_cache, ModuleNames::NtDll, "wcscspn");
}
[[nodiscard]] inline std::expected<SizeT, NativeError> Invokewcscspn(const wchar_t* string, wchar_t* control) noexcept
{
    const auto fn = Resolvewcscspn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, control);
}

/// @brief Exported ntdll routine `wcslen` (SDK-verified, ordinal 2516, RVA 0x12D7D0).
/// @param string [in] Source type `const wchar_t*`.
/// @return `SizeT`.
/// @note Win32 callers: `kernel32!GetLongPathNameW`, `kernel32!GetPrivateProfileStringW`, `kernel32!GetShortPathNameW`, `kernel32!SetFileShortNameW`, `kernel32!SetVolumeMountPointW`, `kernelbase!BaseDllMapResourceIdW`
using TFnwcslen = SizeT(__cdecl*)(const wchar_t* string);
/// @brief Dynamically resolves `wcslen` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcslen, NativeError> Resolvewcslen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcslen>(s_cache, ModuleNames::NtDll, "wcslen");
}
[[nodiscard]] inline std::expected<SizeT, NativeError> Invokewcslen(const wchar_t* string) noexcept
{
    const auto fn = Resolvewcslen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}

/// @brief Exported ntdll routine `wcsncat` (PDB-IPI-verified, ordinal 2517, RVA 0x12D8F0).
/// @param string [in,out] Source type `PWSTR`.
/// @param string2 [in] Source type `PCWSTR`.
/// @param maxCount [in] Source type `ULONG64`.
/// @return `wchar_t*`.
using TFnwcsncat = wchar_t*(__cdecl*)(wchar_t* string, const wchar_t* string2, std::uint64_t maxCount);
/// @brief Dynamically resolves `wcsncat` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcsncat, NativeError> Resolvewcsncat() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcsncat>(s_cache, ModuleNames::NtDll, "wcsncat");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> Invokewcsncat(wchar_t* string, const wchar_t* string2, std::uint64_t maxCount) noexcept
{
    const auto fn = Resolvewcsncat();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, string2, maxCount);
}

/// @brief Exported ntdll routine `wcsncat_s` (SDK-verified, ordinal 2518, RVA 0x133FF0).
/// @param destination [out,optional] Source type `wchar_t*`.
/// @param sizeInWords [in] Source type `rsize_t`.
/// @param source [in] Source type `const wchar_t*`.
/// @param maxCount [in] Source type `rsize_t`.
/// @return `std::int32_t`.
using TFnwcsncat_s = std::int32_t(__cdecl*)(
    wchar_t* destination,
    SizeT sizeInWords,
    const wchar_t* source,
    SizeT maxCount);
/// @brief Dynamically resolves `wcsncat_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcsncat_s, NativeError> Resolvewcsncat_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcsncat_s>(s_cache, ModuleNames::NtDll, "wcsncat_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokewcsncat_s(
    wchar_t* destination,
    SizeT sizeInWords,
    const wchar_t* source,
    SizeT maxCount) noexcept
{
    const auto fn = Resolvewcsncat_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, sizeInWords, source, maxCount);
}

/// @brief Exported ntdll routine `wcsncmp` (SDK-verified, ordinal 2519, RVA 0x12D960).
/// @param string1 [in] Source type `const wchar_t*`.
/// @param string2 [in] Source type `const wchar_t*`.
/// @param maxCount [in] Source type `size_t`.
/// @return `std::int32_t`.
/// @note Win32 callers: `dhcpcsvc!DhcpDelPersistentRequestParams`, `kernelbase!PathCchAppend`, `kernelbase!PathCchAppendEx`, `kernelbase!PathCchIsRoot`, `kernelbase!PathCchRemoveExtension`, `kernelbase!PathCchRemoveFileSpec`
using TFnwcsncmp = std::int32_t(__cdecl*)(const wchar_t* string1, const wchar_t* string2, SizeT maxCount);
/// @brief Dynamically resolves `wcsncmp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcsncmp, NativeError> Resolvewcsncmp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcsncmp>(s_cache, ModuleNames::NtDll, "wcsncmp");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokewcsncmp(const wchar_t* string1, const wchar_t* string2, SizeT maxCount) noexcept
{
    const auto fn = Resolvewcsncmp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2, maxCount);
}

/// @brief Exported ntdll routine `wcsncpy` (PDB-IPI-verified, ordinal 2520, RVA 0x12D9A0).
/// @param string [in,out] Source type `PWSTR`.
/// @param string2 [in] Source type `PCWSTR`.
/// @param maxCount [in] Source type `ULONG64`.
/// @return `wchar_t*`.
using TFnwcsncpy = wchar_t*(__cdecl*)(wchar_t* string, const wchar_t* string2, std::uint64_t maxCount);
/// @brief Dynamically resolves `wcsncpy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcsncpy, NativeError> Resolvewcsncpy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcsncpy>(s_cache, ModuleNames::NtDll, "wcsncpy");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> Invokewcsncpy(wchar_t* string, const wchar_t* string2, std::uint64_t maxCount) noexcept
{
    const auto fn = Resolvewcsncpy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, string2, maxCount);
}

/// @brief Exported ntdll routine `wcsncpy_s` (SDK-verified, ordinal 2521, RVA 0x134100).
/// @param destination [out,optional] Source type `wchar_t*`.
/// @param sizeInWords [in] Source type `rsize_t`.
/// @param source [in,optional] Source type `const wchar_t*`.
/// @param maxCount [in] Source type `rsize_t`.
/// @return `std::int32_t`.
/// @note Win32 callers: `bcrypt!BCryptOpenAlgorithmProvider`, `kernel32!GetPrivateProfileStringW`, `kernelbase!GetDriveTypeW`, `mpr!WNetGetLastErrorW`, `ntdll!_wsplitpath_s`
using TFnwcsncpy_s = std::int32_t(__cdecl*)(
    wchar_t* destination,
    SizeT sizeInWords,
    const wchar_t* source,
    SizeT maxCount);
/// @brief Dynamically resolves `wcsncpy_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcsncpy_s, NativeError> Resolvewcsncpy_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcsncpy_s>(s_cache, ModuleNames::NtDll, "wcsncpy_s");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokewcsncpy_s(
    wchar_t* destination,
    SizeT sizeInWords,
    const wchar_t* source,
    SizeT maxCount) noexcept
{
    const auto fn = Resolvewcsncpy_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, sizeInWords, source, maxCount);
}

/// @brief Exported ntdll routine `wcsnlen` (SDK-verified, ordinal 2522, RVA 0x12DA20).
/// @param source [out] Source type `wchar_t*`.
/// @param maxCount [in] Source type `size_t`.
/// @return `SizeT`.
/// @note Win32 callers: `ntdll!_wcslwr_s`, `ntdll!_wcsupr_s`
using TFnwcsnlen = SizeT(__cdecl*)(wchar_t* source, SizeT maxCount);
/// @brief Dynamically resolves `wcsnlen` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcsnlen, NativeError> Resolvewcsnlen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcsnlen>(s_cache, ModuleNames::NtDll, "wcsnlen");
}
[[nodiscard]] inline std::expected<SizeT, NativeError> Invokewcsnlen(wchar_t* source, SizeT maxCount) noexcept
{
    const auto fn = Resolvewcsnlen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, maxCount);
}

/// @brief Exported ntdll routine `wcspbrk` (SDK-verified, ordinal 2523, RVA 0x12DBF0).
/// @param string [in] Source type `const wchar_t*`.
/// @param control [out] Source type `wchar_t*`.
/// @return `void*`.
using TFnwcspbrk = void*(__cdecl*)(const wchar_t* string, wchar_t* control);
/// @brief Dynamically resolves `wcspbrk` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcspbrk, NativeError> Resolvewcspbrk() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcspbrk>(s_cache, ModuleNames::NtDll, "wcspbrk");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invokewcspbrk(const wchar_t* string, wchar_t* control) noexcept
{
    const auto fn = Resolvewcspbrk();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, control);
}

/// @brief Exported ntdll routine `wcsrchr` (SDK-verified, ordinal 2524, RVA 0x12DC50).
/// @param str [out] Source type `wchar_t*`.
/// @param ch [in] Source type `wchar_t`.
/// @return `void*`.
/// @note Win32 callers: `sechost!StartTraceW`, `setupapi!SetupCopyOEMInfW`, `setupapi!SetupLogFileW`, `setupapi!pSetupMakeSurePathExists`, `sspicli!SspiGetTargetHostName`, `user32!RecordShutdownReason`
using TFnwcsrchr = void*(__cdecl*)(wchar_t* str, wchar_t ch);
/// @brief Dynamically resolves `wcsrchr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcsrchr, NativeError> Resolvewcsrchr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcsrchr>(s_cache, ModuleNames::NtDll, "wcsrchr");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invokewcsrchr(wchar_t* str, wchar_t ch) noexcept
{
    const auto fn = Resolvewcsrchr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, ch);
}

/// @brief Exported ntdll routine `wcsspn` (SDK-verified, ordinal 2525, RVA 0x12DD10).
/// @param string [in] Source type `const wchar_t*`.
/// @param control [out] Source type `wchar_t*`.
/// @return `SizeT`.
using TFnwcsspn = SizeT(__cdecl*)(const wchar_t* string, wchar_t* control);
/// @brief Dynamically resolves `wcsspn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcsspn, NativeError> Resolvewcsspn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcsspn>(s_cache, ModuleNames::NtDll, "wcsspn");
}
[[nodiscard]] inline std::expected<SizeT, NativeError> Invokewcsspn(const wchar_t* string, wchar_t* control) noexcept
{
    const auto fn = Resolvewcsspn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, control);
}

/// @brief Exported ntdll routine `wcsstr` (SDK-verified, ordinal 2526, RVA 0x12DD80).
/// @param str [out] Source type `wchar_t*`.
/// @param subStr [out] Source type `wchar_t*`.
/// @return `void*`.
/// @note Win32 callers: `sechost!StartTraceW`, `sspicli!SspiExcludePackage`
using TFnwcsstr = void*(__cdecl*)(wchar_t* str, wchar_t* subStr);
/// @brief Dynamically resolves `wcsstr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcsstr, NativeError> Resolvewcsstr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcsstr>(s_cache, ModuleNames::NtDll, "wcsstr");
}
[[nodiscard]] inline std::expected<void*, NativeError> Invokewcsstr(wchar_t* str, wchar_t* subStr) noexcept
{
    const auto fn = Resolvewcsstr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, subStr);
}

/// @brief Exported ntdll routine `wcstok_s` (SDK-verified, ordinal 2527, RVA 0x134210).
/// @param string [in,optional] Source type `wchar_t*`.
/// @param delimiter [out] Source type `wchar_t*`.
/// @param context [out] Source type `wchar_t**`.
/// @return `wchar_t*`.
using TFnwcstok_s = wchar_t*(__cdecl*)(wchar_t* string, wchar_t* delimiter, wchar_t** context);
/// @brief Dynamically resolves `wcstok_s` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcstok_s, NativeError> Resolvewcstok_s() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcstok_s>(s_cache, ModuleNames::NtDll, "wcstok_s");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> Invokewcstok_s(wchar_t* string, wchar_t* delimiter, wchar_t** context) noexcept
{
    const auto fn = Resolvewcstok_s();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, delimiter, context);
}

/// @brief Exported ntdll routine `wcstol` (SDK-verified, ordinal 2528, RVA 0x12E1D0).
/// @param string [in] Source type `const wchar_t*`.
/// @param endPtr [in] Source type `wchar_t**`.
/// @param radix [in] Source type `int`.
/// @return `std::int32_t`.
/// @note Win32 callers: `ntdll!RtlIpv6StringToAddressW`, `setupapi!InstallHinfSectionW`, `wintrust!CryptCATCDFOpen`
using TFnwcstol = std::int32_t(__cdecl*)(const wchar_t* string, wchar_t** endPtr, std::int32_t radix);
/// @brief Dynamically resolves `wcstol` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcstol, NativeError> Resolvewcstol() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcstol>(s_cache, ModuleNames::NtDll, "wcstol");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokewcstol(const wchar_t* string, wchar_t** endPtr, std::int32_t radix) noexcept
{
    const auto fn = Resolvewcstol();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, endPtr, radix);
}

/// @brief Exported ntdll routine `wcstombs` (PDB-IPI-verified, ordinal 2529, RVA 0x12E270).
/// @param string [in,out,optional] Source type `PSTR`.
/// @param string2 [in] Source type `PCWSTR`.
/// @param unsignedlonglong [in] Source type `ULONG64`.
/// @return `std::uint64_t`.
using TFnwcstombs = std::uint64_t(__cdecl*)(char* string, const wchar_t* string2, std::uint64_t unsignedlonglong);
/// @brief Dynamically resolves `wcstombs` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcstombs, NativeError> Resolvewcstombs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcstombs>(s_cache, ModuleNames::NtDll, "wcstombs");
}
[[nodiscard]] inline std::expected<std::uint64_t, NativeError> Invokewcstombs(char* string, const wchar_t* string2, std::uint64_t unsignedlonglong) noexcept
{
    const auto fn = Resolvewcstombs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, string2, unsignedlonglong);
}

/// @brief Exported ntdll routine `wcstoul` (SDK-verified, ordinal 2530, RVA 0x12E230).
/// @param string [in] Source type `const wchar_t*`.
/// @param endPtr [in] Source type `wchar_t**`.
/// @param radix [in] Source type `int`.
/// @return `std::uint32_t`.
/// @note Win32 callers: `setupapi!SetupGetBinaryField`
using TFnwcstoul = std::uint32_t(__cdecl*)(const wchar_t* string, wchar_t** endPtr, std::int32_t radix);
/// @brief Dynamically resolves `wcstoul` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnwcstoul, NativeError> Resolvewcstoul() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnwcstoul>(s_cache, ModuleNames::NtDll, "wcstoul");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> Invokewcstoul(const wchar_t* string, wchar_t** endPtr, std::int32_t radix) noexcept
{
    const auto fn = Resolvewcstoul();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, endPtr, radix);
}

} // namespace CbNt::Native
