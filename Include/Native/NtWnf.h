#pragma once

/// @file NtWnf.h
/// @brief ntdll WNF, PSS, WER, WinSqm, AppCompat (Sb*/Ship*), ApiSet, and SxS exports.
/// @note Contains 64 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
struct WnfUserSubscription;
using WnfNotificationCallback = NtStatus(CBNT_NTAPI*)(
    WnfStateName, WnfChangeStamp, const WnfTypeId*, void*, const void*, std::uint32_t);
using WnfCompletionCallback = void(CBNT_NTAPI*)(void*);

/// @brief Exported ntdll routine `ApiSetGetImplementationHost` (clean-room binary inference, ordinal 27, RVA 0x1627F0).
/// @param contractName [in] Source type `PCSTR`.
/// @param contractNameLength [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetApiSetModuleBaseName`
using TFnApiSetGetImplementationHost = void(CBNT_NTAPI*)(const char* contractName, ULongPtr contractNameLength, ULongPtr length);
/// @brief Dynamically resolves `ApiSetGetImplementationHost` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnApiSetGetImplementationHost, NativeError> ResolveApiSetGetImplementationHost() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnApiSetGetImplementationHost>(s_cache, ModuleNames::NtDll, "ApiSetGetImplementationHost");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeApiSetGetImplementationHost(const char* contractName, ULongPtr contractNameLength, ULongPtr length) noexcept
{
    const auto fn = ResolveApiSetGetImplementationHost();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contractName, contractNameLength, length);
    return {};
}

/// @brief Exported ntdll routine `ApiSetQueryApiSetPresence` (clean-room binary inference, ordinal 28, RVA 0xEDB90).
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtTraceEvent`
using TFnApiSetQueryApiSetPresence = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* outputPointer);
/// @brief Dynamically resolves `ApiSetQueryApiSetPresence` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnApiSetQueryApiSetPresence, NativeError> ResolveApiSetQueryApiSetPresence() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnApiSetQueryApiSetPresence>(s_cache, ModuleNames::NtDll, "ApiSetQueryApiSetPresence");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeApiSetQueryApiSetPresence(void* objectPointer, void* outputPointer) noexcept
{
    const auto fn = ResolveApiSetQueryApiSetPresence();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, outputPointer);
}

/// @brief Exported ntdll routine `ApiSetQueryApiSetPresenceEx` (clean-room binary inference, ordinal 29, RVA 0xEF4C0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnApiSetQueryApiSetPresenceEx = void(CBNT_NTAPI*)(void* objectPointer, void* outputPointer, ULongPtr parameter);
/// @brief Dynamically resolves `ApiSetQueryApiSetPresenceEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnApiSetQueryApiSetPresenceEx, NativeError> ResolveApiSetQueryApiSetPresenceEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnApiSetQueryApiSetPresenceEx>(s_cache, ModuleNames::NtDll, "ApiSetQueryApiSetPresenceEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeApiSetQueryApiSetPresenceEx(void* objectPointer, void* outputPointer, ULongPtr parameter) noexcept
{
    const auto fn = ResolveApiSetQueryApiSetPresenceEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer, outputPointer, parameter);
    return {};
}

/// @brief Exported ntdll routine `ApiSetQuerySchema` (clean-room binary inference, ordinal 30, RVA 0x162820).
/// @param inputBuffer [in] Source type `const void*`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnApiSetQuerySchema = void(CBNT_NTAPI*)(const void* inputBuffer, ULongPtr length);
/// @brief Dynamically resolves `ApiSetQuerySchema` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnApiSetQuerySchema, NativeError> ResolveApiSetQuerySchema() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnApiSetQuerySchema>(s_cache, ModuleNames::NtDll, "ApiSetQuerySchema");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeApiSetQuerySchema(const void* inputBuffer, ULongPtr length) noexcept
{
    const auto fn = ResolveApiSetQuerySchema();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(inputBuffer, length);
    return {};
}

/// @brief Exported ntdll routine `PssNtCaptureSnapshot` (clean-room binary inference, ordinal 702, RVA 0xCCDA0).
/// @param snapshotHandle [out] Source type `PVOID`.
/// @param processHandle2 [in,optional] Source type `HANDLE`.
/// @param captureFlags [in] Source type `PVOID`.
/// @param threadContextFlags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtCreateProcessEx`, `NtCreateSection`, `NtFreeVirtualMemory`, `NtMapViewOfSection`, `NtQueryInformationProcess`, `NtQueryInformationThread`
/// @note Win32 callers: `kernelbase!PssCaptureSnapshot`
using TFnPssNtCaptureSnapshot = NtStatus(CBNT_NTAPI*)(
    void* snapshotHandle,
    NtHandle processHandle2,
    void* captureFlags,
    std::uint32_t threadContextFlags);
/// @brief Dynamically resolves `PssNtCaptureSnapshot` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnPssNtCaptureSnapshot, NativeError> ResolvePssNtCaptureSnapshot() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnPssNtCaptureSnapshot>(s_cache, ModuleNames::NtDll, "PssNtCaptureSnapshot");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokePssNtCaptureSnapshot(
    void* snapshotHandle,
    NtHandle processHandle2,
    void* captureFlags,
    std::uint32_t threadContextFlags) noexcept
{
    const auto fn = ResolvePssNtCaptureSnapshot();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(snapshotHandle, processHandle2, captureFlags, threadContextFlags);
}

/// @brief Exported ntdll routine `PssNtDuplicateSnapshot` (clean-room binary inference, ordinal 703, RVA 0xCDB80).
/// @param sourceProcessHandle [in] Source type `HANDLE`.
/// @param snapshotHandle [in] Source type `const void*`.
/// @param targetProcessHandle [in] Source type `HANDLE`.
/// @param targetSnapshotHandle [out] Source type `PVOID`.
/// @param flags [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtContinue`, `NtContinueEx`, `NtDuplicateObject`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`
/// @note Win32 callers: `kernelbase!PssDuplicateSnapshot`
using TFnPssNtDuplicateSnapshot = NtStatus(CBNT_NTAPI*)(
    NtHandle sourceProcessHandle,
    const void* snapshotHandle,
    NtHandle targetProcessHandle,
    void* targetSnapshotHandle,
    void* flags);
/// @brief Dynamically resolves `PssNtDuplicateSnapshot` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnPssNtDuplicateSnapshot, NativeError> ResolvePssNtDuplicateSnapshot() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnPssNtDuplicateSnapshot>(s_cache, ModuleNames::NtDll, "PssNtDuplicateSnapshot");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokePssNtDuplicateSnapshot(
    NtHandle sourceProcessHandle,
    const void* snapshotHandle,
    NtHandle targetProcessHandle,
    void* targetSnapshotHandle,
    void* flags) noexcept
{
    const auto fn = ResolvePssNtDuplicateSnapshot();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceProcessHandle, snapshotHandle, targetProcessHandle, targetSnapshotHandle, flags);
}

/// @brief Exported ntdll routine `PssNtFreeRemoteSnapshot` (clean-room binary inference, ordinal 704, RVA 0x10A4E0).
/// @param processHandle [in] Source type `HANDLE`.
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtDuplicateObject`, `NtFreeVirtualMemory`, `NtReadVirtualMemory`
/// @note Win32 callers: `kernelbase!PssFreeSnapshot`
using TFnPssNtFreeRemoteSnapshot = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, void* baseAddress);
/// @brief Dynamically resolves `PssNtFreeRemoteSnapshot` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnPssNtFreeRemoteSnapshot, NativeError> ResolvePssNtFreeRemoteSnapshot() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnPssNtFreeRemoteSnapshot>(s_cache, ModuleNames::NtDll, "PssNtFreeRemoteSnapshot");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokePssNtFreeRemoteSnapshot(NtHandle processHandle, void* baseAddress) noexcept
{
    const auto fn = ResolvePssNtFreeRemoteSnapshot();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress);
}

/// @brief Exported ntdll routine `PssNtFreeSnapshot` (clean-room binary inference, ordinal 705, RVA 0xCDC00).
/// @param snapshotHandle [in] Source type `const void*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtContinue`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`
/// @note Win32 callers: `kernelbase!PssFreeSnapshot`
using TFnPssNtFreeSnapshot = NtStatus(CBNT_NTAPI*)(const void* snapshotHandle);
/// @brief Dynamically resolves `PssNtFreeSnapshot` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnPssNtFreeSnapshot, NativeError> ResolvePssNtFreeSnapshot() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnPssNtFreeSnapshot>(s_cache, ModuleNames::NtDll, "PssNtFreeSnapshot");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokePssNtFreeSnapshot(const void* snapshotHandle) noexcept
{
    const auto fn = ResolvePssNtFreeSnapshot();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(snapshotHandle);
}

/// @brief Exported ntdll routine `PssNtFreeWalkMarker` (clean-room binary inference, ordinal 706, RVA 0x10BC10).
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtUnmapViewOfSection`
/// @note Win32 callers: `kernelbase!PssWalkMarkerFree`
using TFnPssNtFreeWalkMarker = ULongPtr(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `PssNtFreeWalkMarker` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnPssNtFreeWalkMarker, NativeError> ResolvePssNtFreeWalkMarker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnPssNtFreeWalkMarker>(s_cache, ModuleNames::NtDll, "PssNtFreeWalkMarker");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokePssNtFreeWalkMarker(void* outputPointer) noexcept
{
    const auto fn = ResolvePssNtFreeWalkMarker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Exported ntdll routine `PssNtQuerySnapshot` (clean-room binary inference, ordinal 707, RVA 0xCDDC0).
/// @param snapshotHandle [in] Source type `const void*`.
/// @param operationClass [in] Source type `ULONG`.
/// @param buffer [out] Source type `PVOID`.
/// @param bufferLength [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`
/// @note Win32 callers: `kernelbase!PssQuerySnapshot`
using TFnPssNtQuerySnapshot = NtStatus(CBNT_NTAPI*)(
    const void* snapshotHandle,
    std::uint32_t operationClass,
    void* buffer,
    ULongPtr bufferLength);
/// @brief Dynamically resolves `PssNtQuerySnapshot` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnPssNtQuerySnapshot, NativeError> ResolvePssNtQuerySnapshot() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnPssNtQuerySnapshot>(s_cache, ModuleNames::NtDll, "PssNtQuerySnapshot");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokePssNtQuerySnapshot(
    const void* snapshotHandle,
    std::uint32_t operationClass,
    void* buffer,
    ULongPtr bufferLength) noexcept
{
    const auto fn = ResolvePssNtQuerySnapshot();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(snapshotHandle, operationClass, buffer, bufferLength);
}

/// @brief Exported ntdll routine `PssNtValidateDescriptor` (clean-room binary inference, ordinal 708, RVA 0xCE2E0).
/// @param snapshotHandle [in,optional] Source type `const void*`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`
/// @note Win32 callers: `kernelbase!PssDuplicateSnapshot`, `kernelbase!PssFreeSnapshot`, `kernelbase!PssQuerySnapshot`, `kernelbase!PssWalkSnapshot`
using TFnPssNtValidateDescriptor = NtStatus(CBNT_NTAPI*)(const void* snapshotHandle, ULongPtr parameter);
/// @brief Dynamically resolves `PssNtValidateDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnPssNtValidateDescriptor, NativeError> ResolvePssNtValidateDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnPssNtValidateDescriptor>(s_cache, ModuleNames::NtDll, "PssNtValidateDescriptor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokePssNtValidateDescriptor(const void* snapshotHandle, ULongPtr parameter) noexcept
{
    const auto fn = ResolvePssNtValidateDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(snapshotHandle, parameter);
}

/// @brief Exported ntdll routine `PssNtWalkSnapshot` (clean-room binary inference, ordinal 709, RVA 0xCE060).
/// @param snapshotHandle [in] Source type `const void*`.
/// @param operationClass [in] Source type `ULONG`.
/// @param baseAddress [in,out,optional] Source type `PVOID*`.
/// @param outputValue64 [out,optional] Source type `PULONG64`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtMapViewOfSection`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
/// @note Win32 callers: `kernelbase!PssWalkSnapshot`
using TFnPssNtWalkSnapshot = NtStatus(CBNT_NTAPI*)(
    const void* snapshotHandle,
    std::uint32_t operationClass,
    void** baseAddress,
    std::uint64_t* outputValue64,
    ULongPtr parameter);
/// @brief Dynamically resolves `PssNtWalkSnapshot` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnPssNtWalkSnapshot, NativeError> ResolvePssNtWalkSnapshot() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnPssNtWalkSnapshot>(s_cache, ModuleNames::NtDll, "PssNtWalkSnapshot");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokePssNtWalkSnapshot(
    const void* snapshotHandle,
    std::uint32_t operationClass,
    void** baseAddress,
    std::uint64_t* outputValue64,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolvePssNtWalkSnapshot();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(snapshotHandle, operationClass, baseAddress, outputValue64, parameter);
}

/// @brief Exported ntdll routine `RtlAllocateWnfSerializationGroup` (clean-room binary inference, ordinal 760, RVA 0x1013A0).
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlAllocateWnfSerializationGroup = void*(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlAllocateWnfSerializationGroup` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAllocateWnfSerializationGroup, NativeError> ResolveRtlAllocateWnfSerializationGroup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAllocateWnfSerializationGroup>(s_cache, ModuleNames::NtDll, "RtlAllocateWnfSerializationGroup");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlAllocateWnfSerializationGroup() noexcept
{
    const auto fn = ResolveRtlAllocateWnfSerializationGroup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlEqualWnfChangeStamps` (clean-room binary inference, ordinal 996, RVA 0x108480).
/// @param equalWnfChangeStampsContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlEqualWnfChangeStamps = NtBoolean(CBNT_NTAPI*)(ULongPtr equalWnfChangeStampsContext, ULongPtr parameter);
/// @brief Dynamically resolves `RtlEqualWnfChangeStamps` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEqualWnfChangeStamps, NativeError> ResolveRtlEqualWnfChangeStamps() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEqualWnfChangeStamps>(s_cache, ModuleNames::NtDll, "RtlEqualWnfChangeStamps");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlEqualWnfChangeStamps(ULongPtr equalWnfChangeStampsContext, ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlEqualWnfChangeStamps();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(equalWnfChangeStampsContext, parameter);
}

/// @brief Exported ntdll routine `RtlPublishWnfStateData` (PDB-IPI-verified, ordinal 1364, RVA 0xEF370).
/// @param wnfStateName [in] Source type `WNF_STATE_NAME`.
/// @param wnfTypeId [in,out] Source type `PVOID`.
/// @param lcType [in] Source type `PCVOID`.
/// @param unsignedlong [in] Source type `ULONG`.
/// @param voidconst [in,out] Source type `void*`.
/// @return `NtStatus`.
/// @note Kernel path: `NtTraceEvent`, `NtUpdateWnfStateData`
/// @note Win32 callers: `kernelbase!SetDynamicTimeZoneInformation`, `kernelbase!SetLocaleInfoW`, `kernelbase!SetTimeZoneInformation`, `tbs!GetDeviceIDWithTimeout`
using TFnRtlPublishWnfStateData = NtStatus(CBNT_NTAPI*)(
    WnfStateName wnfStateName,
    void* wnfTypeId,
    const void* lcType,
    std::uint32_t unsignedlong,
    void* voidconst);
/// @brief Dynamically resolves `RtlPublishWnfStateData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlPublishWnfStateData, NativeError> ResolveRtlPublishWnfStateData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlPublishWnfStateData>(s_cache, ModuleNames::NtDll, "RtlPublishWnfStateData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlPublishWnfStateData(
    WnfStateName wnfStateName,
    void* wnfTypeId,
    const void* lcType,
    std::uint32_t unsignedlong,
    void* voidconst) noexcept
{
    const auto fn = ResolveRtlPublishWnfStateData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnfStateName, wnfTypeId, lcType, unsignedlong, voidconst);
}

/// @brief Exported ntdll routine `RtlQueryWnfMetaNotification` (manual-audited, ordinal 1416, RVA 0xFC020).
/// @param buffer [out] Source type `PVOID`.
/// @param infoClass [in] Source type `ULONG`.
/// @param stateName [in] Source type `WNF_STATE_NAME`.
/// @param typeIdValue [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Forwards to NtQueryWnfStateNameInformation; 4+4+8+4 = 20B (SysWOW64 ret 14h).
/// @note Kernel path: `NtQueryWnfStateNameInformation`
using TFnRtlQueryWnfMetaNotification = NtStatus(CBNT_NTAPI*)(
    void* buffer,
    std::uint32_t infoClass,
    WnfStateName stateName,
    void* typeIdValue);
/// @brief Dynamically resolves `RtlQueryWnfMetaNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryWnfMetaNotification, NativeError> ResolveRtlQueryWnfMetaNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryWnfMetaNotification>(s_cache, ModuleNames::NtDll, "RtlQueryWnfMetaNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryWnfMetaNotification(
    void* buffer,
    std::uint32_t infoClass,
    WnfStateName stateName,
    void* typeIdValue) noexcept
{
    const auto fn = ResolveRtlQueryWnfMetaNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, infoClass, stateName, typeIdValue);
}

/// @brief Exported ntdll routine `RtlQueryWnfStateData` (manual-audited, ordinal 1417, RVA 0x95720).
/// @param changeStamp [out] Source type `PULONG`.
/// @param stateName [in] Source type `WNF_STATE_NAME`.
/// @param callback [in] Source type `PVOID`.
/// @param callbackContext [in,optional] Source type `PVOID`.
/// @param typeIdValue [in,optional] Source type `const void*`.
/// @return `NtStatus`.
/// @note Verified against NtQueryWnfStateData kernel path + wntdll.pdb `_RtlQueryWnfStateData@24` (4+8+4+4+4=24B).
/// @note Kernel path: `NtQueryWnfStateData`
/// @note Win32 callers: `kernel32!OOBEComplete`, `kernel32!RegisterWaitUntilOOBECompleted`, `kernelbase!GetIntegratedDisplaySize`, `sechost!WaitServiceState`, `tbs!GetDeviceIDWithTimeout`
using TFnRtlQueryWnfStateData = NtStatus(CBNT_NTAPI*)(
    std::uint32_t* changeStamp,
    WnfStateName stateName,
    void* callback,
    void* callbackContext,
    const void* typeIdValue);
/// @brief Dynamically resolves `RtlQueryWnfStateData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryWnfStateData, NativeError> ResolveRtlQueryWnfStateData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryWnfStateData>(s_cache, ModuleNames::NtDll, "RtlQueryWnfStateData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryWnfStateData(
    std::uint32_t* changeStamp,
    WnfStateName stateName,
    void* callback,
    void* callbackContext,
    const void* typeIdValue) noexcept
{
    const auto fn = ResolveRtlQueryWnfStateData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(changeStamp, stateName, callback, callbackContext, typeIdValue);
}

/// @brief Exported ntdll routine `RtlQueryWnfStateDataWithExplicitScope` (manual-audited, ordinal 1418, RVA 0x95750).
/// @param changeStamp [out] Source type `PULONG`.
/// @param stateName [in] Source type `WNF_STATE_NAME`.
/// @param callback [in] Source type `PVOID`.
/// @param callbackContext [in,optional] Source type `PVOID`.
/// @param typeIdValue [in,optional] Source type `const void*`.
/// @param explicitScope [in,optional] Source type `const void*`.
/// @return `NtStatus`.
/// @note Verified against NtQueryWnfStateData kernel path + wntdll.pdb `_RtlQueryWnfStateDataWithExplicitScope@28` (4+8+4+4+4+4=28B).
/// @note Kernel path: `NtQueryWnfStateData`
using TFnRtlQueryWnfStateDataWithExplicitScope = NtStatus(CBNT_NTAPI*)(
    std::uint32_t* changeStamp,
    WnfStateName stateName,
    void* callback,
    void* callbackContext,
    const void* typeIdValue,
    const void* explicitScope);
/// @brief Dynamically resolves `RtlQueryWnfStateDataWithExplicitScope` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryWnfStateDataWithExplicitScope, NativeError> ResolveRtlQueryWnfStateDataWithExplicitScope() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryWnfStateDataWithExplicitScope>(s_cache, ModuleNames::NtDll, "RtlQueryWnfStateDataWithExplicitScope");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryWnfStateDataWithExplicitScope(
    std::uint32_t* changeStamp,
    WnfStateName stateName,
    void* callback,
    void* callbackContext,
    const void* typeIdValue,
    const void* explicitScope) noexcept
{
    const auto fn = ResolveRtlQueryWnfStateDataWithExplicitScope();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(changeStamp, stateName, callback, callbackContext, typeIdValue, explicitScope);
}

/// @brief Exported ntdll routine `RtlRegisterForWnfMetaNotification` (manual-audited, ordinal 1442, RVA 0x104220).
/// @param subscription [out] Source type `PWNF_USER_SUBSCRIPTION*`.
/// @param stateName [in] Source type `WNF_STATE_NAME`.
/// @param eventMask [in] Source type `ULONG`.
/// @param callback [in] Source type `PWNF_USER_CALLBACK`.
/// @param callbackContext [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Registers for events concerning a state subscription. The entry clears the output handle before validating the event mask.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtSubscribeWnfStateChange`
using TFnRtlRegisterForWnfMetaNotification = NtStatus(CBNT_NTAPI*)(
    WnfUserSubscription** subscription,
    WnfStateName stateName,
    std::uint32_t eventMask,
    WnfNotificationCallback callback,
    void* callbackContext);
/// @brief Dynamically resolves `RtlRegisterForWnfMetaNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRegisterForWnfMetaNotification, NativeError> ResolveRtlRegisterForWnfMetaNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRegisterForWnfMetaNotification>(s_cache, ModuleNames::NtDll, "RtlRegisterForWnfMetaNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRegisterForWnfMetaNotification(
    WnfUserSubscription** subscription,
    WnfStateName stateName,
    std::uint32_t eventMask,
    WnfNotificationCallback callback,
    void* callbackContext) noexcept
{
    const auto fn = ResolveRtlRegisterForWnfMetaNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subscription, stateName, eventMask, callback, callbackContext);
}

/// @brief Exported ntdll routine `RtlSubscribeWnfStateChangeNotification` (manual-audited, ordinal 1565, RVA 0x89650).
/// @param subscription [out] Source type `PWNF_USER_SUBSCRIPTION*`.
/// @param stateName [in] Source type `WNF_STATE_NAME`.
/// @param changeStamp [in] Source type `WNF_CHANGE_STAMP`.
/// @param callback [in] Source type `PWNF_USER_CALLBACK`.
/// @param callbackContext [in,optional] Source type `PVOID`.
/// @param typeId [in,optional] Source type `PCWNF_TYPE_ID`.
/// @param serializationGroup [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Registers a callback for changes to a named notification state. The subscription retains the callback and its context until removal has completed.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtSubscribeWnfStateChange`
/// @note Win32 callers: `authz!AuthzRegisterCapChangeNotification`, `cfgmgr32!CMP_Register_Notification`, `dnsapi!DnsStartMulticastQuery`, `kernel32!RegisterWaitUntilOOBECompleted`, `kernelbase!RegisterBadMemoryNotification`, `powrprof!PowerRegisterForEffectivePowerModeNotifications`
using TFnRtlSubscribeWnfStateChangeNotification = NtStatus(CBNT_NTAPI*)(
    WnfUserSubscription** subscription,
    WnfStateName stateName,
    WnfChangeStamp changeStamp,
    WnfNotificationCallback callback,
    void* callbackContext,
    const WnfTypeId* typeId,
    std::uint32_t serializationGroup,
    std::uint32_t flags);
/// @brief Dynamically resolves `RtlSubscribeWnfStateChangeNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSubscribeWnfStateChangeNotification, NativeError> ResolveRtlSubscribeWnfStateChangeNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSubscribeWnfStateChangeNotification>(s_cache, ModuleNames::NtDll, "RtlSubscribeWnfStateChangeNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSubscribeWnfStateChangeNotification(
    WnfUserSubscription** subscription,
    WnfStateName stateName,
    WnfChangeStamp changeStamp,
    WnfNotificationCallback callback,
    void* callbackContext,
    const WnfTypeId* typeId,
    std::uint32_t serializationGroup,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlSubscribeWnfStateChangeNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subscription, stateName, changeStamp, callback, callbackContext, typeId, serializationGroup, flags);
}

/// @brief Exported ntdll routine `RtlTestAndPublishWnfStateData` (manual-audited, ordinal 1570, RVA 0xEF2B0).
/// @param stateName [in] Source type `WNF_STATE_NAME`.
/// @param typeIdValue [in,optional] Source type `const void*`.
/// @param buffer [in,optional] Source type `const void*`.
/// @param length [in,optional] Source type `ULONG`.
/// @param explicitScope [in,optional] Source type `const void*`.
/// @param matchingChangeStamp [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Verified against NtUpdateWnfStateData kernel path + wntdll.pdb `_RtlTestAndPublishWnfStateData@28` (8+4+4+4+4+4=28B).
/// @note Kernel path: `NtTraceEvent`, `NtUpdateWnfStateData`
using TFnRtlTestAndPublishWnfStateData = NtStatus(CBNT_NTAPI*)(
    WnfStateName stateName,
    const void* typeIdValue,
    const void* buffer,
    std::uint32_t length,
    const void* explicitScope,
    std::uint32_t matchingChangeStamp);
/// @brief Dynamically resolves `RtlTestAndPublishWnfStateData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTestAndPublishWnfStateData, NativeError> ResolveRtlTestAndPublishWnfStateData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTestAndPublishWnfStateData>(s_cache, ModuleNames::NtDll, "RtlTestAndPublishWnfStateData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlTestAndPublishWnfStateData(
    WnfStateName stateName,
    const void* typeIdValue,
    const void* buffer,
    std::uint32_t length,
    const void* explicitScope,
    std::uint32_t matchingChangeStamp) noexcept
{
    const auto fn = ResolveRtlTestAndPublishWnfStateData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stateName, typeIdValue, buffer, length, explicitScope, matchingChangeStamp);
}

/// @brief Exported ntdll routine `RtlUnsubscribeWnfNotificationWaitForCompletion` (manual-audited, ordinal 1623, RVA 0x891B0).
/// @param subscription [in,out] Source type `PWNF_USER_SUBSCRIPTION`.
/// @return `NtStatus`.
/// @note Unlinks a subscription and waits for its notification callback to finish. The caller can release the callback context after synchronous removal.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtSubscribeWnfStateChange`, `NtTraceEvent`, `NtUnsubscribeWnfStateChange`
/// @note Win32 callers: `authz!AuthzUnregisterCapChangeNotification`, `cfgmgr32!CM_Unregister_Notification`, `dnsapi!DnsStopMulticastQuery`, `powrprof!PowerSettingUnregisterNotification`, `powrprof!PowerUnregisterFromEffectivePowerModeNotifications`, `sechost!UnsubscribeServiceChangeNotifications`
using TFnRtlUnsubscribeWnfNotificationWaitForCompletion = NtStatus(CBNT_NTAPI*)(WnfUserSubscription* subscription);
/// @brief Dynamically resolves `RtlUnsubscribeWnfNotificationWaitForCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnsubscribeWnfNotificationWaitForCompletion, NativeError> ResolveRtlUnsubscribeWnfNotificationWaitForCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnsubscribeWnfNotificationWaitForCompletion>(s_cache, ModuleNames::NtDll, "RtlUnsubscribeWnfNotificationWaitForCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnsubscribeWnfNotificationWaitForCompletion(WnfUserSubscription* subscription) noexcept
{
    const auto fn = ResolveRtlUnsubscribeWnfNotificationWaitForCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subscription);
}

/// @brief Exported ntdll routine `RtlUnsubscribeWnfNotificationWithCompletionCallback` (manual-audited, ordinal 1624, RVA 0x109CE0).
/// @param subscription [in,out] Source type `PWNF_USER_SUBSCRIPTION`.
/// @param completionCallback [in,optional] Source type `PWNF_COMPLETION_CALLBACK`.
/// @param completionContext [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Attaches a completion routine to the subscription and requests removal. The final release supplies the caller's context to that routine.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtSubscribeWnfStateChange`, `NtTraceEvent`, `NtUnsubscribeWnfStateChange`
/// @note Win32 callers: `powrprof!PowerSettingUnregisterNotification`
using TFnRtlUnsubscribeWnfNotificationWithCompletionCallback = NtStatus(CBNT_NTAPI*)(
    WnfUserSubscription* subscription,
    WnfCompletionCallback completionCallback,
    void* completionContext);
/// @brief Dynamically resolves `RtlUnsubscribeWnfNotificationWithCompletionCallback` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnsubscribeWnfNotificationWithCompletionCallback, NativeError> ResolveRtlUnsubscribeWnfNotificationWithCompletionCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnsubscribeWnfNotificationWithCompletionCallback>(s_cache, ModuleNames::NtDll, "RtlUnsubscribeWnfNotificationWithCompletionCallback");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnsubscribeWnfNotificationWithCompletionCallback(
    WnfUserSubscription* subscription,
    WnfCompletionCallback completionCallback,
    void* completionContext) noexcept
{
    const auto fn = ResolveRtlUnsubscribeWnfNotificationWithCompletionCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subscription, completionCallback, completionContext);
}

/// @brief Exported ntdll routine `RtlUnsubscribeWnfStateChangeNotification` (manual-audited, ordinal 1625, RVA 0x89230).
/// @param subscription [in,out] Source type `PWNF_USER_SUBSCRIPTION`.
/// @return `NtStatus`.
/// @note Removes an active notification subscription. An ordinary external caller waits for outstanding work unless a separate completion mechanism is installed.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtSubscribeWnfStateChange`, `NtTraceEvent`, `NtUnsubscribeWnfStateChange`
/// @note Win32 callers: `cfgmgr32!CMP_Register_Notification`, `kernel32!UnregisterWaitUntilOOBECompleted`, `kernelbase!UnregisterBadMemoryNotification`, `powrprof!PowerRegisterForEffectivePowerModeNotifications`, `tbs!GetDeviceIDWithTimeout`
using TFnRtlUnsubscribeWnfStateChangeNotification = NtStatus(CBNT_NTAPI*)(WnfUserSubscription* subscription);
/// @brief Dynamically resolves `RtlUnsubscribeWnfStateChangeNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnsubscribeWnfStateChangeNotification, NativeError> ResolveRtlUnsubscribeWnfStateChangeNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnsubscribeWnfStateChangeNotification>(s_cache, ModuleNames::NtDll, "RtlUnsubscribeWnfStateChangeNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnsubscribeWnfStateChangeNotification(WnfUserSubscription* subscription) noexcept
{
    const auto fn = ResolveRtlUnsubscribeWnfStateChangeNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subscription);
}

/// @brief Exported ntdll routine `RtlWaitForWnfMetaNotification` (manual-audited, ordinal 1656, RVA 0xF5670).
/// @param stateName [in] Source type `WNF_STATE_NAME`.
/// @param eventMask [in] Source type `ULONG`.
/// @param timeout [in,optional] Source type `PLARGE_INTEGER`.
/// @param reserved [in,optional] Source type `ULONG`.
/// @param changeStamp [out,optional] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Verified against Proof Layer 5 write invariant + wntdll.pdb `_RtlWaitForWnfMetaNotification@24` (8+4+4+4+4=24B).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtCreateEvent`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtQueryWnfStateNameInformation`
using TFnRtlWaitForWnfMetaNotification = NtStatus(CBNT_NTAPI*)(
    WnfStateName stateName,
    std::uint32_t eventMask,
    LARGE_INTEGER* timeout,
    std::uint32_t reserved,
    std::uint32_t* changeStamp);
/// @brief Dynamically resolves `RtlWaitForWnfMetaNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWaitForWnfMetaNotification, NativeError> ResolveRtlWaitForWnfMetaNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWaitForWnfMetaNotification>(s_cache, ModuleNames::NtDll, "RtlWaitForWnfMetaNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWaitForWnfMetaNotification(
    WnfStateName stateName,
    std::uint32_t eventMask,
    LARGE_INTEGER* timeout,
    std::uint32_t reserved,
    std::uint32_t* changeStamp) noexcept
{
    const auto fn = ResolveRtlWaitForWnfMetaNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stateName, eventMask, timeout, reserved, changeStamp);
}

/// @brief Exported ntdll routine `RtlWnfDllUnloadCallback` (clean-room binary inference, ordinal 1668, RVA 0x10B9B0).
/// @param wnfDllUnloadCallbackContext [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `powrprof!PowerSettingUnregisterNotification`, `powrprof!PowerUnregisterFromEffectivePowerModeNotifications`
using TFnRtlWnfDllUnloadCallback = void(CBNT_NTAPI*)(ULongPtr wnfDllUnloadCallbackContext);
/// @brief Dynamically resolves `RtlWnfDllUnloadCallback` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWnfDllUnloadCallback, NativeError> ResolveRtlWnfDllUnloadCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWnfDllUnloadCallback>(s_cache, ModuleNames::NtDll, "RtlWnfDllUnloadCallback");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlWnfDllUnloadCallback(ULongPtr wnfDllUnloadCallbackContext) noexcept
{
    const auto fn = ResolveRtlWnfDllUnloadCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(wnfDllUnloadCallbackContext);
    return {};
}

/// @brief Exported ntdll routine `SbExecuteProcedure` (clean-room binary inference, ordinal 1752, RVA 0x160200).
/// @param executeProcedureContext [in] Source type `ULONG_PTR`.
/// @param callbackContext [in] Source type `ULONG_PTR`.
/// @param contextStruct [in] Source type `PVOID`.
/// @param eventDescriptor [in] Source type `const void*`.
/// @param eventDescriptorLength [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`
using TFnSbExecuteProcedure = ULongPtr(CBNT_NTAPI*)(
    ULongPtr executeProcedureContext,
    ULongPtr callbackContext,
    void* contextStruct,
    const void* eventDescriptor,
    ULongPtr eventDescriptorLength);
/// @brief Dynamically resolves `SbExecuteProcedure` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnSbExecuteProcedure, NativeError> ResolveSbExecuteProcedure() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnSbExecuteProcedure>(s_cache, ModuleNames::NtDll, "SbExecuteProcedure");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeSbExecuteProcedure(
    ULongPtr executeProcedureContext,
    ULongPtr callbackContext,
    void* contextStruct,
    const void* eventDescriptor,
    ULongPtr eventDescriptorLength) noexcept
{
    const auto fn = ResolveSbExecuteProcedure();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(executeProcedureContext, callbackContext, contextStruct, eventDescriptor, eventDescriptorLength);
}

/// @brief Exported ntdll routine `SbSelectProcedure` (clean-room binary inference, ordinal 1753, RVA 0x58A0).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param contextStruct [in] Source type `PVOID`.
/// @param eventDescriptor [in] Source type `const void*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`
/// @note Win32 callers: `dwmapi!DwmIsCompositionEnabled`, `kernelbase!CloseHandle`, `kernelbase!GetFileVersionInfoExW`, `kernelbase!GetOverlappedResult`, `kernelbase!GetOverlappedResultEx`, `kernelbase!GetVersionExW`
using TFnSbSelectProcedure = NtStatus(CBNT_NTAPI*)(
    ULongPtr unusedParam1,
    ULongPtr parameter,
    void* contextStruct,
    const void* eventDescriptor);
/// @brief Dynamically resolves `SbSelectProcedure` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnSbSelectProcedure, NativeError> ResolveSbSelectProcedure() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnSbSelectProcedure>(s_cache, ModuleNames::NtDll, "SbSelectProcedure");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeSbSelectProcedure(
    ULongPtr unusedParam1,
    ULongPtr parameter,
    void* contextStruct,
    const void* eventDescriptor) noexcept
{
    const auto fn = ResolveSbSelectProcedure();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1, parameter, contextStruct, eventDescriptor);
}

/// @brief Exported ntdll routine `ShipAssert` (clean-room binary inference, ordinal 1754, RVA 0x104B80).
/// @param shipAssertContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnShipAssert = NtStatus(CBNT_NTAPI*)(ULongPtr shipAssertContext, ULongPtr parameter);
/// @brief Dynamically resolves `ShipAssert` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnShipAssert, NativeError> ResolveShipAssert() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnShipAssert>(s_cache, ModuleNames::NtDll, "ShipAssert");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeShipAssert(ULongPtr shipAssertContext, ULongPtr parameter) noexcept
{
    const auto fn = ResolveShipAssert();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(shipAssertContext, parameter);
}

/// @brief Exported ntdll routine `ShipAssertGetBufferInfo` (clean-room binary inference, ordinal 1755, RVA 0x13AA60).
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnShipAssertGetBufferInfo = ULongPtr(CBNT_NTAPI*)(void* outputPointer, void* outputPointer2);
/// @brief Dynamically resolves `ShipAssertGetBufferInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnShipAssertGetBufferInfo, NativeError> ResolveShipAssertGetBufferInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnShipAssertGetBufferInfo>(s_cache, ModuleNames::NtDll, "ShipAssertGetBufferInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeShipAssertGetBufferInfo(void* outputPointer, void* outputPointer2) noexcept
{
    const auto fn = ResolveShipAssertGetBufferInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, outputPointer2);
}

/// @brief Exported ntdll routine `ShipAssertMsgA` (manual-audited, ordinal 1756, RVA 0x13AA90).
/// @param assertionId [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG`.
/// @param message [in,optional] Source type `PCSTR`.
/// @return `void`.
/// @note Tail-jumps to ntdll!ShipAssert on x64; SysWOW64 ret 0Ch (12B = 3 params).
using TFnShipAssertMsgA = void(CBNT_NTAPI*)(std::uint32_t assertionId, std::uint32_t parameter, const char* message);
/// @brief Dynamically resolves `ShipAssertMsgA` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnShipAssertMsgA, NativeError> ResolveShipAssertMsgA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnShipAssertMsgA>(s_cache, ModuleNames::NtDll, "ShipAssertMsgA");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeShipAssertMsgA(std::uint32_t assertionId, std::uint32_t parameter, const char* message) noexcept
{
    const auto fn = ResolveShipAssertMsgA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(assertionId, parameter, message);
    return {};
}

/// @brief Exported ntdll routine `ShipAssertMsgW` (manual-audited, ordinal 1757, RVA 0x13AA90).
/// @param assertionId [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG`.
/// @param message [in,optional] Source type `PCWSTR`.
/// @return `void`.
/// @note Tail-jumps to ntdll!ShipAssert on x64; SysWOW64 ret 0Ch (12B = 3 params).
/// @note Win32 callers: `sfc_os!SfcGetNextProtectedFile`
using TFnShipAssertMsgW = void(CBNT_NTAPI*)(
    std::uint32_t assertionId,
    std::uint32_t parameter,
    const wchar_t* message);
/// @brief Dynamically resolves `ShipAssertMsgW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnShipAssertMsgW, NativeError> ResolveShipAssertMsgW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnShipAssertMsgW>(s_cache, ModuleNames::NtDll, "ShipAssertMsgW");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeShipAssertMsgW(
    std::uint32_t assertionId,
    std::uint32_t parameter,
    const wchar_t* message) noexcept
{
    const auto fn = ResolveShipAssertMsgW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(assertionId, parameter, message);
    return {};
}

/// @brief Exported ntdll routine `WerReportExceptionWorker` (clean-room binary inference, ordinal 1824, RVA 0x13A9B0).
/// @param address [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtFreeVirtualMemory`, `NtResumeThread`, `NtSetInformationThread`, `NtTerminateThread`
using TFnWerReportExceptionWorker = NtStatus(CBNT_NTAPI*)(void* address);
/// @brief Dynamically resolves `WerReportExceptionWorker` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWerReportExceptionWorker, NativeError> ResolveWerReportExceptionWorker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWerReportExceptionWorker>(s_cache, ModuleNames::NtDll, "WerReportExceptionWorker");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeWerReportExceptionWorker(void* address) noexcept
{
    const auto fn = ResolveWerReportExceptionWorker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(address);
}

/// @brief Exported ntdll routine `WerReportSQMEvent` (manual-audited, ordinal 1825, RVA 0x104B30).
/// @param context [in,optional] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param datapointId [in] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Verified against wntdll.pdb `_WerReportSQMEvent@16` (4 x 4B args).
using TFnWerReportSQMEvent = NtStatus(CBNT_NTAPI*)(
    void* context,
    std::uint32_t flags,
    std::uint32_t datapointId,
    std::uint32_t value);
/// @brief Dynamically resolves `WerReportSQMEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWerReportSQMEvent, NativeError> ResolveWerReportSQMEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWerReportSQMEvent>(s_cache, ModuleNames::NtDll, "WerReportSQMEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeWerReportSQMEvent(
    void* context,
    std::uint32_t flags,
    std::uint32_t datapointId,
    std::uint32_t value) noexcept
{
    const auto fn = ResolveWerReportSQMEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, flags, datapointId, value);
}

/// @brief Exported ntdll routine `WinSqmAddToAverageDWORD` (manual-audited, ordinal 1826, RVA 0xFA5F0).
/// @param session [in] Source type `HANDLE`.
/// @param datapointId [in] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnWinSqmAddToAverageDWORD = void(CBNT_NTAPI*)(NtHandle session, std::uint32_t datapointId, std::uint32_t value);
/// @brief Dynamically resolves `WinSqmAddToAverageDWORD` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmAddToAverageDWORD, NativeError> ResolveWinSqmAddToAverageDWORD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmAddToAverageDWORD>(s_cache, ModuleNames::NtDll, "WinSqmAddToAverageDWORD");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmAddToAverageDWORD(NtHandle session, std::uint32_t datapointId, std::uint32_t value) noexcept
{
    const auto fn = ResolveWinSqmAddToAverageDWORD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(session, datapointId, value);
    return {};
}

/// @brief Exported ntdll routine `WinSqmAddToStream` (manual-audited, ordinal 1827, RVA 0xFA5F0).
/// @param session [in] Source type `HANDLE`.
/// @param datapointId [in] Source type `ULONG`.
/// @param count [in] Source type `ULONG`.
/// @param entries [in] Source type `PVOID`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnWinSqmAddToStream = void(CBNT_NTAPI*)(
    NtHandle session,
    std::uint32_t datapointId,
    std::uint32_t count,
    void* entries);
/// @brief Dynamically resolves `WinSqmAddToStream` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmAddToStream, NativeError> ResolveWinSqmAddToStream() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmAddToStream>(s_cache, ModuleNames::NtDll, "WinSqmAddToStream");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmAddToStream(
    NtHandle session,
    std::uint32_t datapointId,
    std::uint32_t count,
    void* entries) noexcept
{
    const auto fn = ResolveWinSqmAddToStream();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(session, datapointId, count, entries);
    return {};
}

/// @brief Exported ntdll routine `WinSqmAddToStreamEx` (manual-audited, ordinal 1828, RVA 0xFA5F0).
/// @param session [in] Source type `HANDLE`.
/// @param datapointId [in] Source type `ULONG`.
/// @param count [in] Source type `ULONG`.
/// @param entries [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnWinSqmAddToStreamEx = void(CBNT_NTAPI*)(
    NtHandle session,
    std::uint32_t datapointId,
    std::uint32_t count,
    void* entries,
    std::uint32_t flags);
/// @brief Dynamically resolves `WinSqmAddToStreamEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmAddToStreamEx, NativeError> ResolveWinSqmAddToStreamEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmAddToStreamEx>(s_cache, ModuleNames::NtDll, "WinSqmAddToStreamEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmAddToStreamEx(
    NtHandle session,
    std::uint32_t datapointId,
    std::uint32_t count,
    void* entries,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveWinSqmAddToStreamEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(session, datapointId, count, entries, flags);
    return {};
}

/// @brief Exported ntdll routine `WinSqmCheckEscalationAddToStreamEx` (manual-audited, ordinal 1829, RVA 0x103330).
/// @param reserved1 [in] Source type `ULONG_PTR`.
/// @param reserved2 [in] Source type `ULONG_PTR`.
/// @param reserved3 [in] Source type `ULONG_PTR`.
/// @param reserved4 [in] Source type `ULONG_PTR`.
/// @param reserved5 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnWinSqmCheckEscalationAddToStreamEx = NtStatus(CBNT_NTAPI*)(
    ULongPtr reserved1,
    ULongPtr reserved2,
    ULongPtr reserved3,
    ULongPtr reserved4,
    ULongPtr reserved5);
/// @brief Dynamically resolves `WinSqmCheckEscalationAddToStreamEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmCheckEscalationAddToStreamEx, NativeError> ResolveWinSqmCheckEscalationAddToStreamEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmCheckEscalationAddToStreamEx>(s_cache, ModuleNames::NtDll, "WinSqmCheckEscalationAddToStreamEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeWinSqmCheckEscalationAddToStreamEx(
    ULongPtr reserved1,
    ULongPtr reserved2,
    ULongPtr reserved3,
    ULongPtr reserved4,
    ULongPtr reserved5) noexcept
{
    const auto fn = ResolveWinSqmCheckEscalationAddToStreamEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reserved1, reserved2, reserved3, reserved4, reserved5);
}

/// @brief Exported ntdll routine `WinSqmCheckEscalationSetDWORD` (manual-audited, ordinal 1830, RVA 0x103330).
/// @param reserved1 [in] Source type `ULONG_PTR`.
/// @param reserved2 [in] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnWinSqmCheckEscalationSetDWORD = NtStatus(CBNT_NTAPI*)(
    ULongPtr reserved1,
    std::uint32_t reserved2,
    std::uint32_t value,
    std::uint32_t flags);
/// @brief Dynamically resolves `WinSqmCheckEscalationSetDWORD` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmCheckEscalationSetDWORD, NativeError> ResolveWinSqmCheckEscalationSetDWORD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmCheckEscalationSetDWORD>(s_cache, ModuleNames::NtDll, "WinSqmCheckEscalationSetDWORD");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeWinSqmCheckEscalationSetDWORD(
    ULongPtr reserved1,
    std::uint32_t reserved2,
    std::uint32_t value,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveWinSqmCheckEscalationSetDWORD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reserved1, reserved2, value, flags);
}

/// @brief Exported ntdll routine `WinSqmCheckEscalationSetDWORD64` (manual-audited, ordinal 1831, RVA 0x103330).
/// @param reserved1 [in] Source type `ULONG_PTR`.
/// @param datapointId [in] Source type `ULONG`.
/// @param value [in] Source type `ULONGLONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnWinSqmCheckEscalationSetDWORD64 = NtStatus(CBNT_NTAPI*)(
    ULongPtr reserved1,
    std::uint32_t datapointId,
    std::uint64_t value,
    std::uint32_t flags);
/// @brief Dynamically resolves `WinSqmCheckEscalationSetDWORD64` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmCheckEscalationSetDWORD64, NativeError> ResolveWinSqmCheckEscalationSetDWORD64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmCheckEscalationSetDWORD64>(s_cache, ModuleNames::NtDll, "WinSqmCheckEscalationSetDWORD64");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeWinSqmCheckEscalationSetDWORD64(
    ULongPtr reserved1,
    std::uint32_t datapointId,
    std::uint64_t value,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveWinSqmCheckEscalationSetDWORD64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reserved1, datapointId, value, flags);
}

/// @brief Exported ntdll routine `WinSqmCheckEscalationSetString` (manual-audited, ordinal 1832, RVA 0x103330).
/// @param reserved1 [in] Source type `ULONG_PTR`.
/// @param datapointId [in] Source type `ULONG`.
/// @param value [in] Source type `PCWSTR`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnWinSqmCheckEscalationSetString = NtStatus(CBNT_NTAPI*)(
    ULongPtr reserved1,
    std::uint32_t datapointId,
    const wchar_t* value,
    std::uint32_t flags);
/// @brief Dynamically resolves `WinSqmCheckEscalationSetString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmCheckEscalationSetString, NativeError> ResolveWinSqmCheckEscalationSetString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmCheckEscalationSetString>(s_cache, ModuleNames::NtDll, "WinSqmCheckEscalationSetString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeWinSqmCheckEscalationSetString(
    ULongPtr reserved1,
    std::uint32_t datapointId,
    const wchar_t* value,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveWinSqmCheckEscalationSetString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reserved1, datapointId, value, flags);
}

/// @brief Exported ntdll routine `WinSqmCommonDatapointDelete` (manual-audited, ordinal 1833, RVA 0x1083D0).
/// @param datapointId [in] Source type `ULONG`.
/// @return `void`.
/// @note Retired SQM stub (SysWOW64 ret 4).
using TFnWinSqmCommonDatapointDelete = void(CBNT_NTAPI*)(std::uint32_t datapointId);
/// @brief Dynamically resolves `WinSqmCommonDatapointDelete` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmCommonDatapointDelete, NativeError> ResolveWinSqmCommonDatapointDelete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmCommonDatapointDelete>(s_cache, ModuleNames::NtDll, "WinSqmCommonDatapointDelete");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmCommonDatapointDelete(std::uint32_t datapointId) noexcept
{
    const auto fn = ResolveWinSqmCommonDatapointDelete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(datapointId);
    return {};
}

/// @brief Exported ntdll routine `WinSqmCommonDatapointSetDWORD` (manual-audited, ordinal 1834, RVA 0x1083D0).
/// @param datapointId [in] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `void`.
/// @note Retired SQM stub (SysWOW64 ret 0Ch).
using TFnWinSqmCommonDatapointSetDWORD = void(CBNT_NTAPI*)(std::uint32_t datapointId, std::uint32_t value, std::uint32_t flags);
/// @brief Dynamically resolves `WinSqmCommonDatapointSetDWORD` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmCommonDatapointSetDWORD, NativeError> ResolveWinSqmCommonDatapointSetDWORD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmCommonDatapointSetDWORD>(s_cache, ModuleNames::NtDll, "WinSqmCommonDatapointSetDWORD");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmCommonDatapointSetDWORD(std::uint32_t datapointId, std::uint32_t value, std::uint32_t flags) noexcept
{
    const auto fn = ResolveWinSqmCommonDatapointSetDWORD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(datapointId, value, flags);
    return {};
}

/// @brief Exported ntdll routine `WinSqmCommonDatapointSetDWORD64` (manual-audited, ordinal 1835, RVA 0x1083D0).
/// @param datapointId [in] Source type `ULONG`.
/// @param value [in] Source type `ULONGLONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `void`.
/// @note Retired SQM stub (SysWOW64 ret 10h: 4+8+4=16B).
using TFnWinSqmCommonDatapointSetDWORD64 = void(CBNT_NTAPI*)(std::uint32_t datapointId, std::uint64_t value, std::uint32_t flags);
/// @brief Dynamically resolves `WinSqmCommonDatapointSetDWORD64` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmCommonDatapointSetDWORD64, NativeError> ResolveWinSqmCommonDatapointSetDWORD64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmCommonDatapointSetDWORD64>(s_cache, ModuleNames::NtDll, "WinSqmCommonDatapointSetDWORD64");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmCommonDatapointSetDWORD64(std::uint32_t datapointId, std::uint64_t value, std::uint32_t flags) noexcept
{
    const auto fn = ResolveWinSqmCommonDatapointSetDWORD64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(datapointId, value, flags);
    return {};
}

/// @brief Exported ntdll routine `WinSqmCommonDatapointSetStreamEx` (manual-audited, ordinal 1836, RVA 0x1083D0).
/// @param datapointId [in] Source type `ULONG`.
/// @param count [in] Source type `ULONG`.
/// @param entries [in] Source type `PVOID`.
/// @param reserved4 [in] Source type `ULONG`.
/// @param reserved5 [in] Source type `ULONG`.
/// @return `void`.
/// @note Retired SQM stub (SysWOW64 ret 14h).
using TFnWinSqmCommonDatapointSetStreamEx = void(CBNT_NTAPI*)(
    std::uint32_t datapointId,
    std::uint32_t count,
    void* entries,
    std::uint32_t reserved4,
    std::uint32_t reserved5);
/// @brief Dynamically resolves `WinSqmCommonDatapointSetStreamEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmCommonDatapointSetStreamEx, NativeError> ResolveWinSqmCommonDatapointSetStreamEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmCommonDatapointSetStreamEx>(s_cache, ModuleNames::NtDll, "WinSqmCommonDatapointSetStreamEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmCommonDatapointSetStreamEx(
    std::uint32_t datapointId,
    std::uint32_t count,
    void* entries,
    std::uint32_t reserved4,
    std::uint32_t reserved5) noexcept
{
    const auto fn = ResolveWinSqmCommonDatapointSetStreamEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(datapointId, count, entries, reserved4, reserved5);
    return {};
}

/// @brief Exported ntdll routine `WinSqmCommonDatapointSetString` (manual-audited, ordinal 1837, RVA 0x1083D0).
/// @param datapointId [in] Source type `ULONG`.
/// @param value [in] Source type `PCWSTR`.
/// @param flags [in] Source type `ULONG`.
/// @return `void`.
/// @note Retired SQM stub (SysWOW64 ret 0Ch).
using TFnWinSqmCommonDatapointSetString = void(CBNT_NTAPI*)(std::uint32_t datapointId, const wchar_t* value, std::uint32_t flags);
/// @brief Dynamically resolves `WinSqmCommonDatapointSetString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmCommonDatapointSetString, NativeError> ResolveWinSqmCommonDatapointSetString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmCommonDatapointSetString>(s_cache, ModuleNames::NtDll, "WinSqmCommonDatapointSetString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmCommonDatapointSetString(std::uint32_t datapointId, const wchar_t* value, std::uint32_t flags) noexcept
{
    const auto fn = ResolveWinSqmCommonDatapointSetString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(datapointId, value, flags);
    return {};
}

/// @brief Exported ntdll routine `WinSqmEndSession` (manual-audited, ordinal 1838, RVA 0xFA5F0).
/// @param session [in] Source type `HANDLE`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnWinSqmEndSession = void(CBNT_NTAPI*)(NtHandle session);
/// @brief Dynamically resolves `WinSqmEndSession` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmEndSession, NativeError> ResolveWinSqmEndSession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmEndSession>(s_cache, ModuleNames::NtDll, "WinSqmEndSession");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmEndSession(NtHandle session) noexcept
{
    const auto fn = ResolveWinSqmEndSession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(session);
    return {};
}

/// @brief Exported ntdll routine `WinSqmEventEnabled` (manual-audited, ordinal 1839, RVA 0x103330).
/// @param reserved1 [in] Source type `ULONG_PTR`.
/// @param reserved2 [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnWinSqmEventEnabled = NtBoolean(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `WinSqmEventEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmEventEnabled, NativeError> ResolveWinSqmEventEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmEventEnabled>(s_cache, ModuleNames::NtDll, "WinSqmEventEnabled");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeWinSqmEventEnabled(ULongPtr reserved1, ULongPtr reserved2) noexcept
{
    const auto fn = ResolveWinSqmEventEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reserved1, reserved2);
}

/// @brief Exported ntdll routine `WinSqmEventWrite` (manual-audited, ordinal 1840, RVA 0x103330).
/// @param reserved1 [in] Source type `ULONG_PTR`.
/// @param reserved2 [in] Source type `ULONG_PTR`.
/// @param reserved3 [in] Source type `ULONG_PTR`.
/// @return `std::uint32_t`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnWinSqmEventWrite = std::uint32_t(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2, ULongPtr reserved3);
/// @brief Dynamically resolves `WinSqmEventWrite` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmEventWrite, NativeError> ResolveWinSqmEventWrite() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmEventWrite>(s_cache, ModuleNames::NtDll, "WinSqmEventWrite");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeWinSqmEventWrite(ULongPtr reserved1, ULongPtr reserved2, ULongPtr reserved3) noexcept
{
    const auto fn = ResolveWinSqmEventWrite();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reserved1, reserved2, reserved3);
}

/// @brief Exported ntdll routine `WinSqmGetEscalationRuleStatus` (manual-audited, ordinal 1841, RVA 0x103330).
/// @param reserved1 [in] Source type `ULONG_PTR`.
/// @param reserved2 [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnWinSqmGetEscalationRuleStatus = NtBoolean(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `WinSqmGetEscalationRuleStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmGetEscalationRuleStatus, NativeError> ResolveWinSqmGetEscalationRuleStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmGetEscalationRuleStatus>(s_cache, ModuleNames::NtDll, "WinSqmGetEscalationRuleStatus");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeWinSqmGetEscalationRuleStatus(ULongPtr reserved1, ULongPtr reserved2) noexcept
{
    const auto fn = ResolveWinSqmGetEscalationRuleStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reserved1, reserved2);
}

/// @brief Exported ntdll routine `WinSqmGetInstrumentationProperty` (clean-room binary inference, ordinal 1842, RVA 0x13ACB0).
/// @param unusedArg1 [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnWinSqmGetInstrumentationProperty = ULongPtr(CBNT_NTAPI*)(
    ULongPtr unusedArg1,
    ULongPtr unusedArg2,
    void* outputPointer,
    void* outputPointer2);
/// @brief Dynamically resolves `WinSqmGetInstrumentationProperty` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmGetInstrumentationProperty, NativeError> ResolveWinSqmGetInstrumentationProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmGetInstrumentationProperty>(s_cache, ModuleNames::NtDll, "WinSqmGetInstrumentationProperty");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeWinSqmGetInstrumentationProperty(
    ULongPtr unusedArg1,
    ULongPtr unusedArg2,
    void* outputPointer,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveWinSqmGetInstrumentationProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedArg1, unusedArg2, outputPointer, outputPointer2);
}

/// @brief Exported ntdll routine `WinSqmIncrementDWORD` (manual-audited, ordinal 1843, RVA 0xFA5F0).
/// @param session [in] Source type `HANDLE`.
/// @param datapointId [in] Source type `ULONG`.
/// @param increment [in] Source type `ULONG`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
/// @note Win32 callers: `crypt32!I_PFXImportCertStoreEx`, `crypt32!PFXExportCertStoreEx`, `rpcrt4!NdrRpcSsEnableAllocate`, `rpcrt4!NdrStubCall2`, `wlanapi!WlanSetFilterList`, `wlanapi!WlanSetProfilePosition`
using TFnWinSqmIncrementDWORD = void(CBNT_NTAPI*)(NtHandle session, std::uint32_t datapointId, std::uint32_t increment);
/// @brief Dynamically resolves `WinSqmIncrementDWORD` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmIncrementDWORD, NativeError> ResolveWinSqmIncrementDWORD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmIncrementDWORD>(s_cache, ModuleNames::NtDll, "WinSqmIncrementDWORD");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmIncrementDWORD(NtHandle session, std::uint32_t datapointId, std::uint32_t increment) noexcept
{
    const auto fn = ResolveWinSqmIncrementDWORD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(session, datapointId, increment);
    return {};
}

/// @brief Exported ntdll routine `WinSqmIsOptedIn` (clean-room binary inference, ordinal 1844, RVA 0x103330).
/// @return `void`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnWinSqmIsOptedIn = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `WinSqmIsOptedIn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmIsOptedIn, NativeError> ResolveWinSqmIsOptedIn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmIsOptedIn>(s_cache, ModuleNames::NtDll, "WinSqmIsOptedIn");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmIsOptedIn() noexcept
{
    const auto fn = ResolveWinSqmIsOptedIn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `WinSqmIsOptedInEx` (manual-audited, ordinal 1845, RVA 0x103330).
/// @param flags [in] Source type `ULONG`.
/// @return `NtBoolean`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnWinSqmIsOptedInEx = NtBoolean(CBNT_NTAPI*)(std::uint32_t flags);
/// @brief Dynamically resolves `WinSqmIsOptedInEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmIsOptedInEx, NativeError> ResolveWinSqmIsOptedInEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmIsOptedInEx>(s_cache, ModuleNames::NtDll, "WinSqmIsOptedInEx");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeWinSqmIsOptedInEx(std::uint32_t flags) noexcept
{
    const auto fn = ResolveWinSqmIsOptedInEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}

/// @brief Exported ntdll routine `WinSqmIsSessionDisabled` (manual-audited, ordinal 1846, RVA 0x1083D0).
/// @param session [in] Source type `HANDLE`.
/// @return `NtBoolean`.
/// @note Retired SQM stub (SysWOW64 ret 4).
using TFnWinSqmIsSessionDisabled = NtBoolean(CBNT_NTAPI*)(NtHandle session);
/// @brief Dynamically resolves `WinSqmIsSessionDisabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmIsSessionDisabled, NativeError> ResolveWinSqmIsSessionDisabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmIsSessionDisabled>(s_cache, ModuleNames::NtDll, "WinSqmIsSessionDisabled");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeWinSqmIsSessionDisabled(NtHandle session) noexcept
{
    const auto fn = ResolveWinSqmIsSessionDisabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(session);
}

/// @brief Exported ntdll routine `WinSqmSetDWORD` (manual-audited, ordinal 1847, RVA 0xFA5F0).
/// @param session [in] Source type `HANDLE`.
/// @param datapointId [in] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnWinSqmSetDWORD = void(CBNT_NTAPI*)(NtHandle session, std::uint32_t datapointId, std::uint32_t value);
/// @brief Dynamically resolves `WinSqmSetDWORD` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmSetDWORD, NativeError> ResolveWinSqmSetDWORD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmSetDWORD>(s_cache, ModuleNames::NtDll, "WinSqmSetDWORD");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmSetDWORD(NtHandle session, std::uint32_t datapointId, std::uint32_t value) noexcept
{
    const auto fn = ResolveWinSqmSetDWORD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(session, datapointId, value);
    return {};
}

/// @brief Exported ntdll routine `WinSqmSetDWORD64` (manual-audited, ordinal 1848, RVA 0xFA5F0).
/// @param session [in] Source type `HANDLE`.
/// @param datapointId [in] Source type `ULONG`.
/// @param value [in] Source type `ULONGLONG`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnWinSqmSetDWORD64 = void(CBNT_NTAPI*)(NtHandle session, std::uint32_t datapointId, std::uint64_t value);
/// @brief Dynamically resolves `WinSqmSetDWORD64` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmSetDWORD64, NativeError> ResolveWinSqmSetDWORD64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmSetDWORD64>(s_cache, ModuleNames::NtDll, "WinSqmSetDWORD64");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmSetDWORD64(NtHandle session, std::uint32_t datapointId, std::uint64_t value) noexcept
{
    const auto fn = ResolveWinSqmSetDWORD64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(session, datapointId, value);
    return {};
}

/// @brief Exported ntdll routine `WinSqmSetEscalationInfo` (manual-audited, ordinal 1849, RVA 0x1083D0).
/// @param reserved1 [in] Source type `ULONG_PTR`.
/// @param reserved2 [in] Source type `ULONG_PTR`.
/// @param reserved3 [in] Source type `ULONG_PTR`.
/// @param reserved4 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Retired SQM stub (SysWOW64 ret 10h).
using TFnWinSqmSetEscalationInfo = NtStatus(CBNT_NTAPI*)(
    ULongPtr reserved1,
    ULongPtr reserved2,
    ULongPtr reserved3,
    ULongPtr reserved4);
/// @brief Dynamically resolves `WinSqmSetEscalationInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmSetEscalationInfo, NativeError> ResolveWinSqmSetEscalationInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmSetEscalationInfo>(s_cache, ModuleNames::NtDll, "WinSqmSetEscalationInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeWinSqmSetEscalationInfo(
    ULongPtr reserved1,
    ULongPtr reserved2,
    ULongPtr reserved3,
    ULongPtr reserved4) noexcept
{
    const auto fn = ResolveWinSqmSetEscalationInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reserved1, reserved2, reserved3, reserved4);
}

/// @brief Exported ntdll routine `WinSqmSetIfMaxDWORD` (manual-audited, ordinal 1850, RVA 0xFA5F0).
/// @param session [in] Source type `HANDLE`.
/// @param datapointId [in] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnWinSqmSetIfMaxDWORD = void(CBNT_NTAPI*)(NtHandle session, std::uint32_t datapointId, std::uint32_t value);
/// @brief Dynamically resolves `WinSqmSetIfMaxDWORD` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmSetIfMaxDWORD, NativeError> ResolveWinSqmSetIfMaxDWORD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmSetIfMaxDWORD>(s_cache, ModuleNames::NtDll, "WinSqmSetIfMaxDWORD");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmSetIfMaxDWORD(NtHandle session, std::uint32_t datapointId, std::uint32_t value) noexcept
{
    const auto fn = ResolveWinSqmSetIfMaxDWORD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(session, datapointId, value);
    return {};
}

/// @brief Exported ntdll routine `WinSqmSetIfMinDWORD` (manual-audited, ordinal 1851, RVA 0xFA5F0).
/// @param session [in] Source type `HANDLE`.
/// @param datapointId [in] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnWinSqmSetIfMinDWORD = void(CBNT_NTAPI*)(NtHandle session, std::uint32_t datapointId, std::uint32_t value);
/// @brief Dynamically resolves `WinSqmSetIfMinDWORD` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmSetIfMinDWORD, NativeError> ResolveWinSqmSetIfMinDWORD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmSetIfMinDWORD>(s_cache, ModuleNames::NtDll, "WinSqmSetIfMinDWORD");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmSetIfMinDWORD(NtHandle session, std::uint32_t datapointId, std::uint32_t value) noexcept
{
    const auto fn = ResolveWinSqmSetIfMinDWORD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(session, datapointId, value);
    return {};
}

/// @brief Exported ntdll routine `WinSqmSetString` (manual-audited, ordinal 1852, RVA 0xFA5F0).
/// @param session [in] Source type `HANDLE`.
/// @param datapointId [in] Source type `ULONG`.
/// @param value [in] Source type `PCWSTR`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnWinSqmSetString = void(CBNT_NTAPI*)(NtHandle session, std::uint32_t datapointId, const wchar_t* value);
/// @brief Dynamically resolves `WinSqmSetString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmSetString, NativeError> ResolveWinSqmSetString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmSetString>(s_cache, ModuleNames::NtDll, "WinSqmSetString");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmSetString(NtHandle session, std::uint32_t datapointId, const wchar_t* value) noexcept
{
    const auto fn = ResolveWinSqmSetString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(session, datapointId, value);
    return {};
}

/// @brief Exported ntdll routine `WinSqmStartSession` (manual-audited, ordinal 1853, RVA 0x10D710).
/// @param guid [in] Source type `const GUID*`.
/// @param sessionId [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtHandle`.
/// @note Retired SQM stub (SysWOW64 ret 0Ch).
using TFnWinSqmStartSession = NtHandle(CBNT_NTAPI*)(const GUID* guid, std::uint32_t sessionId, std::uint32_t flags);
/// @brief Dynamically resolves `WinSqmStartSession` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmStartSession, NativeError> ResolveWinSqmStartSession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmStartSession>(s_cache, ModuleNames::NtDll, "WinSqmStartSession");
}
[[nodiscard]] inline std::expected<NtHandle, NativeError> InvokeWinSqmStartSession(const GUID* guid, std::uint32_t sessionId, std::uint32_t flags) noexcept
{
    const auto fn = ResolveWinSqmStartSession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(guid, sessionId, flags);
}

/// @brief Exported ntdll routine `WinSqmStartSessionForPartner` (manual-audited, ordinal 1854, RVA 0x10D710).
/// @param guid [in] Source type `const GUID*`.
/// @param sessionId [in] Source type `ULONG`.
/// @param partnerId [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtHandle`.
/// @note Retired SQM stub (SysWOW64 ret 10h).
using TFnWinSqmStartSessionForPartner = NtHandle(CBNT_NTAPI*)(
    const GUID* guid,
    std::uint32_t sessionId,
    std::uint32_t partnerId,
    std::uint32_t flags);
/// @brief Dynamically resolves `WinSqmStartSessionForPartner` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmStartSessionForPartner, NativeError> ResolveWinSqmStartSessionForPartner() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmStartSessionForPartner>(s_cache, ModuleNames::NtDll, "WinSqmStartSessionForPartner");
}
[[nodiscard]] inline std::expected<NtHandle, NativeError> InvokeWinSqmStartSessionForPartner(
    const GUID* guid,
    std::uint32_t sessionId,
    std::uint32_t partnerId,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveWinSqmStartSessionForPartner();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(guid, sessionId, partnerId, flags);
}

/// @brief Exported ntdll routine `WinSqmStartSqmOptinListener` (clean-room binary inference, ordinal 1855, RVA 0x103330).
/// @return `void`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnWinSqmStartSqmOptinListener = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `WinSqmStartSqmOptinListener` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnWinSqmStartSqmOptinListener, NativeError> ResolveWinSqmStartSqmOptinListener() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnWinSqmStartSqmOptinListener>(s_cache, ModuleNames::NtDll, "WinSqmStartSqmOptinListener");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeWinSqmStartSqmOptinListener() noexcept
{
    const auto fn = ResolveWinSqmStartSqmOptinListener();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

} // namespace CbNt::Native
