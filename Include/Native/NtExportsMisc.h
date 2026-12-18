#pragma once

/// @file NtExportsMisc.h
/// @brief ntdll miscellaneous exports, Ordinal_8 (RtlDispatchAPC), and 9 PE data exports.
/// @note Contains 26 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Exported ntdll routine `ExpInterlockedPopEntrySListEnd` (clean-room binary inference, ordinal 103, RVA 0x16A1D0).
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @warning Non-C-ABI assembly entry point / marker: `Invoke*` is intentionally omitted; use `Resolve*()` or `Resolve*Address()`.
using TFnExpInterlockedPopEntrySListEnd = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `ExpInterlockedPopEntrySListEnd` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnExpInterlockedPopEntrySListEnd, NativeError> ResolveExpInterlockedPopEntrySListEnd() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnExpInterlockedPopEntrySListEnd>(s_cache, ModuleNames::NtDll, "ExpInterlockedPopEntrySListEnd");
}
/// @brief Dynamically resolves raw address of non-C-ABI symbol `ExpInterlockedPopEntrySListEnd`.
[[nodiscard]] inline std::expected<void*, NativeError> ResolveExpInterlockedPopEntrySListEndAddress() noexcept
{
    return ResolveDataExport<void*>(ModuleNames::NtDll, "ExpInterlockedPopEntrySListEnd");
}

/// @brief Exported ntdll routine `ExpInterlockedPopEntrySListFault` (clean-room binary inference, ordinal 104, RVA 0x16A1C7).
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @warning Non-C-ABI assembly entry point / marker: `Invoke*` is intentionally omitted; use `Resolve*()` or `Resolve*Address()`.
using TFnExpInterlockedPopEntrySListFault = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `ExpInterlockedPopEntrySListFault` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnExpInterlockedPopEntrySListFault, NativeError> ResolveExpInterlockedPopEntrySListFault() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnExpInterlockedPopEntrySListFault>(s_cache, ModuleNames::NtDll, "ExpInterlockedPopEntrySListFault");
}
/// @brief Dynamically resolves raw address of non-C-ABI symbol `ExpInterlockedPopEntrySListFault`.
[[nodiscard]] inline std::expected<void*, NativeError> ResolveExpInterlockedPopEntrySListFaultAddress() noexcept
{
    return ResolveDataExport<void*>(ModuleNames::NtDll, "ExpInterlockedPopEntrySListFault");
}

/// @brief Exported ntdll routine `ExpInterlockedPopEntrySListResume` (clean-room binary inference, ordinal 105, RVA 0x16A1B7).
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @warning Non-C-ABI assembly entry point / marker: `Invoke*` is intentionally omitted; use `Resolve*()` or `Resolve*Address()`.
using TFnExpInterlockedPopEntrySListResume = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `ExpInterlockedPopEntrySListResume` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnExpInterlockedPopEntrySListResume, NativeError> ResolveExpInterlockedPopEntrySListResume() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnExpInterlockedPopEntrySListResume>(s_cache, ModuleNames::NtDll, "ExpInterlockedPopEntrySListResume");
}
/// @brief Dynamically resolves raw address of non-C-ABI symbol `ExpInterlockedPopEntrySListResume`.
[[nodiscard]] inline std::expected<void*, NativeError> ResolveExpInterlockedPopEntrySListResumeAddress() noexcept
{
    return ResolveDataExport<void*>(ModuleNames::NtDll, "ExpInterlockedPopEntrySListResume");
}

/// @brief Data export `ntdll!KiUserInvertedFunctionTable` (ordinal 110, section `.mrdata`, RVA 0x1EC430).
/// @note Read-only / MRDATA inverted runtime function table used for x64 exception unwinding (RTL_INVERTED_FUNCTION_TABLE; ntdll.pdb symbol: LdrpInvertedFunctionTables).
[[nodiscard]] inline std::expected<const void*, NativeError> ResolveKiUserInvertedFunctionTable() noexcept
{
    return ResolveDataExport<const void*>(ModuleNames::NtDll, "KiUserInvertedFunctionTable");
}

/// @brief Data export `ntdll!LdrSystemDllInitBlock` (ordinal 182, section `.mrdata`, RVA 0x1EF450).
/// @note Kernel-populated PS_SYSTEM_DLL_INIT_BLOCK containing ntdll/kernel32 initialization descriptors and mitigation flags (sizeof = 0x128).
[[nodiscard]] inline std::expected<const void*, NativeError> ResolveLdrSystemDllInitBlock() noexcept
{
    return ResolveDataExport<const void*>(ModuleNames::NtDll, "LdrSystemDllInitBlock");
}

/// @brief Exported ntdll routine `MicrosoftTelemetryAssertTriggeredUM` (manual-audited, ordinal 199, RVA 0x105620).
/// @param assertArgs [in] Source type `PVOID`.
/// @return `void`.
/// @note SysWOW64 ret 4 (1 pointer arg).
/// @note Kernel path: `NtClose`, `NtDelayExecution`, `NtTraceControl`
using TFnMicrosoftTelemetryAssertTriggeredUM = void(CBNT_NTAPI*)(void* assertArgs);
/// @brief Dynamically resolves `MicrosoftTelemetryAssertTriggeredUM` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnMicrosoftTelemetryAssertTriggeredUM, NativeError> ResolveMicrosoftTelemetryAssertTriggeredUM() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnMicrosoftTelemetryAssertTriggeredUM>(s_cache, ModuleNames::NtDll, "MicrosoftTelemetryAssertTriggeredUM");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeMicrosoftTelemetryAssertTriggeredUM(void* assertArgs) noexcept
{
    const auto fn = ResolveMicrosoftTelemetryAssertTriggeredUM();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(assertArgs);
    return {};
}

/// @brief Data export `ntdll!NlsAnsiCodePage` (ordinal 200, section `.data`, RVA 0x1D2048).
/// @note Active system ANSI code page identifier (USHORT, e.g., 1252 or 65001).
[[nodiscard]] inline std::expected<const std::uint16_t*, NativeError> ResolveNlsAnsiCodePage() noexcept
{
    return ResolveDataExport<const std::uint16_t*>(ModuleNames::NtDll, "NlsAnsiCodePage");
}

/// @brief Data export `ntdll!NlsMbCodePageTag` (ordinal 201, section `.data`, RVA 0x1D3650).
/// @note Non-zero (BOOLEAN) when the active ANSI code page is a multi-byte character set (MBCS).
[[nodiscard]] inline std::expected<const std::uint8_t*, NativeError> ResolveNlsMbCodePageTag() noexcept
{
    return ResolveDataExport<const std::uint8_t*>(ModuleNames::NtDll, "NlsMbCodePageTag");
}

/// @brief Data export `ntdll!NlsMbOemCodePageTag` (ordinal 202, section `.data`, RVA 0x1D3448).
/// @note Non-zero (BOOLEAN) when the active OEM code page is a multi-byte character set (MBCS).
[[nodiscard]] inline std::expected<const std::uint8_t*, NativeError> ResolveNlsMbOemCodePageTag() noexcept
{
    return ResolveDataExport<const std::uint8_t*>(ModuleNames::NtDll, "NlsMbOemCodePageTag");
}

/// @brief Exported ntdll routine `NtGetTickCount` (manual-audited, ordinal 395, RVA 0x16A150).
/// @return `std::uint32_t`.
/// @note User-mode jump thunk (`jmp RtlGetTickCount`, RVA 0x16A150) reading KUSER_SHARED_DATA.TickCountQuad without a syscall transition.
using TFnNtGetTickCount = std::uint32_t(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGetTickCount` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGetTickCount, NativeError> ResolveNtGetTickCount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGetTickCount>(s_cache, ModuleNames::NtDll, "NtGetTickCount");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtGetTickCount() noexcept
{
    const auto fn = ResolveNtGetTickCount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `NtdllDefWindowProc_A` (manual-audited, ordinal 694, RVA 0x1660D0).
/// @param hwnd [in] Source type `HWND`.
/// @param msg [in] Source type `ULONG`.
/// @param wParam [in] Source type `WPARAM`.
/// @param lParam [in] Source type `LPARAM`.
/// @return `LongPtr`.
/// @note ntdll forward target for ANSI DefWindowProcW/A registration.
using TFnNtdllDefWindowProc_A = LongPtr(CBNT_NTAPI*)(HWND hwnd, std::uint32_t msg, ULongPtr wParam, LongPtr lParam);
/// @brief Dynamically resolves `NtdllDefWindowProc_A` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtdllDefWindowProc_A, NativeError> ResolveNtdllDefWindowProc_A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtdllDefWindowProc_A>(s_cache, ModuleNames::NtDll, "NtdllDefWindowProc_A");
}
[[nodiscard]] inline std::expected<LongPtr, NativeError> InvokeNtdllDefWindowProc_A(HWND hwnd, std::uint32_t msg, ULongPtr wParam, LongPtr lParam) noexcept
{
    const auto fn = ResolveNtdllDefWindowProc_A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, msg, wParam, lParam);
}

/// @brief Exported ntdll routine `NtdllDefWindowProc_W` (manual-audited, ordinal 695, RVA 0x1660E0).
/// @param hwnd [in] Source type `HWND`.
/// @param msg [in] Source type `ULONG`.
/// @param wParam [in] Source type `WPARAM`.
/// @param lParam [in] Source type `LPARAM`.
/// @return `LongPtr`.
/// @note ntdll forward target for Unicode DefWindowProcW registration.
using TFnNtdllDefWindowProc_W = LongPtr(CBNT_NTAPI*)(HWND hwnd, std::uint32_t msg, ULongPtr wParam, LongPtr lParam);
/// @brief Dynamically resolves `NtdllDefWindowProc_W` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtdllDefWindowProc_W, NativeError> ResolveNtdllDefWindowProc_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtdllDefWindowProc_W>(s_cache, ModuleNames::NtDll, "NtdllDefWindowProc_W");
}
[[nodiscard]] inline std::expected<LongPtr, NativeError> InvokeNtdllDefWindowProc_W(HWND hwnd, std::uint32_t msg, ULongPtr wParam, LongPtr lParam) noexcept
{
    const auto fn = ResolveNtdllDefWindowProc_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, msg, wParam, lParam);
}

/// @brief Exported ntdll routine `NtdllDialogWndProc_A` (manual-audited, ordinal 696, RVA 0x166190).
/// @param hwnd [in] Source type `HWND`.
/// @param msg [in] Source type `ULONG`.
/// @param wParam [in] Source type `WPARAM`.
/// @param lParam [in] Source type `LPARAM`.
/// @return `LongPtr`.
/// @note ntdll forward target for ANSI dialog window procedure.
using TFnNtdllDialogWndProc_A = LongPtr(CBNT_NTAPI*)(HWND hwnd, std::uint32_t msg, ULongPtr wParam, LongPtr lParam);
/// @brief Dynamically resolves `NtdllDialogWndProc_A` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtdllDialogWndProc_A, NativeError> ResolveNtdllDialogWndProc_A() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtdllDialogWndProc_A>(s_cache, ModuleNames::NtDll, "NtdllDialogWndProc_A");
}
[[nodiscard]] inline std::expected<LongPtr, NativeError> InvokeNtdllDialogWndProc_A(HWND hwnd, std::uint32_t msg, ULongPtr wParam, LongPtr lParam) noexcept
{
    const auto fn = ResolveNtdllDialogWndProc_A();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, msg, wParam, lParam);
}

/// @brief Exported ntdll routine `NtdllDialogWndProc_W` (manual-audited, ordinal 697, RVA 0x1661A0).
/// @param hwnd [in] Source type `HWND`.
/// @param msg [in] Source type `ULONG`.
/// @param wParam [in] Source type `WPARAM`.
/// @param lParam [in] Source type `LPARAM`.
/// @return `LongPtr`.
/// @note ntdll forward target for Unicode dialog window procedure.
using TFnNtdllDialogWndProc_W = LongPtr(CBNT_NTAPI*)(HWND hwnd, std::uint32_t msg, ULongPtr wParam, LongPtr lParam);
/// @brief Dynamically resolves `NtdllDialogWndProc_W` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtdllDialogWndProc_W, NativeError> ResolveNtdllDialogWndProc_W() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtdllDialogWndProc_W>(s_cache, ModuleNames::NtDll, "NtdllDialogWndProc_W");
}
[[nodiscard]] inline std::expected<LongPtr, NativeError> InvokeNtdllDialogWndProc_W(HWND hwnd, std::uint32_t msg, ULongPtr wParam, LongPtr lParam) noexcept
{
    const auto fn = ResolveNtdllDialogWndProc_W();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, msg, wParam, lParam);
}

/// @brief Exported ntdll routine `RtlDispatchAPC` (manual-audited, ordinal 8, RVA 0x18FE0).
/// @param apcRoutine [in] Source type `PVOID`.
/// @param parameter [in,optional] Source type `PVOID`.
/// @param activationContext [in,optional] Source type `HANDLE`.
/// @return `void`.
/// @note Ordinal-only export #8 in ntdll.dll (PDB name: RtlDispatchAPC). Dispatches a user-mode APC callback within its activation context.
/// @note Kernel path: `NtQueryVirtualMemory`
/// @note Exported by ordinal only (#8); resolved via `ResolveOrdinalNoThrow`.
using TFnRtlDispatchAPC = void(CBNT_NTAPI*)(void* apcRoutine, void* parameter, NtHandle activationContext);
/// @brief Dynamically resolves `Ordinal_8` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDispatchAPC, NativeError> ResolveRtlDispatchAPC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    void* cached = s_cache.load(std::memory_order_acquire);
    if (cached != nullptr)
    {
        return reinterpret_cast<TFnRtlDispatchAPC>(cached);
    }
    const auto res = ResolveOrdinalNoThrow<TFnRtlDispatchAPC>(ModuleNames::NtDll, 8U, "RtlDispatchAPC");
    if (!res)
    {
        return std::unexpected{ res.error() };
    }
    s_cache.store(reinterpret_cast<void*>(*res), std::memory_order_release);
    return *res;
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDispatchAPC(void* apcRoutine, void* parameter, NtHandle activationContext) noexcept
{
    const auto fn = ResolveRtlDispatchAPC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(apcRoutine, parameter, activationContext);
    return {};
}

/// @brief Exported ntdll routine `PfxFindPrefix` (clean-room binary inference, ordinal 698, RVA 0x13DEF0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnPfxFindPrefix = ULongPtr(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `PfxFindPrefix` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnPfxFindPrefix, NativeError> ResolvePfxFindPrefix() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnPfxFindPrefix>(s_cache, ModuleNames::NtDll, "PfxFindPrefix");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokePfxFindPrefix(void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolvePfxFindPrefix();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `PfxInitialize` (clean-room binary inference, ordinal 699, RVA 0x13DFD0).
/// @param pfxInitializeData [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnPfxInitialize = void(CBNT_NTAPI*)(ULongPtr pfxInitializeData);
/// @brief Dynamically resolves `PfxInitialize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnPfxInitialize, NativeError> ResolvePfxInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnPfxInitialize>(s_cache, ModuleNames::NtDll, "PfxInitialize");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokePfxInitialize(ULongPtr pfxInitializeData) noexcept
{
    const auto fn = ResolvePfxInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pfxInitializeData);
    return {};
}

/// @brief Exported ntdll routine `PfxInsertPrefix` (clean-room binary inference, ordinal 700, RVA 0x13DFF0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param objectPointer3 [in] Source type `PVOID`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnPfxInsertPrefix = ULongPtr(CBNT_NTAPI*)(void* objectPointer, void* objectPointer2, void* objectPointer3);
/// @brief Dynamically resolves `PfxInsertPrefix` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnPfxInsertPrefix, NativeError> ResolvePfxInsertPrefix() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnPfxInsertPrefix>(s_cache, ModuleNames::NtDll, "PfxInsertPrefix");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokePfxInsertPrefix(void* objectPointer, void* objectPointer2, void* objectPointer3) noexcept
{
    const auto fn = ResolvePfxInsertPrefix();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, objectPointer2, objectPointer3);
}

/// @brief Exported ntdll routine `PfxRemovePrefix` (clean-room binary inference, ordinal 701, RVA 0x13E110).
/// @param unusedArg1 [in] Source type `ULONG_PTR`.
/// @param objectPointer [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnPfxRemovePrefix = void(CBNT_NTAPI*)(ULongPtr unusedArg1, void* objectPointer);
/// @brief Dynamically resolves `PfxRemovePrefix` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnPfxRemovePrefix, NativeError> ResolvePfxRemovePrefix() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnPfxRemovePrefix>(s_cache, ModuleNames::NtDll, "PfxRemovePrefix");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokePfxRemovePrefix(ULongPtr unusedArg1, void* objectPointer) noexcept
{
    const auto fn = ResolvePfxRemovePrefix();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unusedArg1, objectPointer);
    return {};
}

/// @brief Data export `ntdll!RtlNtdllName` (ordinal 1338, section `.rdata`, RVA 0x179E30).
/// @note Address of a read-only pointer to the terminated UTF-16 module name ntdll.dll.
[[nodiscard]] inline std::expected<const wchar_t* const*, NativeError> ResolveRtlNtdllName() noexcept
{
    return ResolveDataExport<const wchar_t* const*>(ModuleNames::NtDll, "RtlNtdllName");
}

/// @brief Data export `ntdll!RtlpFreezeTimeBias` (ordinal 1710, section `.data`, RVA 0x1D36B8).
/// @note Process freeze-time bias adjustment in 100-nanosecond intervals (LONGLONG).
[[nodiscard]] inline std::expected<const std::int64_t*, NativeError> ResolveRtlpFreezeTimeBias() noexcept
{
    return ResolveDataExport<const std::int64_t*>(ModuleNames::NtDll, "RtlpFreezeTimeBias");
}

/// @brief Data export `ntdll!RtlpScpCfgNtdllExports` (ordinal 1736, section `.rdata`, RVA 0x179700).
/// @note Read-only table of CFG/SCP-hardened ntdll export pointers.
[[nodiscard]] inline std::expected<const void*, NativeError> ResolveRtlpScpCfgNtdllExports() noexcept
{
    return ResolveDataExport<const void*>(ModuleNames::NtDll, "RtlpScpCfgNtdllExports");
}

/// @brief Exported ntdll routine `VerSetConditionMask` (SDK-verified, ordinal 1823, RVA 0xE6BA0).
/// @param conditionMask [in] Source type `ULONGLONG`.
/// @param typeMask [in] Source type `DWORD`.
/// @param condition [in] Source type `BYTE`.
/// @return `std::uint64_t`.
using TFnVerSetConditionMask = std::uint64_t(CBNT_NTAPI*)(
    std::uint64_t conditionMask,
    std::uint32_t typeMask,
    std::uint8_t condition);
/// @brief Dynamically resolves `VerSetConditionMask` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnVerSetConditionMask, NativeError> ResolveVerSetConditionMask() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnVerSetConditionMask>(s_cache, ModuleNames::NtDll, "VerSetConditionMask");
}
[[nodiscard]] inline std::expected<std::uint64_t, NativeError> InvokeVerSetConditionMask(
    std::uint64_t conditionMask,
    std::uint32_t typeMask,
    std::uint8_t condition) noexcept
{
    const auto fn = ResolveVerSetConditionMask();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(conditionMask, typeMask, condition);
}

/// @brief Data export `ntdll!_fltused` (ordinal 2355, section `.rdata`, RVA 0x190C88).
/// @note MSVC CRT ABI sentinel indicating floating-point support is present (int).
[[nodiscard]] inline std::expected<const std::int32_t*, NativeError> Resolve_fltused() noexcept
{
    return ResolveDataExport<const std::int32_t*>(ModuleNames::NtDll, "_fltused");
}

/// @brief Exported ntdll routine `atoi` (SDK-verified, ordinal 2426, RVA 0x127B50).
/// @param string [in,optional] Source type `const char*`.
/// @return `std::int32_t`.
using TFnatoi = std::int32_t(__cdecl*)(const char* string);
/// @brief Dynamically resolves `atoi` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnatoi, NativeError> Resolveatoi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnatoi>(s_cache, ModuleNames::NtDll, "atoi");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeatoi(const char* string) noexcept
{
    const auto fn = Resolveatoi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}

/// @brief Exported ntdll routine `atol` (SDK-verified, ordinal 2427, RVA 0x127B80).
/// @param string [in] Source type `const char*`.
/// @return `std::int32_t`.
using TFnatol = std::int32_t(__cdecl*)(const char* string);
/// @brief Dynamically resolves `atol` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnatol, NativeError> Resolveatol() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnatol>(s_cache, ModuleNames::NtDll, "atol");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> Invokeatol(const char* string) noexcept
{
    const auto fn = Resolveatol();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}

} // namespace CbNt::Native
