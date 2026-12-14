#pragma once

/// @file NtEtw.h
/// @brief ntdll Event Tracing for Windows (Etw*/Evt*) provider, logger, and event exports.
/// @note Contains 40 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Exported ntdll routine `EtwCheckCoverage` (clean-room binary inference, ordinal 63, RVA 0x108310).
/// @param processInformationClass [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!SetProcessInformation`
using TFnEtwCheckCoverage = NtStatus(CBNT_NTAPI*)(void* processInformationClass);
/// @brief Dynamically resolves `EtwCheckCoverage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwCheckCoverage, NativeError> ResolveEtwCheckCoverage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwCheckCoverage>(s_cache, ModuleNames::NtDll, "EtwCheckCoverage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeEtwCheckCoverage(void* processInformationClass) noexcept
{
    const auto fn = ResolveEtwCheckCoverage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processInformationClass);
}

/// @brief Exported ntdll routine `EtwCreateTraceInstanceId` (manual-audited, ordinal 64, RVA 0x15F790).
/// @param regHandle [in] Source type `HANDLE`.
/// @param instInfo [in,out] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note Official Win11 SDK shared/evntrace.h CreateTraceInstanceId forwarder target.
using TFnEtwCreateTraceInstanceId = std::uint32_t(CBNT_NTAPI*)(NtHandle regHandle, void* instInfo);
/// @brief Dynamically resolves `EtwCreateTraceInstanceId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwCreateTraceInstanceId, NativeError> ResolveEtwCreateTraceInstanceId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwCreateTraceInstanceId>(s_cache, ModuleNames::NtDll, "EtwCreateTraceInstanceId");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwCreateTraceInstanceId(NtHandle regHandle, void* instInfo) noexcept
{
    const auto fn = ResolveEtwCreateTraceInstanceId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, instInfo);
}

/// @brief Exported ntdll routine `EtwDeliverDataBlock` (clean-room binary inference, ordinal 65, RVA 0x92490).
/// @param outputValue [in,out] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtTraceControl`
/// @note Win32 callers: `sechost!EnableTraceEx2`
using TFnEtwDeliverDataBlock = NtStatus(CBNT_NTAPI*)(std::uint32_t* outputValue);
/// @brief Dynamically resolves `EtwDeliverDataBlock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwDeliverDataBlock, NativeError> ResolveEtwDeliverDataBlock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwDeliverDataBlock>(s_cache, ModuleNames::NtDll, "EtwDeliverDataBlock");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeEtwDeliverDataBlock(std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveEtwDeliverDataBlock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputValue);
}

/// @brief Exported ntdll routine `EtwEnumerateProcessRegGuids` (clean-room binary inference, ordinal 66, RVA 0x15F650).
/// @param outBuffer [in] Source type `PVOID`.
/// @param outBufferSize [in] Source type `ULONG`.
/// @param traceQueryInfoClass [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `sechost!EnumerateTraceGuidsEx`
using TFnEtwEnumerateProcessRegGuids = NtStatus(CBNT_NTAPI*)(void* outBuffer, std::uint32_t outBufferSize, void* traceQueryInfoClass);
/// @brief Dynamically resolves `EtwEnumerateProcessRegGuids` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEnumerateProcessRegGuids, NativeError> ResolveEtwEnumerateProcessRegGuids() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEnumerateProcessRegGuids>(s_cache, ModuleNames::NtDll, "EtwEnumerateProcessRegGuids");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeEtwEnumerateProcessRegGuids(void* outBuffer, std::uint32_t outBufferSize, void* traceQueryInfoClass) noexcept
{
    const auto fn = ResolveEtwEnumerateProcessRegGuids();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outBuffer, outBufferSize, traceQueryInfoClass);
}

/// @brief Exported ntdll routine `EtwEventActivityIdControl` (clean-room binary inference, ordinal 67, RVA 0x91850).
/// @param controlCode [in] Source type `ULONG`.
/// @param guid [in,out,optional] Source type `GUID*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceControl`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`, `rpcrt4!Ndr64AsyncClientCall`, `rpcrt4!NdrAsyncClientCall`, `rpcrt4!NdrpClientCall2`, `rpcrt4!RpcAsyncAbortCall`, `winhttp!WinHttpCloseHandle`
using TFnEtwEventActivityIdControl = NtStatus(CBNT_NTAPI*)(std::uint32_t controlCode, GUID* guid);
/// @brief Dynamically resolves `EtwEventActivityIdControl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEventActivityIdControl, NativeError> ResolveEtwEventActivityIdControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEventActivityIdControl>(s_cache, ModuleNames::NtDll, "EtwEventActivityIdControl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeEtwEventActivityIdControl(std::uint32_t controlCode, GUID* guid) noexcept
{
    const auto fn = ResolveEtwEventActivityIdControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(controlCode, guid);
}

/// @brief Exported ntdll routine `EtwEventEnabled` (PDB-IPI-verified, ordinal 68, RVA 0xD0070).
/// @param unsignedlonglong [in] Source type `ULONG64`.
/// @param eventDescriptor [in,optional] Source type `const void*`.
/// @return `std::uint8_t`.
/// @note Win32 callers: `kernel32!NotifyUILanguageChange`, `ws2_32!GetAddrInfoExW`, `ws2_32!GetAddrInfoW`
using TFnEtwEventEnabled = std::uint8_t(CBNT_NTAPI*)(std::uint64_t unsignedlonglong, const void* eventDescriptor);
/// @brief Dynamically resolves `EtwEventEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEventEnabled, NativeError> ResolveEtwEventEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEventEnabled>(s_cache, ModuleNames::NtDll, "EtwEventEnabled");
}
[[nodiscard]] inline std::expected<std::uint8_t, NativeError> InvokeEtwEventEnabled(std::uint64_t unsignedlonglong, const void* eventDescriptor) noexcept
{
    const auto fn = ResolveEtwEventEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unsignedlonglong, eventDescriptor);
}

/// @brief Exported ntdll routine `EtwEventProviderEnabled` (manual-audited, ordinal 69, RVA 0x90970).
/// @param regHandle [in] Source type `REGHANDLE`.
/// @param level [in] Source type `UCHAR`.
/// @param keyword [in] Source type `ULONGLONG`.
/// @return `NtBoolean`.
/// @note Official Win11 SDK shared/evntprov.h EventProviderEnabled alias; wntdll.pdb `_EtwEventProviderEnabled@20` (8+4+8=20B).
using TFnEtwEventProviderEnabled = NtBoolean(CBNT_NTAPI*)(std::uint64_t regHandle, std::uint8_t level, std::uint64_t keyword);
/// @brief Dynamically resolves `EtwEventProviderEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEventProviderEnabled, NativeError> ResolveEtwEventProviderEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEventProviderEnabled>(s_cache, ModuleNames::NtDll, "EtwEventProviderEnabled");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeEtwEventProviderEnabled(std::uint64_t regHandle, std::uint8_t level, std::uint64_t keyword) noexcept
{
    const auto fn = ResolveEtwEventProviderEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, level, keyword);
}

/// @brief Exported ntdll routine `EtwEventRegister` (clean-room binary inference, ordinal 70, RVA 0x90A50).
/// @param providerId [in] Source type `const GUID*`.
/// @param enableCallback [in] Source type `PVOID`.
/// @param callbackContext [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtTraceControl`
/// @note Win32 callers: `kernel32!NotifyUILanguageChange`
using TFnEtwEventRegister = NtStatus(CBNT_NTAPI*)(
    const GUID* providerId,
    void* enableCallback,
    void* callbackContext,
    void* outputPointer);
/// @brief Dynamically resolves `EtwEventRegister` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEventRegister, NativeError> ResolveEtwEventRegister() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEventRegister>(s_cache, ModuleNames::NtDll, "EtwEventRegister");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeEtwEventRegister(
    const GUID* providerId,
    void* enableCallback,
    void* callbackContext,
    void* outputPointer) noexcept
{
    const auto fn = ResolveEtwEventRegister();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(providerId, enableCallback, callbackContext, outputPointer);
}

/// @brief Exported ntdll routine `EtwEventSetInformation` (manual-audited, ordinal 71, RVA 0x108270).
/// @param regHandle [in] Source type `REGHANDLE`.
/// @param informationClass [in] Source type `ULONG`.
/// @param eventInformation [in,optional] Source type `PVOID`.
/// @param informationLength [in] Source type `ULONG`.
/// @return `std::uint32_t`.
/// @note Official Win11 SDK shared/evntprov.h EventSetInformation alias; wntdll.pdb `_EtwEventSetInformation@20` (8+4+4+4=20B).
/// @note Kernel path: `NtTraceControl`
using TFnEtwEventSetInformation = std::uint32_t(CBNT_NTAPI*)(
    std::uint64_t regHandle,
    std::uint32_t informationClass,
    void* eventInformation,
    std::uint32_t informationLength);
/// @brief Dynamically resolves `EtwEventSetInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEventSetInformation, NativeError> ResolveEtwEventSetInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEventSetInformation>(s_cache, ModuleNames::NtDll, "EtwEventSetInformation");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwEventSetInformation(
    std::uint64_t regHandle,
    std::uint32_t informationClass,
    void* eventInformation,
    std::uint32_t informationLength) noexcept
{
    const auto fn = ResolveEtwEventSetInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, informationClass, eventInformation, informationLength);
}

/// @brief Exported ntdll routine `EtwEventUnregister` (manual-audited, ordinal 72, RVA 0xF7310).
/// @param regHandle [in] Source type `REGHANDLE`.
/// @return `std::uint32_t`.
/// @note Official Win11 SDK shared/evntprov.h EventUnregister alias; wntdll.pdb `_EtwEventUnregister@8` (8B).
/// @note Kernel path: `NtClose`
/// @note Win32 callers: `kernel32!NotifyUILanguageChange`
using TFnEtwEventUnregister = std::uint32_t(CBNT_NTAPI*)(std::uint64_t regHandle);
/// @brief Dynamically resolves `EtwEventUnregister` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEventUnregister, NativeError> ResolveEtwEventUnregister() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEventUnregister>(s_cache, ModuleNames::NtDll, "EtwEventUnregister");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwEventUnregister(std::uint64_t regHandle) noexcept
{
    const auto fn = ResolveEtwEventUnregister();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle);
}

/// @brief Exported ntdll routine `EtwEventWrite` (manual-audited, ordinal 73, RVA 0x8B220).
/// @param regHandle [in] Source type `REGHANDLE`.
/// @param eventDescriptor [in,optional] Source type `const void*`.
/// @param userDataCount [in] Source type `ULONG`.
/// @param userData [in,optional] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note Official Win11 SDK shared/evntprov.h EventWrite alias; wntdll.pdb `_EtwEventWrite@20` (8+4+4+4=20B).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceEvent`
/// @note Win32 callers: `kernel32!NotifyUILanguageChange`, `ws2_32!GetAddrInfoExW`, `ws2_32!GetAddrInfoW`
using TFnEtwEventWrite = std::uint32_t(CBNT_NTAPI*)(
    std::uint64_t regHandle,
    const void* eventDescriptor,
    std::uint32_t userDataCount,
    void* userData);
/// @brief Dynamically resolves `EtwEventWrite` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEventWrite, NativeError> ResolveEtwEventWrite() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEventWrite>(s_cache, ModuleNames::NtDll, "EtwEventWrite");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwEventWrite(
    std::uint64_t regHandle,
    const void* eventDescriptor,
    std::uint32_t userDataCount,
    void* userData) noexcept
{
    const auto fn = ResolveEtwEventWrite();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, eventDescriptor, userDataCount, userData);
}

/// @brief Exported ntdll routine `EtwEventWriteEndScenario` (manual-audited, ordinal 74, RVA 0xCFD30).
/// @param regHandle [in] Source type `REGHANDLE`.
/// @param eventDescriptor [in,optional] Source type `const void*`.
/// @param userDataCount [in] Source type `ULONG`.
/// @param userData [in,optional] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note Verified against shared/evntprov.h EventWrite + wntdll.pdb `_EtwEventWriteEndScenario@20` (8+4+4+4=20B).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`
using TFnEtwEventWriteEndScenario = std::uint32_t(CBNT_NTAPI*)(
    std::uint64_t regHandle,
    const void* eventDescriptor,
    std::uint32_t userDataCount,
    void* userData);
/// @brief Dynamically resolves `EtwEventWriteEndScenario` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEventWriteEndScenario, NativeError> ResolveEtwEventWriteEndScenario() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEventWriteEndScenario>(s_cache, ModuleNames::NtDll, "EtwEventWriteEndScenario");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwEventWriteEndScenario(
    std::uint64_t regHandle,
    const void* eventDescriptor,
    std::uint32_t userDataCount,
    void* userData) noexcept
{
    const auto fn = ResolveEtwEventWriteEndScenario();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, eventDescriptor, userDataCount, userData);
}

/// @brief Exported ntdll routine `EtwEventWriteEx` (manual-audited, ordinal 75, RVA 0x89F40).
/// @param regHandle [in] Source type `REGHANDLE`.
/// @param eventDescriptor [in] Source type `const void*`.
/// @param filter [in] Source type `ULONG64`.
/// @param flags [in] Source type `ULONG`.
/// @param activityId [in,optional] Source type `const GUID*`.
/// @param relatedActivityId [in,optional] Source type `const GUID*`.
/// @param userDataCount [in] Source type `ULONG`.
/// @param userData [in,optional] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note Official Win11 SDK shared/evntprov.h EventWriteEx alias; wntdll.pdb `_EtwEventWriteEx@40` (8+4+8+4+4+4+4+4=40B).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceEvent`
using TFnEtwEventWriteEx = std::uint32_t(CBNT_NTAPI*)(
    std::uint64_t regHandle,
    const void* eventDescriptor,
    std::uint64_t filter,
    std::uint32_t flags,
    const GUID* activityId,
    const GUID* relatedActivityId,
    std::uint32_t userDataCount,
    void* userData);
/// @brief Dynamically resolves `EtwEventWriteEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEventWriteEx, NativeError> ResolveEtwEventWriteEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEventWriteEx>(s_cache, ModuleNames::NtDll, "EtwEventWriteEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwEventWriteEx(
    std::uint64_t regHandle,
    const void* eventDescriptor,
    std::uint64_t filter,
    std::uint32_t flags,
    const GUID* activityId,
    const GUID* relatedActivityId,
    std::uint32_t userDataCount,
    void* userData) noexcept
{
    const auto fn = ResolveEtwEventWriteEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, eventDescriptor, filter, flags, activityId, relatedActivityId, userDataCount, userData);
}

/// @brief Exported ntdll routine `EtwEventWriteFull` (manual-audited, ordinal 76, RVA 0x8A010).
/// @param regHandle [in] Source type `REGHANDLE`.
/// @param eventDescriptor [in] Source type `const void*`.
/// @param eventProperty [in] Source type `USHORT`.
/// @param activityId [in,optional] Source type `const GUID*`.
/// @param relatedActivityId [in,optional] Source type `const GUID*`.
/// @param userDataCount [in] Source type `ULONG`.
/// @param userData [in,optional] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note Official MicrosoftDocs DevNotes/etweventwritefull.md + wntdll.pdb `_EtwEventWriteFull@32` (8+4+4+4+4+4+4=32B).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceEvent`
using TFnEtwEventWriteFull = std::uint32_t(CBNT_NTAPI*)(
    std::uint64_t regHandle,
    const void* eventDescriptor,
    std::uint16_t eventProperty,
    const GUID* activityId,
    const GUID* relatedActivityId,
    std::uint32_t userDataCount,
    void* userData);
/// @brief Dynamically resolves `EtwEventWriteFull` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEventWriteFull, NativeError> ResolveEtwEventWriteFull() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEventWriteFull>(s_cache, ModuleNames::NtDll, "EtwEventWriteFull");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwEventWriteFull(
    std::uint64_t regHandle,
    const void* eventDescriptor,
    std::uint16_t eventProperty,
    const GUID* activityId,
    const GUID* relatedActivityId,
    std::uint32_t userDataCount,
    void* userData) noexcept
{
    const auto fn = ResolveEtwEventWriteFull();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, eventDescriptor, eventProperty, activityId, relatedActivityId, userDataCount, userData);
}

/// @brief Exported ntdll routine `EtwEventWriteNoRegistration` (clean-room binary inference, ordinal 77, RVA 0x821B0).
/// @param traceRegistrationHandle [in,optional] Source type `HANDLE`.
/// @param eventDescriptor [in] Source type `const void*`.
/// @param eventDescriptorLength [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtTraceEvent`
/// @note Win32 callers: `kernelbase!CveEventWrite`
using TFnEtwEventWriteNoRegistration = NtStatus(CBNT_NTAPI*)(
    NtHandle traceRegistrationHandle,
    const void* eventDescriptor,
    ULongPtr eventDescriptorLength,
    ULongPtr length);
/// @brief Dynamically resolves `EtwEventWriteNoRegistration` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEventWriteNoRegistration, NativeError> ResolveEtwEventWriteNoRegistration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEventWriteNoRegistration>(s_cache, ModuleNames::NtDll, "EtwEventWriteNoRegistration");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeEtwEventWriteNoRegistration(
    NtHandle traceRegistrationHandle,
    const void* eventDescriptor,
    ULongPtr eventDescriptorLength,
    ULongPtr length) noexcept
{
    const auto fn = ResolveEtwEventWriteNoRegistration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceRegistrationHandle, eventDescriptor, eventDescriptorLength, length);
}

/// @brief Exported ntdll routine `EtwEventWriteStartScenario` (manual-audited, ordinal 78, RVA 0xCFE70).
/// @param regHandle [in] Source type `REGHANDLE`.
/// @param eventDescriptor [in,optional] Source type `const void*`.
/// @param userDataCount [in] Source type `ULONG`.
/// @param userData [in,optional] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note Verified against shared/evntprov.h EventWrite + wntdll.pdb `_EtwEventWriteStartScenario@20` (8+4+4+4=20B).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`
using TFnEtwEventWriteStartScenario = std::uint32_t(CBNT_NTAPI*)(
    std::uint64_t regHandle,
    const void* eventDescriptor,
    std::uint32_t userDataCount,
    void* userData);
/// @brief Dynamically resolves `EtwEventWriteStartScenario` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEventWriteStartScenario, NativeError> ResolveEtwEventWriteStartScenario() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEventWriteStartScenario>(s_cache, ModuleNames::NtDll, "EtwEventWriteStartScenario");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwEventWriteStartScenario(
    std::uint64_t regHandle,
    const void* eventDescriptor,
    std::uint32_t userDataCount,
    void* userData) noexcept
{
    const auto fn = ResolveEtwEventWriteStartScenario();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, eventDescriptor, userDataCount, userData);
}

/// @brief Exported ntdll routine `EtwEventWriteString` (manual-audited, ordinal 79, RVA 0x904C0).
/// @param regHandle [in] Source type `REGHANDLE`.
/// @param level [in] Source type `UCHAR`.
/// @param keyword [in] Source type `ULONGLONG`.
/// @param string [in,optional] Source type `PCWSTR`.
/// @return `std::uint32_t`.
/// @note Official Win11 SDK shared/evntprov.h EventWriteString alias; wntdll.pdb `_EtwEventWriteString@24` (8+4+8+4=24B).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceEvent`
using TFnEtwEventWriteString = std::uint32_t(CBNT_NTAPI*)(
    std::uint64_t regHandle,
    std::uint8_t level,
    std::uint64_t keyword,
    const wchar_t* string);
/// @brief Dynamically resolves `EtwEventWriteString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEventWriteString, NativeError> ResolveEtwEventWriteString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEventWriteString>(s_cache, ModuleNames::NtDll, "EtwEventWriteString");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwEventWriteString(
    std::uint64_t regHandle,
    std::uint8_t level,
    std::uint64_t keyword,
    const wchar_t* string) noexcept
{
    const auto fn = ResolveEtwEventWriteString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, level, keyword, string);
}

/// @brief Exported ntdll routine `EtwEventWriteTransfer` (manual-audited, ordinal 80, RVA 0x8B520).
/// @param regHandle [in] Source type `REGHANDLE`.
/// @param eventDescriptor [in,optional] Source type `const void*`.
/// @param activityId [in,optional] Source type `const GUID*`.
/// @param relatedActivityId [in,optional] Source type `const GUID*`.
/// @param userDataCount [in] Source type `ULONG`.
/// @param userData [in,optional] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note Official Win11 SDK shared/evntprov.h EventWriteTransfer alias; wntdll.pdb `_EtwEventWriteTransfer@28` (8+4+4+4+4+4=28B).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceEvent`
using TFnEtwEventWriteTransfer = std::uint32_t(CBNT_NTAPI*)(
    std::uint64_t regHandle,
    const void* eventDescriptor,
    const GUID* activityId,
    const GUID* relatedActivityId,
    std::uint32_t userDataCount,
    void* userData);
/// @brief Dynamically resolves `EtwEventWriteTransfer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwEventWriteTransfer, NativeError> ResolveEtwEventWriteTransfer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwEventWriteTransfer>(s_cache, ModuleNames::NtDll, "EtwEventWriteTransfer");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwEventWriteTransfer(
    std::uint64_t regHandle,
    const void* eventDescriptor,
    const GUID* activityId,
    const GUID* relatedActivityId,
    std::uint32_t userDataCount,
    void* userData) noexcept
{
    const auto fn = ResolveEtwEventWriteTransfer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, eventDescriptor, activityId, relatedActivityId, userDataCount, userData);
}

/// @brief Exported ntdll routine `EtwGetTraceEnableFlags` (manual-audited, ordinal 81, RVA 0xF00E0).
/// @param traceHandle [in] Source type `ULONG64`.
/// @return `std::uint32_t`.
/// @note Official Win11 SDK shared/evntrace.h GetTraceEnableFlags forwarder target (SysWOW64 ret 8).
using TFnEtwGetTraceEnableFlags = std::uint32_t(CBNT_NTAPI*)(std::uint64_t traceHandle);
/// @brief Dynamically resolves `EtwGetTraceEnableFlags` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwGetTraceEnableFlags, NativeError> ResolveEtwGetTraceEnableFlags() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwGetTraceEnableFlags>(s_cache, ModuleNames::NtDll, "EtwGetTraceEnableFlags");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwGetTraceEnableFlags(std::uint64_t traceHandle) noexcept
{
    const auto fn = ResolveEtwGetTraceEnableFlags();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceHandle);
}

/// @brief Exported ntdll routine `EtwGetTraceEnableLevel` (manual-audited, ordinal 82, RVA 0xF0090).
/// @param traceHandle [in] Source type `ULONG64`.
/// @return `std::uint8_t`.
/// @note Official Win11 SDK shared/evntrace.h GetTraceEnableLevel forwarder target (SysWOW64 ret 8).
using TFnEtwGetTraceEnableLevel = std::uint8_t(CBNT_NTAPI*)(std::uint64_t traceHandle);
/// @brief Dynamically resolves `EtwGetTraceEnableLevel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwGetTraceEnableLevel, NativeError> ResolveEtwGetTraceEnableLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwGetTraceEnableLevel>(s_cache, ModuleNames::NtDll, "EtwGetTraceEnableLevel");
}
[[nodiscard]] inline std::expected<std::uint8_t, NativeError> InvokeEtwGetTraceEnableLevel(std::uint64_t traceHandle) noexcept
{
    const auto fn = ResolveEtwGetTraceEnableLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceHandle);
}

/// @brief Exported ntdll routine `EtwGetTraceLoggerHandle` (manual-audited, ordinal 83, RVA 0xF0020).
/// @param buffer [in,optional] Source type `PVOID`.
/// @return `std::uint64_t`.
/// @note Official Win11 SDK shared/evntrace.h GetTraceLoggerHandle target (returns 64-bit TRACEHANDLE; caught 32-bit NTSTATUS truncation via Proof Layer 3!).
using TFnEtwGetTraceLoggerHandle = std::uint64_t(CBNT_NTAPI*)(void* buffer);
/// @brief Dynamically resolves `EtwGetTraceLoggerHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwGetTraceLoggerHandle, NativeError> ResolveEtwGetTraceLoggerHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwGetTraceLoggerHandle>(s_cache, ModuleNames::NtDll, "EtwGetTraceLoggerHandle");
}
[[nodiscard]] inline std::expected<std::uint64_t, NativeError> InvokeEtwGetTraceLoggerHandle(void* buffer) noexcept
{
    const auto fn = ResolveEtwGetTraceLoggerHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer);
}

/// @brief Exported ntdll routine `EtwLogTraceEvent` (manual-audited, ordinal 84, RVA 0xE2480).
/// @param sessionHandle [in] Source type `ULONGLONG`.
/// @param eventTrace [in,optional] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note TRACEHANDLE (8B) + PEVENT_TRACE_HEADER (4B) = 12B (SysWOW64 ret 0Ch).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`
using TFnEtwLogTraceEvent = std::uint32_t(CBNT_NTAPI*)(std::uint64_t sessionHandle, void* eventTrace);
/// @brief Dynamically resolves `EtwLogTraceEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwLogTraceEvent, NativeError> ResolveEtwLogTraceEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwLogTraceEvent>(s_cache, ModuleNames::NtDll, "EtwLogTraceEvent");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwLogTraceEvent(std::uint64_t sessionHandle, void* eventTrace) noexcept
{
    const auto fn = ResolveEtwLogTraceEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sessionHandle, eventTrace);
}

/// @brief Exported ntdll routine `EtwNotificationRegister` (clean-room binary inference, ordinal 85, RVA 0x90AA0).
/// @param inputBuffer [in,optional] Source type `const ULONG64*`.
/// @param inputBufferLength [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtTraceControl`
using TFnEtwNotificationRegister = NtStatus(CBNT_NTAPI*)(
    const std::uint64_t* inputBuffer,
    ULongPtr inputBufferLength,
    ULongPtr length,
    ULongPtr parameter,
    void* outputPointer);
/// @brief Dynamically resolves `EtwNotificationRegister` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwNotificationRegister, NativeError> ResolveEtwNotificationRegister() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwNotificationRegister>(s_cache, ModuleNames::NtDll, "EtwNotificationRegister");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeEtwNotificationRegister(
    const std::uint64_t* inputBuffer,
    ULongPtr inputBufferLength,
    ULongPtr length,
    ULongPtr parameter,
    void* outputPointer) noexcept
{
    const auto fn = ResolveEtwNotificationRegister();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBufferLength, length, parameter, outputPointer);
}

/// @brief Exported ntdll routine `EtwNotificationUnregister` (manual-audited, ordinal 86, RVA 0x90F10).
/// @param regHandle [in] Source type `REGHANDLE`.
/// @param context [out,optional] Source type `PVOID*`.
/// @return `std::uint32_t`.
/// @note Verified against Proof Layer 5 deref invariant + wntdll.pdb `_EtwNotificationUnregister@12` (8+4=12B).
/// @note Kernel path: `NtClose`
using TFnEtwNotificationUnregister = std::uint32_t(CBNT_NTAPI*)(std::uint64_t regHandle, void** context);
/// @brief Dynamically resolves `EtwNotificationUnregister` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwNotificationUnregister, NativeError> ResolveEtwNotificationUnregister() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwNotificationUnregister>(s_cache, ModuleNames::NtDll, "EtwNotificationUnregister");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwNotificationUnregister(std::uint64_t regHandle, void** context) noexcept
{
    const auto fn = ResolveEtwNotificationUnregister();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(regHandle, context);
}

/// @brief Exported ntdll routine `EtwProcessPrivateLoggerRequest` (clean-room binary inference, ordinal 87, RVA 0x4AA90).
/// @param outputValue [in,out] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnEtwProcessPrivateLoggerRequest = NtStatus(CBNT_NTAPI*)(std::uint32_t* outputValue);
/// @brief Dynamically resolves `EtwProcessPrivateLoggerRequest` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwProcessPrivateLoggerRequest, NativeError> ResolveEtwProcessPrivateLoggerRequest() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwProcessPrivateLoggerRequest>(s_cache, ModuleNames::NtDll, "EtwProcessPrivateLoggerRequest");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeEtwProcessPrivateLoggerRequest(std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveEtwProcessPrivateLoggerRequest();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputValue);
}

/// @brief Exported ntdll routine `EtwRegisterSecurityProvider` (clean-room binary inference, ordinal 88, RVA 0x15F730).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Kernel path: `NtTraceControl`
using TFnEtwRegisterSecurityProvider = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `EtwRegisterSecurityProvider` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwRegisterSecurityProvider, NativeError> ResolveEtwRegisterSecurityProvider() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwRegisterSecurityProvider>(s_cache, ModuleNames::NtDll, "EtwRegisterSecurityProvider");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeEtwRegisterSecurityProvider() noexcept
{
    const auto fn = ResolveEtwRegisterSecurityProvider();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `EtwRegisterTraceGuidsA` (manual-audited, ordinal 89, RVA 0x103E70).
/// @param requestAddress [in] Source type `PVOID`.
/// @param requestContext [in,optional] Source type `PVOID`.
/// @param controlGuid [in] Source type `const GUID*`.
/// @param guidCount [in] Source type `ULONG`.
/// @param traceGuidReg [in,optional] Source type `PVOID`.
/// @param mofImagePath [in,optional] Source type `PCSTR`.
/// @param mofResourceName [in,optional] Source type `PCSTR`.
/// @param registrationHandle [out] Source type `PULONG64`.
/// @return `std::uint32_t`.
/// @note Official Win11 SDK shared/evntrace.h RegisterTraceGuidsA forwarder target (caught VOID return bug via Proof Layer 3).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceControl`, `NtTraceEvent`
using TFnEtwRegisterTraceGuidsA = std::uint32_t(CBNT_NTAPI*)(
    void* requestAddress,
    void* requestContext,
    const GUID* controlGuid,
    std::uint32_t guidCount,
    void* traceGuidReg,
    const char* mofImagePath,
    const char* mofResourceName,
    std::uint64_t* registrationHandle);
/// @brief Dynamically resolves `EtwRegisterTraceGuidsA` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwRegisterTraceGuidsA, NativeError> ResolveEtwRegisterTraceGuidsA() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwRegisterTraceGuidsA>(s_cache, ModuleNames::NtDll, "EtwRegisterTraceGuidsA");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwRegisterTraceGuidsA(
    void* requestAddress,
    void* requestContext,
    const GUID* controlGuid,
    std::uint32_t guidCount,
    void* traceGuidReg,
    const char* mofImagePath,
    const char* mofResourceName,
    std::uint64_t* registrationHandle) noexcept
{
    const auto fn = ResolveEtwRegisterTraceGuidsA();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(requestAddress, requestContext, controlGuid, guidCount, traceGuidReg, mofImagePath, mofResourceName, registrationHandle);
}

/// @brief Exported ntdll routine `EtwRegisterTraceGuidsW` (manual-audited, ordinal 90, RVA 0x902A0).
/// @param requestAddress [out] Source type `PVOID`.
/// @param requestContext [in,optional] Source type `PVOID`.
/// @param controlGuid [in] Source type `const GUID*`.
/// @param guidCount [in] Source type `ULONG`.
/// @param traceGuidReg [out,optional] Source type `PVOID`.
/// @param mofImagePath [in,optional] Source type `PCWSTR`.
/// @param mofResourceName [in,optional] Source type `PCWSTR`.
/// @param registrationHandle [out] Source type `PULONG64`.
/// @return `std::uint32_t`.
/// @note Official Win11 SDK shared/evntrace.h RegisterTraceGuidsW forwarder target.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceControl`, `NtTraceEvent`
using TFnEtwRegisterTraceGuidsW = std::uint32_t(CBNT_NTAPI*)(
    void* requestAddress,
    void* requestContext,
    const GUID* controlGuid,
    std::uint32_t guidCount,
    void* traceGuidReg,
    const wchar_t* mofImagePath,
    const wchar_t* mofResourceName,
    std::uint64_t* registrationHandle);
/// @brief Dynamically resolves `EtwRegisterTraceGuidsW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwRegisterTraceGuidsW, NativeError> ResolveEtwRegisterTraceGuidsW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwRegisterTraceGuidsW>(s_cache, ModuleNames::NtDll, "EtwRegisterTraceGuidsW");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwRegisterTraceGuidsW(
    void* requestAddress,
    void* requestContext,
    const GUID* controlGuid,
    std::uint32_t guidCount,
    void* traceGuidReg,
    const wchar_t* mofImagePath,
    const wchar_t* mofResourceName,
    std::uint64_t* registrationHandle) noexcept
{
    const auto fn = ResolveEtwRegisterTraceGuidsW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(requestAddress, requestContext, controlGuid, guidCount, traceGuidReg, mofImagePath, mofResourceName, registrationHandle);
}

/// @brief Exported ntdll routine `EtwReplyNotification` (clean-room binary inference, ordinal 91, RVA 0x107A80).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtTraceControl`
using TFnEtwReplyNotification = NtStatus(CBNT_NTAPI*)(ULongPtr unusedParam1);
/// @brief Dynamically resolves `EtwReplyNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwReplyNotification, NativeError> ResolveEtwReplyNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwReplyNotification>(s_cache, ModuleNames::NtDll, "EtwReplyNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeEtwReplyNotification(ULongPtr unusedParam1) noexcept
{
    const auto fn = ResolveEtwReplyNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1);
}

/// @brief Exported ntdll routine `EtwSendNotification` (clean-room binary inference, ordinal 92, RVA 0xEC050).
/// @param inputBuffer [in] Source type `const ULONG*`.
/// @param inputBufferLength [in] Source type `ULONG_PTR`.
/// @param inputBuffer2 [in] Source type `const ULONG*`.
/// @param timeout [out] Source type `PLARGE_INTEGER`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceControl`
/// @note Win32 callers: `sechost!EnableTraceEx2`
using TFnEtwSendNotification = NtStatus(CBNT_NTAPI*)(
    const std::uint32_t* inputBuffer,
    ULongPtr inputBufferLength,
    const std::uint32_t* inputBuffer2,
    LARGE_INTEGER* timeout,
    void* outputPointer);
/// @brief Dynamically resolves `EtwSendNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwSendNotification, NativeError> ResolveEtwSendNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwSendNotification>(s_cache, ModuleNames::NtDll, "EtwSendNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeEtwSendNotification(
    const std::uint32_t* inputBuffer,
    ULongPtr inputBufferLength,
    const std::uint32_t* inputBuffer2,
    LARGE_INTEGER* timeout,
    void* outputPointer) noexcept
{
    const auto fn = ResolveEtwSendNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBufferLength, inputBuffer2, timeout, outputPointer);
}

/// @brief Exported ntdll routine `EtwSetMark` (manual-audited, ordinal 93, RVA 0x15F7E0).
/// @param traceHandle [in] Source type `TRACEHANDLE`.
/// @param markInfo [in] Source type `PVOID`.
/// @param size [in] Source type `ULONG`.
/// @return `std::uint32_t`.
/// @note Verified against wntdll.pdb `_EtwSetMark@16` (8+4+4=16B).
/// @note Kernel path: `NtTraceEvent`
using TFnEtwSetMark = std::uint32_t(CBNT_NTAPI*)(std::uint64_t traceHandle, void* markInfo, std::uint32_t size);
/// @brief Dynamically resolves `EtwSetMark` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwSetMark, NativeError> ResolveEtwSetMark() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwSetMark>(s_cache, ModuleNames::NtDll, "EtwSetMark");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwSetMark(std::uint64_t traceHandle, void* markInfo, std::uint32_t size) noexcept
{
    const auto fn = ResolveEtwSetMark();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceHandle, markInfo, size);
}

/// @brief Exported ntdll routine `EtwTraceEventInstance` (manual-audited, ordinal 94, RVA 0x15F810).
/// @param sessionHandle [in] Source type `ULONGLONG`.
/// @param eventTrace [in,optional] Source type `PVOID`.
/// @param instInfo [out,optional] Source type `PVOID`.
/// @param parentInstInfo [out,optional] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note TRACEHANDLE (8B) + 3 pointers (12B) = 20B (SysWOW64 ret 14h).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`
using TFnEtwTraceEventInstance = std::uint32_t(CBNT_NTAPI*)(
    std::uint64_t sessionHandle,
    void* eventTrace,
    void* instInfo,
    void* parentInstInfo);
/// @brief Dynamically resolves `EtwTraceEventInstance` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwTraceEventInstance, NativeError> ResolveEtwTraceEventInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwTraceEventInstance>(s_cache, ModuleNames::NtDll, "EtwTraceEventInstance");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwTraceEventInstance(
    std::uint64_t sessionHandle,
    void* eventTrace,
    void* instInfo,
    void* parentInstInfo) noexcept
{
    const auto fn = ResolveEtwTraceEventInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sessionHandle, eventTrace, instInfo, parentInstInfo);
}

/// @brief Exported ntdll routine `EtwTraceMessage` (manual-audited, ordinal 95, RVA 0x93790).
/// @param sessionHandle [in] Source type `ULONGLONG`.
/// @param messageFlags [in] Source type `ULONG`.
/// @param messageGuid [in] Source type `const GUID*`.
/// @param messageNumber [in] Source type `USHORT`.
/// @return `std::uint32_t`.
/// @note Submits an event tracing message for a session. The fixed header is followed by pairs of data pointers and byte counts, terminated by a null pointer. Both x86 images use caller cleanup for the variable argument list.
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`
using TFnEtwTraceMessage = std::uint32_t(__cdecl*)(
    std::uint64_t sessionHandle,
    std::uint32_t messageFlags,
    const GUID* messageGuid,
    std::uint16_t messageNumber,
    ...);
/// @brief Dynamically resolves `EtwTraceMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwTraceMessage, NativeError> ResolveEtwTraceMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwTraceMessage>(s_cache, ModuleNames::NtDll, "EtwTraceMessage");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwTraceMessage(
    std::uint64_t sessionHandle,
    std::uint32_t messageFlags,
    const GUID* messageGuid,
    std::uint16_t messageNumber,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = ResolveEtwTraceMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sessionHandle, messageFlags, messageGuid, messageNumber, arguments...);
}

/// @brief Exported ntdll routine `EtwTraceMessageVa` (manual-audited, ordinal 96, RVA 0x93880).
/// @param sessionHandle [in] Source type `ULONGLONG`.
/// @param messageFlags [in] Source type `ULONG`.
/// @param messageGuid [in] Source type `const GUID*`.
/// @param messageNumber [in] Source type `USHORT`.
/// @param messageArgList [in] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note TRACEHANDLE (8B) + 4x4B = 24B (SysWOW64 ret 18h).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`, `NtTraceEvent`
using TFnEtwTraceMessageVa = std::uint32_t(CBNT_NTAPI*)(
    std::uint64_t sessionHandle,
    std::uint32_t messageFlags,
    const GUID* messageGuid,
    std::uint16_t messageNumber,
    void* messageArgList);
/// @brief Dynamically resolves `EtwTraceMessageVa` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwTraceMessageVa, NativeError> ResolveEtwTraceMessageVa() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwTraceMessageVa>(s_cache, ModuleNames::NtDll, "EtwTraceMessageVa");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwTraceMessageVa(
    std::uint64_t sessionHandle,
    std::uint32_t messageFlags,
    const GUID* messageGuid,
    std::uint16_t messageNumber,
    void* messageArgList) noexcept
{
    const auto fn = ResolveEtwTraceMessageVa();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sessionHandle, messageFlags, messageGuid, messageNumber, messageArgList);
}

/// @brief Exported ntdll routine `EtwUnregisterTraceGuids` (manual-audited, ordinal 97, RVA 0x90250).
/// @param registrationHandle [in] Source type `ULONG64`.
/// @return `std::uint32_t`.
/// @note Official Win11 SDK shared/evntrace.h UnregisterTraceGuids forwarder target (SysWOW64 ret 8).
/// @note Kernel path: `NtClose`
using TFnEtwUnregisterTraceGuids = std::uint32_t(CBNT_NTAPI*)(std::uint64_t registrationHandle);
/// @brief Dynamically resolves `EtwUnregisterTraceGuids` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwUnregisterTraceGuids, NativeError> ResolveEtwUnregisterTraceGuids() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwUnregisterTraceGuids>(s_cache, ModuleNames::NtDll, "EtwUnregisterTraceGuids");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeEtwUnregisterTraceGuids(std::uint64_t registrationHandle) noexcept
{
    const auto fn = ResolveEtwUnregisterTraceGuids();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(registrationHandle);
}

/// @brief Exported ntdll routine `EtwWriteUMSecurityEvent` (clean-room binary inference, ordinal 98, RVA 0xF2B40).
/// @param umSecurityEventData [in,optional] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtTraceEvent`
using TFnEtwWriteUMSecurityEvent = NtStatus(CBNT_NTAPI*)(
    ULongPtr umSecurityEventData,
    ULongPtr length,
    ULongPtr parameter,
    ULongPtr parameter2);
/// @brief Dynamically resolves `EtwWriteUMSecurityEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwWriteUMSecurityEvent, NativeError> ResolveEtwWriteUMSecurityEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwWriteUMSecurityEvent>(s_cache, ModuleNames::NtDll, "EtwWriteUMSecurityEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeEtwWriteUMSecurityEvent(
    ULongPtr umSecurityEventData,
    ULongPtr length,
    ULongPtr parameter,
    ULongPtr parameter2) noexcept
{
    const auto fn = ResolveEtwWriteUMSecurityEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(umSecurityEventData, length, parameter, parameter2);
}

/// @brief Exported ntdll routine `EtwpCreateEtwThread` (clean-room binary inference, ordinal 99, RVA 0xE4660).
/// @param startAddress [in] Source type `PVOID`.
/// @param parameter [in] Source type `PVOID`.
/// @return `NtHandle`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateThreadEx`, `NtResumeThread`, `NtTerminateThread`
using TFnEtwpCreateEtwThread = NtHandle(CBNT_NTAPI*)(void* startAddress, void* parameter);
/// @brief Dynamically resolves `EtwpCreateEtwThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwpCreateEtwThread, NativeError> ResolveEtwpCreateEtwThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwpCreateEtwThread>(s_cache, ModuleNames::NtDll, "EtwpCreateEtwThread");
}
[[nodiscard]] inline std::expected<NtHandle, NativeError> InvokeEtwpCreateEtwThread(void* startAddress, void* parameter) noexcept
{
    const auto fn = ResolveEtwpCreateEtwThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(startAddress, parameter);
}

/// @brief Exported ntdll routine `EtwpGetCpuSpeed` (clean-room binary inference, ordinal 100, RVA 0xF6C30).
/// @param cpuSpeedContext [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtOpenKey`, `NtQueryValueKey`
using TFnEtwpGetCpuSpeed = void(CBNT_NTAPI*)(ULongPtr cpuSpeedContext);
/// @brief Dynamically resolves `EtwpGetCpuSpeed` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEtwpGetCpuSpeed, NativeError> ResolveEtwpGetCpuSpeed() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEtwpGetCpuSpeed>(s_cache, ModuleNames::NtDll, "EtwpGetCpuSpeed");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeEtwpGetCpuSpeed(ULongPtr cpuSpeedContext) noexcept
{
    const auto fn = ResolveEtwpGetCpuSpeed();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(cpuSpeedContext);
    return {};
}

/// @brief Exported ntdll routine `EvtIntReportAuthzEventAndSourceAsync` (clean-room binary inference, ordinal 101, RVA 0x15FBB0).
/// @param eventDescriptor [in] Source type `const void*`.
/// @param eventDescriptorLength [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param size [in] Source type `SIZE_T`.
/// @param size2 [in] Source type `SIZE_T`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @param parameter4 [in] Source type `ULONG_PTR`.
/// @param value64 [in] Source type `ULONG64`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=44B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnEvtIntReportAuthzEventAndSourceAsync = void(CBNT_NTAPI*)(
    const void* eventDescriptor,
    ULongPtr eventDescriptorLength,
    ULongPtr length,
    ULongPtr parameter,
    ULongPtr parameter2,
    SizeT size,
    SizeT size2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    std::uint64_t value64);
/// @brief Dynamically resolves `EvtIntReportAuthzEventAndSourceAsync` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEvtIntReportAuthzEventAndSourceAsync, NativeError> ResolveEvtIntReportAuthzEventAndSourceAsync() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEvtIntReportAuthzEventAndSourceAsync>(s_cache, ModuleNames::NtDll, "EvtIntReportAuthzEventAndSourceAsync");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeEvtIntReportAuthzEventAndSourceAsync(
    const void* eventDescriptor,
    ULongPtr eventDescriptorLength,
    ULongPtr length,
    ULongPtr parameter,
    ULongPtr parameter2,
    SizeT size,
    SizeT size2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    std::uint64_t value64) noexcept
{
    const auto fn = ResolveEvtIntReportAuthzEventAndSourceAsync();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(eventDescriptor, eventDescriptorLength, length, parameter, parameter2, size, size2, parameter3, parameter4, value64);
    return {};
}

/// @brief Exported ntdll routine `EvtIntReportEventAndSourceAsync` (clean-room binary inference, ordinal 102, RVA 0xF2680).
/// @param eventDescriptor [in] Source type `const void*`.
/// @param eventDescriptorLength [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param value [in] Source type `ULONG`.
/// @param size [in] Source type `SIZE_T`.
/// @param size2 [in] Source type `SIZE_T`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @param guid [in] Source type `ULONG64`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=44B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
using TFnEvtIntReportEventAndSourceAsync = void(CBNT_NTAPI*)(
    const void* eventDescriptor,
    ULongPtr eventDescriptorLength,
    ULongPtr length,
    ULongPtr parameter,
    std::uint32_t value,
    SizeT size,
    SizeT size2,
    ULongPtr parameter2,
    ULongPtr parameter3,
    std::uint64_t guid);
/// @brief Dynamically resolves `EvtIntReportEventAndSourceAsync` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnEvtIntReportEventAndSourceAsync, NativeError> ResolveEvtIntReportEventAndSourceAsync() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnEvtIntReportEventAndSourceAsync>(s_cache, ModuleNames::NtDll, "EvtIntReportEventAndSourceAsync");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeEvtIntReportEventAndSourceAsync(
    const void* eventDescriptor,
    ULongPtr eventDescriptorLength,
    ULongPtr length,
    ULongPtr parameter,
    std::uint32_t value,
    SizeT size,
    SizeT size2,
    ULongPtr parameter2,
    ULongPtr parameter3,
    std::uint64_t guid) noexcept
{
    const auto fn = ResolveEvtIntReportEventAndSourceAsync();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(eventDescriptor, eventDescriptorLength, length, parameter, value, size, size2, parameter2, parameter3, guid);
    return {};
}

} // namespace CbNt::Native
