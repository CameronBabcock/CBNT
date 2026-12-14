#pragma once

/// @file NtDbg.h
/// @brief ntdll debugger support (Dbg*/Ki*) breakpoint, print, and user-mode dispatcher exports.
/// @note Contains 25 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Exported ntdll routine `DbgBreakPoint` (clean-room binary inference, ordinal 44, RVA 0x126AE0).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnDbgBreakPoint = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `DbgBreakPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgBreakPoint, NativeError> ResolveDbgBreakPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgBreakPoint>(s_cache, ModuleNames::NtDll, "DbgBreakPoint");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeDbgBreakPoint() noexcept
{
    const auto fn = ResolveDbgBreakPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `DbgPrint` (manual-audited, ordinal 45, RVA 0xA0E0).
/// @param format [in] Source type `PCSTR`.
/// @return `std::uint32_t`.
/// @note Formats a debug message from the supplied format string and trailing arguments. The observed implementation uses the default component and information level. Both x86 images use caller cleanup for the variable argument list.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`, `kernelbase!CreateRemoteThreadEx`, `kernelbase!QueueUserAPC`, `kernelbase!QueueUserAPC2`, `kernelbase!UnhandledExceptionFilter`, `ntdll!RtlNtStatusToDosError`
using TFnDbgPrint = std::uint32_t(__cdecl*)(const char* format, ...);
/// @brief Dynamically resolves `DbgPrint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgPrint, NativeError> ResolveDbgPrint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgPrint>(s_cache, ModuleNames::NtDll, "DbgPrint");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeDbgPrint(
    const char* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = ResolveDbgPrint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(format, arguments...);
}

/// @brief Exported ntdll routine `DbgPrintEx` (manual-audited, ordinal 46, RVA 0x43D50).
/// @param componentId [in] Source type `ULONG`.
/// @param level [in] Source type `ULONG`.
/// @param format [in] Source type `PCSTR`.
/// @return `std::uint32_t`.
/// @note Submits a formatted diagnostic to the selected component and importance filter. The format determines the number and types of trailing arguments. Both x86 images use caller cleanup for the variable argument list.
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`
/// @note Win32 callers: `kernel32!CreateActCtxA`, `kernelbase!ReadFileEx`
using TFnDbgPrintEx = std::uint32_t(__cdecl*)(std::uint32_t componentId, std::uint32_t level, const char* format, ...);
/// @brief Dynamically resolves `DbgPrintEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgPrintEx, NativeError> ResolveDbgPrintEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgPrintEx>(s_cache, ModuleNames::NtDll, "DbgPrintEx");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeDbgPrintEx(
    std::uint32_t componentId,
    std::uint32_t level,
    const char* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = ResolveDbgPrintEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(componentId, level, format, arguments...);
}

/// @brief Exported ntdll routine `DbgPrintReturnControlC` (manual-audited, ordinal 47, RVA 0x13BC30).
/// @param format [in] Source type `PCSTR`.
/// @return `std::uint32_t`.
/// @note Passes a narrow format string and trailing arguments to the internal debug output routine using component 101 and level zero on this build. Its control flag differs from DbgPrintEx. Both x86 images use caller cleanup for the variable argument list.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
using TFnDbgPrintReturnControlC = std::uint32_t(__cdecl*)(const char* format, ...);
/// @brief Dynamically resolves `DbgPrintReturnControlC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgPrintReturnControlC, NativeError> ResolveDbgPrintReturnControlC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgPrintReturnControlC>(s_cache, ModuleNames::NtDll, "DbgPrintReturnControlC");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeDbgPrintReturnControlC(
    const char* format,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    const auto fn = ResolveDbgPrintReturnControlC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(format, arguments...);
}

/// @brief Exported ntdll routine `DbgPrompt` (clean-room binary inference, ordinal 48, RVA 0x13BC80).
/// @param promptContext [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnDbgPrompt = void(CBNT_NTAPI*)(ULongPtr promptContext, ULongPtr unusedArg2, ULongPtr unusedArg3);
/// @brief Dynamically resolves `DbgPrompt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgPrompt, NativeError> ResolveDbgPrompt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgPrompt>(s_cache, ModuleNames::NtDll, "DbgPrompt");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeDbgPrompt(ULongPtr promptContext, ULongPtr unusedArg2, ULongPtr unusedArg3) noexcept
{
    const auto fn = ResolveDbgPrompt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(promptContext, unusedArg2, unusedArg3);
    return {};
}

/// @brief Exported ntdll routine `DbgQueryDebugFilterState` (clean-room binary inference, ordinal 49, RVA 0x13BCD0).
/// @param debugFilterStateContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQueryDebugFilterState`
using TFnDbgQueryDebugFilterState = void(CBNT_NTAPI*)(ULongPtr debugFilterStateContext, ULongPtr parameter);
/// @brief Dynamically resolves `DbgQueryDebugFilterState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgQueryDebugFilterState, NativeError> ResolveDbgQueryDebugFilterState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgQueryDebugFilterState>(s_cache, ModuleNames::NtDll, "DbgQueryDebugFilterState");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeDbgQueryDebugFilterState(ULongPtr debugFilterStateContext, ULongPtr parameter) noexcept
{
    const auto fn = ResolveDbgQueryDebugFilterState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(debugFilterStateContext, parameter);
    return {};
}

/// @brief Exported ntdll routine `DbgSetDebugFilterState` (clean-room binary inference, ordinal 50, RVA 0x13BCE0).
/// @param debugFilterStateContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtSetDebugFilterState`
using TFnDbgSetDebugFilterState = void(CBNT_NTAPI*)(
    ULongPtr debugFilterStateContext,
    ULongPtr parameter,
    ULongPtr parameter2);
/// @brief Dynamically resolves `DbgSetDebugFilterState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgSetDebugFilterState, NativeError> ResolveDbgSetDebugFilterState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgSetDebugFilterState>(s_cache, ModuleNames::NtDll, "DbgSetDebugFilterState");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeDbgSetDebugFilterState(
    ULongPtr debugFilterStateContext,
    ULongPtr parameter,
    ULongPtr parameter2) noexcept
{
    const auto fn = ResolveDbgSetDebugFilterState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(debugFilterStateContext, parameter, parameter2);
    return {};
}

/// @brief Exported ntdll routine `DbgUiConnectToDbg` (clean-room binary inference, ordinal 51, RVA 0x113A80).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Kernel path: `NtCreateDebugObject`
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`, `kernelbase!DebugActiveProcess`
using TFnDbgUiConnectToDbg = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `DbgUiConnectToDbg` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgUiConnectToDbg, NativeError> ResolveDbgUiConnectToDbg() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgUiConnectToDbg>(s_cache, ModuleNames::NtDll, "DbgUiConnectToDbg");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeDbgUiConnectToDbg() noexcept
{
    const auto fn = ResolveDbgUiConnectToDbg();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `DbgUiContinue` (manual-audited, ordinal 52, RVA 0x1082E0).
/// @param clientId [in] Source type `PCLIENT_ID`.
/// @param continueStatus [in] Source type `NTSTATUS`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtDebugContinue`
/// @note Win32 callers: `kernelbase!ContinueDebugEvent`
using TFnDbgUiContinue = NtStatus(CBNT_NTAPI*)(ClientId* clientId, NtStatus continueStatus);
/// @brief Dynamically resolves `DbgUiContinue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgUiContinue, NativeError> ResolveDbgUiContinue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgUiContinue>(s_cache, ModuleNames::NtDll, "DbgUiContinue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeDbgUiContinue(ClientId* clientId, NtStatus continueStatus) noexcept
{
    const auto fn = ResolveDbgUiContinue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clientId, continueStatus);
}

/// @brief Exported ntdll routine `DbgUiConvertStateChangeStructure` (clean-room binary inference, ordinal 53, RVA 0x10A9D0).
/// @param stateChangeStructureContext [in] Source type `ULONG_PTR`.
/// @param debugEvent [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationThread`
using TFnDbgUiConvertStateChangeStructure = void(CBNT_NTAPI*)(ULongPtr stateChangeStructureContext, void* debugEvent);
/// @brief Dynamically resolves `DbgUiConvertStateChangeStructure` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgUiConvertStateChangeStructure, NativeError> ResolveDbgUiConvertStateChangeStructure() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgUiConvertStateChangeStructure>(s_cache, ModuleNames::NtDll, "DbgUiConvertStateChangeStructure");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeDbgUiConvertStateChangeStructure(ULongPtr stateChangeStructureContext, void* debugEvent) noexcept
{
    const auto fn = ResolveDbgUiConvertStateChangeStructure();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(stateChangeStructureContext, debugEvent);
    return {};
}

/// @brief Exported ntdll routine `DbgUiConvertStateChangeStructureEx` (clean-room binary inference, ordinal 54, RVA 0x113530).
/// @param stateChangeStructureContext [in] Source type `ULONG_PTR`.
/// @param debugEvent [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationThread`
using TFnDbgUiConvertStateChangeStructureEx = void(CBNT_NTAPI*)(ULongPtr stateChangeStructureContext, void* debugEvent);
/// @brief Dynamically resolves `DbgUiConvertStateChangeStructureEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgUiConvertStateChangeStructureEx, NativeError> ResolveDbgUiConvertStateChangeStructureEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgUiConvertStateChangeStructureEx>(s_cache, ModuleNames::NtDll, "DbgUiConvertStateChangeStructureEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeDbgUiConvertStateChangeStructureEx(ULongPtr stateChangeStructureContext, void* debugEvent) noexcept
{
    const auto fn = ResolveDbgUiConvertStateChangeStructureEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(stateChangeStructureContext, debugEvent);
    return {};
}

/// @brief Exported ntdll routine `DbgUiDebugActiveProcess` (clean-room binary inference, ordinal 55, RVA 0x138E10).
/// @param processHandle [in] Source type `HANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateThreadEx`, `NtDebugActiveProcess`, `NtQueryInformationProcess`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtRemoveProcessDebug`
/// @note Win32 callers: `kernelbase!DebugActiveProcess`
using TFnDbgUiDebugActiveProcess = NtStatus(CBNT_NTAPI*)(NtHandle processHandle);
/// @brief Dynamically resolves `DbgUiDebugActiveProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgUiDebugActiveProcess, NativeError> ResolveDbgUiDebugActiveProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgUiDebugActiveProcess>(s_cache, ModuleNames::NtDll, "DbgUiDebugActiveProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeDbgUiDebugActiveProcess(NtHandle processHandle) noexcept
{
    const auto fn = ResolveDbgUiDebugActiveProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle);
}

/// @brief Exported ntdll routine `DbgUiGetThreadDebugObject` (clean-room binary inference, ordinal 56, RVA 0x138E70).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!DebugSetProcessKillOnExit`, `kernelbase!CreateProcessInternalW`
using TFnDbgUiGetThreadDebugObject = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `DbgUiGetThreadDebugObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgUiGetThreadDebugObject, NativeError> ResolveDbgUiGetThreadDebugObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgUiGetThreadDebugObject>(s_cache, ModuleNames::NtDll, "DbgUiGetThreadDebugObject");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeDbgUiGetThreadDebugObject() noexcept
{
    const auto fn = ResolveDbgUiGetThreadDebugObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `DbgUiIssueRemoteBreakin` (clean-room binary inference, ordinal 57, RVA 0x138E90).
/// @param processHandle [in] Source type `HANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateThreadEx`, `NtQueryInformationProcess`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`
/// @note Win32 callers: `kernel32!DebugBreakProcess`
using TFnDbgUiIssueRemoteBreakin = NtStatus(CBNT_NTAPI*)(NtHandle processHandle);
/// @brief Dynamically resolves `DbgUiIssueRemoteBreakin` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgUiIssueRemoteBreakin, NativeError> ResolveDbgUiIssueRemoteBreakin() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgUiIssueRemoteBreakin>(s_cache, ModuleNames::NtDll, "DbgUiIssueRemoteBreakin");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeDbgUiIssueRemoteBreakin(NtHandle processHandle) noexcept
{
    const auto fn = ResolveDbgUiIssueRemoteBreakin();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle);
}

/// @brief Exported ntdll routine `DbgUiRemoteBreakin` (clean-room binary inference, ordinal 58, RVA 0x138FE0).
/// @param remoteBreakinContext [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnDbgUiRemoteBreakin = void(CBNT_NTAPI*)(ULongPtr remoteBreakinContext);
/// @brief Dynamically resolves `DbgUiRemoteBreakin` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgUiRemoteBreakin, NativeError> ResolveDbgUiRemoteBreakin() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgUiRemoteBreakin>(s_cache, ModuleNames::NtDll, "DbgUiRemoteBreakin");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeDbgUiRemoteBreakin(ULongPtr remoteBreakinContext) noexcept
{
    const auto fn = ResolveDbgUiRemoteBreakin();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(remoteBreakinContext);
    return {};
}

/// @brief Exported ntdll routine `DbgUiSetThreadDebugObject` (clean-room binary inference, ordinal 59, RVA 0x139040).
/// @param threadDebugObject [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnDbgUiSetThreadDebugObject = void(CBNT_NTAPI*)(ULongPtr threadDebugObject);
/// @brief Dynamically resolves `DbgUiSetThreadDebugObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgUiSetThreadDebugObject, NativeError> ResolveDbgUiSetThreadDebugObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgUiSetThreadDebugObject>(s_cache, ModuleNames::NtDll, "DbgUiSetThreadDebugObject");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeDbgUiSetThreadDebugObject(ULongPtr threadDebugObject) noexcept
{
    const auto fn = ResolveDbgUiSetThreadDebugObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(threadDebugObject);
    return {};
}

/// @brief Exported ntdll routine `DbgUiStopDebugging` (clean-room binary inference, ordinal 60, RVA 0x139060).
/// @param debugObjectHandle [in] Source type `HANDLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtRemoveProcessDebug`
/// @note Win32 callers: `kernelbase!DebugActiveProcessStop`
using TFnDbgUiStopDebugging = void(CBNT_NTAPI*)(NtHandle debugObjectHandle);
/// @brief Dynamically resolves `DbgUiStopDebugging` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgUiStopDebugging, NativeError> ResolveDbgUiStopDebugging() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgUiStopDebugging>(s_cache, ModuleNames::NtDll, "DbgUiStopDebugging");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeDbgUiStopDebugging(NtHandle debugObjectHandle) noexcept
{
    const auto fn = ResolveDbgUiStopDebugging();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(debugObjectHandle);
    return {};
}

/// @brief Exported ntdll routine `DbgUiWaitStateChange` (manual-audited, ordinal 61, RVA 0x1065B0).
/// @param stateChange [out] Source type `PVOID`.
/// @param timeout [in] Source type `PLARGE_INTEGER`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtWaitForDebugEvent`
using TFnDbgUiWaitStateChange = NtStatus(CBNT_NTAPI*)(void* stateChange, LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `DbgUiWaitStateChange` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgUiWaitStateChange, NativeError> ResolveDbgUiWaitStateChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgUiWaitStateChange>(s_cache, ModuleNames::NtDll, "DbgUiWaitStateChange");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeDbgUiWaitStateChange(void* stateChange, LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveDbgUiWaitStateChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(stateChange, timeout);
}

/// @brief Exported ntdll routine `DbgUserBreakPoint` (clean-room binary inference, ordinal 62, RVA 0x126AF0).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnDbgUserBreakPoint = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `DbgUserBreakPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnDbgUserBreakPoint, NativeError> ResolveDbgUserBreakPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnDbgUserBreakPoint>(s_cache, ModuleNames::NtDll, "DbgUserBreakPoint");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeDbgUserBreakPoint() noexcept
{
    const auto fn = ResolveDbgUserBreakPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `KiRaiseUserExceptionDispatcher` (clean-room binary inference, ordinal 106, RVA 0x16A510).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnKiRaiseUserExceptionDispatcher = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `KiRaiseUserExceptionDispatcher` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnKiRaiseUserExceptionDispatcher, NativeError> ResolveKiRaiseUserExceptionDispatcher() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnKiRaiseUserExceptionDispatcher>(s_cache, ModuleNames::NtDll, "KiRaiseUserExceptionDispatcher");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeKiRaiseUserExceptionDispatcher() noexcept
{
    const auto fn = ResolveKiRaiseUserExceptionDispatcher();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `KiUserApcDispatcher` (manual-audited, ordinal 107, RVA 0x16A330).
/// @param normalRoutine [in] Source type `PVOID`.
/// @param normalContext [in,optional] Source type `PVOID`.
/// @param systemArgument1 [in,optional] Source type `PVOID`.
/// @param systemArgument2 [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Verified against wntdll.pdb S_PUB32 `_KiUserApcDispatcher@16` (4-arg kernel-to-user APC trampoline).
/// @note Kernel path: `NtContinueEx`
using TFnKiUserApcDispatcher = void(CBNT_NTAPI*)(
    void* normalRoutine,
    void* normalContext,
    void* systemArgument1,
    void* systemArgument2);
/// @brief Dynamically resolves `KiUserApcDispatcher` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnKiUserApcDispatcher, NativeError> ResolveKiUserApcDispatcher() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnKiUserApcDispatcher>(s_cache, ModuleNames::NtDll, "KiUserApcDispatcher");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeKiUserApcDispatcher(
    void* normalRoutine,
    void* normalContext,
    void* systemArgument1,
    void* systemArgument2) noexcept
{
    const auto fn = ResolveKiUserApcDispatcher();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(normalRoutine, normalContext, systemArgument1, systemArgument2);
    return {};
}

/// @brief Exported ntdll routine `KiUserCallbackDispatcher` (clean-room binary inference, ordinal 108, RVA 0x16A450).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @param unusedParam2 [in] Source type `ULONG_PTR`.
/// @param unusedParam3 [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtCallbackReturn`
using TFnKiUserCallbackDispatcher = void(CBNT_NTAPI*)(ULongPtr unusedParam1, ULongPtr unusedParam2, ULongPtr unusedParam3);
/// @brief Dynamically resolves `KiUserCallbackDispatcher` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnKiUserCallbackDispatcher, NativeError> ResolveKiUserCallbackDispatcher() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnKiUserCallbackDispatcher>(s_cache, ModuleNames::NtDll, "KiUserCallbackDispatcher");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeKiUserCallbackDispatcher(ULongPtr unusedParam1, ULongPtr unusedParam2, ULongPtr unusedParam3) noexcept
{
    const auto fn = ResolveKiUserCallbackDispatcher();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unusedParam1, unusedParam2, unusedParam3);
    return {};
}

/// @brief Exported ntdll routine `KiUserExceptionDispatcher` (clean-room binary inference, ordinal 109, RVA 0x16A4A0).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @param unusedParam2 [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtRaiseException`
using TFnKiUserExceptionDispatcher = void(CBNT_NTAPI*)(ULongPtr unusedParam1, ULongPtr unusedParam2);
/// @brief Dynamically resolves `KiUserExceptionDispatcher` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnKiUserExceptionDispatcher, NativeError> ResolveKiUserExceptionDispatcher() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnKiUserExceptionDispatcher>(s_cache, ModuleNames::NtDll, "KiUserExceptionDispatcher");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeKiUserExceptionDispatcher(ULongPtr unusedParam1, ULongPtr unusedParam2) noexcept
{
    const auto fn = ResolveKiUserExceptionDispatcher();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unusedParam1, unusedParam2);
    return {};
}

/// @brief Exported ntdll routine `vDbgPrintEx` (manual-audited, ordinal 2504, RVA 0x13BCF0).
/// @param componentId [in] Source type `ULONG`.
/// @param level [in] Source type `ULONG`.
/// @param format [in] Source type `PCSTR`.
/// @param argList [in] Source type `va_list`.
/// @return `std::uint32_t`.
/// @note Filters a debug message by component and importance and formats its text from an initialized variable argument list. Both x86 images have a 16-byte argument area.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
using TFnvDbgPrintEx = std::uint32_t(CBNT_NTAPI*)(
    std::uint32_t componentId,
    std::uint32_t level,
    const char* format,
    std::va_list argList);
/// @brief Dynamically resolves `vDbgPrintEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnvDbgPrintEx, NativeError> ResolvevDbgPrintEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnvDbgPrintEx>(s_cache, ModuleNames::NtDll, "vDbgPrintEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokevDbgPrintEx(
    std::uint32_t componentId,
    std::uint32_t level,
    const char* format,
    std::va_list argList) noexcept
{
    const auto fn = ResolvevDbgPrintEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(componentId, level, format, argList);
}

/// @brief Exported ntdll routine `vDbgPrintExWithPrefix` (manual-audited, ordinal 2505, RVA 0x13BD20).
/// @param prefix [in] Source type `PCSTR`.
/// @param componentId [in] Source type `ULONG`.
/// @param level [in] Source type `ULONG`.
/// @param format [in] Source type `PCSTR`.
/// @param argList [in] Source type `va_list`.
/// @return `std::uint32_t`.
/// @note Combines a caller-provided prefix with a formatted debug message. The component and importance determine whether the output is enabled. Both x86 images have a 20-byte argument area.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
using TFnvDbgPrintExWithPrefix = std::uint32_t(CBNT_NTAPI*)(
    const char* prefix,
    std::uint32_t componentId,
    std::uint32_t level,
    const char* format,
    std::va_list argList);
/// @brief Dynamically resolves `vDbgPrintExWithPrefix` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnvDbgPrintExWithPrefix, NativeError> ResolvevDbgPrintExWithPrefix() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnvDbgPrintExWithPrefix>(s_cache, ModuleNames::NtDll, "vDbgPrintExWithPrefix");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokevDbgPrintExWithPrefix(
    const char* prefix,
    std::uint32_t componentId,
    std::uint32_t level,
    const char* format,
    std::va_list argList) noexcept
{
    const auto fn = ResolvevDbgPrintExWithPrefix();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(prefix, componentId, level, format, argList);
}

} // namespace CbNt::Native
