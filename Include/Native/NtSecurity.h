#pragma once

/// @file NtSecurity.h
/// @brief Access tokens, privileges, access checks, audit alarms, signing levels, and policies.
/// @note Contains 41 verified NT system calls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches KiArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Native NT system call `NtAccessCheck` (Build 10.0.26340.10032 ref SSN 0x0, stack args = 4).
/// @param securityDescriptor [in] Native type `PSECURITY_DESCRIPTOR`.
/// @param clientToken [in] Native type `HANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param genericMapping [in] Native type `PVOID`.
/// @param privilegeSet [out] Native type `PVOID`.
/// @param privilegeSetLength [in,out] Native type `PULONG`.
/// @param grantedAccess [out] Native type `PULONG`.
/// @param accessStatus [out] Native type `PNTSTATUS`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_BAD_IMPERSONATION_LEVEL, STATUS_BUFFER_TOO_SMALL, STATUS_GENERIC_NOT_MAPPED, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_SECURITY_DESCR).
/// @note Kernel stub: `ntoskrnl.exe!NtAccessCheck` (0x42B160).
/// @note Ref SSN 0x0 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=4`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=4, SysWOW64 ret=32B, 8/8 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAccessCheck (0x42B160).
using TFnNtAccessCheck = NtStatus(CBNT_NTAPI*)(
    void* securityDescriptor,
    NtHandle clientToken,
    AccessMask desiredAccess,
    void* genericMapping,
    void* privilegeSet,
    std::uint32_t* privilegeSetLength,
    std::uint32_t* grantedAccess,
    NtStatus* accessStatus);
/// @brief Dynamically resolves `NtAccessCheck` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAccessCheck, NativeError> ResolveNtAccessCheck() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAccessCheck>(s_cache, ModuleNames::NtDll, "NtAccessCheck");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAccessCheck(
    void* securityDescriptor,
    NtHandle clientToken,
    AccessMask desiredAccess,
    void* genericMapping,
    void* privilegeSet,
    std::uint32_t* privilegeSetLength,
    std::uint32_t* grantedAccess,
    NtStatus* accessStatus) noexcept
{
    const auto fn = ResolveNtAccessCheck();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, clientToken, desiredAccess, genericMapping, privilegeSet, privilegeSetLength, grantedAccess, accessStatus);
}

/// @brief Native NT system call `NtAccessCheckAndAuditAlarm` (Build 10.0.26340.10032 ref SSN 0x29, stack args = 7).
/// @param subsystemName [in] Native type `PUNICODE_STRING`.
/// @param handleId [in] Native type `PVOID`.
/// @param objectTypeName [in] Native type `PUNICODE_STRING`.
/// @param objectName [in] Native type `PUNICODE_STRING`.
/// @param securityDescriptor [in,optional] Native type `PSECURITY_DESCRIPTOR`.
/// @param desiredAccess [in] Native type `ULONG`.
/// @param genericMapping [in] Native type `PVOID`.
/// @param objectCreation [in] Native type `BOOLEAN`.
/// @param grantedAccess [in] Native type `PULONG`.
/// @param accessStatus [out] Native type `PNTSTATUS`.
/// @param generateOnClose [out] Native type `PBOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_BAD_IMPERSONATION_LEVEL, STATUS_GENERIC_NOT_MAPPED, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_HANDLE, STATUS_INVALID_PARAMETER).
/// @note Kernel stub: `ntoskrnl.exe!NtAccessCheckAndAuditAlarm` (0xA03250).
/// @note Ref SSN 0x29 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=7`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=7, SysWOW64 ret=44B, 4/11 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAccessCheckAndAuditAlarm (0xA03250).
/// @note Win32 callers: `kernelbase!AccessCheckAndAuditAlarmW`
using TFnNtAccessCheckAndAuditAlarm = NtStatus(CBNT_NTAPI*)(
    UnicodeString* subsystemName,
    void* handleId,
    UnicodeString* objectTypeName,
    UnicodeString* objectName,
    void* securityDescriptor,
    std::uint32_t desiredAccess,
    void* genericMapping,
    NtBoolean objectCreation,
    std::uint32_t* grantedAccess,
    NtStatus* accessStatus,
    NtBoolean* generateOnClose);
/// @brief Dynamically resolves `NtAccessCheckAndAuditAlarm` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAccessCheckAndAuditAlarm, NativeError> ResolveNtAccessCheckAndAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAccessCheckAndAuditAlarm>(s_cache, ModuleNames::NtDll, "NtAccessCheckAndAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAccessCheckAndAuditAlarm(
    UnicodeString* subsystemName,
    void* handleId,
    UnicodeString* objectTypeName,
    UnicodeString* objectName,
    void* securityDescriptor,
    std::uint32_t desiredAccess,
    void* genericMapping,
    NtBoolean objectCreation,
    std::uint32_t* grantedAccess,
    NtStatus* accessStatus,
    NtBoolean* generateOnClose) noexcept
{
    const auto fn = ResolveNtAccessCheckAndAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, objectTypeName, objectName, securityDescriptor, desiredAccess, genericMapping, objectCreation, grantedAccess, accessStatus, generateOnClose);
}

/// @brief Native NT system call `NtAccessCheckByType` (Build 10.0.26340.10032 ref SSN 0x63, stack args = 7).
/// @param securityDescriptor [in] Native type `PSECURITY_DESCRIPTOR`.
/// @param principalSelfSid [in,optional] Native type `PSID`.
/// @param clientToken [in] Native type `HANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectTypeList [in,optional] Native type `PVOID`.
/// @param objectTypeListLength [in] Native type `ULONG`.
/// @param genericMapping [in] Native type `PVOID`.
/// @param privilegeSet [out] Native type `PVOID`.
/// @param privilegeSetLength [in,out] Native type `PULONG`.
/// @param grantedAccess [out] Native type `PULONG`.
/// @param accessStatus [out] Native type `PNTSTATUS`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtAccessCheckByType` (0x42B0F0).
/// @note Ref SSN 0x63 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=7`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=7, SysWOW64 ret=44B, 11/11 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAccessCheckByType (0x42B0F0).
using TFnNtAccessCheckByType = NtStatus(CBNT_NTAPI*)(
    void* securityDescriptor,
    void* principalSelfSid,
    NtHandle clientToken,
    AccessMask desiredAccess,
    void* objectTypeList,
    std::uint32_t objectTypeListLength,
    void* genericMapping,
    void* privilegeSet,
    std::uint32_t* privilegeSetLength,
    std::uint32_t* grantedAccess,
    NtStatus* accessStatus);
/// @brief Dynamically resolves `NtAccessCheckByType` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAccessCheckByType, NativeError> ResolveNtAccessCheckByType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAccessCheckByType>(s_cache, ModuleNames::NtDll, "NtAccessCheckByType");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAccessCheckByType(
    void* securityDescriptor,
    void* principalSelfSid,
    NtHandle clientToken,
    AccessMask desiredAccess,
    void* objectTypeList,
    std::uint32_t objectTypeListLength,
    void* genericMapping,
    void* privilegeSet,
    std::uint32_t* privilegeSetLength,
    std::uint32_t* grantedAccess,
    NtStatus* accessStatus) noexcept
{
    const auto fn = ResolveNtAccessCheckByType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, principalSelfSid, clientToken, desiredAccess, objectTypeList, objectTypeListLength, genericMapping, privilegeSet, privilegeSetLength, grantedAccess, accessStatus);
}

/// @brief Native NT system call `NtAccessCheckByTypeAndAuditAlarm` (Build 10.0.26340.10032 ref SSN 0x59, stack args = 12).
/// @param subsystemName [in] Native type `PUNICODE_STRING`.
/// @param handleId [in] Native type `PVOID`.
/// @param objectTypeName [in] Native type `PUNICODE_STRING`.
/// @param objectName [in] Native type `PUNICODE_STRING`.
/// @param securityDescriptor [in,optional] Native type `PSECURITY_DESCRIPTOR`.
/// @param principalSelfSid [in] Native type `PSID`.
/// @param desiredAccess [in] Native type `ULONG`.
/// @param auditType [in] Native type `ULONG`.
/// @param flags [in] Native type `ULONG`.
/// @param objectTypeList [in] Native type `PVOID`.
/// @param objectTypeListLength [in] Native type `ULONG`.
/// @param genericMapping [in] Native type `PVOID`.
/// @param objectCreation [in] Native type `BOOLEAN`.
/// @param grantedAccess [in] Native type `PULONG`.
/// @param accessStatus [out] Native type `PNTSTATUS`.
/// @param generateOnClose [out] Native type `PBOOLEAN`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtAccessCheckByTypeAndAuditAlarm` (0xA031A0).
/// @note Ref SSN 0x59 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=12`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=12, SysWOW64 ret=64B, 4/16 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAccessCheckByTypeAndAuditAlarm (0xA031A0).
/// @note Win32 callers: `kernelbase!AccessCheckByTypeAndAuditAlarmW`
using TFnNtAccessCheckByTypeAndAuditAlarm = NtStatus(CBNT_NTAPI*)(
    UnicodeString* subsystemName,
    void* handleId,
    UnicodeString* objectTypeName,
    UnicodeString* objectName,
    void* securityDescriptor,
    void* principalSelfSid,
    std::uint32_t desiredAccess,
    std::uint32_t auditType,
    std::uint32_t flags,
    void* objectTypeList,
    std::uint32_t objectTypeListLength,
    void* genericMapping,
    NtBoolean objectCreation,
    std::uint32_t* grantedAccess,
    NtStatus* accessStatus,
    NtBoolean* generateOnClose);
/// @brief Dynamically resolves `NtAccessCheckByTypeAndAuditAlarm` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAccessCheckByTypeAndAuditAlarm, NativeError> ResolveNtAccessCheckByTypeAndAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAccessCheckByTypeAndAuditAlarm>(s_cache, ModuleNames::NtDll, "NtAccessCheckByTypeAndAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAccessCheckByTypeAndAuditAlarm(
    UnicodeString* subsystemName,
    void* handleId,
    UnicodeString* objectTypeName,
    UnicodeString* objectName,
    void* securityDescriptor,
    void* principalSelfSid,
    std::uint32_t desiredAccess,
    std::uint32_t auditType,
    std::uint32_t flags,
    void* objectTypeList,
    std::uint32_t objectTypeListLength,
    void* genericMapping,
    NtBoolean objectCreation,
    std::uint32_t* grantedAccess,
    NtStatus* accessStatus,
    NtBoolean* generateOnClose) noexcept
{
    const auto fn = ResolveNtAccessCheckByTypeAndAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, objectTypeName, objectName, securityDescriptor, principalSelfSid, desiredAccess, auditType, flags, objectTypeList, objectTypeListLength, genericMapping, objectCreation, grantedAccess, accessStatus, generateOnClose);
}

/// @brief Native NT system call `NtAccessCheckByTypeResultList` (Build 10.0.26340.10032 ref SSN 0x64, stack args = 7).
/// @param securityDescriptor [in] Native type `PSECURITY_DESCRIPTOR`.
/// @param principalSelfSid [in,optional] Native type `PSID`.
/// @param clientToken [in] Native type `HANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectTypeList [in,optional] Native type `PVOID`.
/// @param objectTypeListLength [in] Native type `ULONG`.
/// @param genericMapping [in] Native type `PVOID`.
/// @param privilegeSet [out] Native type `PVOID`.
/// @param privilegeSetLength [in,out] Native type `PULONG`.
/// @param grantedAccess [out] Native type `PULONG`.
/// @param accessStatus [out] Native type `PNTSTATUS`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtAccessCheckByTypeResultList` (0x60D5A0).
/// @note Ref SSN 0x64 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=7`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=7, SysWOW64 ret=44B, 11/11 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAccessCheckByTypeResultList (0x60D5A0).
using TFnNtAccessCheckByTypeResultList = NtStatus(CBNT_NTAPI*)(
    void* securityDescriptor,
    void* principalSelfSid,
    NtHandle clientToken,
    AccessMask desiredAccess,
    void* objectTypeList,
    std::uint32_t objectTypeListLength,
    void* genericMapping,
    void* privilegeSet,
    std::uint32_t* privilegeSetLength,
    std::uint32_t* grantedAccess,
    NtStatus* accessStatus);
/// @brief Dynamically resolves `NtAccessCheckByTypeResultList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAccessCheckByTypeResultList, NativeError> ResolveNtAccessCheckByTypeResultList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAccessCheckByTypeResultList>(s_cache, ModuleNames::NtDll, "NtAccessCheckByTypeResultList");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAccessCheckByTypeResultList(
    void* securityDescriptor,
    void* principalSelfSid,
    NtHandle clientToken,
    AccessMask desiredAccess,
    void* objectTypeList,
    std::uint32_t objectTypeListLength,
    void* genericMapping,
    void* privilegeSet,
    std::uint32_t* privilegeSetLength,
    std::uint32_t* grantedAccess,
    NtStatus* accessStatus) noexcept
{
    const auto fn = ResolveNtAccessCheckByTypeResultList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, principalSelfSid, clientToken, desiredAccess, objectTypeList, objectTypeListLength, genericMapping, privilegeSet, privilegeSetLength, grantedAccess, accessStatus);
}

/// @brief Native NT system call `NtAccessCheckByTypeResultListAndAuditAlarm` (Build 10.0.26340.10032 ref SSN 0x65, stack args = 12).
/// @param subsystemName [in] Native type `PUNICODE_STRING`.
/// @param handleId [in] Native type `PVOID`.
/// @param objectTypeName [in] Native type `PUNICODE_STRING`.
/// @param objectName [in] Native type `PUNICODE_STRING`.
/// @param securityDescriptor [in,optional] Native type `PSECURITY_DESCRIPTOR`.
/// @param principalSelfSid [in] Native type `PSID`.
/// @param desiredAccess [in] Native type `ULONG`.
/// @param auditType [in] Native type `ULONG`.
/// @param flags [in] Native type `ULONG`.
/// @param objectTypeList [in] Native type `PVOID`.
/// @param objectTypeListLength [in] Native type `ULONG`.
/// @param genericMapping [in] Native type `PVOID`.
/// @param objectCreation [in] Native type `BOOLEAN`.
/// @param grantedAccessList [in] Native type `PULONG`.
/// @param accessStatusList [in] Native type `PULONG`.
/// @param generateOnClose [out] Native type `PBOOLEAN`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtAccessCheckByTypeResultListAndAuditAlarm` (0x7A8530).
/// @note Ref SSN 0x65 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=12`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=12, SysWOW64 ret=64B, 3/16 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAccessCheckByTypeResultListAndAuditAlarm (0x7A8530).
/// @note Win32 callers: `kernelbase!AccessCheckByTypeResultListAndAuditAlarmW`
using TFnNtAccessCheckByTypeResultListAndAuditAlarm = NtStatus(CBNT_NTAPI*)(
    UnicodeString* subsystemName,
    void* handleId,
    UnicodeString* objectTypeName,
    UnicodeString* objectName,
    void* securityDescriptor,
    void* principalSelfSid,
    std::uint32_t desiredAccess,
    std::uint32_t auditType,
    std::uint32_t flags,
    void* objectTypeList,
    std::uint32_t objectTypeListLength,
    void* genericMapping,
    NtBoolean objectCreation,
    std::uint32_t* grantedAccessList,
    std::uint32_t* accessStatusList,
    NtBoolean* generateOnClose);
/// @brief Dynamically resolves `NtAccessCheckByTypeResultListAndAuditAlarm` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAccessCheckByTypeResultListAndAuditAlarm, NativeError> ResolveNtAccessCheckByTypeResultListAndAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAccessCheckByTypeResultListAndAuditAlarm>(s_cache, ModuleNames::NtDll, "NtAccessCheckByTypeResultListAndAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAccessCheckByTypeResultListAndAuditAlarm(
    UnicodeString* subsystemName,
    void* handleId,
    UnicodeString* objectTypeName,
    UnicodeString* objectName,
    void* securityDescriptor,
    void* principalSelfSid,
    std::uint32_t desiredAccess,
    std::uint32_t auditType,
    std::uint32_t flags,
    void* objectTypeList,
    std::uint32_t objectTypeListLength,
    void* genericMapping,
    NtBoolean objectCreation,
    std::uint32_t* grantedAccessList,
    std::uint32_t* accessStatusList,
    NtBoolean* generateOnClose) noexcept
{
    const auto fn = ResolveNtAccessCheckByTypeResultListAndAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, objectTypeName, objectName, securityDescriptor, principalSelfSid, desiredAccess, auditType, flags, objectTypeList, objectTypeListLength, genericMapping, objectCreation, grantedAccessList, accessStatusList, generateOnClose);
}

/// @brief Native NT system call `NtAccessCheckByTypeResultListAndAuditAlarmByHandle` (Build 10.0.26340.10032 ref SSN 0x66, stack args = 13).
/// @param subsystemName [in] Native type `PUNICODE_STRING`.
/// @param handleId [in] Native type `PVOID`.
/// @param clientToken [in] Native type `HANDLE`.
/// @param objectTypeName [in] Native type `PUNICODE_STRING`.
/// @param objectName [in] Native type `PUNICODE_STRING`.
/// @param securityDescriptor [in,optional] Native type `PSECURITY_DESCRIPTOR`.
/// @param principalSelfSid [in] Native type `PSID`.
/// @param desiredAccess [in] Native type `ULONG`.
/// @param auditType [in] Native type `ULONG`.
/// @param flags [in] Native type `ULONG`.
/// @param objectTypeList [in] Native type `PVOID`.
/// @param objectTypeListLength [in] Native type `ULONG`.
/// @param genericMapping [in] Native type `PVOID`.
/// @param objectCreation [in] Native type `BOOLEAN`.
/// @param grantedAccessList [in] Native type `PULONG`.
/// @param accessStatusList [in] Native type `PULONG`.
/// @param generateOnClose [out] Native type `PBOOLEAN`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtAccessCheckByTypeResultListAndAuditAlarmByHandle` (0x7A85E0).
/// @note Ref SSN 0x66 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=13`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=13, SysWOW64 ret=68B, 3/17 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAccessCheckByTypeResultListAndAuditAlarmByHandle (0x7A85E0).
/// @note Win32 callers: `kernelbase!AccessCheckByTypeResultListAndAuditAlarmByHandleW`
using TFnNtAccessCheckByTypeResultListAndAuditAlarmByHandle = NtStatus(CBNT_NTAPI*)(
    UnicodeString* subsystemName,
    void* handleId,
    NtHandle clientToken,
    UnicodeString* objectTypeName,
    UnicodeString* objectName,
    void* securityDescriptor,
    void* principalSelfSid,
    std::uint32_t desiredAccess,
    std::uint32_t auditType,
    std::uint32_t flags,
    void* objectTypeList,
    std::uint32_t objectTypeListLength,
    void* genericMapping,
    NtBoolean objectCreation,
    std::uint32_t* grantedAccessList,
    std::uint32_t* accessStatusList,
    NtBoolean* generateOnClose);
/// @brief Dynamically resolves `NtAccessCheckByTypeResultListAndAuditAlarmByHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAccessCheckByTypeResultListAndAuditAlarmByHandle, NativeError> ResolveNtAccessCheckByTypeResultListAndAuditAlarmByHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAccessCheckByTypeResultListAndAuditAlarmByHandle>(s_cache, ModuleNames::NtDll, "NtAccessCheckByTypeResultListAndAuditAlarmByHandle");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAccessCheckByTypeResultListAndAuditAlarmByHandle(
    UnicodeString* subsystemName,
    void* handleId,
    NtHandle clientToken,
    UnicodeString* objectTypeName,
    UnicodeString* objectName,
    void* securityDescriptor,
    void* principalSelfSid,
    std::uint32_t desiredAccess,
    std::uint32_t auditType,
    std::uint32_t flags,
    void* objectTypeList,
    std::uint32_t objectTypeListLength,
    void* genericMapping,
    NtBoolean objectCreation,
    std::uint32_t* grantedAccessList,
    std::uint32_t* accessStatusList,
    NtBoolean* generateOnClose) noexcept
{
    const auto fn = ResolveNtAccessCheckByTypeResultListAndAuditAlarmByHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, clientToken, objectTypeName, objectName, securityDescriptor, principalSelfSid, desiredAccess, auditType, flags, objectTypeList, objectTypeListLength, genericMapping, objectCreation, grantedAccessList, accessStatusList, generateOnClose);
}

/// @brief Native NT system call `NtAdjustGroupsToken` (Build 10.0.26340.10032 ref SSN 0x6C, stack args = 2).
/// @param tokenHandle [in] Native type `HANDLE`.
/// @param resetToDefault [in,optional] Native type `BOOLEAN`.
/// @param newState [in] Native type `PVOID`.
/// @param outputBufferLength [in] Native type `ULONG`.
/// @param outputBuffer [out,optional] Native type `PVOID`.
/// @param returnLength [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAdjustGroupsToken` (0x9BE150).
/// @note Ref SSN 0x6C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 4/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAdjustGroupsToken (0x9BE150).
/// @note Win32 callers: `kernelbase!AdjustTokenGroups`
using TFnNtAdjustGroupsToken = NtStatus(CBNT_NTAPI*)(
    NtHandle tokenHandle,
    NtBoolean resetToDefault,
    void* newState,
    std::uint32_t outputBufferLength,
    void* outputBuffer,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtAdjustGroupsToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAdjustGroupsToken, NativeError> ResolveNtAdjustGroupsToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAdjustGroupsToken>(s_cache, ModuleNames::NtDll, "NtAdjustGroupsToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAdjustGroupsToken(
    NtHandle tokenHandle,
    NtBoolean resetToDefault,
    void* newState,
    std::uint32_t outputBufferLength,
    void* outputBuffer,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtAdjustGroupsToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, resetToDefault, newState, outputBufferLength, outputBuffer, returnLength);
}

/// @brief Native NT system call `NtAdjustPrivilegesToken` (Build 10.0.26340.10032 ref SSN 0x41, stack args = 2).
/// @param tokenHandle [in] Native type `HANDLE`.
/// @param disableAllPrivileges [in] Native type `BOOLEAN`.
/// @param newState [in,optional] Native type `PVOID`.
/// @param bufferLength [in] Native type `ULONG`.
/// @param previousState [out,optional] Native type `PVOID`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAdjustPrivilegesToken` (0x901410).
/// @note Ref SSN 0x41 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAdjustPrivilegesToken (0x901410).
/// @note Win32 callers: `kernelbase!AdjustTokenPrivileges`
using TFnNtAdjustPrivilegesToken = NtStatus(CBNT_NTAPI*)(
    NtHandle tokenHandle,
    NtBoolean disableAllPrivileges,
    void* newState,
    std::uint32_t bufferLength,
    void* previousState,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtAdjustPrivilegesToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAdjustPrivilegesToken, NativeError> ResolveNtAdjustPrivilegesToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAdjustPrivilegesToken>(s_cache, ModuleNames::NtDll, "NtAdjustPrivilegesToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAdjustPrivilegesToken(
    NtHandle tokenHandle,
    NtBoolean disableAllPrivileges,
    void* newState,
    std::uint32_t bufferLength,
    void* previousState,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtAdjustPrivilegesToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, disableAllPrivileges, newState, bufferLength, previousState, returnLength);
}

/// @brief Native NT system call `NtAdjustTokenClaimsAndDeviceGroups` (Build 10.0.26340.10032 ref SSN 0x6D, stack args = 12).
/// @param eventPairHandle [in] Native type `HANDLE`.
/// @param flag [in] Native type `BOOLEAN`.
/// @param flag2 [in] Native type `BOOLEAN`.
/// @param flag3 [in] Native type `BOOLEAN`.
/// @param reserved5 [in] Native type `ULONG_PTR`.
/// @param reserved6 [in] Native type `ULONG_PTR`.
/// @param reserved7 [in] Native type `ULONG_PTR`.
/// @param reserved8 [in] Native type `ULONG_PTR`.
/// @param reserved9 [in] Native type `ULONG_PTR`.
/// @param reserved10 [in] Native type `ULONG_PTR`.
/// @param reserved11 [in] Native type `ULONG_PTR`.
/// @param reserved12 [in] Native type `ULONG_PTR`.
/// @param reserved13 [in] Native type `ULONG_PTR`.
/// @param reserved14 [in] Native type `ULONG_PTR`.
/// @param reserved15 [in] Native type `ULONG_PTR`.
/// @param reserved16 [in] Native type `ULONG_PTR`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `ntoskrnl.exe!NtAdjustTokenClaimsAndDeviceGroups` (0x70C850) [ICF-folded with `NtWaitLowEventPair`].
/// @note Ref SSN 0x6D (Build 10.0.26340.10032, direct x64 syscall stub), `sa=12`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=12, SysWOW64 ret=64B, 3/16 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAdjustTokenClaimsAndDeviceGroups (0x70C850) [ICF-folded with NtWaitLowEventPair].
using TFnNtAdjustTokenClaimsAndDeviceGroups = NtStatus(CBNT_NTAPI*)(
    NtHandle eventPairHandle,
    NtBoolean flag,
    NtBoolean flag2,
    NtBoolean flag3,
    ULongPtr reserved5,
    ULongPtr reserved6,
    ULongPtr reserved7,
    ULongPtr reserved8,
    ULongPtr reserved9,
    ULongPtr reserved10,
    ULongPtr reserved11,
    ULongPtr reserved12,
    ULongPtr reserved13,
    ULongPtr reserved14,
    ULongPtr reserved15,
    ULongPtr reserved16);
/// @brief Dynamically resolves `NtAdjustTokenClaimsAndDeviceGroups` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAdjustTokenClaimsAndDeviceGroups, NativeError> ResolveNtAdjustTokenClaimsAndDeviceGroups() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAdjustTokenClaimsAndDeviceGroups>(s_cache, ModuleNames::NtDll, "NtAdjustTokenClaimsAndDeviceGroups");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAdjustTokenClaimsAndDeviceGroups(
    NtHandle eventPairHandle,
    NtBoolean flag,
    NtBoolean flag2,
    NtBoolean flag3,
    ULongPtr reserved5,
    ULongPtr reserved6,
    ULongPtr reserved7,
    ULongPtr reserved8,
    ULongPtr reserved9,
    ULongPtr reserved10,
    ULongPtr reserved11,
    ULongPtr reserved12,
    ULongPtr reserved13,
    ULongPtr reserved14,
    ULongPtr reserved15,
    ULongPtr reserved16) noexcept
{
    const auto fn = ResolveNtAdjustTokenClaimsAndDeviceGroups();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventPairHandle, flag, flag2, flag3, reserved5, reserved6, reserved7, reserved8, reserved9, reserved10, reserved11, reserved12, reserved13, reserved14, reserved15, reserved16);
}

/// @brief Native NT system call `NtAllocateLocallyUniqueId` (Build 10.0.26340.10032 ref SSN 0x73, stack args = 0).
/// @param luid [out] Native type `PLUID`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtAllocateLocallyUniqueId` (0x9F9E30).
/// @note Ref SSN 0x73 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 1/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtAllocateLocallyUniqueId (0x9F9E30).
/// @note Win32 callers: `kernelbase!AllocateLocallyUniqueId`
using TFnNtAllocateLocallyUniqueId = NtStatus(CBNT_NTAPI*)(LUID* luid);
/// @brief Dynamically resolves `NtAllocateLocallyUniqueId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtAllocateLocallyUniqueId, NativeError> ResolveNtAllocateLocallyUniqueId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtAllocateLocallyUniqueId>(s_cache, ModuleNames::NtDll, "NtAllocateLocallyUniqueId");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtAllocateLocallyUniqueId(LUID* luid) noexcept
{
    const auto fn = ResolveNtAllocateLocallyUniqueId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(luid);
}

/// @brief Native NT system call `NtApphelpCacheControl` (Build 10.0.26340.10032 ref SSN 0x4C, stack args = 0).
/// @param lockOperation [in,optional] Native type `LOCK_OPERATION`.
/// @param inputBuffer [in] Native type `const void*`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_NOT_FOUND, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtApphelpCacheControl` (0x99CBD0).
/// @note Ref SSN 0x4C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 0/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtApphelpCacheControl (0x99CBD0).
using TFnNtApphelpCacheControl = NtStatus(CBNT_NTAPI*)(LockOperation lockOperation, const void* inputBuffer);
/// @brief Dynamically resolves `NtApphelpCacheControl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtApphelpCacheControl, NativeError> ResolveNtApphelpCacheControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtApphelpCacheControl>(s_cache, ModuleNames::NtDll, "NtApphelpCacheControl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtApphelpCacheControl(LockOperation lockOperation, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtApphelpCacheControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lockOperation, inputBuffer);
}

/// @brief Native NT system call `NtCloseObjectAuditAlarm` (Build 10.0.26340.10032 ref SSN 0x3B, stack args = 0).
/// @param subsystemName [in] Native type `PUNICODE_STRING`.
/// @param handleId [in] Native type `PVOID`.
/// @param generateOnClose [in,optional] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCloseObjectAuditAlarm` (0xA0EB00).
/// @note Ref SSN 0x3B (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 1/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCloseObjectAuditAlarm (0xA0EB00).
/// @note Win32 callers: `kernelbase!ObjectCloseAuditAlarmW`
using TFnNtCloseObjectAuditAlarm = NtStatus(CBNT_NTAPI*)(UnicodeString* subsystemName, void* handleId, NtBoolean generateOnClose);
/// @brief Dynamically resolves `NtCloseObjectAuditAlarm` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCloseObjectAuditAlarm, NativeError> ResolveNtCloseObjectAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCloseObjectAuditAlarm>(s_cache, ModuleNames::NtDll, "NtCloseObjectAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCloseObjectAuditAlarm(UnicodeString* subsystemName, void* handleId, NtBoolean generateOnClose) noexcept
{
    const auto fn = ResolveNtCloseObjectAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, generateOnClose);
}

/// @brief Native NT system call `NtCompareSigningLevels` (Build 10.0.26340.10032 ref SSN 0xA0, stack args = 0).
/// @param firstSigningLevel [in] Native type `UCHAR`.
/// @param secondSigningLevel [in] Native type `UCHAR`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCompareSigningLevels` (0xA33890).
/// @note Ref SSN 0xA0 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=8B, 2/2 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCompareSigningLevels (0xA33890).
using TFnNtCompareSigningLevels = NtStatus(CBNT_NTAPI*)(std::uint8_t firstSigningLevel, std::uint8_t secondSigningLevel);
/// @brief Dynamically resolves `NtCompareSigningLevels` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCompareSigningLevels, NativeError> ResolveNtCompareSigningLevels() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCompareSigningLevels>(s_cache, ModuleNames::NtDll, "NtCompareSigningLevels");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCompareSigningLevels(std::uint8_t firstSigningLevel, std::uint8_t secondSigningLevel) noexcept
{
    const auto fn = ResolveNtCompareSigningLevels();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(firstSigningLevel, secondSigningLevel);
}

/// @brief Native NT system call `NtCompareTokens` (Build 10.0.26340.10032 ref SSN 0xA1, stack args = 0).
/// @param firstTokenHandle [in] Native type `HANDLE`.
/// @param secondTokenHandle [in] Native type `HANDLE`.
/// @param equal [out] Native type `PBOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCompareTokens` (0x910E80).
/// @note Ref SSN 0xA1 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCompareTokens (0x910E80).
using TFnNtCompareTokens = NtStatus(CBNT_NTAPI*)(NtHandle firstTokenHandle, NtHandle secondTokenHandle, NtBoolean* equal);
/// @brief Dynamically resolves `NtCompareTokens` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCompareTokens, NativeError> ResolveNtCompareTokens() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCompareTokens>(s_cache, ModuleNames::NtDll, "NtCompareTokens");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCompareTokens(NtHandle firstTokenHandle, NtHandle secondTokenHandle, NtBoolean* equal) noexcept
{
    const auto fn = ResolveNtCompareTokens();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(firstTokenHandle, secondTokenHandle, equal);
}

/// @brief Native NT system call `NtCreateLowBoxToken` (Build 10.0.26340.10032 ref SSN 0xB8, stack args = 5).
/// @param tokenHandle [out] Native type `PHANDLE`.
/// @param existingTokenHandle [in] Native type `ACCESS_MASK`.
/// @param desiredAccess [in,optional] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param packageSid [in,optional] Native type `ULONG_PTR`.
/// @param capabilityCount [in,optional] Native type `ULONG_PTR`.
/// @param capabilities [in,optional] Native type `const void*`.
/// @param handleCount [in,optional] Native type `ULONG_PTR`.
/// @param handles [in,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_BAD_IMPERSONATION_LEVEL, STATUS_INVALID_HANDLE, STATUS_INVALID_LABEL, STATUS_INVALID_PACKAGE_SID_LENGTH, STATUS_INVALID_PARAMETER).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateLowBoxToken` (0xAB60C0).
/// @note Ref SSN 0xB8 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=5`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=5, SysWOW64 ret=36B, 3/9 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateLowBoxToken (0xAB60C0).
using TFnNtCreateLowBoxToken = NtStatus(CBNT_NTAPI*)(
    NtHandle* tokenHandle,
    AccessMask existingTokenHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    ULongPtr packageSid,
    ULongPtr capabilityCount,
    const void* capabilities,
    ULongPtr handleCount,
    void* handles);
/// @brief Dynamically resolves `NtCreateLowBoxToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateLowBoxToken, NativeError> ResolveNtCreateLowBoxToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateLowBoxToken>(s_cache, ModuleNames::NtDll, "NtCreateLowBoxToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateLowBoxToken(
    NtHandle* tokenHandle,
    AccessMask existingTokenHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    ULongPtr packageSid,
    ULongPtr capabilityCount,
    const void* capabilities,
    ULongPtr handleCount,
    void* handles) noexcept
{
    const auto fn = ResolveNtCreateLowBoxToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, existingTokenHandle, desiredAccess, objectAttributes, packageSid, capabilityCount, capabilities, handleCount, handles);
}

/// @brief Native NT system call `NtCreateToken` (Build 10.0.26340.10032 ref SSN 0xCD, stack args = 9).
/// @param tokenHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [out,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param type [in] Native type `TOKEN_TYPE`.
/// @param authenticationId [in] Native type `PLUID`.
/// @param expirationTime [in] Native type `PLARGE_INTEGER`.
/// @param user [in] Native type `PVOID`.
/// @param groups [in] Native type `PVOID`.
/// @param privileges [in] Native type `PVOID`.
/// @param owner [in,optional] Native type `PVOID`.
/// @param primaryGroup [in] Native type `PVOID`.
/// @param defaultDacl [in,optional] Native type `PVOID`.
/// @param source [in] Native type `PVOID`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtCreateToken` (0x7A8A00).
/// @note Ref SSN 0xCD (Build 10.0.26340.10032, direct x64 syscall stub), `sa=9`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=9, SysWOW64 ret=52B, 13/13 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateToken (0x7A8A00).
using TFnNtCreateToken = NtStatus(CBNT_NTAPI*)(
    NtHandle* tokenHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    TokenType type,
    LUID* authenticationId,
    LARGE_INTEGER* expirationTime,
    void* user,
    void* groups,
    void* privileges,
    void* owner,
    void* primaryGroup,
    void* defaultDacl,
    void* source);
/// @brief Dynamically resolves `NtCreateToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateToken, NativeError> ResolveNtCreateToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateToken>(s_cache, ModuleNames::NtDll, "NtCreateToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateToken(
    NtHandle* tokenHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    TokenType type,
    LUID* authenticationId,
    LARGE_INTEGER* expirationTime,
    void* user,
    void* groups,
    void* privileges,
    void* owner,
    void* primaryGroup,
    void* defaultDacl,
    void* source) noexcept
{
    const auto fn = ResolveNtCreateToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, desiredAccess, objectAttributes, type, authenticationId, expirationTime, user, groups, privileges, owner, primaryGroup, defaultDacl, source);
}

/// @brief Native NT system call `NtCreateTokenEx` (Build 10.0.26340.10032 ref SSN 0xCE, stack args = 13).
/// @param tokenHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [out,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param type [in] Native type `TOKEN_TYPE`.
/// @param authenticationId [in] Native type `PLUID`.
/// @param expirationTime [in] Native type `PLARGE_INTEGER`.
/// @param user [in] Native type `PVOID`.
/// @param groups [in] Native type `PVOID`.
/// @param privileges [in] Native type `PVOID`.
/// @param userAttributes [in,optional] Native type `PVOID`.
/// @param deviceAttributes [in,optional] Native type `PVOID`.
/// @param deviceGroups [in,optional] Native type `PVOID`.
/// @param mandatoryPolicy [in,optional] Native type `PVOID`.
/// @param owner [in,optional] Native type `PVOID`.
/// @param primaryGroup [in] Native type `PVOID`.
/// @param defaultDacl [in,optional] Native type `PVOID`.
/// @param source [in] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_BAD_IMPERSONATION_LEVEL, STATUS_BAD_TOKEN_TYPE, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtCreateTokenEx` (0x9BEA40).
/// @note Ref SSN 0xCE (Build 10.0.26340.10032, direct x64 syscall stub), `sa=13`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=13, SysWOW64 ret=68B, 17/17 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtCreateTokenEx (0x9BEA40).
using TFnNtCreateTokenEx = NtStatus(CBNT_NTAPI*)(
    NtHandle* tokenHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    TokenType type,
    LUID* authenticationId,
    LARGE_INTEGER* expirationTime,
    void* user,
    void* groups,
    void* privileges,
    void* userAttributes,
    void* deviceAttributes,
    void* deviceGroups,
    void* mandatoryPolicy,
    void* owner,
    void* primaryGroup,
    void* defaultDacl,
    void* source);
/// @brief Dynamically resolves `NtCreateTokenEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCreateTokenEx, NativeError> ResolveNtCreateTokenEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCreateTokenEx>(s_cache, ModuleNames::NtDll, "NtCreateTokenEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtCreateTokenEx(
    NtHandle* tokenHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    TokenType type,
    LUID* authenticationId,
    LARGE_INTEGER* expirationTime,
    void* user,
    void* groups,
    void* privileges,
    void* userAttributes,
    void* deviceAttributes,
    void* deviceGroups,
    void* mandatoryPolicy,
    void* owner,
    void* primaryGroup,
    void* defaultDacl,
    void* source) noexcept
{
    const auto fn = ResolveNtCreateTokenEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, desiredAccess, objectAttributes, type, authenticationId, expirationTime, user, groups, privileges, userAttributes, deviceAttributes, deviceGroups, mandatoryPolicy, owner, primaryGroup, defaultDacl, source);
}

/// @brief Native NT system call `NtDeleteObjectAuditAlarm` (Build 10.0.26340.10032 ref SSN 0xDD, stack args = 0).
/// @param subsystemName [in] Native type `PUNICODE_STRING`.
/// @param handleId [in] Native type `PVOID`.
/// @param generateOnClose [in,optional] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_INSUFFICIENT_RESOURCES, STATUS_NO_TOKEN, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtDeleteObjectAuditAlarm` (0x7A86A0).
/// @note Ref SSN 0xDD (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 1/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDeleteObjectAuditAlarm (0x7A86A0).
/// @note Win32 callers: `kernelbase!ObjectDeleteAuditAlarmW`
using TFnNtDeleteObjectAuditAlarm = NtStatus(CBNT_NTAPI*)(UnicodeString* subsystemName, void* handleId, NtBoolean generateOnClose);
/// @brief Dynamically resolves `NtDeleteObjectAuditAlarm` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDeleteObjectAuditAlarm, NativeError> ResolveNtDeleteObjectAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDeleteObjectAuditAlarm>(s_cache, ModuleNames::NtDll, "NtDeleteObjectAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDeleteObjectAuditAlarm(UnicodeString* subsystemName, void* handleId, NtBoolean generateOnClose) noexcept
{
    const auto fn = ResolveNtDeleteObjectAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, generateOnClose);
}

/// @brief Native NT system call `NtDuplicateToken` (Build 10.0.26340.10032 ref SSN 0x42, stack args = 2).
/// @param existingTokenHandle [in] Native type `HANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in,optional] Native type `POBJECT_ATTRIBUTES`.
/// @param effectiveOnly [in] Native type `BOOLEAN`.
/// @param type [in] Native type `TOKEN_TYPE`.
/// @param newTokenHandle [out] Native type `PHANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_BAD_IMPERSONATION_LEVEL, STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtDuplicateToken` (0x8E8F30).
/// @note Ref SSN 0x42 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtDuplicateToken (0x8E8F30).
/// @note Win32 callers: `advapi32!ComputeAccessTokenFromCodeAuthzLevel`, `kernelbase!DuplicateToken`, `kernelbase!DuplicateTokenEx`, `kernelbase!ImpersonateLoggedOnUser`
using TFnNtDuplicateToken = NtStatus(CBNT_NTAPI*)(
    NtHandle existingTokenHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtBoolean effectiveOnly,
    TokenType type,
    NtHandle* newTokenHandle);
/// @brief Dynamically resolves `NtDuplicateToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDuplicateToken, NativeError> ResolveNtDuplicateToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDuplicateToken>(s_cache, ModuleNames::NtDll, "NtDuplicateToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtDuplicateToken(
    NtHandle existingTokenHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    NtBoolean effectiveOnly,
    TokenType type,
    NtHandle* newTokenHandle) noexcept
{
    const auto fn = ResolveNtDuplicateToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(existingTokenHandle, desiredAccess, objectAttributes, effectiveOnly, type, newTokenHandle);
}

/// @brief Native NT system call `NtFilterToken` (Build 10.0.26340.10032 ref SSN 0xED, stack args = 2).
/// @param existingTokenHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param sidsToDisable [in,optional] Native type `PVOID`.
/// @param privilegesToDelete [in,optional] Native type `PVOID`.
/// @param restrictedSids [in,optional] Native type `PVOID`.
/// @param newTokenHandle [out] Native type `PHANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtFilterToken` (0x9BE690).
/// @note Ref SSN 0xED (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFilterToken (0x9BE690).
/// @note Win32 callers: `kernelbase!CreateRestrictedToken`
using TFnNtFilterToken = NtStatus(CBNT_NTAPI*)(
    NtHandle existingTokenHandle,
    std::uint32_t flags,
    void* sidsToDisable,
    void* privilegesToDelete,
    void* restrictedSids,
    NtHandle* newTokenHandle);
/// @brief Dynamically resolves `NtFilterToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFilterToken, NativeError> ResolveNtFilterToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFilterToken>(s_cache, ModuleNames::NtDll, "NtFilterToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFilterToken(
    NtHandle existingTokenHandle,
    std::uint32_t flags,
    void* sidsToDisable,
    void* privilegesToDelete,
    void* restrictedSids,
    NtHandle* newTokenHandle) noexcept
{
    const auto fn = ResolveNtFilterToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(existingTokenHandle, flags, sidsToDisable, privilegesToDelete, restrictedSids, newTokenHandle);
}

/// @brief Native NT system call `NtFilterTokenEx` (Build 10.0.26340.10032 ref SSN 0xEE, stack args = 10).
/// @param existingTokenHandle [in] Native type `HANDLE`.
/// @param flags [in] Native type `ULONG`.
/// @param sidsToDisable [in,optional] Native type `PVOID`.
/// @param privilegesToDelete [in,optional] Native type `PVOID`.
/// @param restrictedSids [in,optional] Native type `PVOID`.
/// @param disableUserClaimsCount [in] Native type `ULONG`.
/// @param userClaimsToDisable [in,optional] Native type `PUNICODE_STRING`.
/// @param disableDeviceClaimsCount [in] Native type `ULONG`.
/// @param deviceClaimsToDisable [in,optional] Native type `PUNICODE_STRING`.
/// @param deviceGroupsToDisable [in,optional] Native type `PVOID`.
/// @param restrictedUserAttributes [in,optional] Native type `PVOID`.
/// @param restrictedDeviceAttributes [in,optional] Native type `PVOID`.
/// @param restrictedDeviceGroups [in,optional] Native type `PVOID`.
/// @param newTokenHandle [out] Native type `PHANDLE`.
/// @return `NtStatus` (ICF-folded kernel stub returning `STATUS_NOT_IMPLEMENTED` on Build 10.0.26340.10032).
/// @note Kernel stub: `ntoskrnl.exe!NtFilterTokenEx` (0x70C850) [ICF-folded with `NtWaitLowEventPair`].
/// @note Ref SSN 0xEE (Build 10.0.26340.10032, direct x64 syscall stub), `sa=10`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=10, SysWOW64 ret=56B, 14/14 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtFilterTokenEx (0x70C850) [ICF-folded with NtWaitLowEventPair].
using TFnNtFilterTokenEx = NtStatus(CBNT_NTAPI*)(
    NtHandle existingTokenHandle,
    std::uint32_t flags,
    void* sidsToDisable,
    void* privilegesToDelete,
    void* restrictedSids,
    std::uint32_t disableUserClaimsCount,
    UnicodeString* userClaimsToDisable,
    std::uint32_t disableDeviceClaimsCount,
    UnicodeString* deviceClaimsToDisable,
    void* deviceGroupsToDisable,
    void* restrictedUserAttributes,
    void* restrictedDeviceAttributes,
    void* restrictedDeviceGroups,
    NtHandle* newTokenHandle);
/// @brief Dynamically resolves `NtFilterTokenEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtFilterTokenEx, NativeError> ResolveNtFilterTokenEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtFilterTokenEx>(s_cache, ModuleNames::NtDll, "NtFilterTokenEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtFilterTokenEx(
    NtHandle existingTokenHandle,
    std::uint32_t flags,
    void* sidsToDisable,
    void* privilegesToDelete,
    void* restrictedSids,
    std::uint32_t disableUserClaimsCount,
    UnicodeString* userClaimsToDisable,
    std::uint32_t disableDeviceClaimsCount,
    UnicodeString* deviceClaimsToDisable,
    void* deviceGroupsToDisable,
    void* restrictedUserAttributes,
    void* restrictedDeviceAttributes,
    void* restrictedDeviceGroups,
    NtHandle* newTokenHandle) noexcept
{
    const auto fn = ResolveNtFilterTokenEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(existingTokenHandle, flags, sidsToDisable, privilegesToDelete, restrictedSids, disableUserClaimsCount, userClaimsToDisable, disableDeviceClaimsCount, deviceClaimsToDisable, deviceGroupsToDisable, restrictedUserAttributes, restrictedDeviceAttributes, restrictedDeviceGroups, newTokenHandle);
}

/// @brief Native NT system call `NtGetCachedSigningLevel` (Build 10.0.26340.10032 ref SSN 0xF9, stack args = 2).
/// @param file [in] Native type `HANDLE`.
/// @param flags [out] Native type `PULONG`.
/// @param signingLevel [out] Native type `PUCHAR`.
/// @param thumbprint [out,optional] Native type `PUCHAR`.
/// @param thumbprintSize [in,out,optional] Native type `PULONG`.
/// @param thumbprintAlgorithm [out,optional] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtGetCachedSigningLevel` (0xA31200).
/// @note Ref SSN 0xF9 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtGetCachedSigningLevel (0xA31200).
using TFnNtGetCachedSigningLevel = NtStatus(CBNT_NTAPI*)(
    NtHandle file,
    std::uint32_t* flags,
    std::uint8_t* signingLevel,
    std::uint8_t* thumbprint,
    std::uint32_t* thumbprintSize,
    std::uint32_t* thumbprintAlgorithm);
/// @brief Dynamically resolves `NtGetCachedSigningLevel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtGetCachedSigningLevel, NativeError> ResolveNtGetCachedSigningLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtGetCachedSigningLevel>(s_cache, ModuleNames::NtDll, "NtGetCachedSigningLevel");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtGetCachedSigningLevel(
    NtHandle file,
    std::uint32_t* flags,
    std::uint8_t* signingLevel,
    std::uint8_t* thumbprint,
    std::uint32_t* thumbprintSize,
    std::uint32_t* thumbprintAlgorithm) noexcept
{
    const auto fn = ResolveNtGetCachedSigningLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(file, flags, signingLevel, thumbprint, thumbprintSize, thumbprintAlgorithm);
}

/// @brief Native NT system call `NtImpersonateAnonymousToken` (Build 10.0.26340.10032 ref SSN 0x105, stack args = 0).
/// @param threadHandle [in] Native type `HANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_BAD_IMPERSONATION_LEVEL, STATUS_SUCCESS, STATUS_UNSUCCESSFUL).
/// @note Kernel stub: `ntoskrnl.exe!NtImpersonateAnonymousToken` (0xA2DE70).
/// @note Ref SSN 0x105 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=4B, 0/1 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtImpersonateAnonymousToken (0xA2DE70).
/// @note Win32 callers: `kernelbase!ImpersonateAnonymousToken`
using TFnNtImpersonateAnonymousToken = NtStatus(CBNT_NTAPI*)(NtHandle threadHandle);
/// @brief Dynamically resolves `NtImpersonateAnonymousToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtImpersonateAnonymousToken, NativeError> ResolveNtImpersonateAnonymousToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtImpersonateAnonymousToken>(s_cache, ModuleNames::NtDll, "NtImpersonateAnonymousToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtImpersonateAnonymousToken(NtHandle threadHandle) noexcept
{
    const auto fn = ResolveNtImpersonateAnonymousToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle);
}

/// @brief Native NT system call `NtOpenObjectAuditAlarm` (Build 10.0.26340.10032 ref SSN 0x131, stack args = 8).
/// @param objectAuditAlarmHandle [out] Native type `PHANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param objectAttributes [in] Native type `POBJECT_ATTRIBUTES`.
/// @param objectName [in] Native type `PUNICODE_STRING`.
/// @param securityDescriptor [in,optional] Native type `PSECURITY_DESCRIPTOR`.
/// @param tokenHandle [in] Native type `HANDLE`.
/// @param desiredAccess2 [in] Native type `ULONG`.
/// @param grantedAccess [in] Native type `ULONG`.
/// @param privileges [in] Native type `PVOID`.
/// @param objectCreation [in] Native type `BOOLEAN`.
/// @param accessGranted [in] Native type `BOOLEAN`.
/// @param generateOnClose [out] Native type `PBOOL`.
/// @return `NtStatus` (observed kernel codes: STATUS_BAD_IMPERSONATION_LEVEL, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_HANDLE, STATUS_INVALID_PARAMETER, STATUS_INVALID_SECURITY_DESCR, STATUS_PRIVILEGE_NOT_HELD).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenObjectAuditAlarm` (0x894330).
/// @note Ref SSN 0x131 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=8`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=8, SysWOW64 ret=48B, 7/12 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenObjectAuditAlarm (0x894330).
/// @note Win32 callers: `kernelbase!ObjectOpenAuditAlarmW`
using TFnNtOpenObjectAuditAlarm = NtStatus(CBNT_NTAPI*)(
    NtHandle* objectAuditAlarmHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    UnicodeString* objectName,
    void* securityDescriptor,
    NtHandle tokenHandle,
    std::uint32_t desiredAccess2,
    std::uint32_t grantedAccess,
    void* privileges,
    NtBoolean objectCreation,
    NtBoolean accessGranted,
    WinBool* generateOnClose);
/// @brief Dynamically resolves `NtOpenObjectAuditAlarm` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenObjectAuditAlarm, NativeError> ResolveNtOpenObjectAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenObjectAuditAlarm>(s_cache, ModuleNames::NtDll, "NtOpenObjectAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenObjectAuditAlarm(
    NtHandle* objectAuditAlarmHandle,
    AccessMask desiredAccess,
    ObjectAttributes* objectAttributes,
    UnicodeString* objectName,
    void* securityDescriptor,
    NtHandle tokenHandle,
    std::uint32_t desiredAccess2,
    std::uint32_t grantedAccess,
    void* privileges,
    NtBoolean objectCreation,
    NtBoolean accessGranted,
    WinBool* generateOnClose) noexcept
{
    const auto fn = ResolveNtOpenObjectAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAuditAlarmHandle, desiredAccess, objectAttributes, objectName, securityDescriptor, tokenHandle, desiredAccess2, grantedAccess, privileges, objectCreation, accessGranted, generateOnClose);
}

/// @brief Native NT system call `NtOpenProcessToken` (Build 10.0.26340.10032 ref SSN 0x134, stack args = 0).
/// @param processHandle [in] Native type `HANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param tokenHandle [out] Native type `PHANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenProcessToken` (0x9D58F0).
/// @note Ref SSN 0x134 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenProcessToken (0x9D58F0).
/// @note Win32 callers: `kernelbase!BaseFormatObjectAttributes`, `kernelbase!BaseGetNamedObjectDirectory`, `kernelbase!CreateProcessInternalW`, `kernelbase!OpenEventW`, `kernelbase!OpenMutexW`, `kernelbase!OpenProcessToken`
using TFnNtOpenProcessToken = NtStatus(CBNT_NTAPI*)(NtHandle processHandle, AccessMask desiredAccess, NtHandle* tokenHandle);
/// @brief Dynamically resolves `NtOpenProcessToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenProcessToken, NativeError> ResolveNtOpenProcessToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenProcessToken>(s_cache, ModuleNames::NtDll, "NtOpenProcessToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenProcessToken(NtHandle processHandle, AccessMask desiredAccess, NtHandle* tokenHandle) noexcept
{
    const auto fn = ResolveNtOpenProcessToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, desiredAccess, tokenHandle);
}

/// @brief Native NT system call `NtOpenProcessTokenEx` (Build 10.0.26340.10032 ref SSN 0x30, stack args = 0).
/// @param processHandle [in] Native type `HANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param handleAttributes [in] Native type `ULONG`.
/// @param tokenHandle [out] Native type `PHANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenProcessTokenEx` (0x9D5910).
/// @note Ref SSN 0x30 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenProcessTokenEx (0x9D5910).
using TFnNtOpenProcessTokenEx = NtStatus(CBNT_NTAPI*)(
    NtHandle processHandle,
    AccessMask desiredAccess,
    std::uint32_t handleAttributes,
    NtHandle* tokenHandle);
/// @brief Dynamically resolves `NtOpenProcessTokenEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenProcessTokenEx, NativeError> ResolveNtOpenProcessTokenEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenProcessTokenEx>(s_cache, ModuleNames::NtDll, "NtOpenProcessTokenEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenProcessTokenEx(
    NtHandle processHandle,
    AccessMask desiredAccess,
    std::uint32_t handleAttributes,
    NtHandle* tokenHandle) noexcept
{
    const auto fn = ResolveNtOpenProcessTokenEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, desiredAccess, handleAttributes, tokenHandle);
}

/// @brief Native NT system call `NtOpenThreadToken` (Build 10.0.26340.10032 ref SSN 0x24, stack args = 0).
/// @param threadHandle [in] Native type `HANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param openAsSelf [in] Native type `BOOLEAN`.
/// @param tokenHandle [out] Native type `PHANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtOpenThreadToken` (0x8E93F0).
/// @note Ref SSN 0x24 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenThreadToken (0x8E93F0).
/// @note Win32 callers: `kernelbase!BaseFormatObjectAttributes`, `kernelbase!BaseGetNamedObjectDirectory`, `kernelbase!CreateProcessInternalW`, `kernelbase!OpenEventW`, `kernelbase!OpenMutexW`, `kernelbase!OpenThreadToken`
using TFnNtOpenThreadToken = NtStatus(CBNT_NTAPI*)(
    NtHandle threadHandle,
    AccessMask desiredAccess,
    NtBoolean openAsSelf,
    NtHandle* tokenHandle);
/// @brief Dynamically resolves `NtOpenThreadToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenThreadToken, NativeError> ResolveNtOpenThreadToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenThreadToken>(s_cache, ModuleNames::NtDll, "NtOpenThreadToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenThreadToken(
    NtHandle threadHandle,
    AccessMask desiredAccess,
    NtBoolean openAsSelf,
    NtHandle* tokenHandle) noexcept
{
    const auto fn = ResolveNtOpenThreadToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, desiredAccess, openAsSelf, tokenHandle);
}

/// @brief Native NT system call `NtOpenThreadTokenEx` (Build 10.0.26340.10032 ref SSN 0x2F, stack args = 1).
/// @param threadHandle [in] Native type `HANDLE`.
/// @param desiredAccess [in] Native type `ACCESS_MASK`.
/// @param openAsSelf [in] Native type `BOOLEAN`.
/// @param handleAttributes [in] Native type `ULONG`.
/// @param tokenHandle [out] Native type `PHANDLE`.
/// @return `NtStatus` (observed kernel codes: STATUS_CANT_OPEN_ANONYMOUS, STATUS_INSUFFICIENT_RESOURCES, STATUS_NO_TOKEN, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtOpenThreadTokenEx` (0x8E9410).
/// @note Ref SSN 0x2F (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtOpenThreadTokenEx (0x8E9410).
/// @note Win32 callers: `sspicli!LsaConnectUntrusted`
using TFnNtOpenThreadTokenEx = NtStatus(CBNT_NTAPI*)(
    NtHandle threadHandle,
    AccessMask desiredAccess,
    NtBoolean openAsSelf,
    std::uint32_t handleAttributes,
    NtHandle* tokenHandle);
/// @brief Dynamically resolves `NtOpenThreadTokenEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtOpenThreadTokenEx, NativeError> ResolveNtOpenThreadTokenEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtOpenThreadTokenEx>(s_cache, ModuleNames::NtDll, "NtOpenThreadTokenEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtOpenThreadTokenEx(
    NtHandle threadHandle,
    AccessMask desiredAccess,
    NtBoolean openAsSelf,
    std::uint32_t handleAttributes,
    NtHandle* tokenHandle) noexcept
{
    const auto fn = ResolveNtOpenThreadTokenEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, desiredAccess, openAsSelf, handleAttributes, tokenHandle);
}

/// @brief Native NT system call `NtPrivilegeCheck` (Build 10.0.26340.10032 ref SSN 0x143, stack args = 0).
/// @param clientToken [in] Native type `HANDLE`.
/// @param requiredPrivileges [in,out] Native type `PVOID`.
/// @param result [out] Native type `PBOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_BAD_IMPERSONATION_LEVEL, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtPrivilegeCheck` (0x901830).
/// @note Ref SSN 0x143 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtPrivilegeCheck (0x901830).
/// @note Win32 callers: `kernelbase!PrivilegeCheck`
using TFnNtPrivilegeCheck = NtStatus(CBNT_NTAPI*)(NtHandle clientToken, void* requiredPrivileges, NtBoolean* result);
/// @brief Dynamically resolves `NtPrivilegeCheck` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtPrivilegeCheck, NativeError> ResolveNtPrivilegeCheck() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtPrivilegeCheck>(s_cache, ModuleNames::NtDll, "NtPrivilegeCheck");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtPrivilegeCheck(NtHandle clientToken, void* requiredPrivileges, NtBoolean* result) noexcept
{
    const auto fn = ResolveNtPrivilegeCheck();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(clientToken, requiredPrivileges, result);
}

/// @brief Native NT system call `NtPrivilegeObjectAuditAlarm` (Build 10.0.26340.10032 ref SSN 0x144, stack args = 2).
/// @param subsystemName [in] Native type `PUNICODE_STRING`.
/// @param handleId [in] Native type `PVOID`.
/// @param tokenHandle [in] Native type `HANDLE`.
/// @param desiredAccess [in] Native type `ULONG`.
/// @param privileges [in] Native type `PVOID`.
/// @param accessGranted [in] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_BAD_IMPERSONATION_LEVEL, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_HANDLE, STATUS_INVALID_PARAMETER, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtPrivilegeObjectAuditAlarm` (0x892C50).
/// @note Ref SSN 0x144 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 1/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtPrivilegeObjectAuditAlarm (0x892C50).
/// @note Win32 callers: `kernelbase!ObjectPrivilegeAuditAlarmW`
using TFnNtPrivilegeObjectAuditAlarm = NtStatus(CBNT_NTAPI*)(
    UnicodeString* subsystemName,
    void* handleId,
    NtHandle tokenHandle,
    std::uint32_t desiredAccess,
    void* privileges,
    NtBoolean accessGranted);
/// @brief Dynamically resolves `NtPrivilegeObjectAuditAlarm` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtPrivilegeObjectAuditAlarm, NativeError> ResolveNtPrivilegeObjectAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtPrivilegeObjectAuditAlarm>(s_cache, ModuleNames::NtDll, "NtPrivilegeObjectAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtPrivilegeObjectAuditAlarm(
    UnicodeString* subsystemName,
    void* handleId,
    NtHandle tokenHandle,
    std::uint32_t desiredAccess,
    void* privileges,
    NtBoolean accessGranted) noexcept
{
    const auto fn = ResolveNtPrivilegeObjectAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, handleId, tokenHandle, desiredAccess, privileges, accessGranted);
}

/// @brief Native NT system call `NtPrivilegedServiceAuditAlarm` (Build 10.0.26340.10032 ref SSN 0x145, stack args = 1).
/// @param subsystemName [in] Native type `PUNICODE_STRING`.
/// @param serviceName [in] Native type `PUNICODE_STRING`.
/// @param tokenHandle [in] Native type `HANDLE`.
/// @param privileges [in] Native type `PVOID`.
/// @param accessGranted [in] Native type `BOOLEAN`.
/// @return `NtStatus` (observed kernel codes: STATUS_BAD_IMPERSONATION_LEVEL, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_HANDLE, STATUS_INVALID_PARAMETER, STATUS_PRIVILEGE_NOT_HELD, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtPrivilegedServiceAuditAlarm` (0x892F10).
/// @note Ref SSN 0x145 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 1/5 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtPrivilegedServiceAuditAlarm (0x892F10).
/// @note Win32 callers: `kernelbase!PrivilegedServiceAuditAlarmW`
using TFnNtPrivilegedServiceAuditAlarm = NtStatus(CBNT_NTAPI*)(
    UnicodeString* subsystemName,
    UnicodeString* serviceName,
    NtHandle tokenHandle,
    void* privileges,
    NtBoolean accessGranted);
/// @brief Dynamically resolves `NtPrivilegedServiceAuditAlarm` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtPrivilegedServiceAuditAlarm, NativeError> ResolveNtPrivilegedServiceAuditAlarm() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtPrivilegedServiceAuditAlarm>(s_cache, ModuleNames::NtDll, "NtPrivilegedServiceAuditAlarm");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtPrivilegedServiceAuditAlarm(
    UnicodeString* subsystemName,
    UnicodeString* serviceName,
    NtHandle tokenHandle,
    void* privileges,
    NtBoolean accessGranted) noexcept
{
    const auto fn = ResolveNtPrivilegedServiceAuditAlarm();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subsystemName, serviceName, tokenHandle, privileges, accessGranted);
}

/// @brief Native NT system call `NtQueryInformationToken` (Build 10.0.26340.10032 ref SSN 0x21, stack args = 1).
/// @param tokenHandle [in] Native type `HANDLE`.
/// @param tokenInformationClass [in] Native type `TOKEN_INFORMATION_CLASS`.
/// @param tokenInformation [out] Native type `PVOID`.
/// @param tokenInformationLength [in] Native type `ULONG`.
/// @param returnLength [out,optional] Native type `PULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtQueryInformationToken` (0xAF0050).
/// @note Ref SSN 0x21 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQueryInformationToken (0xAF0050).
/// @note Win32 callers: `advapi32!AuditComputeEffectivePolicyByToken`, `advapi32!ComputeAccessTokenFromCodeAuthzLevel`, `authz!AuthzInitializeContextFromToken`, `kernelbase!CreateProcessInternalW`, `kernelbase!GetPackageFamilyNameFromToken`, `kernelbase!GetTokenInformation`
using TFnNtQueryInformationToken = NtStatus(CBNT_NTAPI*)(
    NtHandle tokenHandle,
    TokenInformationClass tokenInformationClass,
    void* tokenInformation,
    std::uint32_t tokenInformationLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQueryInformationToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQueryInformationToken, NativeError> ResolveNtQueryInformationToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQueryInformationToken>(s_cache, ModuleNames::NtDll, "NtQueryInformationToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQueryInformationToken(
    NtHandle tokenHandle,
    TokenInformationClass tokenInformationClass,
    void* tokenInformation,
    std::uint32_t tokenInformationLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQueryInformationToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, tokenInformationClass, tokenInformation, tokenInformationLength, returnLength);
}

/// @brief Native NT system call `NtQuerySecurityAttributesToken` (Build 10.0.26340.10032 ref SSN 0x168, stack args = 2).
/// @param tokenHandle [in] Native type `HANDLE`.
/// @param attributes [in,optional] Native type `PUNICODE_STRING`.
/// @param numberOfAttributes [in] Native type `ULONG`.
/// @param buffer [out,optional] Native type `PVOID`.
/// @param length [in] Native type `ULONG`.
/// @param returnLength [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_INVALID_PARAMETER, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQuerySecurityAttributesToken` (0x960360).
/// @note Ref SSN 0x168 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQuerySecurityAttributesToken (0x960360).
/// @note Win32 callers: `authz!AuthzInitializeContextFromToken`
using TFnNtQuerySecurityAttributesToken = NtStatus(CBNT_NTAPI*)(
    NtHandle tokenHandle,
    UnicodeString* attributes,
    std::uint32_t numberOfAttributes,
    void* buffer,
    std::uint32_t length,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtQuerySecurityAttributesToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQuerySecurityAttributesToken, NativeError> ResolveNtQuerySecurityAttributesToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQuerySecurityAttributesToken>(s_cache, ModuleNames::NtDll, "NtQuerySecurityAttributesToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQuerySecurityAttributesToken(
    NtHandle tokenHandle,
    UnicodeString* attributes,
    std::uint32_t numberOfAttributes,
    void* buffer,
    std::uint32_t length,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtQuerySecurityAttributesToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, attributes, numberOfAttributes, buffer, length, returnLength);
}

/// @brief Native NT system call `NtQuerySecurityObject` (Build 10.0.26340.10032 ref SSN 0x169, stack args = 1).
/// @param handle [in] Native type `HANDLE`.
/// @param securityInformation [in] Native type `ULONG`.
/// @param securityDescriptor [out,optional] Native type `PSECURITY_DESCRIPTOR`.
/// @param length [in] Native type `ULONG`.
/// @param lengthNeeded [out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQuerySecurityObject` (0x89D280).
/// @note Ref SSN 0x169 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, PreviousMode checked.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 5/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtQuerySecurityObject (0x89D280).
/// @note Win32 callers: `kernelbase!GetFileSecurityW`, `kernelbase!GetKernelObjectSecurity`, `user32!GetUserObjectSecurity`
using TFnNtQuerySecurityObject = NtStatus(CBNT_NTAPI*)(
    NtHandle handle,
    std::uint32_t securityInformation,
    void* securityDescriptor,
    std::uint32_t length,
    std::uint32_t* lengthNeeded);
/// @brief Dynamically resolves `NtQuerySecurityObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQuerySecurityObject, NativeError> ResolveNtQuerySecurityObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQuerySecurityObject>(s_cache, ModuleNames::NtDll, "NtQuerySecurityObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQuerySecurityObject(
    NtHandle handle,
    std::uint32_t securityInformation,
    void* securityDescriptor,
    std::uint32_t length,
    std::uint32_t* lengthNeeded) noexcept
{
    const auto fn = ResolveNtQuerySecurityObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, securityInformation, securityDescriptor, length, lengthNeeded);
}

/// @brief Queries a Code Integrity / secure policy setting value and outputs its SECURE_SETTING_VALUE_TYPE.
/// @param policy [in] Native type `PCUNICODE_STRING`.
/// @param keyName [in] Native type `PCUNICODE_STRING`.
/// @param valueName [in] Native type `PCUNICODE_STRING`.
/// @param valueType [out] Native type `PSECURE_SETTING_VALUE_TYPE`.
/// @param value [out,optional] Native type `PVOID`.
/// @param valueSize [in,out] Native type `PULONG`.
/// @return `NtStatus` (observed kernel codes: STATUS_BUFFER_TOO_SMALL, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_NOT_SUPPORTED, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtQuerySecurityPolicy` (0x960AF0).
/// @note Ref SSN 0x16A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `manual_kernel_audit`: ntoskrnl!NtQuerySecurityPolicy (RVA 0x960AF0) line 36 calls `ProbeForWrite(a4, 4u, 4u)` and line 79 writes `*(_DWORD*)a4 = ...`.
using TFnNtQuerySecurityPolicy = NtStatus(CBNT_NTAPI*)(
    const UnicodeString* policy,
    const UnicodeString* keyName,
    const UnicodeString* valueName,
    SecureSettingValueType* valueType,
    void* value,
    std::uint32_t* valueSize);
/// @brief Dynamically resolves `NtQuerySecurityPolicy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtQuerySecurityPolicy, NativeError> ResolveNtQuerySecurityPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtQuerySecurityPolicy>(s_cache, ModuleNames::NtDll, "NtQuerySecurityPolicy");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtQuerySecurityPolicy(
    const UnicodeString* policy,
    const UnicodeString* keyName,
    const UnicodeString* valueName,
    SecureSettingValueType* valueType,
    void* value,
    std::uint32_t* valueSize) noexcept
{
    const auto fn = ResolveNtQuerySecurityPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(policy, keyName, valueName, valueType, value, valueSize);
}

/// @brief Native NT system call `NtRevertContainerImpersonation` (Build 10.0.26340.10032 ref SSN 0x18C, stack args = 0).
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtRevertContainerImpersonation` (0x456620).
/// @note Ref SSN 0x18C (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=0B, 0/0 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtRevertContainerImpersonation (0x456620).
using TFnNtRevertContainerImpersonation = NtStatus(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtRevertContainerImpersonation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRevertContainerImpersonation, NativeError> ResolveNtRevertContainerImpersonation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRevertContainerImpersonation>(s_cache, ModuleNames::NtDll, "NtRevertContainerImpersonation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtRevertContainerImpersonation() noexcept
{
    const auto fn = ResolveNtRevertContainerImpersonation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Native NT system call `NtSetCachedSigningLevel` (Build 10.0.26340.10032 ref SSN 0x199, stack args = 1).
/// @param flags [in] Native type `ULONG`.
/// @param flags2 [in] Native type `ULONG`.
/// @param sourceFiles [in] Native type `PHANDLE`.
/// @param sourceFileCount [in] Native type `ULONG`.
/// @param targetFile [in] Native type `HANDLE`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSetCachedSigningLevel` (0x960DD0).
/// @note Ref SSN 0x199 (Build 10.0.26340.10032, direct x64 syscall stub), `sa=1`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=1, SysWOW64 ret=20B, 0/5 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetCachedSigningLevel (0x960DD0).
/// @note Win32 callers: `kernelbase!SetCachedSigningLevel`
using TFnNtSetCachedSigningLevel = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    std::uint32_t flags2,
    NtHandle* sourceFiles,
    std::uint32_t sourceFileCount,
    NtHandle targetFile);
/// @brief Dynamically resolves `NtSetCachedSigningLevel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetCachedSigningLevel, NativeError> ResolveNtSetCachedSigningLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetCachedSigningLevel>(s_cache, ModuleNames::NtDll, "NtSetCachedSigningLevel");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetCachedSigningLevel(
    std::uint32_t flags,
    std::uint32_t flags2,
    NtHandle* sourceFiles,
    std::uint32_t sourceFileCount,
    NtHandle targetFile) noexcept
{
    const auto fn = ResolveNtSetCachedSigningLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, flags2, sourceFiles, sourceFileCount, targetFile);
}

/// @brief Native NT system call `NtSetCachedSigningLevel2` (Build 10.0.26340.10032 ref SSN 0x19A, stack args = 2).
/// @param flags [in] Native type `ULONG`.
/// @param inputSigningLevel [in] Native type `UCHAR`.
/// @param sourceFiles [in] Native type `PHANDLE`.
/// @param sourceFileCount [in] Native type `ULONG`.
/// @param targetFile [in,optional] Native type `HANDLE`.
/// @param levelInformation [in,optional] Native type `PVOID`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_INSUFFICIENT_RESOURCES, STATUS_INVALID_PARAMETER, STATUS_INVALID_PARAMETER_1, STATUS_INVALID_PARAMETER_2, STATUS_INVALID_PARAMETER_4).
/// @note Kernel stub: `ntoskrnl.exe!NtSetCachedSigningLevel2` (0x960E00).
/// @note Ref SSN 0x19A (Build 10.0.26340.10032, direct x64 syscall stub), `sa=2`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=2, SysWOW64 ret=24B, 6/6 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetCachedSigningLevel2 (0x960E00).
using TFnNtSetCachedSigningLevel2 = NtStatus(CBNT_NTAPI*)(
    std::uint32_t flags,
    std::uint8_t inputSigningLevel,
    NtHandle* sourceFiles,
    std::uint32_t sourceFileCount,
    NtHandle targetFile,
    void* levelInformation);
/// @brief Dynamically resolves `NtSetCachedSigningLevel2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetCachedSigningLevel2, NativeError> ResolveNtSetCachedSigningLevel2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetCachedSigningLevel2>(s_cache, ModuleNames::NtDll, "NtSetCachedSigningLevel2");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetCachedSigningLevel2(
    std::uint32_t flags,
    std::uint8_t inputSigningLevel,
    NtHandle* sourceFiles,
    std::uint32_t sourceFileCount,
    NtHandle targetFile,
    void* levelInformation) noexcept
{
    const auto fn = ResolveNtSetCachedSigningLevel2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, inputSigningLevel, sourceFiles, sourceFileCount, targetFile, levelInformation);
}

/// @brief Native NT system call `NtSetInformationToken` (Build 10.0.26340.10032 ref SSN 0x1AE, stack args = 0).
/// @param tokenHandle [in] Native type `HANDLE`.
/// @param tokenInformationClass [in] Native type `TOKEN_INFORMATION_CLASS`.
/// @param tokenInformation [in] Native type `PVOID`.
/// @param tokenInformationLength [in] Native type `ULONG`.
/// @return `NtStatus`
/// @note Kernel stub: `ntoskrnl.exe!NtSetInformationToken` (0xAF3A10).
/// @note Ref SSN 0x1AE (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, direct/fast dispatch.
/// @note Provenance `kernel_binary_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=16B, 4/4 params semantically typed from ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetInformationToken (0xAF3A10).
/// @note Win32 callers: `kernelbase!SetTokenInformation`
using TFnNtSetInformationToken = NtStatus(CBNT_NTAPI*)(
    NtHandle tokenHandle,
    TokenInformationClass tokenInformationClass,
    void* tokenInformation,
    std::uint32_t tokenInformationLength);
/// @brief Dynamically resolves `NtSetInformationToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetInformationToken, NativeError> ResolveNtSetInformationToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetInformationToken>(s_cache, ModuleNames::NtDll, "NtSetInformationToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetInformationToken(
    NtHandle tokenHandle,
    TokenInformationClass tokenInformationClass,
    void* tokenInformation,
    std::uint32_t tokenInformationLength) noexcept
{
    const auto fn = ResolveNtSetInformationToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, tokenInformationClass, tokenInformation, tokenInformationLength);
}

/// @brief Native NT system call `NtSetSecurityObject` (Build 10.0.26340.10032 ref SSN 0x1BA, stack args = 0).
/// @param handle [in] Native type `HANDLE`.
/// @param securityInformation [in] Native type `ULONG`.
/// @param securityDescriptor [in,optional] Native type `PSECURITY_DESCRIPTOR`.
/// @return `NtStatus` (observed kernel codes: STATUS_ACCESS_DENIED, STATUS_ACCESS_VIOLATION, STATUS_INVALID_SECURITY_DESCR, STATUS_OBJECT_NAME_NOT_FOUND, STATUS_SUCCESS).
/// @note Kernel stub: `ntoskrnl.exe!NtSetSecurityObject` (0xADEE40).
/// @note Ref SSN 0x1BA (Build 10.0.26340.10032, direct x64 syscall stub), `sa=0`, PreviousMode checked.
/// @note Provenance `kernel_wow64_inferred`: Clean-room reconstruction: KiArgumentTable sa=0, SysWOW64 ret=12B, 3/3 params semantically typed from wow64.pdb+ntkrnlmp.pdb/TPI. Handler: ntoskrnl!NtSetSecurityObject (0xADEE40).
/// @note Win32 callers: `kernelbase!RegSetKeySecurity`, `kernelbase!SetFileSecurityW`, `kernelbase!SetKernelObjectSecurity`, `user32!SetUserObjectSecurity`
using TFnNtSetSecurityObject = NtStatus(CBNT_NTAPI*)(
    NtHandle handle,
    std::uint32_t securityInformation,
    void* securityDescriptor);
/// @brief Dynamically resolves `NtSetSecurityObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtSetSecurityObject, NativeError> ResolveNtSetSecurityObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtSetSecurityObject>(s_cache, ModuleNames::NtDll, "NtSetSecurityObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeNtSetSecurityObject(
    NtHandle handle,
    std::uint32_t securityInformation,
    void* securityDescriptor) noexcept
{
    const auto fn = ResolveNtSetSecurityObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, securityInformation, securityDescriptor);
}

} // namespace CbNt::Native
