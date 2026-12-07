#pragma once

/// @file NtSync.h
/// @brief Events, mutants, semaphores, timers, keyed events, wait completion packets, and worker factories.
/// @note Contains 59 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtAssociateWaitCompletionPacket` (Build 10.0.26340.10032 ref SSN 0x92, stack args = 4).
/// @param waitCompletionPacketHandle [in] Native type `HANDLE`.
/// @param ioCompletionHandle [in] Native type `HANDLE`.
/// @param targetObjectHandle [in] Native type `HANDLE`.
/// @param keyContext [in,optional] Native type `PVOID`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatus [in] Native type `NTSTATUS`.
/// @param ioStatusInformation [in] Native type `ULONG_PTR`.
/// @param alreadySignaled [out,optional] Native type `PBOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_1, STATUS_INVALID_PARAMETER_3, STATUS_INVALID_STATE_TRANSITION, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAssociateWaitCompletionPacket` (0x201D70).
/// @note Ref SSN 0x92 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=4`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=4, SysWOW64 ret=32B, 8/8 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAssociateWaitCompletionPacket (0x201D70).
using TFnNtAssociateWaitCompletionPacket = NtStatus(CBNT_NTAPI*)(
    NtHandle waitCompletionPacketHandle,
    NtHandle ioCompletionHandle,
    NtHandle targetObjectHandle,
    void* keyContext,
    void* apcContext,
    NtStatus ioStatus,
    ULongPtr ioStatusInformation,
    NtBoolean* alreadySignaled);
/// @brief Dynamically resolves `NtAssociateWaitCompletionPacket` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAssociateWaitCompletionPacket, NativeError> ResolveNtAssociateWaitCompletionPacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAssociateWaitCompletionPacket>(s_cache, ModuleNames::NtDll, "NtAssociateWaitCompletionPacket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAssociateWaitCompletionPacket(
    NtHandle waitCompletionPacketHandle,
    NtHandle ioCompletionHandle,
    NtHandle targetObjectHandle,
    void* keyContext,
    void* apcContext,
    NtStatus ioStatus,
    ULongPtr ioStatusInformation,
    NtBoolean* alreadySignaled) noexcept
{
    const auto fn = ResolveNtAssociateWaitCompletionPacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(waitCompletionPacketHandle, ioCompletionHandle, targetObjectHandle, keyContext, apcContext, ioStatus, ioStatusInformation, alreadySignaled);
}

/// @brief Native NT system call `NtCancelTimer` (Build 10.0.26340.10032 ref SSN 0x61, stack args = 0).
/// @param timerHandle [in] Native type `HANDLE`.
/// @param currentState [out,optional] Native type `PBOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCancelTimer` (0x425360).
/// @note Ref SSN 0x61 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCancelTimer (0x425360).
/// @note Win32 callers: `kernelbase!CancelWaitableTimer`, `winmm!timeKillEvent`
using TFnNtCancelTimer = NtStatus(CBNT_NTAPI*)(NtHandle timerHandle, NtBoolean* currentState);
/// @brief Dynamically resolves `NtCancelTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCancelTimer, NativeError> ResolveNtCancelTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCancelTimer>(s_cache, ModuleNames::NtDll, "NtCancelTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCancelTimer(NtHandle timerHandle, NtBoolean* currentState) noexcept
{
    const auto fn = ResolveNtCancelTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, currentState);
}

/// @brief Native NT system call `NtCancelTimer2` (Build 10.0.26340.10032 ref SSN 0x96, stack args = 0).
/// @param timerHandle [in] Native type `HANDLE`.
/// @param parameters [in,optional] Native type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCancelTimer2` (0x35AEC0).
/// @note Ref SSN 0x96 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCancelTimer2 (0x35AEC0).
using TFnNtCancelTimer2 = NtStatus(CBNT_NTAPI*)(NtHandle timerHandle, void* parameters);
/// @brief Dynamically resolves `NtCancelTimer2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCancelTimer2, NativeError> ResolveNtCancelTimer2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCancelTimer2>(s_cache, ModuleNames::NtDll, "NtCancelTimer2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCancelTimer2(NtHandle timerHandle, void* parameters) noexcept
{
    const auto fn = ResolveNtCancelTimer2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, parameters);
}

/// @brief Native NT system call `NtCancelWaitCompletionPacket` (Build 10.0.26340.10032 ref SSN 0x97, stack args = 0).
/// @param waitCompletionPacketHandle [in] Native type `HANDLE`.
/// @param removeSignaledPacket [in] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_CANCELLED, STATUS_INVALID_STATE_TRANSITION, STATUS_PENDING, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCancelWaitCompletionPacket` (0x200740).
/// @note Ref SSN 0x97 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCancelWaitCompletionPacket (0x200740).
using TFnNtCancelWaitCompletionPacket = NtStatus(CBNT_NTAPI*)(NtHandle waitCompletionPacketHandle, NtBoolean removeSignaledPacket);
/// @brief Dynamically resolves `NtCancelWaitCompletionPacket` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCancelWaitCompletionPacket, NativeError> ResolveNtCancelWaitCompletionPacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCancelWaitCompletionPacket>(s_cache, ModuleNames::NtDll, "NtCancelWaitCompletionPacket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCancelWaitCompletionPacket(NtHandle waitCompletionPacketHandle, NtBoolean removeSignaledPacket) noexcept
{
    const auto fn = ResolveNtCancelWaitCompletionPacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(waitCompletionPacketHandle, removeSignaledPacket);
}

/// @brief Native NT system call `NtClearEvent` (Build 10.0.26340.10032 ref SSN 0x3E, stack args = 0).
/// @param eventHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtClearEvent` (0x85E9E0).
/// @note Ref SSN 0x3E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtClearEvent (0x85E9E0).
/// @note Win32 callers: `kernelbase!ResetEvent`
using TFnNtClearEvent = NtStatus(CBNT_NTAPI*)(NtHandle eventHandle);
/// @brief Dynamically resolves `NtClearEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtClearEvent, NativeError> ResolveNtClearEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtClearEvent>(s_cache, ModuleNames::NtDll, "NtClearEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtClearEvent(NtHandle eventHandle) noexcept
{
    const auto fn = ResolveNtClearEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle);
}

/// @brief Native NT system call `NtCreateEvent` (Build 10.0.26340.10032 ref SSN 0x48, stack args = 1).
/// @param eventHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param eventType [in] Native type `EVENT_TYPE`.
/// @param initialState [in] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateEvent` (0x881300).
/// @note Ref SSN 0x48 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateEvent (0x881300).
/// @note Win32 callers: `kernelbase!CreateEventA`, `kernelbase!CreateEventExA`, `kernelbase!CreateEventExW`, `kernelbase!CreateEventW`, `kernelbase!DisconnectNamedPipe`, `kernelbase!ImpersonateNamedPipeClient`
using TFnNtCreateEvent = NtStatus(CBNT_NTAPI*)(
    NtHandle* eventHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    EventType eventType,
    NtBoolean initialState);
/// @brief Dynamically resolves `NtCreateEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateEvent, NativeError> ResolveNtCreateEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateEvent>(s_cache, ModuleNames::NtDll, "NtCreateEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateEvent(
    NtHandle* eventHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    EventType eventType,
    NtBoolean initialState) noexcept
{
    const auto fn = ResolveNtCreateEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle, desiredAccess, objectAttributes, eventType, initialState);
}

/// @brief Native NT system call `NtCreateEventPair` (Build 10.0.26340.10032 ref SSN 0xB0, stack args = 0).
/// @param eventPairHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateEventPair` (0x70C850) [ICF-folded with `NtWaitLowEventPair`].
/// @note Ref SSN 0xB0 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateEventPair (0x70C850) [ICF-folded with NtWaitLowEventPair].
using TFnNtCreateEventPair = NtStatus(CBNT_NTAPI*)(
    NtHandle* eventPairHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtCreateEventPair` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateEventPair, NativeError> ResolveNtCreateEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateEventPair>(s_cache, ModuleNames::NtDll, "NtCreateEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateEventPair(
    NtHandle* eventPairHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtCreateEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtCreateIRTimer` (Build 10.0.26340.10032 ref SSN 0xB1, stack args = 0).
/// @param irTimerHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateIRTimer` (0x7D3C10).
/// @note Ref SSN 0xB1 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateIRTimer (0x7D3C10).
using TFnNtCreateIRTimer = NtStatus(CBNT_NTAPI*)(
    NtHandle* irTimerHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtCreateIRTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateIRTimer, NativeError> ResolveNtCreateIRTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateIRTimer>(s_cache, ModuleNames::NtDll, "NtCreateIRTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateIRTimer(
    NtHandle* irTimerHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtCreateIRTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(irTimerHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtCreateKeyedEvent` (Build 10.0.26340.10032 ref SSN 0xB7, stack args = 0).
/// @param keyedEventHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_4, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateKeyedEvent` (0x7DD990).
/// @note Ref SSN 0xB7 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateKeyedEvent (0x7DD990).
using TFnNtCreateKeyedEvent = NtStatus(CBNT_NTAPI*)(
    NtHandle* keyedEventHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtCreateKeyedEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateKeyedEvent, NativeError> ResolveNtCreateKeyedEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateKeyedEvent>(s_cache, ModuleNames::NtDll, "NtCreateKeyedEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateKeyedEvent(
    NtHandle* keyedEventHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtCreateKeyedEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyedEventHandle, desiredAccess, objectAttributes, flags);
}

/// @brief Native NT system call `NtCreateMutant` (Build 10.0.26340.10032 ref SSN 0xBA, stack args = 0).
/// @param mutantHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param initialOwner [in] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateMutant` (0x87BBF0).
/// @note Ref SSN 0xBA (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateMutant (0x87BBF0).
/// @note Win32 callers: `kernelbase!CreateMutexExW`, `kernelbase!CreateMutexW`
using TFnNtCreateMutant = NtStatus(CBNT_NTAPI*)(
    NtHandle* mutantHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtBoolean initialOwner);
/// @brief Dynamically resolves `NtCreateMutant` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateMutant, NativeError> ResolveNtCreateMutant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateMutant>(s_cache, ModuleNames::NtDll, "NtCreateMutant");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateMutant(
    NtHandle* mutantHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtBoolean initialOwner) noexcept
{
    const auto fn = ResolveNtCreateMutant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mutantHandle, desiredAccess, objectAttributes, initialOwner);
}

/// @brief Native NT system call `NtCreateSemaphore` (Build 10.0.26340.10032 ref SSN 0xC7, stack args = 1).
/// @param semaphoreHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param initialCount [in] Native type `LONG`.
/// @param maximumCount [in] Native type `LONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateSemaphore` (0x87C310).
/// @note Ref SSN 0xC7 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateSemaphore (0x87C310).
/// @note Win32 callers: `kernelbase!CreateSemaphoreExW`, `kernelbase!CreateSemaphoreW`
using TFnNtCreateSemaphore = NtStatus(CBNT_NTAPI*)(
    NtHandle* semaphoreHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::int32_t initialCount,
    std::int32_t maximumCount);
/// @brief Dynamically resolves `NtCreateSemaphore` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateSemaphore, NativeError> ResolveNtCreateSemaphore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateSemaphore>(s_cache, ModuleNames::NtDll, "NtCreateSemaphore");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateSemaphore(
    NtHandle* semaphoreHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::int32_t initialCount,
    std::int32_t maximumCount) noexcept
{
    const auto fn = ResolveNtCreateSemaphore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(semaphoreHandle, desiredAccess, objectAttributes, initialCount, maximumCount);
}

/// @brief Native NT system call `NtCreateTimer` (Build 10.0.26340.10032 ref SSN 0xCB, stack args = 0).
/// @param timerHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param timerType [in] Native type `TIMER_TYPE`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_4, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateTimer` (0x9ED9A0).
/// @note Ref SSN 0xCB (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateTimer (0x9ED9A0).
/// @note Win32 callers: `kernelbase!CreateWaitableTimerExW`, `winmm!timeSetEvent`
using TFnNtCreateTimer = NtStatus(CBNT_NTAPI*)(
    NtHandle* timerHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    TimerType timerType);
/// @brief Dynamically resolves `NtCreateTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateTimer, NativeError> ResolveNtCreateTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateTimer>(s_cache, ModuleNames::NtDll, "NtCreateTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateTimer(
    NtHandle* timerHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    TimerType timerType) noexcept
{
    const auto fn = ResolveNtCreateTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, desiredAccess, objectAttributes, timerType);
}

/// @brief Native NT system call `NtCreateTimer2` (Build 10.0.26340.10032 ref SSN 0xCC, stack args = 1).
/// @param timerHandle [out] Native type `PHANDLE`.
/// @param reserved1 [in,optional] Native type `PULONG`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param attributes [in] Native type `ULONG`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_2, STATUS_INVALID_PARAMETER_3, STATUS_INVALID_PARAMETER_4, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateTimer2` (0xA1DE90).
/// @note Ref SSN 0xCC (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateTimer2 (0xA1DE90).
/// @note Win32 callers: `kernelbase!CreateWaitableTimerExW`
using TFnNtCreateTimer2 = NtStatus(CBNT_NTAPI*)(
    NtHandle* timerHandle,
    std::uint32_t* reserved1,
    ObjectAttributes* objectAttributes,
    std::uint32_t attributes,
    AccessMask desiredAccess);
/// @brief Dynamically resolves `NtCreateTimer2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateTimer2, NativeError> ResolveNtCreateTimer2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateTimer2>(s_cache, ModuleNames::NtDll, "NtCreateTimer2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateTimer2(
    NtHandle* timerHandle,
    std::uint32_t* reserved1,
    ObjectAttributes* objectAttributes,
    std::uint32_t attributes,
    AccessMask desiredAccess) noexcept
{
    const auto fn = ResolveNtCreateTimer2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, reserved1, objectAttributes, attributes, desiredAccess);
}

/// @brief Native NT system call `NtCreateWaitCompletionPacket` (Build 10.0.26340.10032 ref SSN 0xD2, stack args = 0).
/// @param waitCompletionPacketHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateWaitCompletionPacket` (0x87B8F0).
/// @note Ref SSN 0xD2 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateWaitCompletionPacket (0x87B8F0).
using TFnNtCreateWaitCompletionPacket = NtStatus(CBNT_NTAPI*)(
    NtHandle* waitCompletionPacketHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtCreateWaitCompletionPacket` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateWaitCompletionPacket, NativeError> ResolveNtCreateWaitCompletionPacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateWaitCompletionPacket>(s_cache, ModuleNames::NtDll, "NtCreateWaitCompletionPacket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateWaitCompletionPacket(
    NtHandle* waitCompletionPacketHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtCreateWaitCompletionPacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(waitCompletionPacketHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtCreateWorkerFactory` (Build 10.0.26340.10032 ref SSN 0xD5, stack args = 6).
/// @param workerFactoryHandleReturn [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param completionPortHandle [in] Native type `HANDLE`.
/// @param workerProcessHandle [in] Native type `HANDLE`.
/// @param startRoutine [in] Native type `PVOID`.
/// @param startParameter [in,optional] Native type `PVOID`.
/// @param maxThreadCount [in,optional] Native type `ULONG`.
/// @param stackReserve [in,optional] Native type `SIZE_T`.
/// @param stackCommit [in,optional] Native type `SIZE_T`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_NO_MEMORY, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateWorkerFactory` (0x9ABF20).
/// @note Ref SSN 0xD5 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=6`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=6, SysWOW64 ret=40B, 10/10 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateWorkerFactory (0x9ABF20).
using TFnNtCreateWorkerFactory = NtStatus(CBNT_NTAPI*)(
    NtHandle* workerFactoryHandleReturn,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle completionPortHandle,
    NtHandle workerProcessHandle,
    void* startRoutine,
    void* startParameter,
    std::uint32_t maxThreadCount,
    SizeT stackReserve,
    SizeT stackCommit);
/// @brief Dynamically resolves `NtCreateWorkerFactory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateWorkerFactory, NativeError> ResolveNtCreateWorkerFactory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateWorkerFactory>(s_cache, ModuleNames::NtDll, "NtCreateWorkerFactory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateWorkerFactory(
    NtHandle* workerFactoryHandleReturn,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle completionPortHandle,
    NtHandle workerProcessHandle,
    void* startRoutine,
    void* startParameter,
    std::uint32_t maxThreadCount,
    SizeT stackReserve,
    SizeT stackCommit) noexcept
{
    const auto fn = ResolveNtCreateWorkerFactory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryHandleReturn, desiredAccess, objectAttributes, completionPortHandle, workerProcessHandle, startRoutine, startParameter, maxThreadCount, stackReserve, stackCommit);
}

/// @brief Native NT system call `NtDelayExecution` (Build 10.0.26340.10032 ref SSN 0x34, stack args = 0).
/// @param alertable [in] Native type `BOOLEAN`.
/// @param delayInterval [in] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtDelayExecution` (0x886DC0).
/// @note Ref SSN 0x34 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDelayExecution (0x886DC0).
using TFnNtDelayExecution = NtStatus(CBNT_NTAPI*)(NtBoolean alertable, LARGE_INTEGER* delayInterval);
/// @brief Dynamically resolves `NtDelayExecution` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDelayExecution, NativeError> ResolveNtDelayExecution() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDelayExecution>(s_cache, ModuleNames::NtDll, "NtDelayExecution");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDelayExecution(NtBoolean alertable, LARGE_INTEGER* delayInterval) noexcept
{
    const auto fn = ResolveNtDelayExecution();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(alertable, delayInterval);
}

/// @brief Native NT system call `NtOpenEvent` (Build 10.0.26340.10032 ref SSN 0x40, stack args = 0).
/// @param crossVmEventHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenEvent` (0x9EE520).
/// @note Ref SSN 0x40 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenEvent (0x9EE520).
/// @note Win32 callers: `kernelbase!CreateMemoryResourceNotification`, `kernelbase!OpenEventW`, `sspicli!LsaConnectUntrusted`, `sspicli!LsaRegisterLogonProcess`
using TFnNtOpenEvent = NtStatus(CBNT_NTAPI*)(
    NtHandle* crossVmEventHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenEvent, NativeError> ResolveNtOpenEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenEvent>(s_cache, ModuleNames::NtDll, "NtOpenEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenEvent(
    NtHandle* crossVmEventHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(crossVmEventHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtOpenEventPair` (Build 10.0.26340.10032 ref SSN 0x129, stack args = 0).
/// @param eventPairHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenEventPair` (0x70C850) [ICF-folded with `NtWaitLowEventPair`].
/// @note Ref SSN 0x129 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenEventPair (0x70C850) [ICF-folded with NtWaitLowEventPair].
using TFnNtOpenEventPair = NtStatus(CBNT_NTAPI*)(
    NtHandle* eventPairHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenEventPair` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenEventPair, NativeError> ResolveNtOpenEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenEventPair>(s_cache, ModuleNames::NtDll, "NtOpenEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenEventPair(
    NtHandle* eventPairHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtOpenKeyedEvent` (Build 10.0.26340.10032 ref SSN 0x12F, stack args = 0).
/// @param keyedEventHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenKeyedEvent` (0x7DDAA0).
/// @note Ref SSN 0x12F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenKeyedEvent (0x7DDAA0).
using TFnNtOpenKeyedEvent = NtStatus(CBNT_NTAPI*)(
    NtHandle* keyedEventHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenKeyedEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenKeyedEvent, NativeError> ResolveNtOpenKeyedEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenKeyedEvent>(s_cache, ModuleNames::NtDll, "NtOpenKeyedEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenKeyedEvent(
    NtHandle* keyedEventHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenKeyedEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyedEventHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtOpenMutant` (Build 10.0.26340.10032 ref SSN 0x130, stack args = 0).
/// @param crossVmMutantHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenMutant` (0xA000C0).
/// @note Ref SSN 0x130 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenMutant (0xA000C0).
/// @note Win32 callers: `kernelbase!OpenMutexW`
using TFnNtOpenMutant = NtStatus(CBNT_NTAPI*)(
    NtHandle* crossVmMutantHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenMutant` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenMutant, NativeError> ResolveNtOpenMutant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenMutant>(s_cache, ModuleNames::NtDll, "NtOpenMutant");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenMutant(
    NtHandle* crossVmMutantHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenMutant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(crossVmMutantHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtOpenSemaphore` (Build 10.0.26340.10032 ref SSN 0x137, stack args = 0).
/// @param semaphoreHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenSemaphore` (0xA13E30).
/// @note Ref SSN 0x137 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenSemaphore (0xA13E30).
/// @note Win32 callers: `kernelbase!OpenSemaphoreW`
using TFnNtOpenSemaphore = NtStatus(CBNT_NTAPI*)(
    NtHandle* semaphoreHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenSemaphore` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenSemaphore, NativeError> ResolveNtOpenSemaphore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenSemaphore>(s_cache, ModuleNames::NtDll, "NtOpenSemaphore");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenSemaphore(
    NtHandle* semaphoreHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenSemaphore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(semaphoreHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtOpenTimer` (Build 10.0.26340.10032 ref SSN 0x13B, stack args = 0).
/// @param timerHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenTimer` (0xA8DCE0).
/// @note Ref SSN 0x13B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenTimer (0xA8DCE0).
/// @note Win32 callers: `kernelbase!OpenWaitableTimerW`
using TFnNtOpenTimer = NtStatus(CBNT_NTAPI*)(
    NtHandle* timerHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenTimer, NativeError> ResolveNtOpenTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenTimer>(s_cache, ModuleNames::NtDll, "NtOpenTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenTimer(
    NtHandle* timerHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtPulseEvent` (Build 10.0.26340.10032 ref SSN 0x149, stack args = 0).
/// @param eventHandle [in] Native type `HANDLE`.
/// @param previousState [out,optional] Native type `PLONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtPulseEvent` (0x9E90C0).
/// @note Ref SSN 0x149 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtPulseEvent (0x9E90C0).
/// @note Win32 callers: `kernelbase!PulseEvent`
using TFnNtPulseEvent = NtStatus(CBNT_NTAPI*)(NtHandle eventHandle, std::int32_t* previousState);
/// @brief Dynamically resolves `NtPulseEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtPulseEvent, NativeError> ResolveNtPulseEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtPulseEvent>(s_cache, ModuleNames::NtDll, "NtPulseEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtPulseEvent(NtHandle eventHandle, std::int32_t* previousState) noexcept
{
    const auto fn = ResolveNtPulseEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle, previousState);
}

/// @brief Native NT system call `NtQueryEvent` (Build 10.0.26340.10032 ref SSN 0x56, stack args = 1).
/// @param crossVmEventHandle [in] Native type `HANDLE`.
/// @param eventInformationClass [in] Native type `EVENT_INFORMATION_CLASS`.
/// @param eventInformation [out] Native type `PVOID`.
/// @param eventInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryEvent` (0x902A30).
/// @note Ref SSN 0x56 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryEvent (0x902A30).
/// @note Win32 callers: `kernelbase!QueryMemoryResourceNotification`, `kernelbase!RegCloseKey`
using TFnNtQueryEvent = NtStatus(CBNT_NTAPI*)(
    NtHandle crossVmEventHandle,
    EventInformationClass eventInformationClass,
    void* eventInformation,
    std::uint32_t eventInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryEvent, NativeError> ResolveNtQueryEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryEvent>(s_cache, ModuleNames::NtDll, "NtQueryEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryEvent(
    NtHandle crossVmEventHandle,
    EventInformationClass eventInformationClass,
    void* eventInformation,
    std::uint32_t eventInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(crossVmEventHandle, eventInformationClass, eventInformation, eventInformationLength, returnLength);
}

/// @brief Native NT system call `NtQueryInformationWorkerFactory` (Build 10.0.26340.10032 ref SSN 0x15C, stack args = 1).
/// @param workerFactoryHandle [in] Native type `HANDLE`.
/// @param workerFactoryInformationClass [in] Native type `WORKERFACTORYINFOCLASS`.
/// @param workerFactoryInformation [out] Native type `PVOID`.
/// @param workerFactoryInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInformationWorkerFactory` (0x4CB1F0).
/// @note Ref SSN 0x15C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryInformationWorkerFactory (0x4CB1F0).
using TFnNtQueryInformationWorkerFactory = NtStatus(CBNT_NTAPI*)(
    NtHandle workerFactoryHandle,
    WorkerFactoryInfoClass workerFactoryInformationClass,
    void* workerFactoryInformation,
    std::uint32_t workerFactoryInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryInformationWorkerFactory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInformationWorkerFactory, NativeError> ResolveNtQueryInformationWorkerFactory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInformationWorkerFactory>(s_cache, ModuleNames::NtDll, "NtQueryInformationWorkerFactory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInformationWorkerFactory(
    NtHandle workerFactoryHandle,
    WorkerFactoryInfoClass workerFactoryInformationClass,
    void* workerFactoryInformation,
    std::uint32_t workerFactoryInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryInformationWorkerFactory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryHandle, workerFactoryInformationClass, workerFactoryInformation, workerFactoryInformationLength, returnLength);
}

/// @brief Native NT system call `NtQueryMutant` (Build 10.0.26340.10032 ref SSN 0x163, stack args = 1).
/// @param mutantHandle [in] Native type `HANDLE`.
/// @param mutantInformationClass [in] Native type `MUTANT_INFORMATION_CLASS`.
/// @param mutantInformation [out] Native type `PVOID`.
/// @param mutantInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryMutant` (0xA34760).
/// @note Ref SSN 0x163 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryMutant (0xA34760).
using TFnNtQueryMutant = NtStatus(CBNT_NTAPI*)(
    NtHandle mutantHandle,
    MutantInformationClass mutantInformationClass,
    void* mutantInformation,
    std::uint32_t mutantInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryMutant` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryMutant, NativeError> ResolveNtQueryMutant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryMutant>(s_cache, ModuleNames::NtDll, "NtQueryMutant");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryMutant(
    NtHandle mutantHandle,
    MutantInformationClass mutantInformationClass,
    void* mutantInformation,
    std::uint32_t mutantInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryMutant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mutantHandle, mutantInformationClass, mutantInformation, mutantInformationLength, returnLength);
}

/// @brief Native NT system call `NtQuerySemaphore` (Build 10.0.26340.10032 ref SSN 0x16B, stack args = 1).
/// @param semaphoreHandle [in] Native type `HANDLE`.
/// @param semaphoreInformationClass [in] Native type `SEMAPHORE_INFORMATION_CLASS`.
/// @param semaphoreInformation [out] Native type `PVOID`.
/// @param semaphoreInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQuerySemaphore` (0xA68310).
/// @note Ref SSN 0x16B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQuerySemaphore (0xA68310).
using TFnNtQuerySemaphore = NtStatus(CBNT_NTAPI*)(
    NtHandle semaphoreHandle,
    SemaphoreInformationClass semaphoreInformationClass,
    void* semaphoreInformation,
    std::uint32_t semaphoreInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQuerySemaphore` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQuerySemaphore, NativeError> ResolveNtQuerySemaphore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQuerySemaphore>(s_cache, ModuleNames::NtDll, "NtQuerySemaphore");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQuerySemaphore(
    NtHandle semaphoreHandle,
    SemaphoreInformationClass semaphoreInformationClass,
    void* semaphoreInformation,
    std::uint32_t semaphoreInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQuerySemaphore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(semaphoreHandle, semaphoreInformationClass, semaphoreInformation, semaphoreInformationLength, returnLength);
}

/// @brief Native NT system call `NtQueryTimer` (Build 10.0.26340.10032 ref SSN 0x38, stack args = 1).
/// @param timerHandle [in] Native type `HANDLE`.
/// @param timerInformationClass [in] Native type `TIMER_INFORMATION_CLASS`.
/// @param timerInformation [out] Native type `PVOID`.
/// @param timerInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryTimer` (0xA503D0).
/// @note Ref SSN 0x38 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryTimer (0xA503D0).
using TFnNtQueryTimer = NtStatus(CBNT_NTAPI*)(
    NtHandle timerHandle,
    TimerInformationClass timerInformationClass,
    void* timerInformation,
    std::uint32_t timerInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryTimer, NativeError> ResolveNtQueryTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryTimer>(s_cache, ModuleNames::NtDll, "NtQueryTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryTimer(
    NtHandle timerHandle,
    TimerInformationClass timerInformationClass,
    void* timerInformation,
    std::uint32_t timerInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, timerInformationClass, timerInformation, timerInformationLength, returnLength);
}

/// @brief Native NT system call `NtReleaseKeyedEvent` (Build 10.0.26340.10032 ref SSN 0x17E, stack args = 0).
/// @param keyedEventHandle [in,optional] Native type `HANDLE`.
/// @param ksemaphore [in,out] Native type `PVOID`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @param objectPointer [in,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_1, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtReleaseKeyedEvent` (0xA64B90).
/// @note Ref SSN 0x17E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 2/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReleaseKeyedEvent (0xA64B90).
using TFnNtReleaseKeyedEvent = NtStatus(CBNT_NTAPI*)(
    NtHandle keyedEventHandle,
    void* ksemaphore,
    LARGE_INTEGER* timeout,
    void* objectPointer);
/// @brief Dynamically resolves `NtReleaseKeyedEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReleaseKeyedEvent, NativeError> ResolveNtReleaseKeyedEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReleaseKeyedEvent>(s_cache, ModuleNames::NtDll, "NtReleaseKeyedEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReleaseKeyedEvent(
    NtHandle keyedEventHandle,
    void* ksemaphore,
    LARGE_INTEGER* timeout,
    void* objectPointer) noexcept
{
    const auto fn = ResolveNtReleaseKeyedEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyedEventHandle, ksemaphore, timeout, objectPointer);
}

/// @brief Native NT system call `NtReleaseMutant` (Build 10.0.26340.10032 ref SSN 0x20, stack args = 0).
/// @param mutantHandle [in] Native type `HANDLE`.
/// @param previousCount [out,optional] Native type `PLONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ABANDONED, STATUS_MUTANT_NOT_OWNED, STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtReleaseMutant` (0x85E5B0).
/// @note Ref SSN 0x20 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReleaseMutant (0x85E5B0).
/// @note Win32 callers: `kernelbase!ReleaseMutex`
using TFnNtReleaseMutant = NtStatus(CBNT_NTAPI*)(NtHandle mutantHandle, std::int32_t* previousCount);
/// @brief Dynamically resolves `NtReleaseMutant` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReleaseMutant, NativeError> ResolveNtReleaseMutant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReleaseMutant>(s_cache, ModuleNames::NtDll, "NtReleaseMutant");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReleaseMutant(NtHandle mutantHandle, std::int32_t* previousCount) noexcept
{
    const auto fn = ResolveNtReleaseMutant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mutantHandle, previousCount);
}

/// @brief Native NT system call `NtReleaseSemaphore` (Build 10.0.26340.10032 ref SSN 0xA, stack args = 0).
/// @param semaphoreHandle [in] Native type `HANDLE`.
/// @param releaseCount [in] Native type `LONG`.
/// @param previousCount [out,optional] Native type `PLONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtReleaseSemaphore` (0x9B7F10).
/// @note Ref SSN 0xA (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReleaseSemaphore (0x9B7F10).
/// @note Win32 callers: `kernelbase!ReleaseSemaphore`
using TFnNtReleaseSemaphore = NtStatus(CBNT_NTAPI*)(
    NtHandle semaphoreHandle,
    std::int32_t releaseCount,
    std::int32_t* previousCount);
/// @brief Dynamically resolves `NtReleaseSemaphore` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReleaseSemaphore, NativeError> ResolveNtReleaseSemaphore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReleaseSemaphore>(s_cache, ModuleNames::NtDll, "NtReleaseSemaphore");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReleaseSemaphore(
    NtHandle semaphoreHandle,
    std::int32_t releaseCount,
    std::int32_t* previousCount) noexcept
{
    const auto fn = ResolveNtReleaseSemaphore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(semaphoreHandle, releaseCount, previousCount);
}

/// @brief Native NT system call `NtReleaseWorkerFactoryWorker` (Build 10.0.26340.10032 ref SSN 0x17F, stack args = 0).
/// @param workerFactoryHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_ABANDONED, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtReleaseWorkerFactoryWorker` (0x206B50).
/// @note Ref SSN 0x17F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReleaseWorkerFactoryWorker (0x206B50).
using TFnNtReleaseWorkerFactoryWorker = NtStatus(CBNT_NTAPI*)(NtHandle workerFactoryHandle);
/// @brief Dynamically resolves `NtReleaseWorkerFactoryWorker` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReleaseWorkerFactoryWorker, NativeError> ResolveNtReleaseWorkerFactoryWorker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReleaseWorkerFactoryWorker>(s_cache, ModuleNames::NtDll, "NtReleaseWorkerFactoryWorker");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReleaseWorkerFactoryWorker(NtHandle workerFactoryHandle) noexcept
{
    const auto fn = ResolveNtReleaseWorkerFactoryWorker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryHandle);
}

/// @brief Native NT system call `NtResetEvent` (Build 10.0.26340.10032 ref SSN 0x188, stack args = 0).
/// @param eventHandle [in] Native type `HANDLE`.
/// @param previousState [out,optional] Native type `PLONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtResetEvent` (0x8DCD50).
/// @note Ref SSN 0x188 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtResetEvent (0x8DCD50).
/// @note Win32 callers: `kernelbase!RegCloseKey`
using TFnNtResetEvent = NtStatus(CBNT_NTAPI*)(NtHandle eventHandle, std::int32_t* previousState);
/// @brief Dynamically resolves `NtResetEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtResetEvent, NativeError> ResolveNtResetEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtResetEvent>(s_cache, ModuleNames::NtDll, "NtResetEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtResetEvent(NtHandle eventHandle, std::int32_t* previousState) noexcept
{
    const auto fn = ResolveNtResetEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle, previousState);
}

/// @brief Native NT system call `NtSetEvent` (Build 10.0.26340.10032 ref SSN 0xE, stack args = 0).
/// @param eventHandle [in] Native type `HANDLE`.
/// @param previousState [out,optional] Native type `PLONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSetEvent` (0x982680).
/// @note Ref SSN 0xE (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetEvent (0x982680).
/// @note Win32 callers: `kernelbase!SetEvent`, `winmm!timeKillEvent`, `winmm!timeSetEvent`
using TFnNtSetEvent = NtStatus(CBNT_NTAPI*)(NtHandle eventHandle, std::int32_t* previousState);
/// @brief Dynamically resolves `NtSetEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetEvent, NativeError> ResolveNtSetEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetEvent>(s_cache, ModuleNames::NtDll, "NtSetEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetEvent(NtHandle eventHandle, std::int32_t* previousState) noexcept
{
    const auto fn = ResolveNtSetEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle, previousState);
}

/// @brief Native NT system call `NtSetEventBoostPriority` (Build 10.0.26340.10032 ref SSN 0x2D, stack args = 0).
/// @param eventHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetEventBoostPriority` (0xAAD9B0).
/// @note Ref SSN 0x2D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetEventBoostPriority (0xAAD9B0).
using TFnNtSetEventBoostPriority = NtStatus(CBNT_NTAPI*)(NtHandle eventHandle);
/// @brief Dynamically resolves `NtSetEventBoostPriority` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetEventBoostPriority, NativeError> ResolveNtSetEventBoostPriority() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetEventBoostPriority>(s_cache, ModuleNames::NtDll, "NtSetEventBoostPriority");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetEventBoostPriority(NtHandle eventHandle) noexcept
{
    const auto fn = ResolveNtSetEventBoostPriority();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle);
}

/// @brief Signals an event object with optional AutoBoost user-mode lock address and previous state output.
/// @param eventHandle [in] Native type `HANDLE`.
/// @param previousState [out,optional] Native type `PLONG`.
/// @param lock [in,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetEventEx` (0x9826A0).
/// @note Ref SSN 0x1A2 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `manual_kernel_audit`: SysWOW64 ntdll.dll exits `ret 0Ch` (12 bytes = 3 params) on BOTH 26100.6584 and 26340.10032; wow64!whNtSetEventEx loads [rcx] (handle), [rcx+4] (edx), [rcx+8] (r8d); ntoskrnl!NtSetEventEx probes rdx as optional LONG*, references ExEventObjectType/ExCrossVmEventObjectType, and validates r8 (r12) via KeAbIsValidUserModeLockAddress before KeSetEventBoostPriorityEx.
using TFnNtSetEventEx = NtStatus(CBNT_NTAPI*)(NtHandle eventHandle, std::int32_t* previousState, void* lock);
/// @brief Dynamically resolves `NtSetEventEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetEventEx, NativeError> ResolveNtSetEventEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetEventEx>(s_cache, ModuleNames::NtDll, "NtSetEventEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetEventEx(NtHandle eventHandle, std::int32_t* previousState, void* lock) noexcept
{
    const auto fn = ResolveNtSetEventEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle, previousState, lock);
}

/// @brief Native NT system call `NtSetHighEventPair` (Build 10.0.26340.10032 ref SSN 0x1A3, stack args = 0).
/// @param eventPairHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `ntoskrnl.exe!NtSetHighEventPair` (0x70C850) [ICF-folded with `NtWaitLowEventPair`].
/// @note Ref SSN 0x1A3 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetHighEventPair (0x70C850) [ICF-folded with NtWaitLowEventPair].
using TFnNtSetHighEventPair = NtStatus(CBNT_NTAPI*)(NtHandle eventPairHandle);
/// @brief Dynamically resolves `NtSetHighEventPair` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetHighEventPair, NativeError> ResolveNtSetHighEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetHighEventPair>(s_cache, ModuleNames::NtDll, "NtSetHighEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetHighEventPair(NtHandle eventPairHandle) noexcept
{
    const auto fn = ResolveNtSetHighEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle);
}

/// @brief Native NT system call `NtSetHighWaitLowEventPair` (Build 10.0.26340.10032 ref SSN 0x1A4, stack args = 0).
/// @param eventPairHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `ntoskrnl.exe!NtSetHighWaitLowEventPair` (0x70C850) [ICF-folded with `NtWaitLowEventPair`].
/// @note Ref SSN 0x1A4 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetHighWaitLowEventPair (0x70C850) [ICF-folded with NtWaitLowEventPair].
using TFnNtSetHighWaitLowEventPair = NtStatus(CBNT_NTAPI*)(NtHandle eventPairHandle);
/// @brief Dynamically resolves `NtSetHighWaitLowEventPair` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetHighWaitLowEventPair, NativeError> ResolveNtSetHighWaitLowEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetHighWaitLowEventPair>(s_cache, ModuleNames::NtDll, "NtSetHighWaitLowEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetHighWaitLowEventPair(NtHandle eventPairHandle) noexcept
{
    const auto fn = ResolveNtSetHighWaitLowEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle);
}

/// @brief Native NT system call `NtSetIRTimer` (Build 10.0.26340.10032 ref SSN 0x1A5, stack args = 0).
/// @param timerHandle [in] Native type `HANDLE`.
/// @param userBuffer [in,out] Native type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSetIRTimer` (0x35ACE0).
/// @note Ref SSN 0x1A5 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetIRTimer (0x35ACE0).
using TFnNtSetIRTimer = NtStatus(CBNT_NTAPI*)(NtHandle timerHandle, void* userBuffer);
/// @brief Dynamically resolves `NtSetIRTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetIRTimer, NativeError> ResolveNtSetIRTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetIRTimer>(s_cache, ModuleNames::NtDll, "NtSetIRTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetIRTimer(NtHandle timerHandle, void* userBuffer) noexcept
{
    const auto fn = ResolveNtSetIRTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, userBuffer);
}

/// @brief Native NT system call `NtSetInformationWorkerFactory` (Build 10.0.26340.10032 ref SSN 0x1B2, stack args = 0).
/// @param workerFactoryHandle [in] Native type `HANDLE`.
/// @param workerFactoryInformationClass [in] Native type `WORKERFACTORYINFOCLASS`.
/// @param workerFactoryInformation [in] Native type `PVOID`.
/// @param workerFactoryInformationLength [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ABANDONED, STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_INVALID_PARAMETER, STATUS_NOT_IMPLEMENTED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationWorkerFactory` (0x201380).
/// @note Ref SSN 0x1B2 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetInformationWorkerFactory (0x201380).
using TFnNtSetInformationWorkerFactory = NtStatus(CBNT_NTAPI*)(
    NtHandle workerFactoryHandle,
    WorkerFactoryInfoClass workerFactoryInformationClass,
    void* workerFactoryInformation,
    std::uint32_t workerFactoryInformationLength);
/// @brief Dynamically resolves `NtSetInformationWorkerFactory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationWorkerFactory, NativeError> ResolveNtSetInformationWorkerFactory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationWorkerFactory>(s_cache, ModuleNames::NtDll, "NtSetInformationWorkerFactory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationWorkerFactory(
    NtHandle workerFactoryHandle,
    WorkerFactoryInfoClass workerFactoryInformationClass,
    void* workerFactoryInformation,
    std::uint32_t workerFactoryInformationLength) noexcept
{
    const auto fn = ResolveNtSetInformationWorkerFactory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryHandle, workerFactoryInformationClass, workerFactoryInformation, workerFactoryInformationLength);
}

/// @brief Native NT system call `NtSetLowEventPair` (Build 10.0.26340.10032 ref SSN 0x1B7, stack args = 0).
/// @param eventPairHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `ntoskrnl.exe!NtSetLowEventPair` (0x70C850) [ICF-folded with `NtWaitLowEventPair`].
/// @note Ref SSN 0x1B7 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetLowEventPair (0x70C850) [ICF-folded with NtWaitLowEventPair].
using TFnNtSetLowEventPair = NtStatus(CBNT_NTAPI*)(NtHandle eventPairHandle);
/// @brief Dynamically resolves `NtSetLowEventPair` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetLowEventPair, NativeError> ResolveNtSetLowEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetLowEventPair>(s_cache, ModuleNames::NtDll, "NtSetLowEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetLowEventPair(NtHandle eventPairHandle) noexcept
{
    const auto fn = ResolveNtSetLowEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle);
}

/// @brief Native NT system call `NtSetLowWaitHighEventPair` (Build 10.0.26340.10032 ref SSN 0x1B8, stack args = 0).
/// @param eventPairHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `ntoskrnl.exe!NtSetLowWaitHighEventPair` (0x70C850) [ICF-folded with `NtWaitLowEventPair`].
/// @note Ref SSN 0x1B8 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetLowWaitHighEventPair (0x70C850) [ICF-folded with NtWaitLowEventPair].
using TFnNtSetLowWaitHighEventPair = NtStatus(CBNT_NTAPI*)(NtHandle eventPairHandle);
/// @brief Dynamically resolves `NtSetLowWaitHighEventPair` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetLowWaitHighEventPair, NativeError> ResolveNtSetLowWaitHighEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetLowWaitHighEventPair>(s_cache, ModuleNames::NtDll, "NtSetLowWaitHighEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetLowWaitHighEventPair(NtHandle eventPairHandle) noexcept
{
    const auto fn = ResolveNtSetLowWaitHighEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle);
}

/// @brief Native NT system call `NtSetTimer` (Build 10.0.26340.10032 ref SSN 0x62, stack args = 3).
/// @param timerHandle [in] Native type `HANDLE`.
/// @param dueTime [in] Native type `PLARGE_INTEGER`.
/// @param timerApcRoutine [in,optional] Native type `PVOID`.
/// @param timerContext [in,optional] Native type `PVOID`.
/// @param resumeTimer [in] Native type `BOOLEAN`.
/// @param period [in,optional] Native type `LONG`.
/// @param previousState [out,optional] Native type `PBOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_INVALID_PARAMETER_6, STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS, STATUS_TIMER_RESUME_IGNORED).
/// @note Kernel stub: `ntoskrnl.exe!NtSetTimer` (0x35B420).
/// @note Ref SSN 0x62 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=3`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=3, SysWOW64 ret=28B, 7/7 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetTimer (0x35B420).
/// @note Win32 callers: `winmm!timeSetEvent`
using TFnNtSetTimer = NtStatus(CBNT_NTAPI*)(
    NtHandle timerHandle,
    LARGE_INTEGER* dueTime,
    void* timerApcRoutine,
    void* timerContext,
    NtBoolean resumeTimer,
    std::int32_t period,
    NtBoolean* previousState);
/// @brief Dynamically resolves `NtSetTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetTimer, NativeError> ResolveNtSetTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetTimer>(s_cache, ModuleNames::NtDll, "NtSetTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetTimer(
    NtHandle timerHandle,
    LARGE_INTEGER* dueTime,
    void* timerApcRoutine,
    void* timerContext,
    NtBoolean resumeTimer,
    std::int32_t period,
    NtBoolean* previousState) noexcept
{
    const auto fn = ResolveNtSetTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, dueTime, timerApcRoutine, timerContext, resumeTimer, period, previousState);
}

/// @brief Native NT system call `NtSetTimer2` (Build 10.0.26340.10032 ref SSN 0x1C1, stack args = 0).
/// @param timerHandle [in] Native type `HANDLE`.
/// @param dueTime [in,optional] Native type `PLARGE_INTEGER`.
/// @param period [in,optional] Native type `PLARGE_INTEGER`.
/// @param parameters [in,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_2).
/// @note Kernel stub: `ntoskrnl.exe!NtSetTimer2` (0x35CB30).
/// @note Ref SSN 0x1C1 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetTimer2 (0x35CB30).
using TFnNtSetTimer2 = NtStatus(CBNT_NTAPI*)(
    NtHandle timerHandle,
    LARGE_INTEGER* dueTime,
    LARGE_INTEGER* period,
    void* parameters);
/// @brief Dynamically resolves `NtSetTimer2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetTimer2, NativeError> ResolveNtSetTimer2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetTimer2>(s_cache, ModuleNames::NtDll, "NtSetTimer2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetTimer2(
    NtHandle timerHandle,
    LARGE_INTEGER* dueTime,
    LARGE_INTEGER* period,
    void* parameters) noexcept
{
    const auto fn = ResolveNtSetTimer2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, dueTime, period, parameters);
}

/// @brief Native NT system call `NtSetTimerEx` (Build 10.0.26340.10032 ref SSN 0x1C2, stack args = 0).
/// @param timerHandle [in] Native type `HANDLE`.
/// @param timerSetInformationClass [in] Native type `ULONG`.
/// @param timerSetInformation [in,out,optional] Native type `PVOID`.
/// @param timerSetInformationLength [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_INVALID_PARAMETER, STATUS_INVALID_PARAMETER_3, STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetTimerEx` (0x35B6B0).
/// @note Ref SSN 0x1C2 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetTimerEx (0x35B6B0).
/// @note Win32 callers: `kernelbase!SetWaitableTimer`, `kernelbase!SetWaitableTimerEx`
using TFnNtSetTimerEx = NtStatus(CBNT_NTAPI*)(
    NtHandle timerHandle,
    std::uint32_t timerSetInformationClass,
    void* timerSetInformation,
    std::uint32_t timerSetInformationLength);
/// @brief Dynamically resolves `NtSetTimerEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetTimerEx, NativeError> ResolveNtSetTimerEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetTimerEx>(s_cache, ModuleNames::NtDll, "NtSetTimerEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetTimerEx(
    NtHandle timerHandle,
    std::uint32_t timerSetInformationClass,
    void* timerSetInformation,
    std::uint32_t timerSetInformationLength) noexcept
{
    const auto fn = ResolveNtSetTimerEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerHandle, timerSetInformationClass, timerSetInformation, timerSetInformationLength);
}

/// @brief Native NT system call `NtSetWnfProcessNotificationEvent` (Build 10.0.26340.10032 ref SSN 0x1C6, stack args = 0).
/// @param eventHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_ALREADY_REGISTERED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetWnfProcessNotificationEvent` (0xA37FB0).
/// @note Ref SSN 0x1C6 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetWnfProcessNotificationEvent (0xA37FB0).
using TFnNtSetWnfProcessNotificationEvent = NtStatus(CBNT_NTAPI*)(NtHandle eventHandle);
/// @brief Dynamically resolves `NtSetWnfProcessNotificationEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetWnfProcessNotificationEvent, NativeError> ResolveNtSetWnfProcessNotificationEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetWnfProcessNotificationEvent>(s_cache, ModuleNames::NtDll, "NtSetWnfProcessNotificationEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetWnfProcessNotificationEvent(NtHandle eventHandle) noexcept
{
    const auto fn = ResolveNtSetWnfProcessNotificationEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle);
}

/// @brief Native NT system call `NtShutdownWorkerFactory` (Build 10.0.26340.10032 ref SSN 0x1C8, stack args = 0).
/// @param workerFactoryHandle [in] Native type `HANDLE`.
/// @param pendingWorkerCount [in,out] Native type `PLONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtShutdownWorkerFactory` (0x2991F0).
/// @note Ref SSN 0x1C8 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtShutdownWorkerFactory (0x2991F0).
using TFnNtShutdownWorkerFactory = NtStatus(CBNT_NTAPI*)(NtHandle workerFactoryHandle, std::int32_t* pendingWorkerCount);
/// @brief Dynamically resolves `NtShutdownWorkerFactory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtShutdownWorkerFactory, NativeError> ResolveNtShutdownWorkerFactory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtShutdownWorkerFactory>(s_cache, ModuleNames::NtDll, "NtShutdownWorkerFactory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtShutdownWorkerFactory(NtHandle workerFactoryHandle, std::int32_t* pendingWorkerCount) noexcept
{
    const auto fn = ResolveNtShutdownWorkerFactory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryHandle, pendingWorkerCount);
}

/// @brief Native NT system call `NtSignalAndWaitForSingleObject` (Build 10.0.26340.10032 ref SSN 0x1C9, stack args = 0).
/// @param andWaitForSingleObjectHandle [in] Native type `HANDLE`.
/// @param andWaitForSingleObjectHandle2 [in] Native type `HANDLE`.
/// @param alertable [in] Native type `BOOLEAN`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus` (observed kernel codes: STATUS_ABANDONED, STATUS_ACCESS_DENIED, STATUS_MUTANT_NOT_OWNED, STATUS_OBJECT_TYPE_MISMATCH, STATUS_SEMAPHORE_LIMIT_EXCEEDED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSignalAndWaitForSingleObject` (0x35D8C0).
/// @note Ref SSN 0x1C9 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 3/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSignalAndWaitForSingleObject (0x35D8C0).
/// @note Win32 callers: `kernelbase!SignalObjectAndWait`
using TFnNtSignalAndWaitForSingleObject = NtStatus(CBNT_NTAPI*)(
    NtHandle andWaitForSingleObjectHandle,
    NtHandle andWaitForSingleObjectHandle2,
    NtBoolean alertable,
    LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `NtSignalAndWaitForSingleObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSignalAndWaitForSingleObject, NativeError> ResolveNtSignalAndWaitForSingleObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSignalAndWaitForSingleObject>(s_cache, ModuleNames::NtDll, "NtSignalAndWaitForSingleObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSignalAndWaitForSingleObject(
    NtHandle andWaitForSingleObjectHandle,
    NtHandle andWaitForSingleObjectHandle2,
    NtBoolean alertable,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveNtSignalAndWaitForSingleObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(andWaitForSingleObjectHandle, andWaitForSingleObjectHandle2, alertable, timeout);
}

/// @brief Native NT system call `NtTraceEvent` (Build 10.0.26340.10032 ref SSN 0x5E, stack args = 0).
/// @param traceRegistrationHandle [in,optional] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param length [in] Native type `SIZE_T`.
/// @param eventDescriptor [in] Native type `const void*`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INTEGER_OVERFLOW, STATUS_INVALID_HANDLE, STATUS_INVALID_PARAMETER, STATUS_NOT_SUPPORTED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtTraceEvent` (0x3BC580).
/// @note Ref SSN 0x5E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 1/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtTraceEvent (0x3BC580).
/// @note Win32 callers: `ntdll!EtwEventWrite`, `ntdll!EtwLogTraceEvent`
using TFnNtTraceEvent = NtStatus(CBNT_NTAPI*)(
    NtHandle traceRegistrationHandle,
    std::uint32_t flags,
    SizeT length,
    const void* eventDescriptor);
/// @brief Dynamically resolves `NtTraceEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTraceEvent, NativeError> ResolveNtTraceEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTraceEvent>(s_cache, ModuleNames::NtDll, "NtTraceEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTraceEvent(
    NtHandle traceRegistrationHandle,
    std::uint32_t flags,
    SizeT length,
    const void* eventDescriptor) noexcept
{
    const auto fn = ResolveNtTraceEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(traceRegistrationHandle, flags, length, eventDescriptor);
}

/// @brief Native NT system call `NtWaitForAlertByThreadId` (Build 10.0.26340.10032 ref SSN 0x1E4, stack args = 0).
/// @param address [in,optional] Native type `PVOID`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtWaitForAlertByThreadId` (0x9DD080).
/// @note Ref SSN 0x1E4 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtWaitForAlertByThreadId (0x9DD080).
using TFnNtWaitForAlertByThreadId = NtStatus(CBNT_NTAPI*)(void* address, LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `NtWaitForAlertByThreadId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtWaitForAlertByThreadId, NativeError> ResolveNtWaitForAlertByThreadId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtWaitForAlertByThreadId>(s_cache, ModuleNames::NtDll, "NtWaitForAlertByThreadId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtWaitForAlertByThreadId(void* address, LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveNtWaitForAlertByThreadId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(address, timeout);
}

/// @brief Native NT system call `NtWaitForKeyedEvent` (Build 10.0.26340.10032 ref SSN 0x1E6, stack args = 0).
/// @param keyedEventHandle [in,optional] Native type `HANDLE`.
/// @param ksemaphore [in,out] Native type `PVOID`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @param objectPointer [in,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_1, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtWaitForKeyedEvent` (0xA67CA0).
/// @note Ref SSN 0x1E6 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 2/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtWaitForKeyedEvent (0xA67CA0).
using TFnNtWaitForKeyedEvent = NtStatus(CBNT_NTAPI*)(
    NtHandle keyedEventHandle,
    void* ksemaphore,
    LARGE_INTEGER* timeout,
    void* objectPointer);
/// @brief Dynamically resolves `NtWaitForKeyedEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtWaitForKeyedEvent, NativeError> ResolveNtWaitForKeyedEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtWaitForKeyedEvent>(s_cache, ModuleNames::NtDll, "NtWaitForKeyedEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtWaitForKeyedEvent(
    NtHandle keyedEventHandle,
    void* ksemaphore,
    LARGE_INTEGER* timeout,
    void* objectPointer) noexcept
{
    const auto fn = ResolveNtWaitForKeyedEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyedEventHandle, ksemaphore, timeout, objectPointer);
}

/// @brief Native NT system call `NtWaitForMultipleObjects` (Build 10.0.26340.10032 ref SSN 0x5B, stack args = 1).
/// @param count [in] Native type `ULONG`.
/// @param handles [in] Native type `HANDLE*`.
/// @param waitType [in] Native type `WAIT_TYPE`.
/// @param alertable [in] Native type `BOOLEAN`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_1, STATUS_INVALID_PARAMETER_3).
/// @note Kernel stub: `ntoskrnl.exe!NtWaitForMultipleObjects` (0x85E450).
/// @note Ref SSN 0x5B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtWaitForMultipleObjects (0x85E450).
/// @note Win32 callers: `kernelbase!WaitForMultipleObjectsEx`
using TFnNtWaitForMultipleObjects = NtStatus(CBNT_NTAPI*)(
    std::uint32_t count,
    NtHandle* handles,
    WaitType waitType,
    NtBoolean alertable,
    LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `NtWaitForMultipleObjects` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtWaitForMultipleObjects, NativeError> ResolveNtWaitForMultipleObjects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtWaitForMultipleObjects>(s_cache, ModuleNames::NtDll, "NtWaitForMultipleObjects");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtWaitForMultipleObjects(
    std::uint32_t count,
    NtHandle* handles,
    WaitType waitType,
    NtBoolean alertable,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveNtWaitForMultipleObjects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(count, handles, waitType, alertable, timeout);
}

/// @brief Native NT system call `NtWaitForMultipleObjects32` (Build 10.0.26340.10032 ref SSN 0x1A, stack args = 1).
/// @param count [in] Native type `ULONG`.
/// @param handles [in] Native type `PULONG`.
/// @param waitType [in] Native type `WAIT_TYPE`.
/// @param alertable [in] Native type `BOOLEAN`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_1, STATUS_INVALID_PARAMETER_3).
/// @note Kernel stub: `ntoskrnl.exe!NtWaitForMultipleObjects32` (0x9B75E0).
/// @note Ref SSN 0x1A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtWaitForMultipleObjects32 (0x9B75E0).
using TFnNtWaitForMultipleObjects32 = NtStatus(CBNT_NTAPI*)(
    std::uint32_t count,
    std::uint32_t* handles,
    WaitType waitType,
    NtBoolean alertable,
    LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `NtWaitForMultipleObjects32` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtWaitForMultipleObjects32, NativeError> ResolveNtWaitForMultipleObjects32() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtWaitForMultipleObjects32>(s_cache, ModuleNames::NtDll, "NtWaitForMultipleObjects32");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtWaitForMultipleObjects32(
    std::uint32_t count,
    std::uint32_t* handles,
    WaitType waitType,
    NtBoolean alertable,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveNtWaitForMultipleObjects32();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(count, handles, waitType, alertable, timeout);
}

/// @brief Native NT system call `NtWaitForSingleObject` (Build 10.0.26340.10032 ref SSN 0x4, stack args = 0).
/// @param handle [in] Native type `HANDLE`.
/// @param alertable [in] Native type `BOOLEAN`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtWaitForSingleObject` (0x85CD30).
/// @note Ref SSN 0x4 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=0, SysWOW64 ret=12B, ntoskrnl!NtWaitForSingleObject (0x85CD30).
/// @note Win32 callers: `iphlpapi!IcmpSendEcho2Ex`, `kernelbase!BasepCopyFileExW`, `kernelbase!ClearCommBreak`, `kernelbase!ClearCommError`, `kernelbase!ConnectNamedPipe`, `kernelbase!CreateProcessInternalW`
using TFnNtWaitForSingleObject = NtStatus(CBNT_NTAPI*)(NtHandle handle, NtBoolean alertable, LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `NtWaitForSingleObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtWaitForSingleObject, NativeError> ResolveNtWaitForSingleObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtWaitForSingleObject>(s_cache, ModuleNames::NtDll, "NtWaitForSingleObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtWaitForSingleObject(NtHandle handle, NtBoolean alertable, LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveNtWaitForSingleObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, alertable, timeout);
}

/// @brief Native NT system call `NtWaitForWorkViaWorkerFactory` (Build 10.0.26340.10032 ref SSN 0x1E7, stack args = 1).
/// @param workerFactoryHandle [in] Native type `HANDLE`.
/// @param miniPackets [out] Native type `PVOID`.
/// @param count [in] Native type `const void*`.
/// @param packetsReturned [out] Native type `PULONG`.
/// @param deferredWork [in] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_ABANDONED, STATUS_INVALID_PARAMETER, STATUS_SUCCESS, STATUS_TIMEOUT).
/// @note Kernel stub: `ntoskrnl.exe!NtWaitForWorkViaWorkerFactory` (0x3DD2B0).
/// @note Ref SSN 0x1E7 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtWaitForWorkViaWorkerFactory (0x3DD2B0).
using TFnNtWaitForWorkViaWorkerFactory = NtStatus(CBNT_NTAPI*)(
    NtHandle workerFactoryHandle,
    void* miniPackets,
    const void* count,
    std::uint32_t* packetsReturned,
    void* deferredWork);
/// @brief Dynamically resolves `NtWaitForWorkViaWorkerFactory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtWaitForWorkViaWorkerFactory, NativeError> ResolveNtWaitForWorkViaWorkerFactory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtWaitForWorkViaWorkerFactory>(s_cache, ModuleNames::NtDll, "NtWaitForWorkViaWorkerFactory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtWaitForWorkViaWorkerFactory(
    NtHandle workerFactoryHandle,
    void* miniPackets,
    const void* count,
    std::uint32_t* packetsReturned,
    void* deferredWork) noexcept
{
    const auto fn = ResolveNtWaitForWorkViaWorkerFactory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryHandle, miniPackets, count, packetsReturned, deferredWork);
}

/// @brief Native NT system call `NtWaitHighEventPair` (Build 10.0.26340.10032 ref SSN 0x1E8, stack args = 0).
/// @param eventPairHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `ntoskrnl.exe!NtWaitHighEventPair` (0x70C850) [ICF-folded with `NtWaitLowEventPair`].
/// @note Ref SSN 0x1E8 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtWaitHighEventPair (0x70C850) [ICF-folded with NtWaitLowEventPair].
using TFnNtWaitHighEventPair = NtStatus(CBNT_NTAPI*)(NtHandle eventPairHandle);
/// @brief Dynamically resolves `NtWaitHighEventPair` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtWaitHighEventPair, NativeError> ResolveNtWaitHighEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtWaitHighEventPair>(s_cache, ModuleNames::NtDll, "NtWaitHighEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtWaitHighEventPair(NtHandle eventPairHandle) noexcept
{
    const auto fn = ResolveNtWaitHighEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle);
}

/// @brief Native NT system call `NtWaitLowEventPair` (Build 10.0.26340.10032 ref SSN 0x1E9, stack args = 0).
/// @param eventPairHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `ntoskrnl.exe!NtWaitLowEventPair` (0x70C850).
/// @note Ref SSN 0x1E9 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtWaitLowEventPair (0x70C850).
using TFnNtWaitLowEventPair = NtStatus(CBNT_NTAPI*)(NtHandle eventPairHandle);
/// @brief Dynamically resolves `NtWaitLowEventPair` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtWaitLowEventPair, NativeError> ResolveNtWaitLowEventPair() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtWaitLowEventPair>(s_cache, ModuleNames::NtDll, "NtWaitLowEventPair");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtWaitLowEventPair(NtHandle eventPairHandle) noexcept
{
    const auto fn = ResolveNtWaitLowEventPair();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle);
}

/// @brief Native NT system call `NtWorkerFactoryWorkerReady` (Build 10.0.26340.10032 ref SSN 0x1, stack args = 0).
/// @param workerFactoryHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_PROCESS_IS_TERMINATING, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtWorkerFactoryWorkerReady` (0x466DA0).
/// @note Ref SSN 0x1 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtWorkerFactoryWorkerReady (0x466DA0).
using TFnNtWorkerFactoryWorkerReady = NtStatus(CBNT_NTAPI*)(NtHandle workerFactoryHandle);
/// @brief Dynamically resolves `NtWorkerFactoryWorkerReady` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtWorkerFactoryWorkerReady, NativeError> ResolveNtWorkerFactoryWorkerReady() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtWorkerFactoryWorkerReady>(s_cache, ModuleNames::NtDll, "NtWorkerFactoryWorkerReady");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtWorkerFactoryWorkerReady(NtHandle workerFactoryHandle) noexcept
{
    const auto fn = ResolveNtWorkerFactoryWorkerReady();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryHandle);
}

/// @brief Native NT system call `NtYieldExecution` (Build 10.0.26340.10032 ref SSN 0x46, stack args = 0).
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtYieldExecution` (0x3469B0).
/// @note Ref SSN 0x46 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=0B, 0/0 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtYieldExecution (0x3469B0).
/// @note Win32 callers: `user32!PeekMessageA`, `user32!PeekMessageW`
using TFnNtYieldExecution = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtYieldExecution` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtYieldExecution, NativeError> ResolveNtYieldExecution() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtYieldExecution>(s_cache, ModuleNames::NtDll, "NtYieldExecution");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtYieldExecution() noexcept
{
    const auto fn = ResolveNtYieldExecution();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

} // namespace CbNt::Native
