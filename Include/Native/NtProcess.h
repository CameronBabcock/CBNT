#pragma once

/// @file NtProcess.h
/// @brief Process lifecycle, query/set information, state change, and WOB ticket system calls.
/// @note Contains 17 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtAcquireProcessActivityReference` (Build 10.0.26340.10032 ref SSN 0x68, stack args = 0).
/// @param activityReferenceHandle [out] Native type `PHANDLE`.
/// @param parentProcessHandle [in] Native type `HANDLE`.
/// @param reserved [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_3, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAcquireProcessActivityReference` (0xA8AF90).
/// @note Ref SSN 0x68 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAcquireProcessActivityReference (0xA8AF90).
using TFnNtAcquireProcessActivityReference = NtStatus(CBNT_NTAPI*)(
    NtHandle* activityReferenceHandle,
    NtHandle parentProcessHandle,
    std::uint32_t reserved);
/// @brief Dynamically resolves `NtAcquireProcessActivityReference` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAcquireProcessActivityReference, NativeError> ResolveNtAcquireProcessActivityReference() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAcquireProcessActivityReference>(s_cache, ModuleNames::NtDll, "NtAcquireProcessActivityReference");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAcquireProcessActivityReference(
    NtHandle* activityReferenceHandle,
    NtHandle parentProcessHandle,
    std::uint32_t reserved) noexcept
{
    const auto fn = ResolveNtAcquireProcessActivityReference();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(activityReferenceHandle, parentProcessHandle, reserved);
}

/// @brief Native NT system call `NtChangeProcessState` (Build 10.0.26340.10032 ref SSN 0x98, stack args = 2).
/// @param processStateChangeHandle [in] Native type `HANDLE`.
/// @param processHandle [in] Native type `HANDLE`.
/// @param stateChangeType [in] Native type `PROCESS_STATE_CHANGE_TYPE`.
/// @param extendedInformation [in,optional] Native type `PVOID`.
/// @param extendedInformationLength [in,optional] Native type `SIZE_T`.
/// @param reserved [in,optional] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_INVALID_PARAMETER, STATUS_PROCESS_IS_TERMINATING, STATUS_SUCCESS, STATUS_SUSPEND_COUNT_EXCEEDED).
/// @note Kernel stub: `ntoskrnl.exe!NtChangeProcessState` (0x78ADE0).
/// @note Ref SSN 0x98 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtChangeProcessState (0x78ADE0).
using TFnNtChangeProcessState = NtStatus(CBNT_NTAPI*)(
    NtHandle processStateChangeHandle,
    NtHandle processHandle,
    ProcessStateChangeType stateChangeType,
    void* extendedInformation,
    SizeT extendedInformationLength,
    std::uint32_t reserved);
/// @brief Dynamically resolves `NtChangeProcessState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtChangeProcessState, NativeError> ResolveNtChangeProcessState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtChangeProcessState>(s_cache, ModuleNames::NtDll, "NtChangeProcessState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtChangeProcessState(
    NtHandle processStateChangeHandle,
    NtHandle processHandle,
    ProcessStateChangeType stateChangeType,
    void* extendedInformation,
    SizeT extendedInformationLength,
    std::uint32_t reserved) noexcept
{
    const auto fn = ResolveNtChangeProcessState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processStateChangeHandle, processHandle, stateChangeType, extendedInformation, extendedInformationLength, reserved);
}

/// @brief Native NT system call `NtCreateProcess` (Build 10.0.26340.10032 ref SSN 0xC0, stack args = 4).
/// @param processHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param processHandle2 [in] Native type `HANDLE`.
/// @param flag [in,optional] Native type `BOOLEAN`.
/// @param sectionHandle [in] Native type `HANDLE`.
/// @param debugObjectHandle [in] Native type `HANDLE`.
/// @param tokenHandle [in] Native type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateProcess` (0x788B10).
/// @note Ref SSN 0xC0 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=4`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=4, SysWOW64 ret=32B, 4/8 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateProcess (0x788B10).
using TFnNtCreateProcess = NtStatus(CBNT_NTAPI*)(
    NtHandle* processHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle2,
    NtBoolean flag,
    NtHandle sectionHandle,
    NtHandle debugObjectHandle,
    NtHandle tokenHandle);
/// @brief Dynamically resolves `NtCreateProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateProcess, NativeError> ResolveNtCreateProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateProcess>(s_cache, ModuleNames::NtDll, "NtCreateProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateProcess(
    NtHandle* processHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle2,
    NtBoolean flag,
    NtHandle sectionHandle,
    NtHandle debugObjectHandle,
    NtHandle tokenHandle) noexcept
{
    const auto fn = ResolveNtCreateProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, desiredAccess, objectAttributes, processHandle2, flag, sectionHandle, debugObjectHandle, tokenHandle);
}

/// @brief Native NT system call `NtCreateProcessEx` (Build 10.0.26340.10032 ref SSN 0x4D, stack args = 5).
/// @param processHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param processHandle2 [in,optional] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param sectionHandle [in] Native type `HANDLE`.
/// @param debugObjectHandle [in] Native type `HANDLE`.
/// @param tokenHandle [in] Native type `HANDLE`.
/// @param unusedArg9 [in] Native type `ULONG_PTR`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateProcessEx` (0x788BA0).
/// @note Ref SSN 0x4D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 3/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateProcessEx (0x788BA0).
using TFnNtCreateProcessEx = NtStatus(CBNT_NTAPI*)(
    NtHandle* processHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle2,
    std::uint32_t flags,
    NtHandle sectionHandle,
    NtHandle debugObjectHandle,
    NtHandle tokenHandle,
    ULongPtr unusedArg9);
/// @brief Dynamically resolves `NtCreateProcessEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateProcessEx, NativeError> ResolveNtCreateProcessEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateProcessEx>(s_cache, ModuleNames::NtDll, "NtCreateProcessEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateProcessEx(
    NtHandle* processHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle2,
    std::uint32_t flags,
    NtHandle sectionHandle,
    NtHandle debugObjectHandle,
    NtHandle tokenHandle,
    ULongPtr unusedArg9) noexcept
{
    const auto fn = ResolveNtCreateProcessEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, desiredAccess, objectAttributes, processHandle2, flags, sectionHandle, debugObjectHandle, tokenHandle, unusedArg9);
}

/// @brief Native NT system call `NtCreateProcessStateChange` (Build 10.0.26340.10032 ref SSN 0xC1, stack args = 1).
/// @param processStateChangeHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param processHandle [in] Native type `HANDLE`.
/// @param flags [in,optional] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateProcessStateChange` (0x78B2B0).
/// @note Ref SSN 0xC1 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateProcessStateChange (0x78B2B0).
using TFnNtCreateProcessStateChange = NtStatus(CBNT_NTAPI*)(
    NtHandle* processStateChangeHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtCreateProcessStateChange` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateProcessStateChange, NativeError> ResolveNtCreateProcessStateChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateProcessStateChange>(s_cache, ModuleNames::NtDll, "NtCreateProcessStateChange");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateProcessStateChange(
    NtHandle* processStateChangeHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtCreateProcessStateChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processStateChangeHandle, desiredAccess, objectAttributes, processHandle, flags);
}

/// @brief Native NT system call `NtCreateUserProcess` (Build 10.0.26340.10032 ref SSN 0xD1, stack args = 7).
/// @param processHandle [out] Native type `PHANDLE`.
/// @param threadHandle [out] Native type `PHANDLE`.
/// @param processDesiredAccess [in] Native type `ACCESS_MASK`.
/// @param threadDesiredAccess [in] Native type `ACCESS_MASK`.
/// @param processObjectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param threadObjectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param processFlags [in] Native type `ULONG`.
/// @param threadFlags [in] Native type `ULONG`.
/// @param processParameters [in,optional] Native type `PVOID`.
/// @param createInfo [in,out] Native type `PVOID`.
/// @param attributeList [in,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INVALID_PARAMETER, STATUS_INVALID_PARAMETER_MIX, STATUS_PRIVILEGE_NOT_HELD, STATUS_RETRY, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateUserProcess` (0xAED750).
/// @note Ref SSN 0xD1 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=7`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=7, SysWOW64 ret=44B, 11/11 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateUserProcess (0xAED750).
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`
using TFnNtCreateUserProcess = NtStatus(CBNT_NTAPI*)(
    NtHandle* processHandle,
    NtHandle* threadHandle,
    AccessMask processDesiredAccess,
    AccessMask threadDesiredAccess,
    ObjectAttributes* processObjectAttributes,
    ObjectAttributes* threadObjectAttributes,
    std::uint32_t processFlags,
    std::uint32_t threadFlags,
    void* processParameters,
    void* createInfo,
    void* attributeList);
/// @brief Dynamically resolves `NtCreateUserProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateUserProcess, NativeError> ResolveNtCreateUserProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateUserProcess>(s_cache, ModuleNames::NtDll, "NtCreateUserProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateUserProcess(
    NtHandle* processHandle,
    NtHandle* threadHandle,
    AccessMask processDesiredAccess,
    AccessMask threadDesiredAccess,
    ObjectAttributes* processObjectAttributes,
    ObjectAttributes* threadObjectAttributes,
    std::uint32_t processFlags,
    std::uint32_t threadFlags,
    void* processParameters,
    void* createInfo,
    void* attributeList) noexcept
{
    const auto fn = ResolveNtCreateUserProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, threadHandle, processDesiredAccess, threadDesiredAccess, processObjectAttributes, threadObjectAttributes, processFlags, threadFlags, processParameters, createInfo, attributeList);
}

/// @brief Native NT system call `NtGetCurrentProcessorNumber` (Build 10.0.26340.10032 ref SSN 0xFC, stack args = 0).
/// @return `std::uint32_t`
/// @note Kernel stub: `ntoskrnl.exe!NtGetCurrentProcessorNumber` (0xA90900).
/// @note Ref SSN 0xFC (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=0B, 0/0 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtGetCurrentProcessorNumber (0xA90900).
using TFnNtGetCurrentProcessorNumber = std::uint32_t(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGetCurrentProcessorNumber` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGetCurrentProcessorNumber, NativeError> ResolveNtGetCurrentProcessorNumber() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGetCurrentProcessorNumber>(s_cache, ModuleNames::NtDll, "NtGetCurrentProcessorNumber");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGetCurrentProcessorNumber() noexcept
{
    const auto fn = ResolveNtGetCurrentProcessorNumber();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Native NT system call `NtGetCurrentProcessorNumberEx` (Build 10.0.26340.10032 ref SSN 0xFD, stack args = 0).
/// @param processorNumber [out] Native type `PVOID`.
/// @return `std::uint32_t`
/// @note Kernel stub: `ntoskrnl.exe!NtGetCurrentProcessorNumberEx` (0x789BF0).
/// @note Ref SSN 0xFD (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtGetCurrentProcessorNumberEx (0x789BF0).
using TFnNtGetCurrentProcessorNumberEx = std::uint32_t(CBNT_NTAPI*)(void* processorNumber);
/// @brief Dynamically resolves `NtGetCurrentProcessorNumberEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGetCurrentProcessorNumberEx, NativeError> ResolveNtGetCurrentProcessorNumberEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGetCurrentProcessorNumberEx>(s_cache, ModuleNames::NtDll, "NtGetCurrentProcessorNumberEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGetCurrentProcessorNumberEx(void* processorNumber) noexcept
{
    const auto fn = ResolveNtGetCurrentProcessorNumberEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processorNumber);
}

/// @brief Native NT system call `NtGetNextProcess` (Build 10.0.26340.10032 ref SSN 0x100, stack args = 1).
/// @param processHandle [in,optional] Native type `HANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param handleAttributes [in] Native type `ULONG`.
/// @param flags [in] Native type `ULONG`.
/// @param newProcessHandle [out] Native type `PHANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INVALID_PARAMETER, STATUS_NO_MORE_ENTRIES, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtGetNextProcess` (0x890610).
/// @note Ref SSN 0x100 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtGetNextProcess (0x890610).
using TFnNtGetNextProcess = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    AccessMask desiredAccess,
    std::uint32_t handleAttributes,
    std::uint32_t flags,
    NtHandle* newProcessHandle);
/// @brief Dynamically resolves `NtGetNextProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGetNextProcess, NativeError> ResolveNtGetNextProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGetNextProcess>(s_cache, ModuleNames::NtDll, "NtGetNextProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGetNextProcess(
    NtHandle processHandle,
    AccessMask desiredAccess,
    std::uint32_t handleAttributes,
    std::uint32_t flags,
    NtHandle* newProcessHandle) noexcept
{
    const auto fn = ResolveNtGetNextProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, desiredAccess, handleAttributes, flags, newProcessHandle);
}

/// @brief Queries work-on-behalf (WOB) thread ticket QoS (class 0) or scheduling priority (class 1).
/// @param ticketInformationClass [in] Native type `WOB_INFORMATION_CLASS`.
/// @param ticketInformation [in,out] Native type `PVOID`.
/// @param ticketInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_INFO_CLASS, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtManageWobTicket` (0x791D70).
/// @note Ref SSN 0x11C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `manual_kernel_audit`: New/undocumented syscall (SSN 0x11C, KiArgumentTable sa=0 -> 4 params).
using TFnNtManageWobTicket = NtStatus(CBNT_NTAPI*)(
    WobInformationClass ticketInformationClass,
    void* ticketInformation,
    std::uint32_t ticketInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtManageWobTicket` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtManageWobTicket, NativeError> ResolveNtManageWobTicket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtManageWobTicket>(s_cache, ModuleNames::NtDll, "NtManageWobTicket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtManageWobTicket(
    WobInformationClass ticketInformationClass,
    void* ticketInformation,
    std::uint32_t ticketInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtManageWobTicket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ticketInformationClass, ticketInformation, ticketInformationLength, returnLength);
}

/// @brief Native NT system call `NtOpenProcess` (Build 10.0.26340.10032 ref SSN 0x26, stack args = 0).
/// @param processHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @param clientId [in,optional] Native type `PCLIENT_ID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenProcess` (0x9EE860).
/// @note Ref SSN 0x26 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenProcess (0x9EE860).
/// @note Win32 callers: `kernelbase!GetProcessVersion`, `kernelbase!OpenProcess`, `kernelbase!ProcessIdToSessionId`
using TFnNtOpenProcess = NtStatus(CBNT_NTAPI*)(
    NtHandle* processHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    ClientId* clientId);
/// @brief Dynamically resolves `NtOpenProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenProcess, NativeError> ResolveNtOpenProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenProcess>(s_cache, ModuleNames::NtDll, "NtOpenProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenProcess(
    NtHandle* processHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    ClientId* clientId) noexcept
{
    const auto fn = ResolveNtOpenProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, desiredAccess, objectAttributes, clientId);
}

/// @brief Native NT system call `NtQueryInformationProcess` (Build 10.0.26340.10032 ref SSN 0x19, stack args = 1).
/// @param processHandle [in] Native type `HANDLE`.
/// @param processInformationClass [in] Native type `PROCESSINFOCLASS`.
/// @param processInformation [out] Native type `PVOID`.
/// @param processInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInformationProcess` (0x9AF9E0).
/// @note Ref SSN 0x19 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=1, SysWOW64 ret=20B, ntoskrnl!NtQueryInformationProcess (0x9AF9E0).
/// @note Win32 callers: `kernel32!GetProcessAffinityMask`, `kernel32!GetProcessIoCounters`, `kernelbase!CheckRemoteDebuggerPresent`, `kernelbase!CreateProcessInternalW`, `kernelbase!CreateRemoteThreadEx`, `kernelbase!EmptyWorkingSet`
using TFnNtQueryInformationProcess = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    ProcessInfoClass processInformationClass,
    void* processInformation,
    std::uint32_t processInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryInformationProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInformationProcess, NativeError> ResolveNtQueryInformationProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInformationProcess>(s_cache, ModuleNames::NtDll, "NtQueryInformationProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInformationProcess(
    NtHandle processHandle,
    ProcessInfoClass processInformationClass,
    void* processInformation,
    std::uint32_t processInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryInformationProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, processInformationClass, processInformation, processInformationLength, returnLength);
}

/// @brief Native NT system call `NtQueryPortInformationProcess` (Build 10.0.26340.10032 ref SSN 0x166, stack args = 0).
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueryPortInformationProcess` (0x7128F0) [ICF-folded with `CmpCleanUpHigherLayerKcbCachesPreCallback`].
/// @note Ref SSN 0x166 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=0B, 0/0 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryPortInformationProcess (0x7128F0) [ICF-folded with CmpCleanUpHigherLayerKcbCachesPreCallback].
using TFnNtQueryPortInformationProcess = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtQueryPortInformationProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryPortInformationProcess, NativeError> ResolveNtQueryPortInformationProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryPortInformationProcess>(s_cache, ModuleNames::NtDll, "NtQueryPortInformationProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryPortInformationProcess() noexcept
{
    const auto fn = ResolveNtQueryPortInformationProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Native NT system call `NtResumeProcess` (Build 10.0.26340.10032 ref SSN 0x18B, stack args = 0).
/// @param processHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtResumeProcess` (0x707A70).
/// @note Ref SSN 0x18B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtResumeProcess (0x707A70).
using TFnNtResumeProcess = NtStatus(CBNT_NTAPI*)(NtHandle processHandle);
/// @brief Dynamically resolves `NtResumeProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtResumeProcess, NativeError> ResolveNtResumeProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtResumeProcess>(s_cache, ModuleNames::NtDll, "NtResumeProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtResumeProcess(NtHandle processHandle) noexcept
{
    const auto fn = ResolveNtResumeProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle);
}

/// @brief Native NT system call `NtSetInformationProcess` (Build 10.0.26340.10032 ref SSN 0x1C, stack args = 0).
/// @param processHandle [in] Native type `HANDLE`.
/// @param processInformationClass [in] Native type `PROCESSINFOCLASS`.
/// @param processInformation [in] Native type `PVOID`.
/// @param processInformationLength [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationProcess` (0xAE8410).
/// @note Ref SSN 0x1C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetInformationProcess (0xAE8410).
/// @note Win32 callers: `kernel32!SetProcessAffinityMask`, `kernelbase!EmptyWorkingSet`, `kernelbase!EnableProcessOptionalXStateFeatures`, `kernelbase!InitializeProcessForWsWatch`, `kernelbase!SetErrorMode`, `kernelbase!SetPriorityClass`
using TFnNtSetInformationProcess = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    ProcessInfoClass processInformationClass,
    void* processInformation,
    std::uint32_t processInformationLength);
/// @brief Dynamically resolves `NtSetInformationProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationProcess, NativeError> ResolveNtSetInformationProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationProcess>(s_cache, ModuleNames::NtDll, "NtSetInformationProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationProcess(
    NtHandle processHandle,
    ProcessInfoClass processInformationClass,
    void* processInformation,
    std::uint32_t processInformationLength) noexcept
{
    const auto fn = ResolveNtSetInformationProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, processInformationClass, processInformation, processInformationLength);
}

/// @brief Native NT system call `NtSuspendProcess` (Build 10.0.26340.10032 ref SSN 0x1CF, stack args = 0).
/// @param processHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSuspendProcess` (0x9DAA10).
/// @note Ref SSN 0x1CF (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSuspendProcess (0x9DAA10).
using TFnNtSuspendProcess = NtStatus(CBNT_NTAPI*)(NtHandle processHandle);
/// @brief Dynamically resolves `NtSuspendProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSuspendProcess, NativeError> ResolveNtSuspendProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSuspendProcess>(s_cache, ModuleNames::NtDll, "NtSuspendProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSuspendProcess(NtHandle processHandle) noexcept
{
    const auto fn = ResolveNtSuspendProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle);
}

/// @brief Native NT system call `NtTerminateProcess` (Build 10.0.26340.10032 ref SSN 0x2C, stack args = 0).
/// @param processHandle [in,optional] Native type `HANDLE`.
/// @param exitCode [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_NOT_SUPPORTED, STATUS_SUCCESS, STATUS_WAIT_1).
/// @note Kernel stub: `ntoskrnl.exe!NtTerminateProcess` (0xAEF430).
/// @note Ref SSN 0x2C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtTerminateProcess (0xAEF430).
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`, `kernelbase!TerminateProcess`, `kernelbase!UnhandledExceptionFilter`
using TFnNtTerminateProcess = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, std::uint32_t exitCode);
/// @brief Dynamically resolves `NtTerminateProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTerminateProcess, NativeError> ResolveNtTerminateProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTerminateProcess>(s_cache, ModuleNames::NtDll, "NtTerminateProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTerminateProcess(NtHandle processHandle, std::uint32_t exitCode) noexcept
{
    const auto fn = ResolveNtTerminateProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, exitCode);
}

} // namespace CbNt::Native
