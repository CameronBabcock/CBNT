#pragma once

/// @file NtRtlMisc.h
/// @brief ntdll remaining Rtl* utility, registry, time, version, diagnostics, and WMI exports.
/// @note Contains 312 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Exported ntdll routine `RtlAbortRXact` (clean-room binary inference, ordinal 710, RVA 0xFBD50).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlAbortRXact = NtStatus(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlAbortRXact` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAbortRXact, NativeError> ResolveRtlAbortRXact() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAbortRXact>(s_cache, ModuleNames::NtDll, "RtlAbortRXact");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAbortRXact(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlAbortRXact();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `RtlAbsoluteToSelfRelativeSD` (clean-room binary inference, ordinal 711, RVA 0xB1850).
/// @param sd [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `fwpuclnt!FwpmFilterAdd0`, `fwpuclnt!FwpmProviderContextAdd3`, `fwpuclnt!FwpmSubLayerAdd0`
using TFnRtlAbsoluteToSelfRelativeSD = NtStatus(CBNT_NTAPI*)(void* sd, ULongPtr parameter, ULongPtr parameter2);
/// @brief Dynamically resolves `RtlAbsoluteToSelfRelativeSD` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAbsoluteToSelfRelativeSD, NativeError> ResolveRtlAbsoluteToSelfRelativeSD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAbsoluteToSelfRelativeSD>(s_cache, ModuleNames::NtDll, "RtlAbsoluteToSelfRelativeSD");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAbsoluteToSelfRelativeSD(void* sd, ULongPtr parameter, ULongPtr parameter2) noexcept
{
    const auto fn = ResolveRtlAbsoluteToSelfRelativeSD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sd, parameter, parameter2);
}

/// @brief Exported ntdll routine `RtlAddActionToRXact` (clean-room binary inference, ordinal 730, RVA 0x102370).
/// @param objectPointer [in] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param inputBlock16 [in] Source type `const void*`.
/// @param inputBlock16Length [in] Source type `ULONG_PTR`.
/// @param source [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnRtlAddActionToRXact = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    ULongPtr parameter,
    const void* inputBlock16,
    ULongPtr inputBlock16Length,
    const void* source,
    SizeT length);
/// @brief Dynamically resolves `RtlAddActionToRXact` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddActionToRXact, NativeError> ResolveRtlAddActionToRXact() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddActionToRXact>(s_cache, ModuleNames::NtDll, "RtlAddActionToRXact");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddActionToRXact(
    void* objectPointer,
    ULongPtr parameter,
    const void* inputBlock16,
    ULongPtr inputBlock16Length,
    const void* source,
    SizeT length) noexcept
{
    const auto fn = ResolveRtlAddActionToRXact();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, parameter, inputBlock16, inputBlock16Length, source, length);
}

/// @brief Exported ntdll routine `RtlAddAttributeActionToRXact` (clean-room binary inference, ordinal 732, RVA 0x1023C0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param inputBlock16 [in] Source type `const void*`.
/// @param inputBlock16Length [in] Source type `ULONG_PTR`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param source [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=32B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
using TFnRtlAddAttributeActionToRXact = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    ULongPtr parameter,
    const void* inputBlock16,
    ULongPtr inputBlock16Length,
    void* objectPointer2,
    ULongPtr parameter2,
    const void* source,
    SizeT length);
/// @brief Dynamically resolves `RtlAddAttributeActionToRXact` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddAttributeActionToRXact, NativeError> ResolveRtlAddAttributeActionToRXact() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddAttributeActionToRXact>(s_cache, ModuleNames::NtDll, "RtlAddAttributeActionToRXact");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddAttributeActionToRXact(
    void* objectPointer,
    ULongPtr parameter,
    const void* inputBlock16,
    ULongPtr inputBlock16Length,
    void* objectPointer2,
    ULongPtr parameter2,
    const void* source,
    SizeT length) noexcept
{
    const auto fn = ResolveRtlAddAttributeActionToRXact();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, parameter, inputBlock16, inputBlock16Length, objectPointer2, parameter2, source, length);
}

/// @brief Exported ntdll routine `RtlAddFunctionTable` (SDK-verified, ordinal 737, RVA 0xF0420).
/// @param functionTable [in] Source type `PVOID`.
/// @param entryCount [in] Source type `DWORD`.
/// @param baseAddress [in] Source type `DWORD64`.
/// @return `NtBoolean`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtQuerySystemTime`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnRtlAddFunctionTable = NtBoolean(__cdecl*)(void* functionTable, std::uint32_t entryCount, std::uint64_t baseAddress);
/// @brief Dynamically resolves `RtlAddFunctionTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddFunctionTable, NativeError> ResolveRtlAddFunctionTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddFunctionTable>(s_cache, ModuleNames::NtDll, "RtlAddFunctionTable");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlAddFunctionTable(void* functionTable, std::uint32_t entryCount, std::uint64_t baseAddress) noexcept
{
    const auto fn = ResolveRtlAddFunctionTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(functionTable, entryCount, baseAddress);
}

/// @brief Exported ntdll routine `RtlAddGrowableFunctionTable` (SDK-verified, ordinal 738, RVA 0x660F0).
/// @param dynamicTable [out] Source type `PVOID*`.
/// @param functionTable [in] Source type `PRUNTIME_FUNCTION`.
/// @param entryCount [in] Source type `DWORD`.
/// @param maximumEntryCount [in] Source type `DWORD`.
/// @param rangeBase [in] Source type `ULONG_PTR`.
/// @param rangeEnd [in] Source type `ULONG_PTR`.
/// @return `std::uint32_t`.
/// @note Kernel path: `NtQuerySystemTime`, `NtSetInformationProcess`
using TFnRtlAddGrowableFunctionTable = std::uint32_t(CBNT_NTAPI*)(
    void** dynamicTable,
    void* functionTable,
    std::uint32_t entryCount,
    std::uint32_t maximumEntryCount,
    ULongPtr rangeBase,
    ULongPtr rangeEnd);
/// @brief Dynamically resolves `RtlAddGrowableFunctionTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddGrowableFunctionTable, NativeError> ResolveRtlAddGrowableFunctionTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddGrowableFunctionTable>(s_cache, ModuleNames::NtDll, "RtlAddGrowableFunctionTable");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlAddGrowableFunctionTable(
    void** dynamicTable,
    void* functionTable,
    std::uint32_t entryCount,
    std::uint32_t maximumEntryCount,
    ULongPtr rangeBase,
    ULongPtr rangeEnd) noexcept
{
    const auto fn = ResolveRtlAddGrowableFunctionTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dynamicTable, functionTable, entryCount, maximumEntryCount, rangeBase, rangeEnd);
}

/// @brief Exported ntdll routine `RtlAddIntegrityLabelToBoundaryDescriptor` (clean-room binary inference, ordinal 739, RVA 0x112BE0).
/// @param boundaryDescriptor [in] Source type `PVOID`.
/// @param integrityLabel [in] Source type `PSID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!AddIntegrityLabelToBoundaryDescriptor`
using TFnRtlAddIntegrityLabelToBoundaryDescriptor = void(CBNT_NTAPI*)(void* boundaryDescriptor, void* integrityLabel);
/// @brief Dynamically resolves `RtlAddIntegrityLabelToBoundaryDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddIntegrityLabelToBoundaryDescriptor, NativeError> ResolveRtlAddIntegrityLabelToBoundaryDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddIntegrityLabelToBoundaryDescriptor>(s_cache, ModuleNames::NtDll, "RtlAddIntegrityLabelToBoundaryDescriptor");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlAddIntegrityLabelToBoundaryDescriptor(void* boundaryDescriptor, void* integrityLabel) noexcept
{
    const auto fn = ResolveRtlAddIntegrityLabelToBoundaryDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(boundaryDescriptor, integrityLabel);
    return {};
}

/// @brief Exported ntdll routine `RtlAddSIDToBoundaryDescriptor` (clean-room binary inference, ordinal 747, RVA 0x102950).
/// @param boundaryDescriptor [in] Source type `PVOID`.
/// @param requiredSid [in] Source type `PSID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AddSIDToBoundaryDescriptor`
using TFnRtlAddSIDToBoundaryDescriptor = void(CBNT_NTAPI*)(void* boundaryDescriptor, void* requiredSid);
/// @brief Dynamically resolves `RtlAddSIDToBoundaryDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddSIDToBoundaryDescriptor, NativeError> ResolveRtlAddSIDToBoundaryDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddSIDToBoundaryDescriptor>(s_cache, ModuleNames::NtDll, "RtlAddSIDToBoundaryDescriptor");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlAddSIDToBoundaryDescriptor(void* boundaryDescriptor, void* requiredSid) noexcept
{
    const auto fn = ResolveRtlAddSIDToBoundaryDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(boundaryDescriptor, requiredSid);
    return {};
}

/// @brief Exported ntdll routine `RtlAllocateHandle` (clean-room binary inference, ordinal 756, RVA 0xA3380).
/// @param inputBuffer [in] Source type `const ULONG*`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`
/// @note Win32 callers: `kernelbase!GlobalAlloc`, `kernelbase!GlobalReAlloc`, `kernelbase!LocalAlloc`
using TFnRtlAllocateHandle = void*(CBNT_NTAPI*)(const std::uint32_t* inputBuffer, void* outputPointer);
/// @brief Dynamically resolves `RtlAllocateHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAllocateHandle, NativeError> ResolveRtlAllocateHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAllocateHandle>(s_cache, ModuleNames::NtDll, "RtlAllocateHandle");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlAllocateHandle(const std::uint32_t* inputBuffer, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlAllocateHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, outputPointer);
}

/// @brief Exported ntdll routine `RtlApplicationVerifierStop` (manual-audited, ordinal 769, RVA 0x137FF0).
/// @param code [in] Source type `ULONG_PTR`.
/// @param message [in] Source type `PCSTR`.
/// @param verifierParameter1 [in,out] Source type `PVOID`.
/// @param description1 [in,out] Source type `PCSTR`.
/// @param verifierParameter2 [in] Source type `PVOID`.
/// @param description2 [in] Source type `PCSTR`.
/// @param verifierParameter3 [in] Source type `PVOID`.
/// @param description3 [in] Source type `PCSTR`.
/// @param verifierParameter4 [in] Source type `PVOID`.
/// @param description4 [in] Source type `PCSTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=40B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`
/// @note Win32 callers: `combase!CoMarshalInterface`, `combase!CoUnmarshalInterface`
using TFnRtlApplicationVerifierStop = void(CBNT_NTAPI*)(
    ULongPtr code,
    const char* message,
    void* verifierParameter1,
    const char* description1,
    void* verifierParameter2,
    const char* description2,
    void* verifierParameter3,
    const char* description3,
    void* verifierParameter4,
    const char* description4);
/// @brief Dynamically resolves `RtlApplicationVerifierStop` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlApplicationVerifierStop, NativeError> ResolveRtlApplicationVerifierStop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlApplicationVerifierStop>(s_cache, ModuleNames::NtDll, "RtlApplicationVerifierStop");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlApplicationVerifierStop(
    ULongPtr code,
    const char* message,
    void* verifierParameter1,
    const char* description1,
    void* verifierParameter2,
    const char* description2,
    void* verifierParameter3,
    const char* description3,
    void* verifierParameter4,
    const char* description4) noexcept
{
    const auto fn = ResolveRtlApplicationVerifierStop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(code, message, verifierParameter1, description1, verifierParameter2, description2, verifierParameter3, description3, verifierParameter4, description4);
    return {};
}

/// @brief Exported ntdll routine `RtlApplyRXact` (clean-room binary inference, ordinal 770, RVA 0xFBA80).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtDeleteKey`, `NtDeleteValueKey`, `NtFlushKey`, `NtOpenKey`, `NtSetValueKey`
using TFnRtlApplyRXact = NtStatus(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlApplyRXact` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlApplyRXact, NativeError> ResolveRtlApplyRXact() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlApplyRXact>(s_cache, ModuleNames::NtDll, "RtlApplyRXact");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlApplyRXact(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlApplyRXact();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `RtlApplyRXactNoFlush` (clean-room binary inference, ordinal 771, RVA 0xFBB60).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtDeleteKey`, `NtOpenKey`, `NtSetValueKey`
using TFnRtlApplyRXactNoFlush = NtStatus(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlApplyRXactNoFlush` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlApplyRXactNoFlush, NativeError> ResolveRtlApplyRXactNoFlush() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlApplyRXactNoFlush>(s_cache, ModuleNames::NtDll, "RtlApplyRXactNoFlush");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlApplyRXactNoFlush(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlApplyRXactNoFlush();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `RtlAppxIsFileOwnedByTrustedInstaller` (clean-room binary inference, ordinal 772, RVA 0x137B50).
/// @param handle [in] Source type `HANDLE`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQuerySecurityObject`
using TFnRtlAppxIsFileOwnedByTrustedInstaller = NtStatus(CBNT_NTAPI*)(NtHandle handle, void* outputPointer);
/// @brief Dynamically resolves `RtlAppxIsFileOwnedByTrustedInstaller` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAppxIsFileOwnedByTrustedInstaller, NativeError> ResolveRtlAppxIsFileOwnedByTrustedInstaller() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAppxIsFileOwnedByTrustedInstaller>(s_cache, ModuleNames::NtDll, "RtlAppxIsFileOwnedByTrustedInstaller");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAppxIsFileOwnedByTrustedInstaller(NtHandle handle, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlAppxIsFileOwnedByTrustedInstaller();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, outputPointer);
}

/// @brief Exported ntdll routine `RtlAreAllAccessesGranted` (clean-room binary inference, ordinal 773, RVA 0xEDDF0).
/// @param grantedAccess [in] Source type `ULONG`.
/// @param desiredAccess [in] Source type `ULONG`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AreAllAccessesGranted`
using TFnRtlAreAllAccessesGranted = NtBoolean(CBNT_NTAPI*)(std::uint32_t grantedAccess, std::uint32_t desiredAccess);
/// @brief Dynamically resolves `RtlAreAllAccessesGranted` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAreAllAccessesGranted, NativeError> ResolveRtlAreAllAccessesGranted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAreAllAccessesGranted>(s_cache, ModuleNames::NtDll, "RtlAreAllAccessesGranted");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlAreAllAccessesGranted(std::uint32_t grantedAccess, std::uint32_t desiredAccess) noexcept
{
    const auto fn = ResolveRtlAreAllAccessesGranted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(grantedAccess, desiredAccess);
}

/// @brief Exported ntdll routine `RtlAreAnyAccessesGranted` (clean-room binary inference, ordinal 774, RVA 0x10E870).
/// @param grantedAccess [in] Source type `ULONG`.
/// @param desiredAccess [in] Source type `ULONG`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AreAnyAccessesGranted`
using TFnRtlAreAnyAccessesGranted = NtBoolean(CBNT_NTAPI*)(std::uint32_t grantedAccess, std::uint32_t desiredAccess);
/// @brief Dynamically resolves `RtlAreAnyAccessesGranted` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAreAnyAccessesGranted, NativeError> ResolveRtlAreAnyAccessesGranted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAreAnyAccessesGranted>(s_cache, ModuleNames::NtDll, "RtlAreAnyAccessesGranted");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlAreAnyAccessesGranted(std::uint32_t grantedAccess, std::uint32_t desiredAccess) noexcept
{
    const auto fn = ResolveRtlAreAnyAccessesGranted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(grantedAccess, desiredAccess);
}

/// @brief Exported ntdll routine `RtlAreBitsClear` (clean-room binary inference, ordinal 775, RVA 0xF8A80).
/// @param objectPointer [in] Source type `PVOID`.
/// @param inputBufferLength [in] Source type `ULONG_PTR`.
/// @param mode [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlAreBitsClear = NtBoolean(CBNT_NTAPI*)(void* objectPointer, ULongPtr inputBufferLength, ULongPtr mode);
/// @brief Dynamically resolves `RtlAreBitsClear` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAreBitsClear, NativeError> ResolveRtlAreBitsClear() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAreBitsClear>(s_cache, ModuleNames::NtDll, "RtlAreBitsClear");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlAreBitsClear(void* objectPointer, ULongPtr inputBufferLength, ULongPtr mode) noexcept
{
    const auto fn = ResolveRtlAreBitsClear();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, inputBufferLength, mode);
}

/// @brief Exported ntdll routine `RtlAreBitsClearEx` (clean-room binary inference, ordinal 776, RVA 0xECF90).
/// @param inputBuffer [in] Source type `PVOID`.
/// @param inputBufferLength [in] Source type `ULONG_PTR`.
/// @param mode [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlAreBitsClearEx = NtBoolean(CBNT_NTAPI*)(void* inputBuffer, ULongPtr inputBufferLength, ULongPtr mode);
/// @brief Dynamically resolves `RtlAreBitsClearEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAreBitsClearEx, NativeError> ResolveRtlAreBitsClearEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAreBitsClearEx>(s_cache, ModuleNames::NtDll, "RtlAreBitsClearEx");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlAreBitsClearEx(void* inputBuffer, ULongPtr inputBufferLength, ULongPtr mode) noexcept
{
    const auto fn = ResolveRtlAreBitsClearEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBufferLength, mode);
}

/// @brief Exported ntdll routine `RtlAreBitsSet` (clean-room binary inference, ordinal 777, RVA 0xF46D0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @param mode [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlAreBitsSet = NtBoolean(CBNT_NTAPI*)(void* objectPointer, ULongPtr flags, ULongPtr mode);
/// @brief Dynamically resolves `RtlAreBitsSet` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAreBitsSet, NativeError> ResolveRtlAreBitsSet() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAreBitsSet>(s_cache, ModuleNames::NtDll, "RtlAreBitsSet");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlAreBitsSet(void* objectPointer, ULongPtr flags, ULongPtr mode) noexcept
{
    const auto fn = ResolveRtlAreBitsSet();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, flags, mode);
}

/// @brief Exported ntdll routine `RtlAssert` (clean-room binary inference, ordinal 779, RVA 0xF0A00).
/// @param assertContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTerminateProcess`, `NtTerminateThread`
using TFnRtlAssert = void(CBNT_NTAPI*)(
    ULongPtr assertContext,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3);
/// @brief Dynamically resolves `RtlAssert` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAssert, NativeError> ResolveRtlAssert() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAssert>(s_cache, ModuleNames::NtDll, "RtlAssert");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlAssert(
    ULongPtr assertContext,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3) noexcept
{
    const auto fn = ResolveRtlAssert();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(assertContext, parameter, parameter2, parameter3);
    return {};
}

/// @brief Exported ntdll routine `RtlCallEnclave` (clean-room binary inference, ordinal 784, RVA 0x16A5E0).
/// @param routine [in] Source type `PVOID`.
/// @param parameter [in] Source type `PVOID`.
/// @param waitForThread [in] Source type `BOOL`.
/// @param returnValue [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtCallEnclave`
using TFnRtlCallEnclave = void(CBNT_NTAPI*)(void* routine, void* parameter, WinBool waitForThread, void* returnValue);
/// @brief Dynamically resolves `RtlCallEnclave` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCallEnclave, NativeError> ResolveRtlCallEnclave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCallEnclave>(s_cache, ModuleNames::NtDll, "RtlCallEnclave");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCallEnclave(void* routine, void* parameter, WinBool waitForThread, void* returnValue) noexcept
{
    const auto fn = ResolveRtlCallEnclave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(routine, parameter, waitForThread, returnValue);
    return {};
}

/// @brief Exported ntdll routine `RtlCallEnclaveReturn` (clean-room binary inference, ordinal 785, RVA 0x16A64B).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtCallEnclave`
using TFnRtlCallEnclaveReturn = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlCallEnclaveReturn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCallEnclaveReturn, NativeError> ResolveRtlCallEnclaveReturn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCallEnclaveReturn>(s_cache, ModuleNames::NtDll, "RtlCallEnclaveReturn");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCallEnclaveReturn() noexcept
{
    const auto fn = ResolveRtlCallEnclaveReturn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlCanonicalizeDomainName` (clean-room binary inference, ordinal 787, RVA 0xBD300).
/// @param objectPointer [in] Source type `PVOID`.
/// @param length [in,optional] Source type `SIZE_T`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlCanonicalizeDomainName = NtStatus(CBNT_NTAPI*)(void* objectPointer, SizeT length, ULongPtr parameter);
/// @brief Dynamically resolves `RtlCanonicalizeDomainName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCanonicalizeDomainName, NativeError> ResolveRtlCanonicalizeDomainName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCanonicalizeDomainName>(s_cache, ModuleNames::NtDll, "RtlCanonicalizeDomainName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCanonicalizeDomainName(void* objectPointer, SizeT length, ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlCanonicalizeDomainName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, length, parameter);
}

/// @brief Exported ntdll routine `RtlCheckBootStatusIntegrity` (clean-room binary inference, ordinal 794, RVA 0x1437E0).
/// @param fileHandle [in] Source type `HANDLE`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtReadFile`
using TFnRtlCheckBootStatusIntegrity = NtStatus(CBNT_NTAPI*)(NtHandle fileHandle, void* outputPointer);
/// @brief Dynamically resolves `RtlCheckBootStatusIntegrity` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCheckBootStatusIntegrity, NativeError> ResolveRtlCheckBootStatusIntegrity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCheckBootStatusIntegrity>(s_cache, ModuleNames::NtDll, "RtlCheckBootStatusIntegrity");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCheckBootStatusIntegrity(NtHandle fileHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCheckBootStatusIntegrity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, outputPointer);
}

/// @brief Exported ntdll routine `RtlCheckPortableOperatingSystem` (clean-room binary inference, ordinal 796, RVA 0xDCEF0).
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`
using TFnRtlCheckPortableOperatingSystem = NtStatus(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `RtlCheckPortableOperatingSystem` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCheckPortableOperatingSystem, NativeError> ResolveRtlCheckPortableOperatingSystem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCheckPortableOperatingSystem>(s_cache, ModuleNames::NtDll, "RtlCheckPortableOperatingSystem");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCheckPortableOperatingSystem(void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCheckPortableOperatingSystem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Exported ntdll routine `RtlCheckRegistryKey` (clean-room binary inference, ordinal 797, RVA 0xDD400).
/// @param locale [in] Source type `ULONG_PTR`.
/// @param sourceString [in,optional] Source type `PCWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtOpenKey`
using TFnRtlCheckRegistryKey = NtStatus(CBNT_NTAPI*)(ULongPtr locale, const wchar_t* sourceString);
/// @brief Dynamically resolves `RtlCheckRegistryKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCheckRegistryKey, NativeError> ResolveRtlCheckRegistryKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCheckRegistryKey>(s_cache, ModuleNames::NtDll, "RtlCheckRegistryKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCheckRegistryKey(ULongPtr locale, const wchar_t* sourceString) noexcept
{
    const auto fn = ResolveRtlCheckRegistryKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(locale, sourceString);
}

/// @brief Exported ntdll routine `RtlCheckSystemBootStatusIntegrity` (clean-room binary inference, ordinal 799, RVA 0x10CB40).
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtPowerInformation`
using TFnRtlCheckSystemBootStatusIntegrity = NtStatus(CBNT_NTAPI*)(ULongPtr enabled);
/// @brief Dynamically resolves `RtlCheckSystemBootStatusIntegrity` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCheckSystemBootStatusIntegrity, NativeError> ResolveRtlCheckSystemBootStatusIntegrity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCheckSystemBootStatusIntegrity>(s_cache, ModuleNames::NtDll, "RtlCheckSystemBootStatusIntegrity");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCheckSystemBootStatusIntegrity(ULongPtr enabled) noexcept
{
    const auto fn = ResolveRtlCheckSystemBootStatusIntegrity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled);
}

/// @brief Exported ntdll routine `RtlCleanUpTEBLangLists` (clean-room binary inference, ordinal 803, RVA 0xE89E0).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlCleanUpTEBLangLists = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlCleanUpTEBLangLists` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCleanUpTEBLangLists, NativeError> ResolveRtlCleanUpTEBLangLists() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCleanUpTEBLangLists>(s_cache, ModuleNames::NtDll, "RtlCleanUpTEBLangLists");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCleanUpTEBLangLists() noexcept
{
    const auto fn = ResolveRtlCleanUpTEBLangLists();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlClearAllBits` (clean-room binary inference, ordinal 804, RVA 0xEF1A0).
/// @param allBits [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlClearAllBits = void(CBNT_NTAPI*)(ULongPtr allBits);
/// @brief Dynamically resolves `RtlClearAllBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlClearAllBits, NativeError> ResolveRtlClearAllBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlClearAllBits>(s_cache, ModuleNames::NtDll, "RtlClearAllBits");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlClearAllBits(ULongPtr allBits) noexcept
{
    const auto fn = ResolveRtlClearAllBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(allBits);
    return {};
}

/// @brief Exported ntdll routine `RtlClearAllBitsEx` (clean-room binary inference, ordinal 805, RVA 0x141DE0).
/// @param allBits [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlClearAllBitsEx = void(CBNT_NTAPI*)(ULongPtr allBits);
/// @brief Dynamically resolves `RtlClearAllBitsEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlClearAllBitsEx, NativeError> ResolveRtlClearAllBitsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlClearAllBitsEx>(s_cache, ModuleNames::NtDll, "RtlClearAllBitsEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlClearAllBitsEx(ULongPtr allBits) noexcept
{
    const auto fn = ResolveRtlClearAllBitsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(allBits);
    return {};
}

/// @brief Exported ntdll routine `RtlClearBit` (clean-room binary inference, ordinal 806, RVA 0xFBE30).
/// @param objectPointer [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlClearBit = void(CBNT_NTAPI*)(void* objectPointer, ULongPtr flags);
/// @brief Dynamically resolves `RtlClearBit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlClearBit, NativeError> ResolveRtlClearBit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlClearBit>(s_cache, ModuleNames::NtDll, "RtlClearBit");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlClearBit(void* objectPointer, ULongPtr flags) noexcept
{
    const auto fn = ResolveRtlClearBit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer, flags);
    return {};
}

/// @brief Exported ntdll routine `RtlClearBitEx` (clean-room binary inference, ordinal 807, RVA 0x141E10).
/// @param objectPointer [in] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlClearBitEx = void(CBNT_NTAPI*)(void* objectPointer, ULongPtr parameter);
/// @brief Dynamically resolves `RtlClearBitEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlClearBitEx, NativeError> ResolveRtlClearBitEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlClearBitEx>(s_cache, ModuleNames::NtDll, "RtlClearBitEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlClearBitEx(void* objectPointer, ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlClearBitEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer, parameter);
    return {};
}

/// @brief Exported ntdll routine `RtlClearBits` (clean-room binary inference, ordinal 808, RVA 0xC8F60).
/// @param bitMapHeader [in,out] Source type `PRTL_BITMAP`.
/// @param startingIndex [in] Source type `ULONG`.
/// @param numberOfBits [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlClearBits = void(CBNT_NTAPI*)(
    RtlBitmap* bitMapHeader,
    std::uint32_t startingIndex,
    std::uint32_t numberOfBits);
/// @brief Dynamically resolves `RtlClearBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlClearBits, NativeError> ResolveRtlClearBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlClearBits>(s_cache, ModuleNames::NtDll, "RtlClearBits");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlClearBits(
    RtlBitmap* bitMapHeader,
    std::uint32_t startingIndex,
    std::uint32_t numberOfBits) noexcept
{
    const auto fn = ResolveRtlClearBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(bitMapHeader, startingIndex, numberOfBits);
    return {};
}

/// @brief Exported ntdll routine `RtlClearBitsEx` (clean-room binary inference, ordinal 809, RVA 0x141E20).
/// @param bitMapHeader [in,out] Source type `PRTL_BITMAP`.
/// @param startingIndex [in] Source type `ULONG`.
/// @param numberOfBits [in,optional] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlClearBitsEx = void(CBNT_NTAPI*)(
    RtlBitmap* bitMapHeader,
    std::uint32_t startingIndex,
    std::uint32_t numberOfBits);
/// @brief Dynamically resolves `RtlClearBitsEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlClearBitsEx, NativeError> ResolveRtlClearBitsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlClearBitsEx>(s_cache, ModuleNames::NtDll, "RtlClearBitsEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlClearBitsEx(
    RtlBitmap* bitMapHeader,
    std::uint32_t startingIndex,
    std::uint32_t numberOfBits) noexcept
{
    const auto fn = ResolveRtlClearBitsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(bitMapHeader, startingIndex, numberOfBits);
    return {};
}

/// @brief Exported ntdll routine `RtlCommitDebugInfo` (clean-room binary inference, ordinal 815, RVA 0x10CB20).
/// @param debugInfoContext [in] Source type `ULONG_PTR`.
/// @param size [in] Source type `SIZE_T`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`
using TFnRtlCommitDebugInfo = void(CBNT_NTAPI*)(ULongPtr debugInfoContext, SizeT size);
/// @brief Dynamically resolves `RtlCommitDebugInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCommitDebugInfo, NativeError> ResolveRtlCommitDebugInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCommitDebugInfo>(s_cache, ModuleNames::NtDll, "RtlCommitDebugInfo");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCommitDebugInfo(ULongPtr debugInfoContext, SizeT size) noexcept
{
    const auto fn = ResolveRtlCommitDebugInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(debugInfoContext, size);
    return {};
}

/// @brief Exported ntdll routine `RtlCompareAltitudes` (clean-room binary inference, ordinal 818, RVA 0x1485F0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlCompareAltitudes = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlCompareAltitudes` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCompareAltitudes, NativeError> ResolveRtlCompareAltitudes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCompareAltitudes>(s_cache, ModuleNames::NtDll, "RtlCompareAltitudes");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCompareAltitudes(void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlCompareAltitudes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `RtlCompareExchangePointerMapping` (PDB-IPI-verified, ordinal 819, RVA 0x1487E0).
/// @param buffer [in,out] Source type `PVOID`.
/// @param buffer2 [in,out] Source type `PVOID`.
/// @param voidconst [in,out,optional] Source type `PVOID`.
/// @param outputPointer [in,out,optional] Source type `void**`.
/// @return `NtStatus`.
using TFnRtlCompareExchangePointerMapping = NtStatus(CBNT_NTAPI*)(void* buffer, void* buffer2, void* voidconst, void** outputPointer);
/// @brief Dynamically resolves `RtlCompareExchangePointerMapping` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCompareExchangePointerMapping, NativeError> ResolveRtlCompareExchangePointerMapping() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCompareExchangePointerMapping>(s_cache, ModuleNames::NtDll, "RtlCompareExchangePointerMapping");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCompareExchangePointerMapping(void* buffer, void* buffer2, void* voidconst, void** outputPointer) noexcept
{
    const auto fn = ResolveRtlCompareExchangePointerMapping();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, buffer2, voidconst, outputPointer);
}

/// @brief Exported ntdll routine `RtlCompareExchangePropertyStore` (PDB-IPI-verified, ordinal 820, RVA 0x148930).
/// @param guid [in] Source type `const GUID*`.
/// @param size [in] Source type `SIZE_T`.
/// @param unsignedlonglong2 [in,optional] Source type `const ULONG64*`.
/// @param outputPointer [in,out,optional] Source type `ULONG64*`.
/// @return `NtStatus`.
using TFnRtlCompareExchangePropertyStore = NtStatus(CBNT_NTAPI*)(
    const GUID* guid,
    SizeT size,
    const std::uint64_t* unsignedlonglong2,
    std::uint64_t* outputPointer);
/// @brief Dynamically resolves `RtlCompareExchangePropertyStore` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCompareExchangePropertyStore, NativeError> ResolveRtlCompareExchangePropertyStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCompareExchangePropertyStore>(s_cache, ModuleNames::NtDll, "RtlCompareExchangePropertyStore");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCompareExchangePropertyStore(
    const GUID* guid,
    SizeT size,
    const std::uint64_t* unsignedlonglong2,
    std::uint64_t* outputPointer) noexcept
{
    const auto fn = ResolveRtlCompareExchangePropertyStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(guid, size, unsignedlonglong2, outputPointer);
}

/// @brief Exported ntdll routine `RtlConnectToSm` (clean-room binary inference, ordinal 831, RVA 0x10A710).
/// @param objectAttributes [in,optional] Source type `POBJECT_ATTRIBUTES`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param portHandle [out] Source type `PHANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlpcConnectPort`
using TFnRtlConnectToSm = NtStatus(CBNT_NTAPI*)(
    ObjectAttributes* objectAttributes,
    ULongPtr parameter,
    ULongPtr enabled,
    NtHandle* portHandle);
/// @brief Dynamically resolves `RtlConnectToSm` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlConnectToSm, NativeError> ResolveRtlConnectToSm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlConnectToSm>(s_cache, ModuleNames::NtDll, "RtlConnectToSm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlConnectToSm(
    ObjectAttributes* objectAttributes,
    ULongPtr parameter,
    ULongPtr enabled,
    NtHandle* portHandle) noexcept
{
    const auto fn = ResolveRtlConnectToSm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, parameter, enabled, portHandle);
}

/// @brief Exported ntdll routine `RtlConvertExclusiveToShared` (clean-room binary inference, ordinal 837, RVA 0x107AD0).
/// @param outputBuffer [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtReleaseSemaphore`
using TFnRtlConvertExclusiveToShared = NtStatus(CBNT_NTAPI*)(ULongPtr outputBuffer);
/// @brief Dynamically resolves `RtlConvertExclusiveToShared` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlConvertExclusiveToShared, NativeError> ResolveRtlConvertExclusiveToShared() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlConvertExclusiveToShared>(s_cache, ModuleNames::NtDll, "RtlConvertExclusiveToShared");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlConvertExclusiveToShared(ULongPtr outputBuffer) noexcept
{
    const auto fn = ResolveRtlConvertExclusiveToShared();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer);
}

/// @brief Exported ntdll routine `RtlConvertHostPerfCounterToPerfCounter` (manual-audited, ordinal 838, RVA 0x106620).
/// @param hostPerfCounter [in] Source type `ULONGLONG`.
/// @param reserved [in] Source type `ULONGLONG`.
/// @param perfCounter [out,optional] Source type `PULONGLONG`.
/// @return `NtStatus`.
/// @note SysWOW64 ret 14h (8+8+4 = 20B = 3 params).
using TFnRtlConvertHostPerfCounterToPerfCounter = NtStatus(CBNT_NTAPI*)(
    std::uint64_t hostPerfCounter,
    std::uint64_t reserved,
    std::uint64_t* perfCounter);
/// @brief Dynamically resolves `RtlConvertHostPerfCounterToPerfCounter` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlConvertHostPerfCounterToPerfCounter, NativeError> ResolveRtlConvertHostPerfCounterToPerfCounter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlConvertHostPerfCounterToPerfCounter>(s_cache, ModuleNames::NtDll, "RtlConvertHostPerfCounterToPerfCounter");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlConvertHostPerfCounterToPerfCounter(
    std::uint64_t hostPerfCounter,
    std::uint64_t reserved,
    std::uint64_t* perfCounter) noexcept
{
    const auto fn = ResolveRtlConvertHostPerfCounterToPerfCounter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hostPerfCounter, reserved, perfCounter);
}

/// @brief Exported ntdll routine `RtlConvertSharedToExclusive` (clean-room binary inference, ordinal 841, RVA 0xFBFC0).
/// @param resource [in,out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtReleaseSemaphore`, `NtTraceEvent`
using TFnRtlConvertSharedToExclusive = void(CBNT_NTAPI*)(void* resource);
/// @brief Dynamically resolves `RtlConvertSharedToExclusive` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlConvertSharedToExclusive, NativeError> ResolveRtlConvertSharedToExclusive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlConvertSharedToExclusive>(s_cache, ModuleNames::NtDll, "RtlConvertSharedToExclusive");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlConvertSharedToExclusive(void* resource) noexcept
{
    const auto fn = ResolveRtlConvertSharedToExclusive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(resource);
    return {};
}

/// @brief Exported ntdll routine `RtlCreateAndSetSD` (clean-room binary inference, ordinal 863, RVA 0xB0B10).
/// @param outputBuffer [in] Source type `ULONG_PTR`.
/// @param size [in] Source type `SIZE_T`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnRtlCreateAndSetSD = NtStatus(CBNT_NTAPI*)(
    ULongPtr outputBuffer,
    SizeT size,
    ULongPtr parameter,
    ULongPtr parameter2,
    void* outputPointer);
/// @brief Dynamically resolves `RtlCreateAndSetSD` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateAndSetSD, NativeError> ResolveRtlCreateAndSetSD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateAndSetSD>(s_cache, ModuleNames::NtDll, "RtlCreateAndSetSD");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateAndSetSD(
    ULongPtr outputBuffer,
    SizeT size,
    ULongPtr parameter,
    ULongPtr parameter2,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCreateAndSetSD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, size, parameter, parameter2, outputPointer);
}

/// @brief Exported ntdll routine `RtlCreateBootStatusDataFile` (manual-audited, ordinal 865, RVA 0x143950).
/// @param fileName [in,optional] Source type `PCWSTR`.
/// @return `NtStatus`.
/// @note SysWOW64 ret 4 (4B = 1 param) on 26100 & 26340; passes non-NULL rcx directly to RtlInitUnicodeString (fallback \SystemRoot\bootstat.dat).h:12366 declares VOID.
/// @note Kernel path: `NtClose`, `NtCreateFile`, `NtWriteFile`
using TFnRtlCreateBootStatusDataFile = NtStatus(CBNT_NTAPI*)(const wchar_t* fileName);
/// @brief Dynamically resolves `RtlCreateBootStatusDataFile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateBootStatusDataFile, NativeError> ResolveRtlCreateBootStatusDataFile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateBootStatusDataFile>(s_cache, ModuleNames::NtDll, "RtlCreateBootStatusDataFile");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateBootStatusDataFile(const wchar_t* fileName) noexcept
{
    const auto fn = ResolveRtlCreateBootStatusDataFile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileName);
}

/// @brief Exported ntdll routine `RtlCreateBoundaryDescriptor` (clean-room binary inference, ordinal 866, RVA 0xEF1D0).
/// @param name [in] Source type `PUNICODE_STRING`.
/// @param flags [in] Source type `ULONG`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!CreateBoundaryDescriptorA`, `kernelbase!CreateBoundaryDescriptorW`
using TFnRtlCreateBoundaryDescriptor = void*(CBNT_NTAPI*)(UnicodeString* name, std::uint32_t flags);
/// @brief Dynamically resolves `RtlCreateBoundaryDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateBoundaryDescriptor, NativeError> ResolveRtlCreateBoundaryDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateBoundaryDescriptor>(s_cache, ModuleNames::NtDll, "RtlCreateBoundaryDescriptor");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlCreateBoundaryDescriptor(UnicodeString* name, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlCreateBoundaryDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(name, flags);
}

/// @brief Exported ntdll routine `RtlCreateQueryDebugBuffer` (clean-room binary inference, ordinal 878, RVA 0xF58A0).
/// @param he [in,optional] Source type `PVOID`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtCreateSection`, `NtFreeVirtualMemory`, `NtMapViewOfSection`, `NtUnmapViewOfSection`
/// @note Win32 callers: `kernel32!Heap32First`, `kernel32!Heap32Next`
using TFnRtlCreateQueryDebugBuffer = void*(CBNT_NTAPI*)(void* he, ULongPtr unusedArg2);
/// @brief Dynamically resolves `RtlCreateQueryDebugBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateQueryDebugBuffer, NativeError> ResolveRtlCreateQueryDebugBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateQueryDebugBuffer>(s_cache, ModuleNames::NtDll, "RtlCreateQueryDebugBuffer");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlCreateQueryDebugBuffer(void* he, ULongPtr unusedArg2) noexcept
{
    const auto fn = ResolveRtlCreateQueryDebugBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(he, unusedArg2);
}

/// @brief Exported ntdll routine `RtlCreateRegistryKey` (clean-room binary inference, ordinal 879, RVA 0x1441E0).
/// @param locale [in] Source type `ULONG_PTR`.
/// @param sourceString [in,optional] Source type `PCWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtOpenKey`
using TFnRtlCreateRegistryKey = NtStatus(CBNT_NTAPI*)(ULongPtr locale, const wchar_t* sourceString);
/// @brief Dynamically resolves `RtlCreateRegistryKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateRegistryKey, NativeError> ResolveRtlCreateRegistryKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateRegistryKey>(s_cache, ModuleNames::NtDll, "RtlCreateRegistryKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateRegistryKey(ULongPtr locale, const wchar_t* sourceString) noexcept
{
    const auto fn = ResolveRtlCreateRegistryKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(locale, sourceString);
}

/// @brief Exported ntdll routine `RtlCreateSystemVolumeInformationFolder` (clean-room binary inference, ordinal 882, RVA 0xB11A0).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateFile`
using TFnRtlCreateSystemVolumeInformationFolder = NtStatus(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlCreateSystemVolumeInformationFolder` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateSystemVolumeInformationFolder, NativeError> ResolveRtlCreateSystemVolumeInformationFolder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateSystemVolumeInformationFolder>(s_cache, ModuleNames::NtDll, "RtlCreateSystemVolumeInformationFolder");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateSystemVolumeInformationFolder(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlCreateSystemVolumeInformationFolder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `RtlCreateUmsCompletionList` (manual-audited, ordinal 886, RVA 0x149B80).
/// @return `NtStatus`.
/// @note The former request to create a scheduler completion list resolves to a shared unavailable-service entry on both inspected x64 builds. It returns STATUS_NOT_SUPPORTED immediately without reading arguments or modifying caller storage.
using TFnRtlCreateUmsCompletionList = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlCreateUmsCompletionList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateUmsCompletionList, NativeError> ResolveRtlCreateUmsCompletionList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateUmsCompletionList>(s_cache, ModuleNames::NtDll, "RtlCreateUmsCompletionList");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateUmsCompletionList() noexcept
{
    const auto fn = ResolveRtlCreateUmsCompletionList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlCreateUserFiberShadowStack` (clean-room binary inference, ordinal 890, RVA 0xFC290).
/// @param inputBuffer [in] Source type `PVOID`.
/// @param inputBufferLength [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtSetInformationProcess`
/// @note Win32 callers: `kernelbase!CreateFiberEx`
using TFnRtlCreateUserFiberShadowStack = NtStatus(CBNT_NTAPI*)(void* inputBuffer, ULongPtr inputBufferLength, void* outputPointer);
/// @brief Dynamically resolves `RtlCreateUserFiberShadowStack` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateUserFiberShadowStack, NativeError> ResolveRtlCreateUserFiberShadowStack() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateUserFiberShadowStack>(s_cache, ModuleNames::NtDll, "RtlCreateUserFiberShadowStack");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateUserFiberShadowStack(void* inputBuffer, ULongPtr inputBufferLength, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCreateUserFiberShadowStack();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBufferLength, outputPointer);
}

/// @brief Exported ntdll routine `RtlCreateUserStack` (clean-room binary inference, ordinal 894, RVA 0xF3F10).
/// @param stackCommitSize [in,optional] Source type `SIZE_T`.
/// @param stackReserveSize [in] Source type `SIZE_T`.
/// @param zeroBits [in] Source type `ULONG_PTR`.
/// @param processInformation [in] Source type `PVOID`.
/// @param address [in] Source type `PVOID`.
/// @param outputValue64 [out] Source type `PULONG64`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtFreeVirtualMemory`, `NtSetInformationProcess`
/// @note Win32 callers: `kernelbase!CreateFiberEx`
using TFnRtlCreateUserStack = NtStatus(CBNT_NTAPI*)(
    SizeT stackCommitSize,
    SizeT stackReserveSize,
    ULongPtr zeroBits,
    void* processInformation,
    void* address,
    std::uint64_t* outputValue64);
/// @brief Dynamically resolves `RtlCreateUserStack` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateUserStack, NativeError> ResolveRtlCreateUserStack() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateUserStack>(s_cache, ModuleNames::NtDll, "RtlCreateUserStack");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateUserStack(
    SizeT stackCommitSize,
    SizeT stackReserveSize,
    ULongPtr zeroBits,
    void* processInformation,
    void* address,
    std::uint64_t* outputValue64) noexcept
{
    const auto fn = ResolveRtlCreateUserStack();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stackCommitSize, stackReserveSize, zeroBits, processInformation, address, outputValue64);
}

/// @brief Exported ntdll routine `RtlCultureNameToLCID` (clean-room binary inference, ordinal 897, RVA 0xA0F70).
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!Internal_EnumUILanguages`
using TFnRtlCultureNameToLCID = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* outputPointer);
/// @brief Dynamically resolves `RtlCultureNameToLCID` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCultureNameToLCID, NativeError> ResolveRtlCultureNameToLCID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCultureNameToLCID>(s_cache, ModuleNames::NtDll, "RtlCultureNameToLCID");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCultureNameToLCID(void* objectPointer, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCultureNameToLCID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, outputPointer);
}

/// @brief Exported ntdll routine `RtlCutoverTimeToSystemTime` (clean-room binary inference, ordinal 899, RVA 0xBBC20).
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param localFileTime [in] Source type `const void*`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!SystemTimeToTzSpecificLocalTime`
using TFnRtlCutoverTimeToSystemTime = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    void* outputPointer,
    const void* localFileTime,
    ULongPtr enabled);
/// @brief Dynamically resolves `RtlCutoverTimeToSystemTime` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCutoverTimeToSystemTime, NativeError> ResolveRtlCutoverTimeToSystemTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCutoverTimeToSystemTime>(s_cache, ModuleNames::NtDll, "RtlCutoverTimeToSystemTime");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCutoverTimeToSystemTime(
    void* objectPointer,
    void* outputPointer,
    const void* localFileTime,
    ULongPtr enabled) noexcept
{
    const auto fn = ResolveRtlCutoverTimeToSystemTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, outputPointer, localFileTime, enabled);
}

/// @brief Exported ntdll routine `RtlDeCommitDebugInfo` (clean-room binary inference, ordinal 900, RVA 0x10CB30).
/// @param deCommitDebugInfoContext [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlDeCommitDebugInfo = void(CBNT_NTAPI*)(ULongPtr deCommitDebugInfoContext, ULongPtr length, ULongPtr parameter);
/// @brief Dynamically resolves `RtlDeCommitDebugInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeCommitDebugInfo, NativeError> ResolveRtlDeCommitDebugInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeCommitDebugInfo>(s_cache, ModuleNames::NtDll, "RtlDeCommitDebugInfo");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDeCommitDebugInfo(ULongPtr deCommitDebugInfoContext, ULongPtr length, ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlDeCommitDebugInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(deCommitDebugInfoContext, length, parameter);
    return {};
}

/// @brief Exported ntdll routine `RtlDebugPrintTimes` (manual-audited, ordinal 904, RVA 0xFA5F0).
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnRtlDebugPrintTimes = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlDebugPrintTimes` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDebugPrintTimes, NativeError> ResolveRtlDebugPrintTimes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDebugPrintTimes>(s_cache, ModuleNames::NtDll, "RtlDebugPrintTimes");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDebugPrintTimes() noexcept
{
    const auto fn = ResolveRtlDebugPrintTimes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlDecodePointer` (clean-room binary inference, ordinal 905, RVA 0xC6C70).
/// @param pointer [in,optional] Source type `PVOID`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationProcess`
/// @note Win32 callers: `gdi32full!GdiDeleteSpoolFileHandle`, `gdi32full!GdiGetPageCount`, `gdi32full!GdiGetSpoolFileHandle`, `gdi32full!GdiPlayPageEMF`, `gdi32full!InternalDeleteDC`, `gdi32full!hdcCreateDCW`
using TFnRtlDecodePointer = void*(CBNT_NTAPI*)(void* pointer);
/// @brief Dynamically resolves `RtlDecodePointer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDecodePointer, NativeError> ResolveRtlDecodePointer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDecodePointer>(s_cache, ModuleNames::NtDll, "RtlDecodePointer");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlDecodePointer(void* pointer) noexcept
{
    const auto fn = ResolveRtlDecodePointer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pointer);
}

/// @brief Exported ntdll routine `RtlDecodeRemotePointer` (clean-room binary inference, ordinal 906, RVA 0x163FA0).
/// @param processHandle [in] Source type `HANDLE`.
/// @param ptr [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationProcess`
using TFnRtlDecodeRemotePointer = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, void* ptr, void* outputPointer);
/// @brief Dynamically resolves `RtlDecodeRemotePointer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDecodeRemotePointer, NativeError> ResolveRtlDecodeRemotePointer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDecodeRemotePointer>(s_cache, ModuleNames::NtDll, "RtlDecodeRemotePointer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDecodeRemotePointer(NtHandle processHandle, void* ptr, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlDecodeRemotePointer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, ptr, outputPointer);
}

/// @brief Exported ntdll routine `RtlDecodeSystemPointer` (clean-room binary inference, ordinal 907, RVA 0xE7F80).
/// @param pointer [in,optional] Source type `PVOID`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetApplicationRecoveryCallback`
using TFnRtlDecodeSystemPointer = void*(CBNT_NTAPI*)(void* pointer);
/// @brief Dynamically resolves `RtlDecodeSystemPointer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDecodeSystemPointer, NativeError> ResolveRtlDecodeSystemPointer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDecodeSystemPointer>(s_cache, ModuleNames::NtDll, "RtlDecodeSystemPointer");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlDecodeSystemPointer(void* pointer) noexcept
{
    const auto fn = ResolveRtlDecodeSystemPointer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pointer);
}

/// @brief Exported ntdll routine `RtlDelayExecution` (clean-room binary inference, ordinal 912, RVA 0xD2D10).
/// @param alertable [in] Source type `BOOLEAN`.
/// @param delayInterval [in] Source type `PLARGE_INTEGER`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtDelayExecution`
/// @note Win32 callers: `kernelbase!SleepEx`
using TFnRtlDelayExecution = NtStatus(CBNT_NTAPI*)(NtBoolean alertable, LARGE_INTEGER* delayInterval);
/// @brief Dynamically resolves `RtlDelayExecution` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDelayExecution, NativeError> ResolveRtlDelayExecution() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDelayExecution>(s_cache, ModuleNames::NtDll, "RtlDelayExecution");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDelayExecution(NtBoolean alertable, LARGE_INTEGER* delayInterval) noexcept
{
    const auto fn = ResolveRtlDelayExecution();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(alertable, delayInterval);
}

/// @brief Exported ntdll routine `RtlDelete` (clean-room binary inference, ordinal 913, RVA 0xC46D0).
/// @param outputPointer [in,out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlDelete = NtStatus(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `RtlDelete` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDelete, NativeError> ResolveRtlDelete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDelete>(s_cache, ModuleNames::NtDll, "RtlDelete");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDelete(void* outputPointer) noexcept
{
    const auto fn = ResolveRtlDelete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Exported ntdll routine `RtlDeleteBoundaryDescriptor` (clean-room binary inference, ordinal 917, RVA 0x3EF20).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
/// @note Win32 callers: `ntdll!RtlFreeAnsiString`, `ntdll!RtlFreeOemString`, `ntdll!RtlGetImageFileMachines`, `ntdll!RtlIsNameInExpression`, `ntdll!RtlRaiseCustomSystemEventTrigger`, `ntdll!RtlUnicodeStringToOemString`
using TFnRtlDeleteBoundaryDescriptor = void(CBNT_NTAPI*)(void* baseAddress);
/// @brief Dynamically resolves `RtlDeleteBoundaryDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteBoundaryDescriptor, NativeError> ResolveRtlDeleteBoundaryDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteBoundaryDescriptor>(s_cache, ModuleNames::NtDll, "RtlDeleteBoundaryDescriptor");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDeleteBoundaryDescriptor(void* baseAddress) noexcept
{
    const auto fn = ResolveRtlDeleteBoundaryDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(baseAddress);
    return {};
}

/// @brief Exported ntdll routine `RtlDeleteFunctionTable` (SDK-verified, ordinal 922, RVA 0xE4CC0).
/// @param functionTable [in] Source type `PRUNTIME_FUNCTION`.
/// @return `NtBoolean`.
using TFnRtlDeleteFunctionTable = NtBoolean(__cdecl*)(void* functionTable);
/// @brief Dynamically resolves `RtlDeleteFunctionTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteFunctionTable, NativeError> ResolveRtlDeleteFunctionTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteFunctionTable>(s_cache, ModuleNames::NtDll, "RtlDeleteFunctionTable");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlDeleteFunctionTable(void* functionTable) noexcept
{
    const auto fn = ResolveRtlDeleteFunctionTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(functionTable);
}

/// @brief Exported ntdll routine `RtlDeleteGrowableFunctionTable` (SDK-verified, ordinal 923, RVA 0xE4ED0).
/// @param dynamicTable [in] Source type `PVOID`.
/// @return `void`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationProcess`, `NtSetInformationThread`
/// @note Win32 callers: `ntdll!RtlDeleteFunctionTable`
using TFnRtlDeleteGrowableFunctionTable = void(CBNT_NTAPI*)(void* dynamicTable);
/// @brief Dynamically resolves `RtlDeleteGrowableFunctionTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteGrowableFunctionTable, NativeError> ResolveRtlDeleteGrowableFunctionTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteGrowableFunctionTable>(s_cache, ModuleNames::NtDll, "RtlDeleteGrowableFunctionTable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDeleteGrowableFunctionTable(void* dynamicTable) noexcept
{
    const auto fn = ResolveRtlDeleteGrowableFunctionTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(dynamicTable);
    return {};
}

/// @brief Exported ntdll routine `RtlDeleteNoSplay` (clean-room binary inference, ordinal 925, RVA 0xC4530).
/// @param outputPointer [in,out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlDeleteNoSplay = void(CBNT_NTAPI*)(void* outputPointer, void* outputPointer2);
/// @brief Dynamically resolves `RtlDeleteNoSplay` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteNoSplay, NativeError> ResolveRtlDeleteNoSplay() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteNoSplay>(s_cache, ModuleNames::NtDll, "RtlDeleteNoSplay");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDeleteNoSplay(void* outputPointer, void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlDeleteNoSplay();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outputPointer, outputPointer2);
    return {};
}

/// @brief Exported ntdll routine `RtlDeleteRegistryValue` (clean-room binary inference, ordinal 926, RVA 0xDC840).
/// @param locale [in] Source type `ULONG_PTR`.
/// @param sourceString [in,optional] Source type `PCWSTR`.
/// @param string [in,optional] Source type `PCWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtDeleteValueKey`, `NtOpenKey`
using TFnRtlDeleteRegistryValue = NtStatus(CBNT_NTAPI*)(ULongPtr locale, const wchar_t* sourceString, const wchar_t* string);
/// @brief Dynamically resolves `RtlDeleteRegistryValue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteRegistryValue, NativeError> ResolveRtlDeleteRegistryValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteRegistryValue>(s_cache, ModuleNames::NtDll, "RtlDeleteRegistryValue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeleteRegistryValue(ULongPtr locale, const wchar_t* sourceString, const wchar_t* string) noexcept
{
    const auto fn = ResolveRtlDeleteRegistryValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(locale, sourceString, string);
}

/// @brief Exported ntdll routine `RtlDeleteUmsCompletionList` (manual-audited, ordinal 932, RVA 0x149B80).
/// @return `NtStatus`.
/// @note The former request to destroy a scheduler completion list resolves to a shared unavailable-service entry on both inspected x64 builds. It returns STATUS_NOT_SUPPORTED immediately without reading arguments or modifying caller storage.
using TFnRtlDeleteUmsCompletionList = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlDeleteUmsCompletionList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteUmsCompletionList, NativeError> ResolveRtlDeleteUmsCompletionList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteUmsCompletionList>(s_cache, ModuleNames::NtDll, "RtlDeleteUmsCompletionList");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeleteUmsCompletionList() noexcept
{
    const auto fn = ResolveRtlDeleteUmsCompletionList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlDequeueUmsCompletionListItems` (manual-audited, ordinal 934, RVA 0x149B80).
/// @return `NtStatus`.
/// @note The former request to dequeue runnable thread contexts from a completion list resolves to a shared unavailable-service entry on both inspected x64 builds. It returns STATUS_NOT_SUPPORTED immediately without reading arguments or modifying caller storage.
using TFnRtlDequeueUmsCompletionListItems = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlDequeueUmsCompletionListItems` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDequeueUmsCompletionListItems, NativeError> ResolveRtlDequeueUmsCompletionListItems() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDequeueUmsCompletionListItems>(s_cache, ModuleNames::NtDll, "RtlDequeueUmsCompletionListItems");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDequeueUmsCompletionListItems() noexcept
{
    const auto fn = ResolveRtlDequeueUmsCompletionListItems();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlDestroyHandleTable` (clean-room binary inference, ordinal 941, RVA 0x108990).
/// @param handleTableHandle [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtFreeVirtualMemory`
using TFnRtlDestroyHandleTable = NtStatus(CBNT_NTAPI*)(ULongPtr handleTableHandle);
/// @brief Dynamically resolves `RtlDestroyHandleTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDestroyHandleTable, NativeError> ResolveRtlDestroyHandleTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDestroyHandleTable>(s_cache, ModuleNames::NtDll, "RtlDestroyHandleTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDestroyHandleTable(ULongPtr handleTableHandle) noexcept
{
    const auto fn = ResolveRtlDestroyHandleTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handleTableHandle);
}

/// @brief Exported ntdll routine `RtlDestroyQueryDebugBuffer` (clean-room binary inference, ordinal 946, RVA 0x85350).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtMapViewOfSection`, `NtOpenProcess`, `NtUnmapViewOfSection`
/// @note Win32 callers: `kernel32!CreateToolhelp32Snapshot`, `kernel32!Heap32First`, `kernel32!Heap32Next`
using TFnRtlDestroyQueryDebugBuffer = NtStatus(CBNT_NTAPI*)(void* baseAddress);
/// @brief Dynamically resolves `RtlDestroyQueryDebugBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDestroyQueryDebugBuffer, NativeError> ResolveRtlDestroyQueryDebugBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDestroyQueryDebugBuffer>(s_cache, ModuleNames::NtDll, "RtlDestroyQueryDebugBuffer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDestroyQueryDebugBuffer(void* baseAddress) noexcept
{
    const auto fn = ResolveRtlDestroyQueryDebugBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress);
}

/// @brief Exported ntdll routine `RtlDoesFileExists_U` (clean-room binary inference, ordinal 953, RVA 0x101390).
/// @param string [in] Source type `PCWSTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtTraceEvent`
using TFnRtlDoesFileExists_U = NtBoolean(CBNT_NTAPI*)(const wchar_t* string);
/// @brief Dynamically resolves `RtlDoesFileExists_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDoesFileExists_U, NativeError> ResolveRtlDoesFileExists_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDoesFileExists_U>(s_cache, ModuleNames::NtDll, "RtlDoesFileExists_U");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlDoesFileExists_U(const wchar_t* string) noexcept
{
    const auto fn = ResolveRtlDoesFileExists_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}

/// @brief Exported ntdll routine `RtlDoesNameContainWildCards` (clean-room binary inference, ordinal 954, RVA 0x1026D0).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlDoesNameContainWildCards = NtBoolean(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlDoesNameContainWildCards` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDoesNameContainWildCards, NativeError> ResolveRtlDoesNameContainWildCards() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDoesNameContainWildCards>(s_cache, ModuleNames::NtDll, "RtlDoesNameContainWildCards");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlDoesNameContainWildCards(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlDoesNameContainWildCards();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `RtlDosApplyFileIsolationRedirection_Ustr` (clean-room binary inference, ordinal 955, RVA 0x40470).
/// @param source [in] Source type `const void*`.
/// @param inputBlock16 [in,optional] Source type `const void*`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in,optional] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param source2 [in] Source type `const void*`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @param outputPointer3 [out,optional] Source type `PVOID`.
/// @param outputPointer4 [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=36B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtSetInformationThread`
using TFnRtlDosApplyFileIsolationRedirection_Ustr = NtStatus(CBNT_NTAPI*)(
    const void* source,
    const void* inputBlock16,
    void* objectPointer,
    void* objectPointer2,
    void* outputPointer,
    const void* source2,
    void* outputPointer2,
    void* outputPointer3,
    void* outputPointer4);
/// @brief Dynamically resolves `RtlDosApplyFileIsolationRedirection_Ustr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDosApplyFileIsolationRedirection_Ustr, NativeError> ResolveRtlDosApplyFileIsolationRedirection_Ustr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDosApplyFileIsolationRedirection_Ustr>(s_cache, ModuleNames::NtDll, "RtlDosApplyFileIsolationRedirection_Ustr");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDosApplyFileIsolationRedirection_Ustr(
    const void* source,
    const void* inputBlock16,
    void* objectPointer,
    void* objectPointer2,
    void* outputPointer,
    const void* source2,
    void* outputPointer2,
    void* outputPointer3,
    void* outputPointer4) noexcept
{
    const auto fn = ResolveRtlDosApplyFileIsolationRedirection_Ustr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, inputBlock16, objectPointer, objectPointer2, outputPointer, source2, outputPointer2, outputPointer3, outputPointer4);
}

/// @brief Exported ntdll routine `RtlDrainNonVolatileFlush` (SDK-verified, ordinal 966, RVA 0x14A260).
/// @param nvToken [in] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note Win32 callers: `ntdll!RtlFlushNonVolatileMemory`, `ntdll!RtlFlushNonVolatileMemoryRanges`
using TFnRtlDrainNonVolatileFlush = std::uint32_t(CBNT_NTAPI*)(void* nvToken);
/// @brief Dynamically resolves `RtlDrainNonVolatileFlush` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDrainNonVolatileFlush, NativeError> ResolveRtlDrainNonVolatileFlush() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDrainNonVolatileFlush>(s_cache, ModuleNames::NtDll, "RtlDrainNonVolatileFlush");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlDrainNonVolatileFlush(void* nvToken) noexcept
{
    const auto fn = ResolveRtlDrainNonVolatileFlush();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nvToken);
}

/// @brief Exported ntdll routine `RtlEnclaveCallDispatch` (clean-room binary inference, ordinal 972, RVA 0x16A570).
/// @param parameter [in,optional] Source type `PVOID`.
/// @param parameter2 [in,optional] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @param parameter4 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtCallEnclave`
using TFnRtlEnclaveCallDispatch = NtStatus(CBNT_NTAPI*)(
    void* parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4);
/// @brief Dynamically resolves `RtlEnclaveCallDispatch` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEnclaveCallDispatch, NativeError> ResolveRtlEnclaveCallDispatch() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEnclaveCallDispatch>(s_cache, ModuleNames::NtDll, "RtlEnclaveCallDispatch");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlEnclaveCallDispatch(
    void* parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4) noexcept
{
    const auto fn = ResolveRtlEnclaveCallDispatch();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, parameter2, parameter3, parameter4);
}

/// @brief Exported ntdll routine `RtlEnclaveCallDispatchReturn` (clean-room binary inference, ordinal 973, RVA 0x16A5A1).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtCallEnclave`
using TFnRtlEnclaveCallDispatchReturn = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlEnclaveCallDispatchReturn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEnclaveCallDispatchReturn, NativeError> ResolveRtlEnclaveCallDispatchReturn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEnclaveCallDispatchReturn>(s_cache, ModuleNames::NtDll, "RtlEnclaveCallDispatchReturn");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlEnclaveCallDispatchReturn() noexcept
{
    const auto fn = ResolveRtlEnclaveCallDispatchReturn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlEncodePointer` (clean-room binary inference, ordinal 974, RVA 0xE7800).
/// @param pointer [in,optional] Source type `PVOID`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationProcess`
/// @note Win32 callers: `kernelbase!SetConsoleCtrlHandler`, `kernelbase!SetUnhandledExceptionFilter`
using TFnRtlEncodePointer = void*(CBNT_NTAPI*)(void* pointer);
/// @brief Dynamically resolves `RtlEncodePointer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEncodePointer, NativeError> ResolveRtlEncodePointer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEncodePointer>(s_cache, ModuleNames::NtDll, "RtlEncodePointer");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlEncodePointer(void* pointer) noexcept
{
    const auto fn = ResolveRtlEncodePointer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pointer);
}

/// @brief Exported ntdll routine `RtlEncodeRemotePointer` (clean-room binary inference, ordinal 975, RVA 0x164010).
/// @param processHandle [in] Source type `HANDLE`.
/// @param ptr [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationProcess`
using TFnRtlEncodeRemotePointer = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, void* ptr, void* outputPointer);
/// @brief Dynamically resolves `RtlEncodeRemotePointer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEncodeRemotePointer, NativeError> ResolveRtlEncodeRemotePointer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEncodeRemotePointer>(s_cache, ModuleNames::NtDll, "RtlEncodeRemotePointer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlEncodeRemotePointer(NtHandle processHandle, void* ptr, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlEncodeRemotePointer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, ptr, outputPointer);
}

/// @brief Exported ntdll routine `RtlEncodeSystemPointer` (clean-room binary inference, ordinal 976, RVA 0xE0520).
/// @param pointer [in,optional] Source type `PVOID`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlEncodeSystemPointer = void*(CBNT_NTAPI*)(void* pointer);
/// @brief Dynamically resolves `RtlEncodeSystemPointer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEncodeSystemPointer, NativeError> ResolveRtlEncodeSystemPointer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEncodeSystemPointer>(s_cache, ModuleNames::NtDll, "RtlEncodeSystemPointer");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlEncodeSystemPointer(void* pointer) noexcept
{
    const auto fn = ResolveRtlEncodeSystemPointer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pointer);
}

/// @brief Exported ntdll routine `RtlEnterUmsSchedulingMode` (manual-audited, ordinal 981, RVA 0x149B80).
/// @return `NtStatus`.
/// @note The former request to transfer the caller to the user-mode scheduler resolves to a shared unavailable-service entry on both inspected x64 builds. It returns STATUS_NOT_SUPPORTED immediately without reading arguments or modifying caller storage.
using TFnRtlEnterUmsSchedulingMode = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlEnterUmsSchedulingMode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEnterUmsSchedulingMode, NativeError> ResolveRtlEnterUmsSchedulingMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEnterUmsSchedulingMode>(s_cache, ModuleNames::NtDll, "RtlEnterUmsSchedulingMode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlEnterUmsSchedulingMode() noexcept
{
    const auto fn = ResolveRtlEnterUmsSchedulingMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlEqualDomainName` (clean-room binary inference, ordinal 990, RVA 0xBCB40).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlEqualDomainName = NtBoolean(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlEqualDomainName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEqualDomainName, NativeError> ResolveRtlEqualDomainName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEqualDomainName>(s_cache, ModuleNames::NtDll, "RtlEqualDomainName");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlEqualDomainName(void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlEqualDomainName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `RtlExtendCorrelationVector` (SDK-verified, ordinal 1008, RVA 0xF4FB0).
/// @param correlationVector [in,out] Source type `PCORRELATION_VECTOR`.
/// @return `std::uint32_t`.
using TFnRtlExtendCorrelationVector = std::uint32_t(CBNT_NTAPI*)(const void* correlationVector);
/// @brief Dynamically resolves `RtlExtendCorrelationVector` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlExtendCorrelationVector, NativeError> ResolveRtlExtendCorrelationVector() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlExtendCorrelationVector>(s_cache, ModuleNames::NtDll, "RtlExtendCorrelationVector");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlExtendCorrelationVector(const void* correlationVector) noexcept
{
    const auto fn = ResolveRtlExtendCorrelationVector();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(correlationVector);
}

/// @brief Exported ntdll routine `RtlExtractBitMap` (clean-room binary inference, ordinal 1011, RVA 0x108E90).
/// @param bitMapHeader [in,out] Source type `PRTL_BITMAP`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @param destination2 [out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlExtractBitMap = void(CBNT_NTAPI*)(
    RtlBitmap* bitMapHeader,
    void* objectPointer,
    void* destination,
    void* destination2);
/// @brief Dynamically resolves `RtlExtractBitMap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlExtractBitMap, NativeError> ResolveRtlExtractBitMap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlExtractBitMap>(s_cache, ModuleNames::NtDll, "RtlExtractBitMap");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlExtractBitMap(
    RtlBitmap* bitMapHeader,
    void* objectPointer,
    void* destination,
    void* destination2) noexcept
{
    const auto fn = ResolveRtlExtractBitMap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(bitMapHeader, objectPointer, destination, destination2);
    return {};
}

/// @brief Exported ntdll routine `RtlFindClearBits` (clean-room binary inference, ordinal 1020, RVA 0xCF510).
/// @param objectPointer [in] Source type `PVOID`.
/// @param inputBufferLength [in,optional] Source type `ULONG_PTR`.
/// @param length [in,optional] Source type `ULONG_PTR`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlFindClearBits = std::uint32_t(CBNT_NTAPI*)(void* objectPointer, ULongPtr inputBufferLength, ULongPtr length);
/// @brief Dynamically resolves `RtlFindClearBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindClearBits, NativeError> ResolveRtlFindClearBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindClearBits>(s_cache, ModuleNames::NtDll, "RtlFindClearBits");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlFindClearBits(void* objectPointer, ULongPtr inputBufferLength, ULongPtr length) noexcept
{
    const auto fn = ResolveRtlFindClearBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, inputBufferLength, length);
}

/// @brief Exported ntdll routine `RtlFindClearBitsAndSet` (clean-room binary inference, ordinal 1021, RVA 0xCF8E0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param optionValue [in,optional] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlFindClearBitsAndSet = std::uint32_t(CBNT_NTAPI*)(void* objectPointer, std::uint32_t optionValue, ULongPtr parameter);
/// @brief Dynamically resolves `RtlFindClearBitsAndSet` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindClearBitsAndSet, NativeError> ResolveRtlFindClearBitsAndSet() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindClearBitsAndSet>(s_cache, ModuleNames::NtDll, "RtlFindClearBitsAndSet");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlFindClearBitsAndSet(void* objectPointer, std::uint32_t optionValue, ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlFindClearBitsAndSet();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, optionValue, parameter);
}

/// @brief Exported ntdll routine `RtlFindClearBitsAndSetEx` (clean-room binary inference, ordinal 1022, RVA 0x1420F0).
/// @param contextStruct [in] Source type `PVOID`.
/// @param optionValue [in,optional] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlFindClearBitsAndSetEx = std::uint32_t(CBNT_NTAPI*)(void* contextStruct, std::uint32_t optionValue, ULongPtr parameter);
/// @brief Dynamically resolves `RtlFindClearBitsAndSetEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindClearBitsAndSetEx, NativeError> ResolveRtlFindClearBitsAndSetEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindClearBitsAndSetEx>(s_cache, ModuleNames::NtDll, "RtlFindClearBitsAndSetEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlFindClearBitsAndSetEx(void* contextStruct, std::uint32_t optionValue, ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlFindClearBitsAndSetEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextStruct, optionValue, parameter);
}

/// @brief Exported ntdll routine `RtlFindClearBitsEx` (clean-room binary inference, ordinal 1023, RVA 0x142470).
/// @param inputBuffer [in] Source type `PVOID`.
/// @param inputBufferLength [in,optional] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlFindClearBitsEx = std::uint32_t(CBNT_NTAPI*)(void* inputBuffer, ULongPtr inputBufferLength, ULongPtr length);
/// @brief Dynamically resolves `RtlFindClearBitsEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindClearBitsEx, NativeError> ResolveRtlFindClearBitsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindClearBitsEx>(s_cache, ModuleNames::NtDll, "RtlFindClearBitsEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlFindClearBitsEx(void* inputBuffer, ULongPtr inputBufferLength, ULongPtr length) noexcept
{
    const auto fn = ResolveRtlFindClearBitsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBufferLength, length);
}

/// @brief Exported ntdll routine `RtlFindClosestEncodableLength` (manual-audited, ordinal 1025, RVA 0x146DC0).
/// @param sourceLength [in] Source type `ULONGLONG`.
/// @param targetLength [out] Source type `PULONG64`.
/// @return `NtStatus`.
/// @note Verified against Proof Layer 5 deref invariant + wntdll.pdb `_RtlFindClosestEncodableLength@12` (8+4=12B).
using TFnRtlFindClosestEncodableLength = NtStatus(CBNT_NTAPI*)(std::uint64_t sourceLength, std::uint64_t* targetLength);
/// @brief Dynamically resolves `RtlFindClosestEncodableLength` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindClosestEncodableLength, NativeError> ResolveRtlFindClosestEncodableLength() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindClosestEncodableLength>(s_cache, ModuleNames::NtDll, "RtlFindClosestEncodableLength");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFindClosestEncodableLength(std::uint64_t sourceLength, std::uint64_t* targetLength) noexcept
{
    const auto fn = ResolveRtlFindClosestEncodableLength();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceLength, targetLength);
}

/// @brief Exported ntdll routine `RtlFindExportedRoutineByName` (manual-audited, ordinal 1026, RVA 0xEA410).
/// @param imageBase [in] Source type `PVOID`.
/// @param routineName [in] Source type `PCSTR`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlFindExportedRoutineByName = void*(CBNT_NTAPI*)(void* imageBase, const char* routineName);
/// @brief Dynamically resolves `RtlFindExportedRoutineByName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindExportedRoutineByName, NativeError> ResolveRtlFindExportedRoutineByName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindExportedRoutineByName>(s_cache, ModuleNames::NtDll, "RtlFindExportedRoutineByName");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlFindExportedRoutineByName(void* imageBase, const char* routineName) noexcept
{
    const auto fn = ResolveRtlFindExportedRoutineByName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(imageBase, routineName);
}

/// @brief Exported ntdll routine `RtlFindLeastSignificantBit` (manual-audited, ordinal 1028, RVA 0x103F90).
/// @param set [in] Source type `ULONGLONG`.
/// @return `char`.
/// @note Official Microsoft WDK API; wntdll.pdb `_RtlFindLeastSignificantBit@8` (8B).
using TFnRtlFindLeastSignificantBit = char(CBNT_NTAPI*)(std::uint64_t set);
/// @brief Dynamically resolves `RtlFindLeastSignificantBit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindLeastSignificantBit, NativeError> ResolveRtlFindLeastSignificantBit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindLeastSignificantBit>(s_cache, ModuleNames::NtDll, "RtlFindLeastSignificantBit");
}
[[nodiscard]] inline std::expected<char, NativeError> InvokeRtlFindLeastSignificantBit(std::uint64_t set) noexcept
{
    const auto fn = ResolveRtlFindLeastSignificantBit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(set);
}

/// @brief Exported ntdll routine `RtlFindMessage` (clean-room binary inference, ordinal 1030, RVA 0x46F00).
/// @param baseAddress [in] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param languageId [in] Source type `ULONG`.
/// @param messageId [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtInitializeNlsFiles`, `NtOpenFile`, `NtQueryAttributesFile`, `NtQueryDefaultLocale`, `NtQueryPerformanceCounter`, `NtQueryValueKey`
using TFnRtlFindMessage = NtStatus(CBNT_NTAPI*)(
    void* baseAddress,
    ULongPtr parameter,
    std::uint32_t languageId,
    std::uint32_t messageId,
    void* outputPointer);
/// @brief Dynamically resolves `RtlFindMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindMessage, NativeError> ResolveRtlFindMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindMessage>(s_cache, ModuleNames::NtDll, "RtlFindMessage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFindMessage(
    void* baseAddress,
    ULongPtr parameter,
    std::uint32_t languageId,
    std::uint32_t messageId,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlFindMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, parameter, languageId, messageId, outputPointer);
}

/// @brief Exported ntdll routine `RtlFindMostSignificantBit` (manual-audited, ordinal 1031, RVA 0x105E80).
/// @param set [in] Source type `ULONGLONG`.
/// @return `char`.
/// @note Official Microsoft WDK API; wntdll.pdb `_RtlFindMostSignificantBit@8` (8B).
using TFnRtlFindMostSignificantBit = char(CBNT_NTAPI*)(std::uint64_t set);
/// @brief Dynamically resolves `RtlFindMostSignificantBit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindMostSignificantBit, NativeError> ResolveRtlFindMostSignificantBit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindMostSignificantBit>(s_cache, ModuleNames::NtDll, "RtlFindMostSignificantBit");
}
[[nodiscard]] inline std::expected<char, NativeError> InvokeRtlFindMostSignificantBit(std::uint64_t set) noexcept
{
    const auto fn = ResolveRtlFindMostSignificantBit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(set);
}

/// @brief Exported ntdll routine `RtlFindSetBits` (clean-room binary inference, ordinal 1033, RVA 0x108A00).
/// @param objectPointer [in] Source type `PVOID`.
/// @param inputBufferLength [in,optional] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlFindSetBits = std::uint32_t(CBNT_NTAPI*)(void* objectPointer, ULongPtr inputBufferLength, ULongPtr length);
/// @brief Dynamically resolves `RtlFindSetBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindSetBits, NativeError> ResolveRtlFindSetBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindSetBits>(s_cache, ModuleNames::NtDll, "RtlFindSetBits");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlFindSetBits(void* objectPointer, ULongPtr inputBufferLength, ULongPtr length) noexcept
{
    const auto fn = ResolveRtlFindSetBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, inputBufferLength, length);
}

/// @brief Exported ntdll routine `RtlFindSetBitsAndClear` (clean-room binary inference, ordinal 1034, RVA 0x1427B0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param optionValue [in,optional] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlFindSetBitsAndClear = std::uint32_t(CBNT_NTAPI*)(void* objectPointer, std::uint32_t optionValue, ULongPtr parameter);
/// @brief Dynamically resolves `RtlFindSetBitsAndClear` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindSetBitsAndClear, NativeError> ResolveRtlFindSetBitsAndClear() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindSetBitsAndClear>(s_cache, ModuleNames::NtDll, "RtlFindSetBitsAndClear");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlFindSetBitsAndClear(void* objectPointer, std::uint32_t optionValue, ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlFindSetBitsAndClear();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, optionValue, parameter);
}

/// @brief Exported ntdll routine `RtlFindSetBitsAndClearEx` (clean-room binary inference, ordinal 1035, RVA 0x142B80).
/// @param inputBuffer [in] Source type `const ULONG64*`.
/// @param optionValue [in,optional] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlFindSetBitsAndClearEx = std::uint32_t(CBNT_NTAPI*)(
    const std::uint64_t* inputBuffer,
    std::uint32_t optionValue,
    ULongPtr parameter);
/// @brief Dynamically resolves `RtlFindSetBitsAndClearEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindSetBitsAndClearEx, NativeError> ResolveRtlFindSetBitsAndClearEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindSetBitsAndClearEx>(s_cache, ModuleNames::NtDll, "RtlFindSetBitsAndClearEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlFindSetBitsAndClearEx(
    const std::uint64_t* inputBuffer,
    std::uint32_t optionValue,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlFindSetBitsAndClearEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, optionValue, parameter);
}

/// @brief Exported ntdll routine `RtlFindSetBitsEx` (clean-room binary inference, ordinal 1036, RVA 0xF0B50).
/// @param inputBuffer [in] Source type `const ULONG64*`.
/// @param inputBufferLength [in,optional] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlFindSetBitsEx = std::uint32_t(CBNT_NTAPI*)(
    const std::uint64_t* inputBuffer,
    ULongPtr inputBufferLength,
    ULongPtr length);
/// @brief Dynamically resolves `RtlFindSetBitsEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindSetBitsEx, NativeError> ResolveRtlFindSetBitsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindSetBitsEx>(s_cache, ModuleNames::NtDll, "RtlFindSetBitsEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlFindSetBitsEx(
    const std::uint64_t* inputBuffer,
    ULongPtr inputBufferLength,
    ULongPtr length) noexcept
{
    const auto fn = ResolveRtlFindSetBitsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBufferLength, length);
}

/// @brief Exported ntdll routine `RtlFreeHandle` (clean-room binary inference, ordinal 1055, RVA 0xED1E0).
/// @param outputBuffer [in] Source type `ULONG_PTR`.
/// @param bytes [in] Source type `SIZE_T`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GlobalAlloc`, `kernelbase!GlobalFree`, `kernelbase!GlobalReAlloc`, `kernelbase!LocalAlloc`, `kernelbase!LocalFree`
using TFnRtlFreeHandle = void(CBNT_NTAPI*)(ULongPtr outputBuffer, SizeT bytes);
/// @brief Dynamically resolves `RtlFreeHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFreeHandle, NativeError> ResolveRtlFreeHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFreeHandle>(s_cache, ModuleNames::NtDll, "RtlFreeHandle");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlFreeHandle(ULongPtr outputBuffer, SizeT bytes) noexcept
{
    const auto fn = ResolveRtlFreeHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outputBuffer, bytes);
    return {};
}

/// @brief Exported ntdll routine `RtlFreeUserFiberShadowStack` (clean-room binary inference, ordinal 1064, RVA 0x104060).
/// @param processInformation [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtSetInformationProcess`
/// @note Win32 callers: `kernelbase!DeleteFiber`
using TFnRtlFreeUserFiberShadowStack = NtStatus(CBNT_NTAPI*)(void* processInformation);
/// @brief Dynamically resolves `RtlFreeUserFiberShadowStack` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFreeUserFiberShadowStack, NativeError> ResolveRtlFreeUserFiberShadowStack() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFreeUserFiberShadowStack>(s_cache, ModuleNames::NtDll, "RtlFreeUserFiberShadowStack");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFreeUserFiberShadowStack(void* processInformation) noexcept
{
    const auto fn = ResolveRtlFreeUserFiberShadowStack();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processInformation);
}

/// @brief Exported ntdll routine `RtlFreeUserStack` (clean-room binary inference, ordinal 1065, RVA 0x100A30).
/// @param address [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtFreeVirtualMemory`
/// @note Win32 callers: `kernelbase!CreateFiberEx`, `kernelbase!DeleteFiber`
using TFnRtlFreeUserStack = NtStatus(CBNT_NTAPI*)(void* address);
/// @brief Dynamically resolves `RtlFreeUserStack` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFreeUserStack, NativeError> ResolveRtlFreeUserStack() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFreeUserStack>(s_cache, ModuleNames::NtDll, "RtlFreeUserStack");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFreeUserStack(void* address) noexcept
{
    const auto fn = ResolveRtlFreeUserStack();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(address);
}

/// @brief Exported ntdll routine `RtlGenerate8dot3Name` (clean-room binary inference, ordinal 1067, RVA 0x14A940).
/// @param objectPointer [in] Source type `PVOID`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlGenerate8dot3Name = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    ULongPtr enabled,
    void* objectPointer2,
    ULongPtr parameter);
/// @brief Dynamically resolves `RtlGenerate8dot3Name` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGenerate8dot3Name, NativeError> ResolveRtlGenerate8dot3Name() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGenerate8dot3Name>(s_cache, ModuleNames::NtDll, "RtlGenerate8dot3Name");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGenerate8dot3Name(
    void* objectPointer,
    ULongPtr enabled,
    void* objectPointer2,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlGenerate8dot3Name();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, enabled, objectPointer2, parameter);
}

/// @brief Exported ntdll routine `RtlGetActiveConsoleId` (clean-room binary inference, ordinal 1071, RVA 0xF44F0).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!DeviceIoControl`, `user32!DisplayExitWindowsWarnings`, `user32!GetKeyboardType`
using TFnRtlGetActiveConsoleId = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetActiveConsoleId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetActiveConsoleId, NativeError> ResolveRtlGetActiveConsoleId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetActiveConsoleId>(s_cache, ModuleNames::NtDll, "RtlGetActiveConsoleId");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetActiveConsoleId() noexcept
{
    const auto fn = ResolveRtlGetActiveConsoleId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlGetCallersAddress` (clean-room binary inference, ordinal 1075, RVA 0x10C380).
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlGetCallersAddress = void(CBNT_NTAPI*)(void* outputPointer, void* outputPointer2);
/// @brief Dynamically resolves `RtlGetCallersAddress` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetCallersAddress, NativeError> ResolveRtlGetCallersAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetCallersAddress>(s_cache, ModuleNames::NtDll, "RtlGetCallersAddress");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetCallersAddress(void* outputPointer, void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlGetCallersAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outputPointer, outputPointer2);
    return {};
}

/// @brief Exported ntdll routine `RtlGetCurrentServiceSessionId` (clean-room binary inference, ordinal 1084, RVA 0x3A8B0).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Win32 callers: `ntdll!RtlGetSystemGlobalData`
using TFnRtlGetCurrentServiceSessionId = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetCurrentServiceSessionId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetCurrentServiceSessionId, NativeError> ResolveRtlGetCurrentServiceSessionId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetCurrentServiceSessionId>(s_cache, ModuleNames::NtDll, "RtlGetCurrentServiceSessionId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetCurrentServiceSessionId() noexcept
{
    const auto fn = ResolveRtlGetCurrentServiceSessionId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlGetCurrentTransaction` (manual-audited, ordinal 1086, RVA 0xE3770).
/// @return `NtHandle`.
/// @note SysWOW64 ret (0B = VOID) on 26100 & 26340; x64 reads gs:[30h]->CurrentTransaction (+0x17B8).h:7280 copy-pasted 2 PCWSTR filename params.
/// @note Win32 callers: `advapi32!DecryptFileW`, `advapi32!EncryptFileW`, `kernel32!CopyFileTransactedA`, `kernel32!CopyFileTransactedW`, `kernel32!CreateDirectoryTransactedW`, `kernel32!CreateFileTransactedW`
using TFnRtlGetCurrentTransaction = NtHandle(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetCurrentTransaction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetCurrentTransaction, NativeError> ResolveRtlGetCurrentTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetCurrentTransaction>(s_cache, ModuleNames::NtDll, "RtlGetCurrentTransaction");
}
[[nodiscard]] inline std::expected<NtHandle, NativeError> InvokeRtlGetCurrentTransaction() noexcept
{
    const auto fn = ResolveRtlGetCurrentTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlGetDeviceFamilyInfoEnum` (SDK-verified, ordinal 1089, RVA 0xF9190).
/// @param pullUAPInfo [in,optional] Source type `ULONGLONG*`.
/// @param deviceFamily [in,optional] Source type `DWORD*`.
/// @param deviceForm [in,optional] Source type `DWORD*`.
/// @return `void`.
/// @note Kernel path: `NtClose`, `NtOpenKey`, `NtQueryLicenseValue`, `NtQuerySystemInformationEx`, `NtQueryValueKey`
/// @note Win32 callers: `kernelbase!GetGamingDeviceModelInformation`
using TFnRtlGetDeviceFamilyInfoEnum = void(CBNT_NTAPI*)(
    std::uint64_t* pullUAPInfo,
    std::uint32_t* deviceFamily,
    std::uint32_t* deviceForm);
/// @brief Dynamically resolves `RtlGetDeviceFamilyInfoEnum` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetDeviceFamilyInfoEnum, NativeError> ResolveRtlGetDeviceFamilyInfoEnum() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetDeviceFamilyInfoEnum>(s_cache, ModuleNames::NtDll, "RtlGetDeviceFamilyInfoEnum");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetDeviceFamilyInfoEnum(
    std::uint64_t* pullUAPInfo,
    std::uint32_t* deviceFamily,
    std::uint32_t* deviceForm) noexcept
{
    const auto fn = ResolveRtlGetDeviceFamilyInfoEnum();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pullUAPInfo, deviceFamily, deviceForm);
    return {};
}

/// @brief Exported ntdll routine `RtlGetFrame` (clean-room binary inference, ordinal 1100, RVA 0x107DD0).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlGetFrame = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetFrame` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetFrame, NativeError> ResolveRtlGetFrame() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetFrame>(s_cache, ModuleNames::NtDll, "RtlGetFrame");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetFrame() noexcept
{
    const auto fn = ResolveRtlGetFrame();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlGetFunctionTableListHead` (clean-room binary inference, ordinal 1104, RVA 0x126760).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlGetFunctionTableListHead = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetFunctionTableListHead` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetFunctionTableListHead, NativeError> ResolveRtlGetFunctionTableListHead() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetFunctionTableListHead>(s_cache, ModuleNames::NtDll, "RtlGetFunctionTableListHead");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetFunctionTableListHead() noexcept
{
    const auto fn = ResolveRtlGetFunctionTableListHead();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlGetInterruptTimePrecise` (clean-room binary inference, ordinal 1108, RVA 0xD7490).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtQueryPerformanceCounter`
/// @note Win32 callers: `kernelbase!QueryInterruptTimePrecise`, `kernelbase!QueryUnbiasedInterruptTimePrecise`
using TFnRtlGetInterruptTimePrecise = NtStatus(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlGetInterruptTimePrecise` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetInterruptTimePrecise, NativeError> ResolveRtlGetInterruptTimePrecise() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetInterruptTimePrecise>(s_cache, ModuleNames::NtDll, "RtlGetInterruptTimePrecise");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetInterruptTimePrecise(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlGetInterruptTimePrecise();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `RtlGetLastNtStatus` (clean-room binary inference, ordinal 1109, RVA 0xF7A00).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlGetLastNtStatus = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetLastNtStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetLastNtStatus, NativeError> ResolveRtlGetLastNtStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetLastNtStatus>(s_cache, ModuleNames::NtDll, "RtlGetLastNtStatus");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetLastNtStatus() noexcept
{
    const auto fn = ResolveRtlGetLastNtStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlGetLastWin32Error` (SDK-verified, ordinal 1110, RVA 0xE9580).
/// @return `std::uint32_t`.
using TFnRtlGetLastWin32Error = std::uint32_t(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetLastWin32Error` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetLastWin32Error, NativeError> ResolveRtlGetLastWin32Error() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetLastWin32Error>(s_cache, ModuleNames::NtDll, "RtlGetLastWin32Error");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlGetLastWin32Error() noexcept
{
    const auto fn = ResolveRtlGetLastWin32Error();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlGetLocaleFileMappingAddress` (manual-audited, ordinal 1113, RVA 0xF9C20).
/// @param baseAddress [out,optional] Source type `PVOID*`.
/// @param defaultLocaleId [out,optional] Source type `PLCID`.
/// @param defaultCasingTableSize [out,optional] Source type `PLARGE_INTEGER`.
/// @return `NtStatus`.
/// @note SysWOW64 ret 0Ch (12B = 3 params) on 26100 & 26340; calls 3-arg NtInitializeNlsFiles.h:3921 has spurious 4th param CurrentNLSVersion.
/// @note Kernel path: `NtInitializeNlsFiles`, `NtUnmapViewOfSection`
using TFnRtlGetLocaleFileMappingAddress = NtStatus(CBNT_NTAPI*)(
    void** baseAddress,
    LocaleId* defaultLocaleId,
    LARGE_INTEGER* defaultCasingTableSize);
/// @brief Dynamically resolves `RtlGetLocaleFileMappingAddress` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetLocaleFileMappingAddress, NativeError> ResolveRtlGetLocaleFileMappingAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetLocaleFileMappingAddress>(s_cache, ModuleNames::NtDll, "RtlGetLocaleFileMappingAddress");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetLocaleFileMappingAddress(
    void** baseAddress,
    LocaleId* defaultLocaleId,
    LARGE_INTEGER* defaultCasingTableSize) noexcept
{
    const auto fn = ResolveRtlGetLocaleFileMappingAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, defaultLocaleId, defaultCasingTableSize);
}

/// @brief Exported ntdll routine `RtlGetMultiTimePrecise` (clean-room binary inference, ordinal 1115, RVA 0x8A060).
/// @param outputPointer [out] Source type `PVOID`.
/// @param flags [in,optional] Source type `ULONG_PTR`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlGetMultiTimePrecise = NtStatus(CBNT_NTAPI*)(void* outputPointer, ULongPtr flags, void* outputPointer2);
/// @brief Dynamically resolves `RtlGetMultiTimePrecise` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetMultiTimePrecise, NativeError> ResolveRtlGetMultiTimePrecise() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetMultiTimePrecise>(s_cache, ModuleNames::NtDll, "RtlGetMultiTimePrecise");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetMultiTimePrecise(void* outputPointer, ULongPtr flags, void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlGetMultiTimePrecise();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, flags, outputPointer2);
}

/// @brief Exported ntdll routine `RtlGetNativeSystemInformation` (clean-room binary inference, ordinal 1116, RVA 0x166AE0).
/// @param systemInformationClass [in] Source type `SYSTEM_INFORMATION_CLASS`.
/// @param informationClass [in] Source type `ULONG`.
/// @param informationClass2 [in] Source type `ULONG`.
/// @param informationClass3 [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetNativeSystemInfo`
using TFnRtlGetNativeSystemInformation = NtStatus(CBNT_NTAPI*)(
    SystemInformationClass systemInformationClass,
    std::uint32_t informationClass,
    std::uint32_t informationClass2,
    std::uint32_t informationClass3);
/// @brief Dynamically resolves `RtlGetNativeSystemInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetNativeSystemInformation, NativeError> ResolveRtlGetNativeSystemInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetNativeSystemInformation>(s_cache, ModuleNames::NtDll, "RtlGetNativeSystemInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetNativeSystemInformation(
    SystemInformationClass systemInformationClass,
    std::uint32_t informationClass,
    std::uint32_t informationClass2,
    std::uint32_t informationClass3) noexcept
{
    const auto fn = ResolveRtlGetNativeSystemInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemInformationClass, informationClass, informationClass2, informationClass3);
}

/// @brief Exported ntdll routine `RtlGetNextUmsListItem` (manual-audited, ordinal 1118, RVA 0x149B80).
/// @return `NtStatus`.
/// @note The former request to follow the link to the next runnable thread context resolves to a shared unavailable-service entry on both inspected x64 builds. It returns STATUS_NOT_SUPPORTED immediately without reading arguments or modifying caller storage.
using TFnRtlGetNextUmsListItem = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetNextUmsListItem` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetNextUmsListItem, NativeError> ResolveRtlGetNextUmsListItem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetNextUmsListItem>(s_cache, ModuleNames::NtDll, "RtlGetNextUmsListItem");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetNextUmsListItem() noexcept
{
    const auto fn = ResolveRtlGetNextUmsListItem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlGetNtGlobalFlags` (PDB-IPI-verified, ordinal 1120, RVA 0xE5E90).
/// @return `std::uint32_t`.
using TFnRtlGetNtGlobalFlags = std::uint32_t(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetNtGlobalFlags` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetNtGlobalFlags, NativeError> ResolveRtlGetNtGlobalFlags() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetNtGlobalFlags>(s_cache, ModuleNames::NtDll, "RtlGetNtGlobalFlags");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlGetNtGlobalFlags() noexcept
{
    const auto fn = ResolveRtlGetNtGlobalFlags();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlGetNtProductType` (clean-room binary inference, ordinal 1121, RVA 0x6340).
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtOpenKey`, `NtQueryValueKey`
/// @note Win32 callers: `ntdll!RtlGetVersion`, `shell32!DllInstall`
using TFnRtlGetNtProductType = NtStatus(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `RtlGetNtProductType` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetNtProductType, NativeError> ResolveRtlGetNtProductType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetNtProductType>(s_cache, ModuleNames::NtDll, "RtlGetNtProductType");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetNtProductType(void* outputPointer) noexcept
{
    const auto fn = ResolveRtlGetNtProductType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Exported ntdll routine `RtlGetNtSystemRoot` (clean-room binary inference, ordinal 1122, RVA 0xA7700).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlGetNtSystemRoot = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetNtSystemRoot` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetNtSystemRoot, NativeError> ResolveRtlGetNtSystemRoot() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetNtSystemRoot>(s_cache, ModuleNames::NtDll, "RtlGetNtSystemRoot");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetNtSystemRoot() noexcept
{
    const auto fn = ResolveRtlGetNtSystemRoot();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlGetNtVersionNumbers` (clean-room binary inference, ordinal 1123, RVA 0x107A30).
/// @param majorVersion [out,optional] Source type `PULONG`.
/// @param minorVersion [out,optional] Source type `PULONG`.
/// @param buildNumber [out,optional] Source type `PULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlGetNtVersionNumbers = void(CBNT_NTAPI*)(
    std::uint32_t* majorVersion,
    std::uint32_t* minorVersion,
    std::uint32_t* buildNumber);
/// @brief Dynamically resolves `RtlGetNtVersionNumbers` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetNtVersionNumbers, NativeError> ResolveRtlGetNtVersionNumbers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetNtVersionNumbers>(s_cache, ModuleNames::NtDll, "RtlGetNtVersionNumbers");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetNtVersionNumbers(
    std::uint32_t* majorVersion,
    std::uint32_t* minorVersion,
    std::uint32_t* buildNumber) noexcept
{
    const auto fn = ResolveRtlGetNtVersionNumbers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(majorVersion, minorVersion, buildNumber);
    return {};
}

/// @brief Exported ntdll routine `RtlGetParentLocaleName` (clean-room binary inference, ordinal 1125, RVA 0xA1800).
/// @param string [out,optional] Source type `PWSTR`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param length [in] Source type `SIZE_T`.
/// @param length2 [in,optional] Source type `SIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtInitializeNlsFiles`, `NtMapViewOfSection`, `NtOpenFile`, `NtQueryValueKey`, `NtUnmapViewOfSection`
using TFnRtlGetParentLocaleName = NtStatus(CBNT_NTAPI*)(wchar_t* string, void* objectPointer, SizeT length, SizeT length2);
/// @brief Dynamically resolves `RtlGetParentLocaleName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetParentLocaleName, NativeError> ResolveRtlGetParentLocaleName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetParentLocaleName>(s_cache, ModuleNames::NtDll, "RtlGetParentLocaleName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetParentLocaleName(wchar_t* string, void* objectPointer, SizeT length, SizeT length2) noexcept
{
    const auto fn = ResolveRtlGetParentLocaleName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, objectPointer, length, length2);
}

/// @brief Exported ntdll routine `RtlGetPersistedStateLocation` (clean-room binary inference, ordinal 1126, RVA 0x26E50).
/// @param string [in,optional] Source type `PCWSTR`.
/// @param string2 [in,optional] Source type `PCWSTR`.
/// @param source [out,optional] Source type `PVOID`.
/// @param optionValue [in] Source type `ULONG`.
/// @param destination [out] Source type `PVOID`.
/// @param destination2 [out] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtOpenKey`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtQueryValueKey`
/// @note Win32 callers: `sechost!EventAccessQuery`, `sechost!EventAccessRemove`, `tbs!GetDeviceIDWithTimeout`
using TFnRtlGetPersistedStateLocation = NtStatus(CBNT_NTAPI*)(
    const wchar_t* string,
    const wchar_t* string2,
    void* source,
    std::uint32_t optionValue,
    void* destination,
    void* destination2,
    void* outputPointer);
/// @brief Dynamically resolves `RtlGetPersistedStateLocation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetPersistedStateLocation, NativeError> ResolveRtlGetPersistedStateLocation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetPersistedStateLocation>(s_cache, ModuleNames::NtDll, "RtlGetPersistedStateLocation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetPersistedStateLocation(
    const wchar_t* string,
    const wchar_t* string2,
    void* source,
    std::uint32_t optionValue,
    void* destination,
    void* destination2,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlGetPersistedStateLocation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, string2, source, optionValue, destination, destination2, outputPointer);
}

/// @brief Exported ntdll routine `RtlGetProductInfo` (SDK-verified, ordinal 1129, RVA 0xE79A0).
/// @param osMajorVersion [in] Source type `DWORD`.
/// @param osMinorVersion [in] Source type `DWORD`.
/// @param spMajorVersion [in] Source type `DWORD`.
/// @param spMinorVersion [in] Source type `DWORD`.
/// @param returnedProductType [out,optional] Source type `PDWORD`.
/// @return `NtBoolean`.
/// @note Kernel path: `NtQueryLicenseValue`
/// @note Win32 callers: `kernelbase!GetProductInfo`
using TFnRtlGetProductInfo = NtBoolean(CBNT_NTAPI*)(
    std::uint32_t osMajorVersion,
    std::uint32_t osMinorVersion,
    std::uint32_t spMajorVersion,
    std::uint32_t spMinorVersion,
    std::uint32_t* returnedProductType);
/// @brief Dynamically resolves `RtlGetProductInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetProductInfo, NativeError> ResolveRtlGetProductInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetProductInfo>(s_cache, ModuleNames::NtDll, "RtlGetProductInfo");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlGetProductInfo(
    std::uint32_t osMajorVersion,
    std::uint32_t osMinorVersion,
    std::uint32_t spMajorVersion,
    std::uint32_t spMinorVersion,
    std::uint32_t* returnedProductType) noexcept
{
    const auto fn = ResolveRtlGetProductInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(osMajorVersion, osMinorVersion, spMajorVersion, spMinorVersion, returnedProductType);
}

/// @brief Exported ntdll routine `RtlGetReturnAddressHijackTarget` (SDK-verified, ordinal 1130, RVA 0x1247D0).
/// @return `ULongPtr`.
using TFnRtlGetReturnAddressHijackTarget = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetReturnAddressHijackTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetReturnAddressHijackTarget, NativeError> ResolveRtlGetReturnAddressHijackTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetReturnAddressHijackTarget>(s_cache, ModuleNames::NtDll, "RtlGetReturnAddressHijackTarget");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeRtlGetReturnAddressHijackTarget() noexcept
{
    const auto fn = ResolveRtlGetReturnAddressHijackTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlGetSessionProperties` (clean-room binary inference, ordinal 1134, RVA 0x13E3B0).
/// @param handle [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationJobObject`
using TFnRtlGetSessionProperties = NtStatus(CBNT_NTAPI*)(ULongPtr handle, void* outputPointer);
/// @brief Dynamically resolves `RtlGetSessionProperties` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetSessionProperties, NativeError> ResolveRtlGetSessionProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetSessionProperties>(s_cache, ModuleNames::NtDll, "RtlGetSessionProperties");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetSessionProperties(ULongPtr handle, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlGetSessionProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, outputPointer);
}

/// @brief Exported ntdll routine `RtlGetSetBootStatusData` (clean-room binary inference, ordinal 1135, RVA 0x143B30).
/// @param file [in] Source type `HANDLE`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param inputBytes [in] Source type `const UCHAR*`.
/// @param count [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtPowerInformation`, `NtReadFile`, `NtWriteFile`
using TFnRtlGetSetBootStatusData = NtStatus(CBNT_NTAPI*)(
    NtHandle file,
    ULongPtr enabled,
    ULongPtr parameter,
    const std::uint8_t* inputBytes,
    ULongPtr count,
    void* outputPointer);
/// @brief Dynamically resolves `RtlGetSetBootStatusData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetSetBootStatusData, NativeError> ResolveRtlGetSetBootStatusData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetSetBootStatusData>(s_cache, ModuleNames::NtDll, "RtlGetSetBootStatusData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetSetBootStatusData(
    NtHandle file,
    ULongPtr enabled,
    ULongPtr parameter,
    const std::uint8_t* inputBytes,
    ULongPtr count,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlGetSetBootStatusData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, enabled, parameter, inputBytes, count, outputPointer);
}

/// @brief Exported ntdll routine `RtlGetSuiteMask` (clean-room binary inference, ordinal 1136, RVA 0x63C0).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Win32 callers: `ntdll!RtlGetVersion`
using TFnRtlGetSuiteMask = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetSuiteMask` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetSuiteMask, NativeError> ResolveRtlGetSuiteMask() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetSuiteMask>(s_cache, ModuleNames::NtDll, "RtlGetSuiteMask");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetSuiteMask() noexcept
{
    const auto fn = ResolveRtlGetSuiteMask();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlGetSystemBootStatus` (manual-audited, ordinal 1137, RVA 0x10CA90).
/// @param bootStatusInformationClass [in] Source type `ULONG`.
/// @param dataBuffer [out] Source type `PVOID`.
/// @param dataLength [in] Source type `ULONG`.
/// @param returnLength [out,optional] Source type `PULONG`.
/// @return `NtStatus`.
/// @note SysWOW64 ntdll.dll ret 10h (16B = 4 params) on 26100 & 26340; x64 forwards r9 to NtPowerInformation.h:12431 commented out 4th param.
/// @note Kernel path: `NtPowerInformation`
using TFnRtlGetSystemBootStatus = NtStatus(CBNT_NTAPI*)(
    std::uint32_t bootStatusInformationClass,
    void* dataBuffer,
    std::uint32_t dataLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `RtlGetSystemBootStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetSystemBootStatus, NativeError> ResolveRtlGetSystemBootStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetSystemBootStatus>(s_cache, ModuleNames::NtDll, "RtlGetSystemBootStatus");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetSystemBootStatus(
    std::uint32_t bootStatusInformationClass,
    void* dataBuffer,
    std::uint32_t dataLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveRtlGetSystemBootStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bootStatusInformationClass, dataBuffer, dataLength, returnLength);
}

/// @brief Exported ntdll routine `RtlGetSystemBootStatusEx` (clean-room binary inference, ordinal 1138, RVA 0x125E90).
/// @param bootStatusInformationClass [in] Source type `ULONG`.
/// @param outputBufferLength [in] Source type `ULONG`.
/// @param outputBuffer [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtPowerInformation`
using TFnRtlGetSystemBootStatusEx = void(CBNT_NTAPI*)(
    std::uint32_t bootStatusInformationClass,
    std::uint32_t outputBufferLength,
    void* outputBuffer);
/// @brief Dynamically resolves `RtlGetSystemBootStatusEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetSystemBootStatusEx, NativeError> ResolveRtlGetSystemBootStatusEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetSystemBootStatusEx>(s_cache, ModuleNames::NtDll, "RtlGetSystemBootStatusEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetSystemBootStatusEx(
    std::uint32_t bootStatusInformationClass,
    std::uint32_t outputBufferLength,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveRtlGetSystemBootStatusEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(bootStatusInformationClass, outputBufferLength, outputBuffer);
    return {};
}

/// @brief Exported ntdll routine `RtlGetSystemGlobalData` (SDK-verified, ordinal 1139, RVA 0xD7630).
/// @param dataId [in] Source type `RTL_SYSTEM_GLOBAL_DATA_ID`.
/// @param buffer [in,out] Source type `PVOID`.
/// @param size [in] Source type `DWORD`.
/// @return `std::uint32_t`.
/// @note Win32 callers: `kernelbase!GetDynamicTimeZoneInformation`, `kernelbase!GetTimeZoneInformation`, `kernelbase!SystemTimeToTzSpecificLocalTime`
using TFnRtlGetSystemGlobalData = std::uint32_t(CBNT_NTAPI*)(std::uint32_t dataId, void* buffer, std::uint32_t size);
/// @brief Dynamically resolves `RtlGetSystemGlobalData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetSystemGlobalData, NativeError> ResolveRtlGetSystemGlobalData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetSystemGlobalData>(s_cache, ModuleNames::NtDll, "RtlGetSystemGlobalData");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlGetSystemGlobalData(std::uint32_t dataId, void* buffer, std::uint32_t size) noexcept
{
    const auto fn = ResolveRtlGetSystemGlobalData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dataId, buffer, size);
}

/// @brief Exported ntdll routine `RtlGetSystemPreferredUILanguages` (clean-room binary inference, ordinal 1140, RVA 0x999D0).
/// @param flags [in] Source type `ULONG`.
/// @param string [out,optional] Source type `PWSTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputValue [out,optional] Source type `PULONG`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtInitializeNlsFiles`, `NtIsUILanguageComitted`, `NtOpenFile`, `NtOpenKey`, `NtQueryInformationToken`, `NtQueryInstallUILanguage`
using TFnRtlGetSystemPreferredUILanguages = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    wchar_t* string,
    void* outputPointer,
    std::uint32_t* outputValue,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlGetSystemPreferredUILanguages` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetSystemPreferredUILanguages, NativeError> ResolveRtlGetSystemPreferredUILanguages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetSystemPreferredUILanguages>(s_cache, ModuleNames::NtDll, "RtlGetSystemPreferredUILanguages");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetSystemPreferredUILanguages(
    std::uint32_t flags,
    wchar_t* string,
    void* outputPointer,
    std::uint32_t* outputValue,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlGetSystemPreferredUILanguages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, string, outputPointer, outputValue, outputPointer2);
}

/// @brief Exported ntdll routine `RtlGetSystemTimeAndBias` (clean-room binary inference, ordinal 1141, RVA 0xDE940).
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @param outputPointer3 [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!FileTimeToLocalFileTime`, `kernelbase!GetLocalTime`, `kernelbase!LocalFileTimeToFileTime`, `kernelbase!SetLocalTime`
using TFnRtlGetSystemTimeAndBias = NtStatus(CBNT_NTAPI*)(void* outputPointer, void* outputPointer2, void* outputPointer3);
/// @brief Dynamically resolves `RtlGetSystemTimeAndBias` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetSystemTimeAndBias, NativeError> ResolveRtlGetSystemTimeAndBias() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetSystemTimeAndBias>(s_cache, ModuleNames::NtDll, "RtlGetSystemTimeAndBias");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetSystemTimeAndBias(void* outputPointer, void* outputPointer2, void* outputPointer3) noexcept
{
    const auto fn = ResolveRtlGetSystemTimeAndBias();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, outputPointer2, outputPointer3);
}

/// @brief Exported ntdll routine `RtlGetSystemTimePrecise` (clean-room binary inference, ordinal 1142, RVA 0x8E350).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Kernel path: `NtQueryPerformanceCounter`
/// @note Win32 callers: `kernelbase!GetSystemTimePreciseAsFileTime`
using TFnRtlGetSystemTimePrecise = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetSystemTimePrecise` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetSystemTimePrecise, NativeError> ResolveRtlGetSystemTimePrecise() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetSystemTimePrecise>(s_cache, ModuleNames::NtDll, "RtlGetSystemTimePrecise");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetSystemTimePrecise() noexcept
{
    const auto fn = ResolveRtlGetSystemTimePrecise();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlGetUILanguageInfo` (clean-room binary inference, ordinal 1148, RVA 0xD000).
/// @param flags [in] Source type `ULONG`.
/// @param newLanguage [out] Source type `PWSTR`.
/// @param string [out,optional] Source type `PWSTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtInitializeNlsFiles`, `NtOpenKey`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryValueKey`
/// @note Win32 callers: `kernel32!NotifyUILanguageChange`
using TFnRtlGetUILanguageInfo = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    wchar_t* newLanguage,
    wchar_t* string,
    void* outputPointer,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlGetUILanguageInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetUILanguageInfo, NativeError> ResolveRtlGetUILanguageInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetUILanguageInfo>(s_cache, ModuleNames::NtDll, "RtlGetUILanguageInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetUILanguageInfo(
    std::uint32_t flags,
    wchar_t* newLanguage,
    wchar_t* string,
    void* outputPointer,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlGetUILanguageInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, newLanguage, string, outputPointer, outputPointer2);
}

/// @brief Exported ntdll routine `RtlGetUmsCompletionListEvent` (manual-audited, ordinal 1149, RVA 0x149B80).
/// @return `NtStatus`.
/// @note The former request to obtain the event for a scheduler completion list resolves to a shared unavailable-service entry on both inspected x64 builds. It returns STATUS_NOT_SUPPORTED immediately without reading arguments or modifying caller storage.
using TFnRtlGetUmsCompletionListEvent = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetUmsCompletionListEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetUmsCompletionListEvent, NativeError> ResolveRtlGetUmsCompletionListEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetUmsCompletionListEvent>(s_cache, ModuleNames::NtDll, "RtlGetUmsCompletionListEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetUmsCompletionListEvent() noexcept
{
    const auto fn = ResolveRtlGetUmsCompletionListEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlGetUnloadEventTrace` (clean-room binary inference, ordinal 1150, RVA 0x1632D0).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlGetUnloadEventTrace = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetUnloadEventTrace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetUnloadEventTrace, NativeError> ResolveRtlGetUnloadEventTrace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetUnloadEventTrace>(s_cache, ModuleNames::NtDll, "RtlGetUnloadEventTrace");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetUnloadEventTrace() noexcept
{
    const auto fn = ResolveRtlGetUnloadEventTrace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlGetUnloadEventTraceEx` (clean-room binary inference, ordinal 1151, RVA 0xF81B0).
/// @param elementSize [out] Source type `PVOID`.
/// @param elementCount [out] Source type `PVOID`.
/// @param eventTrace [out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlGetUnloadEventTraceEx = void(CBNT_NTAPI*)(void* elementSize, void* elementCount, void* eventTrace);
/// @brief Dynamically resolves `RtlGetUnloadEventTraceEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetUnloadEventTraceEx, NativeError> ResolveRtlGetUnloadEventTraceEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetUnloadEventTraceEx>(s_cache, ModuleNames::NtDll, "RtlGetUnloadEventTraceEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetUnloadEventTraceEx(void* elementSize, void* elementCount, void* eventTrace) noexcept
{
    const auto fn = ResolveRtlGetUnloadEventTraceEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(elementSize, elementCount, eventTrace);
    return {};
}

/// @brief Exported ntdll routine `RtlGetUserPreferredUILanguages` (clean-room binary inference, ordinal 1153, RVA 0x98F70).
/// @param flags [in] Source type `ULONG`.
/// @param string [out,optional] Source type `PWSTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputValue [out] Source type `PULONG`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtEnumerateValueKey`, `NtInitializeNlsFiles`, `NtIsUILanguageComitted`, `NtOpenKey`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryInstallUILanguage`
using TFnRtlGetUserPreferredUILanguages = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    wchar_t* string,
    void* outputPointer,
    std::uint32_t* outputValue,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlGetUserPreferredUILanguages` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetUserPreferredUILanguages, NativeError> ResolveRtlGetUserPreferredUILanguages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetUserPreferredUILanguages>(s_cache, ModuleNames::NtDll, "RtlGetUserPreferredUILanguages");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetUserPreferredUILanguages(
    std::uint32_t flags,
    wchar_t* string,
    void* outputPointer,
    std::uint32_t* outputValue,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlGetUserPreferredUILanguages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, string, outputPointer, outputValue, outputPointer2);
}

/// @brief Exported ntdll routine `RtlGetVersion` (clean-room binary inference, ordinal 1154, RVA 0x5FD0).
/// @param versionInformation [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtQueryLicenseValue`, `NtQuerySystemInformationEx`
/// @note Win32 callers: `imagehlp!UpdateDebugInfoFileEx`, `kernelbase!GetVersionExW`, `ntdll!RtlpGetDeviceFamilyInfoEnum`, `setupapi!SetupDiBuildDriverInfoList`
using TFnRtlGetVersion = NtStatus(CBNT_NTAPI*)(void* versionInformation);
/// @brief Dynamically resolves `RtlGetVersion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetVersion, NativeError> ResolveRtlGetVersion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetVersion>(s_cache, ModuleNames::NtDll, "RtlGetVersion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetVersion(void* versionInformation) noexcept
{
    const auto fn = ResolveRtlGetVersion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(versionInformation);
}

/// @brief Exported ntdll routine `RtlGrowFunctionTable` (SDK-verified, ordinal 1155, RVA 0xF86D0).
/// @param dynamicTable [in,out] Source type `PVOID`.
/// @param newEntryCount [in] Source type `DWORD`.
/// @return `void`.
using TFnRtlGrowFunctionTable = void(CBNT_NTAPI*)(void* dynamicTable, std::uint32_t newEntryCount);
/// @brief Dynamically resolves `RtlGrowFunctionTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGrowFunctionTable, NativeError> ResolveRtlGrowFunctionTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGrowFunctionTable>(s_cache, ModuleNames::NtDll, "RtlGrowFunctionTable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGrowFunctionTable(void* dynamicTable, std::uint32_t newEntryCount) noexcept
{
    const auto fn = ResolveRtlGrowFunctionTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(dynamicTable, newEntryCount);
    return {};
}

/// @brief Exported ntdll routine `RtlGuardCheckLongJumpTarget` (clean-room binary inference, ordinal 1156, RVA 0xE0CC0).
/// @param address [in] Source type `const void*`.
/// @param parameter [in,optional] Source type `ULONG_PTR`.
/// @param outputFlag [out,optional] Source type `PBOOLEAN`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnRtlGuardCheckLongJumpTarget = NtStatus(CBNT_NTAPI*)(const void* address, ULongPtr parameter, NtBoolean* outputFlag);
/// @brief Dynamically resolves `RtlGuardCheckLongJumpTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGuardCheckLongJumpTarget, NativeError> ResolveRtlGuardCheckLongJumpTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGuardCheckLongJumpTarget>(s_cache, ModuleNames::NtDll, "RtlGuardCheckLongJumpTarget");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGuardCheckLongJumpTarget(const void* address, ULongPtr parameter, NtBoolean* outputFlag) noexcept
{
    const auto fn = ResolveRtlGuardCheckLongJumpTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(address, parameter, outputFlag);
}

/// @brief Exported ntdll routine `RtlIdnToAscii` (clean-room binary inference, ordinal 1160, RVA 0xBD040).
/// @param flags [in] Source type `ULONG`.
/// @param unicodeCharStr [out] Source type `PWSTR`.
/// @param unicodeChar [in] Source type `ULONG_PTR`.
/// @param asciiCharStr [in] Source type `PWSTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtGetNlsSectionPtr`
/// @note Win32 callers: `iphlpapi!ParseNetworkString`, `kernelbase!IdnToAscii`
using TFnRtlIdnToAscii = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    wchar_t* unicodeCharStr,
    ULongPtr unicodeChar,
    wchar_t* asciiCharStr,
    void* outputPointer);
/// @brief Dynamically resolves `RtlIdnToAscii` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIdnToAscii, NativeError> ResolveRtlIdnToAscii() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIdnToAscii>(s_cache, ModuleNames::NtDll, "RtlIdnToAscii");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIdnToAscii(
    std::uint32_t flags,
    wchar_t* unicodeCharStr,
    ULongPtr unicodeChar,
    wchar_t* asciiCharStr,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlIdnToAscii();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, unicodeCharStr, unicodeChar, asciiCharStr, outputPointer);
}

/// @brief Exported ntdll routine `RtlIncrementCorrelationVector` (SDK-verified, ordinal 1170, RVA 0xF5000).
/// @param correlationVector [in,out] Source type `PCORRELATION_VECTOR`.
/// @return `std::uint32_t`.
using TFnRtlIncrementCorrelationVector = std::uint32_t(CBNT_NTAPI*)(const void* correlationVector);
/// @brief Dynamically resolves `RtlIncrementCorrelationVector` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIncrementCorrelationVector, NativeError> ResolveRtlIncrementCorrelationVector() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIncrementCorrelationVector>(s_cache, ModuleNames::NtDll, "RtlIncrementCorrelationVector");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlIncrementCorrelationVector(const void* correlationVector) noexcept
{
    const auto fn = ResolveRtlIncrementCorrelationVector();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(correlationVector);
}

/// @brief Exported ntdll routine `RtlInitCodePageTable` (clean-room binary inference, ordinal 1174, RVA 0xEA740).
/// @param contextStruct [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlInitCodePageTable = void(CBNT_NTAPI*)(void* contextStruct, void* outputPointer);
/// @brief Dynamically resolves `RtlInitCodePageTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitCodePageTable, NativeError> ResolveRtlInitCodePageTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitCodePageTable>(s_cache, ModuleNames::NtDll, "RtlInitCodePageTable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitCodePageTable(void* contextStruct, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlInitCodePageTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextStruct, outputPointer);
    return {};
}

/// @brief Exported ntdll routine `RtlInitNlsTables` (manual-audited, ordinal 1177, RVA 0xFA5F0).
/// @param ansiNlsBase [in] Source type `PUSHORT`.
/// @param oemNlsBase [in] Source type `PUSHORT`.
/// @param languageNlsBase [in] Source type `PUSHORT`.
/// @param tableInfo [out] Source type `PVOID`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnRtlInitNlsTables = void(CBNT_NTAPI*)(
    std::uint16_t* ansiNlsBase,
    std::uint16_t* oemNlsBase,
    std::uint16_t* languageNlsBase,
    void* tableInfo);
/// @brief Dynamically resolves `RtlInitNlsTables` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitNlsTables, NativeError> ResolveRtlInitNlsTables() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitNlsTables>(s_cache, ModuleNames::NtDll, "RtlInitNlsTables");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitNlsTables(
    std::uint16_t* ansiNlsBase,
    std::uint16_t* oemNlsBase,
    std::uint16_t* languageNlsBase,
    void* tableInfo) noexcept
{
    const auto fn = ResolveRtlInitNlsTables();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(ansiNlsBase, oemNlsBase, languageNlsBase, tableInfo);
    return {};
}

/// @brief Exported ntdll routine `RtlInitializeBitMap` (clean-room binary inference, ordinal 1188, RVA 0xF3390).
/// @param bitMapHeader [out] Source type `PRTL_BITMAP`.
/// @param bitMapBuffer [in] Source type `PULONG`.
/// @param sizeOfBitMap [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlInitializeBitMap = void(CBNT_NTAPI*)(
    RtlBitmap* bitMapHeader,
    std::uint32_t* bitMapBuffer,
    std::uint32_t sizeOfBitMap);
/// @brief Dynamically resolves `RtlInitializeBitMap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeBitMap, NativeError> ResolveRtlInitializeBitMap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeBitMap>(s_cache, ModuleNames::NtDll, "RtlInitializeBitMap");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitializeBitMap(
    RtlBitmap* bitMapHeader,
    std::uint32_t* bitMapBuffer,
    std::uint32_t sizeOfBitMap) noexcept
{
    const auto fn = ResolveRtlInitializeBitMap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(bitMapHeader, bitMapBuffer, sizeOfBitMap);
    return {};
}

/// @brief Exported ntdll routine `RtlInitializeBitMapEx` (clean-room binary inference, ordinal 1189, RVA 0xD9670).
/// @param bitMapHeader [out] Source type `PRTL_BITMAP`.
/// @param bitMapBuffer [in] Source type `PULONG`.
/// @param sizeOfBitMap [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlInitializeBitMapEx = void(CBNT_NTAPI*)(
    RtlBitmap* bitMapHeader,
    std::uint32_t* bitMapBuffer,
    std::uint32_t sizeOfBitMap);
/// @brief Dynamically resolves `RtlInitializeBitMapEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeBitMapEx, NativeError> ResolveRtlInitializeBitMapEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeBitMapEx>(s_cache, ModuleNames::NtDll, "RtlInitializeBitMapEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitializeBitMapEx(
    RtlBitmap* bitMapHeader,
    std::uint32_t* bitMapBuffer,
    std::uint32_t sizeOfBitMap) noexcept
{
    const auto fn = ResolveRtlInitializeBitMapEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(bitMapHeader, bitMapBuffer, sizeOfBitMap);
    return {};
}

/// @brief Exported ntdll routine `RtlInitializeCorrelationVector` (SDK-verified, ordinal 1192, RVA 0x107C70).
/// @param correlationVector [out] Source type `PCORRELATION_VECTOR`.
/// @param version [in] Source type `int`.
/// @param guid [in,optional] Source type `const GUID*`.
/// @return `std::uint32_t`.
using TFnRtlInitializeCorrelationVector = std::uint32_t(CBNT_NTAPI*)(const void* correlationVector, std::int32_t version, const GUID* guid);
/// @brief Dynamically resolves `RtlInitializeCorrelationVector` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeCorrelationVector, NativeError> ResolveRtlInitializeCorrelationVector() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeCorrelationVector>(s_cache, ModuleNames::NtDll, "RtlInitializeCorrelationVector");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlInitializeCorrelationVector(const void* correlationVector, std::int32_t version, const GUID* guid) noexcept
{
    const auto fn = ResolveRtlInitializeCorrelationVector();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(correlationVector, version, guid);
}

/// @brief Exported ntdll routine `RtlInitializeHandleTable` (clean-room binary inference, ordinal 1200, RVA 0xFC1C0).
/// @param handleTableContext [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG`.
/// @param outputValue [out] Source type `PULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlInitializeHandleTable = void(CBNT_NTAPI*)(
    ULongPtr handleTableContext,
    std::uint32_t flags,
    std::uint32_t* outputValue);
/// @brief Dynamically resolves `RtlInitializeHandleTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeHandleTable, NativeError> ResolveRtlInitializeHandleTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeHandleTable>(s_cache, ModuleNames::NtDll, "RtlInitializeHandleTable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitializeHandleTable(
    ULongPtr handleTableContext,
    std::uint32_t flags,
    std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveRtlInitializeHandleTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handleTableContext, flags, outputValue);
    return {};
}

/// @brief Exported ntdll routine `RtlInitializeNtUserPfn` (clean-room binary inference, ordinal 1201, RVA 0x1224A0).
/// @param source [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @param source2 [in] Source type `const void*`.
/// @param length2 [in] Source type `SIZE_T`.
/// @param source3 [in] Source type `const void*`.
/// @param length3 [in] Source type `SIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnRtlInitializeNtUserPfn = NtStatus(CBNT_NTAPI*)(
    const void* source,
    SizeT length,
    const void* source2,
    SizeT length2,
    const void* source3,
    SizeT length3);
/// @brief Dynamically resolves `RtlInitializeNtUserPfn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeNtUserPfn, NativeError> ResolveRtlInitializeNtUserPfn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeNtUserPfn>(s_cache, ModuleNames::NtDll, "RtlInitializeNtUserPfn");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitializeNtUserPfn(
    const void* source,
    SizeT length,
    const void* source2,
    SizeT length2,
    const void* source3,
    SizeT length3) noexcept
{
    const auto fn = ResolveRtlInitializeNtUserPfn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, length, source2, length2, source3, length3);
}

/// @brief Exported ntdll routine `RtlInitializeRXact` (clean-room binary inference, ordinal 1202, RVA 0xFB630).
/// @param rXactContext [in] Source type `ULONG_PTR`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtDeleteKey`, `NtDeleteValueKey`, `NtQueryValueKey`, `NtSetValueKey`
using TFnRtlInitializeRXact = NtStatus(CBNT_NTAPI*)(ULongPtr rXactContext, ULongPtr enabled, void* outputPointer);
/// @brief Dynamically resolves `RtlInitializeRXact` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeRXact, NativeError> ResolveRtlInitializeRXact() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeRXact>(s_cache, ModuleNames::NtDll, "RtlInitializeRXact");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitializeRXact(ULongPtr rXactContext, ULongPtr enabled, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlInitializeRXact();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rXactContext, enabled, outputPointer);
}

/// @brief Exported ntdll routine `RtlInstallFunctionTableCallback` (SDK-verified, ordinal 1213, RVA 0xDBD50).
/// @param tableIdentifier [in] Source type `DWORD64`.
/// @param baseAddress [in] Source type `DWORD64`.
/// @param length [in] Source type `DWORD`.
/// @param callback [in] Source type `PGET_RUNTIME_FUNCTION_CALLBACK`.
/// @param context [in,optional] Source type `PVOID`.
/// @param outOfProcessCallbackDll [in,optional] Source type `PCWSTR`.
/// @return `NtBoolean`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQuerySystemTime`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnRtlInstallFunctionTableCallback = NtBoolean(__cdecl*)(
    std::uint64_t tableIdentifier,
    std::uint64_t baseAddress,
    std::uint32_t length,
    void* callback,
    void* context,
    const wchar_t* outOfProcessCallbackDll);
/// @brief Dynamically resolves `RtlInstallFunctionTableCallback` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInstallFunctionTableCallback, NativeError> ResolveRtlInstallFunctionTableCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInstallFunctionTableCallback>(s_cache, ModuleNames::NtDll, "RtlInstallFunctionTableCallback");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlInstallFunctionTableCallback(
    std::uint64_t tableIdentifier,
    std::uint64_t baseAddress,
    std::uint32_t length,
    void* callback,
    void* context,
    const wchar_t* outOfProcessCallbackDll) noexcept
{
    const auto fn = ResolveRtlInstallFunctionTableCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tableIdentifier, baseAddress, length, callback, context, outOfProcessCallbackDll);
}

/// @brief Exported ntdll routine `RtlIsApiSetImplemented` (clean-room binary inference, ordinal 1244, RVA 0x10BA90).
/// @param contract [out] Source type `PSTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!IsApiSetImplemented`
using TFnRtlIsApiSetImplemented = NtBoolean(CBNT_NTAPI*)(char* contract);
/// @brief Dynamically resolves `RtlIsApiSetImplemented` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsApiSetImplemented, NativeError> ResolveRtlIsApiSetImplemented() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsApiSetImplemented>(s_cache, ModuleNames::NtDll, "RtlIsApiSetImplemented");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsApiSetImplemented(char* contract) noexcept
{
    const auto fn = ResolveRtlIsApiSetImplemented();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contract);
}

/// @brief Exported ntdll routine `RtlIsCloudFilesPlaceholder` (clean-room binary inference, ordinal 1246, RVA 0xF41F0).
/// @param fileAttributes [in] Source type `ULONG_PTR`.
/// @param reparseTag [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlIsCloudFilesPlaceholder = NtBoolean(CBNT_NTAPI*)(ULongPtr fileAttributes, ULongPtr reparseTag);
/// @brief Dynamically resolves `RtlIsCloudFilesPlaceholder` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsCloudFilesPlaceholder, NativeError> ResolveRtlIsCloudFilesPlaceholder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsCloudFilesPlaceholder>(s_cache, ModuleNames::NtDll, "RtlIsCloudFilesPlaceholder");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsCloudFilesPlaceholder(ULongPtr fileAttributes, ULongPtr reparseTag) noexcept
{
    const auto fn = ResolveRtlIsCloudFilesPlaceholder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileAttributes, reparseTag);
}

/// @brief Exported ntdll routine `RtlIsDosDeviceName_U` (clean-room binary inference, ordinal 1252, RVA 0xE1190).
/// @param dosFileName [in,optional] Source type `PCWSTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!CreateDirectoryExW`, `kernelbase!CreateProcessInternalW`, `kernelbase!GetFileAttributesW`, `kernelbase!GetTempFileNameW`, `kernelbase!MoveFileWithProgressTransactedW`
using TFnRtlIsDosDeviceName_U = NtBoolean(CBNT_NTAPI*)(const wchar_t* dosFileName);
/// @brief Dynamically resolves `RtlIsDosDeviceName_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsDosDeviceName_U, NativeError> ResolveRtlIsDosDeviceName_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsDosDeviceName_U>(s_cache, ModuleNames::NtDll, "RtlIsDosDeviceName_U");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsDosDeviceName_U(const wchar_t* dosFileName) noexcept
{
    const auto fn = ResolveRtlIsDosDeviceName_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dosFileName);
}

/// @brief Exported ntdll routine `RtlIsEcCode` (SDK-verified, ordinal 1253, RVA 0x137D00).
/// @param codePointer [in] Source type `DWORD64`.
/// @return `NtBoolean`.
using TFnRtlIsEcCode = NtBoolean(CBNT_NTAPI*)(std::uint64_t codePointer);
/// @brief Dynamically resolves `RtlIsEcCode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsEcCode, NativeError> ResolveRtlIsEcCode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsEcCode>(s_cache, ModuleNames::NtDll, "RtlIsEcCode");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsEcCode(std::uint64_t codePointer) noexcept
{
    const auto fn = ResolveRtlIsEcCode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(codePointer);
}

/// @brief Exported ntdll routine `RtlIsElevatedRid` (clean-room binary inference, ordinal 1254, RVA 0x101D00).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlIsElevatedRid = NtBoolean(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlIsElevatedRid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsElevatedRid, NativeError> ResolveRtlIsElevatedRid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsElevatedRid>(s_cache, ModuleNames::NtDll, "RtlIsElevatedRid");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsElevatedRid(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlIsElevatedRid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `RtlIsMultiSessionSku` (clean-room binary inference, ordinal 1259, RVA 0x8B1E0).
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!OpenRegKey`
using TFnRtlIsMultiSessionSku = NtBoolean(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlIsMultiSessionSku` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsMultiSessionSku, NativeError> ResolveRtlIsMultiSessionSku() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsMultiSessionSku>(s_cache, ModuleNames::NtDll, "RtlIsMultiSessionSku");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsMultiSessionSku() noexcept
{
    const auto fn = ResolveRtlIsMultiSessionSku();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlIsMultiUsersInSessionSku` (clean-room binary inference, ordinal 1260, RVA 0xF0190).
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!OpenRegKey`
using TFnRtlIsMultiUsersInSessionSku = NtBoolean(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlIsMultiUsersInSessionSku` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsMultiUsersInSessionSku, NativeError> ResolveRtlIsMultiUsersInSessionSku() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsMultiUsersInSessionSku>(s_cache, ModuleNames::NtDll, "RtlIsMultiUsersInSessionSku");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsMultiUsersInSessionSku() noexcept
{
    const auto fn = ResolveRtlIsMultiUsersInSessionSku();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlIsNameInExpression` (clean-room binary inference, ordinal 1261, RVA 0xA3AD0).
/// @param expression [in] Source type `PUNICODE_STRING`.
/// @param name [in] Source type `PUNICODE_STRING`.
/// @param ignoreCase [in] Source type `BOOLEAN`.
/// @param upcaseTable [in,optional] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlIsNameInExpression = NtBoolean(CBNT_NTAPI*)(
    UnicodeString* expression,
    UnicodeString* name,
    NtBoolean ignoreCase,
    ULongPtr upcaseTable);
/// @brief Dynamically resolves `RtlIsNameInExpression` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsNameInExpression, NativeError> ResolveRtlIsNameInExpression() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsNameInExpression>(s_cache, ModuleNames::NtDll, "RtlIsNameInExpression");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsNameInExpression(
    UnicodeString* expression,
    UnicodeString* name,
    NtBoolean ignoreCase,
    ULongPtr upcaseTable) noexcept
{
    const auto fn = ResolveRtlIsNameInExpression();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(expression, name, ignoreCase, upcaseTable);
}

/// @brief Exported ntdll routine `RtlIsNameLegalDOS8Dot3` (SDK-verified, ordinal 1263, RVA 0x14AE20).
/// @param name [in] Source type `PUNICODE_STRING`.
/// @param oemName [in,out,optional] Source type `PVOID`.
/// @param nameContainsSpaces [in,out,optional] Source type `PBOOLEAN`.
/// @return `NtBoolean`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernel32!CheckNameLegalDOS8Dot3W`
using TFnRtlIsNameLegalDOS8Dot3 = NtBoolean(CBNT_NTAPI*)(UnicodeString* name, void* oemName, NtBoolean* nameContainsSpaces);
/// @brief Dynamically resolves `RtlIsNameLegalDOS8Dot3` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsNameLegalDOS8Dot3, NativeError> ResolveRtlIsNameLegalDOS8Dot3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsNameLegalDOS8Dot3>(s_cache, ModuleNames::NtDll, "RtlIsNameLegalDOS8Dot3");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsNameLegalDOS8Dot3(UnicodeString* name, void* oemName, NtBoolean* nameContainsSpaces) noexcept
{
    const auto fn = ResolveRtlIsNameLegalDOS8Dot3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(name, oemName, nameContainsSpaces);
}

/// @brief Exported ntdll routine `RtlIsNonEmptyDirectoryReparsePointAllowed` (clean-room binary inference, ordinal 1264, RVA 0x1036B0).
/// @param flags [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlIsNonEmptyDirectoryReparsePointAllowed = NtBoolean(CBNT_NTAPI*)(ULongPtr flags);
/// @brief Dynamically resolves `RtlIsNonEmptyDirectoryReparsePointAllowed` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsNonEmptyDirectoryReparsePointAllowed, NativeError> ResolveRtlIsNonEmptyDirectoryReparsePointAllowed() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsNonEmptyDirectoryReparsePointAllowed>(s_cache, ModuleNames::NtDll, "RtlIsNonEmptyDirectoryReparsePointAllowed");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsNonEmptyDirectoryReparsePointAllowed(ULongPtr flags) noexcept
{
    const auto fn = ResolveRtlIsNonEmptyDirectoryReparsePointAllowed();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}

/// @brief Exported ntdll routine `RtlIsPartialPlaceholder` (clean-room binary inference, ordinal 1268, RVA 0xF1BC0).
/// @param flags [in] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlIsPartialPlaceholder = NtBoolean(CBNT_NTAPI*)(std::uint32_t flags, std::uint32_t value);
/// @brief Dynamically resolves `RtlIsPartialPlaceholder` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsPartialPlaceholder, NativeError> ResolveRtlIsPartialPlaceholder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsPartialPlaceholder>(s_cache, ModuleNames::NtDll, "RtlIsPartialPlaceholder");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsPartialPlaceholder(std::uint32_t flags, std::uint32_t value) noexcept
{
    const auto fn = ResolveRtlIsPartialPlaceholder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, value);
}

/// @brief Exported ntdll routine `RtlIsPartialPlaceholderFileHandle` (clean-room binary inference, ordinal 1269, RVA 0x10B950).
/// @param fileHandle [in] Source type `HANDLE`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationFile`
using TFnRtlIsPartialPlaceholderFileHandle = NtBoolean(CBNT_NTAPI*)(NtHandle fileHandle, void* outputPointer);
/// @brief Dynamically resolves `RtlIsPartialPlaceholderFileHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsPartialPlaceholderFileHandle, NativeError> ResolveRtlIsPartialPlaceholderFileHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsPartialPlaceholderFileHandle>(s_cache, ModuleNames::NtDll, "RtlIsPartialPlaceholderFileHandle");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsPartialPlaceholderFileHandle(NtHandle fileHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlIsPartialPlaceholderFileHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, outputPointer);
}

/// @brief Exported ntdll routine `RtlIsPartialPlaceholderFileInfo` (clean-room binary inference, ordinal 1270, RVA 0x14C050).
/// @param inputBuffer [in] Source type `const ULONG*`.
/// @param inputBufferLength [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlIsPartialPlaceholderFileInfo = NtBoolean(CBNT_NTAPI*)(
    const std::uint32_t* inputBuffer,
    ULongPtr inputBufferLength,
    void* outputPointer);
/// @brief Dynamically resolves `RtlIsPartialPlaceholderFileInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsPartialPlaceholderFileInfo, NativeError> ResolveRtlIsPartialPlaceholderFileInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsPartialPlaceholderFileInfo>(s_cache, ModuleNames::NtDll, "RtlIsPartialPlaceholderFileInfo");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsPartialPlaceholderFileInfo(
    const std::uint32_t* inputBuffer,
    ULongPtr inputBufferLength,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlIsPartialPlaceholderFileInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBufferLength, outputPointer);
}

/// @brief Exported ntdll routine `RtlIsStateSeparationEnabled` (clean-room binary inference, ordinal 1272, RVA 0xE7790).
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Win32 callers: `crypt32!CertEnumSystemStoreLocation`, `kernelbase!GetTempPath2W`
using TFnRtlIsStateSeparationEnabled = NtBoolean(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlIsStateSeparationEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsStateSeparationEnabled, NativeError> ResolveRtlIsStateSeparationEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsStateSeparationEnabled>(s_cache, ModuleNames::NtDll, "RtlIsStateSeparationEnabled");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsStateSeparationEnabled() noexcept
{
    const auto fn = ResolveRtlIsStateSeparationEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlIsUntrustedObject` (clean-room binary inference, ordinal 1275, RVA 0x13E480).
/// @param handle [in] Source type `HANDLE`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtQuerySecurityObject`
using TFnRtlIsUntrustedObject = NtBoolean(CBNT_NTAPI*)(NtHandle handle, ULongPtr parameter, void* outputPointer);
/// @brief Dynamically resolves `RtlIsUntrustedObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsUntrustedObject, NativeError> ResolveRtlIsUntrustedObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsUntrustedObject>(s_cache, ModuleNames::NtDll, "RtlIsUntrustedObject");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsUntrustedObject(NtHandle handle, ULongPtr parameter, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlIsUntrustedObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, parameter, outputPointer);
}

/// @brief Exported ntdll routine `RtlIsValidHandle` (clean-room binary inference, ordinal 1276, RVA 0xA3AA0).
/// @param validHandleData [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GlobalFlags`, `kernelbase!GlobalFree`, `kernelbase!GlobalLock`, `kernelbase!GlobalReAlloc`, `kernelbase!GlobalSize`, `kernelbase!GlobalUnlock`
using TFnRtlIsValidHandle = NtBoolean(CBNT_NTAPI*)(ULongPtr validHandleData, std::uint32_t flags);
/// @brief Dynamically resolves `RtlIsValidHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsValidHandle, NativeError> ResolveRtlIsValidHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsValidHandle>(s_cache, ModuleNames::NtDll, "RtlIsValidHandle");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsValidHandle(ULongPtr validHandleData, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlIsValidHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(validHandleData, flags);
}

/// @brief Exported ntdll routine `RtlIsValidIndexHandle` (clean-room binary inference, ordinal 1277, RVA 0xE5DE0).
/// @param validIndexHandleData [in] Source type `ULONG_PTR`.
/// @param levelHandle [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlIsValidIndexHandle = NtBoolean(CBNT_NTAPI*)(ULongPtr validIndexHandleData, ULongPtr levelHandle, void* outputPointer);
/// @brief Dynamically resolves `RtlIsValidIndexHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsValidIndexHandle, NativeError> ResolveRtlIsValidIndexHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsValidIndexHandle>(s_cache, ModuleNames::NtDll, "RtlIsValidIndexHandle");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsValidIndexHandle(ULongPtr validIndexHandleData, ULongPtr levelHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlIsValidIndexHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(validIndexHandleData, levelHandle, outputPointer);
}

/// @brief Exported ntdll routine `RtlIsValidLocaleName` (clean-room binary inference, ordinal 1278, RVA 0x998F0).
/// @param localeName [out] Source type `PWSTR`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtInitializeNlsFiles`, `NtMapViewOfSection`, `NtOpenFile`, `NtQueryValueKey`, `NtUnmapViewOfSection`
using TFnRtlIsValidLocaleName = NtBoolean(CBNT_NTAPI*)(wchar_t* localeName, std::uint32_t flags);
/// @brief Dynamically resolves `RtlIsValidLocaleName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsValidLocaleName, NativeError> ResolveRtlIsValidLocaleName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsValidLocaleName>(s_cache, ModuleNames::NtDll, "RtlIsValidLocaleName");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsValidLocaleName(wchar_t* localeName, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlIsValidLocaleName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(localeName, flags);
}

/// @brief Exported ntdll routine `RtlLCIDToCultureName` (clean-room binary inference, ordinal 1282, RVA 0xA0240).
/// @param flags [in] Source type `ULONG`.
/// @param newLanguage [in] Source type `PCWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtInitializeNlsFiles`, `NtOpenKey`, `NtQueryInformationToken`, `NtQueryValueKey`, `NtUnmapViewOfSection`
/// @note Win32 callers: `kernelbase!Internal_EnumUILanguages`
using TFnRtlLCIDToCultureName = NtStatus(CBNT_NTAPI*)(std::uint32_t flags, const wchar_t* newLanguage);
/// @brief Dynamically resolves `RtlLCIDToCultureName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLCIDToCultureName, NativeError> ResolveRtlLCIDToCultureName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLCIDToCultureName>(s_cache, ModuleNames::NtDll, "RtlLCIDToCultureName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLCIDToCultureName(std::uint32_t flags, const wchar_t* newLanguage) noexcept
{
    const auto fn = ResolveRtlLCIDToCultureName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, newLanguage);
}

/// @brief Exported ntdll routine `RtlLcidToLocaleName` (clean-room binary inference, ordinal 1284, RVA 0xA3050).
/// @param locale [in] Source type `ULONG_PTR`.
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param length [in] Source type `SIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtInitializeNlsFiles`, `NtOpenKey`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryValueKey`, `NtUnmapViewOfSection`
/// @note Win32 callers: `kernelbase!CompareStringA`, `kernelbase!CompareStringW`, `kernelbase!GetStringTypeExW`, `kernelbase!InternalLcidToName`, `kernelbase!LCIDToLocaleName`, `kernelbase!NlsValidateLocale`
using TFnRtlLcidToLocaleName = NtStatus(CBNT_NTAPI*)(ULongPtr locale, void* objectPointer, std::uint32_t flags, SizeT length);
/// @brief Dynamically resolves `RtlLcidToLocaleName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLcidToLocaleName, NativeError> ResolveRtlLcidToLocaleName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLcidToLocaleName>(s_cache, ModuleNames::NtDll, "RtlLcidToLocaleName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLcidToLocaleName(ULongPtr locale, void* objectPointer, std::uint32_t flags, SizeT length) noexcept
{
    const auto fn = ResolveRtlLcidToLocaleName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(locale, objectPointer, flags, length);
}

/// @brief Exported ntdll routine `RtlLocalTimeToSystemTime` (SDK-verified, ordinal 1293, RVA 0x149280).
/// @param localTime [in] Source type `PLARGE_INTEGER`.
/// @param systemTime [out] Source type `PLARGE_INTEGER`.
/// @return `NtStatus`.
/// @note Kernel path: `NtQuerySystemInformation`
using TFnRtlLocalTimeToSystemTime = NtStatus(CBNT_NTAPI*)(LARGE_INTEGER* localTime, LARGE_INTEGER* systemTime);
/// @brief Dynamically resolves `RtlLocalTimeToSystemTime` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLocalTimeToSystemTime, NativeError> ResolveRtlLocalTimeToSystemTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLocalTimeToSystemTime>(s_cache, ModuleNames::NtDll, "RtlLocalTimeToSystemTime");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLocalTimeToSystemTime(LARGE_INTEGER* localTime, LARGE_INTEGER* systemTime) noexcept
{
    const auto fn = ResolveRtlLocalTimeToSystemTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(localTime, systemTime);
}

/// @brief Exported ntdll routine `RtlLocaleNameToLcid` (clean-room binary inference, ordinal 1294, RVA 0xA0E10).
/// @param language [out,optional] Source type `PWSTR`.
/// @param language2 [out,optional] Source type `PWSTR`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtInitializeNlsFiles`, `NtMapViewOfSection`, `NtOpenFile`, `NtOpenKey`, `NtQueryInformationToken`, `NtQueryValueKey`
/// @note Win32 callers: `kernelbase!LoadStringByReference`
using TFnRtlLocaleNameToLcid = NtStatus(CBNT_NTAPI*)(wchar_t* language, wchar_t* language2, std::uint32_t flags);
/// @brief Dynamically resolves `RtlLocaleNameToLcid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLocaleNameToLcid, NativeError> ResolveRtlLocaleNameToLcid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLocaleNameToLcid>(s_cache, ModuleNames::NtDll, "RtlLocaleNameToLcid");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLocaleNameToLcid(wchar_t* language, wchar_t* language2, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlLocaleNameToLcid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(language, language2, flags);
}

/// @brief Exported ntdll routine `RtlLogStackBackTrace` (clean-room binary inference, ordinal 1305, RVA 0xF6120).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlLogStackBackTrace = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlLogStackBackTrace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLogStackBackTrace, NativeError> ResolveRtlLogStackBackTrace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLogStackBackTrace>(s_cache, ModuleNames::NtDll, "RtlLogStackBackTrace");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlLogStackBackTrace() noexcept
{
    const auto fn = ResolveRtlLogStackBackTrace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlLogUnexpectedCodepath` (clean-room binary inference, ordinal 1306, RVA 0x14C730).
/// @param dcHandle [in] Source type `HDC`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtQueryWnfStateData`
/// @note Win32 callers: `gdi32full!CloseEnhMetaFile`, `gdi32full!GdiPlayPageEMF`, `gdi32full!SetWinMetaFileBits`
using TFnRtlLogUnexpectedCodepath = void(CBNT_NTAPI*)(HDC dcHandle);
/// @brief Dynamically resolves `RtlLogUnexpectedCodepath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLogUnexpectedCodepath, NativeError> ResolveRtlLogUnexpectedCodepath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLogUnexpectedCodepath>(s_cache, ModuleNames::NtDll, "RtlLogUnexpectedCodepath");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlLogUnexpectedCodepath(HDC dcHandle) noexcept
{
    const auto fn = ResolveRtlLogUnexpectedCodepath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(dcHandle);
    return {};
}

/// @brief Exported ntdll routine `RtlLookupFunctionEntry` (SDK-verified, ordinal 1314, RVA 0x1D6C0).
/// @param controlPc [in] Source type `DWORD64`.
/// @param imageBase [out] Source type `PVOID`.
/// @param historyTable [in,optional] Source type `PVOID`.
/// @return `void*`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`
/// @note Win32 callers: `ntdll!RtlRaiseException`, `ntdll!RtlUnwindEx`
using TFnRtlLookupFunctionEntry = void*(CBNT_NTAPI*)(std::uint64_t controlPc, void* imageBase, void* historyTable);
/// @brief Dynamically resolves `RtlLookupFunctionEntry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLookupFunctionEntry, NativeError> ResolveRtlLookupFunctionEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLookupFunctionEntry>(s_cache, ModuleNames::NtDll, "RtlLookupFunctionEntry");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlLookupFunctionEntry(std::uint64_t controlPc, void* imageBase, void* historyTable) noexcept
{
    const auto fn = ResolveRtlLookupFunctionEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(controlPc, imageBase, historyTable);
}

/// @brief Exported ntdll routine `RtlLookupFunctionTable` (clean-room binary inference, ordinal 1315, RVA 0x1D630).
/// @param address [in] Source type `const void*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnRtlLookupFunctionTable = NtStatus(CBNT_NTAPI*)(const void* address, void* outputPointer, void* outputPointer2);
/// @brief Dynamically resolves `RtlLookupFunctionTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLookupFunctionTable, NativeError> ResolveRtlLookupFunctionTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLookupFunctionTable>(s_cache, ModuleNames::NtDll, "RtlLookupFunctionTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLookupFunctionTable(const void* address, void* outputPointer, void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlLookupFunctionTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(address, outputPointer, outputPointer2);
}

/// @brief Exported ntdll routine `RtlMakeSelfRelativeSD` (clean-room binary inference, ordinal 1316, RVA 0xB1870).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param outputValue [out,optional] Source type `PULONG`.
/// @param optionalSecurityDescriptorCount [out] Source type `PSECURITY_DESCRIPTOR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `advapi32!LsaSetSecurityObject`, `kernelbase!RegCreateKeyExInternalW`, `kernelbase!RegSetKeySecurity`, `sechost!AuditSetSecurity`, `sechost!SetServiceObjectSecurity`
using TFnRtlMakeSelfRelativeSD = NtStatus(CBNT_NTAPI*)(
    void* securityDescriptor,
    std::uint32_t* outputValue,
    void* optionalSecurityDescriptorCount);
/// @brief Dynamically resolves `RtlMakeSelfRelativeSD` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlMakeSelfRelativeSD, NativeError> ResolveRtlMakeSelfRelativeSD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlMakeSelfRelativeSD>(s_cache, ModuleNames::NtDll, "RtlMakeSelfRelativeSD");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlMakeSelfRelativeSD(
    void* securityDescriptor,
    std::uint32_t* outputValue,
    void* optionalSecurityDescriptorCount) noexcept
{
    const auto fn = ResolveRtlMakeSelfRelativeSD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, outputValue, optionalSecurityDescriptorCount);
}

/// @brief Exported ntdll routine `RtlMapGenericMask` (clean-room binary inference, ordinal 1317, RVA 0xE0C80).
/// @param outputPointer [out] Source type `PVOID`.
/// @param objectPointer [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlMapGenericMask = void(CBNT_NTAPI*)(void* outputPointer, void* objectPointer);
/// @brief Dynamically resolves `RtlMapGenericMask` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlMapGenericMask, NativeError> ResolveRtlMapGenericMask() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlMapGenericMask>(s_cache, ModuleNames::NtDll, "RtlMapGenericMask");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlMapGenericMask(void* outputPointer, void* objectPointer) noexcept
{
    const auto fn = ResolveRtlMapGenericMask();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outputPointer, objectPointer);
    return {};
}

/// @brief Exported ntdll routine `RtlNtStatusToDosError` (SDK-verified, ordinal 1336, RVA 0x919D0).
/// @param status [in] Source type `NTSTATUS`.
/// @return `std::uint32_t`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
/// @note Win32 callers: `advapi32!AbortSystemShutdownA`, `advapi32!AddConditionalAce`, `advapi32!AuditComputeEffectivePolicyByToken`, `advapi32!AuditQueryGlobalSaclA`, `advapi32!AuditSetGlobalSaclA`, `advapi32!ConvertSidToStringSidA`
using TFnRtlNtStatusToDosError = std::uint32_t(CBNT_NTAPI*)(NtStatus status);
/// @brief Dynamically resolves `RtlNtStatusToDosError` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNtStatusToDosError, NativeError> ResolveRtlNtStatusToDosError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNtStatusToDosError>(s_cache, ModuleNames::NtDll, "RtlNtStatusToDosError");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlNtStatusToDosError(NtStatus status) noexcept
{
    const auto fn = ResolveRtlNtStatusToDosError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(status);
}

/// @brief Exported ntdll routine `RtlNumberOfClearBits` (clean-room binary inference, ordinal 1341, RVA 0xF1040).
/// @param bitMapHeader [in] Source type `PRTL_BITMAP`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlNumberOfClearBits = std::uint32_t(CBNT_NTAPI*)(RtlBitmap* bitMapHeader);
/// @brief Dynamically resolves `RtlNumberOfClearBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNumberOfClearBits, NativeError> ResolveRtlNumberOfClearBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNumberOfClearBits>(s_cache, ModuleNames::NtDll, "RtlNumberOfClearBits");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlNumberOfClearBits(RtlBitmap* bitMapHeader) noexcept
{
    const auto fn = ResolveRtlNumberOfClearBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitMapHeader);
}

/// @brief Exported ntdll routine `RtlNumberOfClearBitsEx` (clean-room binary inference, ordinal 1342, RVA 0x1430B0).
/// @param bitMapHeader [in] Source type `PRTL_BITMAP`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlNumberOfClearBitsEx = std::uint32_t(CBNT_NTAPI*)(RtlBitmap* bitMapHeader);
/// @brief Dynamically resolves `RtlNumberOfClearBitsEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNumberOfClearBitsEx, NativeError> ResolveRtlNumberOfClearBitsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNumberOfClearBitsEx>(s_cache, ModuleNames::NtDll, "RtlNumberOfClearBitsEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlNumberOfClearBitsEx(RtlBitmap* bitMapHeader) noexcept
{
    const auto fn = ResolveRtlNumberOfClearBitsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitMapHeader);
}

/// @brief Exported ntdll routine `RtlNumberOfClearBitsInRange` (clean-room binary inference, ordinal 1343, RVA 0x1430E0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param enabled [in] Source type `BOOLEAN`.
/// @param enabled2 [in] Source type `BOOLEAN`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlNumberOfClearBitsInRange = std::uint32_t(CBNT_NTAPI*)(void* objectPointer, NtBoolean enabled, NtBoolean enabled2);
/// @brief Dynamically resolves `RtlNumberOfClearBitsInRange` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNumberOfClearBitsInRange, NativeError> ResolveRtlNumberOfClearBitsInRange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNumberOfClearBitsInRange>(s_cache, ModuleNames::NtDll, "RtlNumberOfClearBitsInRange");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlNumberOfClearBitsInRange(void* objectPointer, NtBoolean enabled, NtBoolean enabled2) noexcept
{
    const auto fn = ResolveRtlNumberOfClearBitsInRange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, enabled, enabled2);
}

/// @brief Exported ntdll routine `RtlNumberOfSetBits` (clean-room binary inference, ordinal 1344, RVA 0xF1070).
/// @param bitMapHeader [in] Source type `PRTL_BITMAP`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlNumberOfSetBits = std::uint32_t(CBNT_NTAPI*)(RtlBitmap* bitMapHeader);
/// @brief Dynamically resolves `RtlNumberOfSetBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNumberOfSetBits, NativeError> ResolveRtlNumberOfSetBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNumberOfSetBits>(s_cache, ModuleNames::NtDll, "RtlNumberOfSetBits");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlNumberOfSetBits(RtlBitmap* bitMapHeader) noexcept
{
    const auto fn = ResolveRtlNumberOfSetBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bitMapHeader);
}

/// @brief Exported ntdll routine `RtlNumberOfSetBitsEx` (clean-room binary inference, ordinal 1345, RVA 0x1048A0).
/// @param inputBuffer [in] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlNumberOfSetBitsEx = std::uint32_t(CBNT_NTAPI*)(void* inputBuffer);
/// @brief Dynamically resolves `RtlNumberOfSetBitsEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNumberOfSetBitsEx, NativeError> ResolveRtlNumberOfSetBitsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNumberOfSetBitsEx>(s_cache, ModuleNames::NtDll, "RtlNumberOfSetBitsEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlNumberOfSetBitsEx(void* inputBuffer) noexcept
{
    const auto fn = ResolveRtlNumberOfSetBitsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Exported ntdll routine `RtlNumberOfSetBitsInRange` (clean-room binary inference, ordinal 1346, RVA 0x143110).
/// @param objectPointer [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @param parameter [in,optional] Source type `ULONG_PTR`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlNumberOfSetBitsInRange = std::uint32_t(CBNT_NTAPI*)(void* objectPointer, ULongPtr flags, ULongPtr parameter);
/// @brief Dynamically resolves `RtlNumberOfSetBitsInRange` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNumberOfSetBitsInRange, NativeError> ResolveRtlNumberOfSetBitsInRange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNumberOfSetBitsInRange>(s_cache, ModuleNames::NtDll, "RtlNumberOfSetBitsInRange");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlNumberOfSetBitsInRange(void* objectPointer, ULongPtr flags, ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlNumberOfSetBitsInRange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, flags, parameter);
}

/// @brief Exported ntdll routine `RtlNumberOfSetBitsUlongPtr` (PDB-IPI-verified, ordinal 1347, RVA 0xDE930).
/// @param length [in] Source type `SIZE_T`.
/// @return `std::uint32_t`.
using TFnRtlNumberOfSetBitsUlongPtr = std::uint32_t(CBNT_NTAPI*)(SizeT length);
/// @brief Dynamically resolves `RtlNumberOfSetBitsUlongPtr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNumberOfSetBitsUlongPtr, NativeError> ResolveRtlNumberOfSetBitsUlongPtr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNumberOfSetBitsUlongPtr>(s_cache, ModuleNames::NtDll, "RtlNumberOfSetBitsUlongPtr");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlNumberOfSetBitsUlongPtr(SizeT length) noexcept
{
    const auto fn = ResolveRtlNumberOfSetBitsUlongPtr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(length);
}

/// @brief Exported ntdll routine `RtlOpenCurrentUser` (clean-room binary inference, ordinal 1352, RVA 0x9B660).
/// @param desiredAccess [in] Source type `ACCESS_MASK`.
/// @param keyHandle [out] Source type `PHANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtOpenKey`
/// @note Win32 callers: `cryptsp!CryptSetProviderExA`, `kernelbase!CompareStringA`, `kernelbase!CompareStringW`, `kernelbase!GetLocaleInfoHelper`, `kernelbase!GetStringTypeExW`, `kernelbase!GetUserOverrideString`
using TFnRtlOpenCurrentUser = NtStatus(CBNT_NTAPI*)(AccessMask desiredAccess, NtHandle* keyHandle);
/// @brief Dynamically resolves `RtlOpenCurrentUser` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlOpenCurrentUser, NativeError> ResolveRtlOpenCurrentUser() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlOpenCurrentUser>(s_cache, ModuleNames::NtDll, "RtlOpenCurrentUser");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlOpenCurrentUser(AccessMask desiredAccess, NtHandle* keyHandle) noexcept
{
    const auto fn = ResolveRtlOpenCurrentUser();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(desiredAccess, keyHandle);
}

/// @brief Exported ntdll routine `RtlOsDeploymentState` (SDK-verified, ordinal 1353, RVA 0x14C9C0).
/// @param flags [in] Source type `DWORD`.
/// @return `std::uint32_t`.
/// @note Kernel path: `NtClose`, `NtOpenKey`, `NtQueryValueKey`
using TFnRtlOsDeploymentState = std::uint32_t(CBNT_NTAPI*)(std::uint32_t flags);
/// @brief Dynamically resolves `RtlOsDeploymentState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlOsDeploymentState, NativeError> ResolveRtlOsDeploymentState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlOsDeploymentState>(s_cache, ModuleNames::NtDll, "RtlOsDeploymentState");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlOsDeploymentState(std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlOsDeploymentState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}

/// @brief Exported ntdll routine `RtlPcToFileHeader` (SDK-verified, ordinal 1356, RVA 0x7C100).
/// @param pcValue [in] Source type `PVOID`.
/// @param baseOfImage [out] Source type `PVOID*`.
/// @return `void*`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`
/// @note Win32 callers: `kernelbase!GetModuleHandleExA`, `kernelbase!GetModuleHandleExW`
using TFnRtlPcToFileHeader = void*(CBNT_NTAPI*)(void* pcValue, void** baseOfImage);
/// @brief Dynamically resolves `RtlPcToFileHeader` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlPcToFileHeader, NativeError> ResolveRtlPcToFileHeader() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlPcToFileHeader>(s_cache, ModuleNames::NtDll, "RtlPcToFileHeader");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlPcToFileHeader(void* pcValue, void** baseOfImage) noexcept
{
    const auto fn = ResolveRtlPcToFileHeader();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pcValue, baseOfImage);
}

/// @brief Exported ntdll routine `RtlPopFrame` (clean-room binary inference, ordinal 1358, RVA 0xE2EF0).
/// @param popFrameData [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlPopFrame = void(CBNT_NTAPI*)(ULongPtr popFrameData);
/// @brief Dynamically resolves `RtlPopFrame` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlPopFrame, NativeError> ResolveRtlPopFrame() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlPopFrame>(s_cache, ModuleNames::NtDll, "RtlPopFrame");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlPopFrame(ULongPtr popFrameData) noexcept
{
    const auto fn = ResolveRtlPopFrame();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(popFrameData);
    return {};
}

/// @brief Exported ntdll routine `RtlPushFrame` (clean-room binary inference, ordinal 1365, RVA 0xE11E0).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlPushFrame = void(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlPushFrame` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlPushFrame, NativeError> ResolveRtlPushFrame() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlPushFrame>(s_cache, ModuleNames::NtDll, "RtlPushFrame");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlPushFrame(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlPushFrame();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer);
    return {};
}

/// @brief Exported ntdll routine `RtlQueryDynamicTimeZoneInformation` (clean-room binary inference, ordinal 1373, RVA 0x144220).
/// @param data [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`
using TFnRtlQueryDynamicTimeZoneInformation = void(CBNT_NTAPI*)(void* data);
/// @brief Dynamically resolves `RtlQueryDynamicTimeZoneInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryDynamicTimeZoneInformation, NativeError> ResolveRtlQueryDynamicTimeZoneInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryDynamicTimeZoneInformation>(s_cache, ModuleNames::NtDll, "RtlQueryDynamicTimeZoneInformation");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlQueryDynamicTimeZoneInformation(void* data) noexcept
{
    const auto fn = ResolveRtlQueryDynamicTimeZoneInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(data);
    return {};
}

/// @brief Exported ntdll routine `RtlQueryElevationFlags` (clean-room binary inference, ordinal 1374, RVA 0xFAC80).
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlQueryElevationFlags = NtStatus(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `RtlQueryElevationFlags` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryElevationFlags, NativeError> ResolveRtlQueryElevationFlags() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryElevationFlags>(s_cache, ModuleNames::NtDll, "RtlQueryElevationFlags");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryElevationFlags(void* outputPointer) noexcept
{
    const auto fn = ResolveRtlQueryElevationFlags();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Exported ntdll routine `RtlQueryModuleInformation` (clean-room binary inference, ordinal 1387, RVA 0x13D670).
/// @param outputPointer [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param systemInformationLength [in,optional] Source type `const void*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnRtlQueryModuleInformation = NtStatus(CBNT_NTAPI*)(
    void* outputPointer,
    ULongPtr parameter,
    const void* systemInformationLength);
/// @brief Dynamically resolves `RtlQueryModuleInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryModuleInformation, NativeError> ResolveRtlQueryModuleInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryModuleInformation>(s_cache, ModuleNames::NtDll, "RtlQueryModuleInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryModuleInformation(
    void* outputPointer,
    ULongPtr parameter,
    const void* systemInformationLength) noexcept
{
    const auto fn = ResolveRtlQueryModuleInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, parameter, systemInformationLength);
}

/// @brief Exported ntdll routine `RtlQueryPackageClaims` (clean-room binary inference, ordinal 1388, RVA 0xBAF70).
/// @param tokenHandle [in] Source type `HANDLE`.
/// @param string [in,out] Source type `PWSTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param string2 [in,out,optional] Source type `PWSTR`.
/// @param string2Length [in] Source type `ULONG_PTR`.
/// @param guid [out,optional] Source type `GUID*`.
/// @param psPkgClaim [in,out,optional] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=32B, callconv=NTAPI).
/// @note Kernel path: `NtQuerySecurityAttributesToken`
using TFnRtlQueryPackageClaims = NtStatus(CBNT_NTAPI*)(
    NtHandle tokenHandle,
    wchar_t* string,
    void* outputPointer,
    wchar_t* string2,
    ULongPtr string2Length,
    GUID* guid,
    void* psPkgClaim,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlQueryPackageClaims` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryPackageClaims, NativeError> ResolveRtlQueryPackageClaims() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryPackageClaims>(s_cache, ModuleNames::NtDll, "RtlQueryPackageClaims");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryPackageClaims(
    NtHandle tokenHandle,
    wchar_t* string,
    void* outputPointer,
    wchar_t* string2,
    ULongPtr string2Length,
    GUID* guid,
    void* psPkgClaim,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlQueryPackageClaims();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, string, outputPointer, string2, string2Length, guid, psPkgClaim, outputPointer2);
}

/// @brief Exported ntdll routine `RtlQueryPackageIdentity` (clean-room binary inference, ordinal 1389, RVA 0xBAEA0).
/// @param tokenHandle [in] Source type `HANDLE`.
/// @param string [in,out] Source type `PWSTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param string2 [in,out] Source type `PWSTR`.
/// @param string2Length [in] Source type `ULONG_PTR`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtQuerySecurityAttributesToken`
using TFnRtlQueryPackageIdentity = NtStatus(CBNT_NTAPI*)(
    NtHandle tokenHandle,
    wchar_t* string,
    void* outputPointer,
    wchar_t* string2,
    ULongPtr string2Length,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlQueryPackageIdentity` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryPackageIdentity, NativeError> ResolveRtlQueryPackageIdentity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryPackageIdentity>(s_cache, ModuleNames::NtDll, "RtlQueryPackageIdentity");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryPackageIdentity(
    NtHandle tokenHandle,
    wchar_t* string,
    void* outputPointer,
    wchar_t* string2,
    ULongPtr string2Length,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlQueryPackageIdentity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, string, outputPointer, string2, string2Length, outputPointer2);
}

/// @brief Exported ntdll routine `RtlQueryPackageIdentityEx` (clean-room binary inference, ordinal 1390, RVA 0xBAF00).
/// @param tokenHandle [in] Source type `HANDLE`.
/// @param string [in,out] Source type `PWSTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param string2 [in,out] Source type `PWSTR`.
/// @param string2Length [in] Source type `ULONG_PTR`.
/// @param guid [out] Source type `GUID*`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Kernel path: `NtQuerySecurityAttributesToken`
using TFnRtlQueryPackageIdentityEx = NtStatus(CBNT_NTAPI*)(
    NtHandle tokenHandle,
    wchar_t* string,
    void* outputPointer,
    wchar_t* string2,
    ULongPtr string2Length,
    GUID* guid,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlQueryPackageIdentityEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryPackageIdentityEx, NativeError> ResolveRtlQueryPackageIdentityEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryPackageIdentityEx>(s_cache, ModuleNames::NtDll, "RtlQueryPackageIdentityEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryPackageIdentityEx(
    NtHandle tokenHandle,
    wchar_t* string,
    void* outputPointer,
    wchar_t* string2,
    ULongPtr string2Length,
    GUID* guid,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlQueryPackageIdentityEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, string, outputPointer, string2, string2Length, guid, outputPointer2);
}

/// @brief Exported ntdll routine `RtlQueryPerformanceCounter` (manual-audited, ordinal 1391, RVA 0x8AE10).
/// @param performanceCount [out] Source type `PLARGE_INTEGER`.
/// @return `std::uint32_t`.
/// @note Official Win11 SDK profileapi.h QueryPerformanceCounter forwarder target (returns LOGICAL/BOOL).
/// @note Kernel path: `NtQueryPerformanceCounter`
using TFnRtlQueryPerformanceCounter = std::uint32_t(CBNT_NTAPI*)(LARGE_INTEGER* performanceCount);
/// @brief Dynamically resolves `RtlQueryPerformanceCounter` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryPerformanceCounter, NativeError> ResolveRtlQueryPerformanceCounter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryPerformanceCounter>(s_cache, ModuleNames::NtDll, "RtlQueryPerformanceCounter");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlQueryPerformanceCounter(LARGE_INTEGER* performanceCount) noexcept
{
    const auto fn = ResolveRtlQueryPerformanceCounter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(performanceCount);
}

/// @brief Exported ntdll routine `RtlQueryPerformanceFrequency` (manual-audited, ordinal 1392, RVA 0xE0F20).
/// @param frequency [out] Source type `PLARGE_INTEGER`.
/// @return `std::uint32_t`.
/// @note Official Win11 SDK profileapi.h QueryPerformanceFrequency forwarder target (returns LOGICAL/BOOL; caught VOID return bug via Proof Layer 3).
using TFnRtlQueryPerformanceFrequency = std::uint32_t(CBNT_NTAPI*)(LARGE_INTEGER* frequency);
/// @brief Dynamically resolves `RtlQueryPerformanceFrequency` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryPerformanceFrequency, NativeError> ResolveRtlQueryPerformanceFrequency() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryPerformanceFrequency>(s_cache, ModuleNames::NtDll, "RtlQueryPerformanceFrequency");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlQueryPerformanceFrequency(LARGE_INTEGER* frequency) noexcept
{
    const auto fn = ResolveRtlQueryPerformanceFrequency();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(frequency);
}

/// @brief Exported ntdll routine `RtlQueryPointerMapping` (clean-room binary inference, ordinal 1393, RVA 0x148B60).
/// @param pointerMappingContext [in] Source type `ULONG_PTR`.
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlQueryPointerMapping = NtStatus(CBNT_NTAPI*)(ULongPtr pointerMappingContext, void* objectPointer);
/// @brief Dynamically resolves `RtlQueryPointerMapping` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryPointerMapping, NativeError> ResolveRtlQueryPointerMapping() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryPointerMapping>(s_cache, ModuleNames::NtDll, "RtlQueryPointerMapping");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryPointerMapping(ULongPtr pointerMappingContext, void* objectPointer) noexcept
{
    const auto fn = ResolveRtlQueryPointerMapping();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pointerMappingContext, objectPointer);
}

/// @brief Exported ntdll routine `RtlQueryPriorityForWobTicket` (clean-room binary inference, ordinal 1394, RVA 0x146BB0).
/// @param priorityForWobTicketData [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtManageWobTicket`
using TFnRtlQueryPriorityForWobTicket = NtStatus(CBNT_NTAPI*)(ULongPtr priorityForWobTicketData, void* outputPointer);
/// @brief Dynamically resolves `RtlQueryPriorityForWobTicket` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryPriorityForWobTicket, NativeError> ResolveRtlQueryPriorityForWobTicket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryPriorityForWobTicket>(s_cache, ModuleNames::NtDll, "RtlQueryPriorityForWobTicket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryPriorityForWobTicket(ULongPtr priorityForWobTicketData, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlQueryPriorityForWobTicket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(priorityForWobTicketData, outputPointer);
}

/// @brief Exported ntdll routine `RtlQueryPropertyStore` (clean-room binary inference, ordinal 1400, RVA 0x148C20).
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlQueryPropertyStore = NtStatus(CBNT_NTAPI*)(const void* inputBuffer, void* outputPointer);
/// @brief Dynamically resolves `RtlQueryPropertyStore` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryPropertyStore, NativeError> ResolveRtlQueryPropertyStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryPropertyStore>(s_cache, ModuleNames::NtDll, "RtlQueryPropertyStore");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryPropertyStore(const void* inputBuffer, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlQueryPropertyStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, outputPointer);
}

/// @brief Exported ntdll routine `RtlQueryProtectedPolicy` (clean-room binary inference, ordinal 1401, RVA 0xF33A0).
/// @param policyGuid [in] Source type `const GUID*`.
/// @param policyValue [out] Source type `PULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!QueryProtectedPolicy`
using TFnRtlQueryProtectedPolicy = NtStatus(CBNT_NTAPI*)(const GUID* policyGuid, ULongPtr* policyValue);
/// @brief Dynamically resolves `RtlQueryProtectedPolicy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryProtectedPolicy, NativeError> ResolveRtlQueryProtectedPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryProtectedPolicy>(s_cache, ModuleNames::NtDll, "RtlQueryProtectedPolicy");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryProtectedPolicy(const GUID* policyGuid, ULongPtr* policyValue) noexcept
{
    const auto fn = ResolveRtlQueryProtectedPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyGuid, policyValue);
}

/// @brief Exported ntdll routine `RtlQueryQosForWobTicket` (clean-room binary inference, ordinal 1402, RVA 0x146C10).
/// @param qosForWobTicketData [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtManageWobTicket`
using TFnRtlQueryQosForWobTicket = NtStatus(CBNT_NTAPI*)(ULongPtr qosForWobTicketData, ULongPtr length, void* outputPointer);
/// @brief Dynamically resolves `RtlQueryQosForWobTicket` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryQosForWobTicket, NativeError> ResolveRtlQueryQosForWobTicket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryQosForWobTicket>(s_cache, ModuleNames::NtDll, "RtlQueryQosForWobTicket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryQosForWobTicket(ULongPtr qosForWobTicketData, ULongPtr length, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlQueryQosForWobTicket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(qosForWobTicketData, length, outputPointer);
}

/// @brief Exported ntdll routine `RtlQueryRegistryValueWithFallback` (clean-room binary inference, ordinal 1403, RVA 0x1263C0).
/// @param keyHandle [in] Source type `HANDLE`.
/// @param keyHandle2 [in,optional] Source type `HANDLE`.
/// @param valueName [in] Source type `PUNICODE_STRING`.
/// @param valueNameLength [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Kernel path: `NtQueryValueKey`
/// @note Win32 callers: `sechost!EventAccessQuery`
using TFnRtlQueryRegistryValueWithFallback = NtStatus(CBNT_NTAPI*)(
    NtHandle keyHandle,
    NtHandle keyHandle2,
    UnicodeString* valueName,
    ULongPtr valueNameLength,
    void* outputPointer,
    void* destination,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlQueryRegistryValueWithFallback` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryRegistryValueWithFallback, NativeError> ResolveRtlQueryRegistryValueWithFallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryRegistryValueWithFallback>(s_cache, ModuleNames::NtDll, "RtlQueryRegistryValueWithFallback");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryRegistryValueWithFallback(
    NtHandle keyHandle,
    NtHandle keyHandle2,
    UnicodeString* valueName,
    ULongPtr valueNameLength,
    void* outputPointer,
    void* destination,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlQueryRegistryValueWithFallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, keyHandle2, valueName, valueNameLength, outputPointer, destination, outputPointer2);
}

/// @brief Exported ntdll routine `RtlQueryRegistryValues` (PDB-IPI-verified, ordinal 1404, RVA 0xDC8E0).
/// @param unsignedlong [in] Source type `ULONG`.
/// @param string [in] Source type `PCWSTR`.
/// @param rtlQueryRegistryTable [in,out] Source type `PVOID`.
/// @param buffer [in,out] Source type `PVOID`.
/// @param buffer2 [in,out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtCreateKey`, `NtDeleteValueKey`, `NtEnumerateValueKey`, `NtOpenKey`, `NtQueryKey`, `NtQueryPerformanceCounter`
using TFnRtlQueryRegistryValues = NtStatus(CBNT_NTAPI*)(
    std::uint32_t unsignedlong,
    const wchar_t* string,
    void* rtlQueryRegistryTable,
    void* buffer,
    void* buffer2);
/// @brief Dynamically resolves `RtlQueryRegistryValues` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryRegistryValues, NativeError> ResolveRtlQueryRegistryValues() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryRegistryValues>(s_cache, ModuleNames::NtDll, "RtlQueryRegistryValues");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryRegistryValues(
    std::uint32_t unsignedlong,
    const wchar_t* string,
    void* rtlQueryRegistryTable,
    void* buffer,
    void* buffer2) noexcept
{
    const auto fn = ResolveRtlQueryRegistryValues();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unsignedlong, string, rtlQueryRegistryTable, buffer, buffer2);
}

/// @brief Exported ntdll routine `RtlQueryRegistryValuesEx` (clean-room binary inference, ordinal 1405, RVA 0xDD180).
/// @param handle [in] Source type `HANDLE`.
/// @param string [in] Source type `PCWSTR`.
/// @param rtlQueryRegistryTable [in,out] Source type `PVOID`.
/// @param buffer [in,out] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtCreateKey`, `NtDeleteValueKey`, `NtEnumerateValueKey`, `NtOpenKey`, `NtQueryKey`, `NtQueryPerformanceCounter`
using TFnRtlQueryRegistryValuesEx = void(CBNT_NTAPI*)(
    NtHandle handle,
    const wchar_t* string,
    void* rtlQueryRegistryTable,
    void* buffer,
    void* destination);
/// @brief Dynamically resolves `RtlQueryRegistryValuesEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryRegistryValuesEx, NativeError> ResolveRtlQueryRegistryValuesEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryRegistryValuesEx>(s_cache, ModuleNames::NtDll, "RtlQueryRegistryValuesEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlQueryRegistryValuesEx(
    NtHandle handle,
    const wchar_t* string,
    void* rtlQueryRegistryTable,
    void* buffer,
    void* destination) noexcept
{
    const auto fn = ResolveRtlQueryRegistryValuesEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(handle, string, rtlQueryRegistryTable, buffer, destination);
    return {};
}

/// @brief Exported ntdll routine `RtlQueryTimeZoneInformation` (clean-room binary inference, ordinal 1411, RVA 0x1066D0).
/// @param data [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`
using TFnRtlQueryTimeZoneInformation = void(CBNT_NTAPI*)(void* data);
/// @brief Dynamically resolves `RtlQueryTimeZoneInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryTimeZoneInformation, NativeError> ResolveRtlQueryTimeZoneInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryTimeZoneInformation>(s_cache, ModuleNames::NtDll, "RtlQueryTimeZoneInformation");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlQueryTimeZoneInformation(void* data) noexcept
{
    const auto fn = ResolveRtlQueryTimeZoneInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(data);
    return {};
}

/// @brief Exported ntdll routine `RtlQueryUnbiasedInterruptTime` (clean-room binary inference, ordinal 1414, RVA 0x533C0).
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlQueryUnbiasedInterruptTime = NtStatus(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlQueryUnbiasedInterruptTime` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryUnbiasedInterruptTime, NativeError> ResolveRtlQueryUnbiasedInterruptTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryUnbiasedInterruptTime>(s_cache, ModuleNames::NtDll, "RtlQueryUnbiasedInterruptTime");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryUnbiasedInterruptTime(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlQueryUnbiasedInterruptTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `RtlRaiseCustomSystemEventTrigger` (SDK-verified, ordinal 1421, RVA 0x14CDA0).
/// @param triggerConfig [in,optional] Source type `PCUSTOM_SYSTEM_EVENT_TRIGGER_CONFIG`.
/// @return `std::uint32_t`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtQueryWnfStateData`, `NtQueryWnfStateNameInformation`, `NtSetInformationThread`
/// @note Win32 callers: `kernelbase!RaiseCustomSystemEventTrigger`
using TFnRtlRaiseCustomSystemEventTrigger = std::uint32_t(CBNT_NTAPI*)(const void* triggerConfig);
/// @brief Dynamically resolves `RtlRaiseCustomSystemEventTrigger` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRaiseCustomSystemEventTrigger, NativeError> ResolveRtlRaiseCustomSystemEventTrigger() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRaiseCustomSystemEventTrigger>(s_cache, ModuleNames::NtDll, "RtlRaiseCustomSystemEventTrigger");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlRaiseCustomSystemEventTrigger(const void* triggerConfig) noexcept
{
    const auto fn = ResolveRtlRaiseCustomSystemEventTrigger();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(triggerConfig);
}

/// @brief Exported ntdll routine `RtlRaiseStatus` (manual-audited, ordinal 1425, RVA 0x1D390).
/// @param status [in] Source type `NTSTATUS`.
/// @return `void`.
/// @note Verified against wntdll.pdb S_PUB32 `_RtlRaiseStatus@4` (1-arg noreturn NTAPI).
/// @note Kernel path: `NtRaiseException`
/// @note Win32 callers: `kernel32!GetStartupInfoA`, `kernelbase!EnterSynchronizationBarrier`, `kernelbase!FatalAppExitA`, `kernelbase!FatalAppExitW`, `ntdll!RtlDeleteGrowableFunctionTable`, `ntdll!RtlGrowFunctionTable`
using TFnRtlRaiseStatus = void(CBNT_NTAPI*)(NtStatus status);
/// @brief Dynamically resolves `RtlRaiseStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRaiseStatus, NativeError> ResolveRtlRaiseStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRaiseStatus>(s_cache, ModuleNames::NtDll, "RtlRaiseStatus");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlRaiseStatus(NtStatus status) noexcept
{
    const auto fn = ResolveRtlRaiseStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(status);
    return {};
}

/// @brief Exported ntdll routine `RtlRbInsertNodeEx` (PDB-IPI-verified, ordinal 1428, RVA 0x3A090).
/// @param rtlRbTree [in,out] Source type `RTL_RB_TREE*`.
/// @param rtlBalancedNode [in,out,optional] Source type `RTL_BALANCED_NODE*`.
/// @param unsignedchar [in] Source type `UCHAR`.
/// @param rtlBalancedNode2 [in,out] Source type `RTL_BALANCED_NODE*`.
/// @return `void`.
using TFnRtlRbInsertNodeEx = void(CBNT_NTAPI*)(
    void* rtlRbTree,
    void* rtlBalancedNode,
    std::uint8_t unsignedchar,
    void* rtlBalancedNode2);
/// @brief Dynamically resolves `RtlRbInsertNodeEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRbInsertNodeEx, NativeError> ResolveRtlRbInsertNodeEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRbInsertNodeEx>(s_cache, ModuleNames::NtDll, "RtlRbInsertNodeEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlRbInsertNodeEx(
    void* rtlRbTree,
    void* rtlBalancedNode,
    std::uint8_t unsignedchar,
    void* rtlBalancedNode2) noexcept
{
    const auto fn = ResolveRtlRbInsertNodeEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rtlRbTree, rtlBalancedNode, unsignedchar, rtlBalancedNode2);
    return {};
}

/// @brief Exported ntdll routine `RtlRbRemoveNode` (clean-room binary inference, ordinal 1429, RVA 0x36F50).
/// @param tree [in,out] Source type `PRTL_RB_TREE`.
/// @param node [in,out] Source type `PRTL_BALANCED_NODE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlRbRemoveNode = NtStatus(CBNT_NTAPI*)(RtlRbTree* tree, RtlBalancedNode* node);
/// @brief Dynamically resolves `RtlRbRemoveNode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRbRemoveNode, NativeError> ResolveRtlRbRemoveNode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRbRemoveNode>(s_cache, ModuleNames::NtDll, "RtlRbRemoveNode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRbRemoveNode(RtlRbTree* tree, RtlBalancedNode* node) noexcept
{
    const auto fn = ResolveRtlRbRemoveNode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tree, node);
}

/// @brief Exported ntdll routine `RtlRcuAllocate` (clean-room binary inference, ordinal 1430, RVA 0x14D180).
/// @param rcuAllocateContext [in] Source type `ULONG_PTR`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlRcuAllocate = void*(CBNT_NTAPI*)(ULongPtr rcuAllocateContext);
/// @brief Dynamically resolves `RtlRcuAllocate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRcuAllocate, NativeError> ResolveRtlRcuAllocate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRcuAllocate>(s_cache, ModuleNames::NtDll, "RtlRcuAllocate");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlRcuAllocate(ULongPtr rcuAllocateContext) noexcept
{
    const auto fn = ResolveRtlRcuAllocate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rcuAllocateContext);
}

/// @brief Exported ntdll routine `RtlRcuFree` (clean-room binary inference, ordinal 1431, RVA 0x14D250).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnRtlRcuFree = NtStatus(CBNT_NTAPI*)(void* baseAddress);
/// @brief Dynamically resolves `RtlRcuFree` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRcuFree, NativeError> ResolveRtlRcuFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRcuFree>(s_cache, ModuleNames::NtDll, "RtlRcuFree");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRcuFree(void* baseAddress) noexcept
{
    const auto fn = ResolveRtlRcuFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress);
}

/// @brief Exported ntdll routine `RtlRcuReadUnlock` (manual-audited, ordinal 1433, RVA 0x14D370).
/// @param state [in,out] Source type `PVOID`.
/// @param cookie [in,out] Source type `PVOID`.
/// @return `void`.
/// @note SysWOW64 uses __fastcall (reads ecx, edx; exits ret 0) on 26100 & 26340.h:2016 declares NTAPI (__stdcall).
using TFnRtlRcuReadUnlock = void(CBNT_FASTCALL*)(void* state, void* cookie);
/// @brief Dynamically resolves `RtlRcuReadUnlock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRcuReadUnlock, NativeError> ResolveRtlRcuReadUnlock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRcuReadUnlock>(s_cache, ModuleNames::NtDll, "RtlRcuReadUnlock");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlRcuReadUnlock(void* state, void* cookie) noexcept
{
    const auto fn = ResolveRtlRcuReadUnlock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(state, cookie);
    return {};
}

/// @brief Exported ntdll routine `RtlRcuSynchronize` (clean-room binary inference, ordinal 1434, RVA 0x14D3D0).
/// @param rcuSynchronizeData [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationThread`
using TFnRtlRcuSynchronize = NtStatus(CBNT_NTAPI*)(ULongPtr rcuSynchronizeData);
/// @brief Dynamically resolves `RtlRcuSynchronize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRcuSynchronize, NativeError> ResolveRtlRcuSynchronize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRcuSynchronize>(s_cache, ModuleNames::NtDll, "RtlRcuSynchronize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRcuSynchronize(ULongPtr rcuSynchronizeData) noexcept
{
    const auto fn = ResolveRtlRcuSynchronize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rcuSynchronizeData);
}

/// @brief Exported ntdll routine `RtlRealPredecessor` (clean-room binary inference, ordinal 1439, RVA 0xEA500).
/// @param outputBuffer [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlRealPredecessor = NtStatus(CBNT_NTAPI*)(ULongPtr outputBuffer);
/// @brief Dynamically resolves `RtlRealPredecessor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRealPredecessor, NativeError> ResolveRtlRealPredecessor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRealPredecessor>(s_cache, ModuleNames::NtDll, "RtlRealPredecessor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRealPredecessor(ULongPtr outputBuffer) noexcept
{
    const auto fn = ResolveRtlRealPredecessor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer);
}

/// @brief Exported ntdll routine `RtlRealSuccessor` (clean-room binary inference, ordinal 1440, RVA 0xC4F60).
/// @param realSuccessorData [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlRealSuccessor = NtStatus(CBNT_NTAPI*)(ULongPtr realSuccessorData);
/// @brief Dynamically resolves `RtlRealSuccessor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRealSuccessor, NativeError> ResolveRtlRealSuccessor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRealSuccessor>(s_cache, ModuleNames::NtDll, "RtlRealSuccessor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRealSuccessor(ULongPtr realSuccessorData) noexcept
{
    const auto fn = ResolveRtlRealSuccessor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(realSuccessorData);
}

/// @brief Exported ntdll routine `RtlRemoteCall` (clean-room binary inference, ordinal 1455, RVA 0x14BEC0).
/// @param processHandle [in] Source type `HANDLE`.
/// @param threadHandle [in] Source type `HANDLE`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `SIZE_T`.
/// @param source [in] Source type `const void*`.
/// @param destination [out,optional] Source type `PVOID`.
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Kernel path: `NtGetContextThread`, `NtResumeThread`, `NtSetContextThread`, `NtSuspendThread`, `NtWriteVirtualMemory`
using TFnRtlRemoteCall = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    NtHandle threadHandle,
    ULongPtr parameter,
    SizeT length,
    const void* source,
    void* destination,
    void* baseAddress);
/// @brief Dynamically resolves `RtlRemoteCall` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRemoteCall, NativeError> ResolveRtlRemoteCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRemoteCall>(s_cache, ModuleNames::NtDll, "RtlRemoteCall");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRemoteCall(
    NtHandle processHandle,
    NtHandle threadHandle,
    ULongPtr parameter,
    SizeT length,
    const void* source,
    void* destination,
    void* baseAddress) noexcept
{
    const auto fn = ResolveRtlRemoteCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, threadHandle, parameter, length, source, destination, baseAddress);
}

/// @brief Exported ntdll routine `RtlRemovePointerMapping` (clean-room binary inference, ordinal 1457, RVA 0x148CB0).
/// @param pointerMappingContext [in] Source type `ULONG_PTR`.
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlRemovePointerMapping = NtStatus(CBNT_NTAPI*)(ULongPtr pointerMappingContext, void* objectPointer);
/// @brief Dynamically resolves `RtlRemovePointerMapping` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRemovePointerMapping, NativeError> ResolveRtlRemovePointerMapping() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRemovePointerMapping>(s_cache, ModuleNames::NtDll, "RtlRemovePointerMapping");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRemovePointerMapping(ULongPtr pointerMappingContext, void* objectPointer) noexcept
{
    const auto fn = ResolveRtlRemovePointerMapping();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pointerMappingContext, objectPointer);
}

/// @brief Exported ntdll routine `RtlRemovePropertyStore` (clean-room binary inference, ordinal 1459, RVA 0x148D90).
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlRemovePropertyStore = NtStatus(CBNT_NTAPI*)(const void* inputBuffer, void* outputPointer);
/// @brief Dynamically resolves `RtlRemovePropertyStore` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRemovePropertyStore, NativeError> ResolveRtlRemovePropertyStore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRemovePropertyStore>(s_cache, ModuleNames::NtDll, "RtlRemovePropertyStore");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRemovePropertyStore(const void* inputBuffer, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlRemovePropertyStore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, outputPointer);
}

/// @brief Exported ntdll routine `RtlReportSqmEscalation` (manual-audited, ordinal 1467, RVA 0x103330).
/// @param sqmEscalationContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @param parameter4 [in] Source type `ULONG_PTR`.
/// @param parameter5 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnRtlReportSqmEscalation = NtStatus(CBNT_NTAPI*)(
    ULongPtr sqmEscalationContext,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    ULongPtr parameter5);
/// @brief Dynamically resolves `RtlReportSqmEscalation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReportSqmEscalation, NativeError> ResolveRtlReportSqmEscalation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReportSqmEscalation>(s_cache, ModuleNames::NtDll, "RtlReportSqmEscalation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlReportSqmEscalation(
    ULongPtr sqmEscalationContext,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    ULongPtr parameter5) noexcept
{
    const auto fn = ResolveRtlReportSqmEscalation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sqmEscalationContext, parameter, parameter2, parameter3, parameter4, parameter5);
}

/// @brief Exported ntdll routine `RtlResetNtUserPfn` (manual-audited, ordinal 1470, RVA 0x122420).
/// @return `NtStatus`.
/// @note Takes VOID; resets ntdll!NtUserPfn table (SysWOW64 ret 0).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnRtlResetNtUserPfn = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlResetNtUserPfn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlResetNtUserPfn, NativeError> ResolveRtlResetNtUserPfn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlResetNtUserPfn>(s_cache, ModuleNames::NtDll, "RtlResetNtUserPfn");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlResetNtUserPfn() noexcept
{
    const auto fn = ResolveRtlResetNtUserPfn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlResetRtlTranslations` (clean-room binary inference, ordinal 1471, RVA 0xFA5F0).
/// @param rtlTranslations [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnRtlResetRtlTranslations = void(CBNT_NTAPI*)(ULongPtr rtlTranslations);
/// @brief Dynamically resolves `RtlResetRtlTranslations` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlResetRtlTranslations, NativeError> ResolveRtlResetRtlTranslations() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlResetRtlTranslations>(s_cache, ModuleNames::NtDll, "RtlResetRtlTranslations");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlResetRtlTranslations(ULongPtr rtlTranslations) noexcept
{
    const auto fn = ResolveRtlResetRtlTranslations();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rtlTranslations);
    return {};
}

/// @brief Exported ntdll routine `RtlRestoreBootStatusDefaults` (clean-room binary inference, ordinal 1472, RVA 0x143CE0).
/// @param fileHandle [in,optional] Source type `HANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtWriteFile`
using TFnRtlRestoreBootStatusDefaults = NtStatus(CBNT_NTAPI*)(NtHandle fileHandle);
/// @brief Dynamically resolves `RtlRestoreBootStatusDefaults` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRestoreBootStatusDefaults, NativeError> ResolveRtlRestoreBootStatusDefaults() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRestoreBootStatusDefaults>(s_cache, ModuleNames::NtDll, "RtlRestoreBootStatusDefaults");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRestoreBootStatusDefaults(NtHandle fileHandle) noexcept
{
    const auto fn = ResolveRtlRestoreBootStatusDefaults();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle);
}

/// @brief Exported ntdll routine `RtlRestoreLastWin32Error` (clean-room binary inference, ordinal 1474, RVA 0x91980).
/// @param win32Error [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlRestoreLastWin32Error = void(CBNT_NTAPI*)(std::uint32_t win32Error);
/// @brief Dynamically resolves `RtlRestoreLastWin32Error` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRestoreLastWin32Error, NativeError> ResolveRtlRestoreLastWin32Error() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRestoreLastWin32Error>(s_cache, ModuleNames::NtDll, "RtlRestoreLastWin32Error");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlRestoreLastWin32Error(std::uint32_t win32Error) noexcept
{
    const auto fn = ResolveRtlRestoreLastWin32Error();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(win32Error);
    return {};
}

/// @brief Exported ntdll routine `RtlRestoreSystemBootStatusDefaults` (clean-room binary inference, ordinal 1475, RVA 0x143DE0).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Kernel path: `NtPowerInformation`
using TFnRtlRestoreSystemBootStatusDefaults = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlRestoreSystemBootStatusDefaults` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRestoreSystemBootStatusDefaults, NativeError> ResolveRtlRestoreSystemBootStatusDefaults() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRestoreSystemBootStatusDefaults>(s_cache, ModuleNames::NtDll, "RtlRestoreSystemBootStatusDefaults");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRestoreSystemBootStatusDefaults() noexcept
{
    const auto fn = ResolveRtlRestoreSystemBootStatusDefaults();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlRetrieveNtUserPfn` (clean-room binary inference, ordinal 1477, RVA 0x122A00).
/// @param outputBuffer [in] Source type `ULONG_PTR`.
/// @param outputBuffer2 [in] Source type `ULONG_PTR`.
/// @param outputBuffer3 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlRetrieveNtUserPfn = NtStatus(CBNT_NTAPI*)(ULongPtr outputBuffer, ULongPtr outputBuffer2, ULongPtr outputBuffer3);
/// @brief Dynamically resolves `RtlRetrieveNtUserPfn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRetrieveNtUserPfn, NativeError> ResolveRtlRetrieveNtUserPfn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRetrieveNtUserPfn>(s_cache, ModuleNames::NtDll, "RtlRetrieveNtUserPfn");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRetrieveNtUserPfn(ULongPtr outputBuffer, ULongPtr outputBuffer2, ULongPtr outputBuffer3) noexcept
{
    const auto fn = ResolveRtlRetrieveNtUserPfn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, outputBuffer2, outputBuffer3);
}

/// @brief Exported ntdll routine `RtlSecondsSince1970ToTime` (manual-audited, ordinal 1485, RVA 0x1080D0).
/// @param elapsedSeconds [in] Source type `ULONG`.
/// @param time [out] Source type `PLARGE_INTEGER`.
/// @return `void`.
/// @note Validated against the x64 body at 0x1080D0 and the 8-byte x86 stack signature. https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ntifs/nf-ntifs-rtlsecondssince1970totime
using TFnRtlSecondsSince1970ToTime = void(CBNT_NTAPI*)(std::uint32_t elapsedSeconds, LARGE_INTEGER* time);
/// @brief Dynamically resolves `RtlSecondsSince1970ToTime` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSecondsSince1970ToTime, NativeError> ResolveRtlSecondsSince1970ToTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSecondsSince1970ToTime>(s_cache, ModuleNames::NtDll, "RtlSecondsSince1970ToTime");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSecondsSince1970ToTime(std::uint32_t elapsedSeconds, LARGE_INTEGER* time) noexcept
{
    const auto fn = ResolveRtlSecondsSince1970ToTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(elapsedSeconds, time);
    return {};
}

/// @brief Exported ntdll routine `RtlSecondsSince1980ToTime` (manual-audited, ordinal 1486, RVA 0x149300).
/// @param elapsedSeconds [in] Source type `ULONG`.
/// @param time [out] Source type `PLARGE_INTEGER`.
/// @return `void`.
/// @note Validated against the x64 body at 0x149300 and the 8-byte x86 stack signature. https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ntifs/nf-ntifs-rtlsecondssince1980totime
using TFnRtlSecondsSince1980ToTime = void(CBNT_NTAPI*)(std::uint32_t elapsedSeconds, LARGE_INTEGER* time);
/// @brief Dynamically resolves `RtlSecondsSince1980ToTime` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSecondsSince1980ToTime, NativeError> ResolveRtlSecondsSince1980ToTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSecondsSince1980ToTime>(s_cache, ModuleNames::NtDll, "RtlSecondsSince1980ToTime");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSecondsSince1980ToTime(std::uint32_t elapsedSeconds, LARGE_INTEGER* time) noexcept
{
    const auto fn = ResolveRtlSecondsSince1980ToTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(elapsedSeconds, time);
    return {};
}

/// @brief Exported ntdll routine `RtlSelfRelativeToAbsoluteSD` (clean-room binary inference, ordinal 1488, RVA 0xE9320).
/// @param source [in] Source type `const void*`.
/// @param destination [out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param destination2 [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @param destination3 [out] Source type `PVOID`.
/// @param outputPointer3 [out] Source type `PVOID`.
/// @param destination4 [out] Source type `PVOID`.
/// @param outputPointer4 [out] Source type `PVOID`.
/// @param destination5 [out] Source type `PVOID`.
/// @param outputPointer5 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=44B, callconv=NTAPI).
using TFnRtlSelfRelativeToAbsoluteSD = NtStatus(CBNT_NTAPI*)(
    const void* source,
    void* destination,
    void* outputPointer,
    void* destination2,
    void* outputPointer2,
    void* destination3,
    void* outputPointer3,
    void* destination4,
    void* outputPointer4,
    void* destination5,
    void* outputPointer5);
/// @brief Dynamically resolves `RtlSelfRelativeToAbsoluteSD` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSelfRelativeToAbsoluteSD, NativeError> ResolveRtlSelfRelativeToAbsoluteSD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSelfRelativeToAbsoluteSD>(s_cache, ModuleNames::NtDll, "RtlSelfRelativeToAbsoluteSD");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSelfRelativeToAbsoluteSD(
    const void* source,
    void* destination,
    void* outputPointer,
    void* destination2,
    void* outputPointer2,
    void* destination3,
    void* outputPointer3,
    void* destination4,
    void* outputPointer4,
    void* destination5,
    void* outputPointer5) noexcept
{
    const auto fn = ResolveRtlSelfRelativeToAbsoluteSD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, destination, outputPointer, destination2, outputPointer2, destination3, outputPointer3, destination4, outputPointer4, destination5, outputPointer5);
}

/// @brief Exported ntdll routine `RtlSelfRelativeToAbsoluteSD2` (clean-room binary inference, ordinal 1489, RVA 0xB1AD0).
/// @param length [in,optional] Source type `SIZE_T`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlSelfRelativeToAbsoluteSD2 = NtStatus(CBNT_NTAPI*)(SizeT length, void* outputPointer);
/// @brief Dynamically resolves `RtlSelfRelativeToAbsoluteSD2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSelfRelativeToAbsoluteSD2, NativeError> ResolveRtlSelfRelativeToAbsoluteSD2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSelfRelativeToAbsoluteSD2>(s_cache, ModuleNames::NtDll, "RtlSelfRelativeToAbsoluteSD2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSelfRelativeToAbsoluteSD2(SizeT length, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlSelfRelativeToAbsoluteSD2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(length, outputPointer);
}

/// @brief Exported ntdll routine `RtlSendMsgToSm` (clean-room binary inference, ordinal 1490, RVA 0x107B30).
/// @param portHandle [in] Source type `HANDLE`.
/// @param outputWord [out] Source type `PUSHORT`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlpcSendWaitReceivePort`
using TFnRtlSendMsgToSm = NtStatus(CBNT_NTAPI*)(NtHandle portHandle, std::uint16_t* outputWord);
/// @brief Dynamically resolves `RtlSendMsgToSm` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSendMsgToSm, NativeError> ResolveRtlSendMsgToSm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSendMsgToSm>(s_cache, ModuleNames::NtDll, "RtlSendMsgToSm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSendMsgToSm(NtHandle portHandle, std::uint16_t* outputWord) noexcept
{
    const auto fn = ResolveRtlSendMsgToSm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle, outputWord);
}

/// @brief Exported ntdll routine `RtlSetAllBits` (clean-room binary inference, ordinal 1491, RVA 0xF2C20).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlSetAllBits = void(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlSetAllBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetAllBits, NativeError> ResolveRtlSetAllBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetAllBits>(s_cache, ModuleNames::NtDll, "RtlSetAllBits");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetAllBits(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlSetAllBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer);
    return {};
}

/// @brief Exported ntdll routine `RtlSetAllBitsEx` (clean-room binary inference, ordinal 1492, RVA 0x1432C0).
/// @param inputBuffer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlSetAllBitsEx = NtStatus(CBNT_NTAPI*)(void* inputBuffer);
/// @brief Dynamically resolves `RtlSetAllBitsEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetAllBitsEx, NativeError> ResolveRtlSetAllBitsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetAllBitsEx>(s_cache, ModuleNames::NtDll, "RtlSetAllBitsEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetAllBitsEx(void* inputBuffer) noexcept
{
    const auto fn = ResolveRtlSetAllBitsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Exported ntdll routine `RtlSetBit` (clean-room binary inference, ordinal 1494, RVA 0xFA3C0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlSetBit = void(CBNT_NTAPI*)(void* objectPointer, ULongPtr flags);
/// @brief Dynamically resolves `RtlSetBit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetBit, NativeError> ResolveRtlSetBit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetBit>(s_cache, ModuleNames::NtDll, "RtlSetBit");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetBit(void* objectPointer, ULongPtr flags) noexcept
{
    const auto fn = ResolveRtlSetBit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer, flags);
    return {};
}

/// @brief Exported ntdll routine `RtlSetBitEx` (clean-room binary inference, ordinal 1495, RVA 0x1067A0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlSetBitEx = void(CBNT_NTAPI*)(void* objectPointer, ULongPtr parameter);
/// @brief Dynamically resolves `RtlSetBitEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetBitEx, NativeError> ResolveRtlSetBitEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetBitEx>(s_cache, ModuleNames::NtDll, "RtlSetBitEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetBitEx(void* objectPointer, ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlSetBitEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer, parameter);
    return {};
}

/// @brief Exported ntdll routine `RtlSetBits` (clean-room binary inference, ordinal 1496, RVA 0x67270).
/// @param bitMapHeader [in,out] Source type `PRTL_BITMAP`.
/// @param startingIndex [in] Source type `ULONG`.
/// @param numberOfBits [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlSetBits = void(CBNT_NTAPI*)(
    RtlBitmap* bitMapHeader,
    std::uint32_t startingIndex,
    std::uint32_t numberOfBits);
/// @brief Dynamically resolves `RtlSetBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetBits, NativeError> ResolveRtlSetBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetBits>(s_cache, ModuleNames::NtDll, "RtlSetBits");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetBits(
    RtlBitmap* bitMapHeader,
    std::uint32_t startingIndex,
    std::uint32_t numberOfBits) noexcept
{
    const auto fn = ResolveRtlSetBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(bitMapHeader, startingIndex, numberOfBits);
    return {};
}

/// @brief Exported ntdll routine `RtlSetBitsEx` (clean-room binary inference, ordinal 1497, RVA 0x143330).
/// @param contextStruct [in] Source type `PVOID`.
/// @param startingIndex [in] Source type `ULONG`.
/// @param numberOfBits [in,optional] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlSetBitsEx = void(CBNT_NTAPI*)(
    void* contextStruct,
    std::uint32_t startingIndex,
    std::uint32_t numberOfBits);
/// @brief Dynamically resolves `RtlSetBitsEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetBitsEx, NativeError> ResolveRtlSetBitsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetBitsEx>(s_cache, ModuleNames::NtDll, "RtlSetBitsEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetBitsEx(
    void* contextStruct,
    std::uint32_t startingIndex,
    std::uint32_t numberOfBits) noexcept
{
    const auto fn = ResolveRtlSetBitsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextStruct, startingIndex, numberOfBits);
    return {};
}

/// @brief Exported ntdll routine `RtlSetCurrentTransaction` (clean-room binary inference, ordinal 1502, RVA 0xDA2B0).
/// @param transaction [in] Source type `HANDLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!CopyFileTransactedA`, `kernel32!CopyFileTransactedW`, `kernel32!CreateDirectoryTransactedW`, `kernel32!CreateFileTransactedW`, `kernel32!CreateHardLinkTransactedW`, `kernel32!CreateSymbolicLinkTransactedW`
using TFnRtlSetCurrentTransaction = void(CBNT_NTAPI*)(NtHandle transaction);
/// @brief Dynamically resolves `RtlSetCurrentTransaction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetCurrentTransaction, NativeError> ResolveRtlSetCurrentTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetCurrentTransaction>(s_cache, ModuleNames::NtDll, "RtlSetCurrentTransaction");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetCurrentTransaction(NtHandle transaction) noexcept
{
    const auto fn = ResolveRtlSetCurrentTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(transaction);
    return {};
}

/// @brief Exported ntdll routine `RtlSetDynamicTimeZoneInformation` (clean-room binary inference, ordinal 1504, RVA 0x144230).
/// @param data [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtOpenKey`, `NtSetValueKey`
using TFnRtlSetDynamicTimeZoneInformation = void(CBNT_NTAPI*)(void* data);
/// @brief Dynamically resolves `RtlSetDynamicTimeZoneInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetDynamicTimeZoneInformation, NativeError> ResolveRtlSetDynamicTimeZoneInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetDynamicTimeZoneInformation>(s_cache, ModuleNames::NtDll, "RtlSetDynamicTimeZoneInformation");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetDynamicTimeZoneInformation(void* data) noexcept
{
    const auto fn = ResolveRtlSetDynamicTimeZoneInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(data);
    return {};
}

/// @brief Exported ntdll routine `RtlSetIoCompletionCallback` (clean-room binary inference, ordinal 1514, RVA 0xC3050).
/// @param fileHandle [in] Source type `HANDLE`.
/// @param function [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationFile`, `NtSetInformationThread`
/// @note Win32 callers: `kernel32!BindIoCompletionCallback`
using TFnRtlSetIoCompletionCallback = NtStatus(CBNT_NTAPI*)(NtHandle fileHandle, void* function, std::uint32_t flags);
/// @brief Dynamically resolves `RtlSetIoCompletionCallback` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetIoCompletionCallback, NativeError> ResolveRtlSetIoCompletionCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetIoCompletionCallback>(s_cache, ModuleNames::NtDll, "RtlSetIoCompletionCallback");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetIoCompletionCallback(NtHandle fileHandle, void* function, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlSetIoCompletionCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, function, flags);
}

/// @brief Exported ntdll routine `RtlSetLastWin32Error` (SDK-verified, ordinal 1515, RVA 0x91980).
/// @param win32Error [in] Source type `ULONG`.
/// @return `void`.
/// @note Win32 callers: `advapi32!EnumerateTraceGuids`, `advapi32!OpenTraceA`, `kernel32!BackupSeek`, `kernel32!BackupWriteEx`, `kernel32!BaseSetLastNTError`, `kernel32!Basep8BitStringToDynamicUnicodeString`
using TFnRtlSetLastWin32Error = void(CBNT_NTAPI*)(std::uint32_t win32Error);
/// @brief Dynamically resolves `RtlSetLastWin32Error` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetLastWin32Error, NativeError> ResolveRtlSetLastWin32Error() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetLastWin32Error>(s_cache, ModuleNames::NtDll, "RtlSetLastWin32Error");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetLastWin32Error(std::uint32_t win32Error) noexcept
{
    const auto fn = ResolveRtlSetLastWin32Error();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(win32Error);
    return {};
}

/// @brief Exported ntdll routine `RtlSetLastWin32ErrorAndNtStatusFromNtStatus` (SDK-verified, ordinal 1516, RVA 0x8FAA0).
/// @param status [in] Source type `NTSTATUS`.
/// @return `void`.
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`
/// @note Win32 callers: `kernel32!CallbackMayRunLong`, `kernel32!CreateThreadpool`, `kernel32!CreateThreadpoolTimer`, `kernel32!CreateThreadpoolWait`, `kernel32!CreateThreadpoolWork`, `kernel32!QueryThreadpoolStackInformation`
using TFnRtlSetLastWin32ErrorAndNtStatusFromNtStatus = void(CBNT_NTAPI*)(NtStatus status);
/// @brief Dynamically resolves `RtlSetLastWin32ErrorAndNtStatusFromNtStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetLastWin32ErrorAndNtStatusFromNtStatus, NativeError> ResolveRtlSetLastWin32ErrorAndNtStatusFromNtStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetLastWin32ErrorAndNtStatusFromNtStatus>(s_cache, ModuleNames::NtDll, "RtlSetLastWin32ErrorAndNtStatusFromNtStatus");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetLastWin32ErrorAndNtStatusFromNtStatus(NtStatus status) noexcept
{
    const auto fn = ResolveRtlSetLastWin32ErrorAndNtStatusFromNtStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(status);
    return {};
}

/// @brief Exported ntdll routine `RtlSetPortableOperatingSystem` (clean-room binary inference, ordinal 1519, RVA 0x144190).
/// @param data [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtOpenKey`, `NtSetValueKey`
using TFnRtlSetPortableOperatingSystem = NtStatus(CBNT_NTAPI*)(void* data);
/// @brief Dynamically resolves `RtlSetPortableOperatingSystem` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetPortableOperatingSystem, NativeError> ResolveRtlSetPortableOperatingSystem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetPortableOperatingSystem>(s_cache, ModuleNames::NtDll, "RtlSetPortableOperatingSystem");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetPortableOperatingSystem(void* data) noexcept
{
    const auto fn = ResolveRtlSetPortableOperatingSystem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(data);
}

/// @brief Exported ntdll routine `RtlSetProtectedPolicy` (clean-room binary inference, ordinal 1524, RVA 0xF9750).
/// @param policyGuid [in] Source type `const GUID*`.
/// @param policyValue [in] Source type `ULONG_PTR`.
/// @param oldPolicyValue [out,optional] Source type `PULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!SetProtectedPolicy`
using TFnRtlSetProtectedPolicy = NtStatus(CBNT_NTAPI*)(const GUID* policyGuid, ULongPtr policyValue, ULongPtr* oldPolicyValue);
/// @brief Dynamically resolves `RtlSetProtectedPolicy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetProtectedPolicy, NativeError> ResolveRtlSetProtectedPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetProtectedPolicy>(s_cache, ModuleNames::NtDll, "RtlSetProtectedPolicy");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetProtectedPolicy(const GUID* policyGuid, ULongPtr policyValue, ULongPtr* oldPolicyValue) noexcept
{
    const auto fn = ResolveRtlSetProtectedPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policyGuid, policyValue, oldPolicyValue);
}

/// @brief Exported ntdll routine `RtlSetSystemBootStatus` (manual-audited, ordinal 1531, RVA 0x10BC40).
/// @param bootStatusInformationClass [in] Source type `ULONG`.
/// @param dataBuffer [in] Source type `PVOID`.
/// @param dataLength [in] Source type `ULONG`.
/// @param returnLength [out,optional] Source type `PULONG`.
/// @return `NtStatus`.
/// @note SysWOW64 ntdll.dll ret 10h (16B = 4 params) on 26100 & 26340; x64 forwards r9 to NtPowerInformation.h:12442 commented out 4th param.
/// @note Kernel path: `NtPowerInformation`
using TFnRtlSetSystemBootStatus = NtStatus(CBNT_NTAPI*)(
    std::uint32_t bootStatusInformationClass,
    void* dataBuffer,
    std::uint32_t dataLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `RtlSetSystemBootStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetSystemBootStatus, NativeError> ResolveRtlSetSystemBootStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetSystemBootStatus>(s_cache, ModuleNames::NtDll, "RtlSetSystemBootStatus");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetSystemBootStatus(
    std::uint32_t bootStatusInformationClass,
    void* dataBuffer,
    std::uint32_t dataLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveRtlSetSystemBootStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bootStatusInformationClass, dataBuffer, dataLength, returnLength);
}

/// @brief Exported ntdll routine `RtlSetSystemBootStatusEx` (clean-room binary inference, ordinal 1532, RVA 0x1263A0).
/// @param bootStatusInformationClass [in] Source type `ULONG`.
/// @param outputBufferLength [in] Source type `ULONG`.
/// @param outputBuffer [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtPowerInformation`
using TFnRtlSetSystemBootStatusEx = void(CBNT_NTAPI*)(
    std::uint32_t bootStatusInformationClass,
    std::uint32_t outputBufferLength,
    void* outputBuffer);
/// @brief Dynamically resolves `RtlSetSystemBootStatusEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetSystemBootStatusEx, NativeError> ResolveRtlSetSystemBootStatusEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetSystemBootStatusEx>(s_cache, ModuleNames::NtDll, "RtlSetSystemBootStatusEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetSystemBootStatusEx(
    std::uint32_t bootStatusInformationClass,
    std::uint32_t outputBufferLength,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveRtlSetSystemBootStatusEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(bootStatusInformationClass, outputBufferLength, outputBuffer);
    return {};
}

/// @brief Exported ntdll routine `RtlSetTimeZoneInformation` (clean-room binary inference, ordinal 1541, RVA 0x144240).
/// @param data [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtOpenKey`, `NtSetValueKey`
using TFnRtlSetTimeZoneInformation = void(CBNT_NTAPI*)(void* data);
/// @brief Dynamically resolves `RtlSetTimeZoneInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetTimeZoneInformation, NativeError> ResolveRtlSetTimeZoneInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetTimeZoneInformation>(s_cache, ModuleNames::NtDll, "RtlSetTimeZoneInformation");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetTimeZoneInformation(void* data) noexcept
{
    const auto fn = ResolveRtlSetTimeZoneInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(data);
    return {};
}

/// @brief Exported ntdll routine `RtlSplay` (clean-room binary inference, ordinal 1556, RVA 0xC4D20).
/// @param outputValue64 [in,out] Source type `PULONG64`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlSplay = NtStatus(CBNT_NTAPI*)(std::uint64_t* outputValue64);
/// @brief Dynamically resolves `RtlSplay` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSplay, NativeError> ResolveRtlSplay() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSplay>(s_cache, ModuleNames::NtDll, "RtlSplay");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSplay(std::uint64_t* outputValue64) noexcept
{
    const auto fn = ResolveRtlSplay();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputValue64);
}

/// @brief Exported ntdll routine `RtlStartRXact` (clean-room binary inference, ordinal 1557, RVA 0x101DC0).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlStartRXact = NtStatus(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlStartRXact` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlStartRXact, NativeError> ResolveRtlStartRXact() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlStartRXact>(s_cache, ModuleNames::NtDll, "RtlStartRXact");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlStartRXact(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlStartRXact();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `RtlSubtreePredecessor` (clean-room binary inference, ordinal 1566, RVA 0xC4780).
/// @param subtreePredecessorData [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlSubtreePredecessor = NtStatus(CBNT_NTAPI*)(ULongPtr subtreePredecessorData);
/// @brief Dynamically resolves `RtlSubtreePredecessor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSubtreePredecessor, NativeError> ResolveRtlSubtreePredecessor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSubtreePredecessor>(s_cache, ModuleNames::NtDll, "RtlSubtreePredecessor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSubtreePredecessor(ULongPtr subtreePredecessorData) noexcept
{
    const auto fn = ResolveRtlSubtreePredecessor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subtreePredecessorData);
}

/// @brief Exported ntdll routine `RtlSubtreeSuccessor` (clean-room binary inference, ordinal 1567, RVA 0x149BB0).
/// @param subtreeSuccessorData [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlSubtreeSuccessor = NtStatus(CBNT_NTAPI*)(ULongPtr subtreeSuccessorData);
/// @brief Dynamically resolves `RtlSubtreeSuccessor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSubtreeSuccessor, NativeError> ResolveRtlSubtreeSuccessor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSubtreeSuccessor>(s_cache, ModuleNames::NtDll, "RtlSubtreeSuccessor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSubtreeSuccessor(ULongPtr subtreeSuccessorData) noexcept
{
    const auto fn = ResolveRtlSubtreeSuccessor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subtreeSuccessorData);
}

/// @brief Exported ntdll routine `RtlSwitchedVVI` (SDK-verified, ordinal 1568, RVA 0x51D0).
/// @param versionInfo [in] Source type `PVOID`.
/// @param typeMask [in] Source type `DWORD`.
/// @param conditionMask [in] Source type `ULONGLONG`.
/// @return `std::uint32_t`.
/// @note Win32 callers: `kernel32!VerifyVersionInfoA`, `kernel32!VerifyVersionInfoW`
using TFnRtlSwitchedVVI = std::uint32_t(CBNT_NTAPI*)(void* versionInfo, std::uint32_t typeMask, std::uint64_t conditionMask);
/// @brief Dynamically resolves `RtlSwitchedVVI` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSwitchedVVI, NativeError> ResolveRtlSwitchedVVI() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSwitchedVVI>(s_cache, ModuleNames::NtDll, "RtlSwitchedVVI");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlSwitchedVVI(void* versionInfo, std::uint32_t typeMask, std::uint64_t conditionMask) noexcept
{
    const auto fn = ResolveRtlSwitchedVVI();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(versionInfo, typeMask, conditionMask);
}

/// @brief Exported ntdll routine `RtlSystemTimeToLocalTime` (clean-room binary inference, ordinal 1569, RVA 0xFBDB0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQuerySystemInformation`
using TFnRtlSystemTimeToLocalTime = NtBoolean(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlSystemTimeToLocalTime` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSystemTimeToLocalTime, NativeError> ResolveRtlSystemTimeToLocalTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSystemTimeToLocalTime>(s_cache, ModuleNames::NtDll, "RtlSystemTimeToLocalTime");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlSystemTimeToLocalTime(void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlSystemTimeToLocalTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `RtlTestBit` (clean-room binary inference, ordinal 1571, RVA 0x1011E0).
/// @param bitData [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlTestBit = void(CBNT_NTAPI*)(ULongPtr bitData, ULongPtr flags);
/// @brief Dynamically resolves `RtlTestBit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTestBit, NativeError> ResolveRtlTestBit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTestBit>(s_cache, ModuleNames::NtDll, "RtlTestBit");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlTestBit(ULongPtr bitData, ULongPtr flags) noexcept
{
    const auto fn = ResolveRtlTestBit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(bitData, flags);
    return {};
}

/// @brief Exported ntdll routine `RtlTestBitEx` (clean-room binary inference, ordinal 1572, RVA 0xFB0A0).
/// @param bitExData [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlTestBitEx = void(CBNT_NTAPI*)(ULongPtr bitExData, ULongPtr length);
/// @brief Dynamically resolves `RtlTestBitEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTestBitEx, NativeError> ResolveRtlTestBitEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTestBitEx>(s_cache, ModuleNames::NtDll, "RtlTestBitEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlTestBitEx(ULongPtr bitExData, ULongPtr length) noexcept
{
    const auto fn = ResolveRtlTestBitEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(bitExData, length);
    return {};
}

/// @brief Exported ntdll routine `RtlTestProtectedAccess` (clean-room binary inference, ordinal 1573, RVA 0x102780).
/// @param flags [in] Source type `ULONG_PTR`.
/// @param flags2 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlTestProtectedAccess = NtStatus(CBNT_NTAPI*)(ULongPtr flags, ULongPtr flags2);
/// @brief Dynamically resolves `RtlTestProtectedAccess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTestProtectedAccess, NativeError> ResolveRtlTestProtectedAccess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTestProtectedAccess>(s_cache, ModuleNames::NtDll, "RtlTestProtectedAccess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlTestProtectedAccess(ULongPtr flags, ULongPtr flags2) noexcept
{
    const auto fn = ResolveRtlTestProtectedAccess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, flags2);
}

/// @brief Exported ntdll routine `RtlTimeFieldsToTime` (manual-audited, ordinal 1574, RVA 0xF2C90).
/// @param timeFields [in] Source type `PTIME_FIELDS`.
/// @param time [out] Source type `PLARGE_INTEGER`.
/// @return `NtBoolean`.
/// @note Validated against the x64 body at 0xF2C90 and the 8-byte x86 stack signature. https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/wdm/nf-wdm-rtltimefieldstotime
/// @note Win32 callers: `kernel32!DosDateTimeToFileTime`, `kernelbase!SetSystemTime`
using TFnRtlTimeFieldsToTime = NtBoolean(CBNT_NTAPI*)(RtlTimeFields* timeFields, LARGE_INTEGER* time);
/// @brief Dynamically resolves `RtlTimeFieldsToTime` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTimeFieldsToTime, NativeError> ResolveRtlTimeFieldsToTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTimeFieldsToTime>(s_cache, ModuleNames::NtDll, "RtlTimeFieldsToTime");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlTimeFieldsToTime(RtlTimeFields* timeFields, LARGE_INTEGER* time) noexcept
{
    const auto fn = ResolveRtlTimeFieldsToTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timeFields, time);
}

/// @brief Exported ntdll routine `RtlTimeToElapsedTimeFields` (manual-audited, ordinal 1575, RVA 0xE7FB0).
/// @param time [in] Source type `PLARGE_INTEGER`.
/// @param timeFields [out] Source type `PTIME_FIELDS`.
/// @return `void`.
/// @note Validated against the x64 body at 0xE7FB0 and the 8-byte x86 stack signature. Build 10.0.26340.10032 ntdll.dll 0xE7FB0
using TFnRtlTimeToElapsedTimeFields = void(CBNT_NTAPI*)(LARGE_INTEGER* time, RtlTimeFields* timeFields);
/// @brief Dynamically resolves `RtlTimeToElapsedTimeFields` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTimeToElapsedTimeFields, NativeError> ResolveRtlTimeToElapsedTimeFields() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTimeToElapsedTimeFields>(s_cache, ModuleNames::NtDll, "RtlTimeToElapsedTimeFields");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlTimeToElapsedTimeFields(LARGE_INTEGER* time, RtlTimeFields* timeFields) noexcept
{
    const auto fn = ResolveRtlTimeToElapsedTimeFields();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(time, timeFields);
    return {};
}

/// @brief Exported ntdll routine `RtlTimeToSecondsSince1970` (manual-audited, ordinal 1576, RVA 0xE5EB0).
/// @param time [in] Source type `PLARGE_INTEGER`.
/// @param elapsedSeconds [out] Source type `PULONG`.
/// @return `NtBoolean`.
/// @note Validated against the x64 body at 0xE5EB0 and the 8-byte x86 stack signature. https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ntifs/nf-ntifs-rtltimetosecondssince1970
using TFnRtlTimeToSecondsSince1970 = NtBoolean(CBNT_NTAPI*)(LARGE_INTEGER* time, std::uint32_t* elapsedSeconds);
/// @brief Dynamically resolves `RtlTimeToSecondsSince1970` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTimeToSecondsSince1970, NativeError> ResolveRtlTimeToSecondsSince1970() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTimeToSecondsSince1970>(s_cache, ModuleNames::NtDll, "RtlTimeToSecondsSince1970");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlTimeToSecondsSince1970(LARGE_INTEGER* time, std::uint32_t* elapsedSeconds) noexcept
{
    const auto fn = ResolveRtlTimeToSecondsSince1970();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(time, elapsedSeconds);
}

/// @brief Exported ntdll routine `RtlTimeToSecondsSince1980` (manual-audited, ordinal 1577, RVA 0xD7BE0).
/// @param time [in] Source type `PLARGE_INTEGER`.
/// @param elapsedSeconds [out] Source type `PULONG`.
/// @return `NtBoolean`.
/// @note Validated against the x64 body at 0xD7BE0 and the 8-byte x86 stack signature. https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ntifs/nf-ntifs-rtltimetosecondssince1980
using TFnRtlTimeToSecondsSince1980 = NtBoolean(CBNT_NTAPI*)(LARGE_INTEGER* time, std::uint32_t* elapsedSeconds);
/// @brief Dynamically resolves `RtlTimeToSecondsSince1980` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTimeToSecondsSince1980, NativeError> ResolveRtlTimeToSecondsSince1980() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTimeToSecondsSince1980>(s_cache, ModuleNames::NtDll, "RtlTimeToSecondsSince1980");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlTimeToSecondsSince1980(LARGE_INTEGER* time, std::uint32_t* elapsedSeconds) noexcept
{
    const auto fn = ResolveRtlTimeToSecondsSince1980();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(time, elapsedSeconds);
}

/// @brief Exported ntdll routine `RtlTimeToTimeFields` (manual-audited, ordinal 1578, RVA 0xEC7B0).
/// @param time [in] Source type `PLARGE_INTEGER`.
/// @param timeFields [out] Source type `PTIME_FIELDS`.
/// @return `void`.
/// @note Validated against the x64 body at 0xEC7B0 and the 8-byte x86 stack signature. https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/wdm/nf-wdm-rtltimetotimefields
/// @note Win32 callers: `kernel32!FileTimeToDosDateTime`, `kernelbase!GetSystemTime`, `kernelbase!SystemTimeToTzSpecificLocalTime`
using TFnRtlTimeToTimeFields = void(CBNT_NTAPI*)(LARGE_INTEGER* time, RtlTimeFields* timeFields);
/// @brief Dynamically resolves `RtlTimeToTimeFields` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTimeToTimeFields, NativeError> ResolveRtlTimeToTimeFields() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTimeToTimeFields>(s_cache, ModuleNames::NtDll, "RtlTimeToTimeFields");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlTimeToTimeFields(LARGE_INTEGER* time, RtlTimeFields* timeFields) noexcept
{
    const auto fn = ResolveRtlTimeToTimeFields();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(time, timeFields);
    return {};
}

/// @brief Exported ntdll routine `RtlTraceDatabaseAdd` (clean-room binary inference, ordinal 1582, RVA 0x14D710).
/// @param objectPointer [in] Source type `PVOID`.
/// @param count [in] Source type `ULONG_PTR`.
/// @param source [in] Source type `const void*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`
using TFnRtlTraceDatabaseAdd = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    ULongPtr count,
    const void* source,
    void* outputPointer);
/// @brief Dynamically resolves `RtlTraceDatabaseAdd` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTraceDatabaseAdd, NativeError> ResolveRtlTraceDatabaseAdd() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTraceDatabaseAdd>(s_cache, ModuleNames::NtDll, "RtlTraceDatabaseAdd");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlTraceDatabaseAdd(
    void* objectPointer,
    ULongPtr count,
    const void* source,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlTraceDatabaseAdd();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, count, source, outputPointer);
}

/// @brief Exported ntdll routine `RtlTraceDatabaseCreate` (clean-room binary inference, ordinal 1583, RVA 0x14D790).
/// @param size [in] Source type `SIZE_T`.
/// @param maximumSize [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @param tag [in] Source type `ULONG_PTR`.
/// @param hashFunction [in,optional] Source type `ULONG_PTR`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`
using TFnRtlTraceDatabaseCreate = void*(CBNT_NTAPI*)(
    SizeT size,
    ULongPtr maximumSize,
    ULongPtr flags,
    ULongPtr tag,
    ULongPtr hashFunction);
/// @brief Dynamically resolves `RtlTraceDatabaseCreate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTraceDatabaseCreate, NativeError> ResolveRtlTraceDatabaseCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTraceDatabaseCreate>(s_cache, ModuleNames::NtDll, "RtlTraceDatabaseCreate");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlTraceDatabaseCreate(
    SizeT size,
    ULongPtr maximumSize,
    ULongPtr flags,
    ULongPtr tag,
    ULongPtr hashFunction) noexcept
{
    const auto fn = ResolveRtlTraceDatabaseCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(size, maximumSize, flags, tag, hashFunction);
}

/// @brief Exported ntdll routine `RtlTraceDatabaseDestroy` (clean-room binary inference, ordinal 1584, RVA 0x14D8D0).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlTraceDatabaseDestroy = NtStatus(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlTraceDatabaseDestroy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTraceDatabaseDestroy, NativeError> ResolveRtlTraceDatabaseDestroy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTraceDatabaseDestroy>(s_cache, ModuleNames::NtDll, "RtlTraceDatabaseDestroy");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlTraceDatabaseDestroy(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlTraceDatabaseDestroy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `RtlTraceDatabaseEnumerate` (clean-room binary inference, ordinal 1585, RVA 0x14D950).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlTraceDatabaseEnumerate = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2, void* outputPointer);
/// @brief Dynamically resolves `RtlTraceDatabaseEnumerate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTraceDatabaseEnumerate, NativeError> ResolveRtlTraceDatabaseEnumerate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTraceDatabaseEnumerate>(s_cache, ModuleNames::NtDll, "RtlTraceDatabaseEnumerate");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlTraceDatabaseEnumerate(void* objectPointer, void* objectPointer2, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlTraceDatabaseEnumerate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2, outputPointer);
}

/// @brief Exported ntdll routine `RtlTraceDatabaseFind` (clean-room binary inference, ordinal 1586, RVA 0x14DA30).
/// @param objectPointer [in] Source type `PVOID`.
/// @param count [in] Source type `ULONG_PTR`.
/// @param trace [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlTraceDatabaseFind = NtStatus(CBNT_NTAPI*)(void* objectPointer, ULongPtr count, ULongPtr trace, void* outputPointer);
/// @brief Dynamically resolves `RtlTraceDatabaseFind` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTraceDatabaseFind, NativeError> ResolveRtlTraceDatabaseFind() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTraceDatabaseFind>(s_cache, ModuleNames::NtDll, "RtlTraceDatabaseFind");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlTraceDatabaseFind(void* objectPointer, ULongPtr count, ULongPtr trace, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlTraceDatabaseFind();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, count, trace, outputPointer);
}

/// @brief Exported ntdll routine `RtlTraceDatabaseUnlock` (clean-room binary inference, ordinal 1588, RVA 0x14DAE0).
/// @param database [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlTraceDatabaseUnlock = void(CBNT_NTAPI*)(ULongPtr database);
/// @brief Dynamically resolves `RtlTraceDatabaseUnlock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTraceDatabaseUnlock, NativeError> ResolveRtlTraceDatabaseUnlock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTraceDatabaseUnlock>(s_cache, ModuleNames::NtDll, "RtlTraceDatabaseUnlock");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlTraceDatabaseUnlock(ULongPtr database) noexcept
{
    const auto fn = ResolveRtlTraceDatabaseUnlock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(database);
    return {};
}

/// @brief Exported ntdll routine `RtlTraceDatabaseValidate` (clean-room binary inference, ordinal 1589, RVA 0x14DB00).
/// @param database [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlTraceDatabaseValidate = void(CBNT_NTAPI*)(ULongPtr database);
/// @brief Dynamically resolves `RtlTraceDatabaseValidate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTraceDatabaseValidate, NativeError> ResolveRtlTraceDatabaseValidate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTraceDatabaseValidate>(s_cache, ModuleNames::NtDll, "RtlTraceDatabaseValidate");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlTraceDatabaseValidate(ULongPtr database) noexcept
{
    const auto fn = ResolveRtlTraceDatabaseValidate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(database);
    return {};
}

/// @brief Exported ntdll routine `RtlUdiv128` (manual-audited, ordinal 1597, RVA 0x14DF40).
/// @param highDividend [in] Source type `ULONG64`.
/// @param lowDividend [in] Source type `ULONG64`.
/// @param divisor [in] Source type `ULONG64`.
/// @param remainder [out,optional] Source type `PULONG64`.
/// @return `std::uint64_t`.
/// @note Verified against Proof Layer 5 write invariant + wntdll.pdb `_RtlUdiv128@28` (8+8+8+4=28B).
using TFnRtlUdiv128 = std::uint64_t(CBNT_NTAPI*)(
    std::uint64_t highDividend,
    std::uint64_t lowDividend,
    std::uint64_t divisor,
    std::uint64_t* remainder);
/// @brief Dynamically resolves `RtlUdiv128` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUdiv128, NativeError> ResolveRtlUdiv128() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUdiv128>(s_cache, ModuleNames::NtDll, "RtlUdiv128");
}
[[nodiscard]] inline std::expected<std::uint64_t, NativeError> InvokeRtlUdiv128(
    std::uint64_t highDividend,
    std::uint64_t lowDividend,
    std::uint64_t divisor,
    std::uint64_t* remainder) noexcept
{
    const auto fn = ResolveRtlUdiv128();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(highDividend, lowDividend, divisor, remainder);
}

/// @brief Exported ntdll routine `RtlUniform` (SDK-verified, ordinal 1613, RVA 0xE7E40).
/// @param seed [out] Source type `PULONG`.
/// @return `std::uint32_t`.
using TFnRtlUniform = std::uint32_t(CBNT_NTAPI*)(std::uint32_t* seed);
/// @brief Dynamically resolves `RtlUniform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUniform, NativeError> ResolveRtlUniform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUniform>(s_cache, ModuleNames::NtDll, "RtlUniform");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlUniform(std::uint32_t* seed) noexcept
{
    const auto fn = ResolveRtlUniform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(seed);
}

/// @brief Exported ntdll routine `RtlUnlockBootStatusData` (clean-room binary inference, ordinal 1614, RVA 0x143E20).
/// @param inputBuffer [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtPowerInformation`
using TFnRtlUnlockBootStatusData = NtStatus(CBNT_NTAPI*)(void* inputBuffer);
/// @brief Dynamically resolves `RtlUnlockBootStatusData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnlockBootStatusData, NativeError> ResolveRtlUnlockBootStatusData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnlockBootStatusData>(s_cache, ModuleNames::NtDll, "RtlUnlockBootStatusData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnlockBootStatusData(void* inputBuffer) noexcept
{
    const auto fn = ResolveRtlUnlockBootStatusData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Exported ntdll routine `RtlUserFiberStart` (clean-room binary inference, ordinal 1641, RVA 0xC9760).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlUserFiberStart = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlUserFiberStart` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUserFiberStart, NativeError> ResolveRtlUserFiberStart() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUserFiberStart>(s_cache, ModuleNames::NtDll, "RtlUserFiberStart");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlUserFiberStart() noexcept
{
    const auto fn = ResolveRtlUserFiberStart();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlValidateCorrelationVector` (SDK-verified, ordinal 1648, RVA 0xF50F0).
/// @param vector [in,optional] Source type `PCORRELATION_VECTOR`.
/// @return `std::uint32_t`.
/// @note Win32 callers: `ntdll!RtlIncrementCorrelationVector`
using TFnRtlValidateCorrelationVector = std::uint32_t(CBNT_NTAPI*)(const void* vector);
/// @brief Dynamically resolves `RtlValidateCorrelationVector` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlValidateCorrelationVector, NativeError> ResolveRtlValidateCorrelationVector() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlValidateCorrelationVector>(s_cache, ModuleNames::NtDll, "RtlValidateCorrelationVector");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlValidateCorrelationVector(const void* vector) noexcept
{
    const auto fn = ResolveRtlValidateCorrelationVector();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(vector);
}

/// @brief Exported ntdll routine `RtlValidateUserCallTarget` (manual-audited, ordinal 1652, RVA 0x7F910).
/// @param targetAddress [in] Source type `PVOID`.
/// @param flagsOut [out] Source type `PULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlValidateUserCallTarget = void(CBNT_NTAPI*)(void* targetAddress, std::uint32_t* flagsOut);
/// @brief Dynamically resolves `RtlValidateUserCallTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlValidateUserCallTarget, NativeError> ResolveRtlValidateUserCallTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlValidateUserCallTarget>(s_cache, ModuleNames::NtDll, "RtlValidateUserCallTarget");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlValidateUserCallTarget(void* targetAddress, std::uint32_t* flagsOut) noexcept
{
    const auto fn = ResolveRtlValidateUserCallTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(targetAddress, flagsOut);
    return {};
}

/// @brief Exported ntdll routine `RtlVerifyVersionInfo` (PDB-IPI-verified, ordinal 1653, RVA 0x4950).
/// @param osversioninfoexw [in,out] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param flags2 [in] Source type `ULONG64`.
/// @return `NtStatus`.
using TFnRtlVerifyVersionInfo = NtStatus(CBNT_NTAPI*)(void* osversioninfoexw, std::uint32_t flags, std::uint64_t flags2);
/// @brief Dynamically resolves `RtlVerifyVersionInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlVerifyVersionInfo, NativeError> ResolveRtlVerifyVersionInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlVerifyVersionInfo>(s_cache, ModuleNames::NtDll, "RtlVerifyVersionInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlVerifyVersionInfo(void* osversioninfoexw, std::uint32_t flags, std::uint64_t flags2) noexcept
{
    const auto fn = ResolveRtlVerifyVersionInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(osversioninfoexw, flags, flags2);
}

/// @brief Exported ntdll routine `RtlWriteRegistryValue` (clean-room binary inference, ordinal 1695, RVA 0xDC910).
/// @param locale [in] Source type `ULONG_PTR`.
/// @param sourceString [in,optional] Source type `PCWSTR`.
/// @param string [in,optional] Source type `PCWSTR`.
/// @param type [in] Source type `ULONG`.
/// @param data [in,optional] Source type `PVOID`.
/// @param dataSize [in,optional] Source type `const void*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtOpenKey`, `NtSetValueKey`
using TFnRtlWriteRegistryValue = NtStatus(CBNT_NTAPI*)(
    ULongPtr locale,
    const wchar_t* sourceString,
    const wchar_t* string,
    std::uint32_t type,
    void* data,
    const void* dataSize);
/// @brief Dynamically resolves `RtlWriteRegistryValue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWriteRegistryValue, NativeError> ResolveRtlWriteRegistryValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWriteRegistryValue>(s_cache, ModuleNames::NtDll, "RtlWriteRegistryValue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWriteRegistryValue(
    ULongPtr locale,
    const wchar_t* sourceString,
    const wchar_t* string,
    std::uint32_t type,
    void* data,
    const void* dataSize) noexcept
{
    const auto fn = ResolveRtlWriteRegistryValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(locale, sourceString, string, type, data, dataSize);
}

/// @brief Exported ntdll routine `RtlXRestore` (manual-audited, ordinal 1696, RVA 0xE7F20).
/// @param buffer [out] Source type `PVOID`.
/// @param featureMask [in] Source type `ULONG64`.
/// @return `void`.
/// @note x86/x64 XRSTOR wrapper; wntdll.pdb `_RtlXRestore@12` (4+8=12B).
using TFnRtlXRestore = void(CBNT_NTAPI*)(void* buffer, std::uint64_t featureMask);
/// @brief Dynamically resolves `RtlXRestore` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlXRestore, NativeError> ResolveRtlXRestore() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlXRestore>(s_cache, ModuleNames::NtDll, "RtlXRestore");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlXRestore(void* buffer, std::uint64_t featureMask) noexcept
{
    const auto fn = ResolveRtlXRestore();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(buffer, featureMask);
    return {};
}

/// @brief Exported ntdll routine `RtlXSave` (manual-audited, ordinal 1697, RVA 0x14B1F0).
/// @param buffer [out] Source type `PVOID`.
/// @param featureMask [in] Source type `ULONG64`.
/// @return `void`.
/// @note x86/x64 XSAVE wrapper; wntdll.pdb `_RtlXSave@12` (4+8=12B).
using TFnRtlXSave = void(CBNT_NTAPI*)(void* buffer, std::uint64_t featureMask);
/// @brief Dynamically resolves `RtlXSave` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlXSave, NativeError> ResolveRtlXSave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlXSave>(s_cache, ModuleNames::NtDll, "RtlXSave");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlXSave(void* buffer, std::uint64_t featureMask) noexcept
{
    const auto fn = ResolveRtlXSave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(buffer, featureMask);
    return {};
}

/// @brief Exported ntdll routine `RtlpApplyLengthFunction` (clean-room binary inference, ordinal 1701, RVA 0xF4F10).
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputWord [out,optional] Source type `PUSHORT`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlpApplyLengthFunction = NtStatus(CBNT_NTAPI*)(
    ULongPtr enabled,
    ULongPtr parameter,
    std::uint16_t* outputWord,
    ULongPtr parameter2);
/// @brief Dynamically resolves `RtlpApplyLengthFunction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpApplyLengthFunction, NativeError> ResolveRtlpApplyLengthFunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpApplyLengthFunction>(s_cache, ModuleNames::NtDll, "RtlpApplyLengthFunction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpApplyLengthFunction(
    ULongPtr enabled,
    ULongPtr parameter,
    std::uint16_t* outputWord,
    ULongPtr parameter2) noexcept
{
    const auto fn = ResolveRtlpApplyLengthFunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled, parameter, outputWord, parameter2);
}

/// @brief Exported ntdll routine `RtlpCheckDynamicTimeZoneInformation` (clean-room binary inference, ordinal 1702, RVA 0xDCFD0).
/// @param inputBuffer [in] Source type `const void*`.
/// @param year [in] Source type `USHORT`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtDeleteValueKey`, `NtEnumerateValueKey`, `NtOpenKey`, `NtQueryKey`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`
/// @note Win32 callers: `kernelbase!SystemTimeToTzSpecificLocalTime`
using TFnRtlpCheckDynamicTimeZoneInformation = NtStatus(CBNT_NTAPI*)(const void* inputBuffer, std::uint16_t year);
/// @brief Dynamically resolves `RtlpCheckDynamicTimeZoneInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpCheckDynamicTimeZoneInformation, NativeError> ResolveRtlpCheckDynamicTimeZoneInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpCheckDynamicTimeZoneInformation>(s_cache, ModuleNames::NtDll, "RtlpCheckDynamicTimeZoneInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpCheckDynamicTimeZoneInformation(const void* inputBuffer, std::uint16_t year) noexcept
{
    const auto fn = ResolveRtlpCheckDynamicTimeZoneInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, year);
}

/// @brief Exported ntdll routine `RtlpCleanupRegistryKeys` (clean-room binary inference, ordinal 1703, RVA 0x144C30).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtDeleteKey`, `NtEnumerateKey`, `NtGetMUIRegistryInfo`, `NtIsUILanguageComitted`
using TFnRtlpCleanupRegistryKeys = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlpCleanupRegistryKeys` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpCleanupRegistryKeys, NativeError> ResolveRtlpCleanupRegistryKeys() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpCleanupRegistryKeys>(s_cache, ModuleNames::NtDll, "RtlpCleanupRegistryKeys");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpCleanupRegistryKeys() noexcept
{
    const auto fn = ResolveRtlpCleanupRegistryKeys();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlpConvertCultureNamesToLCIDs` (clean-room binary inference, ordinal 1705, RVA 0x126530).
/// @param string [out,optional] Source type `PWSTR`.
/// @param newLanguage [out] Source type `PWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlpConvertCultureNamesToLCIDs = NtStatus(CBNT_NTAPI*)(wchar_t* string, wchar_t* newLanguage);
/// @brief Dynamically resolves `RtlpConvertCultureNamesToLCIDs` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpConvertCultureNamesToLCIDs, NativeError> ResolveRtlpConvertCultureNamesToLCIDs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpConvertCultureNamesToLCIDs>(s_cache, ModuleNames::NtDll, "RtlpConvertCultureNamesToLCIDs");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpConvertCultureNamesToLCIDs(wchar_t* string, wchar_t* newLanguage) noexcept
{
    const auto fn = ResolveRtlpConvertCultureNamesToLCIDs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, newLanguage);
}

/// @brief Exported ntdll routine `RtlpConvertLCIDsToCultureNames` (clean-room binary inference, ordinal 1706, RVA 0x145090).
/// @param string [out,optional] Source type `PWSTR`.
/// @param newLanguage [out] Source type `PWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnRtlpConvertLCIDsToCultureNames = NtStatus(CBNT_NTAPI*)(wchar_t* string, wchar_t* newLanguage);
/// @brief Dynamically resolves `RtlpConvertLCIDsToCultureNames` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpConvertLCIDsToCultureNames, NativeError> ResolveRtlpConvertLCIDsToCultureNames() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpConvertLCIDsToCultureNames>(s_cache, ModuleNames::NtDll, "RtlpConvertLCIDsToCultureNames");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpConvertLCIDsToCultureNames(wchar_t* string, wchar_t* newLanguage) noexcept
{
    const auto fn = ResolveRtlpConvertLCIDsToCultureNames();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, newLanguage);
}

/// @brief Exported ntdll routine `RtlpEnsureBufferSize` (clean-room binary inference, ordinal 1709, RVA 0x3C50).
/// @param flags [in] Source type `ULONG`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param size [in] Source type `SIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `ntdll!RtlNtPathNameToDosPathName`
using TFnRtlpEnsureBufferSize = NtStatus(CBNT_NTAPI*)(std::uint32_t flags, void* objectPointer, SizeT size);
/// @brief Dynamically resolves `RtlpEnsureBufferSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpEnsureBufferSize, NativeError> ResolveRtlpEnsureBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpEnsureBufferSize>(s_cache, ModuleNames::NtDll, "RtlpEnsureBufferSize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpEnsureBufferSize(std::uint32_t flags, void* objectPointer, SizeT size) noexcept
{
    const auto fn = ResolveRtlpEnsureBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, objectPointer, size);
}

/// @brief Exported ntdll routine `RtlpGetDeviceFamilyInfoEnum` (clean-room binary inference, ordinal 1711, RVA 0x4E30).
/// @param pullUAPInfo [out,optional] Source type `PVOID`.
/// @param deviceFamily [out,optional] Source type `PVOID`.
/// @param deviceForm [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtOpenKey`, `NtQueryLicenseValue`, `NtQuerySystemInformationEx`, `NtQueryValueKey`
/// @note Win32 callers: `ntdll!RtlConvertDeviceFamilyInfoToString`, `ntdll!RtlGetDeviceFamilyInfoEnum`
using TFnRtlpGetDeviceFamilyInfoEnum = NtStatus(CBNT_NTAPI*)(void* pullUAPInfo, void* deviceFamily, void* deviceForm);
/// @brief Dynamically resolves `RtlpGetDeviceFamilyInfoEnum` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpGetDeviceFamilyInfoEnum, NativeError> ResolveRtlpGetDeviceFamilyInfoEnum() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpGetDeviceFamilyInfoEnum>(s_cache, ModuleNames::NtDll, "RtlpGetDeviceFamilyInfoEnum");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpGetDeviceFamilyInfoEnum(void* pullUAPInfo, void* deviceFamily, void* deviceForm) noexcept
{
    const auto fn = ResolveRtlpGetDeviceFamilyInfoEnum();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pullUAPInfo, deviceFamily, deviceForm);
}

/// @brief Exported ntdll routine `RtlpGetLCIDFromLangInfoNode` (clean-room binary inference, ordinal 1712, RVA 0xFC120).
/// @param contextStruct [in] Source type `PVOID`.
/// @param contextStruct2 [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!Internal_EnumUILanguages`
using TFnRtlpGetLCIDFromLangInfoNode = NtStatus(CBNT_NTAPI*)(void* contextStruct, void* contextStruct2, void* outputPointer);
/// @brief Dynamically resolves `RtlpGetLCIDFromLangInfoNode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpGetLCIDFromLangInfoNode, NativeError> ResolveRtlpGetLCIDFromLangInfoNode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpGetLCIDFromLangInfoNode>(s_cache, ModuleNames::NtDll, "RtlpGetLCIDFromLangInfoNode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpGetLCIDFromLangInfoNode(void* contextStruct, void* contextStruct2, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlpGetLCIDFromLangInfoNode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextStruct, contextStruct2, outputPointer);
}

/// @brief Exported ntdll routine `RtlpGetNameFromLangInfoNode` (clean-room binary inference, ordinal 1713, RVA 0xDC080).
/// @param contextStruct [in] Source type `PVOID`.
/// @param contextStruct2 [in] Source type `PVOID`.
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtInitializeNlsFiles`, `NtOpenKey`, `NtQueryInformationToken`, `NtQueryValueKey`, `NtUnmapViewOfSection`
/// @note Win32 callers: `kernelbase!Internal_EnumUILanguages`
using TFnRtlpGetNameFromLangInfoNode = NtStatus(CBNT_NTAPI*)(void* contextStruct, void* contextStruct2, void* objectPointer);
/// @brief Dynamically resolves `RtlpGetNameFromLangInfoNode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpGetNameFromLangInfoNode, NativeError> ResolveRtlpGetNameFromLangInfoNode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpGetNameFromLangInfoNode>(s_cache, ModuleNames::NtDll, "RtlpGetNameFromLangInfoNode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpGetNameFromLangInfoNode(void* contextStruct, void* contextStruct2, void* objectPointer) noexcept
{
    const auto fn = ResolveRtlpGetNameFromLangInfoNode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextStruct, contextStruct2, objectPointer);
}

/// @brief Exported ntdll routine `RtlpGetSystemDefaultUILanguage` (clean-room binary inference, ordinal 1714, RVA 0xE6F60).
/// @param outputWord [out,optional] Source type `PUSHORT`.
/// @param destination [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtIsUILanguageComitted`, `NtOpenKey`, `NtProtectVirtualMemory`, `NtQueryInstallUILanguage`, `NtQueryPerformanceCounter`, `NtQueryValueKey`
using TFnRtlpGetSystemDefaultUILanguage = NtStatus(CBNT_NTAPI*)(std::uint16_t* outputWord, void* destination);
/// @brief Dynamically resolves `RtlpGetSystemDefaultUILanguage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpGetSystemDefaultUILanguage, NativeError> ResolveRtlpGetSystemDefaultUILanguage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpGetSystemDefaultUILanguage>(s_cache, ModuleNames::NtDll, "RtlpGetSystemDefaultUILanguage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpGetSystemDefaultUILanguage(std::uint16_t* outputWord, void* destination) noexcept
{
    const auto fn = ResolveRtlpGetSystemDefaultUILanguage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputWord, destination);
}

/// @brief Exported ntdll routine `RtlpGetUserOrMachineUILanguage4NLS` (clean-room binary inference, ordinal 1715, RVA 0x10E400).
/// @param handle [in] Source type `HANDLE`.
/// @param destination [out,optional] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinueEx`, `NtOpenKey`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryValueKey`
using TFnRtlpGetUserOrMachineUILanguage4NLS = NtStatus(CBNT_NTAPI*)(NtHandle handle, void* destination, void* outputPointer);
/// @brief Dynamically resolves `RtlpGetUserOrMachineUILanguage4NLS` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpGetUserOrMachineUILanguage4NLS, NativeError> ResolveRtlpGetUserOrMachineUILanguage4NLS() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpGetUserOrMachineUILanguage4NLS>(s_cache, ModuleNames::NtDll, "RtlpGetUserOrMachineUILanguage4NLS");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpGetUserOrMachineUILanguage4NLS(NtHandle handle, void* destination, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlpGetUserOrMachineUILanguage4NLS();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, destination, outputPointer);
}

/// @brief Exported ntdll routine `RtlpInitializeLangRegistryInfo` (clean-room binary inference, ordinal 1716, RVA 0xF8B60).
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtGetMUIRegistryInfo`, `NtInitializeNlsFiles`, `NtOpenKey`, `NtQueryInformationToken`, `NtQueryInstallUILanguage`, `NtQueryPerformanceCounter`, `NtQueryValueKey`
/// @note Win32 callers: `kernelbase!Internal_EnumUILanguages`
using TFnRtlpInitializeLangRegistryInfo = NtStatus(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `RtlpInitializeLangRegistryInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpInitializeLangRegistryInfo, NativeError> ResolveRtlpInitializeLangRegistryInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpInitializeLangRegistryInfo>(s_cache, ModuleNames::NtDll, "RtlpInitializeLangRegistryInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpInitializeLangRegistryInfo(void* outputPointer) noexcept
{
    const auto fn = ResolveRtlpInitializeLangRegistryInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Exported ntdll routine `RtlpIsQualifiedLanguage` (clean-room binary inference, ordinal 1717, RVA 0xB2200).
/// @param contextStruct [in] Source type `PVOID`.
/// @param inputBuffer [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!Internal_EnumUILanguages`
using TFnRtlpIsQualifiedLanguage = NtStatus(CBNT_NTAPI*)(void* contextStruct, void* inputBuffer, std::uint32_t flags);
/// @brief Dynamically resolves `RtlpIsQualifiedLanguage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpIsQualifiedLanguage, NativeError> ResolveRtlpIsQualifiedLanguage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpIsQualifiedLanguage>(s_cache, ModuleNames::NtDll, "RtlpIsQualifiedLanguage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpIsQualifiedLanguage(void* contextStruct, void* inputBuffer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlpIsQualifiedLanguage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextStruct, inputBuffer, flags);
}

/// @brief Exported ntdll routine `RtlpLoadMachineUIByPolicy` (clean-room binary inference, ordinal 1718, RVA 0x98850).
/// @param size [in,optional] Source type `SIZE_T`.
/// @param outputStruct [in,out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtInitializeNlsFiles`, `NtOpenKey`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryValueKey`
/// @note Win32 callers: `kernelbase!Internal_EnumUILanguages`
using TFnRtlpLoadMachineUIByPolicy = NtStatus(CBNT_NTAPI*)(SizeT size, void* outputStruct, void* outputPointer);
/// @brief Dynamically resolves `RtlpLoadMachineUIByPolicy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpLoadMachineUIByPolicy, NativeError> ResolveRtlpLoadMachineUIByPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpLoadMachineUIByPolicy>(s_cache, ModuleNames::NtDll, "RtlpLoadMachineUIByPolicy");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpLoadMachineUIByPolicy(SizeT size, void* outputStruct, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlpLoadMachineUIByPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(size, outputStruct, outputPointer);
}

/// @brief Exported ntdll routine `RtlpLoadUserUIByPolicy` (clean-room binary inference, ordinal 1719, RVA 0x9B090).
/// @param userUIByPolicyContext [in,optional] Source type `ULONG_PTR`.
/// @param outputStruct [in,out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtInitializeNlsFiles`, `NtOpenKey`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryValueKey`
/// @note Win32 callers: `kernelbase!Internal_EnumUILanguages`
using TFnRtlpLoadUserUIByPolicy = NtStatus(CBNT_NTAPI*)(ULongPtr userUIByPolicyContext, void* outputStruct, void* outputPointer);
/// @brief Dynamically resolves `RtlpLoadUserUIByPolicy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpLoadUserUIByPolicy, NativeError> ResolveRtlpLoadUserUIByPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpLoadUserUIByPolicy>(s_cache, ModuleNames::NtDll, "RtlpLoadUserUIByPolicy");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpLoadUserUIByPolicy(ULongPtr userUIByPolicyContext, void* outputStruct, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlpLoadUserUIByPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userUIByPolicyContext, outputStruct, outputPointer);
}

/// @brief Exported ntdll routine `RtlpMuiFreeLangRegistryInfo` (clean-room binary inference, ordinal 1721, RVA 0x99740).
/// @param baseAddress [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
/// @note Win32 callers: `kernelbase!Internal_EnumUILanguages`
using TFnRtlpMuiFreeLangRegistryInfo = NtStatus(CBNT_NTAPI*)(void* baseAddress);
/// @brief Dynamically resolves `RtlpMuiFreeLangRegistryInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpMuiFreeLangRegistryInfo, NativeError> ResolveRtlpMuiFreeLangRegistryInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpMuiFreeLangRegistryInfo>(s_cache, ModuleNames::NtDll, "RtlpMuiFreeLangRegistryInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpMuiFreeLangRegistryInfo(void* baseAddress) noexcept
{
    const auto fn = ResolveRtlpMuiFreeLangRegistryInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress);
}

/// @brief Exported ntdll routine `RtlpMuiRegCreateRegistryInfo` (clean-room binary inference, ordinal 1722, RVA 0x112D30).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlpMuiRegCreateRegistryInfo = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlpMuiRegCreateRegistryInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpMuiRegCreateRegistryInfo, NativeError> ResolveRtlpMuiRegCreateRegistryInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpMuiRegCreateRegistryInfo>(s_cache, ModuleNames::NtDll, "RtlpMuiRegCreateRegistryInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpMuiRegCreateRegistryInfo() noexcept
{
    const auto fn = ResolveRtlpMuiRegCreateRegistryInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlpMuiRegFreeRegistryInfo` (clean-room binary inference, ordinal 1723, RVA 0x9AE30).
/// @param outputStruct [out] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlpMuiRegFreeRegistryInfo = NtStatus(CBNT_NTAPI*)(void* outputStruct, std::uint32_t flags);
/// @brief Dynamically resolves `RtlpMuiRegFreeRegistryInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpMuiRegFreeRegistryInfo, NativeError> ResolveRtlpMuiRegFreeRegistryInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpMuiRegFreeRegistryInfo>(s_cache, ModuleNames::NtDll, "RtlpMuiRegFreeRegistryInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpMuiRegFreeRegistryInfo(void* outputStruct, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlpMuiRegFreeRegistryInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputStruct, flags);
}

/// @brief Exported ntdll routine `RtlpMuiRegLoadRegistryInfo` (clean-room binary inference, ordinal 1724, RVA 0x99790).
/// @param outputStruct [out,optional] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtContinue`, `NtEnumerateKey`, `NtEnumerateValueKey`, `NtIsUILanguageComitted`, `NtOpenKey`, `NtQueryDebugFilterState`, `NtQueryInformationToken`
using TFnRtlpMuiRegLoadRegistryInfo = NtStatus(CBNT_NTAPI*)(void* outputStruct, std::uint32_t flags);
/// @brief Dynamically resolves `RtlpMuiRegLoadRegistryInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpMuiRegLoadRegistryInfo, NativeError> ResolveRtlpMuiRegLoadRegistryInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpMuiRegLoadRegistryInfo>(s_cache, ModuleNames::NtDll, "RtlpMuiRegLoadRegistryInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpMuiRegLoadRegistryInfo(void* outputStruct, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlpMuiRegLoadRegistryInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputStruct, flags);
}

/// @brief Exported ntdll routine `RtlpNtCreateKey` (clean-room binary inference, ordinal 1726, RVA 0x150B60).
/// @param locale [in] Source type `ULONG_PTR`.
/// @param desiredAccess [in] Source type `ACCESS_MASK`.
/// @param locale2 [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param locale3 [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtCreateKey`
using TFnRtlpNtCreateKey = void(CBNT_NTAPI*)(
    ULongPtr locale,
    AccessMask desiredAccess,
    ULongPtr locale2,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr locale3);
/// @brief Dynamically resolves `RtlpNtCreateKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpNtCreateKey, NativeError> ResolveRtlpNtCreateKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpNtCreateKey>(s_cache, ModuleNames::NtDll, "RtlpNtCreateKey");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlpNtCreateKey(
    ULongPtr locale,
    AccessMask desiredAccess,
    ULongPtr locale2,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr locale3) noexcept
{
    const auto fn = ResolveRtlpNtCreateKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(locale, desiredAccess, locale2, parameter, parameter2, locale3);
    return {};
}

/// @brief Exported ntdll routine `RtlpNtEnumerateSubKey` (clean-room binary inference, ordinal 1727, RVA 0xF4360).
/// @param keyHandle [in] Source type `HANDLE`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param index [in] Source type `ULONG`.
/// @param unusedArg4 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtEnumerateKey`
using TFnRtlpNtEnumerateSubKey = NtStatus(CBNT_NTAPI*)(
    NtHandle keyHandle,
    void* objectPointer,
    std::uint32_t index,
    ULongPtr unusedArg4);
/// @brief Dynamically resolves `RtlpNtEnumerateSubKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpNtEnumerateSubKey, NativeError> ResolveRtlpNtEnumerateSubKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpNtEnumerateSubKey>(s_cache, ModuleNames::NtDll, "RtlpNtEnumerateSubKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpNtEnumerateSubKey(
    NtHandle keyHandle,
    void* objectPointer,
    std::uint32_t index,
    ULongPtr unusedArg4) noexcept
{
    const auto fn = ResolveRtlpNtEnumerateSubKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, objectPointer, index, unusedArg4);
}

/// @brief Exported ntdll routine `RtlpNtMakeTemporaryKey` (clean-room binary inference, ordinal 1728, RVA 0x150BA0).
/// @param keyHandle [in] Source type `HANDLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtDeleteKey`
using TFnRtlpNtMakeTemporaryKey = void(CBNT_NTAPI*)(NtHandle keyHandle);
/// @brief Dynamically resolves `RtlpNtMakeTemporaryKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpNtMakeTemporaryKey, NativeError> ResolveRtlpNtMakeTemporaryKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpNtMakeTemporaryKey>(s_cache, ModuleNames::NtDll, "RtlpNtMakeTemporaryKey");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlpNtMakeTemporaryKey(NtHandle keyHandle) noexcept
{
    const auto fn = ResolveRtlpNtMakeTemporaryKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(keyHandle);
    return {};
}

/// @brief Exported ntdll routine `RtlpNtOpenKey` (clean-room binary inference, ordinal 1729, RVA 0xF8650).
/// @param keyHandle [out] Source type `PHANDLE`.
/// @param desiredAccess [in] Source type `ACCESS_MASK`.
/// @param objectAttributes [in] Source type `POBJECT_ATTRIBUTES`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtOpenKey`
using TFnRtlpNtOpenKey = void(CBNT_NTAPI*)(
    NtHandle* keyHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    ULongPtr parameter);
/// @brief Dynamically resolves `RtlpNtOpenKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpNtOpenKey, NativeError> ResolveRtlpNtOpenKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpNtOpenKey>(s_cache, ModuleNames::NtDll, "RtlpNtOpenKey");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlpNtOpenKey(
    NtHandle* keyHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlpNtOpenKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(keyHandle, desiredAccess, objectAttributes, parameter);
    return {};
}

/// @brief Exported ntdll routine `RtlpNtQueryValueKey` (clean-room binary inference, ordinal 1730, RVA 0xF16C0).
/// @param keyHandle [in] Source type `HANDLE`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @param unusedArg5 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtQueryValueKey`
using TFnRtlpNtQueryValueKey = NtStatus(CBNT_NTAPI*)(
    NtHandle keyHandle,
    void* outputPointer,
    void* destination,
    void* outputPointer2,
    ULongPtr unusedArg5);
/// @brief Dynamically resolves `RtlpNtQueryValueKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpNtQueryValueKey, NativeError> ResolveRtlpNtQueryValueKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpNtQueryValueKey>(s_cache, ModuleNames::NtDll, "RtlpNtQueryValueKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpNtQueryValueKey(
    NtHandle keyHandle,
    void* outputPointer,
    void* destination,
    void* outputPointer2,
    ULongPtr unusedArg5) noexcept
{
    const auto fn = ResolveRtlpNtQueryValueKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, outputPointer, destination, outputPointer2, unusedArg5);
}

/// @brief Exported ntdll routine `RtlpNtSetValueKey` (clean-room binary inference, ordinal 1731, RVA 0x150BB0).
/// @param keyHandle [in] Source type `HANDLE`.
/// @param type [in] Source type `ULONG`.
/// @param data [in,optional] Source type `PVOID`.
/// @param dataSize [in,optional] Source type `const void*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtSetValueKey`
using TFnRtlpNtSetValueKey = NtStatus(CBNT_NTAPI*)(NtHandle keyHandle, std::uint32_t type, void* data, const void* dataSize);
/// @brief Dynamically resolves `RtlpNtSetValueKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpNtSetValueKey, NativeError> ResolveRtlpNtSetValueKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpNtSetValueKey>(s_cache, ModuleNames::NtDll, "RtlpNtSetValueKey");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpNtSetValueKey(NtHandle keyHandle, std::uint32_t type, void* data, const void* dataSize) noexcept
{
    const auto fn = ResolveRtlpNtSetValueKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, type, data, dataSize);
}

/// @brief Exported ntdll routine `RtlpQueryDefaultUILanguage` (clean-room binary inference, ordinal 1732, RVA 0x9D4D0).
/// @param outputWord [out,optional] Source type `PUSHORT`.
/// @param string [in,optional] Source type `PCWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtEnumerateValueKey`, `NtIsUILanguageComitted`, `NtOpenKey`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryInstallUILanguage`
using TFnRtlpQueryDefaultUILanguage = NtStatus(CBNT_NTAPI*)(std::uint16_t* outputWord, const wchar_t* string);
/// @brief Dynamically resolves `RtlpQueryDefaultUILanguage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpQueryDefaultUILanguage, NativeError> ResolveRtlpQueryDefaultUILanguage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpQueryDefaultUILanguage>(s_cache, ModuleNames::NtDll, "RtlpQueryDefaultUILanguage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpQueryDefaultUILanguage(std::uint16_t* outputWord, const wchar_t* string) noexcept
{
    const auto fn = ResolveRtlpQueryDefaultUILanguage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputWord, string);
}

/// @brief Exported ntdll routine `RtlpRefreshCachedUILanguage` (clean-room binary inference, ordinal 1735, RVA 0x14F220).
/// @param sourceString [in,optional] Source type `PCWSTR`.
/// @param sourceStringLength [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtFlushInstallUILanguage`, `NtGetMUIRegistryInfo`, `NtQueryInstallUILanguage`
using TFnRtlpRefreshCachedUILanguage = NtStatus(CBNT_NTAPI*)(const wchar_t* sourceString, ULongPtr sourceStringLength);
/// @brief Dynamically resolves `RtlpRefreshCachedUILanguage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpRefreshCachedUILanguage, NativeError> ResolveRtlpRefreshCachedUILanguage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpRefreshCachedUILanguage>(s_cache, ModuleNames::NtDll, "RtlpRefreshCachedUILanguage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpRefreshCachedUILanguage(const wchar_t* sourceString, ULongPtr sourceStringLength) noexcept
{
    const auto fn = ResolveRtlpRefreshCachedUILanguage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceString, sourceStringLength);
}

/// @brief Exported ntdll routine `RtlpSetInstallLanguage` (clean-room binary inference, ordinal 1737, RVA 0x145800).
/// @param flags [in] Source type `ULONG_PTR`.
/// @param sourceString [in,optional] Source type `PCWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtDeleteKey`, `NtDeleteValueKey`, `NtFlushInstallUILanguage`, `NtInitializeNlsFiles`, `NtIsUILanguageComitted`, `NtOpenKey`, `NtQueryInformationToken`
using TFnRtlpSetInstallLanguage = NtStatus(CBNT_NTAPI*)(ULongPtr flags, const wchar_t* sourceString);
/// @brief Dynamically resolves `RtlpSetInstallLanguage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpSetInstallLanguage, NativeError> ResolveRtlpSetInstallLanguage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpSetInstallLanguage>(s_cache, ModuleNames::NtDll, "RtlpSetInstallLanguage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpSetInstallLanguage(ULongPtr flags, const wchar_t* sourceString) noexcept
{
    const auto fn = ResolveRtlpSetInstallLanguage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, sourceString);
}

/// @brief Exported ntdll routine `RtlpSetPreferredUILanguages` (clean-room binary inference, ordinal 1738, RVA 0x145E10).
/// @param handle [in,optional] Source type `HANDLE`.
/// @param handle2 [out,optional] Source type `PHANDLE`.
/// @param handle3 [out,optional] Source type `PHANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtDeleteKey`, `NtDeleteValueKey`, `NtFlushInstallUILanguage`, `NtGetMUIRegistryInfo`, `NtInitializeNlsFiles`, `NtIsUILanguageComitted`
using TFnRtlpSetPreferredUILanguages = NtStatus(CBNT_NTAPI*)(NtHandle handle, NtHandle* handle2, NtHandle* handle3);
/// @brief Dynamically resolves `RtlpSetPreferredUILanguages` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpSetPreferredUILanguages, NativeError> ResolveRtlpSetPreferredUILanguages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpSetPreferredUILanguages>(s_cache, ModuleNames::NtDll, "RtlpSetPreferredUILanguages");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpSetPreferredUILanguages(NtHandle handle, NtHandle* handle2, NtHandle* handle3) noexcept
{
    const auto fn = ResolveRtlpSetPreferredUILanguages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, handle2, handle3);
}

/// @brief Exported ntdll routine `RtlpSetUserPreferredUILanguages` (clean-room binary inference, ordinal 1739, RVA 0x145E10).
/// @param handle [in,optional] Source type `HANDLE`.
/// @param handle2 [in,optional] Source type `HANDLE`.
/// @param handle3 [in,optional] Source type `HANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtDeleteKey`, `NtDeleteValueKey`, `NtFlushInstallUILanguage`, `NtGetMUIRegistryInfo`, `NtInitializeNlsFiles`, `NtIsUILanguageComitted`
using TFnRtlpSetUserPreferredUILanguages = NtStatus(CBNT_NTAPI*)(NtHandle handle, NtHandle handle2, NtHandle handle3);
/// @brief Dynamically resolves `RtlpSetUserPreferredUILanguages` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpSetUserPreferredUILanguages, NativeError> ResolveRtlpSetUserPreferredUILanguages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpSetUserPreferredUILanguages>(s_cache, ModuleNames::NtDll, "RtlpSetUserPreferredUILanguages");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpSetUserPreferredUILanguages(NtHandle handle, NtHandle handle2, NtHandle handle3) noexcept
{
    const auto fn = ResolveRtlpSetUserPreferredUILanguages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, handle2, handle3);
}

/// @brief Exported ntdll routine `RtlpTimeFieldsToTime` (clean-room binary inference, ordinal 1740, RVA 0xBC490).
/// @param timeZoneInformation [in] Source type `const void*`.
/// @param timeZoneInformation2 [in] Source type `const void*`.
/// @param timeZoneInformation2Length [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetLocalTime`, `kernelbase!SystemTimeToFileTime`, `kernelbase!SystemTimeToTzSpecificLocalTime`, `kernelbase!TzSpecificLocalTimeToSystemTime`
using TFnRtlpTimeFieldsToTime = NtStatus(CBNT_NTAPI*)(
    const void* timeZoneInformation,
    const void* timeZoneInformation2,
    ULongPtr timeZoneInformation2Length);
/// @brief Dynamically resolves `RtlpTimeFieldsToTime` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpTimeFieldsToTime, NativeError> ResolveRtlpTimeFieldsToTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpTimeFieldsToTime>(s_cache, ModuleNames::NtDll, "RtlpTimeFieldsToTime");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpTimeFieldsToTime(
    const void* timeZoneInformation,
    const void* timeZoneInformation2,
    ULongPtr timeZoneInformation2Length) noexcept
{
    const auto fn = ResolveRtlpTimeFieldsToTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timeZoneInformation, timeZoneInformation2, timeZoneInformation2Length);
}

/// @brief Exported ntdll routine `RtlpTimeToTimeFields` (clean-room binary inference, ordinal 1741, RVA 0xBBE60).
/// @param timeZoneInformation [in] Source type `const void*`.
/// @param timeZoneInformation2 [out] Source type `PVOID`.
/// @param timeZoneInformation2Length [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!FileTimeToSystemTime`, `kernelbase!GetLocalTime`, `kernelbase!SystemTimeToTzSpecificLocalTime`, `kernelbase!TzSpecificLocalTimeToSystemTime`
using TFnRtlpTimeToTimeFields = void(CBNT_NTAPI*)(
    const void* timeZoneInformation,
    void* timeZoneInformation2,
    ULongPtr timeZoneInformation2Length);
/// @brief Dynamically resolves `RtlpTimeToTimeFields` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpTimeToTimeFields, NativeError> ResolveRtlpTimeToTimeFields() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpTimeToTimeFields>(s_cache, ModuleNames::NtDll, "RtlpTimeToTimeFields");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlpTimeToTimeFields(
    const void* timeZoneInformation,
    void* timeZoneInformation2,
    ULongPtr timeZoneInformation2Length) noexcept
{
    const auto fn = ResolveRtlpTimeToTimeFields();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(timeZoneInformation, timeZoneInformation2, timeZoneInformation2Length);
    return {};
}

/// @brief Exported ntdll routine `RtlpVerifyAndCommitUILanguageSettings` (clean-room binary inference, ordinal 1743, RVA 0x1469F0).
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAdjustPrivilegesToken`, `NtClose`, `NtFlushInstallUILanguage`, `NtGetMUIRegistryInfo`, `NtOpenProcessToken`, `NtOpenThreadToken`, `NtQueryInstallUILanguage`, `NtShutdownSystem`
using TFnRtlpVerifyAndCommitUILanguageSettings = NtStatus(CBNT_NTAPI*)(ULongPtr enabled);
/// @brief Dynamically resolves `RtlpVerifyAndCommitUILanguageSettings` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpVerifyAndCommitUILanguageSettings, NativeError> ResolveRtlpVerifyAndCommitUILanguageSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpVerifyAndCommitUILanguageSettings>(s_cache, ModuleNames::NtDll, "RtlpVerifyAndCommitUILanguageSettings");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpVerifyAndCommitUILanguageSettings(ULongPtr enabled) noexcept
{
    const auto fn = ResolveRtlpVerifyAndCommitUILanguageSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled);
}

} // namespace CbNt::Native
