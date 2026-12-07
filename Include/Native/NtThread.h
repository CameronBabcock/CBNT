#pragma once

/// @file NtThread.h
/// @brief Thread lifecycle, context, APC, impersonation, alert, and exception system calls.
/// @note Contains 31 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtAlertMultipleThreadByThreadId` (Build 10.0.26340.10032 ref SSN 0x6E, stack args = 0).
/// @param multipleThreadId [in] Native type `PHANDLE`.
/// @param count [in] Native type `ULONG`.
/// @param information [in,optional] Native type `PVOID`.
/// @param informationLength [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INVALID_PARAMETER, STATUS_NO_MEMORY, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlertMultipleThreadByThreadId` (0x791910).
/// @note Ref SSN 0x6E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlertMultipleThreadByThreadId (0x791910).
using TFnNtAlertMultipleThreadByThreadId = NtStatus(CBNT_NTAPI*)(
    NtHandle* multipleThreadId,
    std::uint32_t count,
    void* information,
    std::uint32_t informationLength);
/// @brief Dynamically resolves `NtAlertMultipleThreadByThreadId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlertMultipleThreadByThreadId, NativeError> ResolveNtAlertMultipleThreadByThreadId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlertMultipleThreadByThreadId>(s_cache, ModuleNames::NtDll, "NtAlertMultipleThreadByThreadId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlertMultipleThreadByThreadId(
    NtHandle* multipleThreadId,
    std::uint32_t count,
    void* information,
    std::uint32_t informationLength) noexcept
{
    const auto fn = ResolveNtAlertMultipleThreadByThreadId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(multipleThreadId, count, information, informationLength);
}

/// @brief Native NT system call `NtAlertResumeThread` (Build 10.0.26340.10032 ref SSN 0x6F, stack args = 0).
/// @param threadHandle [in] Native type `HANDLE`.
/// @param outputValue [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlertResumeThread` (0x78FB50).
/// @note Ref SSN 0x6F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 1/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlertResumeThread (0x78FB50).
using TFnNtAlertResumeThread = NtStatus(CBNT_NTAPI*)(NtHandle threadHandle, std::uint32_t* outputValue);
/// @brief Dynamically resolves `NtAlertResumeThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlertResumeThread, NativeError> ResolveNtAlertResumeThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlertResumeThread>(s_cache, ModuleNames::NtDll, "NtAlertResumeThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlertResumeThread(NtHandle threadHandle, std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveNtAlertResumeThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, outputValue);
}

/// @brief Native NT system call `NtAlertThread` (Build 10.0.26340.10032 ref SSN 0x70, stack args = 0).
/// @param threadHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlertThread` (0xA87310).
/// @note Ref SSN 0x70 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlertThread (0xA87310).
using TFnNtAlertThread = NtStatus(CBNT_NTAPI*)(NtHandle threadHandle);
/// @brief Dynamically resolves `NtAlertThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlertThread, NativeError> ResolveNtAlertThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlertThread>(s_cache, ModuleNames::NtDll, "NtAlertThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlertThread(NtHandle threadHandle) noexcept
{
    const auto fn = ResolveNtAlertThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle);
}

/// @brief Native NT system call `NtAlertThreadByThreadId` (Build 10.0.26340.10032 ref SSN 0x71, stack args = 0).
/// @param threadId [in] Native type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtAlertThreadByThreadId` (0x9AB8F0).
/// @note Ref SSN 0x71 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlertThreadByThreadId (0x9AB8F0).
using TFnNtAlertThreadByThreadId = NtStatus(CBNT_NTAPI*)(NtHandle threadId);
/// @brief Dynamically resolves `NtAlertThreadByThreadId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlertThreadByThreadId, NativeError> ResolveNtAlertThreadByThreadId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlertThreadByThreadId>(s_cache, ModuleNames::NtDll, "NtAlertThreadByThreadId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlertThreadByThreadId(NtHandle threadId) noexcept
{
    const auto fn = ResolveNtAlertThreadByThreadId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadId);
}

/// @brief Native NT system call `NtAlertThreadByThreadIdEx` (Build 10.0.26340.10032 ref SSN 0x72, stack args = 0).
/// @param threadId [in] Native type `HANDLE`.
/// @param lock [in,out,optional] Native type `PRTL_SRWLOCK`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INVALID_CID, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAlertThreadByThreadIdEx` (0x9AB910).
/// @note Ref SSN 0x72 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAlertThreadByThreadIdEx (0x9AB910).
using TFnNtAlertThreadByThreadIdEx = NtStatus(CBNT_NTAPI*)(NtHandle threadId, RtlSrwLock* lock);
/// @brief Dynamically resolves `NtAlertThreadByThreadIdEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAlertThreadByThreadIdEx, NativeError> ResolveNtAlertThreadByThreadIdEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAlertThreadByThreadIdEx>(s_cache, ModuleNames::NtDll, "NtAlertThreadByThreadIdEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAlertThreadByThreadIdEx(NtHandle threadId, RtlSrwLock* lock) noexcept
{
    const auto fn = ResolveNtAlertThreadByThreadIdEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadId, lock);
}

/// @brief Native NT system call `NtCallbackReturn` (Build 10.0.26340.10032 ref SSN 0x5, stack args = 0).
/// @param outputBuffer [in,optional] Native type `PVOID`.
/// @param outputLength [in] Native type `ULONG`.
/// @param status [in] Native type `NTSTATUS`.
/// @return `NtStatus` (observed kernel codes: STATUS_NO_CALLBACK_ACTIVE).
/// @note Kernel stub: `ntoskrnl.exe!NtCallbackReturn` (0x6BCBC0).
/// @note Ref SSN 0x5 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCallbackReturn (0x6BCBC0).
using TFnNtCallbackReturn = NtStatus(CBNT_NTAPI*)(void* outputBuffer, std::uint32_t outputLength, NtStatus status);
/// @brief Dynamically resolves `NtCallbackReturn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCallbackReturn, NativeError> ResolveNtCallbackReturn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCallbackReturn>(s_cache, ModuleNames::NtDll, "NtCallbackReturn");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCallbackReturn(void* outputBuffer, std::uint32_t outputLength, NtStatus status) noexcept
{
    const auto fn = ResolveNtCallbackReturn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, outputLength, status);
}

/// @brief Native NT system call `NtChangeThreadState` (Build 10.0.26340.10032 ref SSN 0x99, stack args = 2).
/// @param threadStateChangeHandle [in] Native type `HANDLE`.
/// @param threadHandle [in] Native type `HANDLE`.
/// @param stateChangeType [in] Native type `THREAD_STATE_CHANGE_TYPE`.
/// @param extendedInformation [in,optional] Native type `PVOID`.
/// @param extendedInformationLength [in,optional] Native type `SIZE_T`.
/// @param reserved [in,optional] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_INVALID_PARAMETER, STATUS_SUCCESS, STATUS_SUSPEND_COUNT_EXCEEDED).
/// @note Kernel stub: `ntoskrnl.exe!NtChangeThreadState` (0xAED2B0).
/// @note Ref SSN 0x99 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtChangeThreadState (0xAED2B0).
using TFnNtChangeThreadState = NtStatus(CBNT_NTAPI*)(
    NtHandle threadStateChangeHandle,
    NtHandle threadHandle,
    ThreadStateChangeType stateChangeType,
    void* extendedInformation,
    SizeT extendedInformationLength,
    std::uint32_t reserved);
/// @brief Dynamically resolves `NtChangeThreadState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtChangeThreadState, NativeError> ResolveNtChangeThreadState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtChangeThreadState>(s_cache, ModuleNames::NtDll, "NtChangeThreadState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtChangeThreadState(
    NtHandle threadStateChangeHandle,
    NtHandle threadHandle,
    ThreadStateChangeType stateChangeType,
    void* extendedInformation,
    SizeT extendedInformationLength,
    std::uint32_t reserved) noexcept
{
    const auto fn = ResolveNtChangeThreadState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadStateChangeHandle, threadHandle, stateChangeType, extendedInformation, extendedInformationLength, reserved);
}

/// @brief Native NT system call `NtContinue` (Build 10.0.26340.10032 ref SSN 0x43, stack args = 0).
/// @param contextRecord [in] Native type `PCONTEXT`.
/// @param testAlert [in] Native type `BOOLEAN`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtContinue` (0x6BB550).
/// @note Ref SSN 0x43 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtContinue (0x6BB550).
using TFnNtContinue = NtStatus(CBNT_NTAPI*)(void* contextRecord, NtBoolean testAlert);
/// @brief Dynamically resolves `NtContinue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtContinue, NativeError> ResolveNtContinue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtContinue>(s_cache, ModuleNames::NtDll, "NtContinue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtContinue(void* contextRecord, NtBoolean testAlert) noexcept
{
    const auto fn = ResolveNtContinue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextRecord, testAlert);
}

/// @brief Native NT system call `NtContinueEx` (Build 10.0.26340.10032 ref SSN 0xA5, stack args = 0).
/// @param contextRecord [in] Native type `PCONTEXT`.
/// @param continueArgument [in,optional] Native type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtContinueEx` (0x6BB560).
/// @note Ref SSN 0xA5 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtContinueEx (0x6BB560).
using TFnNtContinueEx = NtStatus(CBNT_NTAPI*)(void* contextRecord, void* continueArgument);
/// @brief Dynamically resolves `NtContinueEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtContinueEx, NativeError> ResolveNtContinueEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtContinueEx>(s_cache, ModuleNames::NtDll, "NtContinueEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtContinueEx(void* contextRecord, void* continueArgument) noexcept
{
    const auto fn = ResolveNtContinueEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextRecord, continueArgument);
}

/// @brief Native NT system call `NtCreateThread` (Build 10.0.26340.10032 ref SSN 0x4E, stack args = 4).
/// @param threadHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param processHandle [in] Native type `HANDLE`.
/// @param clientId [out,optional] Native type `PCLIENT_ID`.
/// @param threadContext [out,optional] Native type `PCONTEXT`.
/// @param initialTeb [in] Native type `PVOID`.
/// @param createSuspended [in] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_NOT_SUPPORTED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateThread` (0x788C40).
/// @note Ref SSN 0x4E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=4`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=4, SysWOW64 ret=32B, 8/8 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateThread (0x788C40).
using TFnNtCreateThread = NtStatus(CBNT_NTAPI*)(
    NtHandle* threadHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle,
    ClientId* clientId,
    void* threadContext,
    void* initialTeb,
    NtBoolean createSuspended);
/// @brief Dynamically resolves `NtCreateThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateThread, NativeError> ResolveNtCreateThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateThread>(s_cache, ModuleNames::NtDll, "NtCreateThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateThread(
    NtHandle* threadHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle,
    ClientId* clientId,
    void* threadContext,
    void* initialTeb,
    NtBoolean createSuspended) noexcept
{
    const auto fn = ResolveNtCreateThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, desiredAccess, objectAttributes, processHandle, clientId, threadContext, initialTeb, createSuspended);
}

/// @brief Native NT system call `NtCreateThreadEx` (Build 10.0.26340.10032 ref SSN 0xC9, stack args = 7).
/// @param threadHandle [out,optional] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param processHandle [in] Native type `HANDLE`.
/// @param startRoutine [out,optional] Native type `PVOID`.
/// @param argument [out,optional] Native type `PVOID`.
/// @param createFlags [in] Native type `ULONG`.
/// @param zeroBits [in] Native type `SIZE_T`.
/// @param stackSize [in] Native type `SIZE_T`.
/// @param maximumStackSize [in] Native type `SIZE_T`.
/// @param attributeList [in,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_INVALID_PARAMETER_7, STATUS_INVALID_PARAMETER_MIX, STATUS_NOT_SUPPORTED, STATUS_NO_MEMORY).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateThreadEx` (0x9E14C0).
/// @note Ref SSN 0xC9 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=7`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=7, SysWOW64 ret=44B, 11/11 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateThreadEx (0x9E14C0).
/// @note Win32 callers: `kernelbase!CreateRemoteThreadEx`
using TFnNtCreateThreadEx = NtStatus(CBNT_NTAPI*)(
    NtHandle* threadHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle,
    void* startRoutine,
    void* argument,
    std::uint32_t createFlags,
    SizeT zeroBits,
    SizeT stackSize,
    SizeT maximumStackSize,
    void* attributeList);
/// @brief Dynamically resolves `NtCreateThreadEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateThreadEx, NativeError> ResolveNtCreateThreadEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateThreadEx>(s_cache, ModuleNames::NtDll, "NtCreateThreadEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateThreadEx(
    NtHandle* threadHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle processHandle,
    void* startRoutine,
    void* argument,
    std::uint32_t createFlags,
    SizeT zeroBits,
    SizeT stackSize,
    SizeT maximumStackSize,
    void* attributeList) noexcept
{
    const auto fn = ResolveNtCreateThreadEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, desiredAccess, objectAttributes, processHandle, startRoutine, argument, createFlags, zeroBits, stackSize, maximumStackSize, attributeList);
}

/// @brief Native NT system call `NtCreateThreadStateChange` (Build 10.0.26340.10032 ref SSN 0xCA, stack args = 1).
/// @param threadStateChangeHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param threadHandle [in] Native type `HANDLE`.
/// @param flags [in,optional] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateThreadStateChange` (0xA6FB90).
/// @note Ref SSN 0xCA (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateThreadStateChange (0xA6FB90).
using TFnNtCreateThreadStateChange = NtStatus(CBNT_NTAPI*)(
    NtHandle* threadStateChangeHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle threadHandle,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtCreateThreadStateChange` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateThreadStateChange, NativeError> ResolveNtCreateThreadStateChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateThreadStateChange>(s_cache, ModuleNames::NtDll, "NtCreateThreadStateChange");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateThreadStateChange(
    NtHandle* threadStateChangeHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle threadHandle,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtCreateThreadStateChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadStateChangeHandle, desiredAccess, objectAttributes, threadHandle, flags);
}

/// @brief Native NT system call `NtGetContextThread` (Build 10.0.26340.10032 ref SSN 0xFB, stack args = 0).
/// @param threadHandle [in] Native type `HANDLE`.
/// @param context [in] Native type `const void*`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_HANDLE, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtGetContextThread` (0x866FB0).
/// @note Ref SSN 0xFB (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtGetContextThread (0x866FB0).
/// @note Win32 callers: `kernelbase!GetThreadContext`
using TFnNtGetContextThread = NtStatus(CBNT_NTAPI*)(NtHandle threadHandle, const void* context);
/// @brief Dynamically resolves `NtGetContextThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGetContextThread, NativeError> ResolveNtGetContextThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGetContextThread>(s_cache, ModuleNames::NtDll, "NtGetContextThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGetContextThread(NtHandle threadHandle, const void* context) noexcept
{
    const auto fn = ResolveNtGetContextThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, context);
}

/// @brief Native NT system call `NtGetNextThread` (Build 10.0.26340.10032 ref SSN 0x101, stack args = 2).
/// @param processHandle [in] Native type `HANDLE`.
/// @param threadHandle [in,optional] Native type `HANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param handleAttributes [in] Native type `ULONG`.
/// @param flags [in] Native type `ULONG`.
/// @param newThreadHandle [out] Native type `PHANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INVALID_PARAMETER, STATUS_NO_MORE_ENTRIES, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtGetNextThread` (0x8EEFC0).
/// @note Ref SSN 0x101 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtGetNextThread (0x8EEFC0).
using TFnNtGetNextThread = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    NtHandle threadHandle,
    AccessMask desiredAccess,
    std::uint32_t handleAttributes,
    std::uint32_t flags,
    NtHandle* newThreadHandle);
/// @brief Dynamically resolves `NtGetNextThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGetNextThread, NativeError> ResolveNtGetNextThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGetNextThread>(s_cache, ModuleNames::NtDll, "NtGetNextThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGetNextThread(
    NtHandle processHandle,
    NtHandle threadHandle,
    AccessMask desiredAccess,
    std::uint32_t handleAttributes,
    std::uint32_t flags,
    NtHandle* newThreadHandle) noexcept
{
    const auto fn = ResolveNtGetNextThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, threadHandle, desiredAccess, handleAttributes, flags, newThreadHandle);
}

/// @brief Native NT system call `NtImpersonateThread` (Build 10.0.26340.10032 ref SSN 0x106, stack args = 0).
/// @param threadHandle [in] Native type `HANDLE`.
/// @param threadHandle2 [in] Native type `HANDLE`.
/// @param securityQos [in,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtImpersonateThread` (0x970640).
/// @note Ref SSN 0x106 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 1/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtImpersonateThread (0x970640).
using TFnNtImpersonateThread = NtStatus(CBNT_NTAPI*)(NtHandle threadHandle, NtHandle threadHandle2, void* securityQos);
/// @brief Dynamically resolves `NtImpersonateThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtImpersonateThread, NativeError> ResolveNtImpersonateThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtImpersonateThread>(s_cache, ModuleNames::NtDll, "NtImpersonateThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtImpersonateThread(NtHandle threadHandle, NtHandle threadHandle2, void* securityQos) noexcept
{
    const auto fn = ResolveNtImpersonateThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, threadHandle2, securityQos);
}

/// @brief Native NT system call `NtOpenThread` (Build 10.0.26340.10032 ref SSN 0x13A, stack args = 0).
/// @param threadHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @param clientId [in,optional] Native type `PCLIENT_ID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenThread` (0x9B90C0).
/// @note Ref SSN 0x13A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenThread (0x9B90C0).
/// @note Win32 callers: `kernelbase!OpenThread`
using TFnNtOpenThread = NtStatus(CBNT_NTAPI*)(
    NtHandle* threadHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    ClientId* clientId);
/// @brief Dynamically resolves `NtOpenThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenThread, NativeError> ResolveNtOpenThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenThread>(s_cache, ModuleNames::NtDll, "NtOpenThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenThread(
    NtHandle* threadHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    ClientId* clientId) noexcept
{
    const auto fn = ResolveNtOpenThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, desiredAccess, objectAttributes, clientId);
}

/// @brief Native NT system call `NtQueryInformationThread` (Build 10.0.26340.10032 ref SSN 0x25, stack args = 1).
/// @param threadHandle [in] Native type `HANDLE`.
/// @param threadInformationClass [in] Native type `THREADINFOCLASS`.
/// @param threadInformation [out] Native type `PVOID`.
/// @param threadInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInformationThread` (0xAE6800).
/// @note Ref SSN 0x25 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=1, SysWOW64 ret=20B, ntoskrnl!NtQueryInformationThread (0xAE6800).
/// @note Win32 callers: `kernel32!SetThreadAffinityMask`, `kernelbase!GetExitCodeThread`, `kernelbase!GetProcessIdOfThread`, `kernelbase!GetThreadDescription`, `kernelbase!GetThreadGroupAffinity`, `kernelbase!GetThreadIOPendingFlag`
using TFnNtQueryInformationThread = NtStatus(CBNT_NTAPI*)(
    NtHandle threadHandle,
    ThreadInfoClass threadInformationClass,
    void* threadInformation,
    std::uint32_t threadInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryInformationThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInformationThread, NativeError> ResolveNtQueryInformationThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInformationThread>(s_cache, ModuleNames::NtDll, "NtQueryInformationThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInformationThread(
    NtHandle threadHandle,
    ThreadInfoClass threadInformationClass,
    void* threadInformation,
    std::uint32_t threadInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryInformationThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, threadInformationClass, threadInformation, threadInformationLength, returnLength);
}

/// @brief Native NT system call `NtQueueApcThread` (Build 10.0.26340.10032 ref SSN 0x45, stack args = 1).
/// @param threadHandle [in] Native type `HANDLE`.
/// @param apcRoutine [in] Native type `PVOID`.
/// @param apcArgument1 [in,optional] Native type `PVOID`.
/// @param apcArgument2 [in,optional] Native type `PVOID`.
/// @param apcArgument3 [in,optional] Native type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueueApcThread` (0x9ED080).
/// @note Ref SSN 0x45 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueueApcThread (0x9ED080).
using TFnNtQueueApcThread = NtStatus(CBNT_NTAPI*)(
    NtHandle threadHandle,
    void* apcRoutine,
    void* apcArgument1,
    void* apcArgument2,
    void* apcArgument3);
/// @brief Dynamically resolves `NtQueueApcThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueueApcThread, NativeError> ResolveNtQueueApcThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueueApcThread>(s_cache, ModuleNames::NtDll, "NtQueueApcThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueueApcThread(
    NtHandle threadHandle,
    void* apcRoutine,
    void* apcArgument1,
    void* apcArgument2,
    void* apcArgument3) noexcept
{
    const auto fn = ResolveNtQueueApcThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, apcRoutine, apcArgument1, apcArgument2, apcArgument3);
}

/// @brief Native NT system call `NtQueueApcThreadEx` (Build 10.0.26340.10032 ref SSN 0x173, stack args = 2).
/// @param threadHandle [in] Native type `HANDLE`.
/// @param reserveHandle [in,optional] Native type `HANDLE`.
/// @param apcRoutine [in] Native type `PVOID`.
/// @param apcArgument1 [in,optional] Native type `PVOID`.
/// @param apcArgument2 [in,optional] Native type `PVOID`.
/// @param apcArgument3 [in,optional] Native type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueueApcThreadEx` (0x9ED0C0).
/// @note Ref SSN 0x173 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueueApcThreadEx (0x9ED0C0).
using TFnNtQueueApcThreadEx = NtStatus(CBNT_NTAPI*)(
    NtHandle threadHandle,
    NtHandle reserveHandle,
    void* apcRoutine,
    void* apcArgument1,
    void* apcArgument2,
    void* apcArgument3);
/// @brief Dynamically resolves `NtQueueApcThreadEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueueApcThreadEx, NativeError> ResolveNtQueueApcThreadEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueueApcThreadEx>(s_cache, ModuleNames::NtDll, "NtQueueApcThreadEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueueApcThreadEx(
    NtHandle threadHandle,
    NtHandle reserveHandle,
    void* apcRoutine,
    void* apcArgument1,
    void* apcArgument2,
    void* apcArgument3) noexcept
{
    const auto fn = ResolveNtQueueApcThreadEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, reserveHandle, apcRoutine, apcArgument1, apcArgument2, apcArgument3);
}

/// @brief Native NT system call `NtQueueApcThreadEx2` (Build 10.0.26340.10032 ref SSN 0x174, stack args = 3).
/// @param threadHandle [in] Native type `HANDLE`.
/// @param reserveHandle [in,optional] Native type `HANDLE`.
/// @param apcFlags [in] Native type `ULONG`.
/// @param apcRoutine [in] Native type `PVOID`.
/// @param apcArgument1 [in,optional] Native type `PVOID`.
/// @param apcArgument2 [in,optional] Native type `PVOID`.
/// @param apcArgument3 [in,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_HANDLE, STATUS_INVALID_PARAMETER, STATUS_INVALID_PARAMETER_2, STATUS_NO_MEMORY, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtQueueApcThreadEx2` (0x9ED110).
/// @note Ref SSN 0x174 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=3`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=3, SysWOW64 ret=28B, 7/7 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueueApcThreadEx2 (0x9ED110).
/// @note Win32 callers: `kernelbase!QueueUserAPC`, `kernelbase!QueueUserAPC2`
using TFnNtQueueApcThreadEx2 = NtStatus(CBNT_NTAPI*)(
    NtHandle threadHandle,
    NtHandle reserveHandle,
    std::uint32_t apcFlags,
    void* apcRoutine,
    void* apcArgument1,
    void* apcArgument2,
    void* apcArgument3);
/// @brief Dynamically resolves `NtQueueApcThreadEx2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueueApcThreadEx2, NativeError> ResolveNtQueueApcThreadEx2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueueApcThreadEx2>(s_cache, ModuleNames::NtDll, "NtQueueApcThreadEx2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueueApcThreadEx2(
    NtHandle threadHandle,
    NtHandle reserveHandle,
    std::uint32_t apcFlags,
    void* apcRoutine,
    void* apcArgument1,
    void* apcArgument2,
    void* apcArgument3) noexcept
{
    const auto fn = ResolveNtQueueApcThreadEx2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, reserveHandle, apcFlags, apcRoutine, apcArgument1, apcArgument2, apcArgument3);
}

/// @brief Native NT system call `NtRaiseException` (Build 10.0.26340.10032 ref SSN 0x175, stack args = 0).
/// @param exceptionRecord [in] Native type `PEXCEPTION_RECORD`.
/// @param contextRecord [in] Native type `PCONTEXT`.
/// @param firstChance [in] Native type `BOOLEAN`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtRaiseException` (0x6BB9F0).
/// @note Ref SSN 0x175 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRaiseException (0x6BB9F0).
/// @note Win32 callers: `kernelbase!RaiseFailFastException`, `ntdll!RtlRaiseException`, `ntdll!RtlUnwindEx`
using TFnNtRaiseException = NtStatus(CBNT_NTAPI*)(void* exceptionRecord, void* contextRecord, NtBoolean firstChance);
/// @brief Dynamically resolves `NtRaiseException` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRaiseException, NativeError> ResolveNtRaiseException() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRaiseException>(s_cache, ModuleNames::NtDll, "NtRaiseException");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRaiseException(void* exceptionRecord, void* contextRecord, NtBoolean firstChance) noexcept
{
    const auto fn = ResolveNtRaiseException();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(exceptionRecord, contextRecord, firstChance);
}

/// @brief Native NT system call `NtRegisterThreadTerminatePort` (Build 10.0.26340.10032 ref SSN 0x17D, stack args = 0).
/// @param portHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtRegisterThreadTerminatePort` (0xA76BA0).
/// @note Ref SSN 0x17D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRegisterThreadTerminatePort (0xA76BA0).
using TFnNtRegisterThreadTerminatePort = NtStatus(CBNT_NTAPI*)(NtHandle portHandle);
/// @brief Dynamically resolves `NtRegisterThreadTerminatePort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRegisterThreadTerminatePort, NativeError> ResolveNtRegisterThreadTerminatePort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRegisterThreadTerminatePort>(s_cache, ModuleNames::NtDll, "NtRegisterThreadTerminatePort");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRegisterThreadTerminatePort(NtHandle portHandle) noexcept
{
    const auto fn = ResolveNtRegisterThreadTerminatePort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle);
}

/// @brief Native NT system call `NtResumeThread` (Build 10.0.26340.10032 ref SSN 0x52, stack args = 0).
/// @param threadHandle [in] Native type `HANDLE`.
/// @param previousSuspendCount [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtResumeThread` (0xA09DC0).
/// @note Ref SSN 0x52 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtResumeThread (0xA09DC0).
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`, `kernelbase!CreateRemoteThreadEx`, `kernelbase!ResumeThread`
using TFnNtResumeThread = NtStatus(CBNT_NTAPI*)(NtHandle threadHandle, std::uint32_t* previousSuspendCount);
/// @brief Dynamically resolves `NtResumeThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtResumeThread, NativeError> ResolveNtResumeThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtResumeThread>(s_cache, ModuleNames::NtDll, "NtResumeThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtResumeThread(NtHandle threadHandle, std::uint32_t* previousSuspendCount) noexcept
{
    const auto fn = ResolveNtResumeThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, previousSuspendCount);
}

/// @brief Native NT system call `NtSetContextThread` (Build 10.0.26340.10032 ref SSN 0x19B, stack args = 0).
/// @param threadHandle [in] Native type `HANDLE`.
/// @param context [in] Native type `const void*`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_HANDLE, STATUS_SET_CONTEXT_DENIED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetContextThread` (0xA85110).
/// @note Ref SSN 0x19B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetContextThread (0xA85110).
/// @note Win32 callers: `kernelbase!SetThreadContext`
using TFnNtSetContextThread = NtStatus(CBNT_NTAPI*)(NtHandle threadHandle, const void* context);
/// @brief Dynamically resolves `NtSetContextThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetContextThread, NativeError> ResolveNtSetContextThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetContextThread>(s_cache, ModuleNames::NtDll, "NtSetContextThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetContextThread(NtHandle threadHandle, const void* context) noexcept
{
    const auto fn = ResolveNtSetContextThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, context);
}

/// @brief Native NT system call `NtSetInformationThread` (Build 10.0.26340.10032 ref SSN 0xD, stack args = 0).
/// @param threadHandle [in] Native type `HANDLE`.
/// @param threadInformationClass [in] Native type `THREADINFOCLASS`.
/// @param threadInformation [in] Native type `PVOID`.
/// @param threadInformationLength [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationThread` (0x8EC7F0).
/// @note Ref SSN 0xD (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=0, SysWOW64 ret=16B, ntoskrnl!NtSetInformationThread (0x8EC7F0).
/// @note Win32 callers: `kernel32!SetThreadAffinityMask`, `kernelbase!BaseFormatObjectAttributes`, `kernelbase!BaseGetNamedObjectDirectory`, `kernelbase!ImpersonateLoggedOnUser`, `kernelbase!OpenEventW`, `kernelbase!OpenMutexW`
using TFnNtSetInformationThread = NtStatus(CBNT_NTAPI*)(
    NtHandle threadHandle,
    ThreadInfoClass threadInformationClass,
    void* threadInformation,
    std::uint32_t threadInformationLength);
/// @brief Dynamically resolves `NtSetInformationThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationThread, NativeError> ResolveNtSetInformationThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationThread>(s_cache, ModuleNames::NtDll, "NtSetInformationThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationThread(
    NtHandle threadHandle,
    ThreadInfoClass threadInformationClass,
    void* threadInformation,
    std::uint32_t threadInformationLength) noexcept
{
    const auto fn = ResolveNtSetInformationThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, threadInformationClass, threadInformation, threadInformationLength);
}

/// @brief Native NT system call `NtSetLdtEntries` (Build 10.0.26340.10032 ref SSN 0x1B6, stack args = 2).
/// @param selector0 [in] Native type `ULONG`.
/// @param entry0Low [in] Native type `ULONG`.
/// @param entry0Hi [in] Native type `ULONG`.
/// @param selector1 [in] Native type `ULONG`.
/// @param entry1Low [in] Native type `ULONG`.
/// @param entry1Hi [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSetLdtEntries` (0x4F8B20) [ICF-folded with `xKdEnumerateDebuggingDevices`].
/// @note Ref SSN 0x1B6 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetLdtEntries (0x4F8B20) [ICF-folded with xKdEnumerateDebuggingDevices].
using TFnNtSetLdtEntries = NtStatus(CBNT_NTAPI*)(
    std::uint32_t selector0,
    std::uint32_t entry0Low,
    std::uint32_t entry0Hi,
    std::uint32_t selector1,
    std::uint32_t entry1Low,
    std::uint32_t entry1Hi);
/// @brief Dynamically resolves `NtSetLdtEntries` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetLdtEntries, NativeError> ResolveNtSetLdtEntries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetLdtEntries>(s_cache, ModuleNames::NtDll, "NtSetLdtEntries");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetLdtEntries(
    std::uint32_t selector0,
    std::uint32_t entry0Low,
    std::uint32_t entry0Hi,
    std::uint32_t selector1,
    std::uint32_t entry1Low,
    std::uint32_t entry1Hi) noexcept
{
    const auto fn = ResolveNtSetLdtEntries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(selector0, entry0Low, entry0Hi, selector1, entry1Low, entry1Hi);
}

/// @brief Native NT system call `NtSetThreadExecutionState` (Build 10.0.26340.10032 ref SSN 0x1C0, stack args = 0).
/// @param esFlags [in] Native type `ULONG`.
/// @param outputValue [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_NOT_SUPPORTED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetThreadExecutionState` (0xABE0D0).
/// @note Ref SSN 0x1C0 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 1/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetThreadExecutionState (0xABE0D0).
/// @note Win32 callers: `kernel32!SetThreadExecutionState`
using TFnNtSetThreadExecutionState = NtStatus(CBNT_NTAPI*)(std::uint32_t esFlags, std::uint32_t* outputValue);
/// @brief Dynamically resolves `NtSetThreadExecutionState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetThreadExecutionState, NativeError> ResolveNtSetThreadExecutionState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetThreadExecutionState>(s_cache, ModuleNames::NtDll, "NtSetThreadExecutionState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetThreadExecutionState(std::uint32_t esFlags, std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveNtSetThreadExecutionState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(esFlags, outputValue);
}

/// @brief Native NT system call `NtSuspendThread` (Build 10.0.26340.10032 ref SSN 0x1D0, stack args = 0).
/// @param threadHandle [in] Native type `HANDLE`.
/// @param previousSuspendCount [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSuspendThread` (0x9DB1C0).
/// @note Ref SSN 0x1D0 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSuspendThread (0x9DB1C0).
/// @note Win32 callers: `kernelbase!SuspendThread`
using TFnNtSuspendThread = NtStatus(CBNT_NTAPI*)(NtHandle threadHandle, std::uint32_t* previousSuspendCount);
/// @brief Dynamically resolves `NtSuspendThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSuspendThread, NativeError> ResolveNtSuspendThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSuspendThread>(s_cache, ModuleNames::NtDll, "NtSuspendThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSuspendThread(NtHandle threadHandle, std::uint32_t* previousSuspendCount) noexcept
{
    const auto fn = ResolveNtSuspendThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, previousSuspendCount);
}

/// @brief Native NT system call `NtTerminateThread` (Build 10.0.26340.10032 ref SSN 0x53, stack args = 0).
/// @param threadHandle [in,optional] Native type `HANDLE`.
/// @param exitCode [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_CANT_TERMINATE_SELF, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtTerminateThread` (0x9CF890).
/// @note Ref SSN 0x53 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtTerminateThread (0x9CF890).
/// @note Win32 callers: `kernelbase!CreateRemoteThreadEx`, `kernelbase!TerminateThread`
using TFnNtTerminateThread = NtStatus(CBNT_NTAPI*)(NtHandle threadHandle, std::uint32_t exitCode);
/// @brief Dynamically resolves `NtTerminateThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTerminateThread, NativeError> ResolveNtTerminateThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTerminateThread>(s_cache, ModuleNames::NtDll, "NtTerminateThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTerminateThread(NtHandle threadHandle, std::uint32_t exitCode) noexcept
{
    const auto fn = ResolveNtTerminateThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, exitCode);
}

/// @brief Native NT system call `NtTestAlert` (Build 10.0.26340.10032 ref SSN 0x1D4, stack args = 0).
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtTestAlert` (0xA28260).
/// @note Ref SSN 0x1D4 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=0B, 0/0 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtTestAlert (0xA28260).
using TFnNtTestAlert = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtTestAlert` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTestAlert, NativeError> ResolveNtTestAlert() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTestAlert>(s_cache, ModuleNames::NtDll, "NtTestAlert");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTestAlert() noexcept
{
    const auto fn = ResolveNtTestAlert();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Native NT system call `NtUmsThreadYield` (Build 10.0.26340.10032 ref SSN 0x1D9, stack args = 0).
/// @param schedulerParam [in,optional] Native type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtUmsThreadYield` (0x4D8CB0) [ICF-folded with `xHalUnmaskInterrupt`].
/// @note Ref SSN 0x1D9 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtUmsThreadYield (0x4D8CB0) [ICF-folded with xHalUnmaskInterrupt].
using TFnNtUmsThreadYield = NtStatus(CBNT_NTAPI*)(void* schedulerParam);
/// @brief Dynamically resolves `NtUmsThreadYield` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUmsThreadYield, NativeError> ResolveNtUmsThreadYield() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUmsThreadYield>(s_cache, ModuleNames::NtDll, "NtUmsThreadYield");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtUmsThreadYield(void* schedulerParam) noexcept
{
    const auto fn = ResolveNtUmsThreadYield();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(schedulerParam);
}

} // namespace CbNt::Native
