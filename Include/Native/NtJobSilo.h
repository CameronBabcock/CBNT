#pragma once

/// @file NtJobSilo.h
/// @brief Job object, server/app silo, and CPU partition system calls.
/// @note Contains 13 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtAssignProcessToJobObject` (Build 10.0.26340.10032 ref SSN 0x91, stack args = 0).
/// @param jobHandle [in] Native type `HANDLE`.
/// @param processHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAssignProcessToJobObject` (0xA12630).
/// @note Ref SSN 0x91 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAssignProcessToJobObject (0xA12630).
/// @note Win32 callers: `kernel32!AssignProcessToJobObject`
using TFnNtAssignProcessToJobObject = NtStatus(CBNT_NTAPI*)(NtHandle jobHandle, NtHandle processHandle);
/// @brief Dynamically resolves `NtAssignProcessToJobObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAssignProcessToJobObject, NativeError> ResolveNtAssignProcessToJobObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAssignProcessToJobObject>(s_cache, ModuleNames::NtDll, "NtAssignProcessToJobObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAssignProcessToJobObject(NtHandle jobHandle, NtHandle processHandle) noexcept
{
    const auto fn = ResolveNtAssignProcessToJobObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(jobHandle, processHandle);
}

/// @brief Creates a CPU partition object with optional parent-partition and permanence extended parameters.
/// @param cpuPartitionHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param extendedParameters [in,optional] Native type `PCPU_PARTITION_EXTENDED_PARAMETER`.
/// @param extendedParameterCount [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateCpuPartition` (0x78B020).
/// @note Ref SSN 0xA8 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `manual_kernel_audit`: ntoskrnl!NtCreateCpuPartition (RVA 0x78B020) KiArgumentTable sa=1 (5 params). Loops ExtendedParameterCount ([rbp+28h]) over 16-byte, 8-byte-aligned ExtendedParameters (r9): type 1 = parent partition HANDLE at +8 (default -1), type 2 = BOOLEAN makePermanent at +8 (invokes ZwMakePermanentObject).
using TFnNtCreateCpuPartition = NtStatus(CBNT_NTAPI*)(
    NtHandle* cpuPartitionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    CpuPartitionExtendedParameter* extendedParameters,
    std::uint32_t extendedParameterCount);
/// @brief Dynamically resolves `NtCreateCpuPartition` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateCpuPartition, NativeError> ResolveNtCreateCpuPartition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateCpuPartition>(s_cache, ModuleNames::NtDll, "NtCreateCpuPartition");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateCpuPartition(
    NtHandle* cpuPartitionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    CpuPartitionExtendedParameter* extendedParameters,
    std::uint32_t extendedParameterCount) noexcept
{
    const auto fn = ResolveNtCreateCpuPartition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cpuPartitionHandle, desiredAccess, objectAttributes, extendedParameters, extendedParameterCount);
}

/// @brief Native NT system call `NtCreateJobObject` (Build 10.0.26340.10032 ref SSN 0xB4, stack args = 0).
/// @param jobHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_RETRY, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateJobObject` (0x97BAF0).
/// @note Ref SSN 0xB4 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateJobObject (0x97BAF0).
/// @note Win32 callers: `kernel32!CreateJobObjectW`
using TFnNtCreateJobObject = NtStatus(CBNT_NTAPI*)(
    NtHandle* jobHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtCreateJobObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateJobObject, NativeError> ResolveNtCreateJobObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateJobObject>(s_cache, ModuleNames::NtDll, "NtCreateJobObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateJobObject(
    NtHandle* jobHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtCreateJobObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(jobHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtCreateJobSet` (Build 10.0.26340.10032 ref SSN 0xB5, stack args = 0).
/// @param numJob [in] Native type `ULONG`.
/// @param userJobSet [in] Native type `PVOID`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateJobSet` (0xA7E560) [ICF-folded with `xHalAllocatePmcCounterSet`].
/// @note Ref SSN 0xB5 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateJobSet (0xA7E560) [ICF-folded with xHalAllocatePmcCounterSet].
/// @note Win32 callers: `kernel32!CreateJobSet`
using TFnNtCreateJobSet = NtStatus(CBNT_NTAPI*)(std::uint32_t numJob, void* userJobSet, std::uint32_t flags);
/// @brief Dynamically resolves `NtCreateJobSet` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateJobSet, NativeError> ResolveNtCreateJobSet() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateJobSet>(s_cache, ModuleNames::NtDll, "NtCreateJobSet");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateJobSet(std::uint32_t numJob, void* userJobSet, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtCreateJobSet();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(numJob, userJobSet, flags);
}

/// @brief Native NT system call `NtIsProcessInJob` (Build 10.0.26340.10032 ref SSN 0x4F, stack args = 0).
/// @param processHandle [in] Native type `HANDLE`.
/// @param jobHandle [in,optional] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtIsProcessInJob` (0xA12FB0).
/// @note Ref SSN 0x4F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtIsProcessInJob (0xA12FB0).
/// @note Win32 callers: `kernelbase!IsProcessInJob`
using TFnNtIsProcessInJob = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, NtHandle jobHandle);
/// @brief Dynamically resolves `NtIsProcessInJob` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtIsProcessInJob, NativeError> ResolveNtIsProcessInJob() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtIsProcessInJob>(s_cache, ModuleNames::NtDll, "NtIsProcessInJob");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtIsProcessInJob(NtHandle processHandle, NtHandle jobHandle) noexcept
{
    const auto fn = ResolveNtIsProcessInJob();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, jobHandle);
}

/// @brief Native NT system call `NtOpenCpuPartition` (Build 10.0.26340.10032 ref SSN 0x127, stack args = 0).
/// @param cpuPartitionHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenCpuPartition` (0x78B460).
/// @note Ref SSN 0x127 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenCpuPartition (0x78B460).
using TFnNtOpenCpuPartition = NtStatus(CBNT_NTAPI*)(
    NtHandle* cpuPartitionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenCpuPartition` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenCpuPartition, NativeError> ResolveNtOpenCpuPartition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenCpuPartition>(s_cache, ModuleNames::NtDll, "NtOpenCpuPartition");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenCpuPartition(
    NtHandle* cpuPartitionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenCpuPartition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cpuPartitionHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtOpenJobObject` (Build 10.0.26340.10032 ref SSN 0x12B, stack args = 0).
/// @param jobObjectHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenJobObject` (0x97BA10).
/// @note Ref SSN 0x12B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenJobObject (0x97BA10).
/// @note Win32 callers: `kernel32!OpenJobObjectW`
using TFnNtOpenJobObject = NtStatus(CBNT_NTAPI*)(
    NtHandle* jobObjectHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenJobObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenJobObject, NativeError> ResolveNtOpenJobObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenJobObject>(s_cache, ModuleNames::NtDll, "NtOpenJobObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenJobObject(
    NtHandle* jobObjectHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenJobObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(jobObjectHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtQueryInformationCpuPartition` (Build 10.0.26340.10032 ref SSN 0x155, stack args = 1).
/// @param cpuPartitionHandle [in] Native type `HANDLE`.
/// @param cpuPartitionInformationClass [in] Native type `ULONG`.
/// @param cpuPartitionInformation [out,optional] Native type `PVOID`.
/// @param cpuPartitionInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_INFO_CLASS, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInformationCpuPartition` (0x78B510).
/// @note Ref SSN 0x155 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryInformationCpuPartition (0x78B510).
using TFnNtQueryInformationCpuPartition = NtStatus(CBNT_NTAPI*)(
    NtHandle cpuPartitionHandle,
    std::uint32_t cpuPartitionInformationClass,
    void* cpuPartitionInformation,
    std::uint32_t cpuPartitionInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryInformationCpuPartition` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInformationCpuPartition, NativeError> ResolveNtQueryInformationCpuPartition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInformationCpuPartition>(s_cache, ModuleNames::NtDll, "NtQueryInformationCpuPartition");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInformationCpuPartition(
    NtHandle cpuPartitionHandle,
    std::uint32_t cpuPartitionInformationClass,
    void* cpuPartitionInformation,
    std::uint32_t cpuPartitionInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryInformationCpuPartition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cpuPartitionHandle, cpuPartitionInformationClass, cpuPartitionInformation, cpuPartitionInformationLength, returnLength);
}

/// @brief Native NT system call `NtQueryInformationJobObject` (Build 10.0.26340.10032 ref SSN 0x157, stack args = 1).
/// @param jobObjectHandle [in] Native type `HANDLE`.
/// @param jobObjectInformationClass [in] Native type `JOBOBJECTINFOCLASS`.
/// @param jobObjectInformation [out] Native type `PVOID`.
/// @param jobObjectInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInformationJobObject` (0xA30340).
/// @note Ref SSN 0x157 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryInformationJobObject (0xA30340).
/// @note Win32 callers: `kernel32!QueryInformationJobObject`, `kernelbase!TerminateProcessOnMemoryExhaustion`, `kernelbase!UnhandledExceptionFilter`
using TFnNtQueryInformationJobObject = NtStatus(CBNT_NTAPI*)(
    NtHandle jobObjectHandle,
    JobObjectInformationClass jobObjectInformationClass,
    void* jobObjectInformation,
    std::uint32_t jobObjectInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryInformationJobObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInformationJobObject, NativeError> ResolveNtQueryInformationJobObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInformationJobObject>(s_cache, ModuleNames::NtDll, "NtQueryInformationJobObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInformationJobObject(
    NtHandle jobObjectHandle,
    JobObjectInformationClass jobObjectInformationClass,
    void* jobObjectInformation,
    std::uint32_t jobObjectInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryInformationJobObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(jobObjectHandle, jobObjectInformationClass, jobObjectInformation, jobObjectInformationLength, returnLength);
}

/// @brief Native NT system call `NtReplacePartitionUnit` (Build 10.0.26340.10032 ref SSN 0x185, stack args = 0).
/// @param targetPartition [in] Native type `PUNICODE_STRING`.
/// @param sparePartition [in] Native type `PUNICODE_STRING`.
/// @param flags [in,optional] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INVALID_PARAMETER_1, STATUS_INVALID_PARAMETER_2, STATUS_INVALID_PARAMETER_3, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtReplacePartitionUnit` (0x6B20D0).
/// @note Ref SSN 0x185 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 0/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReplacePartitionUnit (0x6B20D0).
/// @note Win32 callers: `kernel32!ReplacePartitionUnit`
using TFnNtReplacePartitionUnit = NtStatus(CBNT_NTAPI*)(
    UnicodeString* targetPartition,
    UnicodeString* sparePartition,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtReplacePartitionUnit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReplacePartitionUnit, NativeError> ResolveNtReplacePartitionUnit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReplacePartitionUnit>(s_cache, ModuleNames::NtDll, "NtReplacePartitionUnit");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReplacePartitionUnit(
    UnicodeString* targetPartition,
    UnicodeString* sparePartition,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtReplacePartitionUnit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetPartition, sparePartition, flags);
}

/// @brief Configures information (e.g., CPU group affinity moves for class 0) on a CPU partition object.
/// @param cpuPartitionHandle [in] Native type `HANDLE`.
/// @param cpuPartitionInformationClass [in] Native type `ULONG`.
/// @param cpuPartitionInformation [in] Native type `PVOID`.
/// @param cpuPartitionInformationLength [in] Native type `ULONG`.
/// @param reserved1 [reserved,optional] Native type `PVOID`.
/// @param reserved2 [reserved,optional] Native type `ULONG`.
/// @param returnLength [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_INFO_CLASS, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationCpuPartition` (0x78B700).
/// @note Ref SSN 0x1A6 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=3`, PreviousMode checked.
/// @note Provenance `manual_kernel_audit`: ntoskrnl!NtSetInformationCpuPartition (RVA 0x78B700) probes param 7 against MmUserProbeAddress (0x7FFFFFFF0000) for 4-byte write when PreviousMode != 0 and unconditionally writes *ReturnLength = 0 on exit.
using TFnNtSetInformationCpuPartition = NtStatus(CBNT_NTAPI*)(
    NtHandle cpuPartitionHandle,
    std::uint32_t cpuPartitionInformationClass,
    void* cpuPartitionInformation,
    std::uint32_t cpuPartitionInformationLength,
    void* reserved1,
    std::uint32_t reserved2,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtSetInformationCpuPartition` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationCpuPartition, NativeError> ResolveNtSetInformationCpuPartition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationCpuPartition>(s_cache, ModuleNames::NtDll, "NtSetInformationCpuPartition");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationCpuPartition(
    NtHandle cpuPartitionHandle,
    std::uint32_t cpuPartitionInformationClass,
    void* cpuPartitionInformation,
    std::uint32_t cpuPartitionInformationLength,
    void* reserved1,
    std::uint32_t reserved2,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtSetInformationCpuPartition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cpuPartitionHandle, cpuPartitionInformationClass, cpuPartitionInformation, cpuPartitionInformationLength, reserved1, reserved2, returnLength);
}

/// @brief Native NT system call `NtSetInformationJobObject` (Build 10.0.26340.10032 ref SSN 0x1AA, stack args = 0).
/// @param jobObjectHandle [in] Native type `HANDLE`.
/// @param jobObjectInformationClass [in] Native type `JOBOBJECTINFOCLASS`.
/// @param jobObjectInformation [in] Native type `PVOID`.
/// @param jobObjectInformationLength [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationJobObject` (0xA7F5F0).
/// @note Ref SSN 0x1AA (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetInformationJobObject (0xA7F5F0).
/// @note Win32 callers: `kernel32!SetInformationJobObject`, `kernel32!SetIoRateControlInformationJobObject`
using TFnNtSetInformationJobObject = NtStatus(CBNT_NTAPI*)(
    NtHandle jobObjectHandle,
    JobObjectInformationClass jobObjectInformationClass,
    void* jobObjectInformation,
    std::uint32_t jobObjectInformationLength);
/// @brief Dynamically resolves `NtSetInformationJobObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationJobObject, NativeError> ResolveNtSetInformationJobObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationJobObject>(s_cache, ModuleNames::NtDll, "NtSetInformationJobObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationJobObject(
    NtHandle jobObjectHandle,
    JobObjectInformationClass jobObjectInformationClass,
    void* jobObjectInformation,
    std::uint32_t jobObjectInformationLength) noexcept
{
    const auto fn = ResolveNtSetInformationJobObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(jobObjectHandle, jobObjectInformationClass, jobObjectInformation, jobObjectInformationLength);
}

/// @brief Native NT system call `NtTerminateJobObject` (Build 10.0.26340.10032 ref SSN 0x1D3, stack args = 0).
/// @param jobHandle [in] Native type `HANDLE`.
/// @param exitCode [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtTerminateJobObject` (0x97B970).
/// @note Ref SSN 0x1D3 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtTerminateJobObject (0x97B970).
/// @note Win32 callers: `kernel32!TerminateJobObject`
using TFnNtTerminateJobObject = NtStatus(CBNT_NTAPI*)(NtHandle jobHandle, std::uint32_t exitCode);
/// @brief Dynamically resolves `NtTerminateJobObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTerminateJobObject, NativeError> ResolveNtTerminateJobObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTerminateJobObject>(s_cache, ModuleNames::NtDll, "NtTerminateJobObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTerminateJobObject(NtHandle jobHandle, std::uint32_t exitCode) noexcept
{
    const auto fn = ResolveNtTerminateJobObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(jobHandle, exitCode);
}

} // namespace CbNt::Native
