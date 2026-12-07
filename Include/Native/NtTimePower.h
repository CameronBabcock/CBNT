#pragma once

/// @file NtTimePower.h
/// @brief System time, timers/counters, power management, shutdown, UUIDs, and WNF system calls.
/// @note Contains 24 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtAllocateUuids` (Build 10.0.26340.10032 ref SSN 0x77, stack args = 0).
/// @param time [out] Native type `PULARGE_INTEGER`.
/// @param range [out] Native type `PULONG`.
/// @param sequence [out] Native type `PULONG`.
/// @param seed [out] Native type `PUCHAR`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAllocateUuids` (0xAA0270).
/// @note Ref SSN 0x77 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `manual_kernel_audit`: Seed points to a 6-byte unsigned node/MAC UUID seed buffer (written as DWORD + WORD in ntoskrnl).
using TFnNtAllocateUuids = NtStatus(CBNT_NTAPI*)(
    ULARGE_INTEGER* time,
    std::uint32_t* range,
    std::uint32_t* sequence,
    std::uint8_t* seed);
/// @brief Dynamically resolves `NtAllocateUuids` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAllocateUuids, NativeError> ResolveNtAllocateUuids() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAllocateUuids>(s_cache, ModuleNames::NtDll, "NtAllocateUuids");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAllocateUuids(
    ULARGE_INTEGER* time,
    std::uint32_t* range,
    std::uint32_t* sequence,
    std::uint8_t* seed) noexcept
{
    const auto fn = ResolveNtAllocateUuids();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(time, range, sequence, seed);
}

/// @brief Native NT system call `NtConvertBetweenAuxiliaryCounterAndPerformanceCounter` (Build 10.0.26340.10032 ref SSN 0xA6, stack args = 0).
/// @param convertAuxiliaryToPerformanceCounter [in] Native type `BOOLEAN`.
/// @param performanceOrAuxiliaryCounterValue [in] Native type `PLARGE_INTEGER`.
/// @param convertedValue [out] Native type `PLARGE_INTEGER`.
/// @param conversionError [out,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtConvertBetweenAuxiliaryCounterAndPerformanceCounter` (0xAA26E0).
/// @note Ref SSN 0xA6 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtConvertBetweenAuxiliaryCounterAndPerformanceCounter (0xAA26E0).
/// @note Win32 callers: `kernelbase!ConvertAuxiliaryCounterToPerformanceCounter`, `kernelbase!ConvertPerformanceCounterToAuxiliaryCounter`
using TFnNtConvertBetweenAuxiliaryCounterAndPerformanceCounter = NtStatus(CBNT_NTAPI*)(
    NtBoolean convertAuxiliaryToPerformanceCounter,
    LARGE_INTEGER* performanceOrAuxiliaryCounterValue,
    LARGE_INTEGER* convertedValue,
    LARGE_INTEGER* conversionError);
/// @brief Dynamically resolves `NtConvertBetweenAuxiliaryCounterAndPerformanceCounter` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtConvertBetweenAuxiliaryCounterAndPerformanceCounter, NativeError> ResolveNtConvertBetweenAuxiliaryCounterAndPerformanceCounter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtConvertBetweenAuxiliaryCounterAndPerformanceCounter>(s_cache, ModuleNames::NtDll, "NtConvertBetweenAuxiliaryCounterAndPerformanceCounter");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtConvertBetweenAuxiliaryCounterAndPerformanceCounter(
    NtBoolean convertAuxiliaryToPerformanceCounter,
    LARGE_INTEGER* performanceOrAuxiliaryCounterValue,
    LARGE_INTEGER* convertedValue,
    LARGE_INTEGER* conversionError) noexcept
{
    const auto fn = ResolveNtConvertBetweenAuxiliaryCounterAndPerformanceCounter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(convertAuxiliaryToPerformanceCounter, performanceOrAuxiliaryCounterValue, convertedValue, conversionError);
}

/// @brief Native NT system call `NtCreateWnfStateName` (Build 10.0.26340.10032 ref SSN 0xD4, stack args = 3).
/// @param stateName [out] Native type `PVOID`.
/// @param nameLifetime [in] Native type `WNF_STATE_NAME_LIFETIME`.
/// @param dataScope [in] Native type `WNF_DATA_SCOPE`.
/// @param persistData [in] Native type `BOOLEAN`.
/// @param typeIdValue [in,optional] Native type `const void*`.
/// @param maximumStateSize [in] Native type `ULONG`.
/// @param securityDescriptor [in,optional] Native type `PSECURITY_DESCRIPTOR`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_VIOLATION, STATUS_INVALID_PARAMETER, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateWnfStateName` (0x9958D0).
/// @note Ref SSN 0xD4 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=3`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=3, SysWOW64 ret=28B, 7/7 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateWnfStateName (0x9958D0).
using TFnNtCreateWnfStateName = NtStatus(CBNT_NTAPI*)(
    void* stateName,
    WnfStateNameLifetime nameLifetime,
    WnfDataScope dataScope,
    NtBoolean persistData,
    const void* typeIdValue,
    std::uint32_t maximumStateSize,
    void* securityDescriptor);
/// @brief Dynamically resolves `NtCreateWnfStateName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateWnfStateName, NativeError> ResolveNtCreateWnfStateName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateWnfStateName>(s_cache, ModuleNames::NtDll, "NtCreateWnfStateName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateWnfStateName(
    void* stateName,
    WnfStateNameLifetime nameLifetime,
    WnfDataScope dataScope,
    NtBoolean persistData,
    const void* typeIdValue,
    std::uint32_t maximumStateSize,
    void* securityDescriptor) noexcept
{
    const auto fn = ResolveNtCreateWnfStateName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stateName, nameLifetime, dataScope, persistData, typeIdValue, maximumStateSize, securityDescriptor);
}

/// @brief Native NT system call `NtDeleteWnfStateData` (Build 10.0.26340.10032 ref SSN 0xE0, stack args = 0).
/// @param inputBuffer [in] Native type `const void*`.
/// @param inputSid [in] Native type `PSID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtDeleteWnfStateData` (0x7D8400).
/// @note Ref SSN 0xE0 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDeleteWnfStateData (0x7D8400).
using TFnNtDeleteWnfStateData = NtStatus(CBNT_NTAPI*)(const void* inputBuffer, void* inputSid);
/// @brief Dynamically resolves `NtDeleteWnfStateData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDeleteWnfStateData, NativeError> ResolveNtDeleteWnfStateData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDeleteWnfStateData>(s_cache, ModuleNames::NtDll, "NtDeleteWnfStateData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDeleteWnfStateData(const void* inputBuffer, void* inputSid) noexcept
{
    const auto fn = ResolveNtDeleteWnfStateData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputSid);
}

/// @brief Native NT system call `NtDeleteWnfStateName` (Build 10.0.26340.10032 ref SSN 0xE1, stack args = 0).
/// @param inputBuffer [in] Native type `const void*`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INVALID_PARAMETER, STATUS_OBJECT_NAME_NOT_FOUND, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtDeleteWnfStateName` (0x995E70).
/// @note Ref SSN 0xE1 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDeleteWnfStateName (0x995E70).
using TFnNtDeleteWnfStateName = NtStatus(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtDeleteWnfStateName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDeleteWnfStateName, NativeError> ResolveNtDeleteWnfStateName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDeleteWnfStateName>(s_cache, ModuleNames::NtDll, "NtDeleteWnfStateName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDeleteWnfStateName(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtDeleteWnfStateName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Native NT system call `NtGetCompleteWnfStateSubscription` (Build 10.0.26340.10032 ref SSN 0xFA, stack args = 2).
/// @param oldDescriptorStateName [in,optional] Native type `const void*`.
/// @param oldSubscriptionId [in,optional] Native type `PULONG64`.
/// @param oldDescriptorEventMask [in,optional] Native type `ULONG`.
/// @param oldDescriptorStatus [in,optional] Native type `ULONG`.
/// @param newDeliveryDescriptor [out] Native type `PVOID`.
/// @param descriptorSize [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtGetCompleteWnfStateSubscription` (0x9C4300).
/// @note Ref SSN 0xFA (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtGetCompleteWnfStateSubscription (0x9C4300).
using TFnNtGetCompleteWnfStateSubscription = NtStatus(CBNT_NTAPI*)(
    const void* oldDescriptorStateName,
    std::uint64_t* oldSubscriptionId,
    std::uint32_t oldDescriptorEventMask,
    std::uint32_t oldDescriptorStatus,
    void* newDeliveryDescriptor,
    std::uint32_t descriptorSize);
/// @brief Dynamically resolves `NtGetCompleteWnfStateSubscription` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGetCompleteWnfStateSubscription, NativeError> ResolveNtGetCompleteWnfStateSubscription() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGetCompleteWnfStateSubscription>(s_cache, ModuleNames::NtDll, "NtGetCompleteWnfStateSubscription");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGetCompleteWnfStateSubscription(
    const void* oldDescriptorStateName,
    std::uint64_t* oldSubscriptionId,
    std::uint32_t oldDescriptorEventMask,
    std::uint32_t oldDescriptorStatus,
    void* newDeliveryDescriptor,
    std::uint32_t descriptorSize) noexcept
{
    const auto fn = ResolveNtGetCompleteWnfStateSubscription();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(oldDescriptorStateName, oldSubscriptionId, oldDescriptorEventMask, oldDescriptorStatus, newDeliveryDescriptor, descriptorSize);
}

/// @brief Native NT system call `NtGetDevicePowerState` (Build 10.0.26340.10032 ref SSN 0xFE, stack args = 0).
/// @param fileHandle [in] Native type `HANDLE`.
/// @param returnLength [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtGetDevicePowerState` (0xA96AD0).
/// @note Ref SSN 0xFE (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 1/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtGetDevicePowerState (0xA96AD0).
/// @note Win32 callers: `kernel32!GetDevicePowerState`
using TFnNtGetDevicePowerState = NtStatus(CBNT_NTAPI*)(NtHandle fileHandle, std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtGetDevicePowerState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGetDevicePowerState, NativeError> ResolveNtGetDevicePowerState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGetDevicePowerState>(s_cache, ModuleNames::NtDll, "NtGetDevicePowerState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGetDevicePowerState(NtHandle fileHandle, std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtGetDevicePowerState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, returnLength);
}

/// @brief Native NT system call `NtInitiatePowerAction` (Build 10.0.26340.10032 ref SSN 0x10A, stack args = 0).
/// @param systemAction [in] Native type `ULONG`.
/// @param lightestSystemState [in] Native type `ULONG`.
/// @param flags [in] Native type `ULONG`.
/// @param asynchronous [in] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_NOT_SUPPORTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_TIMEOUT).
/// @note Kernel stub: `ntoskrnl.exe!NtInitiatePowerAction` (0x767180).
/// @note Ref SSN 0x10A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtInitiatePowerAction (0x767180).
/// @note Win32 callers: `kernel32!SetSystemPowerState`, `powrprof!SetSuspendState`
using TFnNtInitiatePowerAction = NtStatus(CBNT_NTAPI*)(
    std::uint32_t systemAction,
    std::uint32_t lightestSystemState,
    std::uint32_t flags,
    NtBoolean asynchronous);
/// @brief Dynamically resolves `NtInitiatePowerAction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtInitiatePowerAction, NativeError> ResolveNtInitiatePowerAction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtInitiatePowerAction>(s_cache, ModuleNames::NtDll, "NtInitiatePowerAction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtInitiatePowerAction(
    std::uint32_t systemAction,
    std::uint32_t lightestSystemState,
    std::uint32_t flags,
    NtBoolean asynchronous) noexcept
{
    const auto fn = ResolveNtInitiatePowerAction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemAction, lightestSystemState, flags, asynchronous);
}

/// @brief Native NT system call `NtIsSystemResumeAutomatic` (Build 10.0.26340.10032 ref SSN 0x10B, stack args = 0).
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtIsSystemResumeAutomatic` (0xAB5950).
/// @note Ref SSN 0x10B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=0B, 0/0 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtIsSystemResumeAutomatic (0xAB5950).
using TFnNtIsSystemResumeAutomatic = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtIsSystemResumeAutomatic` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtIsSystemResumeAutomatic, NativeError> ResolveNtIsSystemResumeAutomatic() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtIsSystemResumeAutomatic>(s_cache, ModuleNames::NtDll, "NtIsSystemResumeAutomatic");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtIsSystemResumeAutomatic() noexcept
{
    const auto fn = ResolveNtIsSystemResumeAutomatic();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Native NT system call `NtPowerInformation` (Build 10.0.26340.10032 ref SSN 0x5F, stack args = 1).
/// @param informationLevel [in] Native type `ULONG`.
/// @param inputBuffer [in,optional] Native type `PVOID`.
/// @param inputBufferLength [in] Native type `ULONG`.
/// @param outputBuffer [out,optional] Native type `PVOID`.
/// @param outputBufferLength [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtPowerInformation` (0x99F940).
/// @note Ref SSN 0x5F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtPowerInformation (0x99F940).
/// @note Win32 callers: `kernel32!GetSystemPowerStatus`, `kernel32!PowerClearRequest`, `kernel32!PowerCreateRequest`, `kernel32!PowerSetRequest`, `powrprof!CallNtPowerInformation`, `powrprof!GetPwrCapabilities`
using TFnNtPowerInformation = NtStatus(CBNT_NTAPI*)(
    std::uint32_t informationLevel,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t outputBufferLength);
/// @brief Dynamically resolves `NtPowerInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtPowerInformation, NativeError> ResolveNtPowerInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtPowerInformation>(s_cache, ModuleNames::NtDll, "NtPowerInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtPowerInformation(
    std::uint32_t informationLevel,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t outputBufferLength) noexcept
{
    const auto fn = ResolveNtPowerInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(informationLevel, inputBuffer, inputBufferLength, outputBuffer, outputBufferLength);
}

/// @brief Native NT system call `NtQueryAuxiliaryCounterFrequency` (Build 10.0.26340.10032 ref SSN 0x14A, stack args = 0).
/// @param auxiliaryCounterFrequency [out] Native type `PULONG64`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryAuxiliaryCounterFrequency` (0x7DCFF0).
/// @note Ref SSN 0x14A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryAuxiliaryCounterFrequency (0x7DCFF0).
/// @note Win32 callers: `kernelbase!QueryAuxiliaryCounterFrequency`
using TFnNtQueryAuxiliaryCounterFrequency = NtStatus(CBNT_NTAPI*)(std::uint64_t* auxiliaryCounterFrequency);
/// @brief Dynamically resolves `NtQueryAuxiliaryCounterFrequency` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryAuxiliaryCounterFrequency, NativeError> ResolveNtQueryAuxiliaryCounterFrequency() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryAuxiliaryCounterFrequency>(s_cache, ModuleNames::NtDll, "NtQueryAuxiliaryCounterFrequency");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryAuxiliaryCounterFrequency(std::uint64_t* auxiliaryCounterFrequency) noexcept
{
    const auto fn = ResolveNtQueryAuxiliaryCounterFrequency();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(auxiliaryCounterFrequency);
}

/// @brief Native NT system call `NtQueryPerformanceCounter` (Build 10.0.26340.10032 ref SSN 0x31, stack args = 0).
/// @param performanceCounter [out] Native type `PLARGE_INTEGER`.
/// @param performanceFrequency [out,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryPerformanceCounter` (0x9EA400).
/// @note Ref SSN 0x31 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryPerformanceCounter (0x9EA400).
/// @note Win32 callers: `ntdll!RtlQueryPerformanceCounter`
using TFnNtQueryPerformanceCounter = NtStatus(CBNT_NTAPI*)(LARGE_INTEGER* performanceCounter, LARGE_INTEGER* performanceFrequency);
/// @brief Dynamically resolves `NtQueryPerformanceCounter` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryPerformanceCounter, NativeError> ResolveNtQueryPerformanceCounter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryPerformanceCounter>(s_cache, ModuleNames::NtDll, "NtQueryPerformanceCounter");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryPerformanceCounter(LARGE_INTEGER* performanceCounter, LARGE_INTEGER* performanceFrequency) noexcept
{
    const auto fn = ResolveNtQueryPerformanceCounter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(performanceCounter, performanceFrequency);
}

/// @brief Native NT system call `NtQuerySystemTime` (Build 10.0.26340.10032 ref SSN 0x5A, stack args = 0).
/// @param systemTime [out] Native type `PLARGE_INTEGER`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQuerySystemTime` (0x7CF240).
/// @note Ref SSN 0x5A (Build 10.0.26340.10032, user-mode jmp thunk (`RtlQuerySystemTime`)), `sa=0`, PreviousMode checked.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=0, SysWOW64 ret=4B, ntoskrnl!NtQuerySystemTime (0x7CF240).
/// @note Win32 callers: `ntdll!RtlAddFunctionTable`, `ntdll!RtlAddGrowableFunctionTable`, `ntdll!RtlInstallFunctionTableCallback`
using TFnNtQuerySystemTime = NtStatus(CBNT_NTAPI*)(LARGE_INTEGER* systemTime);
/// @brief Dynamically resolves `NtQuerySystemTime` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQuerySystemTime, NativeError> ResolveNtQuerySystemTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQuerySystemTime>(s_cache, ModuleNames::NtDll, "NtQuerySystemTime");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQuerySystemTime(LARGE_INTEGER* systemTime) noexcept
{
    const auto fn = ResolveNtQuerySystemTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemTime);
}

/// @brief Native NT system call `NtQueryTimerResolution` (Build 10.0.26340.10032 ref SSN 0x170, stack args = 0).
/// @param maximumTime [out] Native type `PULONG`.
/// @param minimumTime [out] Native type `PULONG`.
/// @param currentTime [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryTimerResolution` (0xA5F0F0).
/// @note Ref SSN 0x170 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=0, SysWOW64 ret=12B, ntoskrnl!NtQueryTimerResolution (0xA5F0F0).
using TFnNtQueryTimerResolution = NtStatus(CBNT_NTAPI*)(
    std::uint32_t* maximumTime,
    std::uint32_t* minimumTime,
    std::uint32_t* currentTime);
/// @brief Dynamically resolves `NtQueryTimerResolution` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryTimerResolution, NativeError> ResolveNtQueryTimerResolution() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryTimerResolution>(s_cache, ModuleNames::NtDll, "NtQueryTimerResolution");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryTimerResolution(
    std::uint32_t* maximumTime,
    std::uint32_t* minimumTime,
    std::uint32_t* currentTime) noexcept
{
    const auto fn = ResolveNtQueryTimerResolution();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(maximumTime, minimumTime, currentTime);
}

/// @brief Native NT system call `NtQueryWnfStateData` (Build 10.0.26340.10032 ref SSN 0x171, stack args = 2).
/// @param stateName [in] Native type `const void*`.
/// @param typeIdValue [in,optional] Native type `const void*`.
/// @param explicitScope [in,optional] Native type `PCVOID`.
/// @param changeStamp [out] Native type `ULONG*`.
/// @param buffer [out,optional] Native type `PVOID`.
/// @param bufferSize [in,out] Native type `ULONG*`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS, STATUS_WAIT_1).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryWnfStateData` (0x9B7740).
/// @note Ref SSN 0x171 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `pdb_ipi:Windows.Devices.Usb.pdb`: Official Microsoft Build 26340 PDB IPI (pdb_ipi:Windows.Devices.Usb.pdb); KiArgumentTable sa=2, SysWOW64 ret=24B.
/// @note Win32 callers: `kernel32!GetSystemPowerStatus`, `ntdll!RtlRaiseCustomSystemEventTrigger`
using TFnNtQueryWnfStateData = NtStatus(CBNT_NTAPI*)(
    const void* stateName,
    const void* typeIdValue,
    const void* explicitScope,
    std::uint32_t* changeStamp,
    void* buffer,
    std::uint32_t* bufferSize);
/// @brief Dynamically resolves `NtQueryWnfStateData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryWnfStateData, NativeError> ResolveNtQueryWnfStateData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryWnfStateData>(s_cache, ModuleNames::NtDll, "NtQueryWnfStateData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryWnfStateData(
    const void* stateName,
    const void* typeIdValue,
    const void* explicitScope,
    std::uint32_t* changeStamp,
    void* buffer,
    std::uint32_t* bufferSize) noexcept
{
    const auto fn = ResolveNtQueryWnfStateData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stateName, typeIdValue, explicitScope, changeStamp, buffer, bufferSize);
}

/// @brief Native NT system call `NtQueryWnfStateNameInformation` (Build 10.0.26340.10032 ref SSN 0x172, stack args = 1).
/// @param stateName [in] Native type `const void*`.
/// @param nameInfoClass [in] Native type `WNF_STATE_NAME_INFORMATION`.
/// @param explicitScope [in,optional] Native type `const void*`.
/// @param infoBuffer [out] Native type `PVOID`.
/// @param infoBufferSize [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_INFO_CLASS, STATUS_INVALID_PARAMETER, STATUS_OBJECT_NAME_NOT_FOUND, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryWnfStateNameInformation` (0x994910).
/// @note Ref SSN 0x172 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryWnfStateNameInformation (0x994910).
/// @note Win32 callers: `ntdll!RtlRaiseCustomSystemEventTrigger`
using TFnNtQueryWnfStateNameInformation = NtStatus(CBNT_NTAPI*)(
    const void* stateName,
    WnfStateNameInformation nameInfoClass,
    const void* explicitScope,
    void* infoBuffer,
    std::uint32_t infoBufferSize);
/// @brief Dynamically resolves `NtQueryWnfStateNameInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryWnfStateNameInformation, NativeError> ResolveNtQueryWnfStateNameInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryWnfStateNameInformation>(s_cache, ModuleNames::NtDll, "NtQueryWnfStateNameInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryWnfStateNameInformation(
    const void* stateName,
    WnfStateNameInformation nameInfoClass,
    const void* explicitScope,
    void* infoBuffer,
    std::uint32_t infoBufferSize) noexcept
{
    const auto fn = ResolveNtQueryWnfStateNameInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stateName, nameInfoClass, explicitScope, infoBuffer, infoBufferSize);
}

/// @brief Native NT system call `NtSetSystemPowerState` (Build 10.0.26340.10032 ref SSN 0x1BE, stack args = 0).
/// @param systemAction [in] Native type `ULONG`.
/// @param lightestSystemState [in] Native type `ULONG`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_DEVICE_POWER_CYCLE_REQUIRED, STATUS_INVALID_PARAMETER, STATUS_NOT_SUPPORTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_SYSTEM_SHUTDOWN).
/// @note Kernel stub: `ntoskrnl.exe!NtSetSystemPowerState` (0xB6D620).
/// @note Ref SSN 0x1BE (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetSystemPowerState (0xB6D620).
using TFnNtSetSystemPowerState = NtStatus(CBNT_NTAPI*)(
    std::uint32_t systemAction,
    std::uint32_t lightestSystemState,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtSetSystemPowerState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetSystemPowerState, NativeError> ResolveNtSetSystemPowerState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetSystemPowerState>(s_cache, ModuleNames::NtDll, "NtSetSystemPowerState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetSystemPowerState(
    std::uint32_t systemAction,
    std::uint32_t lightestSystemState,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtSetSystemPowerState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemAction, lightestSystemState, flags);
}

/// @brief Native NT system call `NtSetSystemTime` (Build 10.0.26340.10032 ref SSN 0x1BF, stack args = 0).
/// @param objectPointer [in,optional] Native type `PVOID`.
/// @param outputFlag [out,optional] Native type `PBOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetSystemTime` (0x7CF2C0).
/// @note Ref SSN 0x1BF (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 1/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetSystemTime (0x7CF2C0).
/// @note Win32 callers: `kernelbase!SetLocalTime`, `kernelbase!SetSystemTime`
using TFnNtSetSystemTime = NtStatus(CBNT_NTAPI*)(void* objectPointer, NtBoolean* outputFlag);
/// @brief Dynamically resolves `NtSetSystemTime` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetSystemTime, NativeError> ResolveNtSetSystemTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetSystemTime>(s_cache, ModuleNames::NtDll, "NtSetSystemTime");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetSystemTime(void* objectPointer, NtBoolean* outputFlag) noexcept
{
    const auto fn = ResolveNtSetSystemTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, outputFlag);
}

/// @brief Native NT system call `NtSetTimerResolution` (Build 10.0.26340.10032 ref SSN 0x1C3, stack args = 0).
/// @param desiredTime [in] Native type `ULONG`.
/// @param setResolution [in] Native type `BOOLEAN`.
/// @param actualTime [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS, STATUS_TIMER_RESOLUTION_NOT_SET).
/// @note Kernel stub: `ntoskrnl.exe!NtSetTimerResolution` (0x9BAAA0).
/// @note Ref SSN 0x1C3 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetTimerResolution (0x9BAAA0).
/// @note Win32 callers: `kernel32!timeBeginPeriod`, `kernel32!timeEndPeriod`
using TFnNtSetTimerResolution = NtStatus(CBNT_NTAPI*)(
    std::uint32_t desiredTime,
    NtBoolean setResolution,
    std::uint32_t* actualTime);
/// @brief Dynamically resolves `NtSetTimerResolution` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetTimerResolution, NativeError> ResolveNtSetTimerResolution() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetTimerResolution>(s_cache, ModuleNames::NtDll, "NtSetTimerResolution");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetTimerResolution(
    std::uint32_t desiredTime,
    NtBoolean setResolution,
    std::uint32_t* actualTime) noexcept
{
    const auto fn = ResolveNtSetTimerResolution();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(desiredTime, setResolution, actualTime);
}

/// @brief Native NT system call `NtSetUuidSeed` (Build 10.0.26340.10032 ref SSN 0x1C4, stack args = 0).
/// @param seed [in] Native type `const UCHAR*`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INSUFFICIENT_RESOURCES, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetUuidSeed` (0x7D9CA0).
/// @note Ref SSN 0x1C4 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `manual_kernel_audit`: Seed points to a 6-byte unsigned node/MAC UUID seed buffer (read as DWORD + WORD in ntoskrnl).
using TFnNtSetUuidSeed = NtStatus(CBNT_NTAPI*)(const std::uint8_t* seed);
/// @brief Dynamically resolves `NtSetUuidSeed` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetUuidSeed, NativeError> ResolveNtSetUuidSeed() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetUuidSeed>(s_cache, ModuleNames::NtDll, "NtSetUuidSeed");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetUuidSeed(const std::uint8_t* seed) noexcept
{
    const auto fn = ResolveNtSetUuidSeed();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(seed);
}

/// @brief Native NT system call `NtShutdownSystem` (Build 10.0.26340.10032 ref SSN 0x1C7, stack args = 0).
/// @param action [in] Native type `SHUTDOWN_ACTION`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_PRIVILEGE_NOT_HELD, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtShutdownSystem` (0x65D280).
/// @note Ref SSN 0x1C7 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtShutdownSystem (0x65D280).
using TFnNtShutdownSystem = NtStatus(CBNT_NTAPI*)(ShutdownAction action);
/// @brief Dynamically resolves `NtShutdownSystem` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtShutdownSystem, NativeError> ResolveNtShutdownSystem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtShutdownSystem>(s_cache, ModuleNames::NtDll, "NtShutdownSystem");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtShutdownSystem(ShutdownAction action) noexcept
{
    const auto fn = ResolveNtShutdownSystem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(action);
}

/// @brief Native NT system call `NtSubscribeWnfStateChange` (Build 10.0.26340.10032 ref SSN 0x1CE, stack args = 0).
/// @param stateName [in] Native type `const void*`.
/// @param changeStamp [in,optional] Native type `ULONG`.
/// @param eventMask [in] Native type `ULONG`.
/// @param subscriptionId [out,optional] Native type `PULONG64`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSubscribeWnfStateChange` (0x994E20).
/// @note Ref SSN 0x1CE (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSubscribeWnfStateChange (0x994E20).
using TFnNtSubscribeWnfStateChange = NtStatus(CBNT_NTAPI*)(
    const void* stateName,
    std::uint32_t changeStamp,
    std::uint32_t eventMask,
    std::uint64_t* subscriptionId);
/// @brief Dynamically resolves `NtSubscribeWnfStateChange` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSubscribeWnfStateChange, NativeError> ResolveNtSubscribeWnfStateChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSubscribeWnfStateChange>(s_cache, ModuleNames::NtDll, "NtSubscribeWnfStateChange");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSubscribeWnfStateChange(
    const void* stateName,
    std::uint32_t changeStamp,
    std::uint32_t eventMask,
    std::uint64_t* subscriptionId) noexcept
{
    const auto fn = ResolveNtSubscribeWnfStateChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stateName, changeStamp, eventMask, subscriptionId);
}

/// @brief Native NT system call `NtUnsubscribeWnfStateChange` (Build 10.0.26340.10032 ref SSN 0x1E1, stack args = 0).
/// @param inputBuffer [in] Native type `const void*`.
/// @return `NtStatus` (observed kernel codes: STATUS_OBJECT_NAME_NOT_FOUND, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtUnsubscribeWnfStateChange` (0x9962C0).
/// @note Ref SSN 0x1E1 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtUnsubscribeWnfStateChange (0x9962C0).
using TFnNtUnsubscribeWnfStateChange = NtStatus(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtUnsubscribeWnfStateChange` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUnsubscribeWnfStateChange, NativeError> ResolveNtUnsubscribeWnfStateChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUnsubscribeWnfStateChange>(s_cache, ModuleNames::NtDll, "NtUnsubscribeWnfStateChange");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtUnsubscribeWnfStateChange(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUnsubscribeWnfStateChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Native NT system call `NtUpdateWnfStateData` (Build 10.0.26340.10032 ref SSN 0x1E2, stack args = 3).
/// @param stateName [in] Native type `const void*`.
/// @param buffer [in,optional] Native type `const void*`.
/// @param length [in,optional] Native type `ULONG`.
/// @param typeIdValue [in,optional] Native type `const void*`.
/// @param explicitScope [in,optional] Native type `const void*`.
/// @param matchingChangeStamp [in] Native type `ULONG`.
/// @param checkStamp [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtUpdateWnfStateData` (0x9A3AF0).
/// @note Ref SSN 0x1E2 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=3`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=3, SysWOW64 ret=28B, 7/7 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtUpdateWnfStateData (0x9A3AF0).
/// @note Win32 callers: `ntdll!RtlRaiseCustomSystemEventTrigger`
using TFnNtUpdateWnfStateData = NtStatus(CBNT_NTAPI*)(
    const void* stateName,
    const void* buffer,
    std::uint32_t length,
    const void* typeIdValue,
    const void* explicitScope,
    std::uint32_t matchingChangeStamp,
    std::uint32_t checkStamp);
/// @brief Dynamically resolves `NtUpdateWnfStateData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUpdateWnfStateData, NativeError> ResolveNtUpdateWnfStateData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUpdateWnfStateData>(s_cache, ModuleNames::NtDll, "NtUpdateWnfStateData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtUpdateWnfStateData(
    const void* stateName,
    const void* buffer,
    std::uint32_t length,
    const void* typeIdValue,
    const void* explicitScope,
    std::uint32_t matchingChangeStamp,
    std::uint32_t checkStamp) noexcept
{
    const auto fn = ResolveNtUpdateWnfStateData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stateName, buffer, length, typeIdValue, explicitScope, matchingChangeStamp, checkStamp);
}

} // namespace CbNt::Native
