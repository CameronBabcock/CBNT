#pragma once

/// @file NtRtlProcess.h
/// @brief ntdll Rtl* process, thread, environment, unwind/exception, WOW64, FLS, and feature exports.
/// @note Contains 190 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
struct UmsThreadContext;

/// @brief Exported ntdll routine `RtlActivateActivationContext` (clean-room binary inference, ordinal 719, RVA 0x8E670).
/// @param flags [in] Source type `ULONG`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`
using TFnRtlActivateActivationContext = NtStatus(CBNT_NTAPI*)(std::uint32_t flags, void* objectPointer, void* outputPointer);
/// @brief Dynamically resolves `RtlActivateActivationContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlActivateActivationContext, NativeError> ResolveRtlActivateActivationContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlActivateActivationContext>(s_cache, ModuleNames::NtDll, "RtlActivateActivationContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlActivateActivationContext(std::uint32_t flags, void* objectPointer, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlActivateActivationContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, objectPointer, outputPointer);
}

/// @brief Exported ntdll routine `RtlActivateActivationContextEx` (clean-room binary inference, ordinal 720, RVA 0x8E7E0).
/// @param flags [in] Source type `ULONG`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputValue [in,out] Source type `PULONG`.
/// @param startAddress [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`
/// @note Win32 callers: `kernelbase!CreateRemoteThreadEx`
using TFnRtlActivateActivationContextEx = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    void* objectPointer,
    std::uint32_t* outputValue,
    void* startAddress);
/// @brief Dynamically resolves `RtlActivateActivationContextEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlActivateActivationContextEx, NativeError> ResolveRtlActivateActivationContextEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlActivateActivationContextEx>(s_cache, ModuleNames::NtDll, "RtlActivateActivationContextEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlActivateActivationContextEx(
    std::uint32_t flags,
    void* objectPointer,
    std::uint32_t* outputValue,
    void* startAddress) noexcept
{
    const auto fn = ResolveRtlActivateActivationContextEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, objectPointer, outputValue, startAddress);
}

/// @brief Exported ntdll routine `RtlActivateActivationContextUnsafeFast` (manual-audited, ordinal 721, RVA 0x19C40).
/// @param frame [in,out] Source type `PVOID`.
/// @param activationContext [in,optional] Source type `PVOID`.
/// @return `void*`.
/// @note SysWOW64 __fastcall (ecx, edx; ret 0).
/// @note Win32 callers: `kernelbase!GetQueuedCompletionStatusEx`, `kernelbase!SignalObjectAndWait`, `kernelbase!SleepEx`, `kernelbase!WaitForMultipleObjectsEx`, `kernelbase!WaitForSingleObjectEx`
using TFnRtlActivateActivationContextUnsafeFast = void*(CBNT_FASTCALL*)(void* frame, void* activationContext);
/// @brief Dynamically resolves `RtlActivateActivationContextUnsafeFast` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlActivateActivationContextUnsafeFast, NativeError> ResolveRtlActivateActivationContextUnsafeFast() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlActivateActivationContextUnsafeFast>(s_cache, ModuleNames::NtDll, "RtlActivateActivationContextUnsafeFast");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlActivateActivationContextUnsafeFast(void* frame, void* activationContext) noexcept
{
    const auto fn = ResolveRtlActivateActivationContextUnsafeFast();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(frame, activationContext);
}

/// @brief Exported ntdll routine `RtlAddRefActivationContext` (clean-room binary inference, ordinal 744, RVA 0x8EED0).
/// @param outputValue [in,out] Source type `PULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlAddRefActivationContext = void(CBNT_NTAPI*)(std::uint32_t* outputValue);
/// @brief Dynamically resolves `RtlAddRefActivationContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddRefActivationContext, NativeError> ResolveRtlAddRefActivationContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddRefActivationContext>(s_cache, ModuleNames::NtDll, "RtlAddRefActivationContext");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlAddRefActivationContext(std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveRtlAddRefActivationContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(outputValue);
    return {};
}

/// @brief Exported ntdll routine `RtlAddVectoredContinueHandler` (clean-room binary inference, ordinal 749, RVA 0x10BCA0).
/// @param first [in] Source type `ULONG`.
/// @param handler [in] Source type `PVOID`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationProcess`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnRtlAddVectoredContinueHandler = void*(CBNT_NTAPI*)(std::uint32_t first, void* handler);
/// @brief Dynamically resolves `RtlAddVectoredContinueHandler` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddVectoredContinueHandler, NativeError> ResolveRtlAddVectoredContinueHandler() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddVectoredContinueHandler>(s_cache, ModuleNames::NtDll, "RtlAddVectoredContinueHandler");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlAddVectoredContinueHandler(std::uint32_t first, void* handler) noexcept
{
    const auto fn = ResolveRtlAddVectoredContinueHandler();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(first, handler);
}

/// @brief Exported ntdll routine `RtlAddVectoredExceptionHandler` (clean-room binary inference, ordinal 750, RVA 0x102770).
/// @param first [in] Source type `ULONG`.
/// @param handler [in] Source type `PVOID`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationProcess`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnRtlAddVectoredExceptionHandler = void*(CBNT_NTAPI*)(std::uint32_t first, void* handler);
/// @brief Dynamically resolves `RtlAddVectoredExceptionHandler` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddVectoredExceptionHandler, NativeError> ResolveRtlAddVectoredExceptionHandler() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddVectoredExceptionHandler>(s_cache, ModuleNames::NtDll, "RtlAddVectoredExceptionHandler");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlAddVectoredExceptionHandler(std::uint32_t first, void* handler) noexcept
{
    const auto fn = ResolveRtlAddVectoredExceptionHandler();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(first, handler);
}

/// @brief Exported ntdll routine `RtlAllocateActivationContextStack` (clean-room binary inference, ordinal 753, RVA 0xF85D0).
/// @param outputPointer [out] Source type `PVOID`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!CreateFiberEx`, `kernelbase!CreateRemoteThreadEx`
using TFnRtlAllocateActivationContextStack = void*(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `RtlAllocateActivationContextStack` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAllocateActivationContextStack, NativeError> ResolveRtlAllocateActivationContextStack() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAllocateActivationContextStack>(s_cache, ModuleNames::NtDll, "RtlAllocateActivationContextStack");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlAllocateActivationContextStack(void* outputPointer) noexcept
{
    const auto fn = ResolveRtlAllocateActivationContextStack();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Exported ntdll routine `RtlCaptureContext` (SDK-verified, ordinal 790, RVA 0x126C00).
/// @param contextRecord [out] Source type `PCONTEXT`.
/// @return `void`.
/// @note Win32 callers: `kernelbase!RaiseFailFastException`
using TFnRtlCaptureContext = void(CBNT_NTAPI*)(void* contextRecord);
/// @brief Dynamically resolves `RtlCaptureContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCaptureContext, NativeError> ResolveRtlCaptureContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCaptureContext>(s_cache, ModuleNames::NtDll, "RtlCaptureContext");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCaptureContext(void* contextRecord) noexcept
{
    const auto fn = ResolveRtlCaptureContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextRecord);
    return {};
}

/// @brief Exported ntdll routine `RtlCaptureContext2` (SDK-verified, ordinal 791, RVA 0x126D40).
/// @param contextRecord [in,out] Source type `PCONTEXT`.
/// @return `void`.
/// @note Win32 callers: `ntdll!RtlUnwindEx`
using TFnRtlCaptureContext2 = void(CBNT_NTAPI*)(void* contextRecord);
/// @brief Dynamically resolves `RtlCaptureContext2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCaptureContext2, NativeError> ResolveRtlCaptureContext2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCaptureContext2>(s_cache, ModuleNames::NtDll, "RtlCaptureContext2");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCaptureContext2(void* contextRecord) noexcept
{
    const auto fn = ResolveRtlCaptureContext2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextRecord);
    return {};
}

/// @brief Exported ntdll routine `RtlCaptureStackBackTrace` (SDK-verified, ordinal 792, RVA 0x8CEA0).
/// @param framesToSkip [in] Source type `ULONG`.
/// @param framesToCapture [in] Source type `ULONG`.
/// @param backTrace [in] Source type `PVOID*`.
/// @param backTraceHash [out,optional] Source type `PULONG`.
/// @return `std::uint16_t`.
/// @note Kernel path: `NtQueryVirtualMemory`
/// @note Win32 callers: `kernelbase!TerminateThread`
using TFnRtlCaptureStackBackTrace = std::uint16_t(CBNT_NTAPI*)(
    std::uint32_t framesToSkip,
    std::uint32_t framesToCapture,
    void** backTrace,
    std::uint32_t* backTraceHash);
/// @brief Dynamically resolves `RtlCaptureStackBackTrace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCaptureStackBackTrace, NativeError> ResolveRtlCaptureStackBackTrace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCaptureStackBackTrace>(s_cache, ModuleNames::NtDll, "RtlCaptureStackBackTrace");
}
[[nodiscard]] inline std::expected<std::uint16_t, NativeError> InvokeRtlCaptureStackBackTrace(
    std::uint32_t framesToSkip,
    std::uint32_t framesToCapture,
    void** backTrace,
    std::uint32_t* backTraceHash) noexcept
{
    const auto fn = ResolveRtlCaptureStackBackTrace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(framesToSkip, framesToCapture, backTrace, backTraceHash);
}

/// @brief Exported ntdll routine `RtlClearThreadWorkOnBehalfTicket` (clean-room binary inference, ordinal 810, RVA 0xE0870).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Kernel path: `NtSetInformationThread`
using TFnRtlClearThreadWorkOnBehalfTicket = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlClearThreadWorkOnBehalfTicket` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlClearThreadWorkOnBehalfTicket, NativeError> ResolveRtlClearThreadWorkOnBehalfTicket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlClearThreadWorkOnBehalfTicket>(s_cache, ModuleNames::NtDll, "RtlClearThreadWorkOnBehalfTicket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlClearThreadWorkOnBehalfTicket() noexcept
{
    const auto fn = ResolveRtlClearThreadWorkOnBehalfTicket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlCloneUserProcess` (clean-room binary inference, ordinal 812, RVA 0x163910).
/// @param srwLock [in,out] Source type `PRTL_SRWLOCK`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @param outputValue [out] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtCreateUserProcess`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnRtlCloneUserProcess = NtStatus(CBNT_NTAPI*)(
    RtlSrwLock* srwLock,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    std::uint32_t* outputValue);
/// @brief Dynamically resolves `RtlCloneUserProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCloneUserProcess, NativeError> ResolveRtlCloneUserProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCloneUserProcess>(s_cache, ModuleNames::NtDll, "RtlCloneUserProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCloneUserProcess(
    RtlSrwLock* srwLock,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveRtlCloneUserProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(srwLock, parameter, parameter2, parameter3, outputValue);
}

/// @brief Exported ntdll routine `RtlCompleteProcessCloning` (clean-room binary inference, ordinal 826, RVA 0x163C20).
/// @param srwLock [in,out,optional] Source type `PRTL_SRWLOCK`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnRtlCompleteProcessCloning = NtStatus(CBNT_NTAPI*)(RtlSrwLock* srwLock);
/// @brief Dynamically resolves `RtlCompleteProcessCloning` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCompleteProcessCloning, NativeError> ResolveRtlCompleteProcessCloning() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCompleteProcessCloning>(s_cache, ModuleNames::NtDll, "RtlCompleteProcessCloning");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCompleteProcessCloning(RtlSrwLock* srwLock) noexcept
{
    const auto fn = ResolveRtlCompleteProcessCloning();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(srwLock);
}

/// @brief Exported ntdll routine `RtlCreateActivationContext` (clean-room binary inference, ordinal 862, RVA 0xB3300).
/// @param flags [in] Source type `ULONG_PTR`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param extraBytes [in] Source type `ULONG_PTR`.
/// @param notificationRoutine [in] Source type `ULONG_PTR`.
/// @param notificationContext [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtQueryDebugFilterState`, `NtRaiseException`
using TFnRtlCreateActivationContext = NtStatus(CBNT_NTAPI*)(
    ULongPtr flags,
    void* objectPointer,
    ULongPtr extraBytes,
    ULongPtr notificationRoutine,
    ULongPtr notificationContext,
    void* outputPointer);
/// @brief Dynamically resolves `RtlCreateActivationContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateActivationContext, NativeError> ResolveRtlCreateActivationContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateActivationContext>(s_cache, ModuleNames::NtDll, "RtlCreateActivationContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateActivationContext(
    ULongPtr flags,
    void* objectPointer,
    ULongPtr extraBytes,
    ULongPtr notificationRoutine,
    ULongPtr notificationContext,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCreateActivationContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, objectPointer, extraBytes, notificationRoutine, notificationContext, outputPointer);
}

/// @brief Exported ntdll routine `RtlCreateEnvironment` (clean-room binary inference, ordinal 867, RVA 0x100DE0).
/// @param source [in] Source type `const void*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnRtlCreateEnvironment = void(CBNT_NTAPI*)(const void* source, void* outputPointer);
/// @brief Dynamically resolves `RtlCreateEnvironment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateEnvironment, NativeError> ResolveRtlCreateEnvironment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateEnvironment>(s_cache, ModuleNames::NtDll, "RtlCreateEnvironment");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlCreateEnvironment(const void* source, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCreateEnvironment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(source, outputPointer);
    return {};
}

/// @brief Exported ntdll routine `RtlCreateEnvironmentEx` (clean-room binary inference, ordinal 868, RVA 0xB5890).
/// @param source [in,optional] Source type `const void*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param source2 [in] Source type `const void*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`
using TFnRtlCreateEnvironmentEx = NtStatus(CBNT_NTAPI*)(const void* source, void* outputPointer, const void* source2);
/// @brief Dynamically resolves `RtlCreateEnvironmentEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateEnvironmentEx, NativeError> ResolveRtlCreateEnvironmentEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateEnvironmentEx>(s_cache, ModuleNames::NtDll, "RtlCreateEnvironmentEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateEnvironmentEx(const void* source, void* outputPointer, const void* source2) noexcept
{
    const auto fn = ResolveRtlCreateEnvironmentEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, outputPointer, source2);
}

/// @brief Exported ntdll routine `RtlCreateProcessParameters` (clean-room binary inference, ordinal 874, RVA 0x163D60).
/// @param outputPointer [out] Source type `PVOID`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param objectPointer3 [in] Source type `PVOID`.
/// @param commandLine [in] Source type `ULONG_PTR`.
/// @param source [in] Source type `const void*`.
/// @param objectPointer4 [in] Source type `PVOID`.
/// @param objectPointer5 [in] Source type `PVOID`.
/// @param objectPointer6 [in] Source type `PVOID`.
/// @param runtimeData [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=40B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
using TFnRtlCreateProcessParameters = NtStatus(CBNT_NTAPI*)(
    void* outputPointer,
    void* objectPointer,
    void* objectPointer2,
    void* objectPointer3,
    ULongPtr commandLine,
    const void* source,
    void* objectPointer4,
    void* objectPointer5,
    void* objectPointer6,
    ULongPtr runtimeData);
/// @brief Dynamically resolves `RtlCreateProcessParameters` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateProcessParameters, NativeError> ResolveRtlCreateProcessParameters() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateProcessParameters>(s_cache, ModuleNames::NtDll, "RtlCreateProcessParameters");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateProcessParameters(
    void* outputPointer,
    void* objectPointer,
    void* objectPointer2,
    void* objectPointer3,
    ULongPtr commandLine,
    const void* source,
    void* objectPointer4,
    void* objectPointer5,
    void* objectPointer6,
    ULongPtr runtimeData) noexcept
{
    const auto fn = ResolveRtlCreateProcessParameters();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, objectPointer, objectPointer2, objectPointer3, commandLine, source, objectPointer4, objectPointer5, objectPointer6, runtimeData);
}

/// @brief Exported ntdll routine `RtlCreateProcessParametersEx` (clean-room binary inference, ordinal 875, RVA 0xE2F10).
/// @param outputPointer [out] Source type `PVOID`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @param objectPointer3 [in] Source type `PVOID`.
/// @param commandLine [in] Source type `ULONG_PTR`.
/// @param source [in] Source type `const void*`.
/// @param objectPointer4 [in] Source type `PVOID`.
/// @param objectPointer5 [in] Source type `PVOID`.
/// @param objectPointer6 [in] Source type `PVOID`.
/// @param runtimeData [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=44B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnRtlCreateProcessParametersEx = NtStatus(CBNT_NTAPI*)(
    void* outputPointer,
    void* objectPointer,
    void* objectPointer2,
    void* objectPointer3,
    ULongPtr commandLine,
    const void* source,
    void* objectPointer4,
    void* objectPointer5,
    void* objectPointer6,
    ULongPtr runtimeData,
    ULongPtr flags);
/// @brief Dynamically resolves `RtlCreateProcessParametersEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateProcessParametersEx, NativeError> ResolveRtlCreateProcessParametersEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateProcessParametersEx>(s_cache, ModuleNames::NtDll, "RtlCreateProcessParametersEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateProcessParametersEx(
    void* outputPointer,
    void* objectPointer,
    void* objectPointer2,
    void* objectPointer3,
    ULongPtr commandLine,
    const void* source,
    void* objectPointer4,
    void* objectPointer5,
    void* objectPointer6,
    ULongPtr runtimeData,
    ULongPtr flags) noexcept
{
    const auto fn = ResolveRtlCreateProcessParametersEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, objectPointer, objectPointer2, objectPointer3, commandLine, source, objectPointer4, objectPointer5, objectPointer6, runtimeData, flags);
}

/// @brief Exported ntdll routine `RtlCreateProcessParametersWithTemplate` (manual-audited, ordinal 876, RVA 0xE2F80).
/// @param processParameters [out] Source type `PRTL_USER_PROCESS_PARAMETERS*`.
/// @param templateParameters [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note SysWOW64 ret 0Ch (12B = 3 params) on 26100 & 26340; reads [ebp+8], [ebp+0Ch], [ebp+10h].h:4116 wrongly declares 12 params (copy-pasted RtlCreateProcessParametersEx).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
using TFnRtlCreateProcessParametersWithTemplate = NtStatus(CBNT_NTAPI*)(
    RtlUserProcessParameters** processParameters,
    void* templateParameters,
    std::uint32_t flags);
/// @brief Dynamically resolves `RtlCreateProcessParametersWithTemplate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateProcessParametersWithTemplate, NativeError> ResolveRtlCreateProcessParametersWithTemplate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateProcessParametersWithTemplate>(s_cache, ModuleNames::NtDll, "RtlCreateProcessParametersWithTemplate");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateProcessParametersWithTemplate(
    RtlUserProcessParameters** processParameters,
    void* templateParameters,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlCreateProcessParametersWithTemplate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processParameters, templateParameters, flags);
}

/// @brief Exported ntdll routine `RtlCreateProcessReflection` (clean-room binary inference, ordinal 877, RVA 0x139330).
/// @param processHandle [in] Source type `HANDLE`.
/// @param flags [in] Source type `ULONG`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param address [in] Source type `PVOID`.
/// @param targetHandle [out,optional] Source type `PHANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtCreateEvent`, `NtCreateSection`, `NtDuplicateObject`, `NtFreeVirtualMemory`, `NtMapViewOfSection`, `NtQueryInformationProcess`
using TFnRtlCreateProcessReflection = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    std::uint32_t flags,
    ULongPtr enabled,
    ULongPtr parameter,
    void* address,
    NtHandle* targetHandle);
/// @brief Dynamically resolves `RtlCreateProcessReflection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateProcessReflection, NativeError> ResolveRtlCreateProcessReflection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateProcessReflection>(s_cache, ModuleNames::NtDll, "RtlCreateProcessReflection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateProcessReflection(
    NtHandle processHandle,
    std::uint32_t flags,
    ULongPtr enabled,
    ULongPtr parameter,
    void* address,
    NtHandle* targetHandle) noexcept
{
    const auto fn = ResolveRtlCreateProcessReflection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, flags, enabled, parameter, address, targetHandle);
}

/// @brief Exported ntdll routine `RtlCreateUmsThreadContext` (manual-audited, ordinal 887, RVA 0x149B80).
/// @return `NtStatus`.
/// @note The former request to allocate a scheduler thread context resolves to a shared unavailable-service entry on both inspected x64 builds. It returns STATUS_NOT_SUPPORTED immediately without reading arguments or modifying caller storage.
using TFnRtlCreateUmsThreadContext = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlCreateUmsThreadContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateUmsThreadContext, NativeError> ResolveRtlCreateUmsThreadContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateUmsThreadContext>(s_cache, ModuleNames::NtDll, "RtlCreateUmsThreadContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateUmsThreadContext() noexcept
{
    const auto fn = ResolveRtlCreateUmsThreadContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlCreateUserProcess` (clean-room binary inference, ordinal 891, RVA 0x13C160).
/// @param objectPointer [in] Source type `PVOID`.
/// @param attributes [in] Source type `ULONG_PTR`.
/// @param processParameters [in] Source type `ULONG_PTR`.
/// @param processSecurityDescriptor [in] Source type `ULONG_PTR`.
/// @param threadSecurityDescriptor [in] Source type `ULONG_PTR`.
/// @param parentProcess [in] Source type `ULONG_PTR`.
/// @param handle [in] Source type `HANDLE`.
/// @param debugPort [in] Source type `ULONG_PTR`.
/// @param tokenHandle [in] Source type `ULONG_PTR`.
/// @param outputValue [out] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=40B, callconv=NTAPI).
/// @note Kernel path: `NtCreateUserProcess`
using TFnRtlCreateUserProcess = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    ULongPtr attributes,
    ULongPtr processParameters,
    ULongPtr processSecurityDescriptor,
    ULongPtr threadSecurityDescriptor,
    ULongPtr parentProcess,
    NtHandle handle,
    ULongPtr debugPort,
    ULongPtr tokenHandle,
    std::uint32_t* outputValue);
/// @brief Dynamically resolves `RtlCreateUserProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateUserProcess, NativeError> ResolveRtlCreateUserProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateUserProcess>(s_cache, ModuleNames::NtDll, "RtlCreateUserProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateUserProcess(
    void* objectPointer,
    ULongPtr attributes,
    ULongPtr processParameters,
    ULongPtr processSecurityDescriptor,
    ULongPtr threadSecurityDescriptor,
    ULongPtr parentProcess,
    NtHandle handle,
    ULongPtr debugPort,
    ULongPtr tokenHandle,
    std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveRtlCreateUserProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, attributes, processParameters, processSecurityDescriptor, threadSecurityDescriptor, parentProcess, handle, debugPort, tokenHandle, outputValue);
}

/// @brief Exported ntdll routine `RtlCreateUserProcessEx` (clean-room binary inference, ordinal 892, RVA 0xFB0C0).
/// @param userProcessContext [in,optional] Source type `ULONG_PTR`.
/// @param callbackContext [in,optional] Source type `ULONG_PTR`.
/// @param handle [in,optional] Source type `HANDLE`.
/// @param contextStruct [in] Source type `PVOID`.
/// @param outputValue [out] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtCreateUserProcess`
using TFnRtlCreateUserProcessEx = NtStatus(CBNT_NTAPI*)(
    ULongPtr userProcessContext,
    ULongPtr callbackContext,
    NtHandle handle,
    void* contextStruct,
    std::uint32_t* outputValue);
/// @brief Dynamically resolves `RtlCreateUserProcessEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateUserProcessEx, NativeError> ResolveRtlCreateUserProcessEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateUserProcessEx>(s_cache, ModuleNames::NtDll, "RtlCreateUserProcessEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateUserProcessEx(
    ULongPtr userProcessContext,
    ULongPtr callbackContext,
    NtHandle handle,
    void* contextStruct,
    std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveRtlCreateUserProcessEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userProcessContext, callbackContext, handle, contextStruct, outputValue);
}

/// @brief Exported ntdll routine `RtlCreateUserThread` (clean-room binary inference, ordinal 895, RVA 0xE46E0).
/// @param process [in] Source type `HANDLE`.
/// @param securityDescriptor [in] Source type `ULONG_PTR`.
/// @param creationFlags [in] Source type `ULONG`.
/// @param stackZeroBits [in] Source type `ULONG_PTR`.
/// @param stackSize [in] Source type `SIZE_T`.
/// @param stackSize2 [in] Source type `SIZE_T`.
/// @param startAddress [in] Source type `PVOID`.
/// @param parameter [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param inputBlock16 [in] Source type `const void*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=40B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateThreadEx`
using TFnRtlCreateUserThread = NtStatus(CBNT_NTAPI*)(
    NtHandle process,
    ULongPtr securityDescriptor,
    std::uint32_t creationFlags,
    ULongPtr stackZeroBits,
    SizeT stackSize,
    SizeT stackSize2,
    void* startAddress,
    void* parameter,
    void* outputPointer,
    const void* inputBlock16);
/// @brief Dynamically resolves `RtlCreateUserThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateUserThread, NativeError> ResolveRtlCreateUserThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateUserThread>(s_cache, ModuleNames::NtDll, "RtlCreateUserThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateUserThread(
    NtHandle process,
    ULongPtr securityDescriptor,
    std::uint32_t creationFlags,
    ULongPtr stackZeroBits,
    SizeT stackSize,
    SizeT stackSize2,
    void* startAddress,
    void* parameter,
    void* outputPointer,
    const void* inputBlock16) noexcept
{
    const auto fn = ResolveRtlCreateUserThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, securityDescriptor, creationFlags, stackZeroBits, stackSize, stackSize2, startAddress, parameter, outputPointer, inputBlock16);
}

/// @brief Exported ntdll routine `RtlDeNormalizeProcessParams` (clean-room binary inference, ordinal 901, RVA 0x125DB0).
/// @param outputBuffer [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlDeNormalizeProcessParams = NtStatus(CBNT_NTAPI*)(ULongPtr outputBuffer);
/// @brief Dynamically resolves `RtlDeNormalizeProcessParams` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeNormalizeProcessParams, NativeError> ResolveRtlDeNormalizeProcessParams() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeNormalizeProcessParams>(s_cache, ModuleNames::NtDll, "RtlDeNormalizeProcessParams");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeNormalizeProcessParams(ULongPtr outputBuffer) noexcept
{
    const auto fn = ResolveRtlDeNormalizeProcessParams();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer);
}

/// @brief Exported ntdll routine `RtlDeactivateActivationContext` (clean-room binary inference, ordinal 902, RVA 0x197B0).
/// @param flags [in] Source type `ULONG`.
/// @param exceptionRecord [in,optional] Source type `PEXCEPTION_RECORD`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
using TFnRtlDeactivateActivationContext = void(CBNT_NTAPI*)(std::uint32_t flags, void* exceptionRecord);
/// @brief Dynamically resolves `RtlDeactivateActivationContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeactivateActivationContext, NativeError> ResolveRtlDeactivateActivationContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeactivateActivationContext>(s_cache, ModuleNames::NtDll, "RtlDeactivateActivationContext");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlDeactivateActivationContext(std::uint32_t flags, void* exceptionRecord) noexcept
{
    const auto fn = ResolveRtlDeactivateActivationContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flags, exceptionRecord);
    return {};
}

/// @brief Exported ntdll routine `RtlDeactivateActivationContextUnsafeFast` (manual-audited, ordinal 903, RVA 0x2F720).
/// @param frame [in,out] Source type `PVOID`.
/// @return `void*`.
/// @note SysWOW64 __fastcall (ecx; ret 0).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`
/// @note Win32 callers: `kernelbase!GetQueuedCompletionStatusEx`, `kernelbase!SignalObjectAndWait`, `kernelbase!SleepEx`, `kernelbase!WaitForMultipleObjectsEx`, `kernelbase!WaitForSingleObjectEx`
using TFnRtlDeactivateActivationContextUnsafeFast = void*(CBNT_FASTCALL*)(void* frame);
/// @brief Dynamically resolves `RtlDeactivateActivationContextUnsafeFast` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeactivateActivationContextUnsafeFast, NativeError> ResolveRtlDeactivateActivationContextUnsafeFast() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeactivateActivationContextUnsafeFast>(s_cache, ModuleNames::NtDll, "RtlDeactivateActivationContextUnsafeFast");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlDeactivateActivationContextUnsafeFast(void* frame) noexcept
{
    const auto fn = ResolveRtlDeactivateActivationContextUnsafeFast();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(frame);
}

/// @brief Exported ntdll routine `RtlDeleteUmsThreadContext` (manual-audited, ordinal 933, RVA 0x149B80).
/// @return `NtStatus`.
/// @note The former request to destroy a scheduler thread context resolves to a shared unavailable-service entry on both inspected x64 builds. It returns STATUS_NOT_SUPPORTED immediately without reading arguments or modifying caller storage.
using TFnRtlDeleteUmsThreadContext = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlDeleteUmsThreadContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteUmsThreadContext, NativeError> ResolveRtlDeleteUmsThreadContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteUmsThreadContext>(s_cache, ModuleNames::NtDll, "RtlDeleteUmsThreadContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeleteUmsThreadContext() noexcept
{
    const auto fn = ResolveRtlDeleteUmsThreadContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlDestroyEnvironment` (clean-room binary inference, ordinal 940, RVA 0xB5F30).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`
using TFnRtlDestroyEnvironment = NtStatus(CBNT_NTAPI*)(void* baseAddress);
/// @brief Dynamically resolves `RtlDestroyEnvironment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDestroyEnvironment, NativeError> ResolveRtlDestroyEnvironment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDestroyEnvironment>(s_cache, ModuleNames::NtDll, "RtlDestroyEnvironment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDestroyEnvironment(void* baseAddress) noexcept
{
    const auto fn = ResolveRtlDestroyEnvironment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress);
}

/// @brief Exported ntdll routine `RtlDestroyProcessParameters` (clean-room binary inference, ordinal 945, RVA 0xFB070).
/// @param token [in] Source type `HANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`
using TFnRtlDestroyProcessParameters = NtStatus(CBNT_NTAPI*)(NtHandle token);
/// @brief Dynamically resolves `RtlDestroyProcessParameters` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDestroyProcessParameters, NativeError> ResolveRtlDestroyProcessParameters() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDestroyProcessParameters>(s_cache, ModuleNames::NtDll, "RtlDestroyProcessParameters");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDestroyProcessParameters(NtHandle token) noexcept
{
    const auto fn = ResolveRtlDestroyProcessParameters();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(token);
}

/// @brief Exported ntdll routine `RtlDisableThreadProfiling` (clean-room binary inference, ordinal 949, RVA 0x138C70).
/// @param performanceDataHandle [in] Source type `HANDLE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
/// @note Win32 callers: `kernel32!DisableThreadProfiling`
using TFnRtlDisableThreadProfiling = NtStatus(CBNT_NTAPI*)(NtHandle performanceDataHandle);
/// @brief Dynamically resolves `RtlDisableThreadProfiling` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDisableThreadProfiling, NativeError> ResolveRtlDisableThreadProfiling() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDisableThreadProfiling>(s_cache, ModuleNames::NtDll, "RtlDisableThreadProfiling");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDisableThreadProfiling(NtHandle performanceDataHandle) noexcept
{
    const auto fn = ResolveRtlDisableThreadProfiling();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(performanceDataHandle);
}

/// @brief Exported ntdll routine `RtlDllShutdownInProgress` (PDB-IPI-verified, ordinal 951, RVA 0xDEC00).
/// @return `std::uint8_t`.
/// @note Win32 callers: `bcrypt!BCryptOpenAlgorithmProvider`, `bcrypt!BCryptSignHash`, `bcrypt!BCryptVerifySignature`, `combase!CoMarshalInterface`, `combase!CoUnmarshalInterface`, `rpcrt4!RpcBindingFree`
using TFnRtlDllShutdownInProgress = std::uint8_t(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlDllShutdownInProgress` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDllShutdownInProgress, NativeError> ResolveRtlDllShutdownInProgress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDllShutdownInProgress>(s_cache, ModuleNames::NtDll, "RtlDllShutdownInProgress");
}
[[nodiscard]] inline std::expected<std::uint8_t, NativeError> InvokeRtlDllShutdownInProgress() noexcept
{
    const auto fn = ResolveRtlDllShutdownInProgress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlEnableThreadProfiling` (manual-audited, ordinal 971, RVA 0x138CE0).
/// @param threadHandle [in] Source type `HANDLE`.
/// @param flags [in] Source type `ULONG`.
/// @param hardwareCounters [in] Source type `ULONG64`.
/// @param performanceDataHandle [out] Source type `PHANDLE`.
/// @return `NtStatus`.
/// @note Official Win11 SDK um/winbase.h EnableThreadProfiling underlying routine; wntdll.pdb `_RtlEnableThreadProfiling@20` (4+4+8+4=20B).
/// @note Kernel path: `NtSetInformationThread`
/// @note Win32 callers: `kernel32!EnableThreadProfiling`
using TFnRtlEnableThreadProfiling = NtStatus(CBNT_NTAPI*)(
    NtHandle threadHandle,
    std::uint32_t flags,
    std::uint64_t hardwareCounters,
    NtHandle* performanceDataHandle);
/// @brief Dynamically resolves `RtlEnableThreadProfiling` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEnableThreadProfiling, NativeError> ResolveRtlEnableThreadProfiling() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEnableThreadProfiling>(s_cache, ModuleNames::NtDll, "RtlEnableThreadProfiling");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlEnableThreadProfiling(
    NtHandle threadHandle,
    std::uint32_t flags,
    std::uint64_t hardwareCounters,
    NtHandle* performanceDataHandle) noexcept
{
    const auto fn = ResolveRtlEnableThreadProfiling();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, flags, hardwareCounters, performanceDataHandle);
}

/// @brief Exported ntdll routine `RtlExecuteUmsThread` (manual-audited, ordinal 1002, RVA 0x149B80).
/// @return `NtStatus`.
/// @note The former request to resume execution of a scheduled thread resolves to a shared unavailable-service entry on both inspected x64 builds. It returns STATUS_NOT_SUPPORTED immediately without reading arguments or modifying caller storage.
using TFnRtlExecuteUmsThread = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlExecuteUmsThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlExecuteUmsThread, NativeError> ResolveRtlExecuteUmsThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlExecuteUmsThread>(s_cache, ModuleNames::NtDll, "RtlExecuteUmsThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlExecuteUmsThread() noexcept
{
    const auto fn = ResolveRtlExecuteUmsThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlExitUserProcess` (clean-room binary inference, ordinal 1003, RVA 0xC9860).
/// @param exitCode [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlpcConnectPort`, `NtAlpcSendWaitReceivePort`, `NtClose`, `NtDuplicateObject`, `NtQuerySystemInformation`, `NtTerminateProcess`, `NtTerminateThread`, `NtWaitForSingleObject`
/// @note Win32 callers: `kernel32!ExitProcess`, `kernelbase!FatalAppExitA`, `kernelbase!FatalAppExitW`
using TFnRtlExitUserProcess = void(CBNT_NTAPI*)(std::uint32_t exitCode);
/// @brief Dynamically resolves `RtlExitUserProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlExitUserProcess, NativeError> ResolveRtlExitUserProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlExitUserProcess>(s_cache, ModuleNames::NtDll, "RtlExitUserProcess");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlExitUserProcess(std::uint32_t exitCode) noexcept
{
    const auto fn = ResolveRtlExitUserProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(exitCode);
    return {};
}

/// @brief Exported ntdll routine `RtlExitUserThread` (clean-room binary inference, ordinal 1004, RVA 0xC9800).
/// @param exitCode [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlpcConnectPort`, `NtAlpcSendWaitReceivePort`, `NtClose`, `NtDuplicateObject`, `NtQueryInformationThread`, `NtQuerySystemInformation`, `NtTerminateProcess`, `NtTerminateThread`
/// @note Win32 callers: `kernelbase!DeleteFiber`, `kernelbase!FreeLibraryAndExitThread`
using TFnRtlExitUserThread = void(CBNT_NTAPI*)(std::uint32_t exitCode);
/// @brief Dynamically resolves `RtlExitUserThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlExitUserThread, NativeError> ResolveRtlExitUserThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlExitUserThread>(s_cache, ModuleNames::NtDll, "RtlExitUserThread");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlExitUserThread(std::uint32_t exitCode) noexcept
{
    const auto fn = ResolveRtlExitUserThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(exitCode);
    return {};
}

/// @brief Exported ntdll routine `RtlFlsAlloc` (clean-room binary inference, ordinal 1040, RVA 0x6F7F0).
/// @param callback [in] Source type `PVOID`.
/// @param callbackContext [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!FlsAlloc`
using TFnRtlFlsAlloc = void(CBNT_NTAPI*)(void* callback, ULongPtr callbackContext);
/// @brief Dynamically resolves `RtlFlsAlloc` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFlsAlloc, NativeError> ResolveRtlFlsAlloc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFlsAlloc>(s_cache, ModuleNames::NtDll, "RtlFlsAlloc");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlFlsAlloc(void* callback, ULongPtr callbackContext) noexcept
{
    const auto fn = ResolveRtlFlsAlloc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(callback, callbackContext);
    return {};
}

/// @brief Exported ntdll routine `RtlFlsAllocEx` (clean-room binary inference, ordinal 1041, RVA 0x6F700).
/// @param callback [in] Source type `PVOID`.
/// @param callbackContext [in] Source type `ULONG_PTR`.
/// @param callbackContext2 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
using TFnRtlFlsAllocEx = NtStatus(CBNT_NTAPI*)(void* callback, ULongPtr callbackContext, ULongPtr callbackContext2);
/// @brief Dynamically resolves `RtlFlsAllocEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFlsAllocEx, NativeError> ResolveRtlFlsAllocEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFlsAllocEx>(s_cache, ModuleNames::NtDll, "RtlFlsAllocEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFlsAllocEx(void* callback, ULongPtr callbackContext, ULongPtr callbackContext2) noexcept
{
    const auto fn = ResolveRtlFlsAllocEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(callback, callbackContext, callbackContext2);
}

/// @brief Exported ntdll routine `RtlFlsFree` (clean-room binary inference, ordinal 1042, RVA 0x102720).
/// @param flsIndex [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!FlsFree`
using TFnRtlFlsFree = void(CBNT_NTAPI*)(std::uint32_t flsIndex);
/// @brief Dynamically resolves `RtlFlsFree` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFlsFree, NativeError> ResolveRtlFlsFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFlsFree>(s_cache, ModuleNames::NtDll, "RtlFlsFree");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlFlsFree(std::uint32_t flsIndex) noexcept
{
    const auto fn = ResolveRtlFlsFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(flsIndex);
    return {};
}

/// @brief Exported ntdll routine `RtlFlsGetValue` (clean-room binary inference, ordinal 1043, RVA 0xD7930).
/// @param flsIndex [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!FlsGetValue`, `kernelbase!FlsGetValue`
using TFnRtlFlsGetValue = NtStatus(CBNT_NTAPI*)(std::uint32_t flsIndex, void* outputPointer);
/// @brief Dynamically resolves `RtlFlsGetValue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFlsGetValue, NativeError> ResolveRtlFlsGetValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFlsGetValue>(s_cache, ModuleNames::NtDll, "RtlFlsGetValue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFlsGetValue(std::uint32_t flsIndex, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlFlsGetValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flsIndex, outputPointer);
}

/// @brief Exported ntdll routine `RtlFlsGetValue2` (clean-room binary inference, ordinal 1044, RVA 0xD5B30).
/// @param tlsIndex [in] Source type `ULONG`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlFlsGetValue2 = void*(CBNT_NTAPI*)(std::uint32_t tlsIndex);
/// @brief Dynamically resolves `RtlFlsGetValue2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFlsGetValue2, NativeError> ResolveRtlFlsGetValue2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFlsGetValue2>(s_cache, ModuleNames::NtDll, "RtlFlsGetValue2");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlFlsGetValue2(std::uint32_t tlsIndex) noexcept
{
    const auto fn = ResolveRtlFlsGetValue2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tlsIndex);
}

/// @brief Exported ntdll routine `RtlFlsSetValue` (clean-room binary inference, ordinal 1045, RVA 0x6FA50).
/// @param flsIndex [in] Source type `ULONG`.
/// @param flsData [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!FlsSetValue`
using TFnRtlFlsSetValue = NtStatus(CBNT_NTAPI*)(std::uint32_t flsIndex, void* flsData);
/// @brief Dynamically resolves `RtlFlsSetValue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFlsSetValue, NativeError> ResolveRtlFlsSetValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFlsSetValue>(s_cache, ModuleNames::NtDll, "RtlFlsSetValue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFlsSetValue(std::uint32_t flsIndex, void* flsData) noexcept
{
    const auto fn = ResolveRtlFlsSetValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flsIndex, flsData);
}

/// @brief Exported ntdll routine `RtlFreeActivationContextStack` (clean-room binary inference, ordinal 1053, RVA 0xC9FF0).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`
/// @note Win32 callers: `kernelbase!CreateFiberEx`, `kernelbase!CreateRemoteThreadEx`, `kernelbase!DeleteFiber`
using TFnRtlFreeActivationContextStack = void(CBNT_NTAPI*)(void* baseAddress);
/// @brief Dynamically resolves `RtlFreeActivationContextStack` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFreeActivationContextStack, NativeError> ResolveRtlFreeActivationContextStack() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFreeActivationContextStack>(s_cache, ModuleNames::NtDll, "RtlFreeActivationContextStack");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlFreeActivationContextStack(void* baseAddress) noexcept
{
    const auto fn = ResolveRtlFreeActivationContextStack();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(baseAddress);
    return {};
}

/// @brief Exported ntdll routine `RtlFreeThreadActivationContextStack` (clean-room binary inference, ordinal 1061, RVA 0xC9FB0).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlFreeThreadActivationContextStack = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlFreeThreadActivationContextStack` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFreeThreadActivationContextStack, NativeError> ResolveRtlFreeThreadActivationContextStack() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFreeThreadActivationContextStack>(s_cache, ModuleNames::NtDll, "RtlFreeThreadActivationContextStack");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlFreeThreadActivationContextStack() noexcept
{
    const auto fn = ResolveRtlFreeThreadActivationContextStack();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlGetActiveActivationContext` (clean-room binary inference, ordinal 1070, RVA 0x8E540).
/// @param outputValue64 [out,optional] Source type `PULONG64`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlGetActiveActivationContext = NtStatus(CBNT_NTAPI*)(std::uint64_t* outputValue64);
/// @brief Dynamically resolves `RtlGetActiveActivationContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetActiveActivationContext, NativeError> ResolveRtlGetActiveActivationContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetActiveActivationContext>(s_cache, ModuleNames::NtDll, "RtlGetActiveActivationContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetActiveActivationContext(std::uint64_t* outputValue64) noexcept
{
    const auto fn = ResolveRtlGetActiveActivationContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputValue64);
}

/// @brief Exported ntdll routine `RtlGetConsoleSessionForegroundProcessId` (clean-room binary inference, ordinal 1077, RVA 0x14B0F0).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlGetConsoleSessionForegroundProcessId = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetConsoleSessionForegroundProcessId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetConsoleSessionForegroundProcessId, NativeError> ResolveRtlGetConsoleSessionForegroundProcessId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetConsoleSessionForegroundProcessId>(s_cache, ModuleNames::NtDll, "RtlGetConsoleSessionForegroundProcessId");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetConsoleSessionForegroundProcessId() noexcept
{
    const auto fn = ResolveRtlGetConsoleSessionForegroundProcessId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlGetCurrentDirectory_U` (clean-room binary inference, ordinal 1080, RVA 0x109A0).
/// @param bufferLength [in] Source type `ULONG`.
/// @param destination [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtClose`
/// @note Win32 callers: `kernelbase!GetCurrentDirectoryA`, `kernelbase!GetCurrentDirectoryW`, `kernelbase!GetDriveTypeW`
using TFnRtlGetCurrentDirectory_U = NtStatus(CBNT_NTAPI*)(std::uint32_t bufferLength, void* destination);
/// @brief Dynamically resolves `RtlGetCurrentDirectory_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetCurrentDirectory_U, NativeError> ResolveRtlGetCurrentDirectory_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetCurrentDirectory_U>(s_cache, ModuleNames::NtDll, "RtlGetCurrentDirectory_U");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetCurrentDirectory_U(std::uint32_t bufferLength, void* destination) noexcept
{
    const auto fn = ResolveRtlGetCurrentDirectory_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(bufferLength, destination);
}

/// @brief Exported ntdll routine `RtlGetCurrentPeb` (clean-room binary inference, ordinal 1081, RVA 0xF91A0).
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlGetCurrentPeb = void*(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetCurrentPeb` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetCurrentPeb, NativeError> ResolveRtlGetCurrentPeb() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetCurrentPeb>(s_cache, ModuleNames::NtDll, "RtlGetCurrentPeb");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlGetCurrentPeb() noexcept
{
    const auto fn = ResolveRtlGetCurrentPeb();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlGetCurrentProcessorNumber` (clean-room binary inference, ordinal 1082, RVA 0x16A9B0).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Kernel path: `NtGetCurrentProcessorNumber`
using TFnRtlGetCurrentProcessorNumber = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetCurrentProcessorNumber` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetCurrentProcessorNumber, NativeError> ResolveRtlGetCurrentProcessorNumber() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetCurrentProcessorNumber>(s_cache, ModuleNames::NtDll, "RtlGetCurrentProcessorNumber");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetCurrentProcessorNumber() noexcept
{
    const auto fn = ResolveRtlGetCurrentProcessorNumber();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlGetCurrentProcessorNumberEx` (clean-room binary inference, ordinal 1083, RVA 0x16AA20).
/// @param processorNumber [out] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtGetCurrentProcessorNumberEx`
using TFnRtlGetCurrentProcessorNumberEx = void(CBNT_NTAPI*)(void* processorNumber);
/// @brief Dynamically resolves `RtlGetCurrentProcessorNumberEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetCurrentProcessorNumberEx, NativeError> ResolveRtlGetCurrentProcessorNumberEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetCurrentProcessorNumberEx>(s_cache, ModuleNames::NtDll, "RtlGetCurrentProcessorNumberEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetCurrentProcessorNumberEx(void* processorNumber) noexcept
{
    const auto fn = ResolveRtlGetCurrentProcessorNumberEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(processorNumber);
    return {};
}

/// @brief Exported ntdll routine `RtlGetCurrentUmsThread` (manual-audited, ordinal 1087, RVA 0x149B90).
/// @param currentUmsThread [out] Source type `PUMS_CONTEXT*`.
/// @return `NtStatus`.
/// @note Clears the caller's thread-context pointer before reporting that user-mode scheduling is unavailable. The output address must remain writable even on this failure path.
using TFnRtlGetCurrentUmsThread = NtStatus(CBNT_NTAPI*)(UmsThreadContext** currentUmsThread);
/// @brief Dynamically resolves `RtlGetCurrentUmsThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetCurrentUmsThread, NativeError> ResolveRtlGetCurrentUmsThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetCurrentUmsThread>(s_cache, ModuleNames::NtDll, "RtlGetCurrentUmsThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetCurrentUmsThread(UmsThreadContext** currentUmsThread) noexcept
{
    const auto fn = ResolveRtlGetCurrentUmsThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(currentUmsThread);
}

/// @brief Exported ntdll routine `RtlGetEnabledExtendedFeatures` (manual-audited, ordinal 1092, RVA 0xDA030).
/// @param featureMask [in] Source type `ULONG64`.
/// @return `std::uint64_t`.
/// @note Official Win11 SDK XState helper; wntdll.pdb `_RtlGetEnabledExtendedFeatures@8` (8B).
using TFnRtlGetEnabledExtendedFeatures = std::uint64_t(CBNT_NTAPI*)(std::uint64_t featureMask);
/// @brief Dynamically resolves `RtlGetEnabledExtendedFeatures` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetEnabledExtendedFeatures, NativeError> ResolveRtlGetEnabledExtendedFeatures() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetEnabledExtendedFeatures>(s_cache, ModuleNames::NtDll, "RtlGetEnabledExtendedFeatures");
}
[[nodiscard]] inline std::expected<std::uint64_t, NativeError> InvokeRtlGetEnabledExtendedFeatures(std::uint64_t featureMask) noexcept
{
    const auto fn = ResolveRtlGetEnabledExtendedFeatures();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(featureMask);
}

/// @brief Exported ntdll routine `RtlGetExtendedContextLength` (clean-room binary inference, ordinal 1094, RVA 0xC5E20).
/// @param flags [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlGetExtendedContextLength = NtStatus(CBNT_NTAPI*)(std::uint32_t flags, void* outputPointer);
/// @brief Dynamically resolves `RtlGetExtendedContextLength` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetExtendedContextLength, NativeError> ResolveRtlGetExtendedContextLength() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetExtendedContextLength>(s_cache, ModuleNames::NtDll, "RtlGetExtendedContextLength");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetExtendedContextLength(std::uint32_t flags, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlGetExtendedContextLength();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outputPointer);
}

/// @brief Exported ntdll routine `RtlGetExtendedContextLength2` (manual-audited, ordinal 1095, RVA 0x1090F0).
/// @param contextFlags [in] Source type `ULONG`.
/// @param contextLength [out] Source type `PULONG`.
/// @param compactionMask [in] Source type `ULONG64`.
/// @return `NtStatus`.
/// @note Official Win11 SDK InitializeContext2 helper; wntdll.pdb `_RtlGetExtendedContextLength2@16` (4+4+8=16B).
using TFnRtlGetExtendedContextLength2 = NtStatus(CBNT_NTAPI*)(
    std::uint32_t contextFlags,
    std::uint32_t* contextLength,
    std::uint64_t compactionMask);
/// @brief Dynamically resolves `RtlGetExtendedContextLength2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetExtendedContextLength2, NativeError> ResolveRtlGetExtendedContextLength2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetExtendedContextLength2>(s_cache, ModuleNames::NtDll, "RtlGetExtendedContextLength2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetExtendedContextLength2(
    std::uint32_t contextFlags,
    std::uint32_t* contextLength,
    std::uint64_t compactionMask) noexcept
{
    const auto fn = ResolveRtlGetExtendedContextLength2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextFlags, contextLength, compactionMask);
}

/// @brief Exported ntdll routine `RtlGetExtendedFeaturesMask` (clean-room binary inference, ordinal 1096, RVA 0xDAA20).
/// @param contextEx [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetXStateFeaturesMask`
using TFnRtlGetExtendedFeaturesMask = void(CBNT_NTAPI*)(void* contextEx);
/// @brief Dynamically resolves `RtlGetExtendedFeaturesMask` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetExtendedFeaturesMask, NativeError> ResolveRtlGetExtendedFeaturesMask() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetExtendedFeaturesMask>(s_cache, ModuleNames::NtDll, "RtlGetExtendedFeaturesMask");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetExtendedFeaturesMask(void* contextEx) noexcept
{
    const auto fn = ResolveRtlGetExtendedFeaturesMask();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextEx);
    return {};
}

/// @brief Exported ntdll routine `RtlGetFeatureToggleConfiguration` (manual-audited, ordinal 1097, RVA 0x14B240).
/// @param featureId [in] Source type `ULONG`.
/// @param featureConfig [in] Source type `ULONGLONG`.
/// @param reserved [in,optional] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note SysWOW64 ret 10h (4+8+4 = 16B = 3 params; trailing arg unused in body).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnRtlGetFeatureToggleConfiguration = std::uint32_t(CBNT_NTAPI*)(std::uint32_t featureId, std::uint64_t featureConfig, void* reserved);
/// @brief Dynamically resolves `RtlGetFeatureToggleConfiguration` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetFeatureToggleConfiguration, NativeError> ResolveRtlGetFeatureToggleConfiguration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetFeatureToggleConfiguration>(s_cache, ModuleNames::NtDll, "RtlGetFeatureToggleConfiguration");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlGetFeatureToggleConfiguration(std::uint32_t featureId, std::uint64_t featureConfig, void* reserved) noexcept
{
    const auto fn = ResolveRtlGetFeatureToggleConfiguration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(featureId, featureConfig, reserved);
}

/// @brief Exported ntdll routine `RtlGetImageFileMachines` (clean-room binary inference, ordinal 1106, RVA 0x3E7C0).
/// @param dosFileName [in,optional] Source type `PCWSTR`.
/// @param machineTypeFlags [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateSection`, `NtMapViewOfSectionEx`, `NtOpenFile`, `NtQuerySection`, `NtUnmapViewOfSectionEx`
using TFnRtlGetImageFileMachines = NtStatus(CBNT_NTAPI*)(const wchar_t* dosFileName, void* machineTypeFlags);
/// @brief Dynamically resolves `RtlGetImageFileMachines` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetImageFileMachines, NativeError> ResolveRtlGetImageFileMachines() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetImageFileMachines>(s_cache, ModuleNames::NtDll, "RtlGetImageFileMachines");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetImageFileMachines(const wchar_t* dosFileName, void* machineTypeFlags) noexcept
{
    const auto fn = ResolveRtlGetImageFileMachines();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dosFileName, machineTypeFlags);
}

/// @brief Exported ntdll routine `RtlGetProcessPreferredUILanguages` (clean-room binary inference, ordinal 1128, RVA 0x104330).
/// @param flags [in,optional] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputValue [out] Source type `PULONG`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtInitializeNlsFiles`, `NtOpenKey`, `NtQueryInformationToken`, `NtQueryValueKey`, `NtUnmapViewOfSection`
using TFnRtlGetProcessPreferredUILanguages = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    void* outputPointer,
    std::uint32_t* outputValue,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlGetProcessPreferredUILanguages` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetProcessPreferredUILanguages, NativeError> ResolveRtlGetProcessPreferredUILanguages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetProcessPreferredUILanguages>(s_cache, ModuleNames::NtDll, "RtlGetProcessPreferredUILanguages");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetProcessPreferredUILanguages(
    std::uint32_t flags,
    void* outputPointer,
    std::uint32_t* outputValue,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlGetProcessPreferredUILanguages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outputPointer, outputValue, outputPointer2);
}

/// @brief Exported ntdll routine `RtlGetThreadErrorMode` (clean-room binary inference, ordinal 1143, RVA 0x82140).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!OpenFile`, `kernelbase!UnhandledExceptionFilter`
using TFnRtlGetThreadErrorMode = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetThreadErrorMode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetThreadErrorMode, NativeError> ResolveRtlGetThreadErrorMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetThreadErrorMode>(s_cache, ModuleNames::NtDll, "RtlGetThreadErrorMode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetThreadErrorMode() noexcept
{
    const auto fn = ResolveRtlGetThreadErrorMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlGetThreadLangIdByIndex` (clean-room binary inference, ordinal 1144, RVA 0x109DE0).
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param enabled2 [in] Source type `BOOLEAN`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlGetThreadLangIdByIndex = NtStatus(CBNT_NTAPI*)(
    ULongPtr enabled,
    NtBoolean enabled2,
    void* outputPointer,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlGetThreadLangIdByIndex` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetThreadLangIdByIndex, NativeError> ResolveRtlGetThreadLangIdByIndex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetThreadLangIdByIndex>(s_cache, ModuleNames::NtDll, "RtlGetThreadLangIdByIndex");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetThreadLangIdByIndex(
    ULongPtr enabled,
    NtBoolean enabled2,
    void* outputPointer,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlGetThreadLangIdByIndex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled, enabled2, outputPointer, outputPointer2);
}

/// @brief Exported ntdll routine `RtlGetThreadPreferredUILanguages` (clean-room binary inference, ordinal 1145, RVA 0x9DA60).
/// @param string [in] Source type `PCWSTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputValue [out] Source type `PULONG`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtGetMUIRegistryInfo`, `NtIsUILanguageComitted`, `NtOpenKey`, `NtProtectVirtualMemory`, `NtQueryInformationToken`
/// @note Win32 callers: `advapi32!LsaLookupPrivilegeDisplayName`, `kernelbase!LoadStringByReference`
using TFnRtlGetThreadPreferredUILanguages = NtStatus(CBNT_NTAPI*)(
    const wchar_t* string,
    void* outputPointer,
    std::uint32_t* outputValue,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlGetThreadPreferredUILanguages` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetThreadPreferredUILanguages, NativeError> ResolveRtlGetThreadPreferredUILanguages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetThreadPreferredUILanguages>(s_cache, ModuleNames::NtDll, "RtlGetThreadPreferredUILanguages");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetThreadPreferredUILanguages(
    const wchar_t* string,
    void* outputPointer,
    std::uint32_t* outputValue,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlGetThreadPreferredUILanguages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string, outputPointer, outputValue, outputPointer2);
}

/// @brief Exported ntdll routine `RtlGetThreadWorkOnBehalfTicket` (clean-room binary inference, ordinal 1146, RVA 0xDEB30).
/// @param outputPointer [out] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationThread`
using TFnRtlGetThreadWorkOnBehalfTicket = NtStatus(CBNT_NTAPI*)(void* outputPointer, std::uint32_t flags);
/// @brief Dynamically resolves `RtlGetThreadWorkOnBehalfTicket` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetThreadWorkOnBehalfTicket, NativeError> ResolveRtlGetThreadWorkOnBehalfTicket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetThreadWorkOnBehalfTicket>(s_cache, ModuleNames::NtDll, "RtlGetThreadWorkOnBehalfTicket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetThreadWorkOnBehalfTicket(void* outputPointer, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlGetThreadWorkOnBehalfTicket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, flags);
}

/// @brief Exported ntdll routine `RtlImageDirectoryEntryToData` (clean-room binary inference, ordinal 1163, RVA 0x64CD0).
/// @param baseAddress [in] Source type `PVOID`.
/// @param mappedAsImage [in] Source type `BOOLEAN`.
/// @param optionValue [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlImageDirectoryEntryToData = void*(CBNT_NTAPI*)(
    void* baseAddress,
    NtBoolean mappedAsImage,
    std::uint32_t optionValue,
    void* outputPointer);
/// @brief Dynamically resolves `RtlImageDirectoryEntryToData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlImageDirectoryEntryToData, NativeError> ResolveRtlImageDirectoryEntryToData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlImageDirectoryEntryToData>(s_cache, ModuleNames::NtDll, "RtlImageDirectoryEntryToData");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlImageDirectoryEntryToData(
    void* baseAddress,
    NtBoolean mappedAsImage,
    std::uint32_t optionValue,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlImageDirectoryEntryToData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress, mappedAsImage, optionValue, outputPointer);
}

/// @brief Exported ntdll routine `RtlImageNtHeader` (clean-room binary inference, ordinal 1164, RVA 0xDBA90).
/// @param libModule [in] Source type `PVOID`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!GetBinaryTypeW`, `kernelbase!CreateProcessInternalW`, `kernelbase!FreeLibrary`, `kernelbase!FreeLibraryAndExitThread`, `rpcrt4!RpcMgmtSetServerStackSize`
using TFnRtlImageNtHeader = void*(CBNT_NTAPI*)(void* libModule);
/// @brief Dynamically resolves `RtlImageNtHeader` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlImageNtHeader, NativeError> ResolveRtlImageNtHeader() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlImageNtHeader>(s_cache, ModuleNames::NtDll, "RtlImageNtHeader");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlImageNtHeader(void* libModule) noexcept
{
    const auto fn = ResolveRtlImageNtHeader();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(libModule);
}

/// @brief Exported ntdll routine `RtlImageNtHeaderEx` (manual-audited, ordinal 1165, RVA 0x3E3D0).
/// @param flags [in] Source type `ULONG`.
/// @param baseOfImage [out] Source type `PVOID`.
/// @param size [in] Source type `ULONG64`.
/// @param outHeaders [out,optional] Source type `PVOID*`.
/// @return `NtStatus`.
/// @note Official MicrosoftDocs RtlImageNtHeaderEx + Proof Layer 5 deref invariant + wntdll.pdb `_RtlImageNtHeaderEx@20` (4+4+8+4=20B).
/// @note Win32 callers: `imagehlp!CheckSumMappedFile`, `ntdll!RtlGetImageFileMachines`
using TFnRtlImageNtHeaderEx = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    void* baseOfImage,
    std::uint64_t size,
    void** outHeaders);
/// @brief Dynamically resolves `RtlImageNtHeaderEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlImageNtHeaderEx, NativeError> ResolveRtlImageNtHeaderEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlImageNtHeaderEx>(s_cache, ModuleNames::NtDll, "RtlImageNtHeaderEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlImageNtHeaderEx(
    std::uint32_t flags,
    void* baseOfImage,
    std::uint64_t size,
    void** outHeaders) noexcept
{
    const auto fn = ResolveRtlImageNtHeaderEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, baseOfImage, size, outHeaders);
}

/// @brief Exported ntdll routine `RtlImageRvaToVa` (clean-room binary inference, ordinal 1167, RVA 0xE10B0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param base [in] Source type `PVOID`.
/// @param rva [in] Source type `ULONG`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlImageRvaToVa = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* base, std::uint32_t rva, void* outputPointer);
/// @brief Dynamically resolves `RtlImageRvaToVa` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlImageRvaToVa, NativeError> ResolveRtlImageRvaToVa() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlImageRvaToVa>(s_cache, ModuleNames::NtDll, "RtlImageRvaToVa");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlImageRvaToVa(void* objectPointer, void* base, std::uint32_t rva, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlImageRvaToVa();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, base, rva, outputPointer);
}

/// @brief Exported ntdll routine `RtlInitializeContext` (clean-room binary inference, ordinal 1191, RVA 0x14BD90).
/// @param unusedArg1 [in] Source type `ULONG_PTR`.
/// @param context [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param initialPc [in] Source type `ULONG_PTR`.
/// @param initialSp [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
using TFnRtlInitializeContext = void(CBNT_NTAPI*)(
    ULongPtr unusedArg1,
    ULongPtr context,
    ULongPtr parameter,
    ULongPtr initialPc,
    ULongPtr initialSp);
/// @brief Dynamically resolves `RtlInitializeContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeContext, NativeError> ResolveRtlInitializeContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeContext>(s_cache, ModuleNames::NtDll, "RtlInitializeContext");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlInitializeContext(
    ULongPtr unusedArg1,
    ULongPtr context,
    ULongPtr parameter,
    ULongPtr initialPc,
    ULongPtr initialSp) noexcept
{
    const auto fn = ResolveRtlInitializeContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(unusedArg1, context, parameter, initialPc, initialSp);
    return {};
}

/// @brief Exported ntdll routine `RtlInitializeExtendedContext` (clean-room binary inference, ordinal 1196, RVA 0xC5DA0).
/// @param context [out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlInitializeExtendedContext = NtStatus(CBNT_NTAPI*)(void* context, void* outputPointer, void* outputPointer2);
/// @brief Dynamically resolves `RtlInitializeExtendedContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeExtendedContext, NativeError> ResolveRtlInitializeExtendedContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeExtendedContext>(s_cache, ModuleNames::NtDll, "RtlInitializeExtendedContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitializeExtendedContext(void* context, void* outputPointer, void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlInitializeExtendedContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, outputPointer, outputPointer2);
}

/// @brief Exported ntdll routine `RtlInitializeExtendedContext2` (manual-audited, ordinal 1197, RVA 0xC6EB0).
/// @param context [out] Source type `PVOID`.
/// @param contextFlags [out] Source type `PVOID`.
/// @param contextEx [out] Source type `PVOID*`.
/// @param compactionMask [in] Source type `ULONG64`.
/// @return `NtStatus`.
/// @note Official Win11 SDK InitializeContext2 helper; wntdll.pdb `_RtlInitializeExtendedContext2@20` (4+4+4+8=20B).
/// @note Win32 callers: `ntdll!RtlRaiseException`, `ntdll!RtlUnwind`, `ntdll!RtlUnwindEx`
using TFnRtlInitializeExtendedContext2 = NtStatus(CBNT_NTAPI*)(
    void* context,
    void* contextFlags,
    void** contextEx,
    std::uint64_t compactionMask);
/// @brief Dynamically resolves `RtlInitializeExtendedContext2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeExtendedContext2, NativeError> ResolveRtlInitializeExtendedContext2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeExtendedContext2>(s_cache, ModuleNames::NtDll, "RtlInitializeExtendedContext2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitializeExtendedContext2(
    void* context,
    void* contextFlags,
    void** contextEx,
    std::uint64_t compactionMask) noexcept
{
    const auto fn = ResolveRtlInitializeExtendedContext2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(context, contextFlags, contextEx, compactionMask);
}

/// @brief Exported ntdll routine `RtlIsActivationContextActive` (clean-room binary inference, ordinal 1243, RVA 0x13AD50).
/// @param activationContextActive [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlIsActivationContextActive = NtBoolean(CBNT_NTAPI*)(ULongPtr activationContextActive);
/// @brief Dynamically resolves `RtlIsActivationContextActive` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsActivationContextActive, NativeError> ResolveRtlIsActivationContextActive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsActivationContextActive>(s_cache, ModuleNames::NtDll, "RtlIsActivationContextActive");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsActivationContextActive(ULongPtr activationContextActive) noexcept
{
    const auto fn = ResolveRtlIsActivationContextActive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(activationContextActive);
}

/// @brief Exported ntdll routine `RtlIsCurrentProcess` (clean-room binary inference, ordinal 1249, RVA 0xE2660).
/// @param secondObjectHandle [in] Source type `HANDLE`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtCompareObjects`
using TFnRtlIsCurrentProcess = NtBoolean(CBNT_NTAPI*)(NtHandle secondObjectHandle);
/// @brief Dynamically resolves `RtlIsCurrentProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsCurrentProcess, NativeError> ResolveRtlIsCurrentProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsCurrentProcess>(s_cache, ModuleNames::NtDll, "RtlIsCurrentProcess");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsCurrentProcess(NtHandle secondObjectHandle) noexcept
{
    const auto fn = ResolveRtlIsCurrentProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(secondObjectHandle);
}

/// @brief Exported ntdll routine `RtlIsCurrentThread` (clean-room binary inference, ordinal 1250, RVA 0x102740).
/// @param secondObjectHandle [in] Source type `HANDLE`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtCompareObjects`
using TFnRtlIsCurrentThread = NtBoolean(CBNT_NTAPI*)(NtHandle secondObjectHandle);
/// @brief Dynamically resolves `RtlIsCurrentThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsCurrentThread, NativeError> ResolveRtlIsCurrentThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsCurrentThread>(s_cache, ModuleNames::NtDll, "RtlIsCurrentThread");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsCurrentThread(NtHandle secondObjectHandle) noexcept
{
    const auto fn = ResolveRtlIsCurrentThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(secondObjectHandle);
}

/// @brief Exported ntdll routine `RtlIsCurrentThreadAttachExempt` (clean-room binary inference, ordinal 1251, RVA 0xEEB80).
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlIsCurrentThreadAttachExempt = NtBoolean(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlIsCurrentThreadAttachExempt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsCurrentThreadAttachExempt, NativeError> ResolveRtlIsCurrentThreadAttachExempt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsCurrentThreadAttachExempt>(s_cache, ModuleNames::NtDll, "RtlIsCurrentThreadAttachExempt");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsCurrentThreadAttachExempt() noexcept
{
    const auto fn = ResolveRtlIsCurrentThreadAttachExempt();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlIsEnclaveFeaturePresent` (clean-room binary inference, ordinal 1255, RVA 0x14B130).
/// @param enclaveType [in] Source type `ULONG`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!IsEnclaveTypeSupported`
using TFnRtlIsEnclaveFeaturePresent = NtBoolean(CBNT_NTAPI*)(std::uint32_t enclaveType);
/// @brief Dynamically resolves `RtlIsEnclaveFeaturePresent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsEnclaveFeaturePresent, NativeError> ResolveRtlIsEnclaveFeaturePresent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsEnclaveFeaturePresent>(s_cache, ModuleNames::NtDll, "RtlIsEnclaveFeaturePresent");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsEnclaveFeaturePresent(std::uint32_t enclaveType) noexcept
{
    const auto fn = ResolveRtlIsEnclaveFeaturePresent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enclaveType);
}

/// @brief Exported ntdll routine `RtlIsFeatureEnabledForEnterprise` (clean-room binary inference, ordinal 1256, RVA 0x14C150).
/// @param featureEnabledForEnterprise [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtQueryLicenseValue`
using TFnRtlIsFeatureEnabledForEnterprise = NtBoolean(CBNT_NTAPI*)(ULongPtr featureEnabledForEnterprise);
/// @brief Dynamically resolves `RtlIsFeatureEnabledForEnterprise` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsFeatureEnabledForEnterprise, NativeError> ResolveRtlIsFeatureEnabledForEnterprise() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsFeatureEnabledForEnterprise>(s_cache, ModuleNames::NtDll, "RtlIsFeatureEnabledForEnterprise");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsFeatureEnabledForEnterprise(ULongPtr featureEnabledForEnterprise) noexcept
{
    const auto fn = ResolveRtlIsFeatureEnabledForEnterprise();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(featureEnabledForEnterprise);
}

/// @brief Exported ntdll routine `RtlIsProcessorFeaturePresent` (clean-room binary inference, ordinal 1271, RVA 0x94430).
/// @param processorFeature [in] Source type `ULONG`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!IsProcessorFeaturePresent`
using TFnRtlIsProcessorFeaturePresent = NtBoolean(CBNT_NTAPI*)(std::uint32_t processorFeature);
/// @brief Dynamically resolves `RtlIsProcessorFeaturePresent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsProcessorFeaturePresent, NativeError> ResolveRtlIsProcessorFeaturePresent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsProcessorFeaturePresent>(s_cache, ModuleNames::NtDll, "RtlIsProcessorFeaturePresent");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsProcessorFeaturePresent(std::uint32_t processorFeature) noexcept
{
    const auto fn = ResolveRtlIsProcessorFeaturePresent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processorFeature);
}

/// @brief Exported ntdll routine `RtlIsThreadWithinLoaderCallout` (clean-room binary inference, ordinal 1274, RVA 0xF85B0).
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Win32 callers: `user32!DrawCaption`, `user32!DrawFrameControl`, `user32!EnableScrollBar`, `user32!GetScrollInfo`, `user32!GetSystemMetrics`, `user32!GetSystemMetricsForDpi`
using TFnRtlIsThreadWithinLoaderCallout = NtBoolean(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlIsThreadWithinLoaderCallout` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsThreadWithinLoaderCallout, NativeError> ResolveRtlIsThreadWithinLoaderCallout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsThreadWithinLoaderCallout>(s_cache, ModuleNames::NtDll, "RtlIsThreadWithinLoaderCallout");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsThreadWithinLoaderCallout() noexcept
{
    const auto fn = ResolveRtlIsThreadWithinLoaderCallout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlKnownExceptionFilter` (clean-room binary inference, ordinal 1281, RVA 0x104280).
/// @param exceptionInfo [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!UnhandledExceptionFilter`
using TFnRtlKnownExceptionFilter = void(CBNT_NTAPI*)(void* exceptionInfo);
/// @brief Dynamically resolves `RtlKnownExceptionFilter` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlKnownExceptionFilter, NativeError> ResolveRtlKnownExceptionFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlKnownExceptionFilter>(s_cache, ModuleNames::NtDll, "RtlKnownExceptionFilter");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlKnownExceptionFilter(void* exceptionInfo) noexcept
{
    const auto fn = ResolveRtlKnownExceptionFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(exceptionInfo);
    return {};
}

/// @brief Exported ntdll routine `RtlLocateExtendedFeature` (clean-room binary inference, ordinal 1295, RVA 0x104B10).
/// @param objectPointer [in] Source type `PVOID`.
/// @param featureId [in] Source type `ULONG`.
/// @param length [in] Source type `PULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!LocateXStateFeature`
using TFnRtlLocateExtendedFeature = void(CBNT_NTAPI*)(void* objectPointer, std::uint32_t featureId, std::uint32_t* length);
/// @brief Dynamically resolves `RtlLocateExtendedFeature` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLocateExtendedFeature, NativeError> ResolveRtlLocateExtendedFeature() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLocateExtendedFeature>(s_cache, ModuleNames::NtDll, "RtlLocateExtendedFeature");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlLocateExtendedFeature(void* objectPointer, std::uint32_t featureId, std::uint32_t* length) noexcept
{
    const auto fn = ResolveRtlLocateExtendedFeature();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(objectPointer, featureId, length);
    return {};
}

/// @brief Exported ntdll routine `RtlLocateExtendedFeature2` (clean-room binary inference, ordinal 1296, RVA 0x213A0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param optionValue [in] Source type `ULONG`.
/// @param contextStruct [in] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlLocateExtendedFeature2 = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    std::uint32_t optionValue,
    void* contextStruct,
    void* outputPointer);
/// @brief Dynamically resolves `RtlLocateExtendedFeature2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLocateExtendedFeature2, NativeError> ResolveRtlLocateExtendedFeature2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLocateExtendedFeature2>(s_cache, ModuleNames::NtDll, "RtlLocateExtendedFeature2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLocateExtendedFeature2(
    void* objectPointer,
    std::uint32_t optionValue,
    void* contextStruct,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlLocateExtendedFeature2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, optionValue, contextStruct, outputPointer);
}

/// @brief Exported ntdll routine `RtlLocateLegacyContext` (clean-room binary inference, ordinal 1297, RVA 0xE5E20).
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlLocateLegacyContext = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* outputPointer);
/// @brief Dynamically resolves `RtlLocateLegacyContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLocateLegacyContext, NativeError> ResolveRtlLocateLegacyContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLocateLegacyContext>(s_cache, ModuleNames::NtDll, "RtlLocateLegacyContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlLocateLegacyContext(void* objectPointer, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlLocateLegacyContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, outputPointer);
}

/// @brief Exported ntdll routine `RtlNormalizeProcessParams` (clean-room binary inference, ordinal 1330, RVA 0xFB180).
/// @param outputBuffer [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlNormalizeProcessParams = NtStatus(CBNT_NTAPI*)(ULongPtr outputBuffer);
/// @brief Dynamically resolves `RtlNormalizeProcessParams` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNormalizeProcessParams, NativeError> ResolveRtlNormalizeProcessParams() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNormalizeProcessParams>(s_cache, ModuleNames::NtDll, "RtlNormalizeProcessParams");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlNormalizeProcessParams(ULongPtr outputBuffer) noexcept
{
    const auto fn = ResolveRtlNormalizeProcessParams();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer);
}

/// @brief Exported ntdll routine `RtlNotifyFeatureToggleUsage` (manual-audited, ordinal 1333, RVA 0x14B3F0).
/// @param featureId [in] Source type `ULONG`.
/// @param featureConfig [in] Source type `ULONGLONG`.
/// @param action [in] Source type `ULONG`.
/// @return `std::uint32_t`.
/// @note SysWOW64 ret 10h (4+8+4 = 16B = 3 params) on 26100 & 26340; returns ULONG bitmask (0 or 4), takes (FeatureId, ULONGLONG FeatureConfiguration, Action).h:12981 declares NTSTATUS (PVOID, ULONG, ULONG) = 12B.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQuerySystemInformationEx`, `NtQueryWnfStateData`, `NtSetInformationThread`
using TFnRtlNotifyFeatureToggleUsage = std::uint32_t(CBNT_NTAPI*)(
    std::uint32_t featureId,
    std::uint64_t featureConfig,
    std::uint32_t action);
/// @brief Dynamically resolves `RtlNotifyFeatureToggleUsage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNotifyFeatureToggleUsage, NativeError> ResolveRtlNotifyFeatureToggleUsage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNotifyFeatureToggleUsage>(s_cache, ModuleNames::NtDll, "RtlNotifyFeatureToggleUsage");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlNotifyFeatureToggleUsage(
    std::uint32_t featureId,
    std::uint64_t featureConfig,
    std::uint32_t action) noexcept
{
    const auto fn = ResolveRtlNotifyFeatureToggleUsage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(featureId, featureConfig, action);
}

/// @brief Exported ntdll routine `RtlNotifyFeatureUsage` (PDB-IPI-verified, ordinal 1334, RVA 0xD45E0).
/// @param rtlFeatureUsageReport [in,out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtQuerySystemInformationEx`, `NtQueryWnfStateData`, `NtSetInformationThread`, `NtTerminateProcess`, `NtUnmapViewOfSection`, `NtUpdateWnfStateData`
using TFnRtlNotifyFeatureUsage = NtStatus(CBNT_NTAPI*)(void* rtlFeatureUsageReport);
/// @brief Dynamically resolves `RtlNotifyFeatureUsage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNotifyFeatureUsage, NativeError> ResolveRtlNotifyFeatureUsage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNotifyFeatureUsage>(s_cache, ModuleNames::NtDll, "RtlNotifyFeatureUsage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlNotifyFeatureUsage(void* rtlFeatureUsageReport) noexcept
{
    const auto fn = ResolveRtlNotifyFeatureUsage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rtlFeatureUsageReport);
}

/// @brief Exported ntdll routine `RtlNtStatusToDosErrorNoTeb` (SDK-verified, ordinal 1337, RVA 0x53470).
/// @param status [in] Source type `NTSTATUS`.
/// @return `std::uint32_t`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
/// @note Win32 callers: `cfgmgr32!CMP_Register_Notification`, `cfgmgr32!SwDeviceCreate`, `kernel32!DisableThreadProfiling`, `kernel32!EnableThreadProfiling`, `kernel32!QueryThreadProfiling`, `kernel32!ReadThreadProfilingData`
using TFnRtlNtStatusToDosErrorNoTeb = std::uint32_t(CBNT_NTAPI*)(NtStatus status);
/// @brief Dynamically resolves `RtlNtStatusToDosErrorNoTeb` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNtStatusToDosErrorNoTeb, NativeError> ResolveRtlNtStatusToDosErrorNoTeb() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNtStatusToDosErrorNoTeb>(s_cache, ModuleNames::NtDll, "RtlNtStatusToDosErrorNoTeb");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlNtStatusToDosErrorNoTeb(NtStatus status) noexcept
{
    const auto fn = ResolveRtlNtStatusToDosErrorNoTeb();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(status);
}

/// @brief Exported ntdll routine `RtlOpenCrossProcessEmulatorWorkConnection` (clean-room binary inference, ordinal 1351, RVA 0xE24F0).
/// @param processHandle [in] Source type `HANDLE`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCompareObjects`, `NtDuplicateObject`, `NtMapViewOfSection`, `NtQueryInformationProcess`, `NtReadVirtualMemory`, `NtUnmapViewOfSection`
/// @note Win32 callers: `kernelbase!FlushInstructionCache`, `kernelbase!WriteProcessMemory`
using TFnRtlOpenCrossProcessEmulatorWorkConnection = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, void* outputPointer, void* outputPointer2);
/// @brief Dynamically resolves `RtlOpenCrossProcessEmulatorWorkConnection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlOpenCrossProcessEmulatorWorkConnection, NativeError> ResolveRtlOpenCrossProcessEmulatorWorkConnection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlOpenCrossProcessEmulatorWorkConnection>(s_cache, ModuleNames::NtDll, "RtlOpenCrossProcessEmulatorWorkConnection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlOpenCrossProcessEmulatorWorkConnection(NtHandle processHandle, void* outputPointer, void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlOpenCrossProcessEmulatorWorkConnection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, outputPointer, outputPointer2);
}

/// @brief Exported ntdll routine `RtlOverwriteFeatureConfigurationBuffer` (manual-audited, ordinal 1354, RVA 0x14C740).
/// @param previousChangeStamp [in,optional] Source type `PVOID`.
/// @param configurationType [in] Source type `ULONG`.
/// @param configurationBuffer [in] Source type `PVOID`.
/// @param bufferSize [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtSetSystemInformation`
using TFnRtlOverwriteFeatureConfigurationBuffer = NtStatus(CBNT_NTAPI*)(
    void* previousChangeStamp,
    std::uint32_t configurationType,
    void* configurationBuffer,
    std::uint32_t bufferSize);
/// @brief Dynamically resolves `RtlOverwriteFeatureConfigurationBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlOverwriteFeatureConfigurationBuffer, NativeError> ResolveRtlOverwriteFeatureConfigurationBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlOverwriteFeatureConfigurationBuffer>(s_cache, ModuleNames::NtDll, "RtlOverwriteFeatureConfigurationBuffer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlOverwriteFeatureConfigurationBuffer(
    void* previousChangeStamp,
    std::uint32_t configurationType,
    void* configurationBuffer,
    std::uint32_t bufferSize) noexcept
{
    const auto fn = ResolveRtlOverwriteFeatureConfigurationBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(previousChangeStamp, configurationType, configurationBuffer, bufferSize);
}

/// @brief Exported ntdll routine `RtlPrepareForProcessCloning` (clean-room binary inference, ordinal 1361, RVA 0x163DD0).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlPrepareForProcessCloning = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlPrepareForProcessCloning` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlPrepareForProcessCloning, NativeError> ResolveRtlPrepareForProcessCloning() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlPrepareForProcessCloning>(s_cache, ModuleNames::NtDll, "RtlPrepareForProcessCloning");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlPrepareForProcessCloning() noexcept
{
    const auto fn = ResolveRtlPrepareForProcessCloning();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlProcessFlsData` (clean-room binary inference, ordinal 1362, RVA 0xF0730).
/// @param baseAddress [out,optional] Source type `PVOID`.
/// @param srwLock [in,out] Source type `PRTL_SRWLOCK`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!DeleteFiber`
using TFnRtlProcessFlsData = void(CBNT_NTAPI*)(void* baseAddress, RtlSrwLock* srwLock);
/// @brief Dynamically resolves `RtlProcessFlsData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlProcessFlsData, NativeError> ResolveRtlProcessFlsData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlProcessFlsData>(s_cache, ModuleNames::NtDll, "RtlProcessFlsData");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlProcessFlsData(void* baseAddress, RtlSrwLock* srwLock) noexcept
{
    const auto fn = ResolveRtlProcessFlsData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(baseAddress, srwLock);
    return {};
}

/// @brief Exported ntdll routine `RtlQueryActivationContextApplicationSettings` (clean-room binary inference, ordinal 1366, RVA 0xEA930).
/// @param unusedArg1 [in] Source type `ULONG_PTR`.
/// @param inputData [in,optional] Source type `ULONG_PTR`.
/// @param length [in,optional] Source type `ULONG_PTR`.
/// @param string [in,optional] Source type `PCWSTR`.
/// @param destination [out] Source type `PVOID`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Kernel path: `NtContinue`, `NtContinueEx`, `NtQueryDebugFilterState`, `NtRaiseException`
using TFnRtlQueryActivationContextApplicationSettings = NtStatus(CBNT_NTAPI*)(
    ULongPtr unusedArg1,
    ULongPtr inputData,
    ULongPtr length,
    const wchar_t* string,
    void* destination,
    const void* inputBuffer,
    void* outputPointer);
/// @brief Dynamically resolves `RtlQueryActivationContextApplicationSettings` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryActivationContextApplicationSettings, NativeError> ResolveRtlQueryActivationContextApplicationSettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryActivationContextApplicationSettings>(s_cache, ModuleNames::NtDll, "RtlQueryActivationContextApplicationSettings");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryActivationContextApplicationSettings(
    ULongPtr unusedArg1,
    ULongPtr inputData,
    ULongPtr length,
    const wchar_t* string,
    void* destination,
    const void* inputBuffer,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlQueryActivationContextApplicationSettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedArg1, inputData, length, string, destination, inputBuffer, outputPointer);
}

/// @brief Exported ntdll routine `RtlQueryAllFeatureConfigurations` (clean-room binary inference, ordinal 1367, RVA 0xD4530).
/// @param featureId [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @param unusedArg4 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtUnmapViewOfSection`, `NtWaitForAlertByThreadId`
using TFnRtlQueryAllFeatureConfigurations = NtStatus(CBNT_NTAPI*)(
    ULongPtr featureId,
    void* outputPointer,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4);
/// @brief Dynamically resolves `RtlQueryAllFeatureConfigurations` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryAllFeatureConfigurations, NativeError> ResolveRtlQueryAllFeatureConfigurations() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryAllFeatureConfigurations>(s_cache, ModuleNames::NtDll, "RtlQueryAllFeatureConfigurations");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryAllFeatureConfigurations(
    ULongPtr featureId,
    void* outputPointer,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4) noexcept
{
    const auto fn = ResolveRtlQueryAllFeatureConfigurations();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(featureId, outputPointer, unusedArg3, unusedArg4);
}

/// @brief Exported ntdll routine `RtlQueryAllInternalFeatureConfigurations` (clean-room binary inference, ordinal 1368, RVA 0xD3F80).
/// @param featureId [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @param unusedArg4 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtUnmapViewOfSection`, `NtWaitForAlertByThreadId`
using TFnRtlQueryAllInternalFeatureConfigurations = NtStatus(CBNT_NTAPI*)(
    ULongPtr featureId,
    void* outputPointer,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4);
/// @brief Dynamically resolves `RtlQueryAllInternalFeatureConfigurations` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryAllInternalFeatureConfigurations, NativeError> ResolveRtlQueryAllInternalFeatureConfigurations() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryAllInternalFeatureConfigurations>(s_cache, ModuleNames::NtDll, "RtlQueryAllInternalFeatureConfigurations");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryAllInternalFeatureConfigurations(
    ULongPtr featureId,
    void* outputPointer,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4) noexcept
{
    const auto fn = ResolveRtlQueryAllInternalFeatureConfigurations();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(featureId, outputPointer, unusedArg3, unusedArg4);
}

/// @brief Exported ntdll routine `RtlQueryEnvironmentVariable` (clean-room binary inference, ordinal 1375, RVA 0xB8670).
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param name [in] Source type `PCWSTR`.
/// @param destination [out,optional] Source type `PVOID`.
/// @param destination2 [out,optional] Source type `PVOID`.
/// @param size [in] Source type `ULONG`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`
/// @note Win32 callers: `kernelbase!GetEnvironmentVariableW`
using TFnRtlQueryEnvironmentVariable = NtStatus(CBNT_NTAPI*)(
    void* outputPointer,
    const wchar_t* name,
    void* destination,
    void* destination2,
    std::uint32_t size,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlQueryEnvironmentVariable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryEnvironmentVariable, NativeError> ResolveRtlQueryEnvironmentVariable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryEnvironmentVariable>(s_cache, ModuleNames::NtDll, "RtlQueryEnvironmentVariable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryEnvironmentVariable(
    void* outputPointer,
    const wchar_t* name,
    void* destination,
    void* destination2,
    std::uint32_t size,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlQueryEnvironmentVariable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, name, destination, destination2, size, outputPointer2);
}

/// @brief Exported ntdll routine `RtlQueryEnvironmentVariable_U` (clean-room binary inference, ordinal 1376, RVA 0xB83A0).
/// @param outputPointer [out] Source type `PVOID`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
/// @note Win32 callers: `kernelbase!GetEnvironmentVariableA`, `kernelbase!GetTempPath2W`, `kernelbase!GetTempPathW`
using TFnRtlQueryEnvironmentVariable_U = NtStatus(CBNT_NTAPI*)(void* outputPointer, void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlQueryEnvironmentVariable_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryEnvironmentVariable_U, NativeError> ResolveRtlQueryEnvironmentVariable_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryEnvironmentVariable_U>(s_cache, ModuleNames::NtDll, "RtlQueryEnvironmentVariable_U");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryEnvironmentVariable_U(void* outputPointer, void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlQueryEnvironmentVariable_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `RtlQueryFeatureConfiguration` (PDB-IPI-verified, ordinal 1377, RVA 0xD47F0).
/// @param unsignedint [in] Source type `ULONG`.
/// @param rtlFeatureConfigurationType [in] Source type `RTL_FEATURE_CONFIGURATION_TYPE`.
/// @param outputPointer [in,out] Source type `ULONG64*`.
/// @param rtlFeatureConfiguration [in,out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtUnmapViewOfSection`, `NtWaitForAlertByThreadId`
using TFnRtlQueryFeatureConfiguration = NtStatus(CBNT_NTAPI*)(
    std::uint32_t unsignedint,
    std::uint32_t rtlFeatureConfigurationType,
    std::uint64_t* outputPointer,
    void* rtlFeatureConfiguration);
/// @brief Dynamically resolves `RtlQueryFeatureConfiguration` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryFeatureConfiguration, NativeError> ResolveRtlQueryFeatureConfiguration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryFeatureConfiguration>(s_cache, ModuleNames::NtDll, "RtlQueryFeatureConfiguration");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryFeatureConfiguration(
    std::uint32_t unsignedint,
    std::uint32_t rtlFeatureConfigurationType,
    std::uint64_t* outputPointer,
    void* rtlFeatureConfiguration) noexcept
{
    const auto fn = ResolveRtlQueryFeatureConfiguration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unsignedint, rtlFeatureConfigurationType, outputPointer, rtlFeatureConfiguration);
}

/// @brief Exported ntdll routine `RtlQueryFeatureConfigurationChangeStamp` (PDB-IPI-verified, ordinal 1378, RVA 0xF8E90).
/// @return `std::uint64_t`.
using TFnRtlQueryFeatureConfigurationChangeStamp = std::uint64_t(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlQueryFeatureConfigurationChangeStamp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryFeatureConfigurationChangeStamp, NativeError> ResolveRtlQueryFeatureConfigurationChangeStamp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryFeatureConfigurationChangeStamp>(s_cache, ModuleNames::NtDll, "RtlQueryFeatureConfigurationChangeStamp");
}
[[nodiscard]] inline std::expected<std::uint64_t, NativeError> InvokeRtlQueryFeatureConfigurationChangeStamp() noexcept
{
    const auto fn = ResolveRtlQueryFeatureConfigurationChangeStamp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlQueryFeatureUsageNotificationSubscriptions` (clean-room binary inference, ordinal 1379, RVA 0xD44B0).
/// @param destination [out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtUnmapViewOfSection`, `NtWaitForAlertByThreadId`
using TFnRtlQueryFeatureUsageNotificationSubscriptions = NtStatus(CBNT_NTAPI*)(void* destination, void* outputPointer);
/// @brief Dynamically resolves `RtlQueryFeatureUsageNotificationSubscriptions` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryFeatureUsageNotificationSubscriptions, NativeError> ResolveRtlQueryFeatureUsageNotificationSubscriptions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryFeatureUsageNotificationSubscriptions>(s_cache, ModuleNames::NtDll, "RtlQueryFeatureUsageNotificationSubscriptions");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryFeatureUsageNotificationSubscriptions(void* destination, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlQueryFeatureUsageNotificationSubscriptions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, outputPointer);
}

/// @brief Exported ntdll routine `RtlQueryImageMitigationPolicy` (clean-room binary inference, ordinal 1381, RVA 0x19A0).
/// @param sourceString [in,optional] Source type `PCWSTR`.
/// @param mitigationPolicy [in,optional] Source type `ULONG_PTR`.
/// @param string [in] Source type `PCWSTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtOpenKey`, `NtQueryValueKey`
using TFnRtlQueryImageMitigationPolicy = NtStatus(CBNT_NTAPI*)(
    const wchar_t* sourceString,
    ULongPtr mitigationPolicy,
    const wchar_t* string,
    void* outputPointer,
    ULongPtr parameter);
/// @brief Dynamically resolves `RtlQueryImageMitigationPolicy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryImageMitigationPolicy, NativeError> ResolveRtlQueryImageMitigationPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryImageMitigationPolicy>(s_cache, ModuleNames::NtDll, "RtlQueryImageMitigationPolicy");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryImageMitigationPolicy(
    const wchar_t* sourceString,
    ULongPtr mitigationPolicy,
    const wchar_t* string,
    void* outputPointer,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlQueryImageMitigationPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceString, mitigationPolicy, string, outputPointer, parameter);
}

/// @brief Exported ntdll routine `RtlQueryInformationActivationContext` (clean-room binary inference, ordinal 1383, RVA 0x21E00).
/// @param dllHandle [in] Source type `PVOID`.
/// @param dllHandle2 [in,optional] Source type `PVOID`.
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @param operationClass [in] Source type `ULONG`.
/// @param destination [out,optional] Source type `PVOID`.
/// @param destination2 [out,optional] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinue`, `NtContinueEx`, `NtQueryDebugFilterState`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtSetInformationThread`
/// @note Win32 callers: `kernelbase!CreateRemoteThreadEx`, `kernelbase!QueueUserAPC`, `kernelbase!QueueUserAPC2`, `kernelbase!ReadFileEx`
using TFnRtlQueryInformationActivationContext = NtStatus(CBNT_NTAPI*)(
    void* dllHandle,
    void* dllHandle2,
    void* objectPointer,
    std::uint32_t operationClass,
    void* destination,
    void* destination2,
    void* outputPointer);
/// @brief Dynamically resolves `RtlQueryInformationActivationContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryInformationActivationContext, NativeError> ResolveRtlQueryInformationActivationContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryInformationActivationContext>(s_cache, ModuleNames::NtDll, "RtlQueryInformationActivationContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryInformationActivationContext(
    void* dllHandle,
    void* dllHandle2,
    void* objectPointer,
    std::uint32_t operationClass,
    void* destination,
    void* destination2,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlQueryInformationActivationContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dllHandle, dllHandle2, objectPointer, operationClass, destination, destination2, outputPointer);
}

/// @brief Exported ntdll routine `RtlQueryInformationActiveActivationContext` (clean-room binary inference, ordinal 1384, RVA 0xF4470).
/// @param destination [out] Source type `PVOID`.
/// @param destination2 [out] Source type `PVOID`.
/// @param destination3 [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinue`, `NtContinueEx`, `NtQueryDebugFilterState`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtSetInformationThread`
using TFnRtlQueryInformationActiveActivationContext = void(CBNT_NTAPI*)(
    void* destination,
    void* destination2,
    void* destination3,
    ULongPtr parameter);
/// @brief Dynamically resolves `RtlQueryInformationActiveActivationContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryInformationActiveActivationContext, NativeError> ResolveRtlQueryInformationActiveActivationContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryInformationActiveActivationContext>(s_cache, ModuleNames::NtDll, "RtlQueryInformationActiveActivationContext");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlQueryInformationActiveActivationContext(
    void* destination,
    void* destination2,
    void* destination3,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlQueryInformationActiveActivationContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(destination, destination2, destination3, parameter);
    return {};
}

/// @brief Exported ntdll routine `RtlQueryInternalFeatureConfiguration` (clean-room binary inference, ordinal 1386, RVA 0xD4730).
/// @param featureId [in] Source type `ULONG_PTR`.
/// @param process [in] Source type `HANDLE`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtUnmapViewOfSection`, `NtWaitForAlertByThreadId`
using TFnRtlQueryInternalFeatureConfiguration = NtStatus(CBNT_NTAPI*)(
    ULongPtr featureId,
    NtHandle process,
    void* outputPointer,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlQueryInternalFeatureConfiguration` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryInternalFeatureConfiguration, NativeError> ResolveRtlQueryInternalFeatureConfiguration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryInternalFeatureConfiguration>(s_cache, ModuleNames::NtDll, "RtlQueryInternalFeatureConfiguration");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryInternalFeatureConfiguration(
    ULongPtr featureId,
    NtHandle process,
    void* outputPointer,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlQueryInternalFeatureConfiguration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(featureId, process, outputPointer, outputPointer2);
}

/// @brief Exported ntdll routine `RtlQueryProcessBackTraceInformation` (clean-room binary inference, ordinal 1395, RVA 0x87670).
/// @param processBackTraceInformation [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`
using TFnRtlQueryProcessBackTraceInformation = NtStatus(CBNT_NTAPI*)(ULongPtr processBackTraceInformation);
/// @brief Dynamically resolves `RtlQueryProcessBackTraceInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryProcessBackTraceInformation, NativeError> ResolveRtlQueryProcessBackTraceInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryProcessBackTraceInformation>(s_cache, ModuleNames::NtDll, "RtlQueryProcessBackTraceInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryProcessBackTraceInformation(ULongPtr processBackTraceInformation) noexcept
{
    const auto fn = ResolveRtlQueryProcessBackTraceInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processBackTraceInformation);
}

/// @brief Exported ntdll routine `RtlQueryProcessDebugInformation` (clean-room binary inference, ordinal 1396, RVA 0x854E0).
/// @param th32ProcessID [in] Source type `PSID`.
/// @param processHandle [out] Source type `PHANDLE`.
/// @param inputBlock16 [in] Source type `const void*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAllocateVirtualMemory`, `NtClose`, `NtCreateThreadEx`, `NtDuplicateObject`, `NtOpenProcess`, `NtPowerInformation`, `NtQueryInformationProcess`, `NtQueryInformationThread`
/// @note Win32 callers: `kernel32!Heap32First`, `kernel32!Heap32Next`
using TFnRtlQueryProcessDebugInformation = NtStatus(CBNT_NTAPI*)(void* th32ProcessID, NtHandle* processHandle, const void* inputBlock16);
/// @brief Dynamically resolves `RtlQueryProcessDebugInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryProcessDebugInformation, NativeError> ResolveRtlQueryProcessDebugInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryProcessDebugInformation>(s_cache, ModuleNames::NtDll, "RtlQueryProcessDebugInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryProcessDebugInformation(void* th32ProcessID, NtHandle* processHandle, const void* inputBlock16) noexcept
{
    const auto fn = ResolveRtlQueryProcessDebugInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(th32ProcessID, processHandle, inputBlock16);
}

/// @brief Exported ntdll routine `RtlQueryProcessPlaceholderCompatibilityMode` (clean-room binary inference, ordinal 1399, RVA 0x14C0E0).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlQueryProcessPlaceholderCompatibilityMode = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlQueryProcessPlaceholderCompatibilityMode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryProcessPlaceholderCompatibilityMode, NativeError> ResolveRtlQueryProcessPlaceholderCompatibilityMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryProcessPlaceholderCompatibilityMode>(s_cache, ModuleNames::NtDll, "RtlQueryProcessPlaceholderCompatibilityMode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryProcessPlaceholderCompatibilityMode() noexcept
{
    const auto fn = ResolveRtlQueryProcessPlaceholderCompatibilityMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlQueryThreadPlaceholderCompatibilityMode` (clean-room binary inference, ordinal 1409, RVA 0xEEC80).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlQueryThreadPlaceholderCompatibilityMode = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlQueryThreadPlaceholderCompatibilityMode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryThreadPlaceholderCompatibilityMode, NativeError> ResolveRtlQueryThreadPlaceholderCompatibilityMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryThreadPlaceholderCompatibilityMode>(s_cache, ModuleNames::NtDll, "RtlQueryThreadPlaceholderCompatibilityMode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryThreadPlaceholderCompatibilityMode() noexcept
{
    const auto fn = ResolveRtlQueryThreadPlaceholderCompatibilityMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlQueryThreadProfiling` (clean-room binary inference, ordinal 1410, RVA 0x138DE0).
/// @param threadHandle [in] Source type `HANDLE`.
/// @param enabled [in] Source type `PBOOLEAN`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationThread`
/// @note Win32 callers: `kernel32!QueryThreadProfiling`
using TFnRtlQueryThreadProfiling = void(CBNT_NTAPI*)(NtHandle threadHandle, NtBoolean* enabled);
/// @brief Dynamically resolves `RtlQueryThreadProfiling` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryThreadProfiling, NativeError> ResolveRtlQueryThreadProfiling() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryThreadProfiling>(s_cache, ModuleNames::NtDll, "RtlQueryThreadProfiling");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlQueryThreadProfiling(NtHandle threadHandle, NtBoolean* enabled) noexcept
{
    const auto fn = ResolveRtlQueryThreadProfiling();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(threadHandle, enabled);
    return {};
}

/// @brief Exported ntdll routine `RtlQueryUmsThreadInformation` (manual-audited, ordinal 1413, RVA 0x149B80).
/// @return `NtStatus`.
/// @note The former request to retrieve a scheduled thread's information resolves to a shared unavailable-service entry on both inspected x64 builds. It returns STATUS_NOT_SUPPORTED immediately without reading arguments or modifying caller storage.
using TFnRtlQueryUmsThreadInformation = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlQueryUmsThreadInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryUmsThreadInformation, NativeError> ResolveRtlQueryUmsThreadInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryUmsThreadInformation>(s_cache, ModuleNames::NtDll, "RtlQueryUmsThreadInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryUmsThreadInformation() noexcept
{
    const auto fn = ResolveRtlQueryUmsThreadInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlQueueApcWow64Thread` (clean-room binary inference, ordinal 1419, RVA 0x13A4F0).
/// @param threadHandle [in] Source type `HANDLE`.
/// @param apcRoutine [in] Source type `PVOID`.
/// @param apcArgument1 [in,optional] Source type `PVOID`.
/// @param apcArgument2 [in,optional] Source type `PVOID`.
/// @param apcArgument3 [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtQueueApcThread`
using TFnRtlQueueApcWow64Thread = void(CBNT_NTAPI*)(
    NtHandle threadHandle,
    void* apcRoutine,
    void* apcArgument1,
    void* apcArgument2,
    void* apcArgument3);
/// @brief Dynamically resolves `RtlQueueApcWow64Thread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueueApcWow64Thread, NativeError> ResolveRtlQueueApcWow64Thread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueueApcWow64Thread>(s_cache, ModuleNames::NtDll, "RtlQueueApcWow64Thread");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlQueueApcWow64Thread(
    NtHandle threadHandle,
    void* apcRoutine,
    void* apcArgument1,
    void* apcArgument2,
    void* apcArgument3) noexcept
{
    const auto fn = ResolveRtlQueueApcWow64Thread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(threadHandle, apcRoutine, apcArgument1, apcArgument2, apcArgument3);
    return {};
}

/// @brief Exported ntdll routine `RtlRaiseException` (manual-audited, ordinal 1422, RVA 0x19DB0).
/// @param exceptionRecord [out] Source type `PEXCEPTION_RECORD`.
/// @return `void`.
/// @note Verified against wntdll.pdb S_PUB32 `_RtlRaiseException@4` (1-arg noreturn NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`
/// @note Win32 callers: `kernelbase!RaiseException`
using TFnRtlRaiseException = void(CBNT_NTAPI*)(void* exceptionRecord);
/// @brief Dynamically resolves `RtlRaiseException` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRaiseException, NativeError> ResolveRtlRaiseException() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRaiseException>(s_cache, ModuleNames::NtDll, "RtlRaiseException");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlRaiseException(void* exceptionRecord) noexcept
{
    const auto fn = ResolveRtlRaiseException();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(exceptionRecord);
    return {};
}

/// @brief Exported ntdll routine `RtlRaiseExceptionForReturnAddressHijack` (clean-room binary inference, ordinal 1423, RVA 0x16AA90).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlRaiseExceptionForReturnAddressHijack = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlRaiseExceptionForReturnAddressHijack` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRaiseExceptionForReturnAddressHijack, NativeError> ResolveRtlRaiseExceptionForReturnAddressHijack() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRaiseExceptionForReturnAddressHijack>(s_cache, ModuleNames::NtDll, "RtlRaiseExceptionForReturnAddressHijack");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlRaiseExceptionForReturnAddressHijack() noexcept
{
    const auto fn = ResolveRtlRaiseExceptionForReturnAddressHijack();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlRaiseNoncontinuableException` (clean-room binary inference, ordinal 1424, RVA 0x1273D0).
/// @param exceptionRecord [in] Source type `PEXCEPTION_RECORD`.
/// @param contextRecord [in] Source type `PCONTEXT`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtRaiseException`
/// @note Win32 callers: `kernelbase!RaiseFailFastException`
using TFnRtlRaiseNoncontinuableException = void(CBNT_NTAPI*)(void* exceptionRecord, void* contextRecord);
/// @brief Dynamically resolves `RtlRaiseNoncontinuableException` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRaiseNoncontinuableException, NativeError> ResolveRtlRaiseNoncontinuableException() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRaiseNoncontinuableException>(s_cache, ModuleNames::NtDll, "RtlRaiseNoncontinuableException");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlRaiseNoncontinuableException(void* exceptionRecord, void* contextRecord) noexcept
{
    const auto fn = ResolveRtlRaiseNoncontinuableException();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(exceptionRecord, contextRecord);
    return {};
}

/// @brief Exported ntdll routine `RtlReadThreadProfilingData` (clean-room binary inference, ordinal 1438, RVA 0x101510).
/// @param performanceDataHandle [in] Source type `HANDLE`.
/// @param flags [in] Source type `ULONG`.
/// @param performanceData [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!ReadThreadProfilingData`
using TFnRtlReadThreadProfilingData = NtStatus(CBNT_NTAPI*)(
    NtHandle performanceDataHandle,
    std::uint32_t flags,
    void* performanceData);
/// @brief Dynamically resolves `RtlReadThreadProfilingData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReadThreadProfilingData, NativeError> ResolveRtlReadThreadProfilingData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReadThreadProfilingData>(s_cache, ModuleNames::NtDll, "RtlReadThreadProfilingData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlReadThreadProfilingData(
    NtHandle performanceDataHandle,
    std::uint32_t flags,
    void* performanceData) noexcept
{
    const auto fn = ResolveRtlReadThreadProfilingData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(performanceDataHandle, flags, performanceData);
}

/// @brief Exported ntdll routine `RtlRegisterFeatureConfigurationChangeNotification` (PDB-IPI-verified, ordinal 1441, RVA 0x94700).
/// @param buffer [in,out] Source type `PVOID`.
/// @param buffer2 [in,out] Source type `PVOID`.
/// @param unsignedlonglong [in,out] Source type `ULONG64*`.
/// @param outputPointer [in,out] Source type `void**`.
/// @return `NtStatus`.
using TFnRtlRegisterFeatureConfigurationChangeNotification = NtStatus(CBNT_NTAPI*)(
    void* buffer,
    void* buffer2,
    std::uint64_t* unsignedlonglong,
    void** outputPointer);
/// @brief Dynamically resolves `RtlRegisterFeatureConfigurationChangeNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRegisterFeatureConfigurationChangeNotification, NativeError> ResolveRtlRegisterFeatureConfigurationChangeNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRegisterFeatureConfigurationChangeNotification>(s_cache, ModuleNames::NtDll, "RtlRegisterFeatureConfigurationChangeNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRegisterFeatureConfigurationChangeNotification(
    void* buffer,
    void* buffer2,
    std::uint64_t* unsignedlonglong,
    void** outputPointer) noexcept
{
    const auto fn = ResolveRtlRegisterFeatureConfigurationChangeNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buffer, buffer2, unsignedlonglong, outputPointer);
}

/// @brief Exported ntdll routine `RtlRegisterThreadWithCsrss` (clean-room binary inference, ordinal 1444, RVA 0xEEBC0).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlRegisterThreadWithCsrss = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlRegisterThreadWithCsrss` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRegisterThreadWithCsrss, NativeError> ResolveRtlRegisterThreadWithCsrss() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRegisterThreadWithCsrss>(s_cache, ModuleNames::NtDll, "RtlRegisterThreadWithCsrss");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRegisterThreadWithCsrss() noexcept
{
    const auto fn = ResolveRtlRegisterThreadWithCsrss();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlRemoveVectoredContinueHandler` (clean-room binary inference, ordinal 1460, RVA 0x13A4E0).
/// @param handle [in] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlRemoveVectoredContinueHandler = std::uint32_t(CBNT_NTAPI*)(void* handle);
/// @brief Dynamically resolves `RtlRemoveVectoredContinueHandler` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRemoveVectoredContinueHandler, NativeError> ResolveRtlRemoveVectoredContinueHandler() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRemoveVectoredContinueHandler>(s_cache, ModuleNames::NtDll, "RtlRemoveVectoredContinueHandler");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlRemoveVectoredContinueHandler(void* handle) noexcept
{
    const auto fn = ResolveRtlRemoveVectoredContinueHandler();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle);
}

/// @brief Exported ntdll routine `RtlRemoveVectoredExceptionHandler` (clean-room binary inference, ordinal 1461, RVA 0x103E60).
/// @param handle [in] Source type `PVOID`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlRemoveVectoredExceptionHandler = std::uint32_t(CBNT_NTAPI*)(void* handle);
/// @brief Dynamically resolves `RtlRemoveVectoredExceptionHandler` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRemoveVectoredExceptionHandler, NativeError> ResolveRtlRemoveVectoredExceptionHandler() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRemoveVectoredExceptionHandler>(s_cache, ModuleNames::NtDll, "RtlRemoveVectoredExceptionHandler");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlRemoveVectoredExceptionHandler(void* handle) noexcept
{
    const auto fn = ResolveRtlRemoveVectoredExceptionHandler();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle);
}

/// @brief Exported ntdll routine `RtlReportException` (clean-room binary inference, ordinal 1464, RVA 0xCC450).
/// @param exceptionRecord [in] Source type `PEXCEPTION_RECORD`.
/// @param inputBlock16 [in] Source type `const void*`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateEvent`, `NtCreateSection`, `NtDuplicateObject`, `NtMapViewOfSection`, `NtRaiseException`, `NtTerminateProcess`, `NtUnmapViewOfSection`
using TFnRtlReportException = NtStatus(CBNT_NTAPI*)(void* exceptionRecord, const void* inputBlock16, std::uint32_t flags);
/// @brief Dynamically resolves `RtlReportException` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReportException, NativeError> ResolveRtlReportException() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReportException>(s_cache, ModuleNames::NtDll, "RtlReportException");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlReportException(void* exceptionRecord, const void* inputBlock16, std::uint32_t flags) noexcept
{
    const auto fn = ResolveRtlReportException();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(exceptionRecord, inputBlock16, flags);
}

/// @brief Exported ntdll routine `RtlReportExceptionEx` (manual-audited, ordinal 1465, RVA 0x13A510).
/// @param exceptionRecord [in] Source type `PEXCEPTION_RECORD`.
/// @param contextRecord [in,optional] Source type `PCONTEXT`.
/// @param flags [in] Source type `ULONG`.
/// @param processHandle [in] Source type `HANDLE`.
/// @param threadHandle [in,optional] Source type `HANDLE`.
/// @return `NtStatus`.
/// @note SysWOW64 ret 14h (20B = 5 params) on 26100 & 26340; x64 passes r9 to WerpProcessId and [rsp+28h] to WerpThreadId.h:7789 declares 4 params with PLARGE_INTEGER Timeout.
/// @note Kernel path: `NtClose`, `NtCreateEvent`, `NtCreateSection`, `NtDuplicateObject`, `NtMapViewOfSection`, `NtQueryInformationProcess`, `NtRaiseException`, `NtSetInformationProcess`
using TFnRtlReportExceptionEx = NtStatus(CBNT_NTAPI*)(
    void* exceptionRecord,
    void* contextRecord,
    std::uint32_t flags,
    NtHandle processHandle,
    NtHandle threadHandle);
/// @brief Dynamically resolves `RtlReportExceptionEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReportExceptionEx, NativeError> ResolveRtlReportExceptionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReportExceptionEx>(s_cache, ModuleNames::NtDll, "RtlReportExceptionEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlReportExceptionEx(
    void* exceptionRecord,
    void* contextRecord,
    std::uint32_t flags,
    NtHandle processHandle,
    NtHandle threadHandle) noexcept
{
    const auto fn = ResolveRtlReportExceptionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(exceptionRecord, contextRecord, flags, processHandle, threadHandle);
}

/// @brief Exported ntdll routine `RtlReportSilentProcessExit` (clean-room binary inference, ordinal 1466, RVA 0xCA870).
/// @param sourceHandle [in,optional] Source type `HANDLE`.
/// @param exitCode [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlpcConnectPort`, `NtAlpcSendWaitReceivePort`, `NtClose`, `NtDuplicateObject`, `NtQuerySystemInformation`, `NtWaitForSingleObject`
/// @note Win32 callers: `kernelbase!TerminateProcess`
using TFnRtlReportSilentProcessExit = NtStatus(CBNT_NTAPI*)(NtHandle sourceHandle, std::uint32_t exitCode);
/// @brief Dynamically resolves `RtlReportSilentProcessExit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReportSilentProcessExit, NativeError> ResolveRtlReportSilentProcessExit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReportSilentProcessExit>(s_cache, ModuleNames::NtDll, "RtlReportSilentProcessExit");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlReportSilentProcessExit(NtHandle sourceHandle, std::uint32_t exitCode) noexcept
{
    const auto fn = ResolveRtlReportSilentProcessExit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceHandle, exitCode);
}

/// @brief Exported ntdll routine `RtlRestoreContext` (SDK-verified, ordinal 1473, RVA 0x64800).
/// @param contextRecord [in] Source type `PCONTEXT`.
/// @param exceptionRecord [in,optional] Source type `struct _EXCEPTION_RECORD*`.
/// @return `void`.
/// @note Kernel path: `NtContinue`, `NtContinueEx`
using TFnRtlRestoreContext = void(__cdecl*)(void* contextRecord, void* exceptionRecord);
/// @brief Dynamically resolves `RtlRestoreContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRestoreContext, NativeError> ResolveRtlRestoreContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRestoreContext>(s_cache, ModuleNames::NtDll, "RtlRestoreContext");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlRestoreContext(void* contextRecord, void* exceptionRecord) noexcept
{
    const auto fn = ResolveRtlRestoreContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextRecord, exceptionRecord);
    return {};
}

/// @brief Exported ntdll routine `RtlRestoreThreadPreferredUILanguages` (clean-room binary inference, ordinal 1476, RVA 0xE86D0).
/// @param baseAddress [out,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinue`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`
/// @note Win32 callers: `kernelbase!RestoreThreadPreferredUILanguages`
using TFnRtlRestoreThreadPreferredUILanguages = void(CBNT_NTAPI*)(void* baseAddress);
/// @brief Dynamically resolves `RtlRestoreThreadPreferredUILanguages` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRestoreThreadPreferredUILanguages, NativeError> ResolveRtlRestoreThreadPreferredUILanguages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRestoreThreadPreferredUILanguages>(s_cache, ModuleNames::NtDll, "RtlRestoreThreadPreferredUILanguages");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlRestoreThreadPreferredUILanguages(void* baseAddress) noexcept
{
    const auto fn = ResolveRtlRestoreThreadPreferredUILanguages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(baseAddress);
    return {};
}

/// @brief Exported ntdll routine `RtlSetCurrentDirectory_U` (clean-room binary inference, ordinal 1500, RVA 0xFA600).
/// @param pathName [in] Source type `PUNICODE_STRING`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQuerySystemInformation`, `NtQuerySystemInformationEx`, `NtSetInformationThread`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!SetCurrentDirectoryA`, `kernelbase!SetCurrentDirectoryW`
using TFnRtlSetCurrentDirectory_U = NtStatus(CBNT_NTAPI*)(UnicodeString* pathName);
/// @brief Dynamically resolves `RtlSetCurrentDirectory_U` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetCurrentDirectory_U, NativeError> ResolveRtlSetCurrentDirectory_U() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetCurrentDirectory_U>(s_cache, ModuleNames::NtDll, "RtlSetCurrentDirectory_U");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetCurrentDirectory_U(UnicodeString* pathName) noexcept
{
    const auto fn = ResolveRtlSetCurrentDirectory_U();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pathName);
}

/// @brief Exported ntdll routine `RtlSetCurrentEnvironment` (clean-room binary inference, ordinal 1501, RVA 0x10A920).
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`
using TFnRtlSetCurrentEnvironment = NtStatus(CBNT_NTAPI*)(void* outputBuffer, void* outputPointer);
/// @brief Dynamically resolves `RtlSetCurrentEnvironment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetCurrentEnvironment, NativeError> ResolveRtlSetCurrentEnvironment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetCurrentEnvironment>(s_cache, ModuleNames::NtDll, "RtlSetCurrentEnvironment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetCurrentEnvironment(void* outputBuffer, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlSetCurrentEnvironment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, outputPointer);
}

/// @brief Exported ntdll routine `RtlSetEnvironmentVar` (clean-room binary inference, ordinal 1506, RVA 0xB5F90).
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param name [out] Source type `PWSTR`.
/// @param destination [out] Source type `PVOID`.
/// @param source [in,optional] Source type `const void*`.
/// @param value [in] Source type `PCWSTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtRaiseException`
/// @note Win32 callers: `kernelbase!SetEnvironmentVariableW`
using TFnRtlSetEnvironmentVar = NtStatus(CBNT_NTAPI*)(
    void* outputPointer,
    wchar_t* name,
    void* destination,
    const void* source,
    const wchar_t* value);
/// @brief Dynamically resolves `RtlSetEnvironmentVar` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetEnvironmentVar, NativeError> ResolveRtlSetEnvironmentVar() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetEnvironmentVar>(s_cache, ModuleNames::NtDll, "RtlSetEnvironmentVar");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetEnvironmentVar(
    void* outputPointer,
    wchar_t* name,
    void* destination,
    const void* source,
    const wchar_t* value) noexcept
{
    const auto fn = ResolveRtlSetEnvironmentVar();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, name, destination, source, value);
}

/// @brief Exported ntdll routine `RtlSetEnvironmentVariable` (clean-room binary inference, ordinal 1507, RVA 0xB5F50).
/// @param outputPointer [out] Source type `PVOID`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param objectPointer2 [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!SetEnvironmentVariableA`
using TFnRtlSetEnvironmentVariable = NtStatus(CBNT_NTAPI*)(void* outputPointer, void* objectPointer, void* objectPointer2);
/// @brief Dynamically resolves `RtlSetEnvironmentVariable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetEnvironmentVariable, NativeError> ResolveRtlSetEnvironmentVariable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetEnvironmentVariable>(s_cache, ModuleNames::NtDll, "RtlSetEnvironmentVariable");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetEnvironmentVariable(void* outputPointer, void* objectPointer, void* objectPointer2) noexcept
{
    const auto fn = ResolveRtlSetEnvironmentVariable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, objectPointer, objectPointer2);
}

/// @brief Exported ntdll routine `RtlSetExtendedFeaturesMask` (manual-audited, ordinal 1508, RVA 0x149350).
/// @param contextEx [in,out] Source type `PVOID`.
/// @param featureMask [in] Source type `ULONG64`.
/// @return `void`.
/// @note Official Win11 SDK SetXStateFeaturesMask helper; wntdll.pdb `_RtlSetExtendedFeaturesMask@12` (4+8=12B).
/// @note Win32 callers: `kernelbase!SetXStateFeaturesMask`
using TFnRtlSetExtendedFeaturesMask = void(CBNT_NTAPI*)(void* contextEx, std::uint64_t featureMask);
/// @brief Dynamically resolves `RtlSetExtendedFeaturesMask` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetExtendedFeaturesMask, NativeError> ResolveRtlSetExtendedFeaturesMask() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetExtendedFeaturesMask>(s_cache, ModuleNames::NtDll, "RtlSetExtendedFeaturesMask");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetExtendedFeaturesMask(void* contextEx, std::uint64_t featureMask) noexcept
{
    const auto fn = ResolveRtlSetExtendedFeaturesMask();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(contextEx, featureMask);
    return {};
}

/// @brief Exported ntdll routine `RtlSetFeatureConfigurations` (clean-room binary inference, ordinal 1509, RVA 0x109660).
/// @param featureId [in,optional] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param source [in] Source type `const void*`.
/// @param informationClass [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtSetSystemInformation`, `NtTerminateProcess`
using TFnRtlSetFeatureConfigurations = NtStatus(CBNT_NTAPI*)(
    ULongPtr featureId,
    ULongPtr parameter,
    const void* source,
    std::uint32_t informationClass);
/// @brief Dynamically resolves `RtlSetFeatureConfigurations` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetFeatureConfigurations, NativeError> ResolveRtlSetFeatureConfigurations() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetFeatureConfigurations>(s_cache, ModuleNames::NtDll, "RtlSetFeatureConfigurations");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetFeatureConfigurations(
    ULongPtr featureId,
    ULongPtr parameter,
    const void* source,
    std::uint32_t informationClass) noexcept
{
    const auto fn = ResolveRtlSetFeatureConfigurations();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(featureId, parameter, source, informationClass);
}

/// @brief Exported ntdll routine `RtlSetImageMitigationPolicy` (clean-room binary inference, ordinal 1512, RVA 0x13C1F0).
/// @param imagePathName [in,optional] Source type `PCWSTR`.
/// @param mitigationPolicy [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @param inputBytes [in] Source type `const UCHAR*`.
/// @param bufferSize [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateKey`, `NtDeleteKey`, `NtDeleteValueKey`, `NtEnumerateKey`, `NtOpenKey`, `NtQueryValueKey`, `NtSetValueKey`
using TFnRtlSetImageMitigationPolicy = NtStatus(CBNT_NTAPI*)(
    const wchar_t* imagePathName,
    std::uint32_t mitigationPolicy,
    std::uint32_t flags,
    const std::uint8_t* inputBytes,
    std::uint32_t bufferSize);
/// @brief Dynamically resolves `RtlSetImageMitigationPolicy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetImageMitigationPolicy, NativeError> ResolveRtlSetImageMitigationPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetImageMitigationPolicy>(s_cache, ModuleNames::NtDll, "RtlSetImageMitigationPolicy");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetImageMitigationPolicy(
    const wchar_t* imagePathName,
    std::uint32_t mitigationPolicy,
    std::uint32_t flags,
    const std::uint8_t* inputBytes,
    std::uint32_t bufferSize) noexcept
{
    const auto fn = ResolveRtlSetImageMitigationPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(imagePathName, mitigationPolicy, flags, inputBytes, bufferSize);
}

/// @brief Exported ntdll routine `RtlSetProcessDebugInformation` (manual-audited, ordinal 1520, RVA 0x139FE0).
/// @param uniqueProcessId [in] Source type `HANDLE`.
/// @param flags [in] Source type `ULONG`.
/// @param debugBuffer [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtMapViewOfSection`, `NtOpenProcess`, `NtQueryInformationThread`, `NtResumeThread`, `NtTerminateThread`, `NtUnmapViewOfSection`, `NtWaitForSingleObject`
using TFnRtlSetProcessDebugInformation = NtStatus(CBNT_NTAPI*)(NtHandle uniqueProcessId, std::uint32_t flags, void* debugBuffer);
/// @brief Dynamically resolves `RtlSetProcessDebugInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetProcessDebugInformation, NativeError> ResolveRtlSetProcessDebugInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetProcessDebugInformation>(s_cache, ModuleNames::NtDll, "RtlSetProcessDebugInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetProcessDebugInformation(NtHandle uniqueProcessId, std::uint32_t flags, void* debugBuffer) noexcept
{
    const auto fn = ResolveRtlSetProcessDebugInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uniqueProcessId, flags, debugBuffer);
}

/// @brief Exported ntdll routine `RtlSetProcessIsCritical` (manual-audited, ordinal 1521, RVA 0x14B150).
/// @param newValue [in] Source type `BOOLEAN`.
/// @param oldValue [out,optional] Source type `PBOOLEAN`.
/// @param checkFlag [in] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note SysWOW64 reads [ebp+8..10h] and exits `ret` (0B = __cdecl, caller cleanup) on 26100 & 26340.h:4365 declares NTAPI (__stdcall).
/// @note Kernel path: `NtQueryInformationProcess`, `NtSetInformationProcess`
using TFnRtlSetProcessIsCritical = NtStatus(__cdecl*)(NtBoolean newValue, NtBoolean* oldValue, NtBoolean checkFlag);
/// @brief Dynamically resolves `RtlSetProcessIsCritical` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetProcessIsCritical, NativeError> ResolveRtlSetProcessIsCritical() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetProcessIsCritical>(s_cache, ModuleNames::NtDll, "RtlSetProcessIsCritical");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetProcessIsCritical(NtBoolean newValue, NtBoolean* oldValue, NtBoolean checkFlag) noexcept
{
    const auto fn = ResolveRtlSetProcessIsCritical();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(newValue, oldValue, checkFlag);
}

/// @brief Exported ntdll routine `RtlSetProcessPlaceholderCompatibilityMode` (clean-room binary inference, ordinal 1522, RVA 0x10C5E0).
/// @param mode [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlSetProcessPlaceholderCompatibilityMode = NtStatus(CBNT_NTAPI*)(ULongPtr mode);
/// @brief Dynamically resolves `RtlSetProcessPlaceholderCompatibilityMode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetProcessPlaceholderCompatibilityMode, NativeError> ResolveRtlSetProcessPlaceholderCompatibilityMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetProcessPlaceholderCompatibilityMode>(s_cache, ModuleNames::NtDll, "RtlSetProcessPlaceholderCompatibilityMode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetProcessPlaceholderCompatibilityMode(ULongPtr mode) noexcept
{
    const auto fn = ResolveRtlSetProcessPlaceholderCompatibilityMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mode);
}

/// @brief Exported ntdll routine `RtlSetProcessPreferredUILanguages` (clean-room binary inference, ordinal 1523, RVA 0xA260).
/// @param flags [in,optional] Source type `ULONG`.
/// @param languagesBuffer [out,optional] Source type `PVOID`.
/// @param numLanguages [out,optional] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtInitializeNlsFiles`, `NtOpenKey`, `NtQueryPerformanceCounter`, `NtQueryValueKey`, `NtTraceEvent`, `NtUnmapViewOfSection`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!SetProcessPreferredUILanguages`
using TFnRtlSetProcessPreferredUILanguages = NtStatus(CBNT_NTAPI*)(std::uint32_t flags, void* languagesBuffer, std::uint32_t* numLanguages);
/// @brief Dynamically resolves `RtlSetProcessPreferredUILanguages` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetProcessPreferredUILanguages, NativeError> ResolveRtlSetProcessPreferredUILanguages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetProcessPreferredUILanguages>(s_cache, ModuleNames::NtDll, "RtlSetProcessPreferredUILanguages");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetProcessPreferredUILanguages(std::uint32_t flags, void* languagesBuffer, std::uint32_t* numLanguages) noexcept
{
    const auto fn = ResolveRtlSetProcessPreferredUILanguages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, languagesBuffer, numLanguages);
}

/// @brief Exported ntdll routine `RtlSetProxiedProcessId` (clean-room binary inference, ordinal 1525, RVA 0x105440).
/// @param proxiedProcessId [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlSetProxiedProcessId = NtStatus(CBNT_NTAPI*)(std::uint32_t proxiedProcessId);
/// @brief Dynamically resolves `RtlSetProxiedProcessId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetProxiedProcessId, NativeError> ResolveRtlSetProxiedProcessId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetProxiedProcessId>(s_cache, ModuleNames::NtDll, "RtlSetProxiedProcessId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetProxiedProcessId(std::uint32_t proxiedProcessId) noexcept
{
    const auto fn = ResolveRtlSetProxiedProcessId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(proxiedProcessId);
}

/// @brief Exported ntdll routine `RtlSetThreadErrorMode` (clean-room binary inference, ordinal 1533, RVA 0xEA030).
/// @param newMode [in] Source type `ULONG`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetVolumeInformationW`, `kernelbase!SetThreadErrorMode`
using TFnRtlSetThreadErrorMode = NtStatus(CBNT_NTAPI*)(std::uint32_t newMode, void* outputPointer);
/// @brief Dynamically resolves `RtlSetThreadErrorMode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetThreadErrorMode, NativeError> ResolveRtlSetThreadErrorMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetThreadErrorMode>(s_cache, ModuleNames::NtDll, "RtlSetThreadErrorMode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetThreadErrorMode(std::uint32_t newMode, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlSetThreadErrorMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(newMode, outputPointer);
}

/// @brief Exported ntdll routine `RtlSetThreadIsCritical` (manual-audited, ordinal 1534, RVA 0x107DF0).
/// @param newValue [in] Source type `BOOLEAN`.
/// @param oldValue [out,optional] Source type `PBOOLEAN`.
/// @param checkFlag [in] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note SysWOW64 reads [ebp+8..10h] and exits `ret` (0B = __cdecl, caller cleanup) on 26100 & 26340.h:4383 declares NTAPI (__stdcall).
/// @note Kernel path: `NtQueryInformationThread`, `NtSetInformationThread`
using TFnRtlSetThreadIsCritical = NtStatus(__cdecl*)(NtBoolean newValue, NtBoolean* oldValue, NtBoolean checkFlag);
/// @brief Dynamically resolves `RtlSetThreadIsCritical` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetThreadIsCritical, NativeError> ResolveRtlSetThreadIsCritical() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetThreadIsCritical>(s_cache, ModuleNames::NtDll, "RtlSetThreadIsCritical");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetThreadIsCritical(NtBoolean newValue, NtBoolean* oldValue, NtBoolean checkFlag) noexcept
{
    const auto fn = ResolveRtlSetThreadIsCritical();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(newValue, oldValue, checkFlag);
}

/// @brief Exported ntdll routine `RtlSetThreadPlaceholderCompatibilityMode` (clean-room binary inference, ordinal 1535, RVA 0xEADE0).
/// @param mode [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlSetThreadPlaceholderCompatibilityMode = NtStatus(CBNT_NTAPI*)(ULongPtr mode);
/// @brief Dynamically resolves `RtlSetThreadPlaceholderCompatibilityMode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetThreadPlaceholderCompatibilityMode, NativeError> ResolveRtlSetThreadPlaceholderCompatibilityMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetThreadPlaceholderCompatibilityMode>(s_cache, ModuleNames::NtDll, "RtlSetThreadPlaceholderCompatibilityMode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetThreadPlaceholderCompatibilityMode(ULongPtr mode) noexcept
{
    const auto fn = ResolveRtlSetThreadPlaceholderCompatibilityMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mode);
}

/// @brief Exported ntdll routine `RtlSetThreadPoolStartFunc` (clean-room binary inference, ordinal 1536, RVA 0x103330).
/// @param threadPoolStartFuncContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note ICF-folded 3-byte return-0 stub at RVA 0x103330 on native x64 Build 26340.
using TFnRtlSetThreadPoolStartFunc = void(CBNT_NTAPI*)(ULongPtr threadPoolStartFuncContext, ULongPtr parameter);
/// @brief Dynamically resolves `RtlSetThreadPoolStartFunc` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetThreadPoolStartFunc, NativeError> ResolveRtlSetThreadPoolStartFunc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetThreadPoolStartFunc>(s_cache, ModuleNames::NtDll, "RtlSetThreadPoolStartFunc");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetThreadPoolStartFunc(ULongPtr threadPoolStartFuncContext, ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlSetThreadPoolStartFunc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(threadPoolStartFuncContext, parameter);
    return {};
}

/// @brief Exported ntdll routine `RtlSetThreadPreferredUILanguages` (clean-room binary inference, ordinal 1537, RVA 0xC420).
/// @param flags [in] Source type `ULONG`.
/// @param string [out,optional] Source type `PWSTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtGetMUIRegistryInfo`, `NtInitializeNlsFiles`, `NtOpenKey`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryInstallUILanguage`, `NtQueryPerformanceCounter`
/// @note Win32 callers: `kernelbase!SetThreadUILanguage`
using TFnRtlSetThreadPreferredUILanguages = NtStatus(CBNT_NTAPI*)(std::uint32_t flags, wchar_t* string, void* outputPointer);
/// @brief Dynamically resolves `RtlSetThreadPreferredUILanguages` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetThreadPreferredUILanguages, NativeError> ResolveRtlSetThreadPreferredUILanguages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetThreadPreferredUILanguages>(s_cache, ModuleNames::NtDll, "RtlSetThreadPreferredUILanguages");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetThreadPreferredUILanguages(std::uint32_t flags, wchar_t* string, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlSetThreadPreferredUILanguages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, string, outputPointer);
}

/// @brief Exported ntdll routine `RtlSetThreadPreferredUILanguages2` (clean-room binary inference, ordinal 1538, RVA 0xE87B0).
/// @param flags [in] Source type `ULONG`.
/// @param languagesBuffer [out] Source type `PVOID`.
/// @param numLanguages [out] Source type `PULONG`.
/// @param snapshot [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtGetMUIRegistryInfo`, `NtInitializeNlsFiles`, `NtOpenKey`, `NtQueryInformationToken`, `NtQueryInstallUILanguage`, `NtQueryPerformanceCounter`
/// @note Win32 callers: `kernelbase!SetThreadPreferredUILanguages`, `kernelbase!SetThreadPreferredUILanguages2`
using TFnRtlSetThreadPreferredUILanguages2 = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    void* languagesBuffer,
    std::uint32_t* numLanguages,
    void* snapshot);
/// @brief Dynamically resolves `RtlSetThreadPreferredUILanguages2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetThreadPreferredUILanguages2, NativeError> ResolveRtlSetThreadPreferredUILanguages2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetThreadPreferredUILanguages2>(s_cache, ModuleNames::NtDll, "RtlSetThreadPreferredUILanguages2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetThreadPreferredUILanguages2(
    std::uint32_t flags,
    void* languagesBuffer,
    std::uint32_t* numLanguages,
    void* snapshot) noexcept
{
    const auto fn = ResolveRtlSetThreadPreferredUILanguages2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, languagesBuffer, numLanguages, snapshot);
}

/// @brief Exported ntdll routine `RtlSetThreadSubProcessTag` (clean-room binary inference, ordinal 1539, RVA 0x21960).
/// @param threadSubProcessTag [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtTraceEvent`
using TFnRtlSetThreadSubProcessTag = NtStatus(CBNT_NTAPI*)(ULongPtr threadSubProcessTag);
/// @brief Dynamically resolves `RtlSetThreadSubProcessTag` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetThreadSubProcessTag, NativeError> ResolveRtlSetThreadSubProcessTag() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetThreadSubProcessTag>(s_cache, ModuleNames::NtDll, "RtlSetThreadSubProcessTag");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetThreadSubProcessTag(ULongPtr threadSubProcessTag) noexcept
{
    const auto fn = ResolveRtlSetThreadSubProcessTag();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadSubProcessTag);
}

/// @brief Exported ntdll routine `RtlSetThreadWorkOnBehalfTicket` (clean-room binary inference, ordinal 1540, RVA 0xD7DA0).
/// @param threadInformation [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtSetInformationThread`
using TFnRtlSetThreadWorkOnBehalfTicket = NtStatus(CBNT_NTAPI*)(void* threadInformation);
/// @brief Dynamically resolves `RtlSetThreadWorkOnBehalfTicket` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetThreadWorkOnBehalfTicket, NativeError> ResolveRtlSetThreadWorkOnBehalfTicket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetThreadWorkOnBehalfTicket>(s_cache, ModuleNames::NtDll, "RtlSetThreadWorkOnBehalfTicket");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetThreadWorkOnBehalfTicket(void* threadInformation) noexcept
{
    const auto fn = ResolveRtlSetThreadWorkOnBehalfTicket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadInformation);
}

/// @brief Exported ntdll routine `RtlSetUmsThreadInformation` (manual-audited, ordinal 1543, RVA 0x149B80).
/// @return `NtStatus`.
/// @note The former request to change a scheduled thread's information resolves to a shared unavailable-service entry on both inspected x64 builds. It returns STATUS_NOT_SUPPORTED immediately without reading arguments or modifying caller storage.
using TFnRtlSetUmsThreadInformation = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlSetUmsThreadInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetUmsThreadInformation, NativeError> ResolveRtlSetUmsThreadInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetUmsThreadInformation>(s_cache, ModuleNames::NtDll, "RtlSetUmsThreadInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetUmsThreadInformation() noexcept
{
    const auto fn = ResolveRtlSetUmsThreadInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlSetUnhandledExceptionFilter` (clean-room binary inference, ordinal 1544, RVA 0xE77E0).
/// @param topLevelExceptionFilter [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationProcess`
using TFnRtlSetUnhandledExceptionFilter = void(CBNT_NTAPI*)(void* topLevelExceptionFilter);
/// @brief Dynamically resolves `RtlSetUnhandledExceptionFilter` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetUnhandledExceptionFilter, NativeError> ResolveRtlSetUnhandledExceptionFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetUnhandledExceptionFilter>(s_cache, ModuleNames::NtDll, "RtlSetUnhandledExceptionFilter");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetUnhandledExceptionFilter(void* topLevelExceptionFilter) noexcept
{
    const auto fn = ResolveRtlSetUnhandledExceptionFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(topLevelExceptionFilter);
    return {};
}

/// @brief Exported ntdll routine `RtlSubscribeForFeatureUsageNotification` (clean-room binary inference, ordinal 1564, RVA 0x14C8F0).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param informationClass [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtSetSystemInformation`
using TFnRtlSubscribeForFeatureUsageNotification = void(CBNT_NTAPI*)(ULongPtr parameter, std::uint32_t informationClass);
/// @brief Dynamically resolves `RtlSubscribeForFeatureUsageNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSubscribeForFeatureUsageNotification, NativeError> ResolveRtlSubscribeForFeatureUsageNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSubscribeForFeatureUsageNotification>(s_cache, ModuleNames::NtDll, "RtlSubscribeForFeatureUsageNotification");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSubscribeForFeatureUsageNotification(ULongPtr parameter, std::uint32_t informationClass) noexcept
{
    const auto fn = ResolveRtlSubscribeForFeatureUsageNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(parameter, informationClass);
    return {};
}

/// @brief Exported ntdll routine `RtlTlsAlloc` (clean-room binary inference, ordinal 1579, RVA 0x6FDA0).
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlTlsAlloc = NtStatus(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `RtlTlsAlloc` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTlsAlloc, NativeError> ResolveRtlTlsAlloc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTlsAlloc>(s_cache, ModuleNames::NtDll, "RtlTlsAlloc");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlTlsAlloc(void* outputPointer) noexcept
{
    const auto fn = ResolveRtlTlsAlloc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Exported ntdll routine `RtlTlsFree` (clean-room binary inference, ordinal 1580, RVA 0xC8E90).
/// @param tlsIndex [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtSetInformationThread`
/// @note Win32 callers: `kernelbase!TlsFree`
using TFnRtlTlsFree = NtStatus(CBNT_NTAPI*)(std::uint32_t tlsIndex);
/// @brief Dynamically resolves `RtlTlsFree` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTlsFree, NativeError> ResolveRtlTlsFree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTlsFree>(s_cache, ModuleNames::NtDll, "RtlTlsFree");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlTlsFree(std::uint32_t tlsIndex) noexcept
{
    const auto fn = ResolveRtlTlsFree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tlsIndex);
}

/// @brief Exported ntdll routine `RtlTlsSetValue` (clean-room binary inference, ordinal 1581, RVA 0x6FFD0).
/// @param tlsIndex [in] Source type `ULONG`.
/// @param tlsValue [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!TlsSetValue`
using TFnRtlTlsSetValue = NtStatus(CBNT_NTAPI*)(std::uint32_t tlsIndex, void* tlsValue);
/// @brief Dynamically resolves `RtlTlsSetValue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlTlsSetValue, NativeError> ResolveRtlTlsSetValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlTlsSetValue>(s_cache, ModuleNames::NtDll, "RtlTlsSetValue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlTlsSetValue(std::uint32_t tlsIndex, void* tlsValue) noexcept
{
    const auto fn = ResolveRtlTlsSetValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tlsIndex, tlsValue);
}

/// @brief Exported ntdll routine `RtlUmsThreadYield` (manual-audited, ordinal 1598, RVA 0x149B80).
/// @return `NtStatus`.
/// @note The former request to yield execution to the scheduler resolves to a shared unavailable-service entry on both inspected x64 builds. It returns STATUS_NOT_SUPPORTED immediately without reading arguments or modifying caller storage.
using TFnRtlUmsThreadYield = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlUmsThreadYield` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUmsThreadYield, NativeError> ResolveRtlUmsThreadYield() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUmsThreadYield>(s_cache, ModuleNames::NtDll, "RtlUmsThreadYield");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUmsThreadYield() noexcept
{
    const auto fn = ResolveRtlUmsThreadYield();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlUnhandledExceptionFilter` (clean-room binary inference, ordinal 1599, RVA 0x14C6C0).
/// @param exceptionInfo [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlUnhandledExceptionFilter = void(CBNT_NTAPI*)(void* exceptionInfo);
/// @brief Dynamically resolves `RtlUnhandledExceptionFilter` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnhandledExceptionFilter, NativeError> ResolveRtlUnhandledExceptionFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnhandledExceptionFilter>(s_cache, ModuleNames::NtDll, "RtlUnhandledExceptionFilter");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlUnhandledExceptionFilter(void* exceptionInfo) noexcept
{
    const auto fn = ResolveRtlUnhandledExceptionFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(exceptionInfo);
    return {};
}

/// @brief Exported ntdll routine `RtlUnhandledExceptionFilter2` (clean-room binary inference, ordinal 1600, RVA 0x125300).
/// @param inputBuffer [in] Source type `const ULONG*`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlUnhandledExceptionFilter2 = NtStatus(CBNT_NTAPI*)(const std::uint32_t* inputBuffer, ULongPtr unusedArg2);
/// @brief Dynamically resolves `RtlUnhandledExceptionFilter2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnhandledExceptionFilter2, NativeError> ResolveRtlUnhandledExceptionFilter2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnhandledExceptionFilter2>(s_cache, ModuleNames::NtDll, "RtlUnhandledExceptionFilter2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnhandledExceptionFilter2(const std::uint32_t* inputBuffer, ULongPtr unusedArg2) noexcept
{
    const auto fn = ResolveRtlUnhandledExceptionFilter2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, unusedArg2);
}

/// @brief Exported ntdll routine `RtlUnlockCurrentThread` (manual-audited, ordinal 1615, RVA 0x105F00).
/// @return `NtStatus`.
/// @note Releases one level of the calling thread's memory lock. The final release unlocks the memory held on that thread's behalf.
/// @note Kernel path: `NtUnlockVirtualMemory`
using TFnRtlUnlockCurrentThread = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlUnlockCurrentThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnlockCurrentThread, NativeError> ResolveRtlUnlockCurrentThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnlockCurrentThread>(s_cache, ModuleNames::NtDll, "RtlUnlockCurrentThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlUnlockCurrentThread() noexcept
{
    const auto fn = ResolveRtlUnlockCurrentThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlUnregisterFeatureConfigurationChangeNotification` (PDB-IPI-verified, ordinal 1621, RVA 0xE3790).
/// @param baseAddress [in,out,optional] Source type `PVOID`.
/// @return `void`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnRtlUnregisterFeatureConfigurationChangeNotification = void(CBNT_NTAPI*)(void* baseAddress);
/// @brief Dynamically resolves `RtlUnregisterFeatureConfigurationChangeNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnregisterFeatureConfigurationChangeNotification, NativeError> ResolveRtlUnregisterFeatureConfigurationChangeNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnregisterFeatureConfigurationChangeNotification>(s_cache, ModuleNames::NtDll, "RtlUnregisterFeatureConfigurationChangeNotification");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlUnregisterFeatureConfigurationChangeNotification(void* baseAddress) noexcept
{
    const auto fn = ResolveRtlUnregisterFeatureConfigurationChangeNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(baseAddress);
    return {};
}

/// @brief Exported ntdll routine `RtlUnsubscribeFromFeatureUsageNotifications` (clean-room binary inference, ordinal 1622, RVA 0x14C900).
/// @param featureUsageSubscriptionDetails [in,out] Source type `PVOID`.
/// @param informationClass [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtSetSystemInformation`
using TFnRtlUnsubscribeFromFeatureUsageNotifications = void(CBNT_NTAPI*)(void* featureUsageSubscriptionDetails, std::uint32_t informationClass);
/// @brief Dynamically resolves `RtlUnsubscribeFromFeatureUsageNotifications` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnsubscribeFromFeatureUsageNotifications, NativeError> ResolveRtlUnsubscribeFromFeatureUsageNotifications() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnsubscribeFromFeatureUsageNotifications>(s_cache, ModuleNames::NtDll, "RtlUnsubscribeFromFeatureUsageNotifications");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlUnsubscribeFromFeatureUsageNotifications(void* featureUsageSubscriptionDetails, std::uint32_t informationClass) noexcept
{
    const auto fn = ResolveRtlUnsubscribeFromFeatureUsageNotifications();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(featureUsageSubscriptionDetails, informationClass);
    return {};
}

/// @brief Exported ntdll routine `RtlUnwind` (SDK-verified, ordinal 1626, RVA 0xC6D30).
/// @param targetFrame [in,optional] Source type `PVOID`.
/// @param targetIp [in,optional] Source type `PVOID`.
/// @param exceptionRecord [in,optional] Source type `PEXCEPTION_RECORD`.
/// @param returnValue [in] Source type `PVOID`.
/// @return `void`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinue`, `NtContinueEx`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtSetInformationThread`
using TFnRtlUnwind = void(CBNT_NTAPI*)(
    void* targetFrame,
    void* targetIp,
    void* exceptionRecord,
    void* returnValue);
/// @brief Dynamically resolves `RtlUnwind` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnwind, NativeError> ResolveRtlUnwind() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnwind>(s_cache, ModuleNames::NtDll, "RtlUnwind");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlUnwind(
    void* targetFrame,
    void* targetIp,
    void* exceptionRecord,
    void* returnValue) noexcept
{
    const auto fn = ResolveRtlUnwind();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(targetFrame, targetIp, exceptionRecord, returnValue);
    return {};
}

/// @brief Exported ntdll routine `RtlUnwindEx` (SDK-verified, ordinal 1627, RVA 0x1DA30).
/// @param targetFrame [in,optional] Source type `PVOID`.
/// @param targetIp [in,optional] Source type `PVOID`.
/// @param exceptionRecord [in,optional] Source type `PEXCEPTION_RECORD`.
/// @param returnValue [in] Source type `PVOID`.
/// @param contextRecord [in] Source type `PCONTEXT`.
/// @param historyTable [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinue`, `NtContinueEx`, `NtQueryVirtualMemory`, `NtRaiseException`, `NtSetInformationThread`
/// @note Win32 callers: `ntdll!RtlUnwind`, `ntdll!__C_specific_handler`
using TFnRtlUnwindEx = void(CBNT_NTAPI*)(
    void* targetFrame,
    void* targetIp,
    void* exceptionRecord,
    void* returnValue,
    void* contextRecord,
    void* historyTable);
/// @brief Dynamically resolves `RtlUnwindEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUnwindEx, NativeError> ResolveRtlUnwindEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUnwindEx>(s_cache, ModuleNames::NtDll, "RtlUnwindEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlUnwindEx(
    void* targetFrame,
    void* targetIp,
    void* exceptionRecord,
    void* returnValue,
    void* contextRecord,
    void* historyTable) noexcept
{
    const auto fn = ResolveRtlUnwindEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(targetFrame, targetIp, exceptionRecord, returnValue, contextRecord, historyTable);
    return {};
}

/// @brief Exported ntdll routine `RtlUserThreadStart` (manual-audited, ordinal 1642, RVA 0xC9790).
/// @param startRoutine [in] Source type `PVOID`.
/// @param startParameter [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Verified against wntdll.pdb S_PUB32 `_RtlUserThreadStart@8` (2-arg noreturn NTAPI).
/// @note Kernel path: `NtTerminateProcess`
/// @warning Non-C-ABI assembly entry point / marker: `Invoke*` is intentionally omitted; use `Resolve*()` or `Resolve*Address()`.
using TFnRtlUserThreadStart = void(CBNT_NTAPI*)(void* startRoutine, void* startParameter);
/// @brief Dynamically resolves `RtlUserThreadStart` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlUserThreadStart, NativeError> ResolveRtlUserThreadStart() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlUserThreadStart>(s_cache, ModuleNames::NtDll, "RtlUserThreadStart");
}
/// @brief Dynamically resolves raw address of non-C-ABI symbol `RtlUserThreadStart`.
[[nodiscard]] inline std::expected<void*, NativeError> ResolveRtlUserThreadStartAddress() noexcept
{
    return ResolveDataExport<void*>(ModuleNames::NtDll, "RtlUserThreadStart");
}

/// @brief Exported ntdll routine `RtlValidProcessProtection` (clean-room binary inference, ordinal 1644, RVA 0x13D300).
/// @param size [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlValidProcessProtection = NtBoolean(CBNT_NTAPI*)(ULongPtr size);
/// @brief Dynamically resolves `RtlValidProcessProtection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlValidProcessProtection, NativeError> ResolveRtlValidProcessProtection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlValidProcessProtection>(s_cache, ModuleNames::NtDll, "RtlValidProcessProtection");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlValidProcessProtection(ULongPtr size) noexcept
{
    const auto fn = ResolveRtlValidProcessProtection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(size);
}

/// @brief Exported ntdll routine `RtlWalkFrameChain` (clean-room binary inference, ordinal 1664, RVA 0x8CF40).
/// @param backTrace [in] Source type `PVOID`.
/// @param framesToCapture [in] Source type `ULONG`.
/// @param framesToSkip [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtQueryVirtualMemory`
/// @note Win32 callers: `ntdll!RtlCaptureStackBackTrace`
using TFnRtlWalkFrameChain = NtStatus(CBNT_NTAPI*)(
    void* backTrace,
    std::uint32_t framesToCapture,
    std::uint32_t framesToSkip);
/// @brief Dynamically resolves `RtlWalkFrameChain` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWalkFrameChain, NativeError> ResolveRtlWalkFrameChain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWalkFrameChain>(s_cache, ModuleNames::NtDll, "RtlWalkFrameChain");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWalkFrameChain(
    void* backTrace,
    std::uint32_t framesToCapture,
    std::uint32_t framesToSkip) noexcept
{
    const auto fn = ResolveRtlWalkFrameChain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(backTrace, framesToCapture, framesToSkip);
}

/// @brief Exported ntdll routine `RtlWerpReportException` (manual-audited, ordinal 1667, RVA 0x13A9A0).
/// @param processId [in] Source type `ULONG`.
/// @param crashReportSharedMem [in] Source type `HANDLE`.
/// @param handles [in,optional] Source type `PHANDLE`.
/// @param handleCount [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @param crashVerticalProcessHandle [out] Source type `PHANDLE`.
/// @return `NtStatus`.
/// @note SysWOW64 ret 18h (24B = 6 params) on 26100 & 26340; tail-calls ReportExceptionInternal (sign-extends handle array on x86, max 5 else STATUS_IMPLEMENTATION_LIMIT 0xC000042B, zeroes *arg6).h:7800 declares 4 params.
using TFnRtlWerpReportException = NtStatus(CBNT_NTAPI*)(
    std::uint32_t processId,
    NtHandle crashReportSharedMem,
    NtHandle* handles,
    std::uint32_t handleCount,
    std::uint32_t flags,
    NtHandle* crashVerticalProcessHandle);
/// @brief Dynamically resolves `RtlWerpReportException` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWerpReportException, NativeError> ResolveRtlWerpReportException() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWerpReportException>(s_cache, ModuleNames::NtDll, "RtlWerpReportException");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWerpReportException(
    std::uint32_t processId,
    NtHandle crashReportSharedMem,
    NtHandle* handles,
    std::uint32_t handleCount,
    std::uint32_t flags,
    NtHandle* crashVerticalProcessHandle) noexcept
{
    const auto fn = ResolveRtlWerpReportException();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processId, crashReportSharedMem, handles, handleCount, flags, crashVerticalProcessHandle);
}

/// @brief Exported ntdll routine `RtlWow64CallFunction64` (manual-audited, ordinal 1669, RVA 0x106790).
/// @param functionIndex [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @param inputBufferLength [in] Source type `ULONG_PTR`.
/// @param inputBuffer [in] Source type `ULONG_PTR`.
/// @param outputBufferLength [in] Source type `ULONG_PTR`.
/// @param outputBuffer [in] Source type `ULONG_PTR`.
/// @param returnStatus [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note ICF-folded STATUS_NOT_IMPLEMENTED stub at RVA 0x106790 on native x64 Build 26340.
using TFnRtlWow64CallFunction64 = NtStatus(CBNT_NTAPI*)(
    std::uint32_t functionIndex,
    ULongPtr flags,
    ULongPtr inputBufferLength,
    ULongPtr inputBuffer,
    ULongPtr outputBufferLength,
    ULongPtr outputBuffer,
    ULongPtr returnStatus);
/// @brief Dynamically resolves `RtlWow64CallFunction64` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64CallFunction64, NativeError> ResolveRtlWow64CallFunction64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64CallFunction64>(s_cache, ModuleNames::NtDll, "RtlWow64CallFunction64");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64CallFunction64(
    std::uint32_t functionIndex,
    ULongPtr flags,
    ULongPtr inputBufferLength,
    ULongPtr inputBuffer,
    ULongPtr outputBufferLength,
    ULongPtr outputBuffer,
    ULongPtr returnStatus) noexcept
{
    const auto fn = ResolveRtlWow64CallFunction64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(functionIndex, flags, inputBufferLength, inputBuffer, outputBufferLength, outputBuffer, returnStatus);
}

/// @brief Exported ntdll routine `RtlWow64ChangeProcessState` (clean-room binary inference, ordinal 1670, RVA 0x1381C0).
/// @param processStateChangeHandle [in] Source type `HANDLE`.
/// @param processHandle [in] Source type `HANDLE`.
/// @param stateChangeType [in,optional] Source type `PROCESS_STATE_CHANGE_TYPE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtChangeProcessState`, `NtClose`, `NtQueryInformationThread`, `NtQueryObject`, `NtReadVirtualMemory`, `NtSuspendProcess`, `NtWaitForSingleObject`
using TFnRtlWow64ChangeProcessState = NtStatus(CBNT_NTAPI*)(
    NtHandle processStateChangeHandle,
    NtHandle processHandle,
    ProcessStateChangeType stateChangeType);
/// @brief Dynamically resolves `RtlWow64ChangeProcessState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64ChangeProcessState, NativeError> ResolveRtlWow64ChangeProcessState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64ChangeProcessState>(s_cache, ModuleNames::NtDll, "RtlWow64ChangeProcessState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64ChangeProcessState(
    NtHandle processStateChangeHandle,
    NtHandle processHandle,
    ProcessStateChangeType stateChangeType) noexcept
{
    const auto fn = ResolveRtlWow64ChangeProcessState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processStateChangeHandle, processHandle, stateChangeType);
}

/// @brief Exported ntdll routine `RtlWow64ChangeThreadState` (clean-room binary inference, ordinal 1671, RVA 0x114D50).
/// @param threadStateChangeHandle [in] Source type `HANDLE`.
/// @param threadHandle [in] Source type `HANDLE`.
/// @param stateChangeType [in,optional] Source type `THREAD_STATE_CHANGE_TYPE`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtChangeThreadState`, `NtClose`, `NtOpenProcess`, `NtQueryInformationThread`, `NtQueryObject`, `NtReadVirtualMemory`, `NtResumeThread`, `NtSuspendThread`
using TFnRtlWow64ChangeThreadState = NtStatus(CBNT_NTAPI*)(
    NtHandle threadStateChangeHandle,
    NtHandle threadHandle,
    ThreadStateChangeType stateChangeType);
/// @brief Dynamically resolves `RtlWow64ChangeThreadState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64ChangeThreadState, NativeError> ResolveRtlWow64ChangeThreadState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64ChangeThreadState>(s_cache, ModuleNames::NtDll, "RtlWow64ChangeThreadState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64ChangeThreadState(
    NtHandle threadStateChangeHandle,
    NtHandle threadHandle,
    ThreadStateChangeType stateChangeType) noexcept
{
    const auto fn = ResolveRtlWow64ChangeThreadState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadStateChangeHandle, threadHandle, stateChangeType);
}

/// @brief Exported ntdll routine `RtlWow64EnableFsRedirection` (clean-room binary inference, ordinal 1672, RVA 0x106790).
/// @param wow64FsEnableRedirection [in] Source type `BOOLEAN`.
/// @return `void`.
/// @note ICF-folded STATUS_NOT_IMPLEMENTED stub at RVA 0x106790 on native x64 Build 26340.
/// @note Win32 callers: `kernelbase!Wow64EnableWow64FsRedirection`
using TFnRtlWow64EnableFsRedirection = void(CBNT_NTAPI*)(NtBoolean wow64FsEnableRedirection);
/// @brief Dynamically resolves `RtlWow64EnableFsRedirection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64EnableFsRedirection, NativeError> ResolveRtlWow64EnableFsRedirection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64EnableFsRedirection>(s_cache, ModuleNames::NtDll, "RtlWow64EnableFsRedirection");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlWow64EnableFsRedirection(NtBoolean wow64FsEnableRedirection) noexcept
{
    const auto fn = ResolveRtlWow64EnableFsRedirection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(wow64FsEnableRedirection);
    return {};
}

/// @brief Exported ntdll routine `RtlWow64EnableFsRedirectionEx` (clean-room binary inference, ordinal 1673, RVA 0x106790).
/// @param olValue [in] Source type `PVOID`.
/// @param oldValue [in] Source type `PVOID`.
/// @return `void`.
/// @note ICF-folded STATUS_NOT_IMPLEMENTED stub at RVA 0x106790 on native x64 Build 26340.
/// @note Win32 callers: `kernelbase!Wow64DisableWow64FsRedirection`, `kernelbase!Wow64RevertWow64FsRedirection`
using TFnRtlWow64EnableFsRedirectionEx = void(CBNT_NTAPI*)(void* olValue, void* oldValue);
/// @brief Dynamically resolves `RtlWow64EnableFsRedirectionEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64EnableFsRedirectionEx, NativeError> ResolveRtlWow64EnableFsRedirectionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64EnableFsRedirectionEx>(s_cache, ModuleNames::NtDll, "RtlWow64EnableFsRedirectionEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlWow64EnableFsRedirectionEx(void* olValue, void* oldValue) noexcept
{
    const auto fn = ResolveRtlWow64EnableFsRedirectionEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(olValue, oldValue);
    return {};
}

/// @brief Exported ntdll routine `RtlWow64GetCpuAreaEnabledFeatures` (clean-room binary inference, ordinal 1674, RVA 0xDE790).
/// @param flags [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlWow64GetCpuAreaEnabledFeatures = NtStatus(CBNT_NTAPI*)(ULongPtr flags);
/// @brief Dynamically resolves `RtlWow64GetCpuAreaEnabledFeatures` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64GetCpuAreaEnabledFeatures, NativeError> ResolveRtlWow64GetCpuAreaEnabledFeatures() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64GetCpuAreaEnabledFeatures>(s_cache, ModuleNames::NtDll, "RtlWow64GetCpuAreaEnabledFeatures");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64GetCpuAreaEnabledFeatures(ULongPtr flags) noexcept
{
    const auto fn = ResolveRtlWow64GetCpuAreaEnabledFeatures();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}

/// @brief Exported ntdll routine `RtlWow64GetCpuAreaInfo` (clean-room binary inference, ordinal 1675, RVA 0xC70D0).
/// @param contextStruct [in] Source type `PVOID`.
/// @param operationClass [in,optional] Source type `ULONG`.
/// @param outputStruct [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlWow64GetCpuAreaInfo = NtStatus(CBNT_NTAPI*)(void* contextStruct, std::uint32_t operationClass, void* outputStruct);
/// @brief Dynamically resolves `RtlWow64GetCpuAreaInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64GetCpuAreaInfo, NativeError> ResolveRtlWow64GetCpuAreaInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64GetCpuAreaInfo>(s_cache, ModuleNames::NtDll, "RtlWow64GetCpuAreaInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64GetCpuAreaInfo(void* contextStruct, std::uint32_t operationClass, void* outputStruct) noexcept
{
    const auto fn = ResolveRtlWow64GetCpuAreaInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(contextStruct, operationClass, outputStruct);
}

/// @brief Exported ntdll routine `RtlWow64GetCurrentCpuArea` (clean-room binary inference, ordinal 1676, RVA 0xD7A40).
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputPointer2 [out,optional] Source type `PVOID`.
/// @param outputPointer3 [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlWow64GetCurrentCpuArea = NtStatus(CBNT_NTAPI*)(void* outputPointer, void* outputPointer2, void* outputPointer3);
/// @brief Dynamically resolves `RtlWow64GetCurrentCpuArea` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64GetCurrentCpuArea, NativeError> ResolveRtlWow64GetCurrentCpuArea() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64GetCurrentCpuArea>(s_cache, ModuleNames::NtDll, "RtlWow64GetCurrentCpuArea");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64GetCurrentCpuArea(void* outputPointer, void* outputPointer2, void* outputPointer3) noexcept
{
    const auto fn = ResolveRtlWow64GetCurrentCpuArea();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, outputPointer2, outputPointer3);
}

/// @brief Exported ntdll routine `RtlWow64GetCurrentMachine` (clean-room binary inference, ordinal 1677, RVA 0xC5E90).
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlWow64GetCurrentMachine = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlWow64GetCurrentMachine` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64GetCurrentMachine, NativeError> ResolveRtlWow64GetCurrentMachine() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64GetCurrentMachine>(s_cache, ModuleNames::NtDll, "RtlWow64GetCurrentMachine");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64GetCurrentMachine() noexcept
{
    const auto fn = ResolveRtlWow64GetCurrentMachine();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Exported ntdll routine `RtlWow64GetEquivalentMachineCHPE` (clean-room binary inference, ordinal 1678, RVA 0xFA3E0).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlWow64GetEquivalentMachineCHPE = NtStatus(CBNT_NTAPI*)(ULongPtr parameter);
/// @brief Dynamically resolves `RtlWow64GetEquivalentMachineCHPE` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64GetEquivalentMachineCHPE, NativeError> ResolveRtlWow64GetEquivalentMachineCHPE() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64GetEquivalentMachineCHPE>(s_cache, ModuleNames::NtDll, "RtlWow64GetEquivalentMachineCHPE");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64GetEquivalentMachineCHPE(ULongPtr parameter) noexcept
{
    const auto fn = ResolveRtlWow64GetEquivalentMachineCHPE();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter);
}

/// @brief Exported ntdll routine `RtlWow64GetProcessMachines` (clean-room binary inference, ordinal 1679, RVA 0xA7B50).
/// @param process [in] Source type `HANDLE`.
/// @param processMachine [out] Source type `PVOID`.
/// @param nativeMachine [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtQuerySystemInformationEx`
/// @note Win32 callers: `kernelbase!CreateProcessInternalW`, `kernelbase!IsWow64Process`, `kernelbase!IsWow64Process2`
using TFnRtlWow64GetProcessMachines = NtStatus(CBNT_NTAPI*)(NtHandle process, void* processMachine, void* nativeMachine);
/// @brief Dynamically resolves `RtlWow64GetProcessMachines` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64GetProcessMachines, NativeError> ResolveRtlWow64GetProcessMachines() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64GetProcessMachines>(s_cache, ModuleNames::NtDll, "RtlWow64GetProcessMachines");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64GetProcessMachines(NtHandle process, void* processMachine, void* nativeMachine) noexcept
{
    const auto fn = ResolveRtlWow64GetProcessMachines();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, processMachine, nativeMachine);
}

/// @brief Exported ntdll routine `RtlWow64GetSharedInfoProcess` (clean-room binary inference, ordinal 1680, RVA 0xF5F10).
/// @param processHandle [in] Source type `HANDLE`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param moduleValue [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationProcess`, `NtReadVirtualMemory`
using TFnRtlWow64GetSharedInfoProcess = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, void* outputPointer, void* moduleValue);
/// @brief Dynamically resolves `RtlWow64GetSharedInfoProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64GetSharedInfoProcess, NativeError> ResolveRtlWow64GetSharedInfoProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64GetSharedInfoProcess>(s_cache, ModuleNames::NtDll, "RtlWow64GetSharedInfoProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64GetSharedInfoProcess(NtHandle processHandle, void* outputPointer, void* moduleValue) noexcept
{
    const auto fn = ResolveRtlWow64GetSharedInfoProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, outputPointer, moduleValue);
}

/// @brief Exported ntdll routine `RtlWow64GetThreadContext` (clean-room binary inference, ordinal 1681, RVA 0x138250).
/// @param thread [in] Source type `HANDLE`.
/// @param context [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationThread`
/// @note Win32 callers: `kernelbase!Wow64GetThreadContext`
using TFnRtlWow64GetThreadContext = void(CBNT_NTAPI*)(NtHandle thread, void* context);
/// @brief Dynamically resolves `RtlWow64GetThreadContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64GetThreadContext, NativeError> ResolveRtlWow64GetThreadContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64GetThreadContext>(s_cache, ModuleNames::NtDll, "RtlWow64GetThreadContext");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlWow64GetThreadContext(NtHandle thread, void* context) noexcept
{
    const auto fn = ResolveRtlWow64GetThreadContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(thread, context);
    return {};
}

/// @brief Exported ntdll routine `RtlWow64GetThreadSelectorEntry` (clean-room binary inference, ordinal 1682, RVA 0x138280).
/// @param threadHandle [in] Source type `HANDLE`.
/// @param outputStruct [in,out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationThread`
/// @note Win32 callers: `kernel32!Wow64GetThreadSelectorEntry`
using TFnRtlWow64GetThreadSelectorEntry = NtStatus(CBNT_NTAPI*)(
    NtHandle threadHandle,
    void* outputStruct,
    ULongPtr parameter,
    void* outputPointer);
/// @brief Dynamically resolves `RtlWow64GetThreadSelectorEntry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64GetThreadSelectorEntry, NativeError> ResolveRtlWow64GetThreadSelectorEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64GetThreadSelectorEntry>(s_cache, ModuleNames::NtDll, "RtlWow64GetThreadSelectorEntry");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64GetThreadSelectorEntry(
    NtHandle threadHandle,
    void* outputStruct,
    ULongPtr parameter,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlWow64GetThreadSelectorEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, outputStruct, parameter, outputPointer);
}

/// @brief Exported ntdll routine `RtlWow64IsWowGuestMachineSupported` (clean-room binary inference, ordinal 1683, RVA 0xF4800).
/// @param wowGuestMachine [in] Source type `USHORT`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQuerySystemInformationEx`
/// @note Win32 callers: `kernelbase!IsWow64GuestMachineSupported`
using TFnRtlWow64IsWowGuestMachineSupported = NtStatus(CBNT_NTAPI*)(std::uint16_t wowGuestMachine, void* outputPointer);
/// @brief Dynamically resolves `RtlWow64IsWowGuestMachineSupported` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64IsWowGuestMachineSupported, NativeError> ResolveRtlWow64IsWowGuestMachineSupported() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64IsWowGuestMachineSupported>(s_cache, ModuleNames::NtDll, "RtlWow64IsWowGuestMachineSupported");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64IsWowGuestMachineSupported(std::uint16_t wowGuestMachine, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlWow64IsWowGuestMachineSupported();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wowGuestMachine, outputPointer);
}

/// @brief Exported ntdll routine `RtlWow64LogMessageInEventLogger` (clean-room binary inference, ordinal 1684, RVA 0x163F00).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlWow64LogMessageInEventLogger = void(CBNT_NTAPI*)(ULongPtr parameter, ULongPtr parameter2, ULongPtr parameter3);
/// @brief Dynamically resolves `RtlWow64LogMessageInEventLogger` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64LogMessageInEventLogger, NativeError> ResolveRtlWow64LogMessageInEventLogger() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64LogMessageInEventLogger>(s_cache, ModuleNames::NtDll, "RtlWow64LogMessageInEventLogger");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlWow64LogMessageInEventLogger(ULongPtr parameter, ULongPtr parameter2, ULongPtr parameter3) noexcept
{
    const auto fn = ResolveRtlWow64LogMessageInEventLogger();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(parameter, parameter2, parameter3);
    return {};
}

/// @brief Exported ntdll routine `RtlWow64PopAllCrossProcessWorkFromWorkList` (manual-audited, ordinal 1685, RVA 0x14DFE0).
/// @param workList [in] Source type `PVOID`.
/// @param flushFlag [out] Source type `PBOOLEAN`.
/// @return `void*`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlWow64PopAllCrossProcessWorkFromWorkList = void*(CBNT_NTAPI*)(void* workList, NtBoolean* flushFlag);
/// @brief Dynamically resolves `RtlWow64PopAllCrossProcessWorkFromWorkList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64PopAllCrossProcessWorkFromWorkList, NativeError> ResolveRtlWow64PopAllCrossProcessWorkFromWorkList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64PopAllCrossProcessWorkFromWorkList>(s_cache, ModuleNames::NtDll, "RtlWow64PopAllCrossProcessWorkFromWorkList");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlWow64PopAllCrossProcessWorkFromWorkList(void* workList, NtBoolean* flushFlag) noexcept
{
    const auto fn = ResolveRtlWow64PopAllCrossProcessWorkFromWorkList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workList, flushFlag);
}

/// @brief Exported ntdll routine `RtlWow64PopCrossProcessWorkFromFreeList` (clean-room binary inference, ordinal 1686, RVA 0x14E0C0).
/// @param flags [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!FlushInstructionCache`, `kernelbase!WriteProcessMemory`
using TFnRtlWow64PopCrossProcessWorkFromFreeList = NtStatus(CBNT_NTAPI*)(ULongPtr flags);
/// @brief Dynamically resolves `RtlWow64PopCrossProcessWorkFromFreeList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64PopCrossProcessWorkFromFreeList, NativeError> ResolveRtlWow64PopCrossProcessWorkFromFreeList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64PopCrossProcessWorkFromFreeList>(s_cache, ModuleNames::NtDll, "RtlWow64PopCrossProcessWorkFromFreeList");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64PopCrossProcessWorkFromFreeList(ULongPtr flags) noexcept
{
    const auto fn = ResolveRtlWow64PopCrossProcessWorkFromFreeList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}

/// @brief Exported ntdll routine `RtlWow64PushCrossProcessWorkOntoFreeList` (manual-audited, ordinal 1687, RVA 0x14E180).
/// @param freeList [in] Source type `PVOID`.
/// @param workItem [out] Source type `PVOID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!FlushInstructionCache`, `kernelbase!WriteProcessMemory`
using TFnRtlWow64PushCrossProcessWorkOntoFreeList = NtBoolean(CBNT_NTAPI*)(void* freeList, void* workItem);
/// @brief Dynamically resolves `RtlWow64PushCrossProcessWorkOntoFreeList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64PushCrossProcessWorkOntoFreeList, NativeError> ResolveRtlWow64PushCrossProcessWorkOntoFreeList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64PushCrossProcessWorkOntoFreeList>(s_cache, ModuleNames::NtDll, "RtlWow64PushCrossProcessWorkOntoFreeList");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlWow64PushCrossProcessWorkOntoFreeList(void* freeList, void* workItem) noexcept
{
    const auto fn = ResolveRtlWow64PushCrossProcessWorkOntoFreeList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(freeList, workItem);
}

/// @brief Exported ntdll routine `RtlWow64PushCrossProcessWorkOntoWorkList` (manual-audited, ordinal 1688, RVA 0x14E250).
/// @param workList [in] Source type `PVOID`.
/// @param workEntry [in,out] Source type `PVOID`.
/// @param previousHead [out] Source type `PVOID*`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!FlushInstructionCache`, `kernelbase!WriteProcessMemory`
using TFnRtlWow64PushCrossProcessWorkOntoWorkList = NtBoolean(CBNT_NTAPI*)(void* workList, void* workEntry, void** previousHead);
/// @brief Dynamically resolves `RtlWow64PushCrossProcessWorkOntoWorkList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64PushCrossProcessWorkOntoWorkList, NativeError> ResolveRtlWow64PushCrossProcessWorkOntoWorkList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64PushCrossProcessWorkOntoWorkList>(s_cache, ModuleNames::NtDll, "RtlWow64PushCrossProcessWorkOntoWorkList");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlWow64PushCrossProcessWorkOntoWorkList(void* workList, void* workEntry, void** previousHead) noexcept
{
    const auto fn = ResolveRtlWow64PushCrossProcessWorkOntoWorkList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(workList, workEntry, previousHead);
}

/// @brief Exported ntdll routine `RtlWow64RequestCrossProcessHeavyFlush` (clean-room binary inference, ordinal 1689, RVA 0x14E4E0).
/// @param inputData [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!FlushInstructionCache`, `kernelbase!WriteProcessMemory`
using TFnRtlWow64RequestCrossProcessHeavyFlush = NtStatus(CBNT_NTAPI*)(ULongPtr inputData);
/// @brief Dynamically resolves `RtlWow64RequestCrossProcessHeavyFlush` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64RequestCrossProcessHeavyFlush, NativeError> ResolveRtlWow64RequestCrossProcessHeavyFlush() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64RequestCrossProcessHeavyFlush>(s_cache, ModuleNames::NtDll, "RtlWow64RequestCrossProcessHeavyFlush");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64RequestCrossProcessHeavyFlush(ULongPtr inputData) noexcept
{
    const auto fn = ResolveRtlWow64RequestCrossProcessHeavyFlush();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputData);
}

/// @brief Exported ntdll routine `RtlWow64SetThreadContext` (clean-room binary inference, ordinal 1690, RVA 0x138430).
/// @param thread [in] Source type `HANDLE`.
/// @param context [in] Source type `const void*`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtSetInformationThread`
/// @note Win32 callers: `kernelbase!Wow64SetThreadContext`
using TFnRtlWow64SetThreadContext = void(CBNT_NTAPI*)(NtHandle thread, const void* context);
/// @brief Dynamically resolves `RtlWow64SetThreadContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64SetThreadContext, NativeError> ResolveRtlWow64SetThreadContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64SetThreadContext>(s_cache, ModuleNames::NtDll, "RtlWow64SetThreadContext");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlWow64SetThreadContext(NtHandle thread, const void* context) noexcept
{
    const auto fn = ResolveRtlWow64SetThreadContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(thread, context);
    return {};
}

/// @brief Exported ntdll routine `RtlWow64SuspendProcess` (clean-room binary inference, ordinal 1691, RVA 0x138450).
/// @param object [in] Source type `HANDLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtChangeProcessState`, `NtClose`, `NtQueryInformationThread`, `NtQueryObject`, `NtReadVirtualMemory`, `NtSuspendProcess`, `NtWaitForSingleObject`
using TFnRtlWow64SuspendProcess = void(CBNT_NTAPI*)(NtHandle object);
/// @brief Dynamically resolves `RtlWow64SuspendProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64SuspendProcess, NativeError> ResolveRtlWow64SuspendProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64SuspendProcess>(s_cache, ModuleNames::NtDll, "RtlWow64SuspendProcess");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlWow64SuspendProcess(NtHandle object) noexcept
{
    const auto fn = ResolveRtlWow64SuspendProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(object);
    return {};
}

/// @brief Exported ntdll routine `RtlWow64SuspendThread` (clean-room binary inference, ordinal 1692, RVA 0x114DD0).
/// @param threadHandle [in] Source type `HANDLE`.
/// @param previousSuspendCount [out,optional] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtCreateThreadEx`, `NtDuplicateObject`, `NtOpenProcess`, `NtQueryInformationThread`, `NtQueryObject`, `NtReadVirtualMemory`, `NtSuspendThread`
/// @note Win32 callers: `kernelbase!Wow64SuspendThread`
using TFnRtlWow64SuspendThread = NtStatus(CBNT_NTAPI*)(NtHandle threadHandle, std::uint32_t* previousSuspendCount);
/// @brief Dynamically resolves `RtlWow64SuspendThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlWow64SuspendThread, NativeError> ResolveRtlWow64SuspendThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlWow64SuspendThread>(s_cache, ModuleNames::NtDll, "RtlWow64SuspendThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlWow64SuspendThread(NtHandle threadHandle, std::uint32_t* previousSuspendCount) noexcept
{
    const auto fn = ResolveRtlWow64SuspendThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, previousSuspendCount);
}

/// @brief Exported ntdll routine `RtlZombifyActivationContext` (clean-room binary inference, ordinal 1700, RVA 0x13ACD0).
/// @param activationContext [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlZombifyActivationContext = NtStatus(CBNT_NTAPI*)(ULongPtr activationContext);
/// @brief Dynamically resolves `RtlZombifyActivationContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlZombifyActivationContext, NativeError> ResolveRtlZombifyActivationContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlZombifyActivationContext>(s_cache, ModuleNames::NtDll, "RtlZombifyActivationContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlZombifyActivationContext(ULongPtr activationContext) noexcept
{
    const auto fn = ResolveRtlZombifyActivationContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(activationContext);
}

/// @brief Exported ntdll routine `RtlpCreateProcessRegistryInfo` (clean-room binary inference, ordinal 1708, RVA 0xBF50).
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!Internal_EnumUILanguages`
using TFnRtlpCreateProcessRegistryInfo = NtStatus(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `RtlpCreateProcessRegistryInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpCreateProcessRegistryInfo, NativeError> ResolveRtlpCreateProcessRegistryInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpCreateProcessRegistryInfo>(s_cache, ModuleNames::NtDll, "RtlpCreateProcessRegistryInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpCreateProcessRegistryInfo(void* outputPointer) noexcept
{
    const auto fn = ResolveRtlpCreateProcessRegistryInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Exported ntdll routine `RtlpQueryProcessDebugInformationFromWow64` (clean-room binary inference, ordinal 1733, RVA 0x13A290).
/// @param processId [in] Source type `ULONG`.
/// @param inputData [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtPowerInformation`, `NtQueryInformationThread`, `NtQuerySystemInformationEx`, `NtReadVirtualMemory`, `NtWaitForSingleObject`
using TFnRtlpQueryProcessDebugInformationFromWow64 = NtStatus(CBNT_NTAPI*)(std::uint32_t processId, ULongPtr inputData);
/// @brief Dynamically resolves `RtlpQueryProcessDebugInformationFromWow64` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpQueryProcessDebugInformationFromWow64, NativeError> ResolveRtlpQueryProcessDebugInformationFromWow64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpQueryProcessDebugInformationFromWow64>(s_cache, ModuleNames::NtDll, "RtlpQueryProcessDebugInformationFromWow64");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpQueryProcessDebugInformationFromWow64(std::uint32_t processId, ULongPtr inputData) noexcept
{
    const auto fn = ResolveRtlpQueryProcessDebugInformationFromWow64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processId, inputData);
}

/// @brief Exported ntdll routine `RtlpQueryProcessDebugInformationRemote` (clean-room binary inference, ordinal 1734, RVA 0x13A330).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtPowerInformation`, `NtQueryInformationThread`, `NtQuerySystemInformationEx`, `NtReadVirtualMemory`, `NtUnmapViewOfSection`, `NtWaitForSingleObject`
using TFnRtlpQueryProcessDebugInformationRemote = NtStatus(CBNT_NTAPI*)(void* baseAddress);
/// @brief Dynamically resolves `RtlpQueryProcessDebugInformationRemote` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpQueryProcessDebugInformationRemote, NativeError> ResolveRtlpQueryProcessDebugInformationRemote() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpQueryProcessDebugInformationRemote>(s_cache, ModuleNames::NtDll, "RtlpQueryProcessDebugInformationRemote");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpQueryProcessDebugInformationRemote(void* baseAddress) noexcept
{
    const auto fn = ResolveRtlpQueryProcessDebugInformationRemote();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseAddress);
}

/// @brief Exported ntdll routine `RtlpWow64CtxFromAmd64` (clean-room binary inference, ordinal 1745, RVA 0xD7EE0).
/// @param flags [in] Source type `ULONG`.
/// @param contextStruct [in] Source type `PVOID`.
/// @param outputStruct [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlpWow64CtxFromAmd64 = NtStatus(CBNT_NTAPI*)(std::uint32_t flags, void* contextStruct, void* outputStruct);
/// @brief Dynamically resolves `RtlpWow64CtxFromAmd64` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpWow64CtxFromAmd64, NativeError> ResolveRtlpWow64CtxFromAmd64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpWow64CtxFromAmd64>(s_cache, ModuleNames::NtDll, "RtlpWow64CtxFromAmd64");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpWow64CtxFromAmd64(std::uint32_t flags, void* contextStruct, void* outputStruct) noexcept
{
    const auto fn = ResolveRtlpWow64CtxFromAmd64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, contextStruct, outputStruct);
}

/// @brief Exported ntdll routine `RtlpWow64GetContextOnAmd64` (clean-room binary inference, ordinal 1746, RVA 0x106790).
/// @return `void`.
/// @note ICF-folded STATUS_NOT_IMPLEMENTED stub at RVA 0x106790 on native x64 Build 26340.
using TFnRtlpWow64GetContextOnAmd64 = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlpWow64GetContextOnAmd64` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpWow64GetContextOnAmd64, NativeError> ResolveRtlpWow64GetContextOnAmd64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpWow64GetContextOnAmd64>(s_cache, ModuleNames::NtDll, "RtlpWow64GetContextOnAmd64");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlpWow64GetContextOnAmd64() noexcept
{
    const auto fn = ResolveRtlpWow64GetContextOnAmd64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlpWow64SetContextOnAmd64` (clean-room binary inference, ordinal 1747, RVA 0x106790).
/// @return `void`.
/// @note ICF-folded STATUS_NOT_IMPLEMENTED stub at RVA 0x106790 on native x64 Build 26340.
using TFnRtlpWow64SetContextOnAmd64 = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlpWow64SetContextOnAmd64` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpWow64SetContextOnAmd64, NativeError> ResolveRtlpWow64SetContextOnAmd64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpWow64SetContextOnAmd64>(s_cache, ModuleNames::NtDll, "RtlpWow64SetContextOnAmd64");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlpWow64SetContextOnAmd64() noexcept
{
    const auto fn = ResolveRtlpWow64SetContextOnAmd64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

} // namespace CbNt::Native
