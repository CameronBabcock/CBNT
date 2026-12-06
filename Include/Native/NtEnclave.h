#pragma once

/// @file NtEnclave.h
/// @brief VBS/SGX enclave and cross-VM synchronization system calls.
/// @note Contains 8 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtAcquireCrossVmMutant` (Build 10.0.26340.10032 ref SSN 0x67, stack args = 0).
/// @param crossVmMutantHandle [in] Native type `HANDLE`.
/// @param userBuffer [in,out] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_NOT_IMPLEMENTED, STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAcquireCrossVmMutant` (0x7DDB40).
/// @note Ref SSN 0x67 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 1/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAcquireCrossVmMutant (0x7DDB40).
using TFnNtAcquireCrossVmMutant = NtStatus(CBNT_NTAPI*)(NtHandle crossVmMutantHandle, void* userBuffer);
/// @brief Dynamically resolves `NtAcquireCrossVmMutant` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAcquireCrossVmMutant, NativeError> ResolveNtAcquireCrossVmMutant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAcquireCrossVmMutant>(s_cache, ModuleNames::NtDll, "NtAcquireCrossVmMutant");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAcquireCrossVmMutant(NtHandle crossVmMutantHandle, void* userBuffer) noexcept
{
    const auto fn = ResolveNtAcquireCrossVmMutant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(crossVmMutantHandle, userBuffer);
}

/// @brief Native NT system call `NtCallEnclave` (Build 10.0.26340.10032 ref SSN 0x93, stack args = 0).
/// @param routine [in] Native type `PVOID`.
/// @param parameter [in,optional] Native type `PVOID`.
/// @param waitForThread [in] Native type `BOOLEAN`.
/// @param returnValue [out,optional] Native type `PVOID*`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCallEnclave` (0x6C5130).
/// @note Ref SSN 0x93 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCallEnclave (0x6C5130).
using TFnNtCallEnclave = NtStatus(CBNT_NTAPI*)(
    void* routine,
    void* parameter,
    NtBoolean waitForThread,
    void** returnValue);
/// @brief Dynamically resolves `NtCallEnclave` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCallEnclave, NativeError> ResolveNtCallEnclave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCallEnclave>(s_cache, ModuleNames::NtDll, "NtCallEnclave");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCallEnclave(
    void* routine,
    void* parameter,
    NtBoolean waitForThread,
    void** returnValue) noexcept
{
    const auto fn = ResolveNtCallEnclave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(routine, parameter, waitForThread, returnValue);
}

/// @brief Native NT system call `NtCreateCrossVmEvent` (Build 10.0.26340.10032 ref SSN 0xA9, stack args = 2).
/// @param crossVmEvent [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param crossVmEventFlags [in] Native type `ULONG`.
/// @param vmId [in] Native type `const GUID*`.
/// @param serviceId [in] Native type `const GUID*`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateCrossVmEvent` (0x7D3C40).
/// @note Ref SSN 0xA9 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateCrossVmEvent (0x7D3C40).
using TFnNtCreateCrossVmEvent = NtStatus(CBNT_NTAPI*)(
    NtHandle* crossVmEvent,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t crossVmEventFlags,
    const GUID* vmId,
    const GUID* serviceId);
/// @brief Dynamically resolves `NtCreateCrossVmEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateCrossVmEvent, NativeError> ResolveNtCreateCrossVmEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateCrossVmEvent>(s_cache, ModuleNames::NtDll, "NtCreateCrossVmEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateCrossVmEvent(
    NtHandle* crossVmEvent,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t crossVmEventFlags,
    const GUID* vmId,
    const GUID* serviceId) noexcept
{
    const auto fn = ResolveNtCreateCrossVmEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(crossVmEvent, desiredAccess, objectAttributes, crossVmEventFlags, vmId, serviceId);
}

/// @brief Native NT system call `NtCreateCrossVmMutant` (Build 10.0.26340.10032 ref SSN 0xAA, stack args = 2).
/// @param crossVmMutantHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param crossVmMutantFlags [in] Native type `ULONG`.
/// @param vmId [in] Native type `PCGUID`.
/// @param serviceId [in] Native type `PCGUID`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateCrossVmMutant` (0x7DDC60).
/// @note Ref SSN 0xAA (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `manual_kernel_audit`: 
using TFnNtCreateCrossVmMutant = NtStatus(CBNT_NTAPI*)(
    NtHandle* crossVmMutantHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t crossVmMutantFlags,
    const GUID* vmId,
    const GUID* serviceId);
/// @brief Dynamically resolves `NtCreateCrossVmMutant` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateCrossVmMutant, NativeError> ResolveNtCreateCrossVmMutant() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateCrossVmMutant>(s_cache, ModuleNames::NtDll, "NtCreateCrossVmMutant");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateCrossVmMutant(
    NtHandle* crossVmMutantHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t crossVmMutantFlags,
    const GUID* vmId,
    const GUID* serviceId) noexcept
{
    const auto fn = ResolveNtCreateCrossVmMutant();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(crossVmMutantHandle, desiredAccess, objectAttributes, crossVmMutantFlags, vmId, serviceId);
}

/// @brief Native NT system call `NtCreateEnclave` (Build 10.0.26340.10032 ref SSN 0xAE, stack args = 5).
/// @param processHandle [in] Native type `HANDLE`.
/// @param baseAddress [in,out] Native type `PVOID*`.
/// @param zeroBits [in] Native type `ULONG_PTR`.
/// @param size [in] Native type `SIZE_T`.
/// @param initialCommitment [in] Native type `SIZE_T`.
/// @param enclaveType [in] Native type `ULONG`.
/// @param enclaveInformation [in] Native type `const void*`.
/// @param enclaveInformationLength [in] Native type `ULONG`.
/// @param enclaveError [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER_3, STATUS_INVALID_PARAMETER_4, STATUS_INVALID_PARAMETER_5, STATUS_NOT_SUPPORTED).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateEnclave` (0x811F10).
/// @note Ref SSN 0xAE (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 9/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateEnclave (0x811F10).
using TFnNtCreateEnclave = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    void** baseAddress,
    ULongPtr zeroBits,
    SizeT size,
    SizeT initialCommitment,
    std::uint32_t enclaveType,
    const void* enclaveInformation,
    std::uint32_t enclaveInformationLength,
    std::uint32_t* enclaveError);
/// @brief Dynamically resolves `NtCreateEnclave` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateEnclave, NativeError> ResolveNtCreateEnclave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateEnclave>(s_cache, ModuleNames::NtDll, "NtCreateEnclave");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateEnclave(
    NtHandle processHandle,
    void** baseAddress,
    ULongPtr zeroBits,
    SizeT size,
    SizeT initialCommitment,
    std::uint32_t enclaveType,
    const void* enclaveInformation,
    std::uint32_t enclaveInformationLength,
    std::uint32_t* enclaveError) noexcept
{
    const auto fn = ResolveNtCreateEnclave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, zeroBits, size, initialCommitment, enclaveType, enclaveInformation, enclaveInformationLength, enclaveError);
}

/// @brief Native NT system call `NtInitializeEnclave` (Build 10.0.26340.10032 ref SSN 0x107, stack args = 1).
/// @param processHandle [in] Native type `HANDLE`.
/// @param baseAddress [in] Native type `PVOID`.
/// @param enclaveInformation [in] Native type `const void*`.
/// @param enclaveInformationLength [in] Native type `ULONG`.
/// @param enclaveError [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INSUFFICIENT_RESOURCES, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtInitializeEnclave` (0x812300).
/// @note Ref SSN 0x107 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtInitializeEnclave (0x812300).
using TFnNtInitializeEnclave = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    void* baseAddress,
    const void* enclaveInformation,
    std::uint32_t enclaveInformationLength,
    std::uint32_t* enclaveError);
/// @brief Dynamically resolves `NtInitializeEnclave` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtInitializeEnclave, NativeError> ResolveNtInitializeEnclave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtInitializeEnclave>(s_cache, ModuleNames::NtDll, "NtInitializeEnclave");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtInitializeEnclave(
    NtHandle processHandle,
    void* baseAddress,
    const void* enclaveInformation,
    std::uint32_t enclaveInformationLength,
    std::uint32_t* enclaveError) noexcept
{
    const auto fn = ResolveNtInitializeEnclave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, enclaveInformation, enclaveInformationLength, enclaveError);
}

/// @brief Native NT system call `NtLoadEnclaveData` (Build 10.0.26340.10032 ref SSN 0x10F, stack args = 5).
/// @param objectHandle [in] Native type `HANDLE`.
/// @param address [in] Native type `PVOID`.
/// @param buffer [in] Native type `const void*`.
/// @param size [in,optional] Native type `SIZE_T`.
/// @param protect [in] Native type `ULONG`.
/// @param pageInformation [in] Native type `const void*`.
/// @param infoLength [in,optional] Native type `ULONG`.
/// @param size2 [in,out,optional] Native type `PSIZE_T`.
/// @param enclaveError [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_CONFLICTING_ADDRESSES, STATUS_INFO_LENGTH_MISMATCH, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER_2, STATUS_INVALID_PARAMETER_4, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtLoadEnclaveData` (0xAFD300).
/// @note Ref SSN 0x10F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 2/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtLoadEnclaveData (0xAFD300).
/// @note Win32 callers: `kernelbase!LoadEnclaveData`
using TFnNtLoadEnclaveData = NtStatus(CBNT_NTAPI*)(
    NtHandle objectHandle,
    void* address,
    const void* buffer,
    SizeT size,
    std::uint32_t protect,
    const void* pageInformation,
    std::uint32_t infoLength,
    SizeT* size2,
    std::uint32_t* enclaveError);
/// @brief Dynamically resolves `NtLoadEnclaveData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtLoadEnclaveData, NativeError> ResolveNtLoadEnclaveData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtLoadEnclaveData>(s_cache, ModuleNames::NtDll, "NtLoadEnclaveData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtLoadEnclaveData(
    NtHandle objectHandle,
    void* address,
    const void* buffer,
    SizeT size,
    std::uint32_t protect,
    const void* pageInformation,
    std::uint32_t infoLength,
    SizeT* size2,
    std::uint32_t* enclaveError) noexcept
{
    const auto fn = ResolveNtLoadEnclaveData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, address, buffer, size, protect, pageInformation, infoLength, size2, enclaveError);
}

/// @brief Native NT system call `NtTerminateEnclave` (Build 10.0.26340.10032 ref SSN 0x1D2, stack args = 0).
/// @param address [in] Native type `PVOID`.
/// @param wait [in] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_CONFLICTING_ADDRESSES, STATUS_INVALID_PARAMETER_2, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtTerminateEnclave` (0x812570).
/// @note Ref SSN 0x1D2 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtTerminateEnclave (0x812570).
/// @note Win32 callers: `kernelbase!TerminateEnclave`
using TFnNtTerminateEnclave = NtStatus(CBNT_NTAPI*)(void* address, NtBoolean wait);
/// @brief Dynamically resolves `NtTerminateEnclave` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTerminateEnclave, NativeError> ResolveNtTerminateEnclave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTerminateEnclave>(s_cache, ModuleNames::NtDll, "NtTerminateEnclave");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTerminateEnclave(void* address, NtBoolean wait) noexcept
{
    const auto fn = ResolveNtTerminateEnclave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(address, wait);
}

} // namespace CbNt::Native
