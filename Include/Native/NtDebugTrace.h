#pragma once

/// @file NtDebugTrace.h
/// @brief Debug objects, ETW trace control, profiling, hard errors, and kernel debugging system calls.
/// @note Contains 19 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtCreateDebugObject` (Build 10.0.26340.10032 ref SSN 0xAB, stack args = 0).
/// @param debugObjectHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateDebugObject` (0xABFF30).
/// @note Ref SSN 0xAB (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 3/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateDebugObject (0xABFF30).
using TFnNtCreateDebugObject = NtStatus(CBNT_NTAPI*)(
    NtHandle* debugObjectHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtCreateDebugObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateDebugObject, NativeError> ResolveNtCreateDebugObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateDebugObject>(s_cache, ModuleNames::NtDll, "NtCreateDebugObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateDebugObject(
    NtHandle* debugObjectHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtCreateDebugObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(debugObjectHandle, desiredAccess, objectAttributes, flags);
}

/// @brief Native NT system call `NtCreateProfile` (Build 10.0.26340.10032 ref SSN 0xC2, stack args = 5).
/// @param profileHandle [out] Native type `PHANDLE`.
/// @param process [in,optional] Native type `HANDLE`.
/// @param profileBase [in] Native type `PVOID`.
/// @param profileSize [in] Native type `SIZE_T`.
/// @param bucketSize [in] Native type `ULONG`.
/// @param buffer [in] Native type `PULONG`.
/// @param bufferSize [in] Native type `ULONG`.
/// @param profileSource [in] Native type `KPROFILE_SOURCE`.
/// @param affinity [in] Native type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateProfile` (0x7DCEA0).
/// @note Ref SSN 0xC2 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 9/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateProfile (0x7DCEA0).
using TFnNtCreateProfile = NtStatus(CBNT_NTAPI*)(
    NtHandle* profileHandle,
    NtHandle process,
    void* profileBase,
    SizeT profileSize,
    std::uint32_t bucketSize,
    std::uint32_t* buffer,
    std::uint32_t bufferSize,
    KProfileSource profileSource,
    ULongPtr affinity);
/// @brief Dynamically resolves `NtCreateProfile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateProfile, NativeError> ResolveNtCreateProfile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateProfile>(s_cache, ModuleNames::NtDll, "NtCreateProfile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateProfile(
    NtHandle* profileHandle,
    NtHandle process,
    void* profileBase,
    SizeT profileSize,
    std::uint32_t bucketSize,
    std::uint32_t* buffer,
    std::uint32_t bufferSize,
    KProfileSource profileSource,
    ULongPtr affinity) noexcept
{
    const auto fn = ResolveNtCreateProfile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(profileHandle, process, profileBase, profileSize, bucketSize, buffer, bufferSize, profileSource, affinity);
}

/// @brief Native NT system call `NtCreateProfileEx` (Build 10.0.26340.10032 ref SSN 0xC3, stack args = 6).
/// @param profileHandle [out] Native type `PHANDLE`.
/// @param process [in,optional] Native type `HANDLE`.
/// @param profileBase [in] Native type `PVOID`.
/// @param profileSize [in] Native type `SIZE_T`.
/// @param bucketSize [in] Native type `ULONG`.
/// @param buffer [in] Native type `PULONG`.
/// @param bufferSize [in] Native type `ULONG`.
/// @param profileSource [in] Native type `KPROFILE_SOURCE`.
/// @param groupCount [in] Native type `USHORT`.
/// @param groupAffinity [in] Native type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateProfileEx` (0x7DCF80).
/// @note Ref SSN 0xC3 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=6`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=6, SysWOW64 ret=40B, 10/10 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateProfileEx (0x7DCF80).
using TFnNtCreateProfileEx = NtStatus(CBNT_NTAPI*)(
    NtHandle* profileHandle,
    NtHandle process,
    void* profileBase,
    SizeT profileSize,
    std::uint32_t bucketSize,
    std::uint32_t* buffer,
    std::uint32_t bufferSize,
    KProfileSource profileSource,
    std::uint16_t groupCount,
    void* groupAffinity);
/// @brief Dynamically resolves `NtCreateProfileEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateProfileEx, NativeError> ResolveNtCreateProfileEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateProfileEx>(s_cache, ModuleNames::NtDll, "NtCreateProfileEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateProfileEx(
    NtHandle* profileHandle,
    NtHandle process,
    void* profileBase,
    SizeT profileSize,
    std::uint32_t bucketSize,
    std::uint32_t* buffer,
    std::uint32_t bufferSize,
    KProfileSource profileSource,
    std::uint16_t groupCount,
    void* groupAffinity) noexcept
{
    const auto fn = ResolveNtCreateProfileEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(profileHandle, process, profileBase, profileSize, bucketSize, buffer, bufferSize, profileSource, groupCount, groupAffinity);
}

/// @brief Native NT system call `NtDebugActiveProcess` (Build 10.0.26340.10032 ref SSN 0xD6, stack args = 0).
/// @param processHandle [in] Native type `HANDLE`.
/// @param debugObjectHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_NOT_SUPPORTED, STATUS_PROCESS_IS_PROTECTED, STATUS_PROCESS_IS_TERMINATING, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtDebugActiveProcess` (0x9D9DF0).
/// @note Ref SSN 0xD6 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 1/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDebugActiveProcess (0x9D9DF0).
using TFnNtDebugActiveProcess = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, NtHandle debugObjectHandle);
/// @brief Dynamically resolves `NtDebugActiveProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDebugActiveProcess, NativeError> ResolveNtDebugActiveProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDebugActiveProcess>(s_cache, ModuleNames::NtDll, "NtDebugActiveProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDebugActiveProcess(NtHandle processHandle, NtHandle debugObjectHandle) noexcept
{
    const auto fn = ResolveNtDebugActiveProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, debugObjectHandle);
}

/// @brief Native NT system call `NtDebugContinue` (Build 10.0.26340.10032 ref SSN 0xD7, stack args = 0).
/// @param debugObjectHandle [in] Native type `HANDLE`.
/// @param clientId [in] Native type `PCLIENT_ID`.
/// @param continueStatus [in] Native type `NTSTATUS`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtDebugContinue` (0x9DA3D0).
/// @note Ref SSN 0xD7 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDebugContinue (0x9DA3D0).
using TFnNtDebugContinue = NtStatus(CBNT_NTAPI*)(NtHandle debugObjectHandle, ClientId* clientId, NtStatus continueStatus);
/// @brief Dynamically resolves `NtDebugContinue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDebugContinue, NativeError> ResolveNtDebugContinue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDebugContinue>(s_cache, ModuleNames::NtDll, "NtDebugContinue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDebugContinue(NtHandle debugObjectHandle, ClientId* clientId, NtStatus continueStatus) noexcept
{
    const auto fn = ResolveNtDebugContinue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(debugObjectHandle, clientId, continueStatus);
}

/// @brief Native NT system call `NtDisplayString` (Build 10.0.26340.10032 ref SSN 0xE4, stack args = 0).
/// @param userBuffer [in,out,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_NO_MEMORY, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtDisplayString` (0x7CFF40).
/// @note Ref SSN 0xE4 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDisplayString (0x7CFF40).
using TFnNtDisplayString = NtStatus(CBNT_NTAPI*)(void* userBuffer);
/// @brief Dynamically resolves `NtDisplayString` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDisplayString, NativeError> ResolveNtDisplayString() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDisplayString>(s_cache, ModuleNames::NtDll, "NtDisplayString");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDisplayString(void* userBuffer) noexcept
{
    const auto fn = ResolveNtDisplayString();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userBuffer);
}

/// @brief Native NT system call `NtDrawText` (Build 10.0.26340.10032 ref SSN 0xE5, stack args = 0).
/// @param userBuffer [in,out,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_NO_MEMORY, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtDrawText` (0x65D100).
/// @note Ref SSN 0xE5 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDrawText (0x65D100).
using TFnNtDrawText = NtStatus(CBNT_NTAPI*)(void* userBuffer);
/// @brief Dynamically resolves `NtDrawText` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDrawText, NativeError> ResolveNtDrawText() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDrawText>(s_cache, ModuleNames::NtDll, "NtDrawText");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDrawText(void* userBuffer) noexcept
{
    const auto fn = ResolveNtDrawText();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userBuffer);
}

/// @brief Native NT system call `NtQueryDebugFilterState` (Build 10.0.26340.10032 ref SSN 0x14D, stack args = 0).
/// @param componentId [in] Native type `ULONG`.
/// @param level [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueryDebugFilterState` (0x4502A0).
/// @note Ref SSN 0x14D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryDebugFilterState (0x4502A0).
using TFnNtQueryDebugFilterState = NtStatus(CBNT_NTAPI*)(std::uint32_t componentId, std::uint32_t level);
/// @brief Dynamically resolves `NtQueryDebugFilterState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryDebugFilterState, NativeError> ResolveNtQueryDebugFilterState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryDebugFilterState>(s_cache, ModuleNames::NtDll, "NtQueryDebugFilterState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryDebugFilterState(std::uint32_t componentId, std::uint32_t level) noexcept
{
    const auto fn = ResolveNtQueryDebugFilterState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(componentId, level);
}

/// @brief Native NT system call `NtQueryIntervalProfile` (Build 10.0.26340.10032 ref SSN 0x15E, stack args = 0).
/// @param profileSource [in] Native type `KPROFILE_SOURCE`.
/// @param interval [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryIntervalProfile` (0x7DD050).
/// @note Ref SSN 0x15E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryIntervalProfile (0x7DD050).
/// @note Win32 callers: `sechost!TraceQueryInformation`
using TFnNtQueryIntervalProfile = NtStatus(CBNT_NTAPI*)(KProfileSource profileSource, std::uint32_t* interval);
/// @brief Dynamically resolves `NtQueryIntervalProfile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryIntervalProfile, NativeError> ResolveNtQueryIntervalProfile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryIntervalProfile>(s_cache, ModuleNames::NtDll, "NtQueryIntervalProfile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryIntervalProfile(KProfileSource profileSource, std::uint32_t* interval) noexcept
{
    const auto fn = ResolveNtQueryIntervalProfile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(profileSource, interval);
}

/// @brief Native NT system call `NtRaiseHardError` (Build 10.0.26340.10032 ref SSN 0x176, stack args = 2).
/// @param errorStatus [in] Native type `NTSTATUS`.
/// @param numberOfParameters [in] Native type `ULONG`.
/// @param unicodeStringParameterMask [in] Native type `ULONG`.
/// @param parameters [in,optional] Native type `PULONG_PTR`.
/// @param validResponseOptions [in] Native type `HARDERROR_RESPONSE_OPTION`.
/// @param response [out] Native type `PHARDERROR_RESPONSE`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_2, STATUS_INVALID_PARAMETER_4).
/// @note Kernel stub: `ntoskrnl.exe!NtRaiseHardError` (0xA52D10).
/// @note Ref SSN 0x176 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRaiseHardError (0xA52D10).
/// @note Win32 callers: `kernel32!OpenFile`, `kernelbase!CreateProcessInternalW`, `kernelbase!FatalAppExitW`, `kernelbase!RaiseFailFastException`, `kernelbase!UnhandledExceptionFilter`
using TFnNtRaiseHardError = NtStatus(CBNT_NTAPI*)(
    NtStatus errorStatus,
    std::uint32_t numberOfParameters,
    std::uint32_t unicodeStringParameterMask,
    ULongPtr* parameters,
    HardErrorResponseOption validResponseOptions,
    void* response);
/// @brief Dynamically resolves `NtRaiseHardError` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRaiseHardError, NativeError> ResolveNtRaiseHardError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRaiseHardError>(s_cache, ModuleNames::NtDll, "NtRaiseHardError");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRaiseHardError(
    NtStatus errorStatus,
    std::uint32_t numberOfParameters,
    std::uint32_t unicodeStringParameterMask,
    ULongPtr* parameters,
    HardErrorResponseOption validResponseOptions,
    void* response) noexcept
{
    const auto fn = ResolveNtRaiseHardError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(errorStatus, numberOfParameters, unicodeStringParameterMask, parameters, validResponseOptions, response);
}

/// @brief Native NT system call `NtRemoveProcessDebug` (Build 10.0.26340.10032 ref SSN 0x181, stack args = 0).
/// @param processHandle [in] Native type `HANDLE`.
/// @param debugObjectHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_PROCESS_IS_PROTECTED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtRemoveProcessDebug` (0x9D9C80).
/// @note Ref SSN 0x181 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRemoveProcessDebug (0x9D9C80).
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`
using TFnNtRemoveProcessDebug = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, NtHandle debugObjectHandle);
/// @brief Dynamically resolves `NtRemoveProcessDebug` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRemoveProcessDebug, NativeError> ResolveNtRemoveProcessDebug() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRemoveProcessDebug>(s_cache, ModuleNames::NtDll, "NtRemoveProcessDebug");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRemoveProcessDebug(NtHandle processHandle, NtHandle debugObjectHandle) noexcept
{
    const auto fn = ResolveNtRemoveProcessDebug();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, debugObjectHandle);
}

/// @brief Native NT system call `NtSetDebugFilterState` (Build 10.0.26340.10032 ref SSN 0x19C, stack args = 0).
/// @param componentId [in] Native type `ULONG`.
/// @param level [in] Native type `ULONG`.
/// @param state [in] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetDebugFilterState` (0x8456B0).
/// @note Ref SSN 0x19C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetDebugFilterState (0x8456B0).
using TFnNtSetDebugFilterState = NtStatus(CBNT_NTAPI*)(std::uint32_t componentId, std::uint32_t level, NtBoolean state);
/// @brief Dynamically resolves `NtSetDebugFilterState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetDebugFilterState, NativeError> ResolveNtSetDebugFilterState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetDebugFilterState>(s_cache, ModuleNames::NtDll, "NtSetDebugFilterState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetDebugFilterState(std::uint32_t componentId, std::uint32_t level, NtBoolean state) noexcept
{
    const auto fn = ResolveNtSetDebugFilterState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(componentId, level, state);
}

/// @brief Native NT system call `NtSetInformationDebugObject` (Build 10.0.26340.10032 ref SSN 0x1A7, stack args = 1).
/// @param debugObjectHandle [in] Native type `HANDLE`.
/// @param debugObjectInformationClass [in] Native type `DEBUGOBJECTINFOCLASS`.
/// @param debugInformation [in] Native type `PVOID`.
/// @param debugInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationDebugObject` (0x717610).
/// @note Ref SSN 0x1A7 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetInformationDebugObject (0x717610).
/// @note Win32 callers: `kernel32!DebugSetProcessKillOnExit`
using TFnNtSetInformationDebugObject = NtStatus(CBNT_NTAPI*)(
    NtHandle debugObjectHandle,
    DebugObjectInformationClass debugObjectInformationClass,
    void* debugInformation,
    std::uint32_t debugInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtSetInformationDebugObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationDebugObject, NativeError> ResolveNtSetInformationDebugObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationDebugObject>(s_cache, ModuleNames::NtDll, "NtSetInformationDebugObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationDebugObject(
    NtHandle debugObjectHandle,
    DebugObjectInformationClass debugObjectInformationClass,
    void* debugInformation,
    std::uint32_t debugInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtSetInformationDebugObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(debugObjectHandle, debugObjectInformationClass, debugInformation, debugInformationLength, returnLength);
}

/// @brief Native NT system call `NtSetIntervalProfile` (Build 10.0.26340.10032 ref SSN 0x1B3, stack args = 0).
/// @param interval [in] Native type `ULONG`.
/// @param profileSource [in] Native type `KPROFILE_SOURCE`.
/// @return `NtStatus` (observed kernel codes: STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetIntervalProfile` (0x7DD0C0).
/// @note Ref SSN 0x1B3 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetIntervalProfile (0x7DD0C0).
/// @note Win32 callers: `sechost!TraceSetInformation`
using TFnNtSetIntervalProfile = NtStatus(CBNT_NTAPI*)(std::uint32_t interval, KProfileSource profileSource);
/// @brief Dynamically resolves `NtSetIntervalProfile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetIntervalProfile, NativeError> ResolveNtSetIntervalProfile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetIntervalProfile>(s_cache, ModuleNames::NtDll, "NtSetIntervalProfile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetIntervalProfile(std::uint32_t interval, KProfileSource profileSource) noexcept
{
    const auto fn = ResolveNtSetIntervalProfile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(interval, profileSource);
}

/// @brief Native NT system call `NtStartProfile` (Build 10.0.26340.10032 ref SSN 0x1CB, stack args = 0).
/// @param profileHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_PROFILING_AT_LIMIT, STATUS_PROFILING_NOT_STOPPED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtStartProfile` (0x7DD120).
/// @note Ref SSN 0x1CB (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtStartProfile (0x7DD120).
using TFnNtStartProfile = NtStatus(CBNT_NTAPI*)(NtHandle profileHandle);
/// @brief Dynamically resolves `NtStartProfile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtStartProfile, NativeError> ResolveNtStartProfile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtStartProfile>(s_cache, ModuleNames::NtDll, "NtStartProfile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtStartProfile(NtHandle profileHandle) noexcept
{
    const auto fn = ResolveNtStartProfile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(profileHandle);
}

/// @brief Native NT system call `NtStopProfile` (Build 10.0.26340.10032 ref SSN 0x1CC, stack args = 0).
/// @param profileHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_PROFILING_NOT_STARTED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtStopProfile` (0x7DD420).
/// @note Ref SSN 0x1CC (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtStopProfile (0x7DD420).
using TFnNtStopProfile = NtStatus(CBNT_NTAPI*)(NtHandle profileHandle);
/// @brief Dynamically resolves `NtStopProfile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtStopProfile, NativeError> ResolveNtStopProfile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtStopProfile>(s_cache, ModuleNames::NtDll, "NtStopProfile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtStopProfile(NtHandle profileHandle) noexcept
{
    const auto fn = ResolveNtStopProfile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(profileHandle);
}

/// @brief Native NT system call `NtSystemDebugControl` (Build 10.0.26340.10032 ref SSN 0x1D1, stack args = 2).
/// @param command [in] Native type `SYSDBG_COMMAND`.
/// @param inputBuffer [out,optional] Native type `PVOID`.
/// @param inputBufferLength [in] Native type `ULONG`.
/// @param outputBuffer [out,optional] Native type `PVOID`.
/// @param outputBufferLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_DEBUGGER_INACTIVE, STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_INVALID_PARAMETER, STATUS_NOT_IMPLEMENTED).
/// @note Kernel stub: `ntoskrnl.exe!NtSystemDebugControl` (0xA641A0).
/// @note Ref SSN 0x1D1 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSystemDebugControl (0xA641A0).
using TFnNtSystemDebugControl = NtStatus(CBNT_NTAPI*)(
    SysDbgCommand command,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtSystemDebugControl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSystemDebugControl, NativeError> ResolveNtSystemDebugControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSystemDebugControl>(s_cache, ModuleNames::NtDll, "NtSystemDebugControl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSystemDebugControl(
    SysDbgCommand command,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtSystemDebugControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(command, inputBuffer, inputBufferLength, outputBuffer, outputBufferLength, returnLength);
}

/// @brief Native NT system call `NtTraceControl` (Build 10.0.26340.10032 ref SSN 0x1D7, stack args = 2).
/// @param functionCode [in] Native type `TRACE_INFORMATION_CLASS`.
/// @param inputBuffer [in,optional] Native type `PVOID`.
/// @param inputBufferLength [in] Native type `ULONG`.
/// @param outputBuffer [out,optional] Native type `PVOID`.
/// @param outputBufferLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_BUFFER_TOO_SMALL, STATUS_INVALID_BUFFER_SIZE, STATUS_INVALID_DEVICE_REQUEST, STATUS_INVALID_PARAMETER, STATUS_NO_MEMORY).
/// @note Kernel stub: `ntoskrnl.exe!NtTraceControl` (0xA9A310).
/// @note Ref SSN 0x1D7 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtTraceControl (0xA9A310).
/// @note Win32 callers: `advapi32!EnumerateTraceGuids`, `sechost!ControlTraceW`, `sechost!EnumerateTraceGuidsEx`, `sechost!TraceQueryInformation`, `sechost!TraceSetInformation`
using TFnNtTraceControl = NtStatus(CBNT_NTAPI*)(
    TraceInformationClass functionCode,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtTraceControl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTraceControl, NativeError> ResolveNtTraceControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTraceControl>(s_cache, ModuleNames::NtDll, "NtTraceControl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTraceControl(
    TraceInformationClass functionCode,
    void* inputBuffer,
    std::uint32_t inputBufferLength,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtTraceControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(functionCode, inputBuffer, inputBufferLength, outputBuffer, outputBufferLength, returnLength);
}

/// @brief Native NT system call `NtWaitForDebugEvent` (Build 10.0.26340.10032 ref SSN 0x1E5, stack args = 0).
/// @param debugObjectHandle [in] Native type `HANDLE`.
/// @param flag [in] Native type `BOOLEAN`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @param outputFlag [out] Native type `PBOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_AAD_CLOUDAP_E_CALLER_MISMATCH, STATUS_ABANDONED, STATUS_DEBUGGER_INACTIVE, STATUS_RTPM_CONTEXT_CONTINUE, STATUS_SUCCESS, STATUS_TIMEOUT).
/// @note Kernel stub: `ntoskrnl.exe!NtWaitForDebugEvent` (0x9C98C0).
/// @note Ref SSN 0x1E5 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtWaitForDebugEvent (0x9C98C0).
using TFnNtWaitForDebugEvent = NtStatus(CBNT_NTAPI*)(
    NtHandle debugObjectHandle,
    NtBoolean flag,
    LARGE_INTEGER* timeout,
    NtBoolean* outputFlag);
/// @brief Dynamically resolves `NtWaitForDebugEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtWaitForDebugEvent, NativeError> ResolveNtWaitForDebugEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtWaitForDebugEvent>(s_cache, ModuleNames::NtDll, "NtWaitForDebugEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtWaitForDebugEvent(
    NtHandle debugObjectHandle,
    NtBoolean flag,
    LARGE_INTEGER* timeout,
    NtBoolean* outputFlag) noexcept
{
    const auto fn = ResolveNtWaitForDebugEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(debugObjectHandle, flag, timeout, outputFlag);
}

} // namespace CbNt::Native
