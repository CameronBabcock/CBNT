#pragma once

/// @file NtMisc.h
/// @brief Hotpatch, sessions, graphics escape, and miscellaneous NT system calls.
/// @note Contains 7 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtDirectGraphicsCall` (Build 10.0.26340.10032 ref SSN 0xE2, stack args = 1).
/// @param inputBufferLength [in] Native type `ULONG`.
/// @param inputBuffer [in,optional] Native type `PVOID`.
/// @param outputBufferLength [in] Native type `ULONG`.
/// @param outputBuffer [out,optional] Native type `PVOID`.
/// @param returnLength [out] Native type `PULONG`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `ntoskrnl.exe!NtDirectGraphicsCall` (0x70C850) [ICF-folded with `NtWaitLowEventPair`].
/// @note Ref SSN 0xE2 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDirectGraphicsCall (0x70C850) [ICF-folded with NtWaitLowEventPair].
using TFnNtDirectGraphicsCall = NtStatus(CBNT_NTAPI*)(
    std::uint32_t inputBufferLength,
    void* inputBuffer,
    std::uint32_t outputBufferLength,
    void* outputBuffer,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtDirectGraphicsCall` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDirectGraphicsCall, NativeError> ResolveNtDirectGraphicsCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDirectGraphicsCall>(s_cache, ModuleNames::NtDll, "NtDirectGraphicsCall");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDirectGraphicsCall(
    std::uint32_t inputBufferLength,
    void* inputBuffer,
    std::uint32_t outputBufferLength,
    void* outputBuffer,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtDirectGraphicsCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBufferLength, inputBuffer, outputBufferLength, outputBuffer, returnLength);
}

/// @brief Native NT system call `NtDisableLastKnownGood` (Build 10.0.26340.10032 ref SSN 0xE3, stack args = 0).
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtDisableLastKnownGood` (0x845280).
/// @note Ref SSN 0xE3 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=0B, 0/0 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDisableLastKnownGood (0x845280).
using TFnNtDisableLastKnownGood = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtDisableLastKnownGood` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDisableLastKnownGood, NativeError> ResolveNtDisableLastKnownGood() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDisableLastKnownGood>(s_cache, ModuleNames::NtDll, "NtDisableLastKnownGood");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDisableLastKnownGood() noexcept
{
    const auto fn = ResolveNtDisableLastKnownGood();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Native NT system call `NtEnableLastKnownGood` (Build 10.0.26340.10032 ref SSN 0xE6, stack args = 0).
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtEnableLastKnownGood` (0x8453A0).
/// @note Ref SSN 0xE6 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=0B, 0/0 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtEnableLastKnownGood (0x8453A0).
using TFnNtEnableLastKnownGood = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtEnableLastKnownGood` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtEnableLastKnownGood, NativeError> ResolveNtEnableLastKnownGood() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtEnableLastKnownGood>(s_cache, ModuleNames::NtDll, "NtEnableLastKnownGood");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtEnableLastKnownGood() noexcept
{
    const auto fn = ResolveNtEnableLastKnownGood();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Native NT system call `NtManageHotPatch` (Build 10.0.26340.10032 ref SSN 0x11A, stack args = 0).
/// @param hotPatchInformationClass [in] Native type `HOT_PATCH_INFORMATION_CLASS`.
/// @param hotPatchInformation [in,out,optional] Native type `PVOID`.
/// @param hotPatchInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_BUFFER_TOO_SMALL, STATUS_DEVICE_NOT_READY, STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_INVALID_PARAMETER).
/// @note Kernel stub: `ntoskrnl.exe!NtManageHotPatch` (0xAFCB70).
/// @note Ref SSN 0x11A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtManageHotPatch (0xAFCB70).
using TFnNtManageHotPatch = NtStatus(CBNT_NTAPI*)(
    HotPatchInformationClass hotPatchInformationClass,
    void* hotPatchInformation,
    std::uint32_t hotPatchInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtManageHotPatch` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtManageHotPatch, NativeError> ResolveNtManageHotPatch() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtManageHotPatch>(s_cache, ModuleNames::NtDll, "NtManageHotPatch");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtManageHotPatch(
    HotPatchInformationClass hotPatchInformationClass,
    void* hotPatchInformation,
    std::uint32_t hotPatchInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtManageHotPatch();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hotPatchInformationClass, hotPatchInformation, hotPatchInformationLength, returnLength);
}

/// @brief Native NT system call `NtNotifyChangeSession` (Build 10.0.26340.10032 ref SSN 0x126, stack args = 4).
/// @param sessionHandle [in] Native type `HANDLE`.
/// @param changeSequenceNumber [in] Native type `ULONG`.
/// @param changeTimeStamp [in] Native type `PLARGE_INTEGER`.
/// @param event [in] Native type `ULONG`.
/// @param newState [in] Native type `ULONG`.
/// @param previousState [in] Native type `ULONG`.
/// @param payload [in,optional] Native type `PVOID`.
/// @param payloadSize [in,optional] Native type `const void*`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_6, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtNotifyChangeSession` (0xA795B0).
/// @note Ref SSN 0x126 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=4`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=4, SysWOW64 ret=32B, 8/8 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtNotifyChangeSession (0xA795B0).
using TFnNtNotifyChangeSession = NtStatus(CBNT_NTAPI*)(
    NtHandle sessionHandle,
    std::uint32_t changeSequenceNumber,
    LARGE_INTEGER* changeTimeStamp,
    std::uint32_t event,
    std::uint32_t newState,
    std::uint32_t previousState,
    void* payload,
    const void* payloadSize);
/// @brief Dynamically resolves `NtNotifyChangeSession` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtNotifyChangeSession, NativeError> ResolveNtNotifyChangeSession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtNotifyChangeSession>(s_cache, ModuleNames::NtDll, "NtNotifyChangeSession");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtNotifyChangeSession(
    NtHandle sessionHandle,
    std::uint32_t changeSequenceNumber,
    LARGE_INTEGER* changeTimeStamp,
    std::uint32_t event,
    std::uint32_t newState,
    std::uint32_t previousState,
    void* payload,
    const void* payloadSize) noexcept
{
    const auto fn = ResolveNtNotifyChangeSession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sessionHandle, changeSequenceNumber, changeTimeStamp, event, newState, previousState, payload, payloadSize);
}

/// @brief Native NT system call `NtOpenSession` (Build 10.0.26340.10032 ref SSN 0x138, stack args = 0).
/// @param sessionHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenSession` (0xA65CD0).
/// @note Ref SSN 0x138 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenSession (0xA65CD0).
using TFnNtOpenSession = NtStatus(CBNT_NTAPI*)(
    NtHandle* sessionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenSession` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenSession, NativeError> ResolveNtOpenSession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenSession>(s_cache, ModuleNames::NtDll, "NtOpenSession");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenSession(
    NtHandle* sessionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenSession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sessionHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtQueryInformationByName` (Build 10.0.26340.10032 ref SSN 0x154, stack args = 1).
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param outputValue [out,optional] Native type `PULONG`.
/// @param fileInfoBuffer [out] Native type `PVOID`.
/// @param fileInfoBufferSize [in] Native type `ULONG`.
/// @param fileInformationClass [in] Native type `FILE_INFORMATION_CLASS`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInformationByName` (0x8FFF20).
/// @note Ref SSN 0x154 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 3/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryInformationByName (0x8FFF20).
/// @note Win32 callers: `kernelbase!GetFileInformationByName`
using TFnNtQueryInformationByName = NtStatus(CBNT_NTAPI*)(
    ObjectAttributes* objectAttributes,
    std::uint32_t* outputValue,
    void* fileInfoBuffer,
    std::uint32_t fileInfoBufferSize,
    FileInformationClass fileInformationClass);
/// @brief Dynamically resolves `NtQueryInformationByName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInformationByName, NativeError> ResolveNtQueryInformationByName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInformationByName>(s_cache, ModuleNames::NtDll, "NtQueryInformationByName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInformationByName(
    ObjectAttributes* objectAttributes,
    std::uint32_t* outputValue,
    void* fileInfoBuffer,
    std::uint32_t fileInfoBufferSize,
    FileInformationClass fileInformationClass) noexcept
{
    const auto fn = ResolveNtQueryInformationByName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, outputValue, fileInfoBuffer, fileInfoBufferSize, fileInformationClass);
}

} // namespace CbNt::Native
