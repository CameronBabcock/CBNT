#pragma once

/// @file NtRtlSync.h
/// @brief ntdll Rtl* critical section, SRW lock, condition variable, run-once, barrier, and atom exports.
/// @note Contains 67 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Exported ntdll routine `RtlAcquirePebLock` (clean-room binary inference, ordinal 712, RVA 0xB1DD0).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlAcquirePebLock = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlAcquirePebLock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAcquirePebLock, NativeError> ResolveRtlAcquirePebLock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAcquirePebLock>(s_cache, ModuleNames::NtDll, "RtlAcquirePebLock");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlAcquirePebLock() noexcept
{
    const auto fn = ResolveRtlAcquirePebLock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlAcquireReleaseSRWLockExclusive` (clean-room binary inference, ordinal 714, RVA 0x6DD40).
/// @param srwLock [in,out] Source type `PRTL_SRWLOCK`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnRtlAcquireReleaseSRWLockExclusive = void(CBNT_NTAPI*)(RtlSrwLock* srwLock);
/// @brief Dynamically resolves `RtlAcquireReleaseSRWLockExclusive` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAcquireReleaseSRWLockExclusive, NativeError> ResolveRtlAcquireReleaseSRWLockExclusive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAcquireReleaseSRWLockExclusive>(s_cache, ModuleNames::NtDll, "RtlAcquireReleaseSRWLockExclusive");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlAcquireReleaseSRWLockExclusive(RtlSrwLock* srwLock) noexcept
{
    const auto fn = ResolveRtlAcquireReleaseSRWLockExclusive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(srwLock);
    return {};
}

/// @brief Exported ntdll routine `RtlAcquireResourceExclusive` (clean-room binary inference, ordinal 715, RVA 0xDAC80).
/// @param resource [in,out] Source type `PVOID`.
/// @param wait [in,optional] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`, `NtWaitForSingleObject`
/// @note Win32 callers: `sspicli!AcceptSecurityContext`
using TFnRtlAcquireResourceExclusive = NtStatus(CBNT_NTAPI*)(void* resource, NtBoolean wait);
/// @brief Dynamically resolves `RtlAcquireResourceExclusive` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAcquireResourceExclusive, NativeError> ResolveRtlAcquireResourceExclusive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAcquireResourceExclusive>(s_cache, ModuleNames::NtDll, "RtlAcquireResourceExclusive");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAcquireResourceExclusive(void* resource, NtBoolean wait) noexcept
{
    const auto fn = ResolveRtlAcquireResourceExclusive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resource, wait);
}

/// @brief Exported ntdll routine `RtlAcquireResourceShared` (clean-room binary inference, ordinal 716, RVA 0xD9950).
/// @param resource [in,out] Source type `PVOID`.
/// @param wait [in,optional] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtRaiseException`, `NtTraceEvent`, `NtWaitForSingleObject`
/// @note Win32 callers: `mpr!MultinetGetConnectionPerformanceW`, `mpr!WNetAddConnection2W`, `mpr!WNetGetNetworkInformationW`, `mpr!WNetOpenEnumW`, `mpr!WNetRestoreSingleConnectionW`, `mpr!WNetUseConnectionW`
using TFnRtlAcquireResourceShared = NtStatus(CBNT_NTAPI*)(void* resource, NtBoolean wait);
/// @brief Dynamically resolves `RtlAcquireResourceShared` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAcquireResourceShared, NativeError> ResolveRtlAcquireResourceShared() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAcquireResourceShared>(s_cache, ModuleNames::NtDll, "RtlAcquireResourceShared");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAcquireResourceShared(void* resource, NtBoolean wait) noexcept
{
    const auto fn = ResolveRtlAcquireResourceShared();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resource, wait);
}

/// @brief Exported ntdll routine `RtlAcquireSRWLockExclusive` (PDB-IPI-verified, ordinal 717, RVA 0x3ACC0).
/// @param rtlSrwlock [in,out,optional] Source type `PRTL_SRWLOCK`.
/// @return `void`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernel32!LZInit`, `kernel32!timeBeginPeriod`, `kernel32!timeEndPeriod`, `kernelbase!ChrCmpIA`, `kernelbase!ChrCmpIW`, `kernelbase!ClosePrivateNamespace`
using TFnRtlAcquireSRWLockExclusive = void(CBNT_NTAPI*)(RtlSrwLock* rtlSrwlock);
/// @brief Dynamically resolves `RtlAcquireSRWLockExclusive` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAcquireSRWLockExclusive, NativeError> ResolveRtlAcquireSRWLockExclusive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAcquireSRWLockExclusive>(s_cache, ModuleNames::NtDll, "RtlAcquireSRWLockExclusive");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlAcquireSRWLockExclusive(RtlSrwLock* rtlSrwlock) noexcept
{
    const auto fn = ResolveRtlAcquireSRWLockExclusive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rtlSrwlock);
    return {};
}

/// @brief Exported ntdll routine `RtlAcquireSRWLockShared` (PDB-IPI-verified, ordinal 718, RVA 0x303D0).
/// @param rtlSrwlock [in,out,optional] Source type `PRTL_SRWLOCK`.
/// @return `void`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!GetCurrentPackageInfo3`, `kernelbase!SetThreadPriority`, `ntdll!RtlRestoreContext`, `ntdll!RtlUnwindEx`, `rpcrt4!NDRSContextUnmarshall2`
using TFnRtlAcquireSRWLockShared = void(CBNT_NTAPI*)(RtlSrwLock* rtlSrwlock);
/// @brief Dynamically resolves `RtlAcquireSRWLockShared` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAcquireSRWLockShared, NativeError> ResolveRtlAcquireSRWLockShared() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAcquireSRWLockShared>(s_cache, ModuleNames::NtDll, "RtlAcquireSRWLockShared");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlAcquireSRWLockShared(RtlSrwLock* rtlSrwlock) noexcept
{
    const auto fn = ResolveRtlAcquireSRWLockShared();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rtlSrwlock);
    return {};
}

/// @brief Exported ntdll routine `RtlAddAtomToAtomTable` (clean-room binary inference, ordinal 731, RVA 0x104880).
/// @param destination [out] Source type `PVOID`.
/// @param destination2 [out] Source type `PVOID`.
/// @param string [in] Source type `PCWSTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnRtlAddAtomToAtomTable = void(CBNT_NTAPI*)(void* destination, void* destination2, const wchar_t* string);
/// @brief Dynamically resolves `RtlAddAtomToAtomTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddAtomToAtomTable, NativeError> ResolveRtlAddAtomToAtomTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddAtomToAtomTable>(s_cache, ModuleNames::NtDll, "RtlAddAtomToAtomTable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlAddAtomToAtomTable(void* destination, void* destination2, const wchar_t* string) noexcept
{
    const auto fn = ResolveRtlAddAtomToAtomTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(destination, destination2, string);
    return {};
}

/// @brief Exported ntdll routine `RtlBarrier` (clean-room binary inference, ordinal 782, RVA 0x1435A0).
/// @param barrier [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!EnterSynchronizationBarrier`
using TFnRtlBarrier = void(CBNT_NTAPI*)(void* barrier, std::uint32_t flags);
/// @brief Dynamically resolves `RtlBarrier` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlBarrier, NativeError> ResolveRtlBarrier() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlBarrier>(s_cache, ModuleNames::NtDll, "RtlBarrier");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlBarrier(void* barrier, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlBarrier();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(barrier, flags);
    return {};
}

/// @brief Exported ntdll routine `RtlBarrierForDelete` (clean-room binary inference, ordinal 783, RVA 0x1435B0).
/// @param srwLock [in,out] Source type `PRTL_SRWLOCK`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnRtlBarrierForDelete = void(CBNT_NTAPI*)(RtlSrwLock* srwLock, ULongPtr parameter);
/// @brief Dynamically resolves `RtlBarrierForDelete` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlBarrierForDelete, NativeError> ResolveRtlBarrierForDelete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlBarrierForDelete>(s_cache, ModuleNames::NtDll, "RtlBarrierForDelete");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlBarrierForDelete(RtlSrwLock* srwLock, ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlBarrierForDelete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(srwLock, parameter);
    return {};
}

/// @brief Exported ntdll routine `RtlCancelTimer` (clean-room binary inference, ordinal 786, RVA 0x1601D0).
/// @param timerContext [in] Source type `ULONG_PTR`.
/// @param tokenHandle [in] Source type `PHANDLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtOpenThreadToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetEvent`, `NtSetInformationThread`
using TFnRtlCancelTimer = void(CBNT_NTAPI*)(ULongPtr timerContext, NtHandle* tokenHandle);
/// @brief Dynamically resolves `RtlCancelTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCancelTimer, NativeError> ResolveRtlCancelTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCancelTimer>(s_cache, ModuleNames::NtDll, "RtlCancelTimer");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCancelTimer(ULongPtr timerContext, NtHandle* tokenHandle) noexcept
{
    const auto fn = ResolveRtlCancelTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(timerContext, tokenHandle);
    return {};
}

/// @brief Exported ntdll routine `RtlCmDecodeMemIoResource` (clean-room binary inference, ordinal 813, RVA 0x146C70).
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlCmDecodeMemIoResource = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* outputPointer);
/// @brief Dynamically resolves `RtlCmDecodeMemIoResource` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCmDecodeMemIoResource, NativeError> ResolveRtlCmDecodeMemIoResource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCmDecodeMemIoResource>(s_cache, ModuleNames::NtDll, "RtlCmDecodeMemIoResource");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCmDecodeMemIoResource(void* objectPointer, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCmDecodeMemIoResource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, outputPointer);
}

/// @brief Exported ntdll routine `RtlCmEncodeMemIoResource` (manual-audited, ordinal 814, RVA 0x146CE0).
/// @param descriptor [in,out] Source type `PVOID`.
/// @param type [in] Source type `UCHAR`.
/// @param length [in] Source type `ULONGLONG`.
/// @param start [in] Source type `ULONGLONG`.
/// @return `NtStatus`.
/// @note Official Microsoft WDK API; wntdll.pdb `_RtlCmEncodeMemIoResource@24` (4+4+8+8=24B).
using TFnRtlCmEncodeMemIoResource = NtStatus(CBNT_NTAPI*)(
    void* descriptor,
    std::uint8_t type,
    std::uint64_t length,
    std::uint64_t start);
/// @brief Dynamically resolves `RtlCmEncodeMemIoResource` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCmEncodeMemIoResource, NativeError> ResolveRtlCmEncodeMemIoResource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCmEncodeMemIoResource>(s_cache, ModuleNames::NtDll, "RtlCmEncodeMemIoResource");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCmEncodeMemIoResource(
    void* descriptor,
    std::uint8_t type,
    std::uint64_t length,
    std::uint64_t start) noexcept
{
    const auto fn = ResolveRtlCmEncodeMemIoResource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(descriptor, type, length, start);
}

/// @brief Exported ntdll routine `RtlConvertSRWLockExclusiveToShared` (clean-room binary inference, ordinal 840, RVA 0x13FE60).
/// @param srwLock [in,out] Source type `PRTL_SRWLOCK`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`
using TFnRtlConvertSRWLockExclusiveToShared = NtStatus(CBNT_NTAPI*)(RtlSrwLock* srwLock);
/// @brief Dynamically resolves `RtlConvertSRWLockExclusiveToShared` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlConvertSRWLockExclusiveToShared, NativeError> ResolveRtlConvertSRWLockExclusiveToShared() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlConvertSRWLockExclusiveToShared>(s_cache, ModuleNames::NtDll, "RtlConvertSRWLockExclusiveToShared");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlConvertSRWLockExclusiveToShared(RtlSrwLock* srwLock) noexcept
{
    const auto fn = ResolveRtlConvertSRWLockExclusiveToShared();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(srwLock);
}

/// @brief Exported ntdll routine `RtlCreateAtomTable` (clean-room binary inference, ordinal 864, RVA 0x108DB0).
/// @param size [in] Source type `ULONG`.
/// @param atomTableHandle [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernel32!InitAtomTable`
using TFnRtlCreateAtomTable = void(CBNT_NTAPI*)(std::uint32_t size, ULongPtr atomTableHandle);
/// @brief Dynamically resolves `RtlCreateAtomTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateAtomTable, NativeError> ResolveRtlCreateAtomTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateAtomTable>(s_cache, ModuleNames::NtDll, "RtlCreateAtomTable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCreateAtomTable(std::uint32_t size, ULongPtr atomTableHandle) noexcept
{
    const auto fn = ResolveRtlCreateAtomTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(size, atomTableHandle);
    return {};
}

/// @brief Exported ntdll routine `RtlCreateTimer` (clean-room binary inference, ordinal 884, RVA 0xC3500).
/// @param timerQueue [in] Source type `HANDLE`.
/// @param newTimer [out] Source type `PHANDLE`.
/// @param callback [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `PVOID`.
/// @param dueTime [in] Source type `ULONG`.
/// @param period [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinueEx`, `NtDuplicateToken`, `NtOpenThreadToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtSetInformationWorkerFactory`
/// @note Win32 callers: `kernelbase!CreateTimerQueueTimer`
using TFnRtlCreateTimer = NtStatus(CBNT_NTAPI*)(
    NtHandle timerQueue,
    NtHandle* newTimer,
    ULongPtr callback,
    void* parameter,
    std::uint32_t dueTime,
    std::uint32_t period,
    std::uint32_t flags);
/// @brief Dynamically resolves `RtlCreateTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateTimer, NativeError> ResolveRtlCreateTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateTimer>(s_cache, ModuleNames::NtDll, "RtlCreateTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateTimer(
    NtHandle timerQueue,
    NtHandle* newTimer,
    ULongPtr callback,
    void* parameter,
    std::uint32_t dueTime,
    std::uint32_t period,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlCreateTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerQueue, newTimer, callback, parameter, dueTime, period, flags);
}

/// @brief Exported ntdll routine `RtlCreateTimerQueue` (clean-room binary inference, ordinal 885, RVA 0xC3330).
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlCreateTimerQueue = NtStatus(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `RtlCreateTimerQueue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateTimerQueue, NativeError> ResolveRtlCreateTimerQueue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateTimerQueue>(s_cache, ModuleNames::NtDll, "RtlCreateTimerQueue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateTimerQueue(void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCreateTimerQueue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Exported ntdll routine `RtlDeleteAtomFromAtomTable` (clean-room binary inference, ordinal 915, RVA 0xA2C00).
/// @param contextStruct [in] Source type `PVOID`.
/// @param atom [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnRtlDeleteAtomFromAtomTable = NtStatus(CBNT_NTAPI*)(void* contextStruct, ULongPtr atom);
/// @brief Dynamically resolves `RtlDeleteAtomFromAtomTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteAtomFromAtomTable, NativeError> ResolveRtlDeleteAtomFromAtomTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteAtomFromAtomTable>(s_cache, ModuleNames::NtDll, "RtlDeleteAtomFromAtomTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeleteAtomFromAtomTable(void* contextStruct, ULongPtr atom) noexcept
{
    const auto fn = ResolveRtlDeleteAtomFromAtomTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextStruct, atom);
}

/// @brief Exported ntdll routine `RtlDeleteBarrier` (clean-room binary inference, ordinal 916, RVA 0x1435C0).
/// @param barrier [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!DeleteSynchronizationBarrier`
using TFnRtlDeleteBarrier = NtStatus(CBNT_NTAPI*)(void* barrier);
/// @brief Dynamically resolves `RtlDeleteBarrier` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteBarrier, NativeError> ResolveRtlDeleteBarrier() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteBarrier>(s_cache, ModuleNames::NtDll, "RtlDeleteBarrier");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeleteBarrier(void* barrier) noexcept
{
    const auto fn = ResolveRtlDeleteBarrier();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(barrier);
}

/// @brief Exported ntdll routine `RtlDeleteResource` (clean-room binary inference, ordinal 927, RVA 0x69890).
/// @param rtlCriticalSection [in,out] Source type `PRTL_CRITICAL_SECTION`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtSetInformationThread`
using TFnRtlDeleteResource = void(CBNT_NTAPI*)(RtlCriticalSection* rtlCriticalSection);
/// @brief Dynamically resolves `RtlDeleteResource` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteResource, NativeError> ResolveRtlDeleteResource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteResource>(s_cache, ModuleNames::NtDll, "RtlDeleteResource");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDeleteResource(RtlCriticalSection* rtlCriticalSection) noexcept
{
    const auto fn = ResolveRtlDeleteResource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rtlCriticalSection);
    return {};
}

/// @brief Exported ntdll routine `RtlDeleteTimer` (clean-room binary inference, ordinal 929, RVA 0xC4FC0).
/// @param timerQueue [in,optional] Source type `HANDLE`.
/// @param timer [in,optional] Source type `PLARGE_INTEGER`.
/// @param completionEvent [in,optional] Source type `HANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtOpenThreadToken`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetEvent`
/// @note Win32 callers: `kernelbase!DeleteTimerQueueTimer`
using TFnRtlDeleteTimer = NtStatus(CBNT_NTAPI*)(NtHandle timerQueue, LARGE_INTEGER* timer, NtHandle completionEvent);
/// @brief Dynamically resolves `RtlDeleteTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteTimer, NativeError> ResolveRtlDeleteTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteTimer>(s_cache, ModuleNames::NtDll, "RtlDeleteTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeleteTimer(NtHandle timerQueue, LARGE_INTEGER* timer, NtHandle completionEvent) noexcept
{
    const auto fn = ResolveRtlDeleteTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerQueue, timer, completionEvent);
}

/// @brief Exported ntdll routine `RtlDeleteTimerQueue` (clean-room binary inference, ordinal 930, RVA 0x1601E0).
/// @param address [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadId`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetEvent`
using TFnRtlDeleteTimerQueue = void(CBNT_NTAPI*)(void* address);
/// @brief Dynamically resolves `RtlDeleteTimerQueue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteTimerQueue, NativeError> ResolveRtlDeleteTimerQueue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteTimerQueue>(s_cache, ModuleNames::NtDll, "RtlDeleteTimerQueue");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDeleteTimerQueue(void* address) noexcept
{
    const auto fn = ResolveRtlDeleteTimerQueue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(address);
    return {};
}

/// @brief Exported ntdll routine `RtlDeleteTimerQueueEx` (clean-room binary inference, ordinal 931, RVA 0xC31A0).
/// @param address [in,optional] Source type `PVOID`.
/// @param completionEvent [in,optional] Source type `HANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadId`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetEvent`
/// @note Win32 callers: `kernelbase!DeleteTimerQueueEx`
using TFnRtlDeleteTimerQueueEx = NtStatus(CBNT_NTAPI*)(void* address, NtHandle completionEvent);
/// @brief Dynamically resolves `RtlDeleteTimerQueueEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteTimerQueueEx, NativeError> ResolveRtlDeleteTimerQueueEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteTimerQueueEx>(s_cache, ModuleNames::NtDll, "RtlDeleteTimerQueueEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeleteTimerQueueEx(void* address, NtHandle completionEvent) noexcept
{
    const auto fn = ResolveRtlDeleteTimerQueueEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(address, completionEvent);
}

/// @brief Exported ntdll routine `RtlDeregisterWait` (clean-room binary inference, ordinal 936, RVA 0x105C70).
/// @param waitHandle [in] Source type `HANDLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtOpenThreadToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetEvent`, `NtSetInformationThread`
/// @note Win32 callers: `kernel32!UnregisterWait`
using TFnRtlDeregisterWait = void(CBNT_NTAPI*)(NtHandle waitHandle);
/// @brief Dynamically resolves `RtlDeregisterWait` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeregisterWait, NativeError> ResolveRtlDeregisterWait() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeregisterWait>(s_cache, ModuleNames::NtDll, "RtlDeregisterWait");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDeregisterWait(NtHandle waitHandle) noexcept
{
    const auto fn = ResolveRtlDeregisterWait();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(waitHandle);
    return {};
}

/// @brief Exported ntdll routine `RtlDeregisterWaitEx` (clean-room binary inference, ordinal 937, RVA 0x7A4E0).
/// @param waitHandle [in,optional] Source type `const void*`.
/// @param completionEvent [in,optional] Source type `HANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtOpenThreadToken`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetEvent`
/// @note Win32 callers: `kernelbase!UnregisterWaitEx`
using TFnRtlDeregisterWaitEx = NtStatus(CBNT_NTAPI*)(const void* waitHandle, NtHandle completionEvent);
/// @brief Dynamically resolves `RtlDeregisterWaitEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeregisterWaitEx, NativeError> ResolveRtlDeregisterWaitEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeregisterWaitEx>(s_cache, ModuleNames::NtDll, "RtlDeregisterWaitEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeregisterWaitEx(const void* waitHandle, NtHandle completionEvent) noexcept
{
    const auto fn = ResolveRtlDeregisterWaitEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(waitHandle, completionEvent);
}

/// @brief Exported ntdll routine `RtlDestroyAtomTable` (clean-room binary inference, ordinal 939, RVA 0x10D130).
/// @param outputValue [out] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
/// @note Win32 callers: `kernel32!InitAtomTable`
using TFnRtlDestroyAtomTable = NtStatus(CBNT_NTAPI*)(std::uint32_t* outputValue);
/// @brief Dynamically resolves `RtlDestroyAtomTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDestroyAtomTable, NativeError> ResolveRtlDestroyAtomTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDestroyAtomTable>(s_cache, ModuleNames::NtDll, "RtlDestroyAtomTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDestroyAtomTable(std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveRtlDestroyAtomTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputValue);
}

/// @brief Exported ntdll routine `RtlDumpResource` (clean-room binary inference, ordinal 967, RVA 0x13FF30).
/// @param dumpResourceData [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
using TFnRtlDumpResource = void(CBNT_NTAPI*)(ULongPtr dumpResourceData);
/// @brief Dynamically resolves `RtlDumpResource` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDumpResource, NativeError> ResolveRtlDumpResource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDumpResource>(s_cache, ModuleNames::NtDll, "RtlDumpResource");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDumpResource(ULongPtr dumpResourceData) noexcept
{
    const auto fn = ResolveRtlDumpResource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(dumpResourceData);
    return {};
}

/// @brief Exported ntdll routine `RtlEmptyAtomTable` (clean-room binary inference, ordinal 969, RVA 0x10B9C0).
/// @param outputStruct [out] Source type `PVOID`.
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnRtlEmptyAtomTable = NtStatus(CBNT_NTAPI*)(void* outputStruct, void* baseAddress);
/// @brief Dynamically resolves `RtlEmptyAtomTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEmptyAtomTable, NativeError> ResolveRtlEmptyAtomTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEmptyAtomTable>(s_cache, ModuleNames::NtDll, "RtlEmptyAtomTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlEmptyAtomTable(void* outputStruct, void* baseAddress) noexcept
{
    const auto fn = ResolveRtlEmptyAtomTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputStruct, baseAddress);
}

/// @brief Exported ntdll routine `RtlInitBarrier` (clean-room binary inference, ordinal 1173, RVA 0x1435F0).
/// @param barrier [in] Source type `PVOID`.
/// @param totalThreads [in] Source type `LONG`.
/// @param spinCount [in] Source type `LONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!InitializeSynchronizationBarrier`
using TFnRtlInitBarrier = NtStatus(CBNT_NTAPI*)(void* barrier, std::int32_t totalThreads, std::int32_t spinCount);
/// @brief Dynamically resolves `RtlInitBarrier` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitBarrier, NativeError> ResolveRtlInitBarrier() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitBarrier>(s_cache, ModuleNames::NtDll, "RtlInitBarrier");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitBarrier(void* barrier, std::int32_t totalThreads, std::int32_t spinCount) noexcept
{
    const auto fn = ResolveRtlInitBarrier();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(barrier, totalThreads, spinCount);
}

/// @brief Exported ntdll routine `RtlInitializeAtomPackage` (manual-audited, ordinal 1187, RVA 0x103330).
/// @param allocationTag [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnRtlInitializeAtomPackage = NtStatus(CBNT_NTAPI*)(std::uint32_t allocationTag);
/// @brief Dynamically resolves `RtlInitializeAtomPackage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeAtomPackage, NativeError> ResolveRtlInitializeAtomPackage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeAtomPackage>(s_cache, ModuleNames::NtDll, "RtlInitializeAtomPackage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitializeAtomPackage(std::uint32_t allocationTag) noexcept
{
    const auto fn = ResolveRtlInitializeAtomPackage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(allocationTag);
}

/// @brief Exported ntdll routine `RtlInitializeConditionVariable` (clean-room binary inference, ordinal 1190, RVA 0xE6E30).
/// @param conditionVariable [in] Source type `PRTL_CONDITION_VARIABLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlInitializeConditionVariable = void(CBNT_NTAPI*)(RtlConditionVariable* conditionVariable);
/// @brief Dynamically resolves `RtlInitializeConditionVariable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeConditionVariable, NativeError> ResolveRtlInitializeConditionVariable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeConditionVariable>(s_cache, ModuleNames::NtDll, "RtlInitializeConditionVariable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitializeConditionVariable(RtlConditionVariable* conditionVariable) noexcept
{
    const auto fn = ResolveRtlInitializeConditionVariable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(conditionVariable);
    return {};
}

/// @brief Exported ntdll routine `RtlInitializeResource` (clean-room binary inference, ordinal 1203, RVA 0x49F60).
/// @param rtlCriticalSection [in,out] Source type `PRTL_CRITICAL_SECTION`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtCreateSemaphore`, `NtTraceEvent`
using TFnRtlInitializeResource = void(CBNT_NTAPI*)(RtlCriticalSection* rtlCriticalSection);
/// @brief Dynamically resolves `RtlInitializeResource` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeResource, NativeError> ResolveRtlInitializeResource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeResource>(s_cache, ModuleNames::NtDll, "RtlInitializeResource");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitializeResource(RtlCriticalSection* rtlCriticalSection) noexcept
{
    const auto fn = ResolveRtlInitializeResource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rtlCriticalSection);
    return {};
}

/// @brief Exported ntdll routine `RtlInitializeSRWLock` (clean-room binary inference, ordinal 1205, RVA 0xE6E30).
/// @param srwLock [out] Source type `PRTL_SRWLOCK`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `powrprof!PowerRegisterForEffectivePowerModeNotifications`
using TFnRtlInitializeSRWLock = void(CBNT_NTAPI*)(RtlSrwLock* srwLock);
/// @brief Dynamically resolves `RtlInitializeSRWLock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeSRWLock, NativeError> ResolveRtlInitializeSRWLock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeSRWLock>(s_cache, ModuleNames::NtDll, "RtlInitializeSRWLock");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitializeSRWLock(RtlSrwLock* srwLock) noexcept
{
    const auto fn = ResolveRtlInitializeSRWLock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(srwLock);
    return {};
}

/// @brief Exported ntdll routine `RtlIoDecodeMemIoResource` (clean-room binary inference, ordinal 1225, RVA 0x146E70).
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @param outputPointer3 [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlIoDecodeMemIoResource = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3);
/// @brief Dynamically resolves `RtlIoDecodeMemIoResource` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIoDecodeMemIoResource, NativeError> ResolveRtlIoDecodeMemIoResource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIoDecodeMemIoResource>(s_cache, ModuleNames::NtDll, "RtlIoDecodeMemIoResource");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIoDecodeMemIoResource(
    void* objectPointer,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3) noexcept
{
    const auto fn = ResolveRtlIoDecodeMemIoResource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, outputPointer, outputPointer2, outputPointer3);
}

/// @brief Exported ntdll routine `RtlIoEncodeMemIoResource` (clean-room binary inference, ordinal 1226, RVA 0x146F10).
/// @param objectPointer [in] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param bufferSize [in] Source type `ULONG_PTR`.
/// @param bufferSize2 [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param unusedArg7 [in] Source type `ULONG_PTR`.
/// @param unusedArg8 [in] Source type `ULONG_PTR`.
/// @param unusedArg9 [in] Source type `ULONG_PTR`.
/// @param unusedArg10 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=40B, callconv=NTAPI).
using TFnRtlIoEncodeMemIoResource = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    ULongPtr parameter,
    ULongPtr bufferSize,
    ULongPtr bufferSize2,
    ULongPtr length,
    ULongPtr parameter2,
    ULongPtr unusedArg7,
    ULongPtr unusedArg8,
    ULongPtr unusedArg9,
    ULongPtr unusedArg10);
/// @brief Dynamically resolves `RtlIoEncodeMemIoResource` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIoEncodeMemIoResource, NativeError> ResolveRtlIoEncodeMemIoResource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIoEncodeMemIoResource>(s_cache, ModuleNames::NtDll, "RtlIoEncodeMemIoResource");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlIoEncodeMemIoResource(
    void* objectPointer,
    ULongPtr parameter,
    ULongPtr bufferSize,
    ULongPtr bufferSize2,
    ULongPtr length,
    ULongPtr parameter2,
    ULongPtr unusedArg7,
    ULongPtr unusedArg8,
    ULongPtr unusedArg9,
    ULongPtr unusedArg10) noexcept
{
    const auto fn = ResolveRtlIoEncodeMemIoResource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, parameter, bufferSize, bufferSize2, length, parameter2, unusedArg7, unusedArg8, unusedArg9, unusedArg10);
}

/// @brief Exported ntdll routine `RtlLockBootStatusData` (clean-room binary inference, ordinal 1298, RVA 0x143CC0).
/// @param bootStatusData [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlLockBootStatusData = NtStatus(CBNT_NTAPI*)(ULongPtr bootStatusData);
/// @brief Dynamically resolves `RtlLockBootStatusData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLockBootStatusData, NativeError> ResolveRtlLockBootStatusData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLockBootStatusData>(s_cache, ModuleNames::NtDll, "RtlLockBootStatusData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLockBootStatusData(ULongPtr bootStatusData) noexcept
{
    const auto fn = ResolveRtlLockBootStatusData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bootStatusData);
}

/// @brief Exported ntdll routine `RtlLockCurrentThread` (manual-audited, ordinal 1299, RVA 0xF9A40).
/// @return `NtStatus`.
/// @note Locks the current thread's environment block and stack in the process working set. A second call on the same thread increments a nesting count.
/// @note Kernel path: `NtLockVirtualMemory`, `NtUnlockVirtualMemory`
using TFnRtlLockCurrentThread = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlLockCurrentThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLockCurrentThread, NativeError> ResolveRtlLockCurrentThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLockCurrentThread>(s_cache, ModuleNames::NtDll, "RtlLockCurrentThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLockCurrentThread() noexcept
{
    const auto fn = ResolveRtlLockCurrentThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlLookupAtomInAtomTable` (clean-room binary inference, ordinal 1307, RVA 0xA0850).
/// @param outputValue [in,out] Source type `PULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param string [out,optional] Source type `PWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlLookupAtomInAtomTable = NtStatus(CBNT_NTAPI*)(std::uint32_t* outputValue, void* outputPointer, wchar_t* string);
/// @brief Dynamically resolves `RtlLookupAtomInAtomTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLookupAtomInAtomTable, NativeError> ResolveRtlLookupAtomInAtomTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLookupAtomInAtomTable>(s_cache, ModuleNames::NtDll, "RtlLookupAtomInAtomTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLookupAtomInAtomTable(std::uint32_t* outputValue, void* outputPointer, wchar_t* string) noexcept
{
    const auto fn = ResolveRtlLookupAtomInAtomTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputValue, outputPointer, string);
}

/// @brief Exported ntdll routine `RtlPinAtomInAtomTable` (clean-room binary inference, ordinal 1357, RVA 0x1417B0).
/// @param contextStruct [in] Source type `PVOID`.
/// @param contextStructLength [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlPinAtomInAtomTable = NtStatus(CBNT_NTAPI*)(void* contextStruct, ULongPtr contextStructLength);
/// @brief Dynamically resolves `RtlPinAtomInAtomTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlPinAtomInAtomTable, NativeError> ResolveRtlPinAtomInAtomTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlPinAtomInAtomTable>(s_cache, ModuleNames::NtDll, "RtlPinAtomInAtomTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlPinAtomInAtomTable(void* contextStruct, ULongPtr contextStructLength) noexcept
{
    const auto fn = ResolveRtlPinAtomInAtomTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextStruct, contextStructLength);
}

/// @brief Exported ntdll routine `RtlQueryAtomInAtomTable` (clean-room binary inference, ordinal 1370, RVA 0xA36E0).
/// @param contextStruct [in] Source type `PVOID`.
/// @param atom [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @param destination [out,optional] Source type `PVOID`.
/// @param outputPointer3 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
using TFnRtlQueryAtomInAtomTable = NtStatus(CBNT_NTAPI*)(
    void* contextStruct,
    ULongPtr atom,
    void* outputPointer,
    void* outputPointer2,
    void* destination,
    void* outputPointer3);
/// @brief Dynamically resolves `RtlQueryAtomInAtomTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryAtomInAtomTable, NativeError> ResolveRtlQueryAtomInAtomTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryAtomInAtomTable>(s_cache, ModuleNames::NtDll, "RtlQueryAtomInAtomTable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryAtomInAtomTable(
    void* contextStruct,
    ULongPtr atom,
    void* outputPointer,
    void* outputPointer2,
    void* destination,
    void* outputPointer3) noexcept
{
    const auto fn = ResolveRtlQueryAtomInAtomTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextStruct, atom, outputPointer, outputPointer2, destination, outputPointer3);
}

/// @brief Exported ntdll routine `RtlQueryProcessLockInformation` (clean-room binary inference, ordinal 1398, RVA 0x878F0).
/// @param processLockInformation [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`
using TFnRtlQueryProcessLockInformation = NtStatus(CBNT_NTAPI*)(ULongPtr processLockInformation);
/// @brief Dynamically resolves `RtlQueryProcessLockInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryProcessLockInformation, NativeError> ResolveRtlQueryProcessLockInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryProcessLockInformation>(s_cache, ModuleNames::NtDll, "RtlQueryProcessLockInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryProcessLockInformation(ULongPtr processLockInformation) noexcept
{
    const auto fn = ResolveRtlQueryProcessLockInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processLockInformation);
}

/// @brief Exported ntdll routine `RtlQueryResourcePolicy` (clean-room binary inference, ordinal 1406, RVA 0x109040).
/// @param operationClass [in] Source type `ULONG`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateFile`, `NtDeviceIoControlFile`, `NtQueryVolumeInformationFile`
using TFnRtlQueryResourcePolicy = NtStatus(CBNT_NTAPI*)(
    std::uint32_t operationClass,
    ULongPtr enabled,
    void* outputPointer,
    ULongPtr parameter);
/// @brief Dynamically resolves `RtlQueryResourcePolicy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryResourcePolicy, NativeError> ResolveRtlQueryResourcePolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryResourcePolicy>(s_cache, ModuleNames::NtDll, "RtlQueryResourcePolicy");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryResourcePolicy(
    std::uint32_t operationClass,
    ULongPtr enabled,
    void* outputPointer,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlQueryResourcePolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(operationClass, enabled, outputPointer, parameter);
}

/// @brief Exported ntdll routine `RtlQueueWorkItem` (clean-room binary inference, ordinal 1420, RVA 0x7BA40).
/// @param function [in] Source type `PVOID`.
/// @param context [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtDuplicateToken`, `NtOpenThreadToken`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtSetInformationWorkerFactory`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!QueueUserWorkItem`
using TFnRtlQueueWorkItem = NtStatus(CBNT_NTAPI*)(void* function, void* context, std::uint32_t flags);
/// @brief Dynamically resolves `RtlQueueWorkItem` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueueWorkItem, NativeError> ResolveRtlQueueWorkItem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueueWorkItem>(s_cache, ModuleNames::NtDll, "RtlQueueWorkItem");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueueWorkItem(void* function, void* context, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlQueueWorkItem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(function, context, flags);
}

/// @brief Exported ntdll routine `RtlRcuReadLock` (manual-audited, ordinal 1432, RVA 0x14D300).
/// @param state [in,out] Source type `PVOID`.
/// @param cookie [out] Source type `PVOID`.
/// @return `void`.
/// @note SysWOW64 uses __fastcall (reads ecx, edx; exits ret 0) on 26100 & 26340.h:2008 declares NTAPI (__stdcall).
/// @note Kernel path: `NtQueryInformationThread`
using TFnRtlRcuReadLock = void(CBNT_FASTCALL*)(void* state, void* cookie);
/// @brief Dynamically resolves `RtlRcuReadLock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRcuReadLock, NativeError> ResolveRtlRcuReadLock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRcuReadLock>(s_cache, ModuleNames::NtDll, "RtlRcuReadLock");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlRcuReadLock(void* state, void* cookie) noexcept
{
    const auto fn = ResolveRtlRcuReadLock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(state, cookie);
    return {};
}

/// @brief Exported ntdll routine `RtlRegisterWait` (clean-room binary inference, ordinal 1445, RVA 0x7AA10).
/// @param newWaitObject [out] Source type `PHANDLE`.
/// @param object [in] Source type `HANDLE`.
/// @param callback [in] Source type `ULONG_PTR`.
/// @param context [in] Source type `PVOID`.
/// @param milliseconds [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAssociateWaitCompletionPacket`, `NtClose`, `NtCreateWaitCompletionPacket`, `NtDuplicateToken`, `NtOpenThreadToken`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`
/// @note Win32 callers: `kernel32!RegisterWaitForSingleObject`
using TFnRtlRegisterWait = NtStatus(CBNT_NTAPI*)(
    NtHandle* newWaitObject,
    NtHandle object,
    ULongPtr callback,
    void* context,
    std::uint32_t milliseconds,
    std::uint32_t flags);
/// @brief Dynamically resolves `RtlRegisterWait` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRegisterWait, NativeError> ResolveRtlRegisterWait() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRegisterWait>(s_cache, ModuleNames::NtDll, "RtlRegisterWait");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRegisterWait(
    NtHandle* newWaitObject,
    NtHandle object,
    ULongPtr callback,
    void* context,
    std::uint32_t milliseconds,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlRegisterWait();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(newWaitObject, object, callback, context, milliseconds, flags);
}

/// @brief Exported ntdll routine `RtlReleaseActivationContext` (clean-room binary inference, ordinal 1446, RVA 0x43790).
/// @param outputValue [in,out] Source type `PULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtQueryVirtualMemory`
/// @note Win32 callers: `kernelbase!CreateRemoteThreadEx`, `kernelbase!ReadFileEx`, `user32!GetClassInfoExA`, `user32!GetClassInfoExW`, `user32!UnregisterClassA`, `user32!UnregisterClassW`
using TFnRtlReleaseActivationContext = void(CBNT_NTAPI*)(std::uint32_t* outputValue);
/// @brief Dynamically resolves `RtlReleaseActivationContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReleaseActivationContext, NativeError> ResolveRtlReleaseActivationContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReleaseActivationContext>(s_cache, ModuleNames::NtDll, "RtlReleaseActivationContext");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlReleaseActivationContext(std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveRtlReleaseActivationContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outputValue);
    return {};
}

/// @brief Exported ntdll routine `RtlReleasePebLock` (clean-room binary inference, ordinal 1449, RVA 0xB1DF0).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlReleasePebLock = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlReleasePebLock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReleasePebLock, NativeError> ResolveRtlReleasePebLock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReleasePebLock>(s_cache, ModuleNames::NtDll, "RtlReleasePebLock");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlReleasePebLock() noexcept
{
    const auto fn = ResolveRtlReleasePebLock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlReleaseRelativeName` (clean-room binary inference, ordinal 1451, RVA 0x12180).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`
/// @note Win32 callers: `kernel32!GetBinaryTypeW`, `kernelbase!CreateDirectoryExW`, `kernelbase!FindFirstChangeNotificationW`, `kernelbase!GetCompressedFileSizeW`, `kernelbase!GetFileAttributesExW`, `kernelbase!GetFileSecurityW`
using TFnRtlReleaseRelativeName = void(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlReleaseRelativeName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReleaseRelativeName, NativeError> ResolveRtlReleaseRelativeName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReleaseRelativeName>(s_cache, ModuleNames::NtDll, "RtlReleaseRelativeName");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlReleaseRelativeName(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlReleaseRelativeName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer);
    return {};
}

/// @brief Exported ntdll routine `RtlReleaseResource` (clean-room binary inference, ordinal 1452, RVA 0xDB9B0).
/// @param resource [in,out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtReleaseSemaphore`
/// @note Win32 callers: `bcrypt!BCryptGenRandom`, `mpr!MultinetGetConnectionPerformanceW`, `mpr!WNetAddConnection2W`, `mpr!WNetGetNetworkInformationW`, `mpr!WNetOpenEnumW`, `mpr!WNetRestoreSingleConnectionW`
using TFnRtlReleaseResource = void(CBNT_NTAPI*)(void* resource);
/// @brief Dynamically resolves `RtlReleaseResource` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReleaseResource, NativeError> ResolveRtlReleaseResource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReleaseResource>(s_cache, ModuleNames::NtDll, "RtlReleaseResource");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlReleaseResource(void* resource) noexcept
{
    const auto fn = ResolveRtlReleaseResource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(resource);
    return {};
}

/// @brief Exported ntdll routine `RtlReleaseSRWLockExclusive` (PDB-IPI-verified, ordinal 1453, RVA 0x3BA20).
/// @param rtlSrwlock [in,out] Source type `PRTL_SRWLOCK`.
/// @return `void`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`
/// @note Win32 callers: `kernel32!LZInit`, `kernel32!timeBeginPeriod`, `kernel32!timeEndPeriod`, `kernelbase!ChrCmpIA`, `kernelbase!ChrCmpIW`, `kernelbase!ClosePrivateNamespace`
using TFnRtlReleaseSRWLockExclusive = void(CBNT_NTAPI*)(RtlSrwLock* rtlSrwlock);
/// @brief Dynamically resolves `RtlReleaseSRWLockExclusive` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReleaseSRWLockExclusive, NativeError> ResolveRtlReleaseSRWLockExclusive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReleaseSRWLockExclusive>(s_cache, ModuleNames::NtDll, "RtlReleaseSRWLockExclusive");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlReleaseSRWLockExclusive(RtlSrwLock* rtlSrwlock) noexcept
{
    const auto fn = ResolveRtlReleaseSRWLockExclusive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rtlSrwlock);
    return {};
}

/// @brief Exported ntdll routine `RtlReleaseSRWLockShared` (PDB-IPI-verified, ordinal 1454, RVA 0x30440).
/// @param rtlSrwlock [in,out] Source type `PRTL_SRWLOCK`.
/// @return `void`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`
/// @note Win32 callers: `kernelbase!GetCurrentPackageInfo3`, `kernelbase!SetThreadPriority`, `ntdll!RtlRestoreContext`, `ntdll!RtlUnwindEx`, `rpcrt4!NDRSContextUnmarshall2`
using TFnRtlReleaseSRWLockShared = void(CBNT_NTAPI*)(RtlSrwLock* rtlSrwlock);
/// @brief Dynamically resolves `RtlReleaseSRWLockShared` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReleaseSRWLockShared, NativeError> ResolveRtlReleaseSRWLockShared() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReleaseSRWLockShared>(s_cache, ModuleNames::NtDll, "RtlReleaseSRWLockShared");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlReleaseSRWLockShared(RtlSrwLock* rtlSrwlock) noexcept
{
    const auto fn = ResolveRtlReleaseSRWLockShared();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rtlSrwlock);
    return {};
}

/// @brief Exported ntdll routine `RtlSetTimer` (clean-room binary inference, ordinal 1542, RVA 0x1601F0).
/// @param timerContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @param parameter4 [in] Source type `ULONG_PTR`.
/// @param parameter5 [in] Source type `ULONG_PTR`.
/// @param desiredAccess [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinueEx`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtSetInformationWorkerFactory`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnRtlSetTimer = void(CBNT_NTAPI*)(
    ULongPtr timerContext,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    ULongPtr parameter5,
    std::uint32_t desiredAccess);
/// @brief Dynamically resolves `RtlSetTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetTimer, NativeError> ResolveRtlSetTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetTimer>(s_cache, ModuleNames::NtDll, "RtlSetTimer");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetTimer(
    ULongPtr timerContext,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    ULongPtr parameter5,
    std::uint32_t desiredAccess) noexcept
{
    const auto fn = ResolveRtlSetTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(timerContext, parameter, parameter2, parameter3, parameter4, parameter5, desiredAccess);
    return {};
}

/// @brief Exported ntdll routine `RtlSleepConditionVariableCS` (clean-room binary inference, ordinal 1554, RVA 0x1B8E0).
/// @param conditionVariable [in,out] Source type `PRTL_CONDITION_VARIABLE`.
/// @param address [in,optional] Source type `PVOID`.
/// @param timeout [in,optional] Source type `PLARGE_INTEGER`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadId`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtCreateEvent`, `NtQueryDebugFilterState`, `NtSetEventEx`, `NtSetInformationThread`
/// @note Win32 callers: `kernelbase!SleepConditionVariableCS`
using TFnRtlSleepConditionVariableCS = NtStatus(CBNT_NTAPI*)(
    RtlConditionVariable* conditionVariable,
    void* address,
    LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `RtlSleepConditionVariableCS` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSleepConditionVariableCS, NativeError> ResolveRtlSleepConditionVariableCS() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSleepConditionVariableCS>(s_cache, ModuleNames::NtDll, "RtlSleepConditionVariableCS");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSleepConditionVariableCS(
    RtlConditionVariable* conditionVariable,
    void* address,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveRtlSleepConditionVariableCS();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(conditionVariable, address, timeout);
}

/// @brief Exported ntdll routine `RtlSleepConditionVariableSRW` (PDB-IPI-verified, ordinal 1555, RVA 0x616A0).
/// @param rtlConditionVariable [in,out] Source type `PRTL_CONDITION_VARIABLE`.
/// @param rtlSrwlock [in,out,optional] Source type `PRTL_SRWLOCK`.
/// @param largeInteger [in,out] Source type `PLARGE_INTEGER`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Kernel path: `NtAlertThreadByThreadId`, `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!SleepConditionVariableSRW`
using TFnRtlSleepConditionVariableSRW = NtStatus(CBNT_NTAPI*)(
    RtlConditionVariable* rtlConditionVariable,
    RtlSrwLock* rtlSrwlock,
    LARGE_INTEGER* largeInteger,
    std::uint32_t flags);
/// @brief Dynamically resolves `RtlSleepConditionVariableSRW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSleepConditionVariableSRW, NativeError> ResolveRtlSleepConditionVariableSRW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSleepConditionVariableSRW>(s_cache, ModuleNames::NtDll, "RtlSleepConditionVariableSRW");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSleepConditionVariableSRW(
    RtlConditionVariable* rtlConditionVariable,
    RtlSrwLock* rtlSrwlock,
    LARGE_INTEGER* largeInteger,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlSleepConditionVariableSRW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rtlConditionVariable, rtlSrwlock, largeInteger, flags);
}

/// @brief Exported ntdll routine `RtlTraceDatabaseLock` (clean-room binary inference, ordinal 1587, RVA 0x14DAB0).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlTraceDatabaseLock = NtStatus(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `RtlTraceDatabaseLock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTraceDatabaseLock, NativeError> ResolveRtlTraceDatabaseLock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTraceDatabaseLock>(s_cache, ModuleNames::NtDll, "RtlTraceDatabaseLock");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlTraceDatabaseLock(void* objectPointer) noexcept
{
    const auto fn = ResolveRtlTraceDatabaseLock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer);
}

/// @brief Exported ntdll routine `RtlTryAcquirePebLock` (clean-room binary inference, ordinal 1590, RVA 0xF7210).
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlTryAcquirePebLock = NtBoolean(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlTryAcquirePebLock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTryAcquirePebLock, NativeError> ResolveRtlTryAcquirePebLock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTryAcquirePebLock>(s_cache, ModuleNames::NtDll, "RtlTryAcquirePebLock");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlTryAcquirePebLock() noexcept
{
    const auto fn = ResolveRtlTryAcquirePebLock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlTryAcquireSRWLockExclusive` (PDB-IPI-verified, ordinal 1591, RVA 0x62700).
/// @param rtlSrwlock [in,out,optional] Source type `PRTL_SRWLOCK`.
/// @return `std::uint8_t`.
using TFnRtlTryAcquireSRWLockExclusive = std::uint8_t(CBNT_NTAPI*)(RtlSrwLock* rtlSrwlock);
/// @brief Dynamically resolves `RtlTryAcquireSRWLockExclusive` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTryAcquireSRWLockExclusive, NativeError> ResolveRtlTryAcquireSRWLockExclusive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTryAcquireSRWLockExclusive>(s_cache, ModuleNames::NtDll, "RtlTryAcquireSRWLockExclusive");
}
[[nodiscard]] inline std::expected<std::uint8_t, NativeError> InvokeRtlTryAcquireSRWLockExclusive(RtlSrwLock* rtlSrwlock) noexcept
{
    const auto fn = ResolveRtlTryAcquireSRWLockExclusive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rtlSrwlock);
}

/// @brief Exported ntdll routine `RtlTryAcquireSRWLockShared` (PDB-IPI-verified, ordinal 1592, RVA 0x92B60).
/// @param rtlSrwlock [in,out] Source type `PRTL_SRWLOCK`.
/// @return `std::uint8_t`.
using TFnRtlTryAcquireSRWLockShared = std::uint8_t(CBNT_NTAPI*)(RtlSrwLock* rtlSrwlock);
/// @brief Dynamically resolves `RtlTryAcquireSRWLockShared` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTryAcquireSRWLockShared, NativeError> ResolveRtlTryAcquireSRWLockShared() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTryAcquireSRWLockShared>(s_cache, ModuleNames::NtDll, "RtlTryAcquireSRWLockShared");
}
[[nodiscard]] inline std::expected<std::uint8_t, NativeError> InvokeRtlTryAcquireSRWLockShared(RtlSrwLock* rtlSrwlock) noexcept
{
    const auto fn = ResolveRtlTryAcquireSRWLockShared();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rtlSrwlock);
}

/// @brief Exported ntdll routine `RtlTryConvertSRWLockSharedToExclusiveOrRelease` (clean-room binary inference, ordinal 1593, RVA 0x13FEB0).
/// @param srwLock [in,out] Source type `PRTL_SRWLOCK`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtSetInformationThread`
using TFnRtlTryConvertSRWLockSharedToExclusiveOrRelease = NtBoolean(CBNT_NTAPI*)(RtlSrwLock* srwLock);
/// @brief Dynamically resolves `RtlTryConvertSRWLockSharedToExclusiveOrRelease` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTryConvertSRWLockSharedToExclusiveOrRelease, NativeError> ResolveRtlTryConvertSRWLockSharedToExclusiveOrRelease() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTryConvertSRWLockSharedToExclusiveOrRelease>(s_cache, ModuleNames::NtDll, "RtlTryConvertSRWLockSharedToExclusiveOrRelease");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlTryConvertSRWLockSharedToExclusiveOrRelease(RtlSrwLock* srwLock) noexcept
{
    const auto fn = ResolveRtlTryConvertSRWLockSharedToExclusiveOrRelease();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(srwLock);
}

/// @brief Exported ntdll routine `RtlUpdateClonedSRWLock` (clean-room binary inference, ordinal 1637, RVA 0x10B330).
/// @param srwLock [in] Source type `ULONG_PTR`.
/// @param acquireLock [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlUpdateClonedSRWLock = void(CBNT_NTAPI*)(ULongPtr srwLock, ULongPtr acquireLock);
/// @brief Dynamically resolves `RtlUpdateClonedSRWLock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUpdateClonedSRWLock, NativeError> ResolveRtlUpdateClonedSRWLock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUpdateClonedSRWLock>(s_cache, ModuleNames::NtDll, "RtlUpdateClonedSRWLock");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlUpdateClonedSRWLock(ULongPtr srwLock, ULongPtr acquireLock) noexcept
{
    const auto fn = ResolveRtlUpdateClonedSRWLock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(srwLock, acquireLock);
    return {};
}

/// @brief Exported ntdll routine `RtlUpdateTimer` (clean-room binary inference, ordinal 1638, RVA 0xC33F0).
/// @param timerQueue [in,optional] Source type `HANDLE`.
/// @param timer [in,optional] Source type `HANDLE`.
/// @param dueTime [in] Source type `ULONG`.
/// @param period [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinueEx`, `NtQueryPerformanceCounter`, `NtSetInformationWorkerFactory`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!ChangeTimerQueueTimer`
using TFnRtlUpdateTimer = NtStatus(CBNT_NTAPI*)(
    NtHandle timerQueue,
    NtHandle timer,
    std::uint32_t dueTime,
    std::uint32_t period);
/// @brief Dynamically resolves `RtlUpdateTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUpdateTimer, NativeError> ResolveRtlUpdateTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUpdateTimer>(s_cache, ModuleNames::NtDll, "RtlUpdateTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUpdateTimer(
    NtHandle timerQueue,
    NtHandle timer,
    std::uint32_t dueTime,
    std::uint32_t period) noexcept
{
    const auto fn = ResolveRtlUpdateTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerQueue, timer, dueTime, period);
}

/// @brief Exported ntdll routine `RtlWaitOnAddress` (clean-room binary inference, ordinal 1657, RVA 0x889B0).
/// @param address [out] Source type `PVOID`.
/// @param compareAddress [in] Source type `PVOID`.
/// @param addressSize [in] Source type `SIZE_T`.
/// @param timeout [in,optional] Source type `PLARGE_INTEGER`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!WaitOnAddress`
using TFnRtlWaitOnAddress = NtStatus(CBNT_NTAPI*)(
    void* address,
    void* compareAddress,
    SizeT addressSize,
    LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `RtlWaitOnAddress` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWaitOnAddress, NativeError> ResolveRtlWaitOnAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWaitOnAddress>(s_cache, ModuleNames::NtDll, "RtlWaitOnAddress");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWaitOnAddress(
    void* address,
    void* compareAddress,
    SizeT addressSize,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveRtlWaitOnAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(address, compareAddress, addressSize, timeout);
}

/// @brief Exported ntdll routine `RtlWakeAddressAll` (clean-room binary inference, ordinal 1658, RVA 0x88460).
/// @param wakeAddressAllContext [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`
using TFnRtlWakeAddressAll = void(CBNT_NTAPI*)(ULongPtr wakeAddressAllContext);
/// @brief Dynamically resolves `RtlWakeAddressAll` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWakeAddressAll, NativeError> ResolveRtlWakeAddressAll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWakeAddressAll>(s_cache, ModuleNames::NtDll, "RtlWakeAddressAll");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlWakeAddressAll(ULongPtr wakeAddressAllContext) noexcept
{
    const auto fn = ResolveRtlWakeAddressAll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(wakeAddressAllContext);
    return {};
}

/// @brief Exported ntdll routine `RtlWakeAddressAllNoFence` (clean-room binary inference, ordinal 1659, RVA 0x14DFC0).
/// @param wakeAddressAllNoFenceContext [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`
using TFnRtlWakeAddressAllNoFence = void(CBNT_NTAPI*)(ULongPtr wakeAddressAllNoFenceContext);
/// @brief Dynamically resolves `RtlWakeAddressAllNoFence` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWakeAddressAllNoFence, NativeError> ResolveRtlWakeAddressAllNoFence() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWakeAddressAllNoFence>(s_cache, ModuleNames::NtDll, "RtlWakeAddressAllNoFence");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlWakeAddressAllNoFence(ULongPtr wakeAddressAllNoFenceContext) noexcept
{
    const auto fn = ResolveRtlWakeAddressAllNoFence();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(wakeAddressAllNoFenceContext);
    return {};
}

/// @brief Exported ntdll routine `RtlWakeAddressSingle` (clean-room binary inference, ordinal 1660, RVA 0xEE970).
/// @param wakeAddressSingleContext [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`
using TFnRtlWakeAddressSingle = void(CBNT_NTAPI*)(ULongPtr wakeAddressSingleContext);
/// @brief Dynamically resolves `RtlWakeAddressSingle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWakeAddressSingle, NativeError> ResolveRtlWakeAddressSingle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWakeAddressSingle>(s_cache, ModuleNames::NtDll, "RtlWakeAddressSingle");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlWakeAddressSingle(ULongPtr wakeAddressSingleContext) noexcept
{
    const auto fn = ResolveRtlWakeAddressSingle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(wakeAddressSingleContext);
    return {};
}

/// @brief Exported ntdll routine `RtlWakeAddressSingleNoFence` (clean-room binary inference, ordinal 1661, RVA 0x14DFD0).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`
using TFnRtlWakeAddressSingleNoFence = void(CBNT_NTAPI*)(ULongPtr parameter);
/// @brief Dynamically resolves `RtlWakeAddressSingleNoFence` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWakeAddressSingleNoFence, NativeError> ResolveRtlWakeAddressSingleNoFence() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWakeAddressSingleNoFence>(s_cache, ModuleNames::NtDll, "RtlWakeAddressSingleNoFence");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlWakeAddressSingleNoFence(ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlWakeAddressSingleNoFence();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(parameter);
    return {};
}

/// @brief Exported ntdll routine `RtlWakeAllConditionVariable` (PDB-IPI-verified, ordinal 1662, RVA 0x4CA50).
/// @param rtlConditionVariable [in,out] Source type `PRTL_CONDITION_VARIABLE`.
/// @return `void`.
/// @note Kernel path: `NtAlertThreadByThreadId`
using TFnRtlWakeAllConditionVariable = void(CBNT_NTAPI*)(RtlConditionVariable* rtlConditionVariable);
/// @brief Dynamically resolves `RtlWakeAllConditionVariable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWakeAllConditionVariable, NativeError> ResolveRtlWakeAllConditionVariable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWakeAllConditionVariable>(s_cache, ModuleNames::NtDll, "RtlWakeAllConditionVariable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlWakeAllConditionVariable(RtlConditionVariable* rtlConditionVariable) noexcept
{
    const auto fn = ResolveRtlWakeAllConditionVariable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(rtlConditionVariable);
    return {};
}

/// @brief Exported ntdll routine `RtlWakeConditionVariable` (clean-room binary inference, ordinal 1663, RVA 0x622B0).
/// @param conditionVariable [in,out] Source type `PRTL_CONDITION_VARIABLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadId`
using TFnRtlWakeConditionVariable = void(CBNT_NTAPI*)(RtlConditionVariable* conditionVariable);
/// @brief Dynamically resolves `RtlWakeConditionVariable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWakeConditionVariable, NativeError> ResolveRtlWakeConditionVariable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWakeConditionVariable>(s_cache, ModuleNames::NtDll, "RtlWakeConditionVariable");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlWakeConditionVariable(RtlConditionVariable* conditionVariable) noexcept
{
    const auto fn = ResolveRtlWakeConditionVariable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(conditionVariable);
    return {};
}

} // namespace CbNt::Native
