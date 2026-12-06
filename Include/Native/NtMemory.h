#pragma once

/// @file NtMemory.h
/// @brief Virtual memory, sections, memory partitions, and physical page system calls.
/// @note Contains 36 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtAllocateUserPhysicalPages` (Build 10.0.26340.10032 ref SSN 0x75, stack args = 0).
/// @param processHandle [in] Native type `HANDLE`.
/// @param numberOfPages [in,out] Native type `PULONG_PTR`.
/// @param userPfnArray [out] Native type `PULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtAllocateUserPhysicalPages` (0x814140).
/// @note Ref SSN 0x75 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAllocateUserPhysicalPages (0x814140).
using TFnNtAllocateUserPhysicalPages = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, ULongPtr* numberOfPages, ULongPtr* userPfnArray);
/// @brief Dynamically resolves `NtAllocateUserPhysicalPages` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAllocateUserPhysicalPages, NativeError> ResolveNtAllocateUserPhysicalPages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAllocateUserPhysicalPages>(s_cache, ModuleNames::NtDll, "NtAllocateUserPhysicalPages");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAllocateUserPhysicalPages(NtHandle processHandle, ULongPtr* numberOfPages, ULongPtr* userPfnArray) noexcept
{
    const auto fn = ResolveNtAllocateUserPhysicalPages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, numberOfPages, userPfnArray);
}

/// @brief Native NT system call `NtAllocateUserPhysicalPagesEx` (Build 10.0.26340.10032 ref SSN 0x76, stack args = 1).
/// @param sectionHandle [in] Native type `HANDLE`.
/// @param outputValue64 [out,optional] Native type `PULONG64`.
/// @param outPointer2 [out,optional] Native type `PVOID*`.
/// @param outputBuffer [out] Native type `ULONG64*`.
/// @param optionValue [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtAllocateUserPhysicalPagesEx` (0x814160).
/// @note Ref SSN 0x76 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 2/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAllocateUserPhysicalPagesEx (0x814160).
using TFnNtAllocateUserPhysicalPagesEx = NtStatus(CBNT_NTAPI*)(
    NtHandle sectionHandle,
    std::uint64_t* outputValue64,
    void** outPointer2,
    std::uint64_t* outputBuffer,
    std::uint32_t optionValue);
/// @brief Dynamically resolves `NtAllocateUserPhysicalPagesEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAllocateUserPhysicalPagesEx, NativeError> ResolveNtAllocateUserPhysicalPagesEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAllocateUserPhysicalPagesEx>(s_cache, ModuleNames::NtDll, "NtAllocateUserPhysicalPagesEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAllocateUserPhysicalPagesEx(
    NtHandle sectionHandle,
    std::uint64_t* outputValue64,
    void** outPointer2,
    std::uint64_t* outputBuffer,
    std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveNtAllocateUserPhysicalPagesEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, outputValue64, outPointer2, outputBuffer, optionValue);
}

/// @brief Native NT system call `NtAllocateVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x18, stack args = 2).
/// @param processHandle [in] Native type `HANDLE`.
/// @param baseAddress [in,out] Native type `PVOID*`.
/// @param zeroBits [in] Native type `ULONG_PTR`.
/// @param regionSize [in,out] Native type `PSIZE_T`.
/// @param allocationType [in] Native type `ULONG`.
/// @param pageProtection [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAllocateVirtualMemory` (0x8BC400).
/// @note Ref SSN 0x18 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAllocateVirtualMemory (0x8BC400).
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`, `kernelbase!DiscardVirtualMemory`, `kernelbase!SetThreadStackGuarantee`, `kernelbase!VirtualAlloc`, `kernelbase!VirtualAllocEx`, `kernelbase!VirtualAllocExNuma`
using TFnNtAllocateVirtualMemory = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    void** baseAddress,
    ULongPtr zeroBits,
    SizeT* regionSize,
    std::uint32_t allocationType,
    std::uint32_t pageProtection);
/// @brief Dynamically resolves `NtAllocateVirtualMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAllocateVirtualMemory, NativeError> ResolveNtAllocateVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAllocateVirtualMemory>(s_cache, ModuleNames::NtDll, "NtAllocateVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAllocateVirtualMemory(
    NtHandle processHandle,
    void** baseAddress,
    ULongPtr zeroBits,
    SizeT* regionSize,
    std::uint32_t allocationType,
    std::uint32_t pageProtection) noexcept
{
    const auto fn = ResolveNtAllocateVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, zeroBits, regionSize, allocationType, pageProtection);
}

/// @brief Native NT system call `NtAllocateVirtualMemoryEx` (Build 10.0.26340.10032 ref SSN 0x78, stack args = 3).
/// @param objectHandle [in] Native type `HANDLE`.
/// @param baseAddress [out] Native type `PVOID`.
/// @param size [out] Native type `PVOID*`.
/// @param allocationType [in] Native type `ULONG`.
/// @param pageProtection [in] Native type `ULONG`.
/// @param extendedParameters [out] Native type `PVOID`.
/// @param parameterCount [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtAllocateVirtualMemoryEx` (0x8625D0).
/// @note Ref SSN 0x78 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=3`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=3, SysWOW64 ret=28B, 1/7 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAllocateVirtualMemoryEx (0x8625D0).
/// @note Win32 callers: `kernelbase!VirtualAlloc2`
using TFnNtAllocateVirtualMemoryEx = NtStatus(CBNT_NTAPI*)(
    NtHandle objectHandle,
    void* baseAddress,
    void** size,
    std::uint32_t allocationType,
    std::uint32_t pageProtection,
    void* extendedParameters,
    std::uint32_t parameterCount);
/// @brief Dynamically resolves `NtAllocateVirtualMemoryEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAllocateVirtualMemoryEx, NativeError> ResolveNtAllocateVirtualMemoryEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAllocateVirtualMemoryEx>(s_cache, ModuleNames::NtDll, "NtAllocateVirtualMemoryEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAllocateVirtualMemoryEx(
    NtHandle objectHandle,
    void* baseAddress,
    void** size,
    std::uint32_t allocationType,
    std::uint32_t pageProtection,
    void* extendedParameters,
    std::uint32_t parameterCount) noexcept
{
    const auto fn = ResolveNtAllocateVirtualMemoryEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, baseAddress, size, allocationType, pageProtection, extendedParameters, parameterCount);
}

/// @brief Native NT system call `NtAreMappedFilesTheSame` (Build 10.0.26340.10032 ref SSN 0x90, stack args = 0).
/// @param file1MappedAsAnImage [in] Native type `PVOID`.
/// @param file2MappedAsFile [in] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_CONFLICTING_ADDRESSES, STATUS_INVALID_ADDRESS, STATUS_NOT_SAME_DEVICE, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAreMappedFilesTheSame` (0xA4CFA0).
/// @note Ref SSN 0x90 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAreMappedFilesTheSame (0xA4CFA0).
using TFnNtAreMappedFilesTheSame = NtStatus(CBNT_NTAPI*)(void* file1MappedAsAnImage, void* file2MappedAsFile);
/// @brief Dynamically resolves `NtAreMappedFilesTheSame` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAreMappedFilesTheSame, NativeError> ResolveNtAreMappedFilesTheSame() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAreMappedFilesTheSame>(s_cache, ModuleNames::NtDll, "NtAreMappedFilesTheSame");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAreMappedFilesTheSame(void* file1MappedAsAnImage, void* file2MappedAsFile) noexcept
{
    const auto fn = ResolveNtAreMappedFilesTheSame();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file1MappedAsAnImage, file2MappedAsFile);
}

/// @brief Native NT system call `NtCreatePartition` (Build 10.0.26340.10032 ref SSN 0xBD, stack args = 0).
/// @param partitionHandle [out] Native type `PHANDLE`.
/// @param outputValue64 [out,optional] Native type `PULONG64`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param objectAttributes2 [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreatePartition` (0x78FFF0).
/// @note Ref SSN 0xBD (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 3/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreatePartition (0x78FFF0).
using TFnNtCreatePartition = NtStatus(CBNT_NTAPI*)(
    NtHandle* partitionHandle,
    std::uint64_t* outputValue64,
    ObjectAttributes* objectAttributes,
    ObjectAttributes* objectAttributes2);
/// @brief Dynamically resolves `NtCreatePartition` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreatePartition, NativeError> ResolveNtCreatePartition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreatePartition>(s_cache, ModuleNames::NtDll, "NtCreatePartition");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreatePartition(
    NtHandle* partitionHandle,
    std::uint64_t* outputValue64,
    ObjectAttributes* objectAttributes,
    ObjectAttributes* objectAttributes2) noexcept
{
    const auto fn = ResolveNtCreatePartition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(partitionHandle, outputValue64, objectAttributes, objectAttributes2);
}

/// @brief Native NT system call `NtCreateSection` (Build 10.0.26340.10032 ref SSN 0x4A, stack args = 3).
/// @param sectionHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param maximumSize [in,optional] Native type `PLARGE_INTEGER`.
/// @param sectionPageProtection [in] Native type `ULONG`.
/// @param allocationAttributes [in] Native type `ULONG`.
/// @param fileHandle [in,optional] Native type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateSection` (0x8DDE20).
/// @note Ref SSN 0x4A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=3`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=3, SysWOW64 ret=28B, 7/7 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateSection (0x8DDE20).
/// @note Win32 callers: `kernel32!GetBinaryTypeW`, `kernelbase!CreateFileMappingNumaW`, `kernelbase!CreateFileMappingW`, `ntdll!RtlGetImageFileMachines`
using TFnNtCreateSection = NtStatus(CBNT_NTAPI*)(
    NtHandle* sectionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    LARGE_INTEGER* maximumSize,
    std::uint32_t sectionPageProtection,
    std::uint32_t allocationAttributes,
    NtHandle fileHandle);
/// @brief Dynamically resolves `NtCreateSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateSection, NativeError> ResolveNtCreateSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateSection>(s_cache, ModuleNames::NtDll, "NtCreateSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateSection(
    NtHandle* sectionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    LARGE_INTEGER* maximumSize,
    std::uint32_t sectionPageProtection,
    std::uint32_t allocationAttributes,
    NtHandle fileHandle) noexcept
{
    const auto fn = ResolveNtCreateSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, desiredAccess, objectAttributes, maximumSize, sectionPageProtection, allocationAttributes, fileHandle);
}

/// @brief Native NT system call `NtCreateSectionEx` (Build 10.0.26340.10032 ref SSN 0xC6, stack args = 5).
/// @param sectionHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param maximumSize [in] Native type `const void*`.
/// @param pageProtection [in] Native type `ULONG`.
/// @param allocationAttributes [in] Native type `ULONG`.
/// @param file [in] Native type `HANDLE`.
/// @param extendedParameters [out,optional] Native type `PVOID*`.
/// @param parameterCount [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateSectionEx` (0x806020).
/// @note Ref SSN 0xC6 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 4/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateSectionEx (0x806020).
/// @note Win32 callers: `kernelbase!CreateFileMapping2`
using TFnNtCreateSectionEx = NtStatus(CBNT_NTAPI*)(
    NtHandle* sectionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    const void* maximumSize,
    std::uint32_t pageProtection,
    std::uint32_t allocationAttributes,
    NtHandle file,
    void** extendedParameters,
    std::uint32_t parameterCount);
/// @brief Dynamically resolves `NtCreateSectionEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateSectionEx, NativeError> ResolveNtCreateSectionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateSectionEx>(s_cache, ModuleNames::NtDll, "NtCreateSectionEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateSectionEx(
    NtHandle* sectionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    const void* maximumSize,
    std::uint32_t pageProtection,
    std::uint32_t allocationAttributes,
    NtHandle file,
    void** extendedParameters,
    std::uint32_t parameterCount) noexcept
{
    const auto fn = ResolveNtCreateSectionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, desiredAccess, objectAttributes, maximumSize, pageProtection, allocationAttributes, file, extendedParameters, parameterCount);
}

/// @brief Native NT system call `NtExtendSection` (Build 10.0.26340.10032 ref SSN 0xEB, stack args = 0).
/// @param sectionHandle [in] Native type `HANDLE`.
/// @param outputFlag [out] Native type `PBOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtExtendSection` (0x8BFE00).
/// @note Ref SSN 0xEB (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 1/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtExtendSection (0x8BFE00).
using TFnNtExtendSection = NtStatus(CBNT_NTAPI*)(NtHandle sectionHandle, NtBoolean* outputFlag);
/// @brief Dynamically resolves `NtExtendSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtExtendSection, NativeError> ResolveNtExtendSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtExtendSection>(s_cache, ModuleNames::NtDll, "NtExtendSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtExtendSection(NtHandle sectionHandle, NtBoolean* outputFlag) noexcept
{
    const auto fn = ResolveNtExtendSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, outputFlag);
}

/// @brief Native NT system call `NtFlushInstructionCache` (Build 10.0.26340.10032 ref SSN 0xF1, stack args = 0).
/// @param processHandle [in] Native type `HANDLE`.
/// @param baseAddress [in,optional] Native type `PVOID`.
/// @param numberOfBytesToFlush [in] Native type `SIZE_T`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtFlushInstructionCache` (0xA92890) [ICF-folded with `xHalGetInterruptTranslator`].
/// @note Ref SSN 0xF1 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFlushInstructionCache (0xA92890) [ICF-folded with xHalGetInterruptTranslator].
using TFnNtFlushInstructionCache = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, void* baseAddress, SizeT numberOfBytesToFlush);
/// @brief Dynamically resolves `NtFlushInstructionCache` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlushInstructionCache, NativeError> ResolveNtFlushInstructionCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlushInstructionCache>(s_cache, ModuleNames::NtDll, "NtFlushInstructionCache");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlushInstructionCache(NtHandle processHandle, void* baseAddress, SizeT numberOfBytesToFlush) noexcept
{
    const auto fn = ResolveNtFlushInstructionCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, numberOfBytesToFlush);
}

/// @brief Native NT system call `NtFlushProcessWriteBuffers` (Build 10.0.26340.10032 ref SSN 0xF3, stack args = 0).
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtFlushProcessWriteBuffers` (0x330930).
/// @note Ref SSN 0xF3 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=0B, 0/0 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFlushProcessWriteBuffers (0x330930).
using TFnNtFlushProcessWriteBuffers = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtFlushProcessWriteBuffers` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlushProcessWriteBuffers, NativeError> ResolveNtFlushProcessWriteBuffers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlushProcessWriteBuffers>(s_cache, ModuleNames::NtDll, "NtFlushProcessWriteBuffers");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlushProcessWriteBuffers() noexcept
{
    const auto fn = ResolveNtFlushProcessWriteBuffers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Native NT system call `NtFlushVirtualMemory` (Build 10.0.26340.10032 ref SSN 0xF4, stack args = 0).
/// @param objectHandle [in] Native type `HANDLE`.
/// @param baseAddress [out,optional] Native type `PULONG64`.
/// @param size [in,out,optional] Native type `PSIZE_T`.
/// @param outputValue [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtFlushVirtualMemory` (0x9C3080).
/// @note Ref SSN 0xF4 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 3/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFlushVirtualMemory (0x9C3080).
/// @note Win32 callers: `kernelbase!FlushViewOfFile`
using TFnNtFlushVirtualMemory = NtStatus(CBNT_NTAPI*)(
    NtHandle objectHandle,
    std::uint64_t* baseAddress,
    SizeT* size,
    std::uint32_t* outputValue);
/// @brief Dynamically resolves `NtFlushVirtualMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlushVirtualMemory, NativeError> ResolveNtFlushVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlushVirtualMemory>(s_cache, ModuleNames::NtDll, "NtFlushVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlushVirtualMemory(
    NtHandle objectHandle,
    std::uint64_t* baseAddress,
    SizeT* size,
    std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveNtFlushVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, baseAddress, size, outputValue);
}

/// @brief Native NT system call `NtFlushWriteBuffer` (Build 10.0.26340.10032 ref SSN 0xF5, stack args = 0).
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtFlushWriteBuffer` (0xA92890) [ICF-folded with `xHalGetInterruptTranslator`].
/// @note Ref SSN 0xF5 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=0B, 0/0 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFlushWriteBuffer (0xA92890) [ICF-folded with xHalGetInterruptTranslator].
using TFnNtFlushWriteBuffer = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtFlushWriteBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlushWriteBuffer, NativeError> ResolveNtFlushWriteBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlushWriteBuffer>(s_cache, ModuleNames::NtDll, "NtFlushWriteBuffer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlushWriteBuffer() noexcept
{
    const auto fn = ResolveNtFlushWriteBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Native NT system call `NtFreeUserPhysicalPages` (Build 10.0.26340.10032 ref SSN 0xF6, stack args = 0).
/// @param sectionHandle [in] Native type `HANDLE`.
/// @param userBuffer [out,optional] Native type `PVOID*`.
/// @param source [in] Native type `const void*`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_1, STATUS_INVALID_PARAMETER_2, STATUS_PROCESS_IS_TERMINATING, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtFreeUserPhysicalPages` (0x814180).
/// @note Ref SSN 0xF6 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 1/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFreeUserPhysicalPages (0x814180).
using TFnNtFreeUserPhysicalPages = NtStatus(CBNT_NTAPI*)(NtHandle sectionHandle, void** userBuffer, const void* source);
/// @brief Dynamically resolves `NtFreeUserPhysicalPages` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFreeUserPhysicalPages, NativeError> ResolveNtFreeUserPhysicalPages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFreeUserPhysicalPages>(s_cache, ModuleNames::NtDll, "NtFreeUserPhysicalPages");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFreeUserPhysicalPages(NtHandle sectionHandle, void** userBuffer, const void* source) noexcept
{
    const auto fn = ResolveNtFreeUserPhysicalPages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, userBuffer, source);
}

/// @brief Native NT system call `NtFreeVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x1E, stack args = 0).
/// @param processHandle [in] Native type `HANDLE`.
/// @param baseAddress [in,out] Native type `PVOID*`.
/// @param regionSize [in,out] Native type `PSIZE_T`.
/// @param freeType [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtFreeVirtualMemory` (0x8B9980).
/// @note Ref SSN 0x1E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFreeVirtualMemory (0x8B9980).
/// @note Win32 callers: `kernel32!CreateToolhelp32Snapshot`, `kernelbase!VirtualFree`, `kernelbase!VirtualFreeEx`, `sspicli!LsaFreeReturnBuffer`
using TFnNtFreeVirtualMemory = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    void** baseAddress,
    SizeT* regionSize,
    std::uint32_t freeType);
/// @brief Dynamically resolves `NtFreeVirtualMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFreeVirtualMemory, NativeError> ResolveNtFreeVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFreeVirtualMemory>(s_cache, ModuleNames::NtDll, "NtFreeVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFreeVirtualMemory(
    NtHandle processHandle,
    void** baseAddress,
    SizeT* regionSize,
    std::uint32_t freeType) noexcept
{
    const auto fn = ResolveNtFreeVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, regionSize, freeType);
}

/// @brief Native NT system call `NtGetWriteWatch` (Build 10.0.26340.10032 ref SSN 0x104, stack args = 3).
/// @param processHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param source [in] Native type `const void*`.
/// @param source2 [in] Native type `const void*`.
/// @param destination [out,optional] Native type `PVOID`.
/// @param outputValue64 [out,optional] Native type `PULONG64`.
/// @param returnLength [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER_1, STATUS_INVALID_PARAMETER_2, STATUS_INVALID_PARAMETER_3, STATUS_INVALID_PARAMETER_4, STATUS_INVALID_PARAMETER_5).
/// @note Kernel stub: `ntoskrnl.exe!NtGetWriteWatch` (0x3C55D0).
/// @note Ref SSN 0x104 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=3`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=3, SysWOW64 ret=28B, 2/7 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtGetWriteWatch (0x3C55D0).
using TFnNtGetWriteWatch = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    std::uint32_t flags,
    const void* source,
    const void* source2,
    void* destination,
    std::uint64_t* outputValue64,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtGetWriteWatch` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGetWriteWatch, NativeError> ResolveNtGetWriteWatch() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGetWriteWatch>(s_cache, ModuleNames::NtDll, "NtGetWriteWatch");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGetWriteWatch(
    NtHandle processHandle,
    std::uint32_t flags,
    const void* source,
    const void* source2,
    void* destination,
    std::uint64_t* outputValue64,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtGetWriteWatch();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, flags, source, source2, destination, outputValue64, returnLength);
}

/// @brief Native NT system call `NtLockVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x117, stack args = 0).
/// @param objectHandle [in] Native type `HANDLE`.
/// @param address [out,optional] Native type `PVOID*`.
/// @param size [out] Native type `PSIZE_T`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_VIOLATION, STATUS_COMMITMENT_LIMIT, STATUS_INCOMPATIBLE_FILE_MAP, STATUS_INSUFFICIENT_RESOURCES, STATUS_SUCCESS, STATUS_WORKING_SET_QUOTA).
/// @note Kernel stub: `ntoskrnl.exe!NtLockVirtualMemory` (0x3C9CF0).
/// @note Ref SSN 0x117 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 2/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtLockVirtualMemory (0x3C9CF0).
/// @note Win32 callers: `kernelbase!VirtualLock`
using TFnNtLockVirtualMemory = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, void** address, SizeT* size, std::uint32_t flags);
/// @brief Dynamically resolves `NtLockVirtualMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtLockVirtualMemory, NativeError> ResolveNtLockVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtLockVirtualMemory>(s_cache, ModuleNames::NtDll, "NtLockVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtLockVirtualMemory(NtHandle objectHandle, void** address, SizeT* size, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtLockVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, address, size, flags);
}

/// @brief Native NT system call `NtManagePartition` (Build 10.0.26340.10032 ref SSN 0x11B, stack args = 1).
/// @param targetHandle [in] Native type `HANDLE`.
/// @param sourceHandle [in,optional] Native type `HANDLE`.
/// @param partitionInformationClass [in] Native type `PARTITION_INFORMATION_CLASS`.
/// @param partitionInformation [in,out] Native type `PVOID`.
/// @param partitionInformationLength [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_INVALID_PARAMETER, STATUS_INVALID_PARAMETER_2, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtManagePartition` (0x8FF650).
/// @note Ref SSN 0x11B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtManagePartition (0x8FF650).
/// @note Win32 callers: `kernelbase!OpenDedicatedMemoryPartition`, `kernelbase!QueryPartitionInformation`
using TFnNtManagePartition = NtStatus(CBNT_NTAPI*)(
    NtHandle targetHandle,
    NtHandle sourceHandle,
    PartitionInformationClass partitionInformationClass,
    void* partitionInformation,
    std::uint32_t partitionInformationLength);
/// @brief Dynamically resolves `NtManagePartition` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtManagePartition, NativeError> ResolveNtManagePartition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtManagePartition>(s_cache, ModuleNames::NtDll, "NtManagePartition");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtManagePartition(
    NtHandle targetHandle,
    NtHandle sourceHandle,
    PartitionInformationClass partitionInformationClass,
    void* partitionInformation,
    std::uint32_t partitionInformationLength) noexcept
{
    const auto fn = ResolveNtManagePartition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetHandle, sourceHandle, partitionInformationClass, partitionInformation, partitionInformationLength);
}

/// @brief Native NT system call `NtMapUserPhysicalPages` (Build 10.0.26340.10032 ref SSN 0x11E, stack args = 0).
/// @param virtualAddress [in] Native type `PVOID`.
/// @param numberOfPages [in] Native type `ULONG_PTR`.
/// @param pageArray [in,optional] Native type `PULONG_PTR`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER_1, STATUS_INVALID_PARAMETER_2, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtMapUserPhysicalPages` (0x8146B0).
/// @note Ref SSN 0x11E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 0/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtMapUserPhysicalPages (0x8146B0).
/// @note Win32 callers: `kernelbase!MapUserPhysicalPages`
using TFnNtMapUserPhysicalPages = NtStatus(CBNT_NTAPI*)(void* virtualAddress, ULongPtr numberOfPages, ULongPtr* pageArray);
/// @brief Dynamically resolves `NtMapUserPhysicalPages` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMapUserPhysicalPages, NativeError> ResolveNtMapUserPhysicalPages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMapUserPhysicalPages>(s_cache, ModuleNames::NtDll, "NtMapUserPhysicalPages");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMapUserPhysicalPages(void* virtualAddress, ULongPtr numberOfPages, ULongPtr* pageArray) noexcept
{
    const auto fn = ResolveNtMapUserPhysicalPages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(virtualAddress, numberOfPages, pageArray);
}

/// @brief Native NT system call `NtMapUserPhysicalPagesScatter` (Build 10.0.26340.10032 ref SSN 0x3, stack args = 0).
/// @param virtualAddresses [in] Native type `PVOID`.
/// @param numberOfPages [in,optional] Native type `ULONG_PTR`.
/// @param pageArray [in,optional] Native type `PULONG_PTR`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER_1, STATUS_INVALID_PARAMETER_2, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtMapUserPhysicalPagesScatter` (0x8149A0).
/// @note Ref SSN 0x3 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 0/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtMapUserPhysicalPagesScatter (0x8149A0).
/// @note Win32 callers: `kernel32!MapUserPhysicalPagesScatter`
using TFnNtMapUserPhysicalPagesScatter = NtStatus(CBNT_NTAPI*)(void* virtualAddresses, ULongPtr numberOfPages, ULongPtr* pageArray);
/// @brief Dynamically resolves `NtMapUserPhysicalPagesScatter` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMapUserPhysicalPagesScatter, NativeError> ResolveNtMapUserPhysicalPagesScatter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMapUserPhysicalPagesScatter>(s_cache, ModuleNames::NtDll, "NtMapUserPhysicalPagesScatter");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMapUserPhysicalPagesScatter(void* virtualAddresses, ULongPtr numberOfPages, ULongPtr* pageArray) noexcept
{
    const auto fn = ResolveNtMapUserPhysicalPagesScatter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(virtualAddresses, numberOfPages, pageArray);
}

/// @brief Native NT system call `NtMapViewOfSection` (Build 10.0.26340.10032 ref SSN 0x28, stack args = 6).
/// @param sectionHandle [in] Native type `HANDLE`.
/// @param processHandle [in] Native type `HANDLE`.
/// @param baseAddress [in,out] Native type `PVOID*`.
/// @param zeroBits [in] Native type `ULONG_PTR`.
/// @param commitSize [in] Native type `SIZE_T`.
/// @param sectionOffset [in,out,optional] Native type `PLARGE_INTEGER`.
/// @param viewSize [in,out] Native type `PSIZE_T`.
/// @param inheritDisposition [in] Native type `SECTION_INHERIT`.
/// @param allocationType [in] Native type `ULONG`.
/// @param win32Protect [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtMapViewOfSection` (0x85F430).
/// @note Ref SSN 0x28 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=6`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=6, SysWOW64 ret=40B, 10/10 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtMapViewOfSection (0x85F430).
/// @note Win32 callers: `kernel32!Heap32ListFirst`, `kernel32!Heap32ListNext`, `kernel32!Module32FirstW`, `kernel32!Module32NextW`, `kernel32!Process32FirstW`, `kernel32!Process32NextW`
using TFnNtMapViewOfSection = NtStatus(CBNT_NTAPI*)(
    NtHandle sectionHandle,
    NtHandle processHandle,
    void** baseAddress,
    ULongPtr zeroBits,
    SizeT commitSize,
    LARGE_INTEGER* sectionOffset,
    SizeT* viewSize,
    SectionInherit inheritDisposition,
    std::uint32_t allocationType,
    std::uint32_t win32Protect);
/// @brief Dynamically resolves `NtMapViewOfSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMapViewOfSection, NativeError> ResolveNtMapViewOfSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMapViewOfSection>(s_cache, ModuleNames::NtDll, "NtMapViewOfSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMapViewOfSection(
    NtHandle sectionHandle,
    NtHandle processHandle,
    void** baseAddress,
    ULongPtr zeroBits,
    SizeT commitSize,
    LARGE_INTEGER* sectionOffset,
    SizeT* viewSize,
    SectionInherit inheritDisposition,
    std::uint32_t allocationType,
    std::uint32_t win32Protect) noexcept
{
    const auto fn = ResolveNtMapViewOfSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, processHandle, baseAddress, zeroBits, commitSize, sectionOffset, viewSize, inheritDisposition, allocationType, win32Protect);
}

/// @brief Native NT system call `NtMapViewOfSectionEx` (Build 10.0.26340.10032 ref SSN 0x11F, stack args = 5).
/// @param sectionHandle [in] Native type `HANDLE`.
/// @param allocationType [in] Native type `ULONG`.
/// @param baseAddress [out,optional] Native type `PVOID*`.
/// @param offset [out] Native type `PLARGE_INTEGER`.
/// @param size [out] Native type `PSIZE_T`.
/// @param allocationType2 [in] Native type `ULONG`.
/// @param pageProtection [in] Native type `ULONG`.
/// @param extendedParameters [out] Native type `PVOID`.
/// @param parameterCount [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtMapViewOfSectionEx` (0x862550).
/// @note Ref SSN 0x11F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 2/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtMapViewOfSectionEx (0x862550).
/// @note Win32 callers: `kernelbase!MapViewOfFile3`, `ntdll!RtlGetImageFileMachines`
using TFnNtMapViewOfSectionEx = NtStatus(CBNT_NTAPI*)(
    NtHandle sectionHandle,
    std::uint32_t allocationType,
    void** baseAddress,
    LARGE_INTEGER* offset,
    SizeT* size,
    std::uint32_t allocationType2,
    std::uint32_t pageProtection,
    void* extendedParameters,
    std::uint32_t parameterCount);
/// @brief Dynamically resolves `NtMapViewOfSectionEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMapViewOfSectionEx, NativeError> ResolveNtMapViewOfSectionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMapViewOfSectionEx>(s_cache, ModuleNames::NtDll, "NtMapViewOfSectionEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMapViewOfSectionEx(
    NtHandle sectionHandle,
    std::uint32_t allocationType,
    void** baseAddress,
    LARGE_INTEGER* offset,
    SizeT* size,
    std::uint32_t allocationType2,
    std::uint32_t pageProtection,
    void* extendedParameters,
    std::uint32_t parameterCount) noexcept
{
    const auto fn = ResolveNtMapViewOfSectionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, allocationType, baseAddress, offset, size, allocationType2, pageProtection, extendedParameters, parameterCount);
}

/// @brief Native NT system call `NtOpenPartition` (Build 10.0.26340.10032 ref SSN 0x132, stack args = 0).
/// @param partitionHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenPartition` (0x790020).
/// @note Ref SSN 0x132 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenPartition (0x790020).
using TFnNtOpenPartition = NtStatus(CBNT_NTAPI*)(
    NtHandle* partitionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenPartition` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenPartition, NativeError> ResolveNtOpenPartition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenPartition>(s_cache, ModuleNames::NtDll, "NtOpenPartition");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenPartition(
    NtHandle* partitionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenPartition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(partitionHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtOpenSection` (Build 10.0.26340.10032 ref SSN 0x37, stack args = 0).
/// @param sectionHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenSection` (0x9EE640).
/// @note Ref SSN 0x37 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenSection (0x9EE640).
/// @note Win32 callers: `kernelbase!OpenFileMappingW`
using TFnNtOpenSection = NtStatus(CBNT_NTAPI*)(
    NtHandle* sectionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenSection, NativeError> ResolveNtOpenSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenSection>(s_cache, ModuleNames::NtDll, "NtOpenSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenSection(
    NtHandle* sectionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtProtectVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x50, stack args = 1).
/// @param processHandle [in] Native type `HANDLE`.
/// @param baseAddress [in,out] Native type `PVOID*`.
/// @param regionSize [in,out] Native type `PSIZE_T`.
/// @param newProtection [in] Native type `ULONG`.
/// @param oldProtection [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PAGE_PROTECTION, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtProtectVirtualMemory` (0x8BA810).
/// @note Ref SSN 0x50 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtProtectVirtualMemory (0x8BA810).
/// @note Win32 callers: `kernelbase!VirtualProtect`, `kernelbase!VirtualProtectEx`, `kernelbase!WriteProcessMemory`, `ntdll!RtlFreeHeap`
using TFnNtProtectVirtualMemory = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    void** baseAddress,
    SizeT* regionSize,
    std::uint32_t newProtection,
    std::uint32_t* oldProtection);
/// @brief Dynamically resolves `NtProtectVirtualMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtProtectVirtualMemory, NativeError> ResolveNtProtectVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtProtectVirtualMemory>(s_cache, ModuleNames::NtDll, "NtProtectVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtProtectVirtualMemory(
    NtHandle processHandle,
    void** baseAddress,
    SizeT* regionSize,
    std::uint32_t newProtection,
    std::uint32_t* oldProtection) noexcept
{
    const auto fn = ResolveNtProtectVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, regionSize, newProtection, oldProtection);
}

/// @brief Native NT system call `NtPssCaptureVaSpaceBulk` (Build 10.0.26340.10032 ref SSN 0x148, stack args = 1).
/// @param processHandle [in] Native type `HANDLE`.
/// @param baseAddress [in,optional] Native type `PVOID`.
/// @param bulkInformation [in,out] Native type `PVOID`.
/// @param bulkInformationLength [in] Native type `SIZE_T`.
/// @param returnLength [out,optional] Native type `PSIZE_T`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INFO_LENGTH_MISMATCH, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_ADDRESS, STATUS_INVALID_PARAMETER, STATUS_MORE_ENTRIES).
/// @note Kernel stub: `ntoskrnl.exe!NtPssCaptureVaSpaceBulk` (0x7DD520).
/// @note Ref SSN 0x148 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `manual_kernel_audit`: ntoskrnl!NtPssCaptureVaSpaceBulk (RVA 0x7DD520) calls ProbeForWrite(Address, Length, 8u), reads initial header flags (bits 0..1), and locks pages with IoWriteAccess to populate bulk VA records.
using TFnNtPssCaptureVaSpaceBulk = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    void* baseAddress,
    void* bulkInformation,
    SizeT bulkInformationLength,
    SizeT* returnLength);
/// @brief Dynamically resolves `NtPssCaptureVaSpaceBulk` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtPssCaptureVaSpaceBulk, NativeError> ResolveNtPssCaptureVaSpaceBulk() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtPssCaptureVaSpaceBulk>(s_cache, ModuleNames::NtDll, "NtPssCaptureVaSpaceBulk");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtPssCaptureVaSpaceBulk(
    NtHandle processHandle,
    void* baseAddress,
    void* bulkInformation,
    SizeT bulkInformationLength,
    SizeT* returnLength) noexcept
{
    const auto fn = ResolveNtPssCaptureVaSpaceBulk();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, bulkInformation, bulkInformationLength, returnLength);
}

/// @brief Native NT system call `NtQuerySection` (Build 10.0.26340.10032 ref SSN 0x51, stack args = 1).
/// @param sectionHandle [in] Native type `HANDLE`.
/// @param sectionInformationClass [in] Native type `SECTION_INFORMATION_CLASS`.
/// @param sectionInformation [out] Native type `PVOID`.
/// @param sectionInformationLength [in] Native type `SIZE_T`.
/// @param returnLength [out,optional] Native type `PSIZE_T`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQuerySection` (0x943F30).
/// @note Ref SSN 0x51 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQuerySection (0x943F30).
/// @note Win32 callers: `kernel32!GetBinaryTypeW`, `ntdll!RtlGetImageFileMachines`
using TFnNtQuerySection = NtStatus(CBNT_NTAPI*)(
    NtHandle sectionHandle,
    SectionInformationClass sectionInformationClass,
    void* sectionInformation,
    SizeT sectionInformationLength,
    SizeT* returnLength);
/// @brief Dynamically resolves `NtQuerySection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQuerySection, NativeError> ResolveNtQuerySection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQuerySection>(s_cache, ModuleNames::NtDll, "NtQuerySection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQuerySection(
    NtHandle sectionHandle,
    SectionInformationClass sectionInformationClass,
    void* sectionInformation,
    SizeT sectionInformationLength,
    SizeT* returnLength) noexcept
{
    const auto fn = ResolveNtQuerySection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, sectionInformationClass, sectionInformation, sectionInformationLength, returnLength);
}

/// @brief Native NT system call `NtQueryVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x23, stack args = 2).
/// @param processHandle [in] Native type `HANDLE`.
/// @param baseAddress [in,optional] Native type `PVOID`.
/// @param memoryInformationClass [in] Native type `MEMORY_INFORMATION_CLASS`.
/// @param memoryInformation [out] Native type `PVOID`.
/// @param memoryInformationLength [in] Native type `SIZE_T`.
/// @param returnLength [out,optional] Native type `PSIZE_T`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueryVirtualMemory` (0x9C6D70).
/// @note Ref SSN 0x23 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryVirtualMemory (0x9C6D70).
/// @note Win32 callers: `kernelbase!DiscardVirtualMemory`, `kernelbase!GetMappedFileNameW`, `kernelbase!K32QueryWorkingSet`, `kernelbase!K32QueryWorkingSetEx`, `kernelbase!QueryVirtualMemoryInformation`, `kernelbase!ReclaimVirtualMemory`
using TFnNtQueryVirtualMemory = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    void* baseAddress,
    MemoryInformationClass memoryInformationClass,
    void* memoryInformation,
    SizeT memoryInformationLength,
    SizeT* returnLength);
/// @brief Dynamically resolves `NtQueryVirtualMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryVirtualMemory, NativeError> ResolveNtQueryVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryVirtualMemory>(s_cache, ModuleNames::NtDll, "NtQueryVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryVirtualMemory(
    NtHandle processHandle,
    void* baseAddress,
    MemoryInformationClass memoryInformationClass,
    void* memoryInformation,
    SizeT memoryInformationLength,
    SizeT* returnLength) noexcept
{
    const auto fn = ResolveNtQueryVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, memoryInformationClass, memoryInformation, memoryInformationLength, returnLength);
}

/// @brief Native NT system call `NtReadVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x3F, stack args = 1).
/// @param processHandle [in] Native type `HANDLE`.
/// @param baseAddress [in,optional] Native type `PVOID`.
/// @param buffer [out] Native type `PVOID`.
/// @param numberOfBytes [in] Native type `SIZE_T`.
/// @param numberOfBytesTransferred [out,optional] Native type `PSIZE_T`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtReadVirtualMemory` (0x9B5CC0).
/// @note Ref SSN 0x3F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReadVirtualMemory (0x9B5CC0).
/// @note Win32 callers: `kernelbase!GetModuleBaseNameW`, `kernelbase!GetModuleFileNameExW`, `kernelbase!GetModuleInformation`, `kernelbase!ReadProcessMemory`
using TFnNtReadVirtualMemory = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    void* baseAddress,
    void* buffer,
    SizeT numberOfBytes,
    SizeT* numberOfBytesTransferred);
/// @brief Dynamically resolves `NtReadVirtualMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReadVirtualMemory, NativeError> ResolveNtReadVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReadVirtualMemory>(s_cache, ModuleNames::NtDll, "NtReadVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReadVirtualMemory(
    NtHandle processHandle,
    void* baseAddress,
    void* buffer,
    SizeT numberOfBytes,
    SizeT* numberOfBytesTransferred) noexcept
{
    const auto fn = ResolveNtReadVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, buffer, numberOfBytes, numberOfBytesTransferred);
}

/// @brief Native NT system call `NtReadVirtualMemoryEx` (Build 10.0.26340.10032 ref SSN 0x178, stack args = 2).
/// @param processHandle [in] Native type `HANDLE`.
/// @param baseAddress [in,optional] Native type `PVOID`.
/// @param buffer [out] Native type `PVOID`.
/// @param numberOfBytesToRead [in] Native type `SIZE_T`.
/// @param numberOfBytesRead [out,optional] Native type `PSIZE_T`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtReadVirtualMemoryEx` (0x46A6A0).
/// @note Ref SSN 0x178 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReadVirtualMemoryEx (0x46A6A0).
using TFnNtReadVirtualMemoryEx = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    void* baseAddress,
    void* buffer,
    SizeT numberOfBytesToRead,
    SizeT* numberOfBytesRead,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtReadVirtualMemoryEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReadVirtualMemoryEx, NativeError> ResolveNtReadVirtualMemoryEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReadVirtualMemoryEx>(s_cache, ModuleNames::NtDll, "NtReadVirtualMemoryEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReadVirtualMemoryEx(
    NtHandle processHandle,
    void* baseAddress,
    void* buffer,
    SizeT numberOfBytesToRead,
    SizeT* numberOfBytesRead,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtReadVirtualMemoryEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, buffer, numberOfBytesToRead, numberOfBytesRead, flags);
}

/// @brief Native NT system call `NtResetWriteWatch` (Build 10.0.26340.10032 ref SSN 0x189, stack args = 0).
/// @param processHandle [in] Native type `HANDLE`.
/// @param baseAddress [in] Native type `PVOID`.
/// @param regionSize [in] Native type `SIZE_T`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_1, STATUS_INVALID_PARAMETER_2, STATUS_INVALID_PARAMETER_3, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtResetWriteWatch` (0xA39200).
/// @note Ref SSN 0x189 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtResetWriteWatch (0xA39200).
/// @note Win32 callers: `kernelbase!ResetWriteWatch`
using TFnNtResetWriteWatch = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, void* baseAddress, SizeT regionSize);
/// @brief Dynamically resolves `NtResetWriteWatch` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtResetWriteWatch, NativeError> ResolveNtResetWriteWatch() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtResetWriteWatch>(s_cache, ModuleNames::NtDll, "NtResetWriteWatch");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtResetWriteWatch(NtHandle processHandle, void* baseAddress, SizeT regionSize) noexcept
{
    const auto fn = ResolveNtResetWriteWatch();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, regionSize);
}

/// @brief Native NT system call `NtSetInformationVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x1B1, stack args = 2).
/// @param processHandle [in] Native type `HANDLE`.
/// @param vmInformationClass [in] Native type `VIRTUAL_MEMORY_INFORMATION_CLASS`.
/// @param numberOfEntries [in] Native type `ULONG_PTR`.
/// @param virtualAddresses [in] Native type `PVOID`.
/// @param vmInformation [in,optional] Native type `PVOID`.
/// @param vmInformationLength [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_INVALID_PARAMETER_1, STATUS_INVALID_PARAMETER_2, STATUS_INVALID_PARAMETER_3, STATUS_INVALID_PARAMETER_4).
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationVirtualMemory` (0x9E91E0).
/// @note Ref SSN 0x1B1 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetInformationVirtualMemory (0x9E91E0).
/// @note Win32 callers: `kernelbase!DiscardVirtualMemory`, `kernelbase!PrefetchVirtualMemory`, `kernelbase!SetProcessValidCallTargets`
using TFnNtSetInformationVirtualMemory = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    VirtualMemoryInformationClass vmInformationClass,
    ULongPtr numberOfEntries,
    void* virtualAddresses,
    void* vmInformation,
    std::uint32_t vmInformationLength);
/// @brief Dynamically resolves `NtSetInformationVirtualMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationVirtualMemory, NativeError> ResolveNtSetInformationVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationVirtualMemory>(s_cache, ModuleNames::NtDll, "NtSetInformationVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationVirtualMemory(
    NtHandle processHandle,
    VirtualMemoryInformationClass vmInformationClass,
    ULongPtr numberOfEntries,
    void* virtualAddresses,
    void* vmInformation,
    std::uint32_t vmInformationLength) noexcept
{
    const auto fn = ResolveNtSetInformationVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, vmInformationClass, numberOfEntries, virtualAddresses, vmInformation, vmInformationLength);
}

/// @brief Native NT system call `NtUnlockVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x1DF, stack args = 0).
/// @param objectHandle [in] Native type `HANDLE`.
/// @param address [out,optional] Native type `PVOID*`.
/// @param size [out] Native type `PSIZE_T`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_NOT_LOCKED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtUnlockVirtualMemory` (0x4EAFF0).
/// @note Ref SSN 0x1DF (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 2/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtUnlockVirtualMemory (0x4EAFF0).
/// @note Win32 callers: `kernelbase!DiscardVirtualMemory`, `kernelbase!VirtualUnlock`, `kernelbase!VirtualUnlockEx`
using TFnNtUnlockVirtualMemory = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, void** address, SizeT* size, std::uint32_t flags);
/// @brief Dynamically resolves `NtUnlockVirtualMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUnlockVirtualMemory, NativeError> ResolveNtUnlockVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUnlockVirtualMemory>(s_cache, ModuleNames::NtDll, "NtUnlockVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtUnlockVirtualMemory(NtHandle objectHandle, void** address, SizeT* size, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUnlockVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, address, size, flags);
}

/// @brief Native NT system call `NtUnmapViewOfSection` (Build 10.0.26340.10032 ref SSN 0x2A, stack args = 0).
/// @param processHandle [in] Native type `HANDLE`.
/// @param baseAddress [in,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_NOT_MAPPED_VIEW, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtUnmapViewOfSection` (0x9B51F0).
/// @note Ref SSN 0x2A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtUnmapViewOfSection (0x9B51F0).
/// @note Win32 callers: `kernel32!CreateToolhelp32Snapshot`, `kernel32!Heap32ListFirst`, `kernel32!Heap32ListNext`, `kernel32!Module32FirstW`, `kernel32!Module32NextW`, `kernel32!Process32FirstW`
using TFnNtUnmapViewOfSection = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, void* baseAddress);
/// @brief Dynamically resolves `NtUnmapViewOfSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUnmapViewOfSection, NativeError> ResolveNtUnmapViewOfSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUnmapViewOfSection>(s_cache, ModuleNames::NtDll, "NtUnmapViewOfSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtUnmapViewOfSection(NtHandle processHandle, void* baseAddress) noexcept
{
    const auto fn = ResolveNtUnmapViewOfSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress);
}

/// @brief Native NT system call `NtUnmapViewOfSectionEx` (Build 10.0.26340.10032 ref SSN 0x1E0, stack args = 0).
/// @param sectionHandle [in] Native type `HANDLE`.
/// @param baseAddress [in] Native type `PVOID`.
/// @param unmapFlags [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_3, STATUS_NOT_MAPPED_VIEW, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtUnmapViewOfSectionEx` (0x9B52A0).
/// @note Ref SSN 0x1E0 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 0/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtUnmapViewOfSectionEx (0x9B52A0).
/// @note Win32 callers: `kernelbase!UnmapViewOfFile`, `kernelbase!UnmapViewOfFile2`, `kernelbase!UnmapViewOfFileEx`, `ntdll!RtlGetImageFileMachines`
using TFnNtUnmapViewOfSectionEx = NtStatus(CBNT_NTAPI*)(NtHandle sectionHandle, void* baseAddress, std::uint32_t unmapFlags);
/// @brief Dynamically resolves `NtUnmapViewOfSectionEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUnmapViewOfSectionEx, NativeError> ResolveNtUnmapViewOfSectionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUnmapViewOfSectionEx>(s_cache, ModuleNames::NtDll, "NtUnmapViewOfSectionEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtUnmapViewOfSectionEx(NtHandle sectionHandle, void* baseAddress, std::uint32_t unmapFlags) noexcept
{
    const auto fn = ResolveNtUnmapViewOfSectionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, baseAddress, unmapFlags);
}

/// @brief Native NT system call `NtWriteVirtualMemory` (Build 10.0.26340.10032 ref SSN 0x3A, stack args = 1).
/// @param processHandle [in] Native type `HANDLE`.
/// @param baseAddress [in,optional] Native type `PVOID`.
/// @param buffer [in] Native type `PVOID`.
/// @param numberOfBytes [in] Native type `SIZE_T`.
/// @param numberOfBytesTransferred [out,optional] Native type `PSIZE_T`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtWriteVirtualMemory` (0x9B5C90).
/// @note Ref SSN 0x3A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtWriteVirtualMemory (0x9B5C90).
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`, `kernelbase!WriteProcessMemory`
using TFnNtWriteVirtualMemory = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    void* baseAddress,
    void* buffer,
    SizeT numberOfBytes,
    SizeT* numberOfBytesTransferred);
/// @brief Dynamically resolves `NtWriteVirtualMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtWriteVirtualMemory, NativeError> ResolveNtWriteVirtualMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtWriteVirtualMemory>(s_cache, ModuleNames::NtDll, "NtWriteVirtualMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtWriteVirtualMemory(
    NtHandle processHandle,
    void* baseAddress,
    void* buffer,
    SizeT numberOfBytes,
    SizeT* numberOfBytesTransferred) noexcept
{
    const auto fn = ResolveNtWriteVirtualMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, buffer, numberOfBytes, numberOfBytesTransferred);
}

} // namespace CbNt::Native
