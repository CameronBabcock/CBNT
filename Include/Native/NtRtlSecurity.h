#pragma once

/// @file NtRtlSecurity.h
/// @brief ntdll Rtl* SID, ACL, ACE, security descriptor, privilege, AppContainer, and crypto exports.
/// @note Contains 109 verified ntdll.dll PE exports for Windows 11 Build 10.0.26340.10032 (x64).

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"

namespace CbNt::Native
{
/// @brief Exported ntdll routine `RtlAcquirePrivilege` (manual-audited, ordinal 713, RVA 0xE6210).
/// @param privilegeArray [in] Source type `PULONG`.
/// @param privilegeCount [in,optional] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @param stateOut [out] Source type `PVOID*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAdjustPrivilegesToken`, `NtAlertThreadByThreadIdEx`, `NtClose`, `NtContinueEx`, `NtOpenProcessTokenEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`
/// @note Win32 callers: `kernel32!SetInformationJobObject`, `kernelbase!CreateDirectoryExW`, `kernelbase!CreateSymbolicLinkW`, `kernelbase!SetLocalTime`, `kernelbase!SetProcessWorkingSetSizeEx`, `kernelbase!SetSystemTime`
using TFnRtlAcquirePrivilege = NtStatus(CBNT_NTAPI*)(
    std::uint32_t* privilegeArray,
    std::uint32_t privilegeCount,
    std::uint32_t flags,
    void** stateOut);
/// @brief Dynamically resolves `RtlAcquirePrivilege` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAcquirePrivilege, NativeError> ResolveRtlAcquirePrivilege() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAcquirePrivilege>(s_cache, ModuleNames::NtDll, "RtlAcquirePrivilege");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAcquirePrivilege(
    std::uint32_t* privilegeArray,
    std::uint32_t privilegeCount,
    std::uint32_t flags,
    void** stateOut) noexcept
{
    const auto fn = ResolveRtlAcquirePrivilege();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(privilegeArray, privilegeCount, flags, stateOut);
}

/// @brief Exported ntdll routine `RtlAddAccessAllowedAce` (clean-room binary inference, ordinal 722, RVA 0x2B450).
/// @param acl [in] Source type `PACL`.
/// @param aceRevision [in] Source type `ULONG`.
/// @param accessMask [in] Source type `ULONG`.
/// @param sid [in] Source type `PSID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AddAccessAllowedAce`
using TFnRtlAddAccessAllowedAce = NtStatus(CBNT_NTAPI*)(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t accessMask,
    void* sid);
/// @brief Dynamically resolves `RtlAddAccessAllowedAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddAccessAllowedAce, NativeError> ResolveRtlAddAccessAllowedAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddAccessAllowedAce>(s_cache, ModuleNames::NtDll, "RtlAddAccessAllowedAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddAccessAllowedAce(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t accessMask,
    void* sid) noexcept
{
    const auto fn = ResolveRtlAddAccessAllowedAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, aceRevision, accessMask, sid);
}

/// @brief Exported ntdll routine `RtlAddAccessAllowedAceEx` (clean-room binary inference, ordinal 723, RVA 0xDAB20).
/// @param acl [in] Source type `PACL`.
/// @param aceRevision [in] Source type `ULONG`.
/// @param aceFlags [in] Source type `ULONG`.
/// @param accessMask [in] Source type `ULONG`.
/// @param sid [in] Source type `PSID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AddAccessAllowedAceEx`
using TFnRtlAddAccessAllowedAceEx = NtStatus(CBNT_NTAPI*)(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    void* sid);
/// @brief Dynamically resolves `RtlAddAccessAllowedAceEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddAccessAllowedAceEx, NativeError> ResolveRtlAddAccessAllowedAceEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddAccessAllowedAceEx>(s_cache, ModuleNames::NtDll, "RtlAddAccessAllowedAceEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddAccessAllowedAceEx(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    void* sid) noexcept
{
    const auto fn = ResolveRtlAddAccessAllowedAceEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, aceRevision, aceFlags, accessMask, sid);
}

/// @brief Exported ntdll routine `RtlAddAccessAllowedObjectAce` (clean-room binary inference, ordinal 724, RVA 0x140010).
/// @param acl [in] Source type `PACL`.
/// @param aceRevision [in] Source type `ULONG`.
/// @param aceFlags [in] Source type `ULONG`.
/// @param accessMask [in] Source type `ULONG`.
/// @param objectTypeGuid [in] Source type `GUID*`.
/// @param inheritedObjectTypeGuid [in] Source type `GUID*`.
/// @param sid [in] Source type `PSID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AddAccessAllowedObjectAce`
using TFnRtlAddAccessAllowedObjectAce = void(CBNT_NTAPI*)(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    GUID* objectTypeGuid,
    GUID* inheritedObjectTypeGuid,
    void* sid);
/// @brief Dynamically resolves `RtlAddAccessAllowedObjectAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddAccessAllowedObjectAce, NativeError> ResolveRtlAddAccessAllowedObjectAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddAccessAllowedObjectAce>(s_cache, ModuleNames::NtDll, "RtlAddAccessAllowedObjectAce");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlAddAccessAllowedObjectAce(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    GUID* objectTypeGuid,
    GUID* inheritedObjectTypeGuid,
    void* sid) noexcept
{
    const auto fn = ResolveRtlAddAccessAllowedObjectAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(acl, aceRevision, aceFlags, accessMask, objectTypeGuid, inheritedObjectTypeGuid, sid);
    return {};
}

/// @brief Exported ntdll routine `RtlAddAccessDeniedAce` (clean-room binary inference, ordinal 725, RVA 0x10C230).
/// @param acl [in] Source type `PACL`.
/// @param aceRevision [in] Source type `ULONG`.
/// @param accessMask [in] Source type `ULONG`.
/// @param sid [in] Source type `PSID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AddAccessDeniedAce`
using TFnRtlAddAccessDeniedAce = void(CBNT_NTAPI*)(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t accessMask,
    void* sid);
/// @brief Dynamically resolves `RtlAddAccessDeniedAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddAccessDeniedAce, NativeError> ResolveRtlAddAccessDeniedAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddAccessDeniedAce>(s_cache, ModuleNames::NtDll, "RtlAddAccessDeniedAce");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlAddAccessDeniedAce(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t accessMask,
    void* sid) noexcept
{
    const auto fn = ResolveRtlAddAccessDeniedAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(acl, aceRevision, accessMask, sid);
    return {};
}

/// @brief Exported ntdll routine `RtlAddAccessDeniedAceEx` (clean-room binary inference, ordinal 726, RVA 0x104090).
/// @param acl [in] Source type `PACL`.
/// @param aceRevision [in] Source type `ULONG`.
/// @param aceFlags [in] Source type `ULONG`.
/// @param accessMask [in] Source type `ULONG`.
/// @param sid [in] Source type `PSID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AddAccessDeniedAceEx`
using TFnRtlAddAccessDeniedAceEx = void(CBNT_NTAPI*)(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    void* sid);
/// @brief Dynamically resolves `RtlAddAccessDeniedAceEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddAccessDeniedAceEx, NativeError> ResolveRtlAddAccessDeniedAceEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddAccessDeniedAceEx>(s_cache, ModuleNames::NtDll, "RtlAddAccessDeniedAceEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlAddAccessDeniedAceEx(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    void* sid) noexcept
{
    const auto fn = ResolveRtlAddAccessDeniedAceEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(acl, aceRevision, aceFlags, accessMask, sid);
    return {};
}

/// @brief Exported ntdll routine `RtlAddAccessDeniedObjectAce` (clean-room binary inference, ordinal 727, RVA 0x140070).
/// @param acl [in] Source type `PACL`.
/// @param aceRevision [in] Source type `ULONG`.
/// @param aceFlags [in] Source type `ULONG`.
/// @param accessMask [in] Source type `ULONG`.
/// @param objectTypeGuid [in] Source type `GUID*`.
/// @param inheritedObjectTypeGuid [in] Source type `GUID*`.
/// @param sid [in] Source type `PSID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AddAccessDeniedObjectAce`
using TFnRtlAddAccessDeniedObjectAce = void(CBNT_NTAPI*)(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    GUID* objectTypeGuid,
    GUID* inheritedObjectTypeGuid,
    void* sid);
/// @brief Dynamically resolves `RtlAddAccessDeniedObjectAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddAccessDeniedObjectAce, NativeError> ResolveRtlAddAccessDeniedObjectAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddAccessDeniedObjectAce>(s_cache, ModuleNames::NtDll, "RtlAddAccessDeniedObjectAce");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlAddAccessDeniedObjectAce(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    GUID* objectTypeGuid,
    GUID* inheritedObjectTypeGuid,
    void* sid) noexcept
{
    const auto fn = ResolveRtlAddAccessDeniedObjectAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(acl, aceRevision, aceFlags, accessMask, objectTypeGuid, inheritedObjectTypeGuid, sid);
    return {};
}

/// @brief Exported ntdll routine `RtlAddAccessFilterAce` (clean-room binary inference, ordinal 728, RVA 0x1400D0).
/// @param acl [in] Source type `PACL`.
/// @param acl2 [in] Source type `PACL`.
/// @param flags [in] Source type `ULONG`.
/// @param sid [in] Source type `PSID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param flags2 [in] Source type `ULONG`.
/// @param source [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=32B, callconv=NTAPI).
using TFnRtlAddAccessFilterAce = NtStatus(CBNT_NTAPI*)(
    void* acl,
    void* acl2,
    std::uint32_t flags,
    void* sid,
    ULongPtr parameter,
    std::uint32_t flags2,
    const void* source,
    SizeT length);
/// @brief Dynamically resolves `RtlAddAccessFilterAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddAccessFilterAce, NativeError> ResolveRtlAddAccessFilterAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddAccessFilterAce>(s_cache, ModuleNames::NtDll, "RtlAddAccessFilterAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddAccessFilterAce(
    void* acl,
    void* acl2,
    std::uint32_t flags,
    void* sid,
    ULongPtr parameter,
    std::uint32_t flags2,
    const void* source,
    SizeT length) noexcept
{
    const auto fn = ResolveRtlAddAccessFilterAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, acl2, flags, sid, parameter, flags2, source, length);
}

/// @brief Exported ntdll routine `RtlAddAce` (clean-room binary inference, ordinal 729, RVA 0x2AD00).
/// @param acl [in] Source type `PACL`.
/// @param aceRevision [in] Source type `ULONG`.
/// @param startingAceIndex [in,optional] Source type `ULONG`.
/// @param aceList [in] Source type `PVOID`.
/// @param aceListLength [in,optional] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Win32 callers: `advapi32!AddConditionalAce`, `kernelbase!AddAce`
using TFnRtlAddAce = NtStatus(CBNT_NTAPI*)(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t startingAceIndex,
    void* aceList,
    std::uint32_t aceListLength);
/// @brief Dynamically resolves `RtlAddAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddAce, NativeError> ResolveRtlAddAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddAce>(s_cache, ModuleNames::NtDll, "RtlAddAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddAce(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t startingAceIndex,
    void* aceList,
    std::uint32_t aceListLength) noexcept
{
    const auto fn = ResolveRtlAddAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, aceRevision, startingAceIndex, aceList, aceListLength);
}

/// @brief Exported ntdll routine `RtlAddAuditAccessAce` (clean-room binary inference, ordinal 733, RVA 0x1402D0).
/// @param acl [in] Source type `PACL`.
/// @param aceRevision [in] Source type `ULONG`.
/// @param accessMask [in] Source type `ULONG`.
/// @param sid [in] Source type `PSID`.
/// @param auditSuccess [in] Source type `BOOLEAN`.
/// @param auditFailure [in,optional] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AddAuditAccessAce`
using TFnRtlAddAuditAccessAce = NtStatus(CBNT_NTAPI*)(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t accessMask,
    void* sid,
    NtBoolean auditSuccess,
    NtBoolean auditFailure);
/// @brief Dynamically resolves `RtlAddAuditAccessAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddAuditAccessAce, NativeError> ResolveRtlAddAuditAccessAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddAuditAccessAce>(s_cache, ModuleNames::NtDll, "RtlAddAuditAccessAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddAuditAccessAce(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t accessMask,
    void* sid,
    NtBoolean auditSuccess,
    NtBoolean auditFailure) noexcept
{
    const auto fn = ResolveRtlAddAuditAccessAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, aceRevision, accessMask, sid, auditSuccess, auditFailure);
}

/// @brief Exported ntdll routine `RtlAddAuditAccessAceEx` (clean-room binary inference, ordinal 734, RVA 0x106010).
/// @param acl [in] Source type `PACL`.
/// @param aceRevision [in] Source type `ULONG`.
/// @param aceFlags [in] Source type `ULONG`.
/// @param accessMask [in] Source type `ULONG`.
/// @param sid [in] Source type `PSID`.
/// @param auditSuccess [in,optional] Source type `BOOLEAN`.
/// @param auditFailure [in,optional] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AddAuditAccessAceEx`
using TFnRtlAddAuditAccessAceEx = NtStatus(CBNT_NTAPI*)(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    void* sid,
    NtBoolean auditSuccess,
    NtBoolean auditFailure);
/// @brief Dynamically resolves `RtlAddAuditAccessAceEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddAuditAccessAceEx, NativeError> ResolveRtlAddAuditAccessAceEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddAuditAccessAceEx>(s_cache, ModuleNames::NtDll, "RtlAddAuditAccessAceEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddAuditAccessAceEx(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    void* sid,
    NtBoolean auditSuccess,
    NtBoolean auditFailure) noexcept
{
    const auto fn = ResolveRtlAddAuditAccessAceEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, aceRevision, aceFlags, accessMask, sid, auditSuccess, auditFailure);
}

/// @brief Exported ntdll routine `RtlAddAuditAccessObjectAce` (clean-room binary inference, ordinal 735, RVA 0x140310).
/// @param acl [in] Source type `PACL`.
/// @param aceRevision [in] Source type `ULONG`.
/// @param aceFlags [in] Source type `ULONG`.
/// @param accessMask [in] Source type `ULONG`.
/// @param objectTypeGuid [in] Source type `GUID*`.
/// @param inheritedObjectTypeGuid [in] Source type `GUID*`.
/// @param sid [in] Source type `PSID`.
/// @param auditSuccess [in,optional] Source type `BOOLEAN`.
/// @param auditFailure [in,optional] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=36B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AddAuditAccessObjectAce`
using TFnRtlAddAuditAccessObjectAce = NtStatus(CBNT_NTAPI*)(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    GUID* objectTypeGuid,
    GUID* inheritedObjectTypeGuid,
    void* sid,
    NtBoolean auditSuccess,
    NtBoolean auditFailure);
/// @brief Dynamically resolves `RtlAddAuditAccessObjectAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddAuditAccessObjectAce, NativeError> ResolveRtlAddAuditAccessObjectAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddAuditAccessObjectAce>(s_cache, ModuleNames::NtDll, "RtlAddAuditAccessObjectAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddAuditAccessObjectAce(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    GUID* objectTypeGuid,
    GUID* inheritedObjectTypeGuid,
    void* sid,
    NtBoolean auditSuccess,
    NtBoolean auditFailure) noexcept
{
    const auto fn = ResolveRtlAddAuditAccessObjectAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, aceRevision, aceFlags, accessMask, objectTypeGuid, inheritedObjectTypeGuid, sid, auditSuccess, auditFailure);
}

/// @brief Exported ntdll routine `RtlAddCompoundAce` (clean-room binary inference, ordinal 736, RVA 0x140380).
/// @param acl [in] Source type `PACL`.
/// @param acl2 [in] Source type `PACL`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param sid [in] Source type `PSID`.
/// @param sid2 [in] Source type `PSID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
using TFnRtlAddCompoundAce = NtStatus(CBNT_NTAPI*)(
    void* acl,
    void* acl2,
    ULongPtr parameter,
    ULongPtr parameter2,
    void* sid,
    void* sid2);
/// @brief Dynamically resolves `RtlAddCompoundAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddCompoundAce, NativeError> ResolveRtlAddCompoundAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddCompoundAce>(s_cache, ModuleNames::NtDll, "RtlAddCompoundAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddCompoundAce(
    void* acl,
    void* acl2,
    ULongPtr parameter,
    ULongPtr parameter2,
    void* sid,
    void* sid2) noexcept
{
    const auto fn = ResolveRtlAddCompoundAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, acl2, parameter, parameter2, sid, sid2);
}

/// @brief Exported ntdll routine `RtlAddMandatoryAccessAllowedAce` (clean-room binary inference, ordinal 740, RVA 0x140500).
/// @param acl [in] Source type `PACL`.
/// @param acl2 [in] Source type `PACL`.
/// @param flags [in] Source type `ULONG`.
/// @param sid [in] Source type `PSID`.
/// @param flags2 [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
using TFnRtlAddMandatoryAccessAllowedAce = NtStatus(CBNT_NTAPI*)(
    void* acl,
    void* acl2,
    std::uint32_t flags,
    void* sid,
    std::uint32_t flags2);
/// @brief Dynamically resolves `RtlAddMandatoryAccessAllowedAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddMandatoryAccessAllowedAce, NativeError> ResolveRtlAddMandatoryAccessAllowedAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddMandatoryAccessAllowedAce>(s_cache, ModuleNames::NtDll, "RtlAddMandatoryAccessAllowedAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddMandatoryAccessAllowedAce(
    void* acl,
    void* acl2,
    std::uint32_t flags,
    void* sid,
    std::uint32_t flags2) noexcept
{
    const auto fn = ResolveRtlAddMandatoryAccessAllowedAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, acl2, flags, sid, flags2);
}

/// @brief Exported ntdll routine `RtlAddMandatoryAce` (clean-room binary inference, ordinal 741, RVA 0xAB6D0).
/// @param acl [in,optional] Source type `PACL`.
/// @param aceRevision [in] Source type `ULONG`.
/// @param aceFlags [in] Source type `ULONG`.
/// @param labelSid [in] Source type `PSID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param mandatoryPolicy [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AddMandatoryAce`
using TFnRtlAddMandatoryAce = NtStatus(CBNT_NTAPI*)(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    void* labelSid,
    ULongPtr parameter,
    std::uint32_t mandatoryPolicy);
/// @brief Dynamically resolves `RtlAddMandatoryAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddMandatoryAce, NativeError> ResolveRtlAddMandatoryAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddMandatoryAce>(s_cache, ModuleNames::NtDll, "RtlAddMandatoryAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddMandatoryAce(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    void* labelSid,
    ULongPtr parameter,
    std::uint32_t mandatoryPolicy) noexcept
{
    const auto fn = ResolveRtlAddMandatoryAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, aceRevision, aceFlags, labelSid, parameter, mandatoryPolicy);
}

/// @brief Exported ntdll routine `RtlAddMandatoryAppAccessAllowedAce` (clean-room binary inference, ordinal 742, RVA 0x140640).
/// @param acl [in] Source type `PACL`.
/// @param acl2 [in] Source type `PACL`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param sid [in] Source type `PSID`.
/// @param sid2 [in] Source type `PSID`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
using TFnRtlAddMandatoryAppAccessAllowedAce = NtStatus(CBNT_NTAPI*)(
    void* acl,
    void* acl2,
    ULongPtr parameter,
    void* sid,
    void* sid2,
    ULongPtr parameter2);
/// @brief Dynamically resolves `RtlAddMandatoryAppAccessAllowedAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddMandatoryAppAccessAllowedAce, NativeError> ResolveRtlAddMandatoryAppAccessAllowedAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddMandatoryAppAccessAllowedAce>(s_cache, ModuleNames::NtDll, "RtlAddMandatoryAppAccessAllowedAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddMandatoryAppAccessAllowedAce(
    void* acl,
    void* acl2,
    ULongPtr parameter,
    void* sid,
    void* sid2,
    ULongPtr parameter2) noexcept
{
    const auto fn = ResolveRtlAddMandatoryAppAccessAllowedAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, acl2, parameter, sid, sid2, parameter2);
}

/// @brief Exported ntdll routine `RtlAddProcessTrustLabelAce` (clean-room binary inference, ordinal 743, RVA 0x1039D0).
/// @param acl [in] Source type `PACL`.
/// @param acl2 [in] Source type `PACL`.
/// @param destinationSid [out] Source type `PSID`.
/// @param sid [in] Source type `PSID`.
/// @param destinationSid2 [out] Source type `PSID`.
/// @param destinationSid3 [out] Source type `PSID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
using TFnRtlAddProcessTrustLabelAce = NtStatus(CBNT_NTAPI*)(
    void* acl,
    void* acl2,
    void* destinationSid,
    void* sid,
    void* destinationSid2,
    void* destinationSid3);
/// @brief Dynamically resolves `RtlAddProcessTrustLabelAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddProcessTrustLabelAce, NativeError> ResolveRtlAddProcessTrustLabelAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddProcessTrustLabelAce>(s_cache, ModuleNames::NtDll, "RtlAddProcessTrustLabelAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddProcessTrustLabelAce(
    void* acl,
    void* acl2,
    void* destinationSid,
    void* sid,
    void* destinationSid2,
    void* destinationSid3) noexcept
{
    const auto fn = ResolveRtlAddProcessTrustLabelAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, acl2, destinationSid, sid, destinationSid2, destinationSid3);
}

/// @brief Exported ntdll routine `RtlAddResourceAttributeAce` (clean-room binary inference, ordinal 746, RVA 0x1407C0).
/// @param acl [in,optional] Source type `PACL`.
/// @param aceRevision [in] Source type `ULONG`.
/// @param aceFlags [in] Source type `ULONG`.
/// @param accessMask [in] Source type `ULONG`.
/// @param sid [in] Source type `PSID`.
/// @param attributeInfo [in] Source type `const void*`.
/// @param returnLength [out,optional] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AddResourceAttributeAce`
using TFnRtlAddResourceAttributeAce = NtStatus(CBNT_NTAPI*)(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    void* sid,
    const void* attributeInfo,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `RtlAddResourceAttributeAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddResourceAttributeAce, NativeError> ResolveRtlAddResourceAttributeAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddResourceAttributeAce>(s_cache, ModuleNames::NtDll, "RtlAddResourceAttributeAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddResourceAttributeAce(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    void* sid,
    const void* attributeInfo,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveRtlAddResourceAttributeAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, aceRevision, aceFlags, accessMask, sid, attributeInfo, returnLength);
}

/// @brief Exported ntdll routine `RtlAddScopedPolicyIDAce` (clean-room binary inference, ordinal 748, RVA 0x140B50).
/// @param acl [in,optional] Source type `PACL`.
/// @param aceRevision [in] Source type `ULONG`.
/// @param aceFlags [in] Source type `ULONG`.
/// @param accessMask [in] Source type `ULONG`.
/// @param sid [in] Source type `PSID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!AddScopedPolicyIDAce`
using TFnRtlAddScopedPolicyIDAce = NtStatus(CBNT_NTAPI*)(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    void* sid);
/// @brief Dynamically resolves `RtlAddScopedPolicyIDAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAddScopedPolicyIDAce, NativeError> ResolveRtlAddScopedPolicyIDAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAddScopedPolicyIDAce>(s_cache, ModuleNames::NtDll, "RtlAddScopedPolicyIDAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAddScopedPolicyIDAce(
    void* acl,
    std::uint32_t aceRevision,
    std::uint32_t aceFlags,
    std::uint32_t accessMask,
    void* sid) noexcept
{
    const auto fn = ResolveRtlAddScopedPolicyIDAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, aceRevision, aceFlags, accessMask, sid);
}

/// @brief Exported ntdll routine `RtlAdjustPrivilege` (clean-room binary inference, ordinal 752, RVA 0xF01B0).
/// @param privilegeContext [in] Source type `ULONG_PTR`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAdjustPrivilegesToken`, `NtClose`, `NtOpenProcessToken`, `NtOpenThreadToken`
/// @note Win32 callers: `kernelbase!EnumDeviceDrivers`, `wtsapi32!WTSShutdownSystem`
using TFnRtlAdjustPrivilege = NtStatus(CBNT_NTAPI*)(
    ULongPtr privilegeContext,
    ULongPtr enabled,
    ULongPtr parameter,
    void* outputPointer);
/// @brief Dynamically resolves `RtlAdjustPrivilege` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAdjustPrivilege, NativeError> ResolveRtlAdjustPrivilege() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAdjustPrivilege>(s_cache, ModuleNames::NtDll, "RtlAdjustPrivilege");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAdjustPrivilege(
    ULongPtr privilegeContext,
    ULongPtr enabled,
    ULongPtr parameter,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlAdjustPrivilege();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(privilegeContext, enabled, parameter, outputPointer);
}

/// @brief Exported ntdll routine `RtlAllocateAndInitializeSid` (manual-audited, ordinal 754, RVA 0xE0F40).
/// @param identifierAuthority [in] Source type `PSID_IDENTIFIER_AUTHORITY`.
/// @param subAuthorityCount [in] Source type `UCHAR`.
/// @param subAuthority0 [in] Source type `ULONG`.
/// @param subAuthority1 [in] Source type `ULONG`.
/// @param subAuthority2 [in] Source type `ULONG`.
/// @param subAuthority3 [in] Source type `ULONG`.
/// @param subAuthority4 [in] Source type `ULONG`.
/// @param subAuthority5 [in] Source type `ULONG`.
/// @param subAuthority6 [in] Source type `ULONG`.
/// @param subAuthority7 [in] Source type `ULONG`.
/// @param sid [out] Source type `PSID*`.
/// @return `NtStatus`.
/// @note Allocates a revision-one SID and copies the identifier authority and up to 8 subauthorities from the eight fixed argument slots. The output pointer receives the new SID only on success. Both x86 images have a 44-byte argument area.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
/// @note Win32 callers: `kernelbase!AllocateAndInitializeSid`
using TFnRtlAllocateAndInitializeSid = NtStatus(CBNT_NTAPI*)(
    SID_IDENTIFIER_AUTHORITY* identifierAuthority,
    std::uint8_t subAuthorityCount,
    std::uint32_t subAuthority0,
    std::uint32_t subAuthority1,
    std::uint32_t subAuthority2,
    std::uint32_t subAuthority3,
    std::uint32_t subAuthority4,
    std::uint32_t subAuthority5,
    std::uint32_t subAuthority6,
    std::uint32_t subAuthority7,
    PSID* sid);
/// @brief Dynamically resolves `RtlAllocateAndInitializeSid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAllocateAndInitializeSid, NativeError> ResolveRtlAllocateAndInitializeSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAllocateAndInitializeSid>(s_cache, ModuleNames::NtDll, "RtlAllocateAndInitializeSid");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAllocateAndInitializeSid(
    SID_IDENTIFIER_AUTHORITY* identifierAuthority,
    std::uint8_t subAuthorityCount,
    std::uint32_t subAuthority0,
    std::uint32_t subAuthority1,
    std::uint32_t subAuthority2,
    std::uint32_t subAuthority3,
    std::uint32_t subAuthority4,
    std::uint32_t subAuthority5,
    std::uint32_t subAuthority6,
    std::uint32_t subAuthority7,
    PSID* sid) noexcept
{
    const auto fn = ResolveRtlAllocateAndInitializeSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(identifierAuthority, subAuthorityCount, subAuthority0, subAuthority1, subAuthority2, subAuthority3, subAuthority4, subAuthority5, subAuthority6, subAuthority7, sid);
}

/// @brief Exported ntdll routine `RtlAllocateAndInitializeSidEx` (manual-audited, ordinal 755, RVA 0x13E1D0).
/// @param identifierAuthority [in] Source type `PSID_IDENTIFIER_AUTHORITY`.
/// @param subAuthorityCount [in] Source type `UCHAR`.
/// @param subAuthorities [in] Source type `PULONG`.
/// @param sid [out] Source type `PSID*`.
/// @return `NtStatus`.
/// @note Allocates a revision-one SID and copies the identifier authority and up to 15 subauthorities from the supplied array. The output pointer receives the new SID only on success. Both x86 images have a 16-byte argument area.
using TFnRtlAllocateAndInitializeSidEx = NtStatus(CBNT_NTAPI*)(
    SID_IDENTIFIER_AUTHORITY* identifierAuthority,
    std::uint8_t subAuthorityCount,
    std::uint32_t* subAuthorities,
    PSID* sid);
/// @brief Dynamically resolves `RtlAllocateAndInitializeSidEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlAllocateAndInitializeSidEx, NativeError> ResolveRtlAllocateAndInitializeSidEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlAllocateAndInitializeSidEx>(s_cache, ModuleNames::NtDll, "RtlAllocateAndInitializeSidEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlAllocateAndInitializeSidEx(
    SID_IDENTIFIER_AUTHORITY* identifierAuthority,
    std::uint8_t subAuthorityCount,
    std::uint32_t* subAuthorities,
    PSID* sid) noexcept
{
    const auto fn = ResolveRtlAllocateAndInitializeSidEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(identifierAuthority, subAuthorityCount, subAuthorities, sid);
}

/// @brief Exported ntdll routine `RtlCapabilityCheck` (clean-room binary inference, ordinal 788, RVA 0x8A7E0).
/// @param handle [in] Source type `HANDLE`.
/// @param valueName [in] Source type `PUNICODE_STRING`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAccessCheck`, `NtClose`, `NtDuplicateToken`, `NtOpenKey`, `NtOpenProcessTokenEx`, `NtOpenThreadTokenEx`, `NtQueryInformationToken`, `NtQueryLicenseValue`
using TFnRtlCapabilityCheck = NtStatus(CBNT_NTAPI*)(NtHandle handle, UnicodeString* valueName, void* outputPointer);
/// @brief Dynamically resolves `RtlCapabilityCheck` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCapabilityCheck, NativeError> ResolveRtlCapabilityCheck() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCapabilityCheck>(s_cache, ModuleNames::NtDll, "RtlCapabilityCheck");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCapabilityCheck(NtHandle handle, UnicodeString* valueName, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCapabilityCheck();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, valueName, outputPointer);
}

/// @brief Exported ntdll routine `RtlCapabilityCheckForSingleSessionSku` (clean-room binary inference, ordinal 789, RVA 0x10B730).
/// @param handle [in] Source type `HANDLE`.
/// @param inputWord [in] Source type `const USHORT*`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAccessCheck`, `NtClose`, `NtOpenKey`, `NtOpenProcessTokenEx`, `NtOpenThreadTokenEx`, `NtQueryPerformanceCounter`, `NtQueryValueKey`
using TFnRtlCapabilityCheckForSingleSessionSku = NtStatus(CBNT_NTAPI*)(NtHandle handle, const std::uint16_t* inputWord, void* outputPointer);
/// @brief Dynamically resolves `RtlCapabilityCheckForSingleSessionSku` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCapabilityCheckForSingleSessionSku, NativeError> ResolveRtlCapabilityCheckForSingleSessionSku() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCapabilityCheckForSingleSessionSku>(s_cache, ModuleNames::NtDll, "RtlCapabilityCheckForSingleSessionSku");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCapabilityCheckForSingleSessionSku(NtHandle handle, const std::uint16_t* inputWord, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCapabilityCheckForSingleSessionSku();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle, inputWord, outputPointer);
}

/// @brief Exported ntdll routine `RtlCheckSandboxedToken` (clean-room binary inference, ordinal 798, RVA 0x1054F0).
/// @param tokenHandle [in,optional] Source type `HANDLE`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationToken`
using TFnRtlCheckSandboxedToken = NtStatus(CBNT_NTAPI*)(NtHandle tokenHandle, void* outputPointer);
/// @brief Dynamically resolves `RtlCheckSandboxedToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCheckSandboxedToken, NativeError> ResolveRtlCheckSandboxedToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCheckSandboxedToken>(s_cache, ModuleNames::NtDll, "RtlCheckSandboxedToken");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCheckSandboxedToken(NtHandle tokenHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCheckSandboxedToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, outputPointer);
}

/// @brief Exported ntdll routine `RtlCheckTokenCapability` (clean-room binary inference, ordinal 800, RVA 0x8C630).
/// @param tokenHandle [in,optional] Source type `HANDLE`.
/// @param capabilitySidToCheck [in] Source type `PSID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAccessCheck`, `NtClose`, `NtDuplicateToken`, `NtOpenProcessTokenEx`, `NtOpenThreadTokenEx`, `NtQueryInformationToken`
/// @note Win32 callers: `kernelbase!CheckTokenCapability`, `kernelbase!CreateFileMappingFromApp`, `kernelbase!MapViewOfFileFromApp`
using TFnRtlCheckTokenCapability = NtStatus(CBNT_NTAPI*)(NtHandle tokenHandle, void* capabilitySidToCheck, void* outputPointer);
/// @brief Dynamically resolves `RtlCheckTokenCapability` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCheckTokenCapability, NativeError> ResolveRtlCheckTokenCapability() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCheckTokenCapability>(s_cache, ModuleNames::NtDll, "RtlCheckTokenCapability");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCheckTokenCapability(NtHandle tokenHandle, void* capabilitySidToCheck, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCheckTokenCapability();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, capabilitySidToCheck, outputPointer);
}

/// @brief Exported ntdll routine `RtlCheckTokenMembership` (manual-audited, ordinal 801, RVA 0xEEB60).
/// @param tokenHandle [in] Source type `HANDLE`.
/// @param sidToCheck [in] Source type `PSID`.
/// @param isMember [in] Source type `PBOOLEAN`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAccessCheck`, `NtClose`, `NtDuplicateToken`, `NtOpenProcessTokenEx`, `NtOpenThreadTokenEx`
using TFnRtlCheckTokenMembership = NtStatus(CBNT_NTAPI*)(NtHandle tokenHandle, void* sidToCheck, NtBoolean* isMember);
/// @brief Dynamically resolves `RtlCheckTokenMembership` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCheckTokenMembership, NativeError> ResolveRtlCheckTokenMembership() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCheckTokenMembership>(s_cache, ModuleNames::NtDll, "RtlCheckTokenMembership");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCheckTokenMembership(NtHandle tokenHandle, void* sidToCheck, NtBoolean* isMember) noexcept
{
    const auto fn = ResolveRtlCheckTokenMembership();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, sidToCheck, isMember);
}

/// @brief Exported ntdll routine `RtlCheckTokenMembershipEx` (clean-room binary inference, ordinal 802, RVA 0x8A260).
/// @param tokenHandle [in,optional] Source type `HANDLE`.
/// @param sidToCheck [in,optional] Source type `PSID`.
/// @param flags [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAccessCheck`, `NtClose`, `NtDuplicateToken`, `NtOpenProcessTokenEx`, `NtOpenThreadTokenEx`
/// @note Win32 callers: `kernelbase!CheckTokenMembership`, `kernelbase!CheckTokenMembershipEx`
using TFnRtlCheckTokenMembershipEx = NtStatus(CBNT_NTAPI*)(
    NtHandle tokenHandle,
    void* sidToCheck,
    std::uint32_t flags,
    void* outputPointer);
/// @brief Dynamically resolves `RtlCheckTokenMembershipEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCheckTokenMembershipEx, NativeError> ResolveRtlCheckTokenMembershipEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCheckTokenMembershipEx>(s_cache, ModuleNames::NtDll, "RtlCheckTokenMembershipEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCheckTokenMembershipEx(
    NtHandle tokenHandle,
    void* sidToCheck,
    std::uint32_t flags,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCheckTokenMembershipEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, sidToCheck, flags, outputPointer);
}

/// @brief Exported ntdll routine `RtlConvertToAutoInheritSecurityObject` (clean-room binary inference, ordinal 843, RVA 0x139C60).
/// @param parentDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param currentSecurityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param newSecurityDescriptor [in] Source type `PVOID`.
/// @param objectType [in] Source type `GUID*`.
/// @param isDirectoryObject [in] Source type `BOOLEAN`.
/// @param genericMapping [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
/// @note Win32 callers: `kernelbase!ConvertToAutoInheritPrivateObjectSecurity`
using TFnRtlConvertToAutoInheritSecurityObject = void(CBNT_NTAPI*)(
    void* parentDescriptor,
    void* currentSecurityDescriptor,
    void* newSecurityDescriptor,
    GUID* objectType,
    NtBoolean isDirectoryObject,
    void* genericMapping);
/// @brief Dynamically resolves `RtlConvertToAutoInheritSecurityObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlConvertToAutoInheritSecurityObject, NativeError> ResolveRtlConvertToAutoInheritSecurityObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlConvertToAutoInheritSecurityObject>(s_cache, ModuleNames::NtDll, "RtlConvertToAutoInheritSecurityObject");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlConvertToAutoInheritSecurityObject(
    void* parentDescriptor,
    void* currentSecurityDescriptor,
    void* newSecurityDescriptor,
    GUID* objectType,
    NtBoolean isDirectoryObject,
    void* genericMapping) noexcept
{
    const auto fn = ResolveRtlConvertToAutoInheritSecurityObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(parentDescriptor, currentSecurityDescriptor, newSecurityDescriptor, objectType, isDirectoryObject, genericMapping);
    return {};
}

/// @brief Exported ntdll routine `RtlCreateAcl` (clean-room binary inference, ordinal 861, RVA 0xB0AD0).
/// @param acl [in] Source type `PACL`.
/// @param aclLength [in] Source type `ULONG`.
/// @param aclRevision [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!InitializeAcl`
using TFnRtlCreateAcl = NtStatus(CBNT_NTAPI*)(void* acl, std::uint32_t aclLength, std::uint32_t aclRevision);
/// @brief Dynamically resolves `RtlCreateAcl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateAcl, NativeError> ResolveRtlCreateAcl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateAcl>(s_cache, ModuleNames::NtDll, "RtlCreateAcl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateAcl(void* acl, std::uint32_t aclLength, std::uint32_t aclRevision) noexcept
{
    const auto fn = ResolveRtlCreateAcl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, aclLength, aclRevision);
}

/// @brief Exported ntdll routine `RtlCreateSecurityDescriptor` (clean-room binary inference, ordinal 880, RVA 0xE5E60).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param revision [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `advapi32!ComputeAccessTokenFromCodeAuthzLevel`, `kernelbase!CreateNamedPipeW`, `kernelbase!InitializeSecurityDescriptor`
using TFnRtlCreateSecurityDescriptor = NtStatus(CBNT_NTAPI*)(void* securityDescriptor, std::uint32_t revision);
/// @brief Dynamically resolves `RtlCreateSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateSecurityDescriptor, NativeError> ResolveRtlCreateSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlCreateSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateSecurityDescriptor(void* securityDescriptor, std::uint32_t revision) noexcept
{
    const auto fn = ResolveRtlCreateSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, revision);
}

/// @brief Exported ntdll routine `RtlCreateServiceSid` (clean-room binary inference, ordinal 881, RVA 0xD0C50).
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputWord [out] Source type `PUSHORT`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlCreateServiceSid = NtStatus(CBNT_NTAPI*)(void* objectPointer, std::uint16_t* outputWord, void* outputPointer);
/// @brief Dynamically resolves `RtlCreateServiceSid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateServiceSid, NativeError> ResolveRtlCreateServiceSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateServiceSid>(s_cache, ModuleNames::NtDll, "RtlCreateServiceSid");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateServiceSid(void* objectPointer, std::uint16_t* outputWord, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlCreateServiceSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, outputWord, outputPointer);
}

/// @brief Exported ntdll routine `RtlCreateUserSecurityObject` (manual-audited, ordinal 893, RVA 0x139C70).
/// @param aceData [in] Source type `PVOID`.
/// @param aceCount [in] Source type `ULONG`.
/// @param ownerSid [in] Source type `PSID`.
/// @param groupSid [in] Source type `PSID`.
/// @param isDirectoryObject [in] Source type `BOOLEAN`.
/// @param genericMapping [in] Source type `PVOID`.
/// @param newDescriptor [in] Source type `PVOID*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=28B, callconv=NTAPI).
/// @note Kernel path: `NtAccessCheck`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtOpenProcessToken`, `NtPrivilegeCheck`, `NtProtectVirtualMemory`, `NtQueryInformationToken`
using TFnRtlCreateUserSecurityObject = NtStatus(CBNT_NTAPI*)(
    void* aceData,
    std::uint32_t aceCount,
    void* ownerSid,
    void* groupSid,
    NtBoolean isDirectoryObject,
    void* genericMapping,
    void** newDescriptor);
/// @brief Dynamically resolves `RtlCreateUserSecurityObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlCreateUserSecurityObject, NativeError> ResolveRtlCreateUserSecurityObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlCreateUserSecurityObject>(s_cache, ModuleNames::NtDll, "RtlCreateUserSecurityObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlCreateUserSecurityObject(
    void* aceData,
    std::uint32_t aceCount,
    void* ownerSid,
    void* groupSid,
    NtBoolean isDirectoryObject,
    void* genericMapping,
    void** newDescriptor) noexcept
{
    const auto fn = ResolveRtlCreateUserSecurityObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(aceData, aceCount, ownerSid, groupSid, isDirectoryObject, genericMapping, newDescriptor);
}

/// @brief Exported ntdll routine `RtlDefaultNpAcl` (clean-room binary inference, ordinal 911, RVA 0xB06D0).
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtQueryInformationToken`
/// @note Win32 callers: `kernelbase!CreateNamedPipeW`
using TFnRtlDefaultNpAcl = NtStatus(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `RtlDefaultNpAcl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDefaultNpAcl, NativeError> ResolveRtlDefaultNpAcl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDefaultNpAcl>(s_cache, ModuleNames::NtDll, "RtlDefaultNpAcl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDefaultNpAcl(void* outputPointer) noexcept
{
    const auto fn = ResolveRtlDefaultNpAcl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Exported ntdll routine `RtlDeleteAce` (clean-room binary inference, ordinal 914, RVA 0xF5E20).
/// @param acl [in] Source type `PACL`.
/// @param aceIndex [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!DeleteAce`
using TFnRtlDeleteAce = NtStatus(CBNT_NTAPI*)(void* acl, std::uint32_t aceIndex);
/// @brief Dynamically resolves `RtlDeleteAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteAce, NativeError> ResolveRtlDeleteAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteAce>(s_cache, ModuleNames::NtDll, "RtlDeleteAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeleteAce(void* acl, std::uint32_t aceIndex) noexcept
{
    const auto fn = ResolveRtlDeleteAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, aceIndex);
}

/// @brief Exported ntdll routine `RtlDeleteSecurityObject` (clean-room binary inference, ordinal 928, RVA 0xF02D0).
/// @param objectDescriptor [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!DestroyPrivateObjectSecurity`
using TFnRtlDeleteSecurityObject = NtStatus(CBNT_NTAPI*)(void* objectDescriptor);
/// @brief Dynamically resolves `RtlDeleteSecurityObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeleteSecurityObject, NativeError> ResolveRtlDeleteSecurityObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeleteSecurityObject>(s_cache, ModuleNames::NtDll, "RtlDeleteSecurityObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeleteSecurityObject(void* objectDescriptor) noexcept
{
    const auto fn = ResolveRtlDeleteSecurityObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectDescriptor);
}

/// @brief Exported ntdll routine `RtlDeriveCapabilitySidsFromName` (clean-room binary inference, ordinal 938, RVA 0x8B010).
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputWord [out] Source type `PUSHORT`.
/// @param outputWord2 [out] Source type `PUSHORT`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=NoneB, callconv=NTAPI).
using TFnRtlDeriveCapabilitySidsFromName = NtStatus(CBNT_NTAPI*)(
    void* objectPointer,
    std::uint16_t* outputWord,
    std::uint16_t* outputWord2);
/// @brief Dynamically resolves `RtlDeriveCapabilitySidsFromName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlDeriveCapabilitySidsFromName, NativeError> ResolveRtlDeriveCapabilitySidsFromName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlDeriveCapabilitySidsFromName>(s_cache, ModuleNames::NtDll, "RtlDeriveCapabilitySidsFromName");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlDeriveCapabilitySidsFromName(
    void* objectPointer,
    std::uint16_t* outputWord,
    std::uint16_t* outputWord2) noexcept
{
    const auto fn = ResolveRtlDeriveCapabilitySidsFromName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, outputWord, outputWord2);
}

/// @brief Exported ntdll routine `RtlEqualLuid` (clean-room binary inference, ordinal 991, RVA 0x13E390).
/// @param equalLuidData [in] Source type `ULONG_PTR`.
/// @param equalLuidData2 [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlEqualLuid = NtBoolean(CBNT_NTAPI*)(ULongPtr equalLuidData, ULongPtr equalLuidData2);
/// @brief Dynamically resolves `RtlEqualLuid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEqualLuid, NativeError> ResolveRtlEqualLuid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEqualLuid>(s_cache, ModuleNames::NtDll, "RtlEqualLuid");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlEqualLuid(ULongPtr equalLuidData, ULongPtr equalLuidData2) noexcept
{
    const auto fn = ResolveRtlEqualLuid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(equalLuidData, equalLuidData2);
}

/// @brief Exported ntdll routine `RtlEqualSid` (manual-audited, ordinal 993, RVA 0xA9120).
/// @param sid1 [in] Source type `PSID`.
/// @param sid2 [in] Source type `PSID`.
/// @return `NtBoolean`.
/// @note Compares the two SIDs including their identifier authorities and all subauthorities. Two addresses may identify equal SIDs. Both x86 images have a 8-byte argument area.
/// @note Win32 callers: `kernelbase!EqualSid`, `kernelbase!InternalLcidToName`
using TFnRtlEqualSid = NtBoolean(CBNT_NTAPI*)(PSID sid1, PSID sid2);
/// @brief Dynamically resolves `RtlEqualSid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlEqualSid, NativeError> ResolveRtlEqualSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlEqualSid>(s_cache, ModuleNames::NtDll, "RtlEqualSid");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlEqualSid(PSID sid1, PSID sid2) noexcept
{
    const auto fn = ResolveRtlEqualSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid1, sid2);
}

/// @brief Exported ntdll routine `RtlFindAceByType` (clean-room binary inference, ordinal 1016, RVA 0xEAFC0).
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @param aceType [in] Source type `ULONG_PTR`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlFindAceByType = NtStatus(CBNT_NTAPI*)(void* objectPointer, ULongPtr aceType, void* outputPointer);
/// @brief Dynamically resolves `RtlFindAceByType` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFindAceByType, NativeError> ResolveRtlFindAceByType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFindAceByType>(s_cache, ModuleNames::NtDll, "RtlFindAceByType");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFindAceByType(void* objectPointer, ULongPtr aceType, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlFindAceByType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, aceType, outputPointer);
}

/// @brief Exported ntdll routine `RtlFirstFreeAce` (clean-room binary inference, ordinal 1039, RVA 0xD9F40).
/// @param acl [in] Source type `PACL`.
/// @param ace [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!FindFirstFreeAce`
using TFnRtlFirstFreeAce = NtStatus(CBNT_NTAPI*)(void* acl, void* ace);
/// @brief Dynamically resolves `RtlFirstFreeAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFirstFreeAce, NativeError> ResolveRtlFirstFreeAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFirstFreeAce>(s_cache, ModuleNames::NtDll, "RtlFirstFreeAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlFirstFreeAce(void* acl, void* ace) noexcept
{
    const auto fn = ResolveRtlFirstFreeAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, ace);
}

/// @brief Exported ntdll routine `RtlFreeNonVolatileToken` (SDK-verified, ordinal 1058, RVA 0x14A600).
/// @param nvToken [in] Source type `PVOID`.
/// @return `std::uint32_t`.
using TFnRtlFreeNonVolatileToken = std::uint32_t(CBNT_NTAPI*)(void* nvToken);
/// @brief Dynamically resolves `RtlFreeNonVolatileToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFreeNonVolatileToken, NativeError> ResolveRtlFreeNonVolatileToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFreeNonVolatileToken>(s_cache, ModuleNames::NtDll, "RtlFreeNonVolatileToken");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlFreeNonVolatileToken(void* nvToken) noexcept
{
    const auto fn = ResolveRtlFreeNonVolatileToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nvToken);
}

/// @brief Exported ntdll routine `RtlFreeSid` (manual-audited, ordinal 1060, RVA 0xE76A0).
/// @param sid [in] Source type `PSID`.
/// @return `void*`.
/// @note Releases the heap storage owned by an allocated SID. The successful call invalidates the SID and all field addresses obtained from it. Both x86 images have a 4-byte argument area.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`
using TFnRtlFreeSid = void*(CBNT_NTAPI*)(PSID sid);
/// @brief Dynamically resolves `RtlFreeSid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlFreeSid, NativeError> ResolveRtlFreeSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlFreeSid>(s_cache, ModuleNames::NtDll, "RtlFreeSid");
}
[[nodiscard]] inline std::expected<void*, NativeError> InvokeRtlFreeSid(PSID sid) noexcept
{
    const auto fn = ResolveRtlFreeSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid);
}

/// @brief Exported ntdll routine `RtlGetAce` (clean-room binary inference, ordinal 1068, RVA 0xB1800).
/// @param acl [in] Source type `PACL`.
/// @param aceIndex [in] Source type `ULONG`.
/// @param ace [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetAce`, `kernelbase!GetAppContainerAce`
using TFnRtlGetAce = NtStatus(CBNT_NTAPI*)(void* acl, std::uint32_t aceIndex, void* ace);
/// @brief Dynamically resolves `RtlGetAce` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetAce, NativeError> ResolveRtlGetAce() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetAce>(s_cache, ModuleNames::NtDll, "RtlGetAce");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetAce(void* acl, std::uint32_t aceIndex, void* ace) noexcept
{
    const auto fn = ResolveRtlGetAce();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, aceIndex, ace);
}

/// @brief Exported ntdll routine `RtlGetAcesBufferSize` (clean-room binary inference, ordinal 1069, RVA 0xF5590).
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlGetAcesBufferSize = NtStatus(CBNT_NTAPI*)(void* objectPointer, void* outputPointer);
/// @brief Dynamically resolves `RtlGetAcesBufferSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetAcesBufferSize, NativeError> ResolveRtlGetAcesBufferSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetAcesBufferSize>(s_cache, ModuleNames::NtDll, "RtlGetAcesBufferSize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetAcesBufferSize(void* objectPointer, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlGetAcesBufferSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, outputPointer);
}

/// @brief Exported ntdll routine `RtlGetAppContainerParent` (clean-room binary inference, ordinal 1073, RVA 0xA8D40).
/// @param sid [in,out] Source type `SID*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlGetAppContainerParent = NtStatus(CBNT_NTAPI*)(void* sid, void* outputPointer);
/// @brief Dynamically resolves `RtlGetAppContainerParent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetAppContainerParent, NativeError> ResolveRtlGetAppContainerParent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetAppContainerParent>(s_cache, ModuleNames::NtDll, "RtlGetAppContainerParent");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetAppContainerParent(void* sid, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlGetAppContainerParent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, outputPointer);
}

/// @brief Exported ntdll routine `RtlGetAppContainerSidType` (clean-room binary inference, ordinal 1074, RVA 0xA8A10).
/// @param sid [in,out] Source type `SID*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlGetAppContainerSidType = NtStatus(CBNT_NTAPI*)(void* sid, void* outputPointer);
/// @brief Dynamically resolves `RtlGetAppContainerSidType` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetAppContainerSidType, NativeError> ResolveRtlGetAppContainerSidType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetAppContainerSidType>(s_cache, ModuleNames::NtDll, "RtlGetAppContainerSidType");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetAppContainerSidType(void* sid, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlGetAppContainerSidType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, outputPointer);
}

/// @brief Exported ntdll routine `RtlGetControlSecurityDescriptor` (clean-room binary inference, ordinal 1078, RVA 0xED070).
/// @param sd [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param control [in] Source type `PVOID`.
/// @param revision [in] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `fwpuclnt!FwpmFilterAdd0`, `fwpuclnt!FwpmProviderContextAdd3`, `fwpuclnt!FwpmSubLayerAdd0`, `kernelbase!GetSecurityDescriptorControl`
using TFnRtlGetControlSecurityDescriptor = NtStatus(CBNT_NTAPI*)(void* sd, void* control, std::uint32_t* revision);
/// @brief Dynamically resolves `RtlGetControlSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetControlSecurityDescriptor, NativeError> ResolveRtlGetControlSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetControlSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlGetControlSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetControlSecurityDescriptor(void* sd, void* control, std::uint32_t* revision) noexcept
{
    const auto fn = ResolveRtlGetControlSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sd, control, revision);
}

/// @brief Exported ntdll routine `RtlGetCurrentThreadPrimaryGroup` (clean-room binary inference, ordinal 1085, RVA 0x104040).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
/// @note Win32 callers: `kernel32!GetNumaNodeProcessorMask`, `kernel32!GetNumaProcessorNode`
using TFnRtlGetCurrentThreadPrimaryGroup = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetCurrentThreadPrimaryGroup` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetCurrentThreadPrimaryGroup, NativeError> ResolveRtlGetCurrentThreadPrimaryGroup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetCurrentThreadPrimaryGroup>(s_cache, ModuleNames::NtDll, "RtlGetCurrentThreadPrimaryGroup");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetCurrentThreadPrimaryGroup() noexcept
{
    const auto fn = ResolveRtlGetCurrentThreadPrimaryGroup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlGetDaclSecurityDescriptor` (clean-room binary inference, ordinal 1088, RVA 0xE4900).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param dacl [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetSecurityDescriptorDacl`
using TFnRtlGetDaclSecurityDescriptor = NtStatus(CBNT_NTAPI*)(
    void* securityDescriptor,
    void* outputPointer,
    void* dacl,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlGetDaclSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetDaclSecurityDescriptor, NativeError> ResolveRtlGetDaclSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetDaclSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlGetDaclSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetDaclSecurityDescriptor(
    void* securityDescriptor,
    void* outputPointer,
    void* dacl,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlGetDaclSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, outputPointer, dacl, outputPointer2);
}

/// @brief Exported ntdll routine `RtlGetFeatureTogglesChangeToken` (clean-room binary inference, ordinal 1098, RVA 0x14B3E0).
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=0B, callconv=NTAPI).
using TFnRtlGetFeatureTogglesChangeToken = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `RtlGetFeatureTogglesChangeToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetFeatureTogglesChangeToken, NativeError> ResolveRtlGetFeatureTogglesChangeToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetFeatureTogglesChangeToken>(s_cache, ModuleNames::NtDll, "RtlGetFeatureTogglesChangeToken");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetFeatureTogglesChangeToken() noexcept
{
    const auto fn = ResolveRtlGetFeatureTogglesChangeToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Exported ntdll routine `RtlGetGroupSecurityDescriptor` (clean-room binary inference, ordinal 1105, RVA 0xED1A0).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param group [out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetSecurityDescriptorGroup`
using TFnRtlGetGroupSecurityDescriptor = NtStatus(CBNT_NTAPI*)(void* securityDescriptor, void* group, void* outputPointer);
/// @brief Dynamically resolves `RtlGetGroupSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetGroupSecurityDescriptor, NativeError> ResolveRtlGetGroupSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetGroupSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlGetGroupSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetGroupSecurityDescriptor(void* securityDescriptor, void* group, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlGetGroupSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, group, outputPointer);
}

/// @brief Exported ntdll routine `RtlGetNonVolatileToken` (SDK-verified, ordinal 1119, RVA 0x14A620).
/// @param nvBuffer [in] Source type `PVOID`.
/// @param size [in] Source type `SIZE_T`.
/// @param nvToken [out] Source type `PVOID*`.
/// @return `std::uint32_t`.
/// @note Kernel path: `NtQueryVirtualMemory`
using TFnRtlGetNonVolatileToken = std::uint32_t(CBNT_NTAPI*)(void* nvBuffer, SizeT size, void** nvToken);
/// @brief Dynamically resolves `RtlGetNonVolatileToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetNonVolatileToken, NativeError> ResolveRtlGetNonVolatileToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetNonVolatileToken>(s_cache, ModuleNames::NtDll, "RtlGetNonVolatileToken");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlGetNonVolatileToken(void* nvBuffer, SizeT size, void** nvToken) noexcept
{
    const auto fn = ResolveRtlGetNonVolatileToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(nvBuffer, size, nvToken);
}

/// @brief Exported ntdll routine `RtlGetOwnerSecurityDescriptor` (clean-room binary inference, ordinal 1124, RVA 0xE9E30).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param owner [out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetSecurityDescriptorOwner`
using TFnRtlGetOwnerSecurityDescriptor = NtStatus(CBNT_NTAPI*)(void* securityDescriptor, void* owner, void* outputPointer);
/// @brief Dynamically resolves `RtlGetOwnerSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetOwnerSecurityDescriptor, NativeError> ResolveRtlGetOwnerSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetOwnerSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlGetOwnerSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetOwnerSecurityDescriptor(void* securityDescriptor, void* owner, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlGetOwnerSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, owner, outputPointer);
}

/// @brief Exported ntdll routine `RtlGetSaclSecurityDescriptor` (clean-room binary inference, ordinal 1131, RVA 0xE7EB0).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param sacl [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetSecurityDescriptorSacl`
using TFnRtlGetSaclSecurityDescriptor = NtStatus(CBNT_NTAPI*)(
    void* securityDescriptor,
    void* outputPointer,
    void* sacl,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlGetSaclSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetSaclSecurityDescriptor, NativeError> ResolveRtlGetSaclSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetSaclSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlGetSaclSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlGetSaclSecurityDescriptor(
    void* securityDescriptor,
    void* outputPointer,
    void* sacl,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlGetSaclSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, outputPointer, sacl, outputPointer2);
}

/// @brief Exported ntdll routine `RtlGetSecurityDescriptorRMControl` (clean-room binary inference, ordinal 1133, RVA 0x103BA0).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param rmControl [in] Source type `PUCHAR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetSecurityDescriptorRMControl`
using TFnRtlGetSecurityDescriptorRMControl = void(CBNT_NTAPI*)(void* securityDescriptor, std::uint8_t* rmControl);
/// @brief Dynamically resolves `RtlGetSecurityDescriptorRMControl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlGetSecurityDescriptorRMControl, NativeError> ResolveRtlGetSecurityDescriptorRMControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlGetSecurityDescriptorRMControl>(s_cache, ModuleNames::NtDll, "RtlGetSecurityDescriptorRMControl");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlGetSecurityDescriptorRMControl(void* securityDescriptor, std::uint8_t* rmControl) noexcept
{
    const auto fn = ResolveRtlGetSecurityDescriptorRMControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(securityDescriptor, rmControl);
    return {};
}

/// @brief Exported ntdll routine `RtlIdentifierAuthoritySid` (manual-audited, ordinal 1159, RVA 0xF1010).
/// @param sid [in] Source type `PSID`.
/// @return `SID_IDENTIFIER_AUTHORITY*`.
/// @note Returns a borrowed address inside the supplied SID for the six-byte identifier authority. The referenced bytes belong to the SID and must never be freed separately. Both x86 images have a 4-byte argument area.
/// @note Win32 callers: `kernelbase!EqualDomainSid`, `kernelbase!GetSidIdentifierAuthority`, `kernelbase!GetWindowsAccountDomainSid`, `kernelbase!IsWellKnownSid`
using TFnRtlIdentifierAuthoritySid = SID_IDENTIFIER_AUTHORITY*(CBNT_NTAPI*)(PSID sid);
/// @brief Dynamically resolves `RtlIdentifierAuthoritySid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIdentifierAuthoritySid, NativeError> ResolveRtlIdentifierAuthoritySid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIdentifierAuthoritySid>(s_cache, ModuleNames::NtDll, "RtlIdentifierAuthoritySid");
}
[[nodiscard]] inline std::expected<SID_IDENTIFIER_AUTHORITY*, NativeError> InvokeRtlIdentifierAuthoritySid(PSID sid) noexcept
{
    const auto fn = ResolveRtlIdentifierAuthoritySid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid);
}

/// @brief Exported ntdll routine `RtlImpersonateSelf` (clean-room binary inference, ordinal 1168, RVA 0xF5400).
/// @param impersonationLevel [in] Source type `ULONG`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtDuplicateToken`, `NtOpenProcessTokenEx`, `NtSetInformationThread`
/// @note Win32 callers: `kernelbase!ImpersonateSelf`
using TFnRtlImpersonateSelf = void(CBNT_NTAPI*)(std::uint32_t impersonationLevel);
/// @brief Dynamically resolves `RtlImpersonateSelf` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlImpersonateSelf, NativeError> ResolveRtlImpersonateSelf() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlImpersonateSelf>(s_cache, ModuleNames::NtDll, "RtlImpersonateSelf");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlImpersonateSelf(std::uint32_t impersonationLevel) noexcept
{
    const auto fn = ResolveRtlImpersonateSelf();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(impersonationLevel);
    return {};
}

/// @brief Exported ntdll routine `RtlImpersonateSelfEx` (clean-room binary inference, ordinal 1169, RVA 0xE6560).
/// @param impersonationLevel [in] Source type `ULONG`.
/// @param desiredAccess [in] Source type `ACCESS_MASK`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtClose`, `NtDuplicateToken`, `NtOpenProcessTokenEx`, `NtSetInformationThread`
using TFnRtlImpersonateSelfEx = NtStatus(CBNT_NTAPI*)(
    std::uint32_t impersonationLevel,
    AccessMask desiredAccess,
    void* outputPointer);
/// @brief Dynamically resolves `RtlImpersonateSelfEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlImpersonateSelfEx, NativeError> ResolveRtlImpersonateSelfEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlImpersonateSelfEx>(s_cache, ModuleNames::NtDll, "RtlImpersonateSelfEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlImpersonateSelfEx(
    std::uint32_t impersonationLevel,
    AccessMask desiredAccess,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlImpersonateSelfEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(impersonationLevel, desiredAccess, outputPointer);
}

/// @brief Exported ntdll routine `RtlInitializeSid` (manual-audited, ordinal 1206, RVA 0xCC9E0).
/// @param sid [out] Source type `PSID`.
/// @param identifierAuthority [in] Source type `PSID_IDENTIFIER_AUTHORITY`.
/// @param subAuthorityCount [in] Source type `UCHAR`.
/// @return `NtStatus`.
/// @note Writes the revision, subauthority count and identifier authority of a SID in caller-owned storage. The caller must supply the subauthority values separately. Both x86 images have a 12-byte argument area.
/// @note Win32 callers: `kernelbase!GetWindowsAccountDomainSid`, `kernelbase!InitializeSid`
using TFnRtlInitializeSid = NtStatus(CBNT_NTAPI*)(
    PSID sid,
    SID_IDENTIFIER_AUTHORITY* identifierAuthority,
    std::uint8_t subAuthorityCount);
/// @brief Dynamically resolves `RtlInitializeSid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeSid, NativeError> ResolveRtlInitializeSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeSid>(s_cache, ModuleNames::NtDll, "RtlInitializeSid");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitializeSid(
    PSID sid,
    SID_IDENTIFIER_AUTHORITY* identifierAuthority,
    std::uint8_t subAuthorityCount) noexcept
{
    const auto fn = ResolveRtlInitializeSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, identifierAuthority, subAuthorityCount);
}

/// @brief Exported ntdll routine `RtlInitializeSidEx` (manual-audited, ordinal 1207, RVA 0x89F90).
/// @param sid [out] Source type `SID_BUFFER*`.
/// @param identifierAuthority [in] Source type `PSID_IDENTIFIER_AUTHORITY`.
/// @param subAuthorityCount [in] Source type `UCHAR`.
/// @return `NtStatus`.
/// @note Initializes a revision-one SID in caller storage. It copies the six authority bytes and fills each subauthority from the trailing arguments. Both x86 images use caller cleanup for the variable argument list.
using TFnRtlInitializeSidEx = NtStatus(__cdecl*)(
    SidBuffer* sid,
    SID_IDENTIFIER_AUTHORITY* identifierAuthority,
    std::uint8_t subAuthorityCount,
    ...);
/// @brief Dynamically resolves `RtlInitializeSidEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlInitializeSidEx, NativeError> ResolveRtlInitializeSidEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlInitializeSidEx>(s_cache, ModuleNames::NtDll, "RtlInitializeSidEx");
}
template<class... TArgs>
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlInitializeSidEx(
    SidBuffer* sid,
    SID_IDENTIFIER_AUTHORITY* identifierAuthority,
    std::uint8_t subAuthorityCount,
    TArgs... arguments) noexcept
{
    static_assert(((std::is_scalar_v<TArgs> || std::is_null_pointer_v<TArgs>) && ...));
    static_assert((std::is_same_v<TArgs, std::uint32_t> && ...));
    if (sizeof...(TArgs) != subAuthorityCount)
    {
        return std::unexpected{ NativeError{ NativeErrorCode::NtStatusFailure, static_cast<NtStatus>(0xC000000DU), 0U, "RtlInitializeSidEx" } };
    }
    const auto fn = ResolveRtlInitializeSidEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, identifierAuthority, subAuthorityCount, arguments...);
}

/// @brief Exported ntdll routine `RtlIsCapabilitySid` (clean-room binary inference, ordinal 1245, RVA 0x8CAA0).
/// @param sid [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetAppContainerAce`
using TFnRtlIsCapabilitySid = NtBoolean(CBNT_NTAPI*)(ULongPtr sid);
/// @brief Dynamically resolves `RtlIsCapabilitySid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsCapabilitySid, NativeError> ResolveRtlIsCapabilitySid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsCapabilitySid>(s_cache, ModuleNames::NtDll, "RtlIsCapabilitySid");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsCapabilitySid(ULongPtr sid) noexcept
{
    const auto fn = ResolveRtlIsCapabilitySid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid);
}

/// @brief Exported ntdll routine `RtlIsPackageSid` (clean-room binary inference, ordinal 1266, RVA 0xF9BD0).
/// @param appContainerSid [in] Source type `PSID`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetAppContainerAce`
using TFnRtlIsPackageSid = NtBoolean(CBNT_NTAPI*)(void* appContainerSid);
/// @brief Dynamically resolves `RtlIsPackageSid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsPackageSid, NativeError> ResolveRtlIsPackageSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsPackageSid>(s_cache, ModuleNames::NtDll, "RtlIsPackageSid");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsPackageSid(void* appContainerSid) noexcept
{
    const auto fn = ResolveRtlIsPackageSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(appContainerSid);
}

/// @brief Exported ntdll routine `RtlIsParentOfChildAppContainer` (clean-room binary inference, ordinal 1267, RVA 0xA8E20).
/// @param outputFlag [in,out] Source type `PBOOLEAN`.
/// @param outputFlag2 [in,out] Source type `PBOOLEAN`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlIsParentOfChildAppContainer = NtBoolean(CBNT_NTAPI*)(NtBoolean* outputFlag, NtBoolean* outputFlag2);
/// @brief Dynamically resolves `RtlIsParentOfChildAppContainer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsParentOfChildAppContainer, NativeError> ResolveRtlIsParentOfChildAppContainer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsParentOfChildAppContainer>(s_cache, ModuleNames::NtDll, "RtlIsParentOfChildAppContainer");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsParentOfChildAppContainer(NtBoolean* outputFlag, NtBoolean* outputFlag2) noexcept
{
    const auto fn = ResolveRtlIsParentOfChildAppContainer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputFlag, outputFlag2);
}

/// @brief Exported ntdll routine `RtlIsValidProcessTrustLabelSid` (clean-room binary inference, ordinal 1279, RVA 0xAB530).
/// @param inputBytes [in] Source type `const UCHAR*`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlIsValidProcessTrustLabelSid = NtBoolean(CBNT_NTAPI*)(const std::uint8_t* inputBytes);
/// @brief Dynamically resolves `RtlIsValidProcessTrustLabelSid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlIsValidProcessTrustLabelSid, NativeError> ResolveRtlIsValidProcessTrustLabelSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlIsValidProcessTrustLabelSid>(s_cache, ModuleNames::NtDll, "RtlIsValidProcessTrustLabelSid");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlIsValidProcessTrustLabelSid(const std::uint8_t* inputBytes) noexcept
{
    const auto fn = ResolveRtlIsValidProcessTrustLabelSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBytes);
}

/// @brief Exported ntdll routine `RtlLengthRequiredSid` (manual-audited, ordinal 1288, RVA 0xCC7D0).
/// @param subAuthorityCount [in] Source type `ULONG`.
/// @return `std::uint32_t`.
/// @note Calculates the byte count for a SID with the requested number of subauthorities. A SID header occupies eight bytes and each subauthority adds four. Both x86 images have a 4-byte argument area.
/// @note Win32 callers: `kernelbase!GetSidLengthRequired`, `kernelbase!GetWindowsAccountDomainSid`, `ntdll!RtlNormalizeSecurityDescriptor`
using TFnRtlLengthRequiredSid = std::uint32_t(CBNT_NTAPI*)(std::uint32_t subAuthorityCount);
/// @brief Dynamically resolves `RtlLengthRequiredSid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLengthRequiredSid, NativeError> ResolveRtlLengthRequiredSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLengthRequiredSid>(s_cache, ModuleNames::NtDll, "RtlLengthRequiredSid");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlLengthRequiredSid(std::uint32_t subAuthorityCount) noexcept
{
    const auto fn = ResolveRtlLengthRequiredSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(subAuthorityCount);
}

/// @brief Exported ntdll routine `RtlLengthSecurityDescriptor` (clean-room binary inference, ordinal 1289, RVA 0xE6D00).
/// @param sd [in] Source type `PSECURITY_DESCRIPTOR`.
/// @return `std::uint32_t`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `fwpuclnt!FwpmFilterAdd0`, `fwpuclnt!FwpmProviderContextAdd3`, `fwpuclnt!FwpmSubLayerAdd0`, `kernelbase!RegCreateKeyExInternalW`, `kernelbase!RegSetKeySecurity`, `ntdll!RtlNormalizeSecurityDescriptor`
using TFnRtlLengthSecurityDescriptor = std::uint32_t(CBNT_NTAPI*)(void* sd);
/// @brief Dynamically resolves `RtlLengthSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLengthSecurityDescriptor, NativeError> ResolveRtlLengthSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLengthSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlLengthSecurityDescriptor");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlLengthSecurityDescriptor(void* sd) noexcept
{
    const auto fn = ResolveRtlLengthSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sd);
}

/// @brief Exported ntdll routine `RtlLengthSid` (manual-audited, ordinal 1290, RVA 0xE3750).
/// @param sid [in] Source type `PSID`.
/// @return `std::uint32_t`.
/// @note Reads the count in an existing SID and calculates the length of its header and subauthorities. The length excludes trailing caller storage. Both x86 images have a 4-byte argument area.
/// @note Win32 callers: `advapi32!AddConditionalAce`, `advapi32!ConvertStringSidToSidW`, `kernelbase!GetLengthSid`, `sechost!ConvertStringSidToSidW`, `sechost!LsaICLookupNames`, `wtsapi32!WTSQuerySessionInformationW`
using TFnRtlLengthSid = std::uint32_t(CBNT_NTAPI*)(PSID sid);
/// @brief Dynamically resolves `RtlLengthSid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlLengthSid, NativeError> ResolveRtlLengthSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlLengthSid>(s_cache, ModuleNames::NtDll, "RtlLengthSid");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeRtlLengthSid(PSID sid) noexcept
{
    const auto fn = ResolveRtlLengthSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid);
}

/// @brief Exported ntdll routine `RtlMapSecurityErrorToNtStatus` (clean-room binary inference, ordinal 1318, RVA 0x13E690).
/// @param operationClass [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlMapSecurityErrorToNtStatus = NtStatus(CBNT_NTAPI*)(std::uint32_t operationClass);
/// @brief Dynamically resolves `RtlMapSecurityErrorToNtStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlMapSecurityErrorToNtStatus, NativeError> ResolveRtlMapSecurityErrorToNtStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlMapSecurityErrorToNtStatus>(s_cache, ModuleNames::NtDll, "RtlMapSecurityErrorToNtStatus");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlMapSecurityErrorToNtStatus(std::uint32_t operationClass) noexcept
{
    const auto fn = ResolveRtlMapSecurityErrorToNtStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(operationClass);
}

/// @brief Exported ntdll routine `RtlNewInstanceSecurityObject` (clean-room binary inference, ordinal 1325, RVA 0x139D20).
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param enabled2 [in] Source type `ULONG_PTR`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param inAccessToken [in] Source type `HANDLE`.
/// @param size [in] Source type `SIZE_T`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param tokenHandle [in] Source type `HANDLE`.
/// @param genericMapping [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=40B, callconv=NTAPI).
/// @note Kernel path: `NtAccessCheck`, `NtAlertThreadByThreadIdEx`, `NtClose`, `NtOpenProcessToken`, `NtPrivilegeCheck`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtWaitForAlertByThreadId`
using TFnRtlNewInstanceSecurityObject = NtStatus(CBNT_NTAPI*)(
    ULongPtr enabled,
    ULongPtr enabled2,
    void* objectPointer,
    void* outputPointer,
    NtHandle inAccessToken,
    SizeT size,
    void* outputPointer2,
    ULongPtr parameter,
    NtHandle tokenHandle,
    void* genericMapping);
/// @brief Dynamically resolves `RtlNewInstanceSecurityObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNewInstanceSecurityObject, NativeError> ResolveRtlNewInstanceSecurityObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNewInstanceSecurityObject>(s_cache, ModuleNames::NtDll, "RtlNewInstanceSecurityObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlNewInstanceSecurityObject(
    ULongPtr enabled,
    ULongPtr enabled2,
    void* objectPointer,
    void* outputPointer,
    NtHandle inAccessToken,
    SizeT size,
    void* outputPointer2,
    ULongPtr parameter,
    NtHandle tokenHandle,
    void* genericMapping) noexcept
{
    const auto fn = ResolveRtlNewInstanceSecurityObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled, enabled2, objectPointer, outputPointer, inAccessToken, size, outputPointer2, parameter, tokenHandle, genericMapping);
}

/// @brief Exported ntdll routine `RtlNewSecurityGrantedAccess` (clean-room binary inference, ordinal 1326, RVA 0x139E70).
/// @param requiredPrivileges [in] Source type `PVOID`.
/// @param outputValue [out] Source type `PULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param tokenHandle [in,optional] Source type `HANDLE`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtPrivilegeCheck`, `NtQueryInformationToken`
using TFnRtlNewSecurityGrantedAccess = NtStatus(CBNT_NTAPI*)(
    void* requiredPrivileges,
    std::uint32_t* outputValue,
    void* outputPointer,
    NtHandle tokenHandle,
    void* objectPointer,
    void* outputPointer2);
/// @brief Dynamically resolves `RtlNewSecurityGrantedAccess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNewSecurityGrantedAccess, NativeError> ResolveRtlNewSecurityGrantedAccess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNewSecurityGrantedAccess>(s_cache, ModuleNames::NtDll, "RtlNewSecurityGrantedAccess");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlNewSecurityGrantedAccess(
    void* requiredPrivileges,
    std::uint32_t* outputValue,
    void* outputPointer,
    NtHandle tokenHandle,
    void* objectPointer,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveRtlNewSecurityGrantedAccess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(requiredPrivileges, outputValue, outputPointer, tokenHandle, objectPointer, outputPointer2);
}

/// @brief Exported ntdll routine `RtlNewSecurityObject` (clean-room binary inference, ordinal 1327, RVA 0x105EA0).
/// @param parentDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param creatorDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param newDescriptor [in] Source type `PVOID`.
/// @param isDirectoryObject [in] Source type `BOOLEAN`.
/// @param token [in] Source type `HANDLE`.
/// @param genericMapping [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAccessCheck`, `NtAlertThreadByThreadIdEx`, `NtClose`, `NtOpenProcessToken`, `NtPrivilegeCheck`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!CreatePrivateObjectSecurity`
using TFnRtlNewSecurityObject = void(CBNT_NTAPI*)(
    void* parentDescriptor,
    void* creatorDescriptor,
    void* newDescriptor,
    NtBoolean isDirectoryObject,
    NtHandle token,
    void* genericMapping);
/// @brief Dynamically resolves `RtlNewSecurityObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNewSecurityObject, NativeError> ResolveRtlNewSecurityObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNewSecurityObject>(s_cache, ModuleNames::NtDll, "RtlNewSecurityObject");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlNewSecurityObject(
    void* parentDescriptor,
    void* creatorDescriptor,
    void* newDescriptor,
    NtBoolean isDirectoryObject,
    NtHandle token,
    void* genericMapping) noexcept
{
    const auto fn = ResolveRtlNewSecurityObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(parentDescriptor, creatorDescriptor, newDescriptor, isDirectoryObject, token, genericMapping);
    return {};
}

/// @brief Exported ntdll routine `RtlNewSecurityObjectEx` (clean-room binary inference, ordinal 1328, RVA 0xAB8C0).
/// @param parentDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param creatorDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param newDescriptor [in] Source type `PVOID`.
/// @param objectType [in] Source type `GUID*`.
/// @param isContainerObject [in] Source type `BOOLEAN`.
/// @param autoInheritFlags [in] Source type `ULONG`.
/// @param token [in] Source type `HANDLE`.
/// @param genericMapping [in] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=32B, callconv=NTAPI).
/// @note Kernel path: `NtAccessCheck`, `NtAlertThreadByThreadIdEx`, `NtClose`, `NtDuplicateToken`, `NtOpenProcessToken`, `NtPrivilegeCheck`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`
/// @note Win32 callers: `kernelbase!CreatePrivateObjectSecurityEx`
using TFnRtlNewSecurityObjectEx = NtStatus(CBNT_NTAPI*)(
    void* parentDescriptor,
    void* creatorDescriptor,
    void* newDescriptor,
    GUID* objectType,
    NtBoolean isContainerObject,
    std::uint32_t autoInheritFlags,
    NtHandle token,
    void* genericMapping);
/// @brief Dynamically resolves `RtlNewSecurityObjectEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNewSecurityObjectEx, NativeError> ResolveRtlNewSecurityObjectEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNewSecurityObjectEx>(s_cache, ModuleNames::NtDll, "RtlNewSecurityObjectEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlNewSecurityObjectEx(
    void* parentDescriptor,
    void* creatorDescriptor,
    void* newDescriptor,
    GUID* objectType,
    NtBoolean isContainerObject,
    std::uint32_t autoInheritFlags,
    NtHandle token,
    void* genericMapping) noexcept
{
    const auto fn = ResolveRtlNewSecurityObjectEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parentDescriptor, creatorDescriptor, newDescriptor, objectType, isContainerObject, autoInheritFlags, token, genericMapping);
}

/// @brief Exported ntdll routine `RtlNewSecurityObjectWithMultipleInheritance` (clean-room binary inference, ordinal 1329, RVA 0x1020A0).
/// @param parentDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param creatorDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param newDescriptor [in] Source type `PVOID`.
/// @param objectTypes [in] Source type `PVOID`.
/// @param guidCount [in] Source type `ULONG`.
/// @param isContainerObject [in] Source type `BOOLEAN`.
/// @param autoInheritFlags [in] Source type `ULONG`.
/// @param token [in] Source type `HANDLE`.
/// @param genericMapping [in] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=36B, callconv=NTAPI).
/// @note Kernel path: `NtAccessCheck`, `NtAlertThreadByThreadIdEx`, `NtClose`, `NtOpenProcessToken`, `NtPrivilegeCheck`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!CreatePrivateObjectSecurityWithMultipleInheritance`
using TFnRtlNewSecurityObjectWithMultipleInheritance = void(CBNT_NTAPI*)(
    void* parentDescriptor,
    void* creatorDescriptor,
    void* newDescriptor,
    void* objectTypes,
    std::uint32_t guidCount,
    NtBoolean isContainerObject,
    std::uint32_t autoInheritFlags,
    NtHandle token,
    void* genericMapping);
/// @brief Dynamically resolves `RtlNewSecurityObjectWithMultipleInheritance` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNewSecurityObjectWithMultipleInheritance, NativeError> ResolveRtlNewSecurityObjectWithMultipleInheritance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNewSecurityObjectWithMultipleInheritance>(s_cache, ModuleNames::NtDll, "RtlNewSecurityObjectWithMultipleInheritance");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlNewSecurityObjectWithMultipleInheritance(
    void* parentDescriptor,
    void* creatorDescriptor,
    void* newDescriptor,
    void* objectTypes,
    std::uint32_t guidCount,
    NtBoolean isContainerObject,
    std::uint32_t autoInheritFlags,
    NtHandle token,
    void* genericMapping) noexcept
{
    const auto fn = ResolveRtlNewSecurityObjectWithMultipleInheritance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(parentDescriptor, creatorDescriptor, newDescriptor, objectTypes, guidCount, isContainerObject, autoInheritFlags, token, genericMapping);
    return {};
}

/// @brief Exported ntdll routine `RtlNormalizeSecurityDescriptor` (SDK-verified, ordinal 1331, RVA 0x13E7A0).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR*`.
/// @param securityDescriptorLength [in] Source type `DWORD`.
/// @param newSecurityDescriptor [out,optional] Source type `PSECURITY_DESCRIPTOR*`.
/// @param newSecurityDescriptorLength [out,optional] Source type `PDWORD`.
/// @param checkOnly [in] Source type `BOOLEAN`.
/// @return `NtBoolean`.
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`
using TFnRtlNormalizeSecurityDescriptor = NtBoolean(CBNT_NTAPI*)(
    void** securityDescriptor,
    std::uint32_t securityDescriptorLength,
    void** newSecurityDescriptor,
    std::uint32_t* newSecurityDescriptorLength,
    NtBoolean checkOnly);
/// @brief Dynamically resolves `RtlNormalizeSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlNormalizeSecurityDescriptor, NativeError> ResolveRtlNormalizeSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlNormalizeSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlNormalizeSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlNormalizeSecurityDescriptor(
    void** securityDescriptor,
    std::uint32_t securityDescriptorLength,
    void** newSecurityDescriptor,
    std::uint32_t* newSecurityDescriptorLength,
    NtBoolean checkOnly) noexcept
{
    const auto fn = ResolveRtlNormalizeSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, securityDescriptorLength, newSecurityDescriptor, newSecurityDescriptorLength, checkOnly);
}

/// @brief Exported ntdll routine `RtlOwnerAcesPresent` (clean-room binary inference, ordinal 1355, RVA 0x10D700).
/// @param ownerAcesPresentContext [in] Source type `ULONG_PTR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlOwnerAcesPresent = void(CBNT_NTAPI*)(ULongPtr ownerAcesPresentContext);
/// @brief Dynamically resolves `RtlOwnerAcesPresent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlOwnerAcesPresent, NativeError> ResolveRtlOwnerAcesPresent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlOwnerAcesPresent>(s_cache, ModuleNames::NtDll, "RtlOwnerAcesPresent");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlOwnerAcesPresent(ULongPtr ownerAcesPresentContext) noexcept
{
    const auto fn = ResolveRtlOwnerAcesPresent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(ownerAcesPresentContext);
    return {};
}

/// @brief Exported ntdll routine `RtlQueryInformationAcl` (clean-room binary inference, ordinal 1382, RVA 0xDC790).
/// @param acl [in] Source type `PACL`.
/// @param aclInformation [out] Source type `PVOID`.
/// @param aclInformationLength [in] Source type `ULONG`.
/// @param aclInformationClass [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetAclInformation`
using TFnRtlQueryInformationAcl = NtStatus(CBNT_NTAPI*)(
    void* acl,
    void* aclInformation,
    std::uint32_t aclInformationLength,
    std::uint32_t aclInformationClass);
/// @brief Dynamically resolves `RtlQueryInformationAcl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryInformationAcl, NativeError> ResolveRtlQueryInformationAcl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryInformationAcl>(s_cache, ModuleNames::NtDll, "RtlQueryInformationAcl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryInformationAcl(
    void* acl,
    void* aclInformation,
    std::uint32_t aclInformationLength,
    std::uint32_t aclInformationClass) noexcept
{
    const auto fn = ResolveRtlQueryInformationAcl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, aclInformation, aclInformationLength, aclInformationClass);
}

/// @brief Exported ntdll routine `RtlQuerySecurityObject` (clean-room binary inference, ordinal 1407, RVA 0x105640).
/// @param objectDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param securityInformation [in] Source type `ULONG_PTR`.
/// @param resultantDescriptor [out] Source type `PSECURITY_DESCRIPTOR`.
/// @param descriptorLength [in] Source type `ULONG`.
/// @param returnLength [out] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!GetPrivateObjectSecurity`
using TFnRtlQuerySecurityObject = NtStatus(CBNT_NTAPI*)(
    void* objectDescriptor,
    ULongPtr securityInformation,
    void* resultantDescriptor,
    std::uint32_t descriptorLength,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `RtlQuerySecurityObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQuerySecurityObject, NativeError> ResolveRtlQuerySecurityObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQuerySecurityObject>(s_cache, ModuleNames::NtDll, "RtlQuerySecurityObject");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQuerySecurityObject(
    void* objectDescriptor,
    ULongPtr securityInformation,
    void* resultantDescriptor,
    std::uint32_t descriptorLength,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveRtlQuerySecurityObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectDescriptor, securityInformation, resultantDescriptor, descriptorLength, returnLength);
}

/// @brief Exported ntdll routine `RtlQueryTokenHostIdAsUlong64` (clean-room binary inference, ordinal 1412, RVA 0x100FA0).
/// @param tokenHandle [in] Source type `HANDLE`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Kernel path: `NtQuerySecurityAttributesToken`
using TFnRtlQueryTokenHostIdAsUlong64 = NtStatus(CBNT_NTAPI*)(NtHandle tokenHandle, void* outputPointer);
/// @brief Dynamically resolves `RtlQueryTokenHostIdAsUlong64` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlQueryTokenHostIdAsUlong64, NativeError> ResolveRtlQueryTokenHostIdAsUlong64() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlQueryTokenHostIdAsUlong64>(s_cache, ModuleNames::NtDll, "RtlQueryTokenHostIdAsUlong64");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlQueryTokenHostIdAsUlong64(NtHandle tokenHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlQueryTokenHostIdAsUlong64();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, outputPointer);
}

/// @brief Exported ntdll routine `RtlRandom` (clean-room binary inference, ordinal 1426, RVA 0x94990).
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlRandom = NtStatus(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `RtlRandom` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRandom, NativeError> ResolveRtlRandom() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRandom>(s_cache, ModuleNames::NtDll, "RtlRandom");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRandom(void* outputPointer) noexcept
{
    const auto fn = ResolveRtlRandom();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Exported ntdll routine `RtlRandomEx` (clean-room binary inference, ordinal 1427, RVA 0x94990).
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
using TFnRtlRandomEx = NtStatus(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `RtlRandomEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRandomEx, NativeError> ResolveRtlRandomEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRandomEx>(s_cache, ModuleNames::NtDll, "RtlRandomEx");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRandomEx(void* outputPointer) noexcept
{
    const auto fn = ResolveRtlRandomEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Exported ntdll routine `RtlReleasePrivilege` (clean-room binary inference, ordinal 1450, RVA 0xF7230).
/// @param baseAddress [in,optional] Source type `PVOID`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Kernel path: `NtAdjustPrivilegesToken`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
/// @note Win32 callers: `kernel32!SetInformationJobObject`, `kernelbase!CreateDirectoryExW`, `kernelbase!CreateSymbolicLinkW`, `kernelbase!SetLocalTime`, `kernelbase!SetPriorityClass`, `kernelbase!SetProcessWorkingSetSizeEx`
using TFnRtlReleasePrivilege = void(CBNT_NTAPI*)(void* baseAddress);
/// @brief Dynamically resolves `RtlReleasePrivilege` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReleasePrivilege, NativeError> ResolveRtlReleasePrivilege() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReleasePrivilege>(s_cache, ModuleNames::NtDll, "RtlReleasePrivilege");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlReleasePrivilege(void* baseAddress) noexcept
{
    const auto fn = ResolveRtlReleasePrivilege();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(baseAddress);
    return {};
}

/// @brief Exported ntdll routine `RtlRemovePrivileges` (clean-room binary inference, ordinal 1458, RVA 0x106470).
/// @param tokenHandle [in] Source type `HANDLE`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param count [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Kernel path: `NtAdjustPrivilegesToken`, `NtQueryInformationToken`
using TFnRtlRemovePrivileges = NtStatus(CBNT_NTAPI*)(NtHandle tokenHandle, ULongPtr parameter, ULongPtr count);
/// @brief Dynamically resolves `RtlRemovePrivileges` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlRemovePrivileges, NativeError> ResolveRtlRemovePrivileges() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlRemovePrivileges>(s_cache, ModuleNames::NtDll, "RtlRemovePrivileges");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlRemovePrivileges(NtHandle tokenHandle, ULongPtr parameter, ULongPtr count) noexcept
{
    const auto fn = ResolveRtlRemovePrivileges();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tokenHandle, parameter, count);
}

/// @brief Exported ntdll routine `RtlReplaceSidInSd` (clean-room binary inference, ordinal 1462, RVA 0x13EA80).
/// @param inputBytes [in] Source type `const UCHAR*`.
/// @param inputBytes2 [in] Source type `const UCHAR*`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlReplaceSidInSd = NtStatus(CBNT_NTAPI*)(
    const std::uint8_t* inputBytes,
    const std::uint8_t* inputBytes2,
    ULongPtr parameter,
    void* outputPointer);
/// @brief Dynamically resolves `RtlReplaceSidInSd` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlReplaceSidInSd, NativeError> ResolveRtlReplaceSidInSd() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlReplaceSidInSd>(s_cache, ModuleNames::NtDll, "RtlReplaceSidInSd");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlReplaceSidInSd(
    const std::uint8_t* inputBytes,
    const std::uint8_t* inputBytes2,
    ULongPtr parameter,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlReplaceSidInSd();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBytes, inputBytes2, parameter, outputPointer);
}

/// @brief Exported ntdll routine `RtlSetAttributesSecurityDescriptor` (clean-room binary inference, ordinal 1493, RVA 0x13ED80).
/// @param securityDescriptor [in] Source type `ULONG_PTR`.
/// @param control [in] Source type `ULONG_PTR`.
/// @param revision [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlSetAttributesSecurityDescriptor = NtStatus(CBNT_NTAPI*)(ULongPtr securityDescriptor, ULongPtr control, ULongPtr revision);
/// @brief Dynamically resolves `RtlSetAttributesSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetAttributesSecurityDescriptor, NativeError> ResolveRtlSetAttributesSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetAttributesSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlSetAttributesSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetAttributesSecurityDescriptor(ULongPtr securityDescriptor, ULongPtr control, ULongPtr revision) noexcept
{
    const auto fn = ResolveRtlSetAttributesSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, control, revision);
}

/// @brief Exported ntdll routine `RtlSetControlSecurityDescriptor` (clean-room binary inference, ordinal 1498, RVA 0xB1150).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param controlBitsOfInterest [in] Source type `ULONG_PTR`.
/// @param controlBitsToSet [in] Source type `ULONG_PTR`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!SetSecurityDescriptorControl`
using TFnRtlSetControlSecurityDescriptor = NtStatus(CBNT_NTAPI*)(
    void* securityDescriptor,
    ULongPtr controlBitsOfInterest,
    ULongPtr controlBitsToSet);
/// @brief Dynamically resolves `RtlSetControlSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetControlSecurityDescriptor, NativeError> ResolveRtlSetControlSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetControlSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlSetControlSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetControlSecurityDescriptor(
    void* securityDescriptor,
    ULongPtr controlBitsOfInterest,
    ULongPtr controlBitsToSet) noexcept
{
    const auto fn = ResolveRtlSetControlSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, controlBitsOfInterest, controlBitsToSet);
}

/// @brief Exported ntdll routine `RtlSetDaclSecurityDescriptor` (clean-room binary inference, ordinal 1503, RVA 0xE18F0).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param daclPresent [in,optional] Source type `BOOLEAN`.
/// @param dacl [in,optional] Source type `PACL`.
/// @param daclDefaulted [in,optional] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!CreateNamedPipeW`, `kernelbase!SetSecurityDescriptorDacl`
using TFnRtlSetDaclSecurityDescriptor = NtStatus(CBNT_NTAPI*)(
    void* securityDescriptor,
    NtBoolean daclPresent,
    void* dacl,
    NtBoolean daclDefaulted);
/// @brief Dynamically resolves `RtlSetDaclSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetDaclSecurityDescriptor, NativeError> ResolveRtlSetDaclSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetDaclSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlSetDaclSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetDaclSecurityDescriptor(
    void* securityDescriptor,
    NtBoolean daclPresent,
    void* dacl,
    NtBoolean daclDefaulted) noexcept
{
    const auto fn = ResolveRtlSetDaclSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, daclPresent, dacl, daclDefaulted);
}

/// @brief Exported ntdll routine `RtlSetGroupSecurityDescriptor` (clean-room binary inference, ordinal 1510, RVA 0xB0F10).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param group [in,optional] Source type `PSID`.
/// @param groupDefaulted [in,optional] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!SetSecurityDescriptorGroup`
using TFnRtlSetGroupSecurityDescriptor = NtStatus(CBNT_NTAPI*)(void* securityDescriptor, void* group, NtBoolean groupDefaulted);
/// @brief Dynamically resolves `RtlSetGroupSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetGroupSecurityDescriptor, NativeError> ResolveRtlSetGroupSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetGroupSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlSetGroupSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetGroupSecurityDescriptor(void* securityDescriptor, void* group, NtBoolean groupDefaulted) noexcept
{
    const auto fn = ResolveRtlSetGroupSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, group, groupDefaulted);
}

/// @brief Exported ntdll routine `RtlSetInformationAcl` (clean-room binary inference, ordinal 1513, RVA 0x140CE0).
/// @param acl [in] Source type `PACL`.
/// @param aclInformation [in] Source type `PVOID`.
/// @param aclInformationLength [in] Source type `ULONG`.
/// @param aclInformationClass [in] Source type `ULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!SetAclInformation`
using TFnRtlSetInformationAcl = NtStatus(CBNT_NTAPI*)(
    void* acl,
    void* aclInformation,
    std::uint32_t aclInformationLength,
    std::uint32_t aclInformationClass);
/// @brief Dynamically resolves `RtlSetInformationAcl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetInformationAcl, NativeError> ResolveRtlSetInformationAcl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetInformationAcl>(s_cache, ModuleNames::NtDll, "RtlSetInformationAcl");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetInformationAcl(
    void* acl,
    void* aclInformation,
    std::uint32_t aclInformationLength,
    std::uint32_t aclInformationClass) noexcept
{
    const auto fn = ResolveRtlSetInformationAcl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl, aclInformation, aclInformationLength, aclInformationClass);
}

/// @brief Exported ntdll routine `RtlSetOwnerSecurityDescriptor` (clean-room binary inference, ordinal 1518, RVA 0xB0EC0).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param owner [in,optional] Source type `PSID`.
/// @param ownerDefaulted [in,optional] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `advapi32!ComputeAccessTokenFromCodeAuthzLevel`, `kernelbase!SetSecurityDescriptorOwner`
using TFnRtlSetOwnerSecurityDescriptor = NtStatus(CBNT_NTAPI*)(void* securityDescriptor, void* owner, NtBoolean ownerDefaulted);
/// @brief Dynamically resolves `RtlSetOwnerSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetOwnerSecurityDescriptor, NativeError> ResolveRtlSetOwnerSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetOwnerSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlSetOwnerSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetOwnerSecurityDescriptor(void* securityDescriptor, void* owner, NtBoolean ownerDefaulted) noexcept
{
    const auto fn = ResolveRtlSetOwnerSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, owner, ownerDefaulted);
}

/// @brief Exported ntdll routine `RtlSetSaclSecurityDescriptor` (clean-room binary inference, ordinal 1526, RVA 0xB0F60).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param saclPresent [in,optional] Source type `BOOLEAN`.
/// @param sacl [in,optional] Source type `PACL`.
/// @param saclDefaulted [in,optional] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!SetSecurityDescriptorSacl`
using TFnRtlSetSaclSecurityDescriptor = NtStatus(CBNT_NTAPI*)(
    void* securityDescriptor,
    NtBoolean saclPresent,
    void* sacl,
    NtBoolean saclDefaulted);
/// @brief Dynamically resolves `RtlSetSaclSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetSaclSecurityDescriptor, NativeError> ResolveRtlSetSaclSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetSaclSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlSetSaclSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSetSaclSecurityDescriptor(
    void* securityDescriptor,
    NtBoolean saclPresent,
    void* sacl,
    NtBoolean saclDefaulted) noexcept
{
    const auto fn = ResolveRtlSetSaclSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor, saclPresent, sacl, saclDefaulted);
}

/// @brief Exported ntdll routine `RtlSetSecurityDescriptorRMControl` (clean-room binary inference, ordinal 1528, RVA 0x105470).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param rmControl [in,optional] Source type `PUCHAR`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!SetSecurityDescriptorRMControl`
using TFnRtlSetSecurityDescriptorRMControl = void(CBNT_NTAPI*)(void* securityDescriptor, std::uint8_t* rmControl);
/// @brief Dynamically resolves `RtlSetSecurityDescriptorRMControl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetSecurityDescriptorRMControl, NativeError> ResolveRtlSetSecurityDescriptorRMControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetSecurityDescriptorRMControl>(s_cache, ModuleNames::NtDll, "RtlSetSecurityDescriptorRMControl");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetSecurityDescriptorRMControl(void* securityDescriptor, std::uint8_t* rmControl) noexcept
{
    const auto fn = ResolveRtlSetSecurityDescriptorRMControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(securityDescriptor, rmControl);
    return {};
}

/// @brief Exported ntdll routine `RtlSetSecurityObject` (clean-room binary inference, ordinal 1529, RVA 0xA9BC0).
/// @param securityInformation [in] Source type `ULONG_PTR`.
/// @param modificationDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param objectsSecurityDescriptor [in] Source type `PVOID`.
/// @param genericMapping [in] Source type `PVOID`.
/// @param token [in] Source type `HANDLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=20B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtOpenProcessToken`, `NtPrivilegeCheck`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!SetPrivateObjectSecurity`
using TFnRtlSetSecurityObject = void(CBNT_NTAPI*)(
    ULongPtr securityInformation,
    void* modificationDescriptor,
    void* objectsSecurityDescriptor,
    void* genericMapping,
    NtHandle token);
/// @brief Dynamically resolves `RtlSetSecurityObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetSecurityObject, NativeError> ResolveRtlSetSecurityObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetSecurityObject>(s_cache, ModuleNames::NtDll, "RtlSetSecurityObject");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetSecurityObject(
    ULongPtr securityInformation,
    void* modificationDescriptor,
    void* objectsSecurityDescriptor,
    void* genericMapping,
    NtHandle token) noexcept
{
    const auto fn = ResolveRtlSetSecurityObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(securityInformation, modificationDescriptor, objectsSecurityDescriptor, genericMapping, token);
    return {};
}

/// @brief Exported ntdll routine `RtlSetSecurityObjectEx` (clean-room binary inference, ordinal 1530, RVA 0x10C340).
/// @param securityInformation [in] Source type `ULONG_PTR`.
/// @param modificationDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @param objectsSecurityDescriptor [in] Source type `PVOID`.
/// @param autoInheritFlags [in] Source type `ULONG`.
/// @param genericMapping [in] Source type `PVOID`.
/// @param token [in] Source type `HANDLE`.
/// @return `void`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=24B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtClose`, `NtOpenProcessToken`, `NtPrivilegeCheck`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtTraceEvent`, `NtWaitForAlertByThreadId`
/// @note Win32 callers: `kernelbase!SetPrivateObjectSecurityEx`
using TFnRtlSetSecurityObjectEx = void(CBNT_NTAPI*)(
    ULongPtr securityInformation,
    void* modificationDescriptor,
    void* objectsSecurityDescriptor,
    std::uint32_t autoInheritFlags,
    void* genericMapping,
    NtHandle token);
/// @brief Dynamically resolves `RtlSetSecurityObjectEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSetSecurityObjectEx, NativeError> ResolveRtlSetSecurityObjectEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSetSecurityObjectEx>(s_cache, ModuleNames::NtDll, "RtlSetSecurityObjectEx");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeRtlSetSecurityObjectEx(
    ULongPtr securityInformation,
    void* modificationDescriptor,
    void* objectsSecurityDescriptor,
    std::uint32_t autoInheritFlags,
    void* genericMapping,
    NtHandle token) noexcept
{
    const auto fn = ResolveRtlSetSecurityObjectEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(securityInformation, modificationDescriptor, objectsSecurityDescriptor, autoInheritFlags, genericMapping, token);
    return {};
}

/// @brief Exported ntdll routine `RtlSidDominates` (clean-room binary inference, ordinal 1547, RVA 0xAB5B0).
/// @param outputBuffer [out] Source type `PVOID`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlSidDominates = NtStatus(CBNT_NTAPI*)(void* outputBuffer, const void* inputBuffer, void* outputPointer);
/// @brief Dynamically resolves `RtlSidDominates` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSidDominates, NativeError> ResolveRtlSidDominates() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSidDominates>(s_cache, ModuleNames::NtDll, "RtlSidDominates");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSidDominates(void* outputBuffer, const void* inputBuffer, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlSidDominates();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, inputBuffer, outputPointer);
}

/// @brief Exported ntdll routine `RtlSidDominatesForTrust` (clean-room binary inference, ordinal 1548, RVA 0xAB4A0).
/// @param inputBytes [in,optional] Source type `const UCHAR*`.
/// @param inputBytes2 [in,optional] Source type `const UCHAR*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlSidDominatesForTrust = NtStatus(CBNT_NTAPI*)(
    const std::uint8_t* inputBytes,
    const std::uint8_t* inputBytes2,
    void* outputPointer);
/// @brief Dynamically resolves `RtlSidDominatesForTrust` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSidDominatesForTrust, NativeError> ResolveRtlSidDominatesForTrust() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSidDominatesForTrust>(s_cache, ModuleNames::NtDll, "RtlSidDominatesForTrust");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSidDominatesForTrust(
    const std::uint8_t* inputBytes,
    const std::uint8_t* inputBytes2,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlSidDominatesForTrust();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBytes, inputBytes2, outputPointer);
}

/// @brief Exported ntdll routine `RtlSidEqualLevel` (clean-room binary inference, ordinal 1549, RVA 0x13EDB0).
/// @param sid [in] Source type `ULONG_PTR`.
/// @param sidEqualLevelData [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlSidEqualLevel = NtStatus(CBNT_NTAPI*)(ULongPtr sid, ULongPtr sidEqualLevelData, void* outputPointer);
/// @brief Dynamically resolves `RtlSidEqualLevel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSidEqualLevel, NativeError> ResolveRtlSidEqualLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSidEqualLevel>(s_cache, ModuleNames::NtDll, "RtlSidEqualLevel");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSidEqualLevel(ULongPtr sid, ULongPtr sidEqualLevelData, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlSidEqualLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, sidEqualLevelData, outputPointer);
}

/// @brief Exported ntdll routine `RtlSidHashInitialize` (clean-room binary inference, ordinal 1550, RVA 0xF8DD0).
/// @param dynamicGroupArgs [in] Source type `PVOID`.
/// @param sidClass [in] Source type `ULONG`.
/// @param objectPointer [in,optional] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `authz!AuthzInitializeContextFromToken`
using TFnRtlSidHashInitialize = NtStatus(CBNT_NTAPI*)(void* dynamicGroupArgs, std::uint32_t sidClass, void* objectPointer);
/// @brief Dynamically resolves `RtlSidHashInitialize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSidHashInitialize, NativeError> ResolveRtlSidHashInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSidHashInitialize>(s_cache, ModuleNames::NtDll, "RtlSidHashInitialize");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSidHashInitialize(void* dynamicGroupArgs, std::uint32_t sidClass, void* objectPointer) noexcept
{
    const auto fn = ResolveRtlSidHashInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dynamicGroupArgs, sidClass, objectPointer);
}

/// @brief Exported ntdll routine `RtlSidHashLookup` (clean-room binary inference, ordinal 1551, RVA 0xF77B0).
/// @param objectPointer [in] Source type `PVOID`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=8B, callconv=NTAPI).
using TFnRtlSidHashLookup = NtStatus(CBNT_NTAPI*)(void* objectPointer, const void* inputBuffer);
/// @brief Dynamically resolves `RtlSidHashLookup` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSidHashLookup, NativeError> ResolveRtlSidHashLookup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSidHashLookup>(s_cache, ModuleNames::NtDll, "RtlSidHashLookup");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSidHashLookup(void* objectPointer, const void* inputBuffer) noexcept
{
    const auto fn = ResolveRtlSidHashLookup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectPointer, inputBuffer);
}

/// @brief Exported ntdll routine `RtlSidIsHigherLevel` (clean-room binary inference, ordinal 1552, RVA 0x13EE40).
/// @param sid [in] Source type `ULONG_PTR`.
/// @param sidIsHigherLevelData [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlSidIsHigherLevel = NtStatus(CBNT_NTAPI*)(ULongPtr sid, ULongPtr sidIsHigherLevelData, void* outputPointer);
/// @brief Dynamically resolves `RtlSidIsHigherLevel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSidIsHigherLevel, NativeError> ResolveRtlSidIsHigherLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSidIsHigherLevel>(s_cache, ModuleNames::NtDll, "RtlSidIsHigherLevel");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlSidIsHigherLevel(ULongPtr sid, ULongPtr sidIsHigherLevelData, void* outputPointer) noexcept
{
    const auto fn = ResolveRtlSidIsHigherLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, sidIsHigherLevelData, outputPointer);
}

/// @brief Exported ntdll routine `RtlSubAuthorityCountSid` (manual-audited, ordinal 1562, RVA 0xEB5C0).
/// @param sid [in] Source type `PSID`.
/// @return `std::uint8_t*`.
/// @note Returns a borrowed address inside the supplied SID for the one-byte subauthority count. The referenced bytes belong to the SID and must never be freed separately. Both x86 images have a 4-byte argument area.
/// @note Win32 callers: `advapi32!LsaLookupNames`, `kernelbase!EqualDomainSid`, `kernelbase!GetSidSubAuthorityCount`, `kernelbase!GetWindowsAccountDomainSid`, `kernelbase!IsWellKnownSid`, `sechost!LsaICLookupNames`
using TFnRtlSubAuthorityCountSid = std::uint8_t*(CBNT_NTAPI*)(PSID sid);
/// @brief Dynamically resolves `RtlSubAuthorityCountSid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSubAuthorityCountSid, NativeError> ResolveRtlSubAuthorityCountSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSubAuthorityCountSid>(s_cache, ModuleNames::NtDll, "RtlSubAuthorityCountSid");
}
[[nodiscard]] inline std::expected<std::uint8_t*, NativeError> InvokeRtlSubAuthorityCountSid(PSID sid) noexcept
{
    const auto fn = ResolveRtlSubAuthorityCountSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid);
}

/// @brief Exported ntdll routine `RtlSubAuthoritySid` (manual-audited, ordinal 1563, RVA 0xE80C0).
/// @param sid [in] Source type `PSID`.
/// @param subAuthority [in] Source type `ULONG`.
/// @return `std::uint32_t*`.
/// @note Returns a borrowed address inside the supplied SID for the indexed 32-bit subauthority. The referenced bytes belong to the SID and must never be freed separately. Both x86 images have a 8-byte argument area.
/// @note Win32 callers: `advapi32!LsaLookupNames`, `kernelbase!EqualDomainSid`, `kernelbase!GetSidSubAuthority`, `kernelbase!GetWindowsAccountDomainSid`, `kernelbase!IsWellKnownSid`, `sechost!LsaICLookupNames`
using TFnRtlSubAuthoritySid = std::uint32_t*(CBNT_NTAPI*)(PSID sid, std::uint32_t subAuthority);
/// @brief Dynamically resolves `RtlSubAuthoritySid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlSubAuthoritySid, NativeError> ResolveRtlSubAuthoritySid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlSubAuthoritySid>(s_cache, ModuleNames::NtDll, "RtlSubAuthoritySid");
}
[[nodiscard]] inline std::expected<std::uint32_t*, NativeError> InvokeRtlSubAuthoritySid(PSID sid, std::uint32_t subAuthority) noexcept
{
    const auto fn = ResolveRtlSubAuthoritySid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid, subAuthority);
}

/// @brief Exported ntdll routine `RtlValidAcl` (clean-room binary inference, ordinal 1643, RVA 0x2BB10).
/// @param acl [in] Source type `PACL`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!IsValidAcl`
using TFnRtlValidAcl = NtBoolean(CBNT_NTAPI*)(void* acl);
/// @brief Dynamically resolves `RtlValidAcl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlValidAcl, NativeError> ResolveRtlValidAcl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlValidAcl>(s_cache, ModuleNames::NtDll, "RtlValidAcl");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlValidAcl(void* acl) noexcept
{
    const auto fn = ResolveRtlValidAcl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(acl);
}

/// @brief Exported ntdll routine `RtlValidRelativeSecurityDescriptor` (clean-room binary inference, ordinal 1645, RVA 0xE8FB0).
/// @param inputBytes [in] Source type `const UCHAR*`.
/// @param securityDescriptorLength [in] Source type `ULONG`.
/// @param securityInformation [in] Source type `ULONG_PTR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!RegSetKeySecurity`, `sechost!EventAccessQuery`
using TFnRtlValidRelativeSecurityDescriptor = NtBoolean(CBNT_NTAPI*)(
    const std::uint8_t* inputBytes,
    std::uint32_t securityDescriptorLength,
    ULongPtr securityInformation);
/// @brief Dynamically resolves `RtlValidRelativeSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlValidRelativeSecurityDescriptor, NativeError> ResolveRtlValidRelativeSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlValidRelativeSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlValidRelativeSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlValidRelativeSecurityDescriptor(
    const std::uint8_t* inputBytes,
    std::uint32_t securityDescriptorLength,
    ULongPtr securityInformation) noexcept
{
    const auto fn = ResolveRtlValidRelativeSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBytes, securityDescriptorLength, securityInformation);
}

/// @brief Exported ntdll routine `RtlValidSecurityDescriptor` (clean-room binary inference, ordinal 1646, RVA 0xE1960).
/// @param securityDescriptor [in] Source type `PSECURITY_DESCRIPTOR`.
/// @return `NtBoolean`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=4B, callconv=NTAPI).
/// @note Win32 callers: `kernelbase!IsValidSecurityDescriptor`, `kernelbase!RegCreateKeyExInternalW`, `kernelbase!RegGetKeySecurity`, `kernelbase!RegSetKeySecurity`, `ntdll!RtlNormalizeSecurityDescriptor`, `rpcrt4!RpcBindingSetAuthInfoExW`
using TFnRtlValidSecurityDescriptor = NtBoolean(CBNT_NTAPI*)(void* securityDescriptor);
/// @brief Dynamically resolves `RtlValidSecurityDescriptor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlValidSecurityDescriptor, NativeError> ResolveRtlValidSecurityDescriptor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlValidSecurityDescriptor>(s_cache, ModuleNames::NtDll, "RtlValidSecurityDescriptor");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlValidSecurityDescriptor(void* securityDescriptor) noexcept
{
    const auto fn = ResolveRtlValidSecurityDescriptor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(securityDescriptor);
}

/// @brief Exported ntdll routine `RtlValidSid` (manual-audited, ordinal 1647, RVA 0x2BAD0).
/// @param sid [in] Source type `PSID`.
/// @return `NtBoolean`.
/// @note Checks the revision and subauthority count of a candidate SID. It does not determine whether the SID denotes an existing account. Both x86 images have a 4-byte argument area.
/// @note Win32 callers: `advapi32!AddConditionalAce`, `kernelbase!EqualDomainSid`, `kernelbase!GetWindowsAccountDomainSid`, `kernelbase!IsValidSid`, `kernelbase!IsWellKnownSid`, `ntdll!RtlConvertSidToUnicodeString`
using TFnRtlValidSid = NtBoolean(CBNT_NTAPI*)(PSID sid);
/// @brief Dynamically resolves `RtlValidSid` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlValidSid, NativeError> ResolveRtlValidSid() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlValidSid>(s_cache, ModuleNames::NtDll, "RtlValidSid");
}
[[nodiscard]] inline std::expected<NtBoolean, NativeError> InvokeRtlValidSid(PSID sid) noexcept
{
    const auto fn = ResolveRtlValidSid();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sid);
}

/// @brief Exported ntdll routine `RtlpConvertAbsoluteToRelativeSecurityAttribute` (clean-room binary inference, ordinal 1704, RVA 0x10DB90).
/// @param outputWord [in,out] Source type `PUSHORT`.
/// @param outputStruct [out,optional] Source type `PVOID`.
/// @param outputValue [out] Source type `PULONG`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=12B, callconv=NTAPI).
using TFnRtlpConvertAbsoluteToRelativeSecurityAttribute = NtStatus(CBNT_NTAPI*)(
    std::uint16_t* outputWord,
    void* outputStruct,
    std::uint32_t* outputValue);
/// @brief Dynamically resolves `RtlpConvertAbsoluteToRelativeSecurityAttribute` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpConvertAbsoluteToRelativeSecurityAttribute, NativeError> ResolveRtlpConvertAbsoluteToRelativeSecurityAttribute() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpConvertAbsoluteToRelativeSecurityAttribute>(s_cache, ModuleNames::NtDll, "RtlpConvertAbsoluteToRelativeSecurityAttribute");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpConvertAbsoluteToRelativeSecurityAttribute(
    std::uint16_t* outputWord,
    void* outputStruct,
    std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveRtlpConvertAbsoluteToRelativeSecurityAttribute();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputWord, outputStruct, outputValue);
}

/// @brief Exported ntdll routine `RtlpConvertRelativeToAbsoluteSecurityAttribute` (clean-room binary inference, ordinal 1707, RVA 0x140ED0).
/// @param inputBuffer [in] Source type `PVOID`.
/// @param optionValue [in] Source type `ULONG`.
/// @param outputStruct [out,optional] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
using TFnRtlpConvertRelativeToAbsoluteSecurityAttribute = NtStatus(CBNT_NTAPI*)(
    void* inputBuffer,
    std::uint32_t optionValue,
    void* outputStruct,
    void* outputPointer);
/// @brief Dynamically resolves `RtlpConvertRelativeToAbsoluteSecurityAttribute` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpConvertRelativeToAbsoluteSecurityAttribute, NativeError> ResolveRtlpConvertRelativeToAbsoluteSecurityAttribute() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpConvertRelativeToAbsoluteSecurityAttribute>(s_cache, ModuleNames::NtDll, "RtlpConvertRelativeToAbsoluteSecurityAttribute");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpConvertRelativeToAbsoluteSecurityAttribute(
    void* inputBuffer,
    std::uint32_t optionValue,
    void* outputStruct,
    void* outputPointer) noexcept
{
    const auto fn = ResolveRtlpConvertRelativeToAbsoluteSecurityAttribute();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, optionValue, outputStruct, outputPointer);
}

/// @brief Exported ntdll routine `RtlpMergeSecurityAttributeInformation` (manual-audited, ordinal 1720, RVA 0xE5740).
/// @param targetContext [in,optional] Source type `PVOID`.
/// @param heapHandle [in,optional] Source type `PVOID`.
/// @param attributeOut [out,optional] Source type `PVOID*`.
/// @param replaceExisting [in] Source type `BOOLEAN`.
/// @return `NtStatus`.
/// @note Clean-room binary reconstruction (SysWOW64 ret=16B, callconv=NTAPI).
/// @note Kernel path: `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
using TFnRtlpMergeSecurityAttributeInformation = NtStatus(CBNT_NTAPI*)(
    void* targetContext,
    void* heapHandle,
    void** attributeOut,
    NtBoolean replaceExisting);
/// @brief Dynamically resolves `RtlpMergeSecurityAttributeInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnRtlpMergeSecurityAttributeInformation, NativeError> ResolveRtlpMergeSecurityAttributeInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnRtlpMergeSecurityAttributeInformation>(s_cache, ModuleNames::NtDll, "RtlpMergeSecurityAttributeInformation");
}
[[nodiscard]] inline std::expected<NtStatus, NativeError> InvokeRtlpMergeSecurityAttributeInformation(
    void* targetContext,
    void* heapHandle,
    void** attributeOut,
    NtBoolean replaceExisting) noexcept
{
    const auto fn = ResolveRtlpMergeSecurityAttributeInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(targetContext, heapHandle, attributeOut, replaceExisting);
}

} // namespace CbNt::Native
