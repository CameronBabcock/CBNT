#pragma once

/// @file NtRtlStrings.h
/// @brief ntdll Rtl* string, path, GUID, integer, and network address exports.
/// @note Contains 153 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Exported ntdll routine `RtlAnsiCharToUnicodeChar` (clean-room binary inference, ordinal 761, RVA 0xCF2F0).
/// @param objectName [in] Source type `PSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetTempFileNameW`, `ntdll!toupper`
using TFnRtlAnsiCharToUnicodeChar = NtStatus(CBNT_NTAPI*)(char* objectName);
/// @brief Dynamically resolves `RtlAnsiCharToUnicodeChar` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAnsiCharToUnicodeChar, NativeError> ResolveRtlAnsiCharToUnicodeChar() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAnsiCharToUnicodeChar>(s_cache, ModuleNames::NtDll, "RtlAnsiCharToUnicodeChar");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAnsiCharToUnicodeChar(char* objectName) noexcept
{
    const auto fn = ResolveRtlAnsiCharToUnicodeChar();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectName);
}

/// @brief Exported ntdll routine `RtlAnsiStringToUnicodeSize` (clean-room binary inference, ordinal 762, RVA 0xD5B80).
/// @param ansiString [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlAnsiStringToUnicodeSize = NtStatus(CBNT_NTAPI*)(ULongPtr ansiString);
/// @brief Dynamically resolves `RtlAnsiStringToUnicodeSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAnsiStringToUnicodeSize, NativeError> ResolveRtlAnsiStringToUnicodeSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAnsiStringToUnicodeSize>(s_cache, ModuleNames::NtDll, "RtlAnsiStringToUnicodeSize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAnsiStringToUnicodeSize(ULongPtr ansiString) noexcept
{
    const auto fn = ResolveRtlAnsiStringToUnicodeSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiString);
}

/// @brief Exported ntdll routine `RtlAnsiStringToUnicodeString` (SDK-verified, ordinal 763, RVA 0x2C740).
/// @param destinationString [in] Source type `PUNICODE_STRING`.
/// @param sourceString [in] Source type `PCANSI_STRING`.
/// @param allocateDestinationString [in] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Win32 callers: `advapi32!AbortSystemShutdownA`, `advapi32!AccessCheckAndAuditAlarmA`, `advapi32!AccessCheckByTypeAndAuditAlarmA`, `advapi32!AccessCheckByTypeResultListAndAuditAlarmA`, `advapi32!AccessCheckByTypeResultListAndAuditAlarmByHandleA`, `advapi32!AuditQueryGlobalSaclA`
using TFnRtlAnsiStringToUnicodeString = NtStatus(CBNT_NTAPI*)(
    UnicodeString* destinationString,
    const AnsiString* sourceString,
    NtBoolean allocateDestinationString);
/// @brief Dynamically resolves `RtlAnsiStringToUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAnsiStringToUnicodeString, NativeError> ResolveRtlAnsiStringToUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAnsiStringToUnicodeString>(s_cache, ModuleNames::NtDll, "RtlAnsiStringToUnicodeString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAnsiStringToUnicodeString(
    UnicodeString* destinationString,
    const AnsiString* sourceString,
    NtBoolean allocateDestinationString) noexcept
{
    const auto fn = ResolveRtlAnsiStringToUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destinationString, sourceString, allocateDestinationString);
}

/// @brief Exported ntdll routine `RtlAppendAsciizToString` (clean-room binary inference, ordinal 764, RVA 0x141C90).
/// @param objectPointer [in] Source type `PVOID`.
/// @param string [in,optional] Source type `PCSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlAppendAsciizToString = NtStatus(CBNT_NTAPI*)(void* objectPointer, const char* string);
/// @brief Dynamically resolves `RtlAppendAsciizToString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAppendAsciizToString, NativeError> ResolveRtlAppendAsciizToString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAppendAsciizToString>(s_cache, ModuleNames::NtDll, "RtlAppendAsciizToString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAppendAsciizToString(void* objectPointer, const char* string) noexcept
{
    const auto fn = ResolveRtlAppendAsciizToString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, string);
}

/// @brief Exported ntdll routine `RtlAppendPathElement` (clean-room binary inference, ordinal 765, RVA 0x1650).
/// @param flags [in] Source type `ULONG`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlAppendPathElement = NtStatus(CBNT_NTAPI*)(std::uint32_t flags, void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlAppendPathElement` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAppendPathElement, NativeError> ResolveRtlAppendPathElement() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAppendPathElement>(s_cache, ModuleNames::NtDll, "RtlAppendPathElement");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAppendPathElement(std::uint32_t flags, void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlAppendPathElement();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `RtlAppendStringToString` (clean-room binary inference, ordinal 766, RVA 0x141D10).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlAppendStringToString = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlAppendStringToString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAppendStringToString, NativeError> ResolveRtlAppendStringToString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAppendStringToString>(s_cache, ModuleNames::NtDll, "RtlAppendStringToString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAppendStringToString(void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlAppendStringToString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `RtlAppendUnicodeStringToString` (clean-room binary inference, ordinal 767, RVA 0x13410).
/// @param destination [in,out] Source type `PUNICODE_STRING`.
/// @param source [in] Source type `PCUNICODE_STRING`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!FindFirstVolumeMountPointW`, `kernelbase!GetSystemWow64Directory2W`, `kernelbase!RegOpenUserClassesRoot`, `kernelbase!WaitNamedPipeW`
using TFnRtlAppendUnicodeStringToString = NtStatus(CBNT_NTAPI*)(UnicodeString* destination, const UnicodeString* source);
/// @brief Dynamically resolves `RtlAppendUnicodeStringToString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAppendUnicodeStringToString, NativeError> ResolveRtlAppendUnicodeStringToString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAppendUnicodeStringToString>(s_cache, ModuleNames::NtDll, "RtlAppendUnicodeStringToString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAppendUnicodeStringToString(UnicodeString* destination, const UnicodeString* source) noexcept
{
    const auto fn = ResolveRtlAppendUnicodeStringToString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, source);
}

/// @brief Exported ntdll routine `RtlAppendUnicodeToString` (clean-room binary inference, ordinal 768, RVA 0xA7640).
/// @param destination [in,out] Source type `PUNICODE_STRING`.
/// @param source [in,optional] Source type `PCWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!LoadStringByReference`, `kernelbase!RegOpenUserClassesRoot`
using TFnRtlAppendUnicodeToString = NtStatus(CBNT_NTAPI*)(UnicodeString* destination, const wchar_t* source);
/// @brief Dynamically resolves `RtlAppendUnicodeToString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAppendUnicodeToString, NativeError> ResolveRtlAppendUnicodeToString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAppendUnicodeToString>(s_cache, ModuleNames::NtDll, "RtlAppendUnicodeToString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAppendUnicodeToString(UnicodeString* destination, const wchar_t* source) noexcept
{
    const auto fn = ResolveRtlAppendUnicodeToString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, source);
}

/// @brief Exported ntdll routine `RtlAreLongPathsEnabled` (SDK-verified, ordinal 778, RVA 0xE7770).
/// @return `NtBoolean`.
using TFnRtlAreLongPathsEnabled = NtBoolean(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlAreLongPathsEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAreLongPathsEnabled, NativeError> ResolveRtlAreLongPathsEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAreLongPathsEnabled>(s_cache, ModuleNames::NtDll, "RtlAreLongPathsEnabled");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlAreLongPathsEnabled() noexcept
{
    const auto fn = ResolveRtlAreLongPathsEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlCharToInteger` (SDK-verified, ordinal 793, RVA 0x67320).
/// @param string [out] Source type `PCSZ`.
/// @param base [in] Source type `ULONG`.
/// @param value [out] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Win32 callers: `kernel32!GetPrivateProfileIntA`, `kernel32!GetPrivateProfileIntW`
using TFnRtlCharToInteger = NtStatus(CBNT_NTAPI*)(const char* string, std::uint32_t base, std::uint32_t* value);
/// @brief Dynamically resolves `RtlCharToInteger` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCharToInteger, NativeError> ResolveRtlCharToInteger() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCharToInteger>(s_cache, ModuleNames::NtDll, "RtlCharToInteger");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCharToInteger(const char* string, std::uint32_t base, std::uint32_t* value) noexcept
{
    const auto fn = ResolveRtlCharToInteger();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, base, value);
}

/// @brief Exported ntdll routine `RtlCompareString` (clean-room binary inference, ordinal 823, RVA 0x16610).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlCompareString = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2, ULongPtr enabled);
/// @brief Dynamically resolves `RtlCompareString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCompareString, NativeError> ResolveRtlCompareString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCompareString>(s_cache, ModuleNames::NtDll, "RtlCompareString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCompareString(void* objectPointer, void* objectPointer2, ULongPtr enabled) noexcept
{
    const auto fn = ResolveRtlCompareString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2, enabled);
}

/// @brief Exported ntdll routine `RtlCompareUnicodeString` (clean-room binary inference, ordinal 824, RVA 0xD2390).
/// @param string1 [in] Source type `PCUNICODE_STRING`.
/// @param string2 [in] Source type `PCUNICODE_STRING`.
/// @param caseInSensitive [in] Source type `BOOLEAN`.
/// @return `std::int32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetPackageFamilyNameFromToken`
using TFnRtlCompareUnicodeString = std::int32_t(CBNT_NTAPI*)(
    const UnicodeString* string1,
    const UnicodeString* string2,
    NtBoolean caseInSensitive);
/// @brief Dynamically resolves `RtlCompareUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCompareUnicodeString, NativeError> ResolveRtlCompareUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCompareUnicodeString>(s_cache, ModuleNames::NtDll, "RtlCompareUnicodeString");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeRtlCompareUnicodeString(
    const UnicodeString* string1,
    const UnicodeString* string2,
    NtBoolean caseInSensitive) noexcept
{
    const auto fn = ResolveRtlCompareUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2, caseInSensitive);
}

/// @brief Exported ntdll routine `RtlCompareUnicodeStrings` (clean-room binary inference, ordinal 825, RVA 0x187C0).
/// @param unicodeString [in,out] Source type `PUNICODE_STRING`.
/// @param unicodeStringLength [in] Source type `ULONG_PTR`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param keySrc [in] Source type `HANDLE`.
/// @param allocate [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
using TFnRtlCompareUnicodeStrings = NtStatus(CBNT_NTAPI*)(
    UnicodeString* unicodeString,
    ULongPtr unicodeStringLength,
    const void* inputBuffer,
    NtHandle keySrc,
    ULongPtr allocate);
/// @brief Dynamically resolves `RtlCompareUnicodeStrings` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCompareUnicodeStrings, NativeError> ResolveRtlCompareUnicodeStrings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCompareUnicodeStrings>(s_cache, ModuleNames::NtDll, "RtlCompareUnicodeStrings");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCompareUnicodeStrings(
    UnicodeString* unicodeString,
    ULongPtr unicodeStringLength,
    const void* inputBuffer,
    NtHandle keySrc,
    ULongPtr allocate) noexcept
{
    const auto fn = ResolveRtlCompareUnicodeStrings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString, unicodeStringLength, inputBuffer, keySrc, allocate);
}

/// @brief Exported ntdll routine `RtlConsoleMultiByteToUnicodeN` (clean-room binary inference, ordinal 832, RVA 0x13D9C0).
/// @param unusedArg1 [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @param unusedArg4 [in] Source type `ULONG_PTR`.
/// @param count [in,optional] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
using TFnRtlConsoleMultiByteToUnicodeN = NtStatus(CBNT_NTAPI*)(
    ULongPtr unusedArg1,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4,
    ULongPtr count,
    void* outputPointer);
/// @brief Dynamically resolves `RtlConsoleMultiByteToUnicodeN` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlConsoleMultiByteToUnicodeN, NativeError> ResolveRtlConsoleMultiByteToUnicodeN() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlConsoleMultiByteToUnicodeN>(s_cache, ModuleNames::NtDll, "RtlConsoleMultiByteToUnicodeN");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlConsoleMultiByteToUnicodeN(
    ULongPtr unusedArg1,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4,
    ULongPtr count,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlConsoleMultiByteToUnicodeN();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedArg1, unusedArg2, unusedArg3, unusedArg4, count, outputPointer);
}

/// @brief Exported ntdll routine `RtlConstructCrossVmEventPath` (clean-room binary inference, ordinal 833, RVA 0x149060).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param guid [in] Source type `const GUID*`.
/// @param guid2 [in] Source type `const GUID*`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnRtlConstructCrossVmEventPath = void(CBNT_NTAPI*)(ULongPtr parameter, const GUID* guid, const GUID* guid2);
/// @brief Dynamically resolves `RtlConstructCrossVmEventPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlConstructCrossVmEventPath, NativeError> ResolveRtlConstructCrossVmEventPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlConstructCrossVmEventPath>(s_cache, ModuleNames::NtDll, "RtlConstructCrossVmEventPath");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlConstructCrossVmEventPath(ULongPtr parameter, const GUID* guid, const GUID* guid2) noexcept
{
    const auto fn = ResolveRtlConstructCrossVmEventPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(parameter, guid, guid2);
    return {};
}

/// @brief Exported ntdll routine `RtlConstructCrossVmMutexPath` (clean-room binary inference, ordinal 834, RVA 0x149060).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param guid [in] Source type `const GUID*`.
/// @param guid2 [in] Source type `const GUID*`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnRtlConstructCrossVmMutexPath = void(CBNT_NTAPI*)(ULongPtr parameter, const GUID* guid, const GUID* guid2);
/// @brief Dynamically resolves `RtlConstructCrossVmMutexPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlConstructCrossVmMutexPath, NativeError> ResolveRtlConstructCrossVmMutexPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlConstructCrossVmMutexPath>(s_cache, ModuleNames::NtDll, "RtlConstructCrossVmMutexPath");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlConstructCrossVmMutexPath(ULongPtr parameter, const GUID* guid, const GUID* guid2) noexcept
{
    const auto fn = ResolveRtlConstructCrossVmMutexPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(parameter, guid, guid2);
    return {};
}

/// @brief Exported ntdll routine `RtlConvertDeviceFamilyInfoToString` (SDK-verified, ordinal 836, RVA 0x4D40).
/// @param deviceFamilyBufferSize [in,out] Source type `PDWORD`.
/// @param deviceFormBufferSize [in,out] Source type `PDWORD`.
/// @param deviceFamily [in] Source type `PWSTR`.
/// @param deviceForm [in] Source type `PWSTR`.
/// @return `std::uint32_t`.
using TFnRtlConvertDeviceFamilyInfoToString = std::uint32_t(CBNT_NTAPI*)(
    std::uint32_t* deviceFamilyBufferSize,
    std::uint32_t* deviceFormBufferSize,
    wchar_t* deviceFamily,
    wchar_t* deviceForm);
/// @brief Dynamically resolves `RtlConvertDeviceFamilyInfoToString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlConvertDeviceFamilyInfoToString, NativeError> ResolveRtlConvertDeviceFamilyInfoToString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlConvertDeviceFamilyInfoToString>(s_cache, ModuleNames::NtDll, "RtlConvertDeviceFamilyInfoToString");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlConvertDeviceFamilyInfoToString(
    std::uint32_t* deviceFamilyBufferSize,
    std::uint32_t* deviceFormBufferSize,
    wchar_t* deviceFamily,
    wchar_t* deviceForm) noexcept
{
    const auto fn = ResolveRtlConvertDeviceFamilyInfoToString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(deviceFamilyBufferSize, deviceFormBufferSize, deviceFamily, deviceForm);
}

/// @brief Exported ntdll routine `RtlConvertLCIDToString` (clean-room binary inference, ordinal 839, RVA 0x144620).
/// @param lcidToStringContext [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param string [in,out] Source type `PWSTR`.
/// @param string2 [in,out] Source type `PWSTR`.
/// @param string3 [in,out,optional] Source type `PWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
using TFnRtlConvertLCIDToString = NtStatus(CBNT_NTAPI*)(
    ULongPtr lcidToStringContext,
    ULongPtr length,
    wchar_t* string,
    wchar_t* string2,
    wchar_t* string3);
/// @brief Dynamically resolves `RtlConvertLCIDToString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlConvertLCIDToString, NativeError> ResolveRtlConvertLCIDToString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlConvertLCIDToString>(s_cache, ModuleNames::NtDll, "RtlConvertLCIDToString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlConvertLCIDToString(
    ULongPtr lcidToStringContext,
    ULongPtr length,
    wchar_t* string,
    wchar_t* string2,
    wchar_t* string3) noexcept
{
    const auto fn = ResolveRtlConvertLCIDToString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lcidToStringContext, length, string, string2, string3);
}

/// @brief Exported ntdll routine `RtlConvertSidToUnicodeString` (SDK-verified, ordinal 842, RVA 0x2B6F0).
/// @param unicodeString [in] Source type `PUNICODE_STRING`.
/// @param sid [in] Source type `PSID`.
/// @param allocateDestinationString [in] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Win32 callers: `advapi32!ConvertSidToStringSidA`, `advapi32!ConvertSidToStringSidW`, `kernelbase!RegOpenUserClassesRoot`, `sechost!ConvertSidToStringSidW`
using TFnRtlConvertSidToUnicodeString = NtStatus(CBNT_NTAPI*)(
    UnicodeString* unicodeString,
    void* sid,
    NtBoolean allocateDestinationString);
/// @brief Dynamically resolves `RtlConvertSidToUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlConvertSidToUnicodeString, NativeError> ResolveRtlConvertSidToUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlConvertSidToUnicodeString>(s_cache, ModuleNames::NtDll, "RtlConvertSidToUnicodeString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlConvertSidToUnicodeString(
    UnicodeString* unicodeString,
    void* sid,
    NtBoolean allocateDestinationString) noexcept
{
    const auto fn = ResolveRtlConvertSidToUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString, sid, allocateDestinationString);
}

/// @brief Exported ntdll routine `RtlCopyString` (clean-room binary inference, ordinal 857, RVA 0x104000).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlCopyString = void(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlCopyString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopyString, NativeError> ResolveRtlCopyString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopyString>(s_cache, ModuleNames::NtDll, "RtlCopyString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCopyString(void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlCopyString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer, objectPointer2);
    return {};
}

/// @brief Exported ntdll routine `RtlCopyUnicodeString` (clean-room binary inference, ordinal 858, RVA 0xD9350).
/// @param destinationString [in,out] Source type `PUNICODE_STRING`.
/// @param sourceString [in,optional] Source type `PCUNICODE_STRING`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `authz!AuthzInitializeContextFromToken`, `kernel32!FindFirstVolumeMountPointW`, `kernelbase!GetApiSetModuleBaseName`, `kernelbase!LoadStringByReference`, `kernelbase!RegOpenUserClassesRoot`
using TFnRtlCopyUnicodeString = void(CBNT_NTAPI*)(UnicodeString* destinationString, const UnicodeString* sourceString);
/// @brief Dynamically resolves `RtlCopyUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCopyUnicodeString, NativeError> ResolveRtlCopyUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCopyUnicodeString>(s_cache, ModuleNames::NtDll, "RtlCopyUnicodeString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCopyUnicodeString(UnicodeString* destinationString, const UnicodeString* sourceString) noexcept
{
    const auto fn = ResolveRtlCopyUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(destinationString, sourceString);
    return {};
}

/// @brief Exported ntdll routine `RtlCreateUnicodeString` (clean-room binary inference, ordinal 888, RVA 0x28880).
/// @param destinationString [out] Source type `PUNICODE_STRING`.
/// @param sourceString [in] Source type `PCWSTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!RegDeleteTreeW`, `kernelbase!WaitNamedPipeW`, `ntdll!RtlConvertSidToUnicodeString`
using TFnRtlCreateUnicodeString = NtBoolean(CBNT_NTAPI*)(UnicodeString* destinationString, const wchar_t* sourceString);
/// @brief Dynamically resolves `RtlCreateUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateUnicodeString, NativeError> ResolveRtlCreateUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateUnicodeString>(s_cache, ModuleNames::NtDll, "RtlCreateUnicodeString");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlCreateUnicodeString(UnicodeString* destinationString, const wchar_t* sourceString) noexcept
{
    const auto fn = ResolveRtlCreateUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destinationString, sourceString);
}

/// @brief Exported ntdll routine `RtlCreateUnicodeStringFromAsciiz` (clean-room binary inference, ordinal 889, RVA 0xE5D70).
/// @param unicodeString [in,out] Source type `PUNICODE_STRING`.
/// @param subKey [in,optional] Source type `PCSTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `advapi32!RegCopyTreeA`, `advapi32!RegDeleteKeyA`, `advapi32!RegReplaceKeyA`, `crypt32!CryptUnregisterOIDFunction`, `kernelbase!RegCreateKeyExInternalA`, `kernelbase!RegDeleteKeyExInternalA`
using TFnRtlCreateUnicodeStringFromAsciiz = NtBoolean(CBNT_NTAPI*)(UnicodeString* unicodeString, const char* subKey);
/// @brief Dynamically resolves `RtlCreateUnicodeStringFromAsciiz` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateUnicodeStringFromAsciiz, NativeError> ResolveRtlCreateUnicodeStringFromAsciiz() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateUnicodeStringFromAsciiz>(s_cache, ModuleNames::NtDll, "RtlCreateUnicodeStringFromAsciiz");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlCreateUnicodeStringFromAsciiz(UnicodeString* unicodeString, const char* subKey) noexcept
{
    const auto fn = ResolveRtlCreateUnicodeStringFromAsciiz();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString, subKey);
}

/// @brief Exported ntdll routine `RtlCustomCPToUnicodeN` (clean-room binary inference, ordinal 898, RVA 0x2CC70).
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @param inputBuffer [in] Source type `const ULONG*`.
/// @param optionValue [in,optional] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
using TFnRtlCustomCPToUnicodeN = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    void* outputPointer,
    ULongPtr parameter,
    void* outputPointer2,
    const std::uint32_t* inputBuffer,
    std::uint32_t optionValue);
/// @brief Dynamically resolves `RtlCustomCPToUnicodeN` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCustomCPToUnicodeN, NativeError> ResolveRtlCustomCPToUnicodeN() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCustomCPToUnicodeN>(s_cache, ModuleNames::NtDll, "RtlCustomCPToUnicodeN");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCustomCPToUnicodeN(
    void* objectPointer,
    void* outputPointer,
    ULongPtr parameter,
    void* outputPointer2,
    const std::uint32_t* inputBuffer,
    std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveRtlCustomCPToUnicodeN();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, outputPointer, parameter, outputPointer2, inputBuffer, optionValue);
}

/// @brief Exported ntdll routine `RtlDetermineDosPathNameType_U` (clean-room binary inference, ordinal 948, RVA 0xB6C30).
/// @param libFileName [out] Source type `PWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!LoadModule`, `kernelbase!CreateProcessInternalW`, `kernelbase!CreateSymbolicLinkW`, `kernelbase!LoadPackagedLibrary`, `kernelbase!MoveFileWithProgressTransactedW`, `kernelbase!WaitNamedPipeW`
using TFnRtlDetermineDosPathNameType_U = NtStatus(CBNT_NTAPI*)(wchar_t* libFileName);
/// @brief Dynamically resolves `RtlDetermineDosPathNameType_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDetermineDosPathNameType_U, NativeError> ResolveRtlDetermineDosPathNameType_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDetermineDosPathNameType_U>(s_cache, ModuleNames::NtDll, "RtlDetermineDosPathNameType_U");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDetermineDosPathNameType_U(wchar_t* libFileName) noexcept
{
    const auto fn = ResolveRtlDetermineDosPathNameType_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(libFileName);
}

/// @brief Exported ntdll routine `RtlDosLongPathNameToNtPathName_U_WithStatus` (clean-room binary inference, ordinal 956, RVA 0xD9100).
/// @param string [in] Source type `PCWSTR`.
/// @param destination [out] Source type `PVOID`.
/// @param destination2 [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnRtlDosLongPathNameToNtPathName_U_WithStatus = void(CBNT_NTAPI*)(
    const wchar_t* string,
    void* destination,
    void* destination2,
    ULongPtr parameter);
/// @brief Dynamically resolves `RtlDosLongPathNameToNtPathName_U_WithStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDosLongPathNameToNtPathName_U_WithStatus, NativeError> ResolveRtlDosLongPathNameToNtPathName_U_WithStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDosLongPathNameToNtPathName_U_WithStatus>(s_cache, ModuleNames::NtDll, "RtlDosLongPathNameToNtPathName_U_WithStatus");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDosLongPathNameToNtPathName_U_WithStatus(
    const wchar_t* string,
    void* destination,
    void* destination2,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlDosLongPathNameToNtPathName_U_WithStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(string, destination, destination2, parameter);
    return {};
}

/// @brief Exported ntdll routine `RtlDosLongPathNameToRelativeNtPathName_U_WithStatus` (clean-room binary inference, ordinal 957, RVA 0x1638E0).
/// @param string [in] Source type `PCWSTR`.
/// @param destination [out] Source type `PVOID`.
/// @param destination2 [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtTraceEvent`
using TFnRtlDosLongPathNameToRelativeNtPathName_U_WithStatus = void(CBNT_NTAPI*)(
    const wchar_t* string,
    void* destination,
    void* destination2,
    ULongPtr parameter);
/// @brief Dynamically resolves `RtlDosLongPathNameToRelativeNtPathName_U_WithStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDosLongPathNameToRelativeNtPathName_U_WithStatus, NativeError> ResolveRtlDosLongPathNameToRelativeNtPathName_U_WithStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDosLongPathNameToRelativeNtPathName_U_WithStatus>(s_cache, ModuleNames::NtDll, "RtlDosLongPathNameToRelativeNtPathName_U_WithStatus");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDosLongPathNameToRelativeNtPathName_U_WithStatus(
    const wchar_t* string,
    void* destination,
    void* destination2,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlDosLongPathNameToRelativeNtPathName_U_WithStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(string, destination, destination2, parameter);
    return {};
}

/// @brief Exported ntdll routine `RtlDosPathNameToNtPathName_U` (clean-room binary inference, ordinal 958, RVA 0xE4BB0).
/// @param rootPathName [in,optional] Source type `PCWSTR`.
/// @param targetPath [in] Source type `PUNICODE_STRING`.
/// @param destination [out] Source type `PVOID`.
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtTraceEvent`
/// @note Win32 callers: `advapi32!BackupEventLogW`, `advapi32!ClearEventLogW`, `advapi32!OpenBackupEventLogW`, `gdi32full!GdiAddFontResourceW`, `kernel32!CreateMailslotW`, `kernel32!SetVolumeLabelW`
using TFnRtlDosPathNameToNtPathName_U = NtBoolean(CBNT_NTAPI*)(
    const wchar_t* rootPathName,
    UnicodeString* targetPath,
    void* destination,
    void* objectPointer);
/// @brief Dynamically resolves `RtlDosPathNameToNtPathName_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDosPathNameToNtPathName_U, NativeError> ResolveRtlDosPathNameToNtPathName_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDosPathNameToNtPathName_U>(s_cache, ModuleNames::NtDll, "RtlDosPathNameToNtPathName_U");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlDosPathNameToNtPathName_U(
    const wchar_t* rootPathName,
    UnicodeString* targetPath,
    void* destination,
    void* objectPointer) noexcept
{
    const auto fn = ResolveRtlDosPathNameToNtPathName_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rootPathName, targetPath, destination, objectPointer);
}

/// @brief Exported ntdll routine `RtlDosPathNameToNtPathName_U_WithStatus` (clean-room binary inference, ordinal 959, RVA 0xDA710).
/// @param dosFileName [in,optional] Source type `PCWSTR`.
/// @param ntFileName [out] Source type `PUNICODE_STRING`.
/// @param filePart [out,optional] Source type `PVOID`.
/// @param reserved [in] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!BasepCopyFileExW`, `kernelbase!GetFileAttributesW`, `kernelbase!GetFileInformationByName`, `ktmw32!CreateTransactionManager`, `ktmw32!OpenTransactionManager`, `ktmw32!RenameTransactionManager`
using TFnRtlDosPathNameToNtPathName_U_WithStatus = NtBoolean(CBNT_NTAPI*)(
    const wchar_t* dosFileName,
    UnicodeString* ntFileName,
    void* filePart,
    void* reserved);
/// @brief Dynamically resolves `RtlDosPathNameToNtPathName_U_WithStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDosPathNameToNtPathName_U_WithStatus, NativeError> ResolveRtlDosPathNameToNtPathName_U_WithStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDosPathNameToNtPathName_U_WithStatus>(s_cache, ModuleNames::NtDll, "RtlDosPathNameToNtPathName_U_WithStatus");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlDosPathNameToNtPathName_U_WithStatus(
    const wchar_t* dosFileName,
    UnicodeString* ntFileName,
    void* filePart,
    void* reserved) noexcept
{
    const auto fn = ResolveRtlDosPathNameToNtPathName_U_WithStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dosFileName, ntFileName, filePart, reserved);
}

/// @brief Exported ntdll routine `RtlDosPathNameToRelativeNtPathName_U` (clean-room binary inference, ordinal 960, RVA 0xE03A0).
/// @param fileName [in,optional] Source type `PCWSTR`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtTraceEvent`
/// @note Win32 callers: `kernel32!GetBinaryTypeW`, `kernelbase!CreateDirectoryExW`, `kernelbase!FindFirstChangeNotificationW`, `kernelbase!GetCompressedFileSizeW`, `kernelbase!GetFileSecurityW`, `kernelbase!RegLoadAppKeyW`
using TFnRtlDosPathNameToRelativeNtPathName_U = NtBoolean(CBNT_NTAPI*)(
    const wchar_t* fileName,
    void* objectPointer,
    void* destination,
    void* objectPointer2);
/// @brief Dynamically resolves `RtlDosPathNameToRelativeNtPathName_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDosPathNameToRelativeNtPathName_U, NativeError> ResolveRtlDosPathNameToRelativeNtPathName_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDosPathNameToRelativeNtPathName_U>(s_cache, ModuleNames::NtDll, "RtlDosPathNameToRelativeNtPathName_U");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlDosPathNameToRelativeNtPathName_U(
    const wchar_t* fileName,
    void* objectPointer,
    void* destination,
    void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlDosPathNameToRelativeNtPathName_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, objectPointer, destination, objectPointer2);
}

/// @brief Exported ntdll routine `RtlDosPathNameToRelativeNtPathName_U_WithStatus` (clean-room binary inference, ordinal 961, RVA 0xD79A0).
/// @param fileName [in,optional] Source type `PCWSTR`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!GetFileAttributesExW`
using TFnRtlDosPathNameToRelativeNtPathName_U_WithStatus = NtBoolean(CBNT_NTAPI*)(
    const wchar_t* fileName,
    void* objectPointer,
    void* destination,
    void* objectPointer2);
/// @brief Dynamically resolves `RtlDosPathNameToRelativeNtPathName_U_WithStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDosPathNameToRelativeNtPathName_U_WithStatus, NativeError> ResolveRtlDosPathNameToRelativeNtPathName_U_WithStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDosPathNameToRelativeNtPathName_U_WithStatus>(s_cache, ModuleNames::NtDll, "RtlDosPathNameToRelativeNtPathName_U_WithStatus");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlDosPathNameToRelativeNtPathName_U_WithStatus(
    const wchar_t* fileName,
    void* objectPointer,
    void* destination,
    void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlDosPathNameToRelativeNtPathName_U_WithStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, objectPointer, destination, objectPointer2);
}

/// @brief Exported ntdll routine `RtlDosSearchPath_U` (clean-room binary inference, ordinal 962, RVA 0xB4FE0).
/// @param sourceString [out,optional] Source type `PWSTR`.
/// @param sourceString2 [out,optional] Source type `PWSTR`.
/// @param sourceString3 [in,optional] Source type `PCWSTR`.
/// @param string [in,out] Source type `PWSTR`.
/// @param destination [out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`
using TFnRtlDosSearchPath_U = NtStatus(CBNT_NTAPI*)(
    wchar_t* sourceString,
    wchar_t* sourceString2,
    const wchar_t* sourceString3,
    wchar_t* string,
    void* destination,
    void* outputPointer);
/// @brief Dynamically resolves `RtlDosSearchPath_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDosSearchPath_U, NativeError> ResolveRtlDosSearchPath_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDosSearchPath_U>(s_cache, ModuleNames::NtDll, "RtlDosSearchPath_U");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDosSearchPath_U(
    wchar_t* sourceString,
    wchar_t* sourceString2,
    const wchar_t* sourceString3,
    wchar_t* string,
    void* destination,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlDosSearchPath_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceString, sourceString2, sourceString3, string, destination, outputPointer);
}

/// @brief Exported ntdll routine `RtlDosSearchPath_Ustr` (clean-room binary inference, ordinal 963, RVA 0x11810).
/// @param objectAttributes [in] Source type `POBJECT_ATTRIBUTES`.
/// @param path [in] Source type `PUNICODE_STRING`.
/// @param fileName [in] Source type `PUNICODE_STRING`.
/// @param extension [in,optional] Source type `PUNICODE_STRING`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @param outputPointer3 [out,optional] Source type `PVOID`.
/// @param outputPointer4 [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=36B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`
/// @note Win32 callers: `kernelbase!SearchPathW`
using TFnRtlDosSearchPath_Ustr = NtStatus(CBNT_NTAPI*)(
    ObjectAttributes* objectAttributes,
    UnicodeString* path,
    UnicodeString* fileName,
    UnicodeString* extension,
    void* objectPointer,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3,
    void* outputPointer4);
/// @brief Dynamically resolves `RtlDosSearchPath_Ustr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDosSearchPath_Ustr, NativeError> ResolveRtlDosSearchPath_Ustr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDosSearchPath_Ustr>(s_cache, ModuleNames::NtDll, "RtlDosSearchPath_Ustr");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDosSearchPath_Ustr(
    ObjectAttributes* objectAttributes,
    UnicodeString* path,
    UnicodeString* fileName,
    UnicodeString* extension,
    void* objectPointer,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3,
    void* outputPointer4) noexcept
{
    const auto fn = ResolveRtlDosSearchPath_Ustr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, path, fileName, extension, objectPointer, outputPointer, outputPointer2, outputPointer3, outputPointer4);
}

/// @brief Exported ntdll routine `RtlDowncaseUnicodeChar` (clean-room binary inference, ordinal 964, RVA 0xF72F0).
/// @param sourceCharacter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlDowncaseUnicodeChar = void(CBNT_NTAPI*)(ULongPtr sourceCharacter);
/// @brief Dynamically resolves `RtlDowncaseUnicodeChar` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDowncaseUnicodeChar, NativeError> ResolveRtlDowncaseUnicodeChar() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDowncaseUnicodeChar>(s_cache, ModuleNames::NtDll, "RtlDowncaseUnicodeChar");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDowncaseUnicodeChar(ULongPtr sourceCharacter) noexcept
{
    const auto fn = ResolveRtlDowncaseUnicodeChar();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(sourceCharacter);
    return {};
}

/// @brief Exported ntdll routine `RtlDowncaseUnicodeString` (clean-room binary inference, ordinal 965, RVA 0xD9820).
/// @param unicodeString [in,out] Source type `PUNICODE_STRING`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param allocateDestinationString [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlDowncaseUnicodeString = NtStatus(CBNT_NTAPI*)(
    UnicodeString* unicodeString,
    void* objectPointer,
    ULongPtr allocateDestinationString);
/// @brief Dynamically resolves `RtlDowncaseUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDowncaseUnicodeString, NativeError> ResolveRtlDowncaseUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDowncaseUnicodeString>(s_cache, ModuleNames::NtDll, "RtlDowncaseUnicodeString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDowncaseUnicodeString(
    UnicodeString* unicodeString,
    void* objectPointer,
    ULongPtr allocateDestinationString) noexcept
{
    const auto fn = ResolveRtlDowncaseUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString, objectPointer, allocateDestinationString);
}

/// @brief Exported ntdll routine `RtlDuplicateUnicodeString` (clean-room binary inference, ordinal 968, RVA 0xE9C70).
/// @param unicodeString [in,out] Source type `PUNICODE_STRING`.
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnRtlDuplicateUnicodeString = NtStatus(CBNT_NTAPI*)(UnicodeString* unicodeString, void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlDuplicateUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDuplicateUnicodeString, NativeError> ResolveRtlDuplicateUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDuplicateUnicodeString>(s_cache, ModuleNames::NtDll, "RtlDuplicateUnicodeString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDuplicateUnicodeString(UnicodeString* unicodeString, void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlDuplicateUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString, objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `RtlEqualPrefixSid` (manual-audited, ordinal 992, RVA 0xB02B0).
/// @param sid1 [in] Source type `PSID`.
/// @param sid2 [in] Source type `PSID`.
/// @return `NtBoolean`.
/// @note Compares SID prefixes, including revision, authority and count. For matching nonzero counts it ignores the final subauthority. Both x86 images have a 8-byte argument area.
/// @note Win32 callers: `kernelbase!EqualPrefixSid`
using TFnRtlEqualPrefixSid = NtBoolean(CBNT_NTAPI*)(PSID sid1, PSID sid2);
/// @brief Dynamically resolves `RtlEqualPrefixSid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEqualPrefixSid, NativeError> ResolveRtlEqualPrefixSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEqualPrefixSid>(s_cache, ModuleNames::NtDll, "RtlEqualPrefixSid");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlEqualPrefixSid(PSID sid1, PSID sid2) noexcept
{
    const auto fn = ResolveRtlEqualPrefixSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid1, sid2);
}

/// @brief Exported ntdll routine `RtlEqualString` (clean-room binary inference, ordinal 994, RVA 0xDFE80).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlEqualString = NtBoolean(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2, ULongPtr enabled);
/// @brief Dynamically resolves `RtlEqualString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEqualString, NativeError> ResolveRtlEqualString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEqualString>(s_cache, ModuleNames::NtDll, "RtlEqualString");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlEqualString(void* objectPointer, void* objectPointer2, ULongPtr enabled) noexcept
{
    const auto fn = ResolveRtlEqualString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2, enabled);
}

/// @brief Exported ntdll routine `RtlEqualUnicodeString` (clean-room binary inference, ordinal 995, RVA 0x4640).
/// @param string1 [in] Source type `PCUNICODE_STRING`.
/// @param string2 [in] Source type `PCUNICODE_STRING`.
/// @param caseInSensitive [in] Source type `BOOLEAN`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `authz!AuthzInitializeContextFromToken`, `kernelbase!BasepCopyFileExW`, `kernelbase!CreateDirectoryExW`, `kernelbase!FindNextVolumeW`, `kernelbase!UnhandledExceptionFilter`
using TFnRtlEqualUnicodeString = NtBoolean(CBNT_NTAPI*)(
    const UnicodeString* string1,
    const UnicodeString* string2,
    NtBoolean caseInSensitive);
/// @brief Dynamically resolves `RtlEqualUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEqualUnicodeString, NativeError> ResolveRtlEqualUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEqualUnicodeString>(s_cache, ModuleNames::NtDll, "RtlEqualUnicodeString");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlEqualUnicodeString(
    const UnicodeString* string1,
    const UnicodeString* string2,
    NtBoolean caseInSensitive) noexcept
{
    const auto fn = ResolveRtlEqualUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2, caseInSensitive);
}

/// @brief Exported ntdll routine `RtlEraseUnicodeString` (clean-room binary inference, ordinal 997, RVA 0x10D6C0).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlEraseUnicodeString = void(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlEraseUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEraseUnicodeString, NativeError> ResolveRtlEraseUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEraseUnicodeString>(s_cache, ModuleNames::NtDll, "RtlEraseUnicodeString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlEraseUnicodeString(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlEraseUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer);
    return {};
}

/// @brief Exported ntdll routine `RtlEthernetAddressToStringA` (SDK-verified, ordinal 998, RVA 0x14A320).
/// @param addr [in] Source type `const DL_EUI48*`.
/// @param s [in] Source type `PSTR`.
/// @return `char*`.
using TFnRtlEthernetAddressToStringA = char*(CBNT_NTAPI*)(const void* addr, char* s);
/// @brief Dynamically resolves `RtlEthernetAddressToStringA` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEthernetAddressToStringA, NativeError> ResolveRtlEthernetAddressToStringA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEthernetAddressToStringA>(s_cache, ModuleNames::NtDll, "RtlEthernetAddressToStringA");
}
[[nodiscard]] inline std::expected<char*, NativeError> InvokeRtlEthernetAddressToStringA(const void* addr, char* s) noexcept
{
    const auto fn = ResolveRtlEthernetAddressToStringA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addr, s);
}

/// @brief Exported ntdll routine `RtlEthernetAddressToStringW` (SDK-verified, ordinal 999, RVA 0x108100).
/// @param addr [in] Source type `const DL_EUI48*`.
/// @param s [out] Source type `PWSTR`.
/// @return `wchar_t*`.
using TFnRtlEthernetAddressToStringW = wchar_t*(CBNT_NTAPI*)(const void* addr, wchar_t* s);
/// @brief Dynamically resolves `RtlEthernetAddressToStringW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEthernetAddressToStringW, NativeError> ResolveRtlEthernetAddressToStringW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEthernetAddressToStringW>(s_cache, ModuleNames::NtDll, "RtlEthernetAddressToStringW");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> InvokeRtlEthernetAddressToStringW(const void* addr, wchar_t* s) noexcept
{
    const auto fn = ResolveRtlEthernetAddressToStringW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addr, s);
}

/// @brief Exported ntdll routine `RtlEthernetStringToAddressA` (SDK-verified, ordinal 1000, RVA 0x14A390).
/// @param s [out] Source type `PSTR`.
/// @param terminator [out] Source type `PCSTR*`.
/// @param addr [out] Source type `DL_EUI48*`.
/// @return `NtStatus`.
using TFnRtlEthernetStringToAddressA = NtStatus(CBNT_NTAPI*)(char* s, const char** terminator, void* addr);
/// @brief Dynamically resolves `RtlEthernetStringToAddressA` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEthernetStringToAddressA, NativeError> ResolveRtlEthernetStringToAddressA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEthernetStringToAddressA>(s_cache, ModuleNames::NtDll, "RtlEthernetStringToAddressA");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlEthernetStringToAddressA(char* s, const char** terminator, void* addr) noexcept
{
    const auto fn = ResolveRtlEthernetStringToAddressA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, terminator, addr);
}

/// @brief Exported ntdll routine `RtlEthernetStringToAddressW` (SDK-verified, ordinal 1001, RVA 0x10CBD0).
/// @param s [out] Source type `PWSTR`.
/// @param terminator [out] Source type `LPCWSTR*`.
/// @param addr [out] Source type `DL_EUI48*`.
/// @return `NtStatus`.
using TFnRtlEthernetStringToAddressW = NtStatus(CBNT_NTAPI*)(wchar_t* s, const wchar_t** terminator, void* addr);
/// @brief Dynamically resolves `RtlEthernetStringToAddressW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEthernetStringToAddressW, NativeError> ResolveRtlEthernetStringToAddressW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEthernetStringToAddressW>(s_cache, ModuleNames::NtDll, "RtlEthernetStringToAddressW");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlEthernetStringToAddressW(wchar_t* s, const wchar_t** terminator, void* addr) noexcept
{
    const auto fn = ResolveRtlEthernetStringToAddressW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, terminator, addr);
}

/// @brief Exported ntdll routine `RtlExpandEnvironmentStrings` (clean-room binary inference, ordinal 1005, RVA 0xB84B0).
/// @param outputPointer [out] Source type `PVOID`.
/// @param src [out] Source type `PWSTR`.
/// @param destination [out,optional] Source type `PVOID`.
/// @param dst [out] Source type `PWSTR`.
/// @param size [in,optional] Source type `ULONG`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
/// @note Win32 callers: `kernelbase!ExpandEnvironmentStringsW`
using TFnRtlExpandEnvironmentStrings = NtStatus(CBNT_NTAPI*)(
    void* outputPointer,
    wchar_t* src,
    void* destination,
    wchar_t* dst,
    std::uint32_t size,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlExpandEnvironmentStrings` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlExpandEnvironmentStrings, NativeError> ResolveRtlExpandEnvironmentStrings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlExpandEnvironmentStrings>(s_cache, ModuleNames::NtDll, "RtlExpandEnvironmentStrings");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlExpandEnvironmentStrings(
    void* outputPointer,
    wchar_t* src,
    void* destination,
    wchar_t* dst,
    std::uint32_t size,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlExpandEnvironmentStrings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, src, destination, dst, size, outputPointer2);
}

/// @brief Exported ntdll routine `RtlExpandEnvironmentStrings_U` (clean-room binary inference, ordinal 1006, RVA 0xB8410).
/// @param outputPointer [out] Source type `PVOID`.
/// @param sourceString [in] Source type `PUNICODE_STRING`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!ExpandEnvironmentStringsA`, `kernelbase!LoadStringByReference`
using TFnRtlExpandEnvironmentStrings_U = NtStatus(CBNT_NTAPI*)(
    void* outputPointer,
    UnicodeString* sourceString,
    void* objectPointer,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlExpandEnvironmentStrings_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlExpandEnvironmentStrings_U, NativeError> ResolveRtlExpandEnvironmentStrings_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlExpandEnvironmentStrings_U>(s_cache, ModuleNames::NtDll, "RtlExpandEnvironmentStrings_U");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlExpandEnvironmentStrings_U(
    void* outputPointer,
    UnicodeString* sourceString,
    void* objectPointer,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlExpandEnvironmentStrings_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, sourceString, objectPointer, outputPointer2);
}

/// @brief Exported ntdll routine `RtlFindActivationContextSectionGuid` (clean-room binary inference, ordinal 1017, RVA 0x43D90).
/// @param flags [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param guid [in] Source type `const GUID*`.
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtQueryDebugFilterState`, `NtRaiseException`
using TFnRtlFindActivationContextSectionGuid = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    ULongPtr parameter,
    ULongPtr parameter2,
    const GUID* guid,
    void* objectPointer);
/// @brief Dynamically resolves `RtlFindActivationContextSectionGuid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindActivationContextSectionGuid, NativeError> ResolveRtlFindActivationContextSectionGuid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindActivationContextSectionGuid>(s_cache, ModuleNames::NtDll, "RtlFindActivationContextSectionGuid");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFindActivationContextSectionGuid(
    std::uint32_t flags,
    ULongPtr parameter,
    ULongPtr parameter2,
    const GUID* guid,
    void* objectPointer) noexcept
{
    const auto fn = ResolveRtlFindActivationContextSectionGuid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, parameter, parameter2, guid, objectPointer);
}

/// @brief Exported ntdll routine `RtlFindActivationContextSectionString` (clean-room binary inference, ordinal 1018, RVA 0x42F70).
/// @param flags [in] Source type `ULONG`.
/// @param extensionGuid [in] Source type `const GUID*`.
/// @param sectionId [in] Source type `ULONG`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtQueryDebugFilterState`, `NtRaiseException`
using TFnRtlFindActivationContextSectionString = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    const GUID* extensionGuid,
    std::uint32_t sectionId,
    void* objectPointer,
    void* objectPointer2);
/// @brief Dynamically resolves `RtlFindActivationContextSectionString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindActivationContextSectionString, NativeError> ResolveRtlFindActivationContextSectionString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindActivationContextSectionString>(s_cache, ModuleNames::NtDll, "RtlFindActivationContextSectionString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFindActivationContextSectionString(
    std::uint32_t flags,
    const GUID* extensionGuid,
    std::uint32_t sectionId,
    void* objectPointer,
    void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlFindActivationContextSectionString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, extensionGuid, sectionId, objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `RtlFindCharInUnicodeString` (clean-room binary inference, ordinal 1019, RVA 0x3800).
/// @param flags [in] Source type `ULONG`.
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @param objectPointer2 [in,optional] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlFindCharInUnicodeString = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    void* objectPointer,
    void* objectPointer2,
    void* outputPointer);
/// @brief Dynamically resolves `RtlFindCharInUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindCharInUnicodeString, NativeError> ResolveRtlFindCharInUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindCharInUnicodeString>(s_cache, ModuleNames::NtDll, "RtlFindCharInUnicodeString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFindCharInUnicodeString(
    std::uint32_t flags,
    void* objectPointer,
    void* objectPointer2,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlFindCharInUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, objectPointer, objectPointer2, outputPointer);
}

/// @brief Exported ntdll routine `RtlFindUnicodeSubstring` (clean-room binary inference, ordinal 1037, RVA 0xA40C0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param allocate [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlFindUnicodeSubstring = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2, ULongPtr allocate);
/// @brief Dynamically resolves `RtlFindUnicodeSubstring` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindUnicodeSubstring, NativeError> ResolveRtlFindUnicodeSubstring() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindUnicodeSubstring>(s_cache, ModuleNames::NtDll, "RtlFindUnicodeSubstring");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFindUnicodeSubstring(void* objectPointer, void* objectPointer2, ULongPtr allocate) noexcept
{
    const auto fn = ResolveRtlFindUnicodeSubstring();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2, allocate);
}

/// @brief Exported ntdll routine `RtlFormatCurrentUserKeyPath` (clean-room binary inference, ordinal 1050, RVA 0x2B270).
/// @param ansiString [in,out] Source type `PANSI_STRING`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationToken`
using TFnRtlFormatCurrentUserKeyPath = NtStatus(CBNT_NTAPI*)(AnsiString* ansiString);
/// @brief Dynamically resolves `RtlFormatCurrentUserKeyPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFormatCurrentUserKeyPath, NativeError> ResolveRtlFormatCurrentUserKeyPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFormatCurrentUserKeyPath>(s_cache, ModuleNames::NtDll, "RtlFormatCurrentUserKeyPath");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFormatCurrentUserKeyPath(AnsiString* ansiString) noexcept
{
    const auto fn = ResolveRtlFormatCurrentUserKeyPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiString);
}

/// @brief Exported ntdll routine `RtlFormatMessage` (clean-room binary inference, ordinal 1051, RVA 0x14A770).
/// @param outputPointer [out] Source type `PVOID`.
/// @param format [in,optional] Source type `PCWSTR`.
/// @param format2 [in,optional] Source type `PCWSTR`.
/// @param format2Length [in] Source type `ULONG_PTR`.
/// @param format3 [in,optional] Source type `PCWSTR`.
/// @param arguments [out] Source type `PVOID`.
/// @param source [in] Source type `const void*`.
/// @param string [in,out] Source type `PWSTR`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=36B, callconv=NTAPI).
using TFnRtlFormatMessage = void(CBNT_NTAPI*)(
    void* outputPointer,
    const wchar_t* format,
    const wchar_t* format2,
    ULongPtr format2Length,
    const wchar_t* format3,
    void* arguments,
    const void* source,
    wchar_t* string,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlFormatMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFormatMessage, NativeError> ResolveRtlFormatMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFormatMessage>(s_cache, ModuleNames::NtDll, "RtlFormatMessage");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlFormatMessage(
    void* outputPointer,
    const wchar_t* format,
    const wchar_t* format2,
    ULongPtr format2Length,
    const wchar_t* format3,
    void* arguments,
    const void* source,
    wchar_t* string,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlFormatMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outputPointer, format, format2, format2Length, format3, arguments, source, string, outputPointer2);
    return {};
}

/// @brief Exported ntdll routine `RtlFormatMessageEx` (clean-room binary inference, ordinal 1052, RVA 0xD1990).
/// @param outputPointer [out] Source type `PVOID`.
/// @param format [in,optional] Source type `PCWSTR`.
/// @param format2 [in,optional] Source type `PCWSTR`.
/// @param format2Length [in,optional] Source type `ULONG_PTR`.
/// @param format3 [in,optional] Source type `PCWSTR`.
/// @param arguments [out] Source type `PVOID`.
/// @param string [in,out] Source type `PWSTR`.
/// @param size [in] Source type `ULONG`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @param outputStruct [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=40B, callconv=NTAPI).
using TFnRtlFormatMessageEx = NtStatus(CBNT_NTAPI*)(
    void* outputPointer,
    const wchar_t* format,
    const wchar_t* format2,
    ULongPtr format2Length,
    const wchar_t* format3,
    void* arguments,
    wchar_t* string,
    std::uint32_t size,
    void* outputPointer2,
    void* outputStruct);
/// @brief Dynamically resolves `RtlFormatMessageEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFormatMessageEx, NativeError> ResolveRtlFormatMessageEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFormatMessageEx>(s_cache, ModuleNames::NtDll, "RtlFormatMessageEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFormatMessageEx(
    void* outputPointer,
    const wchar_t* format,
    const wchar_t* format2,
    ULongPtr format2Length,
    const wchar_t* format3,
    void* arguments,
    wchar_t* string,
    std::uint32_t size,
    void* outputPointer2,
    void* outputStruct) noexcept
{
    const auto fn = ResolveRtlFormatMessageEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, format, format2, format2Length, format3, arguments, string, size, outputPointer2, outputStruct);
}

/// @brief Exported ntdll routine `RtlFreeAnsiString` (SDK-verified, ordinal 1054, RVA 0xA89E0).
/// @param ansiString [out] Source type `PANSI_STRING`.
/// @return `void`.
/// @note Win32 callers: `cryptsp!CryptAcquireContextW`, `cryptsp!CryptSetProviderExW`, `cryptsp!CryptSetProviderW`, `kernel32!BuildCommDCBAndTimeoutsW`, `kernel32!BuildCommDCBW`, `kernel32!GetLongPathNameA`
using TFnRtlFreeAnsiString = void(CBNT_NTAPI*)(AnsiString* ansiString);
/// @brief Dynamically resolves `RtlFreeAnsiString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFreeAnsiString, NativeError> ResolveRtlFreeAnsiString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFreeAnsiString>(s_cache, ModuleNames::NtDll, "RtlFreeAnsiString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlFreeAnsiString(AnsiString* ansiString) noexcept
{
    const auto fn = ResolveRtlFreeAnsiString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(ansiString);
    return {};
}

/// @brief Exported ntdll routine `RtlFreeOemString` (SDK-verified, ordinal 1059, RVA 0x141960).
/// @param oemString [in] Source type `PVOID`.
/// @return `void`.
using TFnRtlFreeOemString = void(CBNT_NTAPI*)(void* oemString);
/// @brief Dynamically resolves `RtlFreeOemString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFreeOemString, NativeError> ResolveRtlFreeOemString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFreeOemString>(s_cache, ModuleNames::NtDll, "RtlFreeOemString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlFreeOemString(void* oemString) noexcept
{
    const auto fn = ResolveRtlFreeOemString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(oemString);
    return {};
}

/// @brief Exported ntdll routine `RtlFreeUTF8String` (clean-room binary inference, ordinal 1062, RVA 0xA89E0).
/// @param ansiString [in,out] Source type `PANSI_STRING`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlFreeUTF8String = void(CBNT_NTAPI*)(AnsiString* ansiString);
/// @brief Dynamically resolves `RtlFreeUTF8String` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFreeUTF8String, NativeError> ResolveRtlFreeUTF8String() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFreeUTF8String>(s_cache, ModuleNames::NtDll, "RtlFreeUTF8String");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlFreeUTF8String(AnsiString* ansiString) noexcept
{
    const auto fn = ResolveRtlFreeUTF8String();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(ansiString);
    return {};
}

/// @brief Exported ntdll routine `RtlFreeUnicodeString` (SDK-verified, ordinal 1063, RVA 0xA89E0).
/// @param unicodeString [in] Source type `PUNICODE_STRING`.
/// @return `void`.
/// @note Win32 callers: `advapi32!AbortSystemShutdownA`, `advapi32!AccessCheckAndAuditAlarmA`, `advapi32!AccessCheckByTypeAndAuditAlarmA`, `advapi32!AccessCheckByTypeResultListAndAuditAlarmA`, `advapi32!AccessCheckByTypeResultListAndAuditAlarmByHandleA`, `advapi32!AuditQueryGlobalSaclA`
using TFnRtlFreeUnicodeString = void(CBNT_NTAPI*)(UnicodeString* unicodeString);
/// @brief Dynamically resolves `RtlFreeUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFreeUnicodeString, NativeError> ResolveRtlFreeUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFreeUnicodeString>(s_cache, ModuleNames::NtDll, "RtlFreeUnicodeString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlFreeUnicodeString(UnicodeString* unicodeString) noexcept
{
    const auto fn = ResolveRtlFreeUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unicodeString);
    return {};
}

/// @brief Exported ntdll routine `RtlGUIDFromString` (clean-room binary inference, ordinal 1066, RVA 0xD9B30).
/// @param guid [in] Source type `PUNICODE_STRING`.
/// @param classGuid [in] Source type `GUID*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `iphlpapi!GetAdapterIndex`, `kernel32!GetFirmwareEnvironmentVariableExW`, `kernel32!SetFirmwareEnvironmentVariableExW`, `ntdll!RtlRaiseCustomSystemEventTrigger`, `setupapi!SetupVerifyInfFileW`, `setupapi!pSetupGuidFromString`
using TFnRtlGUIDFromString = NtStatus(CBNT_NTAPI*)(UnicodeString* guid, GUID* classGuid);
/// @brief Dynamically resolves `RtlGUIDFromString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGUIDFromString, NativeError> ResolveRtlGUIDFromString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGUIDFromString>(s_cache, ModuleNames::NtDll, "RtlGUIDFromString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGUIDFromString(UnicodeString* guid, GUID* classGuid) noexcept
{
    const auto fn = ResolveRtlGUIDFromString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(guid, classGuid);
}

/// @brief Exported ntdll routine `RtlGetAppContainerNamedObjectPath` (clean-room binary inference, ordinal 1072, RVA 0xA8A90).
/// @param tokenHandle [in,optional] Source type `HANDLE`.
/// @param appContainerSid [out,optional] Source type `PSID`.
/// @param destinationString [in,out,optional] Source type `PUNICODE_STRING`.
/// @param destinationString2 [in,out,optional] Source type `PUNICODE_STRING`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!GetAppContainerNamedObjectPath`
using TFnRtlGetAppContainerNamedObjectPath = NtStatus(CBNT_NTAPI*)(
    NtHandle tokenHandle,
    void* appContainerSid,
    UnicodeString* destinationString,
    UnicodeString* destinationString2);
/// @brief Dynamically resolves `RtlGetAppContainerNamedObjectPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetAppContainerNamedObjectPath, NativeError> ResolveRtlGetAppContainerNamedObjectPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetAppContainerNamedObjectPath>(s_cache, ModuleNames::NtDll, "RtlGetAppContainerNamedObjectPath");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetAppContainerNamedObjectPath(
    NtHandle tokenHandle,
    void* appContainerSid,
    UnicodeString* destinationString,
    UnicodeString* destinationString2) noexcept
{
    const auto fn = ResolveRtlGetAppContainerNamedObjectPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, appContainerSid, destinationString, destinationString2);
}

/// @brief Exported ntdll routine `RtlGetExePath` (clean-room binary inference, ordinal 1093, RVA 0x100AC0).
/// @param string [out] Source type `PWSTR`.
/// @param applicationName [out] Source type `PWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`
using TFnRtlGetExePath = NtStatus(CBNT_NTAPI*)(wchar_t* string, wchar_t* applicationName);
/// @brief Dynamically resolves `RtlGetExePath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetExePath, NativeError> ResolveRtlGetExePath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetExePath>(s_cache, ModuleNames::NtDll, "RtlGetExePath");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetExePath(wchar_t* string, wchar_t* applicationName) noexcept
{
    const auto fn = ResolveRtlGetExePath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, applicationName);
}

/// @brief Exported ntdll routine `RtlGetFileMUIPath` (clean-room binary inference, ordinal 1099, RVA 0xB2380).
/// @param string [in] Source type `PCWSTR`.
/// @param string2 [in] Source type `PCWSTR`.
/// @param string3 [in] Source type `PCWSTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @param outputPointer3 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtCreateFile`, `NtCreateSection`, `NtGetMUIRegistryInfo`, `NtMapViewOfSection`, `NtOpenFile`, `NtOpenKey`
using TFnRtlGetFileMUIPath = NtStatus(CBNT_NTAPI*)(
    const wchar_t* string,
    const wchar_t* string2,
    const wchar_t* string3,
    void* outputPointer,
    void* destination,
    void* outputPointer2,
    void* outputPointer3);
/// @brief Dynamically resolves `RtlGetFileMUIPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetFileMUIPath, NativeError> ResolveRtlGetFileMUIPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetFileMUIPath>(s_cache, ModuleNames::NtDll, "RtlGetFileMUIPath");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetFileMUIPath(
    const wchar_t* string,
    const wchar_t* string2,
    const wchar_t* string3,
    void* outputPointer,
    void* destination,
    void* outputPointer2,
    void* outputPointer3) noexcept
{
    const auto fn = ResolveRtlGetFileMUIPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, string2, string3, outputPointer, destination, outputPointer2, outputPointer3);
}

/// @brief Exported ntdll routine `RtlGetFullPathName_U` (clean-room binary inference, ordinal 1101, RVA 0xB2EE0).
/// @param string [in,optional] Source type `PCWSTR`.
/// @param bufferLength [in] Source type `ULONG`.
/// @param destination [out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!GetTempPathW`
using TFnRtlGetFullPathName_U = NtStatus(CBNT_NTAPI*)(
    const wchar_t* string,
    std::uint32_t bufferLength,
    void* destination,
    void* outputPointer);
/// @brief Dynamically resolves `RtlGetFullPathName_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetFullPathName_U, NativeError> ResolveRtlGetFullPathName_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetFullPathName_U>(s_cache, ModuleNames::NtDll, "RtlGetFullPathName_U");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetFullPathName_U(
    const wchar_t* string,
    std::uint32_t bufferLength,
    void* destination,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlGetFullPathName_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, bufferLength, destination, outputPointer);
}

/// @brief Exported ntdll routine `RtlGetFullPathName_UEx` (clean-room binary inference, ordinal 1102, RVA 0xDFDC0).
/// @param fileName [in,optional] Source type `PCWSTR`.
/// @param bufferLength [in] Source type `ULONG`.
/// @param buf [out] Source type `PWSTR`.
/// @param filePart [out] Source type `PVOID`.
/// @param path [out,optional] Source type `PWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!CreateDirectoryExW`, `kernelbase!CreateProcessInternalW`, `kernelbase!GetFullPathNameA`, `kernelbase!GetFullPathNameW`, `kernelbase!PathSearchAndQualifyW`
using TFnRtlGetFullPathName_UEx = NtStatus(CBNT_NTAPI*)(
    const wchar_t* fileName,
    std::uint32_t bufferLength,
    wchar_t* buf,
    void* filePart,
    wchar_t* path);
/// @brief Dynamically resolves `RtlGetFullPathName_UEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetFullPathName_UEx, NativeError> ResolveRtlGetFullPathName_UEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetFullPathName_UEx>(s_cache, ModuleNames::NtDll, "RtlGetFullPathName_UEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetFullPathName_UEx(
    const wchar_t* fileName,
    std::uint32_t bufferLength,
    wchar_t* buf,
    void* filePart,
    wchar_t* path) noexcept
{
    const auto fn = ResolveRtlGetFullPathName_UEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName, bufferLength, buf, filePart, path);
}

/// @brief Exported ntdll routine `RtlGetFullPathName_UstrEx` (clean-room binary inference, ordinal 1103, RVA 0x121E0).
/// @param inputBlock16 [in] Source type `const void*`.
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @param objectPointer2 [in,optional] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @param outputPointer3 [out] Source type `PVOID`.
/// @param outputPointer4 [out] Source type `PVOID`.
/// @param outputPointer5 [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=32B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtQueryVirtualMemory`
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`
using TFnRtlGetFullPathName_UstrEx = NtStatus(CBNT_NTAPI*)(
    const void* inputBlock16,
    void* objectPointer,
    void* objectPointer2,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3,
    void* outputPointer4,
    void* outputPointer5);
/// @brief Dynamically resolves `RtlGetFullPathName_UstrEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetFullPathName_UstrEx, NativeError> ResolveRtlGetFullPathName_UstrEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetFullPathName_UstrEx>(s_cache, ModuleNames::NtDll, "RtlGetFullPathName_UstrEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetFullPathName_UstrEx(
    const void* inputBlock16,
    void* objectPointer,
    void* objectPointer2,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3,
    void* outputPointer4,
    void* outputPointer5) noexcept
{
    const auto fn = ResolveRtlGetFullPathName_UstrEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBlock16, objectPointer, objectPointer2, outputPointer, outputPointer2, outputPointer3, outputPointer4, outputPointer5);
}

/// @brief Exported ntdll routine `RtlGetIntegerAtom` (clean-room binary inference, ordinal 1107, RVA 0xA1730).
/// @param classValue [out] Source type `PWSTR`.
/// @param classValue2 [out,optional] Source type `PWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlGetIntegerAtom = NtStatus(CBNT_NTAPI*)(wchar_t* classValue, wchar_t* classValue2);
/// @brief Dynamically resolves `RtlGetIntegerAtom` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetIntegerAtom, NativeError> ResolveRtlGetIntegerAtom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetIntegerAtom>(s_cache, ModuleNames::NtDll, "RtlGetIntegerAtom");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetIntegerAtom(wchar_t* classValue, wchar_t* classValue2) noexcept
{
    const auto fn = ResolveRtlGetIntegerAtom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classValue, classValue2);
}

/// @brief Exported ntdll routine `RtlGetLengthWithoutLastFullDosOrNtPathElement` (clean-room binary inference, ordinal 1111, RVA 0x1022D0).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param string2 [in] Source type `PCUNICODE_STRING`.
/// @param string2Length [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlGetLengthWithoutLastFullDosOrNtPathElement = void(CBNT_NTAPI*)(ULongPtr parameter, const UnicodeString* string2, ULongPtr string2Length);
/// @brief Dynamically resolves `RtlGetLengthWithoutLastFullDosOrNtPathElement` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetLengthWithoutLastFullDosOrNtPathElement, NativeError> ResolveRtlGetLengthWithoutLastFullDosOrNtPathElement() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetLengthWithoutLastFullDosOrNtPathElement>(s_cache, ModuleNames::NtDll, "RtlGetLengthWithoutLastFullDosOrNtPathElement");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetLengthWithoutLastFullDosOrNtPathElement(ULongPtr parameter, const UnicodeString* string2, ULongPtr string2Length) noexcept
{
    const auto fn = ResolveRtlGetLengthWithoutLastFullDosOrNtPathElement();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(parameter, string2, string2Length);
    return {};
}

/// @brief Exported ntdll routine `RtlGetLengthWithoutTrailingPathSeperators` (clean-room binary inference, ordinal 1112, RVA 0x107BE0).
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlGetLengthWithoutTrailingPathSeperators = NtStatus(CBNT_NTAPI*)(ULongPtr enabled, void* objectPointer, void* outputPointer);
/// @brief Dynamically resolves `RtlGetLengthWithoutTrailingPathSeperators` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetLengthWithoutTrailingPathSeperators, NativeError> ResolveRtlGetLengthWithoutTrailingPathSeperators() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetLengthWithoutTrailingPathSeperators>(s_cache, ModuleNames::NtDll, "RtlGetLengthWithoutTrailingPathSeperators");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetLengthWithoutTrailingPathSeperators(ULongPtr enabled, void* objectPointer, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlGetLengthWithoutTrailingPathSeperators();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled, objectPointer, outputPointer);
}

/// @brief Exported ntdll routine `RtlGetLongestNtPathLength` (clean-room binary inference, ordinal 1114, RVA 0xFBDA0).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlGetLongestNtPathLength = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetLongestNtPathLength` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetLongestNtPathLength, NativeError> ResolveRtlGetLongestNtPathLength() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetLongestNtPathLength>(s_cache, ModuleNames::NtDll, "RtlGetLongestNtPathLength");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetLongestNtPathLength() noexcept
{
    const auto fn = ResolveRtlGetLongestNtPathLength();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlGetSearchPath` (clean-room binary inference, ordinal 1132, RVA 0xB5AE0).
/// @param path [out] Source type `PWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!SearchPathW`
using TFnRtlGetSearchPath = NtStatus(CBNT_NTAPI*)(wchar_t* path);
/// @brief Dynamically resolves `RtlGetSearchPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetSearchPath, NativeError> ResolveRtlGetSearchPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetSearchPath>(s_cache, ModuleNames::NtDll, "RtlGetSearchPath");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetSearchPath(wchar_t* path) noexcept
{
    const auto fn = ResolveRtlGetSearchPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(path);
}

/// @brief Exported ntdll routine `RtlGetTokenNamedObjectPath` (clean-room binary inference, ordinal 1147, RVA 0x103B50).
/// @param token [in] Source type `HANDLE`.
/// @param destinationString [in,out] Source type `PUNICODE_STRING`.
/// @param destinationString2 [in,out] Source type `PUNICODE_STRING`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnRtlGetTokenNamedObjectPath = void(CBNT_NTAPI*)(
    NtHandle token,
    UnicodeString* destinationString,
    UnicodeString* destinationString2);
/// @brief Dynamically resolves `RtlGetTokenNamedObjectPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetTokenNamedObjectPath, NativeError> ResolveRtlGetTokenNamedObjectPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetTokenNamedObjectPath>(s_cache, ModuleNames::NtDll, "RtlGetTokenNamedObjectPath");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetTokenNamedObjectPath(
    NtHandle token,
    UnicodeString* destinationString,
    UnicodeString* destinationString2) noexcept
{
    const auto fn = ResolveRtlGetTokenNamedObjectPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(token, destinationString, destinationString2);
    return {};
}

/// @brief Exported ntdll routine `RtlHashUnicodeString` (clean-room binary inference, ordinal 1157, RVA 0xD3A90).
/// @param string [in,optional] Source type `PCUNICODE_STRING`.
/// @param caseInSensitive [in] Source type `BOOLEAN`.
/// @param hashAlgorithm [in] Source type `ULONG`.
/// @param hashValue [out,optional] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlHashUnicodeString = NtStatus(CBNT_NTAPI*)(
    const UnicodeString* string,
    NtBoolean caseInSensitive,
    std::uint32_t hashAlgorithm,
    std::uint32_t* hashValue);
/// @brief Dynamically resolves `RtlHashUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlHashUnicodeString, NativeError> ResolveRtlHashUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlHashUnicodeString>(s_cache, ModuleNames::NtDll, "RtlHashUnicodeString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlHashUnicodeString(
    const UnicodeString* string,
    NtBoolean caseInSensitive,
    std::uint32_t hashAlgorithm,
    std::uint32_t* hashValue) noexcept
{
    const auto fn = ResolveRtlHashUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, caseInSensitive, hashAlgorithm, hashValue);
}

/// @brief Exported ntdll routine `RtlIdnToNameprepUnicode` (clean-room binary inference, ordinal 1161, RVA 0x14BD50).
/// @param flags [in] Source type `ULONG`.
/// @param unicodeCharStr [in] Source type `PCWSTR`.
/// @param unicodeChar [in] Source type `ULONG_PTR`.
/// @param nameprepCharStr [in] Source type `PWSTR`.
/// @param nameprepChar [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtGetNlsSectionPtr`
/// @note Win32 callers: `kernelbase!IdnToNameprepUnicode`
using TFnRtlIdnToNameprepUnicode = void(CBNT_NTAPI*)(
    std::uint32_t flags,
    const wchar_t* unicodeCharStr,
    ULongPtr unicodeChar,
    wchar_t* nameprepCharStr,
    ULongPtr nameprepChar);
/// @brief Dynamically resolves `RtlIdnToNameprepUnicode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIdnToNameprepUnicode, NativeError> ResolveRtlIdnToNameprepUnicode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIdnToNameprepUnicode>(s_cache, ModuleNames::NtDll, "RtlIdnToNameprepUnicode");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlIdnToNameprepUnicode(
    std::uint32_t flags,
    const wchar_t* unicodeCharStr,
    ULongPtr unicodeChar,
    wchar_t* nameprepCharStr,
    ULongPtr nameprepChar) noexcept
{
    const auto fn = ResolveRtlIdnToNameprepUnicode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags, unicodeCharStr, unicodeChar, nameprepCharStr, nameprepChar);
    return {};
}

/// @brief Exported ntdll routine `RtlIdnToUnicode` (clean-room binary inference, ordinal 1162, RVA 0xBC9B0).
/// @param flags [in] Source type `ULONG`.
/// @param asciiCharStr [out] Source type `PWSTR`.
/// @param asciiChar [in] Source type `ULONG_PTR`.
/// @param unicodeCharStr [in] Source type `PWSTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtGetNlsSectionPtr`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!IdnToUnicode`
using TFnRtlIdnToUnicode = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    wchar_t* asciiCharStr,
    ULongPtr asciiChar,
    wchar_t* unicodeCharStr,
    void* outputPointer);
/// @brief Dynamically resolves `RtlIdnToUnicode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIdnToUnicode, NativeError> ResolveRtlIdnToUnicode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIdnToUnicode>(s_cache, ModuleNames::NtDll, "RtlIdnToUnicode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIdnToUnicode(
    std::uint32_t flags,
    wchar_t* asciiCharStr,
    ULongPtr asciiChar,
    wchar_t* unicodeCharStr,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlIdnToUnicode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, asciiCharStr, asciiChar, unicodeCharStr, outputPointer);
}

/// @brief Exported ntdll routine `RtlInitAnsiString` (SDK-verified, ordinal 1171, RVA 0xE0A80).
/// @param destinationString [in] Source type `PANSI_STRING`.
/// @param sourceString [in,optional] Source type `PCSZ`.
/// @return `void`.
/// @note Win32 callers: `advapi32!AccessCheckAndAuditAlarmA`, `advapi32!AccessCheckByTypeAndAuditAlarmA`, `advapi32!AccessCheckByTypeResultListAndAuditAlarmA`, `advapi32!AccessCheckByTypeResultListAndAuditAlarmByHandleA`, `advapi32!AuditQueryGlobalSaclA`, `advapi32!AuditSetGlobalSaclA`
using TFnRtlInitAnsiString = void(CBNT_NTAPI*)(AnsiString* destinationString, const char* sourceString);
/// @brief Dynamically resolves `RtlInitAnsiString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitAnsiString, NativeError> ResolveRtlInitAnsiString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitAnsiString>(s_cache, ModuleNames::NtDll, "RtlInitAnsiString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitAnsiString(AnsiString* destinationString, const char* sourceString) noexcept
{
    const auto fn = ResolveRtlInitAnsiString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(destinationString, sourceString);
    return {};
}

/// @brief Exported ntdll routine `RtlInitAnsiStringEx` (SDK-verified, ordinal 1172, RVA 0xDA9D0).
/// @param destinationString [in] Source type `PANSI_STRING`.
/// @param sourceString [in,optional] Source type `PCSZ`.
/// @return `NtStatus`.
/// @note Win32 callers: `advapi32!AbortSystemShutdownA`, `advapi32!InitiateShutdownA`, `advapi32!InitiateSystemShutdownA`, `advapi32!InitiateSystemShutdownExA`, `advapi32!RegConnectRegistryExA`, `advapi32!RegReplaceKeyA`
using TFnRtlInitAnsiStringEx = NtStatus(CBNT_NTAPI*)(AnsiString* destinationString, const char* sourceString);
/// @brief Dynamically resolves `RtlInitAnsiStringEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitAnsiStringEx, NativeError> ResolveRtlInitAnsiStringEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitAnsiStringEx>(s_cache, ModuleNames::NtDll, "RtlInitAnsiStringEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitAnsiStringEx(AnsiString* destinationString, const char* sourceString) noexcept
{
    const auto fn = ResolveRtlInitAnsiStringEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destinationString, sourceString);
}

/// @brief Exported ntdll routine `RtlInitString` (SDK-verified, ordinal 1179, RVA 0xE0A80).
/// @param destinationString [in] Source type `PSTRING`.
/// @param sourceString [in] Source type `PCSZ`.
/// @return `void`.
/// @note Win32 callers: `kernel32!GetFirmwareEnvironmentVariableExA`, `kernel32!SetFirmwareEnvironmentVariableExA`, `kernelbase!GetProcAddress`
using TFnRtlInitString = void(CBNT_NTAPI*)(AnsiString* destinationString, const char* sourceString);
/// @brief Dynamically resolves `RtlInitString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitString, NativeError> ResolveRtlInitString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitString>(s_cache, ModuleNames::NtDll, "RtlInitString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitString(AnsiString* destinationString, const char* sourceString) noexcept
{
    const auto fn = ResolveRtlInitString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(destinationString, sourceString);
    return {};
}

/// @brief Exported ntdll routine `RtlInitStringEx` (SDK-verified, ordinal 1180, RVA 0x141D70).
/// @param destinationString [in] Source type `PSTRING`.
/// @param sourceString [in] Source type `PCSZ`.
/// @return `NtStatus`.
using TFnRtlInitStringEx = NtStatus(CBNT_NTAPI*)(AnsiString* destinationString, const char* sourceString);
/// @brief Dynamically resolves `RtlInitStringEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitStringEx, NativeError> ResolveRtlInitStringEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitStringEx>(s_cache, ModuleNames::NtDll, "RtlInitStringEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitStringEx(AnsiString* destinationString, const char* sourceString) noexcept
{
    const auto fn = ResolveRtlInitStringEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destinationString, sourceString);
}

/// @brief Exported ntdll routine `RtlInitUTF8String` (clean-room binary inference, ordinal 1182, RVA 0x103FB0).
/// @param ansiString [out] Source type `PANSI_STRING`.
/// @param sourceString [in,optional] Source type `PCSTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlInitUTF8String = void(CBNT_NTAPI*)(AnsiString* ansiString, const char* sourceString);
/// @brief Dynamically resolves `RtlInitUTF8String` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitUTF8String, NativeError> ResolveRtlInitUTF8String() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitUTF8String>(s_cache, ModuleNames::NtDll, "RtlInitUTF8String");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitUTF8String(AnsiString* ansiString, const char* sourceString) noexcept
{
    const auto fn = ResolveRtlInitUTF8String();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(ansiString, sourceString);
    return {};
}

/// @brief Exported ntdll routine `RtlInitUTF8StringEx` (clean-room binary inference, ordinal 1183, RVA 0x141D70).
/// @param ansiString [out] Source type `PANSI_STRING`.
/// @param sourceString [in,optional] Source type `PCSTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlInitUTF8StringEx = void(CBNT_NTAPI*)(AnsiString* ansiString, const char* sourceString);
/// @brief Dynamically resolves `RtlInitUTF8StringEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitUTF8StringEx, NativeError> ResolveRtlInitUTF8StringEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitUTF8StringEx>(s_cache, ModuleNames::NtDll, "RtlInitUTF8StringEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitUTF8StringEx(AnsiString* ansiString, const char* sourceString) noexcept
{
    const auto fn = ResolveRtlInitUTF8StringEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(ansiString, sourceString);
    return {};
}

/// @brief Exported ntdll routine `RtlInitUnicodeString` (SDK-verified, ordinal 1184, RVA 0x98F20).
/// @param destinationString [in] Source type `PUNICODE_STRING`.
/// @param sourceString [in,optional] Source type `PCWSTR`.
/// @return `void`.
/// @note Win32 callers: `advapi32!AbortSystemShutdownA`, `advapi32!BackupEventLogA`, `advapi32!ClearEventLogA`, `advapi32!InitiateShutdownA`, `advapi32!InitiateSystemShutdownA`, `advapi32!InitiateSystemShutdownExA`
using TFnRtlInitUnicodeString = void(CBNT_NTAPI*)(UnicodeString* destinationString, const wchar_t* sourceString);
/// @brief Dynamically resolves `RtlInitUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitUnicodeString, NativeError> ResolveRtlInitUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitUnicodeString>(s_cache, ModuleNames::NtDll, "RtlInitUnicodeString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitUnicodeString(UnicodeString* destinationString, const wchar_t* sourceString) noexcept
{
    const auto fn = ResolveRtlInitUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(destinationString, sourceString);
    return {};
}

/// @brief Exported ntdll routine `RtlInitUnicodeStringEx` (clean-room binary inference, ordinal 1185, RVA 0xB4D90).
/// @param unicodeString [in,out] Source type `PUNICODE_STRING`.
/// @param subKey [in,optional] Source type `PCWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `advapi32!InitiateShutdownW`, `advapi32!InitiateSystemShutdownExW`, `advapi32!InitiateSystemShutdownW`, `advapi32!RegDeleteKeyW`, `advapi32!RegRenameKey`, `advapi32!RegReplaceKeyW`
using TFnRtlInitUnicodeStringEx = NtStatus(CBNT_NTAPI*)(UnicodeString* unicodeString, const wchar_t* subKey);
/// @brief Dynamically resolves `RtlInitUnicodeStringEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitUnicodeStringEx, NativeError> ResolveRtlInitUnicodeStringEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitUnicodeStringEx>(s_cache, ModuleNames::NtDll, "RtlInitUnicodeStringEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitUnicodeStringEx(UnicodeString* unicodeString, const wchar_t* subKey) noexcept
{
    const auto fn = ResolveRtlInitUnicodeStringEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString, subKey);
}

/// @brief Exported ntdll routine `RtlInt64ToUnicodeString` (manual-audited, ordinal 1214, RVA 0x143700).
/// @param value [in] Source type `ULONGLONG`.
/// @param base [in,optional] Source type `ULONG`.
/// @param string [in,out] Source type `PUNICODE_STRING`.
/// @return `NtStatus`.
/// @note Official Microsoft WDK API + Proof Layer 5 invariant + wntdll.pdb `_RtlInt64ToUnicodeString@16` (8+4+4=16B).
using TFnRtlInt64ToUnicodeString = NtStatus(CBNT_NTAPI*)(std::uint64_t value, std::uint32_t base, UnicodeString* string);
/// @brief Dynamically resolves `RtlInt64ToUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInt64ToUnicodeString, NativeError> ResolveRtlInt64ToUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInt64ToUnicodeString>(s_cache, ModuleNames::NtDll, "RtlInt64ToUnicodeString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInt64ToUnicodeString(std::uint64_t value, std::uint32_t base, UnicodeString* string) noexcept
{
    const auto fn = ResolveRtlInt64ToUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, base, string);
}

/// @brief Exported ntdll routine `RtlIntegerToChar` (clean-room binary inference, ordinal 1215, RVA 0xDECC0).
/// @param unique [in] Source type `ULONG`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param destination [out] Source type `PVOID`.
/// @param destination2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetTempFileNameW`
using TFnRtlIntegerToChar = NtStatus(CBNT_NTAPI*)(
    std::uint32_t unique,
    ULongPtr enabled,
    void* destination,
    void* destination2);
/// @brief Dynamically resolves `RtlIntegerToChar` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIntegerToChar, NativeError> ResolveRtlIntegerToChar() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIntegerToChar>(s_cache, ModuleNames::NtDll, "RtlIntegerToChar");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIntegerToChar(
    std::uint32_t unique,
    ULongPtr enabled,
    void* destination,
    void* destination2) noexcept
{
    const auto fn = ResolveRtlIntegerToChar();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unique, enabled, destination, destination2);
}

/// @brief Exported ntdll routine `RtlIntegerToUnicodeString` (clean-room binary inference, ordinal 1216, RVA 0xDEC20).
/// @param value [in] Source type `ULONG`.
/// @param base [in] Source type `ULONG`.
/// @param string [in,out] Source type `PUNICODE_STRING`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlIntegerToUnicodeString = NtStatus(CBNT_NTAPI*)(std::uint32_t value, std::uint32_t base, UnicodeString* string);
/// @brief Dynamically resolves `RtlIntegerToUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIntegerToUnicodeString, NativeError> ResolveRtlIntegerToUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIntegerToUnicodeString>(s_cache, ModuleNames::NtDll, "RtlIntegerToUnicodeString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIntegerToUnicodeString(std::uint32_t value, std::uint32_t base, UnicodeString* string) noexcept
{
    const auto fn = ResolveRtlIntegerToUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, base, string);
}

/// @brief Exported ntdll routine `RtlIpv4AddressToStringA` (SDK-verified, ordinal 1227, RVA 0xEE990).
/// @param addr [in] Source type `const struct in_addr*`.
/// @param s [in] Source type `PSTR`.
/// @return `char*`.
using TFnRtlIpv4AddressToStringA = char*(CBNT_NTAPI*)(const void* addr, char* s);
/// @brief Dynamically resolves `RtlIpv4AddressToStringA` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv4AddressToStringA, NativeError> ResolveRtlIpv4AddressToStringA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv4AddressToStringA>(s_cache, ModuleNames::NtDll, "RtlIpv4AddressToStringA");
}
[[nodiscard]] inline std::expected<char*, NativeError> InvokeRtlIpv4AddressToStringA(const void* addr, char* s) noexcept
{
    const auto fn = ResolveRtlIpv4AddressToStringA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addr, s);
}

/// @brief Exported ntdll routine `RtlIpv4AddressToStringExA` (clean-room binary inference, ordinal 1228, RVA 0xF3110).
/// @param addr [in] Source type `const void*`.
/// @param s [in,optional] Source type `PSTR`.
/// @param stringBuf [in] Source type `PSTR`.
/// @param stringBufSize [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Win32 callers: `ws2_32!inet_ntop`
using TFnRtlIpv4AddressToStringExA = NtStatus(CBNT_NTAPI*)(const void* addr, char* s, char* stringBuf, void* stringBufSize);
/// @brief Dynamically resolves `RtlIpv4AddressToStringExA` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv4AddressToStringExA, NativeError> ResolveRtlIpv4AddressToStringExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv4AddressToStringExA>(s_cache, ModuleNames::NtDll, "RtlIpv4AddressToStringExA");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIpv4AddressToStringExA(const void* addr, char* s, char* stringBuf, void* stringBufSize) noexcept
{
    const auto fn = ResolveRtlIpv4AddressToStringExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addr, s, stringBuf, stringBufSize);
}

/// @brief Exported ntdll routine `RtlIpv4AddressToStringExW` (clean-room binary inference, ordinal 1229, RVA 0xBCA60).
/// @param addr [in] Source type `const void*`.
/// @param s [in,optional] Source type `PWSTR`.
/// @param stringBuf [in] Source type `PWSTR`.
/// @param stringBufSize [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Win32 callers: `ws2_32!InetNtopW`
using TFnRtlIpv4AddressToStringExW = NtStatus(CBNT_NTAPI*)(const void* addr, wchar_t* s, wchar_t* stringBuf, void* stringBufSize);
/// @brief Dynamically resolves `RtlIpv4AddressToStringExW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv4AddressToStringExW, NativeError> ResolveRtlIpv4AddressToStringExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv4AddressToStringExW>(s_cache, ModuleNames::NtDll, "RtlIpv4AddressToStringExW");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIpv4AddressToStringExW(const void* addr, wchar_t* s, wchar_t* stringBuf, void* stringBufSize) noexcept
{
    const auto fn = ResolveRtlIpv4AddressToStringExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addr, s, stringBuf, stringBufSize);
}

/// @brief Exported ntdll routine `RtlIpv4AddressToStringW` (SDK-verified, ordinal 1230, RVA 0xBCCE0).
/// @param addr [in] Source type `const struct in_addr*`.
/// @param s [out] Source type `PWSTR`.
/// @return `wchar_t*`.
using TFnRtlIpv4AddressToStringW = wchar_t*(CBNT_NTAPI*)(const void* addr, wchar_t* s);
/// @brief Dynamically resolves `RtlIpv4AddressToStringW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv4AddressToStringW, NativeError> ResolveRtlIpv4AddressToStringW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv4AddressToStringW>(s_cache, ModuleNames::NtDll, "RtlIpv4AddressToStringW");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> InvokeRtlIpv4AddressToStringW(const void* addr, wchar_t* s) noexcept
{
    const auto fn = ResolveRtlIpv4AddressToStringW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addr, s);
}

/// @brief Exported ntdll routine `RtlIpv4StringToAddressA` (SDK-verified, ordinal 1231, RVA 0xE68D0).
/// @param s [out] Source type `PSTR`.
/// @param strict [in] Source type `BOOLEAN`.
/// @param terminator [out] Source type `PCSTR*`.
/// @param addr [in] Source type `struct in_addr*`.
/// @return `NtStatus`.
/// @note Win32 callers: `ntdll!RtlIpv4StringToAddressExA`, `ws2_32!inet_addr`, `ws2_32!inet_pton`
using TFnRtlIpv4StringToAddressA = NtStatus(CBNT_NTAPI*)(char* s, NtBoolean strict, const char** terminator, void* addr);
/// @brief Dynamically resolves `RtlIpv4StringToAddressA` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv4StringToAddressA, NativeError> ResolveRtlIpv4StringToAddressA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv4StringToAddressA>(s_cache, ModuleNames::NtDll, "RtlIpv4StringToAddressA");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIpv4StringToAddressA(char* s, NtBoolean strict, const char** terminator, void* addr) noexcept
{
    const auto fn = ResolveRtlIpv4StringToAddressA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, strict, terminator, addr);
}

/// @brief Exported ntdll routine `RtlIpv4StringToAddressExA` (SDK-verified, ordinal 1232, RVA 0xE6700).
/// @param addressString [out] Source type `PSTR`.
/// @param strict [in] Source type `BOOLEAN`.
/// @param address [in] Source type `struct in_addr*`.
/// @param port [out] Source type `PUSHORT`.
/// @return `NtStatus`.
using TFnRtlIpv4StringToAddressExA = NtStatus(CBNT_NTAPI*)(
    char* addressString,
    NtBoolean strict,
    void* address,
    std::uint16_t* port);
/// @brief Dynamically resolves `RtlIpv4StringToAddressExA` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv4StringToAddressExA, NativeError> ResolveRtlIpv4StringToAddressExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv4StringToAddressExA>(s_cache, ModuleNames::NtDll, "RtlIpv4StringToAddressExA");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIpv4StringToAddressExA(
    char* addressString,
    NtBoolean strict,
    void* address,
    std::uint16_t* port) noexcept
{
    const auto fn = ResolveRtlIpv4StringToAddressExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addressString, strict, address, port);
}

/// @brief Exported ntdll routine `RtlIpv4StringToAddressExW` (SDK-verified, ordinal 1233, RVA 0xBD130).
/// @param addressString [out] Source type `PWSTR`.
/// @param strict [in] Source type `BOOLEAN`.
/// @param address [in] Source type `struct in_addr*`.
/// @param port [out] Source type `PUSHORT`.
/// @return `NtStatus`.
/// @note Win32 callers: `iphlpapi!ParseNetworkString`
using TFnRtlIpv4StringToAddressExW = NtStatus(CBNT_NTAPI*)(
    wchar_t* addressString,
    NtBoolean strict,
    void* address,
    std::uint16_t* port);
/// @brief Dynamically resolves `RtlIpv4StringToAddressExW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv4StringToAddressExW, NativeError> ResolveRtlIpv4StringToAddressExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv4StringToAddressExW>(s_cache, ModuleNames::NtDll, "RtlIpv4StringToAddressExW");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIpv4StringToAddressExW(
    wchar_t* addressString,
    NtBoolean strict,
    void* address,
    std::uint16_t* port) noexcept
{
    const auto fn = ResolveRtlIpv4StringToAddressExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addressString, strict, address, port);
}

/// @brief Exported ntdll routine `RtlIpv4StringToAddressW` (SDK-verified, ordinal 1234, RVA 0xBEE80).
/// @param s [out] Source type `PWSTR`.
/// @param strict [in] Source type `BOOLEAN`.
/// @param terminator [out] Source type `LPCWSTR*`.
/// @param addr [in] Source type `struct in_addr*`.
/// @return `NtStatus`.
/// @note Win32 callers: `ntdll!RtlIpv4StringToAddressExW`, `ws2_32!GetAddrInfoExW`, `ws2_32!GetAddrInfoW`, `ws2_32!InetPtonW`
using TFnRtlIpv4StringToAddressW = NtStatus(CBNT_NTAPI*)(wchar_t* s, NtBoolean strict, const wchar_t** terminator, void* addr);
/// @brief Dynamically resolves `RtlIpv4StringToAddressW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv4StringToAddressW, NativeError> ResolveRtlIpv4StringToAddressW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv4StringToAddressW>(s_cache, ModuleNames::NtDll, "RtlIpv4StringToAddressW");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIpv4StringToAddressW(wchar_t* s, NtBoolean strict, const wchar_t** terminator, void* addr) noexcept
{
    const auto fn = ResolveRtlIpv4StringToAddressW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, strict, terminator, addr);
}

/// @brief Exported ntdll routine `RtlIpv6AddressToStringA` (SDK-verified, ordinal 1235, RVA 0xEEDC0).
/// @param addr [out] Source type `struct in6_addr*`.
/// @param s [out] Source type `PSTR`.
/// @return `char*`.
using TFnRtlIpv6AddressToStringA = char*(CBNT_NTAPI*)(void* addr, char* s);
/// @brief Dynamically resolves `RtlIpv6AddressToStringA` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv6AddressToStringA, NativeError> ResolveRtlIpv6AddressToStringA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv6AddressToStringA>(s_cache, ModuleNames::NtDll, "RtlIpv6AddressToStringA");
}
[[nodiscard]] inline std::expected<char*, NativeError> InvokeRtlIpv6AddressToStringA(void* addr, char* s) noexcept
{
    const auto fn = ResolveRtlIpv6AddressToStringA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addr, s);
}

/// @brief Exported ntdll routine `RtlIpv6AddressToStringExA` (clean-room binary inference, ordinal 1236, RVA 0xEECA0).
/// @param addr [out] Source type `PVOID`.
/// @param s [out,optional] Source type `PSTR`.
/// @param source [in,optional] Source type `const void*`.
/// @param stringBuf [in] Source type `PSTR`.
/// @param stringBufSize [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Win32 callers: `ws2_32!inet_ntop`
using TFnRtlIpv6AddressToStringExA = NtStatus(CBNT_NTAPI*)(
    void* addr,
    char* s,
    const void* source,
    char* stringBuf,
    void* stringBufSize);
/// @brief Dynamically resolves `RtlIpv6AddressToStringExA` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv6AddressToStringExA, NativeError> ResolveRtlIpv6AddressToStringExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv6AddressToStringExA>(s_cache, ModuleNames::NtDll, "RtlIpv6AddressToStringExA");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIpv6AddressToStringExA(
    void* addr,
    char* s,
    const void* source,
    char* stringBuf,
    void* stringBufSize) noexcept
{
    const auto fn = ResolveRtlIpv6AddressToStringExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addr, s, source, stringBuf, stringBufSize);
}

/// @brief Exported ntdll routine `RtlIpv6AddressToStringExW` (clean-room binary inference, ordinal 1237, RVA 0xBC870).
/// @param addr [in] Source type `const void*`.
/// @param s [out,optional] Source type `PWSTR`.
/// @param source [in,optional] Source type `const void*`.
/// @param stringBuf [in] Source type `PWSTR`.
/// @param stringBufSize [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Win32 callers: `ws2_32!InetNtopW`
using TFnRtlIpv6AddressToStringExW = NtStatus(CBNT_NTAPI*)(
    const void* addr,
    wchar_t* s,
    const void* source,
    wchar_t* stringBuf,
    void* stringBufSize);
/// @brief Dynamically resolves `RtlIpv6AddressToStringExW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv6AddressToStringExW, NativeError> ResolveRtlIpv6AddressToStringExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv6AddressToStringExW>(s_cache, ModuleNames::NtDll, "RtlIpv6AddressToStringExW");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIpv6AddressToStringExW(
    const void* addr,
    wchar_t* s,
    const void* source,
    wchar_t* stringBuf,
    void* stringBufSize) noexcept
{
    const auto fn = ResolveRtlIpv6AddressToStringExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addr, s, source, stringBuf, stringBufSize);
}

/// @brief Exported ntdll routine `RtlIpv6AddressToStringW` (SDK-verified, ordinal 1238, RVA 0xBCD40).
/// @param addr [in] Source type `const struct in6_addr*`.
/// @param s [out] Source type `PWSTR`.
/// @return `wchar_t*`.
using TFnRtlIpv6AddressToStringW = wchar_t*(CBNT_NTAPI*)(const void* addr, wchar_t* s);
/// @brief Dynamically resolves `RtlIpv6AddressToStringW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv6AddressToStringW, NativeError> ResolveRtlIpv6AddressToStringW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv6AddressToStringW>(s_cache, ModuleNames::NtDll, "RtlIpv6AddressToStringW");
}
[[nodiscard]] inline std::expected<wchar_t*, NativeError> InvokeRtlIpv6AddressToStringW(const void* addr, wchar_t* s) noexcept
{
    const auto fn = ResolveRtlIpv6AddressToStringW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addr, s);
}

/// @brief Exported ntdll routine `RtlIpv6StringToAddressA` (SDK-verified, ordinal 1239, RVA 0xEE090).
/// @param s [out,optional] Source type `PSTR`.
/// @param terminator [out] Source type `PCSTR*`.
/// @param addr [in] Source type `struct in6_addr*`.
/// @return `NtStatus`.
/// @note Win32 callers: `ntdll!RtlIpv6StringToAddressExA`, `ws2_32!inet_pton`
using TFnRtlIpv6StringToAddressA = NtStatus(CBNT_NTAPI*)(char* s, const char** terminator, void* addr);
/// @brief Dynamically resolves `RtlIpv6StringToAddressA` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv6StringToAddressA, NativeError> ResolveRtlIpv6StringToAddressA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv6StringToAddressA>(s_cache, ModuleNames::NtDll, "RtlIpv6StringToAddressA");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIpv6StringToAddressA(char* s, const char** terminator, void* addr) noexcept
{
    const auto fn = ResolveRtlIpv6StringToAddressA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, terminator, addr);
}

/// @brief Exported ntdll routine `RtlIpv6StringToAddressExA` (SDK-verified, ordinal 1240, RVA 0xEDE00).
/// @param addressString [out] Source type `PSTR`.
/// @param address [in] Source type `struct in6_addr*`.
/// @param scopeId [out] Source type `PULONG`.
/// @param port [out] Source type `PUSHORT`.
/// @return `NtStatus`.
using TFnRtlIpv6StringToAddressExA = NtStatus(CBNT_NTAPI*)(
    char* addressString,
    void* address,
    std::uint32_t* scopeId,
    std::uint16_t* port);
/// @brief Dynamically resolves `RtlIpv6StringToAddressExA` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv6StringToAddressExA, NativeError> ResolveRtlIpv6StringToAddressExA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv6StringToAddressExA>(s_cache, ModuleNames::NtDll, "RtlIpv6StringToAddressExA");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIpv6StringToAddressExA(
    char* addressString,
    void* address,
    std::uint32_t* scopeId,
    std::uint16_t* port) noexcept
{
    const auto fn = ResolveRtlIpv6StringToAddressExA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addressString, address, scopeId, port);
}

/// @brief Exported ntdll routine `RtlIpv6StringToAddressExW` (SDK-verified, ordinal 1241, RVA 0xBD8E0).
/// @param addressString [out] Source type `PWSTR`.
/// @param address [in] Source type `struct in6_addr*`.
/// @param scopeId [out] Source type `PULONG`.
/// @param port [out] Source type `PUSHORT`.
/// @return `NtStatus`.
/// @note Win32 callers: `iphlpapi!ParseNetworkString`, `ws2_32!GetAddrInfoExW`, `ws2_32!GetAddrInfoW`
using TFnRtlIpv6StringToAddressExW = NtStatus(CBNT_NTAPI*)(
    wchar_t* addressString,
    void* address,
    std::uint32_t* scopeId,
    std::uint16_t* port);
/// @brief Dynamically resolves `RtlIpv6StringToAddressExW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv6StringToAddressExW, NativeError> ResolveRtlIpv6StringToAddressExW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv6StringToAddressExW>(s_cache, ModuleNames::NtDll, "RtlIpv6StringToAddressExW");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIpv6StringToAddressExW(
    wchar_t* addressString,
    void* address,
    std::uint32_t* scopeId,
    std::uint16_t* port) noexcept
{
    const auto fn = ResolveRtlIpv6StringToAddressExW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addressString, address, scopeId, port);
}

/// @brief Exported ntdll routine `RtlIpv6StringToAddressW` (SDK-verified, ordinal 1242, RVA 0xBDBB0).
/// @param s [out,optional] Source type `PWSTR`.
/// @param terminator [out] Source type `PCWSTR*`.
/// @param addr [in] Source type `struct in6_addr*`.
/// @return `NtStatus`.
/// @note Win32 callers: `ntdll!RtlIpv6StringToAddressExW`, `ws2_32!InetPtonW`
using TFnRtlIpv6StringToAddressW = NtStatus(CBNT_NTAPI*)(wchar_t* s, const wchar_t** terminator, void* addr);
/// @brief Dynamically resolves `RtlIpv6StringToAddressW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIpv6StringToAddressW, NativeError> ResolveRtlIpv6StringToAddressW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIpv6StringToAddressW>(s_cache, ModuleNames::NtDll, "RtlIpv6StringToAddressW");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIpv6StringToAddressW(wchar_t* s, const wchar_t** terminator, void* addr) noexcept
{
    const auto fn = ResolveRtlIpv6StringToAddressW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(s, terminator, addr);
}

/// @brief Exported ntdll routine `RtlIsNameInUnUpcasedExpression` (clean-room binary inference, ordinal 1262, RVA 0x10D2A0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlIsNameInUnUpcasedExpression = NtBoolean(CBNT_NTAPI*)(
    void* objectPointer,
    void* objectPointer2,
    ULongPtr enabled,
    ULongPtr parameter);
/// @brief Dynamically resolves `RtlIsNameInUnUpcasedExpression` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsNameInUnUpcasedExpression, NativeError> ResolveRtlIsNameInUnUpcasedExpression() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsNameInUnUpcasedExpression>(s_cache, ModuleNames::NtDll, "RtlIsNameInUnUpcasedExpression");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsNameInUnUpcasedExpression(
    void* objectPointer,
    void* objectPointer2,
    ULongPtr enabled,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlIsNameInUnUpcasedExpression();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2, enabled, parameter);
}

/// @brief Exported ntdll routine `RtlIsNormalizedString` (clean-room binary inference, ordinal 1265, RVA 0xBFFC0).
/// @param normForm [in] Source type `ULONG_PTR`.
/// @param string [in,optional] Source type `PCWSTR`.
/// @param cwLength [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtGetNlsSectionPtr`
/// @note Win32 callers: `kernelbase!IsNormalizedString`
using TFnRtlIsNormalizedString = NtBoolean(CBNT_NTAPI*)(
    ULongPtr normForm,
    const wchar_t* string,
    ULongPtr cwLength,
    void* outputPointer);
/// @brief Dynamically resolves `RtlIsNormalizedString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsNormalizedString, NativeError> ResolveRtlIsNormalizedString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsNormalizedString>(s_cache, ModuleNames::NtDll, "RtlIsNormalizedString");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsNormalizedString(
    ULongPtr normForm,
    const wchar_t* string,
    ULongPtr cwLength,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlIsNormalizedString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(normForm, string, cwLength, outputPointer);
}

/// @brief Exported ntdll routine `RtlIsTextUnicode` (clean-room binary inference, ordinal 1273, RVA 0xD2E30).
/// @param buffer [out] Source type `PVOID`.
/// @param size [in,optional] Source type `ULONG_PTR`.
/// @param result [out,optional] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `advapi32!IsTextUnicode`
using TFnRtlIsTextUnicode = NtBoolean(CBNT_NTAPI*)(void* buffer, ULongPtr size, void* result);
/// @brief Dynamically resolves `RtlIsTextUnicode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsTextUnicode, NativeError> ResolveRtlIsTextUnicode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsTextUnicode>(s_cache, ModuleNames::NtDll, "RtlIsTextUnicode");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsTextUnicode(void* buffer, ULongPtr size, void* result) noexcept
{
    const auto fn = ResolveRtlIsTextUnicode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, size, result);
}

/// @brief Exported ntdll routine `RtlLargeIntegerToChar` (clean-room binary inference, ordinal 1283, RVA 0xFA0B0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param operationClass [in,optional] Source type `ULONG`.
/// @param destination [out] Source type `PVOID`.
/// @param destination2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlLargeIntegerToChar = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    std::uint32_t operationClass,
    void* destination,
    void* destination2);
/// @brief Dynamically resolves `RtlLargeIntegerToChar` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLargeIntegerToChar, NativeError> ResolveRtlLargeIntegerToChar() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLargeIntegerToChar>(s_cache, ModuleNames::NtDll, "RtlLargeIntegerToChar");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLargeIntegerToChar(
    void* objectPointer,
    std::uint32_t operationClass,
    void* destination,
    void* destination2) noexcept
{
    const auto fn = ResolveRtlLargeIntegerToChar();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, operationClass, destination, destination2);
}

/// @brief Exported ntdll routine `RtlLengthSidAsUnicodeString` (clean-room binary inference, ordinal 1291, RVA 0x2AEA0).
/// @param sid [in] Source type `PSID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlLengthSidAsUnicodeString = NtStatus(CBNT_NTAPI*)(void* sid, void* outputPointer);
/// @brief Dynamically resolves `RtlLengthSidAsUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLengthSidAsUnicodeString, NativeError> ResolveRtlLengthSidAsUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLengthSidAsUnicodeString>(s_cache, ModuleNames::NtDll, "RtlLengthSidAsUnicodeString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLengthSidAsUnicodeString(void* sid, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlLengthSidAsUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, outputPointer);
}

/// @brief Exported ntdll routine `RtlLoadString` (clean-room binary inference, ordinal 1292, RVA 0x94470).
/// @param instanceHandle [out] Source type `PHANDLE`.
/// @param id [in] Source type `ULONG`.
/// @param language [out] Source type `PWSTR`.
/// @param flags [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param bufferMax [out,optional] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=32B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtInitializeNlsFiles`, `NtOpenFile`, `NtOpenKey`, `NtQueryAttributesFile`, `NtQueryDefaultLocale`, `NtQueryPerformanceCounter`
/// @note Win32 callers: `kernelbase!LoadStringBaseExW`, `kernelbase!LoadStringByReference`, `kernelbase!LoadStringW`
using TFnRtlLoadString = NtStatus(CBNT_NTAPI*)(
    NtHandle* instanceHandle,
    std::uint32_t id,
    wchar_t* language,
    std::uint32_t flags,
    void* outputPointer,
    void* bufferMax,
    void* destination,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlLoadString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLoadString, NativeError> ResolveRtlLoadString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLoadString>(s_cache, ModuleNames::NtDll, "RtlLoadString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLoadString(
    NtHandle* instanceHandle,
    std::uint32_t id,
    wchar_t* language,
    std::uint32_t flags,
    void* outputPointer,
    void* bufferMax,
    void* destination,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlLoadString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instanceHandle, id, language, flags, outputPointer, bufferMax, destination, outputPointer2);
}

/// @brief Exported ntdll routine `RtlMultiAppendUnicodeStringBuffer` (clean-room binary inference, ordinal 1320, RVA 0x36E0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlMultiAppendUnicodeStringBuffer = NtStatus(CBNT_NTAPI*)(void* objectPointer, ULongPtr parameter, ULongPtr parameter2);
/// @brief Dynamically resolves `RtlMultiAppendUnicodeStringBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlMultiAppendUnicodeStringBuffer, NativeError> ResolveRtlMultiAppendUnicodeStringBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlMultiAppendUnicodeStringBuffer>(s_cache, ModuleNames::NtDll, "RtlMultiAppendUnicodeStringBuffer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlMultiAppendUnicodeStringBuffer(void* objectPointer, ULongPtr parameter, ULongPtr parameter2) noexcept
{
    const auto fn = ResolveRtlMultiAppendUnicodeStringBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, parameter, parameter2);
}

/// @brief Exported ntdll routine `RtlMultiByteToUnicodeN` (clean-room binary inference, ordinal 1321, RVA 0x2CAC0).
/// @param str [out] Source type `PSTR`.
/// @param chCount [in] Source type `ULONG_PTR`.
/// @param chCount2 [out,optional] Source type `PVOID`.
/// @param name [in] Source type `PCSTR`.
/// @param chCount3 [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Win32 callers: `gdi32full!AddFontResourceExA`, `gdi32full!CopyEnhMetaFileA`, `gdi32full!CreateColorSpaceA`, `gdi32full!CreateEnhMetaFileA`, `gdi32full!CreateMetaFileA`, `gdi32full!CreateScalableFontResourceA`
using TFnRtlMultiByteToUnicodeN = NtStatus(CBNT_NTAPI*)(
    char* str,
    ULongPtr chCount,
    void* chCount2,
    const char* name,
    ULongPtr chCount3);
/// @brief Dynamically resolves `RtlMultiByteToUnicodeN` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlMultiByteToUnicodeN, NativeError> ResolveRtlMultiByteToUnicodeN() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlMultiByteToUnicodeN>(s_cache, ModuleNames::NtDll, "RtlMultiByteToUnicodeN");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlMultiByteToUnicodeN(
    char* str,
    ULongPtr chCount,
    void* chCount2,
    const char* name,
    ULongPtr chCount3) noexcept
{
    const auto fn = ResolveRtlMultiByteToUnicodeN();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, chCount, chCount2, name, chCount3);
}

/// @brief Exported ntdll routine `RtlMultiByteToUnicodeSize` (clean-room binary inference, ordinal 1322, RVA 0xD2840).
/// @param outputPointer [out] Source type `PVOID`.
/// @param propertyBuffer [in] Source type `const void*`.
/// @param propertyBufferSize [in,optional] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlMultiByteToUnicodeSize = NtStatus(CBNT_NTAPI*)(
    void* outputPointer,
    const void* propertyBuffer,
    std::uint32_t propertyBufferSize);
/// @brief Dynamically resolves `RtlMultiByteToUnicodeSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlMultiByteToUnicodeSize, NativeError> ResolveRtlMultiByteToUnicodeSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlMultiByteToUnicodeSize>(s_cache, ModuleNames::NtDll, "RtlMultiByteToUnicodeSize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlMultiByteToUnicodeSize(
    void* outputPointer,
    const void* propertyBuffer,
    std::uint32_t propertyBufferSize) noexcept
{
    const auto fn = ResolveRtlMultiByteToUnicodeSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, propertyBuffer, propertyBufferSize);
}

/// @brief Exported ntdll routine `RtlNormalizeString` (manual-audited, ordinal 1332, RVA 0xBFB50).
/// @param normForm [in,optional] Source type `ULONG`.
/// @param sourceString [in,optional] Source type `PCWSTR`.
/// @param sourceLength [in] Source type `LONG`.
/// @param destinationString [out] Source type `PWSTR`.
/// @param destinationLength [out] Source type `PLONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtGetNlsSectionPtr`
/// @note Win32 callers: `kernelbase!LCMapStringEx`, `kernelbase!NormalizeString`
using TFnRtlNormalizeString = NtStatus(CBNT_NTAPI*)(
    std::uint32_t normForm,
    const wchar_t* sourceString,
    std::int32_t sourceLength,
    wchar_t* destinationString,
    std::int32_t* destinationLength);
/// @brief Dynamically resolves `RtlNormalizeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNormalizeString, NativeError> ResolveRtlNormalizeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNormalizeString>(s_cache, ModuleNames::NtDll, "RtlNormalizeString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlNormalizeString(
    std::uint32_t normForm,
    const wchar_t* sourceString,
    std::int32_t sourceLength,
    wchar_t* destinationString,
    std::int32_t* destinationLength) noexcept
{
    const auto fn = ResolveRtlNormalizeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(normForm, sourceString, sourceLength, destinationString, destinationLength);
}

/// @brief Exported ntdll routine `RtlNtPathNameToDosPathName` (clean-room binary inference, ordinal 1335, RVA 0x3310).
/// @param flags [in,optional] Source type `ULONG`.
/// @param path [in,out,optional] Source type `PVOID`.
/// @param disposition [out,optional] Source type `PULONG`.
/// @param filePart [in,out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlNtPathNameToDosPathName = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    void* path,
    std::uint32_t* disposition,
    void* filePart);
/// @brief Dynamically resolves `RtlNtPathNameToDosPathName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNtPathNameToDosPathName, NativeError> ResolveRtlNtPathNameToDosPathName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNtPathNameToDosPathName>(s_cache, ModuleNames::NtDll, "RtlNtPathNameToDosPathName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlNtPathNameToDosPathName(
    std::uint32_t flags,
    void* path,
    std::uint32_t* disposition,
    void* filePart) noexcept
{
    const auto fn = ResolveRtlNtPathNameToDosPathName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, path, disposition, filePart);
}

/// @brief Exported ntdll routine `RtlOemStringToUnicodeSize` (clean-room binary inference, ordinal 1348, RVA 0xD5B80).
/// @param oemString [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlOemStringToUnicodeSize = NtStatus(CBNT_NTAPI*)(ULongPtr oemString);
/// @brief Dynamically resolves `RtlOemStringToUnicodeSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlOemStringToUnicodeSize, NativeError> ResolveRtlOemStringToUnicodeSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlOemStringToUnicodeSize>(s_cache, ModuleNames::NtDll, "RtlOemStringToUnicodeSize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlOemStringToUnicodeSize(ULongPtr oemString) noexcept
{
    const auto fn = ResolveRtlOemStringToUnicodeSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(oemString);
}

/// @brief Exported ntdll routine `RtlOemStringToUnicodeString` (clean-room binary inference, ordinal 1349, RVA 0xD2750).
/// @param objectPointer [in] Source type `PVOID`.
/// @param newEnvironment [in] Source type `const void*`.
/// @param allocate [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `advapi32!GetFileSecurityA`, `advapi32!SetFileSecurityA`, `kernel32!SetEnvironmentStringsA`
using TFnRtlOemStringToUnicodeString = NtStatus(CBNT_NTAPI*)(void* objectPointer, const void* newEnvironment, ULongPtr allocate);
/// @brief Dynamically resolves `RtlOemStringToUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlOemStringToUnicodeString, NativeError> ResolveRtlOemStringToUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlOemStringToUnicodeString>(s_cache, ModuleNames::NtDll, "RtlOemStringToUnicodeString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlOemStringToUnicodeString(void* objectPointer, const void* newEnvironment, ULongPtr allocate) noexcept
{
    const auto fn = ResolveRtlOemStringToUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, newEnvironment, allocate);
}

/// @brief Exported ntdll routine `RtlOemToUnicodeN` (clean-room binary inference, ordinal 1350, RVA 0xD2900).
/// @param unusedArg1 [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @param unusedArg4 [in] Source type `ULONG_PTR`.
/// @param optionValue [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
using TFnRtlOemToUnicodeN = NtStatus(CBNT_NTAPI*)(
    ULongPtr unusedArg1,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4,
    std::uint32_t optionValue);
/// @brief Dynamically resolves `RtlOemToUnicodeN` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlOemToUnicodeN, NativeError> ResolveRtlOemToUnicodeN() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlOemToUnicodeN>(s_cache, ModuleNames::NtDll, "RtlOemToUnicodeN");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlOemToUnicodeN(
    ULongPtr unusedArg1,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4,
    std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveRtlOemToUnicodeN();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedArg1, unusedArg2, unusedArg3, unusedArg4, optionValue);
}

/// @brief Exported ntdll routine `RtlPrefixString` (clean-room binary inference, ordinal 1359, RVA 0xDA200).
/// @param objectPointer [in] Source type `PVOID`.
/// @param unicodeString [in] Source type `const UNICODE_STRING*`.
/// @param unicodeStringLength [in,optional] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!WaitNamedPipeW`
using TFnRtlPrefixString = NtBoolean(CBNT_NTAPI*)(
    void* objectPointer,
    const void* unicodeString,
    ULongPtr unicodeStringLength);
/// @brief Dynamically resolves `RtlPrefixString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlPrefixString, NativeError> ResolveRtlPrefixString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlPrefixString>(s_cache, ModuleNames::NtDll, "RtlPrefixString");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlPrefixString(
    void* objectPointer,
    const void* unicodeString,
    ULongPtr unicodeStringLength) noexcept
{
    const auto fn = ResolveRtlPrefixString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, unicodeString, unicodeStringLength);
}

/// @brief Exported ntdll routine `RtlPrefixUnicodeString` (clean-room binary inference, ordinal 1360, RVA 0x3590).
/// @param string1 [in,out] Source type `PUNICODE_STRING`.
/// @param string2 [in] Source type `PCUNICODE_STRING`.
/// @param caseInSensitive [in,optional] Source type `BOOLEAN`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetCommPorts`, `ntdll!RtlNtPathNameToDosPathName`
using TFnRtlPrefixUnicodeString = NtBoolean(CBNT_NTAPI*)(
    UnicodeString* string1,
    const UnicodeString* string2,
    NtBoolean caseInSensitive);
/// @brief Dynamically resolves `RtlPrefixUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlPrefixUnicodeString, NativeError> ResolveRtlPrefixUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlPrefixUnicodeString>(s_cache, ModuleNames::NtDll, "RtlPrefixUnicodeString");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlPrefixUnicodeString(
    UnicodeString* string1,
    const UnicodeString* string2,
    NtBoolean caseInSensitive) noexcept
{
    const auto fn = ResolveRtlPrefixUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string1, string2, caseInSensitive);
}

/// @brief Exported ntdll routine `RtlReleasePath` (clean-room binary inference, ordinal 1448, RVA 0xEAEE0).
/// @param path [in] Source type `PCWSTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`, `kernelbase!LoadLibraryExW`, `kernelbase!SearchPathW`
using TFnRtlReleasePath = void(CBNT_NTAPI*)(const wchar_t* path);
/// @brief Dynamically resolves `RtlReleasePath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReleasePath, NativeError> ResolveRtlReleasePath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReleasePath>(s_cache, ModuleNames::NtDll, "RtlReleasePath");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlReleasePath(const wchar_t* path) noexcept
{
    const auto fn = ResolveRtlReleasePath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(path);
    return {};
}

/// @brief Exported ntdll routine `RtlReplaceSystemDirectoryInPath` (clean-room binary inference, ordinal 1463, RVA 0xA48A0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param operationClass [in] Source type `ULONG`.
/// @param operationClass2 [in] Source type `ULONG`.
/// @param string [in] Source type `PCWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlReplaceSystemDirectoryInPath = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    std::uint32_t operationClass,
    std::uint32_t operationClass2,
    const wchar_t* string);
/// @brief Dynamically resolves `RtlReplaceSystemDirectoryInPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReplaceSystemDirectoryInPath, NativeError> ResolveRtlReplaceSystemDirectoryInPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReplaceSystemDirectoryInPath>(s_cache, ModuleNames::NtDll, "RtlReplaceSystemDirectoryInPath");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlReplaceSystemDirectoryInPath(
    void* objectPointer,
    std::uint32_t operationClass,
    std::uint32_t operationClass2,
    const wchar_t* string) noexcept
{
    const auto fn = ResolveRtlReplaceSystemDirectoryInPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, operationClass, operationClass2, string);
}

/// @brief Exported ntdll routine `RtlRunDecodeUnicodeString` (clean-room binary inference, ordinal 1479, RVA 0x10A280).
/// @param unicodeString [in] Source type `ULONG_PTR`.
/// @param inputBytes [in] Source type `const UCHAR*`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlRunDecodeUnicodeString = void(CBNT_NTAPI*)(ULongPtr unicodeString, const std::uint8_t* inputBytes);
/// @brief Dynamically resolves `RtlRunDecodeUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRunDecodeUnicodeString, NativeError> ResolveRtlRunDecodeUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRunDecodeUnicodeString>(s_cache, ModuleNames::NtDll, "RtlRunDecodeUnicodeString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlRunDecodeUnicodeString(ULongPtr unicodeString, const std::uint8_t* inputBytes) noexcept
{
    const auto fn = ResolveRtlRunDecodeUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unicodeString, inputBytes);
    return {};
}

/// @brief Exported ntdll routine `RtlRunEncodeUnicodeString` (clean-room binary inference, ordinal 1480, RVA 0x107F20).
/// @param outputPointer [out] Source type `PVOID`.
/// @param inputBytes [in] Source type `const UCHAR*`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQuerySystemTime`
using TFnRtlRunEncodeUnicodeString = void(CBNT_NTAPI*)(void* outputPointer, const std::uint8_t* inputBytes);
/// @brief Dynamically resolves `RtlRunEncodeUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRunEncodeUnicodeString, NativeError> ResolveRtlRunEncodeUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRunEncodeUnicodeString>(s_cache, ModuleNames::NtDll, "RtlRunEncodeUnicodeString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlRunEncodeUnicodeString(void* outputPointer, const std::uint8_t* inputBytes) noexcept
{
    const auto fn = ResolveRtlRunEncodeUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outputPointer, inputBytes);
    return {};
}

/// @brief Exported ntdll routine `RtlSetEnvironmentStrings` (clean-room binary inference, ordinal 1505, RVA 0x10B470).
/// @param newEnvironment [in] Source type `PVOID`.
/// @param newEnvironment2 [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
/// @note Win32 callers: `kernel32!SetEnvironmentStringsA`, `kernelbase!SetEnvironmentStringsW`
using TFnRtlSetEnvironmentStrings = NtStatus(CBNT_NTAPI*)(void* newEnvironment, void* newEnvironment2);
/// @brief Dynamically resolves `RtlSetEnvironmentStrings` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetEnvironmentStrings, NativeError> ResolveRtlSetEnvironmentStrings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetEnvironmentStrings>(s_cache, ModuleNames::NtDll, "RtlSetEnvironmentStrings");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetEnvironmentStrings(void* newEnvironment, void* newEnvironment2) noexcept
{
    const auto fn = ResolveRtlSetEnvironmentStrings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(newEnvironment, newEnvironment2);
}

/// @brief Exported ntdll routine `RtlSetSearchPathMode` (clean-room binary inference, ordinal 1527, RVA 0xF0F00).
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
/// @note Win32 callers: `kernel32!SetSearchPathMode`
using TFnRtlSetSearchPathMode = NtStatus(CBNT_NTAPI*)(std::uint32_t flags);
/// @brief Dynamically resolves `RtlSetSearchPathMode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetSearchPathMode, NativeError> ResolveRtlSetSearchPathMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetSearchPathMode>(s_cache, ModuleNames::NtDll, "RtlSetSearchPathMode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetSearchPathMode(std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlSetSearchPathMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}

/// @brief Exported ntdll routine `RtlStringFromGUID` (clean-room binary inference, ordinal 1559, RVA 0xF87D0).
/// @param guid [in] Source type `const GUID*`.
/// @param guidString [out] Source type `PUNICODE_STRING`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlStringFromGUID = NtStatus(CBNT_NTAPI*)(const GUID* guid, UnicodeString* guidString);
/// @brief Dynamically resolves `RtlStringFromGUID` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlStringFromGUID, NativeError> ResolveRtlStringFromGUID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlStringFromGUID>(s_cache, ModuleNames::NtDll, "RtlStringFromGUID");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlStringFromGUID(const GUID* guid, UnicodeString* guidString) noexcept
{
    const auto fn = ResolveRtlStringFromGUID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(guid, guidString);
}

/// @brief Exported ntdll routine `RtlStringFromGUIDEx` (clean-room binary inference, ordinal 1560, RVA 0xE6E40).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param allocateGuidString [in,optional] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlStringFromGUIDEx = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2, NtBoolean allocateGuidString);
/// @brief Dynamically resolves `RtlStringFromGUIDEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlStringFromGUIDEx, NativeError> ResolveRtlStringFromGUIDEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlStringFromGUIDEx>(s_cache, ModuleNames::NtDll, "RtlStringFromGUIDEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlStringFromGUIDEx(void* objectPointer, void* objectPointer2, NtBoolean allocateGuidString) noexcept
{
    const auto fn = ResolveRtlStringFromGUIDEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2, allocateGuidString);
}

/// @brief Exported ntdll routine `RtlUTF8StringToUnicodeString` (clean-room binary inference, ordinal 1595, RVA 0xD36D0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param allocate [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlUTF8StringToUnicodeString = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2, ULongPtr allocate);
/// @brief Dynamically resolves `RtlUTF8StringToUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUTF8StringToUnicodeString, NativeError> ResolveRtlUTF8StringToUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUTF8StringToUnicodeString>(s_cache, ModuleNames::NtDll, "RtlUTF8StringToUnicodeString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUTF8StringToUnicodeString(void* objectPointer, void* objectPointer2, ULongPtr allocate) noexcept
{
    const auto fn = ResolveRtlUTF8StringToUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2, allocate);
}

/// @brief Exported ntdll routine `RtlUTF8ToUnicodeN` (clean-room binary inference, ordinal 1596, RVA 0x2CDE0).
/// @param unicodeStringDestination [out,optional] Source type `PWSTR`.
/// @param unicodeStringMaxByteCount [in] Source type `ULONG`.
/// @param unicodeStringActualByteCount [out,optional] Source type `PULONG`.
/// @param uTF8StringSource [in,optional] Source type `const void*`.
/// @param uTF8StringByteCount [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!MultiByteToWideChar`, `ntdll!RtlAnsiStringToUnicodeString`
using TFnRtlUTF8ToUnicodeN = NtStatus(CBNT_NTAPI*)(
    wchar_t* unicodeStringDestination,
    std::uint32_t unicodeStringMaxByteCount,
    std::uint32_t* unicodeStringActualByteCount,
    const void* uTF8StringSource,
    std::uint32_t uTF8StringByteCount);
/// @brief Dynamically resolves `RtlUTF8ToUnicodeN` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUTF8ToUnicodeN, NativeError> ResolveRtlUTF8ToUnicodeN() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUTF8ToUnicodeN>(s_cache, ModuleNames::NtDll, "RtlUTF8ToUnicodeN");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUTF8ToUnicodeN(
    wchar_t* unicodeStringDestination,
    std::uint32_t unicodeStringMaxByteCount,
    std::uint32_t* unicodeStringActualByteCount,
    const void* uTF8StringSource,
    std::uint32_t uTF8StringByteCount) noexcept
{
    const auto fn = ResolveRtlUTF8ToUnicodeN();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeStringDestination, unicodeStringMaxByteCount, unicodeStringActualByteCount, uTF8StringSource, uTF8StringByteCount);
}

/// @brief Exported ntdll routine `RtlUnicodeStringToAnsiSize` (clean-room binary inference, ordinal 1601, RVA 0xA52C0).
/// @param unicodeString [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlUnicodeStringToAnsiSize = NtStatus(CBNT_NTAPI*)(ULongPtr unicodeString);
/// @brief Dynamically resolves `RtlUnicodeStringToAnsiSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnicodeStringToAnsiSize, NativeError> ResolveRtlUnicodeStringToAnsiSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnicodeStringToAnsiSize>(s_cache, ModuleNames::NtDll, "RtlUnicodeStringToAnsiSize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnicodeStringToAnsiSize(ULongPtr unicodeString) noexcept
{
    const auto fn = ResolveRtlUnicodeStringToAnsiSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString);
}

/// @brief Exported ntdll routine `RtlUnicodeStringToAnsiString` (SDK-verified, ordinal 1602, RVA 0xA61D0).
/// @param destinationString [in] Source type `PANSI_STRING`.
/// @param sourceString [in] Source type `PCUNICODE_STRING`.
/// @param allocateDestinationString [in] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Win32 callers: `cryptsp!CryptAcquireContextW`, `cryptsp!CryptSetProviderExW`, `cryptsp!CryptSetProviderW`, `kernel32!BuildCommDCBAndTimeoutsW`, `kernel32!BuildCommDCBW`, `kernel32!GetExpandedNameW`
using TFnRtlUnicodeStringToAnsiString = NtStatus(CBNT_NTAPI*)(
    AnsiString* destinationString,
    const UnicodeString* sourceString,
    NtBoolean allocateDestinationString);
/// @brief Dynamically resolves `RtlUnicodeStringToAnsiString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnicodeStringToAnsiString, NativeError> ResolveRtlUnicodeStringToAnsiString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnicodeStringToAnsiString>(s_cache, ModuleNames::NtDll, "RtlUnicodeStringToAnsiString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnicodeStringToAnsiString(
    AnsiString* destinationString,
    const UnicodeString* sourceString,
    NtBoolean allocateDestinationString) noexcept
{
    const auto fn = ResolveRtlUnicodeStringToAnsiString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destinationString, sourceString, allocateDestinationString);
}

/// @brief Exported ntdll routine `RtlUnicodeStringToCountedOemString` (clean-room binary inference, ordinal 1603, RVA 0x141980).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param allocate [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnRtlUnicodeStringToCountedOemString = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2, ULongPtr allocate);
/// @brief Dynamically resolves `RtlUnicodeStringToCountedOemString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnicodeStringToCountedOemString, NativeError> ResolveRtlUnicodeStringToCountedOemString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnicodeStringToCountedOemString>(s_cache, ModuleNames::NtDll, "RtlUnicodeStringToCountedOemString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnicodeStringToCountedOemString(void* objectPointer, void* objectPointer2, ULongPtr allocate) noexcept
{
    const auto fn = ResolveRtlUnicodeStringToCountedOemString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2, allocate);
}

/// @brief Exported ntdll routine `RtlUnicodeStringToInteger` (clean-room binary inference, ordinal 1604, RVA 0xA0BF0).
/// @param string [in] Source type `PCUNICODE_STRING`.
/// @param base [in,optional] Source type `ULONG`.
/// @param outputPointer [out] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!BaseDllMapResourceIdW`, `kernelbase!Internal_EnumLanguageGroupLocales`, `kernelbase!MultiByteToWideChar`, `kernelbase!SetCalendarInfoW`, `kernelbase!WideCharToMultiByte`
using TFnRtlUnicodeStringToInteger = NtStatus(CBNT_NTAPI*)(
    const UnicodeString* string,
    std::uint32_t base,
    std::uint32_t* outputPointer);
/// @brief Dynamically resolves `RtlUnicodeStringToInteger` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnicodeStringToInteger, NativeError> ResolveRtlUnicodeStringToInteger() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnicodeStringToInteger>(s_cache, ModuleNames::NtDll, "RtlUnicodeStringToInteger");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnicodeStringToInteger(
    const UnicodeString* string,
    std::uint32_t base,
    std::uint32_t* outputPointer) noexcept
{
    const auto fn = ResolveRtlUnicodeStringToInteger();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, base, outputPointer);
}

/// @brief Exported ntdll routine `RtlUnicodeStringToOemSize` (clean-room binary inference, ordinal 1605, RVA 0xA52C0).
/// @param unicodeString [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlUnicodeStringToOemSize = NtStatus(CBNT_NTAPI*)(ULongPtr unicodeString);
/// @brief Dynamically resolves `RtlUnicodeStringToOemSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnicodeStringToOemSize, NativeError> ResolveRtlUnicodeStringToOemSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnicodeStringToOemSize>(s_cache, ModuleNames::NtDll, "RtlUnicodeStringToOemSize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnicodeStringToOemSize(ULongPtr unicodeString) noexcept
{
    const auto fn = ResolveRtlUnicodeStringToOemSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString);
}

/// @brief Exported ntdll routine `RtlUnicodeStringToOemString` (SDK-verified, ordinal 1606, RVA 0xF6940).
/// @param destinationString [in] Source type `PVOID`.
/// @param sourceString [in] Source type `PCUNICODE_STRING`.
/// @param allocateDestinationString [in] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!BasepNotifyTrackingService`
using TFnRtlUnicodeStringToOemString = NtStatus(CBNT_NTAPI*)(
    void* destinationString,
    const UnicodeString* sourceString,
    NtBoolean allocateDestinationString);
/// @brief Dynamically resolves `RtlUnicodeStringToOemString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnicodeStringToOemString, NativeError> ResolveRtlUnicodeStringToOemString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnicodeStringToOemString>(s_cache, ModuleNames::NtDll, "RtlUnicodeStringToOemString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnicodeStringToOemString(
    void* destinationString,
    const UnicodeString* sourceString,
    NtBoolean allocateDestinationString) noexcept
{
    const auto fn = ResolveRtlUnicodeStringToOemString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destinationString, sourceString, allocateDestinationString);
}

/// @brief Exported ntdll routine `RtlUnicodeStringToUTF8String` (clean-room binary inference, ordinal 1607, RVA 0x14DE20).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param allocate [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlUnicodeStringToUTF8String = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2, ULongPtr allocate);
/// @brief Dynamically resolves `RtlUnicodeStringToUTF8String` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnicodeStringToUTF8String, NativeError> ResolveRtlUnicodeStringToUTF8String() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnicodeStringToUTF8String>(s_cache, ModuleNames::NtDll, "RtlUnicodeStringToUTF8String");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnicodeStringToUTF8String(void* objectPointer, void* objectPointer2, ULongPtr allocate) noexcept
{
    const auto fn = ResolveRtlUnicodeStringToUTF8String();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2, allocate);
}

/// @brief Exported ntdll routine `RtlUnicodeToCustomCPN` (clean-room binary inference, ordinal 1608, RVA 0xA6990).
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param parameter [in,optional] Source type `ULONG_PTR`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @param inputBuffer [in] Source type `const ULONG*`.
/// @param inputBufferLength [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Win32 callers: `ntdll!RtlUnicodeStringToOemString`
using TFnRtlUnicodeToCustomCPN = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    void* outputPointer,
    ULongPtr parameter,
    void* outputPointer2,
    const std::uint32_t* inputBuffer,
    ULongPtr inputBufferLength);
/// @brief Dynamically resolves `RtlUnicodeToCustomCPN` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnicodeToCustomCPN, NativeError> ResolveRtlUnicodeToCustomCPN() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnicodeToCustomCPN>(s_cache, ModuleNames::NtDll, "RtlUnicodeToCustomCPN");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnicodeToCustomCPN(
    void* objectPointer,
    void* outputPointer,
    ULongPtr parameter,
    void* outputPointer2,
    const std::uint32_t* inputBuffer,
    ULongPtr inputBufferLength) noexcept
{
    const auto fn = ResolveRtlUnicodeToCustomCPN();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, outputPointer, parameter, outputPointer2, inputBuffer, inputBufferLength);
}

/// @brief Exported ntdll routine `RtlUnicodeToMultiByteN` (clean-room binary inference, ordinal 1609, RVA 0xA6EC0).
/// @param str [out] Source type `PSTR`.
/// @param length [in,optional] Source type `ULONG`.
/// @param length2 [out,optional] Source type `PVOID`.
/// @param str2 [in] Source type `PSTR`.
/// @param str2Length [in,optional] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Win32 callers: `gdi32full!GetLogColorSpaceA`, `gdi32full!GetObjectA`, `kernelbase!CharLowerA`, `kernelbase!CharLowerBuffA`, `kernelbase!CharUpperA`, `kernelbase!CharUpperBuffA`
using TFnRtlUnicodeToMultiByteN = NtStatus(CBNT_NTAPI*)(
    char* str,
    std::uint32_t length,
    void* length2,
    char* str2,
    std::uint32_t str2Length);
/// @brief Dynamically resolves `RtlUnicodeToMultiByteN` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnicodeToMultiByteN, NativeError> ResolveRtlUnicodeToMultiByteN() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnicodeToMultiByteN>(s_cache, ModuleNames::NtDll, "RtlUnicodeToMultiByteN");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnicodeToMultiByteN(
    char* str,
    std::uint32_t length,
    void* length2,
    char* str2,
    std::uint32_t str2Length) noexcept
{
    const auto fn = ResolveRtlUnicodeToMultiByteN();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(str, length, length2, str2, str2Length);
}

/// @brief Exported ntdll routine `RtlUnicodeToMultiByteSize` (SDK-verified, ordinal 1610, RVA 0xA6510).
/// @param bytesInMultiByteString [out] Source type `PULONG`.
/// @param unicodeString [in] Source type `PVOID`.
/// @param bytesInUnicodeString [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Win32 callers: `gdi32full!GetTextFaceA`, `kernelbase!GetCurrentDirectoryA`, `kernelbase!GetFullPathNameA`, `kernelbase!GetSystemDirectoryA`, `kernelbase!GetSystemWindowsDirectoryA`, `kernelbase!RegQueryValueExA`
using TFnRtlUnicodeToMultiByteSize = NtStatus(CBNT_NTAPI*)(
    std::uint32_t* bytesInMultiByteString,
    void* unicodeString,
    std::uint32_t bytesInUnicodeString);
/// @brief Dynamically resolves `RtlUnicodeToMultiByteSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnicodeToMultiByteSize, NativeError> ResolveRtlUnicodeToMultiByteSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnicodeToMultiByteSize>(s_cache, ModuleNames::NtDll, "RtlUnicodeToMultiByteSize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnicodeToMultiByteSize(
    std::uint32_t* bytesInMultiByteString,
    void* unicodeString,
    std::uint32_t bytesInUnicodeString) noexcept
{
    const auto fn = ResolveRtlUnicodeToMultiByteSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bytesInMultiByteString, unicodeString, bytesInUnicodeString);
}

/// @brief Exported ntdll routine `RtlUnicodeToOemN` (clean-room binary inference, ordinal 1611, RVA 0xFC460).
/// @param dataDescSmb [in] Source type `PVOID`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @param unusedArg4 [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
using TFnRtlUnicodeToOemN = NtStatus(CBNT_NTAPI*)(
    void* dataDescSmb,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4,
    ULongPtr parameter);
/// @brief Dynamically resolves `RtlUnicodeToOemN` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnicodeToOemN, NativeError> ResolveRtlUnicodeToOemN() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnicodeToOemN>(s_cache, ModuleNames::NtDll, "RtlUnicodeToOemN");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnicodeToOemN(
    void* dataDescSmb,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlUnicodeToOemN();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dataDescSmb, unusedArg2, unusedArg3, unusedArg4, parameter);
}

/// @brief Exported ntdll routine `RtlUnicodeToUTF8N` (clean-room binary inference, ordinal 1612, RVA 0xA6AF0).
/// @param uTF8StringDestination [out,optional] Source type `PCHAR`.
/// @param uTF8StringMaxByteCount [in] Source type `ULONG`.
/// @param uTF8StringActualByteCount [out,optional] Source type `PULONG`.
/// @param unicodeStringSource [in,optional] Source type `PCWSTR`.
/// @param unicodeStringByteCount [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!WideCharToMultiByte`, `ntdll!RtlUnicodeStringToAnsiString`, `ntdll!RtlUnicodeToMultiByteSize`
using TFnRtlUnicodeToUTF8N = NtStatus(CBNT_NTAPI*)(
    char* uTF8StringDestination,
    std::uint32_t uTF8StringMaxByteCount,
    std::uint32_t* uTF8StringActualByteCount,
    const wchar_t* unicodeStringSource,
    std::uint32_t unicodeStringByteCount);
/// @brief Dynamically resolves `RtlUnicodeToUTF8N` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnicodeToUTF8N, NativeError> ResolveRtlUnicodeToUTF8N() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnicodeToUTF8N>(s_cache, ModuleNames::NtDll, "RtlUnicodeToUTF8N");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnicodeToUTF8N(
    char* uTF8StringDestination,
    std::uint32_t uTF8StringMaxByteCount,
    std::uint32_t* uTF8StringActualByteCount,
    const wchar_t* unicodeStringSource,
    std::uint32_t unicodeStringByteCount) noexcept
{
    const auto fn = ResolveRtlUnicodeToUTF8N();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uTF8StringDestination, uTF8StringMaxByteCount, uTF8StringActualByteCount, unicodeStringSource, unicodeStringByteCount);
}

/// @brief Exported ntdll routine `RtlUpcaseUnicodeChar` (PDB-IPI-verified, ordinal 1628, RVA 0xD1930).
/// @param character [in] Source type `WCHAR`.
/// @return `wchar_t`.
/// @note Win32 callers: `kernelbase!BaseDllMapResourceIdW`, `kernelbase!DefineDosDeviceW`, `kernelbase!GetDriveTypeW`, `ntdll!towupper`
using TFnRtlUpcaseUnicodeChar = wchar_t(CBNT_NTAPI*)(wchar_t character);
/// @brief Dynamically resolves `RtlUpcaseUnicodeChar` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUpcaseUnicodeChar, NativeError> ResolveRtlUpcaseUnicodeChar() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUpcaseUnicodeChar>(s_cache, ModuleNames::NtDll, "RtlUpcaseUnicodeChar");
}
[[nodiscard]] inline std::expected<wchar_t, NativeError> InvokeRtlUpcaseUnicodeChar(wchar_t character) noexcept
{
    const auto fn = ResolveRtlUpcaseUnicodeChar();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(character);
}

/// @brief Exported ntdll routine `RtlUpcaseUnicodeString` (clean-room binary inference, ordinal 1629, RVA 0xD0F00).
/// @param unicodeString [in,out] Source type `PUNICODE_STRING`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param allocateDestinationString [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `cfgmgr32!CM_Get_Child`, `cfgmgr32!CM_Get_Parent`, `cfgmgr32!CM_Get_Sibling`, `cfgmgr32!CM_Locate_DevNodeW`
using TFnRtlUpcaseUnicodeString = NtStatus(CBNT_NTAPI*)(
    UnicodeString* unicodeString,
    void* objectPointer,
    ULongPtr allocateDestinationString);
/// @brief Dynamically resolves `RtlUpcaseUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUpcaseUnicodeString, NativeError> ResolveRtlUpcaseUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUpcaseUnicodeString>(s_cache, ModuleNames::NtDll, "RtlUpcaseUnicodeString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUpcaseUnicodeString(
    UnicodeString* unicodeString,
    void* objectPointer,
    ULongPtr allocateDestinationString) noexcept
{
    const auto fn = ResolveRtlUpcaseUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString, objectPointer, allocateDestinationString);
}

/// @brief Exported ntdll routine `RtlUpcaseUnicodeStringToAnsiString` (clean-room binary inference, ordinal 1630, RVA 0x141A90).
/// @param unicodeString [in,out] Source type `PUNICODE_STRING`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param allocateDestinationString [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnRtlUpcaseUnicodeStringToAnsiString = NtStatus(CBNT_NTAPI*)(
    UnicodeString* unicodeString,
    void* objectPointer,
    ULongPtr allocateDestinationString);
/// @brief Dynamically resolves `RtlUpcaseUnicodeStringToAnsiString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUpcaseUnicodeStringToAnsiString, NativeError> ResolveRtlUpcaseUnicodeStringToAnsiString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUpcaseUnicodeStringToAnsiString>(s_cache, ModuleNames::NtDll, "RtlUpcaseUnicodeStringToAnsiString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUpcaseUnicodeStringToAnsiString(
    UnicodeString* unicodeString,
    void* objectPointer,
    ULongPtr allocateDestinationString) noexcept
{
    const auto fn = ResolveRtlUpcaseUnicodeStringToAnsiString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString, objectPointer, allocateDestinationString);
}

/// @brief Exported ntdll routine `RtlUpcaseUnicodeStringToCountedOemString` (clean-room binary inference, ordinal 1631, RVA 0x141B80).
/// @param unicodeString [in,out] Source type `PUNICODE_STRING`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param allocateDestinationString [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `ntdll!RtlIsNameLegalDOS8Dot3`
using TFnRtlUpcaseUnicodeStringToCountedOemString = NtStatus(CBNT_NTAPI*)(
    UnicodeString* unicodeString,
    void* objectPointer,
    ULongPtr allocateDestinationString);
/// @brief Dynamically resolves `RtlUpcaseUnicodeStringToCountedOemString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUpcaseUnicodeStringToCountedOemString, NativeError> ResolveRtlUpcaseUnicodeStringToCountedOemString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUpcaseUnicodeStringToCountedOemString>(s_cache, ModuleNames::NtDll, "RtlUpcaseUnicodeStringToCountedOemString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUpcaseUnicodeStringToCountedOemString(
    UnicodeString* unicodeString,
    void* objectPointer,
    ULongPtr allocateDestinationString) noexcept
{
    const auto fn = ResolveRtlUpcaseUnicodeStringToCountedOemString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString, objectPointer, allocateDestinationString);
}

/// @brief Exported ntdll routine `RtlUpcaseUnicodeStringToOemString` (clean-room binary inference, ordinal 1632, RVA 0xD2970).
/// @param unicodeString [in,out] Source type `PUNICODE_STRING`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param allocateDestinationString [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnRtlUpcaseUnicodeStringToOemString = NtStatus(CBNT_NTAPI*)(
    UnicodeString* unicodeString,
    void* objectPointer,
    ULongPtr allocateDestinationString);
/// @brief Dynamically resolves `RtlUpcaseUnicodeStringToOemString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUpcaseUnicodeStringToOemString, NativeError> ResolveRtlUpcaseUnicodeStringToOemString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUpcaseUnicodeStringToOemString>(s_cache, ModuleNames::NtDll, "RtlUpcaseUnicodeStringToOemString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUpcaseUnicodeStringToOemString(
    UnicodeString* unicodeString,
    void* objectPointer,
    ULongPtr allocateDestinationString) noexcept
{
    const auto fn = ResolveRtlUpcaseUnicodeStringToOemString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString, objectPointer, allocateDestinationString);
}

/// @brief Exported ntdll routine `RtlUpcaseUnicodeToCustomCPN` (clean-room binary inference, ordinal 1633, RVA 0x13DB30).
/// @param objectPointer [in] Source type `PVOID`.
/// @param optionValue [in] Source type `ULONG`.
/// @param maxBytesInCustomCodePageString [in,optional] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param unicodeString [in] Source type `ULONG_PTR`.
/// @param bytesInUnicodeString [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
using TFnRtlUpcaseUnicodeToCustomCPN = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    std::uint32_t optionValue,
    ULongPtr maxBytesInCustomCodePageString,
    void* outputPointer,
    ULongPtr unicodeString,
    ULongPtr bytesInUnicodeString);
/// @brief Dynamically resolves `RtlUpcaseUnicodeToCustomCPN` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUpcaseUnicodeToCustomCPN, NativeError> ResolveRtlUpcaseUnicodeToCustomCPN() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUpcaseUnicodeToCustomCPN>(s_cache, ModuleNames::NtDll, "RtlUpcaseUnicodeToCustomCPN");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUpcaseUnicodeToCustomCPN(
    void* objectPointer,
    std::uint32_t optionValue,
    ULongPtr maxBytesInCustomCodePageString,
    void* outputPointer,
    ULongPtr unicodeString,
    ULongPtr bytesInUnicodeString) noexcept
{
    const auto fn = ResolveRtlUpcaseUnicodeToCustomCPN();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, optionValue, maxBytesInCustomCodePageString, outputPointer, unicodeString, bytesInUnicodeString);
}

/// @brief Exported ntdll routine `RtlUpcaseUnicodeToMultiByteN` (clean-room binary inference, ordinal 1634, RVA 0xA65D0).
/// @param outputPointer [out] Source type `PVOID`.
/// @param maxBytesInMultiByteString [in,optional] Source type `ULONG_PTR`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @param inputBuffer [in] Source type `PVOID`.
/// @param bytesInUnicodeString [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Win32 callers: `ntdll!toupper`
using TFnRtlUpcaseUnicodeToMultiByteN = NtStatus(CBNT_NTAPI*)(
    void* outputPointer,
    ULongPtr maxBytesInMultiByteString,
    void* outputPointer2,
    void* inputBuffer,
    ULongPtr bytesInUnicodeString);
/// @brief Dynamically resolves `RtlUpcaseUnicodeToMultiByteN` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUpcaseUnicodeToMultiByteN, NativeError> ResolveRtlUpcaseUnicodeToMultiByteN() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUpcaseUnicodeToMultiByteN>(s_cache, ModuleNames::NtDll, "RtlUpcaseUnicodeToMultiByteN");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUpcaseUnicodeToMultiByteN(
    void* outputPointer,
    ULongPtr maxBytesInMultiByteString,
    void* outputPointer2,
    void* inputBuffer,
    ULongPtr bytesInUnicodeString) noexcept
{
    const auto fn = ResolveRtlUpcaseUnicodeToMultiByteN();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, maxBytesInMultiByteString, outputPointer2, inputBuffer, bytesInUnicodeString);
}

/// @brief Exported ntdll routine `RtlUpcaseUnicodeToOemN` (clean-room binary inference, ordinal 1635, RVA 0xD2A80).
/// @param oemString [in] Source type `ULONG_PTR`.
/// @param maxBytesInOemString [in] Source type `ULONG_PTR`.
/// @param bytesInOemString [in] Source type `ULONG_PTR`.
/// @param unicodeString [in] Source type `ULONG_PTR`.
/// @param bytesInUnicodeString [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Win32 callers: `ntdll!RtlUpcaseUnicodeStringToCountedOemString`
using TFnRtlUpcaseUnicodeToOemN = NtStatus(CBNT_NTAPI*)(
    ULongPtr oemString,
    ULongPtr maxBytesInOemString,
    ULongPtr bytesInOemString,
    ULongPtr unicodeString,
    ULongPtr bytesInUnicodeString);
/// @brief Dynamically resolves `RtlUpcaseUnicodeToOemN` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUpcaseUnicodeToOemN, NativeError> ResolveRtlUpcaseUnicodeToOemN() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUpcaseUnicodeToOemN>(s_cache, ModuleNames::NtDll, "RtlUpcaseUnicodeToOemN");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUpcaseUnicodeToOemN(
    ULongPtr oemString,
    ULongPtr maxBytesInOemString,
    ULongPtr bytesInOemString,
    ULongPtr unicodeString,
    ULongPtr bytesInUnicodeString) noexcept
{
    const auto fn = ResolveRtlUpcaseUnicodeToOemN();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(oemString, maxBytesInOemString, bytesInOemString, unicodeString, bytesInUnicodeString);
}

/// @brief Exported ntdll routine `RtlUpperChar` (clean-room binary inference, ordinal 1639, RVA 0x16A40).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlUpperChar = NtStatus(CBNT_NTAPI*)(ULongPtr unusedParam1);
/// @brief Dynamically resolves `RtlUpperChar` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUpperChar, NativeError> ResolveRtlUpperChar() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUpperChar>(s_cache, ModuleNames::NtDll, "RtlUpperChar");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUpperChar(ULongPtr unusedParam1) noexcept
{
    const auto fn = ResolveRtlUpperChar();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1);
}

/// @brief Exported ntdll routine `RtlUpperString` (clean-room binary inference, ordinal 1640, RVA 0x141D80).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlUpperString = void(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlUpperString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUpperString, NativeError> ResolveRtlUpperString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUpperString>(s_cache, ModuleNames::NtDll, "RtlUpperString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlUpperString(void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlUpperString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer, objectPointer2);
    return {};
}

/// @brief Exported ntdll routine `RtlValidateUnicodeString` (clean-room binary inference, ordinal 1651, RVA 0xD9AD0).
/// @param unicodeString [in,out,optional] Source type `PUNICODE_STRING`.
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlValidateUnicodeString = NtBoolean(CBNT_NTAPI*)(UnicodeString* unicodeString, void* objectPointer);
/// @brief Dynamically resolves `RtlValidateUnicodeString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlValidateUnicodeString, NativeError> ResolveRtlValidateUnicodeString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlValidateUnicodeString>(s_cache, ModuleNames::NtDll, "RtlValidateUnicodeString");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlValidateUnicodeString(UnicodeString* unicodeString, void* objectPointer) noexcept
{
    const auto fn = ResolveRtlValidateUnicodeString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString, objectPointer);
}

/// @brief Exported ntdll routine `RtlxAnsiStringToUnicodeSize` (clean-room binary inference, ordinal 1748, RVA 0xD5B80).
/// @param ansiString [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!CreateProcessInternalA`, `sechost!CredpConvertOneCredentialSize`
using TFnRtlxAnsiStringToUnicodeSize = NtStatus(CBNT_NTAPI*)(ULongPtr ansiString);
/// @brief Dynamically resolves `RtlxAnsiStringToUnicodeSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlxAnsiStringToUnicodeSize, NativeError> ResolveRtlxAnsiStringToUnicodeSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlxAnsiStringToUnicodeSize>(s_cache, ModuleNames::NtDll, "RtlxAnsiStringToUnicodeSize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlxAnsiStringToUnicodeSize(ULongPtr ansiString) noexcept
{
    const auto fn = ResolveRtlxAnsiStringToUnicodeSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ansiString);
}

/// @brief Exported ntdll routine `RtlxOemStringToUnicodeSize` (clean-room binary inference, ordinal 1749, RVA 0xD5B80).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlxOemStringToUnicodeSize = NtStatus(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlxOemStringToUnicodeSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlxOemStringToUnicodeSize, NativeError> ResolveRtlxOemStringToUnicodeSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlxOemStringToUnicodeSize>(s_cache, ModuleNames::NtDll, "RtlxOemStringToUnicodeSize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlxOemStringToUnicodeSize(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlxOemStringToUnicodeSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `RtlxUnicodeStringToAnsiSize` (clean-room binary inference, ordinal 1750, RVA 0xA52C0).
/// @param entryCount [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!ExpandEnvironmentStringsA`, `kernelbase!GetEnvironmentVariableA`, `logoncli!DsAddressToSiteNamesA`, `logoncli!DsAddressToSiteNamesExA`, `sechost!CredpConvertOneCredentialSize`
using TFnRtlxUnicodeStringToAnsiSize = NtStatus(CBNT_NTAPI*)(std::uint32_t entryCount);
/// @brief Dynamically resolves `RtlxUnicodeStringToAnsiSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlxUnicodeStringToAnsiSize, NativeError> ResolveRtlxUnicodeStringToAnsiSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlxUnicodeStringToAnsiSize>(s_cache, ModuleNames::NtDll, "RtlxUnicodeStringToAnsiSize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlxUnicodeStringToAnsiSize(std::uint32_t entryCount) noexcept
{
    const auto fn = ResolveRtlxUnicodeStringToAnsiSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(entryCount);
}

/// @brief Exported ntdll routine `RtlxUnicodeStringToOemSize` (clean-room binary inference, ordinal 1751, RVA 0xA52C0).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlxUnicodeStringToOemSize = NtStatus(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlxUnicodeStringToOemSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlxUnicodeStringToOemSize, NativeError> ResolveRtlxUnicodeStringToOemSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlxUnicodeStringToOemSize>(s_cache, ModuleNames::NtDll, "RtlxUnicodeStringToOemSize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlxUnicodeStringToOemSize(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlxUnicodeStringToOemSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

} // namespace CbNt::Native
