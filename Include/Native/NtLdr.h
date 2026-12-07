#pragma once

/// @file NtLdr.h
/// @brief ntdll loader (Ldr*) module, notification, manifest, and delay-load exports.
/// @note Contains 81 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Exported ntdll routine `LdrAccessResource` (clean-room binary inference, ordinal 111, RVA 0xF9740).
/// @param moduleValue [in] Source type `PVOID`.
/// @param resInfo [in] Source type `HANDLE`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtQueryVirtualMemory`
/// @note Win32 callers: `kernelbase!LoadResource`, `kernelbase!SizeofResource`
using TFnLdrAccessResource = void(CBNT_NTAPI*)(void* moduleValue, NtHandle resInfo, ULongPtr length, ULongPtr parameter);
/// @brief Dynamically resolves `LdrAccessResource` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrAccessResource, NativeError> ResolveLdrAccessResource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrAccessResource>(s_cache, ModuleNames::NtDll, "LdrAccessResource");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrAccessResource(void* moduleValue, NtHandle resInfo, ULongPtr length, ULongPtr parameter) noexcept
{
    const auto fn = ResolveLdrAccessResource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(moduleValue, resInfo, length, parameter);
    return {};
}

/// @brief Exported ntdll routine `LdrAddDllDirectory` (clean-room binary inference, ordinal 112, RVA 0x103BD0).
/// @param newDirectory [in] Source type `PUNICODE_STRING`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`
/// @note Win32 callers: `kernelbase!AddDllDirectory`
using TFnLdrAddDllDirectory = NtStatus(CBNT_NTAPI*)(UnicodeString* newDirectory, void* outputPointer);
/// @brief Dynamically resolves `LdrAddDllDirectory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrAddDllDirectory, NativeError> ResolveLdrAddDllDirectory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrAddDllDirectory>(s_cache, ModuleNames::NtDll, "LdrAddDllDirectory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrAddDllDirectory(UnicodeString* newDirectory, void* outputPointer) noexcept
{
    const auto fn = ResolveLdrAddDllDirectory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(newDirectory, outputPointer);
}

/// @brief Exported ntdll routine `LdrAddLoadAsDataTable` (manual-audited, ordinal 113, RVA 0x49450).
/// @param moduleBase [in,optional] Source type `PVOID`.
/// @param filePath [in,optional] Source type `PCWSTR`.
/// @param fileSize [in] Source type `SIZE_T`.
/// @param fileHandle [in] Source type `HANDLE`.
/// @param activationContext [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`
using TFnLdrAddLoadAsDataTable = NtStatus(CBNT_NTAPI*)(
    void* moduleBase,
    const wchar_t* filePath,
    SizeT fileSize,
    NtHandle fileHandle,
    void* activationContext);
/// @brief Dynamically resolves `LdrAddLoadAsDataTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrAddLoadAsDataTable, NativeError> ResolveLdrAddLoadAsDataTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrAddLoadAsDataTable>(s_cache, ModuleNames::NtDll, "LdrAddLoadAsDataTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrAddLoadAsDataTable(
    void* moduleBase,
    const wchar_t* filePath,
    SizeT fileSize,
    NtHandle fileHandle,
    void* activationContext) noexcept
{
    const auto fn = ResolveLdrAddLoadAsDataTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(moduleBase, filePath, fileSize, fileHandle, activationContext);
}

/// @brief Exported ntdll routine `LdrAddRefDll` (manual-audited, ordinal 114, RVA 0x7C5D0).
/// @param flags [in] Source type `ULONG`.
/// @param moduleBase [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!GetModuleHandleExA`, `kernelbase!GetModuleHandleExW`, `powrprof!PowerRegisterForEffectivePowerModeNotifications`, `powrprof!PowerSettingRegisterNotificationEx`
using TFnLdrAddRefDll = NtStatus(CBNT_NTAPI*)(std::uint32_t flags, void* moduleBase);
/// @brief Dynamically resolves `LdrAddRefDll` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrAddRefDll, NativeError> ResolveLdrAddRefDll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrAddRefDll>(s_cache, ModuleNames::NtDll, "LdrAddRefDll");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrAddRefDll(std::uint32_t flags, void* moduleBase) noexcept
{
    const auto fn = ResolveLdrAddRefDll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, moduleBase);
}

/// @brief Exported ntdll routine `LdrAppxHandleIntegrityFailure` (clean-room binary inference, ordinal 115, RVA 0xBB260).
/// @param allocationAttributes [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateEvent`, `NtCreateSection`, `NtMapViewOfSection`, `NtOpenKey`, `NtOpenKeyEx`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`
/// @note Win32 callers: `kernelbase!CreateFileMapping2`, `kernelbase!CreateFileMappingNumaW`, `kernelbase!CreateFileMappingW`
using TFnLdrAppxHandleIntegrityFailure = NtStatus(CBNT_NTAPI*)(std::uint32_t allocationAttributes);
/// @brief Dynamically resolves `LdrAppxHandleIntegrityFailure` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrAppxHandleIntegrityFailure, NativeError> ResolveLdrAppxHandleIntegrityFailure() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrAppxHandleIntegrityFailure>(s_cache, ModuleNames::NtDll, "LdrAppxHandleIntegrityFailure");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrAppxHandleIntegrityFailure(std::uint32_t allocationAttributes) noexcept
{
    const auto fn = ResolveLdrAppxHandleIntegrityFailure();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(allocationAttributes);
}

/// @brief Exported ntdll routine `LdrCallEnclave` (clean-room binary inference, ordinal 116, RVA 0x107B20).
/// @param routine [in] Source type `PVOID`.
/// @param waitForThread [in] Source type `BOOLEAN`.
/// @param parameter [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtCallEnclave`
/// @note Win32 callers: `kernelbase!CallEnclave`
using TFnLdrCallEnclave = void(CBNT_NTAPI*)(void* routine, NtBoolean waitForThread, void* parameter);
/// @brief Dynamically resolves `LdrCallEnclave` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrCallEnclave, NativeError> ResolveLdrCallEnclave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrCallEnclave>(s_cache, ModuleNames::NtDll, "LdrCallEnclave");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrCallEnclave(void* routine, NtBoolean waitForThread, void* parameter) noexcept
{
    const auto fn = ResolveLdrCallEnclave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(routine, waitForThread, parameter);
    return {};
}

/// @brief Exported ntdll routine `LdrControlFlowGuardEnforced` (clean-room binary inference, ordinal 117, RVA 0x65550).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Win32 callers: `ntdll!RtlAddFunctionTable`, `ntdll!RtlAddGrowableFunctionTable`, `ntdll!RtlDeleteFunctionTable`, `ntdll!RtlDeleteGrowableFunctionTable`, `ntdll!RtlGrowFunctionTable`, `ntdll!RtlInstallFunctionTableCallback`
using TFnLdrControlFlowGuardEnforced = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `LdrControlFlowGuardEnforced` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrControlFlowGuardEnforced, NativeError> ResolveLdrControlFlowGuardEnforced() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrControlFlowGuardEnforced>(s_cache, ModuleNames::NtDll, "LdrControlFlowGuardEnforced");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrControlFlowGuardEnforced() noexcept
{
    const auto fn = ResolveLdrControlFlowGuardEnforced();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `LdrCreateEnclave` (clean-room binary inference, ordinal 118, RVA 0x109A40).
/// @param processHandle [in] Source type `HANDLE`.
/// @param address [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param size [in] Source type `SIZE_T`.
/// @param initialCommitment [in] Source type `SIZE_T`.
/// @param enclaveType [in] Source type `ULONG`.
/// @param enclaveInformation [in] Source type `const void*`.
/// @param enclaveInformationLength [in] Source type `ULONG`.
/// @param enclaveError [out,optional] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=36B, callconv=NTAPI).
/// @note Kernel path: `NtCreateEnclave`, `NtFreeVirtualMemory`
/// @note Win32 callers: `kernelbase!CreateEnclave`
using TFnLdrCreateEnclave = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    void* address,
    ULongPtr parameter,
    SizeT size,
    SizeT initialCommitment,
    std::uint32_t enclaveType,
    const void* enclaveInformation,
    std::uint32_t enclaveInformationLength,
    std::uint32_t* enclaveError);
/// @brief Dynamically resolves `LdrCreateEnclave` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrCreateEnclave, NativeError> ResolveLdrCreateEnclave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrCreateEnclave>(s_cache, ModuleNames::NtDll, "LdrCreateEnclave");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrCreateEnclave(
    NtHandle processHandle,
    void* address,
    ULongPtr parameter,
    SizeT size,
    SizeT initialCommitment,
    std::uint32_t enclaveType,
    const void* enclaveInformation,
    std::uint32_t enclaveInformationLength,
    std::uint32_t* enclaveError) noexcept
{
    const auto fn = ResolveLdrCreateEnclave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, address, parameter, size, initialCommitment, enclaveType, enclaveInformation, enclaveInformationLength, enclaveError);
}

/// @brief Exported ntdll routine `LdrDeleteEnclave` (clean-room binary inference, ordinal 119, RVA 0x139080).
/// @param address [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtFreeVirtualMemory`, `NtTerminateEnclave`
/// @note Win32 callers: `kernelbase!DeleteEnclave`
using TFnLdrDeleteEnclave = NtStatus(CBNT_NTAPI*)(void* address);
/// @brief Dynamically resolves `LdrDeleteEnclave` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrDeleteEnclave, NativeError> ResolveLdrDeleteEnclave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrDeleteEnclave>(s_cache, ModuleNames::NtDll, "LdrDeleteEnclave");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrDeleteEnclave(void* address) noexcept
{
    const auto fn = ResolveLdrDeleteEnclave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(address);
}

/// @brief Exported ntdll routine `LdrDisableThreadCalloutsForDll` (clean-room binary inference, ordinal 120, RVA 0xEB4D0).
/// @param libModule [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!DisableThreadLibraryCalls`
using TFnLdrDisableThreadCalloutsForDll = NtStatus(CBNT_NTAPI*)(void* libModule);
/// @brief Dynamically resolves `LdrDisableThreadCalloutsForDll` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrDisableThreadCalloutsForDll, NativeError> ResolveLdrDisableThreadCalloutsForDll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrDisableThreadCalloutsForDll>(s_cache, ModuleNames::NtDll, "LdrDisableThreadCalloutsForDll");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrDisableThreadCalloutsForDll(void* libModule) noexcept
{
    const auto fn = ResolveLdrDisableThreadCalloutsForDll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(libModule);
}

/// @brief Exported ntdll routine `LdrEnumResources` (clean-room binary inference, ordinal 121, RVA 0x13BD50).
/// @param baseAddress [in] Source type `PVOID`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param mode [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param objectPointer2 [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
using TFnLdrEnumResources = NtStatus(CBNT_NTAPI*)(
    void* baseAddress,
    void* objectPointer,
    ULongPtr mode,
    void* outputPointer,
    void* objectPointer2);
/// @brief Dynamically resolves `LdrEnumResources` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrEnumResources, NativeError> ResolveLdrEnumResources() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrEnumResources>(s_cache, ModuleNames::NtDll, "LdrEnumResources");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrEnumResources(
    void* baseAddress,
    void* objectPointer,
    ULongPtr mode,
    void* outputPointer,
    void* objectPointer2) noexcept
{
    const auto fn = ResolveLdrEnumResources();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, objectPointer, mode, outputPointer, objectPointer2);
}

/// @brief Exported ntdll routine `LdrEnumerateLoadedModules` (clean-room binary inference, ordinal 122, RVA 0xC88C0).
/// @param process [in] Source type `HANDLE`.
/// @param enumLoadedModulesCallback [in] Source type `PVOID`.
/// @param userContext [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnLdrEnumerateLoadedModules = NtStatus(CBNT_NTAPI*)(NtHandle process, void* enumLoadedModulesCallback, void* userContext);
/// @brief Dynamically resolves `LdrEnumerateLoadedModules` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrEnumerateLoadedModules, NativeError> ResolveLdrEnumerateLoadedModules() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrEnumerateLoadedModules>(s_cache, ModuleNames::NtDll, "LdrEnumerateLoadedModules");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrEnumerateLoadedModules(NtHandle process, void* enumLoadedModulesCallback, void* userContext) noexcept
{
    const auto fn = ResolveLdrEnumerateLoadedModules();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, enumLoadedModulesCallback, userContext);
}

/// @brief Exported ntdll routine `LdrFastFailInLoaderCallout` (clean-room binary inference, ordinal 123, RVA 0x106580).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnLdrFastFailInLoaderCallout = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `LdrFastFailInLoaderCallout` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrFastFailInLoaderCallout, NativeError> ResolveLdrFastFailInLoaderCallout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrFastFailInLoaderCallout>(s_cache, ModuleNames::NtDll, "LdrFastFailInLoaderCallout");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrFastFailInLoaderCallout() noexcept
{
    const auto fn = ResolveLdrFastFailInLoaderCallout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `LdrFindEntryForAddress` (clean-room binary inference, ordinal 124, RVA 0x49C70).
/// @param instanceHandle [in,optional] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnLdrFindEntryForAddress = NtStatus(CBNT_NTAPI*)(void* instanceHandle, void* outputPointer);
/// @brief Dynamically resolves `LdrFindEntryForAddress` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrFindEntryForAddress, NativeError> ResolveLdrFindEntryForAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrFindEntryForAddress>(s_cache, ModuleNames::NtDll, "LdrFindEntryForAddress");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrFindEntryForAddress(void* instanceHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveLdrFindEntryForAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instanceHandle, outputPointer);
}

/// @brief Exported ntdll routine `LdrFindResourceDirectory_U` (clean-room binary inference, ordinal 125, RVA 0x10CB00).
/// @param baseAddress [in] Source type `PVOID`.
/// @param inputBuffer [in] Source type `PVOID`.
/// @param string1 [in] Source type `PCWSTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtInitializeNlsFiles`, `NtOpenFile`, `NtQueryAttributesFile`, `NtQueryDefaultLocale`, `NtQueryPerformanceCounter`, `NtQueryValueKey`
using TFnLdrFindResourceDirectory_U = NtStatus(CBNT_NTAPI*)(
    void* baseAddress,
    void* inputBuffer,
    const wchar_t* string1,
    void* outputPointer);
/// @brief Dynamically resolves `LdrFindResourceDirectory_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrFindResourceDirectory_U, NativeError> ResolveLdrFindResourceDirectory_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrFindResourceDirectory_U>(s_cache, ModuleNames::NtDll, "LdrFindResourceDirectory_U");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrFindResourceDirectory_U(
    void* baseAddress,
    void* inputBuffer,
    const wchar_t* string1,
    void* outputPointer) noexcept
{
    const auto fn = ResolveLdrFindResourceDirectory_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, inputBuffer, string1, outputPointer);
}

/// @brief Exported ntdll routine `LdrFindResourceEx_U` (clean-room binary inference, ordinal 126, RVA 0xF7A10).
/// @param flags [in] Source type `ULONG`.
/// @param moduleValue [in] Source type `PVOID`.
/// @param inputBuffer [in] Source type `PVOID`.
/// @param flags2 [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtInitializeNlsFiles`, `NtOpenFile`, `NtQueryAttributesFile`, `NtQueryDefaultLocale`, `NtQueryPerformanceCounter`, `NtQueryValueKey`
using TFnLdrFindResourceEx_U = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    void* moduleValue,
    void* inputBuffer,
    std::uint32_t flags2,
    void* outputPointer);
/// @brief Dynamically resolves `LdrFindResourceEx_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrFindResourceEx_U, NativeError> ResolveLdrFindResourceEx_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrFindResourceEx_U>(s_cache, ModuleNames::NtDll, "LdrFindResourceEx_U");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrFindResourceEx_U(
    std::uint32_t flags,
    void* moduleValue,
    void* inputBuffer,
    std::uint32_t flags2,
    void* outputPointer) noexcept
{
    const auto fn = ResolveLdrFindResourceEx_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, moduleValue, inputBuffer, flags2, outputPointer);
}

/// @brief Exported ntdll routine `LdrFindResource_U` (clean-room binary inference, ordinal 127, RVA 0xE5450).
/// @param moduleValue [in] Source type `PVOID`.
/// @param inputBuffer [in] Source type `PVOID`.
/// @param string1 [in] Source type `PCWSTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtInitializeNlsFiles`, `NtOpenFile`, `NtQueryAttributesFile`, `NtQueryDefaultLocale`, `NtQueryPerformanceCounter`, `NtQueryValueKey`
/// @note Win32 callers: `kernel32!FindResourceExA`, `kernelbase!FindResourceExW`
using TFnLdrFindResource_U = NtStatus(CBNT_NTAPI*)(
    void* moduleValue,
    void* inputBuffer,
    const wchar_t* string1,
    void* outputPointer);
/// @brief Dynamically resolves `LdrFindResource_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrFindResource_U, NativeError> ResolveLdrFindResource_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrFindResource_U>(s_cache, ModuleNames::NtDll, "LdrFindResource_U");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrFindResource_U(
    void* moduleValue,
    void* inputBuffer,
    const wchar_t* string1,
    void* outputPointer) noexcept
{
    const auto fn = ResolveLdrFindResource_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(moduleValue, inputBuffer, string1, outputPointer);
}

/// @brief Exported ntdll routine `LdrFlushAlternateResourceModules` (clean-room binary inference, ordinal 128, RVA 0x105D70).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtUnmapViewOfSection`
using TFnLdrFlushAlternateResourceModules = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `LdrFlushAlternateResourceModules` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrFlushAlternateResourceModules, NativeError> ResolveLdrFlushAlternateResourceModules() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrFlushAlternateResourceModules>(s_cache, ModuleNames::NtDll, "LdrFlushAlternateResourceModules");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrFlushAlternateResourceModules() noexcept
{
    const auto fn = ResolveLdrFlushAlternateResourceModules();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `LdrGetDllDirectory` (clean-room binary inference, ordinal 129, RVA 0xD92C0).
/// @param destinationString [in,out] Source type `PUNICODE_STRING`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!GetDllDirectoryA`, `kernel32!GetDllDirectoryW`
using TFnLdrGetDllDirectory = NtStatus(CBNT_NTAPI*)(UnicodeString* destinationString);
/// @brief Dynamically resolves `LdrGetDllDirectory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrGetDllDirectory, NativeError> ResolveLdrGetDllDirectory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrGetDllDirectory>(s_cache, ModuleNames::NtDll, "LdrGetDllDirectory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrGetDllDirectory(UnicodeString* destinationString) noexcept
{
    const auto fn = ResolveLdrGetDllDirectory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destinationString);
}

/// @brief Exported ntdll routine `LdrGetDllFullName` (clean-room binary inference, ordinal 130, RVA 0xA45C0).
/// @param moduleValue [in,optional] Source type `PVOID`.
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!CommandLineToArgvW`, `kernelbase!GetModuleFileNameA`, `kernelbase!GetModuleFileNameW`
using TFnLdrGetDllFullName = NtStatus(CBNT_NTAPI*)(void* moduleValue, void* objectPointer);
/// @brief Dynamically resolves `LdrGetDllFullName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrGetDllFullName, NativeError> ResolveLdrGetDllFullName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrGetDllFullName>(s_cache, ModuleNames::NtDll, "LdrGetDllFullName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrGetDllFullName(void* moduleValue, void* objectPointer) noexcept
{
    const auto fn = ResolveLdrGetDllFullName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(moduleValue, objectPointer);
}

/// @brief Exported ntdll routine `LdrGetDllHandle` (clean-room binary inference, ordinal 131, RVA 0xB6E00).
/// @param dllPath [in,optional] Source type `PCWSTR`.
/// @param dllCharacteristics [in,optional] Source type `PULONG`.
/// @param dllName [in] Source type `PUNICODE_STRING`.
/// @param dllHandle [out,optional] Source type `PVOID*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtOpenFile`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
/// @note Win32 callers: `kernelbase!GetModuleHandleA`, `kernelbase!GetModuleHandleExA`, `kernelbase!GetModuleHandleExW`, `kernelbase!GetModuleHandleW`
using TFnLdrGetDllHandle = NtStatus(CBNT_NTAPI*)(
    const wchar_t* dllPath,
    std::uint32_t* dllCharacteristics,
    UnicodeString* dllName,
    void** dllHandle);
/// @brief Dynamically resolves `LdrGetDllHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrGetDllHandle, NativeError> ResolveLdrGetDllHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrGetDllHandle>(s_cache, ModuleNames::NtDll, "LdrGetDllHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrGetDllHandle(
    const wchar_t* dllPath,
    std::uint32_t* dllCharacteristics,
    UnicodeString* dllName,
    void** dllHandle) noexcept
{
    const auto fn = ResolveLdrGetDllHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dllPath, dllCharacteristics, dllName, dllHandle);
}

/// @brief Exported ntdll routine `LdrGetDllHandleByMapping` (clean-room binary inference, ordinal 132, RVA 0xED0A0).
/// @param baseAddress [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAreMappedFilesTheSame`
using TFnLdrGetDllHandleByMapping = NtStatus(CBNT_NTAPI*)(void* baseAddress, void* outputPointer);
/// @brief Dynamically resolves `LdrGetDllHandleByMapping` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrGetDllHandleByMapping, NativeError> ResolveLdrGetDllHandleByMapping() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrGetDllHandleByMapping>(s_cache, ModuleNames::NtDll, "LdrGetDllHandleByMapping");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrGetDllHandleByMapping(void* baseAddress, void* outputPointer) noexcept
{
    const auto fn = ResolveLdrGetDllHandleByMapping();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, outputPointer);
}

/// @brief Exported ntdll routine `LdrGetDllHandleByName` (clean-room binary inference, ordinal 133, RVA 0x166F0).
/// @param dllName [in] Source type `PUNICODE_STRING`.
/// @param size [in] Source type `SIZE_T`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnLdrGetDllHandleByName = NtStatus(CBNT_NTAPI*)(UnicodeString* dllName, SizeT size, void* outputPointer);
/// @brief Dynamically resolves `LdrGetDllHandleByName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrGetDllHandleByName, NativeError> ResolveLdrGetDllHandleByName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrGetDllHandleByName>(s_cache, ModuleNames::NtDll, "LdrGetDllHandleByName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrGetDllHandleByName(UnicodeString* dllName, SizeT size, void* outputPointer) noexcept
{
    const auto fn = ResolveLdrGetDllHandleByName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dllName, size, outputPointer);
}

/// @brief Exported ntdll routine `LdrGetDllHandleEx` (clean-room binary inference, ordinal 134, RVA 0x29800).
/// @param flags [in] Source type `ULONG`.
/// @param string [in] Source type `PCWSTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtOpenFile`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`
using TFnLdrGetDllHandleEx = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    const wchar_t* string,
    ULongPtr unusedArg3,
    void* objectPointer,
    void* outputPointer);
/// @brief Dynamically resolves `LdrGetDllHandleEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrGetDllHandleEx, NativeError> ResolveLdrGetDllHandleEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrGetDllHandleEx>(s_cache, ModuleNames::NtDll, "LdrGetDllHandleEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrGetDllHandleEx(
    std::uint32_t flags,
    const wchar_t* string,
    ULongPtr unusedArg3,
    void* objectPointer,
    void* outputPointer) noexcept
{
    const auto fn = ResolveLdrGetDllHandleEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, string, unusedArg3, objectPointer, outputPointer);
}

/// @brief Exported ntdll routine `LdrGetDllPath` (clean-room binary inference, ordinal 135, RVA 0xB7360).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!LoadLibraryExW`
using TFnLdrGetDllPath = void(CBNT_NTAPI*)(
    void* baseAddress,
    std::uint32_t flags,
    ULongPtr parameter,
    ULongPtr parameter2);
/// @brief Dynamically resolves `LdrGetDllPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrGetDllPath, NativeError> ResolveLdrGetDllPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrGetDllPath>(s_cache, ModuleNames::NtDll, "LdrGetDllPath");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrGetDllPath(
    void* baseAddress,
    std::uint32_t flags,
    ULongPtr parameter,
    ULongPtr parameter2) noexcept
{
    const auto fn = ResolveLdrGetDllPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(baseAddress, flags, parameter, parameter2);
    return {};
}

/// @brief Exported ntdll routine `LdrGetFailureData` (clean-room binary inference, ordinal 136, RVA 0x162B50).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnLdrGetFailureData = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `LdrGetFailureData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrGetFailureData, NativeError> ResolveLdrGetFailureData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrGetFailureData>(s_cache, ModuleNames::NtDll, "LdrGetFailureData");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrGetFailureData() noexcept
{
    const auto fn = ResolveLdrGetFailureData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `LdrGetFileNameFromLoadAsDataTable` (clean-room binary inference, ordinal 137, RVA 0x108030).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`
using TFnLdrGetFileNameFromLoadAsDataTable = NtStatus(CBNT_NTAPI*)(ULongPtr parameter, void* outputPointer);
/// @brief Dynamically resolves `LdrGetFileNameFromLoadAsDataTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrGetFileNameFromLoadAsDataTable, NativeError> ResolveLdrGetFileNameFromLoadAsDataTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrGetFileNameFromLoadAsDataTable>(s_cache, ModuleNames::NtDll, "LdrGetFileNameFromLoadAsDataTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrGetFileNameFromLoadAsDataTable(ULongPtr parameter, void* outputPointer) noexcept
{
    const auto fn = ResolveLdrGetFileNameFromLoadAsDataTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, outputPointer);
}

/// @brief Exported ntdll routine `LdrGetKnownDllSectionHandle` (clean-room binary inference, ordinal 138, RVA 0x101200).
/// @param sourceString [in,optional] Source type `PCWSTR`.
/// @param sourceStringLength [in,optional] Source type `ULONG_PTR`.
/// @param sectionHandle [out] Source type `PHANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtContinue`, `NtContinueEx`, `NtCreateEvent`, `NtOpenSection`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
using TFnLdrGetKnownDllSectionHandle = NtStatus(CBNT_NTAPI*)(
    const wchar_t* sourceString,
    ULongPtr sourceStringLength,
    NtHandle* sectionHandle);
/// @brief Dynamically resolves `LdrGetKnownDllSectionHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrGetKnownDllSectionHandle, NativeError> ResolveLdrGetKnownDllSectionHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrGetKnownDllSectionHandle>(s_cache, ModuleNames::NtDll, "LdrGetKnownDllSectionHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrGetKnownDllSectionHandle(
    const wchar_t* sourceString,
    ULongPtr sourceStringLength,
    NtHandle* sectionHandle) noexcept
{
    const auto fn = ResolveLdrGetKnownDllSectionHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceString, sourceStringLength, sectionHandle);
}

/// @brief Exported ntdll routine `LdrGetProcedureAddress` (clean-room binary inference, ordinal 139, RVA 0x7F7E0).
/// @param dllHandle [in] Source type `PVOID`.
/// @param procedureName [in,optional] Source type `PANSI_STRING`.
/// @param procedureNumber [in,optional] Source type `ULONG`.
/// @param procedureAddress [out] Source type `PVOID*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtManageHotPatch`, `NtQueryPerformanceCounter`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnLdrGetProcedureAddress = NtStatus(CBNT_NTAPI*)(
    void* dllHandle,
    AnsiString* procedureName,
    std::uint32_t procedureNumber,
    void** procedureAddress);
/// @brief Dynamically resolves `LdrGetProcedureAddress` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrGetProcedureAddress, NativeError> ResolveLdrGetProcedureAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrGetProcedureAddress>(s_cache, ModuleNames::NtDll, "LdrGetProcedureAddress");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrGetProcedureAddress(
    void* dllHandle,
    AnsiString* procedureName,
    std::uint32_t procedureNumber,
    void** procedureAddress) noexcept
{
    const auto fn = ResolveLdrGetProcedureAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dllHandle, procedureName, procedureNumber, procedureAddress);
}

/// @brief Exported ntdll routine `LdrGetProcedureAddressEx` (manual-audited, ordinal 140, RVA 0x7DD30).
/// @param moduleBase [in,out] Source type `PVOID`.
/// @param procedureName [in] Source type `PANSI_STRING`.
/// @param procedureNumber [out] Source type `ULONG`.
/// @param procedureAddress [out] Source type `PVOID*`.
/// @param flags [in,out] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtManageHotPatch`, `NtQueryPerformanceCounter`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnLdrGetProcedureAddressEx = NtStatus(CBNT_NTAPI*)(
    void* moduleBase,
    AnsiString* procedureName,
    std::uint32_t procedureNumber,
    void** procedureAddress,
    std::uint32_t flags);
/// @brief Dynamically resolves `LdrGetProcedureAddressEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrGetProcedureAddressEx, NativeError> ResolveLdrGetProcedureAddressEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrGetProcedureAddressEx>(s_cache, ModuleNames::NtDll, "LdrGetProcedureAddressEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrGetProcedureAddressEx(
    void* moduleBase,
    AnsiString* procedureName,
    std::uint32_t procedureNumber,
    void** procedureAddress,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveLdrGetProcedureAddressEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(moduleBase, procedureName, procedureNumber, procedureAddress, flags);
}

/// @brief Exported ntdll routine `LdrGetProcedureAddressForCaller` (clean-room binary inference, ordinal 141, RVA 0x7DD60).
/// @param moduleValue [in,optional] Source type `PVOID`.
/// @param procName [in,optional] Source type `PCSTR`.
/// @param procName2 [in] Source type `PCSTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param criticalSection [in,out] Source type `PRTL_CRITICAL_SECTION`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtCreateEvent`, `NtManageHotPatch`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetEventEx`
/// @note Win32 callers: `kernelbase!GetProcAddress`
using TFnLdrGetProcedureAddressForCaller = NtStatus(CBNT_NTAPI*)(
    void* moduleValue,
    const char* procName,
    const char* procName2,
    void* outputPointer,
    RtlCriticalSection* criticalSection,
    ULongPtr length);
/// @brief Dynamically resolves `LdrGetProcedureAddressForCaller` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrGetProcedureAddressForCaller, NativeError> ResolveLdrGetProcedureAddressForCaller() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrGetProcedureAddressForCaller>(s_cache, ModuleNames::NtDll, "LdrGetProcedureAddressForCaller");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrGetProcedureAddressForCaller(
    void* moduleValue,
    const char* procName,
    const char* procName2,
    void* outputPointer,
    RtlCriticalSection* criticalSection,
    ULongPtr length) noexcept
{
    const auto fn = ResolveLdrGetProcedureAddressForCaller();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(moduleValue, procName, procName2, outputPointer, criticalSection, length);
}

/// @brief Exported ntdll routine `LdrHotPatchNotify` (clean-room binary inference, ordinal 142, RVA 0x162B60).
/// @param argument [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAreMappedFilesTheSame`, `NtClose`, `NtCreateEvent`, `NtCreateThreadEx`, `NtManageHotPatch`, `NtMapViewOfSection`, `NtQueryDebugFilterState`, `NtQueryInformationThread`
using TFnLdrHotPatchNotify = NtStatus(CBNT_NTAPI*)(void* argument);
/// @brief Dynamically resolves `LdrHotPatchNotify` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrHotPatchNotify, NativeError> ResolveLdrHotPatchNotify() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrHotPatchNotify>(s_cache, ModuleNames::NtDll, "LdrHotPatchNotify");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrHotPatchNotify(void* argument) noexcept
{
    const auto fn = ResolveLdrHotPatchNotify();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(argument);
}

/// @brief Exported ntdll routine `LdrInitShimEngineDynamic` (clean-room binary inference, ordinal 143, RVA 0x81C70).
/// @param shimEngineDynamicContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnLdrInitShimEngineDynamic = NtStatus(CBNT_NTAPI*)(ULongPtr shimEngineDynamicContext, ULongPtr parameter);
/// @brief Dynamically resolves `LdrInitShimEngineDynamic` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrInitShimEngineDynamic, NativeError> ResolveLdrInitShimEngineDynamic() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrInitShimEngineDynamic>(s_cache, ModuleNames::NtDll, "LdrInitShimEngineDynamic");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrInitShimEngineDynamic(ULongPtr shimEngineDynamicContext, ULongPtr parameter) noexcept
{
    const auto fn = ResolveLdrInitShimEngineDynamic();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(shimEngineDynamicContext, parameter);
}

/// @brief Exported ntdll routine `LdrInitializeEnclave` (clean-room binary inference, ordinal 144, RVA 0xD6140).
/// @param processHandle [in] Source type `HANDLE`.
/// @param baseAddress [in] Source type `PVOID`.
/// @param enclaveInformation [in] Source type `const void*`.
/// @param enclaveInformationLength [in] Source type `ULONG`.
/// @param enclaveError [out,optional] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtInitializeEnclave`, `NtTerminateEnclave`
/// @note Win32 callers: `kernelbase!InitializeEnclave`
using TFnLdrInitializeEnclave = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    void* baseAddress,
    const void* enclaveInformation,
    std::uint32_t enclaveInformationLength,
    std::uint32_t* enclaveError);
/// @brief Dynamically resolves `LdrInitializeEnclave` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrInitializeEnclave, NativeError> ResolveLdrInitializeEnclave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrInitializeEnclave>(s_cache, ModuleNames::NtDll, "LdrInitializeEnclave");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrInitializeEnclave(
    NtHandle processHandle,
    void* baseAddress,
    const void* enclaveInformation,
    std::uint32_t enclaveInformationLength,
    std::uint32_t* enclaveError) noexcept
{
    const auto fn = ResolveLdrInitializeEnclave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, baseAddress, enclaveInformation, enclaveInformationLength, enclaveError);
}

/// @brief Exported ntdll routine `LdrInitializeThunk` (clean-room binary inference, ordinal 145, RVA 0xDF8E0).
/// @param contextRecord [in] Source type `PCONTEXT`.
/// @param baseAddress [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinue`, `NtCreateEvent`, `NtDelayExecution`, `NtManageHotPatch`, `NtOpenSymbolicLinkObject`, `NtQuerySystemInformation`
using TFnLdrInitializeThunk = void(CBNT_NTAPI*)(void* contextRecord, void* baseAddress);
/// @brief Dynamically resolves `LdrInitializeThunk` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrInitializeThunk, NativeError> ResolveLdrInitializeThunk() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrInitializeThunk>(s_cache, ModuleNames::NtDll, "LdrInitializeThunk");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrInitializeThunk(void* contextRecord, void* baseAddress) noexcept
{
    const auto fn = ResolveLdrInitializeThunk();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextRecord, baseAddress);
    return {};
}

/// @brief Exported ntdll routine `LdrIsModuleSxsRedirected` (clean-room binary inference, ordinal 146, RVA 0x162D40).
/// @param dllHandle [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnLdrIsModuleSxsRedirected = NtStatus(CBNT_NTAPI*)(void* dllHandle);
/// @brief Dynamically resolves `LdrIsModuleSxsRedirected` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrIsModuleSxsRedirected, NativeError> ResolveLdrIsModuleSxsRedirected() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrIsModuleSxsRedirected>(s_cache, ModuleNames::NtDll, "LdrIsModuleSxsRedirected");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrIsModuleSxsRedirected(void* dllHandle) noexcept
{
    const auto fn = ResolveLdrIsModuleSxsRedirected();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dllHandle);
}

/// @brief Exported ntdll routine `LdrLoadAlternateResourceModule` (clean-room binary inference, ordinal 147, RVA 0xEFB90).
/// @param baseAddress [in] Source type `PVOID`.
/// @param moduleValue [out] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param returnSize [in] Source type `PSIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtInitializeNlsFiles`, `NtOpenFile`, `NtQueryAttributesFile`, `NtQueryDefaultLocale`, `NtQueryPerformanceCounter`, `NtQueryValueKey`
using TFnLdrLoadAlternateResourceModule = NtStatus(CBNT_NTAPI*)(
    void* baseAddress,
    void* moduleValue,
    void* outputPointer,
    SizeT* returnSize);
/// @brief Dynamically resolves `LdrLoadAlternateResourceModule` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrLoadAlternateResourceModule, NativeError> ResolveLdrLoadAlternateResourceModule() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrLoadAlternateResourceModule>(s_cache, ModuleNames::NtDll, "LdrLoadAlternateResourceModule");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrLoadAlternateResourceModule(
    void* baseAddress,
    void* moduleValue,
    void* outputPointer,
    SizeT* returnSize) noexcept
{
    const auto fn = ResolveLdrLoadAlternateResourceModule();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, moduleValue, outputPointer, returnSize);
}

/// @brief Exported ntdll routine `LdrLoadAlternateResourceModuleEx` (clean-room binary inference, ordinal 148, RVA 0x451E0).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @param langId [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @param returnSize [in] Source type `PSIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtMapViewOfSection`, `NtOpenFile`, `NtProtectVirtualMemory`, `NtQueryAttributesFile`, `NtQueryDefaultLocale`, `NtQueryDirectoryFile`
using TFnLdrLoadAlternateResourceModuleEx = NtStatus(CBNT_NTAPI*)(
    void* baseAddress,
    ULongPtr langId,
    void* outputPointer,
    void* outputPointer2,
    SizeT* returnSize);
/// @brief Dynamically resolves `LdrLoadAlternateResourceModuleEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrLoadAlternateResourceModuleEx, NativeError> ResolveLdrLoadAlternateResourceModuleEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrLoadAlternateResourceModuleEx>(s_cache, ModuleNames::NtDll, "LdrLoadAlternateResourceModuleEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrLoadAlternateResourceModuleEx(
    void* baseAddress,
    ULongPtr langId,
    void* outputPointer,
    void* outputPointer2,
    SizeT* returnSize) noexcept
{
    const auto fn = ResolveLdrLoadAlternateResourceModuleEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, langId, outputPointer, outputPointer2, returnSize);
}

/// @brief Exported ntdll routine `LdrLoadDll` (manual-audited, ordinal 149, RVA 0x3E4E0).
/// @param searchPath [in] Source type `PCWSTR`.
/// @param dllCharacteristics [in,optional] Source type `PULONG`.
/// @param moduleName [in] Source type `PUNICODE_STRING`.
/// @param moduleHandle [out] Source type `PVOID*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinue`, `NtCreateEvent`, `NtManageHotPatch`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`
/// @note Win32 callers: `kernelbase!LoadLibraryExW`
using TFnLdrLoadDll = NtStatus(CBNT_NTAPI*)(
    const wchar_t* searchPath,
    std::uint32_t* dllCharacteristics,
    UnicodeString* moduleName,
    void** moduleHandle);
/// @brief Dynamically resolves `LdrLoadDll` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrLoadDll, NativeError> ResolveLdrLoadDll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrLoadDll>(s_cache, ModuleNames::NtDll, "LdrLoadDll");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrLoadDll(
    const wchar_t* searchPath,
    std::uint32_t* dllCharacteristics,
    UnicodeString* moduleName,
    void** moduleHandle) noexcept
{
    const auto fn = ResolveLdrLoadDll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(searchPath, dllCharacteristics, moduleName, moduleHandle);
}

/// @brief Exported ntdll routine `LdrLoadEnclaveModule` (clean-room binary inference, ordinal 150, RVA 0xD5D90).
/// @param enclaveAddress [in] Source type `PVOID`.
/// @param string3 [in,out] Source type `PSTR`.
/// @param imageName [in] Source type `PUNICODE_STRING`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtCreateEvent`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`
/// @note Win32 callers: `kernelbase!LoadEnclaveImageW`
using TFnLdrLoadEnclaveModule = NtStatus(CBNT_NTAPI*)(void* enclaveAddress, char* string3, UnicodeString* imageName);
/// @brief Dynamically resolves `LdrLoadEnclaveModule` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrLoadEnclaveModule, NativeError> ResolveLdrLoadEnclaveModule() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrLoadEnclaveModule>(s_cache, ModuleNames::NtDll, "LdrLoadEnclaveModule");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrLoadEnclaveModule(void* enclaveAddress, char* string3, UnicodeString* imageName) noexcept
{
    const auto fn = ResolveLdrLoadEnclaveModule();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enclaveAddress, string3, imageName);
}

/// @brief Exported ntdll routine `LdrLockLoaderLock` (clean-room binary inference, ordinal 151, RVA 0x96D10).
/// @param flags [in] Source type `ULONG`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnLdrLockLoaderLock = NtStatus(CBNT_NTAPI*)(std::uint32_t flags, void* outputPointer, void* outputPointer2);
/// @brief Dynamically resolves `LdrLockLoaderLock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrLockLoaderLock, NativeError> ResolveLdrLockLoaderLock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrLockLoaderLock>(s_cache, ModuleNames::NtDll, "LdrLockLoaderLock");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrLockLoaderLock(std::uint32_t flags, void* outputPointer, void* outputPointer2) noexcept
{
    const auto fn = ResolveLdrLockLoaderLock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outputPointer, outputPointer2);
}

/// @brief Exported ntdll routine `LdrOpenImageFileOptionsKey` (clean-room binary inference, ordinal 152, RVA 0x100DC0).
/// @param imageFileOptionsKeyContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtDeleteKey`, `NtEnumerateKey`, `NtOpenKey`, `NtQueryValueKey`
using TFnLdrOpenImageFileOptionsKey = void(CBNT_NTAPI*)(
    ULongPtr imageFileOptionsKeyContext,
    ULongPtr parameter,
    ULongPtr parameter2);
/// @brief Dynamically resolves `LdrOpenImageFileOptionsKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrOpenImageFileOptionsKey, NativeError> ResolveLdrOpenImageFileOptionsKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrOpenImageFileOptionsKey>(s_cache, ModuleNames::NtDll, "LdrOpenImageFileOptionsKey");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrOpenImageFileOptionsKey(
    ULongPtr imageFileOptionsKeyContext,
    ULongPtr parameter,
    ULongPtr parameter2) noexcept
{
    const auto fn = ResolveLdrOpenImageFileOptionsKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(imageFileOptionsKeyContext, parameter, parameter2);
    return {};
}

/// @brief Exported ntdll routine `LdrProcessInitializationComplete` (clean-room binary inference, ordinal 153, RVA 0x1042F0).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnLdrProcessInitializationComplete = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `LdrProcessInitializationComplete` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrProcessInitializationComplete, NativeError> ResolveLdrProcessInitializationComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrProcessInitializationComplete>(s_cache, ModuleNames::NtDll, "LdrProcessInitializationComplete");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrProcessInitializationComplete() noexcept
{
    const auto fn = ResolveLdrProcessInitializationComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `LdrProcessRelocationBlock` (clean-room binary inference, ordinal 154, RVA 0x13D630).
/// @param virtualAddress [in] Source type `ULONG_PTR`.
/// @param sizeOfBlock [in] Source type `ULONG_PTR`.
/// @param nextOffset [in] Source type `ULONG_PTR`.
/// @param diff [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnLdrProcessRelocationBlock = void(CBNT_NTAPI*)(
    ULongPtr virtualAddress,
    ULongPtr sizeOfBlock,
    ULongPtr nextOffset,
    ULongPtr diff);
/// @brief Dynamically resolves `LdrProcessRelocationBlock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrProcessRelocationBlock, NativeError> ResolveLdrProcessRelocationBlock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrProcessRelocationBlock>(s_cache, ModuleNames::NtDll, "LdrProcessRelocationBlock");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrProcessRelocationBlock(
    ULongPtr virtualAddress,
    ULongPtr sizeOfBlock,
    ULongPtr nextOffset,
    ULongPtr diff) noexcept
{
    const auto fn = ResolveLdrProcessRelocationBlock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(virtualAddress, sizeOfBlock, nextOffset, diff);
    return {};
}

/// @brief Exported ntdll routine `LdrProcessRelocationBlockEx` (clean-room binary inference, ordinal 155, RVA 0x13D660).
/// @param machine [in] Source type `ULONG_PTR`.
/// @param virtualAddress [in] Source type `ULONG_PTR`.
/// @param sizeOfBlock [in] Source type `ULONG_PTR`.
/// @param nextOffset [in] Source type `ULONG_PTR`.
/// @param diff [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
using TFnLdrProcessRelocationBlockEx = void(CBNT_NTAPI*)(
    ULongPtr machine,
    ULongPtr virtualAddress,
    ULongPtr sizeOfBlock,
    ULongPtr nextOffset,
    ULongPtr diff);
/// @brief Dynamically resolves `LdrProcessRelocationBlockEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrProcessRelocationBlockEx, NativeError> ResolveLdrProcessRelocationBlockEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrProcessRelocationBlockEx>(s_cache, ModuleNames::NtDll, "LdrProcessRelocationBlockEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrProcessRelocationBlockEx(
    ULongPtr machine,
    ULongPtr virtualAddress,
    ULongPtr sizeOfBlock,
    ULongPtr nextOffset,
    ULongPtr diff) noexcept
{
    const auto fn = ResolveLdrProcessRelocationBlockEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(machine, virtualAddress, sizeOfBlock, nextOffset, diff);
    return {};
}

/// @brief Exported ntdll routine `LdrQueryImageFileExecutionOptions` (clean-room binary inference, ordinal 156, RVA 0x26D0).
/// @param subKey [in] Source type `PCUNICODE_STRING`.
/// @param string [in] Source type `PCWSTR`.
/// @param size [in] Source type `SIZE_T`.
/// @param destination [out] Source type `PVOID`.
/// @param size2 [in] Source type `SIZE_T`.
/// @param returnedLength [out,optional] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtDeleteKey`, `NtEnumerateKey`, `NtOpenKey`, `NtQueryPerformanceCounter`, `NtQueryValueKey`, `NtSetValueKey`
using TFnLdrQueryImageFileExecutionOptions = NtStatus(CBNT_NTAPI*)(
    const UnicodeString* subKey,
    const wchar_t* string,
    SizeT size,
    void* destination,
    SizeT size2,
    std::uint32_t* returnedLength);
/// @brief Dynamically resolves `LdrQueryImageFileExecutionOptions` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrQueryImageFileExecutionOptions, NativeError> ResolveLdrQueryImageFileExecutionOptions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrQueryImageFileExecutionOptions>(s_cache, ModuleNames::NtDll, "LdrQueryImageFileExecutionOptions");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrQueryImageFileExecutionOptions(
    const UnicodeString* subKey,
    const wchar_t* string,
    SizeT size,
    void* destination,
    SizeT size2,
    std::uint32_t* returnedLength) noexcept
{
    const auto fn = ResolveLdrQueryImageFileExecutionOptions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subKey, string, size, destination, size2, returnedLength);
}

/// @brief Exported ntdll routine `LdrQueryImageFileExecutionOptionsEx` (manual-audited, ordinal 157, RVA 0x2710).
/// @param subKey [in] Source type `PCUNICODE_STRING`.
/// @param valueName [in] Source type `PCWSTR`.
/// @param valueSize [in] Source type `ULONG`.
/// @param buffer [out] Source type `PVOID`.
/// @param bufferSize [in] Source type `ULONG`.
/// @param returnedLength [out,optional] Source type `PULONG`.
/// @param wow64 [in] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note ICF-folded with RtlQueryImageFileExecutionOptions (RVA 0x2710) on native x64 Build 26340.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateKey`, `NtDeleteKey`, `NtEnumerateKey`, `NtOpenKey`, `NtProtectVirtualMemory`, `NtQueryInformationToken`
using TFnLdrQueryImageFileExecutionOptionsEx = NtStatus(CBNT_NTAPI*)(
    const UnicodeString* subKey,
    const wchar_t* valueName,
    std::uint32_t valueSize,
    void* buffer,
    std::uint32_t bufferSize,
    std::uint32_t* returnedLength,
    NtBoolean wow64);
/// @brief Dynamically resolves `LdrQueryImageFileExecutionOptionsEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrQueryImageFileExecutionOptionsEx, NativeError> ResolveLdrQueryImageFileExecutionOptionsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrQueryImageFileExecutionOptionsEx>(s_cache, ModuleNames::NtDll, "LdrQueryImageFileExecutionOptionsEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrQueryImageFileExecutionOptionsEx(
    const UnicodeString* subKey,
    const wchar_t* valueName,
    std::uint32_t valueSize,
    void* buffer,
    std::uint32_t bufferSize,
    std::uint32_t* returnedLength,
    NtBoolean wow64) noexcept
{
    const auto fn = ResolveLdrQueryImageFileExecutionOptionsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subKey, valueName, valueSize, buffer, bufferSize, returnedLength, wow64);
}

/// @brief Exported ntdll routine `LdrQueryImageFileKeyOption` (clean-room binary inference, ordinal 158, RVA 0x27B0).
/// @param keyHandle [in] Source type `HANDLE`.
/// @param string [in,optional] Source type `PCWSTR`.
/// @param size [in,optional] Source type `SIZE_T`.
/// @param destination [out,optional] Source type `PVOID`.
/// @param size2 [in] Source type `SIZE_T`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryValueKey`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`
using TFnLdrQueryImageFileKeyOption = NtStatus(CBNT_NTAPI*)(
    NtHandle keyHandle,
    const wchar_t* string,
    SizeT size,
    void* destination,
    SizeT size2,
    ULongPtr parameter);
/// @brief Dynamically resolves `LdrQueryImageFileKeyOption` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrQueryImageFileKeyOption, NativeError> ResolveLdrQueryImageFileKeyOption() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrQueryImageFileKeyOption>(s_cache, ModuleNames::NtDll, "LdrQueryImageFileKeyOption");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrQueryImageFileKeyOption(
    NtHandle keyHandle,
    const wchar_t* string,
    SizeT size,
    void* destination,
    SizeT size2,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveLdrQueryImageFileKeyOption();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyHandle, string, size, destination, size2, parameter);
}

/// @brief Exported ntdll routine `LdrQueryModuleServiceTags` (clean-room binary inference, ordinal 159, RVA 0x162D80).
/// @param dllHandle [in] Source type `PVOID`.
/// @param outputBuffer [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnLdrQueryModuleServiceTags = NtStatus(CBNT_NTAPI*)(void* dllHandle, ULongPtr outputBuffer, void* outputPointer);
/// @brief Dynamically resolves `LdrQueryModuleServiceTags` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrQueryModuleServiceTags, NativeError> ResolveLdrQueryModuleServiceTags() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrQueryModuleServiceTags>(s_cache, ModuleNames::NtDll, "LdrQueryModuleServiceTags");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrQueryModuleServiceTags(void* dllHandle, ULongPtr outputBuffer, void* outputPointer) noexcept
{
    const auto fn = ResolveLdrQueryModuleServiceTags();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dllHandle, outputBuffer, outputPointer);
}

/// @brief Exported ntdll routine `LdrQueryOptionalDelayLoadedAPI` (clean-room binary inference, ordinal 160, RVA 0x1139B0).
/// @param parentModule [in] Source type `PVOID`.
/// @param dllName [out] Source type `PSTR`.
/// @param procName [in] Source type `PCSTR`.
/// @param reserved [in,optional] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtManageHotPatch`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetEventEx`
/// @note Win32 callers: `kernelbase!QueryOptionalDelayLoadedAPI`
using TFnLdrQueryOptionalDelayLoadedAPI = NtStatus(CBNT_NTAPI*)(
    void* parentModule,
    char* dllName,
    const char* procName,
    std::uint32_t reserved);
/// @brief Dynamically resolves `LdrQueryOptionalDelayLoadedAPI` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrQueryOptionalDelayLoadedAPI, NativeError> ResolveLdrQueryOptionalDelayLoadedAPI() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrQueryOptionalDelayLoadedAPI>(s_cache, ModuleNames::NtDll, "LdrQueryOptionalDelayLoadedAPI");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrQueryOptionalDelayLoadedAPI(
    void* parentModule,
    char* dllName,
    const char* procName,
    std::uint32_t reserved) noexcept
{
    const auto fn = ResolveLdrQueryOptionalDelayLoadedAPI();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parentModule, dllName, procName, reserved);
}

/// @brief Exported ntdll routine `LdrQueryProcessModuleInformation` (manual-audited, ordinal 161, RVA 0x10A4B0).
/// @param moduleInformation [in] Source type `PVOID`.
/// @param bufferSize [in] Source type `ULONG`.
/// @param returnLength [in] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtQuerySystemInformationEx`, `NtReadVirtualMemory`
using TFnLdrQueryProcessModuleInformation = NtStatus(CBNT_NTAPI*)(
    void* moduleInformation,
    std::uint32_t bufferSize,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `LdrQueryProcessModuleInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrQueryProcessModuleInformation, NativeError> ResolveLdrQueryProcessModuleInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrQueryProcessModuleInformation>(s_cache, ModuleNames::NtDll, "LdrQueryProcessModuleInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrQueryProcessModuleInformation(
    void* moduleInformation,
    std::uint32_t bufferSize,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveLdrQueryProcessModuleInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(moduleInformation, bufferSize, returnLength);
}

/// @brief Exported ntdll routine `LdrRegisterDllNotification` (clean-room binary inference, ordinal 162, RVA 0x101FD0).
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnLdrRegisterDllNotification = NtStatus(CBNT_NTAPI*)(
    ULongPtr enabled,
    ULongPtr parameter,
    ULongPtr parameter2,
    void* outputPointer);
/// @brief Dynamically resolves `LdrRegisterDllNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrRegisterDllNotification, NativeError> ResolveLdrRegisterDllNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrRegisterDllNotification>(s_cache, ModuleNames::NtDll, "LdrRegisterDllNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrRegisterDllNotification(
    ULongPtr enabled,
    ULongPtr parameter,
    ULongPtr parameter2,
    void* outputPointer) noexcept
{
    const auto fn = ResolveLdrRegisterDllNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled, parameter, parameter2, outputPointer);
}

/// @brief Exported ntdll routine `LdrRemoveDllDirectory` (clean-room binary inference, ordinal 163, RVA 0x108890).
/// @param cookie [in] Source type `const void*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
/// @note Win32 callers: `kernelbase!RemoveDllDirectory`
using TFnLdrRemoveDllDirectory = NtStatus(CBNT_NTAPI*)(const void* cookie);
/// @brief Dynamically resolves `LdrRemoveDllDirectory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrRemoveDllDirectory, NativeError> ResolveLdrRemoveDllDirectory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrRemoveDllDirectory>(s_cache, ModuleNames::NtDll, "LdrRemoveDllDirectory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrRemoveDllDirectory(const void* cookie) noexcept
{
    const auto fn = ResolveLdrRemoveDllDirectory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cookie);
}

/// @brief Exported ntdll routine `LdrRemoveLoadAsDataTable` (clean-room binary inference, ordinal 164, RVA 0x49690).
/// @param libModule [in,optional] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!FreeLibrary`, `kernelbase!FreeLibraryAndExitThread`
using TFnLdrRemoveLoadAsDataTable = NtStatus(CBNT_NTAPI*)(
    void* libModule,
    void* outputPointer,
    void* outputPointer2,
    std::uint32_t flags);
/// @brief Dynamically resolves `LdrRemoveLoadAsDataTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrRemoveLoadAsDataTable, NativeError> ResolveLdrRemoveLoadAsDataTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrRemoveLoadAsDataTable>(s_cache, ModuleNames::NtDll, "LdrRemoveLoadAsDataTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrRemoveLoadAsDataTable(
    void* libModule,
    void* outputPointer,
    void* outputPointer2,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveLdrRemoveLoadAsDataTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(libModule, outputPointer, outputPointer2, flags);
}

/// @brief Exported ntdll routine `LdrResFindResource` (clean-room binary inference, ordinal 165, RVA 0x13D910).
/// @param moduleValue [out] Source type `PVOID`.
/// @param source [in] Source type `const void*`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param baseAddress [out] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=36B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtInitializeNlsFiles`, `NtOpenFile`, `NtQueryAttributesFile`, `NtQueryDefaultLocale`, `NtQueryValueKey`, `NtQueryVirtualMemory`
using TFnLdrResFindResource = NtStatus(CBNT_NTAPI*)(
    void* moduleValue,
    const void* source,
    ULongPtr parameter,
    ULongPtr parameter2,
    void* outputPointer,
    void* baseAddress,
    void* destination,
    void* outputPointer2,
    std::uint32_t flags);
/// @brief Dynamically resolves `LdrResFindResource` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrResFindResource, NativeError> ResolveLdrResFindResource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrResFindResource>(s_cache, ModuleNames::NtDll, "LdrResFindResource");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrResFindResource(
    void* moduleValue,
    const void* source,
    ULongPtr parameter,
    ULongPtr parameter2,
    void* outputPointer,
    void* baseAddress,
    void* destination,
    void* outputPointer2,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveLdrResFindResource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(moduleValue, source, parameter, parameter2, outputPointer, baseAddress, destination, outputPointer2, flags);
}

/// @brief Exported ntdll routine `LdrResFindResourceDirectory` (clean-room binary inference, ordinal 166, RVA 0x94D00).
/// @param moduleValue [out] Source type `PVOID`.
/// @param source [in,optional] Source type `const void*`.
/// @param parameter [in,optional] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtInitializeNlsFiles`, `NtOpenFile`, `NtQueryAttributesFile`, `NtQueryDefaultLocale`, `NtQueryValueKey`, `NtQueryVirtualMemory`
using TFnLdrResFindResourceDirectory = NtStatus(CBNT_NTAPI*)(
    void* moduleValue,
    const void* source,
    ULongPtr parameter,
    void* outputPointer,
    void* destination,
    void* outputPointer2,
    std::uint32_t flags);
/// @brief Dynamically resolves `LdrResFindResourceDirectory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrResFindResourceDirectory, NativeError> ResolveLdrResFindResourceDirectory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrResFindResourceDirectory>(s_cache, ModuleNames::NtDll, "LdrResFindResourceDirectory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrResFindResourceDirectory(
    void* moduleValue,
    const void* source,
    ULongPtr parameter,
    void* outputPointer,
    void* destination,
    void* outputPointer2,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveLdrResFindResourceDirectory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(moduleValue, source, parameter, outputPointer, destination, outputPointer2, flags);
}

/// @brief Exported ntdll routine `LdrResGetRCConfig` (clean-room binary inference, ordinal 167, RVA 0xFC30).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @param size [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtInitializeNlsFiles`, `NtOpenFile`, `NtQueryAttributesFile`, `NtQueryDefaultLocale`, `NtQueryValueKey`, `NtQueryVirtualMemory`, `NtReadFile`
using TFnLdrResGetRCConfig = NtStatus(CBNT_NTAPI*)(
    void* baseAddress,
    ULongPtr size,
    void* outputPointer,
    std::uint32_t flags,
    ULongPtr enabled);
/// @brief Dynamically resolves `LdrResGetRCConfig` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrResGetRCConfig, NativeError> ResolveLdrResGetRCConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrResGetRCConfig>(s_cache, ModuleNames::NtDll, "LdrResGetRCConfig");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrResGetRCConfig(
    void* baseAddress,
    ULongPtr size,
    void* outputPointer,
    std::uint32_t flags,
    ULongPtr enabled) noexcept
{
    const auto fn = ResolveLdrResGetRCConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, size, outputPointer, flags, enabled);
}

/// @brief Exported ntdll routine `LdrResRelease` (clean-room binary inference, ordinal 168, RVA 0x102960).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @param sourceString [in,optional] Source type `PCWSTR`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`
using TFnLdrResRelease = NtStatus(CBNT_NTAPI*)(void* baseAddress, const wchar_t* sourceString, std::uint32_t flags);
/// @brief Dynamically resolves `LdrResRelease` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrResRelease, NativeError> ResolveLdrResRelease() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrResRelease>(s_cache, ModuleNames::NtDll, "LdrResRelease");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrResRelease(void* baseAddress, const wchar_t* sourceString, std::uint32_t flags) noexcept
{
    const auto fn = ResolveLdrResRelease();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, sourceString, flags);
}

/// @brief Exported ntdll routine `LdrResSearchResource` (clean-room binary inference, ordinal 169, RVA 0x94D90).
/// @param instanceHandle [out] Source type `PHANDLE`.
/// @param source [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @param flags [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param baseAddress [out] Source type `PVOID`.
/// @param destination [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=32B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateFile`, `NtCreateSection`, `NtInitializeNlsFiles`, `NtMapViewOfSection`, `NtOpenFile`, `NtQueryAttributesFile`, `NtQueryDefaultLocale`
/// @note Win32 callers: `kernelbase!GetFileVersionInfoExW`, `kernelbase!GetFileVersionInfoSizeExW`
using TFnLdrResSearchResource = NtStatus(CBNT_NTAPI*)(
    NtHandle* instanceHandle,
    const void* source,
    SizeT length,
    std::uint32_t flags,
    void* outputPointer,
    void* baseAddress,
    void* destination,
    void* outputPointer2);
/// @brief Dynamically resolves `LdrResSearchResource` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrResSearchResource, NativeError> ResolveLdrResSearchResource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrResSearchResource>(s_cache, ModuleNames::NtDll, "LdrResSearchResource");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrResSearchResource(
    NtHandle* instanceHandle,
    const void* source,
    SizeT length,
    std::uint32_t flags,
    void* outputPointer,
    void* baseAddress,
    void* destination,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveLdrResSearchResource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instanceHandle, source, length, flags, outputPointer, baseAddress, destination, outputPointer2);
}

/// @brief Exported ntdll routine `LdrResolveDelayLoadedAPI` (clean-room binary inference, ordinal 170, RVA 0x635E0).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param baseAddress2 [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtManageHotPatch`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
using TFnLdrResolveDelayLoadedAPI = NtStatus(CBNT_NTAPI*)(
    void* baseAddress,
    void* objectPointer,
    ULongPtr parameter,
    ULongPtr parameter2,
    void* objectPointer2,
    void* baseAddress2);
/// @brief Dynamically resolves `LdrResolveDelayLoadedAPI` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrResolveDelayLoadedAPI, NativeError> ResolveLdrResolveDelayLoadedAPI() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrResolveDelayLoadedAPI>(s_cache, ModuleNames::NtDll, "LdrResolveDelayLoadedAPI");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrResolveDelayLoadedAPI(
    void* baseAddress,
    void* objectPointer,
    ULongPtr parameter,
    ULongPtr parameter2,
    void* objectPointer2,
    void* baseAddress2) noexcept
{
    const auto fn = ResolveLdrResolveDelayLoadedAPI();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, objectPointer, parameter, parameter2, objectPointer2, baseAddress2);
}

/// @brief Exported ntdll routine `LdrResolveDelayLoadsFromDll` (clean-room binary inference, ordinal 171, RVA 0x163680).
/// @param baseAddress [in] Source type `PVOID`.
/// @param string2 [in] Source type `PCSTR`.
/// @param string2Length [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateEvent`, `NtManageHotPatch`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetEventEx`
using TFnLdrResolveDelayLoadsFromDll = NtStatus(CBNT_NTAPI*)(void* baseAddress, const char* string2, ULongPtr string2Length);
/// @brief Dynamically resolves `LdrResolveDelayLoadsFromDll` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrResolveDelayLoadsFromDll, NativeError> ResolveLdrResolveDelayLoadsFromDll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrResolveDelayLoadsFromDll>(s_cache, ModuleNames::NtDll, "LdrResolveDelayLoadsFromDll");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrResolveDelayLoadsFromDll(void* baseAddress, const char* string2, ULongPtr string2Length) noexcept
{
    const auto fn = ResolveLdrResolveDelayLoadsFromDll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, string2, string2Length);
}

/// @brief Exported ntdll routine `LdrRscIsTypeExist` (manual-audited, ordinal 172, RVA 0x441C0).
/// @param moduleHandle [in] Source type `HANDLE`.
/// @param resourceType [in] Source type `PCWSTR`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @param existsOut [in] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnLdrRscIsTypeExist = NtStatus(CBNT_NTAPI*)(
    NtHandle moduleHandle,
    const wchar_t* resourceType,
    ULongPtr flags,
    std::uint32_t* existsOut);
/// @brief Dynamically resolves `LdrRscIsTypeExist` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrRscIsTypeExist, NativeError> ResolveLdrRscIsTypeExist() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrRscIsTypeExist>(s_cache, ModuleNames::NtDll, "LdrRscIsTypeExist");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrRscIsTypeExist(
    NtHandle moduleHandle,
    const wchar_t* resourceType,
    ULongPtr flags,
    std::uint32_t* existsOut) noexcept
{
    const auto fn = ResolveLdrRscIsTypeExist();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(moduleHandle, resourceType, flags, existsOut);
}

/// @brief Exported ntdll routine `LdrSetAppCompatDllRedirectionCallback` (manual-audited, ordinal 173, RVA 0x103330).
/// @param flags [in] Source type `ULONG`.
/// @param callback [in,optional] Source type `PVOID`.
/// @param context [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnLdrSetAppCompatDllRedirectionCallback = NtStatus(CBNT_NTAPI*)(std::uint32_t flags, void* callback, void* context);
/// @brief Dynamically resolves `LdrSetAppCompatDllRedirectionCallback` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrSetAppCompatDllRedirectionCallback, NativeError> ResolveLdrSetAppCompatDllRedirectionCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrSetAppCompatDllRedirectionCallback>(s_cache, ModuleNames::NtDll, "LdrSetAppCompatDllRedirectionCallback");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrSetAppCompatDllRedirectionCallback(std::uint32_t flags, void* callback, void* context) noexcept
{
    const auto fn = ResolveLdrSetAppCompatDllRedirectionCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, callback, context);
}

/// @brief Exported ntdll routine `LdrSetDefaultDllDirectories` (clean-room binary inference, ordinal 174, RVA 0x103FC0).
/// @param directoryFlags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!SetDefaultDllDirectories`
using TFnLdrSetDefaultDllDirectories = NtStatus(CBNT_NTAPI*)(std::uint32_t directoryFlags);
/// @brief Dynamically resolves `LdrSetDefaultDllDirectories` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrSetDefaultDllDirectories, NativeError> ResolveLdrSetDefaultDllDirectories() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrSetDefaultDllDirectories>(s_cache, ModuleNames::NtDll, "LdrSetDefaultDllDirectories");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrSetDefaultDllDirectories(std::uint32_t directoryFlags) noexcept
{
    const auto fn = ResolveLdrSetDefaultDllDirectories();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(directoryFlags);
}

/// @brief Exported ntdll routine `LdrSetDllDirectory` (clean-room binary inference, ordinal 175, RVA 0x26910).
/// @param pathName [in] Source type `PCWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`
/// @note Win32 callers: `kernel32!SetDllDirectoryA`, `kernel32!SetDllDirectoryW`
using TFnLdrSetDllDirectory = NtStatus(CBNT_NTAPI*)(const wchar_t* pathName);
/// @brief Dynamically resolves `LdrSetDllDirectory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrSetDllDirectory, NativeError> ResolveLdrSetDllDirectory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrSetDllDirectory>(s_cache, ModuleNames::NtDll, "LdrSetDllDirectory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrSetDllDirectory(const wchar_t* pathName) noexcept
{
    const auto fn = ResolveLdrSetDllDirectory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pathName);
}

/// @brief Exported ntdll routine `LdrSetDllManifestProber` (manual-audited, ordinal 176, RVA 0x103E40).
/// @param manifestProberRoutine [in,optional] Source type `PVOID`.
/// @param createActCtxLanguageW [in,optional] Source type `PVOID`.
/// @param releaseActCtxW [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note SysWOW64 ret 0Ch (12B = 3 params) on 26100 & 26340; stores rcx->LdrpManifestProberRoutine, rdx->LdrpCreateActCtxLanguageW, r8->LdrpReleaseActCtxW.h:1921 declares 1 param.
using TFnLdrSetDllManifestProber = void(CBNT_NTAPI*)(
    void* manifestProberRoutine,
    void* createActCtxLanguageW,
    void* releaseActCtxW);
/// @brief Dynamically resolves `LdrSetDllManifestProber` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrSetDllManifestProber, NativeError> ResolveLdrSetDllManifestProber() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrSetDllManifestProber>(s_cache, ModuleNames::NtDll, "LdrSetDllManifestProber");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrSetDllManifestProber(
    void* manifestProberRoutine,
    void* createActCtxLanguageW,
    void* releaseActCtxW) noexcept
{
    const auto fn = ResolveLdrSetDllManifestProber();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(manifestProberRoutine, createActCtxLanguageW, releaseActCtxW);
    return {};
}

/// @brief Exported ntdll routine `LdrSetImplicitPathOptions` (manual-audited, ordinal 177, RVA 0x162E30).
/// @param dllHandle [in] Source type `PVOID`.
/// @param implicitPathOptions [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note SysWOW64 ret 8 (8B = 2 params) on 26100 & 26340; passes rcx to LdrpFindLoadedDllByHandle and validates edx mask.h:1696 declares 1 param.
using TFnLdrSetImplicitPathOptions = NtStatus(CBNT_NTAPI*)(void* dllHandle, std::uint32_t implicitPathOptions);
/// @brief Dynamically resolves `LdrSetImplicitPathOptions` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrSetImplicitPathOptions, NativeError> ResolveLdrSetImplicitPathOptions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrSetImplicitPathOptions>(s_cache, ModuleNames::NtDll, "LdrSetImplicitPathOptions");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrSetImplicitPathOptions(void* dllHandle, std::uint32_t implicitPathOptions) noexcept
{
    const auto fn = ResolveLdrSetImplicitPathOptions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dllHandle, implicitPathOptions);
}

/// @brief Exported ntdll routine `LdrSetMUICacheType` (clean-room binary inference, ordinal 178, RVA 0x13C010).
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnLdrSetMUICacheType = NtStatus(CBNT_NTAPI*)(std::uint32_t flags);
/// @brief Dynamically resolves `LdrSetMUICacheType` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrSetMUICacheType, NativeError> ResolveLdrSetMUICacheType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrSetMUICacheType>(s_cache, ModuleNames::NtDll, "LdrSetMUICacheType");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrSetMUICacheType(std::uint32_t flags) noexcept
{
    const auto fn = ResolveLdrSetMUICacheType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}

/// @brief Exported ntdll routine `LdrShutdownProcess` (clean-room binary inference, ordinal 179, RVA 0xCAA70).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnLdrShutdownProcess = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `LdrShutdownProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrShutdownProcess, NativeError> ResolveLdrShutdownProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrShutdownProcess>(s_cache, ModuleNames::NtDll, "LdrShutdownProcess");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrShutdownProcess() noexcept
{
    const auto fn = ResolveLdrShutdownProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `LdrShutdownThread` (clean-room binary inference, ordinal 180, RVA 0xC9B20).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnLdrShutdownThread = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `LdrShutdownThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrShutdownThread, NativeError> ResolveLdrShutdownThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrShutdownThread>(s_cache, ModuleNames::NtDll, "LdrShutdownThread");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrShutdownThread() noexcept
{
    const auto fn = ResolveLdrShutdownThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `LdrStandardizeSystemPath` (clean-room binary inference, ordinal 181, RVA 0xFA5F0).
/// @param standardizeSystemPathContext [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnLdrStandardizeSystemPath = void(CBNT_NTAPI*)(ULongPtr standardizeSystemPathContext);
/// @brief Dynamically resolves `LdrStandardizeSystemPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrStandardizeSystemPath, NativeError> ResolveLdrStandardizeSystemPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrStandardizeSystemPath>(s_cache, ModuleNames::NtDll, "LdrStandardizeSystemPath");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrStandardizeSystemPath(ULongPtr standardizeSystemPathContext) noexcept
{
    const auto fn = ResolveLdrStandardizeSystemPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(standardizeSystemPathContext);
    return {};
}

/// @brief Exported ntdll routine `LdrUnloadAlternateResourceModule` (clean-room binary inference, ordinal 183, RVA 0xFAE10).
/// @param libModule [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtUnmapViewOfSection`
/// @note Win32 callers: `kernelbase!FreeLibrary`, `kernelbase!FreeLibraryAndExitThread`
using TFnLdrUnloadAlternateResourceModule = void(CBNT_NTAPI*)(void* libModule);
/// @brief Dynamically resolves `LdrUnloadAlternateResourceModule` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrUnloadAlternateResourceModule, NativeError> ResolveLdrUnloadAlternateResourceModule() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrUnloadAlternateResourceModule>(s_cache, ModuleNames::NtDll, "LdrUnloadAlternateResourceModule");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeLdrUnloadAlternateResourceModule(void* libModule) noexcept
{
    const auto fn = ResolveLdrUnloadAlternateResourceModule();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(libModule);
    return {};
}

/// @brief Exported ntdll routine `LdrUnloadAlternateResourceModuleEx` (clean-room binary inference, ordinal 184, RVA 0x46AB0).
/// @param libModule [in,optional] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtUnmapViewOfSection`
using TFnLdrUnloadAlternateResourceModuleEx = NtStatus(CBNT_NTAPI*)(void* libModule, ULongPtr parameter);
/// @brief Dynamically resolves `LdrUnloadAlternateResourceModuleEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrUnloadAlternateResourceModuleEx, NativeError> ResolveLdrUnloadAlternateResourceModuleEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrUnloadAlternateResourceModuleEx>(s_cache, ModuleNames::NtDll, "LdrUnloadAlternateResourceModuleEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrUnloadAlternateResourceModuleEx(void* libModule, ULongPtr parameter) noexcept
{
    const auto fn = ResolveLdrUnloadAlternateResourceModuleEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(libModule, parameter);
}

/// @brief Exported ntdll routine `LdrUnloadDll` (clean-room binary inference, ordinal 185, RVA 0x7CBB0).
/// @param libModule [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!FreeLibrary`, `kernelbase!FreeLibraryAndExitThread`, `powrprof!PowerRegisterForEffectivePowerModeNotifications`, `powrprof!PowerSettingRegisterNotificationEx`
using TFnLdrUnloadDll = NtStatus(CBNT_NTAPI*)(void* libModule);
/// @brief Dynamically resolves `LdrUnloadDll` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrUnloadDll, NativeError> ResolveLdrUnloadDll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrUnloadDll>(s_cache, ModuleNames::NtDll, "LdrUnloadDll");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrUnloadDll(void* libModule) noexcept
{
    const auto fn = ResolveLdrUnloadDll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(libModule);
}

/// @brief Exported ntdll routine `LdrUnlockLoaderLock` (clean-room binary inference, ordinal 186, RVA 0x7F9B0).
/// @param flags [in] Source type `ULONG`.
/// @param bufferSize [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtTraceEvent`
using TFnLdrUnlockLoaderLock = NtStatus(CBNT_NTAPI*)(std::uint32_t flags, ULongPtr bufferSize);
/// @brief Dynamically resolves `LdrUnlockLoaderLock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrUnlockLoaderLock, NativeError> ResolveLdrUnlockLoaderLock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrUnlockLoaderLock>(s_cache, ModuleNames::NtDll, "LdrUnlockLoaderLock");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrUnlockLoaderLock(std::uint32_t flags, ULongPtr bufferSize) noexcept
{
    const auto fn = ResolveLdrUnlockLoaderLock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, bufferSize);
}

/// @brief Exported ntdll routine `LdrUnregisterDllNotification` (clean-room binary inference, ordinal 187, RVA 0x1093F0).
/// @param dllNotificationHandle [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnLdrUnregisterDllNotification = NtStatus(CBNT_NTAPI*)(ULongPtr dllNotificationHandle);
/// @brief Dynamically resolves `LdrUnregisterDllNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrUnregisterDllNotification, NativeError> ResolveLdrUnregisterDllNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrUnregisterDllNotification>(s_cache, ModuleNames::NtDll, "LdrUnregisterDllNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrUnregisterDllNotification(ULongPtr dllNotificationHandle) noexcept
{
    const auto fn = ResolveLdrUnregisterDllNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dllNotificationHandle);
}

/// @brief Exported ntdll routine `LdrUpdatePackageSearchPath` (clean-room binary inference, ordinal 188, RVA 0xEB360).
/// @param source [in,optional] Source type `const void*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnLdrUpdatePackageSearchPath = NtStatus(CBNT_NTAPI*)(const void* source);
/// @brief Dynamically resolves `LdrUpdatePackageSearchPath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrUpdatePackageSearchPath, NativeError> ResolveLdrUpdatePackageSearchPath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrUpdatePackageSearchPath>(s_cache, ModuleNames::NtDll, "LdrUpdatePackageSearchPath");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrUpdatePackageSearchPath(const void* source) noexcept
{
    const auto fn = ResolveLdrUpdatePackageSearchPath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source);
}

/// @brief Exported ntdll routine `LdrVerifyImageMatchesChecksum` (clean-room binary inference, ordinal 189, RVA 0x162EA0).
/// @param file [in] Source type `HANDLE`.
/// @param inputBuffer [in,optional] Source type `const ULONG*`.
/// @param inputBufferLength [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtMakeTemporaryObject`, `NtMapViewOfSection`, `NtQueryInformationFile`, `NtUnmapViewOfSection`
using TFnLdrVerifyImageMatchesChecksum = NtStatus(CBNT_NTAPI*)(
    NtHandle file,
    const std::uint32_t* inputBuffer,
    ULongPtr inputBufferLength,
    void* outputPointer);
/// @brief Dynamically resolves `LdrVerifyImageMatchesChecksum` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrVerifyImageMatchesChecksum, NativeError> ResolveLdrVerifyImageMatchesChecksum() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrVerifyImageMatchesChecksum>(s_cache, ModuleNames::NtDll, "LdrVerifyImageMatchesChecksum");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrVerifyImageMatchesChecksum(
    NtHandle file,
    const std::uint32_t* inputBuffer,
    ULongPtr inputBufferLength,
    void* outputPointer) noexcept
{
    const auto fn = ResolveLdrVerifyImageMatchesChecksum();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, inputBuffer, inputBufferLength, outputPointer);
}

/// @brief Exported ntdll routine `LdrVerifyImageMatchesChecksumEx` (clean-room binary inference, ordinal 190, RVA 0x1084C0).
/// @param fileHandle [in,optional] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const ULONG*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtMakeTemporaryObject`, `NtMapViewOfSection`, `NtQueryInformationFile`, `NtUnmapViewOfSection`
using TFnLdrVerifyImageMatchesChecksumEx = NtStatus(CBNT_NTAPI*)(NtHandle fileHandle, const std::uint32_t* inputBuffer);
/// @brief Dynamically resolves `LdrVerifyImageMatchesChecksumEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrVerifyImageMatchesChecksumEx, NativeError> ResolveLdrVerifyImageMatchesChecksumEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrVerifyImageMatchesChecksumEx>(s_cache, ModuleNames::NtDll, "LdrVerifyImageMatchesChecksumEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrVerifyImageMatchesChecksumEx(NtHandle fileHandle, const std::uint32_t* inputBuffer) noexcept
{
    const auto fn = ResolveLdrVerifyImageMatchesChecksumEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fileHandle, inputBuffer);
}

/// @brief Exported ntdll routine `LdrpResGetMappingSize` (clean-room binary inference, ordinal 191, RVA 0x10160).
/// @param moduleValue [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtQueryDebugFilterState`, `NtQueryVirtualMemory`, `NtRaiseException`
using TFnLdrpResGetMappingSize = NtStatus(CBNT_NTAPI*)(
    void* moduleValue,
    void* outputPointer,
    std::uint32_t flags,
    ULongPtr enabled);
/// @brief Dynamically resolves `LdrpResGetMappingSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrpResGetMappingSize, NativeError> ResolveLdrpResGetMappingSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrpResGetMappingSize>(s_cache, ModuleNames::NtDll, "LdrpResGetMappingSize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrpResGetMappingSize(
    void* moduleValue,
    void* outputPointer,
    std::uint32_t flags,
    ULongPtr enabled) noexcept
{
    const auto fn = ResolveLdrpResGetMappingSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(moduleValue, outputPointer, flags, enabled);
}

/// @brief Exported ntdll routine `LdrpResGetResourceDirectory` (clean-room binary inference, ordinal 192, RVA 0xDC210).
/// @param baseAddress [in] Source type `PVOID`.
/// @param size [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
using TFnLdrpResGetResourceDirectory = NtStatus(CBNT_NTAPI*)(
    void* baseAddress,
    ULongPtr size,
    std::uint32_t flags,
    void* outputPointer,
    void* outputPointer2);
/// @brief Dynamically resolves `LdrpResGetResourceDirectory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnLdrpResGetResourceDirectory, NativeError> ResolveLdrpResGetResourceDirectory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnLdrpResGetResourceDirectory>(s_cache, ModuleNames::NtDll, "LdrpResGetResourceDirectory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeLdrpResGetResourceDirectory(
    void* baseAddress,
    ULongPtr size,
    std::uint32_t flags,
    void* outputPointer,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveLdrpResGetResourceDirectory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, size, flags, outputPointer, outputPointer2);
}

} // namespace CbNt::Native
