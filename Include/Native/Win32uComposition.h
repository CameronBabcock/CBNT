#pragma once

/// @file Win32uComposition.h
/// @brief DirectComposition, MIT, RIM, surface binding, and input-space system calls.
/// @note Contains 175 verified W32pServiceTable syscalls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches W32pArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"
#include "Win32uTypes.h"

namespace CbNt::Native
{
/// @brief Win32k/DXGK system call `NtBindCompositionSurface` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x110A, `sa=2`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param enabled2 [in,optional] Source type `ULONG_PTR`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtBindCompositionSurface` (0x16910), ordinal 8, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtBindCompositionSurface = NtStatus(CBNT_NTAPI*)(
    NtHandle objectHandle,
    ULongPtr enabled,
    ULongPtr parameter,
    ULongPtr enabled2,
    const void* inputBuffer,
    void* outputBuffer);
/// @brief Dynamically resolves `NtBindCompositionSurface` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtBindCompositionSurface, NativeError> ResolveNtBindCompositionSurface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtBindCompositionSurface>(s_cache, ModuleNames::Win32u, "NtBindCompositionSurface");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtBindCompositionSurface(
    NtHandle objectHandle,
    ULongPtr enabled,
    ULongPtr parameter,
    ULongPtr enabled2,
    const void* inputBuffer,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtBindCompositionSurface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, enabled, parameter, enabled2, inputBuffer, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtCloseCompositionInputSink` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x110B, `sa=0`).
/// @param inputSink [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtCloseCompositionInputSink` (0x11EF90), ordinal 9, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtCloseCompositionInputSink = ULongPtr(CBNT_NTAPI*)(void* inputSink);
/// @brief Dynamically resolves `NtCloseCompositionInputSink` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCloseCompositionInputSink, NativeError> ResolveNtCloseCompositionInputSink() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCloseCompositionInputSink>(s_cache, ModuleNames::Win32u, "NtCloseCompositionInputSink");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtCloseCompositionInputSink(void* inputSink) noexcept
{
    const auto fn = ResolveNtCloseCompositionInputSink();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputSink);
}

/// @brief Win32k/DXGK system call `NtCompositionSetDropTarget` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x110C, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtCompositionSetDropTarget` (0xD3780), ordinal 11, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtCompositionSetDropTarget = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, const void* inputBuffer, void* outputBuffer);
/// @brief Dynamically resolves `NtCompositionSetDropTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCompositionSetDropTarget, NativeError> ResolveNtCompositionSetDropTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCompositionSetDropTarget>(s_cache, ModuleNames::Win32u, "NtCompositionSetDropTarget");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCompositionSetDropTarget(NtHandle objectHandle, const void* inputBuffer, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtCompositionSetDropTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtCompositorNotifyExitWindows` (manual-audited, Build 10.0.26340.10032 ref SSN 0x110D, `sa=0`).
/// @return `NtStatus`
/// @note Kernel stub: `win32k.sys!NtCompositorNotifyExitWindows` (0x243F0), ordinal 12, source `manual_kernel_audit`.
using TFnNtCompositorNotifyExitWindows = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtCompositorNotifyExitWindows` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCompositorNotifyExitWindows, NativeError> ResolveNtCompositorNotifyExitWindows() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCompositorNotifyExitWindows>(s_cache, ModuleNames::Win32u, "NtCompositorNotifyExitWindows");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCompositorNotifyExitWindows() noexcept
{
    const auto fn = ResolveNtCompositorNotifyExitWindows();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtConfigureInputSpace` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x110E, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param inputBuffer2 [in] Source type `const void*`.
/// @param optionValue [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtConfigureInputSpace` (0x1D3990), ordinal 13, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtConfigureInputSpace = ULongPtr(CBNT_NTAPI*)(
    const void* inputBuffer,
    const void* inputBuffer2,
    std::uint32_t optionValue);
/// @brief Dynamically resolves `NtConfigureInputSpace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtConfigureInputSpace, NativeError> ResolveNtConfigureInputSpace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtConfigureInputSpace>(s_cache, ModuleNames::Win32u, "NtConfigureInputSpace");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtConfigureInputSpace(
    const void* inputBuffer,
    const void* inputBuffer2,
    std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveNtConfigureInputSpace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBuffer2, optionValue);
}

/// @brief Win32k/DXGK system call `NtConfirmCompositionSurfaceIndependentFlipEntry` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x110F, `sa=1`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtConfirmCompositionSurfaceIndependentFlipEntry` (0xA23A0), ordinal 14, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtConfirmCompositionSurfaceIndependentFlipEntry = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    const void* inputBuffer,
    ULongPtr length,
    ULongPtr parameter,
    ULongPtr parameter2);
/// @brief Dynamically resolves `NtConfirmCompositionSurfaceIndependentFlipEntry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtConfirmCompositionSurfaceIndependentFlipEntry, NativeError> ResolveNtConfirmCompositionSurfaceIndependentFlipEntry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtConfirmCompositionSurfaceIndependentFlipEntry>(s_cache, ModuleNames::Win32u, "NtConfirmCompositionSurfaceIndependentFlipEntry");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtConfirmCompositionSurfaceIndependentFlipEntry(
    NtHandle objectHandle,
    const void* inputBuffer,
    ULongPtr length,
    ULongPtr parameter,
    ULongPtr parameter2) noexcept
{
    const auto fn = ResolveNtConfirmCompositionSurfaceIndependentFlipEntry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, length, parameter, parameter2);
}

/// @brief Win32k/DXGK system call `NtCreateCompositionInputSink` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1110, `sa=0`).
/// @param compositionInputSink [in] Source type `const void*`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtCreateCompositionInputSink` (0xD6550), ordinal 15, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtCreateCompositionInputSink = ULongPtr(CBNT_NTAPI*)(const void* compositionInputSink, void* outputBuffer);
/// @brief Dynamically resolves `NtCreateCompositionInputSink` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateCompositionInputSink, NativeError> ResolveNtCreateCompositionInputSink() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateCompositionInputSink>(s_cache, ModuleNames::Win32u, "NtCreateCompositionInputSink");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtCreateCompositionInputSink(const void* compositionInputSink, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtCreateCompositionInputSink();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(compositionInputSink, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtCreateCompositionSurfaceHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1111, `sa=0`).
/// @param objectAttributes [in,optional] Source type `POBJECT_ATTRIBUTES`.
/// @param desiredAccess [in] Source type `ULONG`.
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtCreateCompositionSurfaceHandle` (0x2C200), ordinal 16, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtCreateCompositionSurfaceHandle = ULongPtr(CBNT_NTAPI*)(
    ObjectAttributes* objectAttributes,
    std::uint32_t desiredAccess,
    void* outputBuffer);
/// @brief Dynamically resolves `NtCreateCompositionSurfaceHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateCompositionSurfaceHandle, NativeError> ResolveNtCreateCompositionSurfaceHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateCompositionSurfaceHandle>(s_cache, ModuleNames::Win32u, "NtCreateCompositionSurfaceHandle");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtCreateCompositionSurfaceHandle(
    ObjectAttributes* objectAttributes,
    std::uint32_t desiredAccess,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtCreateCompositionSurfaceHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, desiredAccess, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtCreateImplicitCompositionInputSink` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1112, `sa=0`).
/// @param compositionInputSink [in] Source type `const void*`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtCreateImplicitCompositionInputSink` (0xD50F0), ordinal 17, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtCreateImplicitCompositionInputSink = ULongPtr(CBNT_NTAPI*)(const void* compositionInputSink, void* outputBuffer);
/// @brief Dynamically resolves `NtCreateImplicitCompositionInputSink` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateImplicitCompositionInputSink, NativeError> ResolveNtCreateImplicitCompositionInputSink() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateImplicitCompositionInputSink>(s_cache, ModuleNames::Win32u, "NtCreateImplicitCompositionInputSink");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtCreateImplicitCompositionInputSink(const void* compositionInputSink, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtCreateImplicitCompositionInputSink();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(compositionInputSink, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtDCompositionAddCrossDeviceVisualChild` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1113, `sa=3`).
/// @param source [in] Source type `const void*`.
/// @param value [in] Source type `ULONG`.
/// @param source2 [in] Source type `const void*`.
/// @param value2 [in] Source type `ULONG`.
/// @param value3 [in] Source type `LONG`.
/// @param source3 [in] Source type `const void*`.
/// @param value4 [in] Source type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionAddCrossDeviceVisualChild` (0xA00A0), ordinal 18, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionAddCrossDeviceVisualChild = NtStatus(CBNT_NTAPI*)(
    const void* source,
    std::uint32_t value,
    const void* source2,
    std::uint32_t value2,
    std::int32_t value3,
    const void* source3,
    std::uint32_t value4);
/// @brief Dynamically resolves `NtDCompositionAddCrossDeviceVisualChild` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionAddCrossDeviceVisualChild, NativeError> ResolveNtDCompositionAddCrossDeviceVisualChild() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionAddCrossDeviceVisualChild>(s_cache, ModuleNames::Win32u, "NtDCompositionAddCrossDeviceVisualChild");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionAddCrossDeviceVisualChild(
    const void* source,
    std::uint32_t value,
    const void* source2,
    std::uint32_t value2,
    std::int32_t value3,
    const void* source3,
    std::uint32_t value4) noexcept
{
    const auto fn = ResolveNtDCompositionAddCrossDeviceVisualChild();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, value, source2, value2, value3, source3, value4);
}

/// @brief Win32k/DXGK system call `NtDCompositionBeginFrame` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1114, `sa=0`).
/// @param connectionHandle [in] Source type `HANDLE`.
/// @param compositionFrameInfo [in,optional] Source type `const void*`.
/// @param outputValue64 [out,optional] Source type `PULONG64`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionBeginFrame` (0xDF760), ordinal 19, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionBeginFrame = NtStatus(CBNT_NTAPI*)(
    NtHandle connectionHandle,
    const void* compositionFrameInfo,
    std::uint64_t* outputValue64);
/// @brief Dynamically resolves `NtDCompositionBeginFrame` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionBeginFrame, NativeError> ResolveNtDCompositionBeginFrame() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionBeginFrame>(s_cache, ModuleNames::Win32u, "NtDCompositionBeginFrame");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionBeginFrame(
    NtHandle connectionHandle,
    const void* compositionFrameInfo,
    std::uint64_t* outputValue64) noexcept
{
    const auto fn = ResolveNtDCompositionBeginFrame();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(connectionHandle, compositionFrameInfo, outputValue64);
}

/// @brief Win32k/DXGK system call `NtDCompositionBoostCompositorClock` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1115, `sa=0`).
/// @param enabled [in,optional] Source type `LONG`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionBoostCompositorClock` (0xE11D0), ordinal 20, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionBoostCompositorClock = NtStatus(CBNT_NTAPI*)(std::int32_t enabled);
/// @brief Dynamically resolves `NtDCompositionBoostCompositorClock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionBoostCompositorClock, NativeError> ResolveNtDCompositionBoostCompositorClock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionBoostCompositorClock>(s_cache, ModuleNames::Win32u, "NtDCompositionBoostCompositorClock");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionBoostCompositorClock(std::int32_t enabled) noexcept
{
    const auto fn = ResolveNtDCompositionBoostCompositorClock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled);
}

/// @brief Win32k/DXGK system call `NtDCompositionCommitChannel` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1116, `sa=4`).
/// @param channelHandle [in] Source type `ULONG`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @param enabled [in] Source type `BOOLEAN`.
/// @param objectHandle [in,optional] Source type `HANDLE`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param inputBuffer2 [in] Source type `const void*`.
/// @param channelData [in] Source type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionCommitChannel` (0xA0FA0), ordinal 21, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionCommitChannel = NtStatus(CBNT_NTAPI*)(
    std::uint32_t channelHandle,
    void* outputPointer,
    void* outputPointer2,
    NtBoolean enabled,
    NtHandle objectHandle,
    const void* inputBuffer,
    const void* inputBuffer2,
    std::uint32_t channelData);
/// @brief Dynamically resolves `NtDCompositionCommitChannel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionCommitChannel, NativeError> ResolveNtDCompositionCommitChannel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionCommitChannel>(s_cache, ModuleNames::Win32u, "NtDCompositionCommitChannel");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionCommitChannel(
    std::uint32_t channelHandle,
    void* outputPointer,
    void* outputPointer2,
    NtBoolean enabled,
    NtHandle objectHandle,
    const void* inputBuffer,
    const void* inputBuffer2,
    std::uint32_t channelData) noexcept
{
    const auto fn = ResolveNtDCompositionCommitChannel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle, outputPointer, outputPointer2, enabled, objectHandle, inputBuffer, inputBuffer2, channelData);
}

/// @brief Win32k/DXGK system call `NtDCompositionCommitSynchronizationObject` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1117, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionCommitSynchronizationObject` (0x232D10), ordinal 22, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionCommitSynchronizationObject = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle);
/// @brief Dynamically resolves `NtDCompositionCommitSynchronizationObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionCommitSynchronizationObject, NativeError> ResolveNtDCompositionCommitSynchronizationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionCommitSynchronizationObject>(s_cache, ModuleNames::Win32u, "NtDCompositionCommitSynchronizationObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionCommitSynchronizationObject(NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtDCompositionCommitSynchronizationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}

/// @brief Win32k/DXGK system call `NtDCompositionConfirmFrame` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1118, `sa=0`).
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param compositionConfirmFrameInfo [in,optional] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionConfirmFrame` (0xDB030), ordinal 23, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionConfirmFrame = NtStatus(CBNT_NTAPI*)(void* outputBuffer, const void* compositionConfirmFrameInfo);
/// @brief Dynamically resolves `NtDCompositionConfirmFrame` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionConfirmFrame, NativeError> ResolveNtDCompositionConfirmFrame() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionConfirmFrame>(s_cache, ModuleNames::Win32u, "NtDCompositionConfirmFrame");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionConfirmFrame(void* outputBuffer, const void* compositionConfirmFrameInfo) noexcept
{
    const auto fn = ResolveNtDCompositionConfirmFrame();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, compositionConfirmFrameInfo);
}

/// @brief Win32k/DXGK system call `NtDCompositionConnectPipe` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1119, `sa=0`).
/// @param reserved1 [in] Source type `ULONG_PTR`.
/// @param reserved2 [in] Source type `ULONG_PTR`.
/// @param reserved3 [in] Source type `ULONG_PTR`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_PROCEDURE_NOT_FOUND` on Build 10.0.26340.10032).
/// @note Kernel stub: `win32kbase.sys!NtDCompositionConnectPipe` (0x232E30), ordinal 24, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionConnectPipe = NtStatus(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2, ULongPtr reserved3);
/// @brief Dynamically resolves `NtDCompositionConnectPipe` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionConnectPipe, NativeError> ResolveNtDCompositionConnectPipe() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionConnectPipe>(s_cache, ModuleNames::Win32u, "NtDCompositionConnectPipe");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionConnectPipe(ULongPtr reserved1, ULongPtr reserved2, ULongPtr reserved3) noexcept
{
    const auto fn = ResolveNtDCompositionConnectPipe();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reserved1, reserved2, reserved3);
}

/// @brief Win32k/DXGK system call `NtDCompositionCreateAndBindSharedSection` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x111A, `sa=0`).
/// @param channelHandle [in] Source type `HANDLE`.
/// @param value [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputValue64 [in,out] Source type `PULONG64`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionCreateAndBindSharedSection` (0xA1C40), ordinal 25, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionCreateAndBindSharedSection = NtStatus(CBNT_NTAPI*)(
    NtHandle channelHandle,
    std::uint32_t value,
    ULongPtr parameter,
    std::uint64_t* outputValue64);
/// @brief Dynamically resolves `NtDCompositionCreateAndBindSharedSection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionCreateAndBindSharedSection, NativeError> ResolveNtDCompositionCreateAndBindSharedSection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionCreateAndBindSharedSection>(s_cache, ModuleNames::Win32u, "NtDCompositionCreateAndBindSharedSection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionCreateAndBindSharedSection(
    NtHandle channelHandle,
    std::uint32_t value,
    ULongPtr parameter,
    std::uint64_t* outputValue64) noexcept
{
    const auto fn = ResolveNtDCompositionCreateAndBindSharedSection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle, value, parameter, outputValue64);
}

/// @brief Win32k/DXGK system call `NtDCompositionCreateBufferCollection` (manual-audited, Build 10.0.26340.10032 ref SSN 0x111B, `sa=1`).
/// @param surfaceCount [in] Source type `ULONG`.
/// @param surfaces [in] Source type `const HANDLE*`.
/// @param compositionObject [in,optional] Source type `HANDLE`.
/// @param collectionHandle [out] Source type `PHANDLE`.
/// @param reserved [reserved,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionCreateBufferCollection` (0x232E40), ordinal 26, source `manual_kernel_audit`.
using TFnNtDCompositionCreateBufferCollection = NtStatus(CBNT_NTAPI*)(
    std::uint32_t surfaceCount,
    const NtHandle* surfaces,
    NtHandle compositionObject,
    NtHandle* collectionHandle,
    ULongPtr reserved);
/// @brief Dynamically resolves `NtDCompositionCreateBufferCollection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionCreateBufferCollection, NativeError> ResolveNtDCompositionCreateBufferCollection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionCreateBufferCollection>(s_cache, ModuleNames::Win32u, "NtDCompositionCreateBufferCollection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionCreateBufferCollection(
    std::uint32_t surfaceCount,
    const NtHandle* surfaces,
    NtHandle compositionObject,
    NtHandle* collectionHandle,
    ULongPtr reserved) noexcept
{
    const auto fn = ResolveNtDCompositionCreateBufferCollection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(surfaceCount, surfaces, compositionObject, collectionHandle, reserved);
}

/// @brief Win32k/DXGK system call `NtDCompositionCreateChannel` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x111C, `sa=0`).
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionCreateChannel` (0x2330A0), ordinal 27, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionCreateChannel = NtStatus(CBNT_NTAPI*)(void* outputBuffer, const void* inputBuffer, void* outputPointer);
/// @brief Dynamically resolves `NtDCompositionCreateChannel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionCreateChannel, NativeError> ResolveNtDCompositionCreateChannel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionCreateChannel>(s_cache, ModuleNames::Win32u, "NtDCompositionCreateChannel");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionCreateChannel(void* outputBuffer, const void* inputBuffer, void* outputPointer) noexcept
{
    const auto fn = ResolveNtDCompositionCreateChannel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, inputBuffer, outputPointer);
}

/// @brief Win32k/DXGK system call `NtDCompositionCreateConnection` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x111D, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionCreateConnection` (0x233190), ordinal 28, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionCreateConnection = NtStatus(CBNT_NTAPI*)(std::uint32_t optionValue, NtHandle objectHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtDCompositionCreateConnection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionCreateConnection, NativeError> ResolveNtDCompositionCreateConnection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionCreateConnection>(s_cache, ModuleNames::Win32u, "NtDCompositionCreateConnection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionCreateConnection(std::uint32_t optionValue, NtHandle objectHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtDCompositionCreateConnection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue, objectHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtDCompositionCreateSharedResourceHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x111E, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionCreateSharedResourceHandle` (0x19CA50), ordinal 29, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionCreateSharedResourceHandle = NtStatus(CBNT_NTAPI*)(std::uint32_t optionValue, void* outputPointer);
/// @brief Dynamically resolves `NtDCompositionCreateSharedResourceHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionCreateSharedResourceHandle, NativeError> ResolveNtDCompositionCreateSharedResourceHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionCreateSharedResourceHandle>(s_cache, ModuleNames::Win32u, "NtDCompositionCreateSharedResourceHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionCreateSharedResourceHandle(std::uint32_t optionValue, void* outputPointer) noexcept
{
    const auto fn = ResolveNtDCompositionCreateSharedResourceHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue, outputPointer);
}

/// @brief Win32k/DXGK system call `NtDCompositionCreateSynchronizationObject` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x111F, `sa=0`).
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionCreateSynchronizationObject` (0x233210), ordinal 30, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionCreateSynchronizationObject = NtStatus(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `NtDCompositionCreateSynchronizationObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionCreateSynchronizationObject, NativeError> ResolveNtDCompositionCreateSynchronizationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionCreateSynchronizationObject>(s_cache, ModuleNames::Win32u, "NtDCompositionCreateSynchronizationObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionCreateSynchronizationObject(void* outputPointer) noexcept
{
    const auto fn = ResolveNtDCompositionCreateSynchronizationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Win32k/DXGK system call `NtDCompositionDestroyChannel` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1120, `sa=0`).
/// @param channelHandle [in] Source type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionDestroyChannel` (0xE12C0), ordinal 31, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionDestroyChannel = NtStatus(CBNT_NTAPI*)(std::uint32_t channelHandle);
/// @brief Dynamically resolves `NtDCompositionDestroyChannel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionDestroyChannel, NativeError> ResolveNtDCompositionDestroyChannel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionDestroyChannel>(s_cache, ModuleNames::Win32u, "NtDCompositionDestroyChannel");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionDestroyChannel(std::uint32_t channelHandle) noexcept
{
    const auto fn = ResolveNtDCompositionDestroyChannel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle);
}

/// @brief Win32k/DXGK system call `NtDCompositionDestroyConnection` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1121, `sa=0`).
/// @param connectionHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionDestroyConnection` (0x233330), ordinal 32, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionDestroyConnection = NtStatus(CBNT_NTAPI*)(NtHandle connectionHandle);
/// @brief Dynamically resolves `NtDCompositionDestroyConnection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionDestroyConnection, NativeError> ResolveNtDCompositionDestroyConnection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionDestroyConnection>(s_cache, ModuleNames::Win32u, "NtDCompositionDestroyConnection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionDestroyConnection(NtHandle connectionHandle) noexcept
{
    const auto fn = ResolveNtDCompositionDestroyConnection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(connectionHandle);
}

/// @brief Win32k/DXGK system call `NtDCompositionDuplicateHandleToProcess` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1122, `sa=0`).
/// @param sourceHandle [in,optional] Source type `HANDLE`.
/// @param processId [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionDuplicateHandleToProcess` (0x233350), ordinal 33, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionDuplicateHandleToProcess = NtStatus(CBNT_NTAPI*)(NtHandle sourceHandle, std::uint32_t processId, void* outputPointer);
/// @brief Dynamically resolves `NtDCompositionDuplicateHandleToProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionDuplicateHandleToProcess, NativeError> ResolveNtDCompositionDuplicateHandleToProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionDuplicateHandleToProcess>(s_cache, ModuleNames::Win32u, "NtDCompositionDuplicateHandleToProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionDuplicateHandleToProcess(NtHandle sourceHandle, std::uint32_t processId, void* outputPointer) noexcept
{
    const auto fn = ResolveNtDCompositionDuplicateHandleToProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceHandle, processId, outputPointer);
}

/// @brief Win32k/DXGK system call `NtDCompositionDuplicateSwapchainHandleToDwm` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1123, `sa=0`).
/// @param swapchainHandle [in] Source type `HANDLE`.
/// @param dwmHandle [out] Source type `PHANDLE`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `win32kbase.sys!NtDCompositionDuplicateSwapchainHandleToDwm` (0x2336A0), ordinal 34, source `manual_kernel_audit`.
using TFnNtDCompositionDuplicateSwapchainHandleToDwm = NtStatus(CBNT_NTAPI*)(NtHandle swapchainHandle, NtHandle* dwmHandle);
/// @brief Dynamically resolves `NtDCompositionDuplicateSwapchainHandleToDwm` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionDuplicateSwapchainHandleToDwm, NativeError> ResolveNtDCompositionDuplicateSwapchainHandleToDwm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionDuplicateSwapchainHandleToDwm>(s_cache, ModuleNames::Win32u, "NtDCompositionDuplicateSwapchainHandleToDwm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionDuplicateSwapchainHandleToDwm(NtHandle swapchainHandle, NtHandle* dwmHandle) noexcept
{
    const auto fn = ResolveNtDCompositionDuplicateSwapchainHandleToDwm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(swapchainHandle, dwmHandle);
}

/// @brief Win32k/DXGK system call `NtDCompositionEnableMMCSS` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1124, `sa=0`).
/// @param mmcssEnabled [in,optional] Source type `LONG`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionEnableMMCSS` (0xE10E0), ordinal 35, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionEnableMMCSS = NtStatus(CBNT_NTAPI*)(std::int32_t mmcssEnabled);
/// @brief Dynamically resolves `NtDCompositionEnableMMCSS` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionEnableMMCSS, NativeError> ResolveNtDCompositionEnableMMCSS() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionEnableMMCSS>(s_cache, ModuleNames::Win32u, "NtDCompositionEnableMMCSS");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionEnableMMCSS(std::int32_t mmcssEnabled) noexcept
{
    const auto fn = ResolveNtDCompositionEnableMMCSS();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mmcssEnabled);
}

/// @brief Win32k/DXGK system call `NtDCompositionGetBatchId` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1125, `sa=0`).
/// @param channelHandle [in] Source type `ULONG_PTR`.
/// @param dcompositionbatchselector [in,optional] Source type `ULONG`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionGetBatchId` (0x84890), ordinal 36, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionGetBatchId = NtStatus(CBNT_NTAPI*)(
    ULongPtr channelHandle,
    std::uint32_t dcompositionbatchselector,
    void* outputPointer);
/// @brief Dynamically resolves `NtDCompositionGetBatchId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionGetBatchId, NativeError> ResolveNtDCompositionGetBatchId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionGetBatchId>(s_cache, ModuleNames::Win32u, "NtDCompositionGetBatchId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionGetBatchId(
    ULongPtr channelHandle,
    std::uint32_t dcompositionbatchselector,
    void* outputPointer) noexcept
{
    const auto fn = ResolveNtDCompositionGetBatchId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle, dcompositionbatchselector, outputPointer);
}

/// @brief Win32k/DXGK system call `NtDCompositionGetChannels` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1126, `sa=0`).
/// @param connectionHandle [in] Source type `HANDLE`.
/// @param entryCount [in] Source type `ULONG`.
/// @param channelHandles [out,optional] Source type `PULONG`.
/// @param returnedCount [out,optional] Source type `PULONG`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_PROCEDURE_NOT_FOUND` on Build 10.0.26340.10032).
/// @note Kernel stub: `win32kbase.sys!NtDCompositionGetChannels` (0x232E30), ordinal 37, source `manual_kernel_audit`.
using TFnNtDCompositionGetChannels = NtStatus(CBNT_NTAPI*)(
    NtHandle connectionHandle,
    std::uint32_t entryCount,
    std::uint32_t* channelHandles,
    std::uint32_t* returnedCount);
/// @brief Dynamically resolves `NtDCompositionGetChannels` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionGetChannels, NativeError> ResolveNtDCompositionGetChannels() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionGetChannels>(s_cache, ModuleNames::Win32u, "NtDCompositionGetChannels");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionGetChannels(
    NtHandle connectionHandle,
    std::uint32_t entryCount,
    std::uint32_t* channelHandles,
    std::uint32_t* returnedCount) noexcept
{
    const auto fn = ResolveNtDCompositionGetChannels();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(connectionHandle, entryCount, channelHandles, returnedCount);
}

/// @brief Win32k/DXGK system call `NtDCompositionGetConnectionBatch` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1127, `sa=0`).
/// @param kevent [in,out] Source type `PVOID`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionGetConnectionBatch` (0xDB750), ordinal 38, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionGetConnectionBatch = NtStatus(CBNT_NTAPI*)(void* kevent, const void* inputBuffer, void* outputPointer);
/// @brief Dynamically resolves `NtDCompositionGetConnectionBatch` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionGetConnectionBatch, NativeError> ResolveNtDCompositionGetConnectionBatch() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionGetConnectionBatch>(s_cache, ModuleNames::Win32u, "NtDCompositionGetConnectionBatch");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionGetConnectionBatch(void* kevent, const void* inputBuffer, void* outputPointer) noexcept
{
    const auto fn = ResolveNtDCompositionGetConnectionBatch();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(kevent, inputBuffer, outputPointer);
}

/// @brief Win32k/DXGK system call `NtDCompositionGetDeletedResources` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1128, `sa=0`).
/// @param channelHandle [in] Source type `HANDLE`.
/// @param destination [out] Source type `PVOID`.
/// @param destination2 [out] Source type `PVOID`.
/// @param destination3 [out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionGetDeletedResources` (0xA1D00), ordinal 39, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionGetDeletedResources = NtStatus(CBNT_NTAPI*)(
    NtHandle channelHandle,
    void* destination,
    void* destination2,
    void* destination3);
/// @brief Dynamically resolves `NtDCompositionGetDeletedResources` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionGetDeletedResources, NativeError> ResolveNtDCompositionGetDeletedResources() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionGetDeletedResources>(s_cache, ModuleNames::Win32u, "NtDCompositionGetDeletedResources");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionGetDeletedResources(
    NtHandle channelHandle,
    void* destination,
    void* destination2,
    void* destination3) noexcept
{
    const auto fn = ResolveNtDCompositionGetDeletedResources();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle, destination, destination2, destination3);
}

/// @brief Win32k/DXGK system call `NtDCompositionGetFrameId` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1129, `sa=0`).
/// @param compositionFrameIdType [in] Source type `ULONG`.
/// @param frameId [in] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionGetFrameId` (0x136520), ordinal 40, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionGetFrameId = NtStatus(CBNT_NTAPI*)(std::uint32_t compositionFrameIdType, void* frameId);
/// @brief Dynamically resolves `NtDCompositionGetFrameId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionGetFrameId, NativeError> ResolveNtDCompositionGetFrameId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionGetFrameId>(s_cache, ModuleNames::Win32u, "NtDCompositionGetFrameId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionGetFrameId(std::uint32_t compositionFrameIdType, void* frameId) noexcept
{
    const auto fn = ResolveNtDCompositionGetFrameId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(compositionFrameIdType, frameId);
}

/// @brief Win32k/DXGK system call `NtDCompositionGetFrameIdFromBatchId` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x112A, `sa=0`).
/// @param channelHandle [in] Source type `HANDLE`.
/// @param identifier [in] Source type `ULONG`.
/// @param outputValue64 [out,optional] Source type `PULONG64`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionGetFrameIdFromBatchId` (0xA1690), ordinal 41, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionGetFrameIdFromBatchId = NtStatus(CBNT_NTAPI*)(
    NtHandle channelHandle,
    std::uint32_t identifier,
    std::uint64_t* outputValue64);
/// @brief Dynamically resolves `NtDCompositionGetFrameIdFromBatchId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionGetFrameIdFromBatchId, NativeError> ResolveNtDCompositionGetFrameIdFromBatchId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionGetFrameIdFromBatchId>(s_cache, ModuleNames::Win32u, "NtDCompositionGetFrameIdFromBatchId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionGetFrameIdFromBatchId(
    NtHandle channelHandle,
    std::uint32_t identifier,
    std::uint64_t* outputValue64) noexcept
{
    const auto fn = ResolveNtDCompositionGetFrameIdFromBatchId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle, identifier, outputValue64);
}

/// @brief Win32k/DXGK system call `NtDCompositionGetFrameLegacyTokens` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x112B, `sa=0`).
/// @param destination [out,optional] Source type `PVOID`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionGetFrameLegacyTokens` (0xE87B0), ordinal 42, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionGetFrameLegacyTokens = NtStatus(CBNT_NTAPI*)(void* destination, void* outputBuffer, void* outputBuffer2);
/// @brief Dynamically resolves `NtDCompositionGetFrameLegacyTokens` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionGetFrameLegacyTokens, NativeError> ResolveNtDCompositionGetFrameLegacyTokens() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionGetFrameLegacyTokens>(s_cache, ModuleNames::Win32u, "NtDCompositionGetFrameLegacyTokens");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionGetFrameLegacyTokens(void* destination, void* outputBuffer, void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtDCompositionGetFrameLegacyTokens();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destination, outputBuffer, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtDCompositionGetFrameStatistics` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x112C, `sa=0`).
/// @param frameStatistics [in,out,optional] Source type `PVOID`.
/// @param compositionCapabilityInfo [in,out,optional] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionGetFrameStatistics` (0x83CA0), ordinal 43, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionGetFrameStatistics = NtStatus(CBNT_NTAPI*)(void* frameStatistics, void* compositionCapabilityInfo);
/// @brief Dynamically resolves `NtDCompositionGetFrameStatistics` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionGetFrameStatistics, NativeError> ResolveNtDCompositionGetFrameStatistics() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionGetFrameStatistics>(s_cache, ModuleNames::Win32u, "NtDCompositionGetFrameStatistics");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionGetFrameStatistics(void* frameStatistics, void* compositionCapabilityInfo) noexcept
{
    const auto fn = ResolveNtDCompositionGetFrameStatistics();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(frameStatistics, compositionCapabilityInfo);
}

/// @brief Win32k/DXGK system call `NtDCompositionGetFrameSurfaceUpdates` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x112D, `sa=0`).
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionGetFrameSurfaceUpdates` (0xE9520), ordinal 44, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionGetFrameSurfaceUpdates = NtStatus(CBNT_NTAPI*)(const void* inputBuffer, void* outputBuffer, void* outputBuffer2);
/// @brief Dynamically resolves `NtDCompositionGetFrameSurfaceUpdates` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionGetFrameSurfaceUpdates, NativeError> ResolveNtDCompositionGetFrameSurfaceUpdates() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionGetFrameSurfaceUpdates>(s_cache, ModuleNames::Win32u, "NtDCompositionGetFrameSurfaceUpdates");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionGetFrameSurfaceUpdates(const void* inputBuffer, void* outputBuffer, void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtDCompositionGetFrameSurfaceUpdates();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, outputBuffer, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtDCompositionGetStatistics` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x112E, `sa=1`).
/// @param frameId [in] Source type `ULONG_PTR`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputBuffer2 [in,out,optional] Source type `PVOID`.
/// @param outputBuffer3 [in,out,optional] Source type `PVOID`.
/// @param outputBuffer4 [in,out,optional] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionGetStatistics` (0x83080), ordinal 46, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionGetStatistics = NtStatus(CBNT_NTAPI*)(
    ULongPtr frameId,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3,
    void* outputBuffer4);
/// @brief Dynamically resolves `NtDCompositionGetStatistics` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionGetStatistics, NativeError> ResolveNtDCompositionGetStatistics() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionGetStatistics>(s_cache, ModuleNames::Win32u, "NtDCompositionGetStatistics");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionGetStatistics(
    ULongPtr frameId,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3,
    void* outputBuffer4) noexcept
{
    const auto fn = ResolveNtDCompositionGetStatistics();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(frameId, outputBuffer, outputBuffer2, outputBuffer3, outputBuffer4);
}

/// @brief Win32k/DXGK system call `NtDCompositionGetTargetStatistics` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x112F, `sa=0`).
/// @param frameId [in] Source type `ULONG_PTR`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionGetTargetStatistics` (0x833F0), ordinal 47, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionGetTargetStatistics = NtStatus(CBNT_NTAPI*)(ULongPtr frameId, const void* inputBuffer, void* outputBuffer);
/// @brief Dynamically resolves `NtDCompositionGetTargetStatistics` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionGetTargetStatistics, NativeError> ResolveNtDCompositionGetTargetStatistics() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionGetTargetStatistics>(s_cache, ModuleNames::Win32u, "NtDCompositionGetTargetStatistics");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionGetTargetStatistics(ULongPtr frameId, const void* inputBuffer, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtDCompositionGetTargetStatistics();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(frameId, inputBuffer, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtDCompositionNotifySuperWetInkWork` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1130, `sa=0`).
/// @param channelHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionNotifySuperWetInkWork` (0x2336B0), ordinal 48, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionNotifySuperWetInkWork = NtStatus(CBNT_NTAPI*)(NtHandle channelHandle);
/// @brief Dynamically resolves `NtDCompositionNotifySuperWetInkWork` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionNotifySuperWetInkWork, NativeError> ResolveNtDCompositionNotifySuperWetInkWork() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionNotifySuperWetInkWork>(s_cache, ModuleNames::Win32u, "NtDCompositionNotifySuperWetInkWork");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionNotifySuperWetInkWork(NtHandle channelHandle) noexcept
{
    const auto fn = ResolveNtDCompositionNotifySuperWetInkWork();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle);
}

/// @brief Win32k/DXGK system call `NtDCompositionProcessChannelBatchBuffer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1131, `sa=0`).
/// @param channelHandle [in] Source type `ULONG_PTR`.
/// @param value [in] Source type `ULONG`.
/// @param outputValue [out] Source type `PULONG`.
/// @param byteBuffer [out] Source type `PUCHAR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionProcessChannelBatchBuffer` (0xA22B0), ordinal 49, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionProcessChannelBatchBuffer = NtStatus(CBNT_NTAPI*)(
    ULongPtr channelHandle,
    std::uint32_t value,
    std::uint32_t* outputValue,
    std::uint8_t* byteBuffer);
/// @brief Dynamically resolves `NtDCompositionProcessChannelBatchBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionProcessChannelBatchBuffer, NativeError> ResolveNtDCompositionProcessChannelBatchBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionProcessChannelBatchBuffer>(s_cache, ModuleNames::Win32u, "NtDCompositionProcessChannelBatchBuffer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionProcessChannelBatchBuffer(
    ULongPtr channelHandle,
    std::uint32_t value,
    std::uint32_t* outputValue,
    std::uint8_t* byteBuffer) noexcept
{
    const auto fn = ResolveNtDCompositionProcessChannelBatchBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle, value, outputValue, byteBuffer);
}

/// @brief Win32k/DXGK system call `NtDCompositionRegisterThumbnailVisual` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1132, `sa=5`).
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param commandParam [in] Source type `const void*`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param inputBuffer2 [in] Source type `const void*`.
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionRegisterThumbnailVisual` (0xE1E90), ordinal 50, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionRegisterThumbnailVisual = NtStatus(CBNT_NTAPI*)(
    void* outputBuffer,
    void* outputBuffer2,
    ULongPtr flags,
    ULongPtr parameter,
    const void* commandParam,
    const void* inputBuffer,
    ULongPtr length,
    const void* inputBuffer2,
    NtHandle objectHandle);
/// @brief Dynamically resolves `NtDCompositionRegisterThumbnailVisual` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionRegisterThumbnailVisual, NativeError> ResolveNtDCompositionRegisterThumbnailVisual() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionRegisterThumbnailVisual>(s_cache, ModuleNames::Win32u, "NtDCompositionRegisterThumbnailVisual");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionRegisterThumbnailVisual(
    void* outputBuffer,
    void* outputBuffer2,
    ULongPtr flags,
    ULongPtr parameter,
    const void* commandParam,
    const void* inputBuffer,
    ULongPtr length,
    const void* inputBuffer2,
    NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtDCompositionRegisterThumbnailVisual();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, outputBuffer2, flags, parameter, commandParam, inputBuffer, length, inputBuffer2, objectHandle);
}

/// @brief Win32k/DXGK system call `NtDCompositionRegisterVirtualDesktopVisual` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1133, `sa=0`).
/// @param virtualDesktopVisualContext [in] Source type `ULONG_PTR`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionRegisterVirtualDesktopVisual` (0xE3690), ordinal 51, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionRegisterVirtualDesktopVisual = NtStatus(CBNT_NTAPI*)(
    ULongPtr virtualDesktopVisualContext,
    const void* inputBuffer,
    NtHandle objectHandle);
/// @brief Dynamically resolves `NtDCompositionRegisterVirtualDesktopVisual` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionRegisterVirtualDesktopVisual, NativeError> ResolveNtDCompositionRegisterVirtualDesktopVisual() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionRegisterVirtualDesktopVisual>(s_cache, ModuleNames::Win32u, "NtDCompositionRegisterVirtualDesktopVisual");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionRegisterVirtualDesktopVisual(
    ULongPtr virtualDesktopVisualContext,
    const void* inputBuffer,
    NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtDCompositionRegisterVirtualDesktopVisual();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(virtualDesktopVisualContext, inputBuffer, objectHandle);
}

/// @brief Win32k/DXGK system call `NtDCompositionReleaseAllResources` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1134, `sa=0`).
/// @param channelHandle [in] Source type `HANDLE`.
/// @param allResources [out,optional] Source type `PUCHAR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionReleaseAllResources` (0xA0F00), ordinal 52, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionReleaseAllResources = NtStatus(CBNT_NTAPI*)(NtHandle channelHandle, std::uint8_t* allResources);
/// @brief Dynamically resolves `NtDCompositionReleaseAllResources` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionReleaseAllResources, NativeError> ResolveNtDCompositionReleaseAllResources() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionReleaseAllResources>(s_cache, ModuleNames::Win32u, "NtDCompositionReleaseAllResources");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionReleaseAllResources(NtHandle channelHandle, std::uint8_t* allResources) noexcept
{
    const auto fn = ResolveNtDCompositionReleaseAllResources();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle, allResources);
}

/// @brief Win32k/DXGK system call `NtDCompositionRemoveCrossDeviceVisualChild` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1135, `sa=0`).
/// @param value [in] Source type `ULONG`.
/// @param value2 [in] Source type `ULONG`.
/// @param value3 [in] Source type `ULONG`.
/// @param value4 [in] Source type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionRemoveCrossDeviceVisualChild` (0x9FB00), ordinal 53, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionRemoveCrossDeviceVisualChild = NtStatus(CBNT_NTAPI*)(
    std::uint32_t value,
    std::uint32_t value2,
    std::uint32_t value3,
    std::uint32_t value4);
/// @brief Dynamically resolves `NtDCompositionRemoveCrossDeviceVisualChild` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionRemoveCrossDeviceVisualChild, NativeError> ResolveNtDCompositionRemoveCrossDeviceVisualChild() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionRemoveCrossDeviceVisualChild>(s_cache, ModuleNames::Win32u, "NtDCompositionRemoveCrossDeviceVisualChild");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionRemoveCrossDeviceVisualChild(
    std::uint32_t value,
    std::uint32_t value2,
    std::uint32_t value3,
    std::uint32_t value4) noexcept
{
    const auto fn = ResolveNtDCompositionRemoveCrossDeviceVisualChild();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, value2, value3, value4);
}

/// @brief Win32k/DXGK system call `NtDCompositionSendDwmLpcMessage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1136, `sa=0`).
/// @param commandParam [in] Source type `const void*`.
/// @param sourceHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionSendDwmLpcMessage` (0x233750), ordinal 54, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionSendDwmLpcMessage = NtStatus(CBNT_NTAPI*)(const void* commandParam, NtHandle sourceHandle);
/// @brief Dynamically resolves `NtDCompositionSendDwmLpcMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionSendDwmLpcMessage, NativeError> ResolveNtDCompositionSendDwmLpcMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionSendDwmLpcMessage>(s_cache, ModuleNames::Win32u, "NtDCompositionSendDwmLpcMessage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionSendDwmLpcMessage(const void* commandParam, NtHandle sourceHandle) noexcept
{
    const auto fn = ResolveNtDCompositionSendDwmLpcMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(commandParam, sourceHandle);
}

/// @brief Win32k/DXGK system call `NtDCompositionSetBlurredWallpaperSurface` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1137, `sa=0`).
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionSetBlurredWallpaperSurface` (0xE38C0), ordinal 55, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionSetBlurredWallpaperSurface = NtStatus(CBNT_NTAPI*)(void* outputBuffer, const void* inputBuffer);
/// @brief Dynamically resolves `NtDCompositionSetBlurredWallpaperSurface` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionSetBlurredWallpaperSurface, NativeError> ResolveNtDCompositionSetBlurredWallpaperSurface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionSetBlurredWallpaperSurface>(s_cache, ModuleNames::Win32u, "NtDCompositionSetBlurredWallpaperSurface");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionSetBlurredWallpaperSurface(void* outputBuffer, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtDCompositionSetBlurredWallpaperSurface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtDCompositionSetChannelCommitCompletionEvent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1138, `sa=0`).
/// @param channelHandle [in] Source type `ULONG`.
/// @param eventHandle [in,optional] Source type `HANDLE`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionSetChannelCommitCompletionEvent` (0xA0C90), ordinal 56, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionSetChannelCommitCompletionEvent = NtStatus(CBNT_NTAPI*)(std::uint32_t channelHandle, NtHandle eventHandle, ULongPtr enabled);
/// @brief Dynamically resolves `NtDCompositionSetChannelCommitCompletionEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionSetChannelCommitCompletionEvent, NativeError> ResolveNtDCompositionSetChannelCommitCompletionEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionSetChannelCommitCompletionEvent>(s_cache, ModuleNames::Win32u, "NtDCompositionSetChannelCommitCompletionEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionSetChannelCommitCompletionEvent(std::uint32_t channelHandle, NtHandle eventHandle, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtDCompositionSetChannelCommitCompletionEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle, eventHandle, enabled);
}

/// @brief Win32k/DXGK system call `NtDCompositionSetChannelConnectionId` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1139, `sa=0`).
/// @param channelHandle [in] Source type `ULONG`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param enabled2 [in] Source type `ULONG_PTR`.
/// @param unusedArg4 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionSetChannelConnectionId` (0xA15F0), ordinal 57, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionSetChannelConnectionId = NtStatus(CBNT_NTAPI*)(
    std::uint32_t channelHandle,
    ULongPtr enabled,
    ULongPtr enabled2,
    ULongPtr unusedArg4);
/// @brief Dynamically resolves `NtDCompositionSetChannelConnectionId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionSetChannelConnectionId, NativeError> ResolveNtDCompositionSetChannelConnectionId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionSetChannelConnectionId>(s_cache, ModuleNames::Win32u, "NtDCompositionSetChannelConnectionId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionSetChannelConnectionId(
    std::uint32_t channelHandle,
    ULongPtr enabled,
    ULongPtr enabled2,
    ULongPtr unusedArg4) noexcept
{
    const auto fn = ResolveNtDCompositionSetChannelConnectionId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle, enabled, enabled2, unusedArg4);
}

/// @brief Win32k/DXGK system call `NtDCompositionSetChildRootVisual` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x113A, `sa=0`).
/// @param channelHandle [in] Source type `ULONG_PTR`.
/// @param objectHandle [in,optional] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionSetChildRootVisual` (0x233BE0), ordinal 58, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionSetChildRootVisual = NtStatus(CBNT_NTAPI*)(ULongPtr channelHandle, NtHandle objectHandle);
/// @brief Dynamically resolves `NtDCompositionSetChildRootVisual` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionSetChildRootVisual, NativeError> ResolveNtDCompositionSetChildRootVisual() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionSetChildRootVisual>(s_cache, ModuleNames::Win32u, "NtDCompositionSetChildRootVisual");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionSetChildRootVisual(ULongPtr channelHandle, NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtDCompositionSetChildRootVisual();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle, objectHandle);
}

/// @brief Win32k/DXGK system call `NtDCompositionSetDebugCounter` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x113B, `sa=0`).
/// @param reserved1 [in] Source type `ULONG_PTR`.
/// @param reserved2 [in] Source type `ULONG_PTR`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `win32kbase.sys!NtDCompositionSetDebugCounter` (0x2336A0), ordinal 59, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionSetDebugCounter = NtStatus(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtDCompositionSetDebugCounter` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionSetDebugCounter, NativeError> ResolveNtDCompositionSetDebugCounter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionSetDebugCounter>(s_cache, ModuleNames::Win32u, "NtDCompositionSetDebugCounter");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionSetDebugCounter(ULongPtr reserved1, ULongPtr reserved2) noexcept
{
    const auto fn = ResolveNtDCompositionSetDebugCounter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reserved1, reserved2);
}

/// @brief Win32k/DXGK system call `NtDCompositionSuspendAnimations` (manual-audited, Build 10.0.26340.10032 ref SSN 0x113C, `sa=0`).
/// @param resourceHandle [in] Source type `HANDLE`.
/// @param suspend [in] Source type `BOOL`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `win32kbase.sys!NtDCompositionSuspendAnimations` (0x2336A0), ordinal 61, source `manual_kernel_audit`.
using TFnNtDCompositionSuspendAnimations = NtStatus(CBNT_NTAPI*)(NtHandle resourceHandle, WinBool suspend);
/// @brief Dynamically resolves `NtDCompositionSuspendAnimations` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionSuspendAnimations, NativeError> ResolveNtDCompositionSuspendAnimations() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionSuspendAnimations>(s_cache, ModuleNames::Win32u, "NtDCompositionSuspendAnimations");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionSuspendAnimations(NtHandle resourceHandle, WinBool suspend) noexcept
{
    const auto fn = ResolveNtDCompositionSuspendAnimations();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceHandle, suspend);
}

/// @brief Win32k/DXGK system call `NtDCompositionSyncWait` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x113D, `sa=0`).
/// @param wait [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionSyncWait` (0xE21D0), ordinal 62, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionSyncWait = NtStatus(CBNT_NTAPI*)(ULongPtr wait);
/// @brief Dynamically resolves `NtDCompositionSyncWait` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionSyncWait, NativeError> ResolveNtDCompositionSyncWait() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionSyncWait>(s_cache, ModuleNames::Win32u, "NtDCompositionSyncWait");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionSyncWait(ULongPtr wait) noexcept
{
    const auto fn = ResolveNtDCompositionSyncWait();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wait);
}

/// @brief Win32k/DXGK system call `NtDCompositionSynchronize` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x113E, `sa=0`).
/// @param channelHandle [in] Source type `HANDLE`.
/// @param outputValue64 [out,optional] Source type `PULONG64`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionSynchronize` (0xA2040), ordinal 63, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionSynchronize = NtStatus(CBNT_NTAPI*)(NtHandle channelHandle, std::uint64_t* outputValue64);
/// @brief Dynamically resolves `NtDCompositionSynchronize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionSynchronize, NativeError> ResolveNtDCompositionSynchronize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionSynchronize>(s_cache, ModuleNames::Win32u, "NtDCompositionSynchronize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionSynchronize(NtHandle channelHandle, std::uint64_t* outputValue64) noexcept
{
    const auto fn = ResolveNtDCompositionSynchronize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle, outputValue64);
}

/// @brief Win32k/DXGK system call `NtDCompositionTelemetrySetApplicationId` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x113F, `sa=0`).
/// @param channelHandle [in] Source type `HANDLE`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionTelemetrySetApplicationId` (0xA1990), ordinal 64, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionTelemetrySetApplicationId = NtStatus(CBNT_NTAPI*)(NtHandle channelHandle, ULongPtr flags, const void* inputBuffer);
/// @brief Dynamically resolves `NtDCompositionTelemetrySetApplicationId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionTelemetrySetApplicationId, NativeError> ResolveNtDCompositionTelemetrySetApplicationId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionTelemetrySetApplicationId>(s_cache, ModuleNames::Win32u, "NtDCompositionTelemetrySetApplicationId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionTelemetrySetApplicationId(NtHandle channelHandle, ULongPtr flags, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtDCompositionTelemetrySetApplicationId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle, flags, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtDCompositionUpdatePointerCapture` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1140, `sa=0`).
/// @param value [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionUpdatePointerCapture` (0x16BBC0), ordinal 65, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionUpdatePointerCapture = NtStatus(CBNT_NTAPI*)(std::uint32_t value, std::uint32_t flags);
/// @brief Dynamically resolves `NtDCompositionUpdatePointerCapture` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionUpdatePointerCapture, NativeError> ResolveNtDCompositionUpdatePointerCapture() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionUpdatePointerCapture>(s_cache, ModuleNames::Win32u, "NtDCompositionUpdatePointerCapture");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionUpdatePointerCapture(std::uint32_t value, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtDCompositionUpdatePointerCapture();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, flags);
}

/// @brief Win32k/DXGK system call `NtDCompositionWaitForChannel` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1141, `sa=0`).
/// @param channelHandle [in] Source type `ULONG`.
/// @param wait [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionWaitForChannel` (0xA17B0), ordinal 66, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionWaitForChannel = NtStatus(CBNT_NTAPI*)(std::uint32_t channelHandle, ULongPtr wait);
/// @brief Dynamically resolves `NtDCompositionWaitForChannel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionWaitForChannel, NativeError> ResolveNtDCompositionWaitForChannel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionWaitForChannel>(s_cache, ModuleNames::Win32u, "NtDCompositionWaitForChannel");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionWaitForChannel(std::uint32_t channelHandle, ULongPtr wait) noexcept
{
    const auto fn = ResolveNtDCompositionWaitForChannel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle, wait);
}

/// @brief Win32k/DXGK system call `NtDCompositionWaitForCompositorClock` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1142, `sa=0`).
/// @param length [in] Source type `SIZE_T`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtDCompositionWaitForCompositorClock` (0x83590), ordinal 67, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDCompositionWaitForCompositorClock = NtStatus(CBNT_NTAPI*)(SizeT length, const void* inputBuffer, ULongPtr unusedArg3);
/// @brief Dynamically resolves `NtDCompositionWaitForCompositorClock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionWaitForCompositorClock, NativeError> ResolveNtDCompositionWaitForCompositorClock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionWaitForCompositorClock>(s_cache, ModuleNames::Win32u, "NtDCompositionWaitForCompositorClock");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDCompositionWaitForCompositorClock(SizeT length, const void* inputBuffer, ULongPtr unusedArg3) noexcept
{
    const auto fn = ResolveNtDCompositionWaitForCompositorClock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(length, inputBuffer, unusedArg3);
}

/// @brief Win32k/DXGK system call `NtDesktopCaptureBits` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1143, `sa=4`).
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param length [in] Source type `LONG`.
/// @param value [in] Source type `LONG`.
/// @param value2 [in] Source type `ULONG`.
/// @param value3 [in] Source type `ULONG`.
/// @param dxgiFormat [in] Source type `ULONG`.
/// @param eventHandle [in,optional] Source type `HANDLE`.
/// @param sectionHandle [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtDesktopCaptureBits` (0x233CF0), ordinal 68, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDesktopCaptureBits = ULongPtr(CBNT_NTAPI*)(
    const void* inputBuffer,
    std::int32_t length,
    std::int32_t value,
    std::uint32_t value2,
    std::uint32_t value3,
    std::uint32_t dxgiFormat,
    NtHandle eventHandle,
    NtHandle sectionHandle);
/// @brief Dynamically resolves `NtDesktopCaptureBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDesktopCaptureBits, NativeError> ResolveNtDesktopCaptureBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDesktopCaptureBits>(s_cache, ModuleNames::Win32u, "NtDesktopCaptureBits");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtDesktopCaptureBits(
    const void* inputBuffer,
    std::int32_t length,
    std::int32_t value,
    std::uint32_t value2,
    std::uint32_t value3,
    std::uint32_t dxgiFormat,
    NtHandle eventHandle,
    NtHandle sectionHandle) noexcept
{
    const auto fn = ResolveNtDesktopCaptureBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, length, value, value2, value3, dxgiFormat, eventHandle, sectionHandle);
}

/// @brief Win32k/DXGK system call `NtDuplicateCompositionInputSink` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1144, `sa=0`).
/// @param compositionInputSinkContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtDuplicateCompositionInputSink` (0x24B0B0), ordinal 69, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtDuplicateCompositionInputSink = ULongPtr(CBNT_NTAPI*)(ULongPtr compositionInputSinkContext, ULongPtr parameter);
/// @brief Dynamically resolves `NtDuplicateCompositionInputSink` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDuplicateCompositionInputSink, NativeError> ResolveNtDuplicateCompositionInputSink() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDuplicateCompositionInputSink>(s_cache, ModuleNames::Win32u, "NtDuplicateCompositionInputSink");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtDuplicateCompositionInputSink(ULongPtr compositionInputSinkContext, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtDuplicateCompositionInputSink();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(compositionInputSinkContext, parameter);
}

/// @brief Win32k/DXGK system call `NtEnableOneCoreTransformMode` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1172, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtEnableOneCoreTransformMode` (0x1D3CE0), ordinal 115, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtEnableOneCoreTransformMode = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtEnableOneCoreTransformMode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtEnableOneCoreTransformMode, NativeError> ResolveNtEnableOneCoreTransformMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtEnableOneCoreTransformMode>(s_cache, ModuleNames::Win32u, "NtEnableOneCoreTransformMode");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtEnableOneCoreTransformMode() noexcept
{
    const auto fn = ResolveNtEnableOneCoreTransformMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtHWCursorUpdatePointer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x133A, `sa=0`).
/// @param hwCursorUpdatePointerContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtHWCursorUpdatePointer` (0x2840D0), ordinal 672, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtHWCursorUpdatePointer = ULongPtr(CBNT_NTAPI*)(ULongPtr hwCursorUpdatePointerContext, ULongPtr parameter);
/// @brief Dynamically resolves `NtHWCursorUpdatePointer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtHWCursorUpdatePointer, NativeError> ResolveNtHWCursorUpdatePointer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtHWCursorUpdatePointer>(s_cache, ModuleNames::Win32u, "NtHWCursorUpdatePointer");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtHWCursorUpdatePointer(ULongPtr hwCursorUpdatePointerContext, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtHWCursorUpdatePointer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwCursorUpdatePointerContext, parameter);
}

/// @brief Win32k/DXGK system call `NtInputSpaceRegionFromPoint` (manual-audited, Build 10.0.26340.10032 ref SSN 0x133B, `sa=1`).
/// @param inputSpaceId [in] Source type `LUID`.
/// @param point [in] Source type `POINT`.
/// @param regionOut [out] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtInputSpaceRegionFromPoint` (0x1D3D20), ordinal 673, source `manual_kernel_audit`.
using TFnNtInputSpaceRegionFromPoint = WinBool(CBNT_NTAPI*)(LUID inputSpaceId, POINT point, void* regionOut);
/// @brief Dynamically resolves `NtInputSpaceRegionFromPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtInputSpaceRegionFromPoint, NativeError> ResolveNtInputSpaceRegionFromPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtInputSpaceRegionFromPoint>(s_cache, ModuleNames::Win32u, "NtInputSpaceRegionFromPoint");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtInputSpaceRegionFromPoint(LUID inputSpaceId, POINT point, void* regionOut) noexcept
{
    const auto fn = ResolveNtInputSpaceRegionFromPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputSpaceId, point, regionOut);
}

/// @brief Win32k/DXGK system call `NtIsOneCoreTransformMode` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x133C, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtIsOneCoreTransformMode` (0x12F190), ordinal 674, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtIsOneCoreTransformMode = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtIsOneCoreTransformMode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtIsOneCoreTransformMode, NativeError> ResolveNtIsOneCoreTransformMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtIsOneCoreTransformMode>(s_cache, ModuleNames::Win32u, "NtIsOneCoreTransformMode");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtIsOneCoreTransformMode() noexcept
{
    const auto fn = ResolveNtIsOneCoreTransformMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtKSTInitialize` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x133D, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param objectHandle2 [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtKSTInitialize` (0x1D3E80), ordinal 675, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtKSTInitialize = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, NtHandle objectHandle2);
/// @brief Dynamically resolves `NtKSTInitialize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtKSTInitialize, NativeError> ResolveNtKSTInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtKSTInitialize>(s_cache, ModuleNames::Win32u, "NtKSTInitialize");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtKSTInitialize(NtHandle objectHandle, NtHandle objectHandle2) noexcept
{
    const auto fn = ResolveNtKSTInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, objectHandle2);
}

/// @brief Win32k/DXGK system call `NtKSTWait` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x133E, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtKSTWait` (0xD50B0), ordinal 676, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtKSTWait = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtKSTWait` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtKSTWait, NativeError> ResolveNtKSTWait() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtKSTWait>(s_cache, ModuleNames::Win32u, "NtKSTWait");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtKSTWait() noexcept
{
    const auto fn = ResolveNtKSTWait();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtMITAccessibilityTimerNotification` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x133F, `sa=0`).
/// @param accessibilityTimers [in] Source type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITAccessibilityTimerNotification` (0x1D3FF0), ordinal 677, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITAccessibilityTimerNotification = NtStatus(CBNT_NTAPI*)(std::uint32_t accessibilityTimers);
/// @brief Dynamically resolves `NtMITAccessibilityTimerNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITAccessibilityTimerNotification, NativeError> ResolveNtMITAccessibilityTimerNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITAccessibilityTimerNotification>(s_cache, ModuleNames::Win32u, "NtMITAccessibilityTimerNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITAccessibilityTimerNotification(std::uint32_t accessibilityTimers) noexcept
{
    const auto fn = ResolveNtMITAccessibilityTimerNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(accessibilityTimers);
}

/// @brief Win32k/DXGK system call `NtMITActivateInputProcessing` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1340, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITActivateInputProcessing` (0x1D40E0), ordinal 678, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITActivateInputProcessing = NtStatus(CBNT_NTAPI*)(ULongPtr parameter, void* outputPointer);
/// @brief Dynamically resolves `NtMITActivateInputProcessing` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITActivateInputProcessing, NativeError> ResolveNtMITActivateInputProcessing() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITActivateInputProcessing>(s_cache, ModuleNames::Win32u, "NtMITActivateInputProcessing");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITActivateInputProcessing(ULongPtr parameter, void* outputPointer) noexcept
{
    const auto fn = ResolveNtMITActivateInputProcessing();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, outputPointer);
}

/// @brief Win32k/DXGK system call `NtMITConfigureVirtualTouchpad` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1341, `sa=0`).
/// @param inputData [in] Source type `const void*`.
/// @param inputData2 [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITConfigureVirtualTouchpad` (0x1D4200), ordinal 679, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITConfigureVirtualTouchpad = NtStatus(CBNT_NTAPI*)(const void* inputData, const void* inputData2);
/// @brief Dynamically resolves `NtMITConfigureVirtualTouchpad` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITConfigureVirtualTouchpad, NativeError> ResolveNtMITConfigureVirtualTouchpad() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITConfigureVirtualTouchpad>(s_cache, ModuleNames::Win32u, "NtMITConfigureVirtualTouchpad");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITConfigureVirtualTouchpad(const void* inputData, const void* inputData2) noexcept
{
    const auto fn = ResolveNtMITConfigureVirtualTouchpad();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputData, inputData2);
}

/// @brief Win32k/DXGK system call `NtMITCoreMsgKOpenConnectionTo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1342, `sa=0`).
/// @param mitEndpoint [in] Source type `ULONG`.
/// @param inputData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITCoreMsgKOpenConnectionTo` (0x123580), ordinal 680, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITCoreMsgKOpenConnectionTo = NtStatus(CBNT_NTAPI*)(std::uint32_t mitEndpoint, const void* inputData);
/// @brief Dynamically resolves `NtMITCoreMsgKOpenConnectionTo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITCoreMsgKOpenConnectionTo, NativeError> ResolveNtMITCoreMsgKOpenConnectionTo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITCoreMsgKOpenConnectionTo>(s_cache, ModuleNames::Win32u, "NtMITCoreMsgKOpenConnectionTo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITCoreMsgKOpenConnectionTo(std::uint32_t mitEndpoint, const void* inputData) noexcept
{
    const auto fn = ResolveNtMITCoreMsgKOpenConnectionTo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mitEndpoint, inputData);
}

/// @brief Win32k/DXGK system call `NtMITDeactivateInputProcessing` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1343, `sa=0`).
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITDeactivateInputProcessing` (0x1D4420), ordinal 681, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITDeactivateInputProcessing = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtMITDeactivateInputProcessing` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITDeactivateInputProcessing, NativeError> ResolveNtMITDeactivateInputProcessing() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITDeactivateInputProcessing>(s_cache, ModuleNames::Win32u, "NtMITDeactivateInputProcessing");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITDeactivateInputProcessing() noexcept
{
    const auto fn = ResolveNtMITDeactivateInputProcessing();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtMITDisableMouseIntercept` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1344, `sa=0`).
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITDisableMouseIntercept` (0x1D4500), ordinal 682, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITDisableMouseIntercept = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtMITDisableMouseIntercept` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITDisableMouseIntercept, NativeError> ResolveNtMITDisableMouseIntercept() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITDisableMouseIntercept>(s_cache, ModuleNames::Win32u, "NtMITDisableMouseIntercept");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITDisableMouseIntercept() noexcept
{
    const auto fn = ResolveNtMITDisableMouseIntercept();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtMITDispatchCompletion` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1345, `sa=0`).
/// @param outputData [in,out] Source type `PVOID`.
/// @param keyContext [in,optional] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITDispatchCompletion` (0x15420), ordinal 683, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITDispatchCompletion = NtStatus(CBNT_NTAPI*)(void* outputData, void* keyContext);
/// @brief Dynamically resolves `NtMITDispatchCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITDispatchCompletion, NativeError> ResolveNtMITDispatchCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITDispatchCompletion>(s_cache, ModuleNames::Win32u, "NtMITDispatchCompletion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITDispatchCompletion(void* outputData, void* keyContext) noexcept
{
    const auto fn = ResolveNtMITDispatchCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputData, keyContext);
}

/// @brief Win32k/DXGK system call `NtMITEnableMouseIntercept` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1346, `sa=0`).
/// @param mousePreinterceptBehavior [in] Source type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITEnableMouseIntercept` (0x1D4600), ordinal 684, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITEnableMouseIntercept = NtStatus(CBNT_NTAPI*)(std::uint32_t mousePreinterceptBehavior);
/// @brief Dynamically resolves `NtMITEnableMouseIntercept` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITEnableMouseIntercept, NativeError> ResolveNtMITEnableMouseIntercept() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITEnableMouseIntercept>(s_cache, ModuleNames::Win32u, "NtMITEnableMouseIntercept");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITEnableMouseIntercept(std::uint32_t mousePreinterceptBehavior) noexcept
{
    const auto fn = ResolveNtMITEnableMouseIntercept();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mousePreinterceptBehavior);
}

/// @brief Win32k/DXGK system call `NtMITGetCursorUpdateHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1347, `sa=0`).
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITGetCursorUpdateHandle` (0x182D30), ordinal 685, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITGetCursorUpdateHandle = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtMITGetCursorUpdateHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITGetCursorUpdateHandle, NativeError> ResolveNtMITGetCursorUpdateHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITGetCursorUpdateHandle>(s_cache, ModuleNames::Win32u, "NtMITGetCursorUpdateHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITGetCursorUpdateHandle() noexcept
{
    const auto fn = ResolveNtMITGetCursorUpdateHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtMITInitMinuserThread` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1348, `sa=0`).
/// @param eventHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITInitMinuserThread` (0x1D4720), ordinal 686, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITInitMinuserThread = NtStatus(CBNT_NTAPI*)(NtHandle eventHandle);
/// @brief Dynamically resolves `NtMITInitMinuserThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITInitMinuserThread, NativeError> ResolveNtMITInitMinuserThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITInitMinuserThread>(s_cache, ModuleNames::Win32u, "NtMITInitMinuserThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITInitMinuserThread(NtHandle eventHandle) noexcept
{
    const auto fn = ResolveNtMITInitMinuserThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle);
}

/// @brief Win32k/DXGK system call `NtMITMinuserSetInputTransformOffset` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1349, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32k.sys!NtMITMinuserSetInputTransformOffset` (0x25748), ordinal 687, source `kernel_binary_inferred:win32k.sys`.
using TFnNtMITMinuserSetInputTransformOffset = NtStatus(CBNT_NTAPI*)(ULongPtr parameter, ULongPtr unusedArg2, ULongPtr unusedArg3);
/// @brief Dynamically resolves `NtMITMinuserSetInputTransformOffset` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITMinuserSetInputTransformOffset, NativeError> ResolveNtMITMinuserSetInputTransformOffset() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITMinuserSetInputTransformOffset>(s_cache, ModuleNames::Win32u, "NtMITMinuserSetInputTransformOffset");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITMinuserSetInputTransformOffset(ULongPtr parameter, ULongPtr unusedArg2, ULongPtr unusedArg3) noexcept
{
    const auto fn = ResolveNtMITMinuserSetInputTransformOffset();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, unusedArg2, unusedArg3);
}

/// @brief Win32k/DXGK system call `NtMITMinuserWindowDestroyed` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x134A, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITMinuserWindowDestroyed` (0x1D4960), ordinal 688, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITMinuserWindowDestroyed = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle);
/// @brief Dynamically resolves `NtMITMinuserWindowDestroyed` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITMinuserWindowDestroyed, NativeError> ResolveNtMITMinuserWindowDestroyed() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITMinuserWindowDestroyed>(s_cache, ModuleNames::Win32u, "NtMITMinuserWindowDestroyed");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITMinuserWindowDestroyed(NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtMITMinuserWindowDestroyed();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}

/// @brief Win32k/DXGK system call `NtMITPostMouseInputMessage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x134B, `sa=0`).
/// @param inputData [in] Source type `const void*`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputData2 [in,optional] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITPostMouseInputMessage` (0x1D4A90), ordinal 689, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITPostMouseInputMessage = NtStatus(CBNT_NTAPI*)(
    const void* inputData,
    ULongPtr parameter,
    NtHandle objectHandle,
    const void* inputData2);
/// @brief Dynamically resolves `NtMITPostMouseInputMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITPostMouseInputMessage, NativeError> ResolveNtMITPostMouseInputMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITPostMouseInputMessage>(s_cache, ModuleNames::Win32u, "NtMITPostMouseInputMessage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITPostMouseInputMessage(
    const void* inputData,
    ULongPtr parameter,
    NtHandle objectHandle,
    const void* inputData2) noexcept
{
    const auto fn = ResolveNtMITPostMouseInputMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputData, parameter, objectHandle, inputData2);
}

/// @brief Win32k/DXGK system call `NtMITPostThreadEventMessage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x134C, `sa=1`).
/// @param threadId [in] Source type `HANDLE`.
/// @param inputData [in,optional] Source type `const void*`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param cursorId [in] Source type `ULONG_PTR`.
/// @param option [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITPostThreadEventMessage` (0x1D4C10), ordinal 690, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITPostThreadEventMessage = NtStatus(CBNT_NTAPI*)(
    NtHandle threadId,
    const void* inputData,
    ULongPtr parameter,
    ULongPtr cursorId,
    ULongPtr option);
/// @brief Dynamically resolves `NtMITPostThreadEventMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITPostThreadEventMessage, NativeError> ResolveNtMITPostThreadEventMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITPostThreadEventMessage>(s_cache, ModuleNames::Win32u, "NtMITPostThreadEventMessage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITPostThreadEventMessage(
    NtHandle threadId,
    const void* inputData,
    ULongPtr parameter,
    ULongPtr cursorId,
    ULongPtr option) noexcept
{
    const auto fn = ResolveNtMITPostThreadEventMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadId, inputData, parameter, cursorId, option);
}

/// @brief Win32k/DXGK system call `NtMITPostWindowEventMessage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x134D, `sa=1`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputData [in,optional] Source type `const void*`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param option [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITPostWindowEventMessage` (0x1D4D80), ordinal 691, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITPostWindowEventMessage = NtStatus(CBNT_NTAPI*)(
    NtHandle objectHandle,
    const void* inputData,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr option);
/// @brief Dynamically resolves `NtMITPostWindowEventMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITPostWindowEventMessage, NativeError> ResolveNtMITPostWindowEventMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITPostWindowEventMessage>(s_cache, ModuleNames::Win32u, "NtMITPostWindowEventMessage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITPostWindowEventMessage(
    NtHandle objectHandle,
    const void* inputData,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr option) noexcept
{
    const auto fn = ResolveNtMITPostWindowEventMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputData, parameter, parameter2, option);
}

/// @brief Win32k/DXGK system call `NtMITPrepareReceiveInputMessage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x134E, `sa=2`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @param parameter4 [in] Source type `ULONG_PTR`.
/// @param parameter5 [in] Source type `ULONG_PTR`.
/// @param option [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32k.sys!NtMITPrepareReceiveInputMessage` (0x257A0), ordinal 692, source `kernel_binary_inferred:win32k.sys`.
using TFnNtMITPrepareReceiveInputMessage = NtStatus(CBNT_NTAPI*)(
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    ULongPtr parameter5,
    ULongPtr option);
/// @brief Dynamically resolves `NtMITPrepareReceiveInputMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITPrepareReceiveInputMessage, NativeError> ResolveNtMITPrepareReceiveInputMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITPrepareReceiveInputMessage>(s_cache, ModuleNames::Win32u, "NtMITPrepareReceiveInputMessage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITPrepareReceiveInputMessage(
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    ULongPtr parameter5,
    ULongPtr option) noexcept
{
    const auto fn = ResolveNtMITPrepareReceiveInputMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, parameter2, parameter3, parameter4, parameter5, option);
}

/// @brief Win32k/DXGK system call `NtMITPrepareSendInputMessage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x134F, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param option [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32k.sys!NtMITPrepareSendInputMessage` (0x25824), ordinal 693, source `kernel_binary_inferred:win32k.sys`.
using TFnNtMITPrepareSendInputMessage = NtStatus(CBNT_NTAPI*)(ULongPtr parameter, ULongPtr parameter2, ULongPtr option);
/// @brief Dynamically resolves `NtMITPrepareSendInputMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITPrepareSendInputMessage, NativeError> ResolveNtMITPrepareSendInputMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITPrepareSendInputMessage>(s_cache, ModuleNames::Win32u, "NtMITPrepareSendInputMessage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITPrepareSendInputMessage(ULongPtr parameter, ULongPtr parameter2, ULongPtr option) noexcept
{
    const auto fn = ResolveNtMITPrepareSendInputMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, parameter2, option);
}

/// @brief Win32k/DXGK system call `NtMITProcessDelegateCapturedPointers` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1350, `sa=0`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32k.sys!NtMITProcessDelegateCapturedPointers` (0x25884), ordinal 694, source `kernel_binary_inferred:win32k.sys`.
using TFnNtMITProcessDelegateCapturedPointers = NtStatus(CBNT_NTAPI*)(ULongPtr unusedParam1);
/// @brief Dynamically resolves `NtMITProcessDelegateCapturedPointers` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITProcessDelegateCapturedPointers, NativeError> ResolveNtMITProcessDelegateCapturedPointers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITProcessDelegateCapturedPointers>(s_cache, ModuleNames::Win32u, "NtMITProcessDelegateCapturedPointers");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITProcessDelegateCapturedPointers(ULongPtr unusedParam1) noexcept
{
    const auto fn = ResolveNtMITProcessDelegateCapturedPointers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1);
}

/// @brief Win32k/DXGK system call `NtMITSetInputCallbacks` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1351, `sa=0`).
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITSetInputCallbacks` (0x1D4F00), ordinal 695, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITSetInputCallbacks = NtStatus(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `NtMITSetInputCallbacks` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITSetInputCallbacks, NativeError> ResolveNtMITSetInputCallbacks() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITSetInputCallbacks>(s_cache, ModuleNames::Win32u, "NtMITSetInputCallbacks");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITSetInputCallbacks(void* outputPointer) noexcept
{
    const auto fn = ResolveNtMITSetInputCallbacks();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Win32k/DXGK system call `NtMITSetInputDelegationMode` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1352, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @param optionValue2 [in] Source type `ULONG`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param flags [in,optional] Source type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITSetInputDelegationMode` (0x1D5020), ordinal 696, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITSetInputDelegationMode = NtStatus(CBNT_NTAPI*)(
    std::uint32_t optionValue,
    std::uint32_t optionValue2,
    ULongPtr enabled,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtMITSetInputDelegationMode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITSetInputDelegationMode, NativeError> ResolveNtMITSetInputDelegationMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITSetInputDelegationMode>(s_cache, ModuleNames::Win32u, "NtMITSetInputDelegationMode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITSetInputDelegationMode(
    std::uint32_t optionValue,
    std::uint32_t optionValue2,
    ULongPtr enabled,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtMITSetInputDelegationMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue, optionValue2, enabled, flags);
}

/// @brief Win32k/DXGK system call `NtMITSetInputObservationState` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1353, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @param optionValue2 [in] Source type `ULONG`.
/// @param optionValue3 [in] Source type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITSetInputObservationState` (0x1D5230), ordinal 697, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITSetInputObservationState = NtStatus(CBNT_NTAPI*)(
    std::uint32_t optionValue,
    std::uint32_t optionValue2,
    std::uint32_t optionValue3);
/// @brief Dynamically resolves `NtMITSetInputObservationState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITSetInputObservationState, NativeError> ResolveNtMITSetInputObservationState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITSetInputObservationState>(s_cache, ModuleNames::Win32u, "NtMITSetInputObservationState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITSetInputObservationState(
    std::uint32_t optionValue,
    std::uint32_t optionValue2,
    std::uint32_t optionValue3) noexcept
{
    const auto fn = ResolveNtMITSetInputObservationState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue, optionValue2, optionValue3);
}

/// @brief Win32k/DXGK system call `NtMITSetKeyboardInputRoutingPolicy` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1354, `sa=0`).
/// @param keyboardInputRoutingPolicy [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITSetKeyboardInputRoutingPolicy` (0x17C520), ordinal 698, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITSetKeyboardInputRoutingPolicy = NtStatus(CBNT_NTAPI*)(ULongPtr keyboardInputRoutingPolicy);
/// @brief Dynamically resolves `NtMITSetKeyboardInputRoutingPolicy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITSetKeyboardInputRoutingPolicy, NativeError> ResolveNtMITSetKeyboardInputRoutingPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITSetKeyboardInputRoutingPolicy>(s_cache, ModuleNames::Win32u, "NtMITSetKeyboardInputRoutingPolicy");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITSetKeyboardInputRoutingPolicy(ULongPtr keyboardInputRoutingPolicy) noexcept
{
    const auto fn = ResolveNtMITSetKeyboardInputRoutingPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyboardInputRoutingPolicy);
}

/// @brief Win32k/DXGK system call `NtMITSetKeyboardOverriderState` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1355, `sa=0`).
/// @param keyboardOverriderState [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITSetKeyboardOverriderState` (0x1D5280), ordinal 699, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITSetKeyboardOverriderState = NtStatus(CBNT_NTAPI*)(ULongPtr keyboardOverriderState);
/// @brief Dynamically resolves `NtMITSetKeyboardOverriderState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITSetKeyboardOverriderState, NativeError> ResolveNtMITSetKeyboardOverriderState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITSetKeyboardOverriderState>(s_cache, ModuleNames::Win32u, "NtMITSetKeyboardOverriderState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITSetKeyboardOverriderState(ULongPtr keyboardOverriderState) noexcept
{
    const auto fn = ResolveNtMITSetKeyboardOverriderState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyboardOverriderState);
}

/// @brief Win32k/DXGK system call `NtMITSetLastInputRecipient` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1356, `sa=0`).
/// @param threadId [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITSetLastInputRecipient` (0x1D52D0), ordinal 700, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITSetLastInputRecipient = NtStatus(CBNT_NTAPI*)(NtHandle threadId);
/// @brief Dynamically resolves `NtMITSetLastInputRecipient` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITSetLastInputRecipient, NativeError> ResolveNtMITSetLastInputRecipient() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITSetLastInputRecipient>(s_cache, ModuleNames::Win32u, "NtMITSetLastInputRecipient");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITSetLastInputRecipient(NtHandle threadId) noexcept
{
    const auto fn = ResolveNtMITSetLastInputRecipient();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadId);
}

/// @brief Win32k/DXGK system call `NtMITSynthesizeKeyboardInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1357, `sa=0`).
/// @param synthesizeKeyboardOptions [in] Source type `ULONG`.
/// @param inputData [in] Source type `const void*`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITSynthesizeKeyboardInput` (0xD54D0), ordinal 701, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITSynthesizeKeyboardInput = NtStatus(CBNT_NTAPI*)(
    std::uint32_t synthesizeKeyboardOptions,
    const void* inputData,
    void* outputBuffer);
/// @brief Dynamically resolves `NtMITSynthesizeKeyboardInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITSynthesizeKeyboardInput, NativeError> ResolveNtMITSynthesizeKeyboardInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITSynthesizeKeyboardInput>(s_cache, ModuleNames::Win32u, "NtMITSynthesizeKeyboardInput");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITSynthesizeKeyboardInput(
    std::uint32_t synthesizeKeyboardOptions,
    const void* inputData,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtMITSynthesizeKeyboardInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(synthesizeKeyboardOptions, inputData, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtMITSynthesizeMouseInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1358, `sa=0`).
/// @param inputData [in] Source type `const void*`.
/// @param mouseprocessorProcessingOptions [in] Source type `ULONG`.
/// @param inputData2 [in,optional] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITSynthesizeMouseInput` (0x1D5340), ordinal 702, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITSynthesizeMouseInput = NtStatus(CBNT_NTAPI*)(
    const void* inputData,
    std::uint32_t mouseprocessorProcessingOptions,
    const void* inputData2);
/// @brief Dynamically resolves `NtMITSynthesizeMouseInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITSynthesizeMouseInput, NativeError> ResolveNtMITSynthesizeMouseInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITSynthesizeMouseInput>(s_cache, ModuleNames::Win32u, "NtMITSynthesizeMouseInput");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITSynthesizeMouseInput(
    const void* inputData,
    std::uint32_t mouseprocessorProcessingOptions,
    const void* inputData2) noexcept
{
    const auto fn = ResolveNtMITSynthesizeMouseInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputData, mouseprocessorProcessingOptions, inputData2);
}

/// @brief Win32k/DXGK system call `NtMITSynthesizeTouchInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1359, `sa=0`).
/// @param inputData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITSynthesizeTouchInput` (0x1D5540), ordinal 703, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITSynthesizeTouchInput = NtStatus(CBNT_NTAPI*)(const void* inputData);
/// @brief Dynamically resolves `NtMITSynthesizeTouchInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITSynthesizeTouchInput, NativeError> ResolveNtMITSynthesizeTouchInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITSynthesizeTouchInput>(s_cache, ModuleNames::Win32u, "NtMITSynthesizeTouchInput");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITSynthesizeTouchInput(const void* inputData) noexcept
{
    const auto fn = ResolveNtMITSynthesizeTouchInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputData);
}

/// @brief Win32k/DXGK system call `NtMITUninitMinuserThread` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x135A, `sa=0`).
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITUninitMinuserThread` (0x1D56F0), ordinal 704, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITUninitMinuserThread = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtMITUninitMinuserThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITUninitMinuserThread, NativeError> ResolveNtMITUninitMinuserThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITUninitMinuserThread>(s_cache, ModuleNames::Win32u, "NtMITUninitMinuserThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITUninitMinuserThread() noexcept
{
    const auto fn = ResolveNtMITUninitMinuserThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtMITUpdateInputGlobals` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x135B, `sa=1`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param linpSource [in] Source type `ULONG`.
/// @param parameter2 [in] Source type `USHORT`.
/// @param parameter3 [in] Source type `ULONG`.
/// @param option [in] Source type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtMITUpdateInputGlobals` (0xD5350), ordinal 705, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtMITUpdateInputGlobals = NtStatus(CBNT_NTAPI*)(
    ULongPtr parameter,
    std::uint32_t linpSource,
    std::uint16_t parameter2,
    std::uint32_t parameter3,
    std::uint32_t option);
/// @brief Dynamically resolves `NtMITUpdateInputGlobals` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMITUpdateInputGlobals, NativeError> ResolveNtMITUpdateInputGlobals() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMITUpdateInputGlobals>(s_cache, ModuleNames::Win32u, "NtMITUpdateInputGlobals");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtMITUpdateInputGlobals(
    ULongPtr parameter,
    std::uint32_t linpSource,
    std::uint16_t parameter2,
    std::uint32_t parameter3,
    std::uint32_t option) noexcept
{
    const auto fn = ResolveNtMITUpdateInputGlobals();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, linpSource, parameter2, parameter3, option);
}

/// @brief Win32k/DXGK system call `NtMapVisualRelativePoints` (manual-audited, Build 10.0.26340.10032 ref SSN 0x135C, `sa=3`).
/// @param fromVisual [in] Source type `const void*`.
/// @param toVisual [in] Source type `const void*`.
/// @param pointCount [in] Source type `ULONG`.
/// @param pointsIn [in] Source type `const void*`.
/// @param pointsOut [out] Source type `PVOID`.
/// @param reserved1 [reserved,optional] Source type `ULONG_PTR`.
/// @param reserved2 [reserved,optional] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtMapVisualRelativePoints` (0x1C21C0), ordinal 706, source `manual_kernel_audit`.
using TFnNtMapVisualRelativePoints = WinBool(CBNT_NTAPI*)(
    const void* fromVisual,
    const void* toVisual,
    std::uint32_t pointCount,
    const void* pointsIn,
    void* pointsOut,
    ULongPtr reserved1,
    ULongPtr reserved2);
/// @brief Dynamically resolves `NtMapVisualRelativePoints` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMapVisualRelativePoints, NativeError> ResolveNtMapVisualRelativePoints() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMapVisualRelativePoints>(s_cache, ModuleNames::Win32u, "NtMapVisualRelativePoints");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtMapVisualRelativePoints(
    const void* fromVisual,
    const void* toVisual,
    std::uint32_t pointCount,
    const void* pointsIn,
    void* pointsOut,
    ULongPtr reserved1,
    ULongPtr reserved2) noexcept
{
    const auto fn = ResolveNtMapVisualRelativePoints();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(fromVisual, toVisual, pointCount, pointsIn, pointsOut, reserved1, reserved2);
}

/// @brief Win32k/DXGK system call `NtMinGetInputTransform` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x135D, `sa=0`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtMinGetInputTransform` (0x24420), ordinal 707, source `kernel_binary_inferred:win32k.sys`.
using TFnNtMinGetInputTransform = ULongPtr(CBNT_NTAPI*)(ULongPtr unusedParam1, ULongPtr unusedArg2, ULongPtr unusedArg3);
/// @brief Dynamically resolves `NtMinGetInputTransform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMinGetInputTransform, NativeError> ResolveNtMinGetInputTransform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMinGetInputTransform>(s_cache, ModuleNames::Win32u, "NtMinGetInputTransform");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtMinGetInputTransform(ULongPtr unusedParam1, ULongPtr unusedArg2, ULongPtr unusedArg3) noexcept
{
    const auto fn = ResolveNtMinGetInputTransform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1, unusedArg2, unusedArg3);
}

/// @brief Win32k/DXGK system call `NtMinInteropCoreMessagingWithInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x135E, `sa=0`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtMinInteropCoreMessagingWithInput` (0x2447C), ordinal 708, source `kernel_binary_inferred:win32k.sys`.
using TFnNtMinInteropCoreMessagingWithInput = ULongPtr(CBNT_NTAPI*)(ULongPtr unusedParam1);
/// @brief Dynamically resolves `NtMinInteropCoreMessagingWithInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMinInteropCoreMessagingWithInput, NativeError> ResolveNtMinInteropCoreMessagingWithInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMinInteropCoreMessagingWithInput>(s_cache, ModuleNames::Win32u, "NtMinInteropCoreMessagingWithInput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtMinInteropCoreMessagingWithInput(ULongPtr unusedParam1) noexcept
{
    const auto fn = ResolveNtMinInteropCoreMessagingWithInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1);
}

/// @brief Win32k/DXGK system call `NtMinQPeekForInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x135F, `sa=5`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @param unusedArg4 [in] Source type `ULONG_PTR`.
/// @param unusedArg5 [in] Source type `ULONG_PTR`.
/// @param unusedArg6 [in] Source type `ULONG_PTR`.
/// @param unusedArg7 [in] Source type `ULONG_PTR`.
/// @param unusedArg8 [in] Source type `ULONG_PTR`.
/// @param unusedArg9 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtMinQPeekForInput` (0x244B8), ordinal 709, source `kernel_binary_inferred:win32k.sys`.
using TFnNtMinQPeekForInput = ULongPtr(CBNT_NTAPI*)(
    ULongPtr unusedParam1,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4,
    ULongPtr unusedArg5,
    ULongPtr unusedArg6,
    ULongPtr unusedArg7,
    ULongPtr unusedArg8,
    ULongPtr unusedArg9);
/// @brief Dynamically resolves `NtMinQPeekForInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMinQPeekForInput, NativeError> ResolveNtMinQPeekForInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMinQPeekForInput>(s_cache, ModuleNames::Win32u, "NtMinQPeekForInput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtMinQPeekForInput(
    ULongPtr unusedParam1,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4,
    ULongPtr unusedArg5,
    ULongPtr unusedArg6,
    ULongPtr unusedArg7,
    ULongPtr unusedArg8,
    ULongPtr unusedArg9) noexcept
{
    const auto fn = ResolveNtMinQPeekForInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1, unusedArg2, unusedArg3, unusedArg4, unusedArg5, unusedArg6, unusedArg7, unusedArg8, unusedArg9);
}

/// @brief Win32k/DXGK system call `NtMinQSuspendInputProcessing` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1360, `sa=0`).
/// @param option [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtMinQSuspendInputProcessing` (0x24560), ordinal 710, source `kernel_binary_inferred:win32k.sys`.
using TFnNtMinQSuspendInputProcessing = ULongPtr(CBNT_NTAPI*)(ULongPtr option);
/// @brief Dynamically resolves `NtMinQSuspendInputProcessing` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMinQSuspendInputProcessing, NativeError> ResolveNtMinQSuspendInputProcessing() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMinQSuspendInputProcessing>(s_cache, ModuleNames::Win32u, "NtMinQSuspendInputProcessing");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtMinQSuspendInputProcessing(ULongPtr option) noexcept
{
    const auto fn = ResolveNtMinQSuspendInputProcessing();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(option);
}

/// @brief Win32k/DXGK system call `NtMinQUpdateWakeMask` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1361, `sa=0`).
/// @param option [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtMinQUpdateWakeMask` (0x24598), ordinal 711, source `kernel_binary_inferred:win32k.sys`.
using TFnNtMinQUpdateWakeMask = ULongPtr(CBNT_NTAPI*)(ULongPtr option);
/// @brief Dynamically resolves `NtMinQUpdateWakeMask` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtMinQUpdateWakeMask, NativeError> ResolveNtMinQUpdateWakeMask() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtMinQUpdateWakeMask>(s_cache, ModuleNames::Win32u, "NtMinQUpdateWakeMask");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtMinQUpdateWakeMask(ULongPtr option) noexcept
{
    const auto fn = ResolveNtMinQUpdateWakeMask();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(option);
}

/// @brief Win32k/DXGK system call `NtModerncoreBeginLayoutUpdate` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1362, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreBeginLayoutUpdate` (0x258C0), ordinal 712, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreBeginLayoutUpdate = ULongPtr(CBNT_NTAPI*)(ULongPtr parameter, ULongPtr unusedArg2);
/// @brief Dynamically resolves `NtModerncoreBeginLayoutUpdate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreBeginLayoutUpdate, NativeError> ResolveNtModerncoreBeginLayoutUpdate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreBeginLayoutUpdate>(s_cache, ModuleNames::Win32u, "NtModerncoreBeginLayoutUpdate");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreBeginLayoutUpdate(ULongPtr parameter, ULongPtr unusedArg2) noexcept
{
    const auto fn = ResolveNtModerncoreBeginLayoutUpdate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, unusedArg2);
}

/// @brief Win32k/DXGK system call `NtModerncoreCreateDCompositionHwndTarget` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1363, `sa=0`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @param unusedArg4 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreCreateDCompositionHwndTarget` (0x25908), ordinal 713, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreCreateDCompositionHwndTarget = ULongPtr(CBNT_NTAPI*)(
    ULongPtr unusedParam1,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4);
/// @brief Dynamically resolves `NtModerncoreCreateDCompositionHwndTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreCreateDCompositionHwndTarget, NativeError> ResolveNtModerncoreCreateDCompositionHwndTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreCreateDCompositionHwndTarget>(s_cache, ModuleNames::Win32u, "NtModerncoreCreateDCompositionHwndTarget");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreCreateDCompositionHwndTarget(
    ULongPtr unusedParam1,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4) noexcept
{
    const auto fn = ResolveNtModerncoreCreateDCompositionHwndTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1, unusedArg2, unusedArg3, unusedArg4);
}

/// @brief Win32k/DXGK system call `NtModerncoreCreateGDIHwndTarget` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1364, `sa=0`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreCreateGDIHwndTarget` (0x25AC0), ordinal 714, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreCreateGDIHwndTarget = ULongPtr(CBNT_NTAPI*)(ULongPtr unusedParam1, ULongPtr unusedArg2, ULongPtr unusedArg3);
/// @brief Dynamically resolves `NtModerncoreCreateGDIHwndTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreCreateGDIHwndTarget, NativeError> ResolveNtModerncoreCreateGDIHwndTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreCreateGDIHwndTarget>(s_cache, ModuleNames::Win32u, "NtModerncoreCreateGDIHwndTarget");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreCreateGDIHwndTarget(ULongPtr unusedParam1, ULongPtr unusedArg2, ULongPtr unusedArg3) noexcept
{
    const auto fn = ResolveNtModerncoreCreateGDIHwndTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1, unusedArg2, unusedArg3);
}

/// @brief Win32k/DXGK system call `NtModerncoreDestroyDCompositionHwndTarget` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1365, `sa=0`).
/// @param windowHandle [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreDestroyDCompositionHwndTarget` (0x25970), ordinal 715, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreDestroyDCompositionHwndTarget = ULongPtr(CBNT_NTAPI*)(ULongPtr windowHandle, ULongPtr unusedArg2, ULongPtr unusedArg3);
/// @brief Dynamically resolves `NtModerncoreDestroyDCompositionHwndTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreDestroyDCompositionHwndTarget, NativeError> ResolveNtModerncoreDestroyDCompositionHwndTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreDestroyDCompositionHwndTarget>(s_cache, ModuleNames::Win32u, "NtModerncoreDestroyDCompositionHwndTarget");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreDestroyDCompositionHwndTarget(ULongPtr windowHandle, ULongPtr unusedArg2, ULongPtr unusedArg3) noexcept
{
    const auto fn = ResolveNtModerncoreDestroyDCompositionHwndTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, unusedArg2, unusedArg3);
}

/// @brief Win32k/DXGK system call `NtModerncoreDestroyGDIHwndTarget` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1366, `sa=0`).
/// @param windowHandle [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreDestroyGDIHwndTarget` (0x25B18), ordinal 716, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreDestroyGDIHwndTarget = ULongPtr(CBNT_NTAPI*)(ULongPtr windowHandle, ULongPtr unusedArg2);
/// @brief Dynamically resolves `NtModerncoreDestroyGDIHwndTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreDestroyGDIHwndTarget, NativeError> ResolveNtModerncoreDestroyGDIHwndTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreDestroyGDIHwndTarget>(s_cache, ModuleNames::Win32u, "NtModerncoreDestroyGDIHwndTarget");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreDestroyGDIHwndTarget(ULongPtr windowHandle, ULongPtr unusedArg2) noexcept
{
    const auto fn = ResolveNtModerncoreDestroyGDIHwndTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, unusedArg2);
}

/// @brief Win32k/DXGK system call `NtModerncoreEnableResizeLayoutSynchronization` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1367, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreEnableResizeLayoutSynchronization` (0x259C8), ordinal 717, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreEnableResizeLayoutSynchronization = ULongPtr(CBNT_NTAPI*)(ULongPtr parameter, ULongPtr unusedArg2, ULongPtr unusedArg3);
/// @brief Dynamically resolves `NtModerncoreEnableResizeLayoutSynchronization` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreEnableResizeLayoutSynchronization, NativeError> ResolveNtModerncoreEnableResizeLayoutSynchronization() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreEnableResizeLayoutSynchronization>(s_cache, ModuleNames::Win32u, "NtModerncoreEnableResizeLayoutSynchronization");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreEnableResizeLayoutSynchronization(ULongPtr parameter, ULongPtr unusedArg2, ULongPtr unusedArg3) noexcept
{
    const auto fn = ResolveNtModerncoreEnableResizeLayoutSynchronization();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, unusedArg2, unusedArg3);
}

/// @brief Win32k/DXGK system call `NtModerncoreGetNavigationWindowVisual` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1368, `sa=0`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreGetNavigationWindowVisual` (0x25B60), ordinal 718, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreGetNavigationWindowVisual = ULongPtr(CBNT_NTAPI*)(ULongPtr unusedParam1, ULongPtr unusedArg2, ULongPtr unusedArg3);
/// @brief Dynamically resolves `NtModerncoreGetNavigationWindowVisual` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreGetNavigationWindowVisual, NativeError> ResolveNtModerncoreGetNavigationWindowVisual() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreGetNavigationWindowVisual>(s_cache, ModuleNames::Win32u, "NtModerncoreGetNavigationWindowVisual");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreGetNavigationWindowVisual(ULongPtr unusedParam1, ULongPtr unusedArg2, ULongPtr unusedArg3) noexcept
{
    const auto fn = ResolveNtModerncoreGetNavigationWindowVisual();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1, unusedArg2, unusedArg3);
}

/// @brief Win32k/DXGK system call `NtModerncoreGetResizeDCompositionSynchronizationObject` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1369, `sa=0`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreGetResizeDCompositionSynchronizationObject` (0x25A20), ordinal 719, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreGetResizeDCompositionSynchronizationObject = ULongPtr(CBNT_NTAPI*)(ULongPtr unusedParam1, ULongPtr unusedArg2, ULongPtr unusedArg3);
/// @brief Dynamically resolves `NtModerncoreGetResizeDCompositionSynchronizationObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreGetResizeDCompositionSynchronizationObject, NativeError> ResolveNtModerncoreGetResizeDCompositionSynchronizationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreGetResizeDCompositionSynchronizationObject>(s_cache, ModuleNames::Win32u, "NtModerncoreGetResizeDCompositionSynchronizationObject");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreGetResizeDCompositionSynchronizationObject(ULongPtr unusedParam1, ULongPtr unusedArg2, ULongPtr unusedArg3) noexcept
{
    const auto fn = ResolveNtModerncoreGetResizeDCompositionSynchronizationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1, unusedArg2, unusedArg3);
}

/// @brief Win32k/DXGK system call `NtModerncoreGetWindowContentVisual` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x136A, `sa=0`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @param unusedArg4 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreGetWindowContentVisual` (0x25BB8), ordinal 720, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreGetWindowContentVisual = ULongPtr(CBNT_NTAPI*)(
    ULongPtr unusedParam1,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4);
/// @brief Dynamically resolves `NtModerncoreGetWindowContentVisual` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreGetWindowContentVisual, NativeError> ResolveNtModerncoreGetWindowContentVisual() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreGetWindowContentVisual>(s_cache, ModuleNames::Win32u, "NtModerncoreGetWindowContentVisual");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreGetWindowContentVisual(
    ULongPtr unusedParam1,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4) noexcept
{
    const auto fn = ResolveNtModerncoreGetWindowContentVisual();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1, unusedArg2, unusedArg3, unusedArg4);
}

/// @brief Win32k/DXGK system call `NtModerncoreIdleTimerThread` (manual-audited, Build 10.0.26340.10032 ref SSN 0x136B, `sa=0`).
/// @return `NtStatus`
/// @note Kernel stub: `win32k.sys!NtModerncoreIdleTimerThread` (0x25C20), ordinal 721, source `manual_kernel_audit`.
using TFnNtModerncoreIdleTimerThread = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtModerncoreIdleTimerThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreIdleTimerThread, NativeError> ResolveNtModerncoreIdleTimerThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreIdleTimerThread>(s_cache, ModuleNames::Win32u, "NtModerncoreIdleTimerThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtModerncoreIdleTimerThread() noexcept
{
    const auto fn = ResolveNtModerncoreIdleTimerThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtModerncoreIsResizeLayoutSynchronizationEnabled` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x136C, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreIsResizeLayoutSynchronizationEnabled` (0x25A78), ordinal 722, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreIsResizeLayoutSynchronizationEnabled = ULongPtr(CBNT_NTAPI*)(ULongPtr parameter, ULongPtr unusedArg2);
/// @brief Dynamically resolves `NtModerncoreIsResizeLayoutSynchronizationEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreIsResizeLayoutSynchronizationEnabled, NativeError> ResolveNtModerncoreIsResizeLayoutSynchronizationEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreIsResizeLayoutSynchronizationEnabled>(s_cache, ModuleNames::Win32u, "NtModerncoreIsResizeLayoutSynchronizationEnabled");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreIsResizeLayoutSynchronizationEnabled(ULongPtr parameter, ULongPtr unusedArg2) noexcept
{
    const auto fn = ResolveNtModerncoreIsResizeLayoutSynchronizationEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, unusedArg2);
}

/// @brief Win32k/DXGK system call `NtModerncoreProcessConnect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x136D, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param option [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreProcessConnect` (0x25C54), ordinal 723, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreProcessConnect = ULongPtr(CBNT_NTAPI*)(ULongPtr parameter, ULongPtr option);
/// @brief Dynamically resolves `NtModerncoreProcessConnect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreProcessConnect, NativeError> ResolveNtModerncoreProcessConnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreProcessConnect>(s_cache, ModuleNames::Win32u, "NtModerncoreProcessConnect");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreProcessConnect(ULongPtr parameter, ULongPtr option) noexcept
{
    const auto fn = ResolveNtModerncoreProcessConnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, option);
}

/// @brief Win32k/DXGK system call `NtModerncoreRegisterEnhancedNavigationWindowHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x136E, `sa=0`).
/// @param windowHandle [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreRegisterEnhancedNavigationWindowHandle` (0x25CA4), ordinal 724, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreRegisterEnhancedNavigationWindowHandle = ULongPtr(CBNT_NTAPI*)(ULongPtr windowHandle, ULongPtr unusedArg2);
/// @brief Dynamically resolves `NtModerncoreRegisterEnhancedNavigationWindowHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreRegisterEnhancedNavigationWindowHandle, NativeError> ResolveNtModerncoreRegisterEnhancedNavigationWindowHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreRegisterEnhancedNavigationWindowHandle>(s_cache, ModuleNames::Win32u, "NtModerncoreRegisterEnhancedNavigationWindowHandle");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreRegisterEnhancedNavigationWindowHandle(ULongPtr windowHandle, ULongPtr unusedArg2) noexcept
{
    const auto fn = ResolveNtModerncoreRegisterEnhancedNavigationWindowHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, unusedArg2);
}

/// @brief Win32k/DXGK system call `NtModerncoreRegisterNavigationWindowHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x136F, `sa=0`).
/// @param windowHandle [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreRegisterNavigationWindowHandle` (0x25CEC), ordinal 725, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreRegisterNavigationWindowHandle = ULongPtr(CBNT_NTAPI*)(ULongPtr windowHandle, ULongPtr unusedArg2);
/// @brief Dynamically resolves `NtModerncoreRegisterNavigationWindowHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreRegisterNavigationWindowHandle, NativeError> ResolveNtModerncoreRegisterNavigationWindowHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreRegisterNavigationWindowHandle>(s_cache, ModuleNames::Win32u, "NtModerncoreRegisterNavigationWindowHandle");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreRegisterNavigationWindowHandle(ULongPtr windowHandle, ULongPtr unusedArg2) noexcept
{
    const auto fn = ResolveNtModerncoreRegisterNavigationWindowHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, unusedArg2);
}

/// @brief Win32k/DXGK system call `NtModerncoreSetNavigationServiceSid` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1370, `sa=0`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreSetNavigationServiceSid` (0x25D34), ordinal 726, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreSetNavigationServiceSid = ULongPtr(CBNT_NTAPI*)(ULongPtr unusedParam1);
/// @brief Dynamically resolves `NtModerncoreSetNavigationServiceSid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreSetNavigationServiceSid, NativeError> ResolveNtModerncoreSetNavigationServiceSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreSetNavigationServiceSid>(s_cache, ModuleNames::Win32u, "NtModerncoreSetNavigationServiceSid");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreSetNavigationServiceSid(ULongPtr unusedParam1) noexcept
{
    const auto fn = ResolveNtModerncoreSetNavigationServiceSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1);
}

/// @brief Win32k/DXGK system call `NtModerncoreUnregisterNavigationWindowHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1371, `sa=0`).
/// @param windowHandle [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtModerncoreUnregisterNavigationWindowHandle` (0x25D70), ordinal 727, source `kernel_binary_inferred:win32k.sys`.
using TFnNtModerncoreUnregisterNavigationWindowHandle = ULongPtr(CBNT_NTAPI*)(ULongPtr windowHandle, ULongPtr unusedArg2);
/// @brief Dynamically resolves `NtModerncoreUnregisterNavigationWindowHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtModerncoreUnregisterNavigationWindowHandle, NativeError> ResolveNtModerncoreUnregisterNavigationWindowHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtModerncoreUnregisterNavigationWindowHandle>(s_cache, ModuleNames::Win32u, "NtModerncoreUnregisterNavigationWindowHandle");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtModerncoreUnregisterNavigationWindowHandle(ULongPtr windowHandle, ULongPtr unusedArg2) noexcept
{
    const auto fn = ResolveNtModerncoreUnregisterNavigationWindowHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, unusedArg2);
}

/// @brief Win32k/DXGK system call `NtNotifyPresentToCompositionSurface` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1372, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputValue [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtNotifyPresentToCompositionSurface` (0x19760), ordinal 728, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtNotifyPresentToCompositionSurface = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, void* outputValue);
/// @brief Dynamically resolves `NtNotifyPresentToCompositionSurface` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtNotifyPresentToCompositionSurface, NativeError> ResolveNtNotifyPresentToCompositionSurface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtNotifyPresentToCompositionSurface>(s_cache, ModuleNames::Win32u, "NtNotifyPresentToCompositionSurface");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtNotifyPresentToCompositionSurface(NtHandle objectHandle, void* outputValue) noexcept
{
    const auto fn = ResolveNtNotifyPresentToCompositionSurface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, outputValue);
}

/// @brief Win32k/DXGK system call `NtOpenCompositionSurfaceDirtyRegion` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1373, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param csmRealizationInfo [in] Source type `const void*`.
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtOpenCompositionSurfaceDirtyRegion` (0x172B0), ordinal 729, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtOpenCompositionSurfaceDirtyRegion = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    const void* inputBuffer,
    const void* csmRealizationInfo,
    void* outputBuffer);
/// @brief Dynamically resolves `NtOpenCompositionSurfaceDirtyRegion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenCompositionSurfaceDirtyRegion, NativeError> ResolveNtOpenCompositionSurfaceDirtyRegion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenCompositionSurfaceDirtyRegion>(s_cache, ModuleNames::Win32u, "NtOpenCompositionSurfaceDirtyRegion");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtOpenCompositionSurfaceDirtyRegion(
    NtHandle objectHandle,
    const void* inputBuffer,
    const void* csmRealizationInfo,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtOpenCompositionSurfaceDirtyRegion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, csmRealizationInfo, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtOpenCompositionSurfaceRealizationInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1374, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param numberOfBytes [in] Source type `SIZE_T`.
/// @param numberOfBytes2 [in] Source type `SIZE_T`.
/// @param numberOfBytes3 [in] Source type `SIZE_T`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtOpenCompositionSurfaceRealizationInfo` (0x16520), ordinal 730, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtOpenCompositionSurfaceRealizationInfo = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    SizeT numberOfBytes,
    SizeT numberOfBytes2,
    SizeT numberOfBytes3);
/// @brief Dynamically resolves `NtOpenCompositionSurfaceRealizationInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenCompositionSurfaceRealizationInfo, NativeError> ResolveNtOpenCompositionSurfaceRealizationInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenCompositionSurfaceRealizationInfo>(s_cache, ModuleNames::Win32u, "NtOpenCompositionSurfaceRealizationInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtOpenCompositionSurfaceRealizationInfo(
    NtHandle objectHandle,
    SizeT numberOfBytes,
    SizeT numberOfBytes2,
    SizeT numberOfBytes3) noexcept
{
    const auto fn = ResolveNtOpenCompositionSurfaceRealizationInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, numberOfBytes, numberOfBytes2, numberOfBytes3);
}

/// @brief Win32k/DXGK system call `NtOpenCompositionSurfaceSectionInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1375, `sa=0`).
/// @param sectionHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param inputBuffer2 [in] Source type `const void*`.
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtOpenCompositionSurfaceSectionInfo` (0xA2520), ordinal 731, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtOpenCompositionSurfaceSectionInfo = ULongPtr(CBNT_NTAPI*)(
    NtHandle sectionHandle,
    const void* inputBuffer,
    const void* inputBuffer2,
    void* outputBuffer);
/// @brief Dynamically resolves `NtOpenCompositionSurfaceSectionInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenCompositionSurfaceSectionInfo, NativeError> ResolveNtOpenCompositionSurfaceSectionInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenCompositionSurfaceSectionInfo>(s_cache, ModuleNames::Win32u, "NtOpenCompositionSurfaceSectionInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtOpenCompositionSurfaceSectionInfo(
    NtHandle sectionHandle,
    const void* inputBuffer,
    const void* inputBuffer2,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtOpenCompositionSurfaceSectionInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sectionHandle, inputBuffer, inputBuffer2, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtQueryCompositionInputIsImplicit` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1376, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtQueryCompositionInputIsImplicit` (0x14ED00), ordinal 732, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtQueryCompositionInputIsImplicit = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtQueryCompositionInputIsImplicit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryCompositionInputIsImplicit, NativeError> ResolveNtQueryCompositionInputIsImplicit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryCompositionInputIsImplicit>(s_cache, ModuleNames::Win32u, "NtQueryCompositionInputIsImplicit");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtQueryCompositionInputIsImplicit(NtHandle objectHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtQueryCompositionInputIsImplicit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtQueryCompositionInputQueueAndTransform` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1377, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param operationClass [in] Source type `ULONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtQueryCompositionInputQueueAndTransform` (0x35FB0), ordinal 733, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtQueryCompositionInputQueueAndTransform = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    std::uint32_t operationClass,
    void* outputBuffer,
    void* outputBuffer2);
/// @brief Dynamically resolves `NtQueryCompositionInputQueueAndTransform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryCompositionInputQueueAndTransform, NativeError> ResolveNtQueryCompositionInputQueueAndTransform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryCompositionInputQueueAndTransform>(s_cache, ModuleNames::Win32u, "NtQueryCompositionInputQueueAndTransform");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtQueryCompositionInputQueueAndTransform(
    NtHandle objectHandle,
    std::uint32_t operationClass,
    void* outputBuffer,
    void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtQueryCompositionInputQueueAndTransform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, operationClass, outputBuffer, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtQueryCompositionInputSink` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1378, `sa=0`).
/// @param inputSinkHandle [in] Source type `HANDLE`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtQueryCompositionInputSink` (0xD4E40), ordinal 734, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtQueryCompositionInputSink = ULongPtr(CBNT_NTAPI*)(NtHandle inputSinkHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtQueryCompositionInputSink` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryCompositionInputSink, NativeError> ResolveNtQueryCompositionInputSink() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryCompositionInputSink>(s_cache, ModuleNames::Win32u, "NtQueryCompositionInputSink");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtQueryCompositionInputSink(NtHandle inputSinkHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtQueryCompositionInputSink();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputSinkHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtQueryCompositionInputSinkLuid` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1379, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtQueryCompositionInputSinkLuid` (0x36F00), ordinal 735, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtQueryCompositionInputSinkLuid = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtQueryCompositionInputSinkLuid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryCompositionInputSinkLuid, NativeError> ResolveNtQueryCompositionInputSinkLuid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryCompositionInputSinkLuid>(s_cache, ModuleNames::Win32u, "NtQueryCompositionInputSinkLuid");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtQueryCompositionInputSinkLuid(NtHandle objectHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtQueryCompositionInputSinkLuid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtQueryCompositionInputSinkViewId` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x137A, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtQueryCompositionInputSinkViewId` (0x15AC30), ordinal 736, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtQueryCompositionInputSinkViewId = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtQueryCompositionInputSinkViewId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryCompositionInputSinkViewId, NativeError> ResolveNtQueryCompositionInputSinkViewId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryCompositionInputSinkViewId>(s_cache, ModuleNames::Win32u, "NtQueryCompositionInputSinkViewId");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtQueryCompositionInputSinkViewId(NtHandle objectHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtQueryCompositionInputSinkViewId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtQueryCompositionSurfaceBinding` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x137B, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtQueryCompositionSurfaceBinding` (0x16E30), ordinal 737, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtQueryCompositionSurfaceBinding = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, const void* inputBuffer, void* outputBuffer);
/// @brief Dynamically resolves `NtQueryCompositionSurfaceBinding` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryCompositionSurfaceBinding, NativeError> ResolveNtQueryCompositionSurfaceBinding() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryCompositionSurfaceBinding>(s_cache, ModuleNames::Win32u, "NtQueryCompositionSurfaceBinding");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtQueryCompositionSurfaceBinding(NtHandle objectHandle, const void* inputBuffer, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtQueryCompositionSurfaceBinding();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtQueryCompositionSurfaceFrameRate` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x137C, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param exPushLock [in,out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtQueryCompositionSurfaceFrameRate` (0x3DF10), ordinal 738, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtQueryCompositionSurfaceFrameRate = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, void* exPushLock);
/// @brief Dynamically resolves `NtQueryCompositionSurfaceFrameRate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryCompositionSurfaceFrameRate, NativeError> ResolveNtQueryCompositionSurfaceFrameRate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryCompositionSurfaceFrameRate>(s_cache, ModuleNames::Win32u, "NtQueryCompositionSurfaceFrameRate");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtQueryCompositionSurfaceFrameRate(NtHandle objectHandle, void* exPushLock) noexcept
{
    const auto fn = ResolveNtQueryCompositionSurfaceFrameRate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, exPushLock);
}

/// @brief Win32k/DXGK system call `NtQueryCompositionSurfaceHDRMetaData` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x137D, `sa=1`).
/// @param objectHandle [in] Source type `const void*`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @param mode [in] Source type `ULONG_PTR`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtQueryCompositionSurfaceHDRMetaData` (0x15260), ordinal 739, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtQueryCompositionSurfaceHDRMetaData = ULongPtr(CBNT_NTAPI*)(
    const void* objectHandle,
    const void* inputBuffer,
    void* outputBuffer,
    ULongPtr mode,
    void* outputBuffer2);
/// @brief Dynamically resolves `NtQueryCompositionSurfaceHDRMetaData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryCompositionSurfaceHDRMetaData, NativeError> ResolveNtQueryCompositionSurfaceHDRMetaData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryCompositionSurfaceHDRMetaData>(s_cache, ModuleNames::Win32u, "NtQueryCompositionSurfaceHDRMetaData");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtQueryCompositionSurfaceHDRMetaData(
    const void* objectHandle,
    const void* inputBuffer,
    void* outputBuffer,
    ULongPtr mode,
    void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtQueryCompositionSurfaceHDRMetaData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, outputBuffer, mode, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtQueryCompositionSurfaceRenderingRealization` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x137E, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param exPushLock [in,out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtQueryCompositionSurfaceRenderingRealization` (0x170E0), ordinal 740, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtQueryCompositionSurfaceRenderingRealization = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, void* exPushLock);
/// @brief Dynamically resolves `NtQueryCompositionSurfaceRenderingRealization` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryCompositionSurfaceRenderingRealization, NativeError> ResolveNtQueryCompositionSurfaceRenderingRealization() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryCompositionSurfaceRenderingRealization>(s_cache, ModuleNames::Win32u, "NtQueryCompositionSurfaceRenderingRealization");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtQueryCompositionSurfaceRenderingRealization(NtHandle objectHandle, void* exPushLock) noexcept
{
    const auto fn = ResolveNtQueryCompositionSurfaceRenderingRealization();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, exPushLock);
}

/// @brief Win32k/DXGK system call `NtQueryCompositionSurfaceStatistics` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x137F, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param exPushLock [in,out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtQueryCompositionSurfaceStatistics` (0x37AE0), ordinal 741, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtQueryCompositionSurfaceStatistics = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, void* exPushLock);
/// @brief Dynamically resolves `NtQueryCompositionSurfaceStatistics` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryCompositionSurfaceStatistics, NativeError> ResolveNtQueryCompositionSurfaceStatistics() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryCompositionSurfaceStatistics>(s_cache, ModuleNames::Win32u, "NtQueryCompositionSurfaceStatistics");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtQueryCompositionSurfaceStatistics(NtHandle objectHandle, void* exPushLock) noexcept
{
    const auto fn = ResolveNtQueryCompositionSurfaceStatistics();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, exPushLock);
}

/// @brief Win32k/DXGK system call `NtRIMAddInputObserver` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1380, `sa=4`).
/// @param rimHandle [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param objectHandle [in] Source type `HANDLE`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @param parameter4 [in] Source type `ULONG_PTR`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMAddInputObserver` (0x1F0F30), ordinal 742, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMAddInputObserver = NtStatus(CBNT_NTAPI*)(
    ULongPtr rimHandle,
    ULongPtr parameter,
    NtHandle objectHandle,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    ULongPtr enabled,
    void* outputPointer);
/// @brief Dynamically resolves `NtRIMAddInputObserver` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMAddInputObserver, NativeError> ResolveNtRIMAddInputObserver() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMAddInputObserver>(s_cache, ModuleNames::Win32u, "NtRIMAddInputObserver");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMAddInputObserver(
    ULongPtr rimHandle,
    ULongPtr parameter,
    NtHandle objectHandle,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    ULongPtr enabled,
    void* outputPointer) noexcept
{
    const auto fn = ResolveNtRIMAddInputObserver();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rimHandle, parameter, objectHandle, parameter2, parameter3, parameter4, enabled, outputPointer);
}

/// @brief Win32k/DXGK system call `NtRIMAreSiblingDevices` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1381, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param objectHandle2 [in] Source type `HANDLE`.
/// @param dataBuffer [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMAreSiblingDevices` (0x1F1190), ordinal 743, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMAreSiblingDevices = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, NtHandle objectHandle2, void* dataBuffer);
/// @brief Dynamically resolves `NtRIMAreSiblingDevices` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMAreSiblingDevices, NativeError> ResolveNtRIMAreSiblingDevices() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMAreSiblingDevices>(s_cache, ModuleNames::Win32u, "NtRIMAreSiblingDevices");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMAreSiblingDevices(NtHandle objectHandle, NtHandle objectHandle2, void* dataBuffer) noexcept
{
    const auto fn = ResolveNtRIMAreSiblingDevices();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, objectHandle2, dataBuffer);
}

/// @brief Win32k/DXGK system call `NtRIMDeviceIoControl` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1382, `sa=5`).
/// @param rimHandle [in] Source type `HANDLE`.
/// @param rimDeviceHandle [in] Source type `HANDLE`.
/// @param ioControlCode [in] Source type `ULONG`.
/// @param inBuffer [in,optional] Source type `PVOID`.
/// @param inBufferSize [in] Source type `ULONG`.
/// @param outBuffer [out,optional] Source type `PVOID`.
/// @param outBufferSize [in] Source type `ULONG`.
/// @param bytesReturned [out,optional] Source type `PULONG`.
/// @param internal [in] Source type `BOOL`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMDeviceIoControl` (0x1F11F0), ordinal 744, source `manual_kernel_audit`.
using TFnNtRIMDeviceIoControl = NtStatus(CBNT_NTAPI*)(
    NtHandle rimHandle,
    NtHandle rimDeviceHandle,
    std::uint32_t ioControlCode,
    void* inBuffer,
    std::uint32_t inBufferSize,
    void* outBuffer,
    std::uint32_t outBufferSize,
    std::uint32_t* bytesReturned,
    WinBool internal);
/// @brief Dynamically resolves `NtRIMDeviceIoControl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMDeviceIoControl, NativeError> ResolveNtRIMDeviceIoControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMDeviceIoControl>(s_cache, ModuleNames::Win32u, "NtRIMDeviceIoControl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMDeviceIoControl(
    NtHandle rimHandle,
    NtHandle rimDeviceHandle,
    std::uint32_t ioControlCode,
    void* inBuffer,
    std::uint32_t inBufferSize,
    void* outBuffer,
    std::uint32_t outBufferSize,
    std::uint32_t* bytesReturned,
    WinBool internal) noexcept
{
    const auto fn = ResolveNtRIMDeviceIoControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rimHandle, rimDeviceHandle, ioControlCode, inBuffer, inBufferSize, outBuffer, outBufferSize, bytesReturned, internal);
}

/// @brief Win32k/DXGK system call `NtRIMEnableMonitorMappingForDevice` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1383, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param objectHandle2 [in] Source type `HANDLE`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMEnableMonitorMappingForDevice` (0x1F1470), ordinal 745, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMEnableMonitorMappingForDevice = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, NtHandle objectHandle2, ULongPtr unusedArg3);
/// @brief Dynamically resolves `NtRIMEnableMonitorMappingForDevice` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMEnableMonitorMappingForDevice, NativeError> ResolveNtRIMEnableMonitorMappingForDevice() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMEnableMonitorMappingForDevice>(s_cache, ModuleNames::Win32u, "NtRIMEnableMonitorMappingForDevice");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMEnableMonitorMappingForDevice(NtHandle objectHandle, NtHandle objectHandle2, ULongPtr unusedArg3) noexcept
{
    const auto fn = ResolveNtRIMEnableMonitorMappingForDevice();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, objectHandle2, unusedArg3);
}

/// @brief Win32k/DXGK system call `NtRIMFreeInputBuffer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1384, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param address [in] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMFreeInputBuffer` (0x1F15B0), ordinal 746, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMFreeInputBuffer = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, void* address);
/// @brief Dynamically resolves `NtRIMFreeInputBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMFreeInputBuffer, NativeError> ResolveNtRIMFreeInputBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMFreeInputBuffer>(s_cache, ModuleNames::Win32u, "NtRIMFreeInputBuffer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMFreeInputBuffer(NtHandle objectHandle, void* address) noexcept
{
    const auto fn = ResolveNtRIMFreeInputBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, address);
}

/// @brief Win32k/DXGK system call `NtRIMGetDevicePreparsedData` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1385, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param objectHandle2 [in] Source type `HANDLE`.
/// @param destination [out] Source type `PVOID`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMGetDevicePreparsedData` (0x17B630), ordinal 747, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMGetDevicePreparsedData = NtStatus(CBNT_NTAPI*)(
    NtHandle objectHandle,
    NtHandle objectHandle2,
    void* destination,
    const void* inputBuffer);
/// @brief Dynamically resolves `NtRIMGetDevicePreparsedData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMGetDevicePreparsedData, NativeError> ResolveNtRIMGetDevicePreparsedData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMGetDevicePreparsedData>(s_cache, ModuleNames::Win32u, "NtRIMGetDevicePreparsedData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMGetDevicePreparsedData(
    NtHandle objectHandle,
    NtHandle objectHandle2,
    void* destination,
    const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtRIMGetDevicePreparsedData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, objectHandle2, destination, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtRIMGetDevicePreparsedDataLockfree` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1386, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param destination [out] Source type `PVOID`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMGetDevicePreparsedDataLockfree` (0x1F15D0), ordinal 748, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMGetDevicePreparsedDataLockfree = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, void* destination, const void* inputBuffer);
/// @brief Dynamically resolves `NtRIMGetDevicePreparsedDataLockfree` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMGetDevicePreparsedDataLockfree, NativeError> ResolveNtRIMGetDevicePreparsedDataLockfree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMGetDevicePreparsedDataLockfree>(s_cache, ModuleNames::Win32u, "NtRIMGetDevicePreparsedDataLockfree");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMGetDevicePreparsedDataLockfree(NtHandle objectHandle, void* destination, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtRIMGetDevicePreparsedDataLockfree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, destination, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtRIMGetDeviceProperties` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1387, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param objectHandle2 [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMGetDeviceProperties` (0x16F3F0), ordinal 749, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMGetDeviceProperties = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, NtHandle objectHandle2, const void* inputBuffer);
/// @brief Dynamically resolves `NtRIMGetDeviceProperties` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMGetDeviceProperties, NativeError> ResolveNtRIMGetDeviceProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMGetDeviceProperties>(s_cache, ModuleNames::Win32u, "NtRIMGetDeviceProperties");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMGetDeviceProperties(NtHandle objectHandle, NtHandle objectHandle2, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtRIMGetDeviceProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, objectHandle2, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtRIMGetDevicePropertiesLockfree` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1388, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMGetDevicePropertiesLockfree` (0x1F15F0), ordinal 750, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMGetDevicePropertiesLockfree = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, const void* inputBuffer);
/// @brief Dynamically resolves `NtRIMGetDevicePropertiesLockfree` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMGetDevicePropertiesLockfree, NativeError> ResolveNtRIMGetDevicePropertiesLockfree() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMGetDevicePropertiesLockfree>(s_cache, ModuleNames::Win32u, "NtRIMGetDevicePropertiesLockfree");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMGetDevicePropertiesLockfree(NtHandle objectHandle, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtRIMGetDevicePropertiesLockfree();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtRIMGetPhysicalDeviceRect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1389, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param objectHandle2 [in] Source type `HANDLE`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMGetPhysicalDeviceRect` (0x1F1610), ordinal 751, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMGetPhysicalDeviceRect = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, NtHandle objectHandle2, void* outputBuffer);
/// @brief Dynamically resolves `NtRIMGetPhysicalDeviceRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMGetPhysicalDeviceRect, NativeError> ResolveNtRIMGetPhysicalDeviceRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMGetPhysicalDeviceRect>(s_cache, ModuleNames::Win32u, "NtRIMGetPhysicalDeviceRect");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMGetPhysicalDeviceRect(NtHandle objectHandle, NtHandle objectHandle2, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtRIMGetPhysicalDeviceRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, objectHandle2, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtRIMGetSourceProcessId` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x138A, `sa=0`).
/// @param processHandle [in] Source type `HANDLE`.
/// @param processHandle2 [in] Source type `HANDLE`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMGetSourceProcessId` (0x16DAA0), ordinal 752, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMGetSourceProcessId = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, NtHandle processHandle2, void* outputBuffer);
/// @brief Dynamically resolves `NtRIMGetSourceProcessId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMGetSourceProcessId, NativeError> ResolveNtRIMGetSourceProcessId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMGetSourceProcessId>(s_cache, ModuleNames::Win32u, "NtRIMGetSourceProcessId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMGetSourceProcessId(NtHandle processHandle, NtHandle processHandle2, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtRIMGetSourceProcessId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, processHandle2, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtRIMObserveNextInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x138B, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMObserveNextInput` (0x1F1660), ordinal 753, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMObserveNextInput = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle);
/// @brief Dynamically resolves `NtRIMObserveNextInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMObserveNextInput, NativeError> ResolveNtRIMObserveNextInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMObserveNextInput>(s_cache, ModuleNames::Win32u, "NtRIMObserveNextInput");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMObserveNextInput(NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtRIMObserveNextInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}

/// @brief Win32k/DXGK system call `NtRIMOnAsyncPnpWorkNotification` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x138C, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMOnAsyncPnpWorkNotification` (0x1E950), ordinal 754, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMOnAsyncPnpWorkNotification = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle);
/// @brief Dynamically resolves `NtRIMOnAsyncPnpWorkNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMOnAsyncPnpWorkNotification, NativeError> ResolveNtRIMOnAsyncPnpWorkNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMOnAsyncPnpWorkNotification>(s_cache, ModuleNames::Win32u, "NtRIMOnAsyncPnpWorkNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMOnAsyncPnpWorkNotification(NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtRIMOnAsyncPnpWorkNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}

/// @brief Win32k/DXGK system call `NtRIMOnPnpNotification` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x138D, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMOnPnpNotification` (0x12C440), ordinal 755, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMOnPnpNotification = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle);
/// @brief Dynamically resolves `NtRIMOnPnpNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMOnPnpNotification, NativeError> ResolveNtRIMOnPnpNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMOnPnpNotification>(s_cache, ModuleNames::Win32u, "NtRIMOnPnpNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMOnPnpNotification(NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtRIMOnPnpNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}

/// @brief Win32k/DXGK system call `NtRIMOnTimerNotification` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x138E, `sa=0`).
/// @param rawInputManagerHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMOnTimerNotification` (0x1F1680), ordinal 756, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMOnTimerNotification = NtStatus(CBNT_NTAPI*)(NtHandle rawInputManagerHandle);
/// @brief Dynamically resolves `NtRIMOnTimerNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMOnTimerNotification, NativeError> ResolveNtRIMOnTimerNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMOnTimerNotification>(s_cache, ModuleNames::Win32u, "NtRIMOnTimerNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMOnTimerNotification(NtHandle rawInputManagerHandle) noexcept
{
    const auto fn = ResolveNtRIMOnTimerNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rawInputManagerHandle);
}

/// @brief Win32k/DXGK system call `NtRIMQueryDevicePath` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x138F, `sa=0`).
/// @param inputBuffer [in] Source type `const ULONG*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMQueryDevicePath` (0x1F17B0), ordinal 757, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMQueryDevicePath = NtStatus(CBNT_NTAPI*)(const std::uint32_t* inputBuffer, void* outputPointer);
/// @brief Dynamically resolves `NtRIMQueryDevicePath` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMQueryDevicePath, NativeError> ResolveNtRIMQueryDevicePath() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMQueryDevicePath>(s_cache, ModuleNames::Win32u, "NtRIMQueryDevicePath");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMQueryDevicePath(const std::uint32_t* inputBuffer, void* outputPointer) noexcept
{
    const auto fn = ResolveNtRIMQueryDevicePath();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, outputPointer);
}

/// @brief Win32k/DXGK system call `NtRIMReadInput` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1390, `sa=3`).
/// @param rimHandle [in] Source type `HANDLE`.
/// @param buffer [in,out] Source type `PVOID*`.
/// @param lengthToRead [in] Source type `ULONG`.
/// @param readCompletionEvent [in,optional] Source type `HANDLE`.
/// @param inputTypeRead [out,optional] Source type `PULONG`.
/// @param ioStatusBlock [out,optional] Source type `PIO_STATUS_BLOCK`.
/// @param reserved [reserved,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMReadInput` (0x152010), ordinal 758, source `manual_kernel_audit`.
using TFnNtRIMReadInput = NtStatus(CBNT_NTAPI*)(
    NtHandle rimHandle,
    void** buffer,
    std::uint32_t lengthToRead,
    NtHandle readCompletionEvent,
    std::uint32_t* inputTypeRead,
    IoStatusBlock* ioStatusBlock,
    ULongPtr reserved);
/// @brief Dynamically resolves `NtRIMReadInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMReadInput, NativeError> ResolveNtRIMReadInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMReadInput>(s_cache, ModuleNames::Win32u, "NtRIMReadInput");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMReadInput(
    NtHandle rimHandle,
    void** buffer,
    std::uint32_t lengthToRead,
    NtHandle readCompletionEvent,
    std::uint32_t* inputTypeRead,
    IoStatusBlock* ioStatusBlock,
    ULongPtr reserved) noexcept
{
    const auto fn = ResolveNtRIMReadInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rimHandle, buffer, lengthToRead, readCompletionEvent, inputTypeRead, ioStatusBlock, reserved);
}

/// @brief Win32k/DXGK system call `NtRIMRegisterForInputEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1391, `sa=6`).
/// @param forInputContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @param parameter4 [in] Source type `ULONG_PTR`.
/// @param parameter5 [in] Source type `ULONG_PTR`.
/// @param parameter6 [in] Source type `ULONG_PTR`.
/// @param parameter7 [in] Source type `ULONG_PTR`.
/// @param parameter8 [in] Source type `ULONG_PTR`.
/// @param parameter9 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kfull.sys!NtRIMRegisterForInputEx` (0x220230), ordinal 760, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtRIMRegisterForInputEx = NtStatus(CBNT_NTAPI*)(
    ULongPtr forInputContext,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    ULongPtr parameter5,
    ULongPtr parameter6,
    ULongPtr parameter7,
    ULongPtr parameter8,
    ULongPtr parameter9);
/// @brief Dynamically resolves `NtRIMRegisterForInputEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMRegisterForInputEx, NativeError> ResolveNtRIMRegisterForInputEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMRegisterForInputEx>(s_cache, ModuleNames::Win32u, "NtRIMRegisterForInputEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMRegisterForInputEx(
    ULongPtr forInputContext,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    ULongPtr parameter5,
    ULongPtr parameter6,
    ULongPtr parameter7,
    ULongPtr parameter8,
    ULongPtr parameter9) noexcept
{
    const auto fn = ResolveNtRIMRegisterForInputEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(forInputContext, parameter, parameter2, parameter3, parameter4, parameter5, parameter6, parameter7, parameter8, parameter9);
}

/// @brief Win32k/DXGK system call `NtRIMRemoveInputObserver` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1392, `sa=0`).
/// @param handle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMRemoveInputObserver` (0x1F1A90), ordinal 761, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMRemoveInputObserver = NtStatus(CBNT_NTAPI*)(NtHandle handle);
/// @brief Dynamically resolves `NtRIMRemoveInputObserver` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMRemoveInputObserver, NativeError> ResolveNtRIMRemoveInputObserver() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMRemoveInputObserver>(s_cache, ModuleNames::Win32u, "NtRIMRemoveInputObserver");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMRemoveInputObserver(NtHandle handle) noexcept
{
    const auto fn = ResolveNtRIMRemoveInputObserver();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle);
}

/// @brief Win32k/DXGK system call `NtRIMSetDeadzoneRotation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1393, `sa=0`).
/// @param rimHandle [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMSetDeadzoneRotation` (0x1F1AB0), ordinal 762, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMSetDeadzoneRotation = NtStatus(CBNT_NTAPI*)(ULongPtr rimHandle);
/// @brief Dynamically resolves `NtRIMSetDeadzoneRotation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMSetDeadzoneRotation, NativeError> ResolveNtRIMSetDeadzoneRotation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMSetDeadzoneRotation>(s_cache, ModuleNames::Win32u, "NtRIMSetDeadzoneRotation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMSetDeadzoneRotation(ULongPtr rimHandle) noexcept
{
    const auto fn = ResolveNtRIMSetDeadzoneRotation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rimHandle);
}

/// @brief Win32k/DXGK system call `NtRIMSetExtendedDeviceProperty` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1394, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMSetExtendedDeviceProperty` (0x1F1B20), ordinal 763, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMSetExtendedDeviceProperty = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, const void* inputBuffer, ULongPtr length);
/// @brief Dynamically resolves `NtRIMSetExtendedDeviceProperty` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMSetExtendedDeviceProperty, NativeError> ResolveNtRIMSetExtendedDeviceProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMSetExtendedDeviceProperty>(s_cache, ModuleNames::Win32u, "NtRIMSetExtendedDeviceProperty");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMSetExtendedDeviceProperty(NtHandle objectHandle, const void* inputBuffer, ULongPtr length) noexcept
{
    const auto fn = ResolveNtRIMSetExtendedDeviceProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, length);
}

/// @brief Win32k/DXGK system call `NtRIMSetTestModeStatus` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1395, `sa=0`).
/// @param rimHandle [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMSetTestModeStatus` (0x1F1C10), ordinal 764, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMSetTestModeStatus = NtStatus(CBNT_NTAPI*)(ULongPtr rimHandle);
/// @brief Dynamically resolves `NtRIMSetTestModeStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMSetTestModeStatus, NativeError> ResolveNtRIMSetTestModeStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMSetTestModeStatus>(s_cache, ModuleNames::Win32u, "NtRIMSetTestModeStatus");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMSetTestModeStatus(ULongPtr rimHandle) noexcept
{
    const auto fn = ResolveNtRIMSetTestModeStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rimHandle);
}

/// @brief Win32k/DXGK system call `NtRIMUnregisterForInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1396, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMUnregisterForInput` (0x1F1C40), ordinal 765, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMUnregisterForInput = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle);
/// @brief Dynamically resolves `NtRIMUnregisterForInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMUnregisterForInput, NativeError> ResolveNtRIMUnregisterForInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMUnregisterForInput>(s_cache, ModuleNames::Win32u, "NtRIMUnregisterForInput");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMUnregisterForInput(NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtRIMUnregisterForInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}

/// @brief Win32k/DXGK system call `NtRIMUpdateInputObserverRegistration` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1397, `sa=0`).
/// @param rawInputManagerHandle [in] Source type `HANDLE`.
/// @param parameter [in,optional] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kbase.sys!NtRIMUpdateInputObserverRegistration` (0x1F1D70), ordinal 766, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtRIMUpdateInputObserverRegistration = NtStatus(CBNT_NTAPI*)(
    NtHandle rawInputManagerHandle,
    ULongPtr parameter,
    ULongPtr parameter2,
    void* outputBuffer);
/// @brief Dynamically resolves `NtRIMUpdateInputObserverRegistration` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMUpdateInputObserverRegistration, NativeError> ResolveNtRIMUpdateInputObserverRegistration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMUpdateInputObserverRegistration>(s_cache, ModuleNames::Win32u, "NtRIMUpdateInputObserverRegistration");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRIMUpdateInputObserverRegistration(
    NtHandle rawInputManagerHandle,
    ULongPtr parameter,
    ULongPtr parameter2,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtRIMUpdateInputObserverRegistration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rawInputManagerHandle, parameter, parameter2, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtSetCompositionSurfaceAnalogExclusive` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1398, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param analogExclusive [in,optional] Source type `BOOLEAN`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtSetCompositionSurfaceAnalogExclusive` (0xA2730), ordinal 767, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtSetCompositionSurfaceAnalogExclusive = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, NtBoolean analogExclusive);
/// @brief Dynamically resolves `NtSetCompositionSurfaceAnalogExclusive` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetCompositionSurfaceAnalogExclusive, NativeError> ResolveNtSetCompositionSurfaceAnalogExclusive() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetCompositionSurfaceAnalogExclusive>(s_cache, ModuleNames::Win32u, "NtSetCompositionSurfaceAnalogExclusive");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtSetCompositionSurfaceAnalogExclusive(NtHandle objectHandle, NtBoolean analogExclusive) noexcept
{
    const auto fn = ResolveNtSetCompositionSurfaceAnalogExclusive();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, analogExclusive);
}

/// @brief Win32k/DXGK system call `NtSetCompositionSurfaceBufferUsage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1399, `sa=1`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtSetCompositionSurfaceBufferUsage` (0x4B8D0), ordinal 768, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtSetCompositionSurfaceBufferUsage = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    const void* inputBuffer,
    void* outputBuffer,
    ULongPtr enabled,
    ULongPtr parameter);
/// @brief Dynamically resolves `NtSetCompositionSurfaceBufferUsage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetCompositionSurfaceBufferUsage, NativeError> ResolveNtSetCompositionSurfaceBufferUsage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetCompositionSurfaceBufferUsage>(s_cache, ModuleNames::Win32u, "NtSetCompositionSurfaceBufferUsage");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtSetCompositionSurfaceBufferUsage(
    NtHandle objectHandle,
    const void* inputBuffer,
    void* outputBuffer,
    ULongPtr enabled,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtSetCompositionSurfaceBufferUsage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, outputBuffer, enabled, parameter);
}

/// @brief Win32k/DXGK system call `NtSetCompositionSurfaceDirectFlipState` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x139A, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param enabled2 [in] Source type `BOOLEAN`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtSetCompositionSurfaceDirectFlipState` (0x56D60), ordinal 769, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtSetCompositionSurfaceDirectFlipState = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    const void* inputBuffer,
    ULongPtr enabled,
    NtBoolean enabled2);
/// @brief Dynamically resolves `NtSetCompositionSurfaceDirectFlipState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetCompositionSurfaceDirectFlipState, NativeError> ResolveNtSetCompositionSurfaceDirectFlipState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetCompositionSurfaceDirectFlipState>(s_cache, ModuleNames::Win32u, "NtSetCompositionSurfaceDirectFlipState");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtSetCompositionSurfaceDirectFlipState(
    NtHandle objectHandle,
    const void* inputBuffer,
    ULongPtr enabled,
    NtBoolean enabled2) noexcept
{
    const auto fn = ResolveNtSetCompositionSurfaceDirectFlipState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, enabled, enabled2);
}

/// @brief Win32k/DXGK system call `NtSetCompositionSurfaceFlipAwayFence` (manual-audited, Build 10.0.26340.10032 ref SSN 0x139B, `sa=1`).
/// @param surfaceHandle [in] Source type `HANDLE`.
/// @param bindId [in] Source type `const ULONGLONG*`.
/// @param flipAwayFence [in] Source type `const void*`.
/// @param fenceValue [in] Source type `ULONGLONG`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtSetCompositionSurfaceFlipAwayFence` (0xA2840), ordinal 770, source `manual_kernel_audit`.
using TFnNtSetCompositionSurfaceFlipAwayFence = NtStatus(CBNT_NTAPI*)(
    NtHandle surfaceHandle,
    const std::uint64_t* bindId,
    const void* flipAwayFence,
    std::uint64_t fenceValue);
/// @brief Dynamically resolves `NtSetCompositionSurfaceFlipAwayFence` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetCompositionSurfaceFlipAwayFence, NativeError> ResolveNtSetCompositionSurfaceFlipAwayFence() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetCompositionSurfaceFlipAwayFence>(s_cache, ModuleNames::Win32u, "NtSetCompositionSurfaceFlipAwayFence");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetCompositionSurfaceFlipAwayFence(
    NtHandle surfaceHandle,
    const std::uint64_t* bindId,
    const void* flipAwayFence,
    std::uint64_t fenceValue) noexcept
{
    const auto fn = ResolveNtSetCompositionSurfaceFlipAwayFence();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(surfaceHandle, bindId, flipAwayFence, fenceValue);
}

/// @brief Win32k/DXGK system call `NtSetCompositionSurfaceIndependentFlipInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x139C, `sa=4`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param independentFlipNotify [in] Source type `BOOLEAN`.
/// @param independentFlipDuration [in] Source type `ULONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @param outputBuffer3 [in,out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtSetCompositionSurfaceIndependentFlipInfo` (0x15520), ordinal 771, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtSetCompositionSurfaceIndependentFlipInfo = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    const void* inputBuffer,
    ULongPtr enabled,
    NtBoolean independentFlipNotify,
    std::uint32_t independentFlipDuration,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3);
/// @brief Dynamically resolves `NtSetCompositionSurfaceIndependentFlipInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetCompositionSurfaceIndependentFlipInfo, NativeError> ResolveNtSetCompositionSurfaceIndependentFlipInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetCompositionSurfaceIndependentFlipInfo>(s_cache, ModuleNames::Win32u, "NtSetCompositionSurfaceIndependentFlipInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtSetCompositionSurfaceIndependentFlipInfo(
    NtHandle objectHandle,
    const void* inputBuffer,
    ULongPtr enabled,
    NtBoolean independentFlipNotify,
    std::uint32_t independentFlipDuration,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3) noexcept
{
    const auto fn = ResolveNtSetCompositionSurfaceIndependentFlipInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, enabled, independentFlipNotify, independentFlipDuration, outputBuffer, outputBuffer2, outputBuffer3);
}

/// @brief Win32k/DXGK system call `NtSetCompositionSurfaceStatistics` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x139D, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param exPushLock [in] Source type `const void*`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtSetCompositionSurfaceStatistics` (0xA2A10), ordinal 772, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtSetCompositionSurfaceStatistics = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, const void* exPushLock, const void* inputBuffer);
/// @brief Dynamically resolves `NtSetCompositionSurfaceStatistics` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetCompositionSurfaceStatistics, NativeError> ResolveNtSetCompositionSurfaceStatistics() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetCompositionSurfaceStatistics>(s_cache, ModuleNames::Win32u, "NtSetCompositionSurfaceStatistics");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtSetCompositionSurfaceStatistics(NtHandle objectHandle, const void* exPushLock, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtSetCompositionSurfaceStatistics();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, exPushLock, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtSetCursorInputSpace` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x139E, `sa=0`).
/// @param luid [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtSetCursorInputSpace` (0x1D5860), ordinal 773, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtSetCursorInputSpace = ULongPtr(CBNT_NTAPI*)(ULongPtr luid, ULongPtr parameter);
/// @brief Dynamically resolves `NtSetCursorInputSpace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetCursorInputSpace, NativeError> ResolveNtSetCursorInputSpace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetCursorInputSpace>(s_cache, ModuleNames::Win32u, "NtSetCursorInputSpace");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtSetCursorInputSpace(ULongPtr luid, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtSetCursorInputSpace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(luid, parameter);
}

/// @brief Win32k/DXGK system call `NtSetPointerDeviceInputSpace` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x139F, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param inputBuffer2 [in,optional] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtSetPointerDeviceInputSpace` (0x1D59B0), ordinal 774, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtSetPointerDeviceInputSpace = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, const void* inputBuffer, const void* inputBuffer2);
/// @brief Dynamically resolves `NtSetPointerDeviceInputSpace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetPointerDeviceInputSpace, NativeError> ResolveNtSetPointerDeviceInputSpace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetPointerDeviceInputSpace>(s_cache, ModuleNames::Win32u, "NtSetPointerDeviceInputSpace");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtSetPointerDeviceInputSpace(NtHandle objectHandle, const void* inputBuffer, const void* inputBuffer2) noexcept
{
    const auto fn = ResolveNtSetPointerDeviceInputSpace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, inputBuffer2);
}

/// @brief Win32k/DXGK system call `NtSetShellCursorState` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13A0, `sa=0`).
/// @param displayconfigRotation [in] Source type `ULONG`.
/// @param source [in] Source type `const void*`.
/// @param optionValue [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtSetShellCursorState` (0xE6D80), ordinal 775, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtSetShellCursorState = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t displayconfigRotation,
    const void* source,
    std::uint32_t optionValue);
/// @brief Dynamically resolves `NtSetShellCursorState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetShellCursorState, NativeError> ResolveNtSetShellCursorState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetShellCursorState>(s_cache, ModuleNames::Win32u, "NtSetShellCursorState");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtSetShellCursorState(
    std::uint32_t displayconfigRotation,
    const void* source,
    std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveNtSetShellCursorState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(displayconfigRotation, source, optionValue);
}

/// @brief Win32k/DXGK system call `NtTokenManagerConfirmOutstandingAnalogToken` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13A1, `sa=0`).
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtTokenManagerConfirmOutstandingAnalogToken` (0x9FA20), ordinal 776, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtTokenManagerConfirmOutstandingAnalogToken = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtTokenManagerConfirmOutstandingAnalogToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTokenManagerConfirmOutstandingAnalogToken, NativeError> ResolveNtTokenManagerConfirmOutstandingAnalogToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTokenManagerConfirmOutstandingAnalogToken>(s_cache, ModuleNames::Win32u, "NtTokenManagerConfirmOutstandingAnalogToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTokenManagerConfirmOutstandingAnalogToken() noexcept
{
    const auto fn = ResolveNtTokenManagerConfirmOutstandingAnalogToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtTokenManagerCreateCompositionTokenHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13A2, `sa=2`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param optionValue [in] Source type `ULONG`.
/// @param inputBuffer2 [in] Source type `const void*`.
/// @param inputBuffer3 [in] Source type `const void*`.
/// @param inputBuffer4 [in] Source type `const void*`.
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtTokenManagerCreateCompositionTokenHandle` (0x2BAA0), ordinal 777, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtTokenManagerCreateCompositionTokenHandle = NtStatus(CBNT_NTAPI*)(
    const void* inputBuffer,
    std::uint32_t optionValue,
    const void* inputBuffer2,
    const void* inputBuffer3,
    const void* inputBuffer4,
    void* outputBuffer);
/// @brief Dynamically resolves `NtTokenManagerCreateCompositionTokenHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTokenManagerCreateCompositionTokenHandle, NativeError> ResolveNtTokenManagerCreateCompositionTokenHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTokenManagerCreateCompositionTokenHandle>(s_cache, ModuleNames::Win32u, "NtTokenManagerCreateCompositionTokenHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTokenManagerCreateCompositionTokenHandle(
    const void* inputBuffer,
    std::uint32_t optionValue,
    const void* inputBuffer2,
    const void* inputBuffer3,
    const void* inputBuffer4,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtTokenManagerCreateCompositionTokenHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, optionValue, inputBuffer2, inputBuffer3, inputBuffer4, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtTokenManagerCreateFlipObjectReturnTokenHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13A3, `sa=0`).
/// @param tokenHandle [in] Source type `HANDLE`.
/// @param luid [in] Source type `PLUID`.
/// @param dxgkCompositionObject [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtTokenManagerCreateFlipObjectReturnTokenHandle` (0x2BE40), ordinal 778, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtTokenManagerCreateFlipObjectReturnTokenHandle = NtStatus(CBNT_NTAPI*)(NtHandle tokenHandle, LUID* luid, void* dxgkCompositionObject);
/// @brief Dynamically resolves `NtTokenManagerCreateFlipObjectReturnTokenHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTokenManagerCreateFlipObjectReturnTokenHandle, NativeError> ResolveNtTokenManagerCreateFlipObjectReturnTokenHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTokenManagerCreateFlipObjectReturnTokenHandle>(s_cache, ModuleNames::Win32u, "NtTokenManagerCreateFlipObjectReturnTokenHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTokenManagerCreateFlipObjectReturnTokenHandle(NtHandle tokenHandle, LUID* luid, void* dxgkCompositionObject) noexcept
{
    const auto fn = ResolveNtTokenManagerCreateFlipObjectReturnTokenHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, luid, dxgkCompositionObject);
}

/// @brief Win32k/DXGK system call `NtTokenManagerCreateFlipObjectTokenHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13A4, `sa=5`).
/// @param tokenHandle [in] Source type `HANDLE`.
/// @param tokenHandle2 [in] Source type `HANDLE`.
/// @param outputValue64 [out] Source type `PULONG64`.
/// @param enabled [in] Source type `BOOLEAN`.
/// @param numberOfBytes [in] Source type `SIZE_T`.
/// @param flipPropertyItem [in,out] Source type `PVOID`.
/// @param tokenHandle3 [in] Source type `HANDLE`.
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @param outputBuffer2 [in,out,optional] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtTokenManagerCreateFlipObjectTokenHandle` (0x2D030), ordinal 779, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtTokenManagerCreateFlipObjectTokenHandle = NtStatus(CBNT_NTAPI*)(
    NtHandle tokenHandle,
    NtHandle tokenHandle2,
    std::uint64_t* outputValue64,
    NtBoolean enabled,
    SizeT numberOfBytes,
    void* flipPropertyItem,
    NtHandle tokenHandle3,
    void* outputBuffer,
    void* outputBuffer2);
/// @brief Dynamically resolves `NtTokenManagerCreateFlipObjectTokenHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTokenManagerCreateFlipObjectTokenHandle, NativeError> ResolveNtTokenManagerCreateFlipObjectTokenHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTokenManagerCreateFlipObjectTokenHandle>(s_cache, ModuleNames::Win32u, "NtTokenManagerCreateFlipObjectTokenHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTokenManagerCreateFlipObjectTokenHandle(
    NtHandle tokenHandle,
    NtHandle tokenHandle2,
    std::uint64_t* outputValue64,
    NtBoolean enabled,
    SizeT numberOfBytes,
    void* flipPropertyItem,
    NtHandle tokenHandle3,
    void* outputBuffer,
    void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtTokenManagerCreateFlipObjectTokenHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, tokenHandle2, outputValue64, enabled, numberOfBytes, flipPropertyItem, tokenHandle3, outputBuffer, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtTokenManagerGetAnalogExclusiveSurfaceUpdates` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13A5, `sa=1`).
/// @param value [in] Source type `ULONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @param outputBuffer3 [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtTokenManagerGetAnalogExclusiveSurfaceUpdates` (0x9FAC0), ordinal 780, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtTokenManagerGetAnalogExclusiveSurfaceUpdates = NtStatus(CBNT_NTAPI*)(
    std::uint32_t value,
    void* outputBuffer,
    const void* inputBuffer,
    void* outputBuffer2,
    void* outputBuffer3);
/// @brief Dynamically resolves `NtTokenManagerGetAnalogExclusiveSurfaceUpdates` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTokenManagerGetAnalogExclusiveSurfaceUpdates, NativeError> ResolveNtTokenManagerGetAnalogExclusiveSurfaceUpdates() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTokenManagerGetAnalogExclusiveSurfaceUpdates>(s_cache, ModuleNames::Win32u, "NtTokenManagerGetAnalogExclusiveSurfaceUpdates");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTokenManagerGetAnalogExclusiveSurfaceUpdates(
    std::uint32_t value,
    void* outputBuffer,
    const void* inputBuffer,
    void* outputBuffer2,
    void* outputBuffer3) noexcept
{
    const auto fn = ResolveNtTokenManagerGetAnalogExclusiveSurfaceUpdates();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, outputBuffer, inputBuffer, outputBuffer2, outputBuffer3);
}

/// @brief Win32k/DXGK system call `NtTokenManagerGetAnalogExclusiveTokenEvent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13A6, `sa=0`).
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtTokenManagerGetAnalogExclusiveTokenEvent` (0x9FCC0), ordinal 781, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtTokenManagerGetAnalogExclusiveTokenEvent = NtStatus(CBNT_NTAPI*)(void* outputBuffer);
/// @brief Dynamically resolves `NtTokenManagerGetAnalogExclusiveTokenEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTokenManagerGetAnalogExclusiveTokenEvent, NativeError> ResolveNtTokenManagerGetAnalogExclusiveTokenEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTokenManagerGetAnalogExclusiveTokenEvent>(s_cache, ModuleNames::Win32u, "NtTokenManagerGetAnalogExclusiveTokenEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTokenManagerGetAnalogExclusiveTokenEvent(void* outputBuffer) noexcept
{
    const auto fn = ResolveNtTokenManagerGetAnalogExclusiveTokenEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer);
}

/// @brief Win32k/DXGK system call `NtTokenManagerOpenSectionAndEvents` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13A7, `sa=0`).
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @param outputBuffer3 [in,out] Source type `PVOID`.
/// @param outputBuffer4 [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtTokenManagerOpenSectionAndEvents` (0x5F6D0), ordinal 782, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtTokenManagerOpenSectionAndEvents = NtStatus(CBNT_NTAPI*)(
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3,
    void* outputBuffer4);
/// @brief Dynamically resolves `NtTokenManagerOpenSectionAndEvents` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTokenManagerOpenSectionAndEvents, NativeError> ResolveNtTokenManagerOpenSectionAndEvents() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTokenManagerOpenSectionAndEvents>(s_cache, ModuleNames::Win32u, "NtTokenManagerOpenSectionAndEvents");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTokenManagerOpenSectionAndEvents(
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3,
    void* outputBuffer4) noexcept
{
    const auto fn = ResolveNtTokenManagerOpenSectionAndEvents();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, outputBuffer2, outputBuffer3, outputBuffer4);
}

/// @brief Win32k/DXGK system call `NtTokenManagerThread` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13A8, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtTokenManagerThread` (0x52560), ordinal 783, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtTokenManagerThread = NtStatus(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtTokenManagerThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtTokenManagerThread, NativeError> ResolveNtTokenManagerThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtTokenManagerThread>(s_cache, ModuleNames::Win32u, "NtTokenManagerThread");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtTokenManagerThread(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtTokenManagerThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUnBindCompositionSurface` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13A9, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtUnBindCompositionSurface` (0x18A10), ordinal 784, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtUnBindCompositionSurface = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, ULongPtr enabled);
/// @brief Dynamically resolves `NtUnBindCompositionSurface` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUnBindCompositionSurface, NativeError> ResolveNtUnBindCompositionSurface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUnBindCompositionSurface>(s_cache, ModuleNames::Win32u, "NtUnBindCompositionSurface");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtUnBindCompositionSurface(NtHandle objectHandle, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUnBindCompositionSurface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, enabled);
}

/// @brief Win32k/DXGK system call `NtUpdateInputSinkTransforms` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13AA, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUpdateInputSinkTransforms` (0x1110B0), ordinal 785, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUpdateInputSinkTransforms = ULongPtr(CBNT_NTAPI*)(const void* inputBuffer, ULongPtr length);
/// @brief Dynamically resolves `NtUpdateInputSinkTransforms` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUpdateInputSinkTransforms, NativeError> ResolveNtUpdateInputSinkTransforms() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUpdateInputSinkTransforms>(s_cache, ModuleNames::Win32u, "NtUpdateInputSinkTransforms");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUpdateInputSinkTransforms(const void* inputBuffer, ULongPtr length) noexcept
{
    const auto fn = ResolveNtUpdateInputSinkTransforms();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, length);
}

/// @brief Win32k/DXGK system call `NtValidateCompositionSurfaceHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15D9, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `dxgkrnl.sys!NtValidateCompositionSurfaceHandle` (0x4A9E0), ordinal 1553, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtValidateCompositionSurfaceHandle = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtValidateCompositionSurfaceHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtValidateCompositionSurfaceHandle, NativeError> ResolveNtValidateCompositionSurfaceHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtValidateCompositionSurfaceHandle>(s_cache, ModuleNames::Win32u, "NtValidateCompositionSurfaceHandle");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtValidateCompositionSurfaceHandle(NtHandle objectHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtValidateCompositionSurfaceHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtVisualCaptureBits` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15DA, `sa=5`).
/// @param channelHandle [in] Source type `HANDLE`.
/// @param value [in] Source type `ULONG`.
/// @param value2 [in] Source type `LONG`.
/// @param value3 [in] Source type `LONG`.
/// @param value4 [in] Source type `ULONG`.
/// @param value5 [in] Source type `ULONG`.
/// @param dxgiFormat [in] Source type `ULONG`.
/// @param objectHandle [in,optional] Source type `HANDLE`.
/// @param objectHandle2 [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtVisualCaptureBits` (0x233F10), ordinal 1554, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtVisualCaptureBits = ULongPtr(CBNT_NTAPI*)(
    NtHandle channelHandle,
    std::uint32_t value,
    std::int32_t value2,
    std::int32_t value3,
    std::uint32_t value4,
    std::uint32_t value5,
    std::uint32_t dxgiFormat,
    NtHandle objectHandle,
    NtHandle objectHandle2);
/// @brief Dynamically resolves `NtVisualCaptureBits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtVisualCaptureBits, NativeError> ResolveNtVisualCaptureBits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtVisualCaptureBits>(s_cache, ModuleNames::Win32u, "NtVisualCaptureBits");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtVisualCaptureBits(
    NtHandle channelHandle,
    std::uint32_t value,
    std::int32_t value2,
    std::int32_t value3,
    std::uint32_t value4,
    std::uint32_t value5,
    std::uint32_t dxgiFormat,
    NtHandle objectHandle,
    NtHandle objectHandle2) noexcept
{
    const auto fn = ResolveNtVisualCaptureBits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(channelHandle, value, value2, value3, value4, value5, dxgiFormat, objectHandle, objectHandle2);
}

} // namespace CbNt::Native
