#pragma once

/// @file NtObject.h
/// @brief Kernel object handles, directories, symbolic links, and namespaces.
/// @note Contains 19 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtAllocateReserveObject` (Build 10.0.26340.10032 ref SSN 0x74, stack args = 0).
/// @param memoryReserveHandle [out] Native type `PHANDLE`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param type [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAllocateReserveObject` (0xA5C310).
/// @note Ref SSN 0x74 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAllocateReserveObject (0xA5C310).
using TFnNtAllocateReserveObject = NtStatus(CBNT_NTAPI*)(
    NtHandle* memoryReserveHandle,
    ObjectAttributes* objectAttributes,
    std::uint32_t type);
/// @brief Dynamically resolves `NtAllocateReserveObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAllocateReserveObject, NativeError> ResolveNtAllocateReserveObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAllocateReserveObject>(s_cache, ModuleNames::NtDll, "NtAllocateReserveObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAllocateReserveObject(
    NtHandle* memoryReserveHandle,
    ObjectAttributes* objectAttributes,
    std::uint32_t type) noexcept
{
    const auto fn = ResolveNtAllocateReserveObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(memoryReserveHandle, objectAttributes, type);
}

/// @brief Native NT system call `NtClose` (Build 10.0.26340.10032 ref SSN 0xF, stack args = 0).
/// @param handle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_HANDLE, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtClose` (0x85C9D0).
/// @note Ref SSN 0xF (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=0, SysWOW64 ret=4B, ntoskrnl!NtClose (0x85C9D0).
/// @note Win32 callers: `bcrypt!BCryptGetFipsAlgorithmMode`, `credui!SspiGetCredUIContext`, `cryptsp!CryptSetProviderExA`, `kernel32!CreateToolhelp32Snapshot`, `kernel32!GetBinaryTypeW`, `kernel32!GetUserGeoID`
using TFnNtClose = NtStatus(CBNT_NTAPI*)(NtHandle handle);
/// @brief Dynamically resolves `NtClose` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtClose, NativeError> ResolveNtClose() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtClose>(s_cache, ModuleNames::NtDll, "NtClose");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtClose(NtHandle handle) noexcept
{
    const auto fn = ResolveNtClose();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle);
}

/// @brief Native NT system call `NtCompareObjects` (Build 10.0.26340.10032 ref SSN 0x9F, stack args = 0).
/// @param firstObjectHandle [in] Native type `HANDLE`.
/// @param secondObjectHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCompareObjects` (0xA2B160).
/// @note Ref SSN 0x9F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCompareObjects (0xA2B160).
/// @note Win32 callers: `kernelbase!CompareObjectHandles`, `kernelbase!SetPriorityClass`
using TFnNtCompareObjects = NtStatus(CBNT_NTAPI*)(NtHandle firstObjectHandle, NtHandle secondObjectHandle);
/// @brief Dynamically resolves `NtCompareObjects` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCompareObjects, NativeError> ResolveNtCompareObjects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCompareObjects>(s_cache, ModuleNames::NtDll, "NtCompareObjects");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCompareObjects(NtHandle firstObjectHandle, NtHandle secondObjectHandle) noexcept
{
    const auto fn = ResolveNtCompareObjects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(firstObjectHandle, secondObjectHandle);
}

/// @brief Native NT system call `NtCreateDirectoryObject` (Build 10.0.26340.10032 ref SSN 0xAC, stack args = 0).
/// @param directoryHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateDirectoryObject` (0xA44270).
/// @note Ref SSN 0xAC (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateDirectoryObject (0xA44270).
using TFnNtCreateDirectoryObject = NtStatus(CBNT_NTAPI*)(
    NtHandle* directoryHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtCreateDirectoryObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateDirectoryObject, NativeError> ResolveNtCreateDirectoryObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateDirectoryObject>(s_cache, ModuleNames::NtDll, "NtCreateDirectoryObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateDirectoryObject(
    NtHandle* directoryHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtCreateDirectoryObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(directoryHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtCreateDirectoryObjectEx` (Build 10.0.26340.10032 ref SSN 0xAD, stack args = 1).
/// @param directoryObjectHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param directoryHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateDirectoryObjectEx` (0xA44290).
/// @note Ref SSN 0xAD (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 3/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateDirectoryObjectEx (0xA44290).
using TFnNtCreateDirectoryObjectEx = NtStatus(CBNT_NTAPI*)(
    NtHandle* directoryObjectHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle directoryHandle,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtCreateDirectoryObjectEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateDirectoryObjectEx, NativeError> ResolveNtCreateDirectoryObjectEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateDirectoryObjectEx>(s_cache, ModuleNames::NtDll, "NtCreateDirectoryObjectEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateDirectoryObjectEx(
    NtHandle* directoryObjectHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle directoryHandle,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtCreateDirectoryObjectEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(directoryObjectHandle, desiredAccess, objectAttributes, directoryHandle, flags);
}

/// @brief Native NT system call `NtCreatePrivateNamespace` (Build 10.0.26340.10032 ref SSN 0xBF, stack args = 0).
/// @param privateNamespaceHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param boundaryDescriptor [in] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_OBJECT_NAME_INVALID, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreatePrivateNamespace` (0xA676F0).
/// @note Ref SSN 0xBF (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 3/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreatePrivateNamespace (0xA676F0).
/// @note Win32 callers: `kernelbase!CreatePrivateNamespaceW`
using TFnNtCreatePrivateNamespace = NtStatus(CBNT_NTAPI*)(
    NtHandle* privateNamespaceHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    void* boundaryDescriptor);
/// @brief Dynamically resolves `NtCreatePrivateNamespace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreatePrivateNamespace, NativeError> ResolveNtCreatePrivateNamespace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreatePrivateNamespace>(s_cache, ModuleNames::NtDll, "NtCreatePrivateNamespace");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreatePrivateNamespace(
    NtHandle* privateNamespaceHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    void* boundaryDescriptor) noexcept
{
    const auto fn = ResolveNtCreatePrivateNamespace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(privateNamespaceHandle, desiredAccess, objectAttributes, boundaryDescriptor);
}

/// @brief Native NT system call `NtCreateSymbolicLinkObject` (Build 10.0.26340.10032 ref SSN 0xC8, stack args = 0).
/// @param linkHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @param linkTarget [in] Native type `PUNICODE_STRING`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateSymbolicLinkObject` (0xA25E10).
/// @note Ref SSN 0xC8 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateSymbolicLinkObject (0xA25E10).
using TFnNtCreateSymbolicLinkObject = NtStatus(CBNT_NTAPI*)(
    NtHandle* linkHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    UnicodeString* linkTarget);
/// @brief Dynamically resolves `NtCreateSymbolicLinkObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateSymbolicLinkObject, NativeError> ResolveNtCreateSymbolicLinkObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateSymbolicLinkObject>(s_cache, ModuleNames::NtDll, "NtCreateSymbolicLinkObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateSymbolicLinkObject(
    NtHandle* linkHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    UnicodeString* linkTarget) noexcept
{
    const auto fn = ResolveNtCreateSymbolicLinkObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(linkHandle, desiredAccess, objectAttributes, linkTarget);
}

/// @brief Native NT system call `NtDeletePrivateNamespace` (Build 10.0.26340.10032 ref SSN 0xDE, stack args = 0).
/// @param directoryHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_HANDLE, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtDeletePrivateNamespace` (0x7079D0).
/// @note Ref SSN 0xDE (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDeletePrivateNamespace (0x7079D0).
/// @note Win32 callers: `kernelbase!ClosePrivateNamespace`, `kernelbase!CreatePrivateNamespaceW`
using TFnNtDeletePrivateNamespace = NtStatus(CBNT_NTAPI*)(NtHandle directoryHandle);
/// @brief Dynamically resolves `NtDeletePrivateNamespace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDeletePrivateNamespace, NativeError> ResolveNtDeletePrivateNamespace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDeletePrivateNamespace>(s_cache, ModuleNames::NtDll, "NtDeletePrivateNamespace");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDeletePrivateNamespace(NtHandle directoryHandle) noexcept
{
    const auto fn = ResolveNtDeletePrivateNamespace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(directoryHandle);
}

/// @brief Native NT system call `NtDuplicateObject` (Build 10.0.26340.10032 ref SSN 0x3C, stack args = 3).
/// @param sourceProcessHandle [in] Native type `HANDLE`.
/// @param sourceHandle [in] Native type `HANDLE`.
/// @param targetProcessHandle [in,optional] Native type `HANDLE`.
/// @param targetHandle [out,optional] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param handleAttributes [in] Native type `ULONG`.
/// @param options [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtDuplicateObject` (0x9CA2D0).
/// @note Ref SSN 0x3C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=3`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=3, SysWOW64 ret=28B, 7/7 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDuplicateObject (0x9CA2D0).
/// @note Win32 callers: `kernelbase!CreateRemoteThreadEx`, `kernelbase!DuplicateHandle`, `kernelbase!ReplaceFileExInternal`
using TFnNtDuplicateObject = NtStatus(CBNT_NTAPI*)(
    NtHandle sourceProcessHandle,
    NtHandle sourceHandle,
    NtHandle targetProcessHandle,
    NtHandle* targetHandle,
    AccessMask desiredAccess,
    std::uint32_t handleAttributes,
    std::uint32_t options);
/// @brief Dynamically resolves `NtDuplicateObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDuplicateObject, NativeError> ResolveNtDuplicateObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDuplicateObject>(s_cache, ModuleNames::NtDll, "NtDuplicateObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDuplicateObject(
    NtHandle sourceProcessHandle,
    NtHandle sourceHandle,
    NtHandle targetProcessHandle,
    NtHandle* targetHandle,
    AccessMask desiredAccess,
    std::uint32_t handleAttributes,
    std::uint32_t options) noexcept
{
    const auto fn = ResolveNtDuplicateObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceProcessHandle, sourceHandle, targetProcessHandle, targetHandle, desiredAccess, handleAttributes, options);
}

/// @brief Native NT system call `NtMakePermanentObject` (Build 10.0.26340.10032 ref SSN 0x118, stack args = 0).
/// @param permanentObjectHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtMakePermanentObject` (0xA92550).
/// @note Ref SSN 0x118 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtMakePermanentObject (0xA92550).
using TFnNtMakePermanentObject = NtStatus(CBNT_NTAPI*)(NtHandle permanentObjectHandle);
/// @brief Dynamically resolves `NtMakePermanentObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMakePermanentObject, NativeError> ResolveNtMakePermanentObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMakePermanentObject>(s_cache, ModuleNames::NtDll, "NtMakePermanentObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMakePermanentObject(NtHandle permanentObjectHandle) noexcept
{
    const auto fn = ResolveNtMakePermanentObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(permanentObjectHandle);
}

/// @brief Native NT system call `NtMakeTemporaryObject` (Build 10.0.26340.10032 ref SSN 0x119, stack args = 0).
/// @param temporaryObjectHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtMakeTemporaryObject` (0xA79440).
/// @note Ref SSN 0x119 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtMakeTemporaryObject (0xA79440).
using TFnNtMakeTemporaryObject = NtStatus(CBNT_NTAPI*)(NtHandle temporaryObjectHandle);
/// @brief Dynamically resolves `NtMakeTemporaryObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMakeTemporaryObject, NativeError> ResolveNtMakeTemporaryObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMakeTemporaryObject>(s_cache, ModuleNames::NtDll, "NtMakeTemporaryObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMakeTemporaryObject(NtHandle temporaryObjectHandle) noexcept
{
    const auto fn = ResolveNtMakeTemporaryObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(temporaryObjectHandle);
}

/// @brief Native NT system call `NtOpenDirectoryObject` (Build 10.0.26340.10032 ref SSN 0x58, stack args = 0).
/// @param directoryHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenDirectoryObject` (0x9E8EE0).
/// @note Ref SSN 0x58 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenDirectoryObject (0x9E8EE0).
/// @note Win32 callers: `kernelbase!QueryDosDeviceW`
using TFnNtOpenDirectoryObject = NtStatus(CBNT_NTAPI*)(
    NtHandle* directoryHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenDirectoryObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenDirectoryObject, NativeError> ResolveNtOpenDirectoryObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenDirectoryObject>(s_cache, ModuleNames::NtDll, "NtOpenDirectoryObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenDirectoryObject(
    NtHandle* directoryHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenDirectoryObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(directoryHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtOpenPrivateNamespace` (Build 10.0.26340.10032 ref SSN 0x133, stack args = 0).
/// @param privateNamespaceHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param boundaryDescriptor [in] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_OBJECT_PATH_NOT_FOUND, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenPrivateNamespace` (0xA1FD20).
/// @note Ref SSN 0x133 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 3/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenPrivateNamespace (0xA1FD20).
/// @note Win32 callers: `kernelbase!OpenPrivateNamespaceW`
using TFnNtOpenPrivateNamespace = NtStatus(CBNT_NTAPI*)(
    NtHandle* privateNamespaceHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    void* boundaryDescriptor);
/// @brief Dynamically resolves `NtOpenPrivateNamespace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenPrivateNamespace, NativeError> ResolveNtOpenPrivateNamespace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenPrivateNamespace>(s_cache, ModuleNames::NtDll, "NtOpenPrivateNamespace");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenPrivateNamespace(
    NtHandle* privateNamespaceHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    void* boundaryDescriptor) noexcept
{
    const auto fn = ResolveNtOpenPrivateNamespace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(privateNamespaceHandle, desiredAccess, objectAttributes, boundaryDescriptor);
}

/// @brief Native NT system call `NtOpenSymbolicLinkObject` (Build 10.0.26340.10032 ref SSN 0x139, stack args = 0).
/// @param linkHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenSymbolicLinkObject` (0x9D8490).
/// @note Ref SSN 0x139 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenSymbolicLinkObject (0x9D8490).
/// @note Win32 callers: `kernelbase!GetDriveTypeW`, `kernelbase!GetVolumeInformationW`, `kernelbase!QueryDosDeviceW`
using TFnNtOpenSymbolicLinkObject = NtStatus(CBNT_NTAPI*)(
    NtHandle* linkHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenSymbolicLinkObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenSymbolicLinkObject, NativeError> ResolveNtOpenSymbolicLinkObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenSymbolicLinkObject>(s_cache, ModuleNames::NtDll, "NtOpenSymbolicLinkObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenSymbolicLinkObject(
    NtHandle* linkHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenSymbolicLinkObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(linkHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtQueryDirectoryObject` (Build 10.0.26340.10032 ref SSN 0x14F, stack args = 3).
/// @param directoryHandle [in] Native type `HANDLE`.
/// @param deviceName [out,optional] Native type `PWSTR`.
/// @param length [in] Native type `ULONG`.
/// @param returnSingleEntry [in] Native type `BOOLEAN`.
/// @param restartScan [in] Native type `BOOLEAN`.
/// @param context [in,out] Native type `PULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_MORE_ENTRIES, STATUS_NO_MORE_ENTRIES, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryDirectoryObject` (0x9AF2F0).
/// @note Ref SSN 0x14F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=3`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=3, SysWOW64 ret=28B, 7/7 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryDirectoryObject (0x9AF2F0).
/// @note Win32 callers: `kernelbase!QueryDosDeviceW`
using TFnNtQueryDirectoryObject = NtStatus(CBNT_NTAPI*)(
    NtHandle directoryHandle,
    wchar_t* deviceName,
    std::uint32_t length,
    NtBoolean returnSingleEntry,
    NtBoolean restartScan,
    std::uint32_t* context,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryDirectoryObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryDirectoryObject, NativeError> ResolveNtQueryDirectoryObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryDirectoryObject>(s_cache, ModuleNames::NtDll, "NtQueryDirectoryObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryDirectoryObject(
    NtHandle directoryHandle,
    wchar_t* deviceName,
    std::uint32_t length,
    NtBoolean returnSingleEntry,
    NtBoolean restartScan,
    std::uint32_t* context,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryDirectoryObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(directoryHandle, deviceName, length, returnSingleEntry, restartScan, context, returnLength);
}

/// @brief Native NT system call `NtQueryObject` (Build 10.0.26340.10032 ref SSN 0x10, stack args = 1).
/// @param handle [in,optional] Native type `HANDLE`.
/// @param objectInformationClass [in] Native type `OBJECT_INFORMATION_CLASS`.
/// @param objectInformation [out] Native type `PVOID`.
/// @param objectInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryObject` (0x991CA0).
/// @note Ref SSN 0x10 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=1, SysWOW64 ret=20B, ntoskrnl!NtQueryObject (0x991CA0).
/// @note Win32 callers: `fwpuclnt!FwpmGetAppIdFromFileName0`, `kernelbase!GetFinalPathNameByHandleW`, `kernelbase!GetHandleInformation`, `kernelbase!SetHandleInformation`
using TFnNtQueryObject = NtStatus(CBNT_NTAPI*)(
    NtHandle handle,
    ObjectInformationClass objectInformationClass,
    void* objectInformation,
    std::uint32_t objectInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryObject, NativeError> ResolveNtQueryObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryObject>(s_cache, ModuleNames::NtDll, "NtQueryObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryObject(
    NtHandle handle,
    ObjectInformationClass objectInformationClass,
    void* objectInformation,
    std::uint32_t objectInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, objectInformationClass, objectInformation, objectInformationLength, returnLength);
}

/// @brief Native NT system call `NtQuerySymbolicLinkObject` (Build 10.0.26340.10032 ref SSN 0x16C, stack args = 0).
/// @param linkHandle [in] Native type `HANDLE`.
/// @param linkTarget [in,out] Native type `PUNICODE_STRING`.
/// @param returnedLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQuerySymbolicLinkObject` (0x9DED60).
/// @note Ref SSN 0x16C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQuerySymbolicLinkObject (0x9DED60).
/// @note Win32 callers: `kernelbase!GetDriveTypeW`, `kernelbase!GetVolumeInformationW`, `kernelbase!QueryDosDeviceW`
using TFnNtQuerySymbolicLinkObject = NtStatus(CBNT_NTAPI*)(
    NtHandle linkHandle,
    UnicodeString* linkTarget,
    std::uint32_t* returnedLength);
/// @brief Dynamically resolves `NtQuerySymbolicLinkObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQuerySymbolicLinkObject, NativeError> ResolveNtQuerySymbolicLinkObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQuerySymbolicLinkObject>(s_cache, ModuleNames::NtDll, "NtQuerySymbolicLinkObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQuerySymbolicLinkObject(
    NtHandle linkHandle,
    UnicodeString* linkTarget,
    std::uint32_t* returnedLength) noexcept
{
    const auto fn = ResolveNtQuerySymbolicLinkObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(linkHandle, linkTarget, returnedLength);
}

/// @brief Native NT system call `NtSetInformationObject` (Build 10.0.26340.10032 ref SSN 0x5C, stack args = 0).
/// @param directoryHandle [in] Native type `HANDLE`.
/// @param objectInformationClass [in] Native type `OBJECT_INFORMATION_CLASS`.
/// @param objectInformation [in] Native type `PVOID`.
/// @param objectInformationLength [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_INVALID_SESSION, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationObject` (0x9F0080).
/// @note Ref SSN 0x5C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetInformationObject (0x9F0080).
/// @note Win32 callers: `kernelbase!SetHandleInformation`
using TFnNtSetInformationObject = NtStatus(CBNT_NTAPI*)(
    NtHandle directoryHandle,
    ObjectInformationClass objectInformationClass,
    void* objectInformation,
    std::uint32_t objectInformationLength);
/// @brief Dynamically resolves `NtSetInformationObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationObject, NativeError> ResolveNtSetInformationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationObject>(s_cache, ModuleNames::NtDll, "NtSetInformationObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationObject(
    NtHandle directoryHandle,
    ObjectInformationClass objectInformationClass,
    void* objectInformation,
    std::uint32_t objectInformationLength) noexcept
{
    const auto fn = ResolveNtSetInformationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(directoryHandle, objectInformationClass, objectInformation, objectInformationLength);
}

/// @brief Native NT system call `NtSetInformationSymbolicLink` (Build 10.0.26340.10032 ref SSN 0x1AD, stack args = 0).
/// @param linkHandle [in] Native type `HANDLE`.
/// @param symbolicLinkInformationClass [in] Native type `ULONG`.
/// @param symbolicLinkInformation [in] Native type `PVOID`.
/// @param symbolicLinkInformationLength [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationSymbolicLink` (0x755C30).
/// @note Ref SSN 0x1AD (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetInformationSymbolicLink (0x755C30).
using TFnNtSetInformationSymbolicLink = NtStatus(CBNT_NTAPI*)(
    NtHandle linkHandle,
    std::uint32_t symbolicLinkInformationClass,
    void* symbolicLinkInformation,
    std::uint32_t symbolicLinkInformationLength);
/// @brief Dynamically resolves `NtSetInformationSymbolicLink` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationSymbolicLink, NativeError> ResolveNtSetInformationSymbolicLink() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationSymbolicLink>(s_cache, ModuleNames::NtDll, "NtSetInformationSymbolicLink");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationSymbolicLink(
    NtHandle linkHandle,
    std::uint32_t symbolicLinkInformationClass,
    void* symbolicLinkInformation,
    std::uint32_t symbolicLinkInformationLength) noexcept
{
    const auto fn = ResolveNtSetInformationSymbolicLink();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(linkHandle, symbolicLinkInformationClass, symbolicLinkInformation, symbolicLinkInformationLength);
}

} // namespace CbNt::Native
