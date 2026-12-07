#pragma once

/// @file NtCsr.h
/// @brief ntdll Client/Server Runtime Subsystem (Csr*) LPC communication exports.
/// @note Contains 13 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Exported ntdll routine `CsrAllocateCaptureBuffer` (clean-room binary inference, ordinal 31, RVA 0x69F80).
/// @param size [in] Source type `SIZE_T`.
/// @param size2 [in] Source type `SIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
/// @note Win32 callers: `kernel32!BaseDllReadWriteIniFile`, `kernelbase!CompareStringA`, `kernelbase!CompareStringW`, `kernelbase!GetLocaleInfoHelper`, `kernelbase!GetStringTypeExW`, `kernelbase!GetUserOverrideString`
using TFnCsrAllocateCaptureBuffer = NtStatus(CBNT_NTAPI*)(SizeT size, SizeT size2);
/// @brief Dynamically resolves `CsrAllocateCaptureBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnCsrAllocateCaptureBuffer, NativeError> ResolveCsrAllocateCaptureBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnCsrAllocateCaptureBuffer>(s_cache, ModuleNames::NtDll, "CsrAllocateCaptureBuffer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeCsrAllocateCaptureBuffer(SizeT size, SizeT size2) noexcept
{
    const auto fn = ResolveCsrAllocateCaptureBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(size, size2);
}

/// @brief Exported ntdll routine `CsrAllocateMessagePointer` (clean-room binary inference, ordinal 32, RVA 0x6A250).
/// @param captureBuffer [in] Source type `ULONG_PTR`.
/// @param messageLength [in] Source type `ULONG_PTR`.
/// @param capturedData [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `user32!RecordShutdownReason`
using TFnCsrAllocateMessagePointer = void(CBNT_NTAPI*)(ULongPtr captureBuffer, ULongPtr messageLength, ULongPtr capturedData);
/// @brief Dynamically resolves `CsrAllocateMessagePointer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnCsrAllocateMessagePointer, NativeError> ResolveCsrAllocateMessagePointer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnCsrAllocateMessagePointer>(s_cache, ModuleNames::NtDll, "CsrAllocateMessagePointer");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeCsrAllocateMessagePointer(ULongPtr captureBuffer, ULongPtr messageLength, ULongPtr capturedData) noexcept
{
    const auto fn = ResolveCsrAllocateMessagePointer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(captureBuffer, messageLength, capturedData);
    return {};
}

/// @brief Exported ntdll routine `CsrCaptureMessageBuffer` (clean-room binary inference, ordinal 33, RVA 0x6A510).
/// @param captureBuffer [in] Source type `ULONG_PTR`.
/// @param source [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @param capturedBuffer [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!CompareStringA`, `kernelbase!CompareStringW`, `kernelbase!GetLocaleInfoHelper`, `kernelbase!GetStringTypeExW`, `kernelbase!GetUserOverrideString`, `kernelbase!InternalLcidToName`
using TFnCsrCaptureMessageBuffer = void(CBNT_NTAPI*)(
    ULongPtr captureBuffer,
    const void* source,
    SizeT length,
    ULongPtr capturedBuffer);
/// @brief Dynamically resolves `CsrCaptureMessageBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnCsrCaptureMessageBuffer, NativeError> ResolveCsrCaptureMessageBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnCsrCaptureMessageBuffer>(s_cache, ModuleNames::NtDll, "CsrCaptureMessageBuffer");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeCsrCaptureMessageBuffer(
    ULongPtr captureBuffer,
    const void* source,
    SizeT length,
    ULongPtr capturedBuffer) noexcept
{
    const auto fn = ResolveCsrCaptureMessageBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(captureBuffer, source, length, capturedBuffer);
    return {};
}

/// @brief Exported ntdll routine `CsrCaptureMessageMultiUnicodeStringsInPlace` (clean-room binary inference, ordinal 34, RVA 0x69D10).
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param size [in] Source type `SIZE_T`.
/// @param messageStrings [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnCsrCaptureMessageMultiUnicodeStringsInPlace = NtStatus(CBNT_NTAPI*)(void* outputPointer, SizeT size, ULongPtr messageStrings);
/// @brief Dynamically resolves `CsrCaptureMessageMultiUnicodeStringsInPlace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnCsrCaptureMessageMultiUnicodeStringsInPlace, NativeError> ResolveCsrCaptureMessageMultiUnicodeStringsInPlace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnCsrCaptureMessageMultiUnicodeStringsInPlace>(s_cache, ModuleNames::NtDll, "CsrCaptureMessageMultiUnicodeStringsInPlace");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeCsrCaptureMessageMultiUnicodeStringsInPlace(void* outputPointer, SizeT size, ULongPtr messageStrings) noexcept
{
    const auto fn = ResolveCsrCaptureMessageMultiUnicodeStringsInPlace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, size, messageStrings);
}

/// @brief Exported ntdll routine `CsrCaptureMessageString` (clean-room binary inference, ordinal 35, RVA 0x69E40).
/// @param objectPointer [in] Source type `PVOID`.
/// @param source [in,optional] Source type `const void*`.
/// @param length [in,optional] Source type `ULONG_PTR`.
/// @param length2 [in,optional] Source type `SIZE_T`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!BaseDllReadWriteIniFile`
using TFnCsrCaptureMessageString = void(CBNT_NTAPI*)(
    void* objectPointer,
    const void* source,
    ULongPtr length,
    SizeT length2,
    void* objectPointer2);
/// @brief Dynamically resolves `CsrCaptureMessageString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnCsrCaptureMessageString, NativeError> ResolveCsrCaptureMessageString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnCsrCaptureMessageString>(s_cache, ModuleNames::NtDll, "CsrCaptureMessageString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeCsrCaptureMessageString(
    void* objectPointer,
    const void* source,
    ULongPtr length,
    SizeT length2,
    void* objectPointer2) noexcept
{
    const auto fn = ResolveCsrCaptureMessageString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer, source, length, length2, objectPointer2);
    return {};
}

/// @brief Exported ntdll routine `CsrCaptureTimeout` (clean-room binary inference, ordinal 36, RVA 0x137CD0).
/// @param milliseconds [in] Source type `ULONG_PTR`.
/// @param timeout [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnCsrCaptureTimeout = void(CBNT_NTAPI*)(ULongPtr milliseconds, ULongPtr timeout);
/// @brief Dynamically resolves `CsrCaptureTimeout` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnCsrCaptureTimeout, NativeError> ResolveCsrCaptureTimeout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnCsrCaptureTimeout>(s_cache, ModuleNames::NtDll, "CsrCaptureTimeout");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeCsrCaptureTimeout(ULongPtr milliseconds, ULongPtr timeout) noexcept
{
    const auto fn = ResolveCsrCaptureTimeout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(milliseconds, timeout);
    return {};
}

/// @brief Exported ntdll routine `CsrClientCallServer` (clean-room binary inference, ordinal 37, RVA 0x6A080).
/// @param portMessage [in,out,optional] Source type `PVOID`.
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlpcSendWaitReceivePort`
/// @note Win32 callers: `kernel32!BaseDllReadWriteIniFile`, `kernelbase!CompareStringA`, `kernelbase!CompareStringW`, `kernelbase!CreateProcessInternalW`, `kernelbase!GetLocaleInfoHelper`, `kernelbase!GetProcessShutdownParameters`
using TFnCsrClientCallServer = NtStatus(CBNT_NTAPI*)(
    void* portMessage,
    void* objectPointer,
    void* destination,
    std::uint32_t flags);
/// @brief Dynamically resolves `CsrClientCallServer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnCsrClientCallServer, NativeError> ResolveCsrClientCallServer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnCsrClientCallServer>(s_cache, ModuleNames::NtDll, "CsrClientCallServer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeCsrClientCallServer(
    void* portMessage,
    void* objectPointer,
    void* destination,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveCsrClientCallServer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portMessage, objectPointer, destination, flags);
}

/// @brief Exported ntdll routine `CsrClientConnectToServer` (clean-room binary inference, ordinal 38, RVA 0x69A50).
/// @param source [in] Source type `const void*`.
/// @param serverDllIndex [in] Source type `ULONG_PTR`.
/// @param source2 [in,optional] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtConnectPort`, `NtCreateSection`, `NtMapViewOfSection`, `NtOpenSection`, `NtProtectVirtualMemory`, `NtQueryInformationToken`
using TFnCsrClientConnectToServer = NtStatus(CBNT_NTAPI*)(
    const void* source,
    ULongPtr serverDllIndex,
    const void* source2,
    SizeT length,
    void* outputPointer);
/// @brief Dynamically resolves `CsrClientConnectToServer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnCsrClientConnectToServer, NativeError> ResolveCsrClientConnectToServer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnCsrClientConnectToServer>(s_cache, ModuleNames::NtDll, "CsrClientConnectToServer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeCsrClientConnectToServer(
    const void* source,
    ULongPtr serverDllIndex,
    const void* source2,
    SizeT length,
    void* outputPointer) noexcept
{
    const auto fn = ResolveCsrClientConnectToServer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, serverDllIndex, source2, length, outputPointer);
}

/// @brief Exported ntdll routine `CsrFreeCaptureBuffer` (clean-room binary inference, ordinal 39, RVA 0x6A050).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
/// @note Win32 callers: `kernel32!BaseDllReadWriteIniFile`, `kernelbase!CompareStringA`, `kernelbase!CompareStringW`, `kernelbase!CreateProcessInternalW`, `kernelbase!GetLocaleInfoHelper`, `kernelbase!GetStringTypeExW`
using TFnCsrFreeCaptureBuffer = void(CBNT_NTAPI*)(void* baseAddress);
/// @brief Dynamically resolves `CsrFreeCaptureBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnCsrFreeCaptureBuffer, NativeError> ResolveCsrFreeCaptureBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnCsrFreeCaptureBuffer>(s_cache, ModuleNames::NtDll, "CsrFreeCaptureBuffer");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeCsrFreeCaptureBuffer(void* baseAddress) noexcept
{
    const auto fn = ResolveCsrFreeCaptureBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(baseAddress);
    return {};
}

/// @brief Exported ntdll routine `CsrGetProcessId` (clean-room binary inference, ordinal 40, RVA 0x10D110).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnCsrGetProcessId = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `CsrGetProcessId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnCsrGetProcessId, NativeError> ResolveCsrGetProcessId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnCsrGetProcessId>(s_cache, ModuleNames::NtDll, "CsrGetProcessId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeCsrGetProcessId() noexcept
{
    const auto fn = ResolveCsrGetProcessId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `CsrIdentifyAlertableThread` (clean-room binary inference, ordinal 41, RVA 0x103330).
/// @return `void`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnCsrIdentifyAlertableThread = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `CsrIdentifyAlertableThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnCsrIdentifyAlertableThread, NativeError> ResolveCsrIdentifyAlertableThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnCsrIdentifyAlertableThread>(s_cache, ModuleNames::NtDll, "CsrIdentifyAlertableThread");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeCsrIdentifyAlertableThread() noexcept
{
    const auto fn = ResolveCsrIdentifyAlertableThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `CsrSetPriorityClass` (clean-room binary inference, ordinal 42, RVA 0x162850).
/// @param processHandle [in] Source type `ULONG_PTR`.
/// @param priorityClass [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnCsrSetPriorityClass = NtStatus(CBNT_NTAPI*)(ULongPtr processHandle, ULongPtr priorityClass);
/// @brief Dynamically resolves `CsrSetPriorityClass` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnCsrSetPriorityClass, NativeError> ResolveCsrSetPriorityClass() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnCsrSetPriorityClass>(s_cache, ModuleNames::NtDll, "CsrSetPriorityClass");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeCsrSetPriorityClass(ULongPtr processHandle, ULongPtr priorityClass) noexcept
{
    const auto fn = ResolveCsrSetPriorityClass();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, priorityClass);
}

/// @brief Exported ntdll routine `CsrVerifyRegion` (manual-audited, ordinal 43, RVA 0x137D00).
/// @param buffer [in] Source type `PVOID`.
/// @param length [in] Source type `ULONG`.
/// @return `NtBoolean`.
/// @note Verified against wntdll.pdb S_PUB32 `_CsrVerifyRegion@8` (2 x 4B args).
using TFnCsrVerifyRegion = NtBoolean(CBNT_NTAPI*)(void* buffer, std::uint32_t length);
/// @brief Dynamically resolves `CsrVerifyRegion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnCsrVerifyRegion, NativeError> ResolveCsrVerifyRegion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnCsrVerifyRegion>(s_cache, ModuleNames::NtDll, "CsrVerifyRegion");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeCsrVerifyRegion(void* buffer, std::uint32_t length) noexcept
{
    const auto fn = ResolveCsrVerifyRegion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, length);
}

} // namespace CbNt::Native
