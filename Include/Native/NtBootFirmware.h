#pragma once

/// @file NtBootFirmware.h
/// @brief Boot/driver entries, EFI system environment variables, Plug & Play, drivers, and licensing.
/// @note Contains 26 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtAddBootEntry` (Build 10.0.26340.10032 ref SSN 0x6A, stack args = 0).
/// @param source [in] Native type `const void*`.
/// @param outputValue [in,out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_NOT_IMPLEMENTED).
/// @note Kernel stub: `ntoskrnl.exe!NtAddBootEntry` (0x7D60D0).
/// @note Ref SSN 0x6A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAddBootEntry (0x7D60D0).
using TFnNtAddBootEntry = NtStatus(CBNT_NTAPI*)(const void* source, std::uint32_t* outputValue);
/// @brief Dynamically resolves `NtAddBootEntry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAddBootEntry, NativeError> ResolveNtAddBootEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAddBootEntry>(s_cache, ModuleNames::NtDll, "NtAddBootEntry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAddBootEntry(const void* source, std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveNtAddBootEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, outputValue);
}

/// @brief Native NT system call `NtAddDriverEntry` (Build 10.0.26340.10032 ref SSN 0x6B, stack args = 0).
/// @param source [in] Native type `const void*`.
/// @param userBuffer [in,out] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_NOT_IMPLEMENTED).
/// @note Kernel stub: `ntoskrnl.exe!NtAddDriverEntry` (0x7D6100).
/// @note Ref SSN 0x6B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAddDriverEntry (0x7D6100).
using TFnNtAddDriverEntry = NtStatus(CBNT_NTAPI*)(const void* source, void* userBuffer);
/// @brief Dynamically resolves `NtAddDriverEntry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAddDriverEntry, NativeError> ResolveNtAddDriverEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAddDriverEntry>(s_cache, ModuleNames::NtDll, "NtAddDriverEntry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAddDriverEntry(const void* source, void* userBuffer) noexcept
{
    const auto fn = ResolveNtAddDriverEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, userBuffer);
}

/// @brief Native NT system call `NtDeleteBootEntry` (Build 10.0.26340.10032 ref SSN 0xD9, stack args = 0).
/// @param id [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_INVALID_PARAMETER, STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_VARIABLE_NOT_FOUND).
/// @note Kernel stub: `ntoskrnl.exe!NtDeleteBootEntry` (0x7D6130).
/// @note Ref SSN 0xD9 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDeleteBootEntry (0x7D6130).
using TFnNtDeleteBootEntry = NtStatus(CBNT_NTAPI*)(std::uint32_t id);
/// @brief Dynamically resolves `NtDeleteBootEntry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDeleteBootEntry, NativeError> ResolveNtDeleteBootEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDeleteBootEntry>(s_cache, ModuleNames::NtDll, "NtDeleteBootEntry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDeleteBootEntry(std::uint32_t id) noexcept
{
    const auto fn = ResolveNtDeleteBootEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(id);
}

/// @brief Native NT system call `NtDeleteDriverEntry` (Build 10.0.26340.10032 ref SSN 0xDA, stack args = 0).
/// @param id [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_INVALID_PARAMETER, STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_VARIABLE_NOT_FOUND).
/// @note Kernel stub: `ntoskrnl.exe!NtDeleteDriverEntry` (0x7D62C0).
/// @note Ref SSN 0xDA (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDeleteDriverEntry (0x7D62C0).
using TFnNtDeleteDriverEntry = NtStatus(CBNT_NTAPI*)(std::uint32_t id);
/// @brief Dynamically resolves `NtDeleteDriverEntry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDeleteDriverEntry, NativeError> ResolveNtDeleteDriverEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDeleteDriverEntry>(s_cache, ModuleNames::NtDll, "NtDeleteDriverEntry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDeleteDriverEntry(std::uint32_t id) noexcept
{
    const auto fn = ResolveNtDeleteDriverEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(id);
}

/// @brief Native NT system call `NtEnumerateBootEntries` (Build 10.0.26340.10032 ref SSN 0xE7, stack args = 0).
/// @param numberOfBytes [out] Native type `PVOID`.
/// @param userBuffer [in,out] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_BUFFER_SIZE, STATUS_INVALID_PARAMETER, STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD).
/// @note Kernel stub: `ntoskrnl.exe!NtEnumerateBootEntries` (0x99A210).
/// @note Ref SSN 0xE7 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtEnumerateBootEntries (0x99A210).
using TFnNtEnumerateBootEntries = NtStatus(CBNT_NTAPI*)(void* numberOfBytes, void* userBuffer);
/// @brief Dynamically resolves `NtEnumerateBootEntries` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtEnumerateBootEntries, NativeError> ResolveNtEnumerateBootEntries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtEnumerateBootEntries>(s_cache, ModuleNames::NtDll, "NtEnumerateBootEntries");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtEnumerateBootEntries(void* numberOfBytes, void* userBuffer) noexcept
{
    const auto fn = ResolveNtEnumerateBootEntries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(numberOfBytes, userBuffer);
}

/// @brief Native NT system call `NtEnumerateDriverEntries` (Build 10.0.26340.10032 ref SSN 0xE8, stack args = 0).
/// @param destination [out] Native type `PVOID`.
/// @param userBuffer [in,out] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtEnumerateDriverEntries` (0x7D6450).
/// @note Ref SSN 0xE8 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtEnumerateDriverEntries (0x7D6450).
using TFnNtEnumerateDriverEntries = NtStatus(CBNT_NTAPI*)(void* destination, void* userBuffer);
/// @brief Dynamically resolves `NtEnumerateDriverEntries` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtEnumerateDriverEntries, NativeError> ResolveNtEnumerateDriverEntries() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtEnumerateDriverEntries>(s_cache, ModuleNames::NtDll, "NtEnumerateDriverEntries");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtEnumerateDriverEntries(void* destination, void* userBuffer) noexcept
{
    const auto fn = ResolveNtEnumerateDriverEntries();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, userBuffer);
}

/// @brief Native NT system call `NtEnumerateSystemEnvironmentValuesEx` (Build 10.0.26340.10032 ref SSN 0xE9, stack args = 0).
/// @param informationClass [in] Native type `ULONG`.
/// @param buffer [out,optional] Native type `PVOID`.
/// @param bufferLength [in,out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtEnumerateSystemEnvironmentValuesEx` (0x7D68B0).
/// @note Ref SSN 0xE9 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtEnumerateSystemEnvironmentValuesEx (0x7D68B0).
using TFnNtEnumerateSystemEnvironmentValuesEx = NtStatus(CBNT_NTAPI*)(
    std::uint32_t informationClass,
    void* buffer,
    std::uint32_t* bufferLength);
/// @brief Dynamically resolves `NtEnumerateSystemEnvironmentValuesEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtEnumerateSystemEnvironmentValuesEx, NativeError> ResolveNtEnumerateSystemEnvironmentValuesEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtEnumerateSystemEnvironmentValuesEx>(s_cache, ModuleNames::NtDll, "NtEnumerateSystemEnvironmentValuesEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtEnumerateSystemEnvironmentValuesEx(
    std::uint32_t informationClass,
    void* buffer,
    std::uint32_t* bufferLength) noexcept
{
    const auto fn = ResolveNtEnumerateSystemEnvironmentValuesEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(informationClass, buffer, bufferLength);
}

/// @brief Native NT system call `NtFilterBootOption` (Build 10.0.26340.10032 ref SSN 0xEC, stack args = 1).
/// @param filterOperation [in] Native type `FILTER_BOOT_OPTION_OPERATION`.
/// @param objectType [in] Native type `ULONG`.
/// @param elementType [in] Native type `ULONG`.
/// @param data [in,optional] Native type `PVOID`.
/// @param dataSize [in] Native type `const void*`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INVALID_PARAMETER, STATUS_INVALID_PARAMETER_1, STATUS_NO_MEMORY, STATUS_SECUREBOOT_NOT_ENABLED, STATUS_SECUREBOOT_POLICY_VIOLATION).
/// @note Kernel stub: `ntoskrnl.exe!NtFilterBootOption` (0x7AA3A0).
/// @note Ref SSN 0xEC (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFilterBootOption (0x7AA3A0).
using TFnNtFilterBootOption = NtStatus(CBNT_NTAPI*)(
    FilterBootOptionOperation filterOperation,
    std::uint32_t objectType,
    std::uint32_t elementType,
    void* data,
    const void* dataSize);
/// @brief Dynamically resolves `NtFilterBootOption` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFilterBootOption, NativeError> ResolveNtFilterBootOption() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFilterBootOption>(s_cache, ModuleNames::NtDll, "NtFilterBootOption");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFilterBootOption(
    FilterBootOptionOperation filterOperation,
    std::uint32_t objectType,
    std::uint32_t elementType,
    void* data,
    const void* dataSize) noexcept
{
    const auto fn = ResolveNtFilterBootOption();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(filterOperation, objectType, elementType, data, dataSize);
}

/// @brief Native NT system call `NtLoadDriver` (Build 10.0.26340.10032 ref SSN 0x10E, stack args = 0).
/// @param userBuffer [in,out] Native type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtLoadDriver` (0xAAC010).
/// @note Ref SSN 0x10E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtLoadDriver (0xAAC010).
using TFnNtLoadDriver = NtStatus(CBNT_NTAPI*)(void* userBuffer);
/// @brief Dynamically resolves `NtLoadDriver` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtLoadDriver, NativeError> ResolveNtLoadDriver() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtLoadDriver>(s_cache, ModuleNames::NtDll, "NtLoadDriver");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtLoadDriver(void* userBuffer) noexcept
{
    const auto fn = ResolveNtLoadDriver();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userBuffer);
}

/// @brief Native NT system call `NtModifyBootEntry` (Build 10.0.26340.10032 ref SSN 0x120, stack args = 0).
/// @param source [in] Native type `const void*`.
/// @return `NtStatus` (observed kernel codes: STATUS_NOT_IMPLEMENTED).
/// @note Kernel stub: `ntoskrnl.exe!NtModifyBootEntry` (0x7D6B00).
/// @note Ref SSN 0x120 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtModifyBootEntry (0x7D6B00).
using TFnNtModifyBootEntry = NtStatus(CBNT_NTAPI*)(const void* source);
/// @brief Dynamically resolves `NtModifyBootEntry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModifyBootEntry, NativeError> ResolveNtModifyBootEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModifyBootEntry>(s_cache, ModuleNames::NtDll, "NtModifyBootEntry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtModifyBootEntry(const void* source) noexcept
{
    const auto fn = ResolveNtModifyBootEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source);
}

/// @brief Native NT system call `NtModifyDriverEntry` (Build 10.0.26340.10032 ref SSN 0x121, stack args = 0).
/// @param source [in] Native type `const void*`.
/// @return `NtStatus` (observed kernel codes: STATUS_NOT_IMPLEMENTED).
/// @note Kernel stub: `ntoskrnl.exe!NtModifyDriverEntry` (0x7D6B30).
/// @note Ref SSN 0x121 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtModifyDriverEntry (0x7D6B30).
using TFnNtModifyDriverEntry = NtStatus(CBNT_NTAPI*)(const void* source);
/// @brief Dynamically resolves `NtModifyDriverEntry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModifyDriverEntry, NativeError> ResolveNtModifyDriverEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModifyDriverEntry>(s_cache, ModuleNames::NtDll, "NtModifyDriverEntry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtModifyDriverEntry(const void* source) noexcept
{
    const auto fn = ResolveNtModifyDriverEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source);
}

/// @brief Native NT system call `NtPlugPlayControl` (Build 10.0.26340.10032 ref SSN 0x13E, stack args = 0).
/// @param pnPControlClass [in] Native type `ULONG`.
/// @param pnPControlData [in,out] Native type `PVOID`.
/// @param pnPControlDataLength [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_DELETE_PENDING, STATUS_INSUFFICIENT_RESOURCES, STATUS_INTERNAL_ERROR, STATUS_INVALID_PARAMETER_1, STATUS_INVALID_PARAMETER_MIX).
/// @note Kernel stub: `ntoskrnl.exe!NtPlugPlayControl` (0x9278D0).
/// @note Ref SSN 0x13E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtPlugPlayControl (0x9278D0).
using TFnNtPlugPlayControl = NtStatus(CBNT_NTAPI*)(
    std::uint32_t pnPControlClass,
    void* pnPControlData,
    std::uint32_t pnPControlDataLength);
/// @brief Dynamically resolves `NtPlugPlayControl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtPlugPlayControl, NativeError> ResolveNtPlugPlayControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtPlugPlayControl>(s_cache, ModuleNames::NtDll, "NtPlugPlayControl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtPlugPlayControl(
    std::uint32_t pnPControlClass,
    void* pnPControlData,
    std::uint32_t pnPControlDataLength) noexcept
{
    const auto fn = ResolveNtPlugPlayControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pnPControlClass, pnPControlData, pnPControlDataLength);
}

/// @brief Native NT system call `NtQueryBootEntryOrder` (Build 10.0.26340.10032 ref SSN 0x14B, stack args = 0).
/// @param ids [out,optional] Native type `PULONG`.
/// @param count [in,out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_VARIABLE_NOT_FOUND).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryBootEntryOrder` (0x99AEC0).
/// @note Ref SSN 0x14B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryBootEntryOrder (0x99AEC0).
using TFnNtQueryBootEntryOrder = NtStatus(CBNT_NTAPI*)(std::uint32_t* ids, std::uint32_t* count);
/// @brief Dynamically resolves `NtQueryBootEntryOrder` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryBootEntryOrder, NativeError> ResolveNtQueryBootEntryOrder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryBootEntryOrder>(s_cache, ModuleNames::NtDll, "NtQueryBootEntryOrder");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryBootEntryOrder(std::uint32_t* ids, std::uint32_t* count) noexcept
{
    const auto fn = ResolveNtQueryBootEntryOrder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ids, count);
}

/// @brief Native NT system call `NtQueryBootOptions` (Build 10.0.26340.10032 ref SSN 0x14C, stack args = 0).
/// @param bootOptions [out,optional] Native type `PVOID`.
/// @param bootOptionsLength [in,out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_VARIABLE_NOT_FOUND).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryBootOptions` (0xAAD6B0).
/// @note Ref SSN 0x14C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryBootOptions (0xAAD6B0).
using TFnNtQueryBootOptions = NtStatus(CBNT_NTAPI*)(void* bootOptions, std::uint32_t* bootOptionsLength);
/// @brief Dynamically resolves `NtQueryBootOptions` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryBootOptions, NativeError> ResolveNtQueryBootOptions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryBootOptions>(s_cache, ModuleNames::NtDll, "NtQueryBootOptions");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryBootOptions(void* bootOptions, std::uint32_t* bootOptionsLength) noexcept
{
    const auto fn = ResolveNtQueryBootOptions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bootOptions, bootOptionsLength);
}

/// @brief Native NT system call `NtQueryDriverEntryOrder` (Build 10.0.26340.10032 ref SSN 0x150, stack args = 0).
/// @param outputBuffer [in,out,optional] Native type `PVOID`.
/// @param returnLength [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_VARIABLE_NOT_FOUND).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryDriverEntryOrder` (0x7D6B60).
/// @note Ref SSN 0x150 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 1/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryDriverEntryOrder (0x7D6B60).
using TFnNtQueryDriverEntryOrder = NtStatus(CBNT_NTAPI*)(void* outputBuffer, std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryDriverEntryOrder` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryDriverEntryOrder, NativeError> ResolveNtQueryDriverEntryOrder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryDriverEntryOrder>(s_cache, ModuleNames::NtDll, "NtQueryDriverEntryOrder");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryDriverEntryOrder(void* outputBuffer, std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryDriverEntryOrder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, returnLength);
}

/// @brief Native NT system call `NtQueryLicenseValue` (Build 10.0.26340.10032 ref SSN 0x161, stack args = 1).
/// @param valueName [in] Native type `PUNICODE_STRING`.
/// @param type [out,optional] Native type `PULONG`.
/// @param data [out,optional] Native type `PVOID`.
/// @param dataSize [in] Native type `ULONG`.
/// @param resultDataSize [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_INVALID_PARAMETER, STATUS_NO_MEMORY, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQueryLicenseValue` (0x9590F0).
/// @note Ref SSN 0x161 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryLicenseValue (0x9590F0).
/// @note Win32 callers: `ntdll!RtlGetProductInfo`, `ntdll!RtlGetVersion`, `ntdll!RtlpGetDeviceFamilyInfoEnum`
using TFnNtQueryLicenseValue = NtStatus(CBNT_NTAPI*)(
    UnicodeString* valueName,
    std::uint32_t* type,
    void* data,
    std::uint32_t dataSize,
    std::uint32_t* resultDataSize);
/// @brief Dynamically resolves `NtQueryLicenseValue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryLicenseValue, NativeError> ResolveNtQueryLicenseValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryLicenseValue>(s_cache, ModuleNames::NtDll, "NtQueryLicenseValue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryLicenseValue(
    UnicodeString* valueName,
    std::uint32_t* type,
    void* data,
    std::uint32_t dataSize,
    std::uint32_t* resultDataSize) noexcept
{
    const auto fn = ResolveNtQueryLicenseValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(valueName, type, data, dataSize, resultDataSize);
}

/// @brief Native NT system call `NtQuerySystemEnvironmentValue` (Build 10.0.26340.10032 ref SSN 0x16D, stack args = 0).
/// @param variableName [in] Native type `PUNICODE_STRING`.
/// @param variableValue [out] Native type `PWSTR`.
/// @param valueLength [in] Native type `USHORT`.
/// @param returnLength [out,optional] Native type `PUSHORT`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_VIOLATION, STATUS_INSUFFICIENT_RESOURCES, STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtQuerySystemEnvironmentValue` (0x7D6E30).
/// @note Ref SSN 0x16D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQuerySystemEnvironmentValue (0x7D6E30).
using TFnNtQuerySystemEnvironmentValue = NtStatus(CBNT_NTAPI*)(
    UnicodeString* variableName,
    wchar_t* variableValue,
    std::uint16_t valueLength,
    std::uint16_t* returnLength);
/// @brief Dynamically resolves `NtQuerySystemEnvironmentValue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQuerySystemEnvironmentValue, NativeError> ResolveNtQuerySystemEnvironmentValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQuerySystemEnvironmentValue>(s_cache, ModuleNames::NtDll, "NtQuerySystemEnvironmentValue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQuerySystemEnvironmentValue(
    UnicodeString* variableName,
    wchar_t* variableValue,
    std::uint16_t valueLength,
    std::uint16_t* returnLength) noexcept
{
    const auto fn = ResolveNtQuerySystemEnvironmentValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(variableName, variableValue, valueLength, returnLength);
}

/// @brief Native NT system call `NtQuerySystemEnvironmentValueEx` (Build 10.0.26340.10032 ref SSN 0x16E, stack args = 1).
/// @param variableName [in] Native type `PUNICODE_STRING`.
/// @param vendorGuid [in] Native type `const GUID*`.
/// @param value [out,optional] Native type `PVOID`.
/// @param valueLength [in,out] Native type `PULONG`.
/// @param attributes [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_VIOLATION, STATUS_BUFFER_TOO_SMALL, STATUS_INSUFFICIENT_RESOURCES, STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQuerySystemEnvironmentValueEx` (0x99BD00).
/// @note Ref SSN 0x16E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQuerySystemEnvironmentValueEx (0x99BD00).
/// @note Win32 callers: `kernel32!GetFirmwareEnvironmentVariableExW`
using TFnNtQuerySystemEnvironmentValueEx = NtStatus(CBNT_NTAPI*)(
    UnicodeString* variableName,
    const GUID* vendorGuid,
    void* value,
    std::uint32_t* valueLength,
    std::uint32_t* attributes);
/// @brief Dynamically resolves `NtQuerySystemEnvironmentValueEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQuerySystemEnvironmentValueEx, NativeError> ResolveNtQuerySystemEnvironmentValueEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQuerySystemEnvironmentValueEx>(s_cache, ModuleNames::NtDll, "NtQuerySystemEnvironmentValueEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQuerySystemEnvironmentValueEx(
    UnicodeString* variableName,
    const GUID* vendorGuid,
    void* value,
    std::uint32_t* valueLength,
    std::uint32_t* attributes) noexcept
{
    const auto fn = ResolveNtQuerySystemEnvironmentValueEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(variableName, vendorGuid, value, valueLength, attributes);
}

/// @brief Native NT system call `NtSerializeBoot` (Build 10.0.26340.10032 ref SSN 0x196, stack args = 0).
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_PRIVILEGE_NOT_HELD).
/// @note Kernel stub: `ntoskrnl.exe!NtSerializeBoot` (0x845660).
/// @note Ref SSN 0x196 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=0B, 0/0 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSerializeBoot (0x845660).
using TFnNtSerializeBoot = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtSerializeBoot` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSerializeBoot, NativeError> ResolveNtSerializeBoot() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSerializeBoot>(s_cache, ModuleNames::NtDll, "NtSerializeBoot");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSerializeBoot() noexcept
{
    const auto fn = ResolveNtSerializeBoot();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Native NT system call `NtSetBootEntryOrder` (Build 10.0.26340.10032 ref SSN 0x197, stack args = 0).
/// @param ids [in] Native type `PULONG`.
/// @param count [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_VARIABLE_NOT_FOUND).
/// @note Kernel stub: `ntoskrnl.exe!NtSetBootEntryOrder` (0x999DC0).
/// @note Ref SSN 0x197 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetBootEntryOrder (0x999DC0).
using TFnNtSetBootEntryOrder = NtStatus(CBNT_NTAPI*)(std::uint32_t* ids, std::uint32_t count);
/// @brief Dynamically resolves `NtSetBootEntryOrder` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetBootEntryOrder, NativeError> ResolveNtSetBootEntryOrder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetBootEntryOrder>(s_cache, ModuleNames::NtDll, "NtSetBootEntryOrder");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetBootEntryOrder(std::uint32_t* ids, std::uint32_t count) noexcept
{
    const auto fn = ResolveNtSetBootEntryOrder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ids, count);
}

/// @brief Native NT system call `NtSetBootOptions` (Build 10.0.26340.10032 ref SSN 0x198, stack args = 0).
/// @param bootOptions [in] Native type `PVOID`.
/// @param fieldsToChange [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetBootOptions` (0x7D7130).
/// @note Ref SSN 0x198 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetBootOptions (0x7D7130).
using TFnNtSetBootOptions = NtStatus(CBNT_NTAPI*)(void* bootOptions, std::uint32_t fieldsToChange);
/// @brief Dynamically resolves `NtSetBootOptions` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetBootOptions, NativeError> ResolveNtSetBootOptions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetBootOptions>(s_cache, ModuleNames::NtDll, "NtSetBootOptions");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetBootOptions(void* bootOptions, std::uint32_t fieldsToChange) noexcept
{
    const auto fn = ResolveNtSetBootOptions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bootOptions, fieldsToChange);
}

/// @brief Native NT system call `NtSetDriverEntryOrder` (Build 10.0.26340.10032 ref SSN 0x1A0, stack args = 0).
/// @param ids [in] Native type `PULONG`.
/// @param count [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS, STATUS_VARIABLE_NOT_FOUND).
/// @note Kernel stub: `ntoskrnl.exe!NtSetDriverEntryOrder` (0x7D7310).
/// @note Ref SSN 0x1A0 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetDriverEntryOrder (0x7D7310).
using TFnNtSetDriverEntryOrder = NtStatus(CBNT_NTAPI*)(std::uint32_t* ids, std::uint32_t count);
/// @brief Dynamically resolves `NtSetDriverEntryOrder` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetDriverEntryOrder, NativeError> ResolveNtSetDriverEntryOrder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetDriverEntryOrder>(s_cache, ModuleNames::NtDll, "NtSetDriverEntryOrder");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetDriverEntryOrder(std::uint32_t* ids, std::uint32_t count) noexcept
{
    const auto fn = ResolveNtSetDriverEntryOrder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ids, count);
}

/// @brief Native NT system call `NtSetSystemEnvironmentValue` (Build 10.0.26340.10032 ref SSN 0x1BB, stack args = 0).
/// @param variableName [in] Native type `PUNICODE_STRING`.
/// @param variableValue [in] Native type `PUNICODE_STRING`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetSystemEnvironmentValue` (0x7D74D0).
/// @note Ref SSN 0x1BB (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetSystemEnvironmentValue (0x7D74D0).
using TFnNtSetSystemEnvironmentValue = NtStatus(CBNT_NTAPI*)(UnicodeString* variableName, UnicodeString* variableValue);
/// @brief Dynamically resolves `NtSetSystemEnvironmentValue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetSystemEnvironmentValue, NativeError> ResolveNtSetSystemEnvironmentValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetSystemEnvironmentValue>(s_cache, ModuleNames::NtDll, "NtSetSystemEnvironmentValue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetSystemEnvironmentValue(UnicodeString* variableName, UnicodeString* variableValue) noexcept
{
    const auto fn = ResolveNtSetSystemEnvironmentValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(variableName, variableValue);
}

/// @brief Native NT system call `NtSetSystemEnvironmentValueEx` (Build 10.0.26340.10032 ref SSN 0x1BC, stack args = 1).
/// @param variableName [in] Native type `PUNICODE_STRING`.
/// @param vendorGuid [in] Native type `const GUID*`.
/// @param value [in,optional] Native type `PVOID`.
/// @param valueLength [in] Native type `ULONG`.
/// @param attributes [in] Native type `ULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_ACCESS_VIOLATION, STATUS_INSUFFICIENT_RESOURCES, STATUS_NOT_IMPLEMENTED, STATUS_PRIVILEGE_NOT_HELD).
/// @note Kernel stub: `ntoskrnl.exe!NtSetSystemEnvironmentValueEx` (0x7D7810).
/// @note Ref SSN 0x1BC (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetSystemEnvironmentValueEx (0x7D7810).
/// @note Win32 callers: `kernel32!SetFirmwareEnvironmentVariableExW`
using TFnNtSetSystemEnvironmentValueEx = NtStatus(CBNT_NTAPI*)(
    UnicodeString* variableName,
    const GUID* vendorGuid,
    void* value,
    std::uint32_t valueLength,
    std::uint32_t attributes);
/// @brief Dynamically resolves `NtSetSystemEnvironmentValueEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetSystemEnvironmentValueEx, NativeError> ResolveNtSetSystemEnvironmentValueEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetSystemEnvironmentValueEx>(s_cache, ModuleNames::NtDll, "NtSetSystemEnvironmentValueEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetSystemEnvironmentValueEx(
    UnicodeString* variableName,
    const GUID* vendorGuid,
    void* value,
    std::uint32_t valueLength,
    std::uint32_t attributes) noexcept
{
    const auto fn = ResolveNtSetSystemEnvironmentValueEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(variableName, vendorGuid, value, valueLength, attributes);
}

/// @brief Native NT system call `NtUnloadDriver` (Build 10.0.26340.10032 ref SSN 0x1DA, stack args = 0).
/// @param inputBuffer [in] Native type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtUnloadDriver` (0xABCD40).
/// @note Ref SSN 0x1DA (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtUnloadDriver (0xABCD40).
using TFnNtUnloadDriver = NtStatus(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtUnloadDriver` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUnloadDriver, NativeError> ResolveNtUnloadDriver() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUnloadDriver>(s_cache, ModuleNames::NtDll, "NtUnloadDriver");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtUnloadDriver(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUnloadDriver();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Native NT system call `NtVdmControl` (Build 10.0.26340.10032 ref SSN 0x1E3, stack args = 0).
/// @param service [in] Native type `ULONG`.
/// @param serviceData [in,out,optional] Native type `PVOID`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `ntoskrnl.exe!NtVdmControl` (0x70C850) [ICF-folded with `NtWaitLowEventPair`].
/// @note Ref SSN 0x1E3 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtVdmControl (0x70C850) [ICF-folded with NtWaitLowEventPair].
using TFnNtVdmControl = NtStatus(CBNT_NTAPI*)(std::uint32_t service, void* serviceData);
/// @brief Dynamically resolves `NtVdmControl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtVdmControl, NativeError> ResolveNtVdmControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtVdmControl>(s_cache, ModuleNames::NtDll, "NtVdmControl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtVdmControl(std::uint32_t service, void* serviceData) noexcept
{
    const auto fn = ResolveNtVdmControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(service, serviceData);
}

} // namespace CbNt::Native
