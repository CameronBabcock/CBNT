#pragma once

/// @file NtTransaction.h
/// @brief Kernel Transaction Manager (KTM) transaction, resource manager, and enlistment system calls.
/// @note Contains 40 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtCommitComplete` (Build 10.0.26340.10032 ref SSN 0x9A, stack args = 0).
/// @param enlistmentHandle [in] Native type `HANDLE`.
/// @param tmVirtualClock [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCommitComplete` (0x4F9FD0).
/// @note Ref SSN 0x9A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCommitComplete (0x4F9FD0).
/// @note Win32 callers: `ktmw32!CommitComplete`
using TFnNtCommitComplete = NtStatus(CBNT_NTAPI*)(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock);
/// @brief Dynamically resolves `NtCommitComplete` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCommitComplete, NativeError> ResolveNtCommitComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCommitComplete>(s_cache, ModuleNames::NtDll, "NtCommitComplete");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCommitComplete(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveNtCommitComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief Native NT system call `NtCommitEnlistment` (Build 10.0.26340.10032 ref SSN 0x9B, stack args = 0).
/// @param enlistmentHandle [in] Native type `HANDLE`.
/// @param tmVirtualClock [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCommitEnlistment` (0x4F9FF0).
/// @note Ref SSN 0x9B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCommitEnlistment (0x4F9FF0).
/// @note Win32 callers: `ktmw32!CommitEnlistment`
using TFnNtCommitEnlistment = NtStatus(CBNT_NTAPI*)(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock);
/// @brief Dynamically resolves `NtCommitEnlistment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCommitEnlistment, NativeError> ResolveNtCommitEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCommitEnlistment>(s_cache, ModuleNames::NtDll, "NtCommitEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCommitEnlistment(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveNtCommitEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief Native NT system call `NtCommitTransaction` (Build 10.0.26340.10032 ref SSN 0x9D, stack args = 0).
/// @param transactionHandle [in] Native type `HANDLE`.
/// @param wait [in] Native type `BOOLEAN`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCommitTransaction` (0x4FA010).
/// @note Ref SSN 0x9D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCommitTransaction (0x4FA010).
/// @note Win32 callers: `ktmw32!CommitTransaction`, `ktmw32!CommitTransactionAsync`
using TFnNtCommitTransaction = NtStatus(CBNT_NTAPI*)(NtHandle transactionHandle, NtBoolean wait);
/// @brief Dynamically resolves `NtCommitTransaction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCommitTransaction, NativeError> ResolveNtCommitTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCommitTransaction>(s_cache, ModuleNames::NtDll, "NtCommitTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCommitTransaction(NtHandle transactionHandle, NtBoolean wait) noexcept
{
    const auto fn = ResolveNtCommitTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionHandle, wait);
}

/// @brief Native NT system call `NtCreateEnlistment` (Build 10.0.26340.10032 ref SSN 0xAF, stack args = 4).
/// @param enlistmentHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param resourceManagerHandle [in] Native type `HANDLE`.
/// @param transactionHandle [in] Native type `HANDLE`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param createOptions [in,optional] Native type `ULONG`.
/// @param notificationMask [in] Native type `ULONG`.
/// @param enlistmentKey [in,optional] Native type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateEnlistment` (0x4FA030).
/// @note Ref SSN 0xAF (Build 10.0.26340.10032, direct x64 syscall stub), `sa=4`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=4, SysWOW64 ret=32B, 8/8 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateEnlistment (0x4FA030).
/// @note Win32 callers: `ktmw32!CreateEnlistment`
using TFnNtCreateEnlistment = NtStatus(CBNT_NTAPI*)(
    NtHandle* enlistmentHandle,
    AccessMask desiredAccess,
    NtHandle resourceManagerHandle,
    NtHandle transactionHandle,
    ObjectAttributes* objectAttributes,
    std::uint32_t createOptions,
    std::uint32_t notificationMask,
    void* enlistmentKey);
/// @brief Dynamically resolves `NtCreateEnlistment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateEnlistment, NativeError> ResolveNtCreateEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateEnlistment>(s_cache, ModuleNames::NtDll, "NtCreateEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateEnlistment(
    NtHandle* enlistmentHandle,
    AccessMask desiredAccess,
    NtHandle resourceManagerHandle,
    NtHandle transactionHandle,
    ObjectAttributes* objectAttributes,
    std::uint32_t createOptions,
    std::uint32_t notificationMask,
    void* enlistmentKey) noexcept
{
    const auto fn = ResolveNtCreateEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, desiredAccess, resourceManagerHandle, transactionHandle, objectAttributes, createOptions, notificationMask, enlistmentKey);
}

/// @brief Native NT system call `NtCreateResourceManager` (Build 10.0.26340.10032 ref SSN 0xC5, stack args = 3).
/// @param resourceManagerHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param tmHandle [in] Native type `HANDLE`.
/// @param rmGuid [in] Native type `GUID*`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param createOptions [in,optional] Native type `ULONG`.
/// @param description [in,optional] Native type `PUNICODE_STRING`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateResourceManager` (0x4FA050).
/// @note Ref SSN 0xC5 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=3`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=3, SysWOW64 ret=28B, 7/7 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateResourceManager (0x4FA050).
/// @note Win32 callers: `ktmw32!CreateResourceManager`
using TFnNtCreateResourceManager = NtStatus(CBNT_NTAPI*)(
    NtHandle* resourceManagerHandle,
    AccessMask desiredAccess,
    NtHandle tmHandle,
    GUID* rmGuid,
    ObjectAttributes* objectAttributes,
    std::uint32_t createOptions,
    UnicodeString* description);
/// @brief Dynamically resolves `NtCreateResourceManager` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateResourceManager, NativeError> ResolveNtCreateResourceManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateResourceManager>(s_cache, ModuleNames::NtDll, "NtCreateResourceManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateResourceManager(
    NtHandle* resourceManagerHandle,
    AccessMask desiredAccess,
    NtHandle tmHandle,
    GUID* rmGuid,
    ObjectAttributes* objectAttributes,
    std::uint32_t createOptions,
    UnicodeString* description) noexcept
{
    const auto fn = ResolveNtCreateResourceManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle, desiredAccess, tmHandle, rmGuid, objectAttributes, createOptions, description);
}

/// @brief Native NT system call `NtCreateTransaction` (Build 10.0.26340.10032 ref SSN 0xCF, stack args = 6).
/// @param transactionHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param uow [in,optional] Native type `GUID*`.
/// @param tmHandle [in,optional] Native type `HANDLE`.
/// @param createOptions [in,optional] Native type `ULONG`.
/// @param isolationLevel [in,optional] Native type `ULONG`.
/// @param isolationFlags [in,optional] Native type `ULONG`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @param description [in,optional] Native type `PUNICODE_STRING`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateTransaction` (0x4FA070).
/// @note Ref SSN 0xCF (Build 10.0.26340.10032, direct x64 syscall stub), `sa=6`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=6, SysWOW64 ret=40B, 10/10 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateTransaction (0x4FA070).
/// @note Win32 callers: `ktmw32!PrivCreateTransaction`
using TFnNtCreateTransaction = NtStatus(CBNT_NTAPI*)(
    NtHandle* transactionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    GUID* uow,
    NtHandle tmHandle,
    std::uint32_t createOptions,
    std::uint32_t isolationLevel,
    std::uint32_t isolationFlags,
    LARGE_INTEGER* timeout,
    UnicodeString* description);
/// @brief Dynamically resolves `NtCreateTransaction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateTransaction, NativeError> ResolveNtCreateTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateTransaction>(s_cache, ModuleNames::NtDll, "NtCreateTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateTransaction(
    NtHandle* transactionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    GUID* uow,
    NtHandle tmHandle,
    std::uint32_t createOptions,
    std::uint32_t isolationLevel,
    std::uint32_t isolationFlags,
    LARGE_INTEGER* timeout,
    UnicodeString* description) noexcept
{
    const auto fn = ResolveNtCreateTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionHandle, desiredAccess, objectAttributes, uow, tmHandle, createOptions, isolationLevel, isolationFlags, timeout, description);
}

/// @brief Native NT system call `NtCreateTransactionManager` (Build 10.0.26340.10032 ref SSN 0xD0, stack args = 2).
/// @param tmHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param logFileName [in,optional] Native type `PUNICODE_STRING`.
/// @param createOptions [in,optional] Native type `ULONG`.
/// @param commitStrength [in,optional] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateTransactionManager` (0x4FA090).
/// @note Ref SSN 0xD0 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateTransactionManager (0x4FA090).
/// @note Win32 callers: `ktmw32!CreateTransactionManager`
using TFnNtCreateTransactionManager = NtStatus(CBNT_NTAPI*)(
    NtHandle* tmHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    UnicodeString* logFileName,
    std::uint32_t createOptions,
    std::uint32_t commitStrength);
/// @brief Dynamically resolves `NtCreateTransactionManager` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateTransactionManager, NativeError> ResolveNtCreateTransactionManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateTransactionManager>(s_cache, ModuleNames::NtDll, "NtCreateTransactionManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateTransactionManager(
    NtHandle* tmHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    UnicodeString* logFileName,
    std::uint32_t createOptions,
    std::uint32_t commitStrength) noexcept
{
    const auto fn = ResolveNtCreateTransactionManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tmHandle, desiredAccess, objectAttributes, logFileName, createOptions, commitStrength);
}

/// @brief Native NT system call `NtEnumerateTransactionObject` (Build 10.0.26340.10032 ref SSN 0xEA, stack args = 1).
/// @param rootObjectHandle [in,optional] Native type `HANDLE`.
/// @param queryType [in] Native type `ULONG`.
/// @param objectCursor [in,out] Native type `PVOID`.
/// @param objectCursorLength [in] Native type `ULONG`.
/// @param returnLength [out] Native type `PULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtEnumerateTransactionObject` (0x4FA0B0).
/// @note Ref SSN 0xEA (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtEnumerateTransactionObject (0x4FA0B0).
using TFnNtEnumerateTransactionObject = NtStatus(CBNT_NTAPI*)(
    NtHandle rootObjectHandle,
    std::uint32_t queryType,
    void* objectCursor,
    std::uint32_t objectCursorLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtEnumerateTransactionObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtEnumerateTransactionObject, NativeError> ResolveNtEnumerateTransactionObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtEnumerateTransactionObject>(s_cache, ModuleNames::NtDll, "NtEnumerateTransactionObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtEnumerateTransactionObject(
    NtHandle rootObjectHandle,
    std::uint32_t queryType,
    void* objectCursor,
    std::uint32_t objectCursorLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtEnumerateTransactionObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rootObjectHandle, queryType, objectCursor, objectCursorLength, returnLength);
}

/// @brief Native NT system call `NtFreezeTransactions` (Build 10.0.26340.10032 ref SSN 0xF8, stack args = 0).
/// @param freezeTimeout [in] Native type `PLARGE_INTEGER`.
/// @param thawTimeout [in] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtFreezeTransactions` (0x4FA0D0).
/// @note Ref SSN 0xF8 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFreezeTransactions (0x4FA0D0).
using TFnNtFreezeTransactions = NtStatus(CBNT_NTAPI*)(LARGE_INTEGER* freezeTimeout, LARGE_INTEGER* thawTimeout);
/// @brief Dynamically resolves `NtFreezeTransactions` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFreezeTransactions, NativeError> ResolveNtFreezeTransactions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFreezeTransactions>(s_cache, ModuleNames::NtDll, "NtFreezeTransactions");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFreezeTransactions(LARGE_INTEGER* freezeTimeout, LARGE_INTEGER* thawTimeout) noexcept
{
    const auto fn = ResolveNtFreezeTransactions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(freezeTimeout, thawTimeout);
}

/// @brief Native NT system call `NtGetNotificationResourceManager` (Build 10.0.26340.10032 ref SSN 0x103, stack args = 3).
/// @param resourceManagerHandle [in] Native type `HANDLE`.
/// @param transactionNotification [out] Native type `PVOID`.
/// @param notificationLength [in] Native type `ULONG`.
/// @param timeout [in,optional] Native type `PLARGE_INTEGER`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @param asynchronous [in] Native type `ULONG`.
/// @param asynchronousContext [in,optional] Native type `ULONG_PTR`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtGetNotificationResourceManager` (0x4FA0F0).
/// @note Ref SSN 0x103 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=3`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=3, SysWOW64 ret=28B, 7/7 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtGetNotificationResourceManager (0x4FA0F0).
/// @note Win32 callers: `ktmw32!GetNotificationResourceManager`, `ktmw32!GetNotificationResourceManagerAsync`
using TFnNtGetNotificationResourceManager = NtStatus(CBNT_NTAPI*)(
    NtHandle resourceManagerHandle,
    void* transactionNotification,
    std::uint32_t notificationLength,
    LARGE_INTEGER* timeout,
    std::uint32_t* returnLength,
    std::uint32_t asynchronous,
    ULongPtr asynchronousContext);
/// @brief Dynamically resolves `NtGetNotificationResourceManager` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGetNotificationResourceManager, NativeError> ResolveNtGetNotificationResourceManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGetNotificationResourceManager>(s_cache, ModuleNames::NtDll, "NtGetNotificationResourceManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGetNotificationResourceManager(
    NtHandle resourceManagerHandle,
    void* transactionNotification,
    std::uint32_t notificationLength,
    LARGE_INTEGER* timeout,
    std::uint32_t* returnLength,
    std::uint32_t asynchronous,
    ULongPtr asynchronousContext) noexcept
{
    const auto fn = ResolveNtGetNotificationResourceManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle, transactionNotification, notificationLength, timeout, returnLength, asynchronous, asynchronousContext);
}

/// @brief Native NT system call `NtOpenEnlistment` (Build 10.0.26340.10032 ref SSN 0x128, stack args = 1).
/// @param enlistmentHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param resourceManagerHandle [in] Native type `HANDLE`.
/// @param enlistmentGuid [in] Native type `GUID*`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenEnlistment` (0x4FA110).
/// @note Ref SSN 0x128 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenEnlistment (0x4FA110).
/// @note Win32 callers: `ktmw32!OpenEnlistment`
using TFnNtOpenEnlistment = NtStatus(CBNT_NTAPI*)(
    NtHandle* enlistmentHandle,
    AccessMask desiredAccess,
    NtHandle resourceManagerHandle,
    GUID* enlistmentGuid,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenEnlistment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenEnlistment, NativeError> ResolveNtOpenEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenEnlistment>(s_cache, ModuleNames::NtDll, "NtOpenEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenEnlistment(
    NtHandle* enlistmentHandle,
    AccessMask desiredAccess,
    NtHandle resourceManagerHandle,
    GUID* enlistmentGuid,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, desiredAccess, resourceManagerHandle, enlistmentGuid, objectAttributes);
}

/// @brief Native NT system call `NtOpenResourceManager` (Build 10.0.26340.10032 ref SSN 0x136, stack args = 1).
/// @param resourceManagerHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param tmHandle [in] Native type `HANDLE`.
/// @param resourceManagerGuid [in,optional] Native type `GUID*`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenResourceManager` (0x4FA130).
/// @note Ref SSN 0x136 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenResourceManager (0x4FA130).
/// @note Win32 callers: `ktmw32!OpenResourceManager`
using TFnNtOpenResourceManager = NtStatus(CBNT_NTAPI*)(
    NtHandle* resourceManagerHandle,
    AccessMask desiredAccess,
    NtHandle tmHandle,
    GUID* resourceManagerGuid,
    ObjectAttributes* objectAttributes);
/// @brief Dynamically resolves `NtOpenResourceManager` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenResourceManager, NativeError> ResolveNtOpenResourceManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenResourceManager>(s_cache, ModuleNames::NtDll, "NtOpenResourceManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenResourceManager(
    NtHandle* resourceManagerHandle,
    AccessMask desiredAccess,
    NtHandle tmHandle,
    GUID* resourceManagerGuid,
    ObjectAttributes* objectAttributes) noexcept
{
    const auto fn = ResolveNtOpenResourceManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle, desiredAccess, tmHandle, resourceManagerGuid, objectAttributes);
}

/// @brief Native NT system call `NtOpenTransaction` (Build 10.0.26340.10032 ref SSN 0x13C, stack args = 1).
/// @param transactionHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param uow [in] Native type `GUID*`.
/// @param tmHandle [in,optional] Native type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenTransaction` (0x4FA150).
/// @note Ref SSN 0x13C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenTransaction (0x4FA150).
/// @note Win32 callers: `ktmw32!OpenTransaction`
using TFnNtOpenTransaction = NtStatus(CBNT_NTAPI*)(
    NtHandle* transactionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    GUID* uow,
    NtHandle tmHandle);
/// @brief Dynamically resolves `NtOpenTransaction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenTransaction, NativeError> ResolveNtOpenTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenTransaction>(s_cache, ModuleNames::NtDll, "NtOpenTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenTransaction(
    NtHandle* transactionHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    GUID* uow,
    NtHandle tmHandle) noexcept
{
    const auto fn = ResolveNtOpenTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionHandle, desiredAccess, objectAttributes, uow, tmHandle);
}

/// @brief Native NT system call `NtOpenTransactionManager` (Build 10.0.26340.10032 ref SSN 0x13D, stack args = 2).
/// @param tmHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param logFileName [in,optional] Native type `PUNICODE_STRING`.
/// @param tmIdentity [in,optional] Native type `GUID*`.
/// @param openOptions [in,optional] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenTransactionManager` (0x4FA170).
/// @note Ref SSN 0x13D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenTransactionManager (0x4FA170).
/// @note Win32 callers: `ktmw32!OpenTransactionManager`, `ktmw32!OpenTransactionManagerById`
using TFnNtOpenTransactionManager = NtStatus(CBNT_NTAPI*)(
    NtHandle* tmHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    UnicodeString* logFileName,
    GUID* tmIdentity,
    std::uint32_t openOptions);
/// @brief Dynamically resolves `NtOpenTransactionManager` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenTransactionManager, NativeError> ResolveNtOpenTransactionManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenTransactionManager>(s_cache, ModuleNames::NtDll, "NtOpenTransactionManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenTransactionManager(
    NtHandle* tmHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    UnicodeString* logFileName,
    GUID* tmIdentity,
    std::uint32_t openOptions) noexcept
{
    const auto fn = ResolveNtOpenTransactionManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tmHandle, desiredAccess, objectAttributes, logFileName, tmIdentity, openOptions);
}

/// @brief Native NT system call `NtPrePrepareComplete` (Build 10.0.26340.10032 ref SSN 0x13F, stack args = 0).
/// @param enlistmentHandle [in] Native type `HANDLE`.
/// @param tmVirtualClock [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtPrePrepareComplete` (0x4FA190).
/// @note Ref SSN 0x13F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtPrePrepareComplete (0x4FA190).
/// @note Win32 callers: `ktmw32!PrePrepareComplete`
using TFnNtPrePrepareComplete = NtStatus(CBNT_NTAPI*)(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock);
/// @brief Dynamically resolves `NtPrePrepareComplete` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtPrePrepareComplete, NativeError> ResolveNtPrePrepareComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtPrePrepareComplete>(s_cache, ModuleNames::NtDll, "NtPrePrepareComplete");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtPrePrepareComplete(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveNtPrePrepareComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief Native NT system call `NtPrePrepareEnlistment` (Build 10.0.26340.10032 ref SSN 0x140, stack args = 0).
/// @param enlistmentHandle [in] Native type `HANDLE`.
/// @param tmVirtualClock [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtPrePrepareEnlistment` (0x4FA1B0).
/// @note Ref SSN 0x140 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtPrePrepareEnlistment (0x4FA1B0).
/// @note Win32 callers: `ktmw32!PrePrepareEnlistment`
using TFnNtPrePrepareEnlistment = NtStatus(CBNT_NTAPI*)(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock);
/// @brief Dynamically resolves `NtPrePrepareEnlistment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtPrePrepareEnlistment, NativeError> ResolveNtPrePrepareEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtPrePrepareEnlistment>(s_cache, ModuleNames::NtDll, "NtPrePrepareEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtPrePrepareEnlistment(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveNtPrePrepareEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief Native NT system call `NtPrepareComplete` (Build 10.0.26340.10032 ref SSN 0x141, stack args = 0).
/// @param enlistmentHandle [in] Native type `HANDLE`.
/// @param tmVirtualClock [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtPrepareComplete` (0x4FA1D0).
/// @note Ref SSN 0x141 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtPrepareComplete (0x4FA1D0).
/// @note Win32 callers: `ktmw32!PrepareComplete`
using TFnNtPrepareComplete = NtStatus(CBNT_NTAPI*)(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock);
/// @brief Dynamically resolves `NtPrepareComplete` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtPrepareComplete, NativeError> ResolveNtPrepareComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtPrepareComplete>(s_cache, ModuleNames::NtDll, "NtPrepareComplete");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtPrepareComplete(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveNtPrepareComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief Native NT system call `NtPrepareEnlistment` (Build 10.0.26340.10032 ref SSN 0x142, stack args = 0).
/// @param enlistmentHandle [in] Native type `HANDLE`.
/// @param tmVirtualClock [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtPrepareEnlistment` (0x4FA1F0).
/// @note Ref SSN 0x142 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtPrepareEnlistment (0x4FA1F0).
/// @note Win32 callers: `ktmw32!PrepareEnlistment`
using TFnNtPrepareEnlistment = NtStatus(CBNT_NTAPI*)(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock);
/// @brief Dynamically resolves `NtPrepareEnlistment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtPrepareEnlistment, NativeError> ResolveNtPrepareEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtPrepareEnlistment>(s_cache, ModuleNames::NtDll, "NtPrepareEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtPrepareEnlistment(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveNtPrepareEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief Native NT system call `NtPropagationComplete` (Build 10.0.26340.10032 ref SSN 0x146, stack args = 0).
/// @param resourceManagerHandle [in] Native type `HANDLE`.
/// @param requestCookie [in] Native type `ULONG`.
/// @param bufferLength [in] Native type `ULONG`.
/// @param buffer [in] Native type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtPropagationComplete` (0x4FA210).
/// @note Ref SSN 0x146 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtPropagationComplete (0x4FA210).
using TFnNtPropagationComplete = NtStatus(CBNT_NTAPI*)(
    NtHandle resourceManagerHandle,
    std::uint32_t requestCookie,
    std::uint32_t bufferLength,
    void* buffer);
/// @brief Dynamically resolves `NtPropagationComplete` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtPropagationComplete, NativeError> ResolveNtPropagationComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtPropagationComplete>(s_cache, ModuleNames::NtDll, "NtPropagationComplete");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtPropagationComplete(
    NtHandle resourceManagerHandle,
    std::uint32_t requestCookie,
    std::uint32_t bufferLength,
    void* buffer) noexcept
{
    const auto fn = ResolveNtPropagationComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle, requestCookie, bufferLength, buffer);
}

/// @brief Native NT system call `NtPropagationFailed` (Build 10.0.26340.10032 ref SSN 0x147, stack args = 0).
/// @param resourceManagerHandle [in] Native type `HANDLE`.
/// @param requestCookie [in] Native type `ULONG`.
/// @param propStatus [in] Native type `NTSTATUS`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtPropagationFailed` (0x4FA230).
/// @note Ref SSN 0x147 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtPropagationFailed (0x4FA230).
using TFnNtPropagationFailed = NtStatus(CBNT_NTAPI*)(
    NtHandle resourceManagerHandle,
    std::uint32_t requestCookie,
    NtStatus propStatus);
/// @brief Dynamically resolves `NtPropagationFailed` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtPropagationFailed, NativeError> ResolveNtPropagationFailed() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtPropagationFailed>(s_cache, ModuleNames::NtDll, "NtPropagationFailed");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtPropagationFailed(
    NtHandle resourceManagerHandle,
    std::uint32_t requestCookie,
    NtStatus propStatus) noexcept
{
    const auto fn = ResolveNtPropagationFailed();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle, requestCookie, propStatus);
}

/// @brief Native NT system call `NtQueryInformationEnlistment` (Build 10.0.26340.10032 ref SSN 0x156, stack args = 1).
/// @param enlistmentHandle [in] Native type `HANDLE`.
/// @param enlistmentInformationClass [in] Native type `ENLISTMENT_INFORMATION_CLASS`.
/// @param enlistmentInformation [out] Native type `PVOID`.
/// @param enlistmentInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInformationEnlistment` (0x4FA250).
/// @note Ref SSN 0x156 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryInformationEnlistment (0x4FA250).
/// @note Win32 callers: `ktmw32!GetEnlistmentId`, `ktmw32!GetEnlistmentRecoveryInformation`
using TFnNtQueryInformationEnlistment = NtStatus(CBNT_NTAPI*)(
    NtHandle enlistmentHandle,
    EnlistmentInformationClass enlistmentInformationClass,
    void* enlistmentInformation,
    std::uint32_t enlistmentInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryInformationEnlistment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInformationEnlistment, NativeError> ResolveNtQueryInformationEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInformationEnlistment>(s_cache, ModuleNames::NtDll, "NtQueryInformationEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInformationEnlistment(
    NtHandle enlistmentHandle,
    EnlistmentInformationClass enlistmentInformationClass,
    void* enlistmentInformation,
    std::uint32_t enlistmentInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryInformationEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, enlistmentInformationClass, enlistmentInformation, enlistmentInformationLength, returnLength);
}

/// @brief Native NT system call `NtQueryInformationResourceManager` (Build 10.0.26340.10032 ref SSN 0x159, stack args = 1).
/// @param resourceManagerHandle [in] Native type `HANDLE`.
/// @param resourceManagerInformationClass [in] Native type `RESOURCEMANAGER_INFORMATION_CLASS`.
/// @param resourceManagerInformation [out] Native type `PVOID`.
/// @param resourceManagerInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInformationResourceManager` (0x4FA270).
/// @note Ref SSN 0x159 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryInformationResourceManager (0x4FA270).
using TFnNtQueryInformationResourceManager = NtStatus(CBNT_NTAPI*)(
    NtHandle resourceManagerHandle,
    ResourceManagerInformationClass resourceManagerInformationClass,
    void* resourceManagerInformation,
    std::uint32_t resourceManagerInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryInformationResourceManager` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInformationResourceManager, NativeError> ResolveNtQueryInformationResourceManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInformationResourceManager>(s_cache, ModuleNames::NtDll, "NtQueryInformationResourceManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInformationResourceManager(
    NtHandle resourceManagerHandle,
    ResourceManagerInformationClass resourceManagerInformationClass,
    void* resourceManagerInformation,
    std::uint32_t resourceManagerInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryInformationResourceManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle, resourceManagerInformationClass, resourceManagerInformation, resourceManagerInformationLength, returnLength);
}

/// @brief Native NT system call `NtQueryInformationTransaction` (Build 10.0.26340.10032 ref SSN 0x15A, stack args = 1).
/// @param transactionHandle [in] Native type `HANDLE`.
/// @param transactionInformationClass [in] Native type `TRANSACTION_INFORMATION_CLASS`.
/// @param transactionInformation [out] Native type `PVOID`.
/// @param transactionInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInformationTransaction` (0x4FA290).
/// @note Ref SSN 0x15A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryInformationTransaction (0x4FA290).
/// @note Win32 callers: `ktmw32!GetTransactionId`, `ktmw32!GetTransactionInformation`
using TFnNtQueryInformationTransaction = NtStatus(CBNT_NTAPI*)(
    NtHandle transactionHandle,
    TransactionInformationClass transactionInformationClass,
    void* transactionInformation,
    std::uint32_t transactionInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryInformationTransaction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInformationTransaction, NativeError> ResolveNtQueryInformationTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInformationTransaction>(s_cache, ModuleNames::NtDll, "NtQueryInformationTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInformationTransaction(
    NtHandle transactionHandle,
    TransactionInformationClass transactionInformationClass,
    void* transactionInformation,
    std::uint32_t transactionInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryInformationTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionHandle, transactionInformationClass, transactionInformation, transactionInformationLength, returnLength);
}

/// @brief Native NT system call `NtQueryInformationTransactionManager` (Build 10.0.26340.10032 ref SSN 0x15B, stack args = 1).
/// @param transactionManagerHandle [in] Native type `HANDLE`.
/// @param transactionManagerInformationClass [in] Native type `TRANSACTIONMANAGER_INFORMATION_CLASS`.
/// @param transactionManagerInformation [out] Native type `PVOID`.
/// @param transactionManagerInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInformationTransactionManager` (0x4FA2B0).
/// @note Ref SSN 0x15B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryInformationTransactionManager (0x4FA2B0).
using TFnNtQueryInformationTransactionManager = NtStatus(CBNT_NTAPI*)(
    NtHandle transactionManagerHandle,
    TransactionManagerInformationClass transactionManagerInformationClass,
    void* transactionManagerInformation,
    std::uint32_t transactionManagerInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryInformationTransactionManager` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInformationTransactionManager, NativeError> ResolveNtQueryInformationTransactionManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInformationTransactionManager>(s_cache, ModuleNames::NtDll, "NtQueryInformationTransactionManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInformationTransactionManager(
    NtHandle transactionManagerHandle,
    TransactionManagerInformationClass transactionManagerInformationClass,
    void* transactionManagerInformation,
    std::uint32_t transactionManagerInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryInformationTransactionManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionManagerHandle, transactionManagerInformationClass, transactionManagerInformation, transactionManagerInformationLength, returnLength);
}

/// @brief Native NT system call `NtReadOnlyEnlistment` (Build 10.0.26340.10032 ref SSN 0x177, stack args = 0).
/// @param enlistmentHandle [in] Native type `HANDLE`.
/// @param tmVirtualClock [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtReadOnlyEnlistment` (0x4FA2D0).
/// @note Ref SSN 0x177 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtReadOnlyEnlistment (0x4FA2D0).
/// @note Win32 callers: `ktmw32!ReadOnlyEnlistment`
using TFnNtReadOnlyEnlistment = NtStatus(CBNT_NTAPI*)(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock);
/// @brief Dynamically resolves `NtReadOnlyEnlistment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtReadOnlyEnlistment, NativeError> ResolveNtReadOnlyEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtReadOnlyEnlistment>(s_cache, ModuleNames::NtDll, "NtReadOnlyEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtReadOnlyEnlistment(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveNtReadOnlyEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief Native NT system call `NtRecoverEnlistment` (Build 10.0.26340.10032 ref SSN 0x179, stack args = 0).
/// @param enlistmentHandle [in] Native type `HANDLE`.
/// @param enlistmentKey [in,optional] Native type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtRecoverEnlistment` (0x4FA2F0).
/// @note Ref SSN 0x179 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRecoverEnlistment (0x4FA2F0).
/// @note Win32 callers: `ktmw32!RecoverEnlistment`
using TFnNtRecoverEnlistment = NtStatus(CBNT_NTAPI*)(NtHandle enlistmentHandle, void* enlistmentKey);
/// @brief Dynamically resolves `NtRecoverEnlistment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRecoverEnlistment, NativeError> ResolveNtRecoverEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRecoverEnlistment>(s_cache, ModuleNames::NtDll, "NtRecoverEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRecoverEnlistment(NtHandle enlistmentHandle, void* enlistmentKey) noexcept
{
    const auto fn = ResolveNtRecoverEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, enlistmentKey);
}

/// @brief Native NT system call `NtRecoverResourceManager` (Build 10.0.26340.10032 ref SSN 0x17A, stack args = 0).
/// @param resourceManagerHandle [in] Native type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtRecoverResourceManager` (0x4FA310).
/// @note Ref SSN 0x17A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRecoverResourceManager (0x4FA310).
/// @note Win32 callers: `ktmw32!RecoverResourceManager`
using TFnNtRecoverResourceManager = NtStatus(CBNT_NTAPI*)(NtHandle resourceManagerHandle);
/// @brief Dynamically resolves `NtRecoverResourceManager` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRecoverResourceManager, NativeError> ResolveNtRecoverResourceManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRecoverResourceManager>(s_cache, ModuleNames::NtDll, "NtRecoverResourceManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRecoverResourceManager(NtHandle resourceManagerHandle) noexcept
{
    const auto fn = ResolveNtRecoverResourceManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle);
}

/// @brief Native NT system call `NtRecoverTransactionManager` (Build 10.0.26340.10032 ref SSN 0x17B, stack args = 0).
/// @param transactionManagerHandle [in] Native type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtRecoverTransactionManager` (0x4FA330).
/// @note Ref SSN 0x17B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRecoverTransactionManager (0x4FA330).
/// @note Win32 callers: `ktmw32!RecoverTransactionManager`
using TFnNtRecoverTransactionManager = NtStatus(CBNT_NTAPI*)(NtHandle transactionManagerHandle);
/// @brief Dynamically resolves `NtRecoverTransactionManager` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRecoverTransactionManager, NativeError> ResolveNtRecoverTransactionManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRecoverTransactionManager>(s_cache, ModuleNames::NtDll, "NtRecoverTransactionManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRecoverTransactionManager(NtHandle transactionManagerHandle) noexcept
{
    const auto fn = ResolveNtRecoverTransactionManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionManagerHandle);
}

/// @brief Native NT system call `NtRegisterProtocolAddressInformation` (Build 10.0.26340.10032 ref SSN 0x17C, stack args = 1).
/// @param resourceManager [in] Native type `HANDLE`.
/// @param protocolId [in] Native type `GUID*`.
/// @param protocolInformationSize [in] Native type `ULONG`.
/// @param protocolInformation [in] Native type `PVOID`.
/// @param createOptions [in,optional] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtRegisterProtocolAddressInformation` (0x4FA8B0).
/// @note Ref SSN 0x17C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRegisterProtocolAddressInformation (0x4FA8B0).
using TFnNtRegisterProtocolAddressInformation = NtStatus(CBNT_NTAPI*)(
    NtHandle resourceManager,
    GUID* protocolId,
    std::uint32_t protocolInformationSize,
    void* protocolInformation,
    std::uint32_t createOptions);
/// @brief Dynamically resolves `NtRegisterProtocolAddressInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRegisterProtocolAddressInformation, NativeError> ResolveNtRegisterProtocolAddressInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRegisterProtocolAddressInformation>(s_cache, ModuleNames::NtDll, "NtRegisterProtocolAddressInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRegisterProtocolAddressInformation(
    NtHandle resourceManager,
    GUID* protocolId,
    std::uint32_t protocolInformationSize,
    void* protocolInformation,
    std::uint32_t createOptions) noexcept
{
    const auto fn = ResolveNtRegisterProtocolAddressInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManager, protocolId, protocolInformationSize, protocolInformation, createOptions);
}

/// @brief Native NT system call `NtRenameTransactionManager` (Build 10.0.26340.10032 ref SSN 0x183, stack args = 0).
/// @param logFileName [in] Native type `PUNICODE_STRING`.
/// @param existingTransactionManagerGuid [in] Native type `const GUID*`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtRenameTransactionManager` (0x4FA850).
/// @note Ref SSN 0x183 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRenameTransactionManager (0x4FA850).
/// @note Win32 callers: `ktmw32!RenameTransactionManager`
using TFnNtRenameTransactionManager = NtStatus(CBNT_NTAPI*)(UnicodeString* logFileName, const GUID* existingTransactionManagerGuid);
/// @brief Dynamically resolves `NtRenameTransactionManager` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRenameTransactionManager, NativeError> ResolveNtRenameTransactionManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRenameTransactionManager>(s_cache, ModuleNames::NtDll, "NtRenameTransactionManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRenameTransactionManager(UnicodeString* logFileName, const GUID* existingTransactionManagerGuid) noexcept
{
    const auto fn = ResolveNtRenameTransactionManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(logFileName, existingTransactionManagerGuid);
}

/// @brief Native NT system call `NtRollbackComplete` (Build 10.0.26340.10032 ref SSN 0x18D, stack args = 0).
/// @param enlistmentHandle [in] Native type `HANDLE`.
/// @param tmVirtualClock [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtRollbackComplete` (0x4FA350).
/// @note Ref SSN 0x18D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRollbackComplete (0x4FA350).
/// @note Win32 callers: `ktmw32!RollbackComplete`
using TFnNtRollbackComplete = NtStatus(CBNT_NTAPI*)(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock);
/// @brief Dynamically resolves `NtRollbackComplete` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRollbackComplete, NativeError> ResolveNtRollbackComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRollbackComplete>(s_cache, ModuleNames::NtDll, "NtRollbackComplete");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRollbackComplete(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveNtRollbackComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief Native NT system call `NtRollbackEnlistment` (Build 10.0.26340.10032 ref SSN 0x18E, stack args = 0).
/// @param enlistmentHandle [in] Native type `HANDLE`.
/// @param tmVirtualClock [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtRollbackEnlistment` (0x4FA370).
/// @note Ref SSN 0x18E (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRollbackEnlistment (0x4FA370).
/// @note Win32 callers: `ktmw32!RollbackEnlistment`
using TFnNtRollbackEnlistment = NtStatus(CBNT_NTAPI*)(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock);
/// @brief Dynamically resolves `NtRollbackEnlistment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRollbackEnlistment, NativeError> ResolveNtRollbackEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRollbackEnlistment>(s_cache, ModuleNames::NtDll, "NtRollbackEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRollbackEnlistment(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveNtRollbackEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief Native NT system call `NtRollbackTransaction` (Build 10.0.26340.10032 ref SSN 0x190, stack args = 0).
/// @param transactionHandle [in] Native type `HANDLE`.
/// @param wait [in] Native type `BOOLEAN`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtRollbackTransaction` (0x4FA390).
/// @note Ref SSN 0x190 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRollbackTransaction (0x4FA390).
/// @note Win32 callers: `ktmw32!RollbackTransaction`, `ktmw32!RollbackTransactionAsync`
using TFnNtRollbackTransaction = NtStatus(CBNT_NTAPI*)(NtHandle transactionHandle, NtBoolean wait);
/// @brief Dynamically resolves `NtRollbackTransaction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRollbackTransaction, NativeError> ResolveNtRollbackTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRollbackTransaction>(s_cache, ModuleNames::NtDll, "NtRollbackTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRollbackTransaction(NtHandle transactionHandle, NtBoolean wait) noexcept
{
    const auto fn = ResolveNtRollbackTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionHandle, wait);
}

/// @brief Native NT system call `NtRollforwardTransactionManager` (Build 10.0.26340.10032 ref SSN 0x191, stack args = 0).
/// @param transactionManagerHandle [in] Native type `HANDLE`.
/// @param tmVirtualClock [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtRollforwardTransactionManager` (0x4FA890).
/// @note Ref SSN 0x191 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRollforwardTransactionManager (0x4FA890).
/// @note Win32 callers: `ktmw32!RollforwardTransactionManager`
using TFnNtRollforwardTransactionManager = NtStatus(CBNT_NTAPI*)(NtHandle transactionManagerHandle, LARGE_INTEGER* tmVirtualClock);
/// @brief Dynamically resolves `NtRollforwardTransactionManager` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRollforwardTransactionManager, NativeError> ResolveNtRollforwardTransactionManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRollforwardTransactionManager>(s_cache, ModuleNames::NtDll, "NtRollforwardTransactionManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRollforwardTransactionManager(NtHandle transactionManagerHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveNtRollforwardTransactionManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionManagerHandle, tmVirtualClock);
}

/// @brief Native NT system call `NtSetInformationEnlistment` (Build 10.0.26340.10032 ref SSN 0x1A8, stack args = 0).
/// @param enlistmentHandle [in] Native type `HANDLE`.
/// @param enlistmentInformationClass [in] Native type `ENLISTMENT_INFORMATION_CLASS`.
/// @param enlistmentInformation [in] Native type `PVOID`.
/// @param enlistmentInformationLength [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationEnlistment` (0x4FA3B0).
/// @note Ref SSN 0x1A8 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetInformationEnlistment (0x4FA3B0).
/// @note Win32 callers: `ktmw32!SetEnlistmentRecoveryInformation`
using TFnNtSetInformationEnlistment = NtStatus(CBNT_NTAPI*)(
    NtHandle enlistmentHandle,
    EnlistmentInformationClass enlistmentInformationClass,
    void* enlistmentInformation,
    std::uint32_t enlistmentInformationLength);
/// @brief Dynamically resolves `NtSetInformationEnlistment` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationEnlistment, NativeError> ResolveNtSetInformationEnlistment() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationEnlistment>(s_cache, ModuleNames::NtDll, "NtSetInformationEnlistment");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationEnlistment(
    NtHandle enlistmentHandle,
    EnlistmentInformationClass enlistmentInformationClass,
    void* enlistmentInformation,
    std::uint32_t enlistmentInformationLength) noexcept
{
    const auto fn = ResolveNtSetInformationEnlistment();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, enlistmentInformationClass, enlistmentInformation, enlistmentInformationLength);
}

/// @brief Native NT system call `NtSetInformationResourceManager` (Build 10.0.26340.10032 ref SSN 0x1AC, stack args = 0).
/// @param resourceManagerHandle [in] Native type `HANDLE`.
/// @param resourceManagerInformationClass [in] Native type `RESOURCEMANAGER_INFORMATION_CLASS`.
/// @param resourceManagerInformation [in] Native type `PVOID`.
/// @param resourceManagerInformationLength [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationResourceManager` (0x4FA3D0).
/// @note Ref SSN 0x1AC (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetInformationResourceManager (0x4FA3D0).
/// @note Win32 callers: `ktmw32!SetResourceManagerCompletionPort`
using TFnNtSetInformationResourceManager = NtStatus(CBNT_NTAPI*)(
    NtHandle resourceManagerHandle,
    ResourceManagerInformationClass resourceManagerInformationClass,
    void* resourceManagerInformation,
    std::uint32_t resourceManagerInformationLength);
/// @brief Dynamically resolves `NtSetInformationResourceManager` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationResourceManager, NativeError> ResolveNtSetInformationResourceManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationResourceManager>(s_cache, ModuleNames::NtDll, "NtSetInformationResourceManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationResourceManager(
    NtHandle resourceManagerHandle,
    ResourceManagerInformationClass resourceManagerInformationClass,
    void* resourceManagerInformation,
    std::uint32_t resourceManagerInformationLength) noexcept
{
    const auto fn = ResolveNtSetInformationResourceManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(resourceManagerHandle, resourceManagerInformationClass, resourceManagerInformation, resourceManagerInformationLength);
}

/// @brief Native NT system call `NtSetInformationTransaction` (Build 10.0.26340.10032 ref SSN 0x1AF, stack args = 0).
/// @param transactionHandle [in] Native type `HANDLE`.
/// @param transactionInformationClass [in] Native type `TRANSACTION_INFORMATION_CLASS`.
/// @param transactionInformation [in] Native type `PVOID`.
/// @param transactionInformationLength [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationTransaction` (0x4FA3F0).
/// @note Ref SSN 0x1AF (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetInformationTransaction (0x4FA3F0).
/// @note Win32 callers: `ktmw32!SetTransactionInformation`
using TFnNtSetInformationTransaction = NtStatus(CBNT_NTAPI*)(
    NtHandle transactionHandle,
    TransactionInformationClass transactionInformationClass,
    void* transactionInformation,
    std::uint32_t transactionInformationLength);
/// @brief Dynamically resolves `NtSetInformationTransaction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationTransaction, NativeError> ResolveNtSetInformationTransaction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationTransaction>(s_cache, ModuleNames::NtDll, "NtSetInformationTransaction");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationTransaction(
    NtHandle transactionHandle,
    TransactionInformationClass transactionInformationClass,
    void* transactionInformation,
    std::uint32_t transactionInformationLength) noexcept
{
    const auto fn = ResolveNtSetInformationTransaction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionHandle, transactionInformationClass, transactionInformation, transactionInformationLength);
}

/// @brief Native NT system call `NtSetInformationTransactionManager` (Build 10.0.26340.10032 ref SSN 0x1B0, stack args = 0).
/// @param transactionManagerHandle [in] Native type `HANDLE`.
/// @param transactionManagerInformationClass [in] Native type `TRANSACTIONMANAGER_INFORMATION_CLASS`.
/// @param transactionManagerInformation [in] Native type `PVOID`.
/// @param transactionManagerInformationLength [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationTransactionManager` (0x4FA870).
/// @note Ref SSN 0x1B0 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetInformationTransactionManager (0x4FA870).
using TFnNtSetInformationTransactionManager = NtStatus(CBNT_NTAPI*)(
    NtHandle transactionManagerHandle,
    TransactionManagerInformationClass transactionManagerInformationClass,
    void* transactionManagerInformation,
    std::uint32_t transactionManagerInformationLength);
/// @brief Dynamically resolves `NtSetInformationTransactionManager` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationTransactionManager, NativeError> ResolveNtSetInformationTransactionManager() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationTransactionManager>(s_cache, ModuleNames::NtDll, "NtSetInformationTransactionManager");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationTransactionManager(
    NtHandle transactionManagerHandle,
    TransactionManagerInformationClass transactionManagerInformationClass,
    void* transactionManagerInformation,
    std::uint32_t transactionManagerInformationLength) noexcept
{
    const auto fn = ResolveNtSetInformationTransactionManager();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(transactionManagerHandle, transactionManagerInformationClass, transactionManagerInformation, transactionManagerInformationLength);
}

/// @brief Native NT system call `NtSinglePhaseReject` (Build 10.0.26340.10032 ref SSN 0x1CA, stack args = 0).
/// @param enlistmentHandle [in] Native type `HANDLE`.
/// @param tmVirtualClock [in,optional] Native type `PLARGE_INTEGER`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSinglePhaseReject` (0x4FA8D0).
/// @note Ref SSN 0x1CA (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSinglePhaseReject (0x4FA8D0).
/// @note Win32 callers: `ktmw32!SinglePhaseReject`
using TFnNtSinglePhaseReject = NtStatus(CBNT_NTAPI*)(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock);
/// @brief Dynamically resolves `NtSinglePhaseReject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSinglePhaseReject, NativeError> ResolveNtSinglePhaseReject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSinglePhaseReject>(s_cache, ModuleNames::NtDll, "NtSinglePhaseReject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSinglePhaseReject(NtHandle enlistmentHandle, LARGE_INTEGER* tmVirtualClock) noexcept
{
    const auto fn = ResolveNtSinglePhaseReject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enlistmentHandle, tmVirtualClock);
}

/// @brief Native NT system call `NtThawTransactions` (Build 10.0.26340.10032 ref SSN 0x1D6, stack args = 0).
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtThawTransactions` (0x4FA410).
/// @note Ref SSN 0x1D6 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=0B, 0/0 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtThawTransactions (0x4FA410).
using TFnNtThawTransactions = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtThawTransactions` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtThawTransactions, NativeError> ResolveNtThawTransactions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtThawTransactions>(s_cache, ModuleNames::NtDll, "NtThawTransactions");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtThawTransactions() noexcept
{
    const auto fn = ResolveNtThawTransactions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

} // namespace CbNt::Native
