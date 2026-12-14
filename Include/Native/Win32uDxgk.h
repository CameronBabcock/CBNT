#pragma once

/// @file Win32uDxgk.h
/// @brief DirectX Graphics Kernel system calls (NtGdiDdDDI*, NtDxgk*, NtFlip*).
/// @note Contains 257 verified W32pServiceTable syscalls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches W32pArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"
#include "Win32uTypes.h"

namespace CbNt::Native
{
/// @brief Win32k/DXGK system call `NtDxgkAcquireExclusiveEngineAccess` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1145, `sa=0`).
/// @param acquireExclusiveEngineAccessData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkAcquireExclusiveEngineAccess` (0x1B4FA0), ordinal 70, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkAcquireExclusiveEngineAccess = NtStatus(CBNT_NTAPI*)(const void* acquireExclusiveEngineAccessData);
/// @brief Dynamically resolves `NtDxgkAcquireExclusiveEngineAccess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkAcquireExclusiveEngineAccess, NativeError> ResolveNtDxgkAcquireExclusiveEngineAccess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkAcquireExclusiveEngineAccess>(s_cache, ModuleNames::Win32u, "NtDxgkAcquireExclusiveEngineAccess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkAcquireExclusiveEngineAccess(const void* acquireExclusiveEngineAccessData) noexcept
{
    const auto fn = ResolveNtDxgkAcquireExclusiveEngineAccess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acquireExclusiveEngineAccessData);
}

/// @brief Win32k/DXGK system call `NtDxgkCancelPresents` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1146, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkCancelPresents` (0x3E8BA0), ordinal 71, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkCancelPresents = NtStatus(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtDxgkCancelPresents` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkCancelPresents, NativeError> ResolveNtDxgkCancelPresents() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkCancelPresents>(s_cache, ModuleNames::Win32u, "NtDxgkCancelPresents");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkCancelPresents(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtDxgkCancelPresents();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtDxgkCheckEngineAccess` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1147, `sa=0`).
/// @param checkEngineAccessData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkCheckEngineAccess` (0x1B51A0), ordinal 72, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkCheckEngineAccess = NtStatus(CBNT_NTAPI*)(const void* checkEngineAccessData);
/// @brief Dynamically resolves `NtDxgkCheckEngineAccess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkCheckEngineAccess, NativeError> ResolveNtDxgkCheckEngineAccess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkCheckEngineAccess>(s_cache, ModuleNames::Win32u, "NtDxgkCheckEngineAccess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkCheckEngineAccess(const void* checkEngineAccessData) noexcept
{
    const auto fn = ResolveNtDxgkCheckEngineAccess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(checkEngineAccessData);
}

/// @brief Win32k/DXGK system call `NtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1148, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCheckSinglePlaneForMultiPlaneOverlaySupport` (0x3F89A0), ordinal 73, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport = NtStatus(CBNT_NTAPI*)(ULongPtr parameter);
/// @brief Dynamically resolves `NtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport, NativeError> ResolveNtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport>(s_cache, ModuleNames::Win32u, "NtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport(ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter);
}

/// @brief Win32k/DXGK system call `NtDxgkConnectDoorbell` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1149, `sa=0`).
/// @param connectDoorbellData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkConnectDoorbell` (0x1FB8F0), ordinal 74, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkConnectDoorbell = NtStatus(CBNT_NTAPI*)(const void* connectDoorbellData);
/// @brief Dynamically resolves `NtDxgkConnectDoorbell` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkConnectDoorbell, NativeError> ResolveNtDxgkConnectDoorbell() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkConnectDoorbell>(s_cache, ModuleNames::Win32u, "NtDxgkConnectDoorbell");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkConnectDoorbell(const void* connectDoorbellData) noexcept
{
    const auto fn = ResolveNtDxgkConnectDoorbell();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(connectDoorbellData);
}

/// @brief Win32k/DXGK system call `NtDxgkCreateDoorbell` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x114A, `sa=0`).
/// @param createDoorbellData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkCreateDoorbell` (0x1FB910), ordinal 75, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkCreateDoorbell = NtStatus(CBNT_NTAPI*)(const void* createDoorbellData);
/// @brief Dynamically resolves `NtDxgkCreateDoorbell` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkCreateDoorbell, NativeError> ResolveNtDxgkCreateDoorbell() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkCreateDoorbell>(s_cache, ModuleNames::Win32u, "NtDxgkCreateDoorbell");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkCreateDoorbell(const void* createDoorbellData) noexcept
{
    const auto fn = ResolveNtDxgkCreateDoorbell();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createDoorbellData);
}

/// @brief Win32k/DXGK system call `NtDxgkCreateNativeFence` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x114B, `sa=0`).
/// @param createNativeFenceData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkCreateNativeFence` (0x216940), ordinal 76, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkCreateNativeFence = NtStatus(CBNT_NTAPI*)(const void* createNativeFenceData);
/// @brief Dynamically resolves `NtDxgkCreateNativeFence` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkCreateNativeFence, NativeError> ResolveNtDxgkCreateNativeFence() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkCreateNativeFence>(s_cache, ModuleNames::Win32u, "NtDxgkCreateNativeFence");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkCreateNativeFence(const void* createNativeFenceData) noexcept
{
    const auto fn = ResolveNtDxgkCreateNativeFence();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createNativeFenceData);
}

/// @brief Win32k/DXGK system call `NtDxgkCreateTrackedWorkload` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x114C, `sa=0`).
/// @param createTrackedWorkloadData [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkCreateTrackedWorkload` (0x221A10), ordinal 77, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkCreateTrackedWorkload = NtStatus(CBNT_NTAPI*)(ULongPtr createTrackedWorkloadData);
/// @brief Dynamically resolves `NtDxgkCreateTrackedWorkload` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkCreateTrackedWorkload, NativeError> ResolveNtDxgkCreateTrackedWorkload() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkCreateTrackedWorkload>(s_cache, ModuleNames::Win32u, "NtDxgkCreateTrackedWorkload");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkCreateTrackedWorkload(ULongPtr createTrackedWorkloadData) noexcept
{
    const auto fn = ResolveNtDxgkCreateTrackedWorkload();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createTrackedWorkloadData);
}

/// @brief Win32k/DXGK system call `NtDxgkDDisplayEnum2` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x114D, `sa=0`).
/// @param dDisplayEnum2Data [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDDisplayEnum2` (0x1E17D0), ordinal 78, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkDDisplayEnum2 = NtStatus(CBNT_NTAPI*)(ULongPtr dDisplayEnum2Data);
/// @brief Dynamically resolves `NtDxgkDDisplayEnum2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkDDisplayEnum2, NativeError> ResolveNtDxgkDDisplayEnum2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkDDisplayEnum2>(s_cache, ModuleNames::Win32u, "NtDxgkDDisplayEnum2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkDDisplayEnum2(ULongPtr dDisplayEnum2Data) noexcept
{
    const auto fn = ResolveNtDxgkDDisplayEnum2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dDisplayEnum2Data);
}

/// @brief Win32k/DXGK system call `NtDxgkDestroyDoorbell` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x114E, `sa=0`).
/// @param destroyDoorbellData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkDestroyDoorbell` (0x1FB930), ordinal 79, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkDestroyDoorbell = NtStatus(CBNT_NTAPI*)(const void* destroyDoorbellData);
/// @brief Dynamically resolves `NtDxgkDestroyDoorbell` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkDestroyDoorbell, NativeError> ResolveNtDxgkDestroyDoorbell() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkDestroyDoorbell>(s_cache, ModuleNames::Win32u, "NtDxgkDestroyDoorbell");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkDestroyDoorbell(const void* destroyDoorbellData) noexcept
{
    const auto fn = ResolveNtDxgkDestroyDoorbell();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destroyDoorbellData);
}

/// @brief Win32k/DXGK system call `NtDxgkDestroyTrackedWorkload` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x114F, `sa=0`).
/// @param dxgtrackedworkload [in,optional] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkDestroyTrackedWorkload` (0x221BE0), ordinal 80, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkDestroyTrackedWorkload = NtStatus(CBNT_NTAPI*)(ULongPtr dxgtrackedworkload);
/// @brief Dynamically resolves `NtDxgkDestroyTrackedWorkload` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkDestroyTrackedWorkload, NativeError> ResolveNtDxgkDestroyTrackedWorkload() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkDestroyTrackedWorkload>(s_cache, ModuleNames::Win32u, "NtDxgkDestroyTrackedWorkload");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkDestroyTrackedWorkload(ULongPtr dxgtrackedworkload) noexcept
{
    const auto fn = ResolveNtDxgkDestroyTrackedWorkload();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dxgtrackedworkload);
}

/// @brief Win32k/DXGK system call `NtDxgkDisableProcessDebugBlobCollection` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1150, `sa=0`).
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkDisableProcessDebugBlobCollection` (0x1B53B0), ordinal 81, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkDisableProcessDebugBlobCollection = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtDxgkDisableProcessDebugBlobCollection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkDisableProcessDebugBlobCollection, NativeError> ResolveNtDxgkDisableProcessDebugBlobCollection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkDisableProcessDebugBlobCollection>(s_cache, ModuleNames::Win32u, "NtDxgkDisableProcessDebugBlobCollection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkDisableProcessDebugBlobCollection() noexcept
{
    const auto fn = ResolveNtDxgkDisableProcessDebugBlobCollection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtDxgkDispMgrOperation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1151, `sa=0`).
/// @param request [in] Source type `const DXGK_DISPLAY_MANAGER_OPERATION_INPUT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDispMgrOperation` (0x4161B0), ordinal 82, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkDispMgrOperation = NtStatus(CBNT_NTAPI*)(const Win32u::DisplayManagerOperationInput* request);
/// @brief Dynamically resolves `NtDxgkDispMgrOperation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkDispMgrOperation, NativeError> ResolveNtDxgkDispMgrOperation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkDispMgrOperation>(s_cache, ModuleNames::Win32u, "NtDxgkDispMgrOperation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkDispMgrOperation(const Win32u::DisplayManagerOperationInput* request) noexcept
{
    const auto fn = ResolveNtDxgkDispMgrOperation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(request);
}

/// @brief Win32k/DXGK system call `NtDxgkDisplayMuxSwitchExecute` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1152, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkDisplayMuxSwitchExecute` (0x1C78B0), ordinal 83, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkDisplayMuxSwitchExecute = NtStatus(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtDxgkDisplayMuxSwitchExecute` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkDisplayMuxSwitchExecute, NativeError> ResolveNtDxgkDisplayMuxSwitchExecute() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkDisplayMuxSwitchExecute>(s_cache, ModuleNames::Win32u, "NtDxgkDisplayMuxSwitchExecute");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkDisplayMuxSwitchExecute(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtDxgkDisplayMuxSwitchExecute();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtDxgkDisplayMuxSwitchFinish` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1153, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkDisplayMuxSwitchFinish` (0x1C7AB0), ordinal 84, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkDisplayMuxSwitchFinish = NtStatus(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtDxgkDisplayMuxSwitchFinish` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkDisplayMuxSwitchFinish, NativeError> ResolveNtDxgkDisplayMuxSwitchFinish() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkDisplayMuxSwitchFinish>(s_cache, ModuleNames::Win32u, "NtDxgkDisplayMuxSwitchFinish");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkDisplayMuxSwitchFinish(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtDxgkDisplayMuxSwitchFinish();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtDxgkDisplayMuxSwitchPrepare` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1154, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkDisplayMuxSwitchPrepare` (0x1C7C80), ordinal 85, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkDisplayMuxSwitchPrepare = NtStatus(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtDxgkDisplayMuxSwitchPrepare` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkDisplayMuxSwitchPrepare, NativeError> ResolveNtDxgkDisplayMuxSwitchPrepare() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkDisplayMuxSwitchPrepare>(s_cache, ModuleNames::Win32u, "NtDxgkDisplayMuxSwitchPrepare");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkDisplayMuxSwitchPrepare(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtDxgkDisplayMuxSwitchPrepare();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtDxgkDisplayPortOperation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1155, `sa=0`).
/// @param displayPortOperationData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkDisplayPortOperation` (0x71D80), ordinal 86, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkDisplayPortOperation = NtStatus(CBNT_NTAPI*)(const void* displayPortOperationData);
/// @brief Dynamically resolves `NtDxgkDisplayPortOperation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkDisplayPortOperation, NativeError> ResolveNtDxgkDisplayPortOperation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkDisplayPortOperation>(s_cache, ModuleNames::Win32u, "NtDxgkDisplayPortOperation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkDisplayPortOperation(const void* displayPortOperationData) noexcept
{
    const auto fn = ResolveNtDxgkDisplayPortOperation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(displayPortOperationData);
}

/// @brief Win32k/DXGK system call `NtDxgkDuplicateHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1156, `sa=0`).
/// @param duplicateHandleData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkDuplicateHandle` (0x2040A0), ordinal 87, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkDuplicateHandle = NtStatus(CBNT_NTAPI*)(const void* duplicateHandleData);
/// @brief Dynamically resolves `NtDxgkDuplicateHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkDuplicateHandle, NativeError> ResolveNtDxgkDuplicateHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkDuplicateHandle>(s_cache, ModuleNames::Win32u, "NtDxgkDuplicateHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkDuplicateHandle(const void* duplicateHandleData) noexcept
{
    const auto fn = ResolveNtDxgkDuplicateHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(duplicateHandleData);
}

/// @brief Win32k/DXGK system call `NtDxgkEnableProcessDebugBlobCollection` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1157, `sa=0`).
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkEnableProcessDebugBlobCollection` (0x1B54E0), ordinal 88, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkEnableProcessDebugBlobCollection = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtDxgkEnableProcessDebugBlobCollection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkEnableProcessDebugBlobCollection, NativeError> ResolveNtDxgkEnableProcessDebugBlobCollection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkEnableProcessDebugBlobCollection>(s_cache, ModuleNames::Win32u, "NtDxgkEnableProcessDebugBlobCollection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkEnableProcessDebugBlobCollection() noexcept
{
    const auto fn = ResolveNtDxgkEnableProcessDebugBlobCollection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtDxgkEnumAdapters3` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1158, `sa=0`).
/// @param enumadapters3 [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkEnumAdapters3` (0x381360), ordinal 89, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkEnumAdapters3 = NtStatus(CBNT_NTAPI*)(void* enumadapters3);
/// @brief Dynamically resolves `NtDxgkEnumAdapters3` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkEnumAdapters3, NativeError> ResolveNtDxgkEnumAdapters3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkEnumAdapters3>(s_cache, ModuleNames::Win32u, "NtDxgkEnumAdapters3");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkEnumAdapters3(void* enumadapters3) noexcept
{
    const auto fn = ResolveNtDxgkEnumAdapters3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enumadapters3);
}

/// @brief Win32k/DXGK system call `NtDxgkEnumProcesses` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1159, `sa=0`).
/// @param enumProcessesData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkEnumProcesses` (0x3CE750), ordinal 90, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkEnumProcesses = NtStatus(CBNT_NTAPI*)(const void* enumProcessesData);
/// @brief Dynamically resolves `NtDxgkEnumProcesses` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkEnumProcesses, NativeError> ResolveNtDxgkEnumProcesses() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkEnumProcesses>(s_cache, ModuleNames::Win32u, "NtDxgkEnumProcesses");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkEnumProcesses(const void* enumProcessesData) noexcept
{
    const auto fn = ResolveNtDxgkEnumProcesses();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enumProcessesData);
}

/// @brief Win32k/DXGK system call `NtDxgkGetAvailableTrackedWorkloadIndex` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x115A, `sa=0`).
/// @param getAvailableTrackedWorkloadIndexData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkGetAvailableTrackedWorkloadIndex` (0x222000), ordinal 91, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkGetAvailableTrackedWorkloadIndex = NtStatus(CBNT_NTAPI*)(const void* getAvailableTrackedWorkloadIndexData);
/// @brief Dynamically resolves `NtDxgkGetAvailableTrackedWorkloadIndex` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkGetAvailableTrackedWorkloadIndex, NativeError> ResolveNtDxgkGetAvailableTrackedWorkloadIndex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkGetAvailableTrackedWorkloadIndex>(s_cache, ModuleNames::Win32u, "NtDxgkGetAvailableTrackedWorkloadIndex");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkGetAvailableTrackedWorkloadIndex(const void* getAvailableTrackedWorkloadIndexData) noexcept
{
    const auto fn = ResolveNtDxgkGetAvailableTrackedWorkloadIndex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getAvailableTrackedWorkloadIndexData);
}

/// @brief Win32k/DXGK system call `NtDxgkGetContextQos` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x115B, `sa=0`).
/// @param getContextQosData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkGetContextQos` (0x1B5620), ordinal 92, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkGetContextQos = NtStatus(CBNT_NTAPI*)(const void* getContextQosData);
/// @brief Dynamically resolves `NtDxgkGetContextQos` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkGetContextQos, NativeError> ResolveNtDxgkGetContextQos() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkGetContextQos>(s_cache, ModuleNames::Win32u, "NtDxgkGetContextQos");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkGetContextQos(const void* getContextQosData) noexcept
{
    const auto fn = ResolveNtDxgkGetContextQos();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getContextQosData);
}

/// @brief Win32k/DXGK system call `NtDxgkGetNativeFenceLogDetail` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x115C, `sa=0`).
/// @param getNativeFenceLogDetailData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkGetNativeFenceLogDetail` (0x1FB950), ordinal 93, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkGetNativeFenceLogDetail = NtStatus(CBNT_NTAPI*)(const void* getNativeFenceLogDetailData);
/// @brief Dynamically resolves `NtDxgkGetNativeFenceLogDetail` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkGetNativeFenceLogDetail, NativeError> ResolveNtDxgkGetNativeFenceLogDetail() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkGetNativeFenceLogDetail>(s_cache, ModuleNames::Win32u, "NtDxgkGetNativeFenceLogDetail");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkGetNativeFenceLogDetail(const void* getNativeFenceLogDetailData) noexcept
{
    const auto fn = ResolveNtDxgkGetNativeFenceLogDetail();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getNativeFenceLogDetailData);
}

/// @brief Win32k/DXGK system call `NtDxgkGetProcessList` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x115D, `sa=0`).
/// @param getProcessListData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkGetProcessList` (0x1C7EC0), ordinal 94, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkGetProcessList = NtStatus(CBNT_NTAPI*)(const void* getProcessListData);
/// @brief Dynamically resolves `NtDxgkGetProcessList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkGetProcessList, NativeError> ResolveNtDxgkGetProcessList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkGetProcessList>(s_cache, ModuleNames::Win32u, "NtDxgkGetProcessList");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkGetProcessList(const void* getProcessListData) noexcept
{
    const auto fn = ResolveNtDxgkGetProcessList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getProcessListData);
}

/// @brief Win32k/DXGK system call `NtDxgkGetProperties` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x115E, `sa=0`).
/// @param getPropertiesData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkGetProperties` (0x2A9170), ordinal 95, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkGetProperties = NtStatus(CBNT_NTAPI*)(const void* getPropertiesData);
/// @brief Dynamically resolves `NtDxgkGetProperties` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkGetProperties, NativeError> ResolveNtDxgkGetProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkGetProperties>(s_cache, ModuleNames::Win32u, "NtDxgkGetProperties");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkGetProperties(const void* getPropertiesData) noexcept
{
    const auto fn = ResolveNtDxgkGetProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getPropertiesData);
}

/// @brief Win32k/DXGK system call `NtDxgkGetTrackedWorkloadStatistics` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x115F, `sa=0`).
/// @param dxgdevice [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkGetTrackedWorkloadStatistics` (0x222350), ordinal 96, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkGetTrackedWorkloadStatistics = NtStatus(CBNT_NTAPI*)(void* dxgdevice);
/// @brief Dynamically resolves `NtDxgkGetTrackedWorkloadStatistics` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkGetTrackedWorkloadStatistics, NativeError> ResolveNtDxgkGetTrackedWorkloadStatistics() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkGetTrackedWorkloadStatistics>(s_cache, ModuleNames::Win32u, "NtDxgkGetTrackedWorkloadStatistics");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkGetTrackedWorkloadStatistics(void* dxgdevice) noexcept
{
    const auto fn = ResolveNtDxgkGetTrackedWorkloadStatistics();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dxgdevice);
}

/// @brief Win32k/DXGK system call `NtDxgkIsFeatureEnabled` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1160, `sa=0`).
/// @param isFeatureEnabledData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkIsFeatureEnabled` (0x43B560), ordinal 97, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkIsFeatureEnabled = NtStatus(CBNT_NTAPI*)(const void* isFeatureEnabledData);
/// @brief Dynamically resolves `NtDxgkIsFeatureEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkIsFeatureEnabled, NativeError> ResolveNtDxgkIsFeatureEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkIsFeatureEnabled>(s_cache, ModuleNames::Win32u, "NtDxgkIsFeatureEnabled");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkIsFeatureEnabled(const void* isFeatureEnabledData) noexcept
{
    const auto fn = ResolveNtDxgkIsFeatureEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(isFeatureEnabledData);
}

/// @brief Win32k/DXGK system call `NtDxgkMapProcessDebugBlob` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1161, `sa=0`).
/// @param mapProcessDebugBlobData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkMapProcessDebugBlob` (0x1B5A70), ordinal 98, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkMapProcessDebugBlob = NtStatus(CBNT_NTAPI*)(const void* mapProcessDebugBlobData);
/// @brief Dynamically resolves `NtDxgkMapProcessDebugBlob` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkMapProcessDebugBlob, NativeError> ResolveNtDxgkMapProcessDebugBlob() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkMapProcessDebugBlob>(s_cache, ModuleNames::Win32u, "NtDxgkMapProcessDebugBlob");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkMapProcessDebugBlob(const void* mapProcessDebugBlobData) noexcept
{
    const auto fn = ResolveNtDxgkMapProcessDebugBlob();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mapProcessDebugBlobData);
}

/// @brief Win32k/DXGK system call `NtDxgkNotifyWorkSubmission` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1162, `sa=0`).
/// @param notifyWorkSubmissionData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkNotifyWorkSubmission` (0x1FB970), ordinal 99, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkNotifyWorkSubmission = NtStatus(CBNT_NTAPI*)(const void* notifyWorkSubmissionData);
/// @brief Dynamically resolves `NtDxgkNotifyWorkSubmission` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkNotifyWorkSubmission, NativeError> ResolveNtDxgkNotifyWorkSubmission() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkNotifyWorkSubmission>(s_cache, ModuleNames::Win32u, "NtDxgkNotifyWorkSubmission");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkNotifyWorkSubmission(const void* notifyWorkSubmissionData) noexcept
{
    const auto fn = ResolveNtDxgkNotifyWorkSubmission();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(notifyWorkSubmissionData);
}

/// @brief Win32k/DXGK system call `NtDxgkOpenNativeFenceFromNtHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1163, `sa=0`).
/// @param openNativeFenceFromNtHandleData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkOpenNativeFenceFromNtHandle` (0x2043A0), ordinal 100, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkOpenNativeFenceFromNtHandle = NtStatus(CBNT_NTAPI*)(const void* openNativeFenceFromNtHandleData);
/// @brief Dynamically resolves `NtDxgkOpenNativeFenceFromNtHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkOpenNativeFenceFromNtHandle, NativeError> ResolveNtDxgkOpenNativeFenceFromNtHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkOpenNativeFenceFromNtHandle>(s_cache, ModuleNames::Win32u, "NtDxgkOpenNativeFenceFromNtHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkOpenNativeFenceFromNtHandle(const void* openNativeFenceFromNtHandleData) noexcept
{
    const auto fn = ResolveNtDxgkOpenNativeFenceFromNtHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openNativeFenceFromNtHandleData);
}

/// @brief Win32k/DXGK system call `NtDxgkOutputDuplPresentToHwQueue` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1164, `sa=0`).
/// @param outputDuplPresentToHwQueueData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkOutputDuplPresentToHwQueue` (0x33F230), ordinal 101, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkOutputDuplPresentToHwQueue = NtStatus(CBNT_NTAPI*)(const void* outputDuplPresentToHwQueueData);
/// @brief Dynamically resolves `NtDxgkOutputDuplPresentToHwQueue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkOutputDuplPresentToHwQueue, NativeError> ResolveNtDxgkOutputDuplPresentToHwQueue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkOutputDuplPresentToHwQueue>(s_cache, ModuleNames::Win32u, "NtDxgkOutputDuplPresentToHwQueue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkOutputDuplPresentToHwQueue(const void* outputDuplPresentToHwQueueData) noexcept
{
    const auto fn = ResolveNtDxgkOutputDuplPresentToHwQueue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputDuplPresentToHwQueueData);
}

/// @brief Win32k/DXGK system call `NtDxgkPinResources` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1165, `sa=0`).
/// @param pinResourcesData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkPinResources` (0x3541B0), ordinal 102, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkPinResources = NtStatus(CBNT_NTAPI*)(const void* pinResourcesData);
/// @brief Dynamically resolves `NtDxgkPinResources` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkPinResources, NativeError> ResolveNtDxgkPinResources() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkPinResources>(s_cache, ModuleNames::Win32u, "NtDxgkPinResources");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkPinResources(const void* pinResourcesData) noexcept
{
    const auto fn = ResolveNtDxgkPinResources();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pinResourcesData);
}

/// @brief Win32k/DXGK system call `NtDxgkRegisterVailProcess` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1166, `sa=0`).
/// @param registerVailProcessData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkRegisterVailProcess` (0x226EB0), ordinal 103, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkRegisterVailProcess = NtStatus(CBNT_NTAPI*)(const void* registerVailProcessData);
/// @brief Dynamically resolves `NtDxgkRegisterVailProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkRegisterVailProcess, NativeError> ResolveNtDxgkRegisterVailProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkRegisterVailProcess>(s_cache, ModuleNames::Win32u, "NtDxgkRegisterVailProcess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkRegisterVailProcess(const void* registerVailProcessData) noexcept
{
    const auto fn = ResolveNtDxgkRegisterVailProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(registerVailProcessData);
}

/// @brief Win32k/DXGK system call `NtDxgkResetTrackedWorkloadStatistics` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1167, `sa=0`).
/// @param dxgdevice [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkResetTrackedWorkloadStatistics` (0x222680), ordinal 104, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkResetTrackedWorkloadStatistics = NtStatus(CBNT_NTAPI*)(void* dxgdevice);
/// @brief Dynamically resolves `NtDxgkResetTrackedWorkloadStatistics` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkResetTrackedWorkloadStatistics, NativeError> ResolveNtDxgkResetTrackedWorkloadStatistics() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkResetTrackedWorkloadStatistics>(s_cache, ModuleNames::Win32u, "NtDxgkResetTrackedWorkloadStatistics");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkResetTrackedWorkloadStatistics(void* dxgdevice) noexcept
{
    const auto fn = ResolveNtDxgkResetTrackedWorkloadStatistics();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dxgdevice);
}

/// @brief Win32k/DXGK system call `NtDxgkSetContextQosOverride` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1168, `sa=0`).
/// @param setContextQosOverrideData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkSetContextQosOverride` (0x1B5CE0), ordinal 105, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkSetContextQosOverride = NtStatus(CBNT_NTAPI*)(const void* setContextQosOverrideData);
/// @brief Dynamically resolves `NtDxgkSetContextQosOverride` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkSetContextQosOverride, NativeError> ResolveNtDxgkSetContextQosOverride() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkSetContextQosOverride>(s_cache, ModuleNames::Win32u, "NtDxgkSetContextQosOverride");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkSetContextQosOverride(const void* setContextQosOverrideData) noexcept
{
    const auto fn = ResolveNtDxgkSetContextQosOverride();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setContextQosOverrideData);
}

/// @brief Win32k/DXGK system call `NtDxgkSetProperties` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1169, `sa=0`).
/// @param getPropertiesData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkSetProperties` (0x2A7F10), ordinal 106, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkSetProperties = NtStatus(CBNT_NTAPI*)(const void* getPropertiesData);
/// @brief Dynamically resolves `NtDxgkSetProperties` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkSetProperties, NativeError> ResolveNtDxgkSetProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkSetProperties>(s_cache, ModuleNames::Win32u, "NtDxgkSetProperties");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkSetProperties(const void* getPropertiesData) noexcept
{
    const auto fn = ResolveNtDxgkSetProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getPropertiesData);
}

/// @brief Win32k/DXGK system call `NtDxgkSubmitPresentBltToHwQueue` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x116A, `sa=0`).
/// @param reserved1 [in] Source type `ULONG_PTR`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `dxgkrnl.sys!DxgkSubmitPresentBltToHwQueue` (0x1D54B0) [ICF-folded with `DxgkDestroyHwContext`], ordinal 107, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkSubmitPresentBltToHwQueue = NtStatus(CBNT_NTAPI*)(ULongPtr reserved1);
/// @brief Dynamically resolves `NtDxgkSubmitPresentBltToHwQueue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkSubmitPresentBltToHwQueue, NativeError> ResolveNtDxgkSubmitPresentBltToHwQueue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkSubmitPresentBltToHwQueue>(s_cache, ModuleNames::Win32u, "NtDxgkSubmitPresentBltToHwQueue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkSubmitPresentBltToHwQueue(ULongPtr reserved1) noexcept
{
    const auto fn = ResolveNtDxgkSubmitPresentBltToHwQueue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reserved1);
}

/// @brief Win32k/DXGK system call `NtDxgkSubmitPresentToHwQueue` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x116B, `sa=0`).
/// @param submitPresentToHwQueueData [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSubmitPresentToHwQueue` (0x3B3D70), ordinal 108, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkSubmitPresentToHwQueue = NtStatus(CBNT_NTAPI*)(ULongPtr submitPresentToHwQueueData);
/// @brief Dynamically resolves `NtDxgkSubmitPresentToHwQueue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkSubmitPresentToHwQueue, NativeError> ResolveNtDxgkSubmitPresentToHwQueue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkSubmitPresentToHwQueue>(s_cache, ModuleNames::Win32u, "NtDxgkSubmitPresentToHwQueue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkSubmitPresentToHwQueue(ULongPtr submitPresentToHwQueueData) noexcept
{
    const auto fn = ResolveNtDxgkSubmitPresentToHwQueue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(submitPresentToHwQueueData);
}

/// @brief Win32k/DXGK system call `NtDxgkUnmapProcessDebugBlob` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x116C, `sa=0`).
/// @param unmapProcessDebugBlobData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkUnmapProcessDebugBlob` (0x1B6110), ordinal 109, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkUnmapProcessDebugBlob = NtStatus(CBNT_NTAPI*)(const void* unmapProcessDebugBlobData);
/// @brief Dynamically resolves `NtDxgkUnmapProcessDebugBlob` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkUnmapProcessDebugBlob, NativeError> ResolveNtDxgkUnmapProcessDebugBlob() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkUnmapProcessDebugBlob>(s_cache, ModuleNames::Win32u, "NtDxgkUnmapProcessDebugBlob");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkUnmapProcessDebugBlob(const void* unmapProcessDebugBlobData) noexcept
{
    const auto fn = ResolveNtDxgkUnmapProcessDebugBlob();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unmapProcessDebugBlobData);
}

/// @brief Win32k/DXGK system call `NtDxgkUnpinResources` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x116D, `sa=0`).
/// @param unpinResourcesData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkUnpinResources` (0x3CD1B0), ordinal 110, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkUnpinResources = NtStatus(CBNT_NTAPI*)(const void* unpinResourcesData);
/// @brief Dynamically resolves `NtDxgkUnpinResources` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkUnpinResources, NativeError> ResolveNtDxgkUnpinResources() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkUnpinResources>(s_cache, ModuleNames::Win32u, "NtDxgkUnpinResources");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkUnpinResources(const void* unpinResourcesData) noexcept
{
    const auto fn = ResolveNtDxgkUnpinResources();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unpinResourcesData);
}

/// @brief Win32k/DXGK system call `NtDxgkUpdateTrackedWorkload` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x116E, `sa=0`).
/// @param updateTrackedWorkloadData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkUpdateTrackedWorkload` (0x222880), ordinal 111, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkUpdateTrackedWorkload = NtStatus(CBNT_NTAPI*)(const void* updateTrackedWorkloadData);
/// @brief Dynamically resolves `NtDxgkUpdateTrackedWorkload` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkUpdateTrackedWorkload, NativeError> ResolveNtDxgkUpdateTrackedWorkload() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkUpdateTrackedWorkload>(s_cache, ModuleNames::Win32u, "NtDxgkUpdateTrackedWorkload");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkUpdateTrackedWorkload(const void* updateTrackedWorkloadData) noexcept
{
    const auto fn = ResolveNtDxgkUpdateTrackedWorkload();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(updateTrackedWorkloadData);
}

/// @brief Win32k/DXGK system call `NtDxgkVailConnect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x116F, `sa=0`).
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkVailConnect` (0x227290), ordinal 112, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkVailConnect = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtDxgkVailConnect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkVailConnect, NativeError> ResolveNtDxgkVailConnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkVailConnect>(s_cache, ModuleNames::Win32u, "NtDxgkVailConnect");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkVailConnect() noexcept
{
    const auto fn = ResolveNtDxgkVailConnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtDxgkVailDisconnect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1170, `sa=0`).
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkVailDisconnect` (0x227820), ordinal 113, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkVailDisconnect = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtDxgkVailDisconnect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkVailDisconnect, NativeError> ResolveNtDxgkVailDisconnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkVailDisconnect>(s_cache, ModuleNames::Win32u, "NtDxgkVailDisconnect");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkVailDisconnect() noexcept
{
    const auto fn = ResolveNtDxgkVailDisconnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtDxgkVailPromoteCompositionSurface` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1171, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtDxgkVailPromoteCompositionSurface` (0x227C30), ordinal 114, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtDxgkVailPromoteCompositionSurface = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, void* outputPointer);
/// @brief Dynamically resolves `NtDxgkVailPromoteCompositionSurface` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDxgkVailPromoteCompositionSurface, NativeError> ResolveNtDxgkVailPromoteCompositionSurface() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDxgkVailPromoteCompositionSurface>(s_cache, ModuleNames::Win32u, "NtDxgkVailPromoteCompositionSurface");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDxgkVailPromoteCompositionSurface(NtHandle objectHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveNtDxgkVailPromoteCompositionSurface();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, outputPointer);
}

/// @brief Win32k/DXGK system call `NtFlipObjectAddContent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1173, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param numberOfBytes [in] Source type `SIZE_T`.
/// @param flipPropertyItem [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectAddContent` (0x59430), ordinal 116, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectAddContent = NtStatus(CBNT_NTAPI*)(
    NtHandle objectHandle,
    const void* inputBuffer,
    SizeT numberOfBytes,
    void* flipPropertyItem);
/// @brief Dynamically resolves `NtFlipObjectAddContent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectAddContent, NativeError> ResolveNtFlipObjectAddContent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectAddContent>(s_cache, ModuleNames::Win32u, "NtFlipObjectAddContent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectAddContent(
    NtHandle objectHandle,
    const void* inputBuffer,
    SizeT numberOfBytes,
    void* flipPropertyItem) noexcept
{
    const auto fn = ResolveNtFlipObjectAddContent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, numberOfBytes, flipPropertyItem);
}

/// @brief Win32k/DXGK system call `NtFlipObjectAddPoolBuffer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1174, `sa=2`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param objectHandle2 [in] Source type `HANDLE`.
/// @param luid [in,out] Source type `PLUID`.
/// @param numberOfBytes [in] Source type `SIZE_T`.
/// @param flipPropertyItem [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectAddPoolBuffer` (0x53770), ordinal 117, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectAddPoolBuffer = NtStatus(CBNT_NTAPI*)(
    NtHandle objectHandle,
    const void* inputBuffer,
    NtHandle objectHandle2,
    LUID* luid,
    SizeT numberOfBytes,
    void* flipPropertyItem);
/// @brief Dynamically resolves `NtFlipObjectAddPoolBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectAddPoolBuffer, NativeError> ResolveNtFlipObjectAddPoolBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectAddPoolBuffer>(s_cache, ModuleNames::Win32u, "NtFlipObjectAddPoolBuffer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectAddPoolBuffer(
    NtHandle objectHandle,
    const void* inputBuffer,
    NtHandle objectHandle2,
    LUID* luid,
    SizeT numberOfBytes,
    void* flipPropertyItem) noexcept
{
    const auto fn = ResolveNtFlipObjectAddPoolBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, objectHandle2, luid, numberOfBytes, flipPropertyItem);
}

/// @brief Win32k/DXGK system call `NtFlipObjectConsumerAcquirePresent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1175, `sa=1`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param enabled2 [in,optional] Source type `ULONG_PTR`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectConsumerAcquirePresent` (0x62B70), ordinal 118, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectConsumerAcquirePresent = NtStatus(CBNT_NTAPI*)(
    NtHandle objectHandle,
    ULongPtr enabled,
    ULongPtr enabled2,
    void* outputBuffer,
    void* outputBuffer2);
/// @brief Dynamically resolves `NtFlipObjectConsumerAcquirePresent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectConsumerAcquirePresent, NativeError> ResolveNtFlipObjectConsumerAcquirePresent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectConsumerAcquirePresent>(s_cache, ModuleNames::Win32u, "NtFlipObjectConsumerAcquirePresent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectConsumerAcquirePresent(
    NtHandle objectHandle,
    ULongPtr enabled,
    ULongPtr enabled2,
    void* outputBuffer,
    void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtFlipObjectConsumerAcquirePresent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, enabled, enabled2, outputBuffer, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtFlipObjectConsumerAdjustUsageReference` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1176, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectConsumerAdjustUsageReference` (0xA3DB0), ordinal 119, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectConsumerAdjustUsageReference = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, const void* inputBuffer, ULongPtr enabled);
/// @brief Dynamically resolves `NtFlipObjectConsumerAdjustUsageReference` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectConsumerAdjustUsageReference, NativeError> ResolveNtFlipObjectConsumerAdjustUsageReference() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectConsumerAdjustUsageReference>(s_cache, ModuleNames::Win32u, "NtFlipObjectConsumerAdjustUsageReference");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectConsumerAdjustUsageReference(NtHandle objectHandle, const void* inputBuffer, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtFlipObjectConsumerAdjustUsageReference();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, enabled);
}

/// @brief Win32k/DXGK system call `NtFlipObjectConsumerBeginProcessPresent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1177, `sa=0`).
/// @param processHandle [in] Source type `HANDLE`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectConsumerBeginProcessPresent` (0x217B0), ordinal 120, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectConsumerBeginProcessPresent = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, void* outputBuffer, void* outputBuffer2);
/// @brief Dynamically resolves `NtFlipObjectConsumerBeginProcessPresent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectConsumerBeginProcessPresent, NativeError> ResolveNtFlipObjectConsumerBeginProcessPresent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectConsumerBeginProcessPresent>(s_cache, ModuleNames::Win32u, "NtFlipObjectConsumerBeginProcessPresent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectConsumerBeginProcessPresent(NtHandle processHandle, void* outputBuffer, void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtFlipObjectConsumerBeginProcessPresent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, outputBuffer, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtFlipObjectConsumerEndProcessPresent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1178, `sa=0`).
/// @param processHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectConsumerEndProcessPresent` (0x21FB0), ordinal 121, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectConsumerEndProcessPresent = NtStatus(CBNT_NTAPI*)(NtHandle processHandle);
/// @brief Dynamically resolves `NtFlipObjectConsumerEndProcessPresent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectConsumerEndProcessPresent, NativeError> ResolveNtFlipObjectConsumerEndProcessPresent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectConsumerEndProcessPresent>(s_cache, ModuleNames::Win32u, "NtFlipObjectConsumerEndProcessPresent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectConsumerEndProcessPresent(NtHandle processHandle) noexcept
{
    const auto fn = ResolveNtFlipObjectConsumerEndProcessPresent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle);
}

/// @brief Win32k/DXGK system call `NtFlipObjectConsumerPostMessage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1179, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param numberOfBytes [in] Source type `SIZE_T`.
/// @param flipPropertyItem [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectConsumerPostMessage` (0x523D0), ordinal 122, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectConsumerPostMessage = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, SizeT numberOfBytes, void* flipPropertyItem);
/// @brief Dynamically resolves `NtFlipObjectConsumerPostMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectConsumerPostMessage, NativeError> ResolveNtFlipObjectConsumerPostMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectConsumerPostMessage>(s_cache, ModuleNames::Win32u, "NtFlipObjectConsumerPostMessage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectConsumerPostMessage(NtHandle objectHandle, SizeT numberOfBytes, void* flipPropertyItem) noexcept
{
    const auto fn = ResolveNtFlipObjectConsumerPostMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, numberOfBytes, flipPropertyItem);
}

/// @brief Win32k/DXGK system call `NtFlipObjectConsumerQueryBufferInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x117A, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputValue64 [in,out] Source type `PULONG64`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectConsumerQueryBufferInfo` (0x60C90), ordinal 123, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectConsumerQueryBufferInfo = NtStatus(CBNT_NTAPI*)(
    NtHandle objectHandle,
    const void* inputBuffer,
    void* outputBuffer,
    std::uint64_t* outputValue64);
/// @brief Dynamically resolves `NtFlipObjectConsumerQueryBufferInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectConsumerQueryBufferInfo, NativeError> ResolveNtFlipObjectConsumerQueryBufferInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectConsumerQueryBufferInfo>(s_cache, ModuleNames::Win32u, "NtFlipObjectConsumerQueryBufferInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectConsumerQueryBufferInfo(
    NtHandle objectHandle,
    const void* inputBuffer,
    void* outputBuffer,
    std::uint64_t* outputValue64) noexcept
{
    const auto fn = ResolveNtFlipObjectConsumerQueryBufferInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, outputBuffer, outputValue64);
}

/// @brief Win32k/DXGK system call `NtFlipObjectCreate` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x117B, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param handle [in,optional] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectCreate` (0xA3EA0), ordinal 124, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectCreate = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, NtHandle handle);
/// @brief Dynamically resolves `NtFlipObjectCreate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectCreate, NativeError> ResolveNtFlipObjectCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectCreate>(s_cache, ModuleNames::Win32u, "NtFlipObjectCreate");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectCreate(NtHandle objectHandle, NtHandle handle) noexcept
{
    const auto fn = ResolveNtFlipObjectCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, handle);
}

/// @brief Win32k/DXGK system call `NtFlipObjectDisconnectEndpoint` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x117C, `sa=0`).
/// @param objectHandle [in,optional] Source type `HANDLE`.
/// @param enabled [in,optional] Source type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectDisconnectEndpoint` (0x590E0), ordinal 125, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectDisconnectEndpoint = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, std::uint32_t enabled);
/// @brief Dynamically resolves `NtFlipObjectDisconnectEndpoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectDisconnectEndpoint, NativeError> ResolveNtFlipObjectDisconnectEndpoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectDisconnectEndpoint>(s_cache, ModuleNames::Win32u, "NtFlipObjectDisconnectEndpoint");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectDisconnectEndpoint(NtHandle objectHandle, std::uint32_t enabled) noexcept
{
    const auto fn = ResolveNtFlipObjectDisconnectEndpoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, enabled);
}

/// @brief Win32k/DXGK system call `NtFlipObjectEnablePresentStatisticsType` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x117D, `sa=0`).
/// @param flipManagerHandle [in,optional] Source type `HANDLE`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param enabled [in] Source type `UCHAR`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectEnablePresentStatisticsType` (0xA3F70), ordinal 126, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectEnablePresentStatisticsType = NtStatus(CBNT_NTAPI*)(NtHandle flipManagerHandle, ULongPtr length, std::uint8_t enabled);
/// @brief Dynamically resolves `NtFlipObjectEnablePresentStatisticsType` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectEnablePresentStatisticsType, NativeError> ResolveNtFlipObjectEnablePresentStatisticsType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectEnablePresentStatisticsType>(s_cache, ModuleNames::Win32u, "NtFlipObjectEnablePresentStatisticsType");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectEnablePresentStatisticsType(NtHandle flipManagerHandle, ULongPtr length, std::uint8_t enabled) noexcept
{
    const auto fn = ResolveNtFlipObjectEnablePresentStatisticsType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flipManagerHandle, length, enabled);
}

/// @brief Win32k/DXGK system call `NtFlipObjectOpen` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x117E, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputBuffer2 [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectOpen` (0x56AC0), ordinal 127, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectOpen = NtStatus(CBNT_NTAPI*)(
    NtHandle objectHandle,
    ULongPtr enabled,
    void* outputBuffer,
    void* outputBuffer2);
/// @brief Dynamically resolves `NtFlipObjectOpen` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectOpen, NativeError> ResolveNtFlipObjectOpen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectOpen>(s_cache, ModuleNames::Win32u, "NtFlipObjectOpen");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectOpen(
    NtHandle objectHandle,
    ULongPtr enabled,
    void* outputBuffer,
    void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtFlipObjectOpen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, enabled, outputBuffer, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtFlipObjectPresentCancel` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x117F, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputValue64 [out,optional] Source type `PULONG64`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectPresentCancel` (0xA4040), ordinal 128, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectPresentCancel = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, std::uint64_t* outputValue64);
/// @brief Dynamically resolves `NtFlipObjectPresentCancel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectPresentCancel, NativeError> ResolveNtFlipObjectPresentCancel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectPresentCancel>(s_cache, ModuleNames::Win32u, "NtFlipObjectPresentCancel");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectPresentCancel(NtHandle objectHandle, std::uint64_t* outputValue64) noexcept
{
    const auto fn = ResolveNtFlipObjectPresentCancel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, outputValue64);
}

/// @brief Win32k/DXGK system call `NtFlipObjectQueryBufferAvailableEvent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1180, `sa=0`).
/// @param eventHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputValue64 [in,out] Source type `PULONG64`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectQueryBufferAvailableEvent` (0x576E0), ordinal 129, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectQueryBufferAvailableEvent = NtStatus(CBNT_NTAPI*)(
    NtHandle eventHandle,
    const void* inputBuffer,
    std::uint64_t* outputValue64);
/// @brief Dynamically resolves `NtFlipObjectQueryBufferAvailableEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectQueryBufferAvailableEvent, NativeError> ResolveNtFlipObjectQueryBufferAvailableEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectQueryBufferAvailableEvent>(s_cache, ModuleNames::Win32u, "NtFlipObjectQueryBufferAvailableEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectQueryBufferAvailableEvent(
    NtHandle eventHandle,
    const void* inputBuffer,
    std::uint64_t* outputValue64) noexcept
{
    const auto fn = ResolveNtFlipObjectQueryBufferAvailableEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventHandle, inputBuffer, outputValue64);
}

/// @brief Win32k/DXGK system call `NtFlipObjectQueryEndpointConnected` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1181, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectQueryEndpointConnected` (0x1D990), ordinal 130, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectQueryEndpointConnected = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, ULongPtr enabled, void* outputBuffer);
/// @brief Dynamically resolves `NtFlipObjectQueryEndpointConnected` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectQueryEndpointConnected, NativeError> ResolveNtFlipObjectQueryEndpointConnected() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectQueryEndpointConnected>(s_cache, ModuleNames::Win32u, "NtFlipObjectQueryEndpointConnected");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectQueryEndpointConnected(NtHandle objectHandle, ULongPtr enabled, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtFlipObjectQueryEndpointConnected();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, enabled, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtFlipObjectQueryLostEvent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1182, `sa=0`).
/// @param handle [in] Source type `HANDLE`.
/// @param handle2 [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectQueryLostEvent` (0xA4130), ordinal 131, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectQueryLostEvent = NtStatus(CBNT_NTAPI*)(NtHandle handle, NtHandle handle2);
/// @brief Dynamically resolves `NtFlipObjectQueryLostEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectQueryLostEvent, NativeError> ResolveNtFlipObjectQueryLostEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectQueryLostEvent>(s_cache, ModuleNames::Win32u, "NtFlipObjectQueryLostEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectQueryLostEvent(NtHandle handle, NtHandle handle2) noexcept
{
    const auto fn = ResolveNtFlipObjectQueryLostEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, handle2);
}

/// @brief Win32k/DXGK system call `NtFlipObjectQueryNextMessageToProducer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1183, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectQueryNextMessageToProducer` (0x1EE50), ordinal 132, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectQueryNextMessageToProducer = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtFlipObjectQueryNextMessageToProducer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectQueryNextMessageToProducer, NativeError> ResolveNtFlipObjectQueryNextMessageToProducer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectQueryNextMessageToProducer>(s_cache, ModuleNames::Win32u, "NtFlipObjectQueryNextMessageToProducer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectQueryNextMessageToProducer(NtHandle objectHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtFlipObjectQueryNextMessageToProducer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtFlipObjectReadNextMessageToProducer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1184, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param exPushLock [in,out] Source type `PVOID`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectReadNextMessageToProducer` (0x1E630), ordinal 133, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectReadNextMessageToProducer = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, void* exPushLock, void* outputBuffer);
/// @brief Dynamically resolves `NtFlipObjectReadNextMessageToProducer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectReadNextMessageToProducer, NativeError> ResolveNtFlipObjectReadNextMessageToProducer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectReadNextMessageToProducer>(s_cache, ModuleNames::Win32u, "NtFlipObjectReadNextMessageToProducer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectReadNextMessageToProducer(NtHandle objectHandle, void* exPushLock, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtFlipObjectReadNextMessageToProducer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, exPushLock, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtFlipObjectRemoveContent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1185, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectRemoveContent` (0x5A6B0), ordinal 134, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectRemoveContent = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, const void* inputBuffer);
/// @brief Dynamically resolves `NtFlipObjectRemoveContent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectRemoveContent, NativeError> ResolveNtFlipObjectRemoveContent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectRemoveContent>(s_cache, ModuleNames::Win32u, "NtFlipObjectRemoveContent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectRemoveContent(NtHandle objectHandle, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtFlipObjectRemoveContent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtFlipObjectRemovePoolBuffer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1186, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectRemovePoolBuffer` (0xA4260), ordinal 135, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectRemovePoolBuffer = NtStatus(CBNT_NTAPI*)(NtHandle objectHandle, const void* inputBuffer);
/// @brief Dynamically resolves `NtFlipObjectRemovePoolBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectRemovePoolBuffer, NativeError> ResolveNtFlipObjectRemovePoolBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectRemovePoolBuffer>(s_cache, ModuleNames::Win32u, "NtFlipObjectRemovePoolBuffer");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectRemovePoolBuffer(NtHandle objectHandle, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtFlipObjectRemovePoolBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtFlipObjectSetContent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1187, `sa=1`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param inputBuffer2 [in,optional] Source type `const void*`.
/// @param numberOfBytes [in,optional] Source type `SIZE_T`.
/// @param flipPropertyItem [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtFlipObjectSetContent` (0x1E790), ordinal 136, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtFlipObjectSetContent = NtStatus(CBNT_NTAPI*)(
    NtHandle objectHandle,
    const void* inputBuffer,
    const void* inputBuffer2,
    SizeT numberOfBytes,
    void* flipPropertyItem);
/// @brief Dynamically resolves `NtFlipObjectSetContent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFlipObjectSetContent, NativeError> ResolveNtFlipObjectSetContent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFlipObjectSetContent>(s_cache, ModuleNames::Win32u, "NtFlipObjectSetContent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFlipObjectSetContent(
    NtHandle objectHandle,
    const void* inputBuffer,
    const void* inputBuffer2,
    SizeT numberOfBytes,
    void* flipPropertyItem) noexcept
{
    const auto fn = ResolveNtFlipObjectSetContent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, inputBuffer2, numberOfBytes, flipPropertyItem);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIAbandonSwapChain` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11B5, `sa=0`).
/// @param abandonSwapChainData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkAbandonSwapChain` (0x21E400), ordinal 204, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIAbandonSwapChain = NtStatus(CBNT_NTAPI*)(const void* abandonSwapChainData);
/// @brief Dynamically resolves `NtGdiDdDDIAbandonSwapChain` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIAbandonSwapChain, NativeError> ResolveNtGdiDdDDIAbandonSwapChain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIAbandonSwapChain>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIAbandonSwapChain");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIAbandonSwapChain(const void* abandonSwapChainData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIAbandonSwapChain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(abandonSwapChainData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIAcquireKeyedMutex` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11B6, `sa=0`).
/// @param acquireKeyedMutexData [in,out] Source type `D3DKMT_ACQUIREKEYEDMUTEX*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkAcquireKeyedMutex` (0x215B70), ordinal 205, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIAcquireKeyedMutex = NtStatus(CBNT_NTAPI*)(void* acquireKeyedMutexData);
/// @brief Dynamically resolves `NtGdiDdDDIAcquireKeyedMutex` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIAcquireKeyedMutex, NativeError> ResolveNtGdiDdDDIAcquireKeyedMutex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIAcquireKeyedMutex>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIAcquireKeyedMutex");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIAcquireKeyedMutex(void* acquireKeyedMutexData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIAcquireKeyedMutex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acquireKeyedMutexData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIAcquireKeyedMutex2` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11B7, `sa=0`).
/// @param acquireKeyedMutexData [in,out] Source type `D3DKMT_ACQUIREKEYEDMUTEX*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkAcquireKeyedMutex2` (0x343F90), ordinal 206, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIAcquireKeyedMutex2 = NtStatus(CBNT_NTAPI*)(void* acquireKeyedMutexData);
/// @brief Dynamically resolves `NtGdiDdDDIAcquireKeyedMutex2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIAcquireKeyedMutex2, NativeError> ResolveNtGdiDdDDIAcquireKeyedMutex2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIAcquireKeyedMutex2>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIAcquireKeyedMutex2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIAcquireKeyedMutex2(void* acquireKeyedMutexData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIAcquireKeyedMutex2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acquireKeyedMutexData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIAcquireSwapChain` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11B8, `sa=0`).
/// @param acquireSwapChainData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkAcquireSwapChain` (0x443730), ordinal 207, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIAcquireSwapChain = NtStatus(CBNT_NTAPI*)(const void* acquireSwapChainData);
/// @brief Dynamically resolves `NtGdiDdDDIAcquireSwapChain` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIAcquireSwapChain, NativeError> ResolveNtGdiDdDDIAcquireSwapChain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIAcquireSwapChain>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIAcquireSwapChain");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIAcquireSwapChain(const void* acquireSwapChainData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIAcquireSwapChain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acquireSwapChainData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIAddSurfaceToSwapChain` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11B9, `sa=0`).
/// @param addSurfaceToSwapChainData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkAddSurfaceToSwapChain` (0x21E5D0), ordinal 208, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIAddSurfaceToSwapChain = NtStatus(CBNT_NTAPI*)(const void* addSurfaceToSwapChainData);
/// @brief Dynamically resolves `NtGdiDdDDIAddSurfaceToSwapChain` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIAddSurfaceToSwapChain, NativeError> ResolveNtGdiDdDDIAddSurfaceToSwapChain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIAddSurfaceToSwapChain>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIAddSurfaceToSwapChain");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIAddSurfaceToSwapChain(const void* addSurfaceToSwapChainData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIAddSurfaceToSwapChain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(addSurfaceToSwapChainData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIAdjustFullscreenGamma` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11BA, `sa=0`).
/// @param adjustFullscreenGammaData [in] Source type `D3DKMT_ADJUSTFULLSCREENGAMMA*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkAdjustFullscreenGamma` (0x1C2EF0), ordinal 209, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIAdjustFullscreenGamma = NtStatus(CBNT_NTAPI*)(void* adjustFullscreenGammaData);
/// @brief Dynamically resolves `NtGdiDdDDIAdjustFullscreenGamma` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIAdjustFullscreenGamma, NativeError> ResolveNtGdiDdDDIAdjustFullscreenGamma() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIAdjustFullscreenGamma>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIAdjustFullscreenGamma");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIAdjustFullscreenGamma(void* adjustFullscreenGammaData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIAdjustFullscreenGamma();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(adjustFullscreenGammaData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICacheHybridQueryValue` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11BB, `sa=0`).
/// @param cacheHybridQueryValueData [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCacheHybridQueryValue` (0x3E2B90), ordinal 210, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDICacheHybridQueryValue = NtStatus(CBNT_NTAPI*)(void* cacheHybridQueryValueData);
/// @brief Dynamically resolves `NtGdiDdDDICacheHybridQueryValue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICacheHybridQueryValue, NativeError> ResolveNtGdiDdDDICacheHybridQueryValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICacheHybridQueryValue>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICacheHybridQueryValue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICacheHybridQueryValue(void* cacheHybridQueryValueData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICacheHybridQueryValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cacheHybridQueryValueData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIChangeVideoMemoryReservation` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11BC, `sa=0`).
/// @param changeVideoMemoryReservationData [in] Source type `CONST D3DKMT_CHANGEVIDEOMEMORYRESERVATION*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkChangeVideoMemoryReservation` (0x1CD320), ordinal 211, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIChangeVideoMemoryReservation = NtStatus(CBNT_NTAPI*)(const void* changeVideoMemoryReservationData);
/// @brief Dynamically resolves `NtGdiDdDDIChangeVideoMemoryReservation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIChangeVideoMemoryReservation, NativeError> ResolveNtGdiDdDDIChangeVideoMemoryReservation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIChangeVideoMemoryReservation>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIChangeVideoMemoryReservation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIChangeVideoMemoryReservation(const void* changeVideoMemoryReservationData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIChangeVideoMemoryReservation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(changeVideoMemoryReservationData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICheckExclusiveOwnership` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11BD, `sa=0`).
/// @return `NtBoolean`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCheckExclusiveOwnership` (0x391980), ordinal 212, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICheckExclusiveOwnership = NtBoolean(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtGdiDdDDICheckExclusiveOwnership` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICheckExclusiveOwnership, NativeError> ResolveNtGdiDdDDICheckExclusiveOwnership() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICheckExclusiveOwnership>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICheckExclusiveOwnership");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeNtGdiDdDDICheckExclusiveOwnership() noexcept
{
    const auto fn = ResolveNtGdiDdDDICheckExclusiveOwnership();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICheckMonitorPowerState` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11BE, `sa=0`).
/// @param checkMonitorPowerStateData [in] Source type `CONST D3DKMT_CHECKMONITORPOWERSTATE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCheckMonitorPowerState` (0x4141B0), ordinal 213, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICheckMonitorPowerState = NtStatus(CBNT_NTAPI*)(const void* checkMonitorPowerStateData);
/// @brief Dynamically resolves `NtGdiDdDDICheckMonitorPowerState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICheckMonitorPowerState, NativeError> ResolveNtGdiDdDDICheckMonitorPowerState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICheckMonitorPowerState>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICheckMonitorPowerState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICheckMonitorPowerState(const void* checkMonitorPowerStateData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICheckMonitorPowerState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(checkMonitorPowerStateData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICheckMultiPlaneOverlaySupport` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11BF, `sa=0`).
/// @param checkMultiPlaneOverlaySupportData [in,out] Source type `D3DKMT_CHECKMULTIPLANEOVERLAYSUPPORT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCheckMultiPlaneOverlaySupport` (0x1D8960), ordinal 214, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICheckMultiPlaneOverlaySupport = NtStatus(CBNT_NTAPI*)(void* checkMultiPlaneOverlaySupportData);
/// @brief Dynamically resolves `NtGdiDdDDICheckMultiPlaneOverlaySupport` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICheckMultiPlaneOverlaySupport, NativeError> ResolveNtGdiDdDDICheckMultiPlaneOverlaySupport() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICheckMultiPlaneOverlaySupport>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICheckMultiPlaneOverlaySupport");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICheckMultiPlaneOverlaySupport(void* checkMultiPlaneOverlaySupportData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICheckMultiPlaneOverlaySupport();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(checkMultiPlaneOverlaySupportData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICheckMultiPlaneOverlaySupport2` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11C0, `sa=0`).
/// @param checkMultiPlaneOverlaySupportData [in,out] Source type `D3DKMT_CHECKMULTIPLANEOVERLAYSUPPORT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCheckMultiPlaneOverlaySupport2` (0x1D9020), ordinal 215, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICheckMultiPlaneOverlaySupport2 = NtStatus(CBNT_NTAPI*)(void* checkMultiPlaneOverlaySupportData);
/// @brief Dynamically resolves `NtGdiDdDDICheckMultiPlaneOverlaySupport2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICheckMultiPlaneOverlaySupport2, NativeError> ResolveNtGdiDdDDICheckMultiPlaneOverlaySupport2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICheckMultiPlaneOverlaySupport2>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICheckMultiPlaneOverlaySupport2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICheckMultiPlaneOverlaySupport2(void* checkMultiPlaneOverlaySupportData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICheckMultiPlaneOverlaySupport2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(checkMultiPlaneOverlaySupportData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICheckMultiPlaneOverlaySupport3` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11C1, `sa=0`).
/// @param checkMultiPlaneOverlaySupportData [in,out] Source type `D3DKMT_CHECKMULTIPLANEOVERLAYSUPPORT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCheckMultiPlaneOverlaySupport3` (0x396B70), ordinal 216, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICheckMultiPlaneOverlaySupport3 = NtStatus(CBNT_NTAPI*)(void* checkMultiPlaneOverlaySupportData);
/// @brief Dynamically resolves `NtGdiDdDDICheckMultiPlaneOverlaySupport3` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICheckMultiPlaneOverlaySupport3, NativeError> ResolveNtGdiDdDDICheckMultiPlaneOverlaySupport3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICheckMultiPlaneOverlaySupport3>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICheckMultiPlaneOverlaySupport3");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICheckMultiPlaneOverlaySupport3(void* checkMultiPlaneOverlaySupportData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICheckMultiPlaneOverlaySupport3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(checkMultiPlaneOverlaySupportData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICheckOcclusion` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11C2, `sa=0`).
/// @param checkOcclusionData [in] Source type `CONST D3DKMT_CHECKOCCLUSION*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCheckOcclusion` (0x2DA710), ordinal 217, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICheckOcclusion = NtStatus(CBNT_NTAPI*)(const void* checkOcclusionData);
/// @brief Dynamically resolves `NtGdiDdDDICheckOcclusion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICheckOcclusion, NativeError> ResolveNtGdiDdDDICheckOcclusion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICheckOcclusion>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICheckOcclusion");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICheckOcclusion(const void* checkOcclusionData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICheckOcclusion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(checkOcclusionData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICheckSharedResourceAccess` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11C3, `sa=0`).
/// @param checkSharedResourceAccessData [in] Source type `CONST D3DKMT_CHECKSHAREDRESOURCEACCESS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCheckSharedResourceAccess` (0x1CD7F0), ordinal 218, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICheckSharedResourceAccess = NtStatus(CBNT_NTAPI*)(const void* checkSharedResourceAccessData);
/// @brief Dynamically resolves `NtGdiDdDDICheckSharedResourceAccess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICheckSharedResourceAccess, NativeError> ResolveNtGdiDdDDICheckSharedResourceAccess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICheckSharedResourceAccess>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICheckSharedResourceAccess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICheckSharedResourceAccess(const void* checkSharedResourceAccessData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICheckSharedResourceAccess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(checkSharedResourceAccessData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICheckVidPnExclusiveOwnership` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11C4, `sa=0`).
/// @param checkVidPnExclusiveOwnershipData [in] Source type `CONST D3DKMT_CHECKVIDPNEXCLUSIVEOWNERSHIP*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCheckVidPnExclusiveOwnership` (0x3E3800), ordinal 219, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICheckVidPnExclusiveOwnership = NtStatus(CBNT_NTAPI*)(const void* checkVidPnExclusiveOwnershipData);
/// @brief Dynamically resolves `NtGdiDdDDICheckVidPnExclusiveOwnership` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICheckVidPnExclusiveOwnership, NativeError> ResolveNtGdiDdDDICheckVidPnExclusiveOwnership() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICheckVidPnExclusiveOwnership>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICheckVidPnExclusiveOwnership");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICheckVidPnExclusiveOwnership(const void* checkVidPnExclusiveOwnershipData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICheckVidPnExclusiveOwnership();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(checkVidPnExclusiveOwnershipData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICloseAdapter` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11C5, `sa=0`).
/// @param closeAdapterData [in] Source type `CONST D3DKMT_CLOSEADAPTER*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCloseAdapter` (0x2EB880), ordinal 220, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICloseAdapter = NtStatus(CBNT_NTAPI*)(const void* closeAdapterData);
/// @brief Dynamically resolves `NtGdiDdDDICloseAdapter` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICloseAdapter, NativeError> ResolveNtGdiDdDDICloseAdapter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICloseAdapter>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICloseAdapter");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICloseAdapter(const void* closeAdapterData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICloseAdapter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(closeAdapterData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIConfigureSharedResource` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11C6, `sa=0`).
/// @param configureSharedResourceData [in] Source type `CONST D3DKMT_CONFIGURESHAREDRESOURCE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkConfigureSharedResource` (0x34F610), ordinal 221, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIConfigureSharedResource = NtStatus(CBNT_NTAPI*)(const void* configureSharedResourceData);
/// @brief Dynamically resolves `NtGdiDdDDIConfigureSharedResource` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIConfigureSharedResource, NativeError> ResolveNtGdiDdDDIConfigureSharedResource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIConfigureSharedResource>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIConfigureSharedResource");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIConfigureSharedResource(const void* configureSharedResourceData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIConfigureSharedResource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(configureSharedResourceData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateAllocation` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11C7, `sa=0`).
/// @param createAllocationData [in,out] Source type `D3DKMT_CREATEALLOCATION*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreateAllocation` (0x3B26D0), ordinal 222, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICreateAllocation = NtStatus(CBNT_NTAPI*)(void* createAllocationData);
/// @brief Dynamically resolves `NtGdiDdDDICreateAllocation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateAllocation, NativeError> ResolveNtGdiDdDDICreateAllocation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateAllocation>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateAllocation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateAllocation(void* createAllocationData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateAllocation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createAllocationData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateBundleObject` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11C8, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreateBundleObject` (0x202440), ordinal 223, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDICreateBundleObject = NtStatus(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtGdiDdDDICreateBundleObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateBundleObject, NativeError> ResolveNtGdiDdDDICreateBundleObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateBundleObject>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateBundleObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateBundleObject(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateBundleObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateContext` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11C9, `sa=0`).
/// @param createContextData [in,out] Source type `D3DKMT_CREATECONTEXT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreateContext` (0x1D4CF0), ordinal 224, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICreateContext = NtStatus(CBNT_NTAPI*)(void* createContextData);
/// @brief Dynamically resolves `NtGdiDdDDICreateContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateContext, NativeError> ResolveNtGdiDdDDICreateContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateContext>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateContext(void* createContextData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createContextData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateContextVirtual` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11CA, `sa=0`).
/// @param createContextVirtualData [in] Source type `D3DKMT_CREATECONTEXTVIRTUAL*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreateContextVirtual` (0x2E4880), ordinal 225, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICreateContextVirtual = NtStatus(CBNT_NTAPI*)(void* createContextVirtualData);
/// @brief Dynamically resolves `NtGdiDdDDICreateContextVirtual` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateContextVirtual, NativeError> ResolveNtGdiDdDDICreateContextVirtual() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateContextVirtual>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateContextVirtual");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateContextVirtual(void* createContextVirtualData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateContextVirtual();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createContextVirtualData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateDCFromMemory` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11CB, `sa=0`).
/// @param createDCFromMemoryData [in,out] Source type `D3DKMT_CREATEDCFROMMEMORY*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kfull.sys!NtGdiDdDDICreateDCFromMemory` (0x2678D0), ordinal 226, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICreateDCFromMemory = NtStatus(CBNT_NTAPI*)(void* createDCFromMemoryData);
/// @brief Dynamically resolves `NtGdiDdDDICreateDCFromMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateDCFromMemory, NativeError> ResolveNtGdiDdDDICreateDCFromMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateDCFromMemory>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateDCFromMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateDCFromMemory(void* createDCFromMemoryData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateDCFromMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createDCFromMemoryData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateDevice` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11CC, `sa=0`).
/// @param createDeviceData [in,out] Source type `D3DKMT_CREATEDEVICE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreateDevice` (0x3212A0), ordinal 227, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICreateDevice = NtStatus(CBNT_NTAPI*)(void* createDeviceData);
/// @brief Dynamically resolves `NtGdiDdDDICreateDevice` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateDevice, NativeError> ResolveNtGdiDdDDICreateDevice() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateDevice>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateDevice");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateDevice(void* createDeviceData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateDevice();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createDeviceData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateHwContext` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11CD, `sa=0`).
/// @param createHwContextData [in,out] Source type `D3DKMT_CREATEHWCONTEXT*`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreateHwContext` (0x1D54B0) [ICF-folded with `DxgkDestroyHwContext`], ordinal 228, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICreateHwContext = NtStatus(CBNT_NTAPI*)(void* createHwContextData);
/// @brief Dynamically resolves `NtGdiDdDDICreateHwContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateHwContext, NativeError> ResolveNtGdiDdDDICreateHwContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateHwContext>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateHwContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateHwContext(void* createHwContextData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateHwContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createHwContextData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateHwQueue` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11CE, `sa=0`).
/// @param createHwQueueData [in,out] Source type `D3DKMT_CREATEHWQUEUE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreateHwQueue` (0x33DFB0), ordinal 229, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICreateHwQueue = NtStatus(CBNT_NTAPI*)(void* createHwQueueData);
/// @brief Dynamically resolves `NtGdiDdDDICreateHwQueue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateHwQueue, NativeError> ResolveNtGdiDdDDICreateHwQueue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateHwQueue>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateHwQueue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateHwQueue(void* createHwQueueData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateHwQueue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createHwQueueData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateKeyedMutex` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11CF, `sa=0`).
/// @param createKeyedMutexData [in,out] Source type `D3DKMT_CREATEKEYEDMUTEX*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreateKeyedMutex` (0x215ED0), ordinal 230, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICreateKeyedMutex = NtStatus(CBNT_NTAPI*)(void* createKeyedMutexData);
/// @brief Dynamically resolves `NtGdiDdDDICreateKeyedMutex` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateKeyedMutex, NativeError> ResolveNtGdiDdDDICreateKeyedMutex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateKeyedMutex>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateKeyedMutex");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateKeyedMutex(void* createKeyedMutexData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateKeyedMutex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createKeyedMutexData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateKeyedMutex2` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11D0, `sa=0`).
/// @param createKeyedMutexData [in,out] Source type `D3DKMT_CREATEKEYEDMUTEX*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreateKeyedMutex2` (0x3DF7E0), ordinal 231, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICreateKeyedMutex2 = NtStatus(CBNT_NTAPI*)(void* createKeyedMutexData);
/// @brief Dynamically resolves `NtGdiDdDDICreateKeyedMutex2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateKeyedMutex2, NativeError> ResolveNtGdiDdDDICreateKeyedMutex2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateKeyedMutex2>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateKeyedMutex2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateKeyedMutex2(void* createKeyedMutexData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateKeyedMutex2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createKeyedMutexData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateOutputDupl` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11D1, `sa=0`).
/// @param createOutputDuplData [in] Source type `CONST D3DKMT_CREATE_OUTPUTDUPL*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreateOutputDupl` (0x40C460), ordinal 232, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICreateOutputDupl = NtStatus(CBNT_NTAPI*)(const void* createOutputDuplData);
/// @brief Dynamically resolves `NtGdiDdDDICreateOutputDupl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateOutputDupl, NativeError> ResolveNtGdiDdDDICreateOutputDupl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateOutputDupl>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateOutputDupl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateOutputDupl(const void* createOutputDuplData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateOutputDupl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createOutputDuplData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateOverlay` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11D2, `sa=0`).
/// @param createOverlayData [in,out] Source type `D3DKMT_CREATEOVERLAY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreateOverlay` (0x208D00), ordinal 233, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICreateOverlay = NtStatus(CBNT_NTAPI*)(void* createOverlayData);
/// @brief Dynamically resolves `NtGdiDdDDICreateOverlay` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateOverlay, NativeError> ResolveNtGdiDdDDICreateOverlay() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateOverlay>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateOverlay");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateOverlay(void* createOverlayData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateOverlay();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createOverlayData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreatePagingQueue` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11D3, `sa=0`).
/// @param createPagingQueueData [in,out] Source type `D3DKMT_CREATEPAGINGQUEUE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreatePagingQueue` (0x33B9D0), ordinal 234, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICreatePagingQueue = NtStatus(CBNT_NTAPI*)(void* createPagingQueueData);
/// @brief Dynamically resolves `NtGdiDdDDICreatePagingQueue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreatePagingQueue, NativeError> ResolveNtGdiDdDDICreatePagingQueue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreatePagingQueue>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreatePagingQueue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreatePagingQueue(void* createPagingQueueData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreatePagingQueue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createPagingQueueData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateProtectedSession` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11D4, `sa=0`).
/// @param createProtectedSessionData [in,out] Source type `D3DKMT_CREATEPROTECTEDSESSION*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreateProtectedSession` (0x2119B0), ordinal 235, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICreateProtectedSession = NtStatus(CBNT_NTAPI*)(void* createProtectedSessionData);
/// @brief Dynamically resolves `NtGdiDdDDICreateProtectedSession` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateProtectedSession, NativeError> ResolveNtGdiDdDDICreateProtectedSession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateProtectedSession>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateProtectedSession");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateProtectedSession(void* createProtectedSessionData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateProtectedSession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createProtectedSessionData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateSwapChain` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11D5, `sa=0`).
/// @param createSwapChainData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreateSwapChain` (0x21E9E0), ordinal 236, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDICreateSwapChain = NtStatus(CBNT_NTAPI*)(const void* createSwapChainData);
/// @brief Dynamically resolves `NtGdiDdDDICreateSwapChain` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateSwapChain, NativeError> ResolveNtGdiDdDDICreateSwapChain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateSwapChain>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateSwapChain");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateSwapChain(const void* createSwapChainData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateSwapChain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createSwapChainData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDICreateSynchronizationObject` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11D6, `sa=0`).
/// @param createSynchronizationObjectData [in,out] Source type `D3DKMT_CREATESYNCHRONIZATIONOBJECT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkCreateSynchronizationObject` (0x33ABE0), ordinal 237, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDICreateSynchronizationObject = NtStatus(CBNT_NTAPI*)(void* createSynchronizationObjectData);
/// @brief Dynamically resolves `NtGdiDdDDICreateSynchronizationObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDICreateSynchronizationObject, NativeError> ResolveNtGdiDdDDICreateSynchronizationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDICreateSynchronizationObject>(s_cache, ModuleNames::Win32u, "NtGdiDdDDICreateSynchronizationObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDICreateSynchronizationObject(void* createSynchronizationObjectData) noexcept
{
    const auto fn = ResolveNtGdiDdDDICreateSynchronizationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(createSynchronizationObjectData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDDisplayEnum` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11D7, `sa=0`).
/// @param ddisplayEnum [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDDisplayEnum` (0x3F16F0), ordinal 238, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIDDisplayEnum = NtStatus(CBNT_NTAPI*)(void* ddisplayEnum);
/// @brief Dynamically resolves `NtGdiDdDDIDDisplayEnum` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDDisplayEnum, NativeError> ResolveNtGdiDdDDIDDisplayEnum() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDDisplayEnum>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDDisplayEnum");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDDisplayEnum(void* ddisplayEnum) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDDisplayEnum();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ddisplayEnum);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDestroyAllocation` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11D8, `sa=0`).
/// @param destroyAllocationData [in] Source type `CONST D3DKMT_DESTROYALLOCATION*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDestroyAllocation` (0x2DD910), ordinal 239, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIDestroyAllocation = NtStatus(CBNT_NTAPI*)(const void* destroyAllocationData);
/// @brief Dynamically resolves `NtGdiDdDDIDestroyAllocation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDestroyAllocation, NativeError> ResolveNtGdiDdDDIDestroyAllocation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDestroyAllocation>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDestroyAllocation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDestroyAllocation(const void* destroyAllocationData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDestroyAllocation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destroyAllocationData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDestroyAllocation2` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11D9, `sa=0`).
/// @param destroyAllocationData [in] Source type `CONST D3DKMT_DESTROYALLOCATION*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDestroyAllocation2` (0x2DDB90), ordinal 240, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIDestroyAllocation2 = NtStatus(CBNT_NTAPI*)(const void* destroyAllocationData);
/// @brief Dynamically resolves `NtGdiDdDDIDestroyAllocation2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDestroyAllocation2, NativeError> ResolveNtGdiDdDDIDestroyAllocation2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDestroyAllocation2>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDestroyAllocation2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDestroyAllocation2(const void* destroyAllocationData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDestroyAllocation2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destroyAllocationData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDestroyContext` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11DA, `sa=0`).
/// @param destroyContextData [in] Source type `CONST D3DKMT_DESTROYCONTEXT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDestroyContext` (0x3CA210), ordinal 241, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIDestroyContext = NtStatus(CBNT_NTAPI*)(const void* destroyContextData);
/// @brief Dynamically resolves `NtGdiDdDDIDestroyContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDestroyContext, NativeError> ResolveNtGdiDdDDIDestroyContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDestroyContext>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDestroyContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDestroyContext(const void* destroyContextData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDestroyContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destroyContextData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDestroyDCFromMemory` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11DB, `sa=0`).
/// @param destroyDCFromMemoryData [in] Source type `CONST D3DKMT_DESTROYDCFROMMEMORY*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kfull.sys!NtGdiDdDDIDestroyDCFromMemory` (0xA0050), ordinal 242, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIDestroyDCFromMemory = NtStatus(CBNT_NTAPI*)(const void* destroyDCFromMemoryData);
/// @brief Dynamically resolves `NtGdiDdDDIDestroyDCFromMemory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDestroyDCFromMemory, NativeError> ResolveNtGdiDdDDIDestroyDCFromMemory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDestroyDCFromMemory>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDestroyDCFromMemory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDestroyDCFromMemory(const void* destroyDCFromMemoryData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDestroyDCFromMemory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destroyDCFromMemoryData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDestroyDevice` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11DC, `sa=0`).
/// @param destroyDeviceData [in] Source type `CONST D3DKMT_DESTROYDEVICE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDestroyDevice` (0x3CB120), ordinal 243, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIDestroyDevice = NtStatus(CBNT_NTAPI*)(const void* destroyDeviceData);
/// @brief Dynamically resolves `NtGdiDdDDIDestroyDevice` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDestroyDevice, NativeError> ResolveNtGdiDdDDIDestroyDevice() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDestroyDevice>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDestroyDevice");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDestroyDevice(const void* destroyDeviceData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDestroyDevice();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destroyDeviceData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDestroyHwContext` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11DD, `sa=0`).
/// @param destroyHwContextData [in] Source type `CONST D3DKMT_DESTROYHWCONTEXT*`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `dxgkrnl.sys!DxgkDestroyHwContext` (0x1D54B0), ordinal 244, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIDestroyHwContext = NtStatus(CBNT_NTAPI*)(const void* destroyHwContextData);
/// @brief Dynamically resolves `NtGdiDdDDIDestroyHwContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDestroyHwContext, NativeError> ResolveNtGdiDdDDIDestroyHwContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDestroyHwContext>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDestroyHwContext");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDestroyHwContext(const void* destroyHwContextData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDestroyHwContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destroyHwContextData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDestroyHwQueue` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11DE, `sa=0`).
/// @param destroyHwQueueData [in] Source type `CONST D3DKMT_DESTROYHWQUEUE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDestroyHwQueue` (0x3E6A00), ordinal 245, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIDestroyHwQueue = NtStatus(CBNT_NTAPI*)(const void* destroyHwQueueData);
/// @brief Dynamically resolves `NtGdiDdDDIDestroyHwQueue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDestroyHwQueue, NativeError> ResolveNtGdiDdDDIDestroyHwQueue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDestroyHwQueue>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDestroyHwQueue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDestroyHwQueue(const void* destroyHwQueueData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDestroyHwQueue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destroyHwQueueData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDestroyKeyedMutex` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11DF, `sa=0`).
/// @param destroyKeyedMutexData [in] Source type `CONST D3DKMT_DESTROYKEYEDMUTEX*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDestroyKeyedMutex` (0x345C30), ordinal 246, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIDestroyKeyedMutex = NtStatus(CBNT_NTAPI*)(const void* destroyKeyedMutexData);
/// @brief Dynamically resolves `NtGdiDdDDIDestroyKeyedMutex` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDestroyKeyedMutex, NativeError> ResolveNtGdiDdDDIDestroyKeyedMutex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDestroyKeyedMutex>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDestroyKeyedMutex");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDestroyKeyedMutex(const void* destroyKeyedMutexData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDestroyKeyedMutex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destroyKeyedMutexData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDestroyOutputDupl` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11E0, `sa=0`).
/// @param destroyOutputDuplData [in] Source type `CONST D3DKMT_DESTROY_OUTPUTDUPL*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDestroyOutputDupl` (0x42DD40), ordinal 247, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIDestroyOutputDupl = NtStatus(CBNT_NTAPI*)(const void* destroyOutputDuplData);
/// @brief Dynamically resolves `NtGdiDdDDIDestroyOutputDupl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDestroyOutputDupl, NativeError> ResolveNtGdiDdDDIDestroyOutputDupl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDestroyOutputDupl>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDestroyOutputDupl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDestroyOutputDupl(const void* destroyOutputDuplData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDestroyOutputDupl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destroyOutputDuplData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDestroyOverlay` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11E1, `sa=0`).
/// @param destroyOverlayData [in] Source type `CONST D3DKMT_DESTROYOVERLAY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDestroyOverlay` (0x209360), ordinal 248, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIDestroyOverlay = NtStatus(CBNT_NTAPI*)(const void* destroyOverlayData);
/// @brief Dynamically resolves `NtGdiDdDDIDestroyOverlay` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDestroyOverlay, NativeError> ResolveNtGdiDdDDIDestroyOverlay() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDestroyOverlay>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDestroyOverlay");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDestroyOverlay(const void* destroyOverlayData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDestroyOverlay();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destroyOverlayData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDestroyPagingQueue` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11E2, `sa=0`).
/// @param destroyPagingQueueData [in,out] Source type `D3DDDI_DESTROYPAGINGQUEUE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDestroyPagingQueue` (0x3DB5B0), ordinal 249, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIDestroyPagingQueue = NtStatus(CBNT_NTAPI*)(void* destroyPagingQueueData);
/// @brief Dynamically resolves `NtGdiDdDDIDestroyPagingQueue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDestroyPagingQueue, NativeError> ResolveNtGdiDdDDIDestroyPagingQueue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDestroyPagingQueue>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDestroyPagingQueue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDestroyPagingQueue(void* destroyPagingQueueData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDestroyPagingQueue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destroyPagingQueueData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDestroyProtectedSession` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11E3, `sa=0`).
/// @param destroyProtectedSessionData [in,out] Source type `D3DKMT_DESTROYPROTECTEDSESSION*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDestroyProtectedSession` (0x2127B0), ordinal 250, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIDestroyProtectedSession = NtStatus(CBNT_NTAPI*)(void* destroyProtectedSessionData);
/// @brief Dynamically resolves `NtGdiDdDDIDestroyProtectedSession` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDestroyProtectedSession, NativeError> ResolveNtGdiDdDDIDestroyProtectedSession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDestroyProtectedSession>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDestroyProtectedSession");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDestroyProtectedSession(void* destroyProtectedSessionData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDestroyProtectedSession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destroyProtectedSessionData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDestroySynchronizationObject` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11E4, `sa=0`).
/// @param destroySynchronizationObjectData [in] Source type `CONST D3DKMT_DESTROYSYNCHRONIZATIONOBJECT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDestroySynchronizationObject` (0x3D73B0), ordinal 251, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIDestroySynchronizationObject = NtStatus(CBNT_NTAPI*)(const void* destroySynchronizationObjectData);
/// @brief Dynamically resolves `NtGdiDdDDIDestroySynchronizationObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDestroySynchronizationObject, NativeError> ResolveNtGdiDdDDIDestroySynchronizationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDestroySynchronizationObject>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDestroySynchronizationObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDestroySynchronizationObject(const void* destroySynchronizationObjectData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDestroySynchronizationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(destroySynchronizationObjectData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDispMgrCreate` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11E5, `sa=0`).
/// @param inputBlock16 [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDispMgrCreate` (0x3CEE00), ordinal 252, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIDispMgrCreate = NtStatus(CBNT_NTAPI*)(const void* inputBlock16);
/// @brief Dynamically resolves `NtGdiDdDDIDispMgrCreate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDispMgrCreate, NativeError> ResolveNtGdiDdDDIDispMgrCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDispMgrCreate>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDispMgrCreate");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDispMgrCreate(const void* inputBlock16) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDispMgrCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBlock16);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDispMgrSourceOperation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11E6, `sa=0`).
/// @param inputBuffer [in] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDispMgrSourceOperation` (0x437F70), ordinal 253, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIDispMgrSourceOperation = NtStatus(CBNT_NTAPI*)(void* inputBuffer);
/// @brief Dynamically resolves `NtGdiDdDDIDispMgrSourceOperation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDispMgrSourceOperation, NativeError> ResolveNtGdiDdDDIDispMgrSourceOperation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDispMgrSourceOperation>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDispMgrSourceOperation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDispMgrSourceOperation(void* inputBuffer) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDispMgrSourceOperation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIDispMgrTargetOperation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11E7, `sa=0`).
/// @param inputBlock16 [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkDispMgrTargetOperation` (0x4383A0), ordinal 254, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIDispMgrTargetOperation = NtStatus(CBNT_NTAPI*)(const void* inputBlock16);
/// @brief Dynamically resolves `NtGdiDdDDIDispMgrTargetOperation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIDispMgrTargetOperation, NativeError> ResolveNtGdiDdDDIDispMgrTargetOperation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIDispMgrTargetOperation>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIDispMgrTargetOperation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIDispMgrTargetOperation(const void* inputBlock16) noexcept
{
    const auto fn = ResolveNtGdiDdDDIDispMgrTargetOperation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBlock16);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIEnumAdapters` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11E8, `sa=0`).
/// @param enumAdaptersData [in,out] Source type `CONST D3DKMT_ENUMADAPTERS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkEnumAdapters` (0x380FB0), ordinal 255, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIEnumAdapters = NtStatus(CBNT_NTAPI*)(const void* enumAdaptersData);
/// @brief Dynamically resolves `NtGdiDdDDIEnumAdapters` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIEnumAdapters, NativeError> ResolveNtGdiDdDDIEnumAdapters() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIEnumAdapters>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIEnumAdapters");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIEnumAdapters(const void* enumAdaptersData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIEnumAdapters();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enumAdaptersData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIEnumAdapters2` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11E9, `sa=0`).
/// @param enumAdaptersData [in,out] Source type `CONST D3DKMT_ENUMADAPTERS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkEnumAdapters2` (0x3829A0), ordinal 256, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIEnumAdapters2 = NtStatus(CBNT_NTAPI*)(const void* enumAdaptersData);
/// @brief Dynamically resolves `NtGdiDdDDIEnumAdapters2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIEnumAdapters2, NativeError> ResolveNtGdiDdDDIEnumAdapters2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIEnumAdapters2>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIEnumAdapters2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIEnumAdapters2(const void* enumAdaptersData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIEnumAdapters2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enumAdaptersData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIEscape` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11EA, `sa=0`).
/// @param escapeData [in] Source type `CONST D3DKMT_ESCAPE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkEscape` (0x438AD0), ordinal 257, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIEscape = NtStatus(CBNT_NTAPI*)(const void* escapeData);
/// @brief Dynamically resolves `NtGdiDdDDIEscape` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIEscape, NativeError> ResolveNtGdiDdDDIEscape() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIEscape>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIEscape");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIEscape(const void* escapeData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIEscape();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(escapeData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIEvict` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11EB, `sa=0`).
/// @param evictData [in,out] Source type `D3DKMT_EVICT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkEvict` (0x38BF70), ordinal 258, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIEvict = NtStatus(CBNT_NTAPI*)(void* evictData);
/// @brief Dynamically resolves `NtGdiDdDDIEvict` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIEvict, NativeError> ResolveNtGdiDdDDIEvict() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIEvict>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIEvict");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIEvict(void* evictData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIEvict();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(evictData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIExtractBundleObject` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11EC, `sa=0`).
/// @param outputStruct [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkExtractBundleObject` (0x2025E0), ordinal 259, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIExtractBundleObject = NtStatus(CBNT_NTAPI*)(void* outputStruct);
/// @brief Dynamically resolves `NtGdiDdDDIExtractBundleObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIExtractBundleObject, NativeError> ResolveNtGdiDdDDIExtractBundleObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIExtractBundleObject>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIExtractBundleObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIExtractBundleObject(void* outputStruct) noexcept
{
    const auto fn = ResolveNtGdiDdDDIExtractBundleObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputStruct);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIFlipOverlay` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11ED, `sa=0`).
/// @param flipOverlayData [in] Source type `CONST D3DKMT_FLIPOVERLAY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkFlipOverlay` (0x2098B0), ordinal 260, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIFlipOverlay = NtStatus(CBNT_NTAPI*)(const void* flipOverlayData);
/// @brief Dynamically resolves `NtGdiDdDDIFlipOverlay` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIFlipOverlay, NativeError> ResolveNtGdiDdDDIFlipOverlay() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIFlipOverlay>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIFlipOverlay");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIFlipOverlay(const void* flipOverlayData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIFlipOverlay();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flipOverlayData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIFlushHeapTransitions` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11EE, `sa=0`).
/// @param flushHeapTransitionsData [in] Source type `D3DKMT_FLUSHHEAPTRANSITIONS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkFlushHeapTransitions` (0x3BF3F0), ordinal 261, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIFlushHeapTransitions = NtStatus(CBNT_NTAPI*)(void* flushHeapTransitionsData);
/// @brief Dynamically resolves `NtGdiDdDDIFlushHeapTransitions` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIFlushHeapTransitions, NativeError> ResolveNtGdiDdDDIFlushHeapTransitions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIFlushHeapTransitions>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIFlushHeapTransitions");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIFlushHeapTransitions(void* flushHeapTransitionsData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIFlushHeapTransitions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flushHeapTransitionsData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIFreeGpuVirtualAddress` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11EF, `sa=0`).
/// @param freeGpuVirtualAddressData [in] Source type `CONST D3DKMT_FREEGPUVIRTUALADDRESS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkFreeGpuVirtualAddress` (0x3C5EA0), ordinal 262, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIFreeGpuVirtualAddress = NtStatus(CBNT_NTAPI*)(const void* freeGpuVirtualAddressData);
/// @brief Dynamically resolves `NtGdiDdDDIFreeGpuVirtualAddress` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIFreeGpuVirtualAddress, NativeError> ResolveNtGdiDdDDIFreeGpuVirtualAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIFreeGpuVirtualAddress>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIFreeGpuVirtualAddress");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIFreeGpuVirtualAddress(const void* freeGpuVirtualAddressData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIFreeGpuVirtualAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(freeGpuVirtualAddressData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetAllocationPriority` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11F0, `sa=0`).
/// @param getAllocationPriorityData [in] Source type `CONST D3DKMT_GETALLOCATIONPRIORITY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetAllocationPriority` (0x1CDA60), ordinal 263, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetAllocationPriority = NtStatus(CBNT_NTAPI*)(const void* getAllocationPriorityData);
/// @brief Dynamically resolves `NtGdiDdDDIGetAllocationPriority` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetAllocationPriority, NativeError> ResolveNtGdiDdDDIGetAllocationPriority() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetAllocationPriority>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetAllocationPriority");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetAllocationPriority(const void* getAllocationPriorityData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetAllocationPriority();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getAllocationPriorityData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetCachedHybridQueryValue` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11F1, `sa=0`).
/// @param getCachedHybridQueryValueData [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetCachedHybridQueryValue` (0x3CAA80), ordinal 264, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIGetCachedHybridQueryValue = NtStatus(CBNT_NTAPI*)(void* getCachedHybridQueryValueData);
/// @brief Dynamically resolves `NtGdiDdDDIGetCachedHybridQueryValue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetCachedHybridQueryValue, NativeError> ResolveNtGdiDdDDIGetCachedHybridQueryValue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetCachedHybridQueryValue>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetCachedHybridQueryValue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetCachedHybridQueryValue(void* getCachedHybridQueryValueData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetCachedHybridQueryValue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getCachedHybridQueryValueData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetContextInProcessSchedulingPriority` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11F2, `sa=0`).
/// @param schedulingPriority [in,out] Source type `D3DKMT_GETCONTEXTINPROCESSSCHEDULINGPRIORITY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetContextInProcessSchedulingPriority` (0x1D9740), ordinal 265, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetContextInProcessSchedulingPriority = NtStatus(CBNT_NTAPI*)(void* schedulingPriority);
/// @brief Dynamically resolves `NtGdiDdDDIGetContextInProcessSchedulingPriority` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetContextInProcessSchedulingPriority, NativeError> ResolveNtGdiDdDDIGetContextInProcessSchedulingPriority() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetContextInProcessSchedulingPriority>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetContextInProcessSchedulingPriority");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetContextInProcessSchedulingPriority(void* schedulingPriority) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetContextInProcessSchedulingPriority();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(schedulingPriority);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetContextSchedulingPriority` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11F3, `sa=0`).
/// @param getContextSchedulingPriorityData [in,out] Source type `D3DKMT_GETCONTEXTSCHEDULINGPRIORITY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetContextSchedulingPriority` (0x42FC00), ordinal 266, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetContextSchedulingPriority = NtStatus(CBNT_NTAPI*)(void* getContextSchedulingPriorityData);
/// @brief Dynamically resolves `NtGdiDdDDIGetContextSchedulingPriority` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetContextSchedulingPriority, NativeError> ResolveNtGdiDdDDIGetContextSchedulingPriority() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetContextSchedulingPriority>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetContextSchedulingPriority");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetContextSchedulingPriority(void* getContextSchedulingPriorityData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetContextSchedulingPriority();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getContextSchedulingPriorityData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetDWMVerticalBlankEvent` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11F4, `sa=0`).
/// @param getDWMVerticalBlankEventData [in] Source type `CONST D3DKMT_GETVERTICALBLANKEVENT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetDWMVerticalBlankEvent` (0x4263D0), ordinal 267, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetDWMVerticalBlankEvent = NtStatus(CBNT_NTAPI*)(const void* getDWMVerticalBlankEventData);
/// @brief Dynamically resolves `NtGdiDdDDIGetDWMVerticalBlankEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetDWMVerticalBlankEvent, NativeError> ResolveNtGdiDdDDIGetDWMVerticalBlankEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetDWMVerticalBlankEvent>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetDWMVerticalBlankEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetDWMVerticalBlankEvent(const void* getDWMVerticalBlankEventData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetDWMVerticalBlankEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getDWMVerticalBlankEventData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetDeviceState` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11F5, `sa=0`).
/// @param getDeviceStateData [in,out] Source type `D3DKMT_GETDEVICESTATE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetDeviceState` (0x2AA0E0), ordinal 268, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetDeviceState = NtStatus(CBNT_NTAPI*)(void* getDeviceStateData);
/// @brief Dynamically resolves `NtGdiDdDDIGetDeviceState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetDeviceState, NativeError> ResolveNtGdiDdDDIGetDeviceState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetDeviceState>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetDeviceState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetDeviceState(void* getDeviceStateData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetDeviceState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getDeviceStateData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetDisplayModeList` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11F6, `sa=0`).
/// @param getDisplayModeListData [in,out] Source type `D3DKMT_GETDISPLAYMODELIST*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetDisplayModeList` (0x369BF0), ordinal 269, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetDisplayModeList = NtStatus(CBNT_NTAPI*)(void* getDisplayModeListData);
/// @brief Dynamically resolves `NtGdiDdDDIGetDisplayModeList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetDisplayModeList, NativeError> ResolveNtGdiDdDDIGetDisplayModeList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetDisplayModeList>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetDisplayModeList");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetDisplayModeList(void* getDisplayModeListData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetDisplayModeList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getDisplayModeListData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetMemoryBudgetTarget` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11F7, `sa=0`).
/// @param getMemoryBudgetTargetData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetMemoryBudgetTarget` (0x20F600), ordinal 270, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIGetMemoryBudgetTarget = NtStatus(CBNT_NTAPI*)(const void* getMemoryBudgetTargetData);
/// @brief Dynamically resolves `NtGdiDdDDIGetMemoryBudgetTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetMemoryBudgetTarget, NativeError> ResolveNtGdiDdDDIGetMemoryBudgetTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetMemoryBudgetTarget>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetMemoryBudgetTarget");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetMemoryBudgetTarget(const void* getMemoryBudgetTargetData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetMemoryBudgetTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getMemoryBudgetTargetData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetMultiPlaneOverlayCaps` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11F8, `sa=0`).
/// @param getMultiPlaneOverlayCapsData [in,out] Source type `D3DKMT_GET_MULTIPLANE_OVERLAY_CAPS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetMultiPlaneOverlayCaps` (0x39B4F0), ordinal 271, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetMultiPlaneOverlayCaps = NtStatus(CBNT_NTAPI*)(void* getMultiPlaneOverlayCapsData);
/// @brief Dynamically resolves `NtGdiDdDDIGetMultiPlaneOverlayCaps` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetMultiPlaneOverlayCaps, NativeError> ResolveNtGdiDdDDIGetMultiPlaneOverlayCaps() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetMultiPlaneOverlayCaps>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetMultiPlaneOverlayCaps");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetMultiPlaneOverlayCaps(void* getMultiPlaneOverlayCapsData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetMultiPlaneOverlayCaps();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getMultiPlaneOverlayCapsData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetMultisampleMethodList` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11F9, `sa=0`).
/// @param getMultisampleMethodListData [in,out] Source type `D3DKMT_GETMULTISAMPLEMETHODLIST*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetMultisampleMethodList` (0x1E5620), ordinal 272, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetMultisampleMethodList = NtStatus(CBNT_NTAPI*)(void* getMultisampleMethodListData);
/// @brief Dynamically resolves `NtGdiDdDDIGetMultisampleMethodList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetMultisampleMethodList, NativeError> ResolveNtGdiDdDDIGetMultisampleMethodList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetMultisampleMethodList>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetMultisampleMethodList");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetMultisampleMethodList(void* getMultisampleMethodListData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetMultisampleMethodList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getMultisampleMethodListData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetOverlayState` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11FA, `sa=0`).
/// @param getOverlayStateData [in,out] Source type `D3DKMT_GETOVERLAYSTATE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetOverlayState` (0x209DB0), ordinal 273, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetOverlayState = NtStatus(CBNT_NTAPI*)(void* getOverlayStateData);
/// @brief Dynamically resolves `NtGdiDdDDIGetOverlayState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetOverlayState, NativeError> ResolveNtGdiDdDDIGetOverlayState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetOverlayState>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetOverlayState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetOverlayState(void* getOverlayStateData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetOverlayState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getOverlayStateData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetPostCompositionCaps` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11FB, `sa=0`).
/// @param getPostCompositionCapsData [in,out] Source type `D3DKMT_GET_POST_COMPOSITION_CAPS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetPostCompositionCaps` (0x39AD80), ordinal 274, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetPostCompositionCaps = NtStatus(CBNT_NTAPI*)(void* getPostCompositionCapsData);
/// @brief Dynamically resolves `NtGdiDdDDIGetPostCompositionCaps` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetPostCompositionCaps, NativeError> ResolveNtGdiDdDDIGetPostCompositionCaps() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetPostCompositionCaps>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetPostCompositionCaps");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetPostCompositionCaps(void* getPostCompositionCapsData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetPostCompositionCaps();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getPostCompositionCapsData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetPresentHistory` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11FC, `sa=0`).
/// @param getPresentHistoryData [in,out] Source type `D3DKMT_GETPRESENTHISTORY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetPresentHistory` (0x20C680), ordinal 275, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetPresentHistory = NtStatus(CBNT_NTAPI*)(void* getPresentHistoryData);
/// @brief Dynamically resolves `NtGdiDdDDIGetPresentHistory` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetPresentHistory, NativeError> ResolveNtGdiDdDDIGetPresentHistory() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetPresentHistory>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetPresentHistory");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetPresentHistory(void* getPresentHistoryData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetPresentHistory();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getPresentHistoryData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetPresentQueueEvent` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11FD, `sa=0`).
/// @param adapter [in] Source type `D3DKMT_HANDLE`.
/// @param eventHandleOut [in,out] Source type `HANDLE*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kfull.sys!NtGdiDdDDIGetPresentQueueEvent` (0x345050), ordinal 276, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetPresentQueueEvent = NtStatus(CBNT_NTAPI*)(D3dKmtHandle adapter, NtHandle* eventHandleOut);
/// @brief Dynamically resolves `NtGdiDdDDIGetPresentQueueEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetPresentQueueEvent, NativeError> ResolveNtGdiDdDDIGetPresentQueueEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetPresentQueueEvent>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetPresentQueueEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetPresentQueueEvent(D3dKmtHandle adapter, NtHandle* eventHandleOut) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetPresentQueueEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(adapter, eventHandleOut);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetProcessDeviceRemovalSupport` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x11FE, `sa=0`).
/// @param getProcessDeviceRemovalSupportData [in,out] Source type `D3DKMT_GETPROCESSDEVICEREMOVALSUPPORT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetProcessDeviceRemovalSupport` (0x20F950), ordinal 277, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetProcessDeviceRemovalSupport = NtStatus(CBNT_NTAPI*)(void* getProcessDeviceRemovalSupportData);
/// @brief Dynamically resolves `NtGdiDdDDIGetProcessDeviceRemovalSupport` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetProcessDeviceRemovalSupport, NativeError> ResolveNtGdiDdDDIGetProcessDeviceRemovalSupport() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetProcessDeviceRemovalSupport>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetProcessDeviceRemovalSupport");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetProcessDeviceRemovalSupport(void* getProcessDeviceRemovalSupportData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetProcessDeviceRemovalSupport();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getProcessDeviceRemovalSupportData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetProcessSchedulingPriorityBand` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x11FF, `sa=0`).
/// @param getProcessSchedulingPriorityBandData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetProcessSchedulingPriorityBand` (0x20FBD0), ordinal 278, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIGetProcessSchedulingPriorityBand = NtStatus(CBNT_NTAPI*)(const void* getProcessSchedulingPriorityBandData);
/// @brief Dynamically resolves `NtGdiDdDDIGetProcessSchedulingPriorityBand` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetProcessSchedulingPriorityBand, NativeError> ResolveNtGdiDdDDIGetProcessSchedulingPriorityBand() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetProcessSchedulingPriorityBand>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetProcessSchedulingPriorityBand");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetProcessSchedulingPriorityBand(const void* getProcessSchedulingPriorityBandData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetProcessSchedulingPriorityBand();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getProcessSchedulingPriorityBandData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetProcessSchedulingPriorityClass` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1200, `sa=0`).
/// @param processHandle [in] Source type `HANDLE`.
/// @param priorityClassOut [out,optional] Source type `D3DKMT_SCHEDULINGPRIORITYCLASS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetProcessSchedulingPriorityClass` (0x413FE0), ordinal 279, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetProcessSchedulingPriorityClass = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, void* priorityClassOut);
/// @brief Dynamically resolves `NtGdiDdDDIGetProcessSchedulingPriorityClass` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetProcessSchedulingPriorityClass, NativeError> ResolveNtGdiDdDDIGetProcessSchedulingPriorityClass() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetProcessSchedulingPriorityClass>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetProcessSchedulingPriorityClass");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetProcessSchedulingPriorityClass(NtHandle processHandle, void* priorityClassOut) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetProcessSchedulingPriorityClass();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, priorityClassOut);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetResourcePresentPrivateDriverData` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1201, `sa=0`).
/// @param privateDriverData [in,out] Source type `D3DDDI_GETRESOURCEPRESENTPRIVATEDRIVERDATA*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetResourcePresentPrivateDriverData` (0x352840), ordinal 280, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetResourcePresentPrivateDriverData = NtStatus(CBNT_NTAPI*)(void* privateDriverData);
/// @brief Dynamically resolves `NtGdiDdDDIGetResourcePresentPrivateDriverData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetResourcePresentPrivateDriverData, NativeError> ResolveNtGdiDdDDIGetResourcePresentPrivateDriverData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetResourcePresentPrivateDriverData>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetResourcePresentPrivateDriverData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetResourcePresentPrivateDriverData(void* privateDriverData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetResourcePresentPrivateDriverData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(privateDriverData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetRuntimeData` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1202, `sa=0`).
/// @param getRuntimeDataData [in,out] Source type `CONST D3DKMT_GETRUNTIMEDATA*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetRuntimeData` (0x1CDDA0), ordinal 281, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetRuntimeData = NtStatus(CBNT_NTAPI*)(const void* getRuntimeDataData);
/// @brief Dynamically resolves `NtGdiDdDDIGetRuntimeData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetRuntimeData, NativeError> ResolveNtGdiDdDDIGetRuntimeData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetRuntimeData>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetRuntimeData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetRuntimeData(const void* getRuntimeDataData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetRuntimeData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getRuntimeDataData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetScanLine` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1203, `sa=0`).
/// @param getScanLineData [in,out] Source type `D3DKMT_GETSCANLINE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetScanLine` (0x2C1B70), ordinal 282, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetScanLine = NtStatus(CBNT_NTAPI*)(void* getScanLineData);
/// @brief Dynamically resolves `NtGdiDdDDIGetScanLine` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetScanLine, NativeError> ResolveNtGdiDdDDIGetScanLine() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetScanLine>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetScanLine");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetScanLine(void* getScanLineData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetScanLine();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getScanLineData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetSetSwapChainMetadata` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1204, `sa=0`).
/// @param getSetSwapChainMetadataData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetSetSwapChainMetadata` (0x38F0A0), ordinal 283, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIGetSetSwapChainMetadata = NtStatus(CBNT_NTAPI*)(const void* getSetSwapChainMetadataData);
/// @brief Dynamically resolves `NtGdiDdDDIGetSetSwapChainMetadata` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetSetSwapChainMetadata, NativeError> ResolveNtGdiDdDDIGetSetSwapChainMetadata() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetSetSwapChainMetadata>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetSetSwapChainMetadata");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetSetSwapChainMetadata(const void* getSetSwapChainMetadataData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetSetSwapChainMetadata();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getSetSwapChainMetadataData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetSharedPrimaryHandle` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1205, `sa=0`).
/// @param getSharedPrimaryHandleData [in,out] Source type `D3DKMT_GETSHAREDPRIMARYHANDLE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetSharedPrimaryHandle` (0x1C4360), ordinal 284, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetSharedPrimaryHandle = NtStatus(CBNT_NTAPI*)(void* getSharedPrimaryHandleData);
/// @brief Dynamically resolves `NtGdiDdDDIGetSharedPrimaryHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetSharedPrimaryHandle, NativeError> ResolveNtGdiDdDDIGetSharedPrimaryHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetSharedPrimaryHandle>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetSharedPrimaryHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetSharedPrimaryHandle(void* getSharedPrimaryHandleData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetSharedPrimaryHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getSharedPrimaryHandleData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetSharedResourceAdapterLuid` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1206, `sa=0`).
/// @param getSharedResourceAdapterLuidData [in,out] Source type `D3DKMT_GETSHAREDRESOURCEADAPTERLUID*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetSharedResourceAdapterLuid` (0x1CDE40), ordinal 285, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIGetSharedResourceAdapterLuid = NtStatus(CBNT_NTAPI*)(void* getSharedResourceAdapterLuidData);
/// @brief Dynamically resolves `NtGdiDdDDIGetSharedResourceAdapterLuid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetSharedResourceAdapterLuid, NativeError> ResolveNtGdiDdDDIGetSharedResourceAdapterLuid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetSharedResourceAdapterLuid>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetSharedResourceAdapterLuid");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetSharedResourceAdapterLuid(void* getSharedResourceAdapterLuidData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetSharedResourceAdapterLuid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getSharedResourceAdapterLuidData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetSharedResourceAdapterLuidFlipManager` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1207, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!NtGdiDdDDIGetSharedResourceAdapterLuidFlipManager` (0x1CDE40) [ICF-folded with `DxgkGetSharedResourceAdapterLuid`], ordinal 286, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIGetSharedResourceAdapterLuidFlipManager = NtStatus(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtGdiDdDDIGetSharedResourceAdapterLuidFlipManager` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetSharedResourceAdapterLuidFlipManager, NativeError> ResolveNtGdiDdDDIGetSharedResourceAdapterLuidFlipManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetSharedResourceAdapterLuidFlipManager>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetSharedResourceAdapterLuidFlipManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetSharedResourceAdapterLuidFlipManager(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetSharedResourceAdapterLuidFlipManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetSwapChainSurfacePhysicalAddress` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1208, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetSwapChainSurfacePhysicalAddress` (0x21F390), ordinal 287, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIGetSwapChainSurfacePhysicalAddress = NtStatus(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtGdiDdDDIGetSwapChainSurfacePhysicalAddress` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetSwapChainSurfacePhysicalAddress, NativeError> ResolveNtGdiDdDDIGetSwapChainSurfacePhysicalAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetSwapChainSurfacePhysicalAddress>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetSwapChainSurfacePhysicalAddress");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetSwapChainSurfacePhysicalAddress(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetSwapChainSurfacePhysicalAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIGetYieldPercentage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1209, `sa=0`).
/// @param getYieldPercentageData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkGetYieldPercentage` (0x20FFA0), ordinal 288, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIGetYieldPercentage = NtStatus(CBNT_NTAPI*)(const void* getYieldPercentageData);
/// @brief Dynamically resolves `NtGdiDdDDIGetYieldPercentage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIGetYieldPercentage, NativeError> ResolveNtGdiDdDDIGetYieldPercentage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIGetYieldPercentage>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIGetYieldPercentage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIGetYieldPercentage(const void* getYieldPercentageData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIGetYieldPercentage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(getYieldPercentageData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIInvalidateActiveVidPn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x120A, `sa=0`).
/// @param invalidateActiveVidPnData [in] Source type `CONST D3DKMT_INVALIDATEACTIVEVIDPN*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkInvalidateActiveVidPn` (0x1E5D30), ordinal 289, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIInvalidateActiveVidPn = NtStatus(CBNT_NTAPI*)(const void* invalidateActiveVidPnData);
/// @brief Dynamically resolves `NtGdiDdDDIInvalidateActiveVidPn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIInvalidateActiveVidPn, NativeError> ResolveNtGdiDdDDIInvalidateActiveVidPn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIInvalidateActiveVidPn>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIInvalidateActiveVidPn");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIInvalidateActiveVidPn(const void* invalidateActiveVidPnData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIInvalidateActiveVidPn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(invalidateActiveVidPnData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIInvalidateCache` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x120B, `sa=0`).
/// @param invalidateCacheData [in] Source type `CONST D3DKMT_INVALIDATECACHE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkInvalidateCache` (0x1CE660), ordinal 290, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIInvalidateCache = NtStatus(CBNT_NTAPI*)(const void* invalidateCacheData);
/// @brief Dynamically resolves `NtGdiDdDDIInvalidateCache` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIInvalidateCache, NativeError> ResolveNtGdiDdDDIInvalidateCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIInvalidateCache>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIInvalidateCache");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIInvalidateCache(const void* invalidateCacheData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIInvalidateCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(invalidateCacheData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDILock` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x120C, `sa=0`).
/// @param lockData [in,out] Source type `D3DKMT_LOCK*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkLock` (0x38B420), ordinal 291, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDILock = NtStatus(CBNT_NTAPI*)(void* lockData);
/// @brief Dynamically resolves `NtGdiDdDDILock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDILock, NativeError> ResolveNtGdiDdDDILock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDILock>(s_cache, ModuleNames::Win32u, "NtGdiDdDDILock");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDILock(void* lockData) noexcept
{
    const auto fn = ResolveNtGdiDdDDILock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lockData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDILock2` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x120D, `sa=0`).
/// @param lockData [in,out] Source type `D3DKMT_LOCK*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkLock2` (0x2AEBE0), ordinal 292, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDILock2 = NtStatus(CBNT_NTAPI*)(void* lockData);
/// @brief Dynamically resolves `NtGdiDdDDILock2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDILock2, NativeError> ResolveNtGdiDdDDILock2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDILock2>(s_cache, ModuleNames::Win32u, "NtGdiDdDDILock2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDILock2(void* lockData) noexcept
{
    const auto fn = ResolveNtGdiDdDDILock2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lockData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIMakeResident` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x120E, `sa=0`).
/// @param makeResidentData [in,out] Source type `D3DDDI_MAKERESIDENT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkMakeResident` (0x2B3020), ordinal 293, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIMakeResident = NtStatus(CBNT_NTAPI*)(void* makeResidentData);
/// @brief Dynamically resolves `NtGdiDdDDIMakeResident` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIMakeResident, NativeError> ResolveNtGdiDdDDIMakeResident() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIMakeResident>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIMakeResident");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIMakeResident(void* makeResidentData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIMakeResident();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(makeResidentData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIMapGpuVirtualAddress` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x120F, `sa=0`).
/// @param mapGpuVirtualAddressData [in,out] Source type `D3DDDI_MAPGPUVIRTUALADDRESS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkMapGpuVirtualAddress` (0x2BFE00), ordinal 294, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIMapGpuVirtualAddress = NtStatus(CBNT_NTAPI*)(void* mapGpuVirtualAddressData);
/// @brief Dynamically resolves `NtGdiDdDDIMapGpuVirtualAddress` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIMapGpuVirtualAddress, NativeError> ResolveNtGdiDdDDIMapGpuVirtualAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIMapGpuVirtualAddress>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIMapGpuVirtualAddress");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIMapGpuVirtualAddress(void* mapGpuVirtualAddressData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIMapGpuVirtualAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mapGpuVirtualAddressData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIMarkDeviceAsError` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1210, `sa=0`).
/// @param markDeviceAsErrorData [in] Source type `D3DKMT_MARKDEVICEASERROR*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkMarkDeviceAsError` (0x424F30), ordinal 295, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIMarkDeviceAsError = NtStatus(CBNT_NTAPI*)(void* markDeviceAsErrorData);
/// @brief Dynamically resolves `NtGdiDdDDIMarkDeviceAsError` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIMarkDeviceAsError, NativeError> ResolveNtGdiDdDDIMarkDeviceAsError() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIMarkDeviceAsError>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIMarkDeviceAsError");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIMarkDeviceAsError(void* markDeviceAsErrorData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIMarkDeviceAsError();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(markDeviceAsErrorData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDINetDispGetNextChunkInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1211, `sa=3`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param optionValue [in] Source type `ULONG`.
/// @param length [in] Source type `SIZE_T`.
/// @param contextStruct [in] Source type `PVOID`.
/// @param inputBuffer2 [in] Source type `const void*`.
/// @param destination [out] Source type `PVOID`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkNetDispGetNextChunkInfo` (0x1C5C70), ordinal 296, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDINetDispGetNextChunkInfo = NtStatus(CBNT_NTAPI*)(
    const void* inputBuffer,
    std::uint32_t optionValue,
    SizeT length,
    void* contextStruct,
    const void* inputBuffer2,
    void* destination,
    void* outputBuffer);
/// @brief Dynamically resolves `NtGdiDdDDINetDispGetNextChunkInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDINetDispGetNextChunkInfo, NativeError> ResolveNtGdiDdDDINetDispGetNextChunkInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDINetDispGetNextChunkInfo>(s_cache, ModuleNames::Win32u, "NtGdiDdDDINetDispGetNextChunkInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDINetDispGetNextChunkInfo(
    const void* inputBuffer,
    std::uint32_t optionValue,
    SizeT length,
    void* contextStruct,
    const void* inputBuffer2,
    void* destination,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiDdDDINetDispGetNextChunkInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, optionValue, length, contextStruct, inputBuffer2, destination, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1212, `sa=0`).
/// @param source [in] Source type `const void*`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkNetDispQueryMiracastDisplayDeviceStatus` (0x1C6040), ordinal 297, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus = NtStatus(CBNT_NTAPI*)(const void* source, void* outputBuffer);
/// @brief Dynamically resolves `NtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus, NativeError> ResolveNtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus>(s_cache, ModuleNames::Win32u, "NtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus(const void* source, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1213, `sa=0`).
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkNetDispQueryMiracastDisplayDeviceSupport` (0x3F06D0), ordinal 298, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport = NtStatus(CBNT_NTAPI*)(void* outputBuffer);
/// @brief Dynamically resolves `NtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport, NativeError> ResolveNtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport>(s_cache, ModuleNames::Win32u, "NtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport(void* outputBuffer) noexcept
{
    const auto fn = ResolveNtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDINetDispStartMiracastDisplayDevice` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1214, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkNetDispStartMiracastDisplayDevice` (0x1C62C0), ordinal 299, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDINetDispStartMiracastDisplayDevice = NtStatus(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtGdiDdDDINetDispStartMiracastDisplayDevice` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDINetDispStartMiracastDisplayDevice, NativeError> ResolveNtGdiDdDDINetDispStartMiracastDisplayDevice() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDINetDispStartMiracastDisplayDevice>(s_cache, ModuleNames::Win32u, "NtGdiDdDDINetDispStartMiracastDisplayDevice");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDINetDispStartMiracastDisplayDevice(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtGdiDdDDINetDispStartMiracastDisplayDevice();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDINetDispStopMiracastDisplayDevice` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1215, `sa=0`).
/// @param source [in] Source type `const void*`.
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkNetDispStopMiracastDisplayDevice` (0x1C6530), ordinal 300, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDINetDispStopMiracastDisplayDevice = NtStatus(CBNT_NTAPI*)(const void* source, NtHandle objectHandle);
/// @brief Dynamically resolves `NtGdiDdDDINetDispStopMiracastDisplayDevice` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDINetDispStopMiracastDisplayDevice, NativeError> ResolveNtGdiDdDDINetDispStopMiracastDisplayDevice() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDINetDispStopMiracastDisplayDevice>(s_cache, ModuleNames::Win32u, "NtGdiDdDDINetDispStopMiracastDisplayDevice");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDINetDispStopMiracastDisplayDevice(const void* source, NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtGdiDdDDINetDispStopMiracastDisplayDevice();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, objectHandle);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOfferAllocations` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1216, `sa=0`).
/// @param offerAllocationsData [in] Source type `CONST D3DKMT_OFFERALLOCATIONS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOfferAllocations` (0x374B90), ordinal 301, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOfferAllocations = NtStatus(CBNT_NTAPI*)(const void* offerAllocationsData);
/// @brief Dynamically resolves `NtGdiDdDDIOfferAllocations` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOfferAllocations, NativeError> ResolveNtGdiDdDDIOfferAllocations() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOfferAllocations>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOfferAllocations");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOfferAllocations(const void* offerAllocationsData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOfferAllocations();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(offerAllocationsData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenAdapterFromDeviceName` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1217, `sa=0`).
/// @param openAdapterFromDeviceNameData [in,out] Source type `D3DKMT_OPENADAPTERFROMDEVICENAME*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenAdapterFromDeviceName` (0x31BFD0), ordinal 302, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOpenAdapterFromDeviceName = NtStatus(CBNT_NTAPI*)(void* openAdapterFromDeviceNameData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenAdapterFromDeviceName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenAdapterFromDeviceName, NativeError> ResolveNtGdiDdDDIOpenAdapterFromDeviceName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenAdapterFromDeviceName>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenAdapterFromDeviceName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenAdapterFromDeviceName(void* openAdapterFromDeviceNameData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenAdapterFromDeviceName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openAdapterFromDeviceNameData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenAdapterFromHdc` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1218, `sa=0`).
/// @param openAdapterFromHdcData [in,out] Source type `D3DKMT_OPENADAPTERFROMHDC*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenAdapterFromHdc` (0x3CBEB0), ordinal 303, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOpenAdapterFromHdc = NtStatus(CBNT_NTAPI*)(void* openAdapterFromHdcData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenAdapterFromHdc` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenAdapterFromHdc, NativeError> ResolveNtGdiDdDDIOpenAdapterFromHdc() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenAdapterFromHdc>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenAdapterFromHdc");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenAdapterFromHdc(void* openAdapterFromHdcData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenAdapterFromHdc();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openAdapterFromHdcData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenAdapterFromLuid` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1219, `sa=0`).
/// @param openAdapterFromLuidData [in,out] Source type `CONST D3DKMT_OPENADAPTERFROMLUID*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenAdapterFromLuid` (0x31D050), ordinal 304, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOpenAdapterFromLuid = NtStatus(CBNT_NTAPI*)(const void* openAdapterFromLuidData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenAdapterFromLuid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenAdapterFromLuid, NativeError> ResolveNtGdiDdDDIOpenAdapterFromLuid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenAdapterFromLuid>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenAdapterFromLuid");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenAdapterFromLuid(const void* openAdapterFromLuidData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenAdapterFromLuid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openAdapterFromLuidData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenBundleObjectNtHandleFromName` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x121A, `sa=0`).
/// @param openBundleObjectNtHandleFromNameData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenBundleObjectNtHandleFromName` (0x2030C0), ordinal 305, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIOpenBundleObjectNtHandleFromName = NtStatus(CBNT_NTAPI*)(const void* openBundleObjectNtHandleFromNameData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenBundleObjectNtHandleFromName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenBundleObjectNtHandleFromName, NativeError> ResolveNtGdiDdDDIOpenBundleObjectNtHandleFromName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenBundleObjectNtHandleFromName>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenBundleObjectNtHandleFromName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenBundleObjectNtHandleFromName(const void* openBundleObjectNtHandleFromNameData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenBundleObjectNtHandleFromName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openBundleObjectNtHandleFromNameData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenKeyedMutex` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x121B, `sa=0`).
/// @param openKeyedMutexData [in,out] Source type `D3DKMT_OPENKEYEDMUTEX*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenKeyedMutex` (0x2162F0), ordinal 306, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOpenKeyedMutex = NtStatus(CBNT_NTAPI*)(void* openKeyedMutexData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenKeyedMutex` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenKeyedMutex, NativeError> ResolveNtGdiDdDDIOpenKeyedMutex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenKeyedMutex>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenKeyedMutex");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenKeyedMutex(void* openKeyedMutexData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenKeyedMutex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openKeyedMutexData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenKeyedMutex2` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x121C, `sa=0`).
/// @param openKeyedMutexData [in,out] Source type `D3DKMT_OPENKEYEDMUTEX*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenKeyedMutex2` (0x3CC690), ordinal 307, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOpenKeyedMutex2 = NtStatus(CBNT_NTAPI*)(void* openKeyedMutexData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenKeyedMutex2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenKeyedMutex2, NativeError> ResolveNtGdiDdDDIOpenKeyedMutex2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenKeyedMutex2>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenKeyedMutex2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenKeyedMutex2(void* openKeyedMutexData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenKeyedMutex2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openKeyedMutexData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenKeyedMutexFromNtHandle` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x121D, `sa=0`).
/// @param openKeyedMutexFromNtHandleData [in,out] Source type `D3DKMT_OPENKEYEDMUTEXFROMNTHANDLE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenKeyedMutexFromNtHandle` (0x2032C0), ordinal 308, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOpenKeyedMutexFromNtHandle = NtStatus(CBNT_NTAPI*)(void* openKeyedMutexFromNtHandleData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenKeyedMutexFromNtHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenKeyedMutexFromNtHandle, NativeError> ResolveNtGdiDdDDIOpenKeyedMutexFromNtHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenKeyedMutexFromNtHandle>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenKeyedMutexFromNtHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenKeyedMutexFromNtHandle(void* openKeyedMutexFromNtHandleData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenKeyedMutexFromNtHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openKeyedMutexFromNtHandleData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenNtHandleFromName` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x121E, `sa=0`).
/// @param openNtHandleFromNameData [in,out] Source type `D3DKMT_OPENNTHANDLEFROMNAME*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenNtHandleFromName` (0x203640), ordinal 309, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOpenNtHandleFromName = NtStatus(CBNT_NTAPI*)(void* openNtHandleFromNameData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenNtHandleFromName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenNtHandleFromName, NativeError> ResolveNtGdiDdDDIOpenNtHandleFromName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenNtHandleFromName>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenNtHandleFromName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenNtHandleFromName(void* openNtHandleFromNameData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenNtHandleFromName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openNtHandleFromNameData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenProtectedSessionFromNtHandle` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x121F, `sa=0`).
/// @param openProtectedSessionFromNtHandleData [in,out] Source type `D3DKMT_OPENPROTECTEDSESSIONFROMNTHANDLE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenProtectedSessionFromNtHandle` (0x212B30), ordinal 310, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOpenProtectedSessionFromNtHandle = NtStatus(CBNT_NTAPI*)(void* openProtectedSessionFromNtHandleData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenProtectedSessionFromNtHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenProtectedSessionFromNtHandle, NativeError> ResolveNtGdiDdDDIOpenProtectedSessionFromNtHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenProtectedSessionFromNtHandle>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenProtectedSessionFromNtHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenProtectedSessionFromNtHandle(void* openProtectedSessionFromNtHandleData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenProtectedSessionFromNtHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openProtectedSessionFromNtHandleData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenResource` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1220, `sa=0`).
/// @param openResourceData [in,out] Source type `D3DKMT_OPENRESOURCE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenResource` (0x2BAE70), ordinal 311, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOpenResource = NtStatus(CBNT_NTAPI*)(void* openResourceData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenResource` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenResource, NativeError> ResolveNtGdiDdDDIOpenResource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenResource>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenResource");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenResource(void* openResourceData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenResource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openResourceData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenResourceFromNtHandle` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1221, `sa=0`).
/// @param openResourceFromNtHandleData [in,out] Source type `D3DKMT_OPENRESOURCEFROMNTHANDLE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenResourceFromNtHandle` (0x3EF060), ordinal 312, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOpenResourceFromNtHandle = NtStatus(CBNT_NTAPI*)(void* openResourceFromNtHandleData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenResourceFromNtHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenResourceFromNtHandle, NativeError> ResolveNtGdiDdDDIOpenResourceFromNtHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenResourceFromNtHandle>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenResourceFromNtHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenResourceFromNtHandle(void* openResourceFromNtHandleData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenResourceFromNtHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openResourceFromNtHandleData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenSwapChain` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1222, `sa=0`).
/// @param openSwapChainData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenSwapChain` (0x407030), ordinal 313, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIOpenSwapChain = NtStatus(CBNT_NTAPI*)(const void* openSwapChainData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenSwapChain` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenSwapChain, NativeError> ResolveNtGdiDdDDIOpenSwapChain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenSwapChain>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenSwapChain");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenSwapChain(const void* openSwapChainData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenSwapChain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openSwapChainData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenSyncObjectFromNtHandle` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1223, `sa=0`).
/// @param openSyncObjectFromNtHandleData [in,out] Source type `D3DKMT_OPENSYNCOBJECTFROMNTHANDLE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenSyncObjectFromNtHandle` (0x203840), ordinal 314, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOpenSyncObjectFromNtHandle = NtStatus(CBNT_NTAPI*)(void* openSyncObjectFromNtHandleData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenSyncObjectFromNtHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenSyncObjectFromNtHandle, NativeError> ResolveNtGdiDdDDIOpenSyncObjectFromNtHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenSyncObjectFromNtHandle>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenSyncObjectFromNtHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenSyncObjectFromNtHandle(void* openSyncObjectFromNtHandleData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenSyncObjectFromNtHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openSyncObjectFromNtHandleData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenSyncObjectFromNtHandle2` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1224, `sa=0`).
/// @param openSyncObjectFromNtHandleData [in,out] Source type `D3DKMT_OPENSYNCOBJECTFROMNTHANDLE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenSyncObjectFromNtHandle2` (0x347F20), ordinal 315, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOpenSyncObjectFromNtHandle2 = NtStatus(CBNT_NTAPI*)(void* openSyncObjectFromNtHandleData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenSyncObjectFromNtHandle2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenSyncObjectFromNtHandle2, NativeError> ResolveNtGdiDdDDIOpenSyncObjectFromNtHandle2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenSyncObjectFromNtHandle2>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenSyncObjectFromNtHandle2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenSyncObjectFromNtHandle2(void* openSyncObjectFromNtHandleData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenSyncObjectFromNtHandle2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openSyncObjectFromNtHandleData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenSyncObjectNtHandleFromName` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1225, `sa=0`).
/// @param openSyncObjectNtHandleFromNameData [in,out] Source type `D3DKMT_OPENSYNCOBJECTNTHANDLEFROMNAME*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenSyncObjectNtHandleFromName` (0x203EA0), ordinal 316, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOpenSyncObjectNtHandleFromName = NtStatus(CBNT_NTAPI*)(void* openSyncObjectNtHandleFromNameData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenSyncObjectNtHandleFromName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenSyncObjectNtHandleFromName, NativeError> ResolveNtGdiDdDDIOpenSyncObjectNtHandleFromName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenSyncObjectNtHandleFromName>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenSyncObjectNtHandleFromName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenSyncObjectNtHandleFromName(void* openSyncObjectNtHandleFromNameData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenSyncObjectNtHandleFromName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openSyncObjectNtHandleFromNameData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOpenSynchronizationObject` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1226, `sa=0`).
/// @param openSynchronizationObjectData [in,out] Source type `D3DKMT_OPENSYNCHRONIZATIONOBJECT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOpenSynchronizationObject` (0x347060), ordinal 317, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOpenSynchronizationObject = NtStatus(CBNT_NTAPI*)(void* openSynchronizationObjectData);
/// @brief Dynamically resolves `NtGdiDdDDIOpenSynchronizationObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOpenSynchronizationObject, NativeError> ResolveNtGdiDdDDIOpenSynchronizationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOpenSynchronizationObject>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOpenSynchronizationObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOpenSynchronizationObject(void* openSynchronizationObjectData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOpenSynchronizationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(openSynchronizationObjectData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOutputDuplGetFrameInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1227, `sa=0`).
/// @param outputDuplGetFrameInfoData [in,out] Source type `D3DKMT_OUTPUTDUPL_GET_FRAMEINFO*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOutputDuplGetFrameInfo` (0x3CEB50), ordinal 318, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOutputDuplGetFrameInfo = NtStatus(CBNT_NTAPI*)(void* outputDuplGetFrameInfoData);
/// @brief Dynamically resolves `NtGdiDdDDIOutputDuplGetFrameInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOutputDuplGetFrameInfo, NativeError> ResolveNtGdiDdDDIOutputDuplGetFrameInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOutputDuplGetFrameInfo>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOutputDuplGetFrameInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOutputDuplGetFrameInfo(void* outputDuplGetFrameInfoData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOutputDuplGetFrameInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputDuplGetFrameInfoData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOutputDuplGetMetaData` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1228, `sa=0`).
/// @param outputDuplGetMetaDataData [in,out] Source type `D3DKMT_OUTPUTDUPL_METADATA*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOutputDuplGetMetaData` (0x441980), ordinal 319, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOutputDuplGetMetaData = NtStatus(CBNT_NTAPI*)(void* outputDuplGetMetaDataData);
/// @brief Dynamically resolves `NtGdiDdDDIOutputDuplGetMetaData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOutputDuplGetMetaData, NativeError> ResolveNtGdiDdDDIOutputDuplGetMetaData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOutputDuplGetMetaData>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOutputDuplGetMetaData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOutputDuplGetMetaData(void* outputDuplGetMetaDataData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOutputDuplGetMetaData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputDuplGetMetaDataData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOutputDuplGetPointerShapeData` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1229, `sa=0`).
/// @param outputDuplGetPointerShapeDataData [in,out] Source type `D3DKMT_OUTPUTDUPL_GET_POINTER_SHAPE_DATA*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOutputDuplGetPointerShapeData` (0x3D7A30), ordinal 320, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOutputDuplGetPointerShapeData = NtStatus(CBNT_NTAPI*)(void* outputDuplGetPointerShapeDataData);
/// @brief Dynamically resolves `NtGdiDdDDIOutputDuplGetPointerShapeData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOutputDuplGetPointerShapeData, NativeError> ResolveNtGdiDdDDIOutputDuplGetPointerShapeData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOutputDuplGetPointerShapeData>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOutputDuplGetPointerShapeData");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOutputDuplGetPointerShapeData(void* outputDuplGetPointerShapeDataData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOutputDuplGetPointerShapeData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputDuplGetPointerShapeDataData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOutputDuplPresent` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x122A, `sa=0`).
/// @param outputDuplPresentData [in] Source type `CONST D3DKMT_OUTPUTDUPLPRESENT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOutputDuplPresent` (0x33E7A0), ordinal 321, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOutputDuplPresent = NtStatus(CBNT_NTAPI*)(const void* outputDuplPresentData);
/// @brief Dynamically resolves `NtGdiDdDDIOutputDuplPresent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOutputDuplPresent, NativeError> ResolveNtGdiDdDDIOutputDuplPresent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOutputDuplPresent>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOutputDuplPresent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOutputDuplPresent(const void* outputDuplPresentData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOutputDuplPresent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputDuplPresentData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIOutputDuplReleaseFrame` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x122B, `sa=0`).
/// @param outputDuplReleaseFrameData [in,out] Source type `D3DKMT_OUTPUTDUPL_RELEASE_FRAME*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkOutputDuplReleaseFrame` (0x3AC7E0), ordinal 322, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIOutputDuplReleaseFrame = NtStatus(CBNT_NTAPI*)(void* outputDuplReleaseFrameData);
/// @brief Dynamically resolves `NtGdiDdDDIOutputDuplReleaseFrame` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIOutputDuplReleaseFrame, NativeError> ResolveNtGdiDdDDIOutputDuplReleaseFrame() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIOutputDuplReleaseFrame>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIOutputDuplReleaseFrame");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIOutputDuplReleaseFrame(void* outputDuplReleaseFrameData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIOutputDuplReleaseFrame();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputDuplReleaseFrameData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIPollDisplayChildren` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x122C, `sa=0`).
/// @param pollDisplayChildrenData [in] Source type `CONST D3DKMT_POLLDISPLAYCHILDREN*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkPollDisplayChildren` (0x3E7600), ordinal 323, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIPollDisplayChildren = NtStatus(CBNT_NTAPI*)(const void* pollDisplayChildrenData);
/// @brief Dynamically resolves `NtGdiDdDDIPollDisplayChildren` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIPollDisplayChildren, NativeError> ResolveNtGdiDdDDIPollDisplayChildren() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIPollDisplayChildren>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIPollDisplayChildren");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIPollDisplayChildren(const void* pollDisplayChildrenData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIPollDisplayChildren();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pollDisplayChildrenData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIPresent` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x122D, `sa=0`).
/// @param presentData [in,out] Source type `D3DKMT_PRESENT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkPresent` (0x32CD00), ordinal 324, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIPresent = NtStatus(CBNT_NTAPI*)(void* presentData);
/// @brief Dynamically resolves `NtGdiDdDDIPresent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIPresent, NativeError> ResolveNtGdiDdDDIPresent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIPresent>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIPresent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIPresent(void* presentData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIPresent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(presentData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIPresentMultiPlaneOverlay` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x122E, `sa=0`).
/// @param presentMultiPlaneOverlayData [in,optional] Source type `CONST D3DKMT_PRESENT_MULTIPLANE_OVERLAY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkPresentMultiPlaneOverlay` (0x1FF2F0), ordinal 325, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIPresentMultiPlaneOverlay = NtStatus(CBNT_NTAPI*)(const void* presentMultiPlaneOverlayData);
/// @brief Dynamically resolves `NtGdiDdDDIPresentMultiPlaneOverlay` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIPresentMultiPlaneOverlay, NativeError> ResolveNtGdiDdDDIPresentMultiPlaneOverlay() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIPresentMultiPlaneOverlay>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIPresentMultiPlaneOverlay");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIPresentMultiPlaneOverlay(const void* presentMultiPlaneOverlayData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIPresentMultiPlaneOverlay();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(presentMultiPlaneOverlayData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIPresentMultiPlaneOverlay2` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x122F, `sa=0`).
/// @param presentMultiPlaneOverlayData [in,optional] Source type `CONST D3DKMT_PRESENT_MULTIPLANE_OVERLAY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkPresentMultiPlaneOverlay2` (0x1FFE20), ordinal 326, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIPresentMultiPlaneOverlay2 = NtStatus(CBNT_NTAPI*)(const void* presentMultiPlaneOverlayData);
/// @brief Dynamically resolves `NtGdiDdDDIPresentMultiPlaneOverlay2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIPresentMultiPlaneOverlay2, NativeError> ResolveNtGdiDdDDIPresentMultiPlaneOverlay2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIPresentMultiPlaneOverlay2>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIPresentMultiPlaneOverlay2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIPresentMultiPlaneOverlay2(const void* presentMultiPlaneOverlayData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIPresentMultiPlaneOverlay2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(presentMultiPlaneOverlayData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIPresentMultiPlaneOverlay3` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1230, `sa=0`).
/// @param presentMultiPlaneOverlayData [in,optional] Source type `CONST D3DKMT_PRESENT_MULTIPLANE_OVERLAY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkPresentMultiPlaneOverlay3` (0x43F7B0), ordinal 327, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIPresentMultiPlaneOverlay3 = NtStatus(CBNT_NTAPI*)(const void* presentMultiPlaneOverlayData);
/// @brief Dynamically resolves `NtGdiDdDDIPresentMultiPlaneOverlay3` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIPresentMultiPlaneOverlay3, NativeError> ResolveNtGdiDdDDIPresentMultiPlaneOverlay3() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIPresentMultiPlaneOverlay3>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIPresentMultiPlaneOverlay3");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIPresentMultiPlaneOverlay3(const void* presentMultiPlaneOverlayData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIPresentMultiPlaneOverlay3();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(presentMultiPlaneOverlayData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIPresentRedirected` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1231, `sa=0`).
/// @param presentRedirectedData [in] Source type `D3DKMT_PRESENT_REDIRECTED*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkPresentRedirected` (0x36ACC0), ordinal 328, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIPresentRedirected = NtStatus(CBNT_NTAPI*)(void* presentRedirectedData);
/// @brief Dynamically resolves `NtGdiDdDDIPresentRedirected` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIPresentRedirected, NativeError> ResolveNtGdiDdDDIPresentRedirected() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIPresentRedirected>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIPresentRedirected");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIPresentRedirected(void* presentRedirectedData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIPresentRedirected();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(presentRedirectedData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIQueryAdapterInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1232, `sa=0`).
/// @param queryAdapterInfoData [in,out] Source type `CONST D3DKMT_QUERYADAPTERINFO*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkQueryAdapterInfo` (0x3A4E30), ordinal 329, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIQueryAdapterInfo = NtStatus(CBNT_NTAPI*)(const void* queryAdapterInfoData);
/// @brief Dynamically resolves `NtGdiDdDDIQueryAdapterInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIQueryAdapterInfo, NativeError> ResolveNtGdiDdDDIQueryAdapterInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIQueryAdapterInfo>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIQueryAdapterInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIQueryAdapterInfo(const void* queryAdapterInfoData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIQueryAdapterInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(queryAdapterInfoData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIQueryAllocationResidency` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1233, `sa=0`).
/// @param queryAllocationResidencyData [in] Source type `CONST D3DKMT_QUERYALLOCATIONRESIDENCY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkQueryAllocationResidency` (0x1CE2E0), ordinal 330, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIQueryAllocationResidency = NtStatus(CBNT_NTAPI*)(const void* queryAllocationResidencyData);
/// @brief Dynamically resolves `NtGdiDdDDIQueryAllocationResidency` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIQueryAllocationResidency, NativeError> ResolveNtGdiDdDDIQueryAllocationResidency() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIQueryAllocationResidency>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIQueryAllocationResidency");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIQueryAllocationResidency(const void* queryAllocationResidencyData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIQueryAllocationResidency();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(queryAllocationResidencyData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIQueryClockCalibration` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1234, `sa=0`).
/// @param queryClockCalibrationData [in,out] Source type `D3DKMT_QUERYCLOCKCALIBRATION*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkQueryClockCalibration` (0x391CA0), ordinal 331, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIQueryClockCalibration = NtStatus(CBNT_NTAPI*)(void* queryClockCalibrationData);
/// @brief Dynamically resolves `NtGdiDdDDIQueryClockCalibration` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIQueryClockCalibration, NativeError> ResolveNtGdiDdDDIQueryClockCalibration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIQueryClockCalibration>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIQueryClockCalibration");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIQueryClockCalibration(void* queryClockCalibrationData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIQueryClockCalibration();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(queryClockCalibrationData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIQueryFSEBlock` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1235, `sa=0`).
/// @param queryFSEBlockData [in,out] Source type `D3DKMT_QUERYFSEBLOCK*`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_SUPPORTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `dxgkrnl.sys!DxgkQueryFSEBlock` (0x1AF050) [ICF-folded with `W32kStub_GreSfmOpenTokenEvent`], ordinal 332, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIQueryFSEBlock = NtStatus(CBNT_NTAPI*)(void* queryFSEBlockData);
/// @brief Dynamically resolves `NtGdiDdDDIQueryFSEBlock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIQueryFSEBlock, NativeError> ResolveNtGdiDdDDIQueryFSEBlock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIQueryFSEBlock>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIQueryFSEBlock");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIQueryFSEBlock(void* queryFSEBlockData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIQueryFSEBlock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(queryFSEBlockData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIQueryProcessOfferInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1236, `sa=0`).
/// @param queryProcessOfferInfoData [in,out] Source type `D3DKMT_QUERYPROCESSOFFERINFO*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkQueryProcessOfferInfo` (0x2CA630), ordinal 333, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIQueryProcessOfferInfo = NtStatus(CBNT_NTAPI*)(void* queryProcessOfferInfoData);
/// @brief Dynamically resolves `NtGdiDdDDIQueryProcessOfferInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIQueryProcessOfferInfo, NativeError> ResolveNtGdiDdDDIQueryProcessOfferInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIQueryProcessOfferInfo>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIQueryProcessOfferInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIQueryProcessOfferInfo(void* queryProcessOfferInfoData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIQueryProcessOfferInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(queryProcessOfferInfoData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIQueryProtectedSessionInfoFromNtHandle` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1237, `sa=0`).
/// @param protectedSessionInfo [in,out] Source type `D3DKMT_QUERYPROTECTEDSESSIONINFOFROMNTHANDLE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkQueryProtectedSessionInfoFromNtHandle` (0x213100), ordinal 334, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIQueryProtectedSessionInfoFromNtHandle = NtStatus(CBNT_NTAPI*)(void* protectedSessionInfo);
/// @brief Dynamically resolves `NtGdiDdDDIQueryProtectedSessionInfoFromNtHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIQueryProtectedSessionInfoFromNtHandle, NativeError> ResolveNtGdiDdDDIQueryProtectedSessionInfoFromNtHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIQueryProtectedSessionInfoFromNtHandle>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIQueryProtectedSessionInfoFromNtHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIQueryProtectedSessionInfoFromNtHandle(void* protectedSessionInfo) noexcept
{
    const auto fn = ResolveNtGdiDdDDIQueryProtectedSessionInfoFromNtHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(protectedSessionInfo);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIQueryProtectedSessionStatus` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1238, `sa=0`).
/// @param queryProtectedSessionStatusData [in,out] Source type `D3DKMT_QUERYPROTECTEDSESSIONSTATUS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkQueryProtectedSessionStatus` (0x213630), ordinal 335, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIQueryProtectedSessionStatus = NtStatus(CBNT_NTAPI*)(void* queryProtectedSessionStatusData);
/// @brief Dynamically resolves `NtGdiDdDDIQueryProtectedSessionStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIQueryProtectedSessionStatus, NativeError> ResolveNtGdiDdDDIQueryProtectedSessionStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIQueryProtectedSessionStatus>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIQueryProtectedSessionStatus");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIQueryProtectedSessionStatus(void* queryProtectedSessionStatusData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIQueryProtectedSessionStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(queryProtectedSessionStatusData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1239, `sa=0`).
/// @param remoteVidPnSourceInfo [in,out] Source type `D3DKMT_QUERYREMOTEVIDPNSOURCEFROMGDIDISPLAYNAME*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkQueryRemoteVidPnSourceFromGdiDisplayName` (0x74560), ordinal 336, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName = NtStatus(CBNT_NTAPI*)(void* remoteVidPnSourceInfo);
/// @brief Dynamically resolves `NtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName, NativeError> ResolveNtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName(void* remoteVidPnSourceInfo) noexcept
{
    const auto fn = ResolveNtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(remoteVidPnSourceInfo);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIQueryResourceInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x123A, `sa=0`).
/// @param queryResourceInfoData [in,out] Source type `D3DKMT_QUERYRESOURCEINFO*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkQueryResourceInfo` (0x3AE120), ordinal 337, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIQueryResourceInfo = NtStatus(CBNT_NTAPI*)(void* queryResourceInfoData);
/// @brief Dynamically resolves `NtGdiDdDDIQueryResourceInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIQueryResourceInfo, NativeError> ResolveNtGdiDdDDIQueryResourceInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIQueryResourceInfo>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIQueryResourceInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIQueryResourceInfo(void* queryResourceInfoData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIQueryResourceInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(queryResourceInfoData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIQueryResourceInfoFromNtHandle` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x123B, `sa=0`).
/// @param queryResourceInfoFromNtHandleData [in,out] Source type `D3DKMT_QUERYRESOURCEINFOFROMNTHANDLE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkQueryResourceInfoFromNtHandle` (0x3AB150), ordinal 338, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIQueryResourceInfoFromNtHandle = NtStatus(CBNT_NTAPI*)(void* queryResourceInfoFromNtHandleData);
/// @brief Dynamically resolves `NtGdiDdDDIQueryResourceInfoFromNtHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIQueryResourceInfoFromNtHandle, NativeError> ResolveNtGdiDdDDIQueryResourceInfoFromNtHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIQueryResourceInfoFromNtHandle>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIQueryResourceInfoFromNtHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIQueryResourceInfoFromNtHandle(void* queryResourceInfoFromNtHandleData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIQueryResourceInfoFromNtHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(queryResourceInfoFromNtHandleData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIQueryStatistics` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x123C, `sa=0`).
/// @param queryStatisticsData [in] Source type `CONST D3DKMT_QUERYSTATISTICS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkQueryStatistics` (0x3B05D0), ordinal 339, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIQueryStatistics = NtStatus(CBNT_NTAPI*)(const void* queryStatisticsData);
/// @brief Dynamically resolves `NtGdiDdDDIQueryStatistics` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIQueryStatistics, NativeError> ResolveNtGdiDdDDIQueryStatistics() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIQueryStatistics>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIQueryStatistics");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIQueryStatistics(const void* queryStatisticsData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIQueryStatistics();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(queryStatisticsData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIQueryVidPnExclusiveOwnership` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x123D, `sa=0`).
/// @param queryVidPnExclusiveOwnershipData [in,out] Source type `D3DKMT_QUERYVIDPNEXCLUSIVEOWNERSHIP*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkQueryVidPnExclusiveOwnership` (0x2CA800), ordinal 340, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIQueryVidPnExclusiveOwnership = NtStatus(CBNT_NTAPI*)(void* queryVidPnExclusiveOwnershipData);
/// @brief Dynamically resolves `NtGdiDdDDIQueryVidPnExclusiveOwnership` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIQueryVidPnExclusiveOwnership, NativeError> ResolveNtGdiDdDDIQueryVidPnExclusiveOwnership() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIQueryVidPnExclusiveOwnership>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIQueryVidPnExclusiveOwnership");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIQueryVidPnExclusiveOwnership(void* queryVidPnExclusiveOwnershipData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIQueryVidPnExclusiveOwnership();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(queryVidPnExclusiveOwnershipData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIQueryVideoMemoryInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x123E, `sa=0`).
/// @param queryVideoMemoryInfoData [in,out] Source type `D3DKMT_QUERYVIDEOMEMORYINFO*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkQueryVideoMemoryInfo` (0x388C90), ordinal 341, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIQueryVideoMemoryInfo = NtStatus(CBNT_NTAPI*)(void* queryVideoMemoryInfoData);
/// @brief Dynamically resolves `NtGdiDdDDIQueryVideoMemoryInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIQueryVideoMemoryInfo, NativeError> ResolveNtGdiDdDDIQueryVideoMemoryInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIQueryVideoMemoryInfo>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIQueryVideoMemoryInfo");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIQueryVideoMemoryInfo(void* queryVideoMemoryInfoData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIQueryVideoMemoryInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(queryVideoMemoryInfoData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIReclaimAllocations` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x123F, `sa=0`).
/// @param reclaimAllocationsData [in,out] Source type `CONST D3DKMT_RECLAIMALLOCATIONS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkReclaimAllocations` (0x36E700), ordinal 342, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIReclaimAllocations = NtStatus(CBNT_NTAPI*)(const void* reclaimAllocationsData);
/// @brief Dynamically resolves `NtGdiDdDDIReclaimAllocations` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIReclaimAllocations, NativeError> ResolveNtGdiDdDDIReclaimAllocations() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIReclaimAllocations>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIReclaimAllocations");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIReclaimAllocations(const void* reclaimAllocationsData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIReclaimAllocations();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reclaimAllocationsData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIReclaimAllocations2` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1240, `sa=0`).
/// @param reclaimAllocationsData [in,out] Source type `CONST D3DKMT_RECLAIMALLOCATIONS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkReclaimAllocations2` (0x36EB20), ordinal 343, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIReclaimAllocations2 = NtStatus(CBNT_NTAPI*)(const void* reclaimAllocationsData);
/// @brief Dynamically resolves `NtGdiDdDDIReclaimAllocations2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIReclaimAllocations2, NativeError> ResolveNtGdiDdDDIReclaimAllocations2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIReclaimAllocations2>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIReclaimAllocations2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIReclaimAllocations2(const void* reclaimAllocationsData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIReclaimAllocations2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reclaimAllocationsData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIReleaseKeyedMutex` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1241, `sa=0`).
/// @param releaseKeyedMutexData [in,out] Source type `D3DKMT_RELEASEKEYEDMUTEX*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkReleaseKeyedMutex` (0x216650), ordinal 344, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIReleaseKeyedMutex = NtStatus(CBNT_NTAPI*)(void* releaseKeyedMutexData);
/// @brief Dynamically resolves `NtGdiDdDDIReleaseKeyedMutex` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIReleaseKeyedMutex, NativeError> ResolveNtGdiDdDDIReleaseKeyedMutex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIReleaseKeyedMutex>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIReleaseKeyedMutex");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIReleaseKeyedMutex(void* releaseKeyedMutexData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIReleaseKeyedMutex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(releaseKeyedMutexData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIReleaseKeyedMutex2` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1242, `sa=0`).
/// @param releaseKeyedMutexData [in,out] Source type `D3DKMT_RELEASEKEYEDMUTEX*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkReleaseKeyedMutex2` (0x392780), ordinal 345, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIReleaseKeyedMutex2 = NtStatus(CBNT_NTAPI*)(void* releaseKeyedMutexData);
/// @brief Dynamically resolves `NtGdiDdDDIReleaseKeyedMutex2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIReleaseKeyedMutex2, NativeError> ResolveNtGdiDdDDIReleaseKeyedMutex2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIReleaseKeyedMutex2>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIReleaseKeyedMutex2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIReleaseKeyedMutex2(void* releaseKeyedMutexData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIReleaseKeyedMutex2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(releaseKeyedMutexData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIReleaseProcessVidPnSourceOwners` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1243, `sa=0`).
/// @param processHandle [in] Source type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkReleaseProcessVidPnSourceOwners` (0x210310), ordinal 346, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIReleaseProcessVidPnSourceOwners = NtStatus(CBNT_NTAPI*)(NtHandle processHandle);
/// @brief Dynamically resolves `NtGdiDdDDIReleaseProcessVidPnSourceOwners` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIReleaseProcessVidPnSourceOwners, NativeError> ResolveNtGdiDdDDIReleaseProcessVidPnSourceOwners() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIReleaseProcessVidPnSourceOwners>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIReleaseProcessVidPnSourceOwners");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIReleaseProcessVidPnSourceOwners(NtHandle processHandle) noexcept
{
    const auto fn = ResolveNtGdiDdDDIReleaseProcessVidPnSourceOwners();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIReleaseSwapChain` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1244, `sa=0`).
/// @param releaseSwapChainData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkReleaseSwapChain` (0x3A12B0), ordinal 347, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIReleaseSwapChain = NtStatus(CBNT_NTAPI*)(const void* releaseSwapChainData);
/// @brief Dynamically resolves `NtGdiDdDDIReleaseSwapChain` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIReleaseSwapChain, NativeError> ResolveNtGdiDdDDIReleaseSwapChain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIReleaseSwapChain>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIReleaseSwapChain");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIReleaseSwapChain(const void* releaseSwapChainData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIReleaseSwapChain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(releaseSwapChainData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIRemoveSurfaceFromSwapChain` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1245, `sa=0`).
/// @param removeSurfaceFromSwapChainData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkRemoveSurfaceFromSwapChain` (0x21F5E0), ordinal 348, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIRemoveSurfaceFromSwapChain = NtStatus(CBNT_NTAPI*)(const void* removeSurfaceFromSwapChainData);
/// @brief Dynamically resolves `NtGdiDdDDIRemoveSurfaceFromSwapChain` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIRemoveSurfaceFromSwapChain, NativeError> ResolveNtGdiDdDDIRemoveSurfaceFromSwapChain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIRemoveSurfaceFromSwapChain>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIRemoveSurfaceFromSwapChain");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIRemoveSurfaceFromSwapChain(const void* removeSurfaceFromSwapChainData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIRemoveSurfaceFromSwapChain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(removeSurfaceFromSwapChainData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIRender` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1246, `sa=0`).
/// @param renderData [in,out] Source type `D3DKMT_RENDER*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkRender` (0x37A1B0), ordinal 349, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIRender = NtStatus(CBNT_NTAPI*)(void* renderData);
/// @brief Dynamically resolves `NtGdiDdDDIRender` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIRender, NativeError> ResolveNtGdiDdDDIRender() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIRender>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIRender");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIRender(void* renderData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIRender();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(renderData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIReserveGpuVirtualAddress` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1247, `sa=0`).
/// @param reserveGpuVirtualAddressData [in,out] Source type `D3DDDI_RESERVEGPUVIRTUALADDRESS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkReserveGpuVirtualAddress` (0x3C2DF0), ordinal 350, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIReserveGpuVirtualAddress = NtStatus(CBNT_NTAPI*)(void* reserveGpuVirtualAddressData);
/// @brief Dynamically resolves `NtGdiDdDDIReserveGpuVirtualAddress` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIReserveGpuVirtualAddress, NativeError> ResolveNtGdiDdDDIReserveGpuVirtualAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIReserveGpuVirtualAddress>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIReserveGpuVirtualAddress");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIReserveGpuVirtualAddress(void* reserveGpuVirtualAddressData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIReserveGpuVirtualAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(reserveGpuVirtualAddressData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetAllocationPriority` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1248, `sa=0`).
/// @param setAllocationPriorityData [in] Source type `CONST D3DKMT_SETALLOCATIONPRIORITY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetAllocationPriority` (0x352DC0), ordinal 351, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISetAllocationPriority = NtStatus(CBNT_NTAPI*)(const void* setAllocationPriorityData);
/// @brief Dynamically resolves `NtGdiDdDDISetAllocationPriority` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetAllocationPriority, NativeError> ResolveNtGdiDdDDISetAllocationPriority() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetAllocationPriority>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetAllocationPriority");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetAllocationPriority(const void* setAllocationPriorityData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetAllocationPriority();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setAllocationPriorityData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetContextInProcessSchedulingPriority` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1249, `sa=0`).
/// @param schedulingPriority [in] Source type `CONST D3DKMT_SETCONTEXTINPROCESSSCHEDULINGPRIORITY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetContextInProcessSchedulingPriority` (0x3EB670), ordinal 352, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISetContextInProcessSchedulingPriority = NtStatus(CBNT_NTAPI*)(const void* schedulingPriority);
/// @brief Dynamically resolves `NtGdiDdDDISetContextInProcessSchedulingPriority` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetContextInProcessSchedulingPriority, NativeError> ResolveNtGdiDdDDISetContextInProcessSchedulingPriority() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetContextInProcessSchedulingPriority>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetContextInProcessSchedulingPriority");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetContextInProcessSchedulingPriority(const void* schedulingPriority) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetContextInProcessSchedulingPriority();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(schedulingPriority);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetContextSchedulingPriority` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x124A, `sa=0`).
/// @param setContextSchedulingPriorityData [in] Source type `CONST D3DKMT_SETCONTEXTSCHEDULINGPRIORITY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetContextSchedulingPriority` (0x40A940), ordinal 353, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISetContextSchedulingPriority = NtStatus(CBNT_NTAPI*)(const void* setContextSchedulingPriorityData);
/// @brief Dynamically resolves `NtGdiDdDDISetContextSchedulingPriority` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetContextSchedulingPriority, NativeError> ResolveNtGdiDdDDISetContextSchedulingPriority() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetContextSchedulingPriority>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetContextSchedulingPriority");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetContextSchedulingPriority(const void* setContextSchedulingPriorityData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetContextSchedulingPriority();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setContextSchedulingPriorityData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetDisplayMode` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x124B, `sa=0`).
/// @param setDisplayModeData [in,out] Source type `CONST D3DKMT_SETDISPLAYMODE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetDisplayMode` (0x309570), ordinal 354, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISetDisplayMode = NtStatus(CBNT_NTAPI*)(const void* setDisplayModeData);
/// @brief Dynamically resolves `NtGdiDdDDISetDisplayMode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetDisplayMode, NativeError> ResolveNtGdiDdDDISetDisplayMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetDisplayMode>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetDisplayMode");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetDisplayMode(const void* setDisplayModeData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetDisplayMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setDisplayModeData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetDodIndirectSwapchain` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x124C, `sa=0`).
/// @param setDodIndirectSwapchainData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetDodIndirectSwapchain` (0x1C6CE0), ordinal 355, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDISetDodIndirectSwapchain = NtStatus(CBNT_NTAPI*)(const void* setDodIndirectSwapchainData);
/// @brief Dynamically resolves `NtGdiDdDDISetDodIndirectSwapchain` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetDodIndirectSwapchain, NativeError> ResolveNtGdiDdDDISetDodIndirectSwapchain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetDodIndirectSwapchain>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetDodIndirectSwapchain");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetDodIndirectSwapchain(const void* setDodIndirectSwapchainData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetDodIndirectSwapchain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setDodIndirectSwapchainData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetFSEBlock` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x124D, `sa=0`).
/// @param setFSEBlockData [in] Source type `CONST D3DKMT_SETFSEBLOCK*`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_SUPPORTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetFSEBlock` (0x1AF050) [ICF-folded with `W32kStub_GreSfmOpenTokenEvent`], ordinal 356, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISetFSEBlock = NtStatus(CBNT_NTAPI*)(const void* setFSEBlockData);
/// @brief Dynamically resolves `NtGdiDdDDISetFSEBlock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetFSEBlock, NativeError> ResolveNtGdiDdDDISetFSEBlock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetFSEBlock>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetFSEBlock");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetFSEBlock(const void* setFSEBlockData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetFSEBlock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setFSEBlockData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetGammaRamp` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x124E, `sa=0`).
/// @param setGammaRampData [in] Source type `CONST D3DKMT_SETGAMMARAMP*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetGammaRamp` (0x429350), ordinal 357, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISetGammaRamp = NtStatus(CBNT_NTAPI*)(const void* setGammaRampData);
/// @brief Dynamically resolves `NtGdiDdDDISetGammaRamp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetGammaRamp, NativeError> ResolveNtGdiDdDDISetGammaRamp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetGammaRamp>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetGammaRamp");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetGammaRamp(const void* setGammaRampData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetGammaRamp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setGammaRampData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetHwProtectionTeardownRecovery` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x124F, `sa=0`).
/// @param setHwProtectionTeardownRecoveryData [in] Source type `D3DKMT_SETHWPROTECTIONTEARDOWNRECOVERY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetHwProtectionTeardownRecovery` (0x74610), ordinal 358, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISetHwProtectionTeardownRecovery = NtStatus(CBNT_NTAPI*)(void* setHwProtectionTeardownRecoveryData);
/// @brief Dynamically resolves `NtGdiDdDDISetHwProtectionTeardownRecovery` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetHwProtectionTeardownRecovery, NativeError> ResolveNtGdiDdDDISetHwProtectionTeardownRecovery() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetHwProtectionTeardownRecovery>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetHwProtectionTeardownRecovery");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetHwProtectionTeardownRecovery(void* setHwProtectionTeardownRecoveryData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetHwProtectionTeardownRecovery();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setHwProtectionTeardownRecoveryData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetMemoryBudgetTarget` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1250, `sa=0`).
/// @param setMemoryBudgetTargetData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetMemoryBudgetTarget` (0x3FED00), ordinal 359, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDISetMemoryBudgetTarget = NtStatus(CBNT_NTAPI*)(const void* setMemoryBudgetTargetData);
/// @brief Dynamically resolves `NtGdiDdDDISetMemoryBudgetTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetMemoryBudgetTarget, NativeError> ResolveNtGdiDdDDISetMemoryBudgetTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetMemoryBudgetTarget>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetMemoryBudgetTarget");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetMemoryBudgetTarget(const void* setMemoryBudgetTargetData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetMemoryBudgetTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setMemoryBudgetTargetData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetMonitorColorSpaceTransform` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1251, `sa=0`).
/// @param setMonitorColorSpaceTransformData [in] Source type `D3DKMT_SET_COLORSPACE_TRANSFORM*`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_SUPPORTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetMonitorColorSpaceTransform` (0x1AF050) [ICF-folded with `W32kStub_GreSfmOpenTokenEvent`], ordinal 360, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISetMonitorColorSpaceTransform = NtStatus(CBNT_NTAPI*)(void* setMonitorColorSpaceTransformData);
/// @brief Dynamically resolves `NtGdiDdDDISetMonitorColorSpaceTransform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetMonitorColorSpaceTransform, NativeError> ResolveNtGdiDdDDISetMonitorColorSpaceTransform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetMonitorColorSpaceTransform>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetMonitorColorSpaceTransform");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetMonitorColorSpaceTransform(void* setMonitorColorSpaceTransformData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetMonitorColorSpaceTransform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setMonitorColorSpaceTransformData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetProcessDeviceRemovalSupport` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1252, `sa=0`).
/// @param setProcessDeviceRemovalSupportData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetProcessDeviceRemovalSupport` (0x407F80), ordinal 361, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDISetProcessDeviceRemovalSupport = NtStatus(CBNT_NTAPI*)(const void* setProcessDeviceRemovalSupportData);
/// @brief Dynamically resolves `NtGdiDdDDISetProcessDeviceRemovalSupport` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetProcessDeviceRemovalSupport, NativeError> ResolveNtGdiDdDDISetProcessDeviceRemovalSupport() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetProcessDeviceRemovalSupport>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetProcessDeviceRemovalSupport");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetProcessDeviceRemovalSupport(const void* setProcessDeviceRemovalSupportData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetProcessDeviceRemovalSupport();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setProcessDeviceRemovalSupportData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetProcessSchedulingPriorityBand` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1253, `sa=0`).
/// @param setProcessSchedulingPriorityBandData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetProcessSchedulingPriorityBand` (0x2104A0), ordinal 362, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDISetProcessSchedulingPriorityBand = NtStatus(CBNT_NTAPI*)(const void* setProcessSchedulingPriorityBandData);
/// @brief Dynamically resolves `NtGdiDdDDISetProcessSchedulingPriorityBand` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetProcessSchedulingPriorityBand, NativeError> ResolveNtGdiDdDDISetProcessSchedulingPriorityBand() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetProcessSchedulingPriorityBand>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetProcessSchedulingPriorityBand");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetProcessSchedulingPriorityBand(const void* setProcessSchedulingPriorityBandData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetProcessSchedulingPriorityBand();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setProcessSchedulingPriorityBandData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetProcessSchedulingPriorityClass` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1254, `sa=0`).
/// @param processHandle [in] Source type `HANDLE`.
/// @param priorityClass [in] Source type `D3DKMT_SCHEDULINGPRIORITYCLASS`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetProcessSchedulingPriorityClass` (0x195670), ordinal 363, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISetProcessSchedulingPriorityClass = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, std::uint32_t priorityClass);
/// @brief Dynamically resolves `NtGdiDdDDISetProcessSchedulingPriorityClass` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetProcessSchedulingPriorityClass, NativeError> ResolveNtGdiDdDDISetProcessSchedulingPriorityClass() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetProcessSchedulingPriorityClass>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetProcessSchedulingPriorityClass");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetProcessSchedulingPriorityClass(NtHandle processHandle, std::uint32_t priorityClass) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetProcessSchedulingPriorityClass();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, priorityClass);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetQueuedLimit` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1255, `sa=0`).
/// @param setQueuedLimitData [in] Source type `CONST D3DKMT_SETQUEUEDLIMIT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetQueuedLimit` (0x2A89D0), ordinal 364, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISetQueuedLimit = NtStatus(CBNT_NTAPI*)(const void* setQueuedLimitData);
/// @brief Dynamically resolves `NtGdiDdDDISetQueuedLimit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetQueuedLimit, NativeError> ResolveNtGdiDdDDISetQueuedLimit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetQueuedLimit>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetQueuedLimit");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetQueuedLimit(const void* setQueuedLimitData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetQueuedLimit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setQueuedLimitData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetStablePowerState` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1256, `sa=0`).
/// @param setStablePowerStateData [in] Source type `CONST D3DKMT_SETSTABLEPOWERSTATE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetStablePowerState` (0x210800), ordinal 365, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISetStablePowerState = NtStatus(CBNT_NTAPI*)(const void* setStablePowerStateData);
/// @brief Dynamically resolves `NtGdiDdDDISetStablePowerState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetStablePowerState, NativeError> ResolveNtGdiDdDDISetStablePowerState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetStablePowerState>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetStablePowerState");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetStablePowerState(const void* setStablePowerStateData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetStablePowerState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setStablePowerStateData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetStereoEnabled` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1257, `sa=0`).
/// @param setStereoEnabledData [in] Source type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetStereoEnabled` (0x1F7D60), ordinal 366, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDISetStereoEnabled = NtStatus(CBNT_NTAPI*)(ULongPtr setStereoEnabledData);
/// @brief Dynamically resolves `NtGdiDdDDISetStereoEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetStereoEnabled, NativeError> ResolveNtGdiDdDDISetStereoEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetStereoEnabled>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetStereoEnabled");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetStereoEnabled(ULongPtr setStereoEnabledData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetStereoEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setStereoEnabledData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetSyncRefreshCountWaitTarget` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1258, `sa=0`).
/// @param setSyncRefreshCountWaitTargetData [in] Source type `CONST D3DKMT_SETSYNCREFRESHCOUNTWAITTARGET*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetSyncRefreshCountWaitTarget` (0x36CEE0), ordinal 367, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISetSyncRefreshCountWaitTarget = NtStatus(CBNT_NTAPI*)(const void* setSyncRefreshCountWaitTargetData);
/// @brief Dynamically resolves `NtGdiDdDDISetSyncRefreshCountWaitTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetSyncRefreshCountWaitTarget, NativeError> ResolveNtGdiDdDDISetSyncRefreshCountWaitTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetSyncRefreshCountWaitTarget>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetSyncRefreshCountWaitTarget");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetSyncRefreshCountWaitTarget(const void* setSyncRefreshCountWaitTargetData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetSyncRefreshCountWaitTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setSyncRefreshCountWaitTargetData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetVidPnSourceHwProtection` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1259, `sa=0`).
/// @param setVidPnSourceHwProtectionData [in] Source type `D3DKMT_SETVIDPNSOURCEHWPROTECTION*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetVidPnSourceHwProtection` (0x42F650), ordinal 368, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISetVidPnSourceHwProtection = NtStatus(CBNT_NTAPI*)(void* setVidPnSourceHwProtectionData);
/// @brief Dynamically resolves `NtGdiDdDDISetVidPnSourceHwProtection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetVidPnSourceHwProtection, NativeError> ResolveNtGdiDdDDISetVidPnSourceHwProtection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetVidPnSourceHwProtection>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetVidPnSourceHwProtection");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetVidPnSourceHwProtection(void* setVidPnSourceHwProtectionData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetVidPnSourceHwProtection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setVidPnSourceHwProtectionData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetVidPnSourceOwner` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x125A, `sa=0`).
/// @param setVidPnSourceOwnerData [in] Source type `CONST D3DKMT_SETVIDPNSOURCEOWNER*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetVidPnSourceOwner` (0x3F1D20), ordinal 369, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISetVidPnSourceOwner = NtStatus(CBNT_NTAPI*)(const void* setVidPnSourceOwnerData);
/// @brief Dynamically resolves `NtGdiDdDDISetVidPnSourceOwner` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetVidPnSourceOwner, NativeError> ResolveNtGdiDdDDISetVidPnSourceOwner() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetVidPnSourceOwner>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetVidPnSourceOwner");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetVidPnSourceOwner(const void* setVidPnSourceOwnerData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetVidPnSourceOwner();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setVidPnSourceOwnerData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISetYieldPercentage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x125B, `sa=0`).
/// @param setYieldPercentageData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSetYieldPercentage` (0x3FEFF0), ordinal 370, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDISetYieldPercentage = NtStatus(CBNT_NTAPI*)(const void* setYieldPercentageData);
/// @brief Dynamically resolves `NtGdiDdDDISetYieldPercentage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISetYieldPercentage, NativeError> ResolveNtGdiDdDDISetYieldPercentage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISetYieldPercentage>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISetYieldPercentage");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISetYieldPercentage(const void* setYieldPercentageData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISetYieldPercentage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setYieldPercentageData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIShareObjects` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x125C, `sa=1`).
/// @param objects [in] Source type `UINT`.
/// @param objects2 [in] Source type `CONST D3DKMT_HANDLE*`.
/// @param objectAttributes [in] Source type `POBJECT_ATTRIBUTES`.
/// @param desiredAccess [in] Source type `DWORD`.
/// @param sharedNtHandle [out] Source type `HANDLE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkShareObjects` (0x34F9C0), ordinal 371, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIShareObjects = NtStatus(CBNT_NTAPI*)(
    std::uint32_t objects,
    const D3dKmtHandle* objects2,
    ObjectAttributes* objectAttributes,
    std::uint32_t desiredAccess,
    NtHandle* sharedNtHandle);
/// @brief Dynamically resolves `NtGdiDdDDIShareObjects` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIShareObjects, NativeError> ResolveNtGdiDdDDIShareObjects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIShareObjects>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIShareObjects");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIShareObjects(
    std::uint32_t objects,
    const D3dKmtHandle* objects2,
    ObjectAttributes* objectAttributes,
    std::uint32_t desiredAccess,
    NtHandle* sharedNtHandle) noexcept
{
    const auto fn = ResolveNtGdiDdDDIShareObjects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objects, objects2, objectAttributes, desiredAccess, sharedNtHandle);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISharedPrimaryLockNotification` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x125D, `sa=0`).
/// @param sharedPrimaryLockNotificationData [in] Source type `CONST D3DKMT_SHAREDPRIMARYLOCKNOTIFICATION*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kfull.sys!NtGdiDdDDISharedPrimaryLockNotification` (0x345110), ordinal 372, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISharedPrimaryLockNotification = NtStatus(CBNT_NTAPI*)(const void* sharedPrimaryLockNotificationData);
/// @brief Dynamically resolves `NtGdiDdDDISharedPrimaryLockNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISharedPrimaryLockNotification, NativeError> ResolveNtGdiDdDDISharedPrimaryLockNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISharedPrimaryLockNotification>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISharedPrimaryLockNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISharedPrimaryLockNotification(const void* sharedPrimaryLockNotificationData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISharedPrimaryLockNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sharedPrimaryLockNotificationData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISharedPrimaryUnLockNotification` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x125E, `sa=0`).
/// @param sharedPrimaryUnLockNotificationData [in] Source type `CONST D3DKMT_SHAREDPRIMARYUNLOCKNOTIFICATION*`.
/// @return `NtStatus`
/// @note Kernel stub: `win32kfull.sys!NtGdiDdDDISharedPrimaryUnLockNotification` (0x3451B0), ordinal 373, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISharedPrimaryUnLockNotification = NtStatus(CBNT_NTAPI*)(const void* sharedPrimaryUnLockNotificationData);
/// @brief Dynamically resolves `NtGdiDdDDISharedPrimaryUnLockNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISharedPrimaryUnLockNotification, NativeError> ResolveNtGdiDdDDISharedPrimaryUnLockNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISharedPrimaryUnLockNotification>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISharedPrimaryUnLockNotification");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISharedPrimaryUnLockNotification(const void* sharedPrimaryUnLockNotificationData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISharedPrimaryUnLockNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sharedPrimaryUnLockNotificationData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISignalSynchronizationObject` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x125F, `sa=0`).
/// @param signalSynchronizationObjectData [in] Source type `CONST D3DKMT_SIGNALSYNCHRONIZATIONOBJECT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSignalSynchronizationObject` (0x2F0510), ordinal 374, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISignalSynchronizationObject = NtStatus(CBNT_NTAPI*)(const void* signalSynchronizationObjectData);
/// @brief Dynamically resolves `NtGdiDdDDISignalSynchronizationObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISignalSynchronizationObject, NativeError> ResolveNtGdiDdDDISignalSynchronizationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISignalSynchronizationObject>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISignalSynchronizationObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISignalSynchronizationObject(const void* signalSynchronizationObjectData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISignalSynchronizationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(signalSynchronizationObjectData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISignalSynchronizationObjectFromCpu` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1260, `sa=0`).
/// @param signalSyncInfo [in] Source type `CONST D3DKMT_SIGNALSYNCHRONIZATIONOBJECTFROMCPU*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSignalSynchronizationObjectFromCpu` (0x33F960), ordinal 375, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISignalSynchronizationObjectFromCpu = NtStatus(CBNT_NTAPI*)(const void* signalSyncInfo);
/// @brief Dynamically resolves `NtGdiDdDDISignalSynchronizationObjectFromCpu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISignalSynchronizationObjectFromCpu, NativeError> ResolveNtGdiDdDDISignalSynchronizationObjectFromCpu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISignalSynchronizationObjectFromCpu>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISignalSynchronizationObjectFromCpu");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISignalSynchronizationObjectFromCpu(const void* signalSyncInfo) noexcept
{
    const auto fn = ResolveNtGdiDdDDISignalSynchronizationObjectFromCpu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(signalSyncInfo);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISignalSynchronizationObjectFromGpu` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1261, `sa=0`).
/// @param signalSyncInfo [in] Source type `CONST D3DKMT_SIGNALSYNCHRONIZATIONOBJECTFROMGPU*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSignalSynchronizationObjectFromGpu` (0x2EF330), ordinal 376, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISignalSynchronizationObjectFromGpu = NtStatus(CBNT_NTAPI*)(const void* signalSyncInfo);
/// @brief Dynamically resolves `NtGdiDdDDISignalSynchronizationObjectFromGpu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISignalSynchronizationObjectFromGpu, NativeError> ResolveNtGdiDdDDISignalSynchronizationObjectFromGpu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISignalSynchronizationObjectFromGpu>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISignalSynchronizationObjectFromGpu");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISignalSynchronizationObjectFromGpu(const void* signalSyncInfo) noexcept
{
    const auto fn = ResolveNtGdiDdDDISignalSynchronizationObjectFromGpu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(signalSyncInfo);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISignalSynchronizationObjectFromGpu2` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1262, `sa=0`).
/// @param signalSyncInfo [in] Source type `CONST D3DKMT_SIGNALSYNCHRONIZATIONOBJECTFROMGPU2*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSignalSynchronizationObjectFromGpu2` (0x2EF350), ordinal 377, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISignalSynchronizationObjectFromGpu2 = NtStatus(CBNT_NTAPI*)(const void* signalSyncInfo);
/// @brief Dynamically resolves `NtGdiDdDDISignalSynchronizationObjectFromGpu2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISignalSynchronizationObjectFromGpu2, NativeError> ResolveNtGdiDdDDISignalSynchronizationObjectFromGpu2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISignalSynchronizationObjectFromGpu2>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISignalSynchronizationObjectFromGpu2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISignalSynchronizationObjectFromGpu2(const void* signalSyncInfo) noexcept
{
    const auto fn = ResolveNtGdiDdDDISignalSynchronizationObjectFromGpu2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(signalSyncInfo);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISubmitCommand` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1263, `sa=0`).
/// @param submitCommandData [in] Source type `CONST D3DKMT_SUBMITCOMMAND*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSubmitCommand` (0x37DAF0), ordinal 378, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISubmitCommand = NtStatus(CBNT_NTAPI*)(const void* submitCommandData);
/// @brief Dynamically resolves `NtGdiDdDDISubmitCommand` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISubmitCommand, NativeError> ResolveNtGdiDdDDISubmitCommand() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISubmitCommand>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISubmitCommand");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISubmitCommand(const void* submitCommandData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISubmitCommand();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(submitCommandData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISubmitCommandToHwQueue` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1264, `sa=0`).
/// @param submitCommandToHwQueueData [in] Source type `CONST D3DKMT_SUBMITCOMMANDTOHWQUEUE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSubmitCommandToHwQueue` (0x2DFAE0), ordinal 379, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISubmitCommandToHwQueue = NtStatus(CBNT_NTAPI*)(const void* submitCommandToHwQueueData);
/// @brief Dynamically resolves `NtGdiDdDDISubmitCommandToHwQueue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISubmitCommandToHwQueue, NativeError> ResolveNtGdiDdDDISubmitCommandToHwQueue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISubmitCommandToHwQueue>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISubmitCommandToHwQueue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISubmitCommandToHwQueue(const void* submitCommandToHwQueueData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISubmitCommandToHwQueue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(submitCommandToHwQueueData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISubmitSignalSyncObjectsToHwQueue` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1265, `sa=0`).
/// @param submitSignalSyncObjectsToHwQueueData [in] Source type `CONST D3DKMT_SUBMITSIGNALSYNCOBJECTSTOHWQUEUE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSubmitSignalSyncObjectsToHwQueue` (0x3C79B0), ordinal 380, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISubmitSignalSyncObjectsToHwQueue = NtStatus(CBNT_NTAPI*)(const void* submitSignalSyncObjectsToHwQueueData);
/// @brief Dynamically resolves `NtGdiDdDDISubmitSignalSyncObjectsToHwQueue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISubmitSignalSyncObjectsToHwQueue, NativeError> ResolveNtGdiDdDDISubmitSignalSyncObjectsToHwQueue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISubmitSignalSyncObjectsToHwQueue>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISubmitSignalSyncObjectsToHwQueue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISubmitSignalSyncObjectsToHwQueue(const void* submitSignalSyncObjectsToHwQueueData) noexcept
{
    const auto fn = ResolveNtGdiDdDDISubmitSignalSyncObjectsToHwQueue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(submitSignalSyncObjectsToHwQueueData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDISubmitWaitForSyncObjectsToHwQueue` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1266, `sa=0`).
/// @param submitWaitInfo [in] Source type `CONST D3DKMT_SUBMITWAITFORSYNCOBJECTSTOHWQUEUE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkSubmitWaitForSyncObjectsToHwQueue` (0x34CEC0), ordinal 381, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDISubmitWaitForSyncObjectsToHwQueue = NtStatus(CBNT_NTAPI*)(const void* submitWaitInfo);
/// @brief Dynamically resolves `NtGdiDdDDISubmitWaitForSyncObjectsToHwQueue` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDISubmitWaitForSyncObjectsToHwQueue, NativeError> ResolveNtGdiDdDDISubmitWaitForSyncObjectsToHwQueue() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDISubmitWaitForSyncObjectsToHwQueue>(s_cache, ModuleNames::Win32u, "NtGdiDdDDISubmitWaitForSyncObjectsToHwQueue");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDISubmitWaitForSyncObjectsToHwQueue(const void* submitWaitInfo) noexcept
{
    const auto fn = ResolveNtGdiDdDDISubmitWaitForSyncObjectsToHwQueue();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(submitWaitInfo);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDITrimProcessCommitment` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1267, `sa=0`).
/// @param trimProcessCommitmentData [in,out] Source type `D3DKMT_TRIMPROCESSCOMMITMENT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkTrimProcessCommitment` (0x415360), ordinal 382, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDITrimProcessCommitment = NtStatus(CBNT_NTAPI*)(void* trimProcessCommitmentData);
/// @brief Dynamically resolves `NtGdiDdDDITrimProcessCommitment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDITrimProcessCommitment, NativeError> ResolveNtGdiDdDDITrimProcessCommitment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDITrimProcessCommitment>(s_cache, ModuleNames::Win32u, "NtGdiDdDDITrimProcessCommitment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDITrimProcessCommitment(void* trimProcessCommitmentData) noexcept
{
    const auto fn = ResolveNtGdiDdDDITrimProcessCommitment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(trimProcessCommitmentData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIUnOrderedPresentSwapChain` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1268, `sa=0`).
/// @param unOrderedPresentSwapChainData [in] Source type `const void*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkUnOrderedPresentSwapChain` (0x21F8F0), ordinal 383, source `kernel_binary_inferred:dxgkrnl.sys`.
using TFnNtGdiDdDDIUnOrderedPresentSwapChain = NtStatus(CBNT_NTAPI*)(const void* unOrderedPresentSwapChainData);
/// @brief Dynamically resolves `NtGdiDdDDIUnOrderedPresentSwapChain` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIUnOrderedPresentSwapChain, NativeError> ResolveNtGdiDdDDIUnOrderedPresentSwapChain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIUnOrderedPresentSwapChain>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIUnOrderedPresentSwapChain");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIUnOrderedPresentSwapChain(const void* unOrderedPresentSwapChainData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIUnOrderedPresentSwapChain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unOrderedPresentSwapChainData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIUnlock` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1269, `sa=0`).
/// @param unlockData [in] Source type `CONST D3DKMT_UNLOCK*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkUnlock` (0x2B52C0), ordinal 384, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIUnlock = NtStatus(CBNT_NTAPI*)(const void* unlockData);
/// @brief Dynamically resolves `NtGdiDdDDIUnlock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIUnlock, NativeError> ResolveNtGdiDdDDIUnlock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIUnlock>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIUnlock");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIUnlock(const void* unlockData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIUnlock();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unlockData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIUnlock2` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x126A, `sa=0`).
/// @param unlockData [in] Source type `CONST D3DKMT_UNLOCK*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkUnlock2` (0x2AD9C0), ordinal 385, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIUnlock2 = NtStatus(CBNT_NTAPI*)(const void* unlockData);
/// @brief Dynamically resolves `NtGdiDdDDIUnlock2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIUnlock2, NativeError> ResolveNtGdiDdDDIUnlock2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIUnlock2>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIUnlock2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIUnlock2(const void* unlockData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIUnlock2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unlockData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIUpdateAllocationProperty` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x126B, `sa=0`).
/// @param updateAllocationPropertyData [in,out] Source type `D3DDDI_UPDATEALLOCPROPERTY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkUpdateAllocationProperty` (0x408800), ordinal 386, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIUpdateAllocationProperty = NtStatus(CBNT_NTAPI*)(void* updateAllocationPropertyData);
/// @brief Dynamically resolves `NtGdiDdDDIUpdateAllocationProperty` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIUpdateAllocationProperty, NativeError> ResolveNtGdiDdDDIUpdateAllocationProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIUpdateAllocationProperty>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIUpdateAllocationProperty");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIUpdateAllocationProperty(void* updateAllocationPropertyData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIUpdateAllocationProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(updateAllocationPropertyData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIUpdateGpuVirtualAddress` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x126C, `sa=0`).
/// @param updateGpuVirtualAddressData [in] Source type `CONST D3DKMT_UPDATEGPUVIRTUALADDRESS*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkUpdateGpuVirtualAddress` (0x3390C0), ordinal 387, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIUpdateGpuVirtualAddress = NtStatus(CBNT_NTAPI*)(const void* updateGpuVirtualAddressData);
/// @brief Dynamically resolves `NtGdiDdDDIUpdateGpuVirtualAddress` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIUpdateGpuVirtualAddress, NativeError> ResolveNtGdiDdDDIUpdateGpuVirtualAddress() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIUpdateGpuVirtualAddress>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIUpdateGpuVirtualAddress");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIUpdateGpuVirtualAddress(const void* updateGpuVirtualAddressData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIUpdateGpuVirtualAddress();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(updateGpuVirtualAddressData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIUpdateOverlay` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x126D, `sa=0`).
/// @param updateOverlayData [in] Source type `CONST D3DKMT_UPDATEOVERLAY*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkUpdateOverlay` (0x20A350), ordinal 388, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIUpdateOverlay = NtStatus(CBNT_NTAPI*)(const void* updateOverlayData);
/// @brief Dynamically resolves `NtGdiDdDDIUpdateOverlay` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIUpdateOverlay, NativeError> ResolveNtGdiDdDDIUpdateOverlay() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIUpdateOverlay>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIUpdateOverlay");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIUpdateOverlay(const void* updateOverlayData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIUpdateOverlay();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(updateOverlayData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIWaitForIdle` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x126E, `sa=0`).
/// @param waitForIdleData [in] Source type `CONST D3DKMT_WAITFORIDLE*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkWaitForIdle` (0x412FF0), ordinal 389, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIWaitForIdle = NtStatus(CBNT_NTAPI*)(const void* waitForIdleData);
/// @brief Dynamically resolves `NtGdiDdDDIWaitForIdle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIWaitForIdle, NativeError> ResolveNtGdiDdDDIWaitForIdle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIWaitForIdle>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIWaitForIdle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIWaitForIdle(const void* waitForIdleData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIWaitForIdle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(waitForIdleData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIWaitForSynchronizationObject` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x126F, `sa=0`).
/// @param waitForSynchronizationObjectData [in] Source type `CONST D3DKMT_WAITFORSYNCHRONIZATIONOBJECT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkWaitForSynchronizationObject` (0x3C52D0), ordinal 390, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIWaitForSynchronizationObject = NtStatus(CBNT_NTAPI*)(const void* waitForSynchronizationObjectData);
/// @brief Dynamically resolves `NtGdiDdDDIWaitForSynchronizationObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIWaitForSynchronizationObject, NativeError> ResolveNtGdiDdDDIWaitForSynchronizationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIWaitForSynchronizationObject>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIWaitForSynchronizationObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIWaitForSynchronizationObject(const void* waitForSynchronizationObjectData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIWaitForSynchronizationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(waitForSynchronizationObjectData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIWaitForSynchronizationObjectFromCpu` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1270, `sa=0`).
/// @param waitSyncInfo [in] Source type `CONST D3DKMT_WAITFORSYNCHRONIZATIONOBJECTFROMCPU*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkWaitForSynchronizationObjectFromCpu` (0x34A300), ordinal 391, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIWaitForSynchronizationObjectFromCpu = NtStatus(CBNT_NTAPI*)(const void* waitSyncInfo);
/// @brief Dynamically resolves `NtGdiDdDDIWaitForSynchronizationObjectFromCpu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIWaitForSynchronizationObjectFromCpu, NativeError> ResolveNtGdiDdDDIWaitForSynchronizationObjectFromCpu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIWaitForSynchronizationObjectFromCpu>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIWaitForSynchronizationObjectFromCpu");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIWaitForSynchronizationObjectFromCpu(const void* waitSyncInfo) noexcept
{
    const auto fn = ResolveNtGdiDdDDIWaitForSynchronizationObjectFromCpu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(waitSyncInfo);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIWaitForSynchronizationObjectFromGpu` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1271, `sa=0`).
/// @param waitSyncInfo [in] Source type `CONST D3DKMT_WAITFORSYNCHRONIZATIONOBJECTFROMGPU*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkWaitForSynchronizationObjectFromGpu` (0x2F0E90), ordinal 392, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIWaitForSynchronizationObjectFromGpu = NtStatus(CBNT_NTAPI*)(const void* waitSyncInfo);
/// @brief Dynamically resolves `NtGdiDdDDIWaitForSynchronizationObjectFromGpu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIWaitForSynchronizationObjectFromGpu, NativeError> ResolveNtGdiDdDDIWaitForSynchronizationObjectFromGpu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIWaitForSynchronizationObjectFromGpu>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIWaitForSynchronizationObjectFromGpu");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIWaitForSynchronizationObjectFromGpu(const void* waitSyncInfo) noexcept
{
    const auto fn = ResolveNtGdiDdDDIWaitForSynchronizationObjectFromGpu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(waitSyncInfo);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIWaitForVerticalBlankEvent` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1272, `sa=0`).
/// @param waitForVerticalBlankEventData [in] Source type `CONST D3DKMT_WAITFORVERTICALBLANKEVENT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkWaitForVerticalBlankEvent` (0x2AB040), ordinal 393, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIWaitForVerticalBlankEvent = NtStatus(CBNT_NTAPI*)(const void* waitForVerticalBlankEventData);
/// @brief Dynamically resolves `NtGdiDdDDIWaitForVerticalBlankEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIWaitForVerticalBlankEvent, NativeError> ResolveNtGdiDdDDIWaitForVerticalBlankEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIWaitForVerticalBlankEvent>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIWaitForVerticalBlankEvent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIWaitForVerticalBlankEvent(const void* waitForVerticalBlankEventData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIWaitForVerticalBlankEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(waitForVerticalBlankEventData);
}

/// @brief Win32k/DXGK system call `NtGdiDdDDIWaitForVerticalBlankEvent2` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1273, `sa=0`).
/// @param waitForVerticalBlankEventData [in] Source type `CONST D3DKMT_WAITFORVERTICALBLANKEVENT*`.
/// @return `NtStatus`
/// @note Kernel stub: `dxgkrnl.sys!DxgkWaitForVerticalBlankEvent2` (0x3E0F80), ordinal 394, source `sdk_header:shared/d3dkmthk.h`.
using TFnNtGdiDdDDIWaitForVerticalBlankEvent2 = NtStatus(CBNT_NTAPI*)(const void* waitForVerticalBlankEventData);
/// @brief Dynamically resolves `NtGdiDdDDIWaitForVerticalBlankEvent2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGdiDdDDIWaitForVerticalBlankEvent2, NativeError> ResolveNtGdiDdDDIWaitForVerticalBlankEvent2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGdiDdDDIWaitForVerticalBlankEvent2>(s_cache, ModuleNames::Win32u, "NtGdiDdDDIWaitForVerticalBlankEvent2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGdiDdDDIWaitForVerticalBlankEvent2(const void* waitForVerticalBlankEventData) noexcept
{
    const auto fn = ResolveNtGdiDdDDIWaitForVerticalBlankEvent2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(waitForVerticalBlankEventData);
}

} // namespace CbNt::Native
