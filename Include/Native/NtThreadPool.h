#pragma once

/// @file NtThreadPool.h
/// @brief ntdll user-mode thread pool (Tp*) callback, work, wait, timer, I/O, and ALPC exports.
/// @note Contains 65 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
struct TpAlpc;
struct TpCallbackInstance;
struct TpCallbackEnvironV3;
using TpAlpcCallback = void(CBNT_NTAPI*)(TpCallbackInstance*, void*, TpAlpc*);
using TpAlpcCallbackEx = void(CBNT_NTAPI*)(TpCallbackInstance*, void*, TpAlpc*, void*);

/// @brief Exported ntdll routine `TpAllocAlpcCompletion` (manual-audited, ordinal 1758, RVA 0xC3C40).
/// @param alpcReturn [out] Source type `PTP_ALPC*`.
/// @param portHandle [in] Source type `HANDLE`.
/// @param callback [in] Source type `PTP_ALPC_CALLBACK`.
/// @param context [in,optional] Source type `PVOID`.
/// @param callbackEnviron [in,optional] Source type `PTP_CALLBACK_ENVIRON`.
/// @return `NtStatus`.
/// @note Binds an ALPC port to the thread pool and installs a three-argument callback. This form does not enable completion-list registration.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAlpcSetInformation`, `NtClose`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtSetInformationWorkerFactory`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnTpAllocAlpcCompletion = NtStatus(CBNT_NTAPI*)(
    TpAlpc** alpcReturn,
    NtHandle portHandle,
    TpAlpcCallback callback,
    void* context,
    TpCallbackEnvironV3* callbackEnviron);
/// @brief Dynamically resolves `TpAllocAlpcCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpAllocAlpcCompletion, NativeError> ResolveTpAllocAlpcCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpAllocAlpcCompletion>(s_cache, ModuleNames::NtDll, "TpAllocAlpcCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpAllocAlpcCompletion(
    TpAlpc** alpcReturn,
    NtHandle portHandle,
    TpAlpcCallback callback,
    void* context,
    TpCallbackEnvironV3* callbackEnviron) noexcept
{
    const auto fn = ResolveTpAllocAlpcCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(alpcReturn, portHandle, callback, context, callbackEnviron);
}

/// @brief Exported ntdll routine `TpAllocAlpcCompletionEx` (manual-audited, ordinal 1759, RVA 0xC3D40).
/// @param alpcReturn [out] Source type `PTP_ALPC*`.
/// @param portHandle [in] Source type `HANDLE`.
/// @param callback [in] Source type `PTP_ALPC_CALLBACK_EX`.
/// @param context [in,optional] Source type `PVOID`.
/// @param callbackEnviron [in,optional] Source type `PTP_CALLBACK_ENVIRON`.
/// @return `NtStatus`.
/// @note Creates an extended ALPC work item, binds the port to the pool and enables completion-list registration.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAlpcSetInformation`, `NtClose`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtSetInformationWorkerFactory`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnTpAllocAlpcCompletionEx = NtStatus(CBNT_NTAPI*)(
    TpAlpc** alpcReturn,
    NtHandle portHandle,
    TpAlpcCallbackEx callback,
    void* context,
    TpCallbackEnvironV3* callbackEnviron);
/// @brief Dynamically resolves `TpAllocAlpcCompletionEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpAllocAlpcCompletionEx, NativeError> ResolveTpAllocAlpcCompletionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpAllocAlpcCompletionEx>(s_cache, ModuleNames::NtDll, "TpAllocAlpcCompletionEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpAllocAlpcCompletionEx(
    TpAlpc** alpcReturn,
    NtHandle portHandle,
    TpAlpcCallbackEx callback,
    void* context,
    TpCallbackEnvironV3* callbackEnviron) noexcept
{
    const auto fn = ResolveTpAllocAlpcCompletionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(alpcReturn, portHandle, callback, context, callbackEnviron);
}

/// @brief Exported ntdll routine `TpAllocCleanupGroup` (clean-room binary inference, ordinal 1760, RVA 0xF8980).
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnTpAllocCleanupGroup = NtStatus(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `TpAllocCleanupGroup` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpAllocCleanupGroup, NativeError> ResolveTpAllocCleanupGroup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpAllocCleanupGroup>(s_cache, ModuleNames::NtDll, "TpAllocCleanupGroup");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpAllocCleanupGroup(void* outputPointer) noexcept
{
    const auto fn = ResolveTpAllocCleanupGroup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Exported ntdll routine `TpAllocIoCompletion` (clean-room binary inference, ordinal 1761, RVA 0xC4090).
/// @param outputPointer [out] Source type `PVOID`.
/// @param fl [in] Source type `HANDLE`.
/// @param tppCleanupGroupMember [in,out] Source type `PVOID`.
/// @param pfnio [in] Source type `PVOID`.
/// @param pcbe [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtQueryPerformanceCounter`, `NtQuerySystemInformationEx`, `NtSetInformationFile`, `NtSetInformationThread`, `NtSetInformationWorkerFactory`, `NtShutdownWorkerFactory`
/// @note Win32 callers: `kernelbase!CreateThreadpoolIo`
using TFnTpAllocIoCompletion = NtStatus(CBNT_NTAPI*)(
    void* outputPointer,
    NtHandle fl,
    void* tppCleanupGroupMember,
    void* pfnio,
    void* pcbe);
/// @brief Dynamically resolves `TpAllocIoCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpAllocIoCompletion, NativeError> ResolveTpAllocIoCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpAllocIoCompletion>(s_cache, ModuleNames::NtDll, "TpAllocIoCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpAllocIoCompletion(
    void* outputPointer,
    NtHandle fl,
    void* tppCleanupGroupMember,
    void* pfnio,
    void* pcbe) noexcept
{
    const auto fn = ResolveTpAllocIoCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, fl, tppCleanupGroupMember, pfnio, pcbe);
}

/// @brief Exported ntdll routine `TpAllocJobNotification` (clean-room binary inference, ordinal 1762, RVA 0xC39F0).
/// @param outputPointer [out] Source type `PVOID`.
/// @param jobObjectHandle [in] Source type `HANDLE`.
/// @param callback [in] Source type `ULONG_PTR`.
/// @param context [in] Source type `ULONG_PTR`.
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtQueryPerformanceCounter`, `NtSetInformationJobObject`, `NtSetInformationThread`, `NtSetInformationWorkerFactory`, `NtShutdownWorkerFactory`, `NtTerminateProcess`
using TFnTpAllocJobNotification = NtStatus(CBNT_NTAPI*)(
    void* outputPointer,
    NtHandle jobObjectHandle,
    ULongPtr callback,
    ULongPtr context,
    void* objectPointer);
/// @brief Dynamically resolves `TpAllocJobNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpAllocJobNotification, NativeError> ResolveTpAllocJobNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpAllocJobNotification>(s_cache, ModuleNames::NtDll, "TpAllocJobNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpAllocJobNotification(
    void* outputPointer,
    NtHandle jobObjectHandle,
    ULongPtr callback,
    ULongPtr context,
    void* objectPointer) noexcept
{
    const auto fn = ResolveTpAllocJobNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, jobObjectHandle, callback, context, objectPointer);
}

/// @brief Exported ntdll routine `TpAllocPool` (clean-room binary inference, ordinal 1763, RVA 0xF9090).
/// @param poolReturn [in] Source type `ULONG_PTR`.
/// @param reserved [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateIoCompletion`, `NtCreateWorkerFactory`, `NtSetInformationWorkerFactory`
/// @note Win32 callers: `kernel32!CreateThreadpool`, `kernelbase!CreateThreadpool`
using TFnTpAllocPool = NtStatus(CBNT_NTAPI*)(ULongPtr poolReturn, void* reserved);
/// @brief Dynamically resolves `TpAllocPool` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpAllocPool, NativeError> ResolveTpAllocPool() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpAllocPool>(s_cache, ModuleNames::NtDll, "TpAllocPool");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpAllocPool(ULongPtr poolReturn, void* reserved) noexcept
{
    const auto fn = ResolveTpAllocPool();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(poolReturn, reserved);
}

/// @brief Exported ntdll routine `TpAllocTimer` (clean-room binary inference, ordinal 1764, RVA 0x7B150).
/// @param workerFactoryInformation [out] Source type `PVOID`.
/// @param pfnti [in] Source type `PVOID`.
/// @param pv [in] Source type `PVOID`.
/// @param pcbe [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtSetInformationWorkerFactory`, `NtShutdownWorkerFactory`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernel32!CreateThreadpoolTimer`, `kernelbase!CreateThreadpoolTimer`
using TFnTpAllocTimer = NtStatus(CBNT_NTAPI*)(void* workerFactoryInformation, void* pfnti, void* pv, void* pcbe);
/// @brief Dynamically resolves `TpAllocTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpAllocTimer, NativeError> ResolveTpAllocTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpAllocTimer>(s_cache, ModuleNames::NtDll, "TpAllocTimer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpAllocTimer(void* workerFactoryInformation, void* pfnti, void* pv, void* pcbe) noexcept
{
    const auto fn = ResolveTpAllocTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryInformation, pfnti, pv, pcbe);
}

/// @brief Exported ntdll routine `TpAllocWait` (clean-room binary inference, ordinal 1765, RVA 0x7ADC0).
/// @param workerFactoryInformation [out] Source type `PVOID`.
/// @param pfnwa [in] Source type `PVOID`.
/// @param pv [in] Source type `PVOID`.
/// @param pcbe [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtCreateWaitCompletionPacket`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtSetInformationWorkerFactory`, `NtShutdownWorkerFactory`, `NtTerminateProcess`
/// @note Win32 callers: `kernel32!CreateThreadpoolWait`, `kernelbase!CreateThreadpoolWait`
using TFnTpAllocWait = NtStatus(CBNT_NTAPI*)(void* workerFactoryInformation, void* pfnwa, void* pv, void* pcbe);
/// @brief Dynamically resolves `TpAllocWait` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpAllocWait, NativeError> ResolveTpAllocWait() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpAllocWait>(s_cache, ModuleNames::NtDll, "TpAllocWait");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpAllocWait(void* workerFactoryInformation, void* pfnwa, void* pv, void* pcbe) noexcept
{
    const auto fn = ResolveTpAllocWait();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workerFactoryInformation, pfnwa, pv, pcbe);
}

/// @brief Exported ntdll routine `TpAllocWork` (clean-room binary inference, ordinal 1766, RVA 0x7B3C0).
/// @param workReturn [out] Source type `PVOID*`.
/// @param callback [in] Source type `PVOID`.
/// @param context [in,optional] Source type `PVOID`.
/// @param callbackEnviron [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtSetInformationWorkerFactory`, `NtShutdownWorkerFactory`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernel32!CreateThreadpoolWork`, `kernelbase!CreateThreadpoolWork`
using TFnTpAllocWork = NtStatus(CBNT_NTAPI*)(void** workReturn, void* callback, void* context, void* callbackEnviron);
/// @brief Dynamically resolves `TpAllocWork` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpAllocWork, NativeError> ResolveTpAllocWork() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpAllocWork>(s_cache, ModuleNames::NtDll, "TpAllocWork");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpAllocWork(void** workReturn, void* callback, void* context, void* callbackEnviron) noexcept
{
    const auto fn = ResolveTpAllocWork();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workReturn, callback, context, callbackEnviron);
}

/// @brief Exported ntdll routine `TpAlpcRegisterCompletionList` (manual-audited, ordinal 1767, RVA 0xEDA90).
/// @param alpc [in] Source type `PTP_ALPC`.
/// @return `void`.
/// @note Enables completion-list processing on an extended ALPC work item. The routine resets the concurrency estimate and recalculates the port limit.
/// @note Kernel path: `NtAlpcSetInformation`
using TFnTpAlpcRegisterCompletionList = void(CBNT_NTAPI*)(TpAlpc* alpc);
/// @brief Dynamically resolves `TpAlpcRegisterCompletionList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpAlpcRegisterCompletionList, NativeError> ResolveTpAlpcRegisterCompletionList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpAlpcRegisterCompletionList>(s_cache, ModuleNames::NtDll, "TpAlpcRegisterCompletionList");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpAlpcRegisterCompletionList(TpAlpc* alpc) noexcept
{
    const auto fn = ResolveTpAlpcRegisterCompletionList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(alpc);
    return {};
}

/// @brief Exported ntdll routine `TpAlpcUnregisterCompletionList` (manual-audited, ordinal 1768, RVA 0xC2750).
/// @param alpc [in] Source type `PTP_ALPC`.
/// @return `void`.
/// @note Clears the completion-list registration on an extended ALPC item without releasing it or closing its port.
using TFnTpAlpcUnregisterCompletionList = void(CBNT_NTAPI*)(TpAlpc* alpc);
/// @brief Dynamically resolves `TpAlpcUnregisterCompletionList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpAlpcUnregisterCompletionList, NativeError> ResolveTpAlpcUnregisterCompletionList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpAlpcUnregisterCompletionList>(s_cache, ModuleNames::NtDll, "TpAlpcUnregisterCompletionList");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpAlpcUnregisterCompletionList(TpAlpc* alpc) noexcept
{
    const auto fn = ResolveTpAlpcUnregisterCompletionList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(alpc);
    return {};
}

/// @brief Exported ntdll routine `TpCallbackDetectedUnrecoverableError` (clean-room binary inference, ordinal 1769, RVA 0x15FDD0).
/// @param instance [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnTpCallbackDetectedUnrecoverableError = NtStatus(CBNT_NTAPI*)(ULongPtr instance);
/// @brief Dynamically resolves `TpCallbackDetectedUnrecoverableError` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpCallbackDetectedUnrecoverableError, NativeError> ResolveTpCallbackDetectedUnrecoverableError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpCallbackDetectedUnrecoverableError>(s_cache, ModuleNames::NtDll, "TpCallbackDetectedUnrecoverableError");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpCallbackDetectedUnrecoverableError(ULongPtr instance) noexcept
{
    const auto fn = ResolveTpCallbackDetectedUnrecoverableError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instance);
}

/// @brief Exported ntdll routine `TpCallbackIndependent` (clean-room binary inference, ordinal 1770, RVA 0xD7020).
/// @param outputStruct [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlpcSetInformation`, `NtSetInformationWorkerFactory`
using TFnTpCallbackIndependent = NtStatus(CBNT_NTAPI*)(void* outputStruct);
/// @brief Dynamically resolves `TpCallbackIndependent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpCallbackIndependent, NativeError> ResolveTpCallbackIndependent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpCallbackIndependent>(s_cache, ModuleNames::NtDll, "TpCallbackIndependent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpCallbackIndependent(void* outputStruct) noexcept
{
    const auto fn = ResolveTpCallbackIndependent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputStruct);
}

/// @brief Exported ntdll routine `TpCallbackLeaveCriticalSectionOnCompletion` (clean-room binary inference, ordinal 1771, RVA 0x108490).
/// @param instance [in] Source type `ULONG_PTR`.
/// @param pcs [in] Source type `const void*`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnTpCallbackLeaveCriticalSectionOnCompletion = void(CBNT_NTAPI*)(ULongPtr instance, const void* pcs);
/// @brief Dynamically resolves `TpCallbackLeaveCriticalSectionOnCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpCallbackLeaveCriticalSectionOnCompletion, NativeError> ResolveTpCallbackLeaveCriticalSectionOnCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpCallbackLeaveCriticalSectionOnCompletion>(s_cache, ModuleNames::NtDll, "TpCallbackLeaveCriticalSectionOnCompletion");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpCallbackLeaveCriticalSectionOnCompletion(ULongPtr instance, const void* pcs) noexcept
{
    const auto fn = ResolveTpCallbackLeaveCriticalSectionOnCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(instance, pcs);
    return {};
}

/// @brief Exported ntdll routine `TpCallbackMayRunLong` (clean-room binary inference, ordinal 1772, RVA 0x23290).
/// @param pci [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtSetInformationWorkerFactory`
/// @note Win32 callers: `kernel32!CallbackMayRunLong`, `kernelbase!CallbackMayRunLong`
using TFnTpCallbackMayRunLong = NtStatus(CBNT_NTAPI*)(void* pci);
/// @brief Dynamically resolves `TpCallbackMayRunLong` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpCallbackMayRunLong, NativeError> ResolveTpCallbackMayRunLong() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpCallbackMayRunLong>(s_cache, ModuleNames::NtDll, "TpCallbackMayRunLong");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpCallbackMayRunLong(void* pci) noexcept
{
    const auto fn = ResolveTpCallbackMayRunLong();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pci);
}

/// @brief Exported ntdll routine `TpCallbackReleaseMutexOnCompletion` (clean-room binary inference, ordinal 1773, RVA 0x15FE00).
/// @param instance [in] Source type `ULONG_PTR`.
/// @param mut [in] Source type `HANDLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnTpCallbackReleaseMutexOnCompletion = void(CBNT_NTAPI*)(ULongPtr instance, NtHandle mut);
/// @brief Dynamically resolves `TpCallbackReleaseMutexOnCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpCallbackReleaseMutexOnCompletion, NativeError> ResolveTpCallbackReleaseMutexOnCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpCallbackReleaseMutexOnCompletion>(s_cache, ModuleNames::NtDll, "TpCallbackReleaseMutexOnCompletion");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpCallbackReleaseMutexOnCompletion(ULongPtr instance, NtHandle mut) noexcept
{
    const auto fn = ResolveTpCallbackReleaseMutexOnCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(instance, mut);
    return {};
}

/// @brief Exported ntdll routine `TpCallbackReleaseSemaphoreOnCompletion` (clean-room binary inference, ordinal 1774, RVA 0x15FE40).
/// @param instance [in] Source type `ULONG_PTR`.
/// @param sem [in] Source type `HANDLE`.
/// @param crel [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnTpCallbackReleaseSemaphoreOnCompletion = void(CBNT_NTAPI*)(ULongPtr instance, NtHandle sem, std::uint32_t crel);
/// @brief Dynamically resolves `TpCallbackReleaseSemaphoreOnCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpCallbackReleaseSemaphoreOnCompletion, NativeError> ResolveTpCallbackReleaseSemaphoreOnCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpCallbackReleaseSemaphoreOnCompletion>(s_cache, ModuleNames::NtDll, "TpCallbackReleaseSemaphoreOnCompletion");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpCallbackReleaseSemaphoreOnCompletion(ULongPtr instance, NtHandle sem, std::uint32_t crel) noexcept
{
    const auto fn = ResolveTpCallbackReleaseSemaphoreOnCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(instance, sem, crel);
    return {};
}

/// @brief Exported ntdll routine `TpCallbackSendAlpcMessageOnCompletion` (manual-audited, ordinal 1775, RVA 0x310D0).
/// @param instance [in,out] Source type `PTP_CALLBACK_INSTANCE`.
/// @param portHandle [in] Source type `HANDLE`.
/// @param flags [in] Source type `ULONG`.
/// @param message [in] Source type `PCPORT_MESSAGE`.
/// @return `NtStatus`.
/// @note Copies a message for transmission when the current ALPC callback completes. The port must match the instance and only one send can be pending.
using TFnTpCallbackSendAlpcMessageOnCompletion = NtStatus(CBNT_NTAPI*)(
    TpCallbackInstance* instance,
    NtHandle portHandle,
    std::uint32_t flags,
    const PortMessage* message);
/// @brief Dynamically resolves `TpCallbackSendAlpcMessageOnCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpCallbackSendAlpcMessageOnCompletion, NativeError> ResolveTpCallbackSendAlpcMessageOnCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpCallbackSendAlpcMessageOnCompletion>(s_cache, ModuleNames::NtDll, "TpCallbackSendAlpcMessageOnCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpCallbackSendAlpcMessageOnCompletion(
    TpCallbackInstance* instance,
    NtHandle portHandle,
    std::uint32_t flags,
    const PortMessage* message) noexcept
{
    const auto fn = ResolveTpCallbackSendAlpcMessageOnCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instance, portHandle, flags, message);
}

/// @brief Exported ntdll routine `TpCallbackSendPendingAlpcMessage` (manual-audited, ordinal 1776, RVA 0xE26A0).
/// @param instance [in,out] Source type `PTP_CALLBACK_INSTANCE`.
/// @return `NtStatus`.
/// @note Sends the copy queued on an ALPC callback by TpCallbackSendAlpcMessageOnCompletion and clears its pending bit.
/// @note Kernel path: `NtAlpcSendWaitReceivePort`
using TFnTpCallbackSendPendingAlpcMessage = NtStatus(CBNT_NTAPI*)(TpCallbackInstance* instance);
/// @brief Dynamically resolves `TpCallbackSendPendingAlpcMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpCallbackSendPendingAlpcMessage, NativeError> ResolveTpCallbackSendPendingAlpcMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpCallbackSendPendingAlpcMessage>(s_cache, ModuleNames::NtDll, "TpCallbackSendPendingAlpcMessage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpCallbackSendPendingAlpcMessage(TpCallbackInstance* instance) noexcept
{
    const auto fn = ResolveTpCallbackSendPendingAlpcMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instance);
}

/// @brief Exported ntdll routine `TpCallbackSetEventOnCompletion` (clean-room binary inference, ordinal 1777, RVA 0x103EB0).
/// @param tpCallbackInstance [in,out] Source type `PVOID`.
/// @param evt [in] Source type `HANDLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnTpCallbackSetEventOnCompletion = void(CBNT_NTAPI*)(void* tpCallbackInstance, NtHandle evt);
/// @brief Dynamically resolves `TpCallbackSetEventOnCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpCallbackSetEventOnCompletion, NativeError> ResolveTpCallbackSetEventOnCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpCallbackSetEventOnCompletion>(s_cache, ModuleNames::NtDll, "TpCallbackSetEventOnCompletion");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpCallbackSetEventOnCompletion(void* tpCallbackInstance, NtHandle evt) noexcept
{
    const auto fn = ResolveTpCallbackSetEventOnCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(tpCallbackInstance, evt);
    return {};
}

/// @brief Exported ntdll routine `TpCallbackUnloadDllOnCompletion` (clean-room binary inference, ordinal 1778, RVA 0xC2260).
/// @param instance [in] Source type `ULONG_PTR`.
/// @param mod [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnTpCallbackUnloadDllOnCompletion = void(CBNT_NTAPI*)(ULongPtr instance, void* mod);
/// @brief Dynamically resolves `TpCallbackUnloadDllOnCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpCallbackUnloadDllOnCompletion, NativeError> ResolveTpCallbackUnloadDllOnCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpCallbackUnloadDllOnCompletion>(s_cache, ModuleNames::NtDll, "TpCallbackUnloadDllOnCompletion");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpCallbackUnloadDllOnCompletion(ULongPtr instance, void* mod) noexcept
{
    const auto fn = ResolveTpCallbackUnloadDllOnCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(instance, mod);
    return {};
}

/// @brief Exported ntdll routine `TpCancelAsyncIoOperation` (clean-room binary inference, ordinal 1779, RVA 0xE9120).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnTpCancelAsyncIoOperation = void(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `TpCancelAsyncIoOperation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpCancelAsyncIoOperation, NativeError> ResolveTpCancelAsyncIoOperation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpCancelAsyncIoOperation>(s_cache, ModuleNames::NtDll, "TpCancelAsyncIoOperation");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpCancelAsyncIoOperation(void* objectPointer) noexcept
{
    const auto fn = ResolveTpCancelAsyncIoOperation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer);
    return {};
}

/// @brief Exported ntdll routine `TpCaptureCaller` (clean-room binary inference, ordinal 1780, RVA 0xEAE80).
/// @param callerContext [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!SetThreadAffinityMask`, `kernelbase!SetThreadPriority`
using TFnTpCaptureCaller = ULongPtr(CBNT_NTAPI*)(ULongPtr callerContext);
/// @brief Dynamically resolves `TpCaptureCaller` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpCaptureCaller, NativeError> ResolveTpCaptureCaller() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpCaptureCaller>(s_cache, ModuleNames::NtDll, "TpCaptureCaller");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeTpCaptureCaller(ULongPtr callerContext) noexcept
{
    const auto fn = ResolveTpCaptureCaller();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(callerContext);
}

/// @brief Exported ntdll routine `TpCheckTerminateWorker` (clean-room binary inference, ordinal 1781, RVA 0xC9950).
/// @param thread [in] Source type `HANDLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtContinue`, `NtContinueEx`, `NtDuplicateObject`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryInformationThread`, `NtQueryPerformanceCounter`
/// @note Win32 callers: `kernelbase!TerminateThread`
using TFnTpCheckTerminateWorker = void(CBNT_NTAPI*)(NtHandle thread);
/// @brief Dynamically resolves `TpCheckTerminateWorker` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpCheckTerminateWorker, NativeError> ResolveTpCheckTerminateWorker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpCheckTerminateWorker>(s_cache, ModuleNames::NtDll, "TpCheckTerminateWorker");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpCheckTerminateWorker(NtHandle thread) noexcept
{
    const auto fn = ResolveTpCheckTerminateWorker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(thread);
    return {};
}

/// @brief Exported ntdll routine `TpDbgDumpHeapUsage` (clean-room binary inference, ordinal 1782, RVA 0x15FE80).
/// @param dbgDumpHeapUsageContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtTraceEvent`
using TFnTpDbgDumpHeapUsage = ULongPtr(CBNT_NTAPI*)(
    ULongPtr dbgDumpHeapUsageContext,
    ULongPtr parameter,
    ULongPtr parameter2);
/// @brief Dynamically resolves `TpDbgDumpHeapUsage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpDbgDumpHeapUsage, NativeError> ResolveTpDbgDumpHeapUsage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpDbgDumpHeapUsage>(s_cache, ModuleNames::NtDll, "TpDbgDumpHeapUsage");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeTpDbgDumpHeapUsage(
    ULongPtr dbgDumpHeapUsageContext,
    ULongPtr parameter,
    ULongPtr parameter2) noexcept
{
    const auto fn = ResolveTpDbgDumpHeapUsage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dbgDumpHeapUsageContext, parameter, parameter2);
}

/// @brief Exported ntdll routine `TpDbgSetLogRoutine` (manual-audited, ordinal 1783, RVA 0xFA5F0).
/// @param logRoutine [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note ICF-folded 3-byte no-op stub at RVA 0xFA5F0 on native x64 Build 26340.
using TFnTpDbgSetLogRoutine = void(CBNT_NTAPI*)(void* logRoutine);
/// @brief Dynamically resolves `TpDbgSetLogRoutine` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpDbgSetLogRoutine, NativeError> ResolveTpDbgSetLogRoutine() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpDbgSetLogRoutine>(s_cache, ModuleNames::NtDll, "TpDbgSetLogRoutine");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpDbgSetLogRoutine(void* logRoutine) noexcept
{
    const auto fn = ResolveTpDbgSetLogRoutine();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(logRoutine);
    return {};
}

/// @brief Exported ntdll routine `TpDisablePoolCallbackChecks` (clean-room binary inference, ordinal 1784, RVA 0x106420).
/// @param poolCallbackChecksEnabled [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnTpDisablePoolCallbackChecks = NtStatus(CBNT_NTAPI*)(ULongPtr poolCallbackChecksEnabled);
/// @brief Dynamically resolves `TpDisablePoolCallbackChecks` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpDisablePoolCallbackChecks, NativeError> ResolveTpDisablePoolCallbackChecks() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpDisablePoolCallbackChecks>(s_cache, ModuleNames::NtDll, "TpDisablePoolCallbackChecks");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpDisablePoolCallbackChecks(ULongPtr poolCallbackChecksEnabled) noexcept
{
    const auto fn = ResolveTpDisablePoolCallbackChecks();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(poolCallbackChecksEnabled);
}

/// @brief Exported ntdll routine `TpDisassociateCallback` (clean-room binary inference, ordinal 1785, RVA 0xF61D0).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnTpDisassociateCallback = void(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `TpDisassociateCallback` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpDisassociateCallback, NativeError> ResolveTpDisassociateCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpDisassociateCallback>(s_cache, ModuleNames::NtDll, "TpDisassociateCallback");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpDisassociateCallback(void* objectPointer) noexcept
{
    const auto fn = ResolveTpDisassociateCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer);
    return {};
}

/// @brief Exported ntdll routine `TpIsTimerSet` (clean-room binary inference, ordinal 1786, RVA 0x75D40).
/// @param timer [in] Source type `PVOID`.
/// @return `std::int32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnTpIsTimerSet = std::int32_t(CBNT_NTAPI*)(void* timer);
/// @brief Dynamically resolves `TpIsTimerSet` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpIsTimerSet, NativeError> ResolveTpIsTimerSet() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpIsTimerSet>(s_cache, ModuleNames::NtDll, "TpIsTimerSet");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeTpIsTimerSet(void* timer) noexcept
{
    const auto fn = ResolveTpIsTimerSet();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timer);
}

/// @brief Exported ntdll routine `TpPostWork` (clean-room binary inference, ordinal 1787, RVA 0xE0A30).
/// @param work [in,out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `ntdll!RtlRaiseCustomSystemEventTrigger`
using TFnTpPostWork = void(CBNT_NTAPI*)(void* work);
/// @brief Dynamically resolves `TpPostWork` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpPostWork, NativeError> ResolveTpPostWork() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpPostWork>(s_cache, ModuleNames::NtDll, "TpPostWork");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpPostWork(void* work) noexcept
{
    const auto fn = ResolveTpPostWork();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(work);
    return {};
}

/// @brief Exported ntdll routine `TpQueryPoolStackInformation` (clean-room binary inference, ordinal 1788, RVA 0x15FCC0).
/// @param ptpp [in] Source type `PVOID`.
/// @param ptpsi [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationWorkerFactory`
/// @note Win32 callers: `kernel32!QueryThreadpoolStackInformation`, `kernelbase!QueryThreadpoolStackInformation`
using TFnTpQueryPoolStackInformation = NtStatus(CBNT_NTAPI*)(void* ptpp, void* ptpsi);
/// @brief Dynamically resolves `TpQueryPoolStackInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpQueryPoolStackInformation, NativeError> ResolveTpQueryPoolStackInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpQueryPoolStackInformation>(s_cache, ModuleNames::NtDll, "TpQueryPoolStackInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpQueryPoolStackInformation(void* ptpp, void* ptpsi) noexcept
{
    const auto fn = ResolveTpQueryPoolStackInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ptpp, ptpsi);
}

/// @brief Exported ntdll routine `TpReleaseAlpcCompletion` (manual-audited, ordinal 1789, RVA 0xC2960).
/// @param alpc [in] Source type `PTP_ALPC`.
/// @return `void`.
/// @note Releases the caller's reference to an ALPC work item. The final release disposes of the thread pool binding. Do not reuse the item afterwards.
using TFnTpReleaseAlpcCompletion = void(CBNT_NTAPI*)(TpAlpc* alpc);
/// @brief Dynamically resolves `TpReleaseAlpcCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpReleaseAlpcCompletion, NativeError> ResolveTpReleaseAlpcCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpReleaseAlpcCompletion>(s_cache, ModuleNames::NtDll, "TpReleaseAlpcCompletion");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpReleaseAlpcCompletion(TpAlpc* alpc) noexcept
{
    const auto fn = ResolveTpReleaseAlpcCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(alpc);
    return {};
}

/// @brief Exported ntdll routine `TpReleaseCleanupGroup` (clean-room binary inference, ordinal 1790, RVA 0x1009C0).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnTpReleaseCleanupGroup = void(CBNT_NTAPI*)(void* baseAddress);
/// @brief Dynamically resolves `TpReleaseCleanupGroup` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpReleaseCleanupGroup, NativeError> ResolveTpReleaseCleanupGroup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpReleaseCleanupGroup>(s_cache, ModuleNames::NtDll, "TpReleaseCleanupGroup");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpReleaseCleanupGroup(void* baseAddress) noexcept
{
    const auto fn = ResolveTpReleaseCleanupGroup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(baseAddress);
    return {};
}

/// @brief Exported ntdll routine `TpReleaseCleanupGroupMembers` (clean-room binary inference, ordinal 1791, RVA 0xC2430).
/// @param cleanupGroup [in,out] Source type `PVOID`.
/// @param cancelPendingCallbacks [in] Source type `LONG`.
/// @param cleanupParameter [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnTpReleaseCleanupGroupMembers = void(CBNT_NTAPI*)(
    void* cleanupGroup,
    std::int32_t cancelPendingCallbacks,
    void* cleanupParameter);
/// @brief Dynamically resolves `TpReleaseCleanupGroupMembers` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpReleaseCleanupGroupMembers, NativeError> ResolveTpReleaseCleanupGroupMembers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpReleaseCleanupGroupMembers>(s_cache, ModuleNames::NtDll, "TpReleaseCleanupGroupMembers");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpReleaseCleanupGroupMembers(
    void* cleanupGroup,
    std::int32_t cancelPendingCallbacks,
    void* cleanupParameter) noexcept
{
    const auto fn = ResolveTpReleaseCleanupGroupMembers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(cleanupGroup, cancelPendingCallbacks, cleanupParameter);
    return {};
}

/// @brief Exported ntdll routine `TpReleaseIoCompletion` (clean-room binary inference, ordinal 1792, RVA 0xC2AD0).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnTpReleaseIoCompletion = void(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `TpReleaseIoCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpReleaseIoCompletion, NativeError> ResolveTpReleaseIoCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpReleaseIoCompletion>(s_cache, ModuleNames::NtDll, "TpReleaseIoCompletion");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpReleaseIoCompletion(void* objectPointer) noexcept
{
    const auto fn = ResolveTpReleaseIoCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer);
    return {};
}

/// @brief Exported ntdll routine `TpReleaseJobNotification` (clean-room binary inference, ordinal 1793, RVA 0xC2800).
/// @param outputStruct [out] Source type `PVOID`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationJobObject`, `NtSetInformationJobObject`
using TFnTpReleaseJobNotification = ULongPtr(CBNT_NTAPI*)(void* outputStruct);
/// @brief Dynamically resolves `TpReleaseJobNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpReleaseJobNotification, NativeError> ResolveTpReleaseJobNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpReleaseJobNotification>(s_cache, ModuleNames::NtDll, "TpReleaseJobNotification");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeTpReleaseJobNotification(void* outputStruct) noexcept
{
    const auto fn = ResolveTpReleaseJobNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputStruct);
}

/// @brief Exported ntdll routine `TpReleasePool` (clean-room binary inference, ordinal 1794, RVA 0xF91C0).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnTpReleasePool = void(CBNT_NTAPI*)(void* baseAddress);
/// @brief Dynamically resolves `TpReleasePool` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpReleasePool, NativeError> ResolveTpReleasePool() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpReleasePool>(s_cache, ModuleNames::NtDll, "TpReleasePool");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpReleasePool(void* baseAddress) noexcept
{
    const auto fn = ResolveTpReleasePool();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(baseAddress);
    return {};
}

/// @brief Exported ntdll routine `TpReleaseTimer` (PDB-IPI-verified, ordinal 1795, RVA 0x750A0).
/// @param tpTimer [in,out] Source type `PVOID`.
/// @return `void`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnTpReleaseTimer = void(CBNT_NTAPI*)(void* tpTimer);
/// @brief Dynamically resolves `TpReleaseTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpReleaseTimer, NativeError> ResolveTpReleaseTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpReleaseTimer>(s_cache, ModuleNames::NtDll, "TpReleaseTimer");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpReleaseTimer(void* tpTimer) noexcept
{
    const auto fn = ResolveTpReleaseTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(tpTimer);
    return {};
}

/// @brief Exported ntdll routine `TpReleaseWait` (clean-room binary inference, ordinal 1796, RVA 0x7A6F0).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtCancelWaitCompletionPacket`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnTpReleaseWait = void(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `TpReleaseWait` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpReleaseWait, NativeError> ResolveTpReleaseWait() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpReleaseWait>(s_cache, ModuleNames::NtDll, "TpReleaseWait");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpReleaseWait(void* objectPointer) noexcept
{
    const auto fn = ResolveTpReleaseWait();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer);
    return {};
}

/// @brief Exported ntdll routine `TpReleaseWork` (clean-room binary inference, ordinal 1797, RVA 0x764D0).
/// @param work [in,out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnTpReleaseWork = void(CBNT_NTAPI*)(void* work);
/// @brief Dynamically resolves `TpReleaseWork` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpReleaseWork, NativeError> ResolveTpReleaseWork() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpReleaseWork>(s_cache, ModuleNames::NtDll, "TpReleaseWork");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpReleaseWork(void* work) noexcept
{
    const auto fn = ResolveTpReleaseWork();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(work);
    return {};
}

/// @brief Exported ntdll routine `TpSetDefaultPoolMaxThreads` (clean-room binary inference, ordinal 1798, RVA 0xEB040).
/// @param flags [in,optional] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtSetInformationWorkerFactory`, `NtTraceEvent`
using TFnTpSetDefaultPoolMaxThreads = void(CBNT_NTAPI*)(std::uint32_t flags);
/// @brief Dynamically resolves `TpSetDefaultPoolMaxThreads` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpSetDefaultPoolMaxThreads, NativeError> ResolveTpSetDefaultPoolMaxThreads() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpSetDefaultPoolMaxThreads>(s_cache, ModuleNames::NtDll, "TpSetDefaultPoolMaxThreads");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpSetDefaultPoolMaxThreads(std::uint32_t flags) noexcept
{
    const auto fn = ResolveTpSetDefaultPoolMaxThreads();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags);
    return {};
}

/// @brief Exported ntdll routine `TpSetDefaultPoolStackInformation` (clean-room binary inference, ordinal 1799, RVA 0xEB190).
/// @param inputBuffer [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnTpSetDefaultPoolStackInformation = NtStatus(CBNT_NTAPI*)(void* inputBuffer);
/// @brief Dynamically resolves `TpSetDefaultPoolStackInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpSetDefaultPoolStackInformation, NativeError> ResolveTpSetDefaultPoolStackInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpSetDefaultPoolStackInformation>(s_cache, ModuleNames::NtDll, "TpSetDefaultPoolStackInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpSetDefaultPoolStackInformation(void* inputBuffer) noexcept
{
    const auto fn = ResolveTpSetDefaultPoolStackInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Exported ntdll routine `TpSetPoolMaxThreads` (clean-room binary inference, ordinal 1800, RVA 0xE4570).
/// @param pool [in,out] Source type `PVOID`.
/// @param maxThreads [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtSetInformationWorkerFactory`, `NtTraceEvent`
using TFnTpSetPoolMaxThreads = void(CBNT_NTAPI*)(void* pool, std::uint32_t maxThreads);
/// @brief Dynamically resolves `TpSetPoolMaxThreads` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpSetPoolMaxThreads, NativeError> ResolveTpSetPoolMaxThreads() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpSetPoolMaxThreads>(s_cache, ModuleNames::NtDll, "TpSetPoolMaxThreads");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpSetPoolMaxThreads(void* pool, std::uint32_t maxThreads) noexcept
{
    const auto fn = ResolveTpSetPoolMaxThreads();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pool, maxThreads);
    return {};
}

/// @brief Exported ntdll routine `TpSetPoolMaxThreadsSoftLimit` (clean-room binary inference, ordinal 1801, RVA 0xFDC70).
/// @param pool [in,out] Source type `PVOID`.
/// @param maxThreads [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtSetInformationWorkerFactory`
using TFnTpSetPoolMaxThreadsSoftLimit = void(CBNT_NTAPI*)(void* pool, std::uint32_t maxThreads);
/// @brief Dynamically resolves `TpSetPoolMaxThreadsSoftLimit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpSetPoolMaxThreadsSoftLimit, NativeError> ResolveTpSetPoolMaxThreadsSoftLimit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpSetPoolMaxThreadsSoftLimit>(s_cache, ModuleNames::NtDll, "TpSetPoolMaxThreadsSoftLimit");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpSetPoolMaxThreadsSoftLimit(void* pool, std::uint32_t maxThreads) noexcept
{
    const auto fn = ResolveTpSetPoolMaxThreadsSoftLimit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(pool, maxThreads);
    return {};
}

/// @brief Exported ntdll routine `TpSetPoolMinThreads` (clean-room binary inference, ordinal 1802, RVA 0xFC070).
/// @param ptpp [in] Source type `PVOID`.
/// @param cthrdMic [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtSetInformationWorkerFactory`, `NtTraceEvent`
/// @note Win32 callers: `kernel32!SetThreadpoolThreadMinimum`, `kernelbase!SetThreadpoolThreadMinimum`
using TFnTpSetPoolMinThreads = NtStatus(CBNT_NTAPI*)(void* ptpp, std::uint32_t cthrdMic);
/// @brief Dynamically resolves `TpSetPoolMinThreads` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpSetPoolMinThreads, NativeError> ResolveTpSetPoolMinThreads() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpSetPoolMinThreads>(s_cache, ModuleNames::NtDll, "TpSetPoolMinThreads");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpSetPoolMinThreads(void* ptpp, std::uint32_t cthrdMic) noexcept
{
    const auto fn = ResolveTpSetPoolMinThreads();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ptpp, cthrdMic);
}

/// @brief Exported ntdll routine `TpSetPoolStackInformation` (clean-room binary inference, ordinal 1803, RVA 0xEB300).
/// @param ptpp [in] Source type `PVOID`.
/// @param ptpsi [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtSetInformationWorkerFactory`
/// @note Win32 callers: `kernel32!SetThreadpoolStackInformation`, `kernelbase!SetThreadpoolStackInformation`
using TFnTpSetPoolStackInformation = NtStatus(CBNT_NTAPI*)(void* ptpp, void* ptpsi);
/// @brief Dynamically resolves `TpSetPoolStackInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpSetPoolStackInformation, NativeError> ResolveTpSetPoolStackInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpSetPoolStackInformation>(s_cache, ModuleNames::NtDll, "TpSetPoolStackInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpSetPoolStackInformation(void* ptpp, void* ptpsi) noexcept
{
    const auto fn = ResolveTpSetPoolStackInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ptpp, ptpsi);
}

/// @brief Exported ntdll routine `TpSetPoolThreadBasePriority` (clean-room binary inference, ordinal 1804, RVA 0x103EF0).
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @param workerFactoryInformation [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtSetInformationWorkerFactory`
using TFnTpSetPoolThreadBasePriority = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* workerFactoryInformation);
/// @brief Dynamically resolves `TpSetPoolThreadBasePriority` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpSetPoolThreadBasePriority, NativeError> ResolveTpSetPoolThreadBasePriority() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpSetPoolThreadBasePriority>(s_cache, ModuleNames::NtDll, "TpSetPoolThreadBasePriority");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpSetPoolThreadBasePriority(void* objectPointer, void* workerFactoryInformation) noexcept
{
    const auto fn = ResolveTpSetPoolThreadBasePriority();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, workerFactoryInformation);
}

/// @brief Exported ntdll routine `TpSetPoolThreadCpuSets` (clean-room binary inference, ordinal 1805, RVA 0xE4310).
/// @param outputStruct [out] Source type `PVOID`.
/// @param workerFactoryInformation [in] Source type `PVOID`.
/// @param workerFactoryInformationLength [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtQuerySystemInformationEx`, `NtSetInformationWorkerFactory`
using TFnTpSetPoolThreadCpuSets = NtStatus(CBNT_NTAPI*)(
    void* outputStruct,
    void* workerFactoryInformation,
    std::uint32_t workerFactoryInformationLength);
/// @brief Dynamically resolves `TpSetPoolThreadCpuSets` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpSetPoolThreadCpuSets, NativeError> ResolveTpSetPoolThreadCpuSets() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpSetPoolThreadCpuSets>(s_cache, ModuleNames::NtDll, "TpSetPoolThreadCpuSets");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpSetPoolThreadCpuSets(
    void* outputStruct,
    void* workerFactoryInformation,
    std::uint32_t workerFactoryInformationLength) noexcept
{
    const auto fn = ResolveTpSetPoolThreadCpuSets();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputStruct, workerFactoryInformation, workerFactoryInformationLength);
}

/// @brief Exported ntdll routine `TpSetPoolWorkerThreadIdleTimeout` (manual-audited, ordinal 1806, RVA 0xE4600).
/// @param pool [in,out] Source type `PVOID`.
/// @param timeout [in] Source type `ULONG64`.
/// @return `NtStatus`.
/// @note Verified against wntdll.pdb `_TpSetPoolWorkerThreadIdleTimeout@12` (4+8=12B).
/// @note Kernel path: `NtSetInformationWorkerFactory`
using TFnTpSetPoolWorkerThreadIdleTimeout = NtStatus(CBNT_NTAPI*)(void* pool, std::uint64_t timeout);
/// @brief Dynamically resolves `TpSetPoolWorkerThreadIdleTimeout` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpSetPoolWorkerThreadIdleTimeout, NativeError> ResolveTpSetPoolWorkerThreadIdleTimeout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpSetPoolWorkerThreadIdleTimeout>(s_cache, ModuleNames::NtDll, "TpSetPoolWorkerThreadIdleTimeout");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpSetPoolWorkerThreadIdleTimeout(void* pool, std::uint64_t timeout) noexcept
{
    const auto fn = ResolveTpSetPoolWorkerThreadIdleTimeout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pool, timeout);
}

/// @brief Exported ntdll routine `TpSetTimer` (PDB-IPI-verified, ordinal 1807, RVA 0xF55E0).
/// @param tpTimer [in,out] Source type `PVOID`.
/// @param largeInteger [in] Source type `PLARGE_INTEGER`.
/// @param unsignedlong [in] Source type `ULONG`.
/// @param unsignedlong2 [in] Source type `ULONG`.
/// @return `void`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinueEx`, `NtQueryPerformanceCounter`, `NtSetInformationWorkerFactory`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnTpSetTimer = void(CBNT_NTAPI*)(
    void* tpTimer,
    LARGE_INTEGER* largeInteger,
    std::uint32_t unsignedlong,
    std::uint32_t unsignedlong2);
/// @brief Dynamically resolves `TpSetTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpSetTimer, NativeError> ResolveTpSetTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpSetTimer>(s_cache, ModuleNames::NtDll, "TpSetTimer");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpSetTimer(
    void* tpTimer,
    LARGE_INTEGER* largeInteger,
    std::uint32_t unsignedlong,
    std::uint32_t unsignedlong2) noexcept
{
    const auto fn = ResolveTpSetTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(tpTimer, largeInteger, unsignedlong, unsignedlong2);
    return {};
}

/// @brief Exported ntdll routine `TpSetTimerEx` (clean-room binary inference, ordinal 1808, RVA 0x75620).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @param unsignedlong [in] Source type `ULONG`.
/// @param unsignedlong2 [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnTpSetTimerEx = NtStatus(CBNT_NTAPI*)(
    void* baseAddress,
    void* objectPointer,
    std::uint32_t unsignedlong,
    std::uint32_t unsignedlong2);
/// @brief Dynamically resolves `TpSetTimerEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpSetTimerEx, NativeError> ResolveTpSetTimerEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpSetTimerEx>(s_cache, ModuleNames::NtDll, "TpSetTimerEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpSetTimerEx(
    void* baseAddress,
    void* objectPointer,
    std::uint32_t unsignedlong,
    std::uint32_t unsignedlong2) noexcept
{
    const auto fn = ResolveTpSetTimerEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, objectPointer, unsignedlong, unsignedlong2);
}

/// @brief Exported ntdll routine `TpSetWait` (clean-room binary inference, ordinal 1809, RVA 0xF0EF0).
/// @param apcContext [in,optional] Source type `PVOID`.
/// @param targetObjectHandle [in] Source type `HANDLE`.
/// @param objectPointer [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAssociateWaitCompletionPacket`, `NtClose`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtSetInformationWorkerFactory`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnTpSetWait = void(CBNT_NTAPI*)(void* apcContext, NtHandle targetObjectHandle, void* objectPointer);
/// @brief Dynamically resolves `TpSetWait` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpSetWait, NativeError> ResolveTpSetWait() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpSetWait>(s_cache, ModuleNames::NtDll, "TpSetWait");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpSetWait(void* apcContext, NtHandle targetObjectHandle, void* objectPointer) noexcept
{
    const auto fn = ResolveTpSetWait();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(apcContext, targetObjectHandle, objectPointer);
    return {};
}

/// @brief Exported ntdll routine `TpSetWaitEx` (clean-room binary inference, ordinal 1810, RVA 0x790A0).
/// @param apcContext [in,optional] Source type `PVOID`.
/// @param targetObjectHandle [in] Source type `HANDLE`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param targetObjectHandle2 [in,optional] Source type `HANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAssociateWaitCompletionPacket`, `NtCancelWaitCompletionPacket`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnTpSetWaitEx = NtStatus(CBNT_NTAPI*)(
    void* apcContext,
    NtHandle targetObjectHandle,
    void* objectPointer,
    NtHandle targetObjectHandle2);
/// @brief Dynamically resolves `TpSetWaitEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpSetWaitEx, NativeError> ResolveTpSetWaitEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpSetWaitEx>(s_cache, ModuleNames::NtDll, "TpSetWaitEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpSetWaitEx(
    void* apcContext,
    NtHandle targetObjectHandle,
    void* objectPointer,
    NtHandle targetObjectHandle2) noexcept
{
    const auto fn = ResolveTpSetWaitEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(apcContext, targetObjectHandle, objectPointer, targetObjectHandle2);
}

/// @brief Exported ntdll routine `TpSimpleTryPost` (clean-room binary inference, ordinal 1811, RVA 0x7B8C0).
/// @param pfns [in] Source type `PVOID`.
/// @param pv [in] Source type `PVOID`.
/// @param pcbe [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtSetInformationWorkerFactory`, `NtShutdownWorkerFactory`, `NtTerminateProcess`, `NtTraceEvent`
/// @note Win32 callers: `kernel32!TrySubmitThreadpoolCallback`, `kernelbase!TrySubmitThreadpoolCallback`
using TFnTpSimpleTryPost = NtStatus(CBNT_NTAPI*)(void* pfns, void* pv, void* pcbe);
/// @brief Dynamically resolves `TpSimpleTryPost` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpSimpleTryPost, NativeError> ResolveTpSimpleTryPost() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpSimpleTryPost>(s_cache, ModuleNames::NtDll, "TpSimpleTryPost");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpSimpleTryPost(void* pfns, void* pv, void* pcbe) noexcept
{
    const auto fn = ResolveTpSimpleTryPost();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfns, pv, pcbe);
}

/// @brief Exported ntdll routine `TpStartAsyncIoOperation` (clean-room binary inference, ordinal 1812, RVA 0x77C40).
/// @param objectPointer [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnTpStartAsyncIoOperation = void(CBNT_NTAPI*)(void* objectPointer);
/// @brief Dynamically resolves `TpStartAsyncIoOperation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpStartAsyncIoOperation, NativeError> ResolveTpStartAsyncIoOperation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpStartAsyncIoOperation>(s_cache, ModuleNames::NtDll, "TpStartAsyncIoOperation");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpStartAsyncIoOperation(void* objectPointer) noexcept
{
    const auto fn = ResolveTpStartAsyncIoOperation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer);
    return {};
}

/// @brief Exported ntdll routine `TpTimerOutstandingCallbackCount` (clean-room binary inference, ordinal 1813, RVA 0xC51A0).
/// @param contextStruct [in] Source type `PVOID`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnTpTimerOutstandingCallbackCount = ULongPtr(CBNT_NTAPI*)(void* contextStruct);
/// @brief Dynamically resolves `TpTimerOutstandingCallbackCount` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpTimerOutstandingCallbackCount, NativeError> ResolveTpTimerOutstandingCallbackCount() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpTimerOutstandingCallbackCount>(s_cache, ModuleNames::NtDll, "TpTimerOutstandingCallbackCount");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeTpTimerOutstandingCallbackCount(void* contextStruct) noexcept
{
    const auto fn = ResolveTpTimerOutstandingCallbackCount();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextStruct);
}

/// @brief Exported ntdll routine `TpTrimPools` (clean-room binary inference, ordinal 1814, RVA 0x5FEE0).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtSetInformationWorkerFactory`, `NtWaitForMultipleObjects`
using TFnTpTrimPools = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `TpTrimPools` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpTrimPools, NativeError> ResolveTpTrimPools() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpTrimPools>(s_cache, ModuleNames::NtDll, "TpTrimPools");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpTrimPools() noexcept
{
    const auto fn = ResolveTpTrimPools();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `TpWaitForAlpcCompletion` (manual-audited, ordinal 1815, RVA 0xC2790).
/// @param alpc [in] Source type `PTP_ALPC`.
/// @return `void`.
/// @note Waits at the ALPC work item's callback barrier. When a deferred send is outstanding, the port is queried before the barrier is adjusted.
/// @note Kernel path: `NtAlpcQueryInformation`
using TFnTpWaitForAlpcCompletion = void(CBNT_NTAPI*)(TpAlpc* alpc);
/// @brief Dynamically resolves `TpWaitForAlpcCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpWaitForAlpcCompletion, NativeError> ResolveTpWaitForAlpcCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpWaitForAlpcCompletion>(s_cache, ModuleNames::NtDll, "TpWaitForAlpcCompletion");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpWaitForAlpcCompletion(TpAlpc* alpc) noexcept
{
    const auto fn = ResolveTpWaitForAlpcCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(alpc);
    return {};
}

/// @brief Exported ntdll routine `TpWaitForIoCompletion` (clean-room binary inference, ordinal 1816, RVA 0xF87E0).
/// @param io [in,out] Source type `PVOID`.
/// @param cancelPendingCallbacks [in] Source type `LONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadId`, `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnTpWaitForIoCompletion = void(CBNT_NTAPI*)(void* io, std::int32_t cancelPendingCallbacks);
/// @brief Dynamically resolves `TpWaitForIoCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpWaitForIoCompletion, NativeError> ResolveTpWaitForIoCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpWaitForIoCompletion>(s_cache, ModuleNames::NtDll, "TpWaitForIoCompletion");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpWaitForIoCompletion(void* io, std::int32_t cancelPendingCallbacks) noexcept
{
    const auto fn = ResolveTpWaitForIoCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(io, cancelPendingCallbacks);
    return {};
}

/// @brief Exported ntdll routine `TpWaitForJobNotification` (clean-room binary inference, ordinal 1817, RVA 0xC28B0).
/// @param outputStruct [out] Source type `PVOID`.
/// @return `ULongPtr`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationJobObject`, `NtSetInformationJobObject`
using TFnTpWaitForJobNotification = ULongPtr(CBNT_NTAPI*)(void* outputStruct);
/// @brief Dynamically resolves `TpWaitForJobNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpWaitForJobNotification, NativeError> ResolveTpWaitForJobNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpWaitForJobNotification>(s_cache, ModuleNames::NtDll, "TpWaitForJobNotification");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeTpWaitForJobNotification(void* outputStruct) noexcept
{
    const auto fn = ResolveTpWaitForJobNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputStruct);
}

/// @brief Exported ntdll routine `TpWaitForTimer` (PDB-IPI-verified, ordinal 1818, RVA 0x77490).
/// @param timer [in,out] Source type `PVOID`.
/// @param cancelPendingCallbacks [in] Source type `LONG`.
/// @return `void`.
/// @note Kernel path: `NtAlertThreadByThreadId`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnTpWaitForTimer = void(CBNT_NTAPI*)(void* timer, std::int32_t cancelPendingCallbacks);
/// @brief Dynamically resolves `TpWaitForTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpWaitForTimer, NativeError> ResolveTpWaitForTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpWaitForTimer>(s_cache, ModuleNames::NtDll, "TpWaitForTimer");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpWaitForTimer(void* timer, std::int32_t cancelPendingCallbacks) noexcept
{
    const auto fn = ResolveTpWaitForTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(timer, cancelPendingCallbacks);
    return {};
}

/// @brief Exported ntdll routine `TpWaitForWait` (clean-room binary inference, ordinal 1819, RVA 0x7B730).
/// @param wait [in,out] Source type `PVOID`.
/// @param cancelPendingCallbacks [in] Source type `LONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtCancelWaitCompletionPacket`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnTpWaitForWait = void(CBNT_NTAPI*)(void* wait, std::int32_t cancelPendingCallbacks);
/// @brief Dynamically resolves `TpWaitForWait` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpWaitForWait, NativeError> ResolveTpWaitForWait() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpWaitForWait>(s_cache, ModuleNames::NtDll, "TpWaitForWait");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpWaitForWait(void* wait, std::int32_t cancelPendingCallbacks) noexcept
{
    const auto fn = ResolveTpWaitForWait();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(wait, cancelPendingCallbacks);
    return {};
}

/// @brief Exported ntdll routine `TpWaitForWork` (clean-room binary inference, ordinal 1820, RVA 0xE3A70).
/// @param work [in,out] Source type `PVOID`.
/// @param cancelPendingCallbacks [in] Source type `BOOLEAN`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnTpWaitForWork = void(CBNT_NTAPI*)(void* work, NtBoolean cancelPendingCallbacks);
/// @brief Dynamically resolves `TpWaitForWork` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpWaitForWork, NativeError> ResolveTpWaitForWork() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpWaitForWork>(s_cache, ModuleNames::NtDll, "TpWaitForWork");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeTpWaitForWork(void* work, NtBoolean cancelPendingCallbacks) noexcept
{
    const auto fn = ResolveTpWaitForWork();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(work, cancelPendingCallbacks);
    return {};
}

/// @brief Exported ntdll routine `TpWorkOnBehalfClearTicket` (manual-audited, ordinal 1821, RVA 0xE7E90).
/// @param instance [in,out] Source type `PTP_CALLBACK_INSTANCE`.
/// @return `NtStatus`.
/// @note Clears the callback's stored ticket before asking the current thread to clear its work-on-behalf state.
using TFnTpWorkOnBehalfClearTicket = NtStatus(CBNT_NTAPI*)(TpCallbackInstance* instance);
/// @brief Dynamically resolves `TpWorkOnBehalfClearTicket` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpWorkOnBehalfClearTicket, NativeError> ResolveTpWorkOnBehalfClearTicket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpWorkOnBehalfClearTicket>(s_cache, ModuleNames::NtDll, "TpWorkOnBehalfClearTicket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpWorkOnBehalfClearTicket(TpCallbackInstance* instance) noexcept
{
    const auto fn = ResolveTpWorkOnBehalfClearTicket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instance);
}

/// @brief Exported ntdll routine `TpWorkOnBehalfSetTicket` (manual-audited, ordinal 1822, RVA 0xD5C20).
/// @param instance [in,out] Source type `PTP_CALLBACK_INSTANCE`.
/// @param ticket [in] Source type `PCULONGLONG`.
/// @return `NtStatus`.
/// @note Associates the supplied work ticket with an active callback. Matching the thread's current ticket avoids an extra thread information update.
/// @note Kernel path: `NtSetInformationThread`
using TFnTpWorkOnBehalfSetTicket = NtStatus(CBNT_NTAPI*)(TpCallbackInstance* instance, const std::uint64_t* ticket);
/// @brief Dynamically resolves `TpWorkOnBehalfSetTicket` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnTpWorkOnBehalfSetTicket, NativeError> ResolveTpWorkOnBehalfSetTicket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnTpWorkOnBehalfSetTicket>(s_cache, ModuleNames::NtDll, "TpWorkOnBehalfSetTicket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeTpWorkOnBehalfSetTicket(TpCallbackInstance* instance, const std::uint64_t* ticket) noexcept
{
    const auto fn = ResolveTpWorkOnBehalfSetTicket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instance, ticket);
}

} // namespace CbNt::Native
