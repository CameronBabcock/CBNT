#pragma once

/// @file NtRegistry.h
/// @brief Registry key, value, hive, virtualization, and registry transaction system calls.
/// @note Contains 45 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtCommitRegistryTransaction` (Build 10.0.26340.10032 ref SSN 0x9C, stack args = 0).
/// @param registryTransactionHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtCommitRegistryTransaction` (0x9FFB70).
/// @note Ref SSN 0x9C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCommitRegistryTransaction (0x9FFB70).
using TFnNtCommitRegistryTransaction = NtStatus(CBNT_NTAPI*)(NtHandle registryTransactionHandle, std::uint32_t flags);
/// @brief Dynamically resolves `NtCommitRegistryTransaction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCommitRegistryTransaction, NativeError> ResolveNtCommitRegistryTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCommitRegistryTransaction>(s_cache, ModuleNames::NtDll, "NtCommitRegistryTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCommitRegistryTransaction(NtHandle registryTransactionHandle, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtCommitRegistryTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(registryTransactionHandle, flags);
}

/// @brief Native NT system call `NtCompactKeys` (Build 10.0.26340.10032 ref SSN 0x9E, stack args = 0).
/// @param length [in,optional] Native type `SIZE_T`.
/// @param source [in] Native type `const void*`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtCompactKeys` (0x7E85F0).
/// @note Ref SSN 0x9E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCompactKeys (0x7E85F0).
using TFnNtCompactKeys = NtStatus(CBNT_NTAPI*)(SizeT length, const void* source);
/// @brief Dynamically resolves `NtCompactKeys` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCompactKeys, NativeError> ResolveNtCompactKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCompactKeys>(s_cache, ModuleNames::NtDll, "NtCompactKeys");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCompactKeys(SizeT length, const void* source) noexcept
{
    const auto fn = ResolveNtCompactKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(length, source);
}

/// @brief Native NT system call `NtCompressKey` (Build 10.0.26340.10032 ref SSN 0xA3, stack args = 0).
/// @param keyHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtCompressKey` (0x7E8890).
/// @note Ref SSN 0xA3 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCompressKey (0x7E8890).
using TFnNtCompressKey = NtStatus(CBNT_NTAPI*)(NtHandle keyHandle);
/// @brief Dynamically resolves `NtCompressKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCompressKey, NativeError> ResolveNtCompressKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCompressKey>(s_cache, ModuleNames::NtDll, "NtCompressKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCompressKey(NtHandle keyHandle) noexcept
{
    const auto fn = ResolveNtCompressKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle);
}

/// @brief Native NT system call `NtCreateKey` (Build 10.0.26340.10032 ref SSN 0x1D, stack args = 3).
/// @param keyHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @param titleIndex [in] Native type `ULONG`.
/// @param classValue [in,optional] Native type `PUNICODE_STRING`.
/// @param createOptions [in] Native type `ULONG`.
/// @param disposition [out,optional] Native type `PULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateKey` (0xA72F00).
/// @note Ref SSN 0x1D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=3`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=3, SysWOW64 ret=28B, 7/7 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateKey (0xA72F00).
/// @note Win32 callers: `kernelbase!CompareStringA`, `kernelbase!CompareStringW`, `kernelbase!GetLocaleInfoHelper`, `kernelbase!GetStringTypeExW`, `kernelbase!GetUserOverrideString`, `kernelbase!InternalLcidToName`
using TFnNtCreateKey = NtStatus(CBNT_NTAPI*)(
    NtHandle* keyHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t titleIndex,
    UnicodeString* classValue,
    std::uint32_t createOptions,
    std::uint32_t* disposition);
/// @brief Dynamically resolves `NtCreateKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateKey, NativeError> ResolveNtCreateKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateKey>(s_cache, ModuleNames::NtDll, "NtCreateKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateKey(
    NtHandle* keyHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t titleIndex,
    UnicodeString* classValue,
    std::uint32_t createOptions,
    std::uint32_t* disposition) noexcept
{
    const auto fn = ResolveNtCreateKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, desiredAccess, objectAttributes, titleIndex, classValue, createOptions, disposition);
}

/// @brief Native NT system call `NtCreateKeyTransacted` (Build 10.0.26340.10032 ref SSN 0xB6, stack args = 4).
/// @param keyHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @param titleIndex [in] Native type `ULONG`.
/// @param classValue [in,optional] Native type `PUNICODE_STRING`.
/// @param createOptions [in] Native type `ULONG`.
/// @param transactionHandle [in] Native type `HANDLE`.
/// @param disposition [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateKeyTransacted` (0xAAD320).
/// @note Ref SSN 0xB6 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=4`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=4, SysWOW64 ret=32B, 8/8 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateKeyTransacted (0xAAD320).
using TFnNtCreateKeyTransacted = NtStatus(CBNT_NTAPI*)(
    NtHandle* keyHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t titleIndex,
    UnicodeString* classValue,
    std::uint32_t createOptions,
    NtHandle transactionHandle,
    std::uint32_t* disposition);
/// @brief Dynamically resolves `NtCreateKeyTransacted` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateKeyTransacted, NativeError> ResolveNtCreateKeyTransacted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateKeyTransacted>(s_cache, ModuleNames::NtDll, "NtCreateKeyTransacted");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateKeyTransacted(
    NtHandle* keyHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t titleIndex,
    UnicodeString* classValue,
    std::uint32_t createOptions,
    NtHandle transactionHandle,
    std::uint32_t* disposition) noexcept
{
    const auto fn = ResolveNtCreateKeyTransacted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, desiredAccess, objectAttributes, titleIndex, classValue, createOptions, transactionHandle, disposition);
}

/// @brief Native NT system call `NtCreateRegistryTransaction` (Build 10.0.26340.10032 ref SSN 0xC4, stack args = 0).
/// @param registryTransactionHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param createOptions [in,optional] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateRegistryTransaction` (0xA4EE10).
/// @note Ref SSN 0xC4 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateRegistryTransaction (0xA4EE10).
using TFnNtCreateRegistryTransaction = NtStatus(CBNT_NTAPI*)(
    NtHandle* registryTransactionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t createOptions);
/// @brief Dynamically resolves `NtCreateRegistryTransaction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateRegistryTransaction, NativeError> ResolveNtCreateRegistryTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateRegistryTransaction>(s_cache, ModuleNames::NtDll, "NtCreateRegistryTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateRegistryTransaction(
    NtHandle* registryTransactionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t createOptions) noexcept
{
    const auto fn = ResolveNtCreateRegistryTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(registryTransactionHandle, desiredAccess, objectAttributes, createOptions);
}

/// @brief Native NT system call `NtDeleteKey` (Build 10.0.26340.10032 ref SSN 0xDC, stack args = 0).
/// @param keyHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_CALLBACK_BYPASS, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtDeleteKey` (0xA0A420).
/// @note Ref SSN 0xDC (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDeleteKey (0xA0A420).
using TFnNtDeleteKey = NtStatus(CBNT_NTAPI*)(NtHandle keyHandle);
/// @brief Dynamically resolves `NtDeleteKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDeleteKey, NativeError> ResolveNtDeleteKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDeleteKey>(s_cache, ModuleNames::NtDll, "NtDeleteKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDeleteKey(NtHandle keyHandle) noexcept
{
    const auto fn = ResolveNtDeleteKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle);
}

/// @brief Native NT system call `NtDeleteValueKey` (Build 10.0.26340.10032 ref SSN 0xDF, stack args = 0).
/// @param keyHandle [in] Native type `HANDLE`.
/// @param valueName [in] Native type `PUNICODE_STRING`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_CALLBACK_BYPASS, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtDeleteValueKey` (0x8A2680).
/// @note Ref SSN 0xDF (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDeleteValueKey (0x8A2680).
/// @note Win32 callers: `kernelbase!RegDeleteValueW`, `ntdll!RtlSetImageMitigationPolicy`
using TFnNtDeleteValueKey = NtStatus(CBNT_NTAPI*)(NtHandle keyHandle, UnicodeString* valueName);
/// @brief Dynamically resolves `NtDeleteValueKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDeleteValueKey, NativeError> ResolveNtDeleteValueKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDeleteValueKey>(s_cache, ModuleNames::NtDll, "NtDeleteValueKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDeleteValueKey(NtHandle keyHandle, UnicodeString* valueName) noexcept
{
    const auto fn = ResolveNtDeleteValueKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, valueName);
}

/// @brief Native NT system call `NtEnumerateKey` (Build 10.0.26340.10032 ref SSN 0x32, stack args = 2).
/// @param keyHandle [in] Native type `HANDLE`.
/// @param index [in] Native type `ULONG`.
/// @param keyInformationClass [in] Native type `KEY_INFORMATION_CLASS`.
/// @param keyInformation [out,optional] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param resultLength [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_CALLBACK_BYPASS, STATUS_INVALID_PARAMETER, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtEnumerateKey` (0x8E4AA0).
/// @note Ref SSN 0x32 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtEnumerateKey (0x8E4AA0).
using TFnNtEnumerateKey = NtStatus(CBNT_NTAPI*)(
    NtHandle keyHandle,
    std::uint32_t index,
    KeyInformationClass keyInformationClass,
    void* keyInformation,
    std::uint32_t length,
    std::uint32_t* resultLength);
/// @brief Dynamically resolves `NtEnumerateKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtEnumerateKey, NativeError> ResolveNtEnumerateKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtEnumerateKey>(s_cache, ModuleNames::NtDll, "NtEnumerateKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtEnumerateKey(
    NtHandle keyHandle,
    std::uint32_t index,
    KeyInformationClass keyInformationClass,
    void* keyInformation,
    std::uint32_t length,
    std::uint32_t* resultLength) noexcept
{
    const auto fn = ResolveNtEnumerateKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, index, keyInformationClass, keyInformation, length, resultLength);
}

/// @brief Native NT system call `NtEnumerateValueKey` (Build 10.0.26340.10032 ref SSN 0x13, stack args = 2).
/// @param keyHandle [in] Native type `HANDLE`.
/// @param index [in] Native type `ULONG`.
/// @param keyValueInformationClass [in] Native type `KEY_VALUE_INFORMATION_CLASS`.
/// @param keyValueInformation [out,optional] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param resultLength [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_OVERFLOW, STATUS_BUFFER_TOO_SMALL, STATUS_CALLBACK_BYPASS, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_NO_MORE_ENTRIES).
/// @note Kernel stub: `ntoskrnl.exe!NtEnumerateValueKey` (0x8E6680).
/// @note Ref SSN 0x13 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtEnumerateValueKey (0x8E6680).
/// @note Win32 callers: `kernelbase!GetCommPorts`, `kernelbase!Internal_EnumLanguageGroupLocales`, `kernelbase!Internal_EnumSystemCodePages`, `kernelbase!Internal_EnumSystemLocales`
using TFnNtEnumerateValueKey = NtStatus(CBNT_NTAPI*)(
    NtHandle keyHandle,
    std::uint32_t index,
    KeyValueInformationClass keyValueInformationClass,
    void* keyValueInformation,
    std::uint32_t length,
    std::uint32_t* resultLength);
/// @brief Dynamically resolves `NtEnumerateValueKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtEnumerateValueKey, NativeError> ResolveNtEnumerateValueKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtEnumerateValueKey>(s_cache, ModuleNames::NtDll, "NtEnumerateValueKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtEnumerateValueKey(
    NtHandle keyHandle,
    std::uint32_t index,
    KeyValueInformationClass keyValueInformationClass,
    void* keyValueInformation,
    std::uint32_t length,
    std::uint32_t* resultLength) noexcept
{
    const auto fn = ResolveNtEnumerateValueKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, index, keyValueInformationClass, keyValueInformation, length, resultLength);
}

/// @brief Native NT system call `NtFlushKey` (Build 10.0.26340.10032 ref SSN 0xF2, stack args = 0).
/// @param keyHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_CALLBACK_BYPASS, STATUS_HIVE_UNLOADED, STATUS_REGISTRY_IO_FAILED, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtFlushKey` (0xA87390).
/// @note Ref SSN 0xF2 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFlushKey (0xA87390).
/// @note Win32 callers: `kernelbase!RegFlushKey`
using TFnNtFlushKey = NtStatus(CBNT_NTAPI*)(NtHandle keyHandle);
/// @brief Dynamically resolves `NtFlushKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlushKey, NativeError> ResolveNtFlushKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlushKey>(s_cache, ModuleNames::NtDll, "NtFlushKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlushKey(NtHandle keyHandle) noexcept
{
    const auto fn = ResolveNtFlushKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle);
}

/// @brief Native NT system call `NtFreezeRegistry` (Build 10.0.26340.10032 ref SSN 0xF7, stack args = 0).
/// @param timeOutInSeconds [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_PRIVILEGE_NOT_HELD).
/// @note Kernel stub: `ntoskrnl.exe!NtFreezeRegistry` (0x7E8A90).
/// @note Ref SSN 0xF7 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFreezeRegistry (0x7E8A90).
using TFnNtFreezeRegistry = NtStatus(CBNT_NTAPI*)(std::uint32_t timeOutInSeconds);
/// @brief Dynamically resolves `NtFreezeRegistry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFreezeRegistry, NativeError> ResolveNtFreezeRegistry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFreezeRegistry>(s_cache, ModuleNames::NtDll, "NtFreezeRegistry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFreezeRegistry(std::uint32_t timeOutInSeconds) noexcept
{
    const auto fn = ResolveNtFreezeRegistry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timeOutInSeconds);
}

/// @brief Native NT system call `NtGetMUIRegistryInfo` (Build 10.0.26340.10032 ref SSN 0xFF, stack args = 0).
/// @param flags [in,optional] Native type `ULONG`.
/// @param outputValue [out,optional] Native type `PULONG`.
/// @param destination [out,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_INVALID_PARAMETER, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtGetMUIRegistryInfo` (0x9E0870).
/// @note Ref SSN 0xFF (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 1/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtGetMUIRegistryInfo (0x9E0870).
using TFnNtGetMUIRegistryInfo = NtStatus(CBNT_NTAPI*)(std::uint32_t flags, std::uint32_t* outputValue, void* destination);
/// @brief Dynamically resolves `NtGetMUIRegistryInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGetMUIRegistryInfo, NativeError> ResolveNtGetMUIRegistryInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGetMUIRegistryInfo>(s_cache, ModuleNames::NtDll, "NtGetMUIRegistryInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGetMUIRegistryInfo(std::uint32_t flags, std::uint32_t* outputValue, void* destination) noexcept
{
    const auto fn = ResolveNtGetMUIRegistryInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outputValue, destination);
}

/// @brief Native NT system call `NtInitializeRegistry` (Build 10.0.26340.10032 ref SSN 0x109, stack args = 0).
/// @param bootCondition [in] Native type `USHORT`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtInitializeRegistry` (0x7E8B50).
/// @note Ref SSN 0x109 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtInitializeRegistry (0x7E8B50).
using TFnNtInitializeRegistry = NtStatus(CBNT_NTAPI*)(std::uint16_t bootCondition);
/// @brief Dynamically resolves `NtInitializeRegistry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtInitializeRegistry, NativeError> ResolveNtInitializeRegistry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtInitializeRegistry>(s_cache, ModuleNames::NtDll, "NtInitializeRegistry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtInitializeRegistry(std::uint16_t bootCondition) noexcept
{
    const auto fn = ResolveNtInitializeRegistry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bootCondition);
}

/// @brief Native NT system call `NtLoadKey` (Build 10.0.26340.10032 ref SSN 0x110, stack args = 0).
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param objectAttributes2 [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtLoadKey` (0x9731F0).
/// @note Ref SSN 0x110 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtLoadKey (0x9731F0).
using TFnNtLoadKey = NtStatus(CBNT_NTAPI*)(ObjectAttributes* objectAttributes, ObjectAttributes* objectAttributes2);
/// @brief Dynamically resolves `NtLoadKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtLoadKey, NativeError> ResolveNtLoadKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtLoadKey>(s_cache, ModuleNames::NtDll, "NtLoadKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtLoadKey(ObjectAttributes* objectAttributes, ObjectAttributes* objectAttributes2) noexcept
{
    const auto fn = ResolveNtLoadKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, objectAttributes2);
}

/// @brief Native NT system call `NtLoadKey2` (Build 10.0.26340.10032 ref SSN 0x111, stack args = 0).
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param objectAttributes2 [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtLoadKey2` (0x973190).
/// @note Ref SSN 0x111 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 2/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtLoadKey2 (0x973190).
using TFnNtLoadKey2 = NtStatus(CBNT_NTAPI*)(
    ObjectAttributes* objectAttributes,
    ObjectAttributes* objectAttributes2,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtLoadKey2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtLoadKey2, NativeError> ResolveNtLoadKey2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtLoadKey2>(s_cache, ModuleNames::NtDll, "NtLoadKey2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtLoadKey2(
    ObjectAttributes* objectAttributes,
    ObjectAttributes* objectAttributes2,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtLoadKey2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, objectAttributes2, flags);
}

/// @brief Native NT system call `NtLoadKey3` (Build 10.0.26340.10032 ref SSN 0x112, stack args = 4).
/// @param targetKey [in] Native type `POBJECT_ATTRIBUTES`.
/// @param sourceFile [in] Native type `POBJECT_ATTRIBUTES`.
/// @param flags [in] Native type `ULONG`.
/// @param loadArguments [in,optional] Native type `PVOID`.
/// @param loadArgumentCount [in] Native type `ULONG`.
/// @param desiredAccess [in,optional] Native type `ACCESS_MASK`.
/// @param rootHandle [out,optional] Native type `PHANDLE`.
/// @param reserved [in,optional] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER_4).
/// @note Kernel stub: `ntoskrnl.exe!NtLoadKey3` (0x972E70).
/// @note Ref SSN 0x112 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=4`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=4, SysWOW64 ret=32B, 8/8 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtLoadKey3 (0x972E70).
using TFnNtLoadKey3 = NtStatus(CBNT_NTAPI*)(
    ObjectAttributes* targetKey,
    ObjectAttributes* sourceFile,
    std::uint32_t flags,
    void* loadArguments,
    std::uint32_t loadArgumentCount,
    AccessMask desiredAccess,
    NtHandle* rootHandle,
    std::uint32_t reserved);
/// @brief Dynamically resolves `NtLoadKey3` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtLoadKey3, NativeError> ResolveNtLoadKey3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtLoadKey3>(s_cache, ModuleNames::NtDll, "NtLoadKey3");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtLoadKey3(
    ObjectAttributes* targetKey,
    ObjectAttributes* sourceFile,
    std::uint32_t flags,
    void* loadArguments,
    std::uint32_t loadArgumentCount,
    AccessMask desiredAccess,
    NtHandle* rootHandle,
    std::uint32_t reserved) noexcept
{
    const auto fn = ResolveNtLoadKey3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetKey, sourceFile, flags, loadArguments, loadArgumentCount, desiredAccess, rootHandle, reserved);
}

/// @brief Native NT system call `NtLoadKeyEx` (Build 10.0.26340.10032 ref SSN 0x113, stack args = 4).
/// @param targetKey [in] Native type `POBJECT_ATTRIBUTES`.
/// @param sourceFile [in] Native type `POBJECT_ATTRIBUTES`.
/// @param flags [in] Native type `ULONG`.
/// @param trustClassKey [in,optional] Native type `HANDLE`.
/// @param event [in,optional] Native type `HANDLE`.
/// @param desiredAccess [in,optional] Native type `ACCESS_MASK`.
/// @param rootHandle [out,optional] Native type `PHANDLE`.
/// @param reserved [in,out,optional] Native type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtLoadKeyEx` (0x973F60).
/// @note Ref SSN 0x113 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=4`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=4, SysWOW64 ret=32B, 8/8 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtLoadKeyEx (0x973F60).
/// @note Win32 callers: `kernelbase!RegLoadAppKeyW`
using TFnNtLoadKeyEx = NtStatus(CBNT_NTAPI*)(
    ObjectAttributes* targetKey,
    ObjectAttributes* sourceFile,
    std::uint32_t flags,
    NtHandle trustClassKey,
    NtHandle event,
    AccessMask desiredAccess,
    NtHandle* rootHandle,
    void* reserved);
/// @brief Dynamically resolves `NtLoadKeyEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtLoadKeyEx, NativeError> ResolveNtLoadKeyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtLoadKeyEx>(s_cache, ModuleNames::NtDll, "NtLoadKeyEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtLoadKeyEx(
    ObjectAttributes* targetKey,
    ObjectAttributes* sourceFile,
    std::uint32_t flags,
    NtHandle trustClassKey,
    NtHandle event,
    AccessMask desiredAccess,
    NtHandle* rootHandle,
    void* reserved) noexcept
{
    const auto fn = ResolveNtLoadKeyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetKey, sourceFile, flags, trustClassKey, event, desiredAccess, rootHandle, reserved);
}

/// @brief Native NT system call `NtLockProductActivationKeys` (Build 10.0.26340.10032 ref SSN 0x115, stack args = 0).
/// @param unusedArg1 [in] Native type `ULONG_PTR`.
/// @param outputValue [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_NO_MEMORY, STATUS_NO_MORE_ENTRIES, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtLockProductActivationKeys` (0xA39780).
/// @note Ref SSN 0x115 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 1/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtLockProductActivationKeys (0xA39780).
using TFnNtLockProductActivationKeys = NtStatus(CBNT_NTAPI*)(ULongPtr unusedArg1, std::uint32_t* outputValue);
/// @brief Dynamically resolves `NtLockProductActivationKeys` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtLockProductActivationKeys, NativeError> ResolveNtLockProductActivationKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtLockProductActivationKeys>(s_cache, ModuleNames::NtDll, "NtLockProductActivationKeys");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtLockProductActivationKeys(ULongPtr unusedArg1, std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveNtLockProductActivationKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedArg1, outputValue);
}

/// @brief Native NT system call `NtLockRegistryKey` (Build 10.0.26340.10032 ref SSN 0x116, stack args = 0).
/// @param keyHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtLockRegistryKey` (0x7E8C20).
/// @note Ref SSN 0x116 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtLockRegistryKey (0x7E8C20).
using TFnNtLockRegistryKey = NtStatus(CBNT_NTAPI*)(NtHandle keyHandle);
/// @brief Dynamically resolves `NtLockRegistryKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtLockRegistryKey, NativeError> ResolveNtLockRegistryKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtLockRegistryKey>(s_cache, ModuleNames::NtDll, "NtLockRegistryKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtLockRegistryKey(NtHandle keyHandle) noexcept
{
    const auto fn = ResolveNtLockRegistryKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle);
}

/// @brief Native NT system call `NtNotifyChangeKey` (Build 10.0.26340.10032 ref SSN 0x124, stack args = 6).
/// @param locale [in] Native type `ULONG_PTR`.
/// @param event [in] Native type `HANDLE`.
/// @param apcRoutine [in,optional] Native type `PVOID`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param notifyFilter [in] Native type `ULONG`.
/// @param watchSubtree [in] Native type `BOOLEAN`.
/// @param outputBuffer [out] Native type `PVOID`.
/// @param outputBufferLength [in] Native type `ULONG`.
/// @param asynchronous [in] Native type `BOOLEAN`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtNotifyChangeKey` (0x9CE660).
/// @note Ref SSN 0x124 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=6`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=6, SysWOW64 ret=40B, 0/10 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtNotifyChangeKey (0x9CE660).
/// @note Win32 callers: `kernelbase!RegNotifyChangeKeyValue`
using TFnNtNotifyChangeKey = NtStatus(CBNT_NTAPI*)(
    ULongPtr locale,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t notifyFilter,
    NtBoolean watchSubtree,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    NtBoolean asynchronous);
/// @brief Dynamically resolves `NtNotifyChangeKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtNotifyChangeKey, NativeError> ResolveNtNotifyChangeKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtNotifyChangeKey>(s_cache, ModuleNames::NtDll, "NtNotifyChangeKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtNotifyChangeKey(
    ULongPtr locale,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t notifyFilter,
    NtBoolean watchSubtree,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    NtBoolean asynchronous) noexcept
{
    const auto fn = ResolveNtNotifyChangeKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(locale, event, apcRoutine, apcContext, ioStatusBlock, notifyFilter, watchSubtree, outputBuffer, outputBufferLength, asynchronous);
}

/// @brief Native NT system call `NtNotifyChangeMultipleKeys` (Build 10.0.26340.10032 ref SSN 0x125, stack args = 8).
/// @param masterKeyHandle [in] Native type `HANDLE`.
/// @param count [in,optional] Native type `ULONG`.
/// @param subordinateObjects [in] Native type `OBJECT_ATTRIBUTES*`.
/// @param event [in,optional] Native type `HANDLE`.
/// @param apcRoutine [in,optional] Native type `PIO_APC_ROUTINE`.
/// @param apcContext [in,optional] Native type `PVOID`.
/// @param ioStatusBlock [out] Native type `PIO_STATUS_BLOCK`.
/// @param completionFilter [in] Native type `ULONG`.
/// @param watchTree [in] Native type `BOOLEAN`.
/// @param buffer [out] Native type `PVOID`.
/// @param bufferSize [in] Native type `ULONG`.
/// @param asynchronous [in] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_ALERTED, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_KEY_DELETED, STATUS_PENDING, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtNotifyChangeMultipleKeys` (0x9CE6D0).
/// @note Ref SSN 0x125 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=8`, PreviousMode checked.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=8, SysWOW64 ret=48B, ntoskrnl!NtNotifyChangeMultipleKeys (0x9CE6D0).
using TFnNtNotifyChangeMultipleKeys = NtStatus(CBNT_NTAPI*)(
    NtHandle masterKeyHandle,
    std::uint32_t count,
    void* subordinateObjects,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t completionFilter,
    NtBoolean watchTree,
    void* buffer,
    std::uint32_t bufferSize,
    NtBoolean asynchronous);
/// @brief Dynamically resolves `NtNotifyChangeMultipleKeys` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtNotifyChangeMultipleKeys, NativeError> ResolveNtNotifyChangeMultipleKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtNotifyChangeMultipleKeys>(s_cache, ModuleNames::NtDll, "NtNotifyChangeMultipleKeys");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtNotifyChangeMultipleKeys(
    NtHandle masterKeyHandle,
    std::uint32_t count,
    void* subordinateObjects,
    NtHandle event,
    void* apcRoutine,
    void* apcContext,
    IoStatusBlock* ioStatusBlock,
    std::uint32_t completionFilter,
    NtBoolean watchTree,
    void* buffer,
    std::uint32_t bufferSize,
    NtBoolean asynchronous) noexcept
{
    const auto fn = ResolveNtNotifyChangeMultipleKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(masterKeyHandle, count, subordinateObjects, event, apcRoutine, apcContext, ioStatusBlock, completionFilter, watchTree, buffer, bufferSize, asynchronous);
}

/// @brief Native NT system call `NtOpenKey` (Build 10.0.26340.10032 ref SSN 0x12, stack args = 0).
/// @param keyHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenKey` (0xA35E20).
/// @note Ref SSN 0x12 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenKey (0xA35E20).
/// @note Win32 callers: `bcrypt!BCryptGetFipsAlgorithmMode`, `kernelbase!CompareStringA`, `kernelbase!CompareStringW`, `kernelbase!GetCommPorts`, `kernelbase!GetLocaleInfoHelper`, `kernelbase!GetOsSafeBootMode`
using TFnNtOpenKey = NtStatus(CBNT_NTAPI*)(
    NtHandle* keyHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenKey, NativeError> ResolveNtOpenKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenKey>(s_cache, ModuleNames::NtDll, "NtOpenKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenKey(
    NtHandle* keyHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtOpenKeyEx` (Build 10.0.26340.10032 ref SSN 0x12C, stack args = 0).
/// @param keyHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @param openOptions [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenKeyEx` (0xA35E40).
/// @note Ref SSN 0x12C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenKeyEx (0xA35E40).
using TFnNtOpenKeyEx = NtStatus(CBNT_NTAPI*)(
    NtHandle* keyHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t openOptions);
/// @brief Dynamically resolves `NtOpenKeyEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenKeyEx, NativeError> ResolveNtOpenKeyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenKeyEx>(s_cache, ModuleNames::NtDll, "NtOpenKeyEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenKeyEx(
    NtHandle* keyHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t openOptions) noexcept
{
    const auto fn = ResolveNtOpenKeyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, desiredAccess, objectAttributes, openOptions);
}

/// @brief Native NT system call `NtOpenKeyTransacted` (Build 10.0.26340.10032 ref SSN 0x12D, stack args = 0).
/// @param keyTransactedHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param registryTransactionHandle [in] Native type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenKeyTransacted` (0x7E8CE0).
/// @note Ref SSN 0x12D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 3/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenKeyTransacted (0x7E8CE0).
using TFnNtOpenKeyTransacted = NtStatus(CBNT_NTAPI*)(
    NtHandle* keyTransactedHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle registryTransactionHandle);
/// @brief Dynamically resolves `NtOpenKeyTransacted` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenKeyTransacted, NativeError> ResolveNtOpenKeyTransacted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenKeyTransacted>(s_cache, ModuleNames::NtDll, "NtOpenKeyTransacted");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenKeyTransacted(
    NtHandle* keyTransactedHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtHandle registryTransactionHandle) noexcept
{
    const auto fn = ResolveNtOpenKeyTransacted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyTransactedHandle, desiredAccess, objectAttributes, registryTransactionHandle);
}

/// @brief Native NT system call `NtOpenKeyTransactedEx` (Build 10.0.26340.10032 ref SSN 0x12E, stack args = 1).
/// @param keyTransactedHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param options [in] Native type `ULONG`.
/// @param registryTransactionHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_OBJECT_TYPE_MISMATCH, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenKeyTransactedEx` (0x973820).
/// @note Ref SSN 0x12E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 4/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenKeyTransactedEx (0x973820).
using TFnNtOpenKeyTransactedEx = NtStatus(CBNT_NTAPI*)(
    NtHandle* keyTransactedHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t options,
    NtHandle registryTransactionHandle);
/// @brief Dynamically resolves `NtOpenKeyTransactedEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenKeyTransactedEx, NativeError> ResolveNtOpenKeyTransactedEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenKeyTransactedEx>(s_cache, ModuleNames::NtDll, "NtOpenKeyTransactedEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenKeyTransactedEx(
    NtHandle* keyTransactedHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    std::uint32_t options,
    NtHandle registryTransactionHandle) noexcept
{
    const auto fn = ResolveNtOpenKeyTransactedEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyTransactedHandle, desiredAccess, objectAttributes, options, registryTransactionHandle);
}

/// @brief Native NT system call `NtOpenRegistryTransaction` (Build 10.0.26340.10032 ref SSN 0x135, stack args = 0).
/// @param registryTransactionHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenRegistryTransaction` (0x7E8D00).
/// @note Ref SSN 0x135 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenRegistryTransaction (0x7E8D00).
using TFnNtOpenRegistryTransaction = NtStatus(CBNT_NTAPI*)(
    NtHandle* registryTransactionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenRegistryTransaction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenRegistryTransaction, NativeError> ResolveNtOpenRegistryTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenRegistryTransaction>(s_cache, ModuleNames::NtDll, "NtOpenRegistryTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenRegistryTransaction(
    NtHandle* registryTransactionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenRegistryTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(registryTransactionHandle, desiredAccess, objectAttributes);
}

/// @brief Native NT system call `NtQueryKey` (Build 10.0.26340.10032 ref SSN 0x16, stack args = 1).
/// @param keyHandle [in] Native type `HANDLE`.
/// @param keyInformationClass [in] Native type `KEY_INFORMATION_CLASS`.
/// @param keyInformation [out] Native type `PVOID`.
/// @param keyInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_BUFFER_OVERFLOW, STATUS_BUFFER_TOO_SMALL, STATUS_CALLBACK_BYPASS, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_HANDLE).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryKey` (0x85BB30).
/// @note Ref SSN 0x16 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryKey (0x85BB30).
using TFnNtQueryKey = NtStatus(CBNT_NTAPI*)(
    NtHandle keyHandle,
    KeyInformationClass keyInformationClass,
    void* keyInformation,
    std::uint32_t keyInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryKey, NativeError> ResolveNtQueryKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryKey>(s_cache, ModuleNames::NtDll, "NtQueryKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryKey(
    NtHandle keyHandle,
    KeyInformationClass keyInformationClass,
    void* keyInformation,
    std::uint32_t keyInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, keyInformationClass, keyInformation, keyInformationLength, returnLength);
}

/// @brief Native NT system call `NtQueryMultipleValueKey` (Build 10.0.26340.10032 ref SSN 0x162, stack args = 2).
/// @param keyHandle [in] Native type `HANDLE`.
/// @param valueEntries [out] Native type `PVOID`.
/// @param entryCount [in] Native type `ULONG`.
/// @param valueBuffer [in] Native type `PVOID`.
/// @param bufferLength [in,out] Native type `PULONG`.
/// @param requiredBufferLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_OVERFLOW, STATUS_CALLBACK_BYPASS, STATUS_INSUFFICIENT_RESOURCES, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryMultipleValueKey` (0x8E3EE0).
/// @note Ref SSN 0x162 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=2, SysWOW64 ret=24B, ntoskrnl!NtQueryMultipleValueKey (0x8E3EE0).
using TFnNtQueryMultipleValueKey = NtStatus(CBNT_NTAPI*)(
    NtHandle keyHandle,
    void* valueEntries,
    std::uint32_t entryCount,
    void* valueBuffer,
    std::uint32_t* bufferLength,
    std::uint32_t* requiredBufferLength);
/// @brief Dynamically resolves `NtQueryMultipleValueKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryMultipleValueKey, NativeError> ResolveNtQueryMultipleValueKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryMultipleValueKey>(s_cache, ModuleNames::NtDll, "NtQueryMultipleValueKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryMultipleValueKey(
    NtHandle keyHandle,
    void* valueEntries,
    std::uint32_t entryCount,
    void* valueBuffer,
    std::uint32_t* bufferLength,
    std::uint32_t* requiredBufferLength) noexcept
{
    const auto fn = ResolveNtQueryMultipleValueKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, valueEntries, entryCount, valueBuffer, bufferLength, requiredBufferLength);
}

/// @brief Native NT system call `NtQueryOpenSubKeys` (Build 10.0.26340.10032 ref SSN 0x164, stack args = 0).
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param returnLength [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryOpenSubKeys` (0x7E8E40).
/// @note Ref SSN 0x164 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryOpenSubKeys (0x7E8E40).
using TFnNtQueryOpenSubKeys = NtStatus(CBNT_NTAPI*)(ObjectAttributes* objectAttributes, std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryOpenSubKeys` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryOpenSubKeys, NativeError> ResolveNtQueryOpenSubKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryOpenSubKeys>(s_cache, ModuleNames::NtDll, "NtQueryOpenSubKeys");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryOpenSubKeys(ObjectAttributes* objectAttributes, std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryOpenSubKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, returnLength);
}

/// @brief Native NT system call `NtQueryOpenSubKeysEx` (Build 10.0.26340.10032 ref SSN 0x165, stack args = 0).
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param outputBufferLength [in] Native type `ULONG`.
/// @param outputBuffer [out] Native type `PVOID`.
/// @param returnLength [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryOpenSubKeysEx` (0x7E9050).
/// @note Ref SSN 0x165 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryOpenSubKeysEx (0x7E9050).
using TFnNtQueryOpenSubKeysEx = NtStatus(CBNT_NTAPI*)(
    ObjectAttributes* objectAttributes,
    std::uint32_t outputBufferLength,
    void* outputBuffer,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryOpenSubKeysEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryOpenSubKeysEx, NativeError> ResolveNtQueryOpenSubKeysEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryOpenSubKeysEx>(s_cache, ModuleNames::NtDll, "NtQueryOpenSubKeysEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryOpenSubKeysEx(
    ObjectAttributes* objectAttributes,
    std::uint32_t outputBufferLength,
    void* outputBuffer,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryOpenSubKeysEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, outputBufferLength, outputBuffer, returnLength);
}

/// @brief Native NT system call `NtQueryValueKey` (Build 10.0.26340.10032 ref SSN 0x17, stack args = 2).
/// @param keyHandle [in] Native type `HANDLE`.
/// @param valueName [in] Native type `PUNICODE_STRING`.
/// @param keyValueInformationClass [in] Native type `KEY_VALUE_INFORMATION_CLASS`.
/// @param keyValueInformation [out,optional] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param resultLength [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_CALLBACK_BYPASS, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryValueKey` (0x8E5530).
/// @note Ref SSN 0x17 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryValueKey (0x8E5530).
/// @note Win32 callers: `bcrypt!BCryptGetFipsAlgorithmMode`, `kernelbase!GetCPFileNameFromRegistry`, `kernelbase!GetOsSafeBootMode`, `kernelbase!MultiByteToWideChar`, `kernelbase!WideCharToMultiByte`, `kernelbase!_GetMUIStringFromCache`
using TFnNtQueryValueKey = NtStatus(CBNT_NTAPI*)(
    NtHandle keyHandle,
    UnicodeString* valueName,
    KeyValueInformationClass keyValueInformationClass,
    void* keyValueInformation,
    std::uint32_t length,
    std::uint32_t* resultLength);
/// @brief Dynamically resolves `NtQueryValueKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryValueKey, NativeError> ResolveNtQueryValueKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryValueKey>(s_cache, ModuleNames::NtDll, "NtQueryValueKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryValueKey(
    NtHandle keyHandle,
    UnicodeString* valueName,
    KeyValueInformationClass keyValueInformationClass,
    void* keyValueInformation,
    std::uint32_t length,
    std::uint32_t* resultLength) noexcept
{
    const auto fn = ResolveNtQueryValueKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, valueName, keyValueInformationClass, keyValueInformation, length, resultLength);
}

/// @brief Native NT system call `NtRenameKey` (Build 10.0.26340.10032 ref SSN 0x182, stack args = 0).
/// @param keyHandle [in] Native type `HANDLE`.
/// @param newName [in] Native type `PUNICODE_STRING`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_CALLBACK_BYPASS, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtRenameKey` (0x7E9370).
/// @note Ref SSN 0x182 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=0, SysWOW64 ret=8B, ntoskrnl!NtRenameKey (0x7E9370).
/// @note Win32 callers: `advapi32!RegRenameKey`
using TFnNtRenameKey = NtStatus(CBNT_NTAPI*)(NtHandle keyHandle, UnicodeString* newName);
/// @brief Dynamically resolves `NtRenameKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRenameKey, NativeError> ResolveNtRenameKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRenameKey>(s_cache, ModuleNames::NtDll, "NtRenameKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRenameKey(NtHandle keyHandle, UnicodeString* newName) noexcept
{
    const auto fn = ResolveNtRenameKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, newName);
}

/// @brief Native NT system call `NtReplaceKey` (Build 10.0.26340.10032 ref SSN 0x184, stack args = 0).
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param keyHandle [in] Native type `HANDLE`.
/// @param objectAttributes2 [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_CALLBACK_BYPASS, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtReplaceKey` (0x7E9830).
/// @note Ref SSN 0x184 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 2/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReplaceKey (0x7E9830).
using TFnNtReplaceKey = NtStatus(CBNT_NTAPI*)(
    ObjectAttributes* objectAttributes,
    NtHandle keyHandle,
    ObjectAttributes* objectAttributes2);
/// @brief Dynamically resolves `NtReplaceKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReplaceKey, NativeError> ResolveNtReplaceKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReplaceKey>(s_cache, ModuleNames::NtDll, "NtReplaceKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReplaceKey(
    ObjectAttributes* objectAttributes,
    NtHandle keyHandle,
    ObjectAttributes* objectAttributes2) noexcept
{
    const auto fn = ResolveNtReplaceKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, keyHandle, objectAttributes2);
}

/// @brief Native NT system call `NtRestoreKey` (Build 10.0.26340.10032 ref SSN 0x18A, stack args = 0).
/// @param keyHandle [in] Native type `HANDLE`.
/// @param fileHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_CALLBACK_BYPASS, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtRestoreKey` (0x7E9B80).
/// @note Ref SSN 0x18A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 0/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRestoreKey (0x7E9B80).
using TFnNtRestoreKey = NtStatus(CBNT_NTAPI*)(NtHandle keyHandle, NtHandle fileHandle, std::uint32_t flags);
/// @brief Dynamically resolves `NtRestoreKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRestoreKey, NativeError> ResolveNtRestoreKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRestoreKey>(s_cache, ModuleNames::NtDll, "NtRestoreKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRestoreKey(NtHandle keyHandle, NtHandle fileHandle, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtRestoreKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, fileHandle, flags);
}

/// @brief Native NT system call `NtRollbackRegistryTransaction` (Build 10.0.26340.10032 ref SSN 0x18F, stack args = 0).
/// @param registryTransactionHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtRollbackRegistryTransaction` (0x7E9DF0).
/// @note Ref SSN 0x18F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRollbackRegistryTransaction (0x7E9DF0).
using TFnNtRollbackRegistryTransaction = NtStatus(CBNT_NTAPI*)(NtHandle registryTransactionHandle, std::uint32_t flags);
/// @brief Dynamically resolves `NtRollbackRegistryTransaction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRollbackRegistryTransaction, NativeError> ResolveNtRollbackRegistryTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRollbackRegistryTransaction>(s_cache, ModuleNames::NtDll, "NtRollbackRegistryTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRollbackRegistryTransaction(NtHandle registryTransactionHandle, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtRollbackRegistryTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(registryTransactionHandle, flags);
}

/// @brief Native NT system call `NtSaveKey` (Build 10.0.26340.10032 ref SSN 0x192, stack args = 0).
/// @param keyHandle [in] Native type `HANDLE`.
/// @param fileHandle [in] Native type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSaveKey` (0x7E9F10).
/// @note Ref SSN 0x192 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSaveKey (0x7E9F10).
using TFnNtSaveKey = NtStatus(CBNT_NTAPI*)(NtHandle keyHandle, NtHandle fileHandle);
/// @brief Dynamically resolves `NtSaveKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSaveKey, NativeError> ResolveNtSaveKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSaveKey>(s_cache, ModuleNames::NtDll, "NtSaveKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSaveKey(NtHandle keyHandle, NtHandle fileHandle) noexcept
{
    const auto fn = ResolveNtSaveKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, fileHandle);
}

/// @brief Native NT system call `NtSaveKeyEx` (Build 10.0.26340.10032 ref SSN 0x193, stack args = 0).
/// @param keyHandle [in] Native type `HANDLE`.
/// @param fileHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_CALLBACK_BYPASS, STATUS_INVALID_PARAMETER, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtSaveKeyEx` (0x9C9E60).
/// @note Ref SSN 0x193 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 0/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSaveKeyEx (0x9C9E60).
using TFnNtSaveKeyEx = NtStatus(CBNT_NTAPI*)(NtHandle keyHandle, NtHandle fileHandle, std::uint32_t flags);
/// @brief Dynamically resolves `NtSaveKeyEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSaveKeyEx, NativeError> ResolveNtSaveKeyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSaveKeyEx>(s_cache, ModuleNames::NtDll, "NtSaveKeyEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSaveKeyEx(NtHandle keyHandle, NtHandle fileHandle, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtSaveKeyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, fileHandle, flags);
}

/// @brief Native NT system call `NtSaveMergedKeys` (Build 10.0.26340.10032 ref SSN 0x194, stack args = 0).
/// @param keyHandle [in] Native type `HANDLE`.
/// @param keyHandle2 [in] Native type `HANDLE`.
/// @param fileHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_CALLBACK_BYPASS, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtSaveMergedKeys` (0x7E9F30).
/// @note Ref SSN 0x194 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 0/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSaveMergedKeys (0x7E9F30).
using TFnNtSaveMergedKeys = NtStatus(CBNT_NTAPI*)(NtHandle keyHandle, NtHandle keyHandle2, NtHandle fileHandle);
/// @brief Dynamically resolves `NtSaveMergedKeys` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSaveMergedKeys, NativeError> ResolveNtSaveMergedKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSaveMergedKeys>(s_cache, ModuleNames::NtDll, "NtSaveMergedKeys");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSaveMergedKeys(NtHandle keyHandle, NtHandle keyHandle2, NtHandle fileHandle) noexcept
{
    const auto fn = ResolveNtSaveMergedKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, keyHandle2, fileHandle);
}

/// @brief Native NT system call `NtSetInformationKey` (Build 10.0.26340.10032 ref SSN 0x1AB, stack args = 0).
/// @param keyHandle [in] Native type `HANDLE`.
/// @param keySetInformationClass [in] Native type `KEY_SET_INFORMATION_CLASS`.
/// @param keySetInformation [in] Native type `PVOID`.
/// @param keySetInformationLength [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_CALLBACK_BYPASS, STATUS_INFO_LENGTH_MISMATCH, STATUS_INVALID_INFO_CLASS, STATUS_SUCCESS, STATUS_TOO_LATE).
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationKey` (0x9AD160).
/// @note Ref SSN 0x1AB (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `sdk_header:um/winternl.h`: Official Windows 11 SDK 10.0.26100.0 (sdk_header:um/winternl.h); KiArgumentTable sa=0, SysWOW64 ret=16B, ntoskrnl!NtSetInformationKey (0x9AD160).
using TFnNtSetInformationKey = NtStatus(CBNT_NTAPI*)(
    NtHandle keyHandle,
    KeySetInformationClass keySetInformationClass,
    void* keySetInformation,
    std::uint32_t keySetInformationLength);
/// @brief Dynamically resolves `NtSetInformationKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationKey, NativeError> ResolveNtSetInformationKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationKey>(s_cache, ModuleNames::NtDll, "NtSetInformationKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationKey(
    NtHandle keyHandle,
    KeySetInformationClass keySetInformationClass,
    void* keySetInformation,
    std::uint32_t keySetInformationLength) noexcept
{
    const auto fn = ResolveNtSetInformationKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, keySetInformationClass, keySetInformation, keySetInformationLength);
}

/// @brief Native NT system call `NtSetValueKey` (Build 10.0.26340.10032 ref SSN 0x60, stack args = 2).
/// @param keyHandle [in] Native type `HANDLE`.
/// @param valueName [out,optional] Native type `PUNICODE_STRING`.
/// @param titleIndex [in,optional] Native type `const void*`.
/// @param type [in] Native type `ULONG`.
/// @param data [in,optional] Native type `PVOID`.
/// @param dataSize [in,optional] Native type `const void*`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_CALLBACK_BYPASS, STATUS_HIVE_UNLOADED, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_KEY_DELETED).
/// @note Kernel stub: `ntoskrnl.exe!NtSetValueKey` (0x89F6B0).
/// @note Ref SSN 0x60 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetValueKey (0x89F6B0).
/// @note Win32 callers: `ntdll!RtlSetImageMitigationPolicy`
using TFnNtSetValueKey = NtStatus(CBNT_NTAPI*)(
    NtHandle keyHandle,
    UnicodeString* valueName,
    const void* titleIndex,
    std::uint32_t type,
    void* data,
    const void* dataSize);
/// @brief Dynamically resolves `NtSetValueKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetValueKey, NativeError> ResolveNtSetValueKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetValueKey>(s_cache, ModuleNames::NtDll, "NtSetValueKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetValueKey(
    NtHandle keyHandle,
    UnicodeString* valueName,
    const void* titleIndex,
    std::uint32_t type,
    void* data,
    const void* dataSize) noexcept
{
    const auto fn = ResolveNtSetValueKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, valueName, titleIndex, type, data, dataSize);
}

/// @brief Native NT system call `NtThawRegistry` (Build 10.0.26340.10032 ref SSN 0x1D5, stack args = 0).
/// @return `NtStatus` (observed kernel codes: STATUS_PRIVILEGE_NOT_HELD).
/// @note Kernel stub: `ntoskrnl.exe!NtThawRegistry` (0x7EA1E0).
/// @note Ref SSN 0x1D5 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=0B, 0/0 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtThawRegistry (0x7EA1E0).
using TFnNtThawRegistry = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtThawRegistry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtThawRegistry, NativeError> ResolveNtThawRegistry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtThawRegistry>(s_cache, ModuleNames::NtDll, "NtThawRegistry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtThawRegistry() noexcept
{
    const auto fn = ResolveNtThawRegistry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Native NT system call `NtUnloadKey` (Build 10.0.26340.10032 ref SSN 0x1DB, stack args = 0).
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtUnloadKey` (0xA9D8A0).
/// @note Ref SSN 0x1DB (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtUnloadKey (0xA9D8A0).
/// @note Win32 callers: `kernelbase!RegUnLoadKeyA`, `kernelbase!RegUnLoadKeyW`
using TFnNtUnloadKey = NtStatus(CBNT_NTAPI*)(ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtUnloadKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUnloadKey, NativeError> ResolveNtUnloadKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUnloadKey>(s_cache, ModuleNames::NtDll, "NtUnloadKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtUnloadKey(ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtUnloadKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes);
}

/// @brief Native NT system call `NtUnloadKey2` (Build 10.0.26340.10032 ref SSN 0x1DC, stack args = 0).
/// @param targetKey [in] Native type `POBJECT_ATTRIBUTES`.
/// @param flags [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtUnloadKey2` (0x7EA290).
/// @note Ref SSN 0x1DC (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtUnloadKey2 (0x7EA290).
using TFnNtUnloadKey2 = NtStatus(CBNT_NTAPI*)(ObjectAttributes* targetKey, std::uint32_t flags);
/// @brief Dynamically resolves `NtUnloadKey2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUnloadKey2, NativeError> ResolveNtUnloadKey2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUnloadKey2>(s_cache, ModuleNames::NtDll, "NtUnloadKey2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtUnloadKey2(ObjectAttributes* targetKey, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUnloadKey2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetKey, flags);
}

/// @brief Native NT system call `NtUnloadKeyEx` (Build 10.0.26340.10032 ref SSN 0x1DD, stack args = 0).
/// @param targetKey [in] Native type `POBJECT_ATTRIBUTES`.
/// @param event [in,optional] Native type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtUnloadKeyEx` (0xAACDB0).
/// @note Ref SSN 0x1DD (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtUnloadKeyEx (0xAACDB0).
using TFnNtUnloadKeyEx = NtStatus(CBNT_NTAPI*)(ObjectAttributes* targetKey, NtHandle event);
/// @brief Dynamically resolves `NtUnloadKeyEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUnloadKeyEx, NativeError> ResolveNtUnloadKeyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUnloadKeyEx>(s_cache, ModuleNames::NtDll, "NtUnloadKeyEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtUnloadKeyEx(ObjectAttributes* targetKey, NtHandle event) noexcept
{
    const auto fn = ResolveNtUnloadKeyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetKey, event);
}

} // namespace CbNt::Native
